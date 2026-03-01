# ECS (Entity–Component–System)

## Introducción: ¿por qué ECS?

En el desarrollo de videojuegos, el modelo clásico basado en **OOP con herencia** o incluso en **Entity–Component (EC)** suele funcionar bien en proyectos pequeños, pero empieza a mostrar límites claros cuando el juego crece en complejidad, tamaño de equipo y exigencias de rendimiento.

### Problemas habituales de OOP con herencia

* **Jerarquías rígidas**: las clases base acaban acumulando demasiada responsabilidad.
* **Explosión de subclases**: cada variación de comportamiento crea una nueva clase.
* **Bajo rendimiento**: los datos suelen estar dispersos en memoria, penalizando la caché de CPU.
* **Difícil iteración**: pequeños cambios de diseño requieren tocar muchas clases.

### Limitaciones del modelo Entity–Component (EC)

El modelo EC mejora la flexibilidad al separar datos en componentes, pero:

* El comportamiento suele seguir viviendo dentro de la entidad.
* Aparecen dependencias implícitas entre componentes.
* El flujo de ejecución se vuelve difícil de razonar y paralelizar.

### Qué aporta ECS

ECS separa **qué tiene un objeto (datos)** de **qué se hace con esos datos (comportamiento)**:

* **Entities**: identificadores vacíos (IDs).
* **Components**: datos puros, sin lógica.
* **Systems**: lógica que opera sobre conjuntos de componentes.

Beneficios clave:

* **Diseño orientado a datos (Data-Oriented Design)**.
* **Mejor rendimiento**: datos contiguos y acceso secuencial.
* **Escalabilidad**: fácil añadir nuevos comportamientos sin tocar lo existente.
* **Código más predecible y mantenible en equipo**.

---

## El Framework ECS: responsabilidades

El framework ECS se encarga de los detalles complejos y de bajo nivel:

### Entity Manager

* Creación y destrucción de entidades.
* Gestión de IDs y reciclado seguro.

### Component Manager (uso de Sparse Sets)

* Organización eficiente de componentes en memoria.
* Maximiza localidad de datos y uso de caché de CPU.
* El objetivo no es solo “usar componentes”, sino **arquitectura de memoria correcta**.

### System Manager

Lado motor para los sistemas base y lado juego (?)

* Define el **pipeline de ejecución**.
* Ordena sistemas.

### Queries

* API de alto nivel ofrecida por el motor para que los sistemas obtengan los datos que necesitan.
* Los sistemas **no buscan**, reciben flujos ya filtrados por el motor.



**Resumen**:
*Alto nivel*: entities, components, systems.
*Bajo nivel*: rendimiento, memoria, queries.

---

## Metodología para diseñar gameplay con ECS

### Data First Design

En ECS siempre empezamos por la pregunta:

> **¿Qué datos necesita este objeto para existir y funcionar?**

No cómo se comporta, ni qué hace todavía.

---

## 1) Deconstruir un Game Object en datos puros

* Elige una sola entidad.
* Lista **toda** la información que necesita:

  * posición
  * orientación
  * escala
  * velocidad
  * vida
  * daño
  * estado
  * temporizadores
  * malla

* No te preocupes aún por cómo se usará.

---

## 2) Agrupar los datos en componentes de propósito único

* Cada componente representa **un único concepto**.
* Aplica separación de responsabilidades.
* Hay componentes ofrecidos por el motor por defecto, pero en la DLL de juego se definirán los que hagan falta.

Por defecto del motor (más informaciones en doc arquitectura):

* `Transform2D`
* `Orientation`
* `Scale`
* `tasy_node`
* `tasy_nodeName`
* `Scale`
* `Graphics2D`
* `Graphics3D`
* `BoxCollider`
* `CollisionData`

Definidos por el juego, por ejemplo:

* `HealthComponent`
* `DamageComponent`

### Marker Components (Tag Components)

Componentes sin datos, solo significado.
Son producidos por un sistema y consumido por otro distinto.

Ejemplos:

* `DestroyComponent` : marca una entidad para destruir
* `InvisibleComponent` : señala al render system que no se renderiza esta entidad


