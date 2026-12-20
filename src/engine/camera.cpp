module;

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

module engine;

Camera::Camera() {
    this->speed = 0.35f/200.0f;
    this->camRotX = 0;
    this->camRotY = 0;
}

void Camera::moveCoords(int xpos, int ypos) {
    this->camRotY -= ypos*this->speed;
    this->camRotX -= xpos*this->speed;

    if (this->camRotY <= -glm::half_pi<float>())
        this->camRotY = -glm::half_pi<float>() + this->correction;

    if (this->camRotY >= glm::half_pi<float>())
        this->camRotY = glm::half_pi<float>() - this->correction;
}

void Camera::move(float dx, float dy, float dz) {
    this->x += dx;
    this->y += dy;
    this->z += dz;
}

glm::mat4 Camera::getViewMatrix() {
    return glm::lookAt(
        glm::vec3(this->x, this->y, this->z), 
        glm::vec3(this->x - cos(this->camRotX)*cos(this->camRotY), 
        this->y + sin(this->camRotY), 
        this->z + sin(this->camRotX)*cos(this->camRotY)), 
        glm::vec3(0,1,0)
    );
}

float Camera::getRotX() {
    return this->camRotX;
}

float Camera::getRotY() {
    return this->camRotY;
}

void Camera::setRotation(int x, int y) {
    this->camRotX = x;
    this->camRotY = y;
}

void Camera::setPos(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}
