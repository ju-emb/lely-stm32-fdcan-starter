/*
 * version.h
 *
 *  Created on: Feb 2, 2013
 *      Author: jgnoss
 *
 *  updated to adapt to Lely-CANopen stack
 *  on: Dec 2, 2026
 *      by: jgnoss
 *
 */

#ifndef VERSION_H_
#define VERSION_H_

#include <stdint.h>

#define FW_DEVICE_NAME      "DIO_4Ix4O"
#define FW_HW_VERSION       "PCB-RevA"
#define FW_SW_MAJOR         1U
#define FW_SW_MINOR         0U
#define FW_SW_PATCH         0U
#define FW_SW_VERSION_STR   "1.0.0"

/* CANopen Object 0x1018 Identity Constants (synchronized with .eds) */
#define CO_VENDOR_ID        0x00000000UL
#define CO_PRODUCT_CODE     0x00000811UL
#define CO_REVISION_NUMBER  (((uint32_t)FW_SW_MAJOR << 16) | (uint32_t)FW_SW_MINOR)

uint32_t Version_GetSerialNumber(void);
void     Version_PrintBanner(void);

#endif /* VERSION_H_ */
