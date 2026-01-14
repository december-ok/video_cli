#pragma once
#include <string>
#include <vector>
#include <cstdint>
extern "C" {
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavutil/imgutils.h>
}

struct VideoFrame {
    int width;
    int height;
    std::vector<uint8_t> rgb;
};

class Decoder {
public:
    Decoder(const std::string& filename, int target_width, int target_height);
    ~Decoder();
    bool getNextFrame(VideoFrame& frame);
    int getWidth() const;
    int getHeight() const;
    double getFps() const;
private:
    AVFormatContext* fmt_ctx;
    AVCodecContext* codec_ctx;
    AVFrame* frame;
    AVFrame* rgb_frame;
    SwsContext* sws_ctx;
    int video_stream_idx;
    int width, height;
    double fps;
};
