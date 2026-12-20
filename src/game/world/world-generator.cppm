export module game:world.generator;

import std;
import engine;
import :chunk;
import :player;

export class World;

export struct WorldGenerator {
    static void genChunkTerrain(Chunk* chunk);

    static void genChunksAroundPoint(std::map<Position<int>, Chunk*>* chunks, int* chunkCount, int size, World *w, Position<int> origin, int threadNumber, int threadCount);

    static void genVAOs(std::map<Position<int>, Chunk*> *chunks, int threadNumber, int threadCount);

    static void worldUpdate(std::shared_ptr<World> world, std::shared_ptr<Player> player);
};
