/*
 * ADC_Private.h
 *		Project: Embedded_GProject_Try
 *  Created on: Dec 21, 2023
 *      Author: Ramez Emad 
 */

#ifndef MCAL_ADC_ADC_PRIVATE_H_
#define MCAL_ADC_ADC_PRIVATE_H_


#define ADMUX  (*(volatile u8 *)0x27)
#define ADCSRA (*(volatile u8 *)0x26)
#define ADCH   (*(volatile u8 *)0x25)
#define ADCL   (*(volatile u8 *)0x24)
#define ADCLH  (*(volatile u16 *)0x24)

#define ADC_CHANNEL_MASK 0b11100000

#endif /* MCAL_ADC_ADC_PRIVATE_H_ */
