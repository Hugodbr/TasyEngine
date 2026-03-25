#include "tasy_rendering_frontend.hpp"
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_rect.hpp>
#include <tasy_button.hpp>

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
        ecs.add_component(tasy::ecs::NODE_CMP_ID, entity_id, new_node);
    };

    void rendering_frontend::init(tasy::ecs& ecs) {
        (void)ecs;
		backend.init_ogre();
    }
    void rendering_frontend::update(tasy::ecs& ecs) {
        update_render_objects_transforms(ecs);
        update_image_pos_n_scale(ecs);
        update_buttons_images(ecs);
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

    scene rendering_frontend::get_entity_scene(tasy::ecs& ecs, tasy::entity ent)
    {
        return get_node_scene(ecs.zawarudo.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent));
    }

    scene rendering_frontend::get_image_scene(tasy::ecs& ecs, tasy::entity ent)
    {
        return get_image_scene(ecs.zawarudo.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent));
    }

    scene rendering_frontend::get_image_scene(tasy::image2d node)
    {
        return get_node_scene(node.id);
    }

    scene rendering_frontend::get_node_scene(tasy::node node)
    {
        return get_node_scene(node.node_id);
    }

    scene rendering_frontend::get_camera_scene(tasy::camera cam)
    {
        return get_node_scene(cam.camera_id);
    }

    scene rendering_frontend::get_light_scene(tasy::light light)
    {
        return get_node_scene(light.light_id);
    }

    scene rendering_frontend::get_node_scene(rendering_scene_object_identifier node_id)
    {
        return backend.find_node_scene(node_id);
    }

    void rendering_frontend::update_render_objects_transforms(tasy::ecs& ecs) {
        // COPY POSITIONS
        auto position_view = ecs.iter_leading<const tasy::node&, const tasy::position&>(ecs::NODE_CMP_ID, ecs::POSITION_CMP_ID);
        for (auto [entity, comp_node, comp_position] : position_view) {
            backend.set_node_position(comp_position.pos, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
        }
		//COPY ORIENTATIONS
        auto orientation_view = ecs.iter_leading<const tasy::orientation&, const tasy::node&>(ecs::ORIENTATION_CMP_ID, ecs::NODE_CMP_ID);
        for (auto [entity, comp_orientation, comp_node] : orientation_view) {
            backend.set_node_orientation(comp_orientation.orientation, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
        }
        //COPY SCALES
        auto scale_view = ecs.iter_leading<const tasy::scale&, const tasy::node&>(ecs::SCALE_CMP_ID, ecs::NODE_CMP_ID);
        for (auto [entity, comp_scale, comp_node] : scale_view) {
            backend.set_node_scale(comp_scale.scale, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
        }
    }

    void rendering_frontend::update_image_pos_n_scale(tasy::ecs& ecs)
    {
        //COPY image_data
        auto image_view = ecs.iter_leading<const tasy::image2d&>(ecs::IMAGE2D_CMP_ID);
        for (auto [entity, comp_image2d] : image_view) {
            //backend.set_node_scale(comp_scale.scale, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
            backend.set_image_visibility_as(comp_image2d, comp_image2d.visible);
        }
        auto rect_view = ecs.iter_leading<const tasy::image2d&, const tasy::rect&>(ecs::IMAGE2D_CMP_ID, ecs::RECT_CMP_ID);
        for (auto [entity, image2d, rect] : rect_view) {
            //backend.set_node_scale(comp_scale.scale, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
            backend.update_image_pos(image2d, rect);
        }
    }

    void rendering_frontend::update_buttons_images(tasy::ecs& ecs)
    {
        auto button_view = ecs.iter_leading<const tasy::button&, tasy::image2d&>(ecs::BUTTON_CMP_ID, ecs::IMAGE2D_CMP_ID);
        for (auto [entity, button, image] : button_view) {
            switch (button.state) {
            case tasy::button::Hovered: {
                strcpy_s(image.name, button.hover_texture);
                break;
            }
            case tasy::button::Idle: {
                strcpy_s(image.name, button.idle_texture);
                break;
            }
            case tasy::button::Pressed: {
                strcpy_s(image.name, button.pressed_texture);
                break;
            }
            }
        }

        auto only_image_view = ecs.iter_leading<const tasy::image2d&>(ecs::IMAGE2D_CMP_ID);
        for (auto [entity, image] : only_image_view) {
            backend.tasy_ui.change_image(image);
        }
    }

    void rendering_frontend::create_node(tasy::ecs& ecs, tasy::entity ent, scene scene_id)
    {
		ecs.add_component(tasy::ecs::NODE_CMP_ID, ent, tasy::node(backend.create_node(scene_id)));
    }

    void rendering_frontend::create_camera(tasy::ecs& ecs, tasy::entity ent, scene scene_id)
    {
		if (!ecs.has_component(ecs::ecs::NODE_CMP_ID, ent)) {
            create_node(ecs, ent, scene_id);
        }
        if (get_node_scene(ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent)) != scene_id) {
            tasy::debugbreak_fail_message("La escena a la que se intenta añadir la cámara es distinta a la que está el nodo de esta entidad");
        }
		ecs.add_component(
            tasy::ecs::CAMERA_CMP_ID, 
            ent, 
            backend.create_camera(
                ecs.find<tasy::node>(
                    ecs::ecs::NODE_CMP_ID,
                    ent
                ).node_id
            )
        );
    }

    void rendering_frontend::create_light(tasy::ecs& ecs, tasy::entity ent, scene scene_id, 
        tasy::light::types light_type, 
        vec3_f32 light_color, 
        float range)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID,ent)) {
            create_node(ecs, ent, scene_id);
        }
        if (get_node_scene(ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent)) != scene_id) {
            tasy::debugbreak_fail_message("La escena a la que se intenta añadir la cámara es distinta a la que está el nodo de esta entidad");
        }

        light light_component{ backend.create_light(
                ecs.find<tasy::node>(
                    ecs::ecs::NODE_CMP_ID,
                    ent
                ).node_id,
                light_type,
                light_color,
                range
			), light_type, light_color, range };

        ecs.add_component(
            tasy::ecs::LIGHT_CMP_ID, 
            ent, 
            light_component
        );
    }

    void rendering_frontend::create_rendering_entity(tasy::ecs& ecs, tasy::entity ent, scene scene_id, const std::string& mesh_name)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID,ent)) {
            create_node(ecs, ent, scene_id);
        }
		tasy::node& node = ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent);
        if (get_node_scene(node) != scene_id) {
            tasy::debugbreak_fail_message("La escena a la que se intenta añadir la cámara es distinta a la que está el nodo de esta entidad");
        }

        if (mesh_name.size() > tasy::rendering_entity::max_name_size) {
            tasy::debugbreak_fail_message("El nombre de la malla sobrepasa el límite de caracteres establecido por tasy::rendering_entity::max_mesh_name_size");
        }
		rendering_entity render_entity{};
        strcpy_s(render_entity.mesh_name, mesh_name.c_str());
        backend.create_entity(node.node_id, mesh_name);
        ecs.add_component(
            tasy::ecs::ENTITY_CMP_ID,
            ent,
			render_entity
		);
    }

    void rendering_frontend::render_one_frame() {
        backend.update();
	}

    std::pair<int,int> rendering_frontend::get_window_size()
    {
        std::pair<int,int> size = backend.get_window_size();
        return size;
    }

    int rendering_frontend::get_window_width()
    {
        return window_width;
    }

    int rendering_frontend::get_window_height()
    {
        return window_height;
    }

    void rendering_frontend::set_as_main_camera(tasy::ecs& ecs, tasy::entity ent)
    {
        debugbreak_fail_if(!ecs.has_component(ecs.CAMERA_CMP_ID, ent), "Esta entidad no tiene una camara");
		backend.set_as_main_camera(ecs.find<tasy::camera>(ecs.CAMERA_CMP_ID, ent).camera_id);

        
    }

    void rendering_frontend::add_image(tasy::ecs& ecs, tasy::entity ent, const scene scene_id, const std::string& image_name, const bool visible)
    {
        tasy::debugbreak_fail_if(!ecs.has_component(ecs::ecs::RECT_CMP_ID, ent), "Intentando añadir imagen a una entidad sin un componente tasy::rect");
        tasy::rect& rect = ecs.find<tasy::rect>(ecs::ecs::RECT_CMP_ID, ent);

        debugbreak_fail_if(image_name.size() >= 32, "El nombre de la imagen es demasiado largo, puede ser como mucho de 32 caracteres");

        ecs.add_component<tasy::image2d>(
            ecs::IMAGE2D_CMP_ID,
            ent,
            backend.add_image(scene_id, image_name, rect, visible)
        );
    }

    void rendering_frontend::add_image(tasy::ecs& ecs, tasy::entity ent, const scene scene_id, const std::string& image_name, const vec2_f32 pos, const vec2_f32 size, const bool visible, const bool center)
    {
        if (!ecs.has_component(ecs::ecs::RECT_CMP_ID, ent)) {
            ecs.add_component<tasy::rect>(ecs::RECT_CMP_ID, ent, pos, size, center);
        }
        else {
            tasy::rect& rect = ecs.find<tasy::rect>(ecs::ecs::RECT_CMP_ID, ent);
            rect.center = center;
            rect.position = pos;
            rect.scale = size;
        }
        add_image(ecs, ent, scene_id, image_name, visible);
    }
    void rendering_frontend::add_button(tasy::ecs& ecs, tasy::entity ent, const scene scene_id, const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image, bool visible)
    {
        if (!ecs.has_component(ecs::ecs::IMAGE2D_CMP_ID, ent)) {
            add_image(ecs,ent,scene_id, default_image, visible);
        }
        else {
            tasy::image2d& img = ecs.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent);
            strcpy_s(img.name, img.name_size, default_image.c_str());
            img.visible = visible;
        }
        
        tasy::button but = tasy::button{};
        strcpy_s(but.idle_texture, button::texture_name_size, default_image.c_str());
        strcpy_s(but.hover_texture, button::texture_name_size, hovering_image.c_str());
        strcpy_s(but.pressed_texture, button::texture_name_size, clicked_image.c_str());
        ecs.add_component<tasy::button>(ecs::BUTTON_CMP_ID, ent, but);
    }
    void rendering_frontend::add_button(tasy::ecs& ecs, tasy::entity ent, const scene scene_id, const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image, const vec2_f32 pos, const vec2_f32 size, const bool visible, const bool center)
    {
        if (!ecs.has_component(ecs::ecs::IMAGE2D_CMP_ID, ent)) {
            add_image(ecs, ent, scene_id, default_image, pos,size,visible,center);
        }
        else {
            tasy::rect& rect = ecs.find<tasy::rect>(ecs::ecs::RECT_CMP_ID, ent);
            rect.center = center;
            rect.position = pos;
            rect.scale = size;

            tasy::image2d& img = ecs.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent);
            strcpy_s(img.name, img.name_size, default_image.c_str());
            img.visible = visible;
        }

        tasy::button but = tasy::button{};
        strcpy_s(but.idle_texture, button::texture_name_size, default_image.c_str());
        strcpy_s(but.hover_texture, button::texture_name_size, hovering_image.c_str());
        strcpy_s(but.pressed_texture, button::texture_name_size, clicked_image.c_str());
        ecs.add_component<tasy::button>(ecs::BUTTON_CMP_ID, ent, but);
    }
}