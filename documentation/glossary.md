# Glosario

## Índice

- [Introducción](#introducción)
- [ECS implícito](#ecs-implícito)
- [Entidad](#entidad)
- [Componente](#componente)
- [Sistema](#sistema)
- [Tasy](#tasy)

## Introducción

Este documento tiene el objetivo de aclarar el vocabulario usado a lo largo del proyecto, tanto a nivel de paradigmas de programación como organización. En el caso de alguna discrepancia entre la definición aceptada por convenio y la utilizada por *ECStasy* respecto a cualquier término, optaremos por la descrita aquí.

## *ECS* implícito

Un paradigma de programación derivado del modelo **E**ntity **C**omponent **S**ystem, según el cual no existe ninguna declaración explícita de qué es un componente o un sistema, pues todo se halla a modo de datos y funciones. De este modo, el usuario es libre de adoptar cualquier tipo de arquitectura que desee, pues *ECStasy* fomenta un desarrollo de software personalizable. No obstante, el motor en sí sigue los principios de *ECS*, por lo que este también será preferido a la hora de desarrollar los juegos.
Todas las definiciones halladas en este documento seguirán este paradigma.

## Entidad

Un *número entero* que actúa como identificador de un conjunto de componentes, asociándolos y permitiendo operar sobre su unión.

## Componente

Un objeto de tipo `struct` que almacena información. No contiene métodos, pues operar sobre ellos es responsabilidad de los sistemas.

## Sistema

Una función que opera sobre datos obtenidos del motor.

- **En el contexto del motor central de *ECStasy***: Una única función que realiza las labores básicas de ejecución, incluyendo el renderizado y la gestión del input. Estos sistemas se llaman en un orden fijo, y el *juego* no tiene constancia de su ejecución.

- **En el contexto de un juego creado con *ECStasy***: Una única función que realiza labores definidas por el usuario, relevantes al juego que esté desarrollando. Estos sistemas se llaman en el orden que el usuario desee, y el *motor central* no tiene constancia de su ejecución.

## Tasy

Tasy, formateado como `tasy`, es el espacio de nombres en el que se definen todos los atributos de *ECStasy*. Esto es una abreviación del nombre del motor, eliminando las siglas *ECS* que corresponden a **E**cstasy, **C**omponent, **S**ystem en honor al patrón de arquitectura seguido por el motor.
