**[🇻🇳 Tiếng Việt](README.md) | [🇺🇸 English](README.en.md)**

# Ender 5 Max — Klipper Tuning & GuppyScreen ZBOLT Edition

> [!CAUTION]
> **Disclaimer & Mandatory Safety Warning:**
> - All Klipper configs, macros, and precompiled binaries in this repository are shared **as-is** for reference. Mechanical tolerances, load-cell sensors (`[prtouch_v2]`), and hardware vary from machine to machine — you apply these files **at your own risk**.
> - **Mandatory live supervision:** Always stay near and closely monitor your printer during installation, first homing (`G28`), nozzle cleaning (`NOZZLE_CLEAR`), Bed Mesh probing (`BED_MESH_CALIBRATE`), and your first few test prints. Keep a hand ready on the **Emergency Stop** button or main power switch.

A comprehensive **Klipper Tuning** suite and custom **GuppyScreen ZBOLT** build for the **Creality Ender 5 Max (CoreXY 400×400×400, 3 MCUs: `CR4NS200323C10` + `nozzle_mcu` + `leveling_mcu`, 272×480 portrait touchscreen)**.

This project focuses on two core pillars:
1. **Hardware & Klipper Tuning (`klipper_config/`):** **Input Shaper (LIS2DW)** calibration, **Belt Tension**, **X/Y/Z/Extruder Rotation Distance**, **Pressure Advance & PID**, **4× HX711 Load-Cell (`[prtouch_v2]`)** stabilization, **Smooth Bed Mesh + KAMP**, and a **Bambu-style `START_PRINT` / Auto Z-Offset** workflow per filament.
2. **GuppyScreen Touch UI Customizations (`release/guppyscreen` & `src_patch/`):** Added a **Live Display Resizer**, live **Extruder / Fine-Tune** status feedback, quick **Bed Mesh mode selector (Adaptive / Full / Skip)**, and a responsive layout tailored for the 272×480 portrait screen.

---

## 🏆 Biggest Achievements (Fixing Ender-5 Max's Chronic Stock Pain Points)

- **Completely solves the #1 pain point on the stock Ender-5 Max (unreliable Z-offset tuning & inaccurate bed mesh):**
  - Stock firmware struggles with reliable Z-offset tuning and bed mesh consistency due to nozzle ooze, fan vibration on the load cells, or leftover session offsets.
  - This setup fixes it end-to-end with **Adaptive Bed Mesh (KAMP) + Auto Adjust Z-Offset**: `140°C` thermal nozzle wipe, all fans turned off (`M106 S0` / `M107`), `ACCURATE_G28` before & after probing (`ACCEL=2000`), and automatic Z-offset compensation for **PLA / PETG / TPU / ABS** on **Smooth PEI**.
- **Fast End / Cancel Print Z-drop (`+30mm` instead of dropping to the bottom):**
  - On stock firmware, finishing or cancelling a print (`CANCEL_PRINT`) drops the `400×400` bed all the way to the bottom, wasting significant time.
  - `END_PRINT` and `CANCEL_PRINT` in `klipper_config/auto_leveling.cfg` safely drop the bed by only **`30mm`** (capped at `max_z - 5mm`) and park the toolhead at `(390, 390)`, making part removal fast and convenient.

---

## 📸 Real Photos & Calibration Plots

### GuppyScreen ZBOLT Demo Video
![GuppyScreen ZBOLT Demo](docs/guppyscreen_demo.gif)

