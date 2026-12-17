/*
 * FDCanDevice_L.c
 *
 *  Created on: Sep 7, 2025
 *      Author: jgnoss
 */

#include "main.h"

can_device_t can_device_1;
extern jg_uart_t jg_uart1;


static int s_handle_CID_HB(can_device_t *self, uint8_t *data, uint8_t dataLength);
static int s_handle_CID_SYNC(can_device_t *self, uint8_t *data, uint8_t dataLength);
static int s_handle_CID_INPUTS(can_device_t *self, uint8_t *data, uint8_t dataLength);
static int s_handle_CID_OUTPUTS(can_device_t *self, uint8_t *data, uint8_t dataLength);
static void s_printhcanData(FDCAN_HandleTypeDef *c);
static void s_preSet_TXHeader(FDCAN_TxHeaderTypeDef *txh);


//TODO make that device_config parameters can be changed by means od SDO's

int init_CANDevice(can_device_t *self, FDCAN_HandleTypeDef *iface, uint8_t devID){
	if (self == NULL) {
		return -1;
	}
	if (iface == NULL) {
		return -2;
	}

	self->interface = iface;
	self->inputs = 0;
	self->outputs = 0;
	self->has_Data = 0;
	self->device_id = devID;
	s_preSet_TXHeader(&self->txHeader);
	memset(&self->rxData, 0, MAX_CAN_DATA);
	memset(&self->txData, 0, MAX_CAN_DATA);
	return 0;
}

int start_CANDevice(can_device_t *self) {

	if (self == NULL) {
		return -1;
	}

	if (setFilter(self) != 0) {
		JG_Error_Handler(__FILE__, __LINE__);
	}

	if (HAL_FDCAN_Start(self->interface) != HAL_OK) {
		JG_Error_Handler(__FILE__, __LINE__);
	}

	// Activate the notification for new data in FIFO0 for FDCAN1
	if (HAL_FDCAN_ActivateNotification(self->interface, FDCAN_IT_RX_FIFO0_NEW_MESSAGE,
			0) != HAL_OK) {
		/* Notification Error */
		JG_Error_Handler(__FILE__, __LINE__);
	}
	return 0;
}


int sendStdFrame(can_device_t *self, uint32_t can_id, uint8_t dlc, uint8_t *data) {

	int ret = 0;
	uint8_t tdata[MAX_CAN_DATA] = {0,};

	self->txHeader.Identifier = can_id;
	switch (dlc) {
	case 0:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_0;
		break;
	case 1:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_1;
		break;
	case 2:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_2;
		break;
	case 3:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_3;
		break;
	case 4:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_4;
		break;
	case 5:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_5;
		break;
	case 6:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_6;
		break;
	case 7:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_7;
		break;
	case 8:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_8;
		break;
	case 12:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_12;
		break;
	case 16:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_16;
		break;
	case 20:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_20;
		break;
	case 24:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_24;
		break;
	case 32:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_32;
		break;
	case 48:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_48;
		break;
	case 64:
		self->txHeader.DataLength = FDCAN_DLC_BYTES_64;
		break;
	default:
		self->error_code = CDE_Invalid_DataLenght;
		return -1;
	}

	memset(tdata, 0, MAX_CAN_DATA);
	for (int i = 0; i < dlc; i++){
		tdata[i] = data[i];
		//tdata[i] = self->txData[i];
	}

	/* Add message to Tx FIFO */
	if (HAL_FDCAN_GetTxFifoFreeLevel(self->interface) > 0) {
		if ((ret = HAL_FDCAN_AddMessageToTxFifoQ(self->interface, &self->txHeader, tdata)) != HAL_OK) {
			uart_printf(&jg_uart1, "*********************************************\r\n");
			uart_printf(&jg_uart1, "error %d can error %d\r\n", ret, self->interface->ErrorCode);
			s_printhcanData(self->interface);
			uart_printf(&jg_uart1, "*********************************************\r\n");
			JG_Error_Handler(__FILE__, __LINE__);
		}
	} else {
		uint32_t txFifoRequest = HAL_FDCAN_GetLatestTxFifoQRequestBuffer(
				self->interface);
		if (HAL_FDCAN_IsTxBufferMessagePending(self->interface, txFifoRequest)) {
			uart_printf(&jg_uart1, "abort tx request %u \r\n", txFifoRequest);
			HAL_FDCAN_AbortTxRequest(self->interface, txFifoRequest);
		}
	}

	//printhcanData(self->interface);

	return ret;
}

int setFilter(can_device_t *self) {
	if (self == NULL) {
		return -1;
	}
	int can_Status = -1;
	FDCAN_FilterTypeDef sf;
	// receive all
	sf.IdType = FDCAN_STANDARD_ID;
	sf.FilterIndex = 0;
	sf.FilterType = FDCAN_FILTER_RANGE;
	sf.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
	sf.FilterID1 = 0x0000; // Example ID
	sf.FilterID2 = 0x1fff; // Example ID

	if ((can_Status = HAL_FDCAN_ConfigFilter(self->interface, &sf)) != HAL_OK) {
		return can_Status;
	}

	return 0;
}

