/*
 * TIMERS_Private.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 16, 2023
 *      Author: Ramez Emad 
 */

#ifndef MCAL_TIMERS_TIMERS_PRIVATE_H_
#define MCAL_TIMERS_TIMERS_PRIVATE_H_



#define TCCR1A (*(volatile u8 *)0x4F)
#define TCCR1B (*(volatile u8 *)0x4E)

#define OCR1BL (*(volatile u8 *)0x48)
#define OCR1BH (*(volatile u8 *)0x49)

#define TCCR0 (*(volatile u8 *)0x53)
#define TCNT0 (*(volatile u8 *)0x52)
#define TIMSK (*(volatile u8 *)0x59)


#define TCCR2 (*(volatile u8 *)0x45)
#define TCNT2 (*(volatile u8 *)0x44)


#define OCIE0_BIT 1
#define TOIE0_BIT 0


#define NORMAL_MODE        0
#define PHASE_CORRECT_MODE 1
#define CTC_MODE    	   2
#define FAST_PWM_MODE      3



#define NORMAL_DIO_PIN    0
#define TOGGLE_CTC	      1
#define CLEAR_CTC	      2
#define SET_CTC	          3

#define INVERTING_PWM     3
#define NONINVERTING_PWM  2

#endif /* MCAL_TIMERS_TIMERS_PRIVATE_H_ */
