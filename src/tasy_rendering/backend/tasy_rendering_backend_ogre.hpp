#ifndef TASY_RENDERING_BACKEND_HPP
#define TASY_RENDERING_BACKEND_HPP

#include <tasy_scene_elem_storage.hpp>
#include <Ogre.h>
#include <OgreRoot.h>
#include <OgreResource.h>
#include <OgreFileSystemLayer.h>
//#include <OgreConfigPaths.h>
#include <OgreRTShaderSystem.h>
#include "ogre/OgreSGTechniqueResolverListener.hpp"

// Ogre OverlaySystem
#include <OgreOverlaySystem.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTextAreaOverlayElement.h>
#include <OgrePanelOverlayElement.h>

// Materials
#include <OgreMaterial.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreMaterialManager.h>

#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <windows.h>
#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>

#include <components/tasy_light.hpp>
#include <components/tasy_node.hpp>
#include <components/tasy_camera.hpp>
#include "components/tasy_particle_generator.hpp"
#include <components/tasy_rendering_entity.hpp>
#include "components/tasy_world_image.hpp"
#include <tasy_rect.hpp>

#include "../2d_rendering/tasy_ui.hpp"
#include "tasy_rendering_physics_debug.hpp"

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE: es posible que no os haga falta nada de esto. El tasy_engine.hpp va a dar soporte para manejar todo lo de ogre sin tener que acceder a estas funciones.
 * ------------------------------------------------------------------------------------------------------------------------------------------------------
 * Esta clase crea una instancia de Ogre y una window (que será la ventana en la que se verán los graficos). Además maneja los objetos en sus escenas.
 * 
 * Flujo Normal:
    * rendering_backend_ogre rbo;
    * rbo.init_ogre();
    * while(rbo.update()); //Devuelve true mientras no encuentre ningún problema
    * rbo.end_ogre();
 * ------------------------------------------------------------------------------------------------------------------------------------------------------
 * EXAMPLE OF USE: Crea una camara una luz y un sinbad, y hace que la cámara apunte al sinbad
 * 
 * init_ogre()
 * 
 * auto scene_id = push_back_scene(); //crear una o más escenas
 * 
 * auto node_id_camera = create_node(scene_id);
 * auto camera_id = create_camera(node_id_canera);
 * set_as_main_camera(camera_id);
 * translate_node(vec3{0,10,0}, node_id_camera);
 * node_look_at(vec3{100,100,100})
 * 
 * auto node_id_light = create_node(scene_id);
 * create_light(node_id_light);
 * 
 * auto node_id_sinbad = create_node(scene_id);
 * create_entity(node_id_sinbad, "sinbad.mesh");
 * set_node_position(vec3{100,100,100}, node_id_sinbad)
 * set_node_scale(vec3{20,20,20}, node_id_sinbad);
 * 
 * while(update_ogre());
 * end_ogre();
 * -----------------------------------------------------------------------------------------------------------------------
 */

namespace tasy{
    struct rendering_backend_ogre{
		//friend struct rendering_frontend;

        HWND window_handler{ nullptr };
        /**
         * Constructor vacio, crea el nodo root de ogre
         */
        rendering_backend_ogre();
        bool init_ogre();
        void update();
        void end_ogre();

        void set_screen_size(tasy::vec2<int> screen_size);

        void play_animation(const rendering_entity_id_t ent, const std::string& anim);
		void stop_animation(const rendering_entity_id_t ent, const std::string& anim);
        void stop_all_entity_animations(const rendering_entity_id_t ent);
        std::vector<std::string> print_all_entity_animations_currently_playing(const rendering_entity_id_t entity_id);
        std::vector<std::string> print_all_animations_names_for_entity(const rendering_entity_id_t entity_id);

        void load_material_for_sky_dome(const std::string& png_path);

        void set_sky_dome(const std::string& png_path, float curvature, float tiling, float distance, bool draw_first);
        void set_sky_plane(const std::string& png_path, float scale, float tiling, float distance, float bow, bool draw_first, int x_segments, int y_segments);

        //NODES AND ENTITIES
        /**
         * Pushes scene to the top of the scene stack, returns the id of the scene just created
         * Will throw if the maximum number of scenes (2^6=64) will be reached with the call to this function
         */
        //scene_id_t push_back_scene();
        /**
         * Pops scene at the top of the scene stack, returns the id of the scene directly behind the popped scene
         * The entire scene popped is erased, including nodes, (ogre) entities, cameras and lights
         * Will throw and exception if there's no scenes left to pop
         */
        //scene_id_t pop_back_scene();
        /**
         * Creates a node in ogre in the corresponding scene, and returns the unique identifier of that node.
         * Will throw if scene does nos exist
         */
        node_id_t create_node(bool visible);
        /**
         * Erases a node with given id.
         * Will throw if the node does not exist
         */
        void destroy_node(const node_id_t node_id);
        
