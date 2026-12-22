module;
#include <noise/noise.h>
#include <math.h>

export module game:world;

import std;
import engine;
import :chunk;
import :world.cube;

export typedef std::map<Position<int>, std::shared_ptr<Chunk>> ChunkMap;

export class World : public std::enable_shared_from_this<World> {
private:
    std::string name;

    int seed;
    int size;
    int chunkCount;
    bool updateWorld;

    ChunkMap chunks;
    std::vector<std::shared_ptr<Chunk>> drawQueue;
    std::unique_ptr<std::thread> genThread;
public:
    std::mutex chunkMutex, drawMutex;

    noise::module::Perlin terrainNoise;
    noise::module::Perlin caveNoise;
    noise::module::Perlin sandNoise;

    World(std::string name, int seed);

    void genChunks();

    void genChunkAt(bool draw, int x, int y, int z);

    void setSize(const int size);

    void setCube(std::shared_ptr<Cube> c, Position<int> pos);

    std::shared_ptr<Cube> get_cube(Position<int> pos) const;
    std::shared_ptr<Cube> get_cube(std::weak_ptr<Chunk> c,
                                   Position<int> pos) const;

    std::shared_ptr<Cube> get_cube(Position<float> position) const {
        return this->get_cube(Position<int>((int) round(position.x*Cube::size_reduction),
                                            (int) round(position.y*Cube::size_reduction),
                                            (int) round(position.z*Cube::size_reduction)));
    };

    void setSeed(int seed);

    int getSeed() const;

    int getChunkCount() const;

    ChunkMap getChunks() const;

    std::shared_ptr<Chunk> getChunk(int x, int y, int z) const;

    void deleteChunk(std::shared_ptr<Chunk> c);

    bool isWorldUpdating() const;

    void addChunkToQueue(std::shared_ptr<Chunk> c);

    void draw();

    std::string getName();

    void saveWorld();

    ~World(); // Free memory
};
