module;

#include <game/Game.hpp>
extern std::unique_ptr<Game> game;

export module engine:mouse;

export void getMouseInput(GLFWwindow* window,
                          double xpos,
                          double ypos) {
	game->getPlayer()->get_camera()->moveCoords(xpos, ypos);
	glfwSetCursorPos(window, 0, 0);
}

export void getMouseButton(GLFWwindow* window,
                           int button,
                           int action,
                           int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
		game->getPlayer()->breakCube();

	if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
		game->getPlayer()->placeCube();

    if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS)
        game->getPlayer()->selectCube();
}
