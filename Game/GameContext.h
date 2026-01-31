#pragma once

#include<GL/glew.h>
#include"GLFW/glfw3.h"
#include<vector>
#include<memory>
#include "GameModel.h"
#include"UIRenderer.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Camera.h"

class GameContext
{
private:
public:
	enum class PossibleStates {
		None, Start, Cooking, Assembling, Finished
	};
	GLFWwindow* window = nullptr;

	glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1920.0f / 1080.0f, 0.1f, 100.0f);
	Camera camera;

	std::vector<GameModel*> to_render;
	std::vector<UIElement*> to_render_ui;

	bool lightOn = false;

	void remove_from_render(void* obj) {
		to_render_ui.erase(std::remove(to_render_ui.begin(), to_render_ui.end(), obj), to_render_ui.end());
		to_render.erase(std::remove(to_render.begin(), to_render.end(), obj), to_render.end());
	}
};

