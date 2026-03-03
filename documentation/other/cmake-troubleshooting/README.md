# Uso de CMake y solución de problemas

Este documento intenta guiar al usuario para usar CMake como herramienta de construcción de C++ en proyectos del equipo La Torre.

Se intenta que esta guía sea mínima pero suficiente para cubir los casos más comunes y resolver los problemas más frecuentes que pueden surgir al usar CMake.

## Materiales de referencia

Es recomendable tener estas fuentes de referencia y ayuda a mano para resolver cualquier problema que pueda surgir al usar CMake y aprender a usarlo mejor:

- [CMake Documentation](https://cmake.org/cmake/help/latest/)
- [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)
- [How to build with CMake](../../../documentation/ekamc/README.md) by C(hicho)Make

## Archivos *preset*

Para falicitar la configuración de CMake y personalizarla a cada sistema, compilador y arquitectura recomiendo acompañar cada `CMakeLists.txt` con un archivo `CMakePresets.json` de configuración.

Además, junto a este, también es importante añadir un archivo `CMakeUserPresets.json` para que cada usuario pueda personalizar su configuración sin afectar a los demás. En este sí podemos especificar un compilador específico, como `clang`, por ejemplo; o un generador de *build files*, como `Ninja`, específico para nuestro sistema operativo.

Para ver un ejemplo de que tipo de campos se pueden configurar en estos archivos, puedes consultar la documentación oficial de CMake sobre [CMakePresets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html). O también puedes consultar el ejemplo de [`CMakePresets.json`](../../../documentation/ekamc/CMakePresets.json) y [`CMakeUserPresets.json`](../../../documentation/ekamc/CMakeUserPresets.json) que se encuentran en el repositorio de `ECStasy`.

## Flujos de trabajo

Para explicar los posibles flujos de trabajo, vamos a tener archivos `CMakePresets.json` y `CMakeUserPresets.json` junto a los cmake que ejecutemos en los ejemplos. Si se quiere prescindir de tener *presets* consultad [`How to build with CMake`](../../../documentation/ekamc/README.md)`by C(hicho)Make`.

### Flujo de trabajo por consola

El software CMake funciona como ejecutable de consola. **Esta es la manera más fiable de usar cmake en proyectos complejos**. Pues todos los comandos son explícitos y reproducibles, y no dependen de la configuración de un IDE o de plugins.

#### Paso de configuración por consola

El primer paso para usar CMake es configurar el proyecto. Esto se hace ejecutando el comando `cmake` en la raíz del proyecto, indicando la ruta al directorio donde se encuentran los archivos `CMakeLists.txt`, o estando ya en este directorio.

```bash
cmake -S <path-to-source> --preset <preset-name>
```

Ó

```bash
cd <path-to-source>
cmake --preset <preset-name>
```

Dónde `<preset-name>` es el nombre del preset que queremos usar para configurar el proyecto. Este preset debe estar definido en el archivo `CMakePresets.json` o `CMakeUserPresets.json`.

Y `<path-to-source>` es la ruta al directorio donde se encuentran los archivos `CMakeLists.txt`. Si estamos ya en este directorio, podemos omitir el argumento `-S`.

La configuración debe ocurrir sin errores para pasar al siguiente paso, que es la construcción (*build*) del proyecto.

#### Paso de construcción por consola

Una vez configurado el proyecto, el siguiente paso es construirlo. Esto se hace ejecutando el comando `cmake --build` en la raíz del proyecto, indicando la ruta al **directorio binario**; este es el directorio donde se han generado los archivos de construcción (Makefiles, Ninja files, etc.) durante la configuración.

En su defecto, los *presets* pueden especificar el directorio binario a usar.

Luego, el comando para construir el proyecto es:

```bash
cmake --build --preset <preset-name>
```

#### Resultado de la construcción por consola

Si la construcción se ha realizado correctamente, el resultado será un ejecutable o una biblioteca, dependiendo de la configuración del proyecto. Este resultado se encontrará en un directorio para ejecutable (usualmente `bin/`) o para bibliotecas (usualmente `lib/`) si se han configurado estas rutas.

Si se ha construido un ejecutable exitosamente, se podrá ejecutar desde la consola o desde el explorador de archivos, dependiendo del sistema operativo. Se tiene en cuenta que en **el directorio de trabajo que adquiere el ejecutable es aquel desde el que se lanza el ejecutable, no el directorio donde se encuentra el ejecutable**.

Para ejecutar el ejecutable desde la consola, se puede usar el comando `./<executable-name>` en sistemas Unix o `.\<executable-name>.exe` en sistemas Windows, estando en el directorio donde se encuentra el ejecutable.

```bash
cd <path-to-executable>
./<executable-name>
```

Ó

```bash
# Notice working directory is not the same as executable directory
<path-to-executable>/<executable-name>
```

### Flujo de trabajo con Visual Studio Code y CMake Tools

Para usar CMake con Visual Studio Code, vamos a usar la extensión [CMake Tools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools). 

Esta extensión facilita la configuración, construcción y depuración de proyectos CMake desde el editor, proporcionando una interfaz gráfica para seleccionar presets, configurar el proyecto, construirlo y depurarlo.

#### Instalación de CMake Tools

Para instalar la extensión CMake Tools en Visual Studio Code, sigue estos pasos:

1. Abre Visual Studio Code.
2. Ve a la pestaña de extensiones haciendo clic en el icono de extensiones
    en la barra lateral izquierda o presionando `Ctrl+Shift+X`.
3. En el campo de búsqueda, escribe "CMake Tools" y presiona Enter.
4. Busca la extensión "CMake Tools" desarrollada por Microsoft y haz clic en el botón "Instalar".

##### Configuración de CMake Tools

Una vez instalada la extensión, es importante configurar una serie de ajustes para que funcione como espera la guía.

Nos interesan las opciones `Cmake > Options: Status Bar Visibility` y `Cmake: Use C Make Presets`. La primera opción nos permite mostrar en la barra de estado de Visual Studio Code el preset que estamos usando para configurar el proyecto, lo cual es muy útil para asegurarnos de que estamos usando el preset correcto.

La segunda opción nos permite usar los presets definidos en los archivos `CMakePresets.json` y `CMakeUserPresets.json`, lo cual es fundamental para seguir esta guía.

##### Extension `Reload` (Opcional)

Es recomendable instalar la extensión [Reload](https://marketplace.visualstudio.com/items?itemName=natqe.reload) para forzar que las extensiones se recarguen cuando queramos informar a Visual Studio Code de cambios en los archivos de configuración, como los presets.

Esto es especialmente útil cuando se añaden nuevos presets, o se crean nuevos proyectos de CMake, para que Visual Studio Code los reconozca sin necesidad de **cerrar y abrir el editor**.

### Paso de configuración con CMake Tools

Para configurar el proyecto con CMake Tools se puede:

- Abrir Visual Studio Code en la carpeta dónde se encuentran los archivos `CMakeLists.txt` y los presets del proyecto que queremos configurar
- Ó (**recomendado**) abrir Visual Studio Code en la raíz del repositorio; quedando todos los proyectos de CMake en algún directorio descendiente de esta raíz. E informar a Visual Studio Code de las rutas a archivos `CMakeLists.txt` de los proyectos de CMake en el archivo `.vscode/settings.json` con la opción `Cmake: Source Directory`.

#### `.vscode/settings.json`

Tener un archivo `.vscode/settings.json` con la opción `Cmake: Source Directory` es necesario para que Visual Studio Code reconozca los proyectos de CMake que se encuentran en directorios descendientes de la raíz del repositorio, y así poder configurar y construir estos proyectos desde el editor.

```json
{
    "cmake.sourceDirectory": [
        "${workspaceFolder}/other/samples/tasy_hamilton",
        "${workspaceFolder}/other/samples/tasy_ecs",
        "${workspaceFolder}/other/samples/ogre_main_loop"
    ]
}
```

Tras editar el archivo `.vscode/settings.json`, es necesario recargar las extensiones para que Visual Studio Code reconozca los cambios. Para esto, se puede usar la extensión Reload, o simplemente cerrar y abrir el editor.

Tras esto, en la barra de estado aparece un menu desplegable con el nombre del directorio fuente del proyecto de CMake que queremos configurar ahora mismo.

Para cambiar entre todos los añadidos en el archivo `.vscode/settings.json`, solo tenemos que seleccionar el proyecto que queremos configurar en este menú desplegable.

#### Paso de configuración con CMake Tools y *presets*

Si existe un preset definido en los archivos `CMakePresets.json` o `CMakeUserPresets.json`, se puede configurar el proyecto seleccionando el preset que queremos usar en el menú desplegable de presets que aparece en la barra de estado de Visual Studio Code.

CMake Tools empezará el paso de configuracion usando el preset seleccionado cuando:

- Se cambie de preset en el menú desplegable de presets
- Se pulse el botón de configurar el proyecto (Configure Project) en la barra de estado
- Se pulse el botón de configurar el proyecto (Configure Project) en la barra lateral de CMake Tools
- Se guarde un archivo `CMakeLists.txt` o un archivo de preset, si se tiene la opción `Cmake: Configure On Edit` activada
- (**Recomendado**) Se empiece a construir el proyecto sin haberlo configurado antes, o si se ha cambiado el preset desde la última configuración
- (**Recomendado**) Se empiece a depurar el proyecto sin haberlo configurado antes, o si se ha cambiado el preset desde la última configuración
- Se abra el proyecto en Visual Studio Code por primera vez, o se recarguen las extensiones del IDE.

### Paso de construcción con CMake Tools

Para construir el proyecto con CMake Tools hay que seleccionar el preset de construcción que queremos usar en el menú desplegable de presets que aparece en la barra de estado de Visual Studio Code, y luego pulsar el botón de construir el proyecto (Build Project) en la barra de estado o en la barra lateral de CMake Tools.

También, es importante hacer indicar que *target* queremos construir, para esto se puede usar el menú desplegable de *targets* que aparece en la barra de estado de Visual Studio Code, o el menú desplegable de *targets* que aparece en la barra lateral de CMake Tools.

Los *targets* disponibles para construir se definen en los archivos `CMakeLists.txt` del proyecto.

Una vez fijadas estas opciones, CMake Tools procederá a construir el proyecto cuando:

- Se pulse el botón de construir el proyecto (Build Project) en la barra de estado
- Se pulse el botón de construir el proyecto (Build Project) en la barra lateral de CMake Tools
- (**Recomendado**) Se pulse el botón de depurar o ejecutar el proyecto (Debug Project o Run Project) en la barra de estado o en la barra lateral de CMake Tools, si el proyecto no ha sido construido antes, o si se ha cambiado el preset de construcción desde la última construcción
- (**Recomendado**) Se intente depurar el proyecto con `Ctrl+F5` o `F5` sin haber construido el proyecto antes, o si se ha cambiado el preset de construcción desde la última construcción. Nótese que este atajo de teclado es configurable. Para ver o cambiar el atajo de teclado para depurar el proyecto, se puede ir a la configuración de atajos de teclado de Visual Studio Code y buscar `"CMake: Debug Target"` y `"CMake: Run without Debugging"`.

### Paso de depuración con CMake Tools

Para depurar el proyecto con CMake Tools, hay que seleccionar el *target* que queremos depurar en el menú desplegable de *targets* que aparece en la barra de estado de Visual Studio Code, o en la barra lateral de CMake Tools.

Los *targets* disponibles para depurar se definen en los archivos `CMakeLists.txt` del proyecto.

Una vez fijadas estas opciones, CMake Tools procederá a depurar el proyecto cuando:

- Se pulse el botón de depurar el proyecto (Debug Project) en la barra de estado
- Se pulse el botón de depurar el proyecto (Debug Project) en la barra lateral de CMake Tools
- (**Recomendado**) Se intente depurar el proyecto con `Ctrl+F5` o `F5` sin haber construido el proyecto antes, o si se ha cambiado el preset de construcción desde la última construcción. Nótese que este atajo de teclado es configurable. Para ver o cambiar el atajo de teclado para depurar el proyecto, se puede ir a la configuración de atajos de teclado de Visual Studio Code y buscar `"CMake: Debug Target"` y `"CMake: Run without Debugging"`.

## Solución de problemas

Lo primero que hay que hacer cuando surge un problema al usar CMake es leer el mensaje de error que se muestra en la consola o en la salida de CMake Tools, para entender qué es lo que ha fallado.

Pues, tal y como se estructura esta guía, el error puede surgir en el paso de configuración, construcción o depuración. Por lo tanto, es importante identificar en qué paso ha surgido el error para poder solucionarlo.

Hemos dado dos flujos de trabajo para usar CMake, uno por consola y otro con Visual Studio Code y CMake Tools. **Siempre se puede intercalar el uso de la consola con el uso de Visual Studio Code y CMake Tools para solucionar problemas**. Por ejemplo, si surge un error al configurar el proyecto con CMake Tools, se puede intentar configurar el proyecto por consola para ver si el error persiste, y así identificar si el error es debido a CMake Tools o a la configuración del proyecto en sí.

### Fallos en la configuración

<!-- TODO -->

Usar `--fresh`.

TODO

### Fallos en la construcción

<!-- TODO -->

Usar `--clean-first`.

TODO

### Fallos en la depuración

<!-- TODO -->

Get good.
