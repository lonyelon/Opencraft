export module game:world.cube.tree_leaves;
import :world.cube;

export class TreeLeaves : public Cube {
public:
    TreeLeaves() {
        type = CubeType::treeleaves;
        transparent = true;
    }

    void update() override {}
};
