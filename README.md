# Ender 5 Max — GuppyScreen ZBOLT Edition

Phiên bản tùy biến **GuppyScreen** và **Klipper Macros** dành riêng cho **Creality Ender 5 Max (400×400, màn hình dọc 272×480)**, tối ưu hóa giao diện cảm ứng, bổ sung **Live Display Resizer**, trạng thái trực tiếp cho **Extruder / Fine-Tune**, chọn nhanh chế độ **Bed Mesh (Adaptive / Full / Skip)** và quy trình **Bambu-style Auto Z-Offset** theo vật liệu (PLA / PETG / TPU) & nhiệt độ bàn.

---

## 📸 Giao diện thực tế (Screenshots)

| Màn hình chính (Home) | Cài đặt (Settings) |
| :---: | :---: |
| ![Home](docs/zbolt_home.png) | ![Settings](docs/zbolt_settings.png) |

| Display Resizer | Home sau khi thu gọn Icon/Font |
| :---: | :---: |
| ![Display Resizer](docs/zbolt_display.png) | ![Home Resized](docs/zbolt_home_resized.png) |

---

## 🚀 Thành tựu & So sánh với bản Stock Creality / GuppyScreen gốc

| Tính năng | Stock Creality / GuppyScreen gốc | Bản ZBOLT Edition |
| :--- | :--- | :--- |
| **Bố cục màn hình dọc (272×480)** | Một số panel bị tràn viền, chữ chồng lấn, nút bấm quá to hoặc bị cắt | Thiết kế lại responsive cho `GUPPY_PORTRAIT` (272×480), tabview đặt dưới đáy, lưới 2 cột gọn gàng |
| **Kích thước Icon & Font** | Cố định cứng trong mã nguồn, muốn đổi phải biên dịch lại | **Live Display Resizer**: chỉnh tỷ lệ icon (`40%–100%`) và cỡ chữ (`8/10/12/14 px`) trực tiếp trên màn hình, xem trước (preview) tức thì và lưu vào `guppyconfig.json` |
| **Trạng thái Extruder** | Bấm Load/Unload/Extrude/Retract không biết máy đang gia nhiệt hay đang chạy | Hiển thị trạng thái trực tiếp (`Heating...`, `Extruding...`, `Retracting...`, `Loading...`, `Unloading...`, `Cooling...`) và khóa nút khi lệnh G-code đang thực thi để tránh bấm nhầm |
| **Tinh chỉnh Z-Offset (Fine-Tune)** | Hiển thị 2 số lẻ, không báo trạng thái gửi lệnh | Hiển thị **3 số thập phân (`0.000mm`)** cho Z-offset, **2 số thập phân (`0.00mm/s`)** cho Pressure Advance, kèm phản hồi `Ready` / `Z +0.01...` / `Z +0.01 OK` / `Failed!` |
| **Chọn chế độ Bed Mesh trước khi in** | Phải vào Mainsail/Fluidd bật tắt pin KAMP | Nút chọn trực tiếp **Adaptive \| Full \| Skip** ngay trên màn hình Print, đồng bộ hai chiều với Klipper `output_pin ADAPTIVE_BED_MESH` và `FULL_BED_MESH` |
| **Độ mượt & độ chính xác Bed Mesh** | `speed: 350`, gia tốc cao gây rung load cell `[prtouch_v2]` | Giảm `speed: 150` trong `printer.cfg` và giới hạn tạm `ACCEL=2000 ACCEL_TO_DECEL=1000` khi KAMP probe, rồi tự động khôi phục sau khi đo xong |
| **Auto Z-Offset kiểu Bambu Lab** | Z-offset cố định thủ công, dễ bị cào bàn hoặc hở lớp đầu khi đổi PLA/PETG | Quy trình `START_PRINT` tự động: lau đầu phun 140°C ở mép trái, tắt toàn bộ quạt chống rung load cell, Adaptive/Full Mesh + re-home Z, tự bù Z-offset theo **PLA / PETG / TPU + loại plate + nhiệt độ bàn** |

---

## 🛠️ Chi tiết các thay đổi đã thực hiện

### 1. GuppyScreen (`src_patch/` & `release/guppyscreen`)
- **Thêm `DisplayPanel` (`src/display_panel.h`, `src/display_panel.cpp`):**
  - Thanh trượt & nút `+/-` điều chỉnh `icon_scale` từ `40%` đến `100%` (mặc định `72%` cho ZBOLT, cấu hình hiện tại `60%`).
  - Bộ chọn cỡ chữ `8 / 10 / 12 / 14 px` (mặc định `10 px`).
  - Khung xem trước trực tiếp (live preview) và lưu cấu hình vào `/icon_scale`, `/font_size` trong `guppyconfig.json`.
