export module game:chunk;

import std;
import engine;
import :world.object;
import :world.cube;

#define CHUNK_SIZE 32

export class World;

export class Chunk : public WorldObject,
                     public std::enable_shared_from_this<Chunk> {
private:
    std::weak_ptr<World> world;
    std::unique_ptr<Model> chunkModel = nullptr;

    std::array<std::shared_ptr<Cube>, CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE> cubes;
    std::vector<std::shared_ptr<Cube>> renderedCubes;
    bool updated = false;

public:
    bool generated = false;
    std::mutex mutex;
    
    static const int W = CHUNK_SIZE, H = CHUNK_SIZE, Z = CHUNK_SIZE;

    Chunk(std::shared_ptr<World> world, Position<int> position)
        : world(world), WorldObject(position) {}

    std::shared_ptr<Cube> getCube(Position<int> pos);

    void setCube(std::shared_ptr<Cube> c, Position<int> pos) {
        this->setCube(c, pos, true);
    }
    void setCube(std::shared_ptr<Cube> c, Position<int> pos, bool lockMutex);

    std::array<std::shared_ptr<Cube>, Chunk::W * Chunk::H * Chunk::Z> getCubes() const;

    bool isCubeCovered(int x, int y, int z);

    void getCubeVisibleSides(int x, int y, int z);

    bool isGenerated() const { return this->generated; };

    void genVao();

    void getVisibleCubes();

    void updateModel();

    int getCubeCount() { return this->renderedCubes.size(); };

    int getX() const { return this->position.x; };

    int getY() const { return this->position.y; };

    int getZ() const { return this->position.z; };

    void save();

    void load();

    void draw();

    std::weak_ptr<World> getWorld();

    void setUpdated(bool update) { this->updated = update; };

    bool isDrawn() const {
        return this->chunkModel != nullptr && this->chunkModel->getVao() != 0;
    }

    int isUpdated() const { return this->updated; };

    void update() {};

    std::vector<char> toBytes() const;

    ~Chunk();
};