static void s_printhcanData(FDCAN_HandleTypeDef *c) {
	if (c == NULL) {
		dbg_printf(&jg_uart1, DL_CAN, "sorry! no hcan given\r\n");
		return;
	}
	dbg_printf(&jg_uart1, DL_CAN, "CAN LatestTxFifoQRequest : %d\r\n", c->LatestTxFifoQRequest);
	dbg_printf(&jg_uart1, DL_CAN, "CAN State : %d\r\n", c->State);
	dbg_printf(&jg_uart1, DL_CAN, "CAN msgRam : %d\r\n", c->msgRam);
}


/****************************************************************************/
/*  ISR CallBacks 															*/
/****************************************************************************/

// FDCAN1 Callback
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs) {
	//TODO we access a global var here -> that's probably not elegant
	if ((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != RESET) {
		/* Retreive Rx messages from RX FIFO0 */
		if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &can_device_1.rxHeader, can_device_1.rxData)
				!= HAL_OK) {
			/* Reception Error */
			JG_Error_Handler(__FILE__, __LINE__);
		}

		can_device_1.has_Data = 1;

		if (HAL_FDCAN_ActivateNotification(hfdcan,
				FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK) {
			/* Notification Error */
			JG_Error_Handler(__FILE__, __LINE__);
		}
	}
}

int broadcastOutputs(can_device_t *self){
	int ret = 0;
	uint8_t send_data[MAX_CAN_DATA] = {0,};

	get_Outputs();

	send_data[0] = self->device_id;
	send_data[1] = CFC_BroadCast;
	send_data[2] = (uint8_t)(self->outputs >> 8);
	send_data[3] =(uint8_t)(self->outputs & 0x00FF);
	ret = sendStdFrame(self, CID_OUTPUTS, 4, send_data);
	return ret;
}

int broadcastInputs(can_device_t *self){
	int ret = 0;
	uint8_t send_data[MAX_CAN_DATA] = {0,};

	get_Inputs();

	send_data[0] = self->device_id;
	send_data[1] = CFC_BroadCast;
	send_data[2] = (uint8_t)(self->inputs & 0x00FF);
	ret = sendStdFrame(self, CID_INPUTS, 3, send_data);
	return ret;
}

int handle_CAN_Data(can_device_t *self){

	uint8_t dataLength = 0;
	uint8_t ret = 0;

	switch (self->rxHeader.DataLength) {
	case ((uint32_t) 0x00000000U):
	case ((uint32_t) 0x00000001U):
	case ((uint32_t) 0x00000002U):
	case ((uint32_t) 0x00000003U):
	case ((uint32_t) 0x00000004U):
	case ((uint32_t) 0x00000005U):
	case ((uint32_t) 0x00000006U):
	case ((uint32_t) 0x00000007U):
	case ((uint32_t) 0x00000008U):
		dataLength = (uint8_t) self->rxHeader.DataLength;
		break;
	case ((uint32_t) 0x00000009U):
		dataLength = 12;
		break;
	case ((uint32_t) 0x0000000AU):
		dataLength = 16;
		break;
	case ((uint32_t) 0x0000000BU):
		dataLength = 20;
		break;
	case ((uint32_t) 0x0000000CU):
		dataLength = 24;
		break;
	case ((uint32_t) 0x0000000DU):
		dataLength = 32;
		break;
	case ((uint32_t) 0x0000000EU):
		dataLength = 48;
		break;
	case ((uint32_t) 0x0000000FU):
		dataLength = 64;
		break;
	}

	dbg_printf(&jg_uart1, DL_CAN, "OID ; %d  %X\r\n", self->rxHeader.Identifier, self->rxHeader.Identifier);
	dbg_printf(&jg_uart1, DL_CAN, "length : %d\r\n", dataLength);

	for (uint8_t i = 0; i < dataLength; i++) {
		dbg_printf(&jg_uart1, DL_CAN, "%02X ", self->rxData[i]);
	}
	dbg_printf(&jg_uart1, DL_CAN, "\r\n");

	switch (self->rxHeader.Identifier) {
	case CID_HB:
		ret = s_handle_CID_HB(self, self->rxData, dataLength);
		break;
	case CID_SYNC:
		ret = s_handle_CID_SYNC(self,self->rxData, dataLength);
		break;
	case CID_INPUTS:
		ret = s_handle_CID_INPUTS(self,self->rxData, dataLength);
		break;
	case CID_OUTPUTS:
		ret = s_handle_CID_OUTPUTS(self,self->rxData, dataLength);
		break;
	}
	return ret;
}
/*
CFC_BroadCast,
CFC_Get,
CFC_Set
*/

