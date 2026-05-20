#include "tasy_ui.hpp"

#include <iostream>

// Ogre OverlaySystem
#include <OgreOverlaySystem.h>
#include <OgreOverlayManager.h>
#include <OgreOverlay.h>
#include <OgreOverlayContainer.h>
#include <OgreOverlayElement.h>
#include <OgreTextAreaOverlayElement.h> // Si se usa texto
#include <OgrePanelOverlayElement.h> // Si se usan paneles
#include "OgreResourceGroupManager.h"
#include <OgreRTShaderSystem.h>
#include <OgreFontManager.h>

// Materials
#include <OgreMaterial.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreMaterialManager.h>
#include <tasy_path_utilities.hpp>
#include "../utils/tasy_rendering_ogre_path_loading.hpp"
// #include <format>

namespace tasy {

    //TasyUI::TasyUI(int screen_width, int screen_height) : screen_width(screen_width), screen_height(screen_height) {}

    TasyUI::~TasyUI() {
        //if (overlay) {
        //    hideUI();
        //    overlay_manager->destroy(overlay);
        //}
        for (auto& overlay : panels) {
            overlay->hide();
            overlay_manager->destroy(overlay);
        }
        panels.clear();

        auto& fm = Ogre::FontManager::getSingleton();
        for (auto& [name, group] : _loaded_fonts) {
            // unload() must be called explicitly: Resource::~Resource does not call
            // unloadImpl(), so remove() alone leaves mTTFData (the raw TTF bytes) alive
            // even when the SharedPtr refcount hits zero.
            auto resource = fm.getByName(name, group);
            if (resource) resource->unload();
            fm.remove(name, group);
        }
        _loaded_fonts.clear();
        fm.destroyAllResourcePools();
        fm.unloadAll();

        delete overlay_system;
        overlay_system = nullptr;
    }
    void TasyUI::set_screen_size(int x, int y){
        screen_width = x;
        screen_height = y;
    }
    bool TasyUI::is_panel_visible(const panel sus)
    {
        const auto s = sus.read_index();
        debugbreak_fail_if(s >= panels.size(), "El panel escogido no existe");
        return active_panels.at(s);
    }
    panel TasyUI::get_image_panel(const image2d image)
    {
        return panel{ get_image_panel_idx(image)};
    }
    panel_underlying_type TasyUI::get_image_panel_idx(const image2d image)
    {
        return (panel_underlying_type)image.id.read_meta<scene_id_trait>();
    }
    panel TasyUI::get_text_panel(const uitext text)
    {
        return panel{ get_text_panel_idx(text) };
    }
    panel_underlying_type TasyUI::get_text_panel_idx(const uitext text)
    {
        return (panel_underlying_type)text.id.read_meta<scene_id_trait>();
    }
    void TasyUI::initUI() {
        //if (!Ogre::OverlayManager::getSingletonPtr()) //{
        //    Ogre::OverlayManager();
        //}
        overlay_system = new Ogre::OverlaySystem();
        overlay_manager = &Ogre::OverlayManager::getSingleton();
        //overlay = overlay_manager->create(UI_name);
        //overlay->show();
    }

    image2d TasyUI::add_image(const panel sus, const std::string& texture_name, const float x, const float y, const float width, const float height, const bool visible, const bool center)
    {
        const auto image_scene = sus.read_index();
        tasy::debugbreak_fail_if(image_scene >= panels.size(), "The scene the image was intended to be added is non existent");

        // Panel es contenedor visual que se añade después a un overlay
        // createOverlayElement devuelve un OverlayElement*, y Ogre recomienda
        // hacer un static_cast a PanelOverlayElement* para acceder a sus propiedades 2D
        auto unique_identifier = ui_elems_storage.insert_element(static_cast<Ogre::PanelOverlayElement*>
            (overlay_manager->createOverlayElement("Panel", "img" + std::to_string(image_scene) + "_" + std::to_string(ui_elems_storage.get_n_elems_in_scene(image_scene)))), image_scene);
        Ogre::PanelOverlayElement* panel = ui_elems_storage.get_elem(unique_identifier);

        //CMP CREATE
        image2d image_struct{};
        image_struct.id = unique_identifier;
        image_struct.visible = visible;
        image_struct.name = texture_name;

        // Configurar el panel
        panel->setMetricsMode(Ogre::GMM_PIXELS);
        update_image_pos_n_scale(image_struct, vec2_f32{ x,y }, vec2_f32{width,height}, center);

        // Asignar imagen al panel
        change_image(image_struct, texture_name);

        // Añadir panel al overlay
        panels[image_scene]->add2D(panel);

        panel->setVisible(visible);

        return image_struct;
    }

