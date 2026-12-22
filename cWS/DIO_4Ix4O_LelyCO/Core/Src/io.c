/*
 * io.c
 *
 *  Created on: Sep 4, 2025
 *      Author: jgnoss
 *
 *  updated to adapt to Lely-CANopen stack
 *  on: Dec 2, 2026
 *      by: jgnoss
 *
 */

#include "main.h"

#define DI_GPIO_Port GPIOB
uint32_t DI_PIN_MASK = 0x0F;//(DI_01_Pin GPIO_PIN_0 | DI_02_Pin GPIO_PIN_1 | DI_04_Pin GPIO_PIN_2 | DI_03_Pin GPIO_PIN_3);


void set_EnableInputs(uint8_t how) {
	HAL_GPIO_WritePin(DIn_En_GPIO_Port, DIn_En_Pin, how);
}

void printInputs(dev_config_t *dev)
{
    if (!dev || (debug_Level & DL_IO) != DL_IO) {
        return;
    }

    dbg_printf(&jg_uart1, DL_IO, "Inputs (raw=0x%02X, logical/CAN=0x%02X)\r\n",
               dev->io.raw_di, dev->io.di_bank);

    for (int i = 0; i < MAX_INPUTS; i++) {
        dbg_printf(&jg_uart1, DL_IO, "%d ", (dev->io.di_bank & (1U << i)) ? 1 : 0);
    }
    dbg_printf(&jg_uart1, DL_IO, "\r\n");

    uint16_t dd = (uint16_t)((GPIOB->IDR & 0x03FCU) >> 2);
    for (int i = 0; i < MAX_INPUTS; i++) {
        dbg_printf(&jg_uart1, DL_IO, "%d ", (dd & (1U << i)) ? 1 : 0);
    }
    dbg_printf(&jg_uart1, DL_IO, "\r\n");
}

void printOutputs(dev_config_t *dev)
{
    if (!dev || (debug_Level & DL_IO) != DL_IO) {
        return;
    }

    uint8_t logical_out = dev->io.do_bank & 0x0FU;
    uint8_t applied_out = dev->io.applied_do & 0x0FU;

    dbg_printf(&jg_uart1, DL_IO, "Outputs (cmd=0x%02X, applied=0x%02X)\r\n",
               logical_out, applied_out);

    for (int i = 0; i < MAX_OUTPUTS; i++) {
        dbg_printf(&jg_uart1, DL_IO, "%d ", (applied_out & (1U << i)) ? 1 : 0);
    }
    dbg_printf(&jg_uart1, DL_IO, "\r\n");
}


void get_Inputs(dev_config_t *dev)
{
    if (!dev) {
        return;
    }

    uint8_t raw = 0;
    if (HAL_GPIO_ReadPin(DI_01_GPIO_Port, DI_01_Pin) == GPIO_PIN_RESET) { raw |= (1U << 0); }
    if (HAL_GPIO_ReadPin(DI_02_GPIO_Port, DI_02_Pin) == GPIO_PIN_RESET) { raw |= (1U << 1); }
    if (HAL_GPIO_ReadPin(DI_03_GPIO_Port, DI_03_Pin) == GPIO_PIN_RESET) { raw |= (1U << 2); }
    if (HAL_GPIO_ReadPin(DI_04_GPIO_Port, DI_04_Pin) == GPIO_PIN_RESET) { raw |= (1U << 3); }

    dev->io.raw_di   = raw;
    dev->io.di_bank = (uint8_t)((raw ^ dev->nvm.polarity_in) & 0x0FU);
}


void get_Outputs(dev_config_t *dev)
{
    if (!dev) {
        return;
    }

    uint8_t hw_out = 0;
    if (HAL_GPIO_ReadPin(DO_01_GPIO_Port, DO_01_Pin) == GPIO_PIN_SET) { hw_out |= (1U << 0); }
    if (HAL_GPIO_ReadPin(DO_02_GPIO_Port, DO_02_Pin) == GPIO_PIN_SET) { hw_out |= (1U << 1); }
    if (HAL_GPIO_ReadPin(DO_03_GPIO_Port, DO_03_Pin) == GPIO_PIN_SET) { hw_out |= (1U << 2); }
    if (HAL_GPIO_ReadPin(DO_04_GPIO_Port, DO_04_Pin) == GPIO_PIN_SET) { hw_out |= (1U << 3); }

    dev->io.applied_do = hw_out;
    dbg_printf(&jg_uart1, DL_IO, "get_Outputs : 0x%02X\r\n", hw_out);
}

void set_Outputs(dev_config_t *dev)
{
    if (!dev) {
        return;
    }

    update_outputs_safe_state(dev);
    uint8_t out = dev->io.applied_do & 0x0FU;

    HAL_GPIO_WritePin(DO_01_GPIO_Port, DO_01_Pin, (out & (1U << 0)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DO_02_GPIO_Port, DO_02_Pin, (out & (1U << 1)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DO_03_GPIO_Port, DO_03_Pin, (out & (1U << 2)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DO_04_GPIO_Port, DO_04_Pin, (out & (1U << 3)) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    dbg_printf(&jg_uart1, DL_IO, "set_Outputs : 0x%02X\r\n", out);
}

