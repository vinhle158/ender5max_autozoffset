**[🇻🇳 Tiếng Việt](README.md) | [🇺🇸 English](README.en.md)**

# Ender 5 Max — Bambu-Style Auto Z-Offset & Klipper Tuning

> [!CAUTION]
> **Miễn trừ trách nhiệm (Disclaimer) & Cảnh báo an toàn bắt buộc:**
> - Toàn bộ file cấu hình Klipper, macro và file binary biên dịch sẵn trong kho lưu trữ này được chia sẻ **nguyên trạng (as-is)** với mục đích tham khảo. Dung sai cơ khí, cảm biến lực load cell (`[prtouch_v2]`) và phần cứng từng máy có thể khác nhau — người dùng **tự chịu hoàn toàn trách nhiệm** khi áp dụng lên máy in của mình.
> - **Bắt buộc phải giám sát trực tiếp:** Luôn đứng cạnh và theo dõi sát máy in trong suốt quá trình cài đặt, chạy Home (`G28`) lần đầu, lau đầu phun (`NOZZLE_CLEAR`), dò bàn (`BED_MESH_CALIBRATE`) và những bản in thử đầu tiên. Luôn đặt tay sẵn sàng ở nút **Emergency Stop** hoặc công tắc nguồn để ngắt kịp thời nếu có dấu hiệu bất thường.

Bộ cấu hình **Bambu-Style Auto Z-Offset & Klipper Tuning toàn diện** dành cho **Creality Ender 5 Max (CoreXY 400×400×400, 3 MCU: `CR4NS200323C10` + `nozzle_mcu` + `leveling_mcu`)**, kèm phần **phụ trợ tùy chọn** là giao diện cảm ứng **GuppyScreen ZBOLT** (màn hình dọc 272×480).

Dự án tập trung giải quyết bài toán cốt lõi của Ender 5 Max:
1. **Trọng tâm chính — Auto Z-Offset & Klipper Tuning (`klipper_config/`):** Tự động hóa **Bambu-style `START_PRINT` / Auto Adjust Z-Offset** theo vật liệu (PLA / PETG / TPU / ABS), ổn định **4× HX711 Load-Cell (`[prtouch_v2]`)**, **Smooth Bed Mesh + KAMP**, hiệu chuẩn **Input Shaper (`lis2dw`)**, **Belt Tension**, **Rotation Distance**, **Pressure Advance & PID**, và hạ bàn nhanh **`+30mm`** khi kết thúc/hủy in.
2. **Phụ trợ tùy chọn — GuppyScreen ZBOLT (`release/guppyscreen` & `src_patch/`):** Bổ sung **Live Display Resizer**, trạng thái trực tiếp **Extruder / Fine-Tune**, và nút chọn nhanh **Bed Mesh (Adaptive / Full / Skip)** ngay trên màn hình cảm ứng.

---

## 🏆 Thành tựu lớn nhất (Giải quyết triệt để lỗi kinh niên trên Ender-5 Max)

- **Chấm dứt hoàn toàn lỗi khó chịu nhất trên Ender-5 Max stock (Z-offset không ổn định & Bed Mesh sai lệch):**
  - Máy stock thường không thể tinh chỉnh Z-offset tin cậy và hay bị sai số bàn do nhựa thừa ở đầu phun, rung động quạt tác động lên load cell hoặc quên reset offset cũ.
  - Dự án giải quyết triệt để bằng chuỗi **Adaptive Bed Mesh (KAMP) + Auto Adjust Z-Offset**: lau sạch đầu phun ở `140°C`, tắt toàn bộ quạt (`M106 S0` / `M107`), `ACCURATE_G28` trước khi đo mesh (`ACCEL=2000`), rồi tự động xóa & bù trừ Z-offset chuẩn xác cho từng vật liệu (**PLA / PETG / TPU / ABS**) trên **Smooth PEI**.
