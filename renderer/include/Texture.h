#pragma once
#include <cstdint>

class Texture
{
private:
    unsigned int texture = 0;
    int width = 0, height = 0, nrChannels = 0;

public:
    Texture(const char* path);
    Texture(uint32_t color); // 1x1 solid color texture (e.g. 0xffffffff for white)
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& o) noexcept;
    Texture& operator=(Texture&& o) noexcept;

    void Bind(unsigned int slot = 0) const;
    void Unbind() const;

    unsigned int GetID() const { return texture; }
    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
};