/*
 * canopen_app.h
 *
 *  Created on: Dec 14, 2026
 *      Author: jgnoss
 */

#ifndef INC_CANOPEN_APP_H_
#define INC_CANOPEN_APP_H_

#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "device_config.h"

/* Board-specific FDCAN handle & dcf2c static device symbol */
extern FDCAN_HandleTypeDef hfdcan1;
#define APP_FDCAN_HANDLE  (&hfdcan1)
#define APP_SDEV_SYMBOL   io_4in_4out_sdev

bool CANopen_App_Init(dev_config_t *cfg);
void CANopen_App_Process(void);
void CANopen_App_PrintStatus(void);

#endif /* INC_CANOPEN_APP_H_ */

