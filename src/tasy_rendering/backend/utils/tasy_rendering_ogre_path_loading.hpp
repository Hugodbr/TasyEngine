#pragma once

#include <OgreResourceGroupManager.h>
#include <tasy_path_utilities.hpp>

namespace tasy{

    inline void add_path_to_ogre_resource_loading(const std::string& path){
        auto* rgm = Ogre::ResourceGroupManager::getSingletonPtr();
        const auto& only_path = extract_folder_path_from_file_path(path);//// Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME;
        const auto& group = only_path;
        std::cout << "Current Path is: " << tasy::get_current_path() << " adding " << only_path << " path to tasy rendering mesh and image loading registry" << '\n';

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
}