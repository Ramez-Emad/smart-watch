/*
 * UART_Program.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */


/****************************************************/
/* Library Directives							    */
/****************************************************/
#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"


#include "UART_Interface.h"
#include "UART_Private.h"
#include "UART_Cfg.h"

#define F_CPU 8000000UL
#define NULL 0

void MUART_voidInit(void)
{
	u16 local_u16BaudRateValue = BAUD_RATE_EQUATION;
	// Set Baudrate
	UBRRL = (u8)local_u16BaudRateValue;
	UBRRH = (u8)(local_u16BaudRateValue >> 8);

	// Character Size 8-bit
	CLR_BIT(UCSRB,2);

	// Mode Asynchronous operation
	// Parity Disabled
	// 1 Stop Bit
	UCSRC = CONC_BIT(1,0,0,0,0,1,1,0);

	// Enable Receiver
	// Enable Transmitter
	SET_BIT(UCSRB,3);
	SET_BIT(UCSRB,4);
}

u8 MUART_u8ReadByteSyncBlocking (void)
{
	// wait for Rx Flag
	while (GET_BIT(UCSRA,7)==0);
	return UDR;
}

u8* MUART_u8ReadStringSyncBlocking(void)
{
    u8 buffer[128];

    // Index to keep track of the current position in the buffer
    u8 index = 0;

    // Read characters until the newline character is encountered or maxLength is reached
    while (index < sizeof(buffer) - 1)
    {
        char receivedChar = MUART_u8ReadByteSyncBlocking();

        // Check for newline character
        if (receivedChar == '\n') {
            break;  // Exit the loop on newline character
        }

        // Store the character in the buffer
        buffer[index++] = receivedChar;
    }

    // Null-terminate the string
    buffer[index] = '\0';

    return buffer;
}

void MUART_voidSendByteSyncBlocking (u8 A_u8DataByte)
{
	// wait until UDRE is empty
	while (GET_BIT(UCSRA,5)==0);

	// Set Data into Tx Register and start Transmission
	UDR = A_u8DataByte;

	// wait until UDRE is empty
	while (GET_BIT(UCSRA,5)==0);

}

void MUART_voidSendStringSyncBlocking (u8 *A_pu8String)
{
	while (*A_pu8String > 0)
	{
		MUART_voidSendByteSyncBlocking(*A_pu8String++);
	}
}