        world_image create_world_image(const node_id_t node_id, const std::string& texture_name);
		void destroy_world_image(const node_id_t node_id, const world_image_id_t img_id);
        
        /** Creates an entity with given mesh and attach it to the given Ogre::SceneNode */
        rendering_entity create_entity(const node_id_t node_id, const std::string& mesh_name);
        /** destroy all objects attached to this node.
         * TODO: This should only destroy the entity, right now destroys all objects (not nodes) that are attached to this object, that includes, cameras and lights as well
        */
        void destroy_entity(const node_id_t node_id, const rendering_entity_id_t render_ent_id);
		void destroy_particle_generator(const node_id_t node_id, const particle_generator_id_t p_gen_id);
        /**
         * creates a camera in ogre and attaches it to the node given
         */
        camera_id_t create_camera(const node_id_t node_id, float fov, float near_plane_dist, float far_plane_dist);
		void destroy_camera(const node_id_t node_id, const camera_id_t cam_id);
        /**
         * creates a light in ogre and attaches it to the given node
         */
        light_id_t create_light(const node_id_t node_id, const tasy::light::types type, const vec3_f32 light_color, const float range);
		void destroy_light(const node_id_t node_id, const light_id_t light_id);

		particle_generator create_particle_generator(const node_id_t node_id, const particle_generator_descriptor& generator);
        /**
         * This function destroys the current viewport and creates another one with the camera given. 
         */
        void set_as_main_camera(const camera_id_t cam_id);
        /**
         * This function returns the vector3 position of the node we asked for
         */
        vec3_f32 get_node_position(const node_id_t node_id);

		void set_node_orientation(const tasy::quaternion_f32 new_orientation, const node_id_t node_id);
        void set_entity_visibility(const node_id_t node_id, const bool set_as_visible);
        /**
         * This functions sets to new_pos the vector3 position of the ogre node given.
         */
        void set_node_position(const vec3_f32 new_pos, const node_id_t node_id);
        /**
         * This function adds the vec3 delta_pos to the current position of the ogre node
         */
        void translate_node(const vec3_f32 delta_pos, const node_id_t node_id);
        /**
         * This function multiplies the current scale of the node by scale_multiplier on each axis
         */
        //void scale_node(const vec3_f32 scale_multiplier, const node_id_t node_id);
        /**
         * This function sets the current scale of the node to new_scale
         */
        void set_node_scale(const vec3_f32 new_scale, const node_id_t node_id/*, const vec3_f32& normalized_scale_this_entity = vec3_f32{1.0f,1.0f,1.0f}*/);
        /**
         * This function sets the quaternion orientation of the ogre node, so that it looks towards the point given in look_at_point. 
         * Specially useful in nodes with cameras.
         */
        quaternion_f32 node_look_at(const vec3_f32 look_at_point, const node_id_t node_id);

        inline bool is_close_requested() const{return data.close_requested;}

        /**
         * Return the scene id of the scene "node" lives in
         */
        scene_id_t find_node_scene(node_id_t node);

        std::pair<int,int> get_window_size();
        void handle_window_resized();

  //float rendering_frontend::get_window_width()
  //{
  //    return window_width;
  //}

  //float rendering_frontend::get_window_height()
  //{
  //    return window_height;
  //}
        //--------------------UI---------------
        TasyUI tasy_ui;
        void set_image_visibility_as(image2d img, bool is_visible);
        void erase_image(image2d img);
        tasy::image2d add_image(const panel image_scene, const std::string& texture_name, const tasy::rect&, const bool visible);
        void update_image_pos(const tasy::image2d&, const tasy::rect&);

        void erase_text(uitext text_cmp);
        tasy::uitext add_text(const panel image_scene, const tasy::uitext_descriptor& text, const tasy::rect&);
        void update_text_pos(tasy::uitext&, const tasy::rect&);
        //-------------------------------------
        void update_particle_generator_data(particle_generator& component_data);
        void update_camera_data(const camera& cam);

		tasy::vec3_f32 get_bounding_box_size(const tasy::rendering_entity_id_t& render_ent_id) const;
        tasy::vec3_f32 get_bounding_box_size(const Ogre::Entity* render_ent) const;

        void render_gizmos(const physics_debug_data&);

        std::unordered_map<Ogre::Entity*, std::unordered_map<std::string, Ogre::AnimationState*>> animation_storage{};

    private:
        //vec3_f32 get_mesh_size_multiplier_to_convert_to_normalized_cube(Ogre::Entity* ent);

