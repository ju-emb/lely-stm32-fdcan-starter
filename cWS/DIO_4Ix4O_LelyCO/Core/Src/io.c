/*
 * io.c
 *
 *  Created on: Sep 4, 2025
 *      Author: jgnoss
 */

#include "main.h"

#define DI_GPIO_Port GPIOB
uint32_t DI_PIN_MASK = 0x0F;//(DI_01_Pin GPIO_PIN_0 | DI_02_Pin GPIO_PIN_1 | DI_04_Pin GPIO_PIN_2 | DI_03_Pin GPIO_PIN_3);

extern can_device_t can_device_1;
extern jg_uart_t jg_uart1;
extern uint8_t debug_Level;

void set_EnableInputs(uint8_t how) {
	HAL_GPIO_WritePin(DIn_En_GPIO_Port, DIn_En_Pin, how);
}

void printInputs(void) {
	if ((debug_Level & DL_IO) != DL_IO) {
		return;
	}
	dbg_printf(&jg_uart1, DL_IO, "Inputs\r\n");
	for(int i = 0; i < MAX_INPUTS; i++) {
		dbg_printf(&jg_uart1, DL_IO, "%d ", (can_device_1.inputs & (1 << i))?1:0);
	}
	/*
	dbg_printf(&jg_uart1, DL_IO, "\r\n");
	uint16_t dd = (GPIOB->IDR >> 2);
	for(int i = 0; i < MAX_INPUTS; i++) {
		dbg_printf(&jg_uart1, DL_IO, "%d ", (dd & (1 << i))?1:0);
	}
	*/
	dbg_printf(&jg_uart1, DL_IO, "\r\n");
}

void printOutputs(void) {
	if ((debug_Level & DL_IO) != DL_IO) {
		return;
	}
	dbg_printf(&jg_uart1, DL_IO, "Outputs \r\n");
	for(int i = 0; i < MAX_OUTPUTS; i++) {
		dbg_printf(&jg_uart1, DL_IO, "%d ", (can_device_1.outputs & (1 << i))?1:0);
	}
	dbg_printf(&jg_uart1, DL_IO, "\r\n");
}


void get_Inputs(void) {
	uint16_t b = 0;
	b = ((DI_GPIO_Port->IDR & DI_PIN_MASK));
	b ^= (((b >> 0) ^ (b >> 1)) & 1U) * ((1U << 0) | (1U << 1));
	can_device_1.inputs = b;
}

void get_Outputs(void) {
	/*
	uint16_t op_0_2 = 0;
	uint16_t op_3_8 = 0;
	uint16_t op_9 = 0;

	// we need GPIOC bit 13-15 to be bit 0-2 in outputs
	op_0_2 = (GPIOC->ODR & 0xE000) >> 13;

	// we need GPIOB bit 10-15 to be bit 3-8 in outputs
	op_3_8 = ((GPIOB->ODR & 0xFC00) >> 7);

	// we need GPIOA bit 15 to be bit 9 in outputs
	op_9 = ((GPIOA->ODR & 0x8000) >> 6);

	can_device_1.outputs = op_0_2 | op_3_8 | op_9;

	dbg_printf(&jg_uart1, DL_IO, "get_Outputs : %d \r\n", can_device_1.outputs );
	*/
}

void set_Outputs(void) {

	HAL_GPIO_WritePin(DO_04_GPIO_Port, DO_04_Pin, can_device_1.outputs & (1 << 0));
	HAL_GPIO_WritePin(DO_03_GPIO_Port, DO_03_Pin, can_device_1.outputs & (1 << 1));
	HAL_GPIO_WritePin(DO_02_GPIO_Port, DO_02_Pin, can_device_1.outputs & (1 << 2));
	HAL_GPIO_WritePin(DO_01_GPIO_Port, DO_01_Pin, can_device_1.outputs & (1 << 3));
	printOutputs();
	dbg_printf(&jg_uart1, DL_IO, "set_Outputs : %d \r\n", can_device_1.outputs );

}


uint8_t IO_ReadInputsMask(void) {
	get_Inputs();
	return  (uint8_t)(can_device_1.inputs & 0x0F);
}

void IO_WriteOutputsMask(uint8_t mask) {
	can_device_1.outputs = mask;
	set_Outputs();
}
