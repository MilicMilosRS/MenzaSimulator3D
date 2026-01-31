#include <iostream>
#include "Game/Game.h"
#include<thread>

int main()
{
    Game game;

    double lastTime = glfwGetTime();
    while (!game.WindowShouldClose())
    {
        double now = glfwGetTime();
        double delta = now - lastTime;


        if (delta >= TARGET_FRAME_TIME) {
            lastTime = now;
            game.Update(delta);
            game.Render();
        }
        else {
            double remaining = TARGET_FRAME_TIME - delta;
            std::this_thread::sleep_for(std::chrono::duration<double>(remaining));
        }
    }

    glfwTerminate();
    return 0;
}