- **Hạ bàn nhanh khi kết thúc hoặc hủy in (`+30mm` thay vì hạ kịch đáy):**
  - Trên máy stock, khi in xong hoặc bấm hủy in (`CANCEL_PRINT`), bàn nhiệt `400×400` thường hạ hết hành trình xuống tận đáy rất mất thời gian chờ.
  - `END_PRINT` và `CANCEL_PRINT` trong `klipper_config/auto_leveling.cfg` chỉ hạ bàn an toàn thêm **`30mm`** (giới hạn ở `max_z - 5mm`) và đỗ đầu in gọn tại `(390, 390)`, giúp lấy mẫu nhanh và tiết kiệm thời gian đáng kể.
- **Input Shaper `mzv` đo trực tiếp từ `lis2dw` (`X=54.5 Hz`, `Y=38.9 Hz`):**
  - Giảm ringing/ghosting rõ rệt ở tốc độ cao so với profile cũ (`ei` X=44.0 Hz, Y=48.2 Hz).

---

## 📸 Bằng chứng thực tế: Auto Z-Offset, Lớp đầu tiên & Biểu đồ hiệu chuẩn

### Auto Z-Offset thực tế (`0.030mm` trên Fluidd) & Chất lượng lớp đầu tiên (PLA)
| Fluidd Auto Z-Offset (`0.030mm`) & PID phẳng | Lớp đầu tiên thực tế trên bàn (PLA) |
| :---: | :---: |
| ![Fluidd Auto Z-Offset 0.030mm](docs/fluidd_printing_zoffset.png) | ![Real First Layer](docs/real_first_layer_print.jpg) |

### Biểu đồ Input Shaper & Belt Calibration (`lis2dw`)
| Belt Calibration | Resonance X (`mzv` @ 54.5 Hz) | Resonance Y (`mzv` @ 38.9 Hz) |
| :---: | :---: | :---: |
| ![Belt Calibration](docs/belts_calibration.png) | ![Resonance X](docs/resonances_x.png) | ![Resonance Y](docs/resonances_y.png) |

---

## 📊 So sánh với bản Stock Creality

| Hạng mục | Stock Creality | Bản Auto Z-Offset & Klipper Tuning |
| :--- | :--- | :--- |
| **Auto Z-Offset kiểu Bambu Lab** | Z-offset cố định thủ công, dễ cào bàn hoặc hở lớp đầu khi đổi PLA/PETG | `START_PRINT` tự động bù Z-offset theo **vật liệu (PLA / PETG / TPU / ABS) + loại plate + nhiệt độ bàn (>89°C)**, kèm **Adaptive Purge Line** (KAMP) |
| **Load-Cell Leveling (`[prtouch_v2]`)** | Quạt thổi gây nhiễu cảm biến lực HX711, dễ dính nhựa đầu phun khi đo | Lau đầu phun `140°C` ở mép trái (`x=-1, y=50..80`), **tắt toàn bộ quạt (`M106 S0` / `M107`)** trước khi probe 4× HX711 (`tri_min_hold: 8000`, `tri_max_hold: 16000`) |
| **Độ mượt & chính xác Bed Mesh** | `speed: 350`, gia tốc cao gây rung load cell | Hạ `speed: 150` (`[bed_mesh]` 8×8 bicubic) và bọc KAMP `_BED_MESH_CALIBRATE` với `ACCEL=2000 ACCEL_TO_DECEL=1000`, tự khôi phục gia tốc sau khi đo |
| **Hạ bàn khi End / Cancel Print** | Hạ bàn xuống kịch đáy rất lâu | Chỉ hạ thêm **`30mm`** an toàn (`max_z - 5mm`) và đỗ tại `(390, 390)` |
| **Input Shaper (`[input_shaper]`)** | Chưa tối ưu hoặc dùng cấu hình cũ (`ei` X=44.0 Hz, Y=48.2 Hz) | Đo bằng **`lis2dw`** trên `nozzle_mcu`, tối ưu sang **`mzv` X=54.5 Hz, Y=38.9 Hz** |
| **Hiệu chuẩn bước & TMC2209** | Thông số mặc định chưa bù sai số cơ khí | Hiệu chuẩn `rotation_distance` **X=63.874**, **Y=64.024**, **Z=3.9930**, **Extruder=6.72**; X/Y `run_current: 2.0A`, `microsteps: 32`, `driver_SGTHRS: 80` |
| **Extruder PID & Pressure Advance** | Dễ thiếu/thừa nhựa ở góc và thay đổi nhiệt độ | **`pressure_advance: 0.04`**, PID đầu phun (`kp=20.145, ki=1.919, kd=52.881`), `max_temp: 320°C` |
| **GuppyScreen ZBOLT *(Tùy chọn)*** | UI stock/gốc bị tràn viền, icon/font cố định | **Live Display Resizer** (`40%–100%`, `8–14 px`), trạng thái Extruder/Fine-Tune 3 số lẻ, chọn **Adaptive \| Full \| Skip** ngay trên màn hình |

