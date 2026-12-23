export module game:world.cube;
export import :world.cube_types;
import :world.object;

import std;
import engine;

export class Chunk;

export class Cube : public WorldObject {
protected:
    std::weak_ptr<Chunk> chunk;
    CubeType type = CubeType::air;

    unsigned int sides = 0;
    Position<int> chunkPos = Position(0, 0, 0);

    bool transparent = true;

public:
    static constexpr float size_reduction = 1.0f;

    Cube() = default;

    Cube(std::weak_ptr<Chunk> chunk, int x, int y, int z)
      : WorldObject(Position(x, y, z)),
        chunk(chunk) {};

    Cube(std::weak_ptr<Chunk> chunk, Position<int> position)
      : WorldObject(position),
        chunk(chunk) {};

    void setPos(Position<int> p);

    void setType(CubeType t);

    void setSides(int s) { this->sides = s; };

    void setChunkPos(Position<int> pos) { this->chunkPos = pos; };

    void setChunk(std::weak_ptr<Chunk> chunk) { this->chunk = chunk; };

    CubeType getType() const;

    int getSides() const { return this->sides; };

    void getVertex(std::vector<float> *v, std::vector<int> *i) const;

    int getX() const { return this->position.x; };
    int getY() const { return this->position.y; };
    int getZ() const { return this->position.z; };

    std::weak_ptr<Chunk> getChunk() const { return this->chunk; };

    bool isTransparent() const { return this->transparent; }

    Position<int> getChunkPos() const { return this->chunkPos; };

    Position<int> getPos() const;

    virtual void update() = 0;

    ~Cube();
};

export std::shared_ptr<Cube> getCubeObj(CubeType type);
