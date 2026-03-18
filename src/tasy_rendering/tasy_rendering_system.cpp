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
