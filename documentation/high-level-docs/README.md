# ECSTasy: Documentación de API top-level

## Tipo `tasy::engine`

### Ejemplos

<!-- TODO -->

### Tipos relacionados

#### Tipo `tasy::entity`

[`tasy::entity`](#tipo-tasyentity) es el identificador de una entidad en el motor. Dependiendo del estado del motor podría hacer referencia a una entidad válida (existente) o a una entidad no válida (no existente).

Se garantiza que el tipo [`tasy::entity`](#tipo-tasyentity) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Se puede pensar en el tipo como un número entero. Su implementación podría ser:

```c++
using entity = std::uint64_t;
```

#### Tipo `tasy::component`

[`tasy::component`](#tipo-tasycomponent) es el identificador de un grupo de componentes almacenados con el mismo tipo en el motor.

Se garantiza que el tipo [`tasy::component`](#tipo-tasycomponent) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Se puede pensar en el tipo como un número entero. Su implementación podría ser:

```c++
using component = std::uint64_t;
```

#### Tipo `tasy::resource`

[`tasy::resource`](#tipo-tasyresource) es el identificador de un recurso que es posible almacenar en el motor.

Se garantiza que el tipo [`tasy::resource`](#tipo-tasyresource) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Se puede pensar en el tipo como un número entero. Su implementación podría ser:

```c++
using resource = std::uint64_t;
```

#### Tipo `tasy::view<Components...>`

Es una vista de entidades que tienen los componentes especificados en `Components...`. Se puede iterar sobre esta vista para obtener cada una de las entidades que cumplen la condición.

Al iterar sobre la vista se devuelve un iterador por el cual se puede acceder a cada uno de los componentes de la entidad siendo iterada y a su identificador de entidad.

El acceso a los componentes en el iterador y al identificador de entidad se realiza en tiempo constante `O(1)`.

Como ejemplo, si se tiene una vista [`tasy::view<position&, const velocity>`](#tipo-tasyviewcomponents) se puede iterar sobre esta para obtener cada una de las entidades que tienen ambos componentes `position` y `velocity` y acceder a los datos de estos componentes para cada entidad.

Ejemplo de iteración sobre una vista:

```c++
auto view = engine.iter<position&, const velocity>(position_id, velocity_id);
for (const auto &it : view) {
    position &pos = it.get<position>();
    const velocity vel = it.get<velocity>();

    pos += vel * delta_time;
}
```

El iterador devuelto por la vista se puede deconstruir para acceder a cada uno de los componentes de la entidad siendo iterada y a su identificador de entidad:

```c++
auto view = engine.iter<position&, const velocity>(position_id, velocity_id);
for (const auto &[entity, pos, vel] : view) {
    (void)entity;
    pos += vel * delta_time;
}
```

Los iteradores devueltos por la vista tienen métodos `tasy::view::iterator::get<Component>` para acceder a cada uno de los componentes de la entidad siendo iterada. Y método `tasy::view::iterator::entity` para acceder al identificador de entidad de la entidad siendo iterada.

Debe considerarse bien el diseño de una *query* para obtener una vista del motor, pues la llamada a tasy::view::iterator::entity incurre en una indirección adicional durante la iteración. Además que si se necesita conocer el identificador de entidad para ejecutar lógica condicional basado en el estado o los componentes de la entidad, es posible que se pueda evitar esta necesidad con un diseño diferente de la *query*.

Una mejora en el diseño de *queries* sería, por ejemplo cambiar este diseño:

```c++
auto shared_view = engine.iter<const alive>(alive_id);
for (const auto &[entity, alive] : shared_view) {
    // Half of our alive entities are wounded, half are not. This logic makes it harder for the cpu branch predictor to reliably predic which code-path will be taken. This hurts performance.
    if (engine.has<wounded>(entity, wounded_id)) {
        // ...
    } else {
        // ...
    }
}
```

Por este diseño:

```c++
auto wounded_view = engine.iter<const alive, const wounded>(alive_id, wounded_id);
for (const auto &[entity, alive, wounded] : wounded_view) {
    // ...
}
auto healthy_view = engine.iter<const alive, const healthy>(alive_id, healthy_id);
for (const auto &[entity, alive, healthy] : healthy_view) {
    // ...
}
```

### Tipos *handle* y estabilidad

El motor reconoce una serie de *handles* a recursos de la aplicación.

Se puede pensar en un *handle* como una "llave" o "clave" que te permite acceder a su recurso asociado. Por ejemplo, una entidad [`tasy::entity`](#tipo-tasyentity) es un *handle* que te permite acceder a la entidad guardada en el motor y a todos los componentes que le pertenezcan.

Un *handle* es estable si y solo si se garantiza que **su valor**, en dos ejecuciones distintas para dos máquinas potencialmente distintas, **identifica el mismo recurso en todos los casos de manera unívoca**.

Así, los *handles* pueden existir estables e inestables.

Un ejemplo de handle inestable es un puntero. En un dado momento un objeto se puede referenciar a través de un puntero a él. Pero si se lanza otra vez la aplicación y ese objeto vuelve a existir, no hay garantías de que el puntero que lo referenciaba en la ejecución anterior te permita acceder al recurso de nuevo.

#### Tipos *handle* estables

- [`tasy::entity`](#tipo-tasyentity)
- [`tasy::component`](#tipo-tasycomponent)
- [`tasy::resource`](#tipo-tasyresource)
<!-- - [`tasy::mesh::name`](#componente-tasymesh) -->

#### Tipos *handle* inestables

- `T *`
- [`tasy::node::index`](#componente-tasynode)
- [`tasy::mesh::index`](#componente-tasymesh)

<!-- TODO: Hablar un poco más de que son estos tipos y sus "consecuencias" -->

### Inicialización y destrucción

<!-- TODO -->

### Entidades

<!-- TODO -->

### Componentes

<!-- TODO -->

#### Componentes built-in

##### Componente `tasy::node`

```c++
struct tasy::node {
    std::size_t index;
    tasy::position position;
};
```

<!-- TODO: Ogre, scene (stack) frame -->

##### Componente `tasy::mesh`

```c++
struct tasy::mesh {
    std::size_t index;
    /* 
    * I think Ogre's meshes can be indexed within the Ogre::SceneNode.
    * So no need to store instead the name of the mesh or Ogre::SubEntity
    *
    * std::array<char, 8> name;
    * std::size_t size;
    */ 
};
```

### Recursos

<!-- TODO -->

### Funciones ECS

#### Función `tasy::engine::allocate_entity`

```c++
tasy::entity tasy::engine::allocate_entity(void);
```

Reserva una nueva entidad en el motor y devuelve su identificador.

Tras obtener la entidad garantiza que ninguna llamada sucesiva a [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) devolverá el mismo identificador de entidad, a menos que se haya liberado explícitamente la entidad previamente reservada con [`tasy::engine::free_entity`](#función-tasyenginefree_entity).

Solo se aloca (reserva) el identificador de entidad. No se reserva ningún tipo de memoria adicional para componentes que este pueda tener. Por lo que esta llamada tiene un coste amortizado `O(1*)`.

Nótese que la entidad solo ha sido reservada para que no pueda ser obtenida por otra llamada a [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity). El identificador devuleto todavía no es válido en el motor para trabajar con componentes o referirse a este. Debe llamarse a [`tasy::engine::register_entity`](#función-tasyengineregister_entity) con el identificador obtenido para que la entidad pase a estar "viva" en el motor y pueda ser referenciada para trabajar con componentes.

#### Función `tasy::engine::free_entity`

```c++
void tasy::engine::free_entity(const tasy::entity entity);
```

Libera una entidad previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity).

Implica que tras liberar la entidad el mismo identificador de entidad podría volver a ser reservado y devuelto al usuario nuevamente con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity).

##### Contrato `tasy::engine::free_entity`

Es ilegal liberar una entidad que no ha sido previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity). Es ilegal liberar una entidad que ya ha sido liberada previamente.

Es ilegal liberar una entidad que no ha sido de-registrada con [`tasy::engine::deregister_entity`](#función-tasyenginederegister_entity).

Una violación del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::register_entity`

```c++
void tasy::engine::register_entity(const tasy::entity entity);
```

Registra una entidad previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) para que esta pase a estar "viva" en el motor y pueda ser referenciada para trabajar con componentes.

Si se intenta llamar a cualquier función del motor que pida una [`tasy::entity`](#tipo-tasyentity) con un identificador de entidad que no ha sido registrado previamente con [`tasy::engine::register_entity`](#función-tasyengineregister_entity) la aplicación abortará con motivo de error.

Se puede llamar con un identificador de entidad **no obtenido mediante [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity)** de forma segura. Este es el mecanismo que habilita *random-registration* para **registrar por ejemplo entidades obtenidas de fuentes externas al motor** (ej: un fichero de escena).

Al registrar una entidad puede que se reserve preventivamente memoria para componentes adicionales. Así que, aunque el coste es `O(1*)` amortizado. La reserva de espacio para componentes es de un tamaño más considerable que el coste de reservar el identificador de entidad.

#### Función `tasy::engine::deregister_entity`

```c++
void tasy::engine::deregister_entity(const tasy::entity entity);
```

De-registra una entidad previamente registrada con [`tasy::engine::register_entity`](#función-tasyengineregister_entity) para que esta deje de estar "viva" en el motor y no pueda ser referenciada para trabajar con componentes.

Efectivamente, "mata" a la entidad y "elimina" todos los componentes asociados
que tuviera.

Es similar a un "destroy". Por ejemplo, se llamaría a esta función para "despawnear" proyectiles que han impactado, enemigos que han muerto, etc. Y finalmente al salir de un nivel se destruirían con esta llamada a todas las entidades que se han creado para ese nivel.

Nótese que el identificador de entidad sigue estando reservado hasta que se llame a [`tasy::engine::free_entity`](#función-tasyenginefree_entity) con el mismo identificador. Es importante si se quiere desprender de la entidad permanentemente, liberar el identificador de entidad posteriormente para que pueda ser reutilizado por otras entidades futuras. **No hacerlo podría provocar una fuga de memoria a largo plazo**. No obstante, este mecanismo podría ser usado para **implementar una *pool* de entidades**, donde se reservan un número fijo de entidades al inicio y, aunque "mueran" se van reusando a lo largo de la ejecución del programa sin necesidad de liberar el identificador de entidad.

##### Contrato `tasy::engine::deregister_entity`

Es ilegal de-registrar una entidad que no ha sido previamente registrada con [`tasy::engine::register_entity`](#función-tasyengineregister_entity). Es ilegal de-registrar una entidad que ya ha sido de-registrada previamente.

Una violación del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::allocate_component`

```c++
tasy::component tasy::engine::allocate_component(void);
```

Reserva un nuevo component en el motor y devuelve su identificador.

Tras obtener el componente garantiza que ninguna llamada sucesiva a [`tasy::engine::allocate_component`](#función-tasyengineallocate_component) devolverá el mismo identificador de component, a menos que se haya liberado explícitamente la entidad previamente reservada con [`tasy::engine::free_component`](#función-tasyenginefree_component).

Solo se aloca (reserva) el identificador de component. No se reserva ningún tipo de memoria adicional para almacenar estos componentes. Por lo que esta llamada tiene un coste amortizado `O(1*)`.

Nótese que la entidad solo ha sido reservada para que no pueda ser obtenida por otra llamada a [`tasy::engine::allocate_component`](#función-tasyengineallocate_component). El identificador devuleto todavía no es válido en el motor para trabajar con componentes o referirse a este. Debe llamarse a [`tasy::engine::register_component`](#función-tasyengineregister_componentcomponent) con el identificador obtenido para que la entidad pase a estar "viva" en el motor y pueda ser referenciada para trabajar con componentes.

#### Función `tasy::engine::free_component`

```c++
void tasy::engine::free_component(const tasy::component component);
```

Libera un componente previamente reservado con [`tasy::engine::allocate_component`](#función-tasyengineallocate_component).

Implica que tras liberar el componente el mismo identificador de component podría volver a ser reservado y devuelto al usuario nuevamente con [`tasy::engine::allocate_component`](#función-tasyengineallocate_component).

##### Contrato `tasy::engine::free_component`

Es ilegal liberar un componente que no ha sido previamente reservado con [`tasy::engine::allocate_component`](#función-tasyengineallocate_component). Es ilegal liberar un componente que ya ha sido liberado previamente.

Es ilegal liberar un componente que no ha sido de-registrado con [`tasy::engine::deregister_component`](#función-tasyenginederegister_componentcomponent).

Una violación del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::register_component<Component>`

```c++
template <typename Component>
tasy::component tasy::engine::register_component(const tasy::component component);
```

Registra un componente previamente reservado con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) para que esta pase a estar "vivo" en el motor y pueda ser referenciada para trabajar con componentes.

Si se intenta llamar a cualquier función del motor que pida un [`tasy::entity`](#tipo-tasyentity) con un identificador de entidad que no ha sido registrado previamente con [`tasy::engine::register_component`](#función-tasyengineregister_componentcomponent) la aplicación abortará con motivo de error.

Se puede llamar con un identificador de componente **no obtenido mediante [`tasy::engine::allocate_component`](#función-tasyengineallocate_component)** de forma segura. Este es el mecanismo que habilita *random-registration* para **registrar por ejemplo componentes obtenidas de fuentes externas al motor** (ej: un fichero de escena).

Al registrar un componente puede que se reserve preventivamente memoria para varias instancias de este mismo. Así que, aunque el coste es `O(1*)` amortizado. La reserva de espacio para componentes es de un tamaño más considerable que el coste de reservar el identificador de componente.

#### Función `tasy::engine::deregister_component<Component>`

```c++
template <typename Component>
void tasy::engine::deregister_component(const tasy::component component);
```

De-registra un componente previamente registrado con [`tasy::engine::register_component`](#función-tasyengineregister_componentcomponent) para que este deje de estar "vivo" en el motor y no pueda ser referenciado.

Efectivamente, "mata" a el componente y "elimina" todos las instancias que tuviera.

Es similar a un "destroy". Por ejemplo, se llamaría a esta función para quitar un componente de estado como veneno. Y finalmente al salir de un nivel se destruirían con esta llamada a todas los componentes que dejan de tener sentido fuera de ese nivel.

Nótese que el identificador de componente sigue estando reservado hasta que se llame a [`tasy::engine::free_component`](#función-tasyenginefree_component) con el mismo identificador. Es importante si se quiere desprender del componente permanentemente, liberar el identificador de componente posteriormente para que pueda ser reutilizado por otros componentes futuros. **No hacerlo podría provocar una fuga de memoria a largo plazo**. No obstante, este mecanismo podría ser usado para **implementar una *pool* de objetos**, donde se reservan un número fijo de componentes de este tipo al inicio y, aunque desaparezcan dichos estados, o cuando aquellas entidades que los usan "mueran" se van reusando a lo largo de la ejecución del programa sin necesidad de liberar el identificador de componente.

##### Contrato `tasy::engine::deregister_component`

Es ilegal de-registrar un componente que no ha sido previamente registrado con [`tasy::engine::register_component`](#función-tasyengineregister_componentcomponent). Es ilegal de-registrar un componente que ya ha sido de-registrado previamente.

Una violación del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::iter<Components...>`

```c++
template <typename... Components>
auto tasy::engine::iter(tasy::component component...) -> tasy::view<Components...>;
```

Devuelve una vista [`tasy::view<Components...>`](#tipo-tasyviewcomponents) de entidades que tienen los componentes especificados en `Components...`.

Los componentes solicitados en `Components...` son proporcionados con los mismos calificadores de tipo que se especifican en la llamada a esta función.

Por ejemplo, si se llama a esta función con `position&` el componente `position` en la vista devuelta tendrá el mismo calificador de tipo `&` y se podrá modificar. Si se llama a esta función con `const velocity` o `const velocity&` el componente `velocity` en la vista devuelta tendrá el mismo calificador de tipo `const` y no se podrá modificar. Si se llama a esta función con `health_points`, sin calificadores, se hace una copia local que es modificable pero no se refleja en el motor.

##### Contrato `tasy::engine::iter<Components...>`

Es ilegal solicitar componentes que no han sido registrados previamente con [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

Una violación a esta condición del contrato aborta la aplicación con motivo de error.

Los identificadores de componente pasados como argumentos a esta función deben coincidir con los tipos de componentes solicitados en `Components...` respectivamente. Esto es, deben ser los mismos identificadores que se registraron asociados al tipo `Component` en la llamada a [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como reinterpretar el tipo de componente sobre el que se está iterando.

#### Función `tasy::engine::iter_leading<Component, Components...>`

```c++
template <typename LeaderComponent, typename... Components>
auto tasy::engine::iter_leading(tasy::component component...) -> tasy::view<LeaderComponent, Components...>;
```

Devuelve una vista [`tasy::view<LeaderComponent, Components...>`](#tipo-tasyviewcomponents) de entidades que tienen los componentes especificados en `LeaderComponent, Components...`.

Esta función es similar a [`tasy::engine::iter<Components...>`](#función-tasyengineitercomponents) pero con la diferencia de que el componente `LeaderComponent` es el componente líder de la vista devuelta. Esto implica que la iteración sobre esta vista se optimiza para iterar sobre el componente líder, lo que puede mejorar el rendimiento en algunos casos.

Concretamente, se garantiza que el acceso a sucesivos componentes del tipo `LeaderComponent` durante la iteración sobre la vista devuelta por esta función es acceso secuencial a memoria.

#### Función `tasy::engine::get<Component>`

```c++
template <typename Component>
auto tasy::engine::get(const tasy::entity entity) -> Component&;

template <typename Component>
auto tasy::engine::get(const tasy::entity entity) const -> const Component&;
```

Esta función devuelve una referencia al componente del tipo correspondiente a partir de un identificador de entidad tasy_entity.

##### Contrato `tasy::engine::get<Component>`

Es ilegal preguntar por componentes que no han sido registrados previamente con [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

Es ilegal preguntar por una entidad que no ha sido registrada previamente o que ya ha sido deregistrada.

Una violación a estas condición del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::has<Component>`

```c++
template <typename Component>
bool tasy::engine::has(const tasy::entity entity) const;
```

Esta función se puede usar para comprobar si una entidad concreta tiene un componente del tipo especificado en la plantilla.
En caso de que contenga dicho componente devolverá true y false en caso contrario.

Se recomienda usar esta función en caso de querer usar la función [tasy::entity::get](funcion-tasy-engine-has-component) pero no conocer si la entidad posee ese componente.
Esta recomendación solo se sostiene si la query de este tipo de componentes es muy poco común con la entidad o grupo de entidades en los que se esté realizando la operación. En cualquier otro caso se recomienda encarecidamente usar[tasy::view<Components...>](tipo-tasy-view-components) para obtener un mejor rendimiento.

##### Contrato `tasy::engine::has<Component>`

Es ilegal preguntar por componentes que no han sido registrados previamente con [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

Es ilegal preguntar por una entidad que no ha sido registrada previamente o que ya ha sido de-registrada.

Una violación a estas condición del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::insert<Component>`

```c++
template <typename Component, typename C = std::remove_cvref_t<Component>>
void tasy::engine::insert(const tasy::entity entity, C &&component);

template <typename Component>
void tasy::engine::insert(const tasy::entity entity, const Component &component);
```

Inserta el componente proporcionado en la entidad.

##### Contrato `tasy::engine::insert<Component>`

Es ilegal añadir un componente a una entidad que no ha sido registrada o que ya ha sido deregistrada

Es ilegal insertar un elemento de un tipo que no ha sido registrado previamente.

Una violación a esta condición del contrato aborta la aplicación con motivo de error.

Es ilegal añadir un segundo componente del mismo tipo a una entidad.

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como sobrescribir dicho componente de la entidad.

#### Función `tasy::engine::insert_ok<Component>`

```c++
template <typename Component, typename C = std::remove_cvref_t<Component>>
bool tasy::engine::insert_ok(const tasy::entity entity, C &&component);

template <typename Component>
bool tasy::engine::insert_ok(const tasy::entity entity, const Component &component);
```

Intenta insertar el componente proporcionado en la entidad. Si el proceso es exitoso devuelve true, en cualquier otro caso false.
Comprueba si ya tiene un componente de ese tipo antes de volver a incluirlo.

Los motivos que llevarían a que esta función devuelva false son los mismos que incumplen el contrato de su versión no sufijada con `_ok`.

#### Función `tasy::engine::get_or_insert<Component>`

```c++
template <typename Component>
auto tasy::engine::get_or_insert(const tasy::entity entity) -> std::pair<Component *, bool>;
```

<!-- XXX: A bit weirdly phrased last part. Or I am tripping myself off -->
Si la entidad no tiene un componente del tipo declarado en la plantilla creará un componente con los valores por defecto.
En cualquier caso que no incumpla el contrato está función devuelve un puntero a dicho componente de la entidad, así como true junto con un puntero valido si y solo si la inserción tuvo lugar.

##### Contrato `tasy::engine::get_or_insert<Component>`

Es ilegal usar como argumento un tipo de componente o una entidad que no haya sido preregistrado previamente

Una violación a la anterior regla aborta la aplicación con motivo de error.

#### Función `tasy::engine::remove<Component>`

```c++
template <typename Component>
void tasy::engine::remove(const tasy::entity entity);
```

Se eliminará de la entidad el componente del tipo pedido.

##### Contrato `tasy::engine::remove<Component>`

Es ilegal usar en la llamada a esta función un componente o entidad que no haya sido preregistrado previamente.

Una violación de la anterior restricción abortará la aplicación con motivo de error.

Es ilegal tratar de eliminar un componente de una entidad que no posee dicho tipo de componente.

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como eliminar ese mismo componente de una entidad distinta.

#### Función `tasy::engine::remove_ok<Component>`

```c++
template <typename Component>
bool tasy::engine::remove_ok(const tasy::entity entity);
```

Se intentará eliminar el componente pedido de la entidad si es posible. En caso afirmativo se devolverá el valor true, y false en cualquier otro caso.

Los motivos que llevarían a que esta función devuelva false son los mismos que incumplen el contrato de su versión no sufijada con `_ok`.

<!-- XXX: needs `tasy::engine::allocate_resource`, `tasy::engine::free_resource`, `tasy::engine::register_resource`, `tasy::engine::deregister_resource` -->
#### Función `tasy::engine::find<Resource>`

```c++
template <typename Resource>
auto tasy::engine::find(const tasy::resource resource) -> Resource&;

template <typename Resource>
auto tasy::engine::find(const tasy::resource resource) const -> const Resource&;
```

Esta función devuelve el recurso pedido.
Para poder obtener un recurso con esta función primero se han debido dar los pasos especificados en el apartado [recursos](#recursos) que incluyen el uso de:

1. `tasy_engine::register_resource`
2. `tasy_engine::insert_resource`

<!-- XXX: needs ``tasy::engine::allocate_resource`, `tasy::engine::free_resource`, `tasy::engine::register_resource`, `tasy::engine::deregister_resource` -->
##### Contrato `tasy::engine::find<Resources>`

Es ilegal pedir un recurso que no ha sido registrado o que haya sido deregistrado previamente.

Un incumplimiento de la anterior restricción abortará el programa con motivo de error.

El ilegal pedir un recurso con una key que no contiene ningún recurso.

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como obtener dicho recurso a partir de memoria sin inicializar.

#### Función `tasy::engine::find_ok<Resource>`

```c++
template <typename Resource>
auto tasy::engine::find_ok(const tasy::resource resource) -> std::optional<std::reference_wrapper<Resource>>;

template <typename Resource>
auto tasy::engine::find_ok(const tasy::resource resource) const -> std::optional<std::reference_wrapper<const Resource>>;
```

Esta función tratará de devolver el recurso con la clave dada en tasy::resource. Si obtiene un recurso valido y es capaz lo devolverá. En caso contrario devolvera std::nullopt. Que indica que std::optional no contiene un valor.

Los casos en los que no es capaz de devolver el recurso son aquellos en los que se incumple una condición de la versión de esta función sin el sufijo "_ok".

#### Función `tasy::engine::insert<Resource>`

```c++
template <typename Resource, typename R = std::remove_cvref_t<Resource>>
void tasy::engine::insert(const tasy::resource resource, R &&res);

template <typename Resource>
void tasy::engine::insert(const tasy::resource resource, const Resource &res);
```

Inserta un recurso en la clave propocionada como argumento de tipo tasy::resource

##### Contrato `tasy::engine::insert<Resource>`

Es ilegal añadir un recurso que no ha sido registrado o que ya ha sido deregistrado

Una violación a esta condición del contrato aborta la aplicación con motivo de error.

Es ilegal añadir un segundo recurso con la misma clave.

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como sobrescribir dicho recurso.

#### Función `tasy::engine::insert_ok<Resource>`

```c++
template <typename Resource, typename R = std::remove_cvref_t<Resource>>
auto tasy::engine::insert_ok(const tasy::resource resource, R &&res) -> std::pair<Resource *, bool>;

template <typename Resource>
auto tasy::engine::insert_ok(const tasy::resource resource, const Resource &res) -> std::pair<Resource *, bool>;
```

Intenta insertar el recurso proporcionado. Si el proceso es exitoso devuelve true, en cualquier otro caso false.
Comprueba si ya tiene un componente de ese tipo antes de volver a incluirlo.

Los motivos que llevarían a que esta función devuelva false son los mismos que incumplen el contrato de su versión no sufijada con `_ok`.

#### Función `tasy::engine::emplace<Resource, Args...>`

```c++
template <typename Resource, typename... Args>
auto tasy::engine::emplace(const tasy::resource resource, Args&&... args) -> std::pair<Resource *, bool>;
```

Esta función construye inserta un recurso identificado por la clave rasy::resource. Y lo construye con los argumentos adiccionales proporcionados a este método.
Devolvera una pareja con un puntero válido al recurso y un bool verdadero si se pudo construir sin problemas, y un puntero a nullptr y falso en cualquier otro caso.

##### Contrato `tasy::engine::emplace<Resource, Args...>`

Es ilegal intentar acceder a un recurso que no ha sido prerregistrado o que ha sido deregistrado previamente.

Es ilegal que los parametros proporcionados en args no permitan acceder construir a partir de ellos un Resource válido

El incumplimiento de las anteriores condiciones abortará la aplicación con motivo de error.

Es ilegal contruir un segundo recurso con la misma clave.

El incumplimiento de la anterior condición resultará en comportamiento indeterminado, como sobrescribir el anterior resource.

<!-- XXX: maybe extract? from [std::unordered_map::extract](https://en.cppreference.com/w/cpp/container/unordered_map/extract) -->
#### Función `tasy::engine::erase<Resource>`

```c++
template <typename Resource>
void tasy::engine::erase(const tasy::resource resource);
```

Esta función eliminará un recurso con la clave dada en tasy::resource.

##### Contrato `tasy::engine::erase<Resource>`

Es ilegal intentar acceder a un recurso que no ha sido prerregistrado o que ha sido deregistrado previamente.

El incumplimiento de la anterior condicion abortará la aplicación con motivo de error.

Es ilegal eliminar un recurso que no ha sido creado todavía con, por ejemplo, insert o emplace.

El incumplimiento de la anterior condición resultará en comportamiento indeterminado, como eliminar zonas de memoria indebida.

#### Función `tasy::engine::erase_ok<Resource>`

```c++
template <typename Resource>
bool tasy::engine::erase_ok(const tasy::resource resource);
```

Tratará de eliminar el recurso correspondiente devolviendo `true` si esto fue posible, y `false` en cualquier otro caso.

Que no sea posible eliminar el recurso puede ser dado por incumplimiento de cualquiera de las condiciones del contrato de está función sin el sufijo `_ok`

### Funciones de escena

<!-- #### Función `tasy::engine::push_lua_scene` -->
<!-- #### Función `tasy::engine::load_lua_scene` -->
<!-- #### Función `tasy::engine::load_scene` -->
#### Función `tasy::engine::push_scene`

```c++
tasy::scene tasy::engine::push_scene(const tasy::string_view scene);
```

#### Función `tasy::engine::pop_scene`

```c++
void tasy::engine::pop_scene(const tasy::scene scene);
```

### Funciones de renderizado

#### Función `tasy::engine::create_node`

<!--
```c++
tasy::node tasy::engine::create_node(const tasy::string_view name);
```
 -->

```c++
tasy::node tasy::engine::create_node();
```

<!-- TODO: véase componente [`tasy::node`](#componente-tasynode) -->
<!-- TODO: emphasis on the need to [tasy::engine::insert<Component>](#función-tasyengineinsertcomponent) after obtaining a node -->

#### Función `tasy::engine::create_mesh`

```c++
tasy::mesh tasy::engine::create_mesh(const tasy::string_view name);
```

<!-- TODO: véase componente [`tasy::mesh`](#componente-tasymesh) -->
<!-- TODO: emphasis on the need to [tasy::engine::insert<Component>](#función-tasyengineinsertcomponent) after obtaining a mesh -->

### Tipos de input

El motor proporciona un conjunto de funciones para consultar el estado del teclado y del ratón. Estas funciones permiten conocer el estado actual de las entradas del usuario.

El juego nunca interactúa directamente con la librería externa, SDL. El motor traduce internamente los eventos de entrada al formato propio definido en esta API.

#### Tipo `tasy::key`

[`tasy::key`](#tipo-tasykey) es el identificador de las teclas del teclado más comunes en videojuegos soportadas por el motor.

El motor traduce los códigos específicos de SDL para que el juego no interactúa directamente con las librerías externas.

Se garantiza que el tipo [`tasy::key`](#tipo-tasykey) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Su implementación sería algo así:

```c++
enum tasy::key : std::uint16_t {
    invalid = 0,

    //Letters
    a, b, c, d, e, f, g,
    h, i, j, k, l, m, n,
    o, p, q, r, s, t, u,
    v, w, x, y, z,

    //Numbers
    num0, num1, num2, num3, num4,
    num5, num6, num7, num8, num9,

    //Functions
    F1, F2, F3, F4, F5, F6,
    F7, F8, F9, F10, F11, F12

    //Special
    escape,
    enter,
    space,
    lcontrol,
    rcontrol,

    //Arrows
    left,
    right,
    up,
    down,

    count
};
```

#### Tipo `tasy::mouse_button`

[`tasy::mouse_button`](#tipo-tasymousebutton) es el identificador de las teclas del ratón.

Se garantiza que el tipo [`tasy::mouse_button`](#tipo-tasymousebutton) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Se puede pensar en el tipo como un número entero del 0 al 4. Su implementación podría ser:

```c++
enum tasy::mouse_button : std::uint8_t {
    left,
    right,
    middle,
    x1, 
    x2
};
```

#### Tipo `tasy::mouse_position`

[`tasy::mouse_position`](#tipo-tasymouseposition) es el identificador de la posición del ratón en coordenadas de pantalla. Su implementación podría ser:

```c++
struct tasy::mouse_position {
    std::int32_t x;
    std::int32_t y;
};
```
#### Tipo `tasy::keyboard_state`

[`tasy::keyboard_state`](#tipo-tasykeyboardstate) es el identificador de los estados del teclado, actuales y previos.

```c++
enum tasy::keyboard_state : tasy::key {
    tasy::key currentKey;
    tasy::key previousKey;
};
```

#### Tipo `tasy::mouse_state`

[`tasy::mouse_state`](#tipo-tasymousestate) es el identificador de los estados del ratón, actuales y previos.

```c++
enum tasy::mouse_state : tasy::mousebutton {
    tasy::mousebutton currentMouseButton;
    tasy::mousebutton previousMouseButton;
};
```

### Funciones de generales de inicialización

#### Función `tasy::engine::init_input`

```c++
bool tasy::engine::init_input(void);
```

Inicializa el sistema de input del motor y establece los estados iniciales de teclado y ratón.

#### Función `tasy::engine::update_input`

```c++
bool tasy::engine::update_input(void);
```

Actualiza el sistema del input en cada frame, siguiendo el siguiente orden:
1. Copia el estado actual en el estado previo al pasar de frame
2. Procesa los eventos lectura del sistema operativo
3. Actualiza el estado del teclado
4. Actualiza el estado, posición y delta del ratón

### Funciones de teclado

#### Función `tasy::engine::get_key`

```c++
bool tasy::engine::get_key(tasy::key key);
```
Devuelve `true` mientras la tecla especificada está presionada en el frame actual y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_key(tasy::key key)` 

Es ilegal usar un valor de [`tasy::key`](#tipo-tasykey) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

#### Función `tasy::engine::get_key_down`

```c++
bool tasy::engine::get_key_down(tasy::key key);
```
Devuelve `true` si la tecla especificada ha sido presionada durante el frame actual, una única vez por frame, y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_key_down(tasy::key key)` 

Es ilegal usar un valor de [`tasy::key`](#tipo-tasykey) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

#### Función `tasy::engine::get_key_up`

```c++
bool tasy::engine::get_key_up(tasy::key key);
```
Devuelve `true` si la tecla especificada ha sido liberada durante el frame actual, una única vez por frame, y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_key_up(tasy::key key)` 

Es ilegal usar un valor de [`tasy::key`](#tipo-tasykey) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

### Funciones de ratón

#### Función `tasy::engine::get_mouse`

```c++
bool tasy::engine::get_mouse(tasy::mouse_button button);
```
Devuelve `true` mientras la tecla especificada está presionada en el frame actual y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_mouse(tasy::mouse_button button)` 

Es ilegal usar un valor de [`tasy::mouse_button`](#tipo-tasymousebutton) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

#### Función `tasy::engine::get_mouse_down`

```c++
bool tasy::engine::get_mouse_down(tasy::mouse_button button);
```
Devuelve `true` si la tecla especificada ha sido presionada durante el frame actual, una única vez por frame, y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_mouse_down(tasy::mouse_button button)` 

Es ilegal usar un valor de [`tasy::mouse_button`](#tipo-tasymousebutton) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

#### Función `tasy::engine::get_mouse_up`

```c++
bool tasy::engine::get_mouse_up(tasy::mouse_button button);
```
Devuelve `true` si la tecla especificada ha sido presionada durante el frame actual, una única vez por frame, y `false` en cualquier otro caso.

##### Contrato `tasy::engine::get_mouse_up(tasy::mouse_button button)` 

Es ilegal usar un valor de [`tasy::mouse_button`](#tipo-tasymousebutton) que no pertenezca al dominio definido por el motor.

El incumplimiento de esta condición resulta en comportamiento indefinido.

#### Función `tasy::engine::get_mouse_position`

```c++
Vector2 tasy::engine::get_mouse_position(void);
```
Devuelve la posición actual del cursor del ratón. La posición está expresada en coordenadas de ventana, en un Vector2.

#### Función `tasy::engine::get_mouse_delta`

```c++
Vector2 tasy::engine::get_mouse_delta(void);
```
Devuelve la el desplazamiento del cursor desde el frame anterior. Estará expresado en coordenadas de ventana, en un Vector2.