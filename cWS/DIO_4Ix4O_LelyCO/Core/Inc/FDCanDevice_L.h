/*
 * FDCanDevice_L.h
 *
 *  Created on: Sep 7, 2025
 *      Author: jgnoss
 */

#ifndef INC_FDCANDEVICE_L_H_
#define INC_FDCANDEVICE_L_H_

#include "main.h"

#define MAX_CAN_DATA 8

typedef enum _cd_error_codes{
	CDE_NoError,
	CDE_Invalid_DataLenght
} cd_error_codes_t;

typedef enum _can_IDs{
	CID_HB			= 0x03F9,
	CID_SYNC		= 0x03FC,
	CID_INPUTS  = 0x07D0,
	CID_OUTPUTS = 0x07DA,
} can_IDs_t;

typedef enum _can_FuncCode{
	CFC_BroadCast,
	CFC_Get,
	CFC_Set
} can_FuncCode_t;

typedef struct _can_device_ {
	FDCAN_HandleTypeDef *interface;
	FDCAN_TxHeaderTypeDef txHeader;
	FDCAN_RxHeaderTypeDef rxHeader;
	cd_error_codes_t error_code;
	uint8_t txData[MAX_CAN_DATA];
	uint8_t rxData[MAX_CAN_DATA];
	uint16_t inputs;
	uint16_t outputs;
	uint8_t has_Data;
	uint8_t device_id;
} can_device_t;


int init_CANDevice(can_device_t *self, FDCAN_HandleTypeDef *iface, uint8_t devID);
int start_CANDevice(can_device_t *self);
int sendStdFrame(can_device_t *self, uint32_t can_id, uint8_t dlc, uint8_t *data);
int setFilter(can_device_t *self);

int handle_CAN_Data(can_device_t *self);
int broadcastOutputs(can_device_t *self);
int broadcastInputs(can_device_t *self);

#endif /* INC_FDCANDEVICE_L_H_ */
