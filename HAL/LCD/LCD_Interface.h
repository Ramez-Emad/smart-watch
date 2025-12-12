/*
 * LCD_Interface.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 15, 2023
 *      Author: Ramez Emad 
 */

#ifndef HAL_LCD_LCD_INTERFACE_H_
#define HAL_LCD_LCD_INTERFACE_H_

#include"LCD_Cfg.h"
#include"LCD_Private.h"
#include "../../Services/Std_Types.h"




typedef enum
{
	LCD_ROW1 = 0,
	LCD_ROW2
}LCD_ROWS;

typedef enum
{
	LCD_COLUMNS1 = 0,
	LCD_COLUMNS2,
	LCD_COLUMNS3,
	LCD_COLUMNS4,
	LCD_COLUMNS5,
	LCD_COLUMNS6,
	LCD_COLUMNS7,
	LCD_COLUMNS8,
	LCD_COLUMNS9,
	LCD_COLUMNS10,
	LCD_COLUMNS11,
	LCD_COLUMNS12,
	LCD_COLUMNS13,
	LCD_COLUMNS14,
	LCD_COLUMNS15,
	LCD_COLUMNS16,
}LCD_COLUMNS;

void HLCD_voidSendCommand(u8 A_u8Command);

void HLCD_voidSendData(u8 A_u8Data);

void HLCD_voidInit(void);

void HLCD_voidSendString (u8 *A_Pu8String);

void HLCD_voidSendNumber(u32 A_u32Number);

void HLCD_voidSendFloatNumber(f32  A_f32Number);
void HLCD_voidClearDisplay(void);

void HLCD_voidGoToPos (LCD_ROWS A_LcdRowNo,LCD_COLUMNS A_LcdColNo);

void HLCD_voidSaveCustomChar(u8 *PatternArr ,u8 PatternNumber);
void HLCD_voidSendCustomChar(u8 PatternNumber,LCD_ROWS A_LcdRowNo,LCD_COLUMNS A_LcdColNo);
void HLCD_voidTurnOffCursor();
void HLCD_voidTurnOnCursor();
void HLCD_voidShiftDisplayLeft();

#endif /* HAL_LCD_LCD_INTERFACE_H_ */
