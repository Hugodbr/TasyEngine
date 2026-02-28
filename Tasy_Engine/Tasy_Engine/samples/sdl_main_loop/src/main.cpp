#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

#include "../../../src/input/tasy_input.hpp"

int main(void) {

    tasy::input input;

    input.init_input();
    std::cout << "Hello, World! A SDL Window was opened.\n";

    //Change to game loop conditions
    while (true)
    {
        input.update_input();

        if (input.get_key(input.A))
        {
            std::cout << "Holding A\n";
        }

        if (input.get_key_down(input.S))
        {
            std::cout << "Pressed S\n";
        }

        if (input.get_key_up(input.D))
        {
            std::cout << "Released D\n";
        }

        if (input.get_mouse(0))
        {
            std::cout << "Holding Mouse Left Click\n";
        }

        if (input.get_mouse_down(1))
        {
            std::cout << "Pressed Mouse Scroll Click\n";
        }

        if (input.get_mouse_up(2))
        {
            std::cout << "Released Mouse Right Click\n";
        }

        /*
        tasy::Vector2 mouse = input.get_mouse_position();

        std::cout << "Mouse Position: "
                  << mouse.x << ", "
                  << mouse.y << "\n";


        tasy::Vector2 delta = input.get_mouse_delta();

        std::cout << "Mouse Delta: "
                  << delta.x << ", "
                  << delta.y << "\n";
        */
        
    }

    return 0;
}