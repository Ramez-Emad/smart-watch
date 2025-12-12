/*
 * LED_Program.c
 *		Project: Embedded_GProject
 *  Created on: Dec 21, 2023
 *      Author: Ramez Emad 
 */

#define F_CPU 8000000UL

#include<util/delay.h>

#include"LED_Interface.h"

#include"../../MCAL/DIO/DIO_Interface.h"


void HLED_voidTurnOff()
{
	MDIO_voidSetPinStatus(LED_PORT,LED_PIN,DIO_RESET);
}


void HLED_voidTurnOn()
{
	MDIO_voidSetPinStatus(LED_PORT,LED_PIN,DIO_SET);
}
