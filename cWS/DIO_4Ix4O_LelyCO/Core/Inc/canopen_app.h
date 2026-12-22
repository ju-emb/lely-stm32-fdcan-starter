/*
 * canopen_app.h
 *
 *  Created on: Dec 21, 2026
 *      Author: jgnoss
 */

#ifndef INC_CANOPEN_APP_H_
#define INC_CANOPEN_APP_H_

#include <stdbool.h>
#include <stdint.h>
#include <lely/co/sdev.h>
#include "device_config.h"
#include "lely_fdcan.h"


#ifdef __cplusplus
extern "C" {
#endif

int CanopenApp_Init(FDCAN_HandleTypeDef *hfdcan,
                    const struct co_sdev *sdev,
                    dev_config_t *c);

void CanopenApp_Process(dev_config_t *c);

#ifdef __cplusplus
}
#endif

#endif /* INC_CANOPEN_APP_H_ */

