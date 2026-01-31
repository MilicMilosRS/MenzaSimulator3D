#pragma once

#include "GameModel.h"

class GameBurger: public GameModel {
public:
	float progress=0.0f;
	const glm::vec3 pink{ 256.0f / 256, 174.0f / 256, 256.0f/ 256 };
	const glm::vec3 brown{ 87.0f / 256, 47.0f / 256, 26.0f / 256 };

	void Update(double dt) override {
		color = pink + (brown - pink) * progress;
	}
};