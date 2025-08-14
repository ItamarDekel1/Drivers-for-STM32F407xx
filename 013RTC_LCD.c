#include <stdio.h>
#include <stdint.h>
#include "ds1307.h"
//#include "lcd.h"
char* get_day_of_week(uint8_t i);
char* time_to_string(RTC_time_t *rtc_time);
char* date_to_string(RTC_date_t *rtc_date);
void number_to_string(uint8_t num, char* buff);

int main(void) {
    RTC_time_t current_time;
    RTC_date_t current_date;

    printf("RTC test\n");

    if(ds1307_Init()){
        printf("FAILED\n");
    }

    current_date.day = DAY_WEDNESDAY; // if you have this field
    current_date.date = 13;
    current_date.month = 8;
    current_date.year = 25;

    current_time.hours = 4;
    current_time.minutes = 10;
    current_time.seconds = 41;
    current_time.time_format = TIME_FORMAT_12HRS_PM;

    ds1307_set_current_date(&current_date);
    ds1307_set_current_time(&current_time);

    ds1307_get_current_time(&current_time);
    ds1307_get_current_date(&current_date);

    char *am_or_pm;
    if(current_time.time_format != TIME_FORMAT_24HRS){
        am_or_pm = (current_time.time_format) ? "PM" : "AM";
        printf("Current time = %s %s\n", time_to_string(&current_time), am_or_pm);
    } else {
        printf("Current time = %s\n", time_to_string(&current_time));
    }

    printf("Current date = %s <%s>\n", date_to_string(&current_date), get_day_of_week(current_date.day));
}


char* get_day_of_week(uint8_t i){
	 char* days[] = { "", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };

	 return days[i-1];
}

void number_to_string(uint8_t num , char* buff){

	if(num < 10){
		buff[0] = '0';
		buff[1] = num+48;
	}else if(num >= 10 && num < 99)
	{
		buff[0] = (num/10) + 48;
		buff[1]= (num % 10) + 48;
	}
}

//hh:mm:ss
char* time_to_string(RTC_time_t *rtc_time){
	static char buff[9];

	buff[2]=':';
	buff[5]=':';

	number_to_string(rtc_time->hours,buff);
	number_to_string(rtc_time->minutes,&buff[3]);
	number_to_string(rtc_time->seconds,&buff[6]);

	buff[8]='\0';

	return buff;
}

//dd/mm/yy
char* date_to_string(RTC_date_t *rtc_date){
	static char buff[9];
	buff[2]='/';
	buff[5]='/';

	number_to_string(rtc_date->date,buff);
	number_to_string(rtc_date->month,&buff[3]);
	number_to_string(rtc_date->year,&buff[6]);

	buff[8]='\0';

	return buff;
}