🎬 **[Download / Watch 720p MP4 (`docs/guppyscreen_demo.mp4`, ~7.1 MB)](docs/guppyscreen_demo.mp4)**
> *GitHub Tip:* GitHub READMEs do not render repo-local `.mp4` files as inline video players (only `.gif`/`.webp` animate inline). To get an inline video player on GitHub, edit `README.en.md` on GitHub.com and drag-and-drop `docs/guppyscreen_demo.mp4` (already optimized under GitHub's **10 MB** limit) into the editor.

### Input Shaper & Belt Calibration Plots (`lis2dw`)
| Belt Calibration | Resonance X (`mzv` @ 54.5 Hz) | Resonance Y (`mzv` @ 38.9 Hz) |
| :---: | :---: | :---: |
| ![Belt Calibration](docs/belts_calibration.png) | ![Resonance X](docs/resonances_x.png) | ![Resonance Y](docs/resonances_y.png) |

### GuppyScreen ZBOLT UI (272×480 Portrait)
| Home | Settings | Display Resizer | Home (Resized) |
| :---: | :---: | :---: | :---: |
| ![Home](docs/zbolt_home.png) | ![Settings](docs/zbolt_settings.png) | ![Display Resizer](docs/zbolt_display.png) | ![Home Resized](docs/zbolt_home_resized.png) |

### Real Printer Photos
| Home While Printing | Print Status (`0.03 mm` Z-Offset) | Extruder Status (`Ready 210°C`) | Actual First Layer (PLA) |
| :---: | :---: | :---: | :---: |
| ![Real Home Printing](docs/real_home_printing.jpg) | ![Real Print Status](docs/real_print_status.jpg) | ![Real Extruder Status](docs/real_extruder_status.jpg) | ![Real First Layer](docs/real_first_layer_print.jpg) |

---

## 🚀 Achievements & Comparison vs. Stock Creality

| Feature | Stock Creality / Upstream GuppyScreen | ZBOLT & Klipper Tuning Edition |
| :--- | :--- | :--- |
| **Input Shaper (`[input_shaper]`)** | Unoptimized or older profile (`ei` X=44.0 Hz, Y=48.2 Hz) | Measured directly with the **`lis2dw`** accelerometer on `nozzle_mcu`, tuned to **`mzv` X=54.5 Hz, Y=38.9 Hz** for crisp corners and minimal ringing at high speed |
| **Steps & TMC2209 Currents** | Default values without mechanical calibration | Calibrated `rotation_distance`: **X=63.874**, **Y=64.024**, **Z=3.9930**, **Extruder=6.72**; X/Y `run_current: 2.0A`, `microsteps: 32`, `driver_SGTHRS: 80` |
| **Extruder PID & Pressure Advance** | Under/over-extrusion at corners and temp fluctuations | **`pressure_advance: 0.04`**, tuned hotend PID (`kp=20.145, ki=1.919, kd=52.881`), `max_temp: 320°C` |
| **Load-Cell Leveling (`[prtouch_v2]`)** | Fan vibration & nozzle ooze corrupt HX711 readings | `140°C` left-edge nozzle wipe (`x=-1, y=50..80`), **all fans off (`M106 S0` / `M107`)** before 4× HX711 probing (`tri_min_hold: 8000`, `tri_max_hold: 16000`) |
| **Smooth & Accurate Bed Mesh** | `speed: 350`, high accel shakes the load cells | Lowered `speed: 150` (`[bed_mesh]` 8×8 bicubic) and wrapped KAMP `_BED_MESH_CALIBRATE` with `ACCEL=2000 ACCEL_TO_DECEL=1000`, restoring accel afterward |
| **Bambu-Style Auto Z-Offset** | Manual fixed Z-offset; risks scratching bed or poor adhesion when switching PLA/PETG | `START_PRINT` automatically compensates Z-offset by **filament (PLA / PETG / TPU) + plate + bed temp (>89°C)**, plus **Adaptive Purge Line** (KAMP) |
| **272×480 Portrait UI & Resizer** | Clipped elements, hardcoded icon/font sizes | Responsive `GUPPY_PORTRAIT` layout, **Live Display Resizer** (`40%–100%` icon scale, `8–14 px` font) persisted to `guppyconfig.json` |
| **Extruder, Fine-Tune & Mesh Feedback** | No live action status; must open web UI to toggle KAMP | Live Extruder status & button lock; Fine-Tune Z to **3 decimals (`0.000mm`)**; **Adaptive \| Full \| Skip** Bed Mesh selector right on Print screen |

---

## 🔧 Klipper & Hardware Tuning Details (`klipper_config/`)

### 1. Motion, Input Shaper & Steppers (`klipper_config/printer.cfg`)
- **Kinematics & Limits (`[printer]`):** `corexy`, `max_velocity: 1000`, `max_accel: 100000`, `max_accel_to_decel: 5000`, `max_z_velocity: 30`, `max_z_accel: 300`, `square_corner_velocity: 5.0`.
- **Input Shaper (`[input_shaper]` + `[accel_chip_proxy]` + `[resonance_tester]`):**
  - Uses `lis2dw` on `nozzle_mcu` (`probe_points: 200,200,10`, `accel_per_hz: 50`).
  - Calibrated result: `shaper_type_x: mzv` (`54.5 Hz`), `shaper_type_y: mzv` (`38.9 Hz`).
- **TMC2209 & Steppers (`[stepper_x/y/z]`, `[extruder]`):**
  - `stepper_x` / `stepper_y`: `microsteps: 32`, `rotation_distance: 63.874` (X) / `64.024` (Y), `run_current: 2.0`, `sense_resistor: 0.150`, `stealthchop_threshold: 0`, `driver_SGTHRS: 80`.
  - `stepper_z`: `microsteps: 32`, `rotation_distance: 3.9930`, `run_current: 0.8`, `tmc2209_stepper_z:virtual_endstop`.
  - `extruder`: `microsteps: 16`, `rotation_distance: 6.72`, `pressure_advance: 0.04`, `run_current: 0.6`, PID (`20.145 / 1.919 / 52.881`).
- **Load-Cell (`[prtouch_v2]` + `[hx711s]`):**
  - 4× HX711 load cells on `leveling_mcu`, `noz_ex_com: 0.085`, `pa_clr_down_mm: -0.05`, `g28_wait_cool_down: true`.
  - Left-edge nozzle wipe: `clr_noz_start_x: -1`, `clr_noz_start_y: 50`, `clr_noz_len_x: 2`, `clr_noz_len_y: 30`, `clr_noz_quick: True`, `clr_quick_times: 10`.
- **Bed Mesh (`[bed_mesh]` & `printer_bed_mesh_snippet.cfg`):**
  - `speed: 150` (lowered from `350`), `mesh_min: 5,5`, `mesh_max: 395,395`, `probe_count: 8,8`, `algorithm: bicubic`, `bicubic_tension: 1`, `fade_start: 3.0`, `fade_end: 10`.

### 2. KAMP Adaptive Meshing & Line Purge (`klipper_config/`)
- `KAMP_Settings.cfg`: `verbose_enable: True`, `purge_height: 0.8`, `purge_margin: 30`, `purge_amount: 50`, `flow_rate: 12`, `smart_park_height: 10`.
- `Adaptive_Meshing.cfg`: Wraps `_BED_MESH_CALIBRATE` with `SET_VELOCITY_LIMIT ACCEL=2000 ACCEL_TO_DECEL=1000` for smooth probing, then restores the previous `max_accel` / `max_accel_to_decel`.
- `Line_Purge.cfg` & `Smart_Park.cfg`: Provides `_SMART_PARK` and `_LINE_PURGE` right next to the print area.

### 3. Bambu-Style Automation & Auto Adjust Z-Offset (`klipper_config/auto_leveling.cfg`)

The **Auto Adjust Z-Offset** workflow in `START_PRINT` (and its `PRINT_START` alias) follows Bambu Lab's approach: always establish a true `Z = 0` reference via load-cell probing first, then apply automatic offsets for **build plate**, **bed temperature**, and **filament type**. Step-by-step:

1. **Clear session Z-Offset before probing (`_SET_GCODE_OFFSET Z=0 MOVE=0`):**
   - Calls `_SET_GCODE_OFFSET Z=0 MOVE=0` (internal command, **without** overwriting `variables.cfg`) and `CLEAR_PAUSE`.
   - **Why:** Leaving a previous print's or fine-tune Z-offset active during `G28` / `BED_MESH_CALIBRATE` stacks offsets onto the probed `Z = 0` reference, causing mesh errors or nozzle-to-bed collisions.
2. **Thermal nozzle clean & load-cell vibration isolation:**
   - Heats the bed (`M140` → `M190`) and preheats the nozzle to **`140°C`** (`M104`/`M109` — soft enough to wipe residue without oozing).
   - If `can_extrude` is true, **retracts `2.0mm`** (`G1 E-2.0 F1800`) to prevent ooze during probing.
   - Runs `NOZZLE_CLEAR` along the left bed edge (`x=-1, y=50..80`).
   - Turns off all fans (`M106 S0` and `M107`) to **eliminate mechanical vibration** on the 4× HX711 load cells (`[prtouch_v2]`).
3. **Lock `Z = 0` → Smooth Bed Mesh → Second `ACCURATE_G28`:**
   - Runs `ACCURATE_G28` to establish `Z = 0`.
   - Based on the GuppyScreen selector (`ADAPTIVE_BED_MESH` / `FULL_BED_MESH`), runs `BED_MESH_CALIBRATE` (throttled to `ACCEL=2000 ACCEL_TO_DECEL=1000` in `Adaptive_Meshing.cfg`) or loads the saved `default` profile.
   - Immediately runs a **second `ACCURATE_G28`** (like Bambu's `G29 -> G28` sequence) to **lock `Z = 0`** after mesh probing.
4. **Post-mesh clear & automatic `total_z` calculation:**
   - Calls `_SET_GCODE_OFFSET Z=0 MOVE=0` again for a clean baseline, then computes:
     ```text
     total_z = z_base + plate_adj + temp_adj + mat_adj
     ```
   - Default variables in `START_PRINT`:
     - `z_base = 0.000 mm`, `plate_adj = +0.030 mm` (`Smooth PEI Plate`; `z_textured_adj = +0.010 mm`).
     - `temp_adj = -0.030 mm` when `BED_TEMP > 89°C` (thermal bed expansion compensation), otherwise `0.000 mm`.
     - `mat_adj`: **PLA** `+0.000 mm`, **PETG** `+0.025 mm`, **TPU** `+0.020 mm`.
   - **Automatic material detection when `FILAMENT` is omitted by the slicer:**
     - `BED_TEMP > 89°C` → **`ABS`**
     - `BED_TEMP >= 70°C` → **`PETG`**
     - Otherwise → **`PLA`**
   - **Resulting `total_z` on Smooth PEI:**
     - **PLA** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.000` = **`+0.030 mm`**
     - **PETG** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.025` = **`+0.055 mm`** (prevents over-squishing on PEI)
     - **TPU** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.020` = **`+0.050 mm`**
     - **ABS / ASA** (`BED_TEMP > 89°C`): `0.000 + 0.030 - 0.030 + 0.000` = **`0.000 mm`**
5. **Smart Park & Purge Line:**
   - Applies `_SET_GCODE_OFFSET Z={total_z} MOVE=0`, runs `_SMART_PARK`, heats to `EXTRUDER_TEMP`, and draws `_LINE_PURGE` (or fallback purge line) before printing.

- **Utility macros included:** `CLEAN_NOZZLE`, `AUTO_BED_LEVEL`, `AUTO_Z_OFFSET`, `RESET_Z_OFFSET`, `END_PRINT` & `CANCEL_PRINT` (retract `2mm`, safely drop bed **30mm** instead of to the bottom, park at `(390, 390)`, turn off fans/heaters/steppers).

![Fluidd Auto Z-Offset 0.030mm](docs/fluidd_printing_zoffset.png)
*Live Fluidd capture: `Z Offset 0.030mm` auto-applied for PLA on Smooth PEI, with rock-solid `210°C` / `60°C` PID curves.*

---

## 🖥️ GuppyScreen ZBOLT Customizations (`src_patch/` & `release/guppyscreen`)

- **Added `DisplayPanel` (`src/display_panel.h`, `src/display_panel.cpp`):** Adjust `icon_scale` (`40%–100%`, default `72%`, printer config `60%`) and `font_size` (`8/10/12/14 px`, default `10 px`) with live preview, saved to `guppyconfig.json`.
- **`GUPPY_PORTRAIT` (272×480) layout:** Updated `Makefile`, `lv_drv_conf.h`, `main_panel.cpp`, `setting_panel.cpp`, `homing_panel.cpp`, `printertune_panel.cpp`, `print_status_panel.cpp`, `file_panel.cpp`, `numpad.cpp`, `selector.cpp`, `button_container.cpp`, `sensor_container.cpp`, `image_label.cpp`.
- **Functional enhancements:**
  - `extruder_panel.cpp`: Live status label (`Heating...`, `Extruding...`, `Loading...`, etc.) and button locking during active G-code.
  - `finetune_panel.cpp`: 3-decimal Z-offset (`{:.3f}mm`), 2-decimal PA (`{:.2f}mm/s`), and instant command feedback (`Ready` / `Z +0.01...` / `Z +0.01 OK` / `Failed!`).
  - `print_panel.cpp`: Added `lv_btnmatrix` for **Adaptive | Full | Skip** synced with `ADAPTIVE_BED_MESH` / `FULL_BED_MESH`.
  - `bedmesh_panel.cpp`: Added `is_calibrating` button lock and full `xyz` homed check before skipping `G28 X Y Z`.

---

## 📦 Repository Structure

```text
ender5-max-guppy-zbolt/
├── release/
│   └── guppyscreen                     # Prebuilt MIPS binary (5.89 MB)
├── klipper_config/
│   ├── printer.cfg                     # Full tuned Ender 5 Max config (Input Shaper, TMC2209, HX711, Bed Mesh)
│   ├── auto_leveling.cfg               # Bambu-style START_PRINT, Auto Z-Offset, Clean Nozzle, END/CANCEL
│   ├── Adaptive_Meshing.cfg            # KAMP Adaptive Meshing with smooth ACCEL=2000 limit
│   ├── KAMP_Settings.cfg               # KAMP parameters (purge_margin, flow_rate, smart_park_height...)
│   ├── Line_Purge.cfg                  # Adaptive line purge macro
│   ├── Smart_Park.cfg                  # Smart park macro near print area
│   └── printer_bed_mesh_snippet.cfg    # Standalone [bed_mesh] snippet
├── src_patch/
│   ├── guppyscreen_zbolt.patch         # Full git diff of GuppyScreen changes
│   ├── display_panel.h                 # New DisplayPanel header
│   └── display_panel.cpp               # New DisplayPanel source
├── docs/
│   ├── guppyscreen_demo.gif            # Animated GIF demo of GuppyScreen ZBOLT (~4.4 MB)
│   ├── guppyscreen_demo.mp4            # 720p H.264 video (~7.1 MB, under GitHub's 10 MB limit)
│   ├── belts_calibration.png           # Belt calibration plot
│   ├── resonances_x.png                # X-axis Input Shaper plot
│   ├── resonances_y.png                # Y-axis Input Shaper plot
│   ├── fluidd_printing_zoffset.png     # Fluidd printing with Auto Z-Offset 0.030mm
│   ├── real_home_printing.jpg          # Real photo: Home screen while printing
│   ├── real_print_status.jpg           # Real photo: Print Status screen
│   ├── real_extruder_status.jpg        # Real photo: Extruder Status screen
│   ├── real_first_layer_print.jpg      # Real photo: First-layer print quality
│   ├── zbolt_home.png
│   ├── zbolt_settings.png
│   ├── zbolt_display.png
│   └── zbolt_home_resized.png
├── README.md
└── README.en.md
```

---

## 🤖 Quick Setup with an AI Agent

If you use an AI Coding Agent (**Antigravity**, **Cursor**, **Claude Code**, etc.), replace `<your-username>`, `<PRINTER_IP>`, and `<ROOT_PASSWORD>` in the prompt below and paste it to your agent.

> [!IMPORTANT]
> **Remember to provide the `root` username and password to your AI Agent:**
> To find the `root` password on your stock Creality printer screen, go to **Settings → Expert Mode → Root Account** (accept/wait for the disclaimer countdown to reveal the `root` password).

```text
Clone and read https://github.com/<your-username>/ender5-max-guppy-zbolt.git, then deploy it to my Ender 5 Max via SSH/SCP:
- Printer SSH: root@<PRINTER_IP>
- Root user: root
- Root password: <ROOT_PASSWORD>

Steps:
1. Back up all existing Klipper configs (/usr/data/printer_data/config/) and GuppyScreen (/usr/data/guppyscreen/guppyscreen) before making changes.
2. Check if Creality Helper Script modules (Moonraker, Fluidd, KAMP, Save Z-Offset, Useful Macros, GuppyScreen) are installed; install any missing prerequisites via /usr/data/helper-script/helper.sh.
3. Preserve my existing #*# <--- SAVE_CONFIG ---> block if present, then deploy klipper_config/*.cfg (including Helper-Script/KAMP/*.cfg) and release/guppyscreen (chmod +x).
4. Restart Klipper and GuppyScreen services, and verify Moonraker/Klipper reports "Printer is ready".
```

---

## 🚀 Step-by-Step Installation Guide for New Users

> **Note:** Always back up your original files before overwriting anything. Connect to your printer via SSH as `root` (e.g., `ssh root@<PRINTER_IP>`). If you don't have the password yet, check **Settings → Expert Mode → Root Account** on the printer screen.

### Step 1: Install Creality Helper Script
In your printer's SSH terminal, run:

```bash
git clone --depth 1 https://github.com/Guilouz/Creality-Helper-Script.git /usr/data/helper-script && sh /usr/data/helper-script/helper.sh
```

### Step 2: Install Required Modules in Helper Script
Open `[Install Menu]` inside `helper.sh` and install:
1. **Moonraker and Nginx**
2. **Fluidd** (or **Mainsail**)
3. **KAMP (Klipper Adaptive Meshing & Purging)**
4. **Save Z-Offset Macros**
5. **Useful Macros**
6. **GuppyScreen**

### Step 3: Deploy Klipper Configs from This Repo
Choose **Option A (Fluidd Web UI)** or **Option B (SSH/SCP)**:

#### Option A: Via Fluidd Web UI (easiest for beginners)
1. Open `http://<PRINTER_IP>:4408` in your browser → go to **Configuration**.
2. Download your existing `printer.cfg` as a backup, then upload `klipper_config/printer.cfg` *(keep your own `#*# <--- SAVE_CONFIG --->` block at the bottom if your hardware differs)*.
3. Upload `klipper_config/auto_leveling.cfg` into `config/`.
4. Open `Helper-Script/KAMP/` in Configuration and upload these 4 files:
   - `klipper_config/Adaptive_Meshing.cfg`
   - `klipper_config/KAMP_Settings.cfg`
   - `klipper_config/Line_Purge.cfg`
   - `klipper_config/Smart_Park.cfg`
5. Click **SAVE & RESTART** (or `FIRMWARE_RESTART`).

#### Option B: Via SSH / SCP from your PC
```bash
# 1. Back up existing printer.cfg on the printer
ssh root@<PRINTER_IP> "cp /usr/data/printer_data/config/printer.cfg /usr/data/printer_data/config/printer.cfg.bak"

# 2. Upload Klipper & KAMP configs
scp klipper_config/printer.cfg klipper_config/auto_leveling.cfg root@<PRINTER_IP>:/usr/data/printer_data/config/
scp klipper_config/Adaptive_Meshing.cfg klipper_config/KAMP_Settings.cfg klipper_config/Line_Purge.cfg klipper_config/Smart_Park.cfg root@<PRINTER_IP>:/usr/data/printer_data/config/Helper-Script/KAMP/

# 3. Restart Klipper service
ssh root@<PRINTER_IP> "/etc/init.d/S55klipper_service restart"
```

### Step 4: Update the GuppyScreen ZBOLT Binary
```bash
# Back up stock GuppyScreen and stop the service
ssh root@<PRINTER_IP> "cp /usr/data/guppyscreen/guppyscreen /usr/data/guppyscreen/guppyscreen.bak && /etc/init.d/S99guppyscreen stop"

# Upload the ZBOLT binary
scp release/guppyscreen root@<PRINTER_IP>:/usr/data/guppyscreen/guppyscreen

# Make executable and start GuppyScreen
ssh root@<PRINTER_IP> "chmod +x /usr/data/guppyscreen/guppyscreen && /etc/init.d/S99guppyscreen start"
```

### Step 5: Slicer Start G-code (OrcaSlicer / PrusaSlicer)
Paste this into **Machine Start G-code** so Auto Adjust Z-Offset receives the active filament type:
```gcode
START_PRINT BED_TEMP=[bed_temperature_initial_layer_single] EXTRUDER_TEMP=[nozzle_temperature_initial_layer] FILAMENT=[filament_type]
```

---

## 📖 Quick Usage Guide

1. **Display Resizer (`Settings -> Display`):** Drag the slider to set `icon_scale` (`40%–100%`) and choose `font_size` (`8/10/12/14 px`); changes apply live and persist in `guppyconfig.json`.
2. **Extruder Status (`Extrude`):** Watch live heating/extruding/retracting feedback; buttons lock automatically while G-code is running.
3. **Fine-Tune Z-Offset (`Tune`):** Adjust Z-offset in `0.001mm` steps with instant status confirmation.
4. **Bed Mesh Mode (`Print`):** Choose `Adaptive` (probes only the print area), `Full` (8×8 full bed), or `Skip` (loads `default` profile).
5. **Bambu-style Auto Z-Offset (`START_PRINT`):** Automatically detects `PLA`, `PETG`, `TPU` (or infers from `BED_TEMP`) and applies the right Z-offset.
6. **Smooth Bed Mesh:** Automatically lowers probing speed (`150 mm/s`) and accel (`2000 mm/s²`) to protect and stabilize the 4× HX711 load cells.

---

## ☕ Buy Me a Coffee

If this **Klipper Tuning & GuppyScreen ZBOLT** package makes your **Ender 5 Max** print smoother, more accurately, and saves you time every day, consider buying me a coffee to support future updates!

👉 **[Buy Me a Coffee — Support Link Here](https://buymeacoffee.com/YOUR_USERNAME_HERE)** *(author: replace with your link)*

Contributions, feedback, and Issues / Pull Requests are always welcome! 🙌
