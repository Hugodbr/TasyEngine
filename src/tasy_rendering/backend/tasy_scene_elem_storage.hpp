#pragma once

#include <vector>
#include "tasy_identifier_allocator.hpp"
#include <Ogre.h>
#include "tasy_rendering_types.hpp"
#include <tasy_registry.hpp>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANT: is very possible you won't need this. tasy_rendering_backend_ogre.hpp uses these types and returns them when necessary.
 * For more information, look at tasy_rendering_backend_ogre.hpp to see the functions that the user will need,
 * Is a storage for objects in ogre scenes, normally stored as pointers
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
*/

namespace tasy{
template<typename T>
struct scene_element_storage{
    size_t get_n_elems_in_scene(const scene_id_t);

    std::vector<std::vector<T>> nodes_per_scene{};

    std::vector<tasy::registry<rendering_scene_object_identifier>> id_allocator_per_scene{};

    /// <summary>
    /// Does not erase the scene, it only eliminates the scene_node pointers of all the elements of that scene 
    /// </summary>
    void pop_back_scene();

    /// <summary>
    /// Does not create the scene, it only allows to save elements of that scene into this structure 
    /// </summary>
    void push_back_scene();

    /// <summary>
    /// Uses pop_back_scene and push_back_scene until the number of scenes is equal to n 
    /// </summary>
    void update_scene_count(std::size_t n);

    /// <summary>
    /// Returns the position in which the ogre scene node was stored. That position is relative to its scene
    /// </summary>
    rendering_scene_object_identifier insert_element(T node_ptr, const scene_id_t scene_id);

    /// <summary>
    /// Erases an scene node of a given scene by scene_node_id
    /// This function will throw an error if there was no valid scene_node at that location
    /// </summary>
    void erase_elem(const rendering_scene_object_identifier node_id);

    /// <summary>
    /// Returns pointer to the scene_node with given node_id in scene
    /// </summary>
    T get_elem(const rendering_scene_object_identifier node_id) const;
    inline size_t size() {
        return nodes_per_scene.size();
    }

private:
    /// <summary>
    /// Returns the scene in which the given element lives
    /// </summary>
    scene_id_t find_node_scene(rendering_scene_object_identifier node) const;
};

    template<typename T>
    rendering_scene_object_identifier scene_element_storage<T>::insert_element(T s, const scene_id_t scene_id){
        std::vector<T>& v = nodes_per_scene.at(scene_id);
		
        auto& registry = id_allocator_per_scene.at(scene_id);
        //takes free id
        size_t aux = registry.allocate_identifier();
		//registers id
        registry.register_identifier(aux);
        //uses new meta_data
        auto position_for_new_scene_node = registry.get_identifier_registered_expect(aux);

        position_for_new_scene_node.write_meta<scene_id_trait>(scene_id);
        const auto position_index = position_for_new_scene_node.read_index();
        if(position_index == v.size())
            v.push_back(s);
        else{
            auto& ogre_node = v.at(position_index);
            if(ogre_node!=nullptr){
                assert(false && "Error: inserting Ogre::SceneNode* at non nullptr location in call to tasy::insert_scene_node in tasy_ogre_node_storage line 40");
                exit(EXIT_FAILURE);
            }
            ogre_node = s;
        }
        return position_for_new_scene_node;
    }

    template<typename T>
    T scene_element_storage<T>::get_elem(const rendering_scene_object_identifier node_id) const {
        scene_id_t scene_id = find_node_scene(node_id);
        auto ogre_node = nodes_per_scene.at(scene_id).at(node_id.read_index());
        if(ogre_node==nullptr){
            assert(false && "The node [node_storage::get_ogre_node] is searching for has previously been destroyed");
            exit(EXIT_FAILURE);
        }
        return ogre_node;
    }

    template<typename T>
    inline size_t scene_element_storage<T>::get_n_elems_in_scene(const scene_id_t scene_id)
    {
        return nodes_per_scene.at(scene_id).size();
    }

    template <typename T>
    void scene_element_storage<T>::pop_back_scene(){
        nodes_per_scene.pop_back();
        id_allocator_per_scene.pop_back();
    }

    template<typename T>
    void scene_element_storage<T>::push_back_scene(){
        nodes_per_scene.emplace_back();
        id_allocator_per_scene.emplace_back();
    }
    
    template<typename T>
    void scene_element_storage<T>::update_scene_count(std::size_t n){
        while(n < nodes_per_scene.size()){
            pop_back_scene();
        }
        while(n > nodes_per_scene.size()){
            push_back_scene();
        }
    }

    template<typename T>
    void scene_element_storage<T>::erase_elem(const rendering_scene_object_identifier node_id){
        scene_id_t scene_id = find_node_scene(node_id);
        std::vector<T>& v = nodes_per_scene.at(scene_id);
        T& ogre_node = v.at(node_id.read_index());
        if(ogre_node==nullptr){
            assert(false && "Error: erasing non existing scene node at scene_node_id location in call to [tasy::erase_scene_node] in tasy_ogre_node_storage line 50");
            exit(EXIT_FAILURE);
        }
        auto& registry = id_allocator_per_scene.at(scene_id);
		auto id_before_deregister = registry.get_identifier_registered_expect(node_id.raw());
        registry.unregister_identifier(id_before_deregister.raw());
		auto id_after_deregister = registry.get_identifier_unregistered_expect(id_before_deregister.raw());
        registry.free_identifier(id_after_deregister.raw());
        
        if (v.size() == 1) v = std::vector<T>(0);
        else ogre_node = nullptr;
    }

    template <typename T>
    scene_id_t scene_element_storage<T>::find_node_scene(rendering_scene_object_identifier node) const{
        return (scene_id_t) node.read_meta<scene_id_trait>();
    }
}