static int s_handle_CID_HB(can_device_t *self, uint8_t *data, uint8_t dataLength) {
	int ret = 0;
	uint8_t send_data[MAX_CAN_DATA] = {0,};
	uint8_t did =  (dataLength > 1)?data[0]:0;
	uint8_t fcode = (dataLength > 0)?data[1]:0;

	switch (fcode) {
	case CFC_Get:
		if ((did == 0) || (did == self->device_id)) {
			send_data[0] = CFC_BroadCast;
			send_data[1] = self->device_id;
			ret = sendStdFrame(self, CID_HB, 2, send_data);
		}
		break;
	}
	return ret;
}

static int s_handle_CID_SYNC(can_device_t *self, uint8_t *data, uint8_t dataLength) {
	int ret = 0;
	//FIXME to be implemented
	return ret;
}

static int s_handle_CID_INPUTS(can_device_t *self, uint8_t *data, uint8_t dataLength) {
	int ret = 0;
	uint8_t did =  (dataLength > 1)?data[0]:0;
	uint8_t fcode = (dataLength > 0)?data[1]:0;

	switch (fcode) {
	case CFC_Get:
		if ((did == 0) || (did == self->device_id)) {
			get_Inputs();
			ret = broadcastInputs(self);
		}
		break;
	}
	return ret;
}

static int s_handle_CID_OUTPUTS(can_device_t *self, uint8_t *data, uint8_t dataLength) {
	int ret = 0;
	uint8_t did =  (dataLength > 1)?data[0]:0;
	uint8_t fcode = (dataLength > 0)?data[1]:0;

	switch (fcode) {
	case CFC_Get:
		if ((did == 0) || (did == self->device_id)) {
			get_Outputs();
			ret = broadcastInputs(self);
		}
		break;
	case CFC_Set:
		if ((did == 0) || (did == self->device_id)) {
			int dout = (data[2] << 8) + data[3];
			self->outputs = dout;
			set_Outputs();
		}
		break;
	}
	return ret;
}


static void s_preSet_TXHeader(FDCAN_TxHeaderTypeDef *txh){
	txh->Identifier = 0x0000;
	txh->IdType = FDCAN_STANDARD_ID;
	txh->TxFrameType = FDCAN_DATA_FRAME;
	txh->DataLength = FDCAN_DLC_BYTES_8;
	txh->ErrorStateIndicator = FDCAN_ESI_ACTIVE;
	txh->BitRateSwitch = FDCAN_BRS_OFF;
	txh->FDFormat = FDCAN_CLASSIC_CAN;
	txh->TxEventFifoControl = FDCAN_NO_TX_EVENTS;
	txh->MessageMarker = 0;
}



#ifdef can2
// FDCAN2 Callback
void HAL_FDCAN_RxFifo1Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo1ITs) {
	if ((RxFifo1ITs & FDCAN_IT_RX_FIFO1_NEW_MESSAGE) != RESET) {
		/* Retreive Rx messages from RX FIFO0 */
		if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO1, &RxHeader2, RxData2)
				!= HAL_OK) {
			/* Reception Error */
			Error_Handler();
		}

		if (HAL_FDCAN_ActivateNotification(hfdcan,
				FDCAN_IT_RX_FIFO1_NEW_MESSAGE, 0) != HAL_OK) {
			/* Notification Error */
			Error_Handler();
		}
	}
}
#endif

#ifdef ifyouneedthis
static void printProtocolStatus(FDCAN_HandleTypeDef *c) {

	HAL_FDCAN_GetProtocolStatus(fdcanHandle, &psr);
	#define FDCAN_PROTOCOL_ERROR_NONE      ((uint32_t)0x00000000U) /*!< No error occurred        */
	#define FDCAN_PROTOCOL_ERROR_STUFF     ((uint32_t)0x00000001U) /*!< Stuff error               */
	#define FDCAN_PROTOCOL_ERROR_FORM      ((uint32_t)0x00000002U) /*!< Form error                */
	#define FDCAN_PROTOCOL_ERROR_ACK       ((uint32_t)0x00000003U) /*!< Acknowledge error         */
	#define FDCAN_PROTOCOL_ERROR_BIT1      ((uint32_t)0x00000004U) /*!< Bit 1 (recessive) error   */
	#define FDCAN_PROTOCOL_ERROR_BIT0      ((uint32_t)0x00000005U) /*!< Bit 0 (dominant) error    */
	#define FDCAN_PROTOCOL_ERROR_CRC       ((uint32_t)0x00000006U) /*!< CRC check sum error       */
	#define FDCAN_PROTOCOL_ERROR_NO_CHANGE ((uint32_t)0x00000007U) /*!< No change since last read */

}
	#endif
