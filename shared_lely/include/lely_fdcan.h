#ifndef LELY_FDCAN_H_
#define LELY_FDCAN_H_

#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include <lely/co/dev.h>
#include <lely/co/nmt.h>
#include <lely/co/sdev.h>

#ifdef __cplusplus
extern "C" {
#endif

co_dev_t *Lely_CANopen_Init(FDCAN_HandleTypeDef *hfdcan,
                            const struct co_sdev *sdev,
                            uint8_t node_id);

void Lely_CANopen_Process(void);
co_nmt_t *Lely_CANopen_GetNmt(void);
co_dev_t *Lely_CANopen_GetDev(void);

#ifdef __cplusplus
}
#endif

#endif /* LELY_FDCAN_H_ */

