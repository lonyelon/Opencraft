module game;
import engine;
import std;

void GrassyDirt::update() {
    if (!this->chunk->getWorld()->get_cube(this->position + Position<int>(0, 1, 0))->isTransparent()) {
        this->chunk->setCube(std::make_shared<Dirt>(), this->position);
    }
};
