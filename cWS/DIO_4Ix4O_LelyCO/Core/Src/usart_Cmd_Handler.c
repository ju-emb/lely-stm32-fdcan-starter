/**
 ******************************************************************************
 * @file    usart_Cmd_Handler.c
 * @author  jgnoss
 * @version V2.0.0
 * @date    Jan 1, 2013
 * @date    Jan 26, 2025
 ******************************************************************************
 */
#include "main.h"


#ifndef CRLF
#define CRLF "\n\r"
#endif

#ifndef CRLF_Prompt
#define CRLF_Prompt "\n\r>"
#endif

uint8_t debug_Level;
extern can_device_t can_device_1;
extern uint8_t print_Outputs;
extern uint8_t print_Inputs;
extern jg_uart_t jg_uart1;
extern dev_config_t g_dev_cfg;


int init_UARTCmdHandler(jg_uart_t *jg_u) {
	if (jg_u == NULL) {
		return -1;
	}
	if (jg_u == NULL) {
		return -2;
	}
	return 0;
}

void handle_CLI_CMD_I(jg_uart_t	*jg_u) {

	switch (jg_u->rx_buffer[2]) {

	case 'C':
		uart_printf(jg_u,"sysclock :  %lu\n>", SystemCoreClock) ;
		break;
	case 'D':	//Debug Level
		uart_printf(jg_u,"\n\r");
		uart_printf(jg_u,"ADC				: %s\n\r", (debug_Level & DL_ADC) ? "ON" : "OFF");
		uart_printf(jg_u,"Btn				: %s\n\r", (debug_Level & DL_BTN) ? "ON" : "OFF");
		uart_printf(jg_u,"IO 				: %s\n\r", (debug_Level & DL_IO) ? "ON" : "OFF");
		uart_printf(jg_u,"CAN_SM			: %s\n\r", (debug_Level & DL_STATEMACHINE) ? "ON" : "OFF");
		uart_printf(jg_u,"I2C				: %s\n\r", (debug_Level & DL_I2C) ? "ON" : "OFF");
		uart_printf(jg_u,"CAN				: %s\n\r", (debug_Level & DL_CAN) ? "ON" : "OFF");
		uart_printf(jg_u,"RESERVED_3			: %s\n\r", (debug_Level & DL_RESERVED_3) ? "ON" : "OFF");
		uart_printf(jg_u,"DL_CRITICAL_ERROR				: %s\n\r", (debug_Level & DL_CRITICAL_ERROR) ? "ON" : "OFF");
		uart_printf(jg_u,"\n\r>");
		break;
	case 'h':
//		uart_printf(jg_u,"hb interval :  %lu\n>", hCan_Device->od->hb_interval) ;
		break;
	case 'o':
		print_Outputs = 1;
		break;
	case 'i':
		print_Inputs = 1;
		break;
	case 'I':
		print_config(&g_dev_cfg);
		break;
	}

}

void handle_CLI_CMD_W(jg_uart_t	*jg_u) {
	uart_printf(jg_u,CRLF);
	switch (jg_u->rx_buffer[2]){
	case 'd':	//write device config to eeprom
		write_config(&g_dev_cfg);
		break;
	}
}