---

## 🎯 Quy trình Auto Adjust Z-Offset từng bước (`klipper_config/auto_leveling.cfg`)

Cơ chế **Auto Adjust Z-Offset** trong `START_PRINT` (và alias `PRINT_START`) được thiết kế theo triết lý của Bambu Lab: luôn đưa mặt phẳng tham chiếu về `Z = 0` tuyệt đối bằng cảm biến lực load cell trước, sau đó mới tự động cộng/trừ bù trừ theo **loại tấm in (plate)**, **nhiệt độ bàn** và **vật liệu (filament)**. Quy trình diễn ra từng bước như sau:

1. **Xóa Z-Offset phiên hiện tại trước khi đo (`_SET_GCODE_OFFSET Z=0 MOVE=0`):**
   - Gọi `_SET_GCODE_OFFSET Z=0 MOVE=0` (lệnh nội bộ, **không** ghi đè file `variables.cfg`) và `CLEAR_PAUSE`.
   - **Lý do:** Nếu giữ lại Z-offset cũ từ lần in hoặc lần tinh chỉnh trước trong khi chạy `G28` / `BED_MESH_CALIBRATE`, mốc `Z = 0` khi dò bàn sẽ bị lệch cộng dồn, dẫn đến sai số mesh hoặc cào mặt bàn.
2. **Làm sạch đầu phun bằng nhiệt & ngắt rung động Load-Cell:**
   - Gia nhiệt bàn (`M140` → `M190`) và làm nóng đầu phun lên **`140°C`** (`M104`/`M109` — đủ mềm nhựa thừa nhưng không gây chảy rỉ).
   - Nếu đầu phun đủ nhiệt đùn (`can_extrude`), tự động **retract `2.0mm`** (`G1 E-2.0 F1800`) để chống rỉ nhựa khi chạm bàn.
   - Chạy `NOZZLE_CLEAR` lau sạch mũi đầu phun tại mép trái bàn (`x=-1, y=50..80`).
   - Tắt toàn bộ quạt (`M106 S0` và `M107`) để **triệt tiêu rung động cơ học** tác động lên 4 cảm biến lực HX711 (`[prtouch_v2]`).
3. **Khóa mốc `Z = 0` → Đo Bed Mesh êm ái (`BED_MESH_CALIBRATE`):**
   - Chạy `ACCURATE_G28` một lần ngay trước khi đo để xác định mốc `Z = 0` chính xác.
   - Dựa theo lựa chọn (`ADAPTIVE_BED_MESH` / `FULL_BED_MESH`), chạy `BED_MESH_CALIBRATE` (trong `Adaptive_Meshing.cfg` tự hạ gia tốc xuống `ACCEL=2000 ACCEL_TO_DECEL=1000` để đầu dò đo êm và ổn định) hoặc nạp profile `default`. *(Không chạy `ACCURATE_G28` lần thứ 2 sau mesh để tránh làm lệch mốc `Z = 0` khi mesh đang kích hoạt).*
