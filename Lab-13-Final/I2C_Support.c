#include <stdio.h>

#include <p18f4620.h>
#include "I2C_Support.h"
#include "I2C.h"
#include "utils.h"

#define ACCESS_CFG      0xAC
#define START_CONV      0xEE
#define READ_TEMP       0xAA
#define CONT_CONV       0x02
#define ACK     1
#define NAK     0


extern unsigned char second, minute, hour, dow, day, month, year;
extern unsigned char setup_second, setup_minute, setup_hour, setup_day, setup_month, setup_year;
extern unsigned char alarm_second, alarm_minute, alarm_hour, alarm_date;
extern unsigned char setup_alarm_second, setup_alarm_minute, setup_alarm_hour;



int DS1621_Read_Temp()
{
    char Data_Ret;
    char Device = 0x48;
    char Cmd = READ_TEMP;
    
    I2C_Start();                      // Start I2C protocol
    I2C_Write((Device << 1) | 0);     // Device address
    I2C_Write(Cmd);                   // Send register address
    I2C_ReStart();                    // Restart I2C
    I2C_Write((Device << 1) | 1);     // Initialize data read
    Data_Ret = I2C_Read(NAK);         //
    I2C_Stop(); 
    return Data_Ret;
}

int DS1621_Read_Temp_Bad()
{
    char Data_Ret;
    char Device = 0x49;
    char Cmd = READ_TEMP;
    
    I2C_Start();                      // Start I2C protocol
    I2C_Write((Device << 1) | 0);     // Device address
    I2C_Write(Cmd);                   // Send register address
    I2C_ReStart();                    // Restart I2C
    I2C_Write((Device << 1) | 1);     // Initialize data read
    Data_Ret = I2C_Read(NAK);         //
    I2C_Stop(); 
    return Data_Ret;
}

void DS1621_Init()
{
    char Device = 0x48;
    I2C_Write_Cmd_Write_Data (Device, ACCESS_CFG, CONT_CONV);
    I2C_Write_Cmd_Only(Device, START_CONV);
}

void DS3231_Read_Time()
{
    char Data_Ret;    
    char Device = 0x68;
    char Address = 0x00;
    
    
    I2C_Start();                      // Start I2C protocol
    I2C_Write((Device << 1) | 0);     // DS3231 address Write mode
    I2C_Write(Address);               // Send register address
    I2C_ReStart();                    // Restart I2C
    I2C_Write((Device << 1) | 1);     // Initialize data read
 // Data_Ret = I2C_Read(NAK);         //
    second = I2C_Read(ACK);
    minute = I2C_Read(ACK);
    hour = I2C_Read(ACK);
    dow = I2C_Read(ACK);
    day = I2C_Read(ACK);
    month = I2C_Read(ACK);
    year = I2C_Read(NAK);
    I2C_Stop(); 

}

void DS3231_Setup_Time()
{
    char Device = 0x68;
    char Address = 0x00;
    second = 0x00;
    minute = 0x30;
    hour = 0x15;
    dow = 0x02;
    day = 0x04;
    month = 0x11;
    year = 0x25;
    
    
    I2C_Start();                      // Start I2C protocol
    I2C_Write((Device << 1) | 0);     // Device address Write mode
    I2C_Write(Address);               // Send register address
    I2C_Write(second);              // Initialize data read
    I2C_Write(minute);
    I2C_Write(hour);
    I2C_Write(dow);
    I2C_Write(day);
    I2C_Write(month);
    I2C_Write(year);
    I2C_Stop(); 
}

void DS3231_Write_Time()
{
 char Device = 0x68; // Device ID
 char Address = 0x00; // Beginning Address 0
 second = dec_2_bcd(setup_second); //
 minute = dec_2_bcd(setup_minute); //
 hour = dec_2_bcd(setup_hour); //
 dow = 0x01; //
 day = dec_2_bcd(setup_day); //
 month = dec_2_bcd(setup_month); //
 year = dec_2_bcd(setup_year); //
 I2C_Start(); // Start I2C protocol
 I2C_Write((Device << 1) | 0); // Device address Write mode
 I2C_Write(Address); // Send register address
 I2C_Write(second); // Write seconds
 I2C_Write(minute); // Write minutes
 I2C_Write(hour); // Write hours
 I2C_Write(dow); // Write DOW
 I2C_Write(day); // Write day
 I2C_Write(month); // Write month
 I2C_Write(year); // Write year
 I2C_Stop(); // End I2C protocol
} 