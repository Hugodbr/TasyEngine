#include "tasy_rendering_frontend.hpp"
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_rect.hpp>
#include <tasy_button.hpp>

namespace tasy {

    bool rendering_frontend::init(tasy::ecs& ecs) {
        (void)ecs;
		return backend.init_ogre();
    }
    void rendering_frontend::update(tasy::ecs& ecs, double delta_time) {
        if (update_animations_n_particle_systems) {
            update_animations(delta_time);
            update_particle_generators(ecs);
        }
		update_cameras_data(ecs);
        update_nodes_visibility(ecs);
        update_render_objects_transforms(ecs);
        update_image_pos_n_scale(ecs);
        update_buttons_images(ecs);
        update_text_pos_n_scale(ecs);

        render_one_frame();
    }
    void rendering_frontend::cleanup(tasy::ecs& ecs) {
        (void)ecs;
		backend.end_ogre();
    }
    bool rendering_frontend::demands_close() {
        return backend.is_close_requested();
	}

    HWND rendering_frontend::get_window() {
        return backend.window_handler;
	}
    void rendering_frontend::pause_update() {
        update_animations_n_particle_systems = false;
    }
    void rendering_frontend::resume_update() {
        update_animations_n_particle_systems = true;
    }

    panel rendering_frontend::get_image_panel(tasy::ecs& ecs, tasy::entity ent)
    {
        return get_image_panel(ecs.zawarudo.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent));
    }

    panel rendering_frontend::get_image_panel(tasy::image2d node)
    {
        return panel(backend.find_node_scene(node.id));
    }
    void rendering_frontend::update_nodes_visibility(tasy::ecs& ecs)
    {
        auto position_view = ecs.iter_leading<const tasy::node&>(ecs::NODE_CMP_ID);
        for (auto [entity, node_id] : position_view) {
            backend.set_entity_visibility(node_id.node_id, node_id.visible);
            // std::cout << "entity: " << entity << " - updated\n";
        }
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
            backend.set_node_orientation(comp_orientation.ori, comp_node.node_id);
            // std::cout << "entity: " << entity << " - updated\n";
        }
        //COPY SCALES
        auto scale_view = ecs.iter_leading<const tasy::scale&, const tasy::node&>(ecs::SCALE_CMP_ID, ecs::NODE_CMP_ID);
        for (auto [entity, comp_scale, comp_node] : scale_view) {
            if (ecs.has_component(ecs::RENDERING_ENTITY_CMP_ID, entity)) {
				auto render_ent = ecs.find<tasy::rendering_entity>(ecs::RENDERING_ENTITY_CMP_ID, entity);
				backend.set_node_scale(comp_scale.scale, comp_node.node_id/*, render_ent.convert_to_normalized_cube_size_multiplier*/);
				auto box = backend.get_bounding_box_size(render_ent.rendering_entity_id);
                (void)box;
                /*
                std::cout << "AABB: " << box.x() << " " << box.y() << " " << box.z() <<
                    " == SCALE: " << comp_scale.scale.x() << " " << comp_scale.scale.y() << " " << comp_scale.scale.z() << 
                    " ? MULT: " << render_ent.convert_to_normalized_cube_size_multiplier.x() << " " << render_ent.convert_to_normalized_cube_size_multiplier.y() << " " << render_ent.convert_to_normalized_cube_size_multiplier.z()<<'\n';
            */
            }
            else {
                backend.set_node_scale(comp_scale.scale, comp_node.node_id);
            }// std::cout << "entity: " << entity << " - updated\n";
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
            backend.update_image_pos(image2d, rect);
        }
    }

    void rendering_frontend::update_text_pos_n_scale(tasy::ecs& ecs)
    {
        auto rect_view = ecs.iter_leading<tasy::uitext&, const tasy::rect&>(ecs::UITEXT_CMP_ID, ecs::RECT_CMP_ID);
        for (auto [entity, text, rect] : rect_view) {
            backend.update_text_pos(text, rect);
        }
    }

    void rendering_frontend::update_buttons_images(tasy::ecs& ecs)
    {
        auto button_view = ecs.iter_leading<const tasy::button&, tasy::image2d&>(ecs::BUTTON_CMP_ID, ecs::IMAGE2D_CMP_ID);
        for (auto [entity, button, image] : button_view) {
            if (is_button_pressed(button)) {
                image.name = button.pressed_texture;
			}
            else if (is_button_hovered(button)) {
                image.name = button.hover_texture;
            }
            else {
				image.name = button.idle_texture;
            }
        }

        auto only_image_view = ecs.iter_leading<const tasy::image2d&>(ecs::IMAGE2D_CMP_ID);
        for (auto [entity, image] : only_image_view) {
            backend.tasy_ui.change_image(image);
        }
    }

    void rendering_frontend::create_node(tasy::ecs& ecs, tasy::entity ent, bool visible)
    {
		ecs.add_component(tasy::ecs::NODE_CMP_ID, ent, tasy::node(backend.create_node(visible), visible));
    }

    void rendering_frontend::create_camera(tasy::ecs& ecs, tasy::entity ent, float fov, float near_plane_distance, float far_plane_distance)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID, ent)) {
            create_node(ecs, ent);
        }
        tasy::camera cam_component{ 
            backend.create_camera(
                ecs.find<tasy::node>(
                    ecs::ecs::NODE_CMP_ID,
                    ent
                ).node_id,
                fov, 
                near_plane_distance, 
                far_plane_distance
            ), 
            fov, 
            near_plane_distance, 
            far_plane_distance 
        };
        ecs.add_component(
            tasy::ecs::CAMERA_CMP_ID,
            ent,
            cam_component
        );
    }

    void rendering_frontend::create_light(tasy::ecs& ecs, tasy::entity ent, 
        tasy::light::types light_type, 
        vec3_f32 light_color, 
        float range)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID,ent)) {
            create_node(ecs, ent);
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

    void rendering_frontend::create_rendering_entity(tasy::ecs& ecs, tasy::entity ent, const std::string& mesh_name)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID,ent)) {
            create_node(ecs, ent);
        }
		tasy::node& node = ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent);

        if (mesh_name.size() > tasy::rendering_entity::max_name_size) {
            tasy::debugbreak_fail_message("El nombre de la malla sobrepasa el límite de caracteres establecido por tasy::rendering_entity::max_mesh_name_size");
        }

        rendering_entity render_entity = backend.create_entity(node.node_id, mesh_name);
        ecs.add_component(
            tasy::ecs::RENDERING_ENTITY_CMP_ID,
            ent,
			render_entity
		);
    }

    void rendering_frontend::create_world_image(tasy::ecs& ecs, tasy::entity ent_id, const std::string& texture_name)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID, ent_id)) {
            create_node(ecs, ent_id);
        }
        tasy::node& node = ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent_id);

        if (texture_name.size() > tasy::world_image::max_name_size) {
            tasy::debugbreak_fail_message("El nombre de la malla sobrepasa el límite de caracteres establecido por tasy::rendering_entity::max_mesh_name_size");
        }
        ecs.add_component(
            tasy::ecs::WORLD_IMAGE,
            ent_id,
            backend.create_world_image(node.node_id, texture_name)
        );
    }


    void rendering_frontend::create_particle_generator(tasy::ecs& ecs, tasy::entity ent_id, particle_generator& particle_gen_data)
    {
        if (!ecs.has_component(ecs::ecs::NODE_CMP_ID, ent_id)) {
            create_node(ecs, ent_id);
        }
        tasy::node& node = ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent_id);

        backend.create_particle_generator(node.node_id, particle_gen_data);
        ecs.add_component(
            tasy::ecs::PARTICLE_GENERATOR_CMP_ID,
            ent_id,
            particle_gen_data
    	);
	}

    void rendering_frontend::erase_node(tasy::ecs& ecs, tasy::entity ent)
    {
        tasy::debugbreak_fail_if(ecs.has_component(ecs::CAMERA_CMP_ID, ent), "THIS ENTITY HAD A CAMERA. A CAMERA CANNOT EXIST WITHOUT A NODE COMPONENT");
        tasy::debugbreak_fail_if(ecs.has_component(ecs::LIGHT_CMP_ID, ent), "THIS ENTITY HAD A LIGHT. A LIGHT CANNOT EXIST WITHOUT A NODE COMPONENT");
		tasy::debugbreak_fail_if(ecs.has_component(ecs::RENDERING_ENTITY_CMP_ID, ent), "THIS ENTITY HAD A RENDERING ENTITY. A RENDERING ENTITY CANNOT EXIST WITHOUT A NODE COMPONENT");
        
        backend.destroy_node(ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent).node_id);
    }

    void rendering_frontend::erase_camera(tasy::ecs& ecs, tasy::entity ent)
    {
        backend.destroy_camera(
            ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent).node_id,
            ecs.find<tasy::camera>(ecs::CAMERA_CMP_ID, ent).camera_id
		);
    }

    void rendering_frontend::erase_light(tasy::ecs& ecs, tasy::entity ent)
    {
        backend.destroy_light(
            ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent).node_id,
            ecs.find<tasy::light>(ecs::LIGHT_CMP_ID, ent).light_id
        );
    }

    void rendering_frontend::erase_rendering_entity(tasy::ecs& ecs, tasy::entity ent_id)
    {
        backend.destroy_entity(
            ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent_id).node_id,
            ecs.find<tasy::rendering_entity>(ecs::RENDERING_ENTITY_CMP_ID, ent_id).rendering_entity_id
		);
    }
    void rendering_frontend::erase_particle_generator(tasy::ecs& ecs, tasy::entity ent_id) {
        backend.destroy_particle_generator(
            ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent_id).node_id,
            ecs.find<tasy::particle_generator>(ecs::PARTICLE_GENERATOR_CMP_ID, ent_id).particle_generator_id
        );
    }
    void rendering_frontend::erase_image(tasy::ecs& ecs, tasy::entity ent_id) {
        backend.tasy_ui.erase_image(
            ecs.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent_id)
		);
    }
    void rendering_frontend::erase_text(tasy::ecs& ecs, tasy::entity ent_id)
    {
        backend.tasy_ui.erase_text(
            ecs.find<tasy::uitext>(ecs::ecs::UITEXT_CMP_ID, ent_id)
        );
    }
    void rendering_frontend::erase_world_image(tasy::ecs& ecs, tasy::entity ent_id) {
        backend.destroy_world_image(
            ecs.find<tasy::node>(ecs::ecs::NODE_CMP_ID, ent_id).node_id,
            ecs.find<tasy::world_image>(ecs::ecs::WORLD_IMAGE, ent_id).world_image_id
        );
    }

    void rendering_frontend::render_one_frame() {
        backend.update();
	}

    void rendering_frontend::update_particle_generators(tasy::ecs& ecs)
    {
		auto view = ecs.iter_leading<tasy::particle_generator&>(ecs::PARTICLE_GENERATOR_CMP_ID);
        for (auto [entity_id, generator_cmp] : view) {
			backend.update_particle_generator_data(generator_cmp);
        }
    }

    void rendering_frontend::update_cameras_data(tasy::ecs& ecs)
    {
        const auto& view = ecs.iter_leading<const tasy::camera&>(ecs::CAMERA_CMP_ID);
        for (auto [entity_id, camera_cmp] : view) {
            backend.update_camera_data(camera_cmp);
        }
    }

    void rendering_frontend::update_animations(double delta_time)
    {
        for (auto& ent_anims : backend.animation_storage) {
            for (auto& anim : ent_anims.second) {
                anim.second->addTime(Ogre::Real(delta_time));
            }
        }
    }

    std::pair<int,int> rendering_frontend::get_window_size()
    {
        std::pair<int,int> size = backend.get_window_size();
        return size;
    }
    void rendering_frontend::render_gizmos(const physics_debug_data& data)
    {
        backend.render_gizmos(data);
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

    void rendering_frontend::add_image(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& image_name, const bool visible)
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

    void rendering_frontend::add_image(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& image_name, const vec2_f32 pos, const vec2_f32 size, const bool visible, const bool center)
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
    void rendering_frontend::add_button(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image, bool visible)
    {
        if (!ecs.has_component(ecs::ecs::IMAGE2D_CMP_ID, ent)) {
            add_image(ecs,ent,scene_id, default_image, visible);
        }
        else {
            tasy::image2d& img = ecs.find<tasy::image2d>(ecs::ecs::IMAGE2D_CMP_ID, ent);
            img.name = default_image;
            img.visible = visible;
        }
        
        tasy::button but = tasy::button{};
        but.idle_texture = default_image;
        but.hover_texture = hovering_image;
        but.pressed_texture = clicked_image;
        ecs.add_component<tasy::button>(ecs::BUTTON_CMP_ID, ent, but);
    }
    void rendering_frontend::add_button(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image, const vec2_f32 pos, const vec2_f32 size, const bool visible, const bool center)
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
            img.name = default_image;
            img.visible = visible;
        }

        tasy::button but = tasy::button{};
        but.idle_texture = default_image;
        but.hover_texture = hovering_image;
        but.pressed_texture = clicked_image;
        ecs.add_component<tasy::button>(ecs::BUTTON_CMP_ID, ent, but);
    }
    void rendering_frontend::add_text(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, uitext& text, const bool visible)
    {
        tasy::debugbreak_fail_if(!ecs.has_component(ecs::ecs::RECT_CMP_ID, ent), "Intentando añadir imagen a una entidad sin un componente tasy::rect");
        tasy::rect& rect = ecs.find<tasy::rect>(ecs::ecs::RECT_CMP_ID, ent);

        debugbreak_fail_if(text.text.size() >= tasy::uitext::text_max_length, "El nombre de la imagen es demasiado largo, puede ser como mucho de 32 caracteres");

        backend.add_text(scene_id, text, rect, visible);

        ecs.add_component<tasy::uitext>(
            ecs::UITEXT_CMP_ID,
            ent,
            text
        );
    }
    void rendering_frontend::add_text(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, uitext& text, const vec2_f32 pos, const vec2_f32 size, const bool visible, const bool center)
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
        add_text(ecs, ent, scene_id, text, visible);
    }
}