    void TasyUI::erase_image(image2d img)
    {
        auto panel = ui_elems_storage.get_elem(img.id);
        panels[get_image_panel_idx(img)]->remove2D(panel);
        overlay_manager->destroyOverlayElement(panel);
        ui_elems_storage.erase_elem(img.id);
    }

    void TasyUI::show_image(image2d img, bool is_visible)
    {
        auto panel = ui_elems_storage.get_elem(img.id);
        panel->setVisible(is_visible);
    }

    void TasyUI::update_image_pos_n_scale(image2d img, vec2_f32 pos, vec2_f32 scale, bool center)
    {
        auto panel = ui_elems_storage.get_elem(img.id);

        panel->setDimensions(scale.x() * screen_width, scale.y()* screen_height);

        if (center) panel->setPosition(pos.x() * screen_width - scale.x()* screen_width / 2, pos.y() * screen_height - scale.y() * screen_height / 2);
        else panel->setPosition(pos.x() * screen_width, pos.y() * screen_height);
    }

    void TasyUI::load_font(std::string font_path)
    {
        auto only_path = extract_folder_path_from_file_path(font_path);
        
        auto& fm = Ogre::FontManager::getSingleton();
        if (fm.resourceExists(font_path, only_path)) return;

        std::cout << "Loading font: " + font_path << " from group " + only_path + "\n";

        auto font = fm.create(
            font_path,
            only_path
        );
        font->setType(Ogre::FT_TRUETYPE);
        font->setSource(extract_file_name_from_file_path(font_path));
        font->setTrueTypeSize(18);
        font->setTrueTypeResolution(96);

        font->load();
        _loaded_fonts.emplace_back(font_path, only_path);
    }

    tasy::uitext TasyUI::add_text(const panel pan, const tasy::uitext_descriptor& text, const float x, const float y, const float width, const float height, const bool center)
    {
        const auto image_scene = pan.read_index();
        tasy::debugbreak_fail_if(image_scene >= panels.size(), "The scene the image was intended to be added is non existent");

        auto* container = static_cast<Ogre::OverlayContainer*>(
            overlay_manager->createOverlayElement(
                "Panel",
                "panel_containe_of_textr_" + std::to_string(image_scene) + "_" + std::to_string(text_ui_elems_storage.get_n_elems_in_scene(image_scene))
            ));
        
        // Panel es contenedor visual que se añade después a un overlay
        // createOverlayElement devuelve un OverlayElement*, y Ogre recomienda
        // hacer un static_cast a PanelOverlayElement* para acceder a sus propiedades 2D
        auto unique_identifier = text_ui_elems_storage.insert_element(static_cast<Ogre::TextAreaOverlayElement*>(
            overlay_manager->createOverlayElement(
                "TextArea", 
                "text" + std::to_string(image_scene) + "_" + std::to_string(text_ui_elems_storage.get_n_elems_in_scene(image_scene))
            )),
            image_scene
        );
        Ogre::TextAreaOverlayElement* text_element = text_ui_elems_storage.get_elem(unique_identifier);
        
        container->addChild(text_element);
        container->setVisible(true);
        
        text_element->setMetricsMode(Ogre::GMM_PIXELS);
        const auto result = uitext{
            .color = text.color,
            .font_size = text.font_size,
            .id = unique_identifier,
            .text = text.text,
            .font_path = text.font_path,
            .visible = text.visible
        };

        update_text_pos_n_scale(result, vec2_f32{ x,y }, vec2_f32{ width,height }, center);
        // Añadir panel al overlay
        panels[image_scene]->add2D(container);
        text_element->setVisible(result.visible);
        return result;
    }
    void TasyUI::erase_text(uitext txt) {
        auto panel = text_ui_elems_storage.get_elem(txt.id);
        auto parent_pan = panel->getParent();
        panels[get_text_panel_idx(txt)]->remove2D(panel->getParent());
        overlay_manager->destroyOverlayElement(panel);
        overlay_manager->destroyOverlayElement(parent_pan);
        text_ui_elems_storage.erase_elem(txt.id);
    }

