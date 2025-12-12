/*
 * GPS.h
 *		Project: Embedded_GProject
 *  Created on: Dec 17, 2023
 *      Author: Ramez Emad 
 */

#ifndef HAL_TINYGPS_GPS_H_
#define HAL_TINYGPS_GPS_H_

#define HGPS_NOT_VALID 0


u8* HGPS_GetValidGPRMCSentence();

void HGPS_ExtractTime(u8 *sentence , u8*t);

void HGPS_ExtractDate( u8 *sentence , u8*d);

u8 HGPS_isGPRMCSentenceValid(const char *sentence);

u8* HGPS_ReadGPRMCSentence();

u8 convertTo12HourFormat(u8 *time24 ) ;

u8* day_of_week( u8*Date);

void UTC_Plus2 ( u8 time[] ,u8 date[] );


#endif /* HAL_TINYGPS_GPS_H_ */