void handle_CLI_CMD_S(jg_uart_t	*jg_u) {
	uint16_t uval = 0;
	uint16_t uval1 = 0;

	uart_printf(jg_u,CRLF);
	switch (jg_u->rx_buffer[2]){
	case 'r':

		break;
	case 'D':	//Debug Level
		uval = atoi((char*) jg_u->rx_buffer + 4);
		debug_Level ^= (1u << uval);
		uart_printf(jg_u,"\n\r");
		uart_printf(jg_u,"ADC				: %s\n\r", (debug_Level & DL_ADC) ? "ON" : "OFF");
		uart_printf(jg_u,"Btn				: %s\n\r", (debug_Level & DL_BTN) ? "ON" : "OFF");
		uart_printf(jg_u,"IO 				: %s\n\r", (debug_Level & DL_IO) ? "ON" : "OFF");
		uart_printf(jg_u,"CAN_SM			: %s\n\r", (debug_Level & DL_STATEMACHINE) ? "ON" : "OFF");
		uart_printf(jg_u,"I2C				: %s\n\r", (debug_Level & DL_I2C) ? "ON" : "OFF");
		uart_printf(jg_u,"CAN				: %s\n\r", (debug_Level & DL_CAN) ? "ON" : "OFF");
		uart_printf(jg_u,"RESERVED_3			: %s\n\r", (debug_Level & DL_RESERVED_3) ? "ON" : "OFF");
		uart_printf(jg_u,"DL_CRITICAL_ERROR				: %s\n\r", (debug_Level & DL_CRITICAL_ERROR) ? "ON" : "OFF");
		uart_printf(jg_u,"\n\r>");
		break;
	case 'o':	//outputs
		uval = atoi((char*) jg_u->rx_buffer + 4);
		uval1 = atoi((char*) jg_u->rx_buffer + 6);
		if ((uval < 1) || (uval > MAX_OUTPUTS)) {
			uart_printf(jg_u, "out of range\n\r");
		} else {
			uart_printf(jg_u, "uart set output %i : %s\n\r", uval, (uval1)?"ON":"OFF");
			HAL_Delay(100);

			if (uval1 == 0) {
				can_device_1.outputs &= ~(1 << (uval-1));
			} else {
				can_device_1.outputs |= (1 << (uval-1));
			}
			set_Outputs();
		}
		break;

	case 'C':	//CAN data
		uart_printf(jg_u, "needs implementation\n\r");
		/*
		switch (jg_u->rx_buffer[4]) {
		case 'r':
			uart_printf(jg_u, "reset Can config\n\r");
			resetDeviceConfig(&dev_config);
			break;
		case 'I':
			uval = atoi((char*) jg_u->rx_buffer + 6);
			dev_config.device_ID = uval;
			uart_printf(jg_u, "set Can ID to  %i\n\r", dev_config.device_ID);
			break;
		case 'T':
			uval = atoi((char*) jg_u->rx_buffer + 6);
			dev_config.device_Type = uval;
			uart_printf(jg_u, "set Device Type to  %i\n\r", dev_config.device_Type);
			break;
		case 'd':
			uval = atoi((char*) jg_u->rx_buffer + 8);
			switch (jg_u->rx_buffer[6]){
			case 'i':
				dev_config.dig_in = uval;
				uart_printf(jg_u, "set device digital inputs to   %i\n\r", dev_config.dig_in);
				break;
			case 'o':
				dev_config.dig_out = uval;
				uart_printf(jg_u, "set device digital outputs to   %i\n\r", dev_config.dig_out);
				break;
			}
			break;
			case 'a':
				uval = atoi((char*) jg_u->rx_buffer + 8);
				switch (jg_u->rx_buffer[6]){
				case 'i':
					dev_config.ana_in = uval;
					uart_printf(jg_u, "set device analog inputs to   %i\n\r", dev_config.ana_in);
					break;
				case 'o':
					dev_config.ana_out = uval;
					uart_printf(jg_u, "set device analog outputs to   %i\n\r", dev_config.ana_out);
					break;
				}
				break;
		}
		*/
		break;
	}
}

static int handle_CommandLine(jg_uart_t	*jg_u) {

	switch (jg_u->rx_buffer[0]) {
	case 'M':
		jg_u->mode = uCmdMode_SER_M;
		uart_printf(jg_u,"Mode Machine");
		break;
	case 'C':
		jg_u->mode = uCmdMode_SER_CLI;
		uart_printf(jg_u,"Mode CLI");
		break;
	case 'U':
		jg_u->mode = uCmdMode_Unknown;
		uart_printf(jg_u,"Mode UIF");
		break;
	case 'i':
		handle_CLI_CMD_I(jg_u);
		break;
	case 's':
		handle_CLI_CMD_S(jg_u);
		break;
	case 'w':
		handle_CLI_CMD_W(jg_u);
		break;
	}
	uart_printf(jg_u, CRLF_Prompt);
	uart_flush(jg_u);
	return 0;
}

static int handle_OneCharCmd(jg_uart_t	*jg_u) {
	//uart_printf(jg_u, CRLF);
	switch (jg_u->rx_buffer[0]) {
	case 'M':
		jg_u->mode = uCmdMode_SER_M;
		uart_printf(jg_u, "Mode Machine"CRLF_Prompt);
		break;
	case 'C':
		jg_u->mode = uCmdMode_SER_CLI;
		uart_printf(jg_u, "Mode CLI"CRLF_Prompt);
		break;
	case 'U':
		jg_u->mode = uCmdMode_Unknown;
		uart_printf(jg_u, "Mode UIF"CRLF_Prompt);
		break;
	case 'H':
		uart_printf(&jg_uart1, "Got Hello\n\r");
		break;
	}

	uart_flush(jg_u);
	return 0;
}

int handle_UART_Cmd(jg_uart_t	*jg_u) {

	if (jg_u->rx_buffer[1] == 0) {
		uart_printf(&jg_uart1, "handle_UART_Cmd oneChar :%s|%c|\r\n", jg_u->name, jg_u->rx_buffer[0]);
		return handle_OneCharCmd(jg_u);
	} else {
		uart_printf(&jg_uart1, "handle_UART_Cmd CLI\r\n");
		return handle_CommandLine(jg_u);
	}
	uart_flush(jg_u);
	return -1;
}


