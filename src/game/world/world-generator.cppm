export module game:world.generator;

import std;
import engine;
import :chunk;
import :player;
import :world;

export class World;

export struct WorldGenerator {
    static void genChunkTerrain(std::shared_ptr<Chunk> chunk);

    static void genChunksAroundPoint(ChunkMap *chunks,
                                     int *chunkCount,
                                     int size,
                                     std::weak_ptr<World> w,
                                     Position<int> origin,
                                     int threadNumber,
                                     int threadCount);

    static void genVAOs(ChunkMap *chunks,
                        int threadNumber,
                        int threadCount);

    static void worldUpdate(std::stop_token stop,
                            std::weak_ptr<World> world,
                            std::shared_ptr<Player> player);
};