4. **Reset lại offset sau Mesh & Tự động tính `total_z`:**
   - Gọi lại `_SET_GCODE_OFFSET Z=0 MOVE=0` để đảm bảo nền sạch trước khi áp dụng công thức bù trừ:
     ```text
     total_z = z_base + plate_adj + temp_adj + mat_adj
     ```
   - Trong đó các biến mặc định trong `START_PRINT`:
     - `z_base = 0.000 mm`, `plate_adj = +0.030 mm` (`Smooth PEI Plate`; `z_textured_adj = +0.010 mm`).
     - `temp_adj = -0.030 mm` nếu `BED_TEMP > 89°C` (bù giãn nở nhiệt bàn khi in nhiệt cao), ngược lại `0.000 mm`.
     - `mat_adj`: **PLA** `+0.000 mm`, **PETG** `+0.025 mm`, **TPU** `+0.020 mm`.
   - **Tự động nhận diện vật liệu nếu Slicer không truyền `FILAMENT`:**
     - `BED_TEMP > 89°C` → tự nhận **`ABS`**
     - `BED_TEMP >= 70°C` → tự nhận **`PETG`**
     - Ngược lại → tự nhận **`PLA`**
   - **Ví dụ kết quả `total_z` thực tế trên Smooth PEI:**
     - **PLA** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.000` = **`+0.030 mm`**
     - **PETG** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.025` = **`+0.055 mm`** (giảm bám dính quá chặt trên PEI)
     - **TPU** (`bed <= 89°C`): `0.000 + 0.030 + 0.000 + 0.020` = **`+0.050 mm`**
     - **ABS / ASA** (`BED_TEMP > 89°C`): `0.000 + 0.030 - 0.030 + 0.000` = **`0.000 mm`**
5. **Smart Park & Purge Line:**
   - Sau khi áp dụng `_SET_GCODE_OFFSET Z={total_z} MOVE=0`, máy chạy `_SMART_PARK`, gia nhiệt đầu phun đến `EXTRUDER_TEMP`, rồi vẽ `_LINE_PURGE` (hoặc đường purge dự phòng) trước khi bắt đầu in.

- **Các macro tiện ích đi kèm:** `CLEAN_NOZZLE`, `AUTO_BED_LEVEL`, `AUTO_Z_OFFSET`, `RESET_Z_OFFSET`, `END_PRINT` & `CANCEL_PRINT` (retract `2mm`, hạ bàn an toàn **30mm** thay vì hạ kịch đáy, đỗ đầu in tại `(390, 390)`, tắt quạt/nhiệt/motor).

---

## 🔧 Chi tiết tinh chỉnh Klipper & Phần cứng (`klipper_config/`)

### 1. Motion, Input Shaper & Steppers (`klipper_config/printer.cfg`)
- **Kinematics & Giới hạn (`[printer]`):** `corexy`, `max_velocity: 1000`, `max_accel: 100000`, `max_accel_to_decel: 5000`, `max_z_velocity: 30`, `max_z_accel: 300`, `square_corner_velocity: 5.0`.
- **Input Shaper (`[input_shaper]` + `[accel_chip_proxy]` + `[resonance_tester]`):**
  - Sử dụng cảm biến `lis2dw` gắn trên `nozzle_mcu` (`probe_points: 200,200,10`, `accel_per_hz: 50`).
  - Kết quả tối ưu: `shaper_type_x: mzv` (`54.5 Hz`), `shaper_type_y: mzv` (`38.9 Hz`).
- **TMC2209 & Bước (`[stepper_x/y/z]`, `[extruder]`):**
  - `stepper_x` / `stepper_y`: `microsteps: 32`, `rotation_distance: 63.874` (X) / `64.024` (Y), `run_current: 2.0`, `sense_resistor: 0.150`, `stealthchop_threshold: 0`, `driver_SGTHRS: 80`.
  - `stepper_z`: `microsteps: 32`, `rotation_distance: 3.9930`, `run_current: 0.8`, `tmc2209_stepper_z:virtual_endstop`.
  - `extruder`: `microsteps: 16`, `rotation_distance: 6.72`, `pressure_advance: 0.04`, `run_current: 0.6`, PID (`20.145 / 1.919 / 52.881`).
- **Load-Cell (`[prtouch_v2]` + `[hx711s]`):**
  - 4× HX711 trên `leveling_mcu`, `noz_ex_com: 0.085`, `pa_clr_down_mm: -0.05`, `g28_wait_cool_down: true`.
  - Cấu hình lau đầu phun mép trái: `clr_noz_start_x: -1`, `clr_noz_start_y: 50`, `clr_noz_len_x: 2`, `clr_noz_len_y: 30`, `clr_noz_quick: True`, `clr_quick_times: 10`.
- **Bed Mesh (`[bed_mesh]` & `printer_bed_mesh_snippet.cfg`):**
  - `speed: 150` (giảm từ `350`), `mesh_min: 5,5`, `mesh_max: 395,395`, `probe_count: 8,8`, `algorithm: bicubic`, `bicubic_tension: 1`, `fade_start: 3.0`, `fade_end: 10`.