Sirven para que los sistemas identifiquen entidades sin añadir estado.
Problema: componentes como marcadores no sustituyen completamente eventos. Por ejemplo, un evento de muerte del personaje puede disparar varios sistemas: de vida, UI, animaciones etc. Si se produce un componente de tag de muerte y no hay un sistema de eventos dedicado, quien es responsable por consumir ese tag? El último del pipeline?

---

## 3) Ensamblar la entidad

* Una entidad es solo un ID.
* Se le **adjuntan componentes**.
* Empieza por los más genéricos.

Idea clave:

> **Un objeto es lo que tiene, no lo que es**

Esto permite reutilización, combinaciones libres y escalabilidad.

---

## Sistemas: del dato al comportamiento

Si los componentes son **sustantivos**, los sistemas son **verbos**.

Cambiamos el foco:

* ¿Qué comportamientos tiene el juego?
* ¿Qué procesos ocurren cada frame?

Tenemos sistemas base ofrecidos por el motor. En la ejecución del bucle principal (comandada por el motor), este tiene definido un pipeline de ejecución de sus sistemas ofrecidos por defecto. Después de actualizar `InputSystem` y antes que llame a su `RenderSystem`, por ejemplo, el motor va a llamar la DLL de juego por `updateGame`. En la DLL estará definido el pipeline de sus sistemas propios. 
(Lo dicho arriba hay que hablar con el grupo motores. A saber si se registra un sistema por una API del motor o si el juego tiene todo en `updateGame`)

---

## 4) Traducir el comportamiento a sistemas

Haz una lista de acciones de alto nivel. Hay:

* Leer input del jugador -> `InputSystem` del motor
* Mover entidades -> motor? Hay que discutirlo
* Detectar colisiones -> `CollisionSystem` del motor
* Aplicar daño -> `DamageSystem` propio del juego (estará en su update)
* Actualizar IA -> `AISystem` motor o juego?
* Renderizar -> `RenderSytem2D` y `RenderSystem3D` del motor

Piensa también en el **orden lógico** dentro del game loop, es decir, que hay un pipeline, una secuencia de correcta ejecución de los sistemas.

---

## 5) Agrupar acciones en sistemas de propósito único

Un sistema:

* Tiene **una sola responsabilidad**.
* Consulta un conjunto específico de componentes por la API ofrecida por el motor.
* Ejecuta **una única tarea** sobre esos datos.

Ejemplos:

* `MovementSystem`
* `DamageApplySystem`
* `HealthSystem`
* `UpgradeWeaponSystem`

### Qué NO debe hacer un sistema

* Buscar componentes manualmente.
* Tener bucles anidados complejos.
* Llenarse de `if (hasComponent)`.

Los sistemas iteran **streams de datos (componentes en memoria contigua) ya filtrados** por la arquitectura ECS del motor.

---

## Sistemas como pipeline de datos

Piensa en los sistemas como una cadena:

1. **Sistema amplio**: detecta candidatos
2. **Sistema filtro**: reduce casos
3. **Sistema aplicador**: modifica estado

Ejemplo:

* `CollisionSystem` → pares de colisión
* `DamageCandidateSystem` → pares con daño
* `DamageApplySystem` → reduce vida

Otro ejemplo:

* `HealthSystem` (productor) detecta `hp < 0`
* Añade `DeathEventComponent`
* `DeathSystem` (consumidor) gestiona la muerte

Esto es para que los sistemas estén lo más desacoplados posible.

---

## Buenas prácticas en diseño de sistemas

1. **Responsabilidad única**
   Sistemas pequeños y enfocados.

2. **Sistemas sin estado**
   No guardan datos internos. Todo vive en componentes.

3. **Independencia de entidades concretas**
   Los sistemas no conocen “entidades especiales”, solo conjuntos de datos.

Esto hace los sistemas:

* Deterministas
* Paralelizables (si queremos nos meter con esto)
* Fáciles de testear

---

## Conclusión

ECS no es solo una arquitectura técnica, es una **forma de pensar el juego**:

* Primero datos
* Luego comportamiento
* Sistemas pequeños y claros
* Flujo de datos explícito

Este enfoque permite que todo el equipo piense el juego como un **sistema coherente y escalable**, preparado para crecer sin colapsar como en proyectos 2.
