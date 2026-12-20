export module game:world.cube.grassy_dirt;
import :world.cube;

export class GrassyDirt : public Cube {
public:
    GrassyDirt() {
        type = CubeType::grassyDirt;
        transparent = false;
    }

    void update() override;
};
