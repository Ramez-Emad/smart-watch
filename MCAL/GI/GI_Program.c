/*
 * GI_Program.c
 *		Project: Obstacle_Avoiding_Car
 *  Created on: Dec 16, 2023
 *      Author: Ramez Emad 
 */



/****************************************************/
/* Library Directives							    */
/****************************************************/
#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"


/****************************************************/
/*				   GI Directives	     		    */
/****************************************************/
#include "GI_Interface.h"
#include "GI_Private.h"


void MGI_voidEnable()
{
	SET_BIT(SREG_REG ,GLOBAL_INTERRUPT_ENABLE_FLAG);
}

void MGI_voidDisable()
{
	CLR_BIT(SREG_REG ,GLOBAL_INTERRUPT_ENABLE_FLAG);
}

