#include <tasy_rendering_backend_ogre.hpp>
#include <ssr_compositor.hpp>

int main(){
    tasy::rendering_backend_ogre og = tasy::rendering_backend_ogre{};
    og.init_ogre();
    ssr_compositor compositor{};
    compositor.init(
        *og.window->getViewport(0),
        Ogre::CompositorManager::getSingleton(),
        Ogre::MaterialManager::getSingleton(),
        Ogre::TextureManager::getSingleton()
    );
    compositor.enable_pipelines(*og.window->getViewport(0), Ogre::CompositorManager::getSingleton());
    while(og.update());
    compositor.disable_pipelines(*og.window->getViewport(0), Ogre::CompositorManager::getSingleton());
    compositor.deinit(
        *og.window->getViewport(0),
        Ogre::CompositorManager::getSingleton(),
        Ogre::MaterialManager::getSingleton(),
        Ogre::TextureManager::getSingleton()
    );
    og.end_ogre();
}