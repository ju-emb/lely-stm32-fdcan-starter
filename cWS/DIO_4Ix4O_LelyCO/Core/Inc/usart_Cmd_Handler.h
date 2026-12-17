/*
 * usart_Cmd_Handler.h
 *
 *  Created on: Jan 1, 2013
 *      Author: jgnoss
 *
 *  V2.0
 *  Modified 26.01.2025
 *  by  jgnoss
 *
 */

#ifndef USART_CMD_HANDLER_H_
#define USART_CMD_HANDLER_H_

#include "main.h"

#define DL_ADC          	1U
#define DL_BTN 		    	2U
#define DL_IO 		    	4U
#define DL_STATEMACHINE		8U
#define DL_I2C			 	16U
#define DL_CAN			 	32U
#define DL_RESERVED_3 		64U
#define DL_CRITICAL_ERROR	128U


typedef struct {
	jg_uart_t	*jg_uart;
} uart_cmd_handler_t;


int init_UARTCmdHandler(jg_uart_t	*jg_u);
int handle_UART_Cmd(jg_uart_t	*jg_u);


#endif /* USART_CMD_HANDLER_H_ */
