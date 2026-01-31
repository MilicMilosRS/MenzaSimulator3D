#pragma once

#include"GameState.h"
#include"GameContext.h"
#include"StateStart.h"
#include"StateCooking.h"
#include"StateFinish.h"
#include"StateAssembling.h"
#include<memory>

class StateMachine
{
	GameContext& context;
private:
	std::unique_ptr<GameState> current_state = nullptr;
public:
	StateMachine(GameContext& ctx);

	void ChangeState(std::unique_ptr<GameState> state);
	void Update(float dt);
};

void StateMachine::Update(float dt)
{
	if (current_state == nullptr)
		return;

	GameContext::PossibleStates res = current_state->Update(context, dt);
	switch (res) {
	case GameContext::PossibleStates::None:
		break;
	case GameContext::PossibleStates::Start:
		ChangeState(std::make_unique<StateStart>());
		break;
	case GameContext::PossibleStates::Cooking:
		ChangeState(std::make_unique<StateCooking>());
		break;
	case GameContext::PossibleStates::Assembling:
		ChangeState(std::make_unique<StateAssembling>());
		break;
	case GameContext::PossibleStates::Finished:
		ChangeState(std::make_unique<StateFinish>());
		break;
	}
}

void StateMachine::ChangeState(std::unique_ptr<GameState> state)
{
	if (current_state)
		current_state->Ended(context);
	current_state = std::move(state);
	current_state->Started(context);
}

StateMachine::StateMachine(GameContext& ctx) : context(ctx)
{
}
