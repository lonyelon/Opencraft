export module game:world.cube.grass;
import :world.cube;

export class Grass : public Cube {
public:
    Grass() {
        type = CubeType::grass;
        transparent = false;
    }

    void update() override {}
};
