#ifndef TASY_UI_HPP
#define TASY_UI_HPP

#include <string>
#include "components/tasy_image2d.hpp"
#include <../../tasy_ecs/components/tasy_rect.hpp>
#include "tasy_error.hpp"

// Declaración anticipada
namespace Ogre { class OverlayManager; class Overlay; }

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
* 
* 
* USO:
* Para usar este módulo, cada intancia de TasyUI que se cree será una UI diferente, con su propio overlay, al que se añadirán los paneles.
* Para usar una instancia de TasyUI, primero se debe llamar a initUI() para crear el overlay, y luego se pueden añadir imágenes con addImage().
* Para mostrar u ocultar la UI, se pueden usar showUI() y hideUI().
*/
namespace tasy {

    class TasyUI {
    public:
        TasyUI(int screen_width, int screen_height);
        ~TasyUI();
        void initUI(std::string UI_name);
        // void addImage(tasy::image2d image);
        void addImage(tasy::image2d image, tasy::rect rect); 
        void addImage(const char texture_name[32], float x, float y, float width, float height);
        void addImage(const char texture_name[32], float x, float y, float width, float height, bool center);

        void clearUI();
        void showUI();
        void hideUI();

        static bool crearMaterial(std::string materialName);

    private:
        Ogre::OverlayManager* overlay_manager = nullptr;
        Ogre::Overlay* overlay = nullptr;
        int element_counter = 0;

        int screen_width = 0;
        int screen_height = 0;
    };
}
#endif