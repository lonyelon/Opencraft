export module game:world.cube.lava;
import :world.cube;

export class Lava : public Cube {
public:
    Lava() {
        type = CubeType::lava;
        transparent = true;
    }

    void update() override {}
};
