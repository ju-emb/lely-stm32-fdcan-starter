# lely-stm32-fdcan-starter
> **Status — Work in Progress:** This repository, its companion workbench ([Open EDS Studio](https://github.com)), and the [device creation workflow](docs/WORKFLOW.md) are under active development and field testing. Interfaces, templates, and documentation may continue to evolve.

Portable, bare-metal starter workspace for running the **Lely CANopen (`lely-core`)** C stack on any STM32 microcontroller equipped with the **HAL_FDCAN** peripheral (STM32G0B1, STM32G4, STM32H5, STM32H7, STM32U5).

Designed to pair directly with **[Open EDS Studio](https://github.com)** for visual Electronic Data Sheet (`.eds`) design and static C Object Dictionary generation (`dcf2c`).

## Repository Structure

- `shared_lely/Library/lely-core/` — Upstream Lely CANopen C stack (included as a Git submodule).
- `shared_lely/include/` & `shared_lely/src/` — Board-independent `HAL_FDCAN` driver bridge (`lely_fdcan.h` / `lely_fdcan.c`) and bare-metal `config.h`.
- `cWS/DIO_4Ix4O_LelyCO/` — Reference STM32CubeIDE project configured for zero-warning compilation.

## Quickstart for Developers

### 1. Clone with Submodules
```bash
git clone --recurse-submodules https://github.com
```

### 2. Import into STM32CubeIDE
1. Open **STM32CubeIDE** and select a local workspace directory (e.g., `lely-stm32-fdcan-starter/cWS`).
2. Click **File → Import → General → Existing Projects into Workspace**.
3. Browse to `lely-stm32-fdcan-starter/cWS/DIO_4Ix4O_LelyCO` (leave *Copy projects into workspace* **unchecked**) and click **Finish**.
4. Press **Ctrl+B** to build (`0 errors, 0 warnings`).

### 3. Design & Update Your Object Dictionary
1. Open or create your device `.eds` in **Open EDS Studio**.
2. Export the static C Object Dictionary (`File → Export C Static Device (dcf2c)...`) into `Core/Src/`.
3. Pass the generated `co_sdev` struct to `Lely_CANopen_Init(&hfdcan1, &my_device_sdev, node_id)` and call `Lely_CANopen_Process()` in your main loop.

## Companion Workbench (EDS & Bus Design)

- **[Open EDS Studio](https://github.com)** — Visual CANopen Device Architect, 64-bit PDO Frame Mapper, and EDA Bus Schematic workbench used to design `.eds` files and generate the static `*_sdev.c` Object Dictionaries for this starter project.

## End-to-End Device Creation Workflow (docs/WORKFLOW.md) 
- Complete step-by-step guide for bringing up a new STM32 CANopen node from STM32CubeMX and dev_config_t through Open EDS Studio and live SocketCAN verification.

## Acknowledgments

- **[Lely CANopen (`lely-core`)](https://gitlab.com)** — Upstream open-source C/C++ CANopen protocol stack and `dcf2c` code generator.
- **[STMicroelectronics STM32Cube / HAL_FDCAN](https://st.com)** — Hardware abstraction layer enabling portable Bosch M_CAN operation across STM32 families.
- **AI-Assisted Development:** Architected, tested on physical STM32 CANopen hardware, and maintained by the project author, with code generation and refactoring assistance from Google's AI assistant.

## License

- The `shared_lely` bridge, starter configuration, and original example code in this repository are licensed under the **MIT License** (see `LICENSE`).
- Upstream `lely-core` (included as a Git submodule) is licensed under the **Apache-2.0 License**, and generated STM32Cube HAL/CMSIS files remain under STMicroelectronics' respective license terms.
