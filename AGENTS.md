# AGENTS.md

Repository-level guidance for AI coding agents working on this project.

## Project Context
- Project name: StocksView
- Hardware: ESP32-32E board with 2.8" ILI9341 TFT
- Main sketch path: `StocksView/StocksView.ino`
- Credentials file: `secrets.h` (local only, never commit secrets)
- Reference docs: `Documentation/`

## Source of Truth
- For all technical hardware details (board specs, interfaces, and pin mapping), use `Documentation/BOARD_SPECIFICATIONS.md`.
- Keep project purpose/goals in `Documentation/README.md`.

## Build and Upload
- Use Arduino CLI for compile/upload.
- Preferred target: `esp32:esp32:esp32`
- Detect current device port each time:
  - `arduino-cli board list`
- Compile:
  - `arduino-cli compile --fqbn esp32:esp32:esp32 "StocksView"`
- Upload:
  - `arduino-cli upload -p <PORT> --fqbn esp32:esp32:esp32 "StocksView"`

## Coding Rules
- Do not use string-format logs.
- Use primary constructors where possible (for C# files if any are introduced).
- Keep code simple and reliable on embedded hardware (avoid unnecessary allocations and blocking loops where practical).
- Prefer resilient network logic:
  - keep last known good values on request failures
  - use fallback sources where available
  - avoid hard-failing UI updates on partial API failures

## File and Naming Conventions
- Arduino sketch folder/file names must match (example: `StocksView/StocksView.ino`).
- Do not move the main sketch back to repository root as a differently named `.ino`.
- Keep secrets out of git:
  - `secrets.h` is local
  - `secrets.example.h` is the template to commit

## Git Safety
- Never commit API keys, WiFi credentials, or other secrets.
- Never commit build artifacts (respect `.gitignore`).
- Keep commits focused and descriptive.
