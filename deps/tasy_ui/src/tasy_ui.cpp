#include "tasy_ui.hpp"
#include <iostream>

namespace tasy
{
    TasyUI::TasyUI() : overlay_manager(&Ogre::OverlayManager::getSingleton()) { }

    TasyUI::~TasyUI() {
        if (overlay) {
            hideUI();
            overlay_manager->destroy(overlay);
        }
    }

    void TasyUI::initUI(std::string UI_name) {
        overlay = overlay_manager->create(UI_name);
        overlay->show();
    }

    void TasyUI::addImage(std::string texture_name, Ogre::Real x, Ogre::Real y, Ogre::Real width, Ogre::Real height)
    {
        // Panel es contenedor visual que se añade después a un overlay
        // createOverlayElement devuelve un OverlayElement*, y Ogre recomienda
        // hacer un static_cast a PanelOverlayElement* para acceder a sus propiedades 2D
        Ogre::PanelOverlayElement* panel = static_cast<Ogre::PanelOverlayElement*>
            (overlay_manager->createOverlayElement("Panel", "img" + std::to_string(element_counter)));
        element_counter++;

        // Configurar el panel
        panel->setMetricsMode(Ogre::GMM_PIXELS);
        panel->setPosition(x, y);
        panel->setDimensions(width, height);

        // Asignar imagen al panel
        crearMaterial(texture_name);
        panel->setMaterialName(texture_name);

        // Añadir panel al overlay
        overlay->add2D(panel);
    }

    void TasyUI::crearMaterial(std::string materialName) {
        Ogre::MaterialManager& matMgr = Ogre::MaterialManager::getSingleton();
        
        if (matMgr.resourceExists(materialName)) return; // Comprobamos si existe el material
        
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
        mat->load();
    }
}