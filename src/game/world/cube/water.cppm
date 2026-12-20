export module game:world.cube.water;
import :world.cube;

export class Water : public Cube {
public:
    Water() {
        type = CubeType::water;
        transparent = true;
    }

    void update() override {}
};
