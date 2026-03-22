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

#include "components/tasy_image2d.hpp"

namespace tasy {

    TasyUI::TasyUI(int screen_width, int screen_height) : screen_width(screen_width), screen_height(screen_height) {}

    TasyUI::~TasyUI() {
        if (overlay) {
            hideUI();
            overlay_manager->destroy(overlay);
        }
    }

    void TasyUI::initUI(std::string UI_name) {
        //if (!Ogre::OverlayManager::getSingletonPtr()) {
        //    singleton = Ogre::OverlayManager();
        //}
        overlay_manager = &Ogre::OverlayManager::getSingleton();
        overlay = overlay_manager->create(UI_name);
        overlay->show();
    }

    void TasyUI::addImage(const char texture_name[32], float x, float y, float width, float height, bool center)
    {
        // Panel es contenedor visual que se añade después a un overlay
        // createOverlayElement devuelve un OverlayElement*, y Ogre recomienda
        // hacer un static_cast a PanelOverlayElement* para acceder a sus propiedades 2D
        Ogre::PanelOverlayElement* panel = static_cast<Ogre::PanelOverlayElement*>
            (overlay_manager->createOverlayElement("Panel", "img" + std::to_string(element_counter)));
        element_counter++;

        // Configurar el panel
        panel->setMetricsMode(Ogre::GMM_PIXELS);
        panel->setDimensions(width * screen_width, height * screen_height);
        if (center) panel->setPosition(x * screen_width - width * screen_width / 2, y * screen_height - height * screen_height / 2);
        else panel->setPosition(x * screen_width, y * screen_height);

        // Asignar imagen al panel
        crearMaterial(texture_name);
        panel->setMaterialName(texture_name);

        // Añadir panel al overlay
        overlay->add2D(panel);
    }

    void TasyUI::addImage(const char texture_name[32], float x, float y, float width, float height) {
        addImage(texture_name, x, y, width, height, false);
    }

    //void TasyUI::addImage(tasy::image2d image) {
    //    addImage(image.name, image.position.x(), image.position.y(), image.scale.x(), image.scale.y(), image.center);
    //}

    void TasyUI::addImage(tasy::image2d image, tasy::rect rect) {
        if (!overlay || !overlay_manager) {
            std::cerr << "UI no inicializada\n";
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

    void TasyUI::clearUI() {
        if (overlay) overlay->clear();
        //We reset the count
        element_counter = 0;
    }

    void TasyUI::showUI() {
        if (overlay) overlay->show();
    }

    void TasyUI::hideUI() {
        if (overlay) overlay->hide();
    }

} // namespace tasy