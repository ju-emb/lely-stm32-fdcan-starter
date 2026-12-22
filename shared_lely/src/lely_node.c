/*
 * lely_node.c
 *
 *  Created on: Dec 22, 2026
 *      Author: jgnoss
 */

#include <lely/co/obj.h>
#include <lely/co/sdo.h>
#include <lely/co/tpdo.h>
#include <lely/co/val.h>
#include <lely_node.h>

#define CO_SIG_SAVE  0x65766173UL  /* 'save' */
#define CO_SIG_LOAD  0x64616F6CUL  /* 'load' */

typedef struct {
    lely_sdo_u8_cb_t cb;
    void            *ctx;
} sdo_u8_hook_t;

#define MAX_SDO_U8_HOOKS 16U

static lely_node_cfg_t s_cfg;
static bool            s_bus_fault = true;
static sdo_u8_hook_t   s_hooks[MAX_SDO_U8_HOOKS];
static uint8_t         s_hook_count = 0;

void Lely_Node_SetU8(uint16_t idx, uint8_t subidx, uint8_t val)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    if (sub) {
        co_sub_set_val_u8(sub, val);
    }
}

void Lely_Node_SetU16(uint16_t idx, uint8_t subidx, uint16_t val)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    if (sub) {
        co_sub_set_val_u16(sub, val);
    }
}

void Lely_Node_SetU32(uint16_t idx, uint8_t subidx, uint32_t val)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    if (sub) {
        co_sub_set_val_u32(sub, val);
    }
}

uint8_t Lely_Node_GetU8(uint16_t idx, uint8_t subidx)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    return sub ? co_sub_get_val_u8(sub) : 0U;
}

uint16_t Lely_Node_GetU16(uint16_t idx, uint8_t subidx)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    return sub ? co_sub_get_val_u16(sub) : 0U;
}

void Lely_Node_TriggerTpdo(uint16_t idx, uint8_t subidx)
{
    co_dev_t *dev = Lely_CANopen_GetDev();
    if (dev) {
        co_dev_tpdo_event(dev, idx, subidx);
    }
}

static uint32_t OnSystemSdoDownload(co_sub_t *sub, struct co_sdo_req *req, void *data)
{
    (void)data;
    if (!sub || !req) {
        return CO_SDO_AC_ERROR;
    }

    uint16_t idx    = co_obj_get_idx(co_sub_get_obj(sub));
    uint8_t  subidx = co_sub_get_subidx(sub);
    uint32_t ac     = 0;
    uint32_t sig    = 0;

    if (co_sdo_req_dn_val(req, CO_DEFTYPE_UNSIGNED32, &sig, &ac) == -1) {
        return ac;
    }

    if (idx == 0x1010U && subidx == 1U) {
        if (sig != CO_SIG_SAVE) {
            return CO_SDO_AC_DATA_CTL;
        }
        if (s_cfg.on_save_nvm) {
            uint16_t hb = Lely_Node_GetU16(0x1017U, 0U);
            if (s_cfg.on_save_nvm(hb, s_cfg.user_ctx) != 0) {
                return CO_SDO_AC_HARDWARE;
            }
        }
        return 0;
    }

    if (idx == 0x1011U && subidx == 1U) {
        if (sig != CO_SIG_LOAD) {
            return CO_SDO_AC_DATA_CTL;
        }
        if (s_cfg.on_load_defaults) {
            if (s_cfg.on_load_defaults(s_cfg.user_ctx) != 0) {
                return CO_SDO_AC_HARDWARE;
            }
        }
        return 0;
    }

    return CO_SDO_AC_NO_OBJ;
}

static uint32_t OnUserU8SdoDownload(co_sub_t *sub, struct co_sdo_req *req, void *data)
{
    sdo_u8_hook_t *hook = (sdo_u8_hook_t *)data;
    if (!sub || !req || !hook) {
        return CO_SDO_AC_ERROR;
    }

    uint32_t ac = 0;
    uint8_t  val = 0;
    if (co_sdo_req_dn_val(req, CO_DEFTYPE_UNSIGNED8, &val, &ac) == -1) {
        return ac;
    }

    co_sub_set_val_u8(sub, val);
    if (hook->cb) {
        uint16_t idx    = co_obj_get_idx(co_sub_get_obj(sub));
        uint8_t  subidx = co_sub_get_subidx(sub);
        hook->cb(idx, subidx, val, hook->ctx);
    }
    return 0;
}

