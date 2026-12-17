# lely-stm32-fdcan-starter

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

## License
- The `shared_lely` bridge and starter configuration are released under the **Apache-2.0 License** (matching upstream `lely-core`).
