#pragma once

#include "GameState.h"
#include "GameModel.h"
#include<set>

class StateAssembling : public GameState
{
private:
	enum Ingredient {
		NONE, LOWER_BUN, UPPER_BUN, BURGER, LETTUCE, TOMATO, ONION, PICKLE, MUSTARD, KETCHUP, CHEESE
	};
	Ingredient active_ingredient;
	GameModel* ingredient_obj = nullptr;
    GameModel* last_obj = nullptr;

	GameModel* table = nullptr;
    Model* droplet_model = nullptr;
    Model* pool_model = nullptr;
	std::set<GameModel*> droplets;
	std::set<GameModel*> pools;

	float time_since_drop = 0.0f;

	void SwitchActive(Ingredient symbol, GameModel* object);
public:

	// Inherited via GameState
	void Started(GameContext& context) override;
	void Ended(GameContext& context) override;
	GameContext::PossibleStates Update(GameContext& context, float dt) override;
};

#include "StateAssembling.h"
#include "GameContext.h"
#include <algorithm>

void StateAssembling::SwitchActive(Ingredient symbol, GameModel* object)
{
    active_ingredient = symbol;
    ingredient_obj = object;
}

void StateAssembling::Started(GameContext& context)
{
    table = new GameModel();
    table->LoadModel("res/table.obj");
    table->scale = glm::vec3{ 2.0f, 2.0f, 2.0f };
    table->position.y = -2.0f;
    context.to_render.push_back(table);

    active_ingredient = LOWER_BUN;
    ingredient_obj = new GameModel();
    ingredient_obj->LoadModel("res/lower_bun.obj");
    context.to_render.push_back(ingredient_obj);
    last_obj = table;

    droplet_model = new Model("res/drop.obj", false);
    pool_model = new Model("res/stain.obj", false);
}

void StateAssembling::Ended(GameContext& context)
{
}

GameContext::PossibleStates StateAssembling::Update(GameContext& context, float dt)
{
    if (glfwGetKey(context.window, GLFW_KEY_W) == GLFW_PRESS) {
        ingredient_obj->position.z -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_S) == GLFW_PRESS) {
        ingredient_obj->position.z += 0.1f;
    }
    if (glfwGetKey(context.window, GLFW_KEY_A) == GLFW_PRESS) {
        ingredient_obj->position.x -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_D) == GLFW_PRESS) {
        ingredient_obj->position.x += 0.1f;
    }
    if (glfwGetKey(context.window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        ingredient_obj->position.y -= 0.1f;
    }
    else if (glfwGetKey(context.window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        ingredient_obj->position.y += 0.1f;
    }

    time_since_drop += dt;
    if(time_since_drop > 1.0f)
    if (glfwGetKey(context.window, GLFW_KEY_E) == GLFW_PRESS) {
        if (active_ingredient == KETCHUP || active_ingredient == MUSTARD)
        {
            GameModel* d = new GameModel();
            d->model = droplet_model;
            d->position = ingredient_obj->position;
            d->position.y -= 1.5f;
            
            d->color = (active_ingredient == KETCHUP) ? glm::vec3{ 1.0, 0.0, 0.0 } : glm::vec3{ 240 / 255.0f, 220 / 255.0f, 40 / 255.0f };
            
            droplets.insert(d);
            context.to_render.push_back(d);
            time_since_drop = 0.0f;
        }
    }

    for (auto it = droplets.begin(); it != droplets.end();) {
        GameModel* d = *it;
        
        d->position.y -= 0.15f;

        if (d->position.y < -2.0f
            && d->position.x > table->position.x - table->scale.x
            && d->position.x < table->position.x + table->scale.x
            && d->position.z > table->position.z - table->scale.z
            && d->position.z < table->position.z + table->scale.z)
        {
            it = droplets.erase(it);

            GameModel* pool = new GameModel();
            pool->model = pool_model;
            pool->position = d->position;
            pool->position.y = -1.95;
            pool->scale = glm::vec3{ 0.3f, 0.3f, 0.3f };
            pool->color = (active_ingredient == KETCHUP) ? glm::vec3{ 1.0, 0.0, 0.0 } : glm::vec3{ 240 / 255.0f, 220 / 255.0f, 40 / 255.0f };
            context.to_render.push_back(pool);
            continue;
        }

        if (d->position.x > last_obj->position.x - last_obj->scale.x
            && d->position.x < last_obj->position.x + last_obj->scale.x
            && d->position.z > last_obj->position.z - last_obj->scale.z
            && d->position.z < last_obj->position.z + last_obj->scale.z
            && d->position.y > last_obj->position.y
            && d->position.y < last_obj->position.y + 0.2
            ) {
            it = droplets.erase(it);

            GameModel* pool = new GameModel();
            pool->model = pool_model;
            pool->position = d->position;
            pool->position.y += 0.05;
            pool->scale = glm::vec3{ 0.3f, 0.3f, 0.3f };
            pool->color = d->color;
            context.to_render.push_back(pool);

            GameModel* new_mdl = new GameModel();
            context.to_render.push_back(new_mdl);

            if (active_ingredient == KETCHUP) {
                new_mdl->LoadModel("res/senf.obj");
                context.remove_from_render(ingredient_obj);
                SwitchActive(MUSTARD, new_mdl);
                continue;
            }
            if (active_ingredient == MUSTARD) {
                new_mdl->LoadModel("res/pickles.obj");
                context.remove_from_render(ingredient_obj);
                SwitchActive(PICKLE, new_mdl);
                continue;
            }

            continue;
        }
        it++;
    }


    if (active_ingredient != KETCHUP && active_ingredient != MUSTARD)
    if (ingredient_obj->position.x > last_obj->position.x - last_obj->scale.x
        && ingredient_obj->position.x < last_obj->position.x + last_obj->scale.x
        && ingredient_obj->position.z > last_obj->position.z - last_obj->scale.z
        && ingredient_obj->position.z < last_obj->position.z + last_obj->scale.z
        && ingredient_obj->position.y > last_obj->position.y
        && ingredient_obj->position.y < last_obj->position.y + 0.2
        ) {
        GameModel* new_mdl;
        switch (active_ingredient) {
        case LOWER_BUN:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/burek.obj");
            new_mdl->color = glm::vec3{ 87.0f / 256, 47.0f / 256, 26.0f / 256 };
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(BURGER, new_mdl);
            break;
        case BURGER:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/kecap.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(KETCHUP, new_mdl);
            break;
        case PICKLE:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/onion.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(ONION, new_mdl);
            break;
        case ONION:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/lettuce.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(LETTUCE, new_mdl);
            break;
        case LETTUCE:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/cheese.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(CHEESE, new_mdl);
            break;
        case CHEESE:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/tomato.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(TOMATO, new_mdl);
            break;
        case TOMATO:
            new_mdl = new GameModel();
            new_mdl->position.y = 1.0f;
            new_mdl->LoadModel("res/top_bun.obj");
            context.to_render.push_back(new_mdl);
            last_obj = ingredient_obj;
            SwitchActive(UPPER_BUN, new_mdl);
            break;
        case UPPER_BUN:
            return GameContext::PossibleStates::Finished;
            break;
        }
    }

    return GameContext::PossibleStates::None;
}
