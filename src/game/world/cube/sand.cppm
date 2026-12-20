export module game:world.cube.sand;
import :world.cube;

export class Sand : public Cube {
public:
    Sand() {
        type = CubeType::sand;
        transparent = false;
    }

    void update() override {}
};
