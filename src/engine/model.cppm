export module engine:model;

import std;

export class Model {
private:
    std::vector<float> vertex;
    std::vector<int> textureCoords;
    unsigned int vao = 0;

public:
    Model() = default;
    Model(std::string path);

    void setVertex(std::vector<float> vertex);

    void setTextureCoords(std::vector<int> textureCoords);

    std::vector<float> getVertex();

    std::vector<int> getTextureCoords();

    int genVao();

    int getVao();

    void draw();

    ~Model();
};
