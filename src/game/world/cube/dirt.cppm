export module game:world.cube.dirt;
import :world.cube;

export class Dirt : public Cube {
public:
    Dirt() {
        type = CubeType::dirt;
        transparent = false;
    }

    void update() override {}
};
