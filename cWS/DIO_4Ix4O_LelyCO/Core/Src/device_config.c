/*
 * device_config.c
 *
 *  Created on: Nov 23, 2025
 *      Author: jgnoss
 */

#include "main.h"

dev_config_t dev_config = { 0, };

static uint16_t calc_crc16(const uint8_t *data, size_t len) {
	uint16_t crc = 0xFFFFU;
	for (size_t i = 0; i < len; i++) {
		crc ^= (uint16_t) data[i] << 8;
		for (uint8_t b = 0; b < 8; b++) {
			crc = (crc & 0x8000U) ? ((crc << 1) ^ 0x1021U) : (crc << 1);
		}
	}
	return crc;
}

int resetDeviceConfig(dev_config_t *c) {
	if (!c) {
		return -1;
	}

	memset(&c->nvm, 0, sizeof(c->nvm));
	c->nvm.magic = DEV_CFG_MAGIC;
	c->nvm.schema_ver = DEV_CFG_SCHEMA_VER;
	c->nvm.node_id = 10U;
	c->nvm.bitrate_kbps = 500U;
	c->nvm.heartbeat_ms = 1000U;
	c->nvm.polarity_in = 0x00U;
	c->nvm.polarity_out = 0x00U;
	c->nvm.fault_mode_out = 0xFFU;
	c->nvm.fault_val_out = 0x00U; /* All 10 outputs OFF on bus fault */
	c->nvm.crc16 = calc_crc16((const uint8_t*) &c->nvm,
			offsetof(dev_nvm_t, crc16));
	return 0;
}

int read_config(dev_config_t *c) {
	if (!c) {
		return -1;
	}

	dev_nvm_t tmp;
	memset(&tmp, 0, sizeof(tmp));

	if (EEPROM_Read(0U, 0U, (uint8_t*) &tmp, (uint16_t) sizeof(tmp)) != 0) {
		return -2;
	}

	uint16_t expected_crc = calc_crc16((const uint8_t*) &tmp,
			offsetof(dev_nvm_t, crc16));
	if (tmp.magic != DEV_CFG_MAGIC || tmp.schema_ver != DEV_CFG_SCHEMA_VER
			|| tmp.crc16 != expected_crc) {
		return -3; /* Uninitialized or corrupt EEPROM contents */
	}

	memcpy(&c->nvm, &tmp, sizeof(dev_nvm_t));
	return 0;
}

int write_config(dev_config_t *c) {
	if (!c) {
		return -1;
	}

	c->nvm.magic = DEV_CFG_MAGIC;
	c->nvm.schema_ver = DEV_CFG_SCHEMA_VER;
	c->nvm.crc16 = calc_crc16((const uint8_t*) &c->nvm,
			offsetof(dev_nvm_t, crc16));

	if (EEPROM_Write(0U, 0U, (uint8_t*) &c->nvm, (uint16_t) sizeof(c->nvm))
			!= 0) {
		return -2;
	}
	return 0;
}

int init_config(dev_config_t *c) {
	if (!c) {
		return -1;
	}

	memset(&c->io, 0, sizeof(c->io));
	if (read_config(c) != 0) {
		resetDeviceConfig(c);
		if (write_config(c) != 0) {
		    return -2;
		}

	}
	update_outputs_safe_state(c);
	return 0;
}

int print_config(dev_config_t *c) {
	if (!c) {
		return -1;
	}

	uart_printf(&jg_uart1, "--- Device Configuration (8In10Out) ---\r\n");
	uart_printf(&jg_uart1, "  Node-ID      : %u\r\n", c->nvm.node_id);
	uart_printf(&jg_uart1, "  Bitrate      : %u kbps\r\n", c->nvm.bitrate_kbps);
	uart_printf(&jg_uart1, "  Heartbeat    : %u ms\r\n", c->nvm.heartbeat_ms);
	uart_printf(&jg_uart1, "  Polarity IN  : 0x%02X\r\n", c->nvm.polarity_in);
	uart_printf(&jg_uart1, "  Polarity OUT : 0x%02X \r\n", c->nvm.polarity_out);
	uart_printf(&jg_uart1, "  Fault Mode   : 0x%02X \r\n", c->nvm.fault_mode_out);
	uart_printf(&jg_uart1, "  Fault Value  : 0x%02X \r\n", c->nvm.fault_val_out);
	uart_printf(&jg_uart1, "  Live DI / DO : IN=0x%02X | OUT=0x%02X\r\n", c->io.di_bank, c->io.applied_do);
	return 0;
}

void update_outputs_safe_state(dev_config_t *c) {
	if (!c) {
		return;
	}


	uint8_t cmd = c->io.do_bank;
	if (c->io.bus_fault_active) {
		uint8_t mask = c->nvm.fault_mode_out;
		cmd =
				(uint8_t) ((cmd & ~mask)
						| (c->nvm.fault_val_out & mask));
	}
	c->io.applied_do = (uint8_t) (cmd ^ c->nvm.polarity_out);

}

