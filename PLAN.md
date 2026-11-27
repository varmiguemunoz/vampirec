# Plan: Vampire Survivors clone en C + raylib

Proyecto de aprendizaje: construir un juego tipo Vampire Survivors en C puro usando raylib.
El código lo escribe el usuario; este documento y el asistente solo guían, explican y revisan.

## 1. Estado actual del repo

- CMake + raylib 6.2 funcionando.
- `src/main.c` con prototipo: jugador (cuadrado rojo) + una bala.
- Carpetas `core/`, `entities/`, `gameplay/`, `systems/`, `ui/`, `world/` vacías en `include/` y `src/`.
- `README.md` vacío. El repo NO es git todavía.

## 2. Filosofía de trabajo

1. Conceptos antes que código.
2. Cada milestone termina con un juego jugable.
3. Un commit por milestone (convencional: `feat: M3 enemies and collision`).
4. Data-oriented en C: arrays de structs con tamaño máximo fijo + flag `active`. Sin `malloc`/`free` hasta M8.
5. El usuario escribe el código; el asistente guía, revisa y explica.

## 3. Arquitectura (mapea a las carpetas)

| Carpeta | Responsabilidad | Ejemplos |
|---|---|---|
| `core/` | Loop, estado global, input, cámara, tiempo | `game`, `input` |
| `entities/` | Cosas del mundo con posición/vida | `player`, `enemy`, `projectile`, `xp_gem` |
| `gameplay/` | Reglas y sistemas de juego | `weapon`, `levelup`, `upgrades` |
| `systems/` | Infraestructura reutilizable | `spawn`, `collision`, `particles` |
| `ui/` | Dibujo de interfaz | `hud`, `menu`, `gameover` |
| `world/` | El mapa/arena | `world` (límites, tamaño) |

Regla de dependencias: `entities` no conoce `ui`. `ui` solo lee estado. `gameplay` orquesta. `core` es el pegamento.

## 4. Estructura de archivos objetivo

```
vampirec/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── PLAN.md
├── include/
│   ├── core/   {game.h, input.h}
│   ├── entities/{player.h, enemy.h, projectile.h, xp_gem.h}
│   ├── gameplay/{weapon.h, levelup.h, upgrades.h}
│   ├── systems/ {spawn.h, collision.h, particles.h}
│   ├── ui/     {hud.h, menu.h, gameover.h}
│   └── world/  {world.h}
└── src/
    └── (mirror de include, un .c por .h + main.c)
```

Convenciones C del proyecto:
- Header guard: `#ifndef VAMPIREC_PLAYER_H`.
- En `.c`: propio `.h` primero, luego raylib, luego stdlib.
- Structs en PascalCase; funciones `modulo_accion()` (ej. `player_update()`).
- Constantes con `#define MAX_ENEMIES 500`.
- C99 (ya configurado). Sin VLA para arrays grandes: tamaño fijo en header.

## 5. Milestones

### M0 — Proyecto base y build reproducible
Objetivo: compilar y correr una ventana vacía con CMake.
- Tareas: `.gitignore` (`build/`), `git init`, CMakeLists lista explícita de `.c`, README con build.
- Conceptos C: unidades de traducción, headers vs source, `#include`, guards, compilación/enlazado, `argc`/`argv`.
- Criterio: `cmake -S . -B build && cmake --build build && ./build/vampirec` abre 800x450 y cierra con ESC.
- Pitfall: agregar `.c` nuevo y olvidarlo en CMakeLists → `undefined reference`.

### M1 — Game loop, input y jugador
Objetivo: cuadrado rojo que se mueve con WASD/flechas, no sale de pantalla.
- Conceptos: delta time (`GetFrameTime()`), `struct Player`, `enum GameState`, `const`, `bool`.
- Archivos: `core/game.h/c`, `entities/player.h/c`.
- Estructura clave: `struct Player { Vector2 pos; float speed; int hp, maxHp; int level; int xp; }`.
- Criterio: movimiento 4 dir + diagonal normalizada, clamp a bordes, 60 FPS.
- Ejercicio: normalizar vector de movimiento con 2 teclas (`Vector2Normalize`).

