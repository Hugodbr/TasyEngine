#include "tasy_engine.hpp"
#include <tasy_error.hpp>

namespace tasy{
    void engine::init(){
        engine_rendering.init_ogre();
        engine_audio.init();
        engine_input.init_input();
        node_component_id = register_component();
        //LOAD GAME
        game_plugin = LoadLibraryA("game_plugin");
        if(game_plugin==NULL){
            //TODO: ensure game plugin is loaded
            //debugbreak_fail_message("A game plugin could not be loaded");
        }else{
            init_game = (game_function*)GetProcAddress(game_plugin, "init_game");
            update_game = (game_function*)GetProcAddress(game_plugin, "update_game");
            end_game = (game_function*)GetProcAddress(game_plugin, "end_game");
            fixed_update_game = (game_function*)GetProcAddress(game_plugin, "fixed_update_game");
        }
        if(init_game) 
        {   
            //TODO: I think we must initialize here the game context and bind all the functions. 
            /*
             * Something like:
              gameContext.get_key = [](tasy::input::Key key){ return engine_input.get_key(key); };
              ?? but im not sure how to get access to the gameContext
             */


            init_game();
        }
    }
    bool engine::update(){
        //ENGINE
        engine_input.update_input();

        //GAME
        if(update_game) update_game();
        //TODO: Call fixed update the amount of times needed each frame

        //If either ogre or the game demands the close, or the number of scenes on the stack is zero end the game
        game_should_continue = game_should_continue && !engine_input.input_requested_close && engine_rendering.update() && engine_rendering.get_scene_stack_size()>0;
        return game_should_continue;
    }
    void engine::cleanup(){
        //GAME
        if(end_game) end_game();
        
        //ENGINE
        const BOOL freed = FreeLibrary(game_plugin);
        if(!freed){
            //TODO: ensure game plugin is unloaded
            //debugbreak_fail_message("Failed to free game_plugin.dll\n");
        }
        SDL_Quit();
        engine_rendering.end_ogre();
        engine_audio.close();
    }
    scene engine::get_active_scene(){
        return scene(engine_rendering.get_scene_stack_size()-1); 
    }
    void engine::ecs_to_rendering_data_pass(){
    }
    tasy::entity engine::create_entity(){
        tasy::entity new_entity = engine_world.allocate_entity();
        engine_world.register_entity(new_entity);
        return engine_world.get_registered_entity(new_entity).raw();
    }
    void engine::erase_entity(tasy::entity entity_id){
        engine_world.unregister_entity(entity_id);
        engine_world.free_entity(entity_id);
    }

    tasy::component engine::register_component(){
        tasy::component new_component = engine_world.allocate_component();
        engine_world.register_component(new_component);
        return engine_world.get_registered_component(new_component).raw();
    }
    void engine::unregister_component(tasy::component cmp_id){
        bool entities_with_this_component_is_zero = engine_world.storages.at(cmp_id).size() == 0; 
        debugbreak_fail_unless(entities_with_this_component_is_zero, "There's still entities with this component attach, but unregister component was called");
        engine_world.unregister_component(cmp_id);
    }

    scene engine::create_and_push_scene(){
        scene new_scene_id = engine_rendering.push_back_scene();
        return new_scene_id;
    }
    scene engine::pop_scene(){
        scene new_scene_id = engine_rendering.pop_back_scene();
        return new_scene_id;
    }
    void engine::demand_exit(){
        game_should_continue = false;
    }
}