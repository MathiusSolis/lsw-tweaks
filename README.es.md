# lsw-tweaks

> **Hecho con IA.** Todo lo técnico de este repositorio lo hizo Claude, el asistente de IA de Anthropic: la
> ingeniería inversa, el código y la documentación. Trabajamos juntos sobre el juego en vivo: yo probé cada paso y
> decidí cómo tenía que quedar, y el resultado es el que buscaba. No revisé el código en detalle; soy programador,
> pero no especialista en bajo nivel/x86 ni en modding de juegos. Por eso dejé aquí todo lo necesario para comprobar,
> recompilar o mejorar el trabajo, por si alguien con esa experiencia quiere revisarlo o llevarlo más lejos. Ver
> [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

[English](README.md) · **Español**

**lsw-tweaks** es un complemento para el parche panorámico de **LEGO Star Wars: The Video Game** (2005, PC). Corrige
dos detalles pequeños que ese parche deja mal en pantallas muy anchas. Por sí solo no es una corrección panorámica.

## Requisito: instala primero la corrección panorámica

lsw-tweaks necesita el parche panorámico **"Lego Star Wars (2005) Fix"**, instalado y funcionando:

**https://community.pcgamingwiki.com/files/file/4005-lego-star-wars-2005-fix/**

Ese parche (su `d3d9.ini` lo llama "Chip's wrapper") es un `d3d9.dll` y un `d3d9.ini` que van en la carpeta del
juego. Necesita que el juego esté actualizado a la versión **1.0.0.2** y define la resolución, la relación de
aspecto, el HUD y el límite de fotogramas. Sigue primero sus propias instrucciones. lsw-tweaks no reemplaza ninguno
de sus archivos.

## Qué corrige

### Pantalla panorámica

| Problema solo con la corrección panorámica | Con lsw-tweaks |
|---|---|
| Una pieza recogida **salta hacia un lado** antes de volar al contador | Vuela desde donde estaba, con su tamaño |
| En **Dexter's Diner** las monedas del contador de piezas quedan encima de los dígitos | Moneda, dígitos, moneda, espaciados como en el original |

Probado a 3840x1080 (32:9). El contador junto al retrato del personaje dentro de los niveles ya se ve bien con la
corrección panorámica, así que no se toca.

## Próximamente

- Un ajuste del **campo de visión (FOV)** de la cámara. En pantallas muy panorámicas el juego puede sentirse como
  con zoom; el ajuste de FOV aleja un poco la cámara para que veas más a tu alrededor.

## Otras versiones

Este mod está hecho para el juego actualizado a 1.0.0.2, como pide la corrección panorámica. Si el mod no reconoce el
ejecutable, no toca nada y lo indica en el registro. Para cualquier otra versión, el código está abierto: las
direcciones y cómo se encontró cada una están en [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés), así que se puede
adaptar, a mano o con ayuda de una IA.

## Instalación

Por ahora no hay releases para descargar: hay que compilarlo (ver [Compilar desde el código fuente](#compilar-desde-el-código-fuente)).
Más adelante se publicarán releases listas para usar.

1. Instala y configura el "Lego Star Wars (2005) Fix" (ver arriba).
2. Consigue un cargador de ASI: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader),
   compilación Win32, renombrado a **`dinput8.dll`** (el juego carga DirectInput 8, y `d3d9.dll` ya es la corrección
   panorámica).
3. Copia `dinput8.dll`, `WidescreenExtraFix.asi` y `WidescreenExtraFix.ini` a la carpeta del juego, junto a
   `LegoStarwars.exe`, `d3d9.dll` y `d3d9.ini`. (Por ahora los archivos de lsw-tweaks todavía se llaman
   `WidescreenExtraFix`; se renombrarán en una versión próxima.)
4. **Linux / Steam Deck (Proton, Lutris):** Wine solo usa un `dinput8.dll` nativo si se lo indicas. Agrega esta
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
| `auto` (predeterminado) | `ancho / alto` tomado del `d3d9.ini` de la corrección panorámica (`[RESOLUTION]`), así los dos siempre coinciden. Si falta ese archivo, el tamaño de la pantalla. |
| `16:9`, `21:9`, `32:9`, cualquier `ancho:alto` (p. ej. `3840:1080`) | Fuerza esa proporción. |
| un número, p. ej. `2.37` | Fuerza esa relación ancho / alto. |

En 4:3 o más estrecho no se parchea nada.

## Compilar desde el código fuente

En Arch / CachyOS:

```sh
sudo pacman -S mingw-w64-gcc python
make          # builds WidescreenExtraFix.asi
make dist     # dist/WidescreenExtraFix-1.0.zip: WidescreenExtraFix.asi, WidescreenExtraFix.ini, README.md, LICENSE
```

En otros sistemas sirve cualquier toolchain MinGW-w64 i686. Todo lsw-tweaks está en `src/widescreenextrafix.c`, y el
código del parche (dos rutinas x86 pequeñas) va dentro del mismo archivo.

## Cómo funciona (versión corta)

La corrección panorámica ensancha la cámara del mundo y deja el HUD en un espacio 4:3. Hay dos lugares donde todavía
se mezclan ambos:
- El efecto de "volar al contador" calcula el punto de partida y el tamaño de la pieza recogida con la cámara del
  mundo, y después la dibuja en el espacio del HUD. lsw-tweaks escala la x inicial y el tamaño inicial por
  K = ratio / (4/3) en el punto donde se calculan (`0x47E3ED`).
- El contador de Dexter's Diner coloca sus monedas según el ancho medido de los dígitos, y ese ancho se mide en
  fracciones del ancho real de la pantalla. Las dos lecturas de ese ancho (`0x47F1DE`, `0x47F255`) se escalan por K.

El código del juego está cifrado en disco (SecuROM) y se descifra al iniciar, así que lsw-tweaks espera a que
aparezcan los bytes originales esperados en cada dirección parcheada, y no hace nada si nunca coinciden. Los
detalles están en [docs/RESEARCH.md](docs/RESEARCH.md) (en inglés).

## Relacionado

Correcciones del mismo tipo, hechas de la misma manera, para los otros juegos de la serie:
- LEGO Star Wars II: [trilogy-tweaks](https://github.com/MathiusSolis/trilogy-tweaks) (panorámico, incluida esta
  corrección de las piezas voladoras).
- LEGO Star Wars: The Complete Saga: [complete-tweaks](https://github.com/MathiusSolis/complete-tweaks) (recogida de
  piezas y tirones).
- LEGO Pirates of the Caribbean: [pirates-tweaks](https://github.com/MathiusSolis/pirates-tweaks).
- LEGO Indiana Jones: The Original Adventures: [indy-tweaks](https://github.com/MathiusSolis/indy-tweaks).
- LEGO Indiana Jones 2: The Adventure Continues: [indy-adventures-tweaks](https://github.com/MathiusSolis/indy-adventures-tweaks).
- LEGO Batman 2: DC Super Heroes: [lego-batman2-tweaks](https://github.com/MathiusSolis/lego-batman2-tweaks).
- The LEGO Movie Videogame: [lego-movie-tweaks](https://github.com/MathiusSolis/lego-movie-tweaks).
- LEGO Jurassic World: [lego-jurassic-world-tweaks](https://github.com/MathiusSolis/lego-jurassic-world-tweaks).
- LEGO Marvel's Avengers: [lego-marvel-avengers-tweaks](https://github.com/MathiusSolis/lego-marvel-avengers-tweaks).
- LEGO Marvel Super Heroes: [lego-marvel-super-heroes-tweaks](https://github.com/MathiusSolis/lego-marvel-super-heroes-tweaks).
- LEGO Harry Potter: Years 5-7: [lego-harry-potter-years-5-7-tweaks](https://github.com/MathiusSolis/lego-harry-potter-years-5-7-tweaks).
- LEGO Harry Potter Collection: [lego-harry-potter-collection-tweaks](https://github.com/MathiusSolis/lego-harry-potter-collection-tweaks).

## Créditos

- El autor del parche panorámico "Lego Star Wars (2005) Fix" (archivos de la comunidad de PCGamingWiki). lsw-tweaks
  solo se apoya en él y no contiene nada de su código.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) de ThirteenAG.
- Herramientas: capstone, gdb, GNU binutils / MinGW-w64.

## Licencia

GPL-3.0-only, ver [LICENSE](LICENSE). LEGO, Star Wars y el juego pertenecen a sus respectivos propietarios. Este
repositorio no contiene archivos del juego.
