/*
 * HF.c
 *		Project: Embedded_GProject
 *  Created on: Dec 19, 2023
 *      Author: Ramez Emad 
 */

#include "../HELP_FUNCTIONS/HF.h"

#include "../../MCAL/TIMERS/TIMERS_Interface.h"
#include "../../MCAL/DIO/DIO_Interface.h"
#include "../../HAL/LCD/LCD_Interface.h"


void GetTimeFromUserForTimerMode( u8 s[])
{
	u8* Time="00:00:00\0";

	HLCD_voidClearDisplay();
	HLCD_voidSendString("Enter Time hh");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS1);
	HLCD_voidSendString("press '='");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS12);
	u8* Hours = AMTM_StringSetTime_PART(1);
	Time[0] = Hours[0];
	Time[1] = Hours[1];

	///////////////////////////////////////////////////
	HLCD_voidClearDisplay();
	HLCD_voidSendString("Enter Time mm");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS1);
	HLCD_voidSendString("press '='");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS12);
	u8* Minutes = AMTM_StringSetTime_PART(0);
	Time[3] = Minutes[0];
	Time[4] = Minutes[1];
	///////////////////////////////////////////////////
	HLCD_voidClearDisplay();
	HLCD_voidSendString("Enter Time ss");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS1);
	HLCD_voidSendString("press '='");
	HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS12);
	u8* Seconds = AMTM_StringSetTime_PART(0);
	Time[6] = Seconds[0];
	Time[7] = Seconds[1];
	/////////////////////////////////////////////////////////
	HLCD_voidClearDisplay();
	strcpy(s, Time);
}


u8* AMTM_StringSetTime_PART(u8 IsHours)
{
	u8 *ReturnValue = "00\0";
	u8 Var;
	First_Digit_IN:
	{
		do
		{
			Var = HKEYPAD_u8GetPressedKey();
		}while( !(Var >='0' && Var <='5') && !((Var >='0' && Var <='9') && IsHours ) );

		HLCD_voidSendData(Var);
		ReturnValue[0]=Var;
		Second_Digit_IN:
		{
			do
			{
				Var = HKEYPAD_u8GetPressedKey();
			}while( !( (Var >='0' && Var <='9' ) || Var == 'C'));

			if(Var == 'C')
			{
				HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS12);
				HLCD_voidSendData(' ');
				HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS12);
				goto First_Digit_IN;
			}
			HLCD_voidSendData(Var);
			ReturnValue[1]=Var;
			do
			{
				Var = HKEYPAD_u8GetPressedKey();
			}while( !(Var == '=' || Var == 'C'));
			if(Var == 'C')
			{
				HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS13);
				HLCD_voidSendData(' ');
				HLCD_voidGoToPos(LCD_ROW2,LCD_COLUMNS13);
				goto Second_Digit_IN;
			}
		}
	}
	return ReturnValue;
}


void IncreaseTimeByOneSecond(u8 time[] ,u8 date[12] )
{
    u8 second = (time[6] -'0')*10 + time[7] -'0' ;
    u8 minute = (time[3] -'0')*10 + time[4] -'0' ;
    u8 hour   = (time[0] -'0')*10 + time[1] -'0' ;
    u16 year = (date[6] -'0')*1000 + (date[7] -'0')*100 + (date[8] -'0')*10+(date[9] -'0') ;
    u8 month = (date[3] -'0')*10 + date[4] -'0' ;
    u8 day = (date[0] -'0')*10 + date[1] -'0' ;
    ++ second ;
    if ( second == 60 )
    {
        second = 0 ;
        ++minute;
        if ( minute == 60 )
        {
            minute = 0 ;
            ++hour ;
            if ( hour == 24 )
            {
                hour = 0 ;
                ++day ;
                if ( month == 1 || month == 3 || month == 5 ||month == 7 ||month == 8 ||month == 10 || month == 12 )
                {
                    if ( day > 31 )
                    {
                        day = 1 ;
                        month++;
                        if ( month == 13 )
                        {
                            month = 1 ;
                            ++year ;
                        }
                    }
                }
                else if ( month == 2 )
                {
                    if ( year % 4 )
                    {
                        if ( day > 28 )
                            day = 1 , ++month ;
                    }
                    else
                    {
                        if ( day > 29 )
                            day = 1 , ++month ;
                    }
                }
                else
                {
                    if ( day > 30 )
                        day = 1 , ++month ;
                }
            }
        }

    }

    time[7] = second % 10 + '0';
    time[6] = second / 10 + '0';

    time[4] = minute % 10 + '0';
    time[3] = minute / 10 + '0';

    time[1] = hour % 10 + '0';
    time[0] = hour / 10 + '0';

    date[1] = day % 10 + '0';
    date[0] = day / 10 + '0';

    date[4] = month % 10 + '0';
    date[3] = month / 10 + '0';

    date[9] = year % 10 + '0';
    date[8] = (year / 10) % 10 + '0';
    date[7] = (year / 100) % 10 + '0';
    date[6] = year / 1000 + '0';
}



void DecreaseTimeByOneSecond(unsigned char time[] )
{
    unsigned char second = (time[6] -'0')*10 + time[7] -'0' ;
    unsigned char minute = (time[3] -'0')*10 + time[4] -'0' ;
    unsigned char hour   = (time[0] -'0')*10 + time[1] -'0' ;
    if ( !hour && !minute && !second )
        return ;
    if ( second == 0 )
    {
        second = 59 ;

        if ( minute == 0 )
        {
            minute = 59 ;
            -- hour ;
        }
        else
            --minute;
    }
    else
        --second ;
    time[7] = second % 10 + '0';
    time[6] = second / 10 + '0';

    time[4] = minute % 10 + '0';
    time[3] = minute / 10 + '0';

    time[1] = hour % 10 + '0';
    time[0] = hour / 10 + '0';
}
