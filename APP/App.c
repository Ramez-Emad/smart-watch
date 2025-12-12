/*
 * App.c
 *		Project: Embedded_GProject
 *  Created on: Dec 19, 2023
 *      Author: Ramez Emad 
 */

#include"App.h"

#define F_CPU 8000000UL

#include<util/delay.h>

/****************************************************/
/* 				Library Directives				    */
/****************************************************/
#include"../Services/Std_Types.h"
#include"../Services/Bit_Math.h"

/****************************************************/
/* 				DIO Directives				 	    */
/****************************************************/
#include"../MCAL/DIO/DIO_Interface.h"

/****************************************************/
/* 				LCD Directives				 	    */
/****************************************************/
#include"../HAL/LCD/LCD_Interface.h"
#include"../HAL/LCD/LCD_Custom_Char_Data.h"
#include"../HAL/LCD/LCD_Custom_Char_Numbers.h"

/****************************************************/
/* 				KEYPAD Directives			 	    */
/****************************************************/
#include"../HAL/KEYPAD/KEYPAD_Interface.h"

/****************************************************/
/* 				UART Directives				 	    */
/****************************************************/
#include"../MCAL/UART/UART_Interface.h"

/****************************************************/
/* 				EXTI Directives				 	    */
/****************************************************/
#include"../MCAL/EXTI/EXTI_Interface.h"


#include"../HAL/BUZZER/BUZZER_Interface.h"
#include"../HAL/LED/LED_Interface.h"

u8 Choose_screen = NormalWatchScreen;


// Interrupt for silent
void CB_EXTI0()
{
	if(Get_screen() == TimerFinishedScreen)
	{
		HBUZZER_voidTurnOff();
		HLED_voidTurnOff();
		Set_screen(NormalWatchScreen);
		Set_Current_Time();
	}
	else if(Get_screen() == TimerCountingScreen)
	{
		Timer2_Stop();
		Change_screen();
		Set_Current_Time();
	}
	else
	{
		Timer2_Stop();
	}
}

// Interrupt for change mode
void CB_EXTI1()
{
	Change_screen();
	if(Choose_screen == NormalWatchScreen)
	{
		Set_Current_Time();
	}
	else if(Choose_screen == TimerCountingScreen)
	{
		MTIMER0_voidStopTimer();
		Timer_Mode_WelcomeScreen();
	}
}


void InitApp()
{
	// MCAl Layer - Digital Input/Output
		//	-Set Ports Direction
		//	-Set Ports Value
	MDIO_voidInit();

	// HAL Layer - LCD
		//	-Init LCD
	HLCD_voidInit();
	HLCD_voidSaveCustomChar(Timer_Symbol,Timer_Symbol_Pattern_Number);
	HLCD_voidSaveCustomChar(Smile_Symbol,Smile_Symbol_Pattern_Number);
	HLCD_voidSaveCustomChar(Custom_A,Custom_A_Pattern_Number);
	HLCD_voidSaveCustomChar(Custom_P,Custom_P_Pattern_Number);
	HLCD_voidSaveCustomChar(Custom_M,Custom_M_Pattern_Number);

	// MCAL layer - UART Universal Asynchronous Receiver/Transmitter
		// - Init UART
			//	-Use in Project To receive data from GPS module
			//   and Send Data to bluetooth module
	MUART_voidInit();

	MADC_voidInit();

	// Function declared in T_MODE.h
		// use to Get some information From GPS
	Set_Current_Time();

	// MCAL EXTI External Interrupt
		// Enable External Interrupt 0 INT0
	MEXTI_voidEnable(EXTI0);
		//Set Callback for External Interrupt 0 INT0
	MEXTI_voidSetCallBack(EXTI0,&CB_EXTI0);
		// Enable External Interrupt 1 INT1
	MEXTI_voidEnable(EXTI1);
		//Set Callback for External Interrupt 1 INT1
	MEXTI_voidSetCallBack(EXTI1,&CB_EXTI1);

}



void WelcomeScreenApp()
{
	HBUZZER_voidStartRingTone();
	// clear display
	HLCD_voidClearDisplay();

	HBUZZER_voidStartRingTone();
	HLCD_voidSendCustomChar(Smile_Symbol_Pattern_Number,LCD_ROW1,LCD_COLUMNS2);


	// force cursor to go specific position
	HLCD_voidGoToPos(LCD_ROW1,LCD_COLUMNS4);

	// print string
	HLCD_voidSendString("Welcome To");

	// force cursor to go specific position
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS5);

	// print string
	HLCD_voidSendString("Our Watch");
	HLCD_voidSendCustomChar(Smile_Symbol_Pattern_Number,LCD_ROW2,LCD_COLUMNS15);


	// wait for 1.5 sec
	_delay_ms(1500);

	// shift display left
	u8 sec = 15;
	u8 freq = 100;
	while(sec--)
	{
		HLCD_voidShiftDisplayLeft();
		if(sec&1)freq=50;
		else freq =250;
		playTone(freq,300);
	}
	HBUZZER_voidStopRingTone();
	// MCAL - Global Interrupt
		//	Enable global Interrupt
	MGI_voidEnable();
}



void Set_screen(u8 x)
{
	Choose_screen = x;
}


void Change_screen()
{
	Choose_screen ^=1;
}


u8 Get_screen()
{

	return Choose_screen;
}
