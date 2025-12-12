/*
 * TIMERS_Interface.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 16, 2023
 *      Author: Ramez Emad 
 */

#ifndef MCAL_TIMERS_TIMERS_INTERFACE_H_
#define MCAL_TIMERS_TIMERS_INTERFACE_H_


#include"TIMERS_Cfg.h"

void MTIMER0_voidInit (void);
void MTIMER0_voidSetPreloadValue (u8 A_u8NoOfTicks);
void MTIMER0_voidSetOVFCallback (void (*A_PtrToFunc)(void));
void MTIMER0_voidStopTimer (void);

void Timer2_Init();
void Timer2_preload(u8 x);
void MTIMER2_voidSetOVECallback (void (*A_PtrToFunc)(void));
void Timer2_Stop() ;
u8 IsTimer2isrunning();

void initTimer1FastPWM8Bit();
void SetOCR1(u8 x);
void Timer1_Stop() ;

#endif /* MCAL_TIMERS_TIMERS_INTERFACE_H_ */
