# hardware/ex3-waveshare-nano

## Invariants & contracts

### [docseed-4df040c4] [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) unchanged (`app0`/`app1` `6 MB` each).
`invariant · kind: semantic · anchors: hardware/ex3-waveshare-nano/partitions.csv · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

## Ruled out, failure signatures and gotchas

### [seed-6ea6a7ad] Initial build failed with missing `EncoderConfig.h` when including `#include "EncoderConfig.h"` verbatim from the work order instruction. Resolved by including `"EncoderModule/EncoderConfig.h"` consistent with CrowPanel and native board headers.
`ruled-out · kind: episodic · anchors: platformio.ini, hardware/ex3-waveshare-nano/board.h, src/echenon/SignalLogger.cpp, src/main.cpp`

## Decisions

### [seed-23c800b6] Used `#include "EncoderModule/EncoderConfig.h"` in `board.h` because `EncoderConfig.h` is located within `framework/modules/EncoderModule/` rather than the top-level include path.
`decision · kind: episodic · anchors: platformio.ini, hardware/ex3-waveshare-nano/board.h, src/echenon/SignalLogger.cpp, src/main.cpp`

### [seed-4d09f62f] In `SignalLogger.cpp`, defined `adc_channels` at file scope so both `begin()` (for DMA pattern setup) and `tick()` (for `_currentRow` reset) cleanly share the exact channel scan map.
`decision · kind: episodic · anchors: platformio.ini, hardware/ex3-waveshare-nano/board.h, src/echenon/SignalLogger.cpp, src/main.cpp`

### [seed-c36b2296] `platformio.ini` native target: Set `-DBOARD_HEADER=\"hardware/native/board.h\"` per SPEC §12.2 to resolve native board headers cleanly.
`decision · kind: episodic · anchors: platformio.ini, hardware/ex3-waveshare-nano/board.h, hardware/ex3-waveshare-nano/partitions.csv, hardware/ex3-waveshare-nano/sdkconfig.defaults, sdkconfig.defaults, src/main.cpp, src/echenon/EchenonModule.h, src/echenon/EchenonModule.cpp, CMakeLists.txt, .gitignore`

### [seed-d04dbb3d] Partition table: Used partition name `storage` for LittleFS (2.75 MB) and `config` (1 MB) to match `framework/modules/Application/Application.cpp:143` (`LittleFS.begin(true, "/littlefs", 10, "storage")`).
`decision · kind: episodic · anchors: platformio.ini, hardware/ex3-waveshare-nano/board.h, hardware/ex3-waveshare-nano/partitions.csv, hardware/ex3-waveshare-nano/sdkconfig.defaults, sdkconfig.defaults, src/main.cpp, src/echenon/EchenonModule.h, src/echenon/EchenonModule.cpp, CMakeLists.txt, .gitignore`
