# OLED replay tool

Replays the actual V1.5 firmware UI on Windows: `build.cmd` compiles the real `Core/Src/app_light.c`, `Core/Src/app_settings.c`, Lumen and u8g2 into a native x64 DLL (`oled.dll`); `replay.py` then drives that DLL with a key-press and ADC timeline from a JSON scenario and renders PNG frames plus a state CSV.

This is the same code path as the device — no UI logic is re-implemented — but the host build does not model STM32 instruction timing, I²C latency, the real photocell curve or camera artifacts. Treat the output as a software simulation; measurements belong to real footage.

## Build the DLL (Windows x64)

Requirements: Visual Studio 2022 (x64). The paths in `build.cmd` expect this repository layout (`firmware/` two levels up). Rendering needs Python 3.10+ with Pillow.

Open an "x64 Native Tools Command Prompt" in `tools/oled-replay/` and run:

```cmd
build.cmd
```

## Render frames

Create a scenario JSON (see `example.json`), then:

```powershell
python -m pip install Pillow
python replay.py example.json out_frames
```

Scenario fields:

- `fps` — output frame rate, e.g. `30` or `"30000/1001"`; `duration_ms` — length in ms. The first frame is `000000.png`, frame *n* is at *n*/fps seconds.
- `keys` — rows of `[time_ms, "KEY1"|"KEY2"|"KEY3", duration_ms]`, physical presses including hold time; autorepeat events are generated internally.
- `adc` — rows of `[time_ms, raw_value]`, strictly increasing times starting at 0; range 0–4095, `-1` simulates a failed conversion. For a stable Darkness of *p* % use roughly `round(4095*p/100)`; the value is filtered, so calibrate transitions against the rendered frames.
- `tick_ms` — simulated control-loop period (default 16); `preroll_ms` — simulated time before frame 0, useful when the clip starts inside a menu. Use a fresh output directory for each run.

Output: PNG frames (black-background 128×64 grayscale, including invert and sleep-dim effects) and a state CSV with mode, lamp states, threshold, Darkness and power per frame. Lamp states are firmware commands; the physical DIP switches still override real lamps on hardware.

`EFFECTS.md` documents the on-screen menu structure and animations. The committed `preview.png` shows the main page rendered by this tool. The upstream firmware commit this tool mirrors is `7f83844`.
