module;

#include <glad/glad.h>
#include <GLFW/glfw3.h>

export module engine:loadtexture;

import std;

export GLuint loadTexture(const std::string path, int mipmap_level, float aniso_level);
