/*
 * main.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 15, 2023
 *      Author: Ramez Emad
 */





#define F_CPU 8000000UL
#include<util/delay.h>

#include"APP/App.h"

int main()
{
	// Function declared in App.h
	InitApp();

	// Function declared in App.h
	WelcomeScreenApp();


	while(1)
	{

	}
	return 0;
}
