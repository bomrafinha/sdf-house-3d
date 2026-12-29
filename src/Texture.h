#pragma once

#include <GL/glew.h>
#include <string>

class Texture {
private:
    unsigned int ID = 0;
    int width = 0;
    int height = 0;
    int nrChannels = 0;

public:
    explicit Texture(const std::string& path, bool flip = true);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(unsigned int unit = 0) const;
    bool isValid() const { return ID != 0; }
};
