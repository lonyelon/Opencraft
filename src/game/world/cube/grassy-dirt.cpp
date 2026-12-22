module game;
import engine;
import std;

void GrassyDirt::update() {
    if (auto chunk = this->chunk.lock())
        if (auto world = chunk->getWorld().lock())
            if (!world->get_cube(this->position + Position<int>(0, 1, 0))->isTransparent())
                chunk->setCube(std::make_shared<Dirt>(), this->position);
};
