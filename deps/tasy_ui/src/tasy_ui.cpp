#include "tasy_ui.hpp"

namespace tasy
{
    void init_ui(void) {
        Ogre::OverlayManager& overlay_manager = Ogre::OverlayManager::getSingleton();
        // Create overlay
        Ogre::Overlay* overlay = overlay_manager.create("MyOverlay");

        // Create a panel
        auto panel = static_cast<Ogre::OverlayContainer*>(overlay_manager.createOverlayElement("Panel", "MyPanel"));
        panel->setMetricsMode(Ogre::GMM_PIXELS);
        panel->setPosition(10, 10);
        panel->setDimensions(200, 50);

        // Add to overlay and show
        overlay->add2D(panel);
        overlay->show();
    }
}