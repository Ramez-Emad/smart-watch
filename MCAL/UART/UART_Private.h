/*
 * UART_Private.h
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */

#ifndef MCAL_UART_UART_PRIVATE_H_
#define MCAL_UART_UART_PRIVATE_H_

/*address of USART I/O register*/
#define UDR   *((volatile u8*)0x2C)

/*address of UART Control and status register A*/
#define UCSRA *((volatile u8*)0x2B)

/*address of UART Control and status register B*/
#define UCSRB *((volatile u8*)0x2A)

/*address of UART Control and status register C*/
#define UCSRC *((volatile u8*)0x40)

#define UBRRL *((volatile u8*)0x29)

#define UBRRH *((volatile u8*)0x40)

/* The equation to calculate the UBBR value */
#define BAUD_RATE_EQUATION (F_CPU/16/BAUDRATE_VALUE-1)


#endif /* MCAL_UART_UART_PRIVATE_H_ */
