/*
 * device_config.h
 *
 *  Created on: Nov 23, 2025
 *      Author: jgnoss
 *
 *  changed to adapt to Lely-CANopen stack
 *  on: Dec 2, 2026
 *      by: jgnoss
 *
 */

#ifndef DEVICE_CONFIG_H_
#define DEVICE_CONFIG_H_

#include <stdint.h>
#include <stdbool.h>

#define DEV_CFG_MAGIC       0x434F3434UL  /* 'CO81' */
#define DEV_CFG_SCHEMA_VER  1U

/* Non-volatile settings persisted in EEPROM (Object 0x1010:01 'save') */
typedef struct {
    uint32_t magic;
    uint16_t schema_ver;
    uint8_t  node_id;             /* CANopen Node-ID (1..127) */
    uint8_t  reserved;
    uint16_t bitrate_kbps;        /* 125, 250, 500, 1000 */
    uint16_t heartbeat_ms;        /* 0x1017:00 Producer Heartbeat Time */
    uint8_t  polarity_in;         /* 0x6002:01 Digital Input Polarity (8 bits) */
    uint8_t  polarity_out;     /* 0x6202:01..02 Digital Output Polarity (10 bits) */
    uint8_t  fault_mode_out;   /* 0x6206:01..02 Output behavior on CAN bus fault */
    uint8_t  fault_val_out;    /* 0x6207:01..02 Safe output state on CAN bus fault */
    uint16_t crc16;               /* Integrity checksum over non-volatile fields */
} dev_nvm_t;

/* Volatile real-time process image (updated every control loop & mapped to PDOs) */
typedef struct {
    uint8_t  raw_di;              /* Debounced physical input pins (DI0..DI7) */
    uint8_t  di_bank;            /* 0x6000:01 Polarity-adjusted inputs (TPDO1) */
    uint8_t  do_bank;          /* 0x6200:01..02 Commanded outputs (RPDO1) */
    uint8_t  applied_do;       /* Actual polarity/fault-adjusted GPIO states */
    uint8_t  error_register;      /* 0x1001:00 CANopen Error Register */
    bool     bus_fault_active;    /* True when NMT is Stopped/Pre-Op or Heartbeat lost */
} dev_io_t;

/* Complete object-style device container */
typedef struct {
    dev_nvm_t nvm;                /* Persisted in EEPROM */
    dev_io_t  io;                 /* Live cyclic process image */
} dev_config_t;


extern dev_config_t dev_config;

int init_config(dev_config_t *c);
int read_config(dev_config_t *c);
int write_config(dev_config_t *c);
int resetDeviceConfig(dev_config_t *c);
int print_config(dev_config_t *c);
void update_outputs_safe_state(dev_config_t *c);

#endif /* DEVICE_CONFIG_H_ */