### 2. KAMP Adaptive Meshing & Line Purge (`klipper_config/`)
- `KAMP_Settings.cfg`: `verbose_enable: True`, `purge_height: 0.8`, `purge_margin: 30`, `purge_amount: 50`, `flow_rate: 12`, `smart_park_height: 10`.
- `Adaptive_Meshing.cfg`: Bọc `_BED_MESH_CALIBRATE` bằng `SET_VELOCITY_LIMIT ACCEL=2000 ACCEL_TO_DECEL=1000` giúp đầu dò di chuyển êm ái, sau đó tự động khôi phục `max_accel` / `max_accel_to_decel` cũ.
- `Line_Purge.cfg` & `Smart_Park.cfg`: Hỗ trợ `_SMART_PARK` và `_LINE_PURGE` sát vùng in thực tế; đã thay fallback `CX_PRINT_DRAW_ONE_LINE` bằng đường purge Klipper an toàn ở mép bàn để tránh lỗi `key60` shutdown trên các bản in lớn (như test PA).

---

## 🖥️ Phụ trợ (Tùy chọn): Giao diện cảm ứng GuppyScreen ZBOLT

Phần này là **giao diện bổ sung tùy chọn** (`release/guppyscreen` & `src_patch/`) nếu bạn muốn nâng cấp màn hình cảm ứng dọc `272×480` trên Ender 5 Max để điều khiển trực tiếp các tính năng Klipper ở trên.

### Video Demo & Ảnh chụp màn hình GuppyScreen ZBOLT
![GuppyScreen ZBOLT Demo](docs/guppyscreen_demo.gif)

🎬 **[Tải / Xem video MP4 chất lượng cao 720p (`docs/guppyscreen_demo.mp4`, ~7.1 MB)](docs/guppyscreen_demo.mp4)**
> *Mẹo GitHub:* GitHub README không tự hiển thị trình phát video cho file `.mp4` nằm trong repo (chỉ phát `.gif`/`.webp` inline). Nếu muốn hiển thị trình phát video trực tiếp trên GitHub, bạn chỉ cần mở chế độ sửa `README.md` trên web GitHub rồi kéo-thả file `docs/guppyscreen_demo.mp4` (đã tối ưu dưới giới hạn **10 MB** của GitHub) vào khung soạn thảo.

| Home khi đang in | Print Status (`0.03 mm` Z-Offset) | Extruder Status (`Ready 210°C`) |
| :---: | :---: | :---: |
| ![Real Home Printing](docs/real_home_printing.jpg) | ![Real Print Status](docs/real_print_status.jpg) | ![Real Extruder Status](docs/real_extruder_status.jpg) |

| Home (UI) | Settings | Display Resizer | Home (Sau thu gọn) |
| :---: | :---: | :---: | :---: |
| ![Home](docs/zbolt_home.png) | ![Settings](docs/zbolt_settings.png) | ![Display Resizer](docs/zbolt_display.png) | ![Home Resized](docs/zbolt_home_resized.png) |

### Chi tiết các thay đổi trong `src_patch/`
- **Thêm `DisplayPanel` (`src/display_panel.h`, `src/display_panel.cpp`):** Chỉnh `icon_scale` (`40%–100%`, mặc định `72%`, cấu hình máy `60%`) và `font_size` (`8/10/12/14 px`, mặc định `10 px`), xem trước trực tiếp và lưu vào `guppyconfig.json`.
- **Giao diện `GUPPY_PORTRAIT` (272×480):** Cập nhật `Makefile`, `lv_drv_conf.h`, `main_panel.cpp`, `setting_panel.cpp`, `homing_panel.cpp`, `printertune_panel.cpp`, `print_status_panel.cpp`, `file_panel.cpp`, `numpad.cpp`, `selector.cpp`, `button_container.cpp`, `sensor_container.cpp`, `image_label.cpp`.
- **Chức năng nâng cao:**
  - `extruder_panel.cpp`: Hiển thị trạng thái trực tiếp (`Heating...`, `Extruding...`, `Loading...`, v.v.) và khóa nút khi đang chạy G-code.
  - `finetune_panel.cpp`: Định dạng Z-offset 3 chữ số thập phân (`{:.3f}mm`), PA 2 chữ số (`{:.2f}mm/s`) và trạng thái gửi lệnh (`Ready` / `Z +0.01...` / `Z +0.01 OK` / `Failed!`).
  - `print_panel.cpp`: Thêm `lv_btnmatrix` chọn **Adaptive | Full | Skip** đồng bộ với `ADAPTIVE_BED_MESH` / `FULL_BED_MESH`.
  - `bedmesh_panel.cpp`: Khóa nút khi đang calibrate (`is_calibrating`) và kiểm tra đủ `xyz` homed trước khi bỏ qua `G28 X Y Z`.

