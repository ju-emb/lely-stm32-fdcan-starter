/*
 * jg_uart.c
 *
 *  Created on: May 16, 2025
 *      Author: jgnoss
 */

#include "main.h"

extern uint8_t debug_Level;
extern jg_uart_t jg_uart1;
extern jg_uart_t jg_uart2;

// that's for one only uart

jg_uart_t *getJG_Uart_Instance(UART_HandleTypeDef *huart) {

	return &jg_uart1;
}

/*
// that's if you work with one or more uarts

jg_uart_t *getJG_Uart_Instance(UART_HandleTypeDef *huart) {
	if (huart->Instance == jg_uart1.huart->Instance) {
		return &jg_uart1;
	}
	if (huart->Instance == jg_uart2.huart->Instance) {
		return &jg_uart2;
	}
	return NULL;
}
*/

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart){
	jg_uart_t *uActive = getJG_Uart_Instance(huart);
	if (uActive == NULL) {
		return;
	}
	uActive->errorCount++;
	uart_flush(uActive);
	if (uActive->errorCount > 10) {
		while (1){
			; // let the watch dog bite
		}
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart){
	//jg_uart_t *uActive = getJG_Uart_Instance(huart);
/*
	while (1){
		;
	}
	*/
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {

	uint8_t tbuf[5] = {0,};
	jg_uart_t *uActive = getJG_Uart_Instance(huart);

	if (uActive == NULL) {
		return;
	}

	if (uActive->mode == uCmdMode_Test) {
		uActive->rx_buffer[0] = uActive->rByte;
		uActive->rx_buffer[1] = 0;
		uActive->cmd = 1;
		HAL_UART_Receive_IT(uActive->huart, &uActive->rByte, 1);
		return ;
	}

	if (uActive->rxTail < RX_BUFFER_SIZE) {
		// If backspace.
		if (uActive->rByte == '\b') {
			if (uActive->rxTail) { // Done if not at beginning of buffer.
				tbuf[0]	= '\b';
				tbuf[1]	= ' ';
				tbuf[2]	= '\b';
				tbuf[3]	= '\0';
				HAL_UART_Transmit(uActive->huart, tbuf, 3, 25);
			}
		} else {
			if (uActive->mode == uCmdMode_SER_CLI) {
				// check for enter.
				switch (uActive->rByte) {
				case 10:
				case 13:
					uActive->rx_buffer[uActive->rxTail] = 0;
					uActive->cmd  = 1;
					tbuf[0]	= 13;
					tbuf[1]	= 10;
					tbuf[2]	= 0;
					HAL_UART_Transmit(uActive->huart, tbuf, 2, 25);
					break;
				default:
					if (uActive->rxTail >= RX_BUFFER_SIZE -1) {
						uActive->rxTail = RX_BUFFER_SIZE -1;
						tbuf[0]	= '\b';
						HAL_UART_Transmit(uActive->huart, tbuf, 1, 25);
					}
					uActive->rx_buffer[uActive->rxTail++] = uActive->rByte;
					uActive->rx_buffer[uActive->rxTail] = 0x00;
					HAL_UART_Transmit(uActive->huart, &uActive->rByte, 1, 25);

					break;
				}
			} else {
				// FIXME implement handling of number input greater than one digit
				uActive->rx_buffer[0] = uActive->rByte;
				HAL_UART_Transmit(uActive->huart, uActive->rx_buffer, 1, 25);
				uActive->cmd = 1;
			}
		}
	}

	if (uActive->isBridged == 0) {
		HAL_UART_Receive_IT(uActive->huart, &uActive->rByte, 1);
	}

}


int checkBridge(jg_uart_t *uart) {
	if (uart == NULL) {
		return -1;
	}

	uint8_t testString[] = {'T', 'e', 's', 't', '\r'};
	uint32_t timeOut = 0;
	uint8_t mac = 0;
	uart->isBridged = 0;
	uart->mode = uCmdMode_Test;

	if (HAL_UART_Receive_IT(uart->huart, &uart->rByte, 1) != HAL_OK) {
		return -1;
	}
	HAL_Delay(10);
	for ( int i = 0; i < 5; i++) {
		HAL_UART_Transmit(uart->huart, &testString[i], 1, 25);

		while ((uart->cmd == 0) && (timeOut < 5)) {
			HAL_Delay(10);
			timeOut++;
		}
		if (uart->cmd == 1) {
			if (uart->rx_buffer[0] == testString[i]) {
				mac++;
			}
		}
	}
	if (mac == 5) {
		uart->isBridged = 1;
		HAL_UART_DeInit(uart->huart);
	}
	int ret = HAL_UART_AbortReceive_IT(uart->huart);
	return ret;
}

int uart_flush(jg_uart_t *uart){
	if (uart == NULL) {
		return -1;
	}
	memset(uart->rx_buffer, 0, RX_BUFFER_SIZE);
	uart->cmd	= 0;
	uart->rByte = 0;
	uart->rxTail = 0;
	return 0;
}

int init_JG_Uart(jg_uart_t *uart, UART_HandleTypeDef *huart) {
	if (uart == NULL) {
		return -1;
	}
	if (huart == NULL) {
		return -1;
	}
	int ret = 0;

	sprintf((char*)uart->name," ");
	uart->huart = huart;
	uart->mode = uCmdMode_SER_CLI;
	uart->errorCount = 0;
	uart->cmd	= 0;
	uart->isBridged	= 0;
	uart->rByte = 0;
	uart->rxTail = 0;
	memset(uart->rx_buffer, 0, RX_BUFFER_SIZE);

	checkBridge(uart);

	if (uart->isBridged == 0) {
		ret = HAL_UART_Receive_IT(uart->huart, &uart->rByte, 1);
	} else {
		ret = 0;
	}
	return ret;
}

int uart_printf(jg_uart_t *uart, const char *msg, ...) {
	if (uart->isBridged) {
		return 0;
	}
	if ((uart == NULL) || (uart->huart == NULL)) {
		return -1;
	}

	va_list ap;
	int n;
	char b[RX_BUFFER_SIZE];
	memset(b, 0, sizeof(b));
	va_start(ap, msg);
	n = vsnprintf(b, sizeof(b), msg, ap);
	va_end(ap);
	n = strlen(b);

	return HAL_UART_Transmit(uart->huart, (uint8_t*)b, n, 25);
}

int dbg_printf(jg_uart_t *uart, uint8_t dl, const char *msg, ...) {

	if ((debug_Level & dl) != dl) {
		return 0;
	}

	if (uart->isBridged) {
		return 0;
	}

	if ((uart == NULL) || (uart->huart == NULL)) {
		return -1;
	}

	va_list ap;
	int n;
	char b[RX_BUFFER_SIZE];
	memset(b, 0, sizeof(b));
	va_start(ap, msg);
	n = vsnprintf(b, sizeof(b), msg, ap);
	va_end(ap);
	n = strlen(b);

	return HAL_UART_Transmit(uart->huart, (uint8_t*)b, n, 25);

}

