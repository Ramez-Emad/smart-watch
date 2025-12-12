/*
 * GPS.c
 *		Project: Embedded_GProject
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */


#include "../../Services/Std_Types.h"
#include "../../Services/Bit_Math.h"

#include"GPS.h"
#include"../../MCAL/UART/UART_Interface.h"

u8 HGPS_isGPRMCSentenceValid(const char *sentence) {

	 char *prefix = "$GPRMC";

	    // Check if the sentence begins with the specified prefix
	if (strncmp(sentence, prefix, strlen(prefix)) != 0)
		return 0;

	u8 c = 0;
	for(u8 i = 0 ; sentence[i] ;i++)
		if (sentence[i]=='A')c++;
	return c >= 2 ;

}


u8 convertTo12HourFormat(u8 *time24 )
{

    u8 hours = (time24[0] - '0') * 10 ;
    hours = hours + (time24[1] - '0') ;

    u8 flag =  (hours < 12) ? 1 : 0;


    // Convert to 12-hour format
    if (hours == 0)
    {
    	time24[0] = '1';
    	time24[1] = '2';
    }

    if( hours > 12)
    	hours -=12;

    time24[1] = (hours % 10) + '0' ;
    time24[0] = (hours / 10) + '0' ;

    return flag;

}



void HGPS_ExtractTime(u8* sentence , u8*t)
{
	u8* Time ="00:00:00\0";

	Time[0]= sentence[7];
	Time[1]= sentence[8];

	Time[3]= sentence[9];
	Time[4]= sentence[10];

	Time[6]=sentence[11];
	Time[7]=sentence[12];
	strcpy(t,Time);
}



void HGPS_ExtractDate( u8 *sentence , u8*d)
{
	u8* Date ="00/00/2000\0";
	Date[0]= sentence[57];
	Date[1]= sentence[58];

	Date[3]= sentence[59];
	Date[4]= sentence[60];

	Date[8]=sentence[61];
	Date[9]=sentence[62];
	strcpy(d,Date);
}


u8* HGPS_GetValidGPRMCSentence()
{
	 u8 *Read;
	 u8 v ;
	 do
	 {
		Read = MUART_u8ReadStringSyncBlocking();
		v = HGPS_isGPRMCSentenceValid(Read) + 48;
	 }while( v != '1');
	 return Read;
}



u8* day_of_week( u8*Date)
{
	u16 y ;
	u8 m, d ;

	d = (( Date[0]-'0') * 10 ) + (Date[1]-'0');

	m = (( Date[3]-'0') * 10 ) + (Date[4]-'0');

	y = (( Date[8]-'0') * 10 ) + (Date[9]-'0');

	y = 2000 + y;

    static u8 t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    y -= m < 3;
    u8 day_id = (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;
    switch(day_id)
    {
          case 0:
        	  return "Sun\0";
              break;
          case 1:
        	  return "Mon\0";
        	  break;
          case 2:
        	  return "Tue\0";
        	  break;
          case 3:
        	  return "Wed\0";
              break;
          case 4:
        	  return "Thu\0";
              break;
          case 5:
        	  return "Fri\0";
              break;
          case 6:
        	  return "Sat\0";
              break;
      }
}



void UTC_Plus2 ( u8 time[] ,u8 date[] )
{
	u8 hour = (time[0]-'0') *10 + time[1] - '0' ;

    hour += 2 ;
    if ( hour >= 24 )
    {
        hour %= 24 ;
        u32 year = (date[6] -'0')*1000 + (date[7] -'0')*100 + (date[8] -'0')*10+(date[9] -'0') ;
        u8 month = (date[3] -'0')*10 + date[4] -'0' ,
                      day   = (date[0] -'0')*10 + date[1] -'0' ,
                      mod_day = 30;
        ++day ;
        if ( month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12 )
            mod_day = 31;
        else if ( month == 2 )
        {
            if ( year % 4 )
                mod_day = 28 ;
            else
                mod_day = 29 ;
        }

        if ( day > mod_day )
        {
            day %= mod_day ;
            ++month ;
            if ( month > 12 )
            {
                ++year ;
                month %= 12 ;
            }
        }


        date[1] = day % 10 + '0';
        date[0] = day / 10 + '0';

        date[4] = month % 10 + '0';
        date[3] = month / 10 + '0';

        date[9] = year % 10 + '0';
        date[8] = (year / 10) % 10 + '0';
        date[7] = (year / 100) % 10 + '0';
        date[6] = year / 1000 + '0';

    }
    time[1] =( hour%10 ) + '0' ;
    time[0] =( hour/10 ) + '0' ;
}
