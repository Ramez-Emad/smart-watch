/*
 * LCD_Cfg.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 15, 2023
 *      Author: Ramez Emad 
 */

#ifndef HAL_LCD_LCD_CFG_H_
#define HAL_LCD_LCD_CFG_H_



#define LCD_DATA_PORT PORTB
#define LCD_CONTROL_PORT PORTA

#define LCD_RS_PIN PIN6
#define LCD_RW_PIN PIN1
#define LCD_E_PIN  PIN7


// 0 --> 4 bit mode
// 1 --> 8 bit mode
#define LCD_DL 1

// 0 --> 1 line
// 1 --> 2 line
#define LCD_NO_OF_LINES 1

// 0 --> 5*7
// 1 --> 5*10
#define LCD_CHAR_FONT 0

// 0 --> OFF
// 1 --> ON
#define LCD_DISPLAY_ON 1

// 0 --> OFF
// 1 --> ON
#define LCD_CURSOR_DISPLAY 0

// 0 --> OFF
// 1 --> ON
#define LCD_CURSOR_BLINK 0


// 0 --> Right to left
// 1 --> Left to right
#define LCD_Data_Direction 1

#define LCD_DATA_SHIFT 0

#endif /* HAL_LCD_LCD_CFG_H_ */
