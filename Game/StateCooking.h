#pragma once

#include "GameState.h"
#include "GameContext.h"
#include "GameModel.h"
#include "Burger.h"

class StateCooking : public GameState
{
    GameBurger burger;
    GameModel stove;
    ProgressBar progress_ui;
    float progress = 0.0f;

	// Inherited via GameState
	void Started(GameContext& context) override;
	void Ended(GameContext& context) override;
	GameContext::PossibleStates Update(GameContext& context, float dt) override;
};


void StateCooking::Ended(GameContext& context)
{
    context.remove_from_render(&burger);
    context.remove_from_render(&stove);
    context.remove_from_render(&progress_ui);
}

GameContext::PossibleStates StateCooking::Update(GameContext& context, float dt)
{
    if (glfwGetKey(context.window, GLFW_KEY_W) == GLFW_PRESS) {
        burger.position.z -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_S) == GLFW_PRESS) {
        burger.position.z += 0.1f;
    }
    if (glfwGetKey(context.window, GLFW_KEY_A) == GLFW_PRESS) {
        burger.position.x -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_D) == GLFW_PRESS) {
        burger.position.x += 0.1f;
    }
    if (glfwGetKey(context.window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        burger.position.y -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        burger.position.y += 0.1f;
    }
    //Check collision
    if (   burger.position.x - burger.scale.x > stove.position.x - stove.scale.x
        && burger.position.x + burger.scale.x < stove.position.x + stove.scale.x
        && burger.position.y > stove.position.y + stove.scale.y
        && burger.position.y < stove.position.y + stove.scale.y * 1.25
        && burger.position.z - burger.scale.z > stove.position.z - stove.scale.z
        && burger.position.z + burger.scale.z < stove.position.z + stove.scale.z)
        progress += 0.003;


    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;
    if (progress >= 1.0f) return GameContext::PossibleStates::Assembling;

    burger.progress = progress;
    progress_ui.progress = progress;

    return GameContext::PossibleStates::None;
};

void StateCooking::Started(GameContext& context)
{

    glfwSetInputMode(context.window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    context.camera.isMovable = true;

    burger.LoadModel("res/burek.obj");
    burger.position.y = 1;
    context.to_render.push_back(&burger);

    progress_ui.position = glm::vec2{ 740, 50 };
    progress_ui.size = glm::vec2{ 512, 64 };
    progress_ui.texture = loadUITexture("res/texture/prog.png");
    progress_ui.fillTexture = loadUITexture("res/texture/fill.png");
    progress_ui.progress = 0.64f;
    context.to_render_ui.push_back(&progress_ui);

    stove.LoadModel("res/stove.obj");
    stove.position.y = -5;
    stove.scale = glm::vec3{ 2.0, 2.0, 2.0 };
    context.to_render.push_back(&stove);

    int w, h, channels;
    unsigned char* data = stbi_load("res/texture/spatula.png", &w, &h, &channels, 4);

    GLFWimage image;
    image.width = w;
    image.height = h;
    image.pixels = data;

    GLFWcursor* myCursor = glfwCreateCursor(&image, 10, 10);
    glfwSetCursor(context.window, myCursor);

    stbi_image_free(data);
}
