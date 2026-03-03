# Visual Studio: from Zero to Hero

>Versión 1 - 03/03/26

>[IMPORTANTE] **Por favor, leedlo todo, porque absolutamente todo que está aquí es relevante para el proyecto, el grupo y a ti como desarrollador@. No hay links a apartados porque no sé cómo ponerlos y porque es para leer todo, de todas las formas.**

**Apartados**:

0. Introducción - Visual Studio: Solution & Projects
1. Los build.bat
2. Build: cómo poner en marcha lo ya está
3. Estructura de las carpetas
4. Project: cómo crear un nuevo proyecto
5. Properties de un proyecto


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

[!] Hacedlo ahora, si ya no tenéis: doble click en ```build.bat``` de 2526-Grupo04-ECStasy. Mientras está haciendo sus cosas podéis seguir leyendo.
---


## 2 Build: cómo poner en marcha lo ya está 
### 2.1 Antes de todo, haced lo que pongo en las capturas abajo:
0) Abrid ```Tasy_Engine.slnx```, en la raíz del repositorio, en Visual Studio 2026.
1) Click derecho en la solución en *solution explorer*
2) *Properties* (Propiedades)
3) *Current selection* -> Ok

<img width="352" height="466" alt="Snipaste_2026-03-01_13-54-35" src="https://github.com/user-attachments/assets/d65b8823-5625-40e6-bc50-9a0e8b0cd50d" />
<img width="1784" height="955" alt="Snipaste_2026-03-01_13-57-23" src="https://github.com/user-attachments/assets/8ba6e890-568e-4aaa-b8eb-e1297391e2e8" />

---
### 2.2 Solution Explorer: Solución y sus proyectos
[!] ```build.bat``` tiene que haber hecho todo antes de que intentéis cualquier compilación!

Se puede hacer la *build* de cada proyecto por separado (*references* las explicaré más adelante) clicando con el derecho y *Build*, o con el proyecto seleccionado darle F5, o en el botón verde.

<img width="937" height="710" alt="Snipaste_2026-03-02_23-51-18" src="https://github.com/user-attachments/assets/ad826530-5890-4ede-9c13-53332a1f8907" />

<img width="954" height="732" alt="Snipaste_2026-03-02_23-55-35" src="https://github.com/user-attachments/assets/f1b22140-d7d3-4cc7-9c32-6a4770338ca2" />

---
## 3. Estructura de las carpetas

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


```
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
│   ├── tasy_audio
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
├── Directory.Build.props
├── README.md
└── .gitignore
```

---
## 4. Project: cómo crear un nuevo proyecto
### 4.1. Creando un *project*
Como la solución es una colección de proyectos, estos deben ser creados en ella: 
> Click derecho en *Solution* -> *Add* -> *New Project*

[!] Ojo: *Empty Project C++* -> elige el nombre del proyecto e id a la carpeta PROJECTS del repositorio. Los proyectos deben ser creados ahí!


<img width="415" height="460" alt="Snipaste_2026-03-02_15-09-20" src="https://github.com/user-attachments/assets/2e1e8715-5519-4d4d-9457-22a10e9229c7" />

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


<img width="853" height="529" alt="Snipaste_2026-03-03_00-44-33" src="https://github.com/user-attachments/assets/7c326bfa-0244-45f8-904e-43d9ebf731b7" />

1) Configuration: Debug/Release. Esto define qué configuración será la salida
2) Platform: x64

[!] OJO, todo lo que cambieis de properties está asociado a la combinación *Configuration* y *Platform* que tenéis arriba. Es decir, los cambios de propiedades son específicos de la configuración y la plataforma escogida. Si queréis una propiedad aplicada a todas, seleccionad All para *Configuration* y *Platform*.

3) Configuration Properties -> General

4) Output Directory: directorio donde se va a generar el .exe, o .lib, o .dll del proyeto
5) Intermediate Directory: directorio de archivos temporales .obj etc
6) Configuration Type: si es un .exe, .lib, .dll

[!] Importante: los .exe son los que tienen main(). Si intentéis compilar un proyecto sin una función main() te va a dar error de linker por no encontrarla.

### 5.1 Macros
Las macros son cadenas que son sustituidas por Visual Studio. Por ejemplo, $(SolutionDir) en mi ordenador es la ruta del directorio donde está ```Tasy_Engine.slnx``` específica de mi máquina. Se puede verificar qué te retornan las macro. Dependiendo de *Configuration* y *Platform*, algunas macros retornan valor distintos.

<img width="1162" height="656" alt="Snipaste_2026-03-03_01-02-40" src="https://github.com/user-attachments/assets/bde86b2f-1ac9-446e-be47-ff316c54e525" />

### 5.2 Configuration Properties -> General
Todos los proyectos tienen este apartado de propiedades como en la imagen anterior.
Cuando creéis un nuevo proyecto tenéis que cambiar cosas ahí. El fichero Directoy.build.props que hay en la raíz del repo os hace algunas cosas por defecto, porque todo proyecto hereda de ello. Echad un ojo.

#### 5.2.1 Configuration Type
Tipo de configuración: este proyecto es un .exe, un .lib, un .dll? Si tiene main() es un .exe, si es un módulo será un .lib. Por ejemplo, el motor es un .exe, pero tasy_rendering es una .lib, o sea, que no se ejecuta. Claro, el .exe del motor usa sua módulos como este y entonces hay decirle dónde está. Luego veremos cómo.

#### 5.2.2 Platform
De momento solo x64.

#### 5.2.3 Output Directory
Abajo tenéis dos ejemplos, uno de un .exe y otro de .lib. Fijaos solamente en el *Output Directory*, donde están siendo generados los ficheros finales de la build. Un montón de macros que se resuelven a rutas específicas de tu ordenador. Mirad lo que cambia en cada imagen. Los .lib están siendo generados en lib/ y los .exe (también .dll estarán ahí) en bin/. Cuando creéis un nuevo proyecto tenéis que configurar esto para que los archivos salgan en la carpeta correta como lo dicho.

<img width="1443" height="348" alt="Snipaste_2026-03-03_09-01-54" src="https://github.com/user-attachments/assets/bff343c4-69a1-4412-9ec1-ad41512107ce" />

<img width="1470" height="362" alt="Snipaste_2026-03-03_09-02-37" src="https://github.com/user-attachments/assets/d7906be0-d09f-4cff-b771-8fc40aefb2a0" />

#### 5.2.3 Intermediate Directory
No debería ser necesario tocar esto. Mirad lo que hay en esta carpeta por curiosidad.

#### 5.2.4 Working Directory


#### 5.2.5 En resumen
Qué tenéis que hacer en esta ventana: definir si es .exe, .lib y también si va a la lib/ o bin/ (las carpetas que están en la raíz del repo.

### 5.3
