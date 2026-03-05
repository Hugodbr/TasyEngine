#ifndef TASY_UI_HPP
#define TASY_UI_HPP

#include <string>

namespace tasy {

    // Declaración anticipada
    struct image2d;
    class Ogre;
    class OverlayManager;
    class Overlay;

    /**
    * @class TasyUI
    *
    *  OverlayManager (gestor central)
    *     ↓
    *  Overlay (contenedor principal que se renderiza)
    *     ↓
    *  OverlayContainer/Panel (contenedor de elementos)
    *     ↓
    *  OverlayElement (imagen, texto, etc.)
    * 
    * @note El OverlayManager es el punto de entrada para crear y administrar todos los overlays.
    *       El Overlay actúa como contenedor raíz que se renderiza en pantalla.
    *       Los Panels agrupan elementos visuales dentro del overlay.
    *       Los OverlayElements (imágenes, textos) se añaden a los containers para formar la UI.
    */

    class TasyUI {
    public:
        TasyUI(int screen_width, int screen_height);
        ~TasyUI();
        void initUI(std::string UI_name);
        void addImage(std::string texture_name, Ogre::Real x, Ogre::Real y, Ogre::Real width, Ogre::Real height);
        void addImage(tasy::image2d image);

        void clearUI() { if (overlay) overlay->clear(); }
        void showUI() { if (overlay) overlay->show(); }
        void hideUI() { if (overlay) overlay->hide(); }

    private:
        void crearMaterial(std::string materialName);

        Ogre::OverlayManager* overlay_manager = nullptr;
        Ogre::Overlay* overlay = nullptr;
        int element_counter = 0;

        int screen_width = 0;
        int screen_height = 0;
    };
}

#endif