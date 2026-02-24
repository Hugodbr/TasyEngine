#include "tasy_engine.hpp"
#include <tasy_error.hpp>
#include <tasy_input.hpp>

namespace tasy{
    void Engine::init(){
        engine_rendering.init_ogre();
        engine_audio.init();
        init_input();
    }
    bool Engine::update(){
        update_input();
        //If either ogre demands the close or the number of scenes on the stack is zero end the game
        return engine_rendering.update() && engine_rendering.get_scene_stack_size()>0;
    }
    void Engine::cleanup(){
        engine_rendering.end_ogre();
        engine_audio.close();
    }
    void Engine::ecs_to_rendering_data_pass(){

    }
    tasy::entity Engine::create_entity(){
        tasy::entity new_entity = engine_world.allocate_entity();
        engine_world.register_entity(new_entity);
        return new_entity;
    }
    void Engine::erase_entity(tasy::entity entity_id){
        engine_world.unregister_entity(entity_id);
        engine_world.free_entity(entity_id);
    }

    tasy::component Engine::register_component(){
        tasy::component new_cmp = engine_world.allocate_component();
        engine_world.register_component(new_cmp);
        return new_cmp;
    }
    void Engine::unregister_component(tasy::component cmp_id){
        bool entities_with_this_component_is_zero = engine_world.storages.at(cmp_id).components.size() == 0; 
        debugbreak_fail_unless(entities_with_this_component_is_zero, "There's still entities with this component attach, but unregister component was called");
        engine_world.unregister_component(cmp_id);
    }

    scene Engine::create_and_push_scene(){
        scene new_scene_id = engine_rendering.push_back_scene();
        unimplemented_fail("change current active scene to the one just pushed");
        return new_scene_id;
    }
    scene Engine::pop_scene(){
        scene new_scene_id = engine_rendering.pop_back_scene();
        if(new_scene_id == uint8_t(~0)){
            //There is no scene to assign as main scene, because there is no scenes in the scene stack
            unimplemented_fail("Tell the engine there is no active scene");
        }else{
            unimplemented_fail("change current active scene to the one behind the one just popped");
        }
        return new_scene_id;
    }
}