#include "renderer.hpp"
#include <cstdio>
#include <iostream>
#include <sstream>
#include <unistd.h>

Renderer::Renderer(int w, int h) : width(w), height(h) {}

void Renderer::clear() {
    std::printf("\033[H");
}

void Renderer::render(const std::vector<uint8_t>& rgb) {
    std::ostringstream oss;
    int out_h = height / 2;
    for (int y = 0; y < out_h; ++y) {
        for (int x = 0; x < width; ++x) {
            int top_idx = (y * 2 * width + x) * 3;
            int bot_idx = ((y * 2 + 1) * width + x) * 3;
            uint8_t r1 = rgb[top_idx], g1 = rgb[top_idx+1], b1 = rgb[top_idx+2];
            uint8_t r2 = rgb[bot_idx], g2 = rgb[bot_idx+1], b2 = rgb[bot_idx+2];
            oss << "\033[38;2;" << (int)r1 << ";" << (int)g1 << ";" << (int)b1 << "m";
            oss << "\033[48;2;" << (int)r2 << ";" << (int)g2 << ";" << (int)b2 << "m";
            oss << "\u2580";
        }
        oss << "\033[0m\n";
    }
    buffer = oss.str();

    std::fwrite(buffer.c_str(), 1, buffer.size(), stdout);
    std::fflush(stdout);
}

int Renderer::getWidth() const { return width; }
int Renderer::getHeight() const { return height; }
