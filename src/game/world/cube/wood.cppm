export module game:world.cube.wood;
import :world.cube;

export class Wood : public Cube {
public:
    Wood() {
        type = CubeType::wood;
        transparent = false;
    }

    void update() override {}
};
