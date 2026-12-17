#include "lely_fdcan.h"
#include <string.h>
#include <lely/can/net.h>
#include <lely/co/tpdo.h>

static FDCAN_HandleTypeDef *s_hfdcan = NULL;
static can_net_t *s_net = NULL;
static co_dev_t *s_dev = NULL;
static co_nmt_t *s_nmt = NULL;

static uint32_t ByteLenToFdcanDlc(uint8_t len)
{
    static const uint32_t dlc_map[9] = {
        FDCAN_DLC_BYTES_0, FDCAN_DLC_BYTES_1, FDCAN_DLC_BYTES_2,
        FDCAN_DLC_BYTES_3, FDCAN_DLC_BYTES_4, FDCAN_DLC_BYTES_5,
        FDCAN_DLC_BYTES_6, FDCAN_DLC_BYTES_7, FDCAN_DLC_BYTES_8
    };
    return (len <= 8) ? dlc_map[len] : FDCAN_DLC_BYTES_8;
}

static uint8_t FdcanDlcToByteLen(uint32_t dlc)
{
    for (uint8_t i = 0; i <= 8; i++) {
        if (dlc == ByteLenToFdcanDlc(i)) {
            return i;
        }
    }
    return 8;
}


static int OnCanSend(const struct can_msg *msg, void *data)
{
    (void)data;
    if (!s_hfdcan || !msg) {
        return -1;
    }

    FDCAN_TxHeaderTypeDef tx_hdr = {0};
    tx_hdr.Identifier = msg->id;
    tx_hdr.IdType = (msg->flags & CAN_FLAG_IDE) ? FDCAN_EXTENDED_ID : FDCAN_STANDARD_ID;
    tx_hdr.TxFrameType = (msg->flags & CAN_FLAG_RTR) ? FDCAN_REMOTE_FRAME : FDCAN_DATA_FRAME;
    tx_hdr.DataLength = ByteLenToFdcanDlc(msg->len);
    tx_hdr.ErrorStateIndicator = FDCAN_ESI_ACTIVE;
    tx_hdr.BitRateSwitch = FDCAN_BRS_OFF;
    tx_hdr.FDFormat = FDCAN_CLASSIC_CAN;
    tx_hdr.TxEventFifoControl = FDCAN_NO_TX_EVENTS;
    tx_hdr.MessageMarker = 0;

    if (HAL_FDCAN_GetTxFifoFreeLevel(s_hfdcan) == 0) {
        return -1;
    }
    return (HAL_FDCAN_AddMessageToTxFifoQ(s_hfdcan, &tx_hdr, (uint8_t *)msg->data) == HAL_OK) ? 0 : -1;
}

static void PollCanRx(void)
{
    if (!s_hfdcan || !s_net) {
        return;
    }

    FDCAN_RxHeaderTypeDef rx_hdr;
    uint8_t rx_data[8];

    while (HAL_FDCAN_GetRxFifoFillLevel(s_hfdcan, FDCAN_RX_FIFO0) > 0) {
        if (HAL_FDCAN_GetRxMessage(s_hfdcan, FDCAN_RX_FIFO0, &rx_hdr, rx_data) != HAL_OK) {
            break;
        }
        struct can_msg msg = {0};
        msg.id = rx_hdr.Identifier;
        if (rx_hdr.IdType == FDCAN_EXTENDED_ID) {
            msg.flags |= CAN_FLAG_IDE;
        }
        if (rx_hdr.RxFrameType == FDCAN_REMOTE_FRAME) {
            msg.flags |= CAN_FLAG_RTR;
        }
        msg.len = FdcanDlcToByteLen(rx_hdr.DataLength);
        memcpy(msg.data, rx_data, msg.len);
        can_net_recv(s_net, &msg);
    }
}

static void UpdateLelyTime(void)
{
    static uint32_t s_last_ms = 0;
    static uint64_t s_total_ms = 0;
    static bool s_initialized = false;

    uint32_t now_ms = HAL_GetTick();
    if (!s_initialized) {
        s_last_ms = now_ms;
        s_initialized = true;
    }

    s_total_ms += (uint32_t)(now_ms - s_last_ms);
    s_last_ms = now_ms;

    struct timespec ts;
    ts.tv_sec = (time_t)(s_total_ms / 1000ULL);
    ts.tv_nsec = (long)((s_total_ms % 1000ULL) * 1000000L);
    can_net_set_time(s_net, &ts);
}


co_dev_t *Lely_CANopen_Init(FDCAN_HandleTypeDef *hfdcan,
                            const struct co_sdev *sdev,
                            uint8_t node_id)
{
    s_hfdcan = hfdcan;

    s_net = can_net_create();
    if (!s_net) {
        return NULL;
    }
    can_net_set_send_func(s_net, OnCanSend, NULL);
    UpdateLelyTime();

    s_dev = co_dev_create_from_sdev( sdev);
    if (!s_dev) {
        return NULL;
    }
    if (node_id >= 1 && node_id <= 127) {
        co_dev_set_id(s_dev, node_id);
    }

    s_nmt = co_nmt_create(s_net, s_dev);
    if (!s_nmt) {
        return NULL;
    }

    FDCAN_FilterTypeDef filter = {0};
    filter.IdType = FDCAN_STANDARD_ID;
    filter.FilterIndex = 0;
    filter.FilterType = FDCAN_FILTER_MASK;
    filter.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
    filter.FilterID1 = 0x000;
    filter.FilterID2 = 0x000;
    HAL_FDCAN_ConfigFilter(s_hfdcan, &filter);
    HAL_FDCAN_ConfigGlobalFilter(s_hfdcan, FDCAN_ACCEPT_IN_RX_FIFO0, FDCAN_ACCEPT_IN_RX_FIFO0,
                                 FDCAN_FILTER_REMOTE, FDCAN_FILTER_REMOTE);

    if (HAL_FDCAN_Start(s_hfdcan) != HAL_OK) {
        return NULL;
    }

    co_nmt_cs_ind(s_nmt, CO_NMT_CS_RESET_NODE);
    return s_dev;
}

void Lely_CANopen_Process(void)
{
    if (!s_net) {
        return;
    }
    UpdateLelyTime();
    PollCanRx();
}

co_nmt_t *Lely_CANopen_GetNmt(void)
{
    return s_nmt;
}

co_dev_t *Lely_CANopen_GetDev(void)
{
    return s_dev;
}

