# Visual Studio: from Zero to Hero

>Versión 1.1 - 03/03/26
>
>- Qué hace rebuild (clear + build) en apartado Problemas comunes
>- Más detaller de batch
>[IMPORTANTE] **Por favor, leedlo todo, porque absolutamente todo que está aquí es relevante para el proyecto, el grupo y a ti como desarrollador@. No hay links a apartados porque no sé cómo ponerlos y porque es para leer todo, de todas las formas.**

**Apartados**:

0. [Introducción - Visual Studio: Solution & Projects](#0-visual-studio-solution--projects)
1. [Los build.bat](#1-los-buildbat)
2. [Build: cómo poner en marcha lo ya está](#2-build-cómo-poner-en-marcha-lo-ya-está)
    1. [Antes de todo, haced lo que pongo en las carpetas abajo](#21-antes-de-todo-haced-lo-que-pongo-en-las-capturas-abajo)
    2. [Solution Explorer: Solución y sus proyectos](#22-solution-explorer-solución-y-sus-proyectos)
3. [Estructura de las carpetas ✨NEW!✨](#3-estructura-de-las-carpetas-new)
4. [Project: cómo crear un nuevo proyecto](#4-project-cómo-crear-un-nuevo-proyecto)
    1. [Creando un *project*](#41-creando-un-project)
    2. [Añadiendo código fuente](#42-añadiendo-código-fuente)
5. [Properties de un proyecto](#5-properties-de-un-proyecto)
    1. [Macros](#52-configuration-properties---general)
    2. [Configuration properties - general](#52-configuration-properties---general)
        1. [Configuration Type](#521-configuration-type)
        2. [Platform](#522-platform)
        3. [Output Directory](#523-output-directory)
        4. [Intermediate Directory](#524-intermediate-directory)
        5. [Working Directory](#525-working-directory)
        6. [Resument](#526-en-resumen)
    3. [CC-general](#53-cc---general)
    4. [Linker (enlazado)](#54-linker-vinculador-en-español)
        1. [Linker-general](#541-linker---general)
        2. [Linker-input](#542-linker---input)
6. [Archivos `.props` y `.vcxproj` ✨NEW!✨](#6-archivos-props-y-vcxproj-new)
    1. [Herencia de configuraciones](#61-herencia-de-configuraciones)
    2. [Uso de `<PublicIncludeDirectories>` para propagar rutas de inclusión](#62-uso-de-publicincludedirectories-para-propagar-rutas-de-inclusión)
        1. [Resto de propiedades configurables](#621-resto-de-propiedades-configurables)
    3. [Property Manager](#63-property-manager)
7. [*References*](#7-references)
8. [Problemas comunes](#8-problemas-comunes)
9. [Recomendo mucho](#9-recomendo-mucho)

## 0. Visual Studio: Solution & Projects

Si os acordáis de la clase de Pedro Pablo cuando nos enseñó Visual Studio:

- Qué es una solución? Una colección de proyectos.
- Qué es un proyecto? Una colección de códigos fuente que compilados generan .exe, .dll, .lib

La solución de nuestro motor (Tasy_Engine.slnx) es la colección de proyectos como tasy_audio, tasy_input, etc. También están proyectos de *samples*, pero son de prueba y no estarán en el release del motor.

## 1. Los build.bat

En la raíz del repositorio (2526-Grupo04-ECStasy) tenemos un ```build.bat```. Este archivo debe ser ejecutado (doble click) para que todas las dependencias (FMOD, SDL, OGRE, BULLET(futuro)):

- sean descargadas,
- puestas en sus carpetas de destino, p.ej. ```dependencies/OGRE/src/```,
- compiladas, las que lo necesiten, a su fichero de destino, p.ej. ```dependencies/OGRE/build_x64/```;
- tener sus .lib, .dll copiadas a los ficheros lib y bin (más detalles en este documento).
Para OGRE, los ficheros .cfg también son copiados a bin.

>>```build.bat``` llama a cada ```build.bat``` que tiene cada dependencia;
>
>```rebuild.bat``` borra todo que es temporal y llama a ```build.bat```.
>
>Futuramente, también hará la build automática de los proyectos de la solución.

### Más detalles sobre Batch (.bat)

Los ficheros batch (mi_batch.bat) son una forma de automatizar comandos de terminal. Son ejecutables que en su código tienen estos comandos que se van leyendo línea a línea como si fueras tú realizado ellos en la terminal. De esta forma, podemos clonar repositorios git como haríamos en terminal a mano (git clone \<repo\>), crear directorios, llamar a comandos de build de visual studio etc. Para crear uno basta crear un archivo mi_batch con la extensión .bat y el SO sabrá que hacer al darle doble click. Tienen una sintaxis un poco rara, la comentaré en código.
En el contexto de Proyectos3, estos ejecutables automatizan todo. Para las dependencias hacen lo dicho antes; para la solución .slnx de Visual Studio lo llama para que haga la build de forma automática.

## [!] Hacedlo ahora, si ya no tenéis: doble click en `build.bat` de 2526-Grupo04-ECStasy. Mientras está haciendo sus cosas podéis seguir leyendo

## 2 Build: cómo poner en marcha lo ya está

### 2.1 Antes de todo, haced lo que pongo en las capturas abajo

0) Abrid ```Tasy_Engine.slnx```, en la raíz del repositorio, en Visual Studio 2026.
1) Click derecho en la solución en *solution explorer*
2) *Properties* (Propiedades)
3) *Current selection* -> Ok

![Snipaste_2026-03-01_13-54-35](https://github.com/user-attachments/assets/d65b8823-5625-40e6-bc50-9a0e8b0cd50d)

![Snipaste_2026-03-01_13-57-23](https://github.com/user-attachments/assets/8ba6e890-568e-4aaa-b8eb-e1297391e2e8)

---

### 2.2 Solution Explorer: Solución y sus proyectos

[!] ```build.bat``` tiene que haber hecho todo antes de que intentéis cualquier compilación!

Se puede hacer la *build* de cada proyecto por separado (*references* las explicaré más adelante) clicando con el derecho y *Build*, o con el proyecto seleccionado darle F5, o en el botón verde.

![Snipaste_2026-03-02_23-51-18](https://github.com/user-attachments/assets/ad826530-5890-4ede-9c13-53332a1f8907)

![Snipaste_2026-03-02_23-55-35](https://github.com/user-attachments/assets/f1b22140-d7d3-4cc7-9c32-6a4770338ca2)

---

## 3. Estructura de las carpetas ✨NEW!✨

Hay 3 carpetas en la raíz que cuando descargáis el repositorio no vais a verlas hasta que habéis hecho alguna build:

- bin/
- lib/
- tmp/

De la clase de Pedro Pablo, estas son carpetas temporales, y por eso incluidas en ```.gitignore```, destinos de ficheros:

- .dll, .exe -> bin/
- .lib -> lib/
- .obj y otros ficheros intermediarios -> tmp/

Las otras 3 carpetas, es donde tenemos:

- dependencies/ <- FMOD, SDL, OGRE, ...
- projects/ <- proyectos de Visual Studio
- src/ <- Código fuente de cada proyecto

[!] Fijaos que ```projects/``` y ```src/``` tienen la misma estructura. Por qué? Porque projects contiene los archivos de Visual Studio característicos de un proyecto con sus informaciones y src el código fuente de estos proyectos. Echad un ojo en estos archivos para ver qué pinta tienen.

Además de las carpetas, tenemos, al final de estructura abajo, ficheros sueltos como ```Tasy_Engine.slnx```.

```text
2526-Grupo04-ECStasy/
│
├── bin/
│   └── x64/
│       ├── Debug/
│       └── Release/
│
├── dependencies/
│   ├── FMOD/
│   │   ├── build.bat
│   │   ├── build_x64/
│   │   │   └── [ficheros generados por build]
│   │   └── src/
│   │       └── [ficheros de código fuente descargados por build]
│   │
│   ├── OGRE/
│   │   ├── igual FMOD
│   │
│   │
│   └── SDL/
│       ├── igual FMOD
│
├── documentation/
│
├── lib/
│   └── x64/
│       ├── Debug/
│       └── Release/
│
├── projects/
│   ├── samples/
│   ├── tasy_audio
│   ├── tasy_ecs
│   ├── tasy_engine
│   ├── tasy_input
│   ├── tasy_rendering
│   ├── tasy_scripting
│   ├── tasy_ui
│   └── tasy_utility
│
├── src/
│   ├── samples/
│   ├── tasy_audio
│   ├── tasy_ecs
│   ├── tasy_engine
│   ├── tasy_input
│   ├── tasy_rendering
│   ├── tasy_scripting
│   ├── tasy_ui
│   └── tasy_utility
│
├── tmp/
│   ├── samples/
│   ├── tasy_audio/ # ✨NEW!✨
    │   ├── tasy_audio.vcxproj
    │   ├── tasy_audio.vcxproj.filters
    │   ├── tasy_audio.vcxproj.user
    │   └── tasy_audio.props
    │   
    │   # mismo esquema para todos los proyectos ✨NEW!✨
│   ├── tasy_ecs
│   ├── tasy_engine
│   ├── tasy_input
│   ├── tasy_rendering
│   ├── tasy_scripting
│   ├── tasy_ui
│   └── tasy_utility
│
├── Tasy_Engine.slnx
├── build.bat
├── rebuild.bat
├── Directory.Build.props # configuración global ✨NEW!✨
├── README.md
└── .gitignore
```

---

## 4. Project: cómo crear un nuevo proyecto

### 4.1. Creando un *project*

Como la solución es una colección de proyectos, estos deben ser creados en ella:
> Click derecho en *Solution* -> *Add* -> *New Project*

[!] Ojo: *Empty Project C++* -> elige el nombre del proyecto e id a la carpeta PROJECTS del repositorio. Los proyectos deben ser creados ahí!

![Snipaste_2026-03-02_15-09-20](https://github.com/user-attachments/assets/2e1e8715-5519-4d4d-9457-22a10e9229c7)

### 4.2. Añadiendo código fuente

Habéis creado un proyecto, pero todavía no hay nada en ello, le faltan los códigos.

>Click derecho en el proyecto -> *Add* -> *Existing Item*

[!] Importante: si creáis con *New Item* Visual Studio te va a meter el .h/.cpp en la carpeta de projects. Mejor crear los ficheros directamente en la carpeta ```src/tu_proyecto``` y añadirlos por *Add* -> *Existing Item*. Otra opción es investigar cómo cambiar el destino de los archivos creados con *New Item*.

## 5. *Properties* de un proyecto

Llegamos al jefe de Visual Studio. Al darle click derecho en un proyecto, abajo de todo de la lista hay un *Properties*. Ahí es donde configuramos todo (ya os explicaré con más detalle):

- Configuración *Release* y *Debug*
- Plataformas: x64 etc
- Si el proyecto genera un .lib, .dll o .exe
- El directorio de salida de sus ficheros generados
- Las rutas de sus includes de otros códigos fuente
- Las rutas de las dependencias .lib de librerías
- Las librerías .lib de las que depende este proyecto
- *Working Directory*

Cada proyecto tiene lo suyo.
Os va abrir una ventana como esta:

![Snipaste_2026-03-03_00-44-33](https://github.com/user-attachments/assets/7c326bfa-0244-45f8-904e-43d9ebf731b7)

1) Configuration: Debug/Release. Esto define qué configuración será la salida
2) Platform: x64

[!] OJO, todo lo que cambieis de properties está asociado a la combinación *Configuration* y *Platform* que tenéis arriba. Es decir, los cambios de propiedades son específicos de la configuración y la plataforma escogida. Si queréis una propiedad aplicada a todas, seleccionad All para *Configuration* y *Platform*.

1) Configuration Properties -> General

2) Output Directory: directorio donde se va a generar el .exe, o .lib, o .dll del proyeto
3) Intermediate Directory: directorio de archivos temporales .obj etc
4) Configuration Type: si es un .exe, .lib, .dll

[!] Importante: los .exe son los que tienen main(). Si intentéis compilar un proyecto sin una función main() te va a dar error de linker por no encontrarla.

### 5.1 Macros

Las macros son cadenas que son sustituidas por Visual Studio y se usan en toda parte. No pongáis ruta absolutas! Por ejemplo, $(SolutionDir) en mi ordenador es la ruta del directorio donde está ```Tasy_Engine.slnx``` específica de mi máquina. Se puede verificar qué te retornan las macro. Dependiendo de *Configuration* y *Platform*, algunas macros retornan valor distintos.

![Snipaste_2026-03-03_01-02-40](https://github.com/user-attachments/assets/bde86b2f-1ac9-446e-be47-ff316c54e525)

### 5.2 Configuration Properties -> General

Todos los proyectos tienen este apartado de propiedades como en la imagen anterior.
Cuando creéis un nuevo proyecto tenéis que cambiar cosas ahí. El fichero Directoy.build.props que hay en la raíz del repo os hace algunas cosas por defecto, porque todo proyecto hereda de ello. Echad un ojo.

#### 5.2.1 Configuration Type

Tipo de configuración: este proyecto es un .exe, un .lib, un .dll? Si tiene main() es un .exe, si es un módulo será un .lib. Por ejemplo, el motor es un .exe, pero tasy_rendering es una .lib, o sea, que no se ejecuta. Claro, el .exe del motor usa sua módulos como este y entonces hay decirle dónde está. Luego veremos cómo.

#### 5.2.2 Platform

De momento solo x64.

#### 5.2.3 Output Directory

Abajo tenéis dos ejemplos, uno de un .exe y otro de .lib. Fijaos solamente en el *Output Directory*, donde están siendo generados los ficheros finales de la build. Un montón de macros que se resuelven a rutas específicas de tu ordenador. Mirad lo que cambia en cada imagen. Los .lib están siendo generados en lib/ y los .exe (también .dll estarán ahí) en bin/. Cuando creéis un nuevo proyecto tenéis que configurar esto para que los archivos salgan en la carpeta correta como lo dicho.

![Snipaste_2026-03-03_09-01-54](https://github.com/user-attachments/assets/bff343c4-69a1-4412-9ec1-ad41512107ce)

![Snipaste_2026-03-03_09-02-37](https://github.com/user-attachments/assets/d7906be0-d09f-4cff-b771-8fc40aefb2a0)

#### 5.2.4 Intermediate Directory

No debería ser necesario tocar esto. Mirad lo que hay en esta carpeta por curiosidad.

#### 5.2.5 Working Directory

El *Working Directory* es donde un proyecto busca rutas. Por ejemplo, en la prueba de música, su código busca un sonido:

``` cpp
    audio.createSound("./assets/","sound");
```

El "./assets" es la ruta WorkingDirectory/assets. Cómo se define esto? Mirad la captura abajo:

![Snipaste_2026-03-03_11-12-33](https://github.com/user-attachments/assets/8be52a49-d493-48b8-b107-b1e2fc438643)

#### 5.2.6 En resumen

Qué tenéis que hacer en esta ventana: definir si es .exe, .lib y también si va a la lib/ o bin/ (las carpetas que están en la raíz del repo. Si algún .cpp carga alguna cosa desde una ruta, entonces tenéis que definir el *Working Directory*.

### 5.3 C/C++ -> General

Lo que importa en este apartado de *Properties* es *Additional Include Directories*. Para que sirve esto? Ahí es donde se define las rutas que este proyecto busca sus includes. Si en un fichero tienes #include y te sale rojo es porque visual studio no lo encuentra y tienes que añadirle la ruta.

![Snipaste_2026-03-03_11-19-56](https://github.com/user-attachments/assets/c890d817-53ab-4fea-adcb-5090c2870ba4)

### 5.4 Linker (Vinculador en español?)

Fijaos que **quando el proyecto es una .lib** NO os aparece este apartado, porque esto es justamente para hacer el enlazado de un .exe con una .lib, por ejemplo.

### 5.4.1 Linker -> General

En General, lo que importa es **Additional Library Directories**. Es donde ponemos las rutas que este proyecto va a buscar las .lib que necesita. Cuáles son estas rutas? Las .lib generadas por proyectos estarán en la carpeta temporal lib/. Se supone que los build.bat de cada dependencia copia las .lib de FMOD, OGRE, SDL etc a esta carpeta, así que todas los proyectos que dependen de .libs tendrán en este campo ```$(SolutionDir)lib\$(Platform)\$(Configuration)\```.
Detalle importante, hay lib de debug y release que esta ruta, por los macros, debería buscar la que corresponde a la configuración y plataform de una build.

![Snipaste_2026-03-03_11-26-17](https://github.com/user-attachments/assets/04075d6c-3922-495d-9628-13870a98a0db)

### 5.4.2 Linker -> Input

Ahora que ya hemos definidas las rutas donde buscar por libs, tenemos que decirle al proyecto cuales. Literalmente el nombre de las libs:

![Snipaste_2026-03-03_11-35-38](https://github.com/user-attachments/assets/7729915b-6d2f-44f7-8cff-f25061e12441)

![Snipaste_2026-03-03_11-37-01](https://github.com/user-attachments/assets/6bacb7c2-2a1c-4b51-9825-277e67ddac3b)

## 6. Archivos `.props` y `.vcxproj` ✨NEW!✨

Enhorabuena, si has llegado hasta aquí, es que derrotaste al [jefe final de Visual Studio](#5-properties-de-un-proyecto). Ahora te encuentras en el *New Game Plus* camino del 100% del *post-game*. Pero entonces aparece el jefe secreto, más dificil que nada hasta ahora.

Los archivos `.props` y `.vcxproj` son los archivos de texto que contienen toda la información para configurar un projecto de Visual Studio.

Cuando Visual Studio resuelve las propiedades de configuración de un proyecto, lo que hace es primero leer los archivos `.props` asociados a ese proyecto y luego el `.vcxproj` de este proyecto.

Esto nos permite interpretar los archivos `.props` como configuraciones generales, o por defecto, que nos gustaría propagar a distintos proyectos. Y los archivos `.vcxproj` como configuraciones específicas de cada proyecto que pueden sobreescribir para su proyecto en concreto lo que han **heredado** de los `.props`.

Además, los archivos `.props` pueden **incluir otros archivos `.props`**, lo que nos permite crear una **jerarquía de configuraciones**. Por ejemplo, podríamos tener un archivo `Directory.Build.props` en la raíz del repositorio que contenga configuraciones comunes a todos los proyectos, y luego cada proyecto podría tener su propio archivo `.props` para configuraciones específicas.

### 6.1. Herencia de configuraciones

Dentro de un archivo `.props`, la etiqueta `<Import>` es la que permite incluir otro archivo `.props`. Por ejemplo, si queremos que todos los proyectos hereden las configuraciones definidas en `Directory.Build.props`, podríamos tener algo así:

```xml
<?xml version="1.0" encoding="utf-8"?> 
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
    <ImportGroup Label="PropertySheets">
        <!-- Esta etiqueta `Import` dentro de `ImportGroup` es la que permite heredar otras configuraciones -->
        <Import Project="$(MSBuildThisFileDirectory)\..\..\Directory.Build.props" />

        <!-- Dentro de `ImportGroup` se puede hacer herencia de multiples configuraciones -->
        <!-- <Import Project="Path\To\Other.props" /> -->
    </ImportGroup>
    <!-- Resto de etiquetas de configuración [...] -->
</Project>
```

### 6.2. Uso de `<PublicIncludeDirectories>` para propagar rutas de inclusión

En el contexto de Visual Studio, la etiqueta `<PublicIncludeDirectories>` dentro de un archivo `.props` se utiliza para definir rutas de inclusión que serán heredadas por los proyectos que incluyan ese archivo `.props`. Esto es especialmente útil para proyectos que dependen de otros, ya que permite propagar automáticamente las rutas de inclusión necesarias sin tener que configurarlas manualmente en cada proyecto.

Por ejemplo, si tienes un proyecto `tasy_rendering` que depende de `tasy_utility`, podrías definir en el archivo `.props` de `tasy_utility` lo siguiente:

```xml
<?xml version="1.0" encoding="utf-8"?>
<Project ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
    <!-- Otras etiquetas [...] -->
    <PropertyGroup>
        <!-- Definimos rutas de inclusión públicas que serán heredadas por proyectos que incluyan este .props -->
        <!-- Es importante ver que se concatena el directorio con los otros que ya hubiera en la variable `$(PublicIncludeDirectories)` -->
        <PublicIncludeDirectories>
            $(MSBuildThisFileDirectory)\..\..\src\tasy_utility\;
            $(PublicIncludeDirectories)
        </PublicIncludeDirectories>
    </PropertyGroup>
</Project>
```

#### 6.2.1 Resto de propiedades configurables

Además de `<PublicIncludeDirectories>`, todas las propiedades de configuración que se pueden definir en las *Properties* de un proyecto también se pueden definir en un archivo `.props` para ser heredadas por los proyectos que lo incluyan. Por ejemplo, podrías definir `<AdditionalLibraryDirectories>`, `<AdditionalDependencies>`, `<OutputDirectory>`, etc., en un archivo `.props` para que todos los proyectos que lo incluyan hereden estas configuraciones.

Para hacer esto hay que tener en cuenta que cada propiedad tiene su propia etiqueta dentro del archivo `.props`. Estas etiquetas suelen corresponder con el nombre que se ve en su apartado de *Properties* en Visual Studio, pero en *CamelCase*. Por ejemplo, `<AdditionalLibraryDirectories>` corresponde con *Additional Library Directories* en Visual Studio, y `<OutputDirectory>` corresponde con *Output Directory*.

Además, se debe consultar la [documentación de MSBuild](https://learn.microsoft.com/en-us/visualstudio/msbuild) para conocer el nombre exacto de cada propiedad y su sintaxis correcta dentro del archivo `.props`. Porque distintas propiedades se deben definir dentro de un par de etiquetas específicas, como `<PropertyGroup>`, `<ItemGroup>`, `<ClCompile>`, etc.

### 6.3 *Property Manager*

Ahora que hemos configurado nuestro archivos `.props` falta especificar en los archivos `.vcxproj` de cada proyecto que queremos que hereden estas configuraciones. Para esto, Visual Studio tiene una herramienta llamada *Property Manager* que nos permite gestionar las propiedades de los proyectos y sus relaciones con los archivos `.props`.

Para acceder al *Property Manager*, puedes ir a `View > Other Windows > Property Manager`. Una vez allí, puedes seleccionar el proyecto que deseas configurar y agregar el archivo `.props` que contiene las configuraciones que quieres heredar. Haciendo `click-derecho > Add Existing Property Sheet` y seleccionando el archivo `.props` correspondiente. Esto hará que el proyecto herede todas las configuraciones definidas en ese archivo `.props`, incluyendo las rutas de inclusión definidas en `<PublicIncludeDirectories>`.

Al hacer esto, puede que necesites darle al icono de guardado en la ventana del *Property Manager* para que se guarden los cambios en el archivo `.vcxproj` del proyecto, y así Visual Studio pueda resolver correctamente las propiedades heredadas.

Si lo has hecho correctamente puedes inspeccionar los archivos `.vcxproj` de los proyectos para ver cómo se ha añadido la referencia al archivo `.props` y cómo se han heredado las configuraciones, como las rutas de inclusión. La referencia al archivo `.props` dentro del archivo `.vcxproj` tras realizar este paso tiene esta pinta:

```xml
<!-- my_project.vcxproj -->
<?xml version="1.0" encoding="utf-8"?>
<Project DefaultTargets="Build" ToolsVersion="4.0" xmlns="http://schemas.microsoft.com/developer/msbuild/2003">
    <!-- Es posible que esté dividido en las 4 configuraciones debug<->release y x64<->x86 -->
    <!-- <ImportGroup Label="PropertySheets" Condition="'$(Configuration)|$(Platform)'=='Debug|Win32'"> -->
    <ImportGroup Label="PropertySheets">
        <!-- Aquí se añade la referencia al archivo .props para que este proyecto herede sus configuraciones -->
        <Import Project="tasy_utility.props" />
    </ImportGroup>
    <!-- Resto de etiquetas de configuración [...] -->
```

## 7. *References*

Lo que hacen las referencias es decirle a Visual Studio que cuando haga la build de un proyecto haga también la build de todas sus referencias. Por ejemplo, ogre_main_loop cuando se hace su build va a hacer las de tasy_rendering y tasy_utility. Eso garantiza que las libs que necesita ogre_main_loop esten generadas y en la carpeta lib/ para que las encuentre. Lo malo es que demora más a compilar porque compila las referencias antes. Lo bueno es que no se olvida nada. Recomendo usarlas.

![Snipaste_2026-03-03_11-40-30](https://github.com/user-attachments/assets/343c822b-89e2-4cb7-8920-2f65e2c317e6)

![Snipaste_2026-03-03_11-41-08](https://github.com/user-attachments/assets/bcc625af-7e98-4d66-af22-68dbd995c755)

## 8. Problemas comunes

### Qué hace rebuild

*Rebuild* = *Clear* seguido de *Build*
Lo que hace *Clear* (botón derecho en un proyecto para mostrar esta opción) es borrar todos los ficheros generados por la build anterior de este project. Rebuild llama a Clear y luego Build.
[!] Cuando habéis hecho cambios en el proyecto tenéis que hacer rebuild para garantizar que los archivos generados estén actualizados.
Build = incremental
Rebuild = borra y rehace todo

### Leed los errores de Visual Studio que saltan

Sí, son incomprensíbles, pero la experiencia os va dando soltura. Empecé no entendiendo nada, pero luego empecé a jugar con ello y hoy sé más o menos entenderlos.
Por ejemplo, si hay errores de linker significa que compila, porque el linkado es siempre después de la compilación exitosa.
Errores de linker pueden ser:

- no encuntra las lib en las rutas definidas
- tiene la ruta bien, pero no habéis definido el nomebre de las lib necesarias en linker input
- es una lib pero configurada a .exe y no Visual Studio no encuentre main() porque no tiene
- hay un módulo del que depende este proyecto que queréis buildear y hay cabeceras que necesitan libs (está mal, haced foward declaration)

### NO METÁIS DLL EN LINKER -> INPUT

Las dll son linkadas en runtime, Visual Studio no necesita esta inforación definida en Properties del proyecto, solo de las lib. Lo único de las dll es que tienen que estar en la misma carpeta del .exe.

### Configuration y Platform

Mirad si estáis cambiando cosas de *Properties* para una configuración y plaforma específica o para todas.

![Snipaste_2026-03-02_15-22-04](https://github.com/user-attachments/assets/590bda0b-3444-432a-93bf-18e74e4bddd7)

### Los includes en rojo

1) Tenéis que definir la ruta que busca VS los includes
2) Si un archivo que necesitais incluir está dentro de una carpeta, tienes que: o añadir la ruta de la carpeta interior o, lo que recomendo, hacer #include "mi_carpeta/Codigo.h", es decir poner la ruta relativa a la ruta que habéis puesto en *Properties*

[!] Usad <> para dependencias externeas y "" para nuestro código

![Snipaste_2026-03-01_14-50-55](https://github.com/user-attachments/assets/d0ca24ad-dea4-426e-8e5b-821b55409634)

### Linker Input sin las lib listadas

Son los nombre de las libs, no sus rutas.

![Snipaste_2026-03-01_15-23-16](https://github.com/user-attachments/assets/3af69e6e-50a5-4d21-8056-70bd1a697742)

### Linker

Los errores de linker se os muestra si se ha pasado de la compilación. Si hay errores de compilación los errores de linker no llegan a saltar.

![Snipaste_2026-03-01_15-00-40](https://github.com/user-attachments/assets/1ad28de5-a61d-43e4-a1b1-d398085bb45c)

## 9. Recomendo mucho

Borrad un proyecto cualquier y intentad hacerlo desde cero. Cómo?

1) En Solution Explorer borrad con click derecho alguno;
2) Cread otra vez el proyecto *Empty Project*, poned en la carpeta projects/ del repo.
3) En Solution Explorer añadid los ficheros hpp cpp que están en src/ correpondiente de este proyecto
4) Paso a paso, id configurando la properties. A cada paso intentad hacer la build y mirad los errores que os sale.
5) No subáis esto a remoto, es solo para entender.
