/*
 * KEYPAD_Cfg.h
 *		Project: Embedded_GProject
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */

#ifndef HAL_KEYPAD_KEYPAD_CFG_H_
#define HAL_KEYPAD_KEYPAD_CFG_H_

#include "../../Services/Std_Types.h"

#define KEYPAD_PORT PORTC

#define ROW_NO 4
#define COL_NO 3

u8 Global_u8ArrOfKeyValues [ROW_NO][COL_NO]={
											 {'7','8','9'},
											 {'4','5','6'},
											 {'1','2','3'},
											 {'C','0','='}
											};


#define ROW0	PIN0
#define ROW1	PIN1
#define ROW2	PIN2
#define ROW3	PIN3

#define COL0	PIN4
#define COL1	PIN5
#define COL2	PIN6
//#define COL3	PIN7

#define KEYPAD_ROWS {ROW0,ROW1,ROW2,ROW3}
#define KEYPAD_COLS {COL0,COL1,COL2}

#endif /* HAL_KEYPAD_KEYPAD_CFG_H_ */