- **Cải tiến hiển thị & phản hồi UI:**
  - `button_container.cpp`, `sensor_container.cpp`, `image_label.cpp`: Chuyển sang `lv_img` + đăng ký zoom icon động qua `DisplayPanel::register_icon`.
  - `main_panel.cpp`, `setting_panel.cpp`, `homing_panel.cpp`, `printertune_panel.cpp`, `print_status_panel.cpp`, `file_panel.cpp`, `numpad.cpp`, `selector.cpp`: Tối ưu bố cục `GUPPY_PORTRAIT` (`272×480` trong `lv_drv_conf.h`) và `Makefile` với target `GUPPY_PORTRAIT` (`ASSET_DIR=material_46`).
  - `extruder_panel.cpp`: Thêm `status_label`, `run_action()`, `update_status_label()` hiển thị tiến trình gia nhiệt/đùn/rút nhựa và khóa nút khi đang chạy.
  - `finetune_panel.cpp`: Thêm `status_label`, `send_tuned_gcode()` báo kết quả tức thì và định dạng Z-offset 3 chữ số thập phân.
  - `print_panel.cpp`: Thêm `lv_btnmatrix` (`Adaptive | Full | Skip`) đồng bộ với `ADAPTIVE_BED_MESH` / `FULL_BED_MESH`.
  - `bedmesh_panel.cpp`: Thêm cờ `is_calibrating` khóa nút khi đang calibrate và kiểm tra đủ `xyz` homed trước khi bỏ qua `G28 X Y Z`.

### 2. Cấu hình Klipper (`klipper_config/`)
- `klipper_config/printer_bed_mesh_snippet.cfg`: Đặt `speed: 150` cho `[bed_mesh]` (với `probe_count: 8,8`, `algorithm: bicubic`, `bicubic_tension: 1`, `fade_start: 3.0`, `fade_end: 10`).
- `klipper_config/Adaptive_Meshing.cfg`: Bọc macro `_BED_MESH_CALIBRATE` bằng `SET_VELOCITY_LIMIT ACCEL=2000 ACCEL_TO_DECEL=1000` để đầu dò di chuyển êm ái, sau đó tự động khôi phục `max_accel` / `max_accel_to_decel` ban đầu.
- `klipper_config/auto_leveling.cfg`: Bộ macro hoàn chỉnh gồm `CLEAN_NOZZLE`, `AUTO_BED_LEVEL`, `AUTO_Z_OFFSET`, `RESET_Z_OFFSET`, `PRINT_START` / `START_PRINT`, `END_PRINT` và `CANCEL_PRINT` (hạ bàn an toàn 30mm thay vì hạ kịch đáy).

---

## 📦 Cấu trúc thư mục

```text
ender5-max-guppy-zbolt/
├── release/
│   └── guppyscreen                     # Binary MIPS đã build sẵn (5.89 MB)
├── klipper_config/
│   ├── auto_leveling.cfg               # Macro Bambu-style START_PRINT, Auto Z-Offset, Clean Nozzle
│   ├── Adaptive_Meshing.cfg            # KAMP Adaptive Meshing giới hạn gia tốc êm ái
│   └── printer_bed_mesh_snippet.cfg    # Đoạn cấu hình [bed_mesh] cho printer.cfg
├── src_patch/
│   ├── guppyscreen_zbolt.patch         # Git diff toàn bộ thay đổi trên GuppyScreen
│   ├── display_panel.h                 # Header của DisplayPanel mới
│   └── display_panel.cpp               # Source của DisplayPanel mới
├── docs/
│   ├── zbolt_home.png
│   ├── zbolt_settings.png
│   ├── zbolt_display.png
│   └── zbolt_home_resized.png
└── README.md
```

---

## 🔧 Hướng dẫn cài đặt (Installation)

> **Lưu ý:** Hãy sao lưu (backup) file gốc trước khi ghi đè.

### Bước 1: Cài đặt binary GuppyScreen lên máy in
Kết nối SSH vào máy in (ví dụ `root@192.168.10.79`) và chép file `release/guppyscreen`:

