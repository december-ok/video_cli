
#include "decoder.hpp"
#include <stdexcept>

Decoder::Decoder(const std::string& filename, int target_width, int target_height) {
    fmt_ctx = nullptr;
    if (avformat_open_input(&fmt_ctx, filename.c_str(), nullptr, nullptr) < 0)
        throw std::runtime_error("Failed to open video file");
    if (avformat_find_stream_info(fmt_ctx, nullptr) < 0)
        throw std::runtime_error("Failed to find stream info");
    video_stream_idx = -1;
    for (unsigned i = 0; i < fmt_ctx->nb_streams; ++i) {
        if (fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            video_stream_idx = i;
            break;
        }
    }
    if (video_stream_idx == -1)
        throw std::runtime_error("No video stream found");
    AVCodecParameters* codecpar = fmt_ctx->streams[video_stream_idx]->codecpar;
    AVCodec* codec = avcodec_find_decoder(codecpar->codec_id);
    if (!codec)
        throw std::runtime_error("Decoder not found");
    codec_ctx = avcodec_alloc_context3(codec);
    avcodec_parameters_to_context(codec_ctx, codecpar);
    if (avcodec_open2(codec_ctx, codec, nullptr) < 0)
        throw std::runtime_error("Failed to open codec");
    width = target_width;
    height = target_height;
    frame = av_frame_alloc();
    rgb_frame = av_frame_alloc();
    int num_bytes = av_image_get_buffer_size(AV_PIX_FMT_RGB24, width, height, 1);
    rgb_frame->data[0] = (uint8_t*)av_malloc(num_bytes * sizeof(uint8_t));
    av_image_fill_arrays(rgb_frame->data, rgb_frame->linesize, rgb_frame->data[0], AV_PIX_FMT_RGB24, width, height, 1);
    sws_ctx = sws_getContext(codec_ctx->width, codec_ctx->height, codec_ctx->pix_fmt,
                             width, height, AV_PIX_FMT_RGB24, SWS_BILINEAR, nullptr, nullptr, nullptr);
    AVRational fr = fmt_ctx->streams[video_stream_idx]->avg_frame_rate;
    fps = fr.num && fr.den ? (double)fr.num / fr.den : 30.0;
}

Decoder::~Decoder() {
    av_frame_free(&frame);
    av_free(rgb_frame->data[0]);
    av_frame_free(&rgb_frame);
    sws_freeContext(sws_ctx);
    avcodec_free_context(&codec_ctx);
    avformat_close_input(&fmt_ctx);
}

bool Decoder::getNextFrame(VideoFrame& out) {
    AVPacket pkt;
    while (av_read_frame(fmt_ctx, &pkt) >= 0) {
        if (pkt.stream_index == video_stream_idx) {
            int ret = avcodec_send_packet(codec_ctx, &pkt);
            if (ret < 0) { av_packet_unref(&pkt); continue; }
            ret = avcodec_receive_frame(codec_ctx, frame);
            av_packet_unref(&pkt);
            if (ret == 0) {
                sws_scale(sws_ctx, frame->data, frame->linesize, 0, codec_ctx->height,
                          rgb_frame->data, rgb_frame->linesize);
                out.width = width;
                out.height = height;
                out.rgb.assign(rgb_frame->data[0], rgb_frame->data[0] + width * height * 3);
                return true;
            }
        } else {
            av_packet_unref(&pkt);
        }
    }
    return false;
}

int Decoder::getWidth() const { return width; }
int Decoder::getHeight() const { return height; }
double Decoder::getFps() const { return fps; }
