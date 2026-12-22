/*
 * jg_uart.h
 *
 *  Created on: May 16, 2025
 *      Author: jgnoss
 */

#ifndef INC_JG_UART_H_
#define INC_JG_UART_H_

#define RX_BUFFER_SIZE 128
#define TX_BUFFER_SIZE 128

typedef  enum {
	uCmdMode_Unknown,
	uCmdMode_SER_CLI,
	uCmdMode_SER_M,
	uCmdMode_Block,
	uCmdMode_Test
}uart_CmdMode_t;

typedef struct {
	uint8_t				name[8];
	UART_HandleTypeDef 	*huart;
	uart_CmdMode_t		mode;
	uint8_t				cmd;
	uint16_t			errorCount;
	uint8_t				isBridged;
	uint8_t				rByte;
	uint8_t				rxTail;
	uint8_t				rx_buffer[RX_BUFFER_SIZE];
} jg_uart_t;

int init_JG_Uart(jg_uart_t *uart, UART_HandleTypeDef *huart);

int checkBridge(jg_uart_t *uart);
int uart_flush(jg_uart_t *uart);
int uart_printf(jg_uart_t *uart, const char *msg, ...);
int dbg_printf(jg_uart_t *uart, uint8_t dl, const char *msg, ...);


#endif /* INC_JG_UART_H_ */
