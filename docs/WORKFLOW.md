# End-to-End CANopen Device Creation Workflow

This guide documents the standardized workflow for bringing up a new STM32 CANopen node—from bare PCB bench testing to live CAN bus integration—using **`lely-stm32-fdcan-starter`** and **[Open EDS Studio](https://github.com/ju-emb/open-eds-studio)**.

Throughout this guide, **`cWS/DIO_4Ix4O_LelyCO`** serves as the clean starter template tracked in Git, while a real-world **`8In10Out`** I/O module (`cWS/DIO_8Ix10O_LelyCO`, git-ignored as a local workspace project) is used as the step-by-step adaptation example.

---

## Architecture Overview

To avoid fighting CAN bus bitrates, NMT state transitions, and hardware bring-up simultaneously, firmware development is split into three decoupled layers:

1. **Hardware & Application Model (`dev_config_t`):** All non-volatile settings (`nvm`) and live process variables (`io`) live inside a single C struct. Hardware drivers (`io.c`, `ZD24C08A_EEPROM.c`, UART CLI) interact **only** with `dev_config_t` and never touch CAN frames.
2. **Object Dictionary (`sdev_<device>.c` / `.h`):** Generated visually from an `.eds` file in **Open EDS Studio** (`dcf2c`), exporting `extern const struct co_sdev sdev_<device>;`.
3. **Shared Core + Thin Board Glue (`lely_node.c` + `canopen_app.c`):**
   * **`shared_lely/src/lely_node.c`** handles all generic CANopen node lifecycle tasks (`0x1018` identity sync, `0x1017` heartbeat timer startup, `0x1010:01` `"save"`, `0x1011:01` `"load"`, and `co_nmt_set_st_ind` bus-fault tracking).
   * **`Core/Src/canopen_app.c`** (~75 lines) maps only your specific board's `0x6000+` application registers and PDO events.

---

## Phase 1: Project Setup & Bench Hardware Bring-Up

### 1. Create a New STM32CubeIDE Project in `cWS/`
1. Open **STM32CubeIDE** with the workspace pointed at `lely-stm32-fdcan-starter/cWS`.
2. Create a new project inside `cWS/` (e.g., `cWS/DIO_8Ix10O_LelyCO`—automatically ignored by `.gitignore`), generate the base code via **STM32CubeMX** (with `FDCAN1` enabled in Classic CAN mode), and import it into STM32CubeIDE.
3. **Link `shared_lely/` as a Linked Folder:**
   * Right-click the project → **New → Folder → Advanced >>** → check **Link to alternate location** → enter `${PARENT-2-PROJECT_LOC}/shared_lely`.
4. **Exclude Non-Embedded `lely-core` Folders:**
   * In Project Explorer, exclude `python`, `test`, `tools`, `doc`, `m4`, `pkgconfig`, and everything under `src/` except **`src/util`**, **`src/can`**, and **`src/co`**.
   * Under **Properties → C/C++ General → Paths and Symbols → Source Location**, add a filter excluding `**/.clang-format*`.
5. **Configure Compiler Includes & Defines:**
   * **Include paths (`-I`):**
     * `"${workspace_loc:/${ProjName}/shared_lely/include}"`
     * `"${workspace_loc:/${ProjName}/shared_lely/Library/lely-core/include}"`
   * **Preprocessor symbols (`-D`):** Add `__NEWLIB__=1` and `HAVE_CONFIG_H=1`.

### 2. Align `version.h` with CANopen Identity (`0x1018`)
Define device identity macros in `Core/Inc/version.h` so your UART boot banner and CANopen Object `0x1018` stay synchronized automatically:

| `version.h` Macro | CANopen OD Entry | Example (`8In10Out`) | Purpose |
| :--- | :--- | :--- | :--- |
| `FW_DEVICE_NAME` | `0x1008:00` / EDS `ProductName` | `"8In10Out"` | Human-readable device name |
| `CO_VENDOR_ID` | `0x1018:01` (`Vendor-ID`) | `0x00000000UL` | Registered CiA Vendor ID |
| `CO_PRODUCT_CODE` | `0x1018:02` (`Product Code`) | `0x00000810UL` | Unique board hardware code |
| `CO_REVISION_NUMBER` | `0x1018:03` (`Revision Number`) | `(MAJOR << 16) \| MINOR` | Firmware major/minor revision |
| `Version_GetSerialNumber()` | `0x1018:04` (`Serial Number`) | `HAL_GetUIDw0() ^ ...` | Unique per-MCU 32-bit serial |

### 3. Build & Verify `dev_config_t` on the Workbench
1. Copy `version.h/c`, `device_config.h/c`, `io.h/c`, and `ZD24C08A_EEPROM.h/c` from `cWS/DIO_4Ix4O_LelyCO` and adapt `dev_config_t` (`dev_nvm_t` for CRC16-protected EEPROM settings + `dev_io_t` for live process data).
2. Verify all GPIO inputs, outputs, polarity inversion, and EEPROM save/load (`read_config` / `write_config` / `resetDeviceConfig`) via your UART CLI before connecting CANopen.

---

## Phase 2: Design the `.eds` & Export C Code in Open EDS Studio

1. **Synthesize Base Objects in `1. Symbol Architect`:**
   * Select **Target CiA Profile** (`CiA 401 - Generic I/O Module`) and enter **Device Name** (`8In10Out`).
   * Drag required objects onto the chip package (`0x1010`, `0x1011`, `0x1017`, `0x6000`, `0x6002`, `0x6200`, `0x6202`, `0x6206`, `0x6207`) and click **Load Device into Editor**.
2. **Add Extra Banks in `6. Object Dictionary` (e.g., Outputs `DO8..DO9`):**
   * Select `0x6200` and click **+ Add SubIndex** (automatically updates SubIndex `00` to `2`).
   * Select `0x6200:02`, rename to `Digital Outputs Bank 2`, check **Allow PDO Mapping** (`PDOMapping=1`), and click **Apply Changes**.
   * Repeat `+ Add SubIndex` for `0x6202` (Polarity), `0x6206` (Fault Mode), and `0x6207` (Fault Value), leaving **Allow PDO Mapping unchecked** on those SDO configuration objects.
3. **Align `5. Device Info` with `version.h`:**
   * Set **Product Name**, **Vendor-ID**, **Product Code**, **Revision Number**, and supported baudrates (`500 kbps`) to match `Core/Inc/version.h`.
4. **Verify `4. PDO Frame Map`:**
   * **TPDO1 (`$NODEID+0x180`, Transmission Type `254`):** Maps `0x6000:01` (Byte 0, 8 bits).
   * **RPDO1 (`$NODEID+0x200`, Transmission Type `254`):** Maps `0x6200:01` (Byte 0) + `0x6200:02` (Byte 1, 16 bits total).
5. **Save & Export:**
   * Confirm the bottom validation bar shows **`0 errors`**.
   * Save the `.eds` and register it in **Tools → SQL Product Catalog (`Ctrl+K`)**.
   * Click **File → Export C Static Device (dcf2c)...** to generate **`sdev_8In10Out.h`** and **`sdev_8In10Out.c`** (move `.h` to `Core/Inc/` and `.c` to `Core/Src/`).

---

## Phase 3: Connect Thin Board Glue (`canopen_app.c` / `.h`)

Include `"sdev_<device>.h"` and `"canopen_app.h"` in `Core/Inc/main.h`, copy `canopen_app.c` from `cWS/DIO_4Ix4O_LelyCO/Core/Src/canopen_app.c`, and adapt only the board-specific section:

* **`CanopenApp_Init()`:** Populates `lely_node_cfg_t` with your `version.h` identity macros, `c->nvm.node_id`, `c->nvm.heartbeat_ms`, and NVM/bus-fault callbacks (`OnSaveNvm`, `OnLoadDefaults`, `OnBusFaultChanged`), calls `Lely_Node_Init()`, syncs initial `0x6000+` values via `Lely_Node_SetU8()`, and hooks SDO write listeners via `Lely_Node_HookSdoU8()`.
* **`CanopenApp_Process()`:** Calls `Lely_Node_Process()`, updates `0x6000:01` + calls **`Lely_Node_TriggerTpdo(0x6000U, 1U)`** whenever digital inputs change, and reads `Lely_Node_GetU8(0x6200U, ...)` to update physical outputs.

---

## Phase 4: Live CAN Bus Verification (`SocketCAN`)

With `candump can0` running on a Linux host at `500 kbps` (shown for Node-ID `10` = `0x0A`):

```bash
# 1. Power-cycle board -> expect Boot-Up (70A 00), initial TPDO1 (18A 00), and 1s Heartbeat (70A 05)

# 2. Drive outputs DO0, DO2, DO4, DO6, DO8 via RPDO1 (0x200 + NodeID)
cansend can0 20A#5501

# 3. Toggle physical inputs -> expect immediate TPDO1 frames (18A <byte0>)

# 4. Write inverted input polarity (0x6002:01 = 0xFF) -> expect SDO ACK (58A 60...) & 18A FF
cansend can0 60A#2F026001FF000000

# 5. Persist configuration to EEPROM (0x1010:01 = "save") -> verify persistence across power cycle
cansend can0 60A#2310100173617665

# 6. Restore factory defaults (0x1011:01 = "load")
cansend can0 60A#231110016C6F6164
```
