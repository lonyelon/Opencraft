module game;
import std;
import engine;

void Cube::setPos(Position<int> p) {
    this->position = p;
}

void Cube::setType(CubeType t) {
    this->type = t;
}

CubeType Cube::getType() const {
    return this->type;
}

void Cube::getVertex(std::vector<float> *v, std::vector<int> *i) const {
    const int texFileSize = 16,
              texFileSizeX = 6;

    std::vector<float> vertex;
    std::vector<int> textureCoords;

    switch (this->type) {
        case CubeType::grass:
            vertex = game->grassModel->getVertex();
            textureCoords = game->grassModel->getTextureCoords();
            break;
        case CubeType::water:
            vertex = game->fluidModel->getVertex();
            textureCoords = game->fluidModel->getTextureCoords();
            break;
        default:
            vertex = game->cubeModel->getVertex();
            textureCoords = game->cubeModel->getTextureCoords();
    }

    for (std::size_t k = 0; k < vertex.size(); k += 3) {
        if (this->type != CubeType::grass
            && ((k >= 0 * 3 && k < 6 * 3 && (this->sides & (1u << 4)) == 0)
                || (k >= 6 * 3 && k < 12 * 3 && (this->sides & (1u << 0)) == 0)
                || (k >= 12 * 3 && k < 18 * 3 && (this->sides & (1u << 2)) == 0)
                || (k >= 18 * 3 && k < 24 * 3 && (this->sides & (1u << 3)) == 0)
                || (k >= 24 * 3 && k < 30 * 3 && (this->sides & (1u << 1)) == 0)
                || (k >= 30 * 3 && k < 36 * 3 && (this->sides & (1u << 5)) == 0)))
            continue;

        v->push_back((vertex[k + 0] + this->position.x)/Cube::size_reduction);
        v->push_back((vertex[k + 1] + this->position.y)/Cube::size_reduction);
        v->push_back((vertex[k + 2] + this->position.z)/Cube::size_reduction);

        float texCoordX = textureCoords[2 * (k / 3)],
              texCoordY = textureCoords[2 * (k / 3) + 1];
        v->push_back(texCoordX / (float) texFileSizeX);
        v->push_back(texCoordY / (float) texFileSize + (this->getType() - 1) / (float) texFileSize);
    }

    for (std::size_t k = 0; k < vertex.size() / 3; k++) {
        if (this->type != CubeType::grass
            && ((k >= 0 && k < 6 && (this->sides & (1u << 4)) == 0)
                || (k >= 6 && k < 12 && (this->sides & (1u << 0)) == 0)
                || (k >= 12 && k < 18 && (this->sides & (1u << 2)) == 0)
                || (k >= 18 && k < 24 && (this->sides & (1u << 3)) == 0)
                || (k >= 24 && k < 30 && (this->sides & (1u << 1)) == 0)
                || (k >= 30 && k < 36 && (this->sides & (1u << 5)) == 0)))
            continue;
        i->push_back(i->size() != 0 ? (*i)[i->size() - 1] + 1 : 0);
    }
}

Position<int> Cube::getPos() const {
    return this->position;
}

Cube::~Cube() {

}
