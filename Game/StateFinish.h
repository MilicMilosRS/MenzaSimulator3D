#pragma once

#include"GameState.h"
#include"StateMachine.h"
#include"UIRenderer.h"
#include"Texture.h"

class StateFinish : public GameState {
private:
	GLFWcursor* myCursor;
	UIElement btn_order;
public:
	StateFinish() {};

	// Inherited via GameState
	void Started(GameContext& context) override;
	void Ended(GameContext& context) override;
	GameContext::PossibleStates Update(GameContext& context, float dt) override;

};

GameContext::PossibleStates StateFinish::Update(GameContext& context, float dt)
{
	return GameContext::PossibleStates::None;
}

void StateFinish::Ended(GameContext& context)
{
}

void StateFinish::Started(GameContext& context)
{
	this->btn_order.position = glm::vec2{ 960, 500 };
	this->btn_order.size = glm::vec2{ 512, 240 };
	this->btn_order.texture = loadUITexture("res/texture/btn_finish.png");
	this->btn_order.color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

	context.to_render_ui.push_back(&btn_order);
	context.camera.isMovable = false;

	glfwSetInputMode(context.window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

}