---

## 📦 Cấu trúc thư mục

```text
ender5max_autozoffset/
├── klipper_config/                     # [CORE] Cấu hình Klipper Tuning & Auto Z-Offset
│   ├── printer.cfg                     # Cấu hình tổng thể Ender 5 Max đã tune (Input Shaper, TMC2209, HX711, Bed Mesh)
│   ├── auto_leveling.cfg               # Macro Bambu-style START_PRINT, Auto Z-Offset, Clean Nozzle, END/CANCEL
│   ├── Adaptive_Meshing.cfg            # KAMP Adaptive Meshing giới hạn gia tốc êm ái (ACCEL=2000)
│   ├── KAMP_Settings.cfg               # Tham số KAMP (purge_margin, flow_rate, smart_park_height...)
│   ├── Line_Purge.cfg                  # Macro vẽ đường purge thích ứng
│   ├── Smart_Park.cfg                  # Macro đỗ đầu in gần vùng in
│   └── printer_bed_mesh_snippet.cfg    # Đoạn cấu hình [bed_mesh] riêng lẻ
├── release/
│   └── guppyscreen                     # [TÙY CHỌN] Binary MIPS GuppyScreen ZBOLT (5.89 MB)
├── src_patch/                          # [TÙY CHỌN] Patch & source mới cho GuppyScreen
│   ├── guppyscreen_zbolt.patch         # Git diff toàn bộ thay đổi trên GuppyScreen
│   ├── display_panel.h                 # Header của DisplayPanel mới
│   └── display_panel.cpp               # Source của DisplayPanel mới
├── docs/
│   ├── fluidd_printing_zoffset.png     # Fluidd đang in với Auto Z-Offset 0.030mm
│   ├── real_first_layer_print.jpg      # Ảnh chụp thực tế chất lượng lớp đầu tiên
│   ├── belts_calibration.png           # Biểu đồ đo dây đai
│   ├── resonances_x.png                # Biểu đồ Input Shaper trục X
│   ├── resonances_y.png                # Biểu đồ Input Shaper trục Y
│   ├── guppyscreen_demo.gif            # GIF demo thao tác GuppyScreen ZBOLT (~4.4 MB)
│   ├── guppyscreen_demo.mp4            # Video 720p H.264 (~7.1 MB, dưới giới hạn 10 MB của GitHub)
│   ├── real_home_printing.jpg          # Ảnh chụp thực tế màn hình Home khi đang in
│   ├── real_print_status.jpg           # Ảnh chụp thực tế màn hình Print Status
│   ├── real_extruder_status.jpg        # Ảnh chụp thực tế màn hình Extruder Status
│   ├── zbolt_home.png
│   ├── zbolt_settings.png
│   ├── zbolt_display.png
│   └── zbolt_home_resized.png
├── README.md
└── README.en.md
```

---

## 🤖 Cài đặt nhanh bằng AI Agent

Nếu bạn sử dụng AI Coding Agent (như **Antigravity**, **Cursor**, **Claude Code**, v.v.), bạn có thể sao chép đoạn prompt dưới đây, thay `<PRINTER_IP>` và `<ROOT_PASSWORD>` bằng thông tin máy của bạn rồi gửi cho Agent thực thi tự động.

> [!IMPORTANT]
> **Nhớ cung cấp tài khoản `root` (username & password) cho AI Agent:**
> Để lấy mật khẩu `root` trên màn hình gốc Creality của máy in, vào **Settings (Cài đặt) → Expert Mode (Chế độ chuyên gia) → Root Account** (đồng ý/chờ hết thời gian cảnh báo miễn trừ trách nhiệm để hiện mật khẩu `root`).

