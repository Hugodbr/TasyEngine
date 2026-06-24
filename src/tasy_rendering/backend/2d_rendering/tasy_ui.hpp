#ifndef TASY_UI_HPP
#define TASY_UI_HPP

#include <string>

#include <OgrePanelOverlayElement.h> 
#include <OgreTextAreaOverlayElement.h>

#include "components/tasy_image2d.hpp"
#include "components/tasy_uitext.hpp"
#include "../tasy_rendering_types.hpp"
#include "tasy_error.hpp"
#include <tasy_scene_elem_storage.hpp>
#include <tasy_rect.hpp>

namespace Ogre { class OverlayManager; class Overlay; }

/**
* @class TasyUI
*
*  OverlayManager (manager)
*     ↓
*  Overlay (main container to render)
*     ↓
*  OverlayContainer/Panel (element container)
*     ↓
*  OverlayElement (elements: image, text, etc.)
* 
* @note 
* The OverlayManager is the entry point to create and manage all the overlays
* The Overlay is the root container
* The Panels are groups of visual elements in the overlay
* The Overlay elements are added in the containers to create the UI
* 
* USE:
* To use this module, every TasyUI instance created will be a different UI, with its own overlay, to which we add panels and elements.
* To use a TasyUI instance, first we execute initUI() to create the overlay, and then we add the elements
*/
namespace tasy {
    using panel_underlying_type = uint8_t;
    using panel = identifier<panel_underlying_type, identifier_traits, validity_traits>;
    class TasyUI {
    public:
        ~TasyUI();
        void shutdown();
        void initUI();

        //Methods related to manage the images
        image2d add_image(const panel image_scene, const std::string& name, const float x, const float y, const float width, const float height, const bool visible = false, const bool center=false);
        void erase_image(image2d);
        void show_image(image2d img, bool is_visible);
        void update_image_pos_n_scale(image2d, vec2_f32 pos, vec2_f32 scale, bool center);
        void change_image(image2d img, const std::string& new_texture_name);
        void change_image(image2d img);

        //Methods related to manage the texts
        void load_font(std::string font_path);
        tasy::uitext add_text(const panel pan, const tasy::uitext_descriptor& text, const float x, const float y, const float width, const float height, const bool center = false);
        void erase_text(uitext);
        void update_text_pos_n_scale(const tasy::uitext& text_cmp, vec2_f32 pos, vec2_f32 scale, bool center);

        //Methods related to the visibility of the panels
        void show_all_panels();
        void hide_all_panels();
        void show_only_one_panel(const panel s);
        void show_panel(const panel s);
        void hide_panel(const panel s);
        void set_panel_as_visible(const panel s, bool visible = true);
        bool is_panel_visible(const panel s);

        //Methods related to the creation or elimination of panels
        const panel add_new_panel(const bool initial_state_is_shown = false);
        void erase_panel(const panel);
        bool erase_panel_ok(const panel);

        /// <summary>
        /// Sets screen size
        /// </summary>
        void set_screen_size(int x, int y);

        /// <summary>
        /// Create material using a .material file
        /// </summary>
        static void create_material(const std::string &complete_path);

    private:
        uint8_t z_order_current = 0;
        panel get_image_panel(const image2d image);
        panel_underlying_type get_image_panel_idx(const image2d image);
        panel get_text_panel(const uitext image);
        panel_underlying_type get_text_panel_idx(const uitext image);
        Ogre::OverlayManager* overlay_manager = nullptr;

        tasy::scene_element_storage<Ogre::PanelOverlayElement*> ui_elems_storage{};
        tasy::scene_element_storage<Ogre::TextAreaOverlayElement*> text_ui_elems_storage{};
        std::vector<Ogre::Overlay*> panels{};
        std::vector<bool> active_panels{};
        identifier_allocator<panel> panel_allocator;

        int screen_width = 0;
        int screen_height = 0;
    };
}
#endif