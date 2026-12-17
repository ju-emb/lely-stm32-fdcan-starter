/*
 * device_config.h
 *
 *  Created on: Nov 23, 2025
 *      Author: jgnoss
 */

#ifndef INC_DEVICE_CONFIG_H_
#define INC_DEVICE_CONFIG_H_

#include <stdint.h>

#define DEV_CFG_MAGIC       0x4C454C59UL  /* "LELY" */
#define DEV_CFG_VERSION     1U
#define DEV_DEFAULT_NODE_ID 12U           /* Default Node-ID if EEPROM is blank */
#define DEV_ADDR            0x50

typedef struct {
    uint32_t magic;
    uint8_t  version;
    uint8_t  node_id;        /* CANopen Node-ID (1..127) */
    uint16_t heartbeat_ms;   /* Object 0x1017:00 Producer Heartbeat Time */
    uint8_t  in_polarity;    /* Object 0x6002:01 (bits 0..3: 1 = active-low) */
    uint8_t  out_polarity;   /* Object 0x6202:01 (bits 0..3: 1 = active-low) */
} dev_config_t;

int read_config(dev_config_t *c);
int write_config(dev_config_t *c);
int resetDeviceConfig(dev_config_t *c);
int print_config(dev_config_t *c);

#endif /* INC_DEVICE_CONFIG_H_ */

