/*
 * W_Mode.c
 *		Project: Embedded_GProject
 *  Created on: Dec 19, 2023
 *      Author: Ramez Emad 
 */


#define F_CPU 8000000UL

#include"W_MODE.h"
#include"../../App.h"

#include"../../HELP_FUNCTIONS/HF.h"
#include "../../../MCAL/TIMERS/TIMERS_Interface.h"
#include"../../../MCAL/UART/UART_Interface.h"
#include "../../../HAL/LCD/LCD_Interface.h"
#include "../../../HAL/LCD/LCD_Custom_Char_Numbers.h"
#include"../../../MCAL/ADC/ADC_Interface.h"

#include "../../../MCAL/DIO/DIO_Interface.h"


u8* Watch_MODE_clock = "00:00:00\0";
u8* Watch_MODE_date = "00/00/0000\0";
u8 IS_AM = 0;
u8 Flag_Send_To_Mobile = 1;
void CB_WatchMode()
{

	static u16 counter = 0;
	if(counter == 3907)
	{
		counter = 0;
		IncreaseTimeByOneSecond(Watch_MODE_clock , Watch_MODE_date);
		HLCD_voidClearDisplay();
		HLCD_voidGoToPos(LCD_ROW1,LCD_COLUMNS1);
		HLCD_voidSendString(Watch_MODE_clock);
		if( IS_AM )
		{
			HLCD_voidSendCustomChar(Custom_A_Pattern_Number,LCD_ROW1,LCD_COLUMNS10);
			HLCD_voidSendCustomChar(Custom_M_Pattern_Number,LCD_ROW1,LCD_COLUMNS11);
		}
		else
		{
			HLCD_voidSendCustomChar(Custom_P_Pattern_Number,LCD_ROW1,LCD_COLUMNS10);
			HLCD_voidSendCustomChar(Custom_M_Pattern_Number,LCD_ROW1,LCD_COLUMNS11);
		}
		HLCD_voidGoToPos(LCD_ROW1,LCD_COLUMNS14);
		u16 Temp = ( (MADC_u16GetDigitalvalue(0)*5000.0) /1024 ) /10 ;
		if (Temp >= 45 )
		{
			if(Flag_Send_To_Mobile)
				MUART_voidSendStringSyncBlocking("Temperature is very High\r\n");
			HLED_voidTurnOn();
			Flag_Send_To_Mobile = 0;
		}
		else if (Temp < 10)
		{
			if(Flag_Send_To_Mobile)
				MUART_voidSendStringSyncBlocking("Temperature is very Low\r\n");
			HLED_voidTurnOn();
			Flag_Send_To_Mobile = 0;
		}
		else
		{
			if(Flag_Send_To_Mobile == 0)
				MUART_voidSendStringSyncBlocking("Temperature is Normal\r\n");
			Flag_Send_To_Mobile = 1;
			HLED_voidTurnOff();
		}
		HLCD_voidSendNumber(Temp);
		HLCD_voidSendData((u8)(223));
		HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS2);
		HLCD_voidSendString(Watch_MODE_date);

		HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS14);
		HLCD_voidSendString(day_of_week(Watch_MODE_date));

	}
	else counter++;
}


void Set_Current_Time()
{

	HLCD_voidClearDisplay();
	HLCD_voidGoToPos(LCD_ROW1,LCD_COLUMNS5);

	Watch_MODE_clock = (u8 *)malloc(9);  // 8 char + null

	Watch_MODE_date = (u8 *)malloc(11);	// 10 char + null

	u8 *Read = HGPS_GetValidGPRMCSentence();

   HGPS_ExtractTime(Read,Watch_MODE_clock);

   HGPS_ExtractDate(Read,Watch_MODE_date);

   UTC_Plus2(Watch_MODE_clock,Watch_MODE_date);

   IS_AM = convertTo12HourFormat(Watch_MODE_clock);


	MTIMER0_voidInit();
	MTIMER0_voidSetPreloadValue(192);
	MTIMER0_voidSetOVFCallback(&CB_WatchMode);

}

