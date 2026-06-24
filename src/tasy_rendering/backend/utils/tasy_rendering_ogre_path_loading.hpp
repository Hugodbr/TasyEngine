#pragma once

#include <OgreResourceGroupManager.h>
#include <tasy_path_utilities.hpp>

namespace tasy{
    inline void add_path_to_ogre_resource_loading(const std::string& path){
        auto* rgm = Ogre::ResourceGroupManager::getSingletonPtr();
        const auto& only_path = extract_folder_path_from_file_path(path);
        const auto& group = only_path;

        if (!rgm->resourceGroupExists(group)) {
            rgm->createResourceGroup(group);
        }

        if (!rgm->resourceLocationExists(only_path, group)) {
            rgm->addResourceLocation(only_path, "FileSystem", group);
        }

        // If the group was already initialised earlier, newly added scripts may not
        // be available yet unless you initialise the new location / group again.
        if (!rgm->isResourceGroupInitialised(group)) {
            rgm->initialiseResourceGroup(group);
        }
    }

    inline std::string default_tasy_ogre_grp = "tasy_engine_base_assets";

    inline bool already_loaded_default_resources = false;

    inline void load_default_resources() {
        if (already_loaded_default_resources)
            debugbreak_fail_message("[tasy_rendering_ogre_path_loading:load_default_resources] This function is being called twice. That should never happen");

        auto* rgm = Ogre::ResourceGroupManager::getSingletonPtr();
		auto group = default_tasy_ogre_grp;

        if (!rgm->resourceGroupExists(group)) {
            rgm->createResourceGroup(group);
        }

        if (!rgm->resourceLocationExists(group, group)) {
            rgm->addResourceLocation(group, "FileSystem", group, false);
        }

        if (!rgm->isResourceGroupInitialised(group)) {
            rgm->initialiseResourceGroup(group);
        }
        already_loaded_default_resources = true;
    }
}