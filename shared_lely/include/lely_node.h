/*
 * lely_node.h
 *
 *  Created on: Dec 22, 2026
 *      Author: jgnoss
 */

#ifndef LELY_NODE_H_
#define LELY_NODE_H_

#include <stdbool.h>
#include <stdint.h>
#include <lely/co/dev.h>
#include <lely/co/nmt.h>
#include <lely/co/sdev.h>
#include "lely_fdcan.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Board-agnostic identity and callback hooks provided by the application */
typedef struct {
    uint32_t vendor_id;       /* 0x1018:01 */
    uint32_t product_code;    /* 0x1018:02 */
    uint32_t revision_num;    /* 0x1018:03 */
    uint32_t serial_num;      /* 0x1018:04 */
    uint8_t  node_id;         /* 1..127 */
    uint16_t heartbeat_ms;    /* 0x1017:00 initial heartbeat interval */

    /* Optional NVM persistence hooks for 0x1010:01 ("save") and 0x1011:01 ("load") */
    int  (*on_save_nvm)(uint16_t current_hb_ms, void *ctx);
    int  (*on_load_defaults)(void *ctx);

    /* Optional NMT state change hook (true when NOT in Operational state) */
    void (*on_bus_fault_changed)(bool bus_fault_active, void *ctx);

    void *user_ctx;
} lely_node_cfg_t;

int  Lely_Node_Init(FDCAN_HandleTypeDef *hfdcan,
                    const struct co_sdev *sdev,
                    const lely_node_cfg_t *cfg);

void Lely_Node_Process(void);
bool Lely_Node_IsBusFaultActive(void);

/* Clean OD access helpers for board-specific canopen_app.c */
void     Lely_Node_SetU8(uint16_t idx, uint8_t subidx, uint8_t val);
void     Lely_Node_SetU16(uint16_t idx, uint8_t subidx, uint16_t val);
void     Lely_Node_SetU32(uint16_t idx, uint8_t subidx, uint32_t val);
uint8_t  Lely_Node_GetU8(uint16_t idx, uint8_t subidx);
uint16_t Lely_Node_GetU16(uint16_t idx, uint8_t subidx);
void     Lely_Node_TriggerTpdo(uint16_t idx, uint8_t subidx);

/* Register an 8-bit SDO write listener on a board-specific OD entry */
typedef void (*lely_sdo_u8_cb_t)(uint16_t idx, uint8_t subidx, uint8_t val, void *ctx);
void Lely_Node_HookSdoU8(uint16_t idx, uint8_t subidx, lely_sdo_u8_cb_t cb, void *ctx);

#ifdef __cplusplus
}
#endif

#endif /* LELY_NODE_H_ */

