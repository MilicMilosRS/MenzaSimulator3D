#pragma once

#include "../model.hpp"

class GameModel {
public:
	Model* model=NULL;
	glm::vec3 position{0.0f, 0.0f, 0.0f};
	glm::vec3 scale{ 1.0f, 1.0f, 1.0f };
	glm::vec3 color{ 1.0f, 1.0f, 1.0f};

	void Draw(Shader& s) {
		model->Draw(s);
	}

	glm::mat4 getTransform() {
		glm::mat4 t = glm::mat4(1.0f);
		t = glm::translate(t, position);
		t = glm::scale(t, scale);
		return t;
	}

	void LoadModel(string const& path, bool gamma = false) {
		if (model)
			delete model;
		model = new Model(path, gamma);
	}

	virtual void Update(double dt) {};

	~GameModel() {
		if (model)
			delete model;
	}
};