```text
Clone and read https://github.com/vinhle158/ender5max_autozoffset.git, then deploy it to my Ender 5 Max via SSH/SCP:
- Printer SSH: root@<PRINTER_IP>
- Root user: root
- Root password: <ROOT_PASSWORD>

Steps:
1. Back up all existing Klipper configs (/usr/data/printer_data/config/) before making changes.
2. Check if Creality Helper Script modules (Moonraker, Fluidd, KAMP, Save Z-Offset, Useful Macros) are installed; install any missing prerequisites via /usr/data/helper-script/helper.sh.
3. Preserve my existing #*# <--- SAVE_CONFIG ---> block if present, then deploy the core Klipper configs: klipper_config/*.cfg (including Helper-Script/KAMP/*.cfg) and restart Klipper.
4. [Optional] If I ask for the GuppyScreen ZBOLT UI (or if GuppyScreen is installed), back up /usr/data/guppyscreen/guppyscreen, deploy release/guppyscreen (chmod +x), and restart GuppyScreen.
5. Verify Moonraker/Klipper reports "Printer is ready".
```

---

## 🚀 Hướng dẫn cài đặt từ đầu cho người dùng mới

> **Lưu ý:** Luôn sao lưu (backup) các file gốc trên máy in trước khi ghi đè. Kết nối SSH vào máy in bằng tài khoản `root` (ví dụ `ssh root@<IP_MAY_IN>`). Nếu chưa có mật khẩu, vào màn hình máy in: **Settings (Cài đặt) → Expert Mode (Chế độ chuyên gia) → Root Account** để xem mật khẩu.

### Bước 1: Cài đặt Creality Helper Script
Trên terminal SSH của máy in, chạy lệnh sau để cài đặt **Creality Helper Script**:

```bash
git clone --depth 1 https://github.com/Guilouz/Creality-Helper-Script.git /usr/data/helper-script && sh /usr/data/helper-script/helper.sh
```

### Bước 2: Cài đặt các module trong Helper Script
Trong menu của `helper.sh`, chọn `[Install Menu]` và cài đặt:
1. **Moonraker and Nginx** *(bắt buộc)*
2. **Fluidd** hoặc **Mainsail** *(bắt buộc)*
3. **KAMP (Klipper Adaptive Meshing & Purging)** *(bắt buộc)*
4. **Save Z-Offset Macros** *(bắt buộc)*
5. **Useful Macros** *(bắt buộc)*
6. **GuppyScreen** *(chỉ cần nếu bạn muốn dùng thêm UI cảm ứng ZBOLT)*

### Bước 3: Nạp cấu hình Klipper (Cốt lõi — Auto Z-Offset & Tuning)
Bạn có thể chọn **Cách A (Fluidd Web UI)** hoặc **Cách B (SSH/SCP)**:

#### Cách A: Dùng giao diện Web Fluidd (dễ nhất cho người mới)
1. Mở trình duyệt truy cập `http://<IP_MAY_IN>:4408` (Fluidd) → vào mục **Configuration**.
2. Sao lưu `printer.cfg` hiện tại (Download về máy tính), sau đó upload đè `klipper_config/printer.cfg` *(lưu ý giữ lại phần `#*# <--- SAVE_CONFIG --->` ở cuối file gốc của máy bạn nếu có)*.
3. Upload `klipper_config/auto_leveling.cfg` vào thư mục gốc `config/`.
4. Mở thư mục `Helper-Script/KAMP/` trong Configuration, upload đè 4 file:
   - `klipper_config/Adaptive_Meshing.cfg`
   - `klipper_config/KAMP_Settings.cfg`
   - `klipper_config/Line_Purge.cfg`
   - `klipper_config/Smart_Park.cfg`
5. Bấm **SAVE & RESTART** (hoặc `FIRMWARE_RESTART`).

