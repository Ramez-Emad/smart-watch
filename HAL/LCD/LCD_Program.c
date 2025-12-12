/*
 * LCD_Program.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 15, 2023
 *      Author: Ramez Emad 
 */

#define F_CPU 8000000UL

#include <util/delay.h>

#include "../../MCAL/DIO/DIO_Interface.h"
#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"

#include "LCD_Interface.h"
#include "LCD_Private.h"
#include "LCD_Cfg.h"


void HLCD_voidSendCommand(u8 A_u8Command)
{
	// RS - > 0   RW -> 0
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_RS_PIN,DIO_RESET);

	// Set Data Port with the command
	 MDIO_voidSetPortValue(LCD_DATA_PORT, A_u8Command);

	// Set Pulse on E Pin with 2ms delay
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_E_PIN,DIO_SET);
	 _delay_ms(2);
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_E_PIN,DIO_RESET);
	 _delay_ms(2);
}

void HLCD_voidSendData(u8 A_u8Data)
{
	// RS - > 1   RW -> 0
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_RS_PIN,DIO_SET);

	// Set Data Port with the command
	 MDIO_voidSetPortValue(LCD_DATA_PORT, A_u8Data);
	// Set Pulse on E Pin with 2ms delay
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_E_PIN,DIO_SET);
	 _delay_ms(2);
	 MDIO_voidSetPinStatus(LCD_CONTROL_PORT,LCD_E_PIN,DIO_RESET);
	 _delay_ms(2);
}

void HLCD_voidInit(void)
{
	// wait for more than 30 MS
	 _delay_ms(32);
	// Function set command
	 HLCD_voidSendCommand(FUNCTION_SET);
	// wait for more than 39 us
	 _delay_ms(1);
	// Display on/off control
	 HLCD_voidSendCommand(DISPLAY_ON_OFF_CONTROL);
	// wait for more than 39 us
	 _delay_ms(1);
	// Display clear
	 HLCD_voidSendCommand(DISPLAY_CLEAR);
	// wait for more than 1.53 MS
	 _delay_ms(2);
	// Entry mode set
	 HLCD_voidSendCommand(ENTRY_MODE_SET);
}

void HLCD_voidSendString (u8 *A_Pu8String )
{
	while(*A_Pu8String >0)
		HLCD_voidSendData(*A_Pu8String++);
}

void HLCD_voidSendNumber(u32  A_u32Number)
{
	if(A_u32Number == 0)
	{
		HLCD_voidSendData(48);
		return;
	}
	u32 temp = 1;
	while(A_u32Number != 0)
	{
		temp = (temp*10) + (A_u32Number%10);
		A_u32Number/=10;
	}
	while(temp != 1)
	{
		HLCD_voidSendData(48 + (temp%10));
		temp/=10;
	}
}

void HLCD_voidSendFloatNumber(f32  A_f32Number)
{

	HLCD_voidSendNumber((int)A_f32Number);
	HLCD_voidSendData('.');
	HLCD_voidSendNumber((A_f32Number - (int) A_f32Number)*1000);
}
void HLCD_voidClearDisplay(void)
{
	// Display clear
	 HLCD_voidSendCommand(DISPLAY_CLEAR);
	// wait for more than 1.53 MS
	 _delay_ms(2);
}


void HLCD_voidGoToPos (LCD_ROWS A_LcdRowNo,LCD_COLUMNS A_LcdColNo)
{
	switch (A_LcdRowNo)
	{
	case LCD_ROW1: HLCD_voidSendCommand(LCD_DDRAM_ADDRESS | (A_LcdColNo + FIRST_ROW_START)); break;
	case LCD_ROW2: HLCD_voidSendCommand(LCD_DDRAM_ADDRESS | (A_LcdColNo + SECOND_ROW_START)); break;
	default: break;
	}
	_delay_ms(1);
}


void HLCD_voidSaveCustomChar(u8 *PatternArr ,u8 PatternNumber)
{
	u8 local_u8CGRAMAddress = PatternNumber*8;
	SET_BIT(local_u8CGRAMAddress,6);

	HLCD_voidSendCommand(local_u8CGRAMAddress);

	for(u8 i = 0 ; i < 8 ;i++)
	{
		HLCD_voidSendData(PatternArr[i]);
	}


}

void HLCD_voidSendCustomChar(u8 PatternNumber,LCD_ROWS A_LcdRowNo,LCD_COLUMNS A_LcdColNo)
{

	HLCD_voidGoToPos(A_LcdRowNo,A_LcdColNo);
	HLCD_voidSendData(PatternNumber);

}

void HLCD_voidTurnOffCursor()
{
	HLCD_voidSendCommand((CONC_BIT(0,0,0,0,1,LCD_DISPLAY_ON,0, 0)));
}

void HLCD_voidTurnOnCursor()
{
	HLCD_voidSendCommand((CONC_BIT(0,0,0,0,1,LCD_DISPLAY_ON,1, 1)));
}

void HLCD_voidShiftDisplayLeft()
{
	HLCD_voidSendCommand(0x18);
}
