#ifndef TASY_UI_HPP
#define TASY_UI_HPP

#include <string>
#include "components/tasy_image2d.hpp"
#include "../tasy_rendering_types.hpp"
//#include <tasy_rect.hpp>
#include "tasy_error.hpp"
#include <tasy_scene_elem_storage.hpp>
#include <OgrePanelOverlayElement.h> // Si se usan paneles
#include <tasy_rect.hpp>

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
        //TasyUI(int screen_width, int screen_height);
        ~TasyUI();
        void initUI();
        // void addImage(tasy::image2d image);
        //void addImage(const scene image_scene, tasy::image2d image, tasy::rect rect); 
        image2d addImage(const scene image_scene, const std::string& name, const float x, const float y, const float width, const float height, const bool visible = false, const bool center=false);
        void erase_image(image2d);
        void show_image(image2d img, bool is_visible);
        void update_image_pos_n_scale(image2d, vec2_f32 pos, vec2_f32 scale, bool center);

        void change_image(image2d img, const std::string& new_texture_name);
        void change_image(image2d img);

        //bool inside_rect(const tasy::rect& rect, const int x_pixel, const int y_pixel);

        /*
        void clearUI();
        void showUI();
        void hideUI();
        */
        void set_scene_as_active(const scene s);

        Ogre::Overlay* add_new_scene();

        static bool crearMaterial(std::string materialName);

        void set_screen_size(int x, int y);

    private:
        scene get_image_scene(image2d);
        Ogre::OverlayManager* overlay_manager = nullptr;
        //int element_counter = 0;

        tasy::scene_element_storage<Ogre::PanelOverlayElement*> ui_elems_storage{};
        std::vector<Ogre::Overlay*> overlays_per_scene{};

        int screen_width = 0;
        int screen_height = 0;
    };
}
#endif