    void TasyUI::update_text_pos_n_scale(const tasy::uitext& text_cmp, vec2_f32 pos, vec2_f32 scale, bool center) {
        auto text = text_ui_elems_storage.get_elem(text_cmp.id);

        //UPDATE REST
        text->setFontName(make_string(text_cmp.font_path), extract_folder_path_from_file_path(make_string(text_cmp.font_path)));
        text->setColour(
            Ogre::ColourValue(
                text_cmp.color.x(),
                text_cmp.color.y(),
                text_cmp.color.z(),
                text_cmp.color.w()
            )
        );
        text->setCaption(tasy::make_string(text_cmp.text));
        text->setCharHeight(text_cmp.font_size);
        text->setVisible(text_cmp.visible);

        //UPDATE POS N SCALE
        text->setDimensions(scale.x() * screen_width, scale.y() * screen_height);

        if (center) text->setPosition(pos.x() * screen_width - scale.x() * screen_width / 2, pos.y() * screen_height - scale.y() * screen_height / 2);
        else text->setPosition(pos.x() * screen_width, pos.y() * screen_height);
    }

    void TasyUI::change_image(image2d img, const std::string& new_texture_name)
    {
        Ogre::PanelOverlayElement* panel = ui_elems_storage.get_elem(img.id);

        add_path_to_ogre_resource_loading(new_texture_name);
        crearMaterial(new_texture_name);
		auto only_image_name = tasy::extract_file_name_from_file_path(new_texture_name);
        auto grp = Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME;// tasy::extract_folder_path_from_file_path(new_texture_name);
        panel->setMaterialName(only_image_name, grp);
    }
    void TasyUI::change_image(image2d img)
    {

        change_image(img, tasy::make_string(img.name));
    }
    void TasyUI::crearMaterial(const std::string &complete_path) {
        Ogre::MaterialManager& matMgr = Ogre::MaterialManager::getSingleton();
        const std::string materialName = tasy::extract_file_name_from_file_path(complete_path);
        if (matMgr.resourceExists(materialName, Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME)) {
            return; // Comprobamos si existe el material
        }

        const std::string grp = tasy::extract_folder_path_from_file_path(complete_path);
        // Creamos material
        Ogre::MaterialPtr mat = matMgr.create(
            materialName, 
            grp
        );

        Ogre::Pass* pass = mat->getTechnique(0)->getPass(0);
        pass->setLightingEnabled(false); // lightning
        pass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA); // alpha blending
        pass->setDepthCheckEnabled(false); // depth check
        pass->setDepthWriteEnabled(false);

        Ogre::TextureUnitState* tu = pass->createTextureUnitState();
        tu->setTextureName(materialName);
        

