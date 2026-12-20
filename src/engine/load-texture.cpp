module;

#include <GL/glu.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

module engine;
import std;

GLuint loadTexture(std::string path, int mipmap_level, float aniso_level) {
    path = "bin/textures/" + path;

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmap_level);

    glGetFloatv(0x84FF, &aniso_level);
    glTexParameterf(GL_TEXTURE_2D, 0x84FE, aniso_level);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(path.c_str(),
                                    &width,
                                    &height,
                                    &nrChannels,
                                    0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D,
                     0,
                     GL_RGB,
                     width,
                     height,
                     0,
                     GL_RGBA,
                     GL_UNSIGNED_BYTE,
                     data);
          if (mipmap_level > GL_NEAREST)
              gluBuild2DMipmaps(GL_TEXTURE_2D,
                                GL_RGB,
                                width,
                                height,
                                GL_RGBA,
                                GL_UNSIGNED_BYTE,
                                data);
    } else {
      // FIXME: Add an exception here.
        std::println("Failed to load texture");
    }
    stbi_image_free(data);

    return texture;
}
