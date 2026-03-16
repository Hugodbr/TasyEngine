#include "tasy_rendering_system.hpp"
#include <cstring>

void tasy::rendering_system::init(tasy::world& world, int screen_w, int screen_h)
{
    button_component = world.allocate_component();
    world.register_component(button_component);

    image_component = world.allocate_component();
    world.register_component(image_component);

    button_component = world.get_registered_component(button_component).raw();
    image_component = world.get_registered_component(image_component).raw();

    ui = TasyUI(screen_w, screen_h);
    ui.initUI("GameUI");
}

void tasy::rendering_system::update(tasy::world& world, tasy::input& input)
{
    ui.clearUI();

    // Buttons
    auto buttons = world.iter<tasy::button&>(button_component);

    for (auto [entity, btn] : buttons)
    {
        updateButton(btn, input);
        ui.addImage(btn.image);
    }

    // Images
    auto images = world.iter<tasy::image2d&>(image_component);

    for (auto [entity, img] : images)
    {
        ui.addImage(img);
    }
}

void tasy::rendering_system::updateButton(button& button, tasy::input& input)
{
    auto mouse = input.get_mouse_position();

    //Checks mouse position according to button limits
    float px = button.image.position.x();
    float py = button.image.position.y();

    float w = button.image.scale.x();
    float h = button.image.scale.y();

    bool inside =
        mouse.x >= px &&
        mouse.x <= px + w &&
        mouse.y >= py &&
        mouse.y <= py + h;

    button.clicked = false;

    //Checks state
    if (inside)
    {
        if (input.get_mouse_down(tasy::input::Mouse_L))
        {
            button.state = button::Pressed;
            button.clicked = true;
        }
        else if (input.get_mouse(tasy::input::Mouse_L))
        {
            button.state = button::Pressed;
        }
        else
        {
            button.state = button::Hovered;
        }
    }
    else
    {
        button.state = button::Idle;
    }

    //Asign different textures
    switch (button.state)
    {
    case button::Idle:
        strcpy(button.image.name, button.idle_texture);
        break;

    case button::Hovered:
        strcpy(button.image.name, button.hover_texture);
        break;

    case button::Pressed:
        strcpy(button.image.name, button.pressed_texture);
        break;
    }
}
