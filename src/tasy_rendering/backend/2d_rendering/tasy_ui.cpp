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

// Materials
#include <OgreMaterial.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreMaterialManager.h>

namespace tasy {

    //TasyUI::TasyUI(int screen_width, int screen_height) : screen_width(screen_width), screen_height(screen_height) {}

    TasyUI::~TasyUI() {
        //if (overlay) {
        //    hideUI();
        //    overlay_manager->destroy(overlay);
        //}
        for (auto& overlay : overlays_per_scene) {
            overlay->hide();
            overlay_manager->destroy(overlay);
        }
        overlays_per_scene.clear();
    }
    void TasyUI::set_screen_size(int x, int y){
        screen_width = x;
        screen_height = y;
    }
    scene TasyUI::get_image_scene(image2d img)
    {
        return scene(img.id.read_meta<scene_id_trait>());
    }
    void TasyUI::initUI() {
        //if (!Ogre::OverlayManager::getSingletonPtr()) //{
        //    Ogre::OverlayManager();
        //}
        overlay_manager = &Ogre::OverlayManager::getSingleton();
        //overlay = overlay_manager->create(UI_name);
        //overlay->show();
    }

    image2d TasyUI::addImage(const scene image_scene, const std::string& texture_name, const float x, const float y, const float width, const float height, const bool visible, const bool center)
    {
        tasy::debugbreak_fail_if(image_scene >= overlays_per_scene.size(), "The scene the image was intended to be added is non existent");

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
        strncpy_s(image_struct.name, texture_name.c_str(), 32);

        // Configurar el panel
        panel->setMetricsMode(Ogre::GMM_PIXELS);
        update_image_pos_n_scale(image_struct, vec2_f32{ x,y }, vec2_f32{width,height}, center);

        // Asignar imagen al panel
        crearMaterial(texture_name);
        panel->setMaterialName(texture_name);

        // Añadir panel al overlay
        overlays_per_scene[image_scene]->add2D(panel);

        panel->setVisible(visible);

        return image_struct;
    }

    void TasyUI::erase_image(image2d img)
    {
        auto panel = ui_elems_storage.get_elem(img.id);
        overlays_per_scene[get_image_scene(img)]->remove2D(panel);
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

/*
    void TasyUI::addImage(tasy::image2d image, tasy::rect rect) {
        if (!overlay || !overlay_manager) {
            std::cerr << "UI no inicializada\n";
            tasy::debugbreak_message("UI no inicializada, pero se intento usar TasyUI::addImage(image2d,rect)");
            return;
        }

        // Convertir de [0–1] a pixeles
        float x = rect.position.x() * screen_width;
        float y = rect.position.y() * screen_height;
        float w = rect.scale.x() * screen_width;
        float h = rect.scale.y() * screen_height;

        // Crear panel
        Ogre::PanelOverlayElement* panel =
            static_cast<Ogre::PanelOverlayElement*>(
                overlay_manager->createOverlayElement(
                    "Panel",
                    "img" + std::to_string(element_counter)
                )
                );
        element_counter++;

        panel->setMetricsMode(Ogre::GMM_PIXELS);
        panel->setDimensions(w, h);

        // Centrado correcto
        if (rect.center)
            panel->setPosition(x - w * 0.5f, y - h * 0.5f);
        else
            panel->setPosition(x, y);

        // Material
        if (!crearMaterial(image.name)) {
            std::cerr << "Error material: " << image.name << "\n";
        }

        panel->setMaterialName(image.name);

        // Añadir al overlay
        overlay->add2D(panel);

        // DEBUG
        std::cout << "UI Image 2D añadida : " << image.name
            << " pos(" << x << "," << y << ") size(" << w << "," << h << ")\n";
    }
*/


    bool TasyUI::crearMaterial(std::string materialName) {
        Ogre::MaterialManager& matMgr = Ogre::MaterialManager::getSingleton();

        if (matMgr.resourceExists(materialName)) return true; // Comprobamos si existe el material

        // Creamos material
        Ogre::MaterialPtr mat = matMgr.create(
            materialName, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

        // Lo configuramos
        Ogre::Pass* pass = mat->getTechnique(0)->getPass(0);
        pass->setLightingEnabled(true); // lightning
        pass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA); // alpha blending
        pass->setDepthCheckEnabled(false); // depth check

        // Lo cargamos
        Ogre::TextureUnitState* tu = pass->createTextureUnitState();
        tu->setTextureName(materialName);

        if (!mat) {
            tasy::debugbreak_fail_message("Material \"" + materialName + "\"creation failed");
            return false;
        }

        mat->load();

        return true;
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

    void TasyUI::set_scene_as_active(const scene s)
    {
        for (int i = 0; i < s; ++i)
            overlays_per_scene.at(i)->hide();
        overlays_per_scene.at(s)->show();
        for (int i = s + 1; i < overlays_per_scene.size(); ++i)
            overlays_per_scene.at(i)->hide();
    }

    Ogre::Overlay* TasyUI::add_new_scene()
    {
        Ogre::Overlay* overlay = overlay_manager->create("overlay" + std::to_string(overlays_per_scene.size()));
        overlays_per_scene.push_back(overlay);
        ui_elems_storage.push_back_scene();

        return overlay;
    }
} // namespace tasy