        inline Ogre::Vector3 tasy_to_ogre_vector(tasy::vec3_f32 v) {
            return Ogre::Vector3(v.x(), v.y(), v.z());
        }
        // WHYYYYY ISA THISSS A MEMBAAA FUNCTIONNN?!
        inline tasy::vec3_f32 ogre_to_tasy_vector(Ogre::Vector3 v) const {
            return tasy::vec3_f32{float(v.x), float(v.y), float(v.z)};
		}
        inline Ogre::Quaternion tasy_to_ogre_quaternion(tasy::quaternion_f32 q) {
            q = versor_f32::from(q).into();
            return Ogre::Quaternion(q.r, q.i, q.j, q.k);
		}
        inline tasy::quaternion_f32 ogre_to_tasy_quaternion(Ogre::Quaternion q) {
            return tasy::quaternion_f32(q.x,q.y,q.z,q.w);
        }
        long long unsigned int number_to_add_in_names_so_that_ogre_does_not_implode_cause_it_loves_stringtyping = 0;
        //--------------------------------------------------------------------------------------------------------------------------------------------
        // This functions are needed to initialize ogre, but are no useful to the user
        struct window_procedure_userdata {
            WNDPROC previous_procedure{nullptr};
            bool close_requested{false};
            rendering_backend_ogre* self{ nullptr };
        };
        bool error{false};
        window_procedure_userdata data{};
        static LRESULT CALLBACK window_procedure(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
        Ogre::Root* root{nullptr};
        OgreSetib::SGTechniqueResolverListener* shader_technique_solver{nullptr};
        //--------------------------------------------------------------------------------------------------------------------------------------------
        //Ogre message queue to get notified of events
        MSG queue_message{};
        //How many messages queue_message has
        int queue_message_status{std::numeric_limits<int>::max()};
        /**
         * Stores the pointers to the ogre::SceneNodes that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::SceneNode*>> so that each vector is a scene. And then each element is a node_ptr
         */

        //UI-----------------------------------------------------------------------------------------
        Ogre::OverlaySystem* overlay_system = nullptr;
        //-------------------------------------------------------------------------------------------
		Ogre::Camera* main_camera{ nullptr };
		//Ogre::Viewport* viewport{ nullptr };
        scene_element_storage<Ogre::SceneNode*> node_storage{};

		scene_element_storage<Ogre::Entity*> entity_storage{};
        /**
         * Stores the pointers to the ogre::Cameras that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::Camera*>> so that each vector is a scene. And then each element is a camera_ptr
         */
        scene_element_storage<Ogre::Camera*> camera_storage{};
        /**
         * Stores the pointers to the ogre::Light that have been created and are still alive in tasy
         * Its practically a vector<vector<Ogre::SceneNode*>> so that each vector is a scene. And then each element is a node_ptr
         */
        scene_element_storage<Ogre::Light*> light_storage{};

        scene_element_storage<Ogre::Entity*> world_image_storage{};

        struct particle_generator_data{
            Ogre::ParticleSystem* ogre_particle_system;
			Ogre::ParticleEmitter* ogre_emitter;
			Ogre::ParticleAffector* force_affector;
			Ogre::ParticleAffector* color_affector;
			Ogre::ParticleAffector* scale_affector;
			Ogre::ParticleAffector* rotation_affector;
		};
		scene_element_storage<particle_generator_data*> particle_generator_storage{};
        //Maybe another scene_element_storage is needed for entities
        /**
         * Stores in a stack-like vector the scenes. We may access any of the scenes in this vector. But the only possible public operations are push and pop. 
         * So that only the last added scene can be erased, and new scenes can only go on top
         */
        std::vector<Ogre::SceneManager*> scene_storage{};

        // FIXME: RAII!
        // FIXME: provide window via another methods. This is just for testing
        Ogre::RenderWindow* window{nullptr};


        //PARTICLE GENERATORS
        void update_particle_generator_emitter_data(Ogre::ParticleEmitter* emitter, particle_generator& component_data);
        void update_particle_generator_scale_affector_data(Ogre::ParticleAffector* scale, const particle_generator& component_data);
        void update_particle_generator_force_affector_data(Ogre::ParticleAffector* force, const particle_generator& component_data);
        void update_particle_generator_color_affector_data(Ogre::ParticleAffector* color, const particle_generator& component_data);
		void update_particle_generator_rotation_affector_data(Ogre::ParticleAffector* rotation, const particle_generator& component_data);

        //DEBUG GIZMOS
        Ogre::SceneNode* gizmo_node;

        rendering_physics_debug debug_renderer;

		const std::string base_plane_mesh_name = "tasy_base_plane.mesh";
        void create_base_plane_mesh();
    };
}

#endif