```bash
# Trên máy in: sao lưu bản cũ và dừng guppyscreen
cp /usr/data/guppyscreen/guppyscreen /usr/data/guppyscreen/guppyscreen.bak
/etc/init.d/S99guppyscreen stop

# Từ máy tính: tải binary mới lên máy in
scp release/guppyscreen root@<IP_MAY_IN>:/usr/data/guppyscreen/guppyscreen

# Trên máy in: cấp quyền thực thi và khởi động lại
chmod +x /usr/data/guppyscreen/guppyscreen
/etc/init.d/S99guppyscreen start
```

*(Tùy chọn)* Trong `/usr/data/guppyscreen/guppyconfig.json`, bạn có thể thiết lập sẵn:
```json
{
  "display_rotate": 2,
  "font_size": 10,
  "icon_scale": 60
}
```

### Bước 2: Cập nhật cấu hình Klipper
1. Chép `klipper_config/auto_leveling.cfg` vào `/usr/data/printer_data/config/auto_leveling.cfg` (và đảm bảo `printer.cfg` có `[include auto_leveling.cfg]`).
2. Chép `klipper_config/Adaptive_Meshing.cfg` vào `/usr/data/printer_data/config/Helper-Script/KAMP/Adaptive_Meshing.cfg`.
3. Mở `/usr/data/printer_data/config/printer.cfg`, cập nhật mục `[bed_mesh]` theo `klipper_config/printer_bed_mesh_snippet.cfg` (chú ý `speed: 150`).
4. Khởi động lại Klipper (`FIRMWARE_RESTART`).

### Bước 3: Cấu hình Start G-code trong Slicer (OrcaSlicer / PrusaSlicer)
Truyền đủ tham số vào `START_PRINT` để kích hoạt Auto Z-Offset theo vật liệu:
```gcode
START_PRINT BED_TEMP=[bed_temperature_initial_layer_single] EXTRUDER_TEMP=[nozzle_temperature_initial_layer] FILAMENT=[filament_type]
```

---

## 📖 Hướng dẫn sử dụng nhanh

1. **Display Resizer (`Settings -> Display`):**
   - Kéo thanh trượt hoặc bấm `-` / `+` để chỉnh kích thước icon (`40%–100%`).
   - Chọn cỡ chữ (`8`, `10`, `12`, `14 px`). Thay đổi hiển thị ngay lập tức và tự lưu.
2. **Extruder Status (`Extrude`):**
   - Bấm `Load` / `Unload` / `Extrude` / `Retract` và theo dõi dòng trạng thái ngay trên panel; các nút tự khóa trong lúc chạy để tránh xung đột lệnh.
3. **Fine-Tune Z-Offset (`Tune`):**
   - Điều chỉnh Z-offset chính xác đến `0.001mm` khi in lớp đầu tiên; dòng trạng thái xác nhận ngay khi Klipper nhận lệnh (`Z +0.01 OK`).
4. **Chọn Bed Mesh trước khi in (`Print`):**
   - Chọn `Adaptive` (đo đúng vùng vật thể cần in — nhanh nhất), `Full` (đo toàn bàn 8×8) hoặc `Skip` (dùng profile `default` đã lưu).
5. **Bambu-style Auto Z-Offset (`START_PRINT`):**
   - Tự động nhận diện `PLA`, `PETG`, `TPU` (hoặc suy luận theo `BED_TEMP` nếu không truyền `FILAMENT`), cộng/trừ bù trừ cho Smooth PEI (`+0.030mm`), PETG (`+0.025mm`), TPU (`+0.020mm`) và bàn nhiệt độ cao >89°C (`-0.030mm`).
6. **Smooth Bed Mesh:**
   - Khi chạy `BED_MESH_CALIBRATE`, đầu dò tự động hạ tốc độ (`150 mm/s`) và gia tốc (`2000 mm/s²`), giúp cảm biến load cell đo ổn định và chính xác hơn.

---

## ☕ Ủng hộ tác giả (Buy Me a Coffee)

Nếu dự án này giúp chiếc **Ender 5 Max** của bạn in mượt hơn, màn hình dễ nhìn hơn và tiết kiệm thời gian căn chỉnh mỗi ngày, bạn có thể mời mình một ly cà phê để tiếp thêm động lực phát triển các bản cập nhật tiếp theo nhé!

👉 **[Buy Me a Coffee — Link ủng hộ tại đây](https://buymeacoffee.com/YOUR_USERNAME_HERE)** *(tác giả vui lòng thay link của mình vào đây)*

Mọi đóng góp, góp ý hoặc báo lỗi (Issue / Pull Request) đều rất được hoan nghênh! 🙌
