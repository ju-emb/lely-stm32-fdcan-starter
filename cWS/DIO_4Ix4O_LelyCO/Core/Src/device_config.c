/*
 * device_config.c
 *
 *  Created on: Nov 23, 2025
 *      Author: jgnoss
 */

#include "main.h"

extern jg_uart_t jg_uart1;
extern I2C_HandleTypeDef hi2c1;

int print_config(dev_config_t *c) {
	uart_printf(&jg_uart1, "magic    : %d \r\n", c->magic);
	uart_printf(&jg_uart1, "version  : %d \r\n", c->version);
	uart_printf(&jg_uart1, "node_id       : %d \r\n", c->node_id);
	uart_printf(&jg_uart1, "heartbeat_ms      : %d \r\n", c->heartbeat_ms);
	uart_printf(&jg_uart1, "in_polarity       : %d \r\n", c->in_polarity);
	uart_printf(&jg_uart1, "out_polarity      : %d \r\n", c->out_polarity);
	return 0;
}

int resetDeviceConfig(dev_config_t *c){
	dev_config_t temp_conf;
	int ret = 0;

	temp_conf.magic = DEV_CFG_MAGIC;
	temp_conf.version = DEV_CFG_VERSION;
	temp_conf.node_id = DEV_DEFAULT_NODE_ID;        /* CANopen Node-ID (1..127) */
	temp_conf.heartbeat_ms = 1000;   /* Object 0x1017:00 Producer Heartbeat Time */
	temp_conf.in_polarity = 0x00;    /* Object 0x6002:01 (bits 0..3: 1 = active-low) */
	temp_conf.out_polarity = 0x00;   /* Object 0x6202:01 (bits 0..3: 1 = active-low) */

	ret = EEPROM_Write(0, 0, (uint8_t*)&temp_conf, sizeof(temp_conf));
	if (ret == HAL_OK) {
		read_config(c);
	}

	return ret;
}

int read_config(dev_config_t *c){
	int ret = 0;

	ret = EEPROM_Read(0, 0, (uint8_t*)c, sizeof(dev_config_t));
	print_config(c);

	return ret;
}

int write_config(dev_config_t *c){
	int ret = 0;
	ret = EEPROM_Write(0, 0, (uint8_t*)c, sizeof(dev_config_t));
	if (ret == HAL_OK) {
		read_config(c);
	}

	return ret;
}
