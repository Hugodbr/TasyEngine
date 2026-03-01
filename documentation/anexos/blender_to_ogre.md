# Flujo de trabajo Blender --> Ogre

## Pasos antes de la exportación
* Cada objeto que haya en la jerarquía se exportará como un solo ".mesh" (unir objetos con Ctrl+J)
(Ignorar si no hay errores en la exportación)
* Prevención de errores 1: Seleccionar los objetos a exportar y presionar Ctrl+A
* Prevención de errores 2: En modo de edición de un objeto, seleccionar todo (A) y:
    - Mesh -> Clean Up -> Merge by Distance (elimina vértices duplicados)
    - Mesh -> Normals -> Recalculate Outside (arregla normales)

## Requisitos
* Descargar el add-on de Blender [blender2ogre](https://github.com/OGRECave/blender2ogre) (Latest Release, Source code en .zip).
* Descomprimimos y copiamos la carpeta "blender2ogre-X.X.X\io_ogre" dentro de la carpeta "scripts\addons" de la versión de Blender ("C:\Users\Usuario\AppData\Roaming\Blender Foundation\Blender\X.X\scripts\addons").
* Ahora descargaremos el paquete [OgreCommandLineTools](https://forum.rigsofrods.org/resources/ogre-command-line-tools.967/version/1327/download) y lo guardaremos en un lugar accesible (lo referenciaremos después desde Blender).
* Ogre Mesh Viewer (Opcional): [ogre-meshviewer_26.01-win64.zip](https://github.com/OGRECave/ogre-meshviewer/releases/tag/26.01) (sirve para abrir las mallas exportadas más adelante).
* En Blender, Edit -> Preferences -> Add-ons. Activamos el add-on de Ogre.
* Extendemos el add-on de Ogre y enlazamos estos 3 campos: `OGRETOOLS_XML_CONVERTER` (OgreXMLConverter.exe), `OGRETOOLS_MESH_UPGRADER` (OgreMeshUpgrader.exe), `MESH_PREVIEWER` (ogre-meshviewer.bat).

## Proceso
* Por último, seleccionamos el objeto a seleccionar, y lo exportamos con Ogre.
* Hay opción para exportar: La malla, el material, la escena, animacion/es...

## Enlaces
Más información en la wiki de Ogre:
- https://wiki.ogre3d.org/Blender+to+Ogre
- https://wiki.ogre3d.org/Complete+Guide:+Exporting+Blender+To+Ogre
- https://wiki.ogre3d.org/Tools%3A+Blender
---
---
# Trabajo en Ogre
## Meshes y materiales
* Cada ".mesh" guarda dentro el nombre del material que utiliza. Este nombre se encuentra dentro del archivo ".material" (permitiéndonos cambiar así los nombres de ambos archivos para, por ejemplo, hacerlos coincidir)
* Deberemos cambiar el `resources.cfg` del proyecto para que incluya la ruta (relativa desde el .exe, o absoluta) a las meshes, materiales, animaciones...
    - Ejemplo:
        ```
        [General]
        FileSystem=../../OgreDebug/materials
        ```
## Animaciones