        if (!mat) {
            tasy::debugbreak_fail_message("Material \"" + materialName + "\"creation failed");
        }
        mat->load();
    }
    Ogre::OverlaySystem* TasyUI::get_overlay_system()
    {
        return overlay_system;
    }
    /*
    void TasyUI::clearUI() {
        //if (overlay) overlay->clear();
        //We reset the count
        element_counter = 0;
    }

    void TasyUI::showUI() {
        //if (overlay) overlay->show();
    }

    void TasyUI::hideUI() {
        //if (overlay) overlay->hide();
    }
    */

    void TasyUI::show_all_panels()
    {
        int i = 0;
        for (Ogre::Overlay* over : panels) {
            over->show();
            active_panels.at(i++) = true;
        }
    }

    void TasyUI::hide_all_panels()
    {
        int i = 0;
        for (Ogre::Overlay* over : panels) {
            over->hide();
            active_panels.at(i++) = false;
        }
    }

    void TasyUI::show_only_one_panel(const panel sus)
    {
        const auto s = sus.read_index();
        debugbreak_fail_if(s >= panels.size(), "El panel escogido no existe");

        for (int i = 0; i < s; ++i) {
            panels.at(i)->hide();
            active_panels.at(i) = false;
        }
        panels.at(s)->show();
        active_panels.at(s) = true;
        for (std::size_t i = s + 1; i < panels.size(); ++i) {
            panels.at(i)->hide();
            active_panels.at(i) = false;
        }
    }

    void TasyUI::show_panel(const panel sus)
    {
        const auto panel = sus.read_index();
        debugbreak_fail_if(panel >= panels.size(), "El panel escogido no existe");
        panels.at(panel)->show();
        active_panels.at(panel) = true;
    }

    void TasyUI::hide_panel(const panel sus)
    {
        const auto panel = sus.read_index();
        debugbreak_fail_if(panel >= panels.size(), "El panel escogido no existe");
        panels.at(panel)->hide();
        active_panels.at(panel) = false;
    }

    void TasyUI::set_panel_as_visible(const panel s, bool visible)
    {
        const auto panel = s.read_index();
        debugbreak_fail_if(panel >= panels.size(), "El panel escogido no existe");
        panels.at(panel)->setVisible(visible);
        active_panels.at(panel) = visible;
    }

    const panel TasyUI::add_new_panel(const bool initial_state_is_visible)
    {
        const panel panel_id = panel_allocator.allocate();
        const auto pan = panel_id.read_index();

        Ogre::Overlay* overlay = overlay_manager->create("overlay" + std::to_string(pan));

        overlay->show();
        overlay->setVisible(initial_state_is_visible);
        
        //new panel needs to be created
        if (pan >= panels.size()) {
            panels.push_back(overlay);
            overlay->setZOrder(z_order_current++);
            active_panels.push_back(initial_state_is_visible);
            ui_elems_storage.push_back_scene();
            text_ui_elems_storage.push_back_scene();
        }
        //reuse one
        else {
            panels.at(pan) = overlay;
            overlay->setZOrder(z_order_current++);
            active_panels.at(pan) = initial_state_is_visible;
        }

        return panel_id;
    }
    void TasyUI::erase_panel(const panel panel)
    {
        const auto pan = panel.read_index();
        tasy::debugbreak_fail_if(pan >= panels.size(), "Panel accessed does not exist");
        tasy::debugbreak_fail_if(ui_elems_storage.get_n_elems_in_scene(pan)!=0, "Panel accessed contains elemes, they need to be erased first");

        panel_allocator.free(panel);
        overlay_manager->destroy(panels.at(pan));
        panels.at(pan) = nullptr;
        --z_order_current;
    }
    bool TasyUI::erase_panel_ok(const panel panel) {
        const auto pan = panel.read_index();
        if (pan >= panels.size()) {
            return false;
        }
        tasy::debugbreak_fail_if(
            ui_elems_storage.get_n_elems_in_scene(pan)!=0,
            "Panel accessed contains elemes ({}), they need to be erased first"
        );

        panel_allocator.free(panel);
        overlay_manager->destroy(panels.at(pan));
        panels.at(pan) = nullptr;
        --z_order_current;
        return true;
    }
} // namespace tasy