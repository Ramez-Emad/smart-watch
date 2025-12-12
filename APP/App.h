/*
 * App.h
 *		Project: Embedded_GProject
 *  Created on: Dec 19, 2023
 *      Author: Ramez Emad 
 */

#ifndef APP_APP_H_
#define APP_APP_H_

#include"../Services/Std_Types.h"

#define NormalWatchScreen   0
#define TimerCountingScreen 1
#define TimerFinishedScreen 2

void WelcomeScreenApp();

void InitApp();



void Change_screen();
void Set_screen(u8 x);
u8 Get_screen();


#endif /* APP_APP_H_ */
