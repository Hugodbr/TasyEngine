#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <components/tasy_position.hpp>
#include <climits>

namespace tasy{
    void engine::init(){
        engine_rendering.init_ogre();
        engine_audio.init();
        engine_input.init(engine_rendering.window_handler);

		for (int i = 0; i < ENGINE_CMP_COUNT; i++) {
            engine_component_ids[i] = register_component();
        }

        //LOAD GAME
        // FIXME: define these (this conditional logic) in helper module
        game_plugin = LoadLibraryA(
#ifdef NDEBUG
            "game_plugin.dll"
#else
            "game_plugin_d.dll"
#endif
        );
        if(game_plugin==NULL){
            //TODO: ensure game plugin is loaded
            debugbreak_fail_message("A game plugin could not be loaded");
        }else{
            init_game = (game_function*)GetProcAddress(game_plugin, "init_game");
            update_game = (game_function*)GetProcAddress(game_plugin, "update_game");
            end_game = (game_function*)GetProcAddress(game_plugin, "end_game");
            fixed_update_game = (game_function*)GetProcAddress(game_plugin, "fixed_update_game");
        }
        if(init_game) 
        {   
            init_game(this);
        }
    }
    bool engine::update(){
        //ENGINE
        engine_input.update();

        //GAME
        if(update_game) update_game(this);
        //TODO: Call fixed update the amount of times needed each frame

        //If either ogre or the game demands the close, or the number of scenes on the stack is zero end the game
        game_should_continue = game_should_continue && !engine_input.input_requested_close && engine_rendering.update() && engine_rendering.get_scene_stack_size()>0;
        return game_should_continue;
    }
    void engine::cleanup(){
        //GAME
        if(end_game) end_game(this);
        
        //ENGINE
        const BOOL freed = FreeLibrary(game_plugin);
        if(!freed){
            //TODO: ensure game plugin is unloaded
            debugbreak_fail_message("Failed to free game_plugin.dll\n");
        }
		engine_input.cleanup();
        engine_rendering.end_ogre();
        engine_audio.close();
    }
    scene engine::get_active_scene(){
        return scene(engine_rendering.get_scene_stack_size()-1); 
    }
    void engine::ecs_to_rendering_data_pass(){
         auto transforms = engine_world.iter<const tasy::node &, const tasy::position &>(get_engine_cmp_id(NODE_CMP_ID),get_engine_cmp_id(POSITION_CMP_ID));
         for (auto [entity, comp_node, comp_position] : transforms) {
             engine_rendering.set_node_position(comp_position.pos,comp_node.node_id);
             std::cout << "entity: " << entity << " - updated\n";
         }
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
    tasy::component engine::get_engine_cmp_id(engine::engine_cmp_ids cmp_enum_value) {
		return engine_component_ids[cmp_enum_value];
    }

    void engine::create_sound(const std::string& key)
    {
        engine_audio.create_sound(key);
    }

    bool engine::play_sound(const std::string& key, bool loop)
    {
        bool sound_played = engine_audio.play_sound(key, loop);
        return sound_played;
    }

    bool engine::get_key(tasy::input::Key key)
    {
        return engine_input.get_key(key);
    }

    bool engine::get_key_down(tasy::input::Key key)
    {
        return engine_input.get_key_down(key);
    }

    bool engine::get_key_up(tasy::input::Key key)
    {
        return engine_input.get_key_up(key);
    }

    bool engine::get_mouse(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse(button);
    }

    bool engine::get_mouse_down(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse_down(button);
    }

    bool engine::get_mouse_up(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse_up(button);
    }

    vec2<int> engine::get_mouse_position(void)
    {
        input::screen_position temp = engine_input.get_mouse_position();
        return vec2<int>(temp.x, temp.y);
    }

    vec2<int> engine::get_mouse_delta(void)
    {
        input::screen_position temp = engine_input.get_mouse_delta();
        return vec2<int>(temp.x, temp.y);
    }

    void engine::demand_exit(){
        game_should_continue = false;
    }

    tasy::node engine::create_node(tasy::scene scene_id)
    {
        node_id_t node_id = engine_rendering.create_node(scene_id);
        tasy::node new_node{ node_id };
        return new_node;
    }

    void engine::add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, tasy::scene scene_id) {
        switch (cmp_id)
        {
        case NODE_CMP_ID:
            add_component<tasy::node>(engine_component_ids[cmp_id], ent_id, create_node(scene_id));
            break;
        default:
            tasy::debugbreak_fail_message("non valid cmp_id in call to add_component");
        }
    }
}