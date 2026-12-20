module;

#include <GLFW/glfw3.h>

export module game:mouse;

export void getMouseInput(GLFWwindow* window,
                          double xpos,
                          double ypos);
export void getMouseButton(GLFWwindow* window,
                           int button,
                           int action,
                           int mods);