#### Cách B: Dùng SSH / SCP từ máy tính
```bash
# 1. Sao lưu printer.cfg cũ trên máy in
ssh root@<IP_MAY_IN> "cp /usr/data/printer_data/config/printer.cfg /usr/data/printer_data/config/printer.cfg.bak"

# 2. Tải các file cấu hình Klipper & KAMP lên máy in
scp klipper_config/printer.cfg klipper_config/auto_leveling.cfg root@<IP_MAY_IN>:/usr/data/printer_data/config/
scp klipper_config/Adaptive_Meshing.cfg klipper_config/KAMP_Settings.cfg klipper_config/Line_Purge.cfg klipper_config/Smart_Park.cfg root@<IP_MAY_IN>:/usr/data/printer_data/config/Helper-Script/KAMP/

# 3. Khởi động lại dịch vụ Klipper
ssh root@<IP_MAY_IN> "/etc/init.d/S55klipper_service restart"
```

### Bước 4: Cấu hình Start G-code trong Slicer (OrcaSlicer / PrusaSlicer)
Dán dòng sau vào **Machine Start G-code** để kích hoạt Auto Adjust Z-Offset theo đúng loại nhựa:
```gcode
START_PRINT BED_TEMP=[bed_temperature_initial_layer_single] EXTRUDER_TEMP=[nozzle_temperature_initial_layer] FILAMENT=[filament_type]
```

### Bước 5 *(Tùy chọn)*: Cài đặt giao diện GuppyScreen ZBOLT
Chỉ thực hiện bước này nếu bạn đã cài GuppyScreen ở Bước 2 và muốn dùng bản ZBOLT:
```bash
# Trên máy in: sao lưu bản gốc và dừng GuppyScreen
ssh root@<IP_MAY_IN> "cp /usr/data/guppyscreen/guppyscreen /usr/data/guppyscreen/guppyscreen.bak && /etc/init.d/S99guppyscreen stop"

# Từ máy tính: tải binary ZBOLT lên máy in
scp release/guppyscreen root@<IP_MAY_IN>:/usr/data/guppyscreen/guppyscreen

# Trên máy in: cấp quyền thực thi và khởi động lại GuppyScreen
ssh root@<IP_MAY_IN> "chmod +x /usr/data/guppyscreen/guppyscreen && /etc/init.d/S99guppyscreen start"
```

---

## 📖 Hướng dẫn sử dụng nhanh

1. **Bambu-style Auto Z-Offset (`START_PRINT`):** Tự động lau đầu phun `140°C`, tắt quạt chống rung load cell, chạy `ACCURATE_G28` trước Bed Mesh, rồi nhận diện `PLA` / `PETG` / `TPU` / `ABS` (hoặc suy luận theo `BED_TEMP`) để cộng/trừ Z-offset chuẩn xác.
2. **Smooth Bed Mesh:** Tự động hạ tốc độ (`150 mm/s`) và gia tốc (`2000 mm/s²`) khi dò bàn để bảo vệ và tăng độ chính xác cho 4 cảm biến load cell HX711.
3. **Kết thúc / Hủy in nhanh (`END_PRINT` / `CANCEL_PRINT`):** Chỉ hạ bàn thêm `30mm` thay vì hạ kịch đáy.
4. *(Tùy chọn GuppyScreen)* **Display Resizer (`Settings -> Display`):** Kéo thanh trượt chỉnh `icon_scale` (`40%–100%`) và chọn `font_size` (`8/10/12/14 px`).
5. *(Tùy chọn GuppyScreen)* **Extruder Status & Fine-Tune:** Theo dõi trạng thái trực tiếp, khóa nút khi đang chạy, chỉnh Z-offset đến `0.001mm`, và chọn **Adaptive | Full | Skip** ngay trên màn hình Print.

---

## ☕ Ủng hộ tác giả (Donate / Ko-fi)

Nếu bộ cấu hình **Auto Z-Offset & Klipper Tuning (cùng GuppyScreen ZBOLT)** giúp chiếc **Ender 5 Max** của bạn in mượt hơn, chính xác hơn và tiết kiệm thời gian căn chỉnh mỗi ngày, bạn có thể mời mình một ly cà phê trên Ko-fi để tiếp thêm động lực nhé!

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/G6R32BQTDZ)

Mọi đóng góp, góp ý hoặc báo lỗi (Issue / Pull Request) đều rất được hoan nghênh! 🙌
