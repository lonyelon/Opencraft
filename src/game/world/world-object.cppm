export module game:world.object;
import engine;

export class WorldObject {
public:
    Position<int> position;

    WorldObject() = default;

    explicit WorldObject(Position<int> position) : position(position) {};

    virtual void update() = 0;
};
