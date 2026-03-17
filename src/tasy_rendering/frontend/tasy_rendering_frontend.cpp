#include "tasy_rendering_frontend.hpp"
#include <components/tasy_position.hpp>

namespace tasy {

	void rendering_frontend::create_and_attach_entity(tasy::ecs& ecs, entity entity_id, scene scene_id, const std::string& mesh_name)
    {
        // OGRE node creation.
        node_id_t node_id = backend.create_node(scene_id);

        // OGRE entity creation
        backend.create_entity(node_id, mesh_name);

        // tasy::node creation
        node_id_t new_node{ node_id };

        // Adds the tasy::node component to the entity.
        ecs.add_component(ecs.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID), entity_id, new_node);
    };

    void rendering_frontend::init(tasy::ecs& ecs) {
        (void)ecs;
		backend.init_ogre();
    }
    void rendering_frontend::update(tasy::ecs& ecs) {
        update_render_objects_transforms(ecs);
        render_one_frame();
    }
    void rendering_frontend::cleanup(tasy::ecs& ecs) {
        (void)ecs;
		backend.end_ogre();
    }
    bool rendering_frontend::demands_close() {
        return backend.is_close_requested() && backend.get_scene_stack_size() > 0;
	}
    scene rendering_frontend::get_current_scene() {
		return scene(backend.get_scene_stack_size() - 1);
    }

    HWND rendering_frontend::get_window() {
        return backend.window_handler;
	}

    scene rendering_frontend::create_and_push_scene()
    {
        return backend.push_back_scene();
    }

    scene rendering_frontend::pop_scene()
    {
		return backend.pop_back_scene();
    }

    void rendering_frontend::update_render_objects_transforms(tasy::ecs& ecs) {
        auto transforms = ecs.zawarudo.iter_leading<const tasy::node&, const tasy::position&>(ecs.get_engine_cmp_id(ecs::NODE_CMP_ID), ecs.get_engine_cmp_id(ecs::POSITION_CMP_ID));
        for (auto [entity, comp_node, comp_position] : transforms) {
            backend.set_node_position(comp_position.pos, comp_node.node_id);
            std::cout << "entity: " << entity << " - updated\n";
        }
    }

    void rendering_frontend::create_node(tasy::ecs& ecs, tasy::entity ent, scene scene_id)
    {
		ecs.add_component(ecs.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID), ent, tasy::node(backend.create_node(scene_id)));
    }

    void rendering_frontend::create_camera(tasy::ecs& ecs, tasy::entity ent, scene scene_id)
    {
		if (ecs.zawarudo.has_component(ecs.get_engine_cmp_id(ecs::ecs::NODE_CMP_ID), ent)) {
            create_node(ecs, ent, scene_id);
        }
		ecs.add_component(
            ecs.get_engine_cmp_id(tasy::ecs::CAMERA_CMP_ID), 
            ent, 
            backend.create_camera(
                ecs.zawarudo.find<tasy::node>(
                    ecs.get_engine_cmp_id(ecs::ecs::NODE_CMP_ID),
                    ent
                ).node_id
            )
        );
    }

    void rendering_frontend::create_light(tasy::ecs& ecs, tasy::entity ent, scene scene_id, tasy::light::types light_type, float range)
    {
        if (ecs.zawarudo.has_component(ecs.get_engine_cmp_id(ecs::ecs::NODE_CMP_ID), ent)) {
            create_node(ecs, ent, scene_id);
        }
        return ecs.add_component(
            ecs.get_engine_cmp_id(tasy::ecs::LIGHT_CMP_ID), 
            ent, 
            backend.create_light(
                ecs.zawarudo.find<tasy::node>(
                    ecs.get_engine_cmp_id(ecs::ecs::NODE_CMP_ID),
                    ent
                ).node_id,
                light_type,
                range
            )
        );
    }

    void rendering_frontend::render_one_frame() {
        backend.update();
	}

    //tasy::light_id_t create_light(tasy::ecs& ecs, tasy::entity ent, scene scene_id, tasy::light::types light_type, float range) {
    //    
    //}
}