module;

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

export module engine:camera;
import :position;

export class Camera {
private:
    float speed;
    float camRotX;
    float camRotY;

    float correction = 0.01f;
public:
    float x, y, z;

    Camera();

    void moveCoords( int xpos, int ypos );
    void move(float x, float y, float z);

    glm::mat4 getViewMatrix();

    float getRotX();

    float getRotY();

    void setRotation(int x, int y);

    void setPos(float x, float y, float z);

    Position<float> getPosition() { return Position<float>(x, y, z); } 
};
