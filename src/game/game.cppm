module;
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>

export module game;

export import :world.object;
export import :world.cube;
export import :player;
export import :mouse;
export import :world.cube.air;
export import :world.cube.stone;
export import :world.cube.dirt;
export import :world.cube.grassy_dirt;
export import :world.cube.sand;
export import :world.cube.water;
export import :world.cube.lava;
export import :world.cube.grass;
export import :world.cube.wood;
export import :world.cube.tree_leaves;
export import :chunk;
export import :world;
export import :world.generator;
export import :sphere;
export import :hitbox;
export import :key_handler;

import std;
import engine;

export class Game {
private:
    std::shared_ptr<World> world;
    std::shared_ptr<Player> player;
    std::shared_ptr<KeyHandler> keyHandler;

    Sphere skybox;
    std::unique_ptr<Model> sky;
public:
    std::shared_ptr<Model> cubeModel, grassModel, fluidModel;

    int use_mipmap = GL_NEAREST_MIPMAP_NEAREST;
    float aniso_level = 16.0f;
    float renderDistance, fov;
    unsigned int SCR_WIDTH = 2560; // TODO: Make this dynamic.
    unsigned int SCR_HEIGHT = 1440;
    GLuint shaderProgram;

    GLFWwindow *window;

    GLuint blocks_texture;
    GLuint sky_texture;

    bool debug_mode = false;

    Game() = default;

    void start(std::string worldName, int seed);

    void loop();

    std::shared_ptr<World> getWorld() { return this->world; }

    std::shared_ptr<Player> getPlayer() { return this->player; }

    std::shared_ptr<KeyHandler> getKeyHandler() { return this->keyHandler; }

    ~Game();
};

export extern std::unique_ptr<Game> game;
