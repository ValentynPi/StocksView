# AI Agent Upload Guide (ESP32-32E 2.8" ILI9341)

## Target Hardware
- Board family: ESP32-32E module (LCDWiki E32R28T/E32N28T style board)
- MCU target in Arduino CLI: `esp32:esp32:esp32`
- Typical USB serial port: `COMx` (auto-detect each run)
- TFT driver IC: `ILI9341`

## Required TFT Pin Mapping (must match library setup)
Use these TFT pins in `TFT_eSPI` `User_Setup.h`:
- `TFT_CS = 15`
- `TFT_DC = 2`
- `TFT_SCLK = 14`
- `TFT_MOSI = 13`
- `TFT_MISO = 12`
- `TFT_RST = -1` (shared with ESP32 EN/reset)
- `TFT_BL = 21`
- `TFT_BACKLIGHT_ON = HIGH`

## One-Time Environment Setup
```powershell
arduino-cli core update-index --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core install esp32:esp32 --additional-urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli lib install TFT_eSPI
```

## Verify Board Connection
```powershell
arduino-cli board list
```
Pick the active serial port (example: `COM4`).

## Compile and Upload (example sketch: tftClock)
From repository root:
```powershell
arduino-cli compile --fqbn esp32:esp32:esp32 "tftClock"
arduino-cli upload -p COM4 --fqbn esp32:esp32:esp32 "tftClock"
```

## Standard Agent Flow
1. Run `arduino-cli board list`.
2. Extract port (e.g. `COM4`).
3. Compile with `--fqbn esp32:esp32:esp32`.
4. Upload with `-p <port>`.
5. If upload fails, rerun `board list` and retry with the current port.

## Optional Runtime Check
```powershell
arduino-cli monitor -p COM4 -c baudrate=115200
```
