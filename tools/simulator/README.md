# Flux capacitor simulator

Run from the root with CMake 3.16 or later and a C++17 compiler.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/tools/simulator/capacitor_sim tools/simulator/frames
~~~

On Visual Studio use build/tools/simulator/Release/capacitor_sim.exe. For MinGW on Windows add -G "MinGW Makefiles" to the configure command.

The optional directory argument selects the destination. The simulator writes 160 numbered PPM frames at 50 ms intervals and four named stills. Files with matching names are overwritten. It renders a full automatic cycle with the default settings. The desktop program does not emulate speaker output or physical sensors.

On Windows, run ./tools/simulator/make_images.ps1 in PowerShell with ImageMagick 7 on PATH to generate the GIF and PNGs in docs/images.

The tests cover shake detection and rearming, automatic and manual modes, phase boundaries, simulated speed, consistent timing, byte order, partial strips, buffer guards and both output sizes. Timing expectations use the default Config.h settings.
