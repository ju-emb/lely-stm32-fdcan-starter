/*
 * version.c
 *
 *  Created on: Aug 23, 2012
 *      Author: sgrunza
 */

#include "main.h"

uint32_t Version_GetSerialNumber(void) {
	/* Derive deterministic 32-bit board serial from STM32 96-bit Unique Device ID */
	return HAL_GetUIDw0() ^ HAL_GetUIDw1() ^ HAL_GetUIDw2();
}

void Version_PrintBanner(void) {
	uart_printf(&jg_uart1, "\r\n=== %s (%s) | FW v%s ===\r\n",
	FW_DEVICE_NAME, FW_HW_VERSION, FW_SW_VERSION_STR);
	uart_printf(&jg_uart1,
			"CANopen 0x1018 -> Vendor: 0x%08lX | Product: 0x%08lX | Rev: 0x%08lX | SN: 0x%08lX\r\n",
			(unsigned long) CO_VENDOR_ID, (unsigned long) CO_PRODUCT_CODE,
			(unsigned long) CO_REVISION_NUMBER,
			(unsigned long) Version_GetSerialNumber());
}

