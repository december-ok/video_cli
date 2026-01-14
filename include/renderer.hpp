#pragma once
#include <vector>
#include <cstdint>
#include <string>

class Renderer {
public:
    Renderer(int width, int height);
    void render(const std::vector<uint8_t>& rgb);
    void clear();
    int getWidth() const;
    int getHeight() const;
private:
    int width, height;
    std::string buffer;
};
