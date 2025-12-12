/*
 * HF.h
 *		Project: Embedded_GProject
 *  Created on: Dec 19, 2023
 *      Author: Ramez Emad 
 */

#ifndef APP_HELP_FUNCTIONS_HF_H_
#define APP_HELP_FUNCTIONS_HF_H_

#include "../../Services/Std_Types.h"

void GetTimeFromUserForTimerMode( u8* s);
u8* AMTM_StringSetTime_PART(u8 IsHours);

void IncreaseTimeByOneSecond(u8 Local_Time[] , u8 Date[]);
void DecreaseTimeByOneSecond(u8 Local_Time[]);


#endif /* APP_HELP_FUNCTIONS_HF_H_ */
