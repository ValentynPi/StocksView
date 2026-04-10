# Board Specifications: 2.8" ESP32-32E Display Module

This file consolidates board specifications for the ESP32-32E 2.8" display module (E32R28T / E32N28T family) into a text format for easier use by agents and developers.

## Module Overview
- Main module: `ESP32-32E` (ESP32-WROOM-32E class)
- Display size: `2.8 inch`
- Display resolution: `240 x 320`
- LCD driver IC: `ILI9341`
- Touch: `Resistive` (XPT2046 controller, on touch variant)
- Connectivity: `WiFi 2.4 GHz`, `Bluetooth`
- Expansion: `MicroSD`, SPI/I2C/UART exposed pins, speaker, battery connector

## ESP32 Parameters
- CPU: `ESP32-D0WD-V3`, dual-core Xtensa LX6
- Max frequency: `240 MHz`
- Memory: `448 KB ROM + 520 KB SRAM + 16 KB RTC SRAM + 4 MB external QSPI Flash`
- Wireless: `2.4 GHz 802.11 b/g/n`, Bluetooth `v4.2 BR/EDR + BLE`
- Operating voltage: `3.0V to 3.6V`

## LCD Parameters
- Panel type: `TN TFT`
- Resolution: `240xRGBx320`
- Active area: `43.20 mm x 57.60 mm`
- Color depth: up to `262K (RGB666)`; common `65K (RGB565)`
- Interface: `4-wire SPI` (connected to ESP32)
- Pixel pitch: `0.153 mm x 0.153 mm`
- View angle: `12 o'clock`
- Typical brightness: `260 cd/m2`
- Backlight: `4x white LED`
- Operating temp: `-10C to 50C`
- Storage temp: `-20C to 60C`

## Touch Screen Parameters (touch model)
- Type: `Resistive touch`
- Resolution: `240 x 320`
- Driver IC: `XPT2046`
- Visual area: `45.20 mm x 59.45 mm`
- Interface: `SPI`
- Material: `ITO film + ITO glass`
- Operating temp: `-10C to 60C`
- Storage temp: `-20C to 70C`

## Mechanical Dimensions
- LCD outline: `50.00 +/-0.2 mm (W) x 69.20 +/-0.2 mm (H) x 2.3 +/-0.1 mm (D)`
- Touch outline: `49.60 +/-0.2 mm (W) x 68.80 +/-0.2 mm (H) x 1.20 mm (D)`
- Module size (touch): `50.00 mm x 86.00 mm x 5.60 mm`
- Module size (no touch): `50.00 mm x 86.00 mm x 4.40 mm`

## Battery / Charging
- Charging input voltage range: `4.2V to 6.5V` (typical `5V`)
- Module charging current (actual): about `290 mA` (max listed `500 mA`)
- Charge saturation voltage: `4.24V`
- Rechargeable battery type: `3.7V LiPo`

## Electrical Characteristics
- Working voltage (module input): `5.0V` (Type-C)
- Backlight current: about `75 mA`
- Display-only power: about `0.65W`

## Product Variants
- With touch: `E32R28T`
- Without touch: `E32N28T`
- Typical package weights:
  - E32R28T: about `90g`
  - E32N28T: about `80g`

## Interface Summary
- Type-C: power + program download
- BOOT key: enters download mode when held during reset/power sequence
- RESET key: resets ESP32 and LCD (shared EN)
- MicroSD slot: storage expansion
- RGB LED: 3 controllable channels
- UART header: serial debug/download
- Battery header: 3.7V battery input/charge
- Speaker header: audio output
- I2C/SPI expansion headers available

## Onboard Pin Assignment (ESP32)

### LCD (ILI9341)
- `TFT_CS` -> `IO15`
- `TFT_RS/DC` -> `IO2`
- `TFT_SCK` -> `IO14`
- `TFT_MOSI` -> `IO13`
- `TFT_MISO` -> `IO12`
- `TFT_RST` -> `EN` (shared reset)
- `TFT_BL` -> `IO21` (HIGH = backlight ON)

### Resistive Touch (XPT2046)
- `TP_SCK` -> `IO25`
- `TP_DIN` -> `IO32`
- `TP_DOUT` -> `IO39`
- `TP_CS` -> `IO33`
- `TP_IRQ` -> `IO36`

### RGB LED (common anode, LOW = ON)
- Red -> `IO22`
- Green -> `IO16`
- Blue -> `IO17`

### MicroSD (SPI)
- `SD_CS` -> `IO5`
- `SD_MOSI` -> `IO23`
- `SD_SCK` -> `IO18`
- `SD_MISO` -> `IO19`

### Audio
- `Audio_ENABLE` -> `IO4` (LOW enable, HIGH disable)
- `Audio_DAC` -> `IO26`

### Buttons / Control
- `BOOT_KEY` -> `IO0`
- `RESET_KEY` -> `EN`

### UART
- `RX0` -> `IO3`
- `TX0` -> `IO1`

### Battery ADC
- `BAT_ADC` -> `IO34` (input)

### SPI Peripheral Header
- `CS` -> `IO27`
- `SCK` -> `IO18`
- `MISO` -> `IO19`
- `MOSI` -> `IO23`

### Extra Input-Only Pin
- `IO35` (input-only, NC in module mapping table)

## Notes for This Repository
- Current display pin setup in this project aligns with:
  - `CS=15`, `DC=2`, `SCLK=14`, `MOSI=13`, `MISO=12`, `RST=-1 (EN shared)`, `BL=21`.
