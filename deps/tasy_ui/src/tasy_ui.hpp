#ifndef TASY_UI_HPP
#define TASY_UI_HPP

// Ogre OverlaySystem
#include <Overlay/OgreOverlaySystem.h>
#include <Overlay/OgreOverlayManager.h>
#include <Overlay/OgreOverlay.h>
#include <Overlay/OgreOverlayContainer.h>
#include <Overlay/OgreOverlayElement.h>
#include <Overlay/OgreTextAreaOverlayElement.h> // Si se usa texto
#include <Overlay/OgrePanelOverlayElement.h> // Si se usan paneles

namespace tasy{
    void init_ui(void);
    void update_ui(void);

    void add_ui_element(void);
    // Botones?
}

#endif