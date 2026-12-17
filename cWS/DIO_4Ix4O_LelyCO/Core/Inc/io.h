/*
 * io.h
 *
 *  Created on: Sep 4, 2025
 *      Author: jgnoss
 */

#ifndef INC_IO_H_
#define INC_IO_H_

#define MAX_OUTPUTS 4
#define MAX_INPUTS 4


void get_Inputs(void);
void set_EnableInputs(uint8_t how);
void get_Outputs(void);
void set_Outputs(void);

void printInputs(void);
void printOutputs(void);

uint8_t IO_ReadInputsMask(void);          /* Returns bits 0..3 raw GPIO state */
void    IO_WriteOutputsMask(uint8_t mask); /* Drives bits 0..3 physical GPIO pins */


#endif /* INC_IO_H_ */
