/*
 * TIMERS_Program.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 16, 2023
 *      Author: Ramez Emad 
 */

#include <avr/interrupt.h>


/****************************************************/
/* Library Directives							    */
/****************************************************/
#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"


/****************************************************/
/* TIMERS Directives							    */
/****************************************************/
#include "TIMERS_Interface.h"
#include "TIMERS_Private.h"
#include "TIMERS_Cfg.h"


#define NULL 0

void (*TIMER2_OVF_CALLBACK)(void) = NULL;

void (*TIMER0_OVF_CALLBACK)(void) = NULL;


void MTIMER0_voidInit()
{
	// Set Wave Generation Mode to Normal Mode
	CLR_BIT(TCCR0,3);
	CLR_BIT(TCCR0,6);

	// Turn on Overflow Interrupt
	SET_BIT(TIMSK,TOIE0_BIT);
	CLR_BIT(TIMSK,OCIE0_BIT);

	// Start Timer by setting its clock
	TCCR0 &= 0b11111000;
	TCCR0 |= TIMER0_CLK_CONFIGURATION;
}


void MTIMER0_voidSetPreloadValue (u8 A_u8NoOfTicks)
{
	TCNT0 = A_u8NoOfTicks;
}

void MTIMER0_voidStopTimer (void)
{
	TCCR0 &= 0b11111000;
}

void MTIMER0_voidSetOVFCallback (void (*A_PtrToFunc)(void))
{
	if (A_PtrToFunc != NULL)
	{
		TIMER0_OVF_CALLBACK = A_PtrToFunc;
	}
}


void __vector_11(void) __attribute__((signal));
void __vector_11(void)
{
	if (TIMER0_OVF_CALLBACK != NULL)
	{
		TIMER0_OVF_CALLBACK();
	}
}





void Timer2_Init() {

	// Set Wave Generation Mode to Normal Mode
	CLR_BIT(TCCR2,3);
	CLR_BIT(TCCR2,6);

	// Turn on Overflow Interrupt
	SET_BIT(TIMSK,6);
	CLR_BIT(TIMSK,7);

	// Start Timer by setting its clock
	TCCR2 &= 0b11111000;
	TCCR2 |= TIMER0_CLK_CONFIGURATION;
}


void Timer2_preload(u8 x)
{
	 TCNT2 = x;
}

void MTIMER2_voidSetOVECallback (void (*A_PtrToFunc)(void))
{
	if (A_PtrToFunc != NULL)
	{
		TIMER2_OVF_CALLBACK = A_PtrToFunc;
	}
}


void __vector_5(void) __attribute__((signal));
void __vector_5(void)
{
	if (TIMER2_OVF_CALLBACK != NULL)
		{
			TIMER2_OVF_CALLBACK();
		}
}

void Timer2_Stop() {
    // Clear CS22, CS21, and CS20 bits to stop the timer (prescaler = 0)
	TCCR2 &= 0b11111000;

}

u8 IsTimer2isrunning(){
	if( (TCCR2 & 0b11111000) == TCCR2)
		return 0;
	else
		return 1;
}

void initTimer1FastPWM8Bit()
{

	// pwm
    SET_BIT(TCCR1A,0);
    CLR_BIT(TCCR1A,1);
    SET_BIT(TCCR1B,3);

    // choose non inverting mode
    SET_BIT(TCCR1A,5);
    CLR_BIT(TCCR1A,4);

    // clock 8 prescaler
    CLR_BIT(TCCR1B,0);
    SET_BIT(TCCR1B,1);
    CLR_BIT(TCCR1B,2);
}


void SetOCR1(u8 x)
{
	OCR1BH = 0;
	OCR1BL = x;
}

void Timer1_Stop()
{
	TCCR1A = 0;
	TCCR1B = 0;
}
