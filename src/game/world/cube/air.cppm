export module game:world.cube.air;
import :world.cube;

export class Air : public Cube {
public:
    Air() {
        type = CubeType::air;
        transparent = true;
    }

    void update() override {}
};
