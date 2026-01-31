#pragma once

#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "GLFW/glfw3.h"

class Camera
{
public:
    void update(float dt, GLFWwindow* window) {

        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        if (!isMovable) {
            lastX = xpos;
            lastY = ypos;
            return;
        }

        if (firstMouse)
        {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
            return;
        }

        float xoffset = float(xpos - lastX);
        float yoffset = float(lastY - ypos);

        lastX = xpos;
        lastY = ypos;

        xoffset *= sensitivity;
        yoffset *= sensitivity;

        yaw += xoffset;
        pitch += yoffset;

        pitch = glm::clamp(pitch, -89.0f, 89.0f);

        updateVectors();
    }

    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, position + front, up);
    }

    bool isMovable = false;

    glm::vec3 position{ 0,0,10 };

    void moveToSide(bool right) {
        updateVectors();
        glm::vec3 dir = glm::normalize(glm::cross(up, front)) * 0.08f;
        if (right) dir *= -1;
        position += dir;
    }

    void moveVertically(bool up) {
        if (up) position.y += 0.08f;
        else position.y -= 0.08f;
    }

private:
    float yaw = -90.0f;
    float pitch = 0.0f;
    float sensitivity = 0.1f;

    bool firstMouse = true;
    double lastX = 0.0;
    double lastY = 0.0;

    glm::vec3 front{ 0,0,-1 };
    glm::vec3 up{ 0,1,0 };

    void updateVectors() {
        glm::vec3 dir;
        dir.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        dir.y = sin(glm::radians(pitch));
        dir.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        front = glm::normalize(dir);
    }
};