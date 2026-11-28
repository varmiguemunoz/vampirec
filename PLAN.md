# Plan: Vampire Survivors clone en C + raylib

Proyecto de aprendizaje: construir un juego tipo Vampire Survivors en C puro usando raylib.
El código lo escribe el usuario; este documento y el asistente solo guían, explican y revisan.

> **Estado global:** M0–M7 completos. **M8 — Pulido** en progreso (sprites, fuente y efectos hechos).

## 1. Estado actual del repo

- [x] CMake + raylib funcionando.
- [x] `src/main.c` con loop principal.
- [x] `core/game.h/c` con init/update/draw/close.
- [x] `entities/player`, `enemy`, `projectile`, `xp_gem`, `weapon`.
- [x] `systems/spawn`, `collision`.
- [x] `world/world.h/c`.
- [ ] Carpetas `gameplay/`, `ui/` aún sin implementar.
- [x] `.gitignore` (`build/`).
- [x] Repo git inicializado.
- [x] `README.md` con build y formato.
- [x] Formateador `clang-format` integrado (`cmake --build build --target format`).

## 2. Filosofía de trabajo

- [x] 1. Conceptos antes que código.
- [x] 2. Cada milestone termina con un juego jugable.
- [x] 3. Un commit por milestone (convencional: `feat: M3 enemies and collision`).
- [x] 4. Data-oriented en C: arrays de structs con tamaño máximo fijo + flag `active`. Sin `malloc`/`free` hasta M8.
- [x] 5. El usuario escribe el código; el asistente guía, revisa y explica.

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
├── .clang-format
├── include/
│   ├── core/   {game.h, input.h}
│   ├── entities/{player.h, enemy.h, projectile.h, xp_gem.h, weapon.h}
│   ├── gameplay/{levelup.h, upgrades.h}
│   ├── systems/ {spawn.h, collision.h, particles.h, wave.h}
│   ├── ui/     {hud.h, menu.h, gameover.h, title.h}
│   └── world/  {world.h}
└── src/
    └── (mirror de include, un .c por .h + main.c)
```

Convenciones C del proyecto:
- [x] Header guard: `#ifndef VAMPIREC_PLAYER_H`.
- [x] En `.c`: propio `.h` primero, luego raylib, luego stdlib.
- [x] Structs en PascalCase; funciones `modulo_accion()` (ej. `player_update()`).
- [x] Constantes con `#define MAX_ENEMIES 500`.
- [x] C99 (ya configurado). Sin VLA para arrays grandes: tamaño fijo en header.

## 5. Milestones

### M0 — Proyecto base y build reproducible ✅

- [x] `.gitignore` (`build/`).
- [x] `git init`.
- [x] CMakeLists lista explícita de `.c`.
- [x] README con build.
- [x] Criterio: `cmake -S . -B build && cmake --build build && ./build/vampirec` abre 800x450 y cierra con ESC.

### M1 — Game loop, input y jugador ✅

- [x] Delta time (`GetFrameTime()`).
- [x] `struct Player`.
- [x] `enum GameState`.
- [x] `const`, `bool`.
- [x] Movimiento 4 dir + diagonal normalizada.
- [x] Clamp a bordes.
- [x] 60 FPS.
- [x] Archivos: `core/game.h/c`, `entities/player.h/c`.

### M2 — Mundo y cámara ✅

- [x] Arena 2000x2000.
- [x] Cámara sigue al jugador (`Camera2D`).
- [x] `BeginMode2D`/`EndMode2D`.
- [x] No se ve fuera del mapa.
- [x] HUD fuera de `BeginMode2D`.
- [x] Archivos: `world/world.h/c`.

### M3 — Enemigos y colisiones ✅

- [x] Object pool (`Enemy enemies[MAX_ENEMIES]` + `active`).
- [x] Spawn timer.
- [x] `Vector2Distance`.
- [x] Colisión círculo-círculo.
- [x] Cooldown de daño (i-frames).
- [x] Enemigos aparecen, caminan al jugador, al tocarlo baja HP.
- [x] Archivos: `entities/enemy.h/c`, `systems/spawn.h/c`, `systems/collision.h/c`.
- [x] Pitfall evitado: usar `active = false` en vez de desplazar.

### M4 — Arma y proyectiles ✅

- [x] Búsqueda del más cercano O(n).
- [x] Pool de proyectiles con `lifetime`.
- [x] Daño y muerte de enemigos.
- [x] Gems pool (XP).
- [x] Kill counter.
- [x] Enemigos mueren, XP aparece, kill counter sube.
- [x] Archivos: `entities/projectile.h/c`, `entities/xp_gem.h/c`, `entities/weapon.h/c`.
- [x] Pitfall evitado: proyectiles se desactivan (no llenan el pool).

### M5 — XP, niveles y mejoras 🟡 (en progreso)

- [x] Recoger gems (magnet).
- [x] Subir nivel (curva XP).
- [x] Pausa con 3 mejoras elegibles.
- [x] State machine `PLAYING`/`LEVELUP`/`GAMEOVER`.
- [x] RNG para upgrades.
- [x] Input en menú de mejoras.
- [x] Archivos: `gameplay/levelup.h/c`, `gameplay/upgrades.h/c`, `ui/menu.h/c`.
- [x] Criterio: al subir nivel pausa, elegís mejora que afecta stats, reanudás.
- [x] Pitfall: no seguir actualizando lógica en `LEVELUP`.

### M6 — Oleadas y escalado ⬜

- [x] Timer de partida.
- [x] Spawn rate crece.
- [x] Tipos de enemigo.
- [x] Jefe ocasional.
- [x] Tiempo de juego.
- [x] Tablas de datos (`struct EnemyType[]`).
- [x] Pesos de spawn.
- [x] Curva de dificultad.
- [x] Archivos: `systems/wave.h/c`, `entities/enemy_types.h`.
- [x] Criterio: a los 1/2/5/10 min aparecen nuevos enemigos.

### M7 — HUD y flujo completo ⬜

- [x] HP bar, XP bar, timer, nivel, kills.
- [x] Game over con stats y restart.
- [x] Pantalla título.
- [x] `DrawText`/`MeasureText`, layout.
- [x] State machine completa.
- [x] Reset limpio.
- [x] Archivos: `ui/hud.h/c`, `ui/title.h/c`, `ui/gameover.h/c`.
- [x] Criterio: flujo título → juego → muerte → reinicio sin estado residual.

### M8 — Pulido (opcional) ⬜

- [x] Sprites: `core/sprite` (frame por fila/tiempo, flip con ancho negativo), `core/assets` (carga/descarga única).
- [x] Héroe animado (idle/walk/hit/death), 6 enemigos + jefe desde `ENEMY_TYPES`, cuchillo rotado, gemas por valor.
- [x] Efectos one-shot (`systems/effects`): animación de muerte y chispa de impacto, sin estado "dying" en el pool de enemigos.
- [x] Suelo con tiles (solo celdas visibles) y cámara en píxeles enteros.
- [x] Fuente Departure Mono (base 14px, tamaños múltiplos de 14) y helpers `ui/ui`.
- [ ] Screen shake.
- [ ] Audio.
- [ ] Múltiples armas.
- [ ] Guardado de high score.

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

- [ ] M0–M2: 1 sesión cada una. (completado)
- [ ] M3–M4: 2 sesiones (pools + colisiones es donde más se aprende). (completado)
- [ ] M5–M7: 1–2 sesiones.
- [ ] M8: cuando te apetezca.

Regla: no empieces M(n+1) hasta que M(n) corra y esté commiteado.
