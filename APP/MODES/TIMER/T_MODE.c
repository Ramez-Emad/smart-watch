/*
 * T_MODE_Interface.c
 *		Project: Embedded_GProject
 *  Created on: Dec 18, 2023
 *      Author: Ramez Emad 
 */

#define F_CPU 8000000UL

#include"T_MODE.h"
#include"../../App.h"
#include"../../HELP_FUNCTIONS/HF.h"
#include "../../../MCAL/TIMERS/TIMERS_Interface.h"
#include "../../../MCAL/DIO/DIO_Interface.h"
#include "../../../HAL/LCD/LCD_Interface.h"
#include "../../../HAL/LCD/LCD_Custom_Char_Numbers.h"
#include"../../../MCAL/UART/UART_Interface.h"
#include<util/delay.h>

#define NULL 0
u8 *T_MODE_Global_Time = NULL;
u8 *T_MODE_Original_Time = NULL;


void CB_TimerMode()
{
	static u16 counter = 0;
	if(counter == 3907)
	{
		counter = 0;
		if (strcmp(T_MODE_Global_Time, "00:00:00") == 0)
		{
			Timer2_Stop();
			T_MODE_Finished();
		}
		if(Get_screen()==TimerCountingScreen)
		{
			HLCD_voidClearDisplay();
			HLCD_voidGoToPos(LCD_ROW1,LCD_COLUMNS5);
			HLCD_voidSendString(T_MODE_Global_Time);
		}
		DecreaseTimeByOneSecond(T_MODE_Global_Time);
	}
	else counter++;
}

void Timer_Mode_WelcomeScreen()
{
	HLCD_voidClearDisplay();
	if(IsTimer2isrunning())
		return;
	HLCD_voidSendString("   Welcome To");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS1);
	HLCD_voidSendString("  Timer Mode");
	HLCD_voidSendCustomChar(Timer_Symbol_Pattern_Number,LCD_ROW2 , LCD_COLUMNS14);

	_delay_ms(1500);
	 for (int i = 0; i < 30; ++i) {
		HLCD_voidSendCommand(0x18);
		_delay_ms(100);
	 }
	 Timer_MODE_SetTime();
}

void Timer_MODE_SetTime()
{
	T_MODE_Global_Time = (u8 *)malloc(9); // Assuming 8 characters for time + null terminator
	T_MODE_Original_Time = (u8 *)malloc(9);

 	GetTimeFromUserForTimerMode(T_MODE_Global_Time);

	strcpy(T_MODE_Original_Time, T_MODE_Global_Time);

	Timer2_Init();
	Timer2_preload(192);
	MTIMER2_voidSetOVECallback(&CB_TimerMode);
}


void T_MODE_Finished()
{
	MUART_voidSendStringSyncBlocking("Time Is Finished\r\n");
	MTIMER0_voidStopTimer();
	Set_screen(TimerFinishedScreen);
	HLCD_voidClearDisplay();
	HLCD_voidSendString("Time : ");
	HLCD_voidSendString(T_MODE_Original_Time);
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS5);
	HLCD_voidSendString(" Is finished");
	HBUZZER_voidTurnOn();
	HLED_voidTurnOn();
}
