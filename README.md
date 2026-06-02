# Corne v3 Choc — QMK Firmware

Firmware personalizado para **Corne Keyboard v3 Choc** (CRKBD) usando QMK External Userspace.

## Teclado

| Característica | Especificación |
|---------------|----------------|
| Modelo | Corne v3 Choc |
| Layout | Split 3x6+3 (42 teclas) |
| Controlador | Pro Micro (ATmega32U4) |
| Revisión QMK | `crkbd/rev1` |
| Keymap | `codekeeb` |

## Características Habilitadas

- **OLED Display** — Indicador de capa activa y lado (L/R)
- **RGB Underglow** — Efectos RGBLIGHT con 54 LEDs (27 por lado)
- **Layers** — Base, Lower (números/navegación), Raise (símbolos), Adjust (RGB/Reset)
- **Home Row Mods** — Preparado para mod-taps (comentado en `keymap.c`)

## Estructura del Repositorio

```
corne-v3-choc-qmk/
├── .github/workflows/build_binaries.yaml   # CI/CD para compilar en GitHub
├── keyboards/crkbd/keymaps/codekeeb/       # Keymap personalizado
│   ├── keymap.c                            # Definición de capas
│   ├── config.h                            # Configuración de hardware
│   └── rules.mk                            # Opciones de compilación
├── qmk.json                                # Targets de compilación
└── README.md
```

## Compilar Localmente

### Requisitos

1. [QMK CLI](https://docs.qmk.fm/#/cli) instalado
2. QMK Firmware configurado (`qmk setup`)

### Pasos

```bash
# 1. Clonar este repositorio
git clone https://github.com/codekeeb/corne-v3-choc-qmk.git
cd corne-v3-choc-qmk

# 2. Configurar como userspace overlay
qmk config user.overlay_dir="$(realpath .)"

# 3. Compilar
qmk compile -kb crkbd/rev1 -km codekeeb

# O compilar todos los targets definidos en qmk.json
qmk userspace-compile
```

El firmware compilado se generará en la raíz del repositorio o en `qmk_firmware/.build/`.

## Flashear al Teclado

```bash
# Flashear directamente (entra en bootloader automáticamente)
qmk flash -kb crkbd/rev1 -km codekeeb
```

Si no entra en bootloader automáticamente:
1. Desconecta el USB
2. Presiona el botón **RESET** (o cortocircuita RST y GND)
3. Conecta el USB manteniendo presionado

## Compilar con GitHub Actions

Cada `push` a `main` dispara la compilación automática. Los artefactos (firmware `.uf2` o `.hex`) se publican en la sección **Releases** del repositorio.

También puedes ejecutar manualmente desde la pestaña **Actions** → **Build QMK firmware** → **Run workflow**.

## Customización

### Añadir Home Row Mods

Descomenta las líneas en `keymap.c`:

```c
#define HM_A LGUI_T(KC_A)
// ...etc
```

Y sustituye `KC_A`, `KC_S`, etc. por `HM_A`, `HM_S`, etc. en la capa `_BASE`.

### Habilitar Encoders

Si tu Corne tiene rotary encoders, descomenta en `rules.mk`:

```make
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes
```

Y añade la definición `encoder_map` en `keymap.c`.

### Deshabilitar OLED o RGB

Edita `rules.mk`:

```make
OLED_ENABLE = no
RGBLIGHT_ENABLE = no
```

## Keymap

### Layer 0: Base (QWERTY)

```
,-----------------------------------------------------.                    ,-----------------------------------------------------.
|  TAB   |   Q   |   W   |   E   |   R   |   T   |                          |   Y   |   U   |   I   |   O   |   P   |  BSPC  |
|--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
|  LCTL  |   A   |   S   |   D   |   F   |   G   |                          |   H   |   J   |   K   |   L   |   ;   |   '    |
|--------+-------+-------+-------+-------+-------|                          |-------+-------+-------+-------+-------+--------|
|  LSFT  |   Z   |   X   |   C   |   V   |   B   |                          |   N   |   M   |   ,   |   .   |   /   |  ESC   |
|--------+-------+-------+-------+-------+-------+--------|        |--------+-------+-------+-------+-------+-------+--------|
                                    | LGUI  | LOWER | SPC  |        | ENT  | RAISE | LALT  |
                                    `-----------------------'        `-----------------------'
```

### Layer 1: Lower — Números y Navegación

### Layer 2: Raise — Símbolos

### Layer 3: Adjust — RGB y Reset

## Licencia

Este firmware se distribuye bajo la [GNU GPL v2](https://www.gnu.org/licenses/old-licenses/gpl-2.0.html).
