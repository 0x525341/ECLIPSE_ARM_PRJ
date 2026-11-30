/*
 * L293D_Stepper_motor.h
 *
 *  Created on: 30 нояб. 2026 г.
 *      Author: tramp
 */

#ifndef CORE_INC_LIB_L293D_STEPPER_MOTOR_H_
#define CORE_INC_LIB_L293D_STEPPER_MOTOR_H_

#include "stdint.h"
#include "stdbool.h"
#include "delay.h"
#include "port.h"

typedef struct {
	uint32_t L293D_Port;	//Порт (GPIOA, GPIOB, etc)
	uint32_t L293D_IN1_Pin;
	uint32_t L293D_IN2_Pin;
	uint32_t L293D_IN3_Pin;
	uint32_t L293D_IN4_Pin;
	uint8_t current_step;
	uint32_t steps_remaining;
	uint32_t current_tick;
	uint32_t step_interval_tick;
	bool direction;
}  L293D_struct;

extern void L293D_init(L293D_struct *l293d, enum port_name port, uint32_t IN1_Pin, uint32_t IN2_Pin, uint32_t IN3_Pin,uint32_t IN4_Pin, enum pin_pull pull);
extern void L293D_stepper_start_move(L293D_struct *l293d, bool direction, uint32_t steps, uint32_t step_interval_tick);
extern void L293D_stepper_stop(L293D_struct *l293d);
extern bool L293D_stepper_is_busy(L293D_struct *l293d);

#endif /* CORE_INC_LIB_L293D_STEPPER_MOTOR_H_ */