### M2 — Mundo y cámara
Objetivo: arena 2000x2000, cámara sigue al jugador.
- Conceptos: coordenadas mundo vs pantalla, `Camera2D`, `BeginMode2D`/`EndMode2D`.
- Archivos: `world/world.h/c`.
- Criterio: jugador camina por el mundo, cámara lo centra, no se ve fuera del mapa.
- Pitfall: dibujar HUD dentro de `BeginMode2D`.

### M3 — Enemigos y colisiones
Objetivo: enemigos spawnean en círculo, persiguen, contacto daña con i-frames.
- Conceptos: object pool (`Enemy enemies[MAX_ENEMIES]` + `bool active`), spawn timer, `Vector2Distance`, colisión círculo-círculo, cooldown de daño.
- Archivos: `entities/enemy.h/c`, `systems/spawn.h/c`, `systems/collision.h/c`.
- Criterio: enemigos aparecen, caminan al jugador, al tocarlo baja HP con cooldown visible.
- Pitfall: "borrar" del array desplazando → usar `active = false`.

### M4 — Arma y proyectiles
Objetivo: arma auto-dispara al enemigo más cercano, proyectiles impactan, enemigos mueren, dropean XP.
- Conceptos: búsqueda del más cercano O(n), pool de proyectiles con `lifetime`, daño, gems pool, kills.
- Archivos: `entities/projectile.h/c`, `entities/xp_gem.h/c`, `gameplay/weapon.h/c`.
- Criterio: enemigos mueren, XP aparece, kill counter sube.
- Pitfall: proyectiles que nunca se desactivan → pool lleno.

### M5 — XP, niveles y mejoras
Objetivo: recoger gems (magnet), subir nivel, pausa con 3 mejoras elegibles.
- Conceptos: state machine (`PLAYING`/`LEVELUP`/`GAMEOVER`), magnet, curva XP, RNG, arrays de upgrades, input en menú.
- Archivos: `gameplay/levelup.h/c`, `gameplay/upgrades.h/c`, `ui/menu.h/c`.
- Criterio: al subir nivel pausa, elegís mejora que afecta stats, reanudás.
- Pitfall: seguir actualizando lógica en `LEVELUP`.

### M6 — Oleadas y escalado
Objetivo: timer de partida, spawn rate crece, tipos de enemigo, jefe ocasional.
- Conceptos: tiempo de juego, tablas de datos (`struct EnemyType[]`), pesos de spawn, curva de dificultad.
- Archivos: `systems/wave.h/c`, `entities/enemy_types.h`.
- Criterio: a los 1/2/5/10 min aparecen nuevos enemigos.

### M7 — HUD y flujo completo
Objetivo: HP bar, XP bar, timer, nivel, kills; game over con stats y restart; pantalla título.
- Conceptos: `DrawText`/`MeasureText`, layout, state machine completa, reset limpio.
- Archivos: `ui/hud.h/c`, `ui/title.h/c`, `ui/gameover.h/c`.
- Criterio: flujo título → juego → muerte → reinicio sin estado residual.

### M8 — Pulido (opcional)
Partículas, screen shake, audio, múltiples armas, guardado de high score, sprites.

## 6. Mapa de conceptos C por milestone

| Concepto C | Milestone | Por qué ahí |
|---|---|---|
| Structs, enums, const | M1 | Base de todo |
| Delta time, coordenadas | M1–M2 | Física básica |
| Arrays fijos + active flag (pools) | M3–M4 | Idiomático en C |
| Punteros y paso por referencia | M3 | `player_update(Player *p)` |
| Function pointers | M4 (opcional) | Comportamiento de armas |
| State machine | M5, M7 | Control de flujo del juego |
| Tablas de datos | M6 | Data-driven design |
| Archivos (fopen/fwrite) | M8 | Persistencia |

## 7. Ritmo sugerido

- M0–M2: 1 sesión cada una.
- M3–M4: 2 sesiones (pools + colisiones es donde más se aprende).
- M5–M7: 1–2 sesiones.
- M8: cuando te apetezca.

Regla: no empieces M(n+1) hasta que M(n) corra y esté commiteado.

## 8. Cómo vamos a trabajar

- Cuando quieras arrancar un milestone, decís "vamos con Mx" y el asistente da: firmas, structs, pseudocódigo, conceptos C. Vos escribís.
- Si hay error de compilación, pasás el error completo y se explica la causa.
- Para revisar un archivo: "revisá player.c".
- Si querés que el asistente escriba código, pedilo explícito: "escribime X".
