/*
 * io.h
 *
 *  Created on: Sep 4, 2025
 *      Author: jgnoss
 *
 *  updated to adapt to Lely-CANopen stack
 *  on: Dec 2, 2026
 *      by: jgnoss
 *
 */

#ifndef INC_IO_H_
#define INC_IO_H_

#include "device_config.h"

#define MAX_OUTPUTS 4
#define MAX_INPUTS 4


void get_Inputs(dev_config_t *dev);
void get_Outputs(dev_config_t *dev);
void set_Outputs(dev_config_t *dev);

void printInputs(dev_config_t *dev);
void printOutputs(dev_config_t *dev);


#endif /* INC_IO_H_ */
