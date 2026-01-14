#include "decoder.hpp"
#include "renderer.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <unistd.h>

void print_usage(const char* prog) {
    std::cout << "Usage: " << prog << " --file <video> [--fps <fps>] [--width <w>] [--height <h>]" << std::endl;
}

int main(int argc, char* argv[]) {
    std::string filename;
    int fps = 60;
    int width = 120, height = 40;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--file" && i+1 < argc) filename = argv[++i];
        else if (arg == "--fps" && i+1 < argc) fps = std::stoi(argv[++i]);
        else if (arg == "--width" && i+1 < argc) width = std::stoi(argv[++i]);
        else if (arg == "--height" && i+1 < argc) height = std::stoi(argv[++i]);
        else if (arg == "-h" || arg == "--help") { print_usage(argv[0]); return 0; }
    }
    if (filename.empty()) { print_usage(argv[0]); return 1; }
    while (true) {
        try {
            Decoder decoder(filename, width, height);
            Renderer renderer(width, height);
            VideoFrame frame;
            double frame_time = 1.0 / fps;
            while (decoder.getNextFrame(frame)) {
                auto start = std::chrono::high_resolution_clock::now();
                renderer.clear();
                renderer.render(frame.rgb);
                auto end = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> elapsed = end - start;
                double sleep_time = frame_time - elapsed.count();
                if (sleep_time > 0)
                    std::this_thread::sleep_for(std::chrono::duration<double>(sleep_time));
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    }
    return 0;
}
