#pragma once

#include"GameContext.h"

class GameState {
public:
	virtual void Started(GameContext& context) = 0;
	virtual void Ended(GameContext& context) = 0;
	virtual GameContext::PossibleStates Update(GameContext& context, float dt) = 0;
	virtual ~GameState() {};
};