#ifndef TASY_BUTTON
#define TASY_BUTTON

#include <hamilton/tasy_vec.hpp>
#include "tasy_image2d.hpp"

namespace tasy{
    struct button{

        //Visual part
        image2d image;

        //States 
        enum ButtonState
        {
            Idle = 0,       //Out of button
            Hovered = 1,    //In button, but not pressed
            Pressed = 2     //In button, and pressed
        };

        char idle_texture[32];
        char hover_texture[32];
        char pressed_texture[32];
        
        //Current state
        ButtonState state = ButtonState::Idle; 

        //If it was clicked or not on this frame (First frame of state pressed = true)
        //This can be used to send events. If clicked we do... x (change a scene, for example)
        bool clicked = false;
    };
}

/*  Pseudo how to create
* 
    //Create and register entity
    tasy::entity e = world.allocate_entity();
    world.register_entity(e);
    e = world.get_registered_entity(e).raw();

    //Create button and its properties
    tasy::button button{};

    button.image.position = {0.4f, 0.4f};
    button.image.scale = {0.2f, 0.1f};

    button.idle_texture = "btn_idle";
    button.hover_texture = "btn_hover";
    button.pressed_texture = "btn_pressed";

    //Insert in the entity
    world.insert<tasy::button>(button_component, e, button);

    QUERY TO CHECK 

    auto buttons = world.iter<tasy::button&>(button_component);

    for (auto [entity, btn] : buttons)
    {
    if (button.clicked)
    {
        printf("Button pressed!\n");
    }
    }

    In Init:

    // ---- BUTTON EXAMPLE ----

    tasy::world world;
    tasy::input input;
    tasy::rendering_system rendering;

    rendering.init(world, window->getWidth(), window->getHeight());

    // Creamos un boton
    tasy::entity buttonEntity = world.allocate_entity();
    world.register_entity(buttonEntity);
    buttonEntity = world.get_registered_entity(buttonEntity).raw();

    tasy::button buttonComponent{};
    buttonComponent.image.position = { 0.2f, 0.2f };
    buttonComponent.image.scale = { 0.2f, 0.1f };

    // Asignamos las texturas a los diferentes estados
    strcpy(buttonComponent.idle_texture, "button_idle.png");
    strcpy(buttonComponent.hover_texture, "button_hover.png");
    strcpy(buttonComponent.pressed_texture, "button_pressed.png");

    // Insertamos el boton en la entidad
    world.insert<tasy::button>(rendering.getButtonComponent(), buttonEntity, buttonComponent);

     // ---- !BUTTON EXAMPLE ----


    // MAIN LOOP
    // Actualizar input (mouse, teclado, etc.)
    input.update();

    // Actualizar rendering 
    rendering.update(world, input);

    // Renderizar un frame
    root.renderOneFrame();

    // Comprobar clicks en botones con los querys
    auto buttons = world.iter<tasy::button&>(rendering.getButtonComponent());
    for (auto [entity, button] : buttons)
    {
        if (button.clicked)
        {
            std::cout << "Botón pulsado!\n";
        }
    }



*/

#endif