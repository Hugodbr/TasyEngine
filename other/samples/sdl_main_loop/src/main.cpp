#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>

#include <tasy_input.hpp>

int main(void) {

    tasy::init_input();
    std::cout << "Hello, World!\n";

    while (true)
    {
        tasy::update_input();

        if (tasy::get_key(tasy::Key::A))
        {
            std::cout << "Holding A\n";
        }

        if (tasy::get_key_down(tasy::Key::S))
        {
            std::cout << "Pressed S\n";
        }

        if (tasy::get_key_up(tasy::Key::D))
        {
            std::cout << "Released D\n";
        }

        if (tasy::get_mouse(0))
        {
            std::cout << "Holding Mouse Left Click\n";
        }

        if (tasy::get_mouse_down(1))
        {
            std::cout << "Pressed Mouse Scroll Click\n";
        }

        if (tasy::get_mouse_up(2))
        {
            std::cout << "Released Mouse Right Click\n";
        }

        /*
        tasy::Vector2 mouse = tasy::get_mouse_position();

        std::cout << "Mouse Position: "
                  << mouse.x << ", "
                  << mouse.y << "\n";


        tasy::Vector2 delta = tasy::get_mouse_delta();

        std::cout << "Mouse Delta: "
                  << delta.x << ", "
                  << delta.y << "\n";
        */
    }

    //std::this_thread::sleep_for(std::chrono::seconds{5});


    return 0;
}