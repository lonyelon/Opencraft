module;
#include <glad/glad.h>
#include <stdio.h>

module engine;
import std;

Model::Model(std::string path) {
    path = "./bin/models/" + path;
    FILE *f = fopen(path.c_str(), "r");
    if (f == nullptr)
        throw std::invalid_argument(
            std::format("Could not open file {}", path)
        );

    int size;
    fscanf(f, "V %d", &size);

    std::vector<float> vertex;
    float v0, v1, v2;
    for (int i = 0; i < size; i++) {
        fscanf(f, "%f %f %f", &v0, &v1, &v2);
        vertex.push_back(v0);
        vertex.push_back(v1);
        vertex.push_back(v2);
    }
    this->setVertex(vertex);

    std::vector<int> textureCoords;
    int t0, t1;
    for (int i = 0; i < size; i++) {
        fscanf(f, "%d %d", &t0, &t1);
        textureCoords.push_back(t0);
        textureCoords.push_back(t1);
    }
    this->setTextureCoords(textureCoords);
}

void Model::setVertex(std::vector<float> vertex) {
    this->vertex = vertex;
}

void Model::setTextureCoords(std::vector<int> textureCoords) {
    this->textureCoords = textureCoords;
}


std::vector<float> Model::getVertex() {
    return this->vertex;
}


std::vector<int> Model::getTextureCoords() {
    return this->textureCoords;
}

int Model::genVao() {
    if (this->vao != 0)
        glDeleteVertexArrays(1, &(this->vao));

    unsigned int VBO, EBO;

    float *vertices = &this->vertex[0];
    int *indices = &this->textureCoords[0];

    glGenVertexArrays(1, &this->vao);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(this->vao);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->vertex.size(), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * this->textureCoords.size(), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *) (3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    return this->vao;
}

int Model::getVao() {
    return this->vao;
}

void Model::draw() {
    // TODO I dont know why some chunks get drawn without previously generating VAO
    if (this->vao == 0) {
        this->genVao();
        //return;
    }

    glBindVertexArray(this->vao);
    glDrawElements(GL_TRIANGLES, this->vertex.size() / 3, GL_UNSIGNED_INT, 0);
}

Model::~Model() {
    glDeleteVertexArrays(1, &(this->vao));
}
