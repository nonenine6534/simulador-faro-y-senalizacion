# Simulador de faros y señalización

Modela alcance luminoso, alcance geográfico y destellos de faros.

Categoría: Barcos y radares. Proyecto de Carlos Destrades (nonenine6534), parte de su serie de 70 repositorios de práctica.

## Problema que resuelve

Un faro se identifica por su **carácter de destellos** (p. ej. Fl(2) 10s:
dos destellos cada 10 segundos) y se avista hasta el menor de dos
alcances: el luminoso nominal y el **geográfico**, que depende de la
altura del faro y del observador,
`2.08 · (√altura_faro + √altura_observador)` millas con alturas en
metros. El simulador calcula el alcance efectivo para distintas alturas
de observador y dice si el faro está encendido en un instante dado.

## Cómo correrlo

```bash
g++ -std=c++17 -o app main.cpp && ./app          # demo
g++ -std=c++17 -o app main.cpp && ./app --test   # 5 pruebas
```

## Ejemplo de salida

```text
Faro del Morro (ejemplo)  Fl(2) 10s  altura 36 m
Observador a 2 m: alcance efectivo 15.4216 millas
Observador a 9 m: alcance efectivo 18.72 millas
Observador a 20 m: alcance efectivo 20 millas
Segundos 0..9 encendido: ##........
```

A 20 m de altura el observador ya ve el faro a su alcance luminoso
completo (20 millas): manda la luz, no el horizonte.

## Nota

Proyecto educativo con datos de ejemplo; para navegar se usa la carta
náutica y el libro de faros oficial.
