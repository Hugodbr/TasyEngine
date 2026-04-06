# Indice
<!-- TOC start (generated with https://github.com/derlin/bitdowntoc) -->
- [Estructura de la solución y proyectos (y repositorios de Git) ](#estructura-de-la-solución-y-proyectos-y-repositorios-de-git)
   * [Estructura de la solución en local:](#estructura-de-la-solución-en-local)
   * [Estructura de la solución por repositorios:](#estructura-de-la-solución-por-repositorios)
   * [Librerías a usar](#librerías-a-usar)
      + [Ogre3D](#ogre3d)
      + [SDL3](#sdl3)
      + [Fmod](#fmod)
      + [Lua + Sol3](#lua-sol3)
      + [Bullet](#bullet)
   * [Blueprints](#blueprints)
      + [Creación de Blueprints](#creación-de-blueprints)
         - [En LUA](#en-lua)
         - [En C++](#en-c)
   * [Interfaz de comunicación con el juego desde el motor](#interfaz-de-comunicación-con-el-juego-desde-el-motor)
      + [Flujo de control Motor-Juego ](#flujo-de-control-motor-juego)
   * [Uso de métodos del motor desde el juego](#uso-de-métodos-del-motor-desde-el-juego)
   * [Creación de componentes desde el juego](#creación-de-componentes-desde-el-juego)
   * [Creación de sistemas desde el juego](#creación-de-sistemas-desde-el-juego)
   * [Input](#input)
      + [Implementación interna](#implementación-interna)
         - [Teclado](#teclado)
         - [Ratón](#ratón)
- [Estructura de las clases ](#estructura-de-las-clases)
   * [Leyenda de los diagramas](#leyenda-de-los-diagramas)
      + [Sintáxis](#sintáxis)
         - [Prefijos](#prefijos)
         - [Sufijos](#sufijos)
         - [Relaciones](#relaciones)
   * [RAII](#raii)
      + [Aplicación de RAII](#aplicación-de-raii)
      + [Finalidad](#finalidad)
   * [Clases Importantes](#clases-importantes)
      + [SystemInterface](#systeminterface)
      + [EntityManager](#entitymanager)
      + [ComponentManager](#componentmanager)
      + [LogManager](#logmanager)
   * [Colisiones](#colisiones)
- [Estructura de componentes del motor y juegos](#estructura-de-componentes-del-motor-y-juegos)
   * [Arquitectura Escogida: ECS](#arquitectura-escogida-ecs)
   * [Implementación](#implementación)
   * [Componentes Base del Motor](#componentes-base-del-motor)
      + [Transform2D](#transform2d)
      + [Orientation](#orientation)
      + [Scale](#scale)
      + [tasy_node](#tasy_node)
      + [Collider](#collider)
      + [CollisionData](#collisiondata)
   * [Sistemas Base del Motor](#sistemas-base-del-motor)
      + [CollisionSystem](#collisionsystem)
         - [Raycast Collision](#raycast-collision)
      + [Input System](#input-system)
      + [Render2DSystem](#render2dsystem)
         - [Implementación](#implementación-1)
      + [Render3DSystem](#render3dsystem)
   * [Render de Objetos 3D](#render-de-objetos-3d)
      + [La Pila de Nodos de la Escena](#la-pila-de-nodos-de-la-escena)
- [Pipeline de generación de contenido ](#pipeline-de-generación-de-contenido)

<!-- TOC end -->
<!-- TOC --><a name="estructura-de-la-solución-y-proyectos-y-repositorios-de-git"></a>
# Estructura de la solución y proyectos (y repositorios de Git) 
<!-- TOC --><a name="estructura-de-la-solución-en-local"></a>
## Estructura de la solución en local:
- src
	- Engine
 		- Engine Project
   		- Engine files 0...N
   	- Game1
   		- Game1 Project
   	 	- Game1 files 0...N
   	- Game2
   		- Game2 Project
   	 	- Game2 files 0...N
- assets
- tmp
	- lib
 		- librerias necesarias para compilar la engine
	- bin
   		- ejecutables motor ... (Debug & Release)
     	- dll juego ... (Debug & Release)
      	- assets (cmake hace una copia de los que estan subidos al repo)
  
<!-- TOC --><a name="estructura-de-la-solución-por-repositorios"></a>
## Estructura de la solución por repositorios:
- src
	- project
 	- files 0..N
- assets
- Cmake.txt


La compilación y generación de ejecutables de este proyecto estará controlada por un fichero "CMakeLists.txt".

<!-- TOC --><a name="librerías-a-usar"></a>
## Librerías a usar
<!-- TOC --><a name="ogre3d"></a>
### Ogre3D
Usaremos ogre 3D para representar objetos 2D y 3D en el viewport.

<!-- TOC --><a name="sdl3"></a>
### SDL3
Usaremos SDL3 para manejar el input de teclado y ratón.
<!-- TOC --><a name="fmod"></a>
### Fmod
Usaremos Fmod para efectos de sonido y música.
<!-- TOC --><a name="bullet"></a>
### Bullet
Usaremos Bullet para implementar físicas en nuestro proyecto, incluyendo la detección y resolución de colisiones.

- Iteración rápida: Modificamos el nivel sin recompilar C++.
- Generación procedural: Uso de bucles para instanciar elementos.
- Data-Driven: Lua no ejecuta comandos directos, genera tablas de datos. C++ las interpreta y las vuelca al ECS.
<!-- TOC --><a name="lua-sol3"></a>
### Lua + Sol3
Usaremos Lua junto con la librería Sol3 para la creación de la escena y la definición de entidades y componentes. Sol3 aprovecha C++17 y nos permite enlazar ambos lenguajes de forma más rápida y segura que SWIG, logrando una arquitectura 100% "Data-Driven".

#### 1. Binding y Registro de Componentes
El ECS y LUA no tienen ni idea de nada entre ellos. Es la clase `ComponentRegistry` quien se encarga de actuar como un puente ciego. 

Para que LUA y el Motor se entiendan, el registro se hace en dos pasos:
1. `new_usertype`: Le enseñamos la gramática a LUA (las variables de nuestra clase/struct en C++).
2. `register_component_type`: Registramos la Lambda en el diccionario del parser. La lambda es la función que indica como debe crearse cada componente que vamos a registrar.

```cpp
// tasy_engine.cpp / game.cpp
// 1. Enseñamos a LUA el molde (Mayúscula por convención)
lua_state.new_usertype<tasy::position>("Position",
    sol::constructors<tasy::position(), tasy::position(tasy::vec3_f32)>(),
    "pos", &tasy::position::pos
);

// 2. Registramos la función en nuestro diccionario usando la etiqueta (minúscula)
lua_component_registry->register_component_type<tasy::position>("position",
    [this](tasy::entity ent, tasy::position data) {
        // Esta Lambda aísla a Lua del ECS. Solo llama al motor cuando toca.
        this->add_component<tasy::position>(ent, data);
    }
);
```

#### 2. Parseo Automático O(1) (ComponentRegistry)
A diferencia de sistemas antiguos que requerían gigantescos `if-else` o complejas expansiones de templates, usamos un **Diccionario Hash (`unordered_map`)**. 

Cuando se lee el script de Lua, el Registry recibe la tabla, busca la palabra clave (ej: `"position"`) en su diccionario, y ejecuta directamente la Lambda asociada en tiempo constante O(1). 

#### 3. Creación de Entidades desde LUA
Gracias a este aislamiento, el diseñador puede crear niveles enteros definiendo un diccionario de diccionarios en un script `.lua`. Cada elemento representa una entidad y sus componentes correspondientes:

```lua
-- assets/nivel_1.lua
local nivel = {}

-- Variables en minúscula (etiquetas) = Clases en Mayúscula (moldes)
nivel["MiJugador"] = {
    components = {
        tag_player = TagPlayer.new(),
        position = Position.new(Vec3(500.0, 0.0, -100.0)),
        camera = Camera.new()
    }
}

return nivel
```

Finalmente, el motor o el juego solo necesita cargar el script y pasarle las tablas a la fábrica:

```cpp
sol::table nivel_data = engine->lua_state.script_file("assets/nivel_1.lua");

for (auto& pair : nivel_data) {
    sol::table entity_data = pair.second.as<sol::table>();
    sol::table components_lua = entity_data["components"];

    tasy::entity nueva_entidad = engine->create_entity();
    engine->lua_component_registry->parse_lua_components(components_lua, nueva_entidad);
}
```

<a name="blueprints"></a>
## Blueprints
Los blueprints son plantillas para crear objetos complejos y repetitivos de forma sencilla (como enemigos, proyectiles o coleccionables). 

En nuestra arquitectura Data-Driven, un Blueprint es una descripción preconfigurada de una entidad y sus componentes. En lugar de ejecutar funciones imperativas `addComponent`, un Blueprint devuelve la tabla de datos lista para ser procesada por el motor.

<a name="creación-de-blueprints"></a>
### Creación y Uso de Blueprints

#### En LUA
Definimos los Blueprints como funciones de LUA que devuelven la estructura de una entidad, aceptando parámetros para personalizarla:

```lua
-- assets/blueprints.lua
function CreatePokemonBlueprint(posX, posY, posZ)
    return {
        components = {
            position = Position.new(Vec3(posX, posY, posZ)),
            scale = Scale.new(Vec3(300.0, 300.0, 300.0)),
            rendering_entity = RenderingEntity.new("pokemon.mesh")
        }
    }
end

-- Uso dentro de la creación del nivel en Lua:
local nivel = {}
nivel["Enemigo_1"] = CreatePokemonBlueprint(0.0, 0.0, -500.0)
nivel["Enemigo_2"] = CreatePokemonBlueprint(500.0, 0.0, -500.0)

return nivel
```

#### En C++ (Instanciación dinámica)
Si necesitamos spawnear (instanciar) un Blueprint en tiempo de ejecución desde el código fuente (por ejemplo, disparar una bala al pulsar un botón), podemos invocar la función de LUA directamente desde C++, obtener la tabla, y pasársela a nuestra fábrica:

```cpp
// 1. Obtenemos la función Blueprint desde LUA
sol::function create_bullet_bp = engine->lua_state["CreateBulletBlueprint"];

// 2. La ejecutamos pasándole los parámetros (posición inicial)
sol::table bullet_data = create_bullet_bp(player_x, player_y, player_z);
sol::table components_lua = bullet_data["components"];

// 3. Creamos la entidad y le inyectamos los datos con nuestro parser
tasy::entity bullet_ent = engine->create_entity();
engine->lua_component_registry->parse_lua_components(components_lua, bullet_ent);
```

<!-- TOC --><a name="interfaz-de-comunicación-con-el-juego-desde-el-motor"></a>
## Interfaz de comunicación con el juego desde el motor
La clase principal del juego deberá heredar de la clase abstracta **MotorProgram**.
Esta clase definirá los metodos initGame(), updateGame() y exitGame().
El motor llamará a estos métodos. Como se puede ver en el siguiente gráfico.

<!-- TOC --><a name="flujo-de-control-motor-juego"></a>
### Flujo de control Motor-Juego 

```txt
        |------------------------------------------> Time
        |
Game    |    1----2    3----o----4    5----6
        |    |    |    |         |    |    |
        |----|----|----|---------|----|----|------->
        |    |    |    |         |    |    |
Engine  0----1    2----3      <--4----5    6-------x
        |
        |------------------------------------------>

0: Main
    CONTROL: Engine
    Engine Initialization.

1: Game Main
    CONTROL: Engine to Game
    Gameplay Initialization.
	Función Asociada: initGame()

2: Engine Loop Start
    CONTROL: Game to Engine
    Stuff that needs to be done
    each frame before giving control
    back to game.

3: Game Loop Start
    CONTROL: Engine to Game
    Our game Gameplay Loop
    Includes doing things in/with
    SYSTEMS.
	Función Asociada: updateGame()

4: Game Loop End
    CONTROL: Game to Engine
    The game loop update function
    is DONE.
    Engine may do stuff about the frame,
    for example, clear temporary data.
    Here if the game has not signaled
    that it wants to EXIT, control goes
    back to the Engine Loop Start (2).
    If the game has signaled EXIT,
    control goes to Engine Shutdown (5).

5: Game Shutdown
    CONTROL: Engine to Game
    The game is exiting.
    Do any game-specific shutdown stuff,
    like saving game data.
	Función Asociada: exitGame()

6: Engine Shutdown
    CONTROL: Game to Engine
    The engine is exiting.
    Do any engine-specific shutdown stuff,
    like freeing engine resources.
```

<!-- TOC --><a name="uso-de-métodos-del-motor-desde-el-juego"></a>
## Uso de métodos del motor desde el juego
Cada uno de los métodos anteriormente mencionados (initGame(), updateGame() y exitGame()) recibirá como argumento un puntero o una referencia a un struct que contengan punteros a todas las funciones del motor que serán públicas. Esta estructura se llamará GameContext. De forma que desde las siguientes funciones se puede acceder a cualquiera de los métodos expuestos del motor con una sintaxis similar a esta: 
```cpp
gameContextRef->getEntitiesWithComponent(X)
```

<!-- TOC --><a name="creación-de-componentes-desde-el-juego"></a>
## Creación de componentes desde el juego
Para crear un componente para el juego se tienen que dar los siguientes pasos:
- **1.** Crear un .hpp que contenga la definición de un struct, con los atributos del componente. Este fichero contiene un atributo que es el string que buscaremos en pasos posteriores para identificar este componente.
- **2.** En el archivo de la escena de LUA leemos cada entidad y comprobamos los atributos que contienen. Dichos atributos deberían coincidir con el string de los distintos componentes existentes. En caso de encontrar alguno en el que esto no sea así lanzaremos una excepción. Cada vez que se lea un componente completo sin errores se añadirá a la lista de componentes en ejecución del juego en cpp.

<!-- TOC --><a name="creación-de-sistemas-desde-el-juego"></a>
## Creación de sistemas desde el juego
En ningún momento el juego podrá crear sistemas. Ni tener acceso directo a los sistemas del motor.

Se dota al juego de la función updateGame(). Es responsabilidad de quien programe los juegos en el motor decidir como va a programar el juego, teniendo en cuenta que los componentes no pueden tener lógica.

Se recomienda que al hacer el juego el usuario defina sus propios sistemas independientes a los del juego y que así decida el orden y cuando los llama. Pero se deja la libertad desde el motor de usar cualquier otro paradigma de programación compatible.

<!-- TOC --><a name="input"></a>
## Input
La gestión de entrada se realizará mediante un wrapper sobre **SDL3**. El sistema almacenará el estado de los dispositivos (teclado y ratón) del frame actual y del frame anterior para poder detectar transiciones (pulsaciones nuevas "down", liberaciones "up" y movimiento en caso del ratón).

### Implementación interna
El `InputManager` mantendrá dos copias de los estados: `CurrentState` y `LastState`. Al inicio de cada frame (antes de procesar la lógica del juego), se copiará el estado actual al estado anterior.

A diferencia del ratón, el teclado **no se sondeará por snapshot**, sino que **interceptará los eventos** de SDL (`SDL_PollEvent`) para actualizar selectivamente los bits correspondientes. Esto optimiza el uso de memoria y evita lecturas redundantes.

#### Teclado
Para gestionar el teclado usaremos `std::bitset`, una estructura optimizada que consume 1 bit por tecla. Usaremos `SDL_Scancode` (posición física) para indexar este set.
Hemos limitado el tamaño del buffer a **256**, asumiendo que todos los inputs relevantes para videojuegos (WASD, flechas, espacio, escape, números, teclas F1-F12) caen dentro de este rango inicial, lo que reduce drásticamente el consumo de memoria respecto al array completo de 512.

**Justificación: Scancode vs Keycode**
Se elige `SDL_Scancode` frente a `SDL_Keycode` por dos motivos principales:
1.  **Independencia del Layout (Layout Agnostic):** El Scancode referencia la ubicación física de la tecla en el hardware, independientemente del idioma configurado en el sistema operativo. Esto garantiza que los controles estándar de movimiento (como **WASD**) mantengan la misma posición ergonómica para el jugador, incluso si utiliza un teclado con distribución AZERTY o Dvorak.
2.  **Acceso Directo a Memoria:** Al usar Scancodes como índices directos para nuestro bitset, obtenemos acceso O(1) sin necesidad de mapas de conversión ni búsquedas.

#### Ratón
Para el ratón gestionaremos dos tipos de datos:
1.  **Botones:** Un array de 5 enteros/booleanos (Izquierdo, Central, Derecho, X1, X2).
2.  **Posición:** Un par de coordenadas (X, Y) para saber dónde está el cursor y cuánto se ha movido (Delta).

### Estructura de Datos y Lógica
La clase `InputManager` implementará la siguiente lógica basada en bitsets y eventos:

```cpp
// Estructura para el almacenamiento optimizado
struct input_storage {
    std::bitset<256> last_frame;
    std::bitset<256> current_frame;
};

// --- Ratón (Mantenemos la estructura auxiliar) ---
std::array<Uint8, 5> mouseButtons;
std::array<Uint8, 5> mouseLastButtons;
Vector2 mousePos;
Vector2 mouseLastPos;

// --- Lógica de Actualización ---
void updateInput() {
    // 1. Copiar estado actual al anterior (Memoria eficiente)
    // Al ser bitsets, la asignación es muy rápida
    last_frame = current_frame; 
    mouseLastButtons = mouseButtons;
    mouseLastPos = mousePos;

    SDL_Event event;
    // 2. Bucle de eventos (Polling)
    while( SDL_PollEvent( &event ) ) {
        // Filtrado de eventos de teclado
        if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
            // Protección de rango para el bitset de 256
            if (event.key.keysym.scancode < 256) {
                current_frame[event.key.keysym.scancode] = (event.type == SDL_KEYDOWN);
            }
        }
        // ... (Gestión de otros eventos como ratón o cerrar ventana)
    }
}

// --- Métodos de Acceso ---

bool getKeyState(SDL_Scancode key) {
    if (key >= 256) return false;
    return current_frame[key];
}

bool getKeyDown(SDL_Scancode key) {
    if (key >= 256) return false;
    // True si está pulsada ahora Y NO estaba pulsada antes
    return current_frame[key] && !last_frame[key];
}

bool getKeyUp(SDL_Scancode key) {
    if (key >= 256) return false;
    // True si NO está pulsada ahora Y SÍ estaba pulsada antes
    return !current_frame[key] && last_frame[key];
}

```
Aclaraciones: 1 es pulsado y 0 es no pulsado. Y tamaño 5 de raton lo pusimos para soportar los botones estándar: Izquierdo, Central, Derecho, y los botones laterales X1 y X2 (comunes en ratones gaming).

<!-- TOC --><a name="estructura-de-las-clases"></a>
# Estructura de las clases 

Documentación de Mermaid para construir los gráficos: 
	https://mermaid.js.org/syntax/classDiagram.html
---
<!-- TOC --><a name="leyenda-de-los-diagramas"></a>
## Leyenda de los diagramas
<!-- TOC --><a name="sintáxis"></a>
### Sintáxis
"*function() \: returnType*"

<!-- TOC --><a name="prefijos"></a>
#### Prefijos
- \+ Public
- \- Private
- \# Protected

<!-- TOC --><a name="sufijos"></a>
#### Sufijos
- \$ Static
- \* Abstract (Cursiva)

<!-- TOC --><a name="relaciones"></a>
#### Relaciones
```mermaid
classDiagram
classA --|> classB : Inheritance
classC --* classD : Composition
classE --o classF : Aggregation
classG --> classH : Association
classI -- classJ : Link(Solid)
classK ..> classL : Dependency
classM ..|> classN : Realization
classO .. classP : Link(Dashed)
```
---

```mermaid
---
title: Class Diagram
---
classDiagram
	GameManager *-- EntityManager
	GameManager *-- ComponentManager
	GameManager *-- SystemManager
	GameManager *-- AudioManager
	AudioManager -- Fmod
	SystemManager *-- "0..*" System
	EntityManager --> "0..*" Entity
	ComponentManager *-- "0..*" ComponentA
	ComponentManager *-- "0..*" ComponentB
	ComponentManager *-- "0..*" ComponentN
	System <|-- "0..*" SystemA
	System <|-- "0..*" SystemB
	Game ..> ECStasy
	ECStasy -- GameManager

	GameManager *-- OgreManager
	OgreManager *-- OgreSceneNode
	OgreManager -- Ogre3D

	Game -- LUA_scene_file
	LUA_scene_file ..> ECStasy
```

<!-- TOC --><a name="raii"></a>
## RAII
Todas nuestras clases usarán la técnica de programación RAII: https://en.cppreference.com/w/cpp/language/raii.html.

<!-- TOC --><a name="aplicación-de-raii"></a>
### Aplicación de RAII
- Encapsular cada recurso en una clase, donde:
	- el constructor reserva el recurso y se asegura de instaurar todos los invariantes de representación o lanzar una excepción si esto es imposible
	- el destructor libera el recurso y nunca lanzará excepciones
- Siempre usar el recurso via una instancia de una clase que aplique RAII y que cumpla una de estas dos:
	- Tiene tiempo automatico de almacenamiento o tiempo de vida finito.
	- Tiene un tiempo de vida confinado por un objeto automático o de vida finita

Esto implica que aquellas clases que requieran reservar memoria para funcionar se ocuparan de liberarla automáticamente en su destrucción.
Es decir, el tiempo de vida de un recurso será menor o igual al tiempo de vida del objeto que lo contiene.

<!-- TOC --><a name="finalidad"></a>
### Finalidad
El uso de RAII pretende conseguir:
- Que no haya memory leaks
- Que no pueda haber acceso a regiones de memoria sin inicializar o con basura

<!-- TOC --><a name="clases-importantes"></a>
## Clases Importantes

<!-- TOC --><a name="systeminterface"></a>
### SystemInterface
Implementa: 
- initSystem() 
- updateSystem()
- destroySystem()
Todos los sistemas tanto del motor como de los juegos heredan de esta clase base.

<!-- TOC --><a name="entitymanager"></a>
### EntityManager
- Contiene la lista (SparseSet) con todas las entidades vivas.
- Todas las entidades que contiene serán siempre validas

<!-- TOC --><a name="componentmanager"></a>
### ComponentManager
- Contiene una lista por tipo de componente posible
- La misma posición de distintas listas de componentes serán componentes pertenecientes a la misma entidad. Esta posición además coincidirá con la posición de la entidad en la lista de entidades del EntityManager
- Las listas de componentes

<!-- TOC --><a name="logmanager"></a>
### LogManager
- Todos los mensajes sacados por el motor o por el juego serán producidos por una instancia de esta clase
- Los mensajes serán reflejados en un fichero .log contenido en la carpeta logs del proyecto.
- Todos los mensajes impresos con esta clase llevarán hora, minutos y segundos desde que se inició el programa. Y se imprimirán en el orden en el que se hacen las llamadas al LogManager
- Usa la sintaxis del printf de c
- Se instancia al inicio con el motor, y se cierra con el motor
- Acceso al metodo print estatico de esta clase para que pueda escribir quien sea

<!-- TOC --><a name="colisiones"></a>
## Colisiones
- Cuando hay colisión entre dos entidades se añade un componente (`tasy::collision_data) a cada una (si no lo tienen ya). En este componente hay un buffer de tamaño fijo que almacena los indices de los otros objetos contra los que se ha chocado en este frame. Al final de cada frame este componente se eliminará de todos los objetos que lo tengan
- A la hora de crear el juego se podrán consultar las colisiones de una entidad con getEntityCollisions(int entityId), que devolverá una lista de indices.
  
<!-- TOC --><a name="estructura-de-componentes-del-motor-y-juegos"></a>
# Estructura de componentes del motor y juegos

<!-- TOC --><a name="arquitectura-escogida-ecs"></a>
## Arquitectura Escogida: ECS
Usaremos como base para nuestra arquitectura el modelo Entity Componente System o ECS.

Esta arquitectura tiene 3 componentes básicos:
- **Entidades**: la entidad es la unidad minima de existencia de nuestro juego. Para que algo exista, se renderice o pueda tener parametros asociados habrá de ser una entidad. 
Las entidades no albergan ningún tipo de información en su interior. Pero cada una tiene asignado un identificador implicito gracias a su representación con un SparseSet como se explicará más adelante.
- **Componentes**: contienen unicamente datos serializables y públicos. Es decir, no podrán contener referencias ni punteros. En caso de necesitar un array de datos tendrán un buffer de tamaño constante autocontenido dentro del componente. 
No podrán tener lógica, ni requerir información de otras instancias del mismo componente o de otros distintos. La única manera en la que podrán contener funciones o métodos es cuando estos sean atómicos (se modifican a si mismos para conservar los invariantes de representación) u obtengan infomación implicita en el componente.
Su tamaño debería ser el menor posible.
Cada entidad solo puede tener asociado un componente de cada tipo
- **Sistemas**: contenedores de toda la lógica del juego. No podrán hacer llamadas a otros sistemas, pero si podrán obtener información así como modificarla de los componentes de cualquier entidad existente.
El juego no podrá interactuar con los sistemas del motor de manera directa.

<!-- TOC --><a name="implementación"></a>
## Implementación
Usaremos extensivamente SparseSet para representar entidades, componentes y grupos de entidades.
Se puede ver una explicación detallada de SparseSet [aquí](anexos/SparseSet.md).

<!-- TOC --><a name="componentes-base-del-motor"></a>
## Componentes Base del Motor

<!-- TOC --><a name="transform2d"></a>
### tasy::position
Almacena la posición de la entidad como un `Vector2<float>`.

<!-- TOC --><a name="orientation"></a>
### tasy::orientation
Quaternion que almacena la orientación de un objeto.

<!-- TOC --><a name="scale"></a>
### tasy::scale
Vector 3 que almacena la escala en los ejes "xyz" del objeto

<!-- TOC --><a name="tasy_node"></a>
### tasy::node
Almacena en un vector3 de floats (4 bytes) la posición del objeto y en un un entero de 4 bytes el índice del nodo de ogre que tiene asignado.
Por lo tanto al añadir el componente tasy_node a un elemento de la escena se genera también un nodo de ogre vinculado a él. Y al quitarselo se elimina consigo el nodo de ogre.

<!-- TOC --><a name="boxcollider"></a>
### tasy::collider
Actúa como interfaz entre el motor y Bullet, creando formas sobre las que podrán darse y resolverse las colisiones entre entidades.

<!-- TOC --><a name="collisiondata"></a>
### tasy::collision_data
Almacena la información de una colisión que haya ocurrido en la misma iteración del bucle del juego. Este componente será añadido automáticamente por el motor a medida que sucedan los contactos entre colliders, y no deberá ser añadido manualmente. Una vez acaba la iteración del bucle, este componente es eliminado.

<!-- TOC --><a name="sistemas-base-del-motor"></a>
## Sistemas Base del Motor

<!-- TOC --><a name="collisionsystem"></a>
### CollisionSystem
Detecta colisiones entre objetos de dos grupos o escenas (no necesariamente distintos).

Contiene el método AddCollisionGroups(ComponentID1, ComponentID2). Ambos ID son enteros asignados en tiempo de ejecución que se corresponden con el id asignado a dichos componentes.

Al comienzo de cada ciclo de juego comprobará las colisiones entre todos los grupos de componentes que se le han añadido hasta el momento. En caso de que exista una colisión se realizará el comportamiento especificado en el apartado [Colisiones](#colisiones)

Es el responsable de que dos objetos no puedan encontrarse uno dentro del otro.

<!-- TOC --><a name="raycast-collision"></a>
#### Raycast Collision
Ogre permite usar trazado de rayos para colisioner con las AABBs de objetos en escena: https://wiki.ogre3d.org/tiki-index.php?page=Raycasting+to+the+polygon+level#Method_for_raycast

<!-- TOC --><a name="input-system"></a>
### Input System
Ver el apartado [Input](#input).
Guarda el input y permite al juego obtener información de que teclas han sido pulsadas este frame, cuales estan pulsadas y cuales se han dejado de pulsar este frame.

<!-- TOC --><a name="render2dsystem"></a>
### Renderizado 2D
Itera sobre la lista de objetos con representación 2D y los plasma en pantalla.

Tiene 2 metodos:
- drawBackground(): que se ejecuta antes de hacer la llamada a dibujar los objetos 3D, y que por lo tanto quedará detrás de los objetos 3D.
- drawForeground(): que se ejecuta después de hacer la llamada a dibujar los objetos 3D, y que por lo tanto dibuja por encima de estos.

Si además estos objetos tienen un Transform2D usará la escala, rotación y posición para obtener donde pintar la textura en el Viewport.
En caso de no tener un Transform2D usará rotación 0, posición (0,0) y escala (1,1).

<!-- TOC --><a name="implementación-1"></a>
#### Implementación
Podríamos usar SDL para pintar cosas en 2D, pero ya que vamos a usar ogre para dibujar en 3D posiblemente sea más sencillo hacerlo todo con este ultimo.

Aquí hay un ejemplo de código que implementa sprites 2d en Ogre: https://wiki.ogre3d.org/tiki-index.php?page=SpriteManager2d&structure=Cookbook

Para poder decidir cuales se pintan antes que los objetos 3D y cuales después que los objetos 2D asignandoles distintos render queues IDs. Se renderiza del más bajo al más alto. Fuente: https://forums.ogre3d.org/viewtopic.php?p=265546

<!-- TOC --><a name="render3dsystem"></a>
### Renderizado 3D
Hace la llamada a Ogre para que renderice los objetos 3D en la escena actual

<!-- TOC --><a name="render-de-objetos-3d"></a>
## Render de Objetos 3D
![organización de la únion con Ogre3D](images/EsquemaUnionOgre.png)
Usaremos nuestra arquitectura de ECS para unir Ogre con ECStasy.

Necesitaremos dos nuevos componentes:
- **`tasy::node`:** que contiene un vector3 de posición y un entero que apunta a la posición en la pila del nodo de ogre que contiene.

- **`tasy::mesh`:** que contiene un string con el nombre de la malla que usará el nodo.

Los objetos de Ogre se manejan por escenas. Por lo que nosotros usaremos una parte de memoria separada por cada escena.

<!-- TOC --><a name="la-pila-de-nodos-de-la-escena"></a>
### La Pila de Nodos de la Escena
Usaremos una estructura que se asemeja a una pila, pero que conserva el acceso aleatorio en O(1) de sus métodos.

Esto es así, porque apilaremos escenas sobre una misma estructura de datos que almacene los nodos de la escena. De forma que al salir de una escena se volverá a la anterior si había alguna. Y si no había se cerrará el juego. Eliminando todos los nodos de la escena al salir de ella.

Necesitaremos una estructura auxiliar que sea un vector. Por cada escena actualmente en la pila contendrá una entrada. Cada entrada estará asignada a una de las escenas. Y contendrá un puntero a la siguiente dirección de memoría disponible para insertar nuevos nodos en la escena correspondiente.

Se puede ver esta estructura representada en la imagen superior. A la izquierda debajo de Ogre Backend.


<!-- TOC --><a name="pipeline-de-generación-de-contenido"></a>
# Pipeline de generación de contenido
En pipeline de generación de contenido el motor transforma los archivos externos del juego (mapas, prefabs, scripts y recursos) en entidades y componentes funcionales dentro de la escena.

El proceso será similar al siguiente:

A[Archivo de datos] --> B[Lectura]

B -->|Error| X [Log por consola]

B -->|OK| C [EntityManager]

C --> D [ComponentManager]

D --> E [Scene]

A. Creación de archivos de datos
Se crean los archivos de datos base (.txt, .material, .lua, .png, .wav, .mp3, etc.) que contienen la información necesaria para definir el contenido del juego.

B. Lectura e interpretación de la escena
Al iniciarse el motor, se carga el archivo de escena correspondiente (por ejemplo, un archivo Scene1.txt), el cual describe todas las entidades presentes en la escena, como el mapa del terreno, el jugador, los NPCs y el resto de elementos del juego.
Estos datos son interpretados por un sistema de carga, que valida la información y genera mensajes de log en caso de error (archivo inexistente, recurso no encontrado o formato incorrecto).

En caso de no producirse errores críticos, el sistema de carga crea entidades vacías en el EntityManager y les asigna componentes en función de los datos descritos en el fichero.

C. Creación y almacenamiento de componentes
Cada componente es creado y almacenado en el ComponentManager utilizando estructuras de tipo SparseSet, quedando asociado a su entidad mediante su identificador único.

D. Incorporación a la escena y ejecución
Una vez completada la carga, las entidades pasan a formar parte de la escena activa y pueden ser procesadas por los distintos sistemas del motor durante el bucle principal.

1. Pipeline por Tipo de Recurso

	1.1 Modelos 3D (Render - OGRE)
   
		Herramienta: Blender
			--> AssetsRaw: .fbx
		
		Proceso
		
		Creación del modelo en Blender
		Exportación a formato .fbx
		El AssetBuilder convierte .fbx a .mesh
		El motor carga la malla mediante OGRE
		
			--> AssetsBuilt: .mesh

	1.2 Texturas (Render - OGRE)
	
		Herramienta: 
			--> AssetsRaw: .png
		
		Proceso
		
		Creación de la textura
		Exportación a .png
		El AssetBuilder convierte a .dds y optimiza la textura
		OGRE carga la textura a través del sistema de materiales
			--> AssetsBuilt: .dds
	
	1.3 Materiales (Render - OGRE)
	
		Herramienta: Editor de texto
			--> AssetsRaw: .material
		
		Proceso
		
		Definición del material mediante scripts OGRE
		Validación por el AssetBuilder
		Copia al directorio de AssetsBuilt
			--> AssetsBuilt: .material
	
	1.4 Carga de Datos (LUA)
	
		Herramienta: Editor de texto (LUA)
		AssetsRaw: .lua
		
		Proceso
		
		Escritura de scripts de datos inicales
		Validación sintáctica
		Compilación a bytecode LUA (.luac)
		Carga por el sistema de scripting
		
			--> AssetsBuilt: .luac
	
	1.6 Audio (FMOD)
	
		Herramienta: Audacity / LMMS
		AssetsRaw: .wav
		
		Proceso
		
		Creación de sonido o música
		
		Exportación a .wav
		
		Conversión a .ogg mediante AssetBuilder
		
		Carga por FMOD
		
		AssetsBuilt: .ogg

2. AssetBuilder

		El AssetBuilder es una herramienta propia desarrollada como parte del proyecto. Su función es automatizar el procesamiento de recursos.
	
	Responsabilidades

		Validación de archivos
		Conversión de formatos
		Optimización básica
		Generación de AssetsBuilt
