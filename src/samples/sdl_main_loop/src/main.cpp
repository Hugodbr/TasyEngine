#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

#include <tasy_input.hpp>

int main(void) {

    tasy::input input;

	// XXX: changed for compilation, assumed to be intended to call `init`, instead of `init_input`.
    //input.init_input();
    input.init();
    std::cout << "Hello, World! A SDL Window was opened.\n";

    //Change to game loop conditions
    while (true)
    {
		// XXX: changed for compilation, assumed to be intended to call `update`, instead of `update_input`.
        //input.update_input();
        input.update();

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

        if (input.get_mouse(tasy::input::Mouse_L))
        {
            std::cout << "Holding Mouse Left Click\n";
        }

        if (input.get_mouse_down(tasy::input::Mouse_M))
        {
            std::cout << "Pressed Mouse Scroll Click\n";
        }

        if (input.get_mouse_up(tasy::input::Mouse_R))
        {
            std::cout << "Released Mouse Right Click\n";
        }

        /*
        tasy::input::screen_position mouse = input.get_mouse_position();

        std::cout << "Mouse Position: "
                  << mouse.x << ", "
                  << mouse.y << "\n";


        tasy::input::screen_position delta = input.get_mouse_delta();

        std::cout << "Mouse Delta: "
                  << delta.x << ", "
                  << delta.y << "\n";
        */
        
    }

    return 0;
}