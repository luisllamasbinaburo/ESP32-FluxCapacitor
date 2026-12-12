# ESP32-FluxCapacitor

A pocket flux capacitor for the M5StickC Plus. Shake the device to send three pulses down the glass tubes and watch the speedometer climb to 88 mph.

<p align="center"><img src="docs/images/demo.gif" width="275" alt="Portrait M5StickC Plus with three bright pulses travelling towards the centre of a Y and a red speedometer showing 88 mph"></p>

![ESP32](https://img.shields.io/badge/platform-ESP32-blue)
![M5StickC Plus](https://img.shields.io/badge/device-M5StickC%20Plus-orange)
![Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![License](https://img.shields.io/badge/license-Apache--2.0-blue)

## Controls

| Input | Action |
|---|---|
| Button A or a quick shake | Start the sequence while idle |
| Button B | Switch between AUTO and MAN |

AUTO runs an eight-second loop. MAN lets the current run finish and then waits for a shake or button A. The red seven-segment display shows simulated speed. The accelerometer only triggers the animation.

| Idle | Acceleration | 88 mph |
|---|---|---|
| ![Idle](docs/images/capacitor.png) | ![Pulse](docs/images/pulse.png) | ![Jump](docs/images/jump.png) |

## How it works

The ESP32 draws the metal housing, rubber gasket, glass tubes, ceramic mounts, red boots, yellow leads and warning plates at startup. The scene uses a 135 × 240 RGB565 background and a separate 8-bit light map. Each frame updates the display and adds light along the three arms. A shared phase keeps the pulses together as they accelerate from one to four cycles per second.

After two seconds at idle the speed climbs for 3.6 seconds. A rising tone accompanies the ramp. At 88 mph the three arms light up together for 700 ms and a blue-white glow expands across the glass. The display returns to zero over 1.7 seconds.

The two maps use 97,200 bytes. Two eight-row DMA strips add 4,320 bytes on the StickC Plus or 5,760 bytes on the Core2. The sketch reports memory usage and frame timing over serial at 115200 baud.

## Hardware and setup

| Board | Portrait output |
|---|---|
| M5StickC Plus | Native 135 × 240 |
| M5Stack Core2 | 180 × 320 centred on 240 × 320 |

1. Install the M5Stack board package in Arduino IDE and select your board.
2. Install [M5Unified](https://github.com/m5stack/M5Unified) and [M5GFX](https://github.com/m5stack/M5GFX), both version 0.3.1.
3. Open [FluxCapacitor.ino](FluxCapacitor/FluxCapacitor.ino), select the serial port and upload.

These Arduino CLI commands use local library copies in a fresh checkout with m5stack:esp32 2.0.8 installed.

~~~sh
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5GFX.git build/M5GFX
git clone --depth 1 -b 0.3.1 https://github.com/m5stack/M5Unified.git build/M5Unified
arduino-cli compile --fqbn m5stack:esp32:stickc_plus --library build/M5GFX --library build/M5Unified FluxCapacitor
arduino-cli compile --fqbn m5stack:esp32:core2 --library build/M5GFX --library build/M5Unified FluxCapacitor
~~~

Physical display timing, shake sensitivity and audio still need testing on a device.

## Configuration

Edit [Config.h](FluxCapacitor/Config.h) and rebuild.

| Setting | Default | Effect |
|---|---|---|
| AutoStart | true | Start in automatic mode |
| ShakeG | 2.0 | Acceleration threshold in g |
| IdleMs, RampMs, JumpMs, CoolMs | 2000, 3600, 700, 1700 | Phase durations in milliseconds |
| SoundEnabled, SoundVolume | true, 96 | Buzzer or speaker |
| Brightness | 200 | Backlight level |
| MinFrameMs | 25 | Limit refresh to 40 FPS |

## Desktop simulator

The [simulator](tools/simulator/README.md) runs the same C++ renderer as the sketch. With CMake, a C++17 compiler and ImageMagick 7 on PATH, run the following in PowerShell.

~~~powershell
./tools/simulator/make_images.ps1
ctest --test-dir build -C Release --output-on-failure
~~~

~~~text
FluxCapacitor/
├── FluxCapacitor.ino    Display, DMA, buttons, accelerometer and serial output
├── Config.h             Shared settings
├── Capacitor.h / .cpp   Scene, animation, shake detection and speedometer
└── CapacitorSound.h     Device audio
tools/simulator/         Desktop renderer and image export
tests/                   CTest checks
docs/images/             Generated GIF and PNGs
~~~

## License

[Apache License 2.0](LICENSE). Based on the display and simulator code from [ESP32-EnterpriseD](https://github.com/luisllamasbinaburo/ESP32-EnterpriseD) and [ESP32-DrStrangePortal](https://github.com/luisllamasbinaburo/ESP32-DrStrangePortal) by [Luis Llamas](https://www.luisllamas.es).

Unofficial Back to the Future fan project. All graphics are drawn in code.
