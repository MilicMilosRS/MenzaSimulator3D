#pragma once

#include"GameState.h"
#include"StateMachine.h"
#include"UIRenderer.h"
#include"Texture.h"

class StateStart : public GameState {
private:
	GLFWcursor* myCursor;
	UIElement btn_order;
public:
	StateStart() {};

	// Inherited via GameState
	void Started(GameContext& context) override;
	void Ended(GameContext& context) override;
	GameContext::PossibleStates Update(GameContext& context, float dt) override;

};

GameContext::PossibleStates StateStart::Update(GameContext& context, float dt)
{
	if (glfwGetMouseButton(context.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {

		double mx, my;
		glfwGetCursorPos(context.window, &mx, &my);
		if (mx > btn_order.position.x
			&& mx < btn_order.position.x + btn_order.size.x
			&& my > btn_order.position.y
			&& my < btn_order.position.y + btn_order.size.y)
			return GameContext::PossibleStates::Cooking;

	}
	return GameContext::PossibleStates::None;
}

void StateStart::Ended(GameContext& context)
{
	context.to_render_ui.erase(std::remove(context.to_render_ui.begin(), context.to_render_ui.end(), &btn_order), context.to_render_ui.end());

	glfwDestroyCursor(myCursor);
	glfwSetCursor(context.window, nullptr);
}

void StateStart::Started(GameContext& context)
{
	this->btn_order.position = glm::vec2{ 960, 500 };
	this->btn_order.size = glm::vec2{ 256, 120 };
	this->btn_order.texture = loadUITexture("res/texture/btn_start.png");
	this->btn_order.color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	context.to_render_ui.push_back(&btn_order);

	UIElement* ja = new UIElement();
	ja->position = glm::vec2{ 0, 0 };
	ja->size = glm::vec2{ 260, 202 };
	ja->texture = loadUITexture("res/texture/ja.png");
	context.to_render_ui.push_back(ja);
	

	int w, h, channels;
	unsigned char* data = stbi_load("res/texture/zeton.png", &w, &h, &channels, 4);

	GLFWimage image;
	image.width = w;
	image.height = h;
	image.pixels = data;

	myCursor = glfwCreateCursor(&image, 0, 0);
	glfwSetCursor(context.window, myCursor);

	stbi_image_free(data);
}