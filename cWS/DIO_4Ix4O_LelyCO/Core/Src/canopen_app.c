/*
 * canopen_app.c
 *
 *  Created on: Dec 14, 2026
 *      Author: jgnoss
 */

#include "main.h"

static uint8_t s_last_tx_di = 0xFFU;
static uint8_t s_last_rx_do = 0xFFU;

/* --- Board-Specific Object Mapping (DIO_4Ix4O) --- */

static void SyncBoardParamsToOd(dev_config_t *c)
{
    Lely_Node_SetU8(0x6002U, 1U, c->nvm.polarity_in);
    Lely_Node_SetU8(0x6202U, 1U, c->nvm.polarity_out);
    Lely_Node_SetU8(0x6206U, 1U, c->nvm.fault_mode_out);
    Lely_Node_SetU8(0x6207U, 1U, c->nvm.fault_val_out);
}

static void OnBoardSdoWrite(uint16_t idx, uint8_t subidx, uint8_t val, void *ctx)
{
    dev_config_t *c = (dev_config_t *)ctx;
    if (!c || subidx != 1U) {
        return;
    }

    if (idx == 0x6002U) {
        c->nvm.polarity_in = val;
    } else if (idx == 0x6202U) {
        c->nvm.polarity_out = val;
        set_Outputs(c);
    } else if (idx == 0x6206U) {
        c->nvm.fault_mode_out = val;
        set_Outputs(c);
    } else if (idx == 0x6207U) {
        c->nvm.fault_val_out = val;
        set_Outputs(c);
    }
    dbg_printf(&jg_uart1, DL_CAN, "SDO Write 0x%04X:01 = 0x%02X\r\n", idx, val);
}

static int OnSaveNvm(uint16_t current_hb_ms, void *ctx)
{
    dev_config_t *c = (dev_config_t *)ctx;
    c->nvm.heartbeat_ms = current_hb_ms;
    return write_config(c);
}

static int OnLoadDefaults(void *ctx)
{
    dev_config_t *c = (dev_config_t *)ctx;
    resetDeviceConfig(c);
    write_config(c);
    SyncBoardParamsToOd(c);
    set_Outputs(c);
    return 0;
}

static void OnBusFaultChanged(bool bus_fault_active, void *ctx)
{
    dev_config_t *c = (dev_config_t *)ctx;
    c->io.bus_fault_active = bus_fault_active;
    set_Outputs(c);
}

/* --- Public Entry Points --- */

int CanopenApp_Init(FDCAN_HandleTypeDef *hfdcan,
                    const struct co_sdev *sdev,
                    dev_config_t *c)
{
    lely_node_cfg_t node_cfg = {
        .vendor_id            = CO_VENDOR_ID,
        .product_code         = CO_PRODUCT_CODE,
        .revision_num         = CO_REVISION_NUMBER,
        .serial_num           = Version_GetSerialNumber(),
        .node_id              = c->nvm.node_id,
        .heartbeat_ms         = c->nvm.heartbeat_ms,
        .on_save_nvm          = OnSaveNvm,
        .on_load_defaults     = OnLoadDefaults,
        .on_bus_fault_changed = OnBusFaultChanged,
        .user_ctx             = c,
    };

    if (Lely_Node_Init(hfdcan, sdev, &node_cfg) != 0) {
        return -1;
    }

    SyncBoardParamsToOd(c);
    Lely_Node_HookSdoU8(0x6002U, 1U, OnBoardSdoWrite, c);
    Lely_Node_HookSdoU8(0x6202U, 1U, OnBoardSdoWrite, c);
    Lely_Node_HookSdoU8(0x6206U, 1U, OnBoardSdoWrite, c);
    Lely_Node_HookSdoU8(0x6207U, 1U, OnBoardSdoWrite, c);

    s_last_tx_di = 0xFFU;
    s_last_rx_do = 0xFFU;
    return 0;
}

void CanopenApp_Process(dev_config_t *c)
{
    Lely_Node_Process();

    /* Digital Inputs (0x6000:01) -> TPDO1 */
    if (c->io.di_bank != s_last_tx_di) {
        s_last_tx_di = c->io.di_bank;
        Lely_Node_SetU8(0x6000U, 1U, c->io.di_bank);
        Lely_Node_TriggerTpdo(0x6000U, 1U);
    }

    /* RPDO1 -> Digital Outputs (0x6200:01) */
    uint8_t rx_do = Lely_Node_GetU8(0x6200U, 1U) & 0x0FU;
    if (rx_do != s_last_rx_do) {
        s_last_rx_do = rx_do;
        c->io.do_bank = rx_do;
        set_Outputs(c);
    }
}

