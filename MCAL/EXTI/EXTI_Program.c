/*
 * EXTI_Program.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 16, 2023
 *      Author: Ramez Emad 
 */


/****************************************************/
/* Library Directives							    */
/****************************************************/
#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"

#include "EXTI_Interface.h"
#include "EXTI_Private.h"


#include "../DIO/DIO_Interface.h"

#define NULL 0
void(*EXTI0_Callback)(void) = NULL;
void(*EXTI1_Callback)(void) = NULL;
void(*EXTI2_Callback)(void) = NULL;

void MEXTI_voidConfig (EXTI_ID A_EXTI_ID, EXTI_SENSE_MODE A_EXTI_SENSE_MODE)
{
	if ((A_EXTI_ID<= EXTI2) && (A_EXTI_SENSE_MODE <= RISING_EDGE))
	{
		switch (A_EXTI_ID)
		{
		case EXTI0:
					MCUCR &= ~(SENSE_MODE_MASK << EXTI0_SENSE_MODE_BITS);
					MCUCR |= (A_EXTI_SENSE_MODE << EXTI0_SENSE_MODE_BITS);
					break;
		case EXTI1:
					MCUCR &= ~(SENSE_MODE_MASK << EXTI1_SENSE_MODE_BITS);
					MCUCR |= (A_EXTI_SENSE_MODE << EXTI1_SENSE_MODE_BITS);
					break;
		case EXTI2:
					switch (A_EXTI_SENSE_MODE)
					{
					case FALLING_EDGE: CLR_BIT(MCUCSR,EXTI2_SENSE_MODE_BITS); break;
					case RISING_EDGE:  SET_BIT(MCUCSR,EXTI2_SENSE_MODE_BITS); break;
					default: break;
					}
					break;
		}
	}
}


void MEXTI_voidEnable(EXTI_ID A_EXTI_ID)
{
	if ((A_EXTI_ID<= EXTI2))
	{
		switch (A_EXTI_ID)
		{
		case EXTI0:
					MDIO_voidSetPinDirection(PORTD,PIN2,DIO_INPUT);
					MDIO_voidSetPinStatus(PORTD,PIN2,DIO_PULLUP);
					SET_BIT(GICR,EXTI0_ENABLE_BIT);
					break;
		case EXTI1:
					MDIO_voidSetPinDirection(PORTD,PIN3,DIO_INPUT);
					MDIO_voidSetPinStatus(PORTD,PIN3,DIO_PULLUP);
					SET_BIT(GICR,EXTI1_ENABLE_BIT);
					break;
		case EXTI2:
					MDIO_voidSetPinDirection(PORTB,PIN2,DIO_INPUT);
					MDIO_voidSetPinStatus(PORTB,PIN2,DIO_PULLUP);
					SET_BIT(GICR,EXTI2_ENABLE_BIT);
					break;
		}
	}
}

void MEXTI_voidDisable(EXTI_ID A_EXTI_ID)
{
	if ((A_EXTI_ID<= EXTI2))
	{
		switch (A_EXTI_ID)
		{
		case EXTI0:
					CLR_BIT(GICR,EXTI0_ENABLE_BIT);
					break;
		case EXTI1:
					CLR_BIT(GICR,EXTI1_ENABLE_BIT);
					break;
		case EXTI2:
					CLR_BIT(GICR,EXTI2_ENABLE_BIT);
					break;
		}
	}
}

void MEXTI_voidClearFlag (EXTI_ID A_EXTI_ID)
{
	if ((A_EXTI_ID<= EXTI2))
	{
		switch (A_EXTI_ID)
		{
		case EXTI0:
					SET_BIT(GIFR,EXTI0_FLAG_BIT);
					break;
		case EXTI1:
					SET_BIT(GIFR,EXTI1_FLAG_BIT);
					break;
		case EXTI2:
					SET_BIT(GIFR,EXTI2_FLAG_BIT);
					break;
		}
	}
}


void MEXTI_voidSetCallBack (EXTI_ID A_EXTI_ID, void(*ptrToFunc)(void))
{
	if ((A_EXTI_ID<= EXTI2)&&(ptrToFunc != NULL))
	{
		switch (A_EXTI_ID)
		{
		case EXTI0:
					EXTI0_Callback = ptrToFunc;
					break;
		case EXTI1:
					EXTI1_Callback = ptrToFunc;
					break;
		case EXTI2:
					EXTI2_Callback = ptrToFunc;
					break;
		}
	}
}

void __vector_1(void) __attribute__((signal));
void __vector_1(void)
{
	if (EXTI0_Callback != NULL)
	{
		EXTI0_Callback();
	}
}

void __vector_2(void) __attribute__((signal));
void __vector_2(void)
{
	if (EXTI1_Callback != NULL)
	{
		EXTI1_Callback();
	}
}

void __vector_3(void) __attribute__((signal));
void __vector_3(void)
{
	if (EXTI2_Callback != NULL)
	{
		EXTI2_Callback();
	}
}
