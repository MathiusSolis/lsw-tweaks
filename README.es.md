# Lego Star Wars (2005) Fix – Widescreen Extra Fix

> **Hecho con IA.** La ingeniería inversa, el parche y esta documentación los hizo un asistente de IA (Claude, de
> Anthropic), trabajando en vivo sobre el juego con el autor, que probó cada paso en el juego y decidió cómo debía
> verse el resultado. El autor es programador, pero no especialista en bajo nivel/x86 ni en modding de juegos. Todo
> lo necesario para comprobar, recompilar o mejorar el trabajo está en este repositorio, para que alguien con esa
> experiencia pueda verificarlo o llevarlo más allá. Ver [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

[English](README.md) · **Español**

Un **complemento** para el parche panorámico de **LEGO Star Wars: The Video Game** (2005, PC). Corrige dos detalles
pequeños que ese parche deja en pantallas muy anchas. Por sí solo no es una corrección panorámica.

## Requisito: instala primero la corrección panorámica

Este complemento necesita el parche panorámico **"Lego Star Wars (2005) Fix"**, instalado y funcionando:

**https://community.pcgamingwiki.com/files/file/4005-lego-star-wars-2005-fix/**

Ese parche (su `d3d9.ini` lo llama "Chip's wrapper") es un `d3d9.dll` + `d3d9.ini` que van en la carpeta del juego,
necesita que el juego esté actualizado a la versión **1.0.0.2** y establece la resolución, la relación de aspecto, el
HUD y el límite de fotogramas. Sigue primero sus propias instrucciones. Este complemento no reemplaza ninguno de sus
archivos.

## Qué corrige

| Problema solo con la corrección panorámica | Con este complemento |
|---|---|
| Una pieza recogida **salta hacia un lado** antes de volar al contador | Vuela desde donde estaba, con su tamaño |
| En **Dexter's Diner** las monedas del contador de piezas quedan encima de los dígitos | Moneda, dígitos, moneda, espaciados como en el original |

Probado a 3840x1080 (32:9). El contador junto al retrato del personaje dentro de los niveles ya es correcto con la
corrección panorámica y no se modifica.

## Instalación

1. Instala y configura el "Lego Star Wars (2005) Fix" (ver arriba).
2. Consigue un cargador de ASI: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader),
   compilación Win32, renombrado a **`dinput8.dll`** (el juego carga DirectInput 8, y `d3d9.dll` ya es la corrección
   panorámica).
3. Copia `dinput8.dll`, `WidescreenExtraFix.asi` y `WidescreenExtraFix.ini` a la carpeta del juego, junto a
   `LegoStarwars.exe`, `d3d9.dll` y `d3d9.ini`.
4. **Linux / Steam Deck (Proton, Lutris):** Wine solo usa un `dinput8.dll` nativo cuando se le pide. Añade la
   variable de entorno (Lutris: opciones del juego, opciones del sistema, variables de entorno):
   ```
   WINEDLLOVERRIDES=dinput8=n,b
   ```
5. Inicia el juego. `WidescreenExtraFix.log` aparece junto al `.asi`, por ejemplo
   `Installed: ratio 3.5556 (d3d9.ini), factor 2.6667`.

Para desinstalar, borra `WidescreenExtraFix.asi`. La corrección panorámica sigue funcionando por sí sola.

## Configuración (`WidescreenExtraFix.ini`)

```ini
[WidescreenExtraFix]
AspectRatio = auto
```

| Valor | Significado |
|---|---|
| `auto` (predeterminado) | `ancho / alto` tomado del `d3d9.ini` de la corrección panorámica (`[RESOLUTION]`), de modo que ambos coincidan siempre. Si falta ese archivo, el tamaño de la pantalla. |
| `16:9`, `21:9`, `32:9`, cualquier `ancho:alto` (p. ej. `3840:1080`) | Fuerza esa forma. |
| un número, p. ej. `2.37` | Fuerza esa relación ancho / alto. |

En 4:3 o más estrecho no se parchea nada.

## Compilar desde el código fuente

En Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc python
make          # builds WidescreenExtraFix.asi
make dist     # dist/WidescreenExtraFix-1.0.zip: WidescreenExtraFix.asi, WidescreenExtraFix.ini, README.md, LICENSE
```

En otros sistemas sirve cualquier toolchain MinGW-w64 i686. Todo el complemento es `src/widescreenextrafix.c`; el
código del parche (dos pequeñas rutinas x86) está en línea en el mismo archivo.

## Cómo funciona (versión corta)

La corrección panorámica ensancha la cámara del mundo y mantiene el HUD en un espacio 4:3. Dos lugares todavía
mezclan ambos:
- El efecto de "volar al contador" calcula el punto de partida y el tamaño de la pieza recogida con la cámara del
  mundo y luego la dibuja en el espacio del HUD. El complemento escala la x inicial y el tamaño inicial por
  K = ratio / (4/3) donde se calculan (`0x47E3ED`).
- El contador de Dexter's Diner coloca sus monedas a partir del ancho medido de los dígitos, que se mide en
  fracciones del ancho real de la pantalla. Las dos lecturas de ese ancho (`0x47F1DE`, `0x47F255`) se escalan por K.

El código del juego está cifrado en disco (SecuROM) y se descifra al inicio, de modo que el complemento espera hasta
que aparezcan los bytes originales esperados en cada dirección parcheada, y no hace nada si nunca coinciden. Los
detalles están en [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

## Relacionado

Las mismas correcciones de motor, hechas de la misma manera, para los demás juegos de la serie:
- LEGO Star Wars II: TrilogyTweaks (panorámico, incluida esta corrección de las piezas voladoras).
- LEGO Star Wars: The Complete Saga: StudGrab (recogida de piezas) y StutterFix (tirones).

## Créditos

- El autor del parche panorámico "Lego Star Wars (2005) Fix" (archivos de la comunidad de PCGamingWiki). Este
  complemento solo se apoya en él y no contiene nada de su código.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) de ThirteenAG.
- Herramientas: capstone, gdb, GNU binutils / MinGW-w64.

## Licencia

GPL-3.0-only, ver [LICENSE](LICENSE). LEGO, Star Wars y el juego pertenecen a sus respectivos propietarios. Este
repositorio no contiene archivos del juego.
