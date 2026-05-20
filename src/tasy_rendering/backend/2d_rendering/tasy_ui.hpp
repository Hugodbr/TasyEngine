#ifndef TASY_UI_HPP
#define TASY_UI_HPP

#include <string>
#include <utility>
#include "components/tasy_image2d.hpp"
#include "components/tasy_uitext.hpp"
#include "../tasy_rendering_types.hpp"
//#include <tasy_rect.hpp>
#include "tasy_error.hpp"
#include <tasy_scene_elem_storage.hpp>
#include <OgrePanelOverlayElement.h> // Si se usan paneles
#include <tasy_rect.hpp>
#include <OgreTextAreaOverlayElement.h>

// Ogre OverlaySystem
#include <OgreOverlaySystem.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTextAreaOverlayElement.h>
#include <OgrePanelOverlayElement.h>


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
    using panel_underlying_type = uint8_t;
    using panel = identifier<panel_underlying_type, identifier_traits, validity_traits>;
    class TasyUI {
    public:
        //TasyUI(int screen_width, int screen_height);
        ~TasyUI();
        void initUI();
        // void addImage(tasy::image2d image);
        //void addImage(const scene image_scene, tasy::image2d image, tasy::rect rect); 
        image2d add_image(const panel image_scene, const std::string& name, const float x, const float y, const float width, const float height, const bool visible = false, const bool center=false);
        void erase_image(image2d);
        void show_image(image2d img, bool is_visible);
        void update_image_pos_n_scale(image2d, vec2_f32 pos, vec2_f32 scale, bool center);

        void load_font(std::string font_path);
        tasy::uitext add_text(const panel pan, const tasy::uitext_descriptor& text, const float x, const float y, const float width, const float height, const bool center = false);
        void erase_text(uitext);
        void update_text_pos_n_scale(const tasy::uitext& text_cmp, vec2_f32 pos, vec2_f32 scale, bool center);

        void change_image(image2d img, const std::string& new_texture_name);
        void change_image(image2d img);
        
        //void clearUI();
        void show_all_panels();
        void hide_all_panels();
        
        void show_only_one_panel(const panel s);
        void show_panel(const panel s);
        void hide_panel(const panel s);
        void set_panel_as_visible(const panel s, bool visible = true);

        const panel add_new_panel(const bool initial_state_is_shown = false);
        void erase_panel(const panel);
        bool erase_panel_ok(const panel);

        void set_screen_size(int x, int y);

        bool is_panel_visible(const panel s);

        static void crearMaterial(const std::string &complete_path);
        Ogre::OverlaySystem* get_overlay_system();
    private:
        uint8_t z_order_current = 0;
        //UI-----------------------------------------------------------------------------------------
        Ogre::OverlaySystem* overlay_system = nullptr;
        panel get_image_panel(const image2d image);
        panel_underlying_type get_image_panel_idx(const image2d image);
        panel get_text_panel(const uitext image);
        panel_underlying_type get_text_panel_idx(const uitext image);
        Ogre::OverlayManager* overlay_manager = nullptr;
        //int element_counter = 0;

        tasy::scene_element_storage<Ogre::PanelOverlayElement*> ui_elems_storage{};
        tasy::scene_element_storage<Ogre::TextAreaOverlayElement*> text_ui_elems_storage{};
        std::vector<Ogre::Overlay*> panels{};
        std::vector<bool> active_panels{};
        identifier_allocator<panel> panel_allocator;

        int screen_width = 0;
        int screen_height = 0;

        std::vector<std::pair<std::string, std::string>> _loaded_fonts; // (name, group)
    };
}
#endif