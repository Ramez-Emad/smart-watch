/*
 * BUZZER_Interface.h
 *		Project: Embedded_GProject
 *  Created on: Dec 21, 2023
 *      Author: Ramez Emad 
 */

#ifndef HAL_BUZZER_BUZZER_INTERFACE_H_
#define HAL_BUZZER_BUZZER_INTERFACE_H_

#include"BUZZER_Cfg.h"


void HBUZZER_voidStartRingTone();

void HBUZZER_voidStopRingTone();

void HBUZZER_voidTurnOn();

void HBUZZER_voidTurnOff();

void playTone(u8 freq , u16 time);

#endif /* HAL_BUZZER_BUZZER_INTERFACE_H_ */
