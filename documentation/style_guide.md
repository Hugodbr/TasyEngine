<!-- TOC start (generated with https://github.com/derlin/bitdowntoc) -->
# Indice
- [**Reglas Generales:**](#reglas-generales)
   * [Idioma](#idioma)
      + [Código y Comentarios: Inglés](#código-y-comentarios-inglés)
      + [Documentación: Español](#documentación-español)
   * [Forma](#forma)
   * [Nombramiento](#nombramiento)
- [**Prefijos:**](#prefijos)
   * [**Marcador de estático:**](#marcador-de-estático)
   * [**Prefijos según contenido:**](#prefijos-según-contenido)
   * [**Prefijos comunes según privacidad:**](#prefijos-comunes-según-privacidad)
- [**Variables:**](#variables)
- [**Clases (y Structs):**](#clases-y-structs)
- [**Enums:**](#enums)
- [**Métodos y funciones:**](#métodos-y-funciones)

<!-- TOC end -->

<!-- TOC --><a name="reglas-generales"></a>
## **Reglas Generales:**

<!-- TOC --><a name="idioma"></a>
### Idioma
<!-- TOC --><a name="código-y-comentarios-inglés"></a>
#### Código y Comentarios: Inglés
Tanto el código como los comentarios se escribirán en **inglés**. 
<!-- TOC --><a name="documentación-español"></a>
#### Documentación: Español
Los únicos documentos de todo el proyecto en español serán la documentación como este documento, GDDs y otros en esta misma carpeta.


<!-- TOC --><a name="forma"></a>
### Forma
**Se utilizará snake case en todo el proyecto** a menos que se diga lo contrario en alguna parte de este documento. Snake case consiste en el uso exclusivo de minúsculas, separando las palabras por barras bajas. Por ejemplo: `example_variable`.

<!-- TOC --><a name="nombramiento"></a>
### Nombramiento
Todos los nombres han de ser claros de su función o contenido. Además todos los métodos públicos de una clase deberán tener una descripción de uso (comentario). 

**Importante** ningún nombre de variable, enum, clase, etc, etc. Podrá tener como primera palabra adverbios, determinantes, pronombres, preposiciones o conjunciones.
Los únicos tipos de palabras que pueden encabezar un nombre son:
- Sustantivos o adjetivos (variables, atributos, clases y enumerados). El conjunto del nombre tendrá que ser un sintagma nominal.
- Verbos (funciones y métodos). El conjunto del nombre tendrá que ser un sintagma verbal.

<!-- TOC --><a name="prefijos"></a>
## **Prefijos:**

Los prefijos permiten saber a priori el tipo de almacenamiento de cierta variable. Los prefijos serán escritos antes del nombre de la variable, y separados de este mediante una barra baja. Ejemplo: `p_variable`

Si varios prefijos aplicarían a un mismo nombre, se colocan uno detrás de otro en el orden en el que se listan aquí. Para recordarlo podeis pensar en la palabra "spam".
Ejemplo: Si es un puntero estático y protegido el prefijo sería `spm`

<!-- TOC --><a name="marcador-de-estático"></a>
### **Marcador de estático:**

Prefijadas por “s” . Ejemplo: `r_time`

<!-- TOC --><a name="prefijos-según-contenido"></a>
### **Prefijos según contenido:**

- punteros: “p” . Ejemplo: `p_object`
- referencias: “r” . Ejemplo: `r_object`

<!-- TOC --><a name="prefijos-comunes-según-privacidad"></a>
### **Prefijos comunes según privacidad:**

- privadas: prefijadas por “m” . Ejemplo: `m_attribute`  
- protected: prefijadas por “m” . Ejemplo: `m_hp`  
- públicas: sin prefijo. Ejemplo: `attack_damage`

<!-- TOC --><a name="variables"></a>
## **Variables:**

Las variables tienen que comenzar con un sustantivo o un adjetivo como primera palabra.

El conjunto del nombre ha de ser un sintagma nominal.

- Constantes: nombre completo en mayúsculas y separado por barras bajas (los prefijos no cambian a mayúsculas aunque sean constantes). Ejemplo: `CONSTANT_VALUE`

<!-- TOC --><a name="clases-y-structs"></a>
## **Clases (y Structs):**

Las clases y structs siguen el paradigma de snake case usado a lo largo del proyecto. Ejemplo: `yellow_bomb`

El conjunto del nombre ha de ser un sintagma nominal.

<!-- TOC --><a name="enums"></a>
## **Enums:**

Los tipos creados por un enum se nombran mediante snake case (p.ej: `example_enum{}`) y deberan comenzar por un sustantivo o un adjetivo.

El conjunto del nombre ha de ser un sintagma nominal.

Cada uno de los nombres de los valores dentro de un enum se nombran como una constante. Y todos los valores de un enumerado deberán estar precedidos por el mismo prefijo integramente en mayusculas. Este prefijo deberá mostrar a que enumerado hacen referencian. Esto es así para evitar conflictos entre constantes enumeradas en el caso de usar namespaces.

Preferiblemente escribid detrás del nombre del tipo `: int_type`. Para así acotar el tamaño de vuestro enumerado según el rango de valores que pueda tomar. Generalmente sobrará con `uint8_t`  (necesario incluir `stdint`), pero en el caso de hacer flags binarias, el número de bits del tipo, será el número de posibles valores.

Por ejemplo:
```cpp
enum AttackType : uint8_t{
  ATKTYPE_SLASH = 1,
  ATKTYPE_ARCANE = 1 << 1,
  ATKTYPE_SLIME = 1 << 2 
}
```

<!-- TOC --><a name="métodos-y-funciones"></a>
## **Métodos y funciones:**

Tienen que comenzar por un verbo. Ejemplo: `explode_yellow_bomb()`

El conjunto del nombre ha de ser un sintagma verbal.
