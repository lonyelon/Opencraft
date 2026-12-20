module;
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stdio.h>
#include <stdlib.h>

module game;
import engine;
import std;

std::unique_ptr<Game> game;

void _getKeyboardInput(GLFWwindow* window,
                      int key,
                      int scancode,
                      int action,
                      int mods) {
    if (action == GLFW_PRESS)
        game->getKeyHandler()->pressKey(key);
    else if (action == GLFW_RELEASE)
        game->getKeyHandler()->releaseKey(key);
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        exit(0);
}

void windowResize(GLFWwindow *window, int width, int height) {
    game->SCR_WIDTH = width;
    game->SCR_HEIGHT = height;
}

void _initOpenGL(Game *game) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    game->window = glfwCreateWindow(game->SCR_WIDTH, game->SCR_HEIGHT, "Opencraft", glfwGetPrimaryMonitor(), nullptr);
    if (game->window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(game->window);
    glfwSetKeyCallback(game->window, _getKeyboardInput);
    glfwSetInputMode(game->window, GLFW_STICKY_KEYS, 1);

    glfwSetCursorPosCallback(game->window, getMouseInput);
    glfwSetInputMode(game->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSetWindowSizeCallback(game->window, windowResize);
    glfwSetFramebufferSizeCallback(game->window, windowResize);

    glfwSetMouseButtonCallback(game->window, getMouseButton);

    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glClearDepth(1.0f);
    glClearColor(0.2f, 0.2f, 1.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA);

    glCullFace(GL_BACK);
}

void Game::start(std::string worldName, int seed) {
    this->keyHandler = std::make_shared<KeyHandler>();

    this->cubeModel = std::make_shared<Model>("Cube.model");
    this->grassModel = std::make_shared<Model>("Grass.model");
    this->fluidModel = std::make_shared<Model>("Fluid.model");
    if (this->cubeModel == nullptr || this->grassModel == nullptr || this->fluidModel == nullptr)
        printf("Error loading models.\n");
    else
        printf("Models loaded!.\n");

    // Read configuration.
    ConfigLoader cf = ConfigLoader("./bin/game.conf");
    this->fov = cf.getFloat("render.fov");
    this->renderDistance = cf.getFloat("render.distance");
    this->use_mipmap = cf.getInt("render.mipmap");
    this->aniso_level = cf.getFloat("render.aniso");
    printf("Configuration loaded!");

    // Skybox.
    this->skybox = Sphere(-renderDistance, 36, 18, true);

    // OpenGL.
    _initOpenGL(this);

    // Shaders.
    shaderProgram = setShaders("./bin/shaders/shader.vert", "./bin/shaders/shader.frag");
    glUseProgram(shaderProgram);

    // Textures
    this->blocks_texture = loadTexture("textures.png", this->use_mipmap, this->aniso_level);
    this->sky_texture = loadTexture("sky.png", this->use_mipmap, this->aniso_level);
    printf("Textures loaded!.\n");

    // Create player and world
    this->world = std::make_shared<World>(worldName, seed);
    this->player = std::make_shared<Player>(this->world);

    // Create world.
    int worldSize = cf.getInt("world.size");
    this->world->setSize(worldSize);

    // Create player.
    if (!this->debug_mode) {
        std::stringstream playerDataFilePath;
        playerDataFilePath << "saves/" << this->world->getName() << "/playerData.txt";
        std::ifstream playerDataFile(playerDataFilePath.str());
        if (playerDataFile.is_open()) {
            float x, y, z;
            playerDataFile >> x >> y >> z;
            this->player->get_camera()->setPos(x, y, z);
        } else {
            this->player->get_camera()->setPos(0, 25, 0);
        };
    } else {
        this->player->get_camera()->setPos(0, 25, 0);
    }
    this->player->get_camera()->setRotation(glm::half_pi<float>(), glm::half_pi<float>() / 3);

    world->genChunks();
    printf("World generation completed\n");

    // Window.
    unsigned int windowSizeLoc = glGetUniformLocation(shaderProgram, "windowSize");
    glUniform2f(windowSizeLoc, SCR_WIDTH, SCR_HEIGHT);
}

void Game::loop() {
    while (!glfwWindowShouldClose(window)) {
        processInput(window);
        handle_keyboard(*this);

        glm::mat4 view = this->player->get_camera()->getViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(this->fov),
                                                (float) this->SCR_WIDTH / (float) this->SCR_HEIGHT,
                                                0.1f,
                                                renderDistance * 1.1f);

        unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

        unsigned int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

        unsigned int shader_cube_size_reduction = glGetUniformLocation(shaderProgram, "cube_size_reduction");
        glUniform1f(shader_cube_size_reduction,
                    Cube::size_reduction);

        unsigned int shader_selected_cube = glGetUniformLocation(shaderProgram, "selectedCube");
        std::shared_ptr<Cube> player_selected_cube = game->getPlayer()->getPointedCube();
        if (player_selected_cube != nullptr)
            glUniform3f(shader_selected_cube,
                        player_selected_cube->getX()/Cube::size_reduction,
                        player_selected_cube->getY()/Cube::size_reduction,
                        player_selected_cube->getZ()/Cube::size_reduction);
        else
            glUniform3f(shader_selected_cube, 0, 0, 0);

        glClear(GL_COLOR_BUFFER_BIT);
        glClear(GL_DEPTH_BUFFER_BIT);

        glBindTexture(GL_TEXTURE_2D, this->blocks_texture);

        glm::mat4 model = glm::mat4(1.0f);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));

        world->draw();
        this->player->gravity(0.05);

        glBindTexture(GL_TEXTURE_2D, sky_texture);
        model = glm::translate(glm::mat4(1.0f),
                               glm::vec3(this->player->get_camera()->x,
                                         this->player->get_camera()->y,
                                         this->player->get_camera()->z));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
        this->skybox.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

Game::~Game() {
    printf("Closing game\n");

    this->world->saveWorld();

    glfwTerminate();
    glfwSetWindowShouldClose(window, true);
}