void Lely_Node_HookSdoU8(uint16_t idx, uint8_t subidx, lely_sdo_u8_cb_t cb, void *ctx)
{
    if (s_hook_count >= MAX_SDO_U8_HOOKS) {
        return;
    }
    co_dev_t *dev = Lely_CANopen_GetDev();
    co_sub_t *sub = dev ? co_dev_find_sub(dev, idx, subidx) : NULL;
    if (!sub) {
        return;
    }

    sdo_u8_hook_t *slot = &s_hooks[s_hook_count++];
    slot->cb  = cb;
    slot->ctx = ctx;
    co_sub_set_dn_ind(sub, OnUserU8SdoDownload, slot);
}

static void OnNmtStateChanged(co_nmt_t *nmt, co_unsigned8_t id, co_unsigned8_t st, void *data)
{
    (void)nmt;
    (void)id;
    (void)data;
    bool fault = (st != CO_NMT_ST_START);
    if (fault != s_bus_fault) {
        s_bus_fault = fault;
        if (s_cfg.on_bus_fault_changed) {
            s_cfg.on_bus_fault_changed(s_bus_fault, s_cfg.user_ctx);
        }
    }
}

int Lely_Node_Init(FDCAN_HandleTypeDef *hfdcan,
                   const struct co_sdev *sdev,
                   const lely_node_cfg_t *cfg)
{
    if (!hfdcan || !sdev || !cfg) {
        return -1;
    }

    s_cfg        = *cfg;
    s_hook_count = 0;
    s_bus_fault  = true;

    co_dev_t *dev = Lely_CANopen_Init(hfdcan, sdev, s_cfg.node_id);
    if (!dev) {
        return -2;
    }

    /* 0x1018 Identity Object */
    Lely_Node_SetU32(0x1018U, 1U, s_cfg.vendor_id);
    Lely_Node_SetU32(0x1018U, 2U, s_cfg.product_code);
    Lely_Node_SetU32(0x1018U, 3U, s_cfg.revision_num);
    Lely_Node_SetU32(0x1018U, 4U, s_cfg.serial_num);

    /* Start Lely's internal NMT heartbeat timer via 0x1017 download handler */
    co_sub_t *sub_hb = co_dev_find_sub(dev, 0x1017U, 0U);
    if (sub_hb) {
        co_sub_dn_ind_val(sub_hb, CO_DEFTYPE_UNSIGNED16, &s_cfg.heartbeat_ms);
    }

    /* Advertise and hook 0x1010:01 ("save") & 0x1011:01 ("load") */
    Lely_Node_SetU32(0x1010U, 1U, 0x00000001UL);
    Lely_Node_SetU32(0x1011U, 1U, 0x00000001UL);

    co_sub_t *sub_save = co_dev_find_sub(dev, 0x1010U, 1U);
    if (sub_save) {
        co_sub_set_dn_ind(sub_save, OnSystemSdoDownload, NULL);
    }
    co_sub_t *sub_load = co_dev_find_sub(dev, 0x1011U, 1U);
    if (sub_load) {
        co_sub_set_dn_ind(sub_load, OnSystemSdoDownload, NULL);
    }

    co_nmt_t *nmt = Lely_CANopen_GetNmt();
    if (nmt) {
        co_nmt_set_st_ind(nmt, OnNmtStateChanged, NULL);
        s_bus_fault = (co_nmt_get_st(nmt) != CO_NMT_ST_START);
        if (s_cfg.on_bus_fault_changed) {
            s_cfg.on_bus_fault_changed(s_bus_fault, s_cfg.user_ctx);
        }
    }

    return 0;
}

void Lely_Node_Process(void)
{
    Lely_CANopen_Process();
}

bool Lely_Node_IsBusFaultActive(void)
{
    return s_bus_fault;
}

