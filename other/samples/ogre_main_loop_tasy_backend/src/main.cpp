#include <tasy_rendering_backend_ogre.hpp>
#include <ssr_compositor.hpp>

int main(){
    tasy::rendering_backend_ogre og = tasy::rendering_backend_ogre{};
    og.init_ogre();

    auto scene1 = og.push_back_scene();
    auto cam_node = og.create_node(scene1);
    auto cam_id = og.create_camera(cam_node, scene1);
    auto light_node = og.create_node(scene1);
    og.create_light(light_node, scene1);
    og.set_as_main_camera(cam_id, scene1);
    //auto 
    //og.createEntity()

    // TODO: enable again when viewport can be obtained
    // ssr_compositor compositor{};
    // compositor.init(
    //     *og.window->getViewport(0),
    //     Ogre::CompositorManager::getSingleton(),
    //     Ogre::MaterialManager::getSingleton(),
    //     Ogre::TextureManager::getSingleton()
    // );
    // compositor.enable_pipelines(*og.window->getViewport(0), Ogre::CompositorManager::getSingleton());

    while(og.update());
    // compositor.disable_pipelines(*og.window->getViewport(0), Ogre::CompositorManager::getSingleton());
    // compositor.deinit(
    //     *og.window->getViewport(0),
    //     Ogre::CompositorManager::getSingleton(),
    //     Ogre::MaterialManager::getSingleton(),
    //     Ogre::TextureManager::getSingleton()
    // );
    og.end_ogre();
}