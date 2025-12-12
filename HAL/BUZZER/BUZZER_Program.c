/*
 * BUZZER_Program.c
 *		Project: Embedded_GProject
 *  Created on: Dec 21, 2023
 *      Author: Ramez Emad 
 */

#define F_CPU 8000000UL

#include"../../APP/App.h"
#include <util/delay.h>
#include"BUZZER_Interface.h"
#include"../../MCAL/DIO/DIO_Interface.h"
#include"../../MCAL/TIMERS/TIMERS_Interface.h"

void playTone(u8 freq , u16 time)
{
	SetOCR1(freq);
	_delay_ms(time);
}


void HBUZZER_voidStartRingTone()
{
	initTimer1FastPWM8Bit();
}

void HBUZZER_voidStopRingTone()
{
	Timer1_Stop();
	MDIO_voidSetPinStatus(BuzzerPort,BuzzerPin,DIO_RESET);
}


void HBUZZER_voidTurnOn()
{
	MDIO_voidSetPinStatus(BuzzerPort,BuzzerPin,DIO_SET);
}


void HBUZZER_voidTurnOff()
{
	MDIO_voidSetPinStatus(BuzzerPort,BuzzerPin,DIO_RESET);
}
