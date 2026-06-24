#ifndef TASY_RENDERING_FRONTEND_HPP
#define TASY_RENDERING_FRONTEND_HPP
#include "../backend/tasy_rendering_backend_ogre.hpp"
#include <tasy_ecs.hpp>
#include <components/tasy_node.hpp>
#include <components/tasy_light.hpp>
#include <components/tasy_camera.hpp>
#include <components/tasy_rendering_entity.hpp>

namespace tasy {
	struct rendering_frontend {

		rendering_backend_ogre backend;
		bool update_animations_n_particle_systems = true;

		bool init(tasy::ecs& ecs);
		void update(tasy::ecs& ecs, double delta_time);
		void cleanup(tasy::ecs& ecs);

		/// <summary>
		/// Pause update of rendering
		/// </summary>
		void pause_update();

		/// <summary>
		/// Resume update of rendering
		/// </summary>
		void resume_update();

		/// <summary>
		/// Close game
		/// </summary>
		bool demands_close();

		// ---- METHODS RELATED TO THE WINDOW ----
		/// <summary>
		/// Getter for window
		/// </summary>
		HWND get_window();

		//Getters related to window size
		int get_window_width();
		int get_window_height();
		std::pair<int, int> get_window_size();
		// ---------------------------------------

		/// <summary>
		/// Get panel from ui in entity
		/// </summary>
		panel get_image_panel(tasy::ecs& ecs, tasy::entity);

		/// <summary>
		/// Get panel from ui with image
		/// </summary>
		panel get_image_panel(tasy::image2d node);

		// ---- CREATION OF RENDERING COMPONENTS ----
		/// <summary>
		/// Creates a visible node
		/// </summary>
		auto create_component_node_visible(tasy::ecs& ecs, const tasy::entity ent) -> tasy::node&;

		/// <summary>
		/// Creates an invisible node
		/// </summary>
		auto create_component_node_invisible(tasy::ecs& ecs, const tasy::entity ent) -> tasy::node&;

		/// <summary>
		/// Creates a camera
		/// </summary>
		auto create_component_camera(tasy::ecs& ecs, const tasy::entity ent, const tasy::camera_descriptor& cam_desc, const tasy::node& node) -> tasy::camera&;
		
		/// <summary>
		/// Creates a light
		/// </summary>	
		auto create_component_light(tasy::ecs& ecs, const tasy::entity ent, const tasy::light_descriptor& light_desc, const tasy::node& node) -> tasy::light&;
		
		/// <summary>
		/// Creates a rendering entity
		/// </summary>
		auto create_component_rendering_entity(tasy::ecs& ecs, tasy::entity ent_id, const tasy::rendering_entity_descriptor& desc, const tasy::node& node) -> tasy::rendering_entity&;

		/// <summary>
		/// Creates an image
		/// </summary>
		auto create_component_world_image(tasy::ecs& ecs, tasy::entity ent_id, const tasy::world_image_descriptor& desc, const tasy::node& node) -> tasy::world_image&;

		/// <summary>
		/// Creates a particle generator
		/// </summary>
		auto create_component_particle_generator(tasy::ecs& ecs, tasy::entity ent_id, const tasy::particle_generator_descriptor& desc, const tasy::node& node) -> tasy::particle_generator&;
		
		/// <summary>
		/// Creates a visible image in ui
		/// </summary>
		auto create_component_image_visible(tasy::ecs& ecs, const tasy::entity entity, const panel scene, const tasy::image_descriptor& descriptor, const tasy::rect& rect) -> tasy::image2d&;

		/// <summary>
		/// Creates an invisible image in ui
		/// </summary>
		auto create_component_image_invisible(tasy::ecs& ecs, const tasy::entity entity, const panel scene, const tasy::image_descriptor& descriptor, const tasy::rect& rect) -> tasy::image2d&;

		/// <summary>
		/// Creates a text in ui
		/// </summary>
		auto create_component_uitext(tasy::ecs& ecs, tasy::entity ent, const panel scene_id, const uitext_descriptor& text, const rect& rect) -> tasy::uitext&;
		// -------------------------------------

		// ---- ERASING OF RENDERING COMPONENTS ----
		/// <summary>
		/// Erases all the components related to rendering in an entity
		/// </summary>
		void erase_all_rendering_components_from_entity(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases all the 3D components related to rendering in an entity (mesh...)
		/// </summary>
		void erase_all_3D_components_from_entity(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases all the 2D components related to rendering in an entity (panel, button...)
		/// </summary>
		void erase_all_2D_components_from_entity(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases a node
		/// </summary>
		void erase_node(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases a camera
		/// </summary>
		void erase_camera(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases a light
		/// </summary>
		void erase_light(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Erases a rendering entity
		/// </summary>
		void erase_rendering_entity(tasy::ecs& ecs, tasy::entity ent_id);

		/// <summary>
		/// Erases a particle generator
		/// </summary>
		void erase_particle_generator(tasy::ecs& ecs, tasy::entity ent_id);

		/// <summary>
		/// Erases an image from ui
		/// </summary>
		void erase_image(tasy::ecs& ecs, tasy::entity ent_id);

		/// <summary>
		/// Erases a text from ui
		/// </summary>
		void erase_text(tasy::ecs& ecs, tasy::entity ent_id);

		/// <summary>
		/// Erases a world image
		/// </summary>
		void erase_world_image(tasy::ecs& ecs, tasy::entity ent_id);
		// -------------------------------------

		/// <summary>
		/// Getter for bounding box side of a certain entity
		/// </summary>
		auto bounding_box_size(const tasy::rendering_entity &entity) const -> tasy::vec3_f32; 

		/// <summary>
		/// Setter for main camera in scene
		/// </summary>
		void set_as_main_camera(tasy::ecs& ecs, tasy::entity ent);

		/// <summary>
		/// Render gizmos for the physics entities
		/// </summary>
		void render_gizmos(const physics_debug_data&);

		/// <summary>
		/// Clean assets that arent being used
		/// </summary>
		void unload_unused_resources();

	private:

		// UPDATES FOR ALL THE RENDERING COMPONENTS, BOTH IN 2D OR 3D
		void update_nodes_visibility(tasy::ecs& ecs);
		void update_render_objects_transforms(tasy::ecs& ecs);
		void update_image_pos_n_scale(tasy::ecs& ecs);
		void update_text_pos_n_scale(tasy::ecs& ecs);
		void update_buttons_images(tasy::ecs& ecs);
		void update_particle_generators(tasy::ecs& ecs);
		void update_cameras_data(tasy::ecs& ecs);
		void update_animations(double delta_time);
		void render_one_frame();
		
		//size of the window rect based on rect and handle.
		int window_width;
		int window_height;
	};
}

#endif