#ifndef TASY_RENDERING_FRONTEND_HPP
#define TASY_RENDERING_FRONTEND_HPP
#include "../backend/tasy_rendering_backend_ogre.hpp"
#include <tasy_ecs.hpp>
#include <components/tasy_node.hpp>
#include <components/tasy_light.hpp>
#include <components/tasy_camera.hpp>
#include <components/tasy_rendering_entity.hpp>

/**
 * TODO: Esta clase debería tener las funciones que el motor accede para hacer cosas con Ogre. 
 * En este momento el motor llama a funciones de tasy backend. 
 * Decisión:
 * - Compartimentarlo para que el motor solo pueda llamar a cosas de frontend y que quede más limpio
 * - Usar solo backend y que frontend desaparezca. Más rápido, pero tb posiblemente haya que hacer alguna cosa más desde tasy_engine y la división es más sucia?
 */
namespace tasy {
	struct rendering_frontend {
		//friend struct engine;

		void init(tasy::ecs& ecs);
		void update(tasy::ecs& ecs, double delta_time);
		void cleanup(tasy::ecs& ecs);

		bool demands_close();
		HWND get_window();

		rendering_backend_ogre backend;
		bool update_animations_n_particle_systems = true;
		void pause_update();
		void resume_update();


		panel get_image_panel(tasy::ecs& ecs, tasy::entity);
		panel get_image_panel(tasy::image2d node);

	
		auto create_component_node_visible(tasy::ecs& ecs, const tasy::entity ent) -> tasy::node&;
		auto create_component_node_invisible(tasy::ecs& ecs, const tasy::entity ent) -> tasy::node&;
		auto create_component_camera(tasy::ecs& ecs, const tasy::entity ent, const tasy::camera_descriptor& cam_desc, const tasy::node& node) -> tasy::camera&;
		auto create_component_light(tasy::ecs& ecs, const tasy::entity ent, const tasy::light_descriptor& light_desc, const tasy::node& node) -> tasy::light&;
		auto create_component_rendering_entity(
			tasy::ecs& ecs, tasy::entity ent_id, const tasy::rendering_entity_descriptor& desc, const tasy::node& node
		) -> tasy::rendering_entity&;
		auto create_component_world_image(
			tasy::ecs& ecs, tasy::entity ent_id, const tasy::world_image_descriptor& desc, const tasy::node& node
		) -> tasy::world_image&;
		auto create_component_particle_generator(
			tasy::ecs& ecs, tasy::entity ent_id, const tasy::particle_generator_descriptor& desc, const tasy::node& node
		) -> tasy::particle_generator&;


		void erase_node(tasy::ecs& ecs, tasy::entity ent);
		void erase_camera(tasy::ecs& ecs, tasy::entity ent);
		void erase_light(tasy::ecs& ecs, tasy::entity ent);
		void erase_rendering_entity(tasy::ecs& ecs, tasy::entity ent_id);
		void erase_particle_generator(tasy::ecs& ecs, tasy::entity ent_id);
		void erase_image(tasy::ecs& ecs, tasy::entity ent_id);
		void erase_text(tasy::ecs& ecs, tasy::entity ent_id);
		void erase_world_image(tasy::ecs& ecs, tasy::entity ent_id);

		//Getters related to window size
		int get_window_width();
		int get_window_height();

		auto bounding_box_size(const tasy::rendering_entity &entity) const -> tasy::vec3_f32; 

		void set_as_main_camera(tasy::ecs& ecs, tasy::entity ent);

		// UI-----------------------------------------
		void add_image(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& image_name,
			const bool visible=false);
		void add_image(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const std::string& image_name,
			const vec2_f32 pos, const vec2_f32 size, 
			const bool visible = false, const bool center = false);
		void add_button(tasy::ecs& ecs, tasy::entity ent, const panel scene_id,
			const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image,
			const bool visible=false);
		void add_button(tasy::ecs& ecs, tasy::entity ent, const panel scene_id,
			const std::string& default_image, const std::string& hovering_image, const std::string& clicked_image,
			const vec2_f32 pos, const vec2_f32 size,
			const bool visible = false, const bool center = false);


		auto create_component_uitext(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const uitext_descriptor& text, const rect& rect) -> tasy::uitext&;

		//--------------------------------------------
		std::pair<int,int> get_window_size();

		void render_gizmos(const physics_debug_data&);
	private:
		void update_nodes_visibility(tasy::ecs& ecs);
		void update_render_objects_transforms(tasy::ecs& ecs);
		void update_image_pos_n_scale(tasy::ecs& ecs);
		void update_text_pos_n_scale(tasy::ecs& ecs);
		void update_buttons_images(tasy::ecs& ecs);
		void render_one_frame();
		void update_particle_generators(tasy::ecs& ecs);
		void update_cameras_data(tasy::ecs& ecs);
		void update_animations(double delta_time);
		
		//Function that gets size of the window rect based on rect and handle.
		int window_width;
		int window_height;
	};

	//component_value is not taken into account when calling this function, it will simply create a node
	//template<>
	//void ecs::add_component<tasy::node, rendering_frontend&, scene>(tasy::component cmp_id, tasy::entity ent_id, rendering_frontend& frontend, scene&& scene) {
	//	add_component(cmp_id, ent_id, frontend.create_node(scene));
	//}
}
#endif