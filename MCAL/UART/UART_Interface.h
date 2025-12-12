/*
 * UART_Interface.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */

#ifndef MCAL_UART_UART_INTERFACE_H_
#define MCAL_UART_UART_INTERFACE_H_

/****************************************************/
/* Library Directives							    */
/****************************************************/
#include "../../Services/Std_Types.h"

void MUART_voidInit(void);

u8 MUART_u8ReadByteSyncBlocking (void);

u8* MUART_u8ReadStringSyncBlocking();

void MUART_voidSendByteSyncBlocking (u8 A_u8DataByte);

void MUART_voidSendStringSyncBlocking (u8 *A_pu8String);




#endif /* MCAL_UART_UART_INTERFACE_H_ */

