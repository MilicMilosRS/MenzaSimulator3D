#pragma once

#include"GameContext.h"
#include"memory"
#include"../shader.hpp"
#include"StateMachine.h"
#include"StateStart.h"
#include"UIRenderer.h"


const double TARGET_FRAME_TIME = 1.0 / 75.0;

class Game
{
private:
	GameContext context;
	StateMachine state_machine;
    Shader* shader3d;
    UIRenderer* ui_renderer;
    float light_cooldown = 0.0f;

public:
	Game();
	~Game();

	void Update(float df);
	void Render();
	bool WindowShouldClose() const;
};

Game::Game() : context(), state_machine(context)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Formiranje prozora za prikaz sa datim dimenzijama i naslovom
    context.window = glfwCreateWindow(1920, 1080, "Studentska menza simulator", glfwGetPrimaryMonitor(), NULL);
    //context.window = glfwCreateWindow(1920, 1080, "Studentska menza simulator", NULL, NULL);
    glfwMakeContextCurrent(context.window);

    // Inicijalizacija GLEW
    glewInit();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    shader3d = new Shader("basic.vert", "basic.frag");
    ui_renderer = new UIRenderer(1920, 1080);

    state_machine.ChangeState(std::make_unique<StateStart>());
    glEnable(GL_DEPTH_TEST);
}

Game::~Game()
{
}

void Game::Update(float df)
{
    state_machine.Update(df);

    if (glfwGetKey(context.window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(context.window, true);

    if (glfwGetKey(context.window, GLFW_KEY_UP) == GLFW_PRESS)
        context.camera.moveVertically(true);
    else if (glfwGetKey(context.window, GLFW_KEY_DOWN) == GLFW_PRESS)
        context.camera.moveVertically(false);


    if (glfwGetKey(context.window, GLFW_KEY_LEFT) == GLFW_PRESS)
        context.camera.moveToSide(false);
    else if (glfwGetKey(context.window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        context.camera.moveToSide(true);

    light_cooldown += df;
    if ((light_cooldown > 0.25f) && (glfwGetKey(context.window, GLFW_KEY_L) == GLFW_PRESS))
    {
        light_cooldown = 0.0f;
        context.lightOn = !context.lightOn;
    }

    //Testiranje dubine
    if (glfwGetKey(context.window, GLFW_KEY_1) == GLFW_PRESS)
    {
        glEnable(GL_DEPTH_TEST); //Ukljucivanje testiranja Z bafera
    }
    if (glfwGetKey(context.window, GLFW_KEY_2) == GLFW_PRESS)
    {
        glDisable(GL_DEPTH_TEST);
    }

    //Odstranjivanje lica (Prethodno smo podesili koje lice uklanjamo sa glCullFace)
    if (glfwGetKey(context.window, GLFW_KEY_3) == GLFW_PRESS)
    {
        glEnable(GL_CULL_FACE);
    }
    if (glfwGetKey(context.window, GLFW_KEY_4) == GLFW_PRESS)
    {
        glDisable(GL_CULL_FACE);
    }


    for (GameModel* gm : context.to_render)
        gm->Update(df);

    context.camera.update(df, context.window);
}

void Game::Render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Bojenje pozadine

    //Draw 3D objects
    shader3d->use();
    shader3d->setVec3("uLightPos", 0, 3, 3);
    shader3d->setVec3("uViewPos", context.camera.position);
    if (context.lightOn) shader3d->setVec3("uLightColor", 1, 1, 1);
    else shader3d->setVec3("uLightColor", 0, 0, 0);
    shader3d->setMat4("uP", context.projection);
    shader3d->setMat4("uV", context.camera.getViewMatrix());
    for (GameModel* m : context.to_render) {
        shader3d->setMat4("uM", m->getTransform());
        shader3d->setVec4("color", glm::vec4{ m->color, 1.0f });
        m->Draw(*shader3d);
    }

    //Draw UI
    ui_renderer->shader.use();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (UIElement* e : context.to_render_ui)
        e->draw(*ui_renderer);

    glfwSwapBuffers(context.window);
    glfwPollEvents();
}

bool Game::WindowShouldClose() const
{
    return glfwWindowShouldClose(context.window);
}
