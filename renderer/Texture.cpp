#include "Texture.h"
#include <Glad/glad.h>
#include "std_img.h"
#include <iostream>
#include <utility>

Texture::Texture(const char* path) {
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // Crisp 2D pixels!

    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);

    if (data) {
        GLenum internalFormat = GL_RGBA8;
        GLenum dataFormat = GL_RGBA;

        if (nrChannels == 4) {
            internalFormat = GL_RGBA8;
            dataFormat = GL_RGBA;
        } else if (nrChannels == 3) {
            internalFormat = GL_RGB8;
            dataFormat = GL_RGB;
        } else if (nrChannels == 1) {
            internalFormat = GL_R8;
            dataFormat = GL_RED;
        }

        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "[Texture] Loaded: " << path << " (" << width << "x" << height << ", " << nrChannels << "ch)\n";
    } else {
        std::cerr << "[Texture] Failed to load: " << path << std::endl;
    }

    stbi_image_free(data);
}

Texture::Texture(uint32_t color)
    : width(1), height(1), nrChannels(4)
{
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &color);
}

Texture::Texture(Texture&& o) noexcept
    : texture(o.texture), width(o.width), height(o.height), nrChannels(o.nrChannels)
{
    o.texture = 0;
}

Texture& Texture::operator=(Texture&& o) noexcept
{
    if (this != &o) {
        if (texture) glDeleteTextures(1, &texture);
        texture = o.texture;
        width = o.width;
        height = o.height;
        nrChannels = o.nrChannels;
        o.texture = 0;
    }
    return *this;
}

Texture::~Texture() {
    if (texture) {
        glDeleteTextures(1, &texture);
        texture = 0;
    }
}

void Texture::Bind(unsigned int slot) const {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, texture);
}

void Texture::Unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}
