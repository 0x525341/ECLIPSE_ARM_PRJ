/*
 * L293D_Stepper_motor.c
 *
 *  Created on: 30 нояб. 2026 г.
 *      Author: tramp
 */
#include "L293D_Stepper_motor.h"

static const uint8_t step_sequence[4][4] = {
    {1, 0, 1, 0}, // Шаг 1
    {0, 1, 1, 0}, // Шаг 2
    {0, 1, 0, 1}, // Шаг 3
    {1, 0, 0, 1}  // Шаг 4
};

void L293D_init(L293D_struct *l293d, enum port_name port, uint32_t IN1_Pin, uint32_t IN2_Pin, uint32_t IN3_Pin,uint32_t IN4_Pin, enum pin_pull pull)
{
	l293d->L293D_Port = port;
	l293d->L293D_IN1_Pin= IN1_Pin;
	l293d->L293D_IN2_Pin = IN2_Pin;
	l293d->L293D_IN3_Pin = IN3_Pin;
	l293d->L293D_IN4_Pin = IN4_Pin;
	l293d->current_step = 0;
	l293d->steps_remaining = 0;
	l293d->current_tick = 0;
	l293d->direction = 0;

	port_pin_init(port, IN1_Pin|IN2_Pin|IN3_Pin|IN4_Pin, PIN_MODE_OUTPUT, PIN_TYPE_OUT_PUSHPULL, pull, PIN_SPEED_LOW, PIN_AF_NOT, PIN_RESET);
}

void L293D_stepper_stop(L293D_struct *l293d)
{
	port_pin_reset(l293d->L293D_Port, l293d->L293D_IN1_Pin|l293d->L293D_IN2_Pin|l293d->L293D_IN3_Pin|l293d->L293D_IN4_Pin);
	l293d->steps_remaining = 0;
}

void L293D_stepper_set_step(L293D_struct *l293d)
{
	if (step_sequence[l293d->current_step][0]>0) port_pin_set(l293d->L293D_Port, l293d->L293D_IN1_Pin); else port_pin_reset(l293d->L293D_Port, l293d->L293D_IN1_Pin);
	if (step_sequence[l293d->current_step][1]>0) port_pin_set(l293d->L293D_Port, l293d->L293D_IN2_Pin); else port_pin_reset(l293d->L293D_Port, l293d->L293D_IN2_Pin);
	if (step_sequence[l293d->current_step][2]>0) port_pin_set(l293d->L293D_Port, l293d->L293D_IN3_Pin); else port_pin_reset(l293d->L293D_Port, l293d->L293D_IN3_Pin);
	if (step_sequence[l293d->current_step][3]>0) port_pin_set(l293d->L293D_Port, l293d->L293D_IN4_Pin); else port_pin_reset(l293d->L293D_Port, l293d->L293D_IN4_Pin);
}

void L293D_stepper_step_forward(L293D_struct *l293d)
{
	l293d->current_step++;
	if (l293d->current_step >=4) l293d->current_step =0;
	L293D_stepper_set_step(l293d);
}

void L293D_stepper_step_backward(L293D_struct *l293d)
{
	if (l293d->current_step==0) l293d->current_step = 4;
	l293d->current_step--;
	L293D_stepper_set_step(l293d);
}

bool L293D_stepper_is_busy(L293D_struct *l293d)
{
 if (l293d->steps_remaining > 0)
 {
	 if (get_time() - l293d->current_tick < l293d->step_interval_tick){}
	   else
	   {
	 	  if (l293d->direction){ L293D_stepper_step_forward(l293d);}
	 	  else {L293D_stepper_step_backward(l293d);}
	 	  l293d->steps_remaining--;
	 	  l293d->current_tick = get_time();
	   }
	 return true;
 }
 else return false;
}

void L293D_stepper_start_move(L293D_struct *l293d, bool direction, uint32_t steps, uint32_t step_interval_tick)
{
	 l293d->steps_remaining = steps;
	 l293d->step_interval_tick = step_interval_tick;
	 l293d->current_tick = get_time()-step_interval_tick;
	 l293d->direction = direction;
}
