#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <GL/glew.h>
#include "../shader.hpp"
#include "Texture.h"

class UIRenderer;

struct UIElement
{
    glm::vec2 position;
    glm::vec2 size;
    GLuint texture;
    glm::vec4 color = glm::vec4(1.0f);

    virtual void update(double dt) {}
    virtual void draw(UIRenderer& ui);

    virtual ~UIElement() = default;
};

class UIRenderer
{
public:
    GLuint VAO, VBO;
    Shader shader;
    glm::mat4 projection;

    UIRenderer(int screenW, int screenH)
        : shader("ui.vert", "ui.frag")
    {
        projection = glm::ortho(
            0.0f, (float)screenW,
            (float)screenH, 0.0f,
            -1.0f, 1.0f
        );

        initQuad();

        shader.use();
        shader.setInt("tex", 0);
        shader.setMat4("projection", projection);
    }

    void draw(const UIElement& e)
    {
        shader.use();

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(e.position, 0.0f));
        model = glm::scale(model, glm::vec3(e.size, 1.0f));

        shader.setMat4("model", model);
        shader.setVec4("color", e.color);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, e.texture);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

private:
    void initQuad()
    {
        float vertices[] = {
            // pos   uv
            0, 1,   0, 1,
            1, 0,   1, 0,
            0, 0,   0, 0,

            0, 1,   0, 1,
            1, 1,   1, 1,
            1, 0,   1, 0
        };

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }
};


void UIElement::draw(UIRenderer& ui) {
    ui.draw(*this);
}

struct ProgressBar : UIElement
{
    float progress = 0.0f;
    GLuint fillTexture;

    void draw(UIRenderer& ui) override
    {
        if (fillTexture)
        {
            UIElement fill;
            fill.position = position;
            fill.size = glm::vec2(size.x * progress, size.y);
            fill.texture = fillTexture;
            fill.color = glm::vec4(1.0f);
            ui.draw(fill);
        }
        
        UIElement::draw(ui);
    }
};