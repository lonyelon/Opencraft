export module game:player;
import std;

import engine;
import :world.cube;

export class World;

export class Player {
private:
    std::weak_ptr<World> world;
    std::shared_ptr<Camera> camera;
    CubeType selectedCube;
    float vspd;
    float movementSpeed;
    bool can_jump = false;

public:
    Player(std::weak_ptr<World> world);

    void move(float mx, float my, float mz);

    void setSprint(bool sprint);

    std::shared_ptr<Camera> get_camera();

    std::shared_ptr<Cube> getPointer(float *x, float *y, float *z) const;

    std::shared_ptr<Cube> getPointedCube() const;

    bool getPointedPosition(float *x, float *y, float *z) const;

    float getSpeed() { return this->movementSpeed; };

    std::weak_ptr<World> getWorld() { return this->world; };

    void selectCube();

    void breakCube() const;

    void placeCube() const;

    void gravity(float ammount);

    void jump();
};
