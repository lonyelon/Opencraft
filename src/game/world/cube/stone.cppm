export module game:world.cube.stone;
import :world.cube;

export class Stone : public Cube {
public:
    Stone() {
        type = CubeType::stone;
        transparent = false;
    }

    void update() override {}
};
