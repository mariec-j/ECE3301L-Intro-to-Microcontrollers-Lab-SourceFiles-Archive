#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <math.h>
#include <p18f4620.h>
#include <usart.h>
#include <string.h>

#include "main.h"
#include "ST7735_TFT.h"
#include "Interrupt.h"
#include "utils.h"
#include "Main_Screen.h"
#include "I2C.h"
#include "I2C_Support.h" 
#include "Fan_Support.h"

#pragma config OSC = INTIO67
#pragma config WDT = OFF
#pragma config LVP = OFF
#pragma config BOREN = OFF

#define _XTAL_FREQ  8000000             // Set operation for 8 Mhz

char tempSecond = 0xff;
char second = 0x00;
char minute = 0x00;
char hour = 0x00;
char dow = 0x00;
char day = 0x00;
char month = 0x00;
char year = 0x00;
char setup_second, setup_minute, setup_hour, setup_day, setup_month, setup_year;
char alarm_second, alarm_minute, alarm_hour, alarm_date;
char setup_alarm_second, setup_alarm_minute, setup_alarm_hour;

char duty_cycle;
char FAN;
int rpm;

short Nec_OK = 0;
char Nec_Button;
extern unsigned long long Nec_code;


char array1[21]={   0xa2,       0x62,       0xe2, 
                    0x22,       0x02,       0xc2, 
                    0xe0,       0xa8,       0x90, 
                    0x68,       0x98,       0xb0, 
                    0x30,       0x18,       0x7a, 
                    0x10,       0x38,       0x5a, 
                    0x42,       0x4a,       0x52 };

char txt1[21][4] ={ "CH-\0",    "CH \0",    "CH+\0",
                    "|<<\0",    ">>|\0",    ">||\0",
                    " - \0",    " + \0",    "EQ \0",
                    " 0 \0",    "100\0",    "200\0",   
                    " 1 \0",    " 2 \0",    " 3 \0",
                    " 4 \0",    " 5 \0",    " 6 \0",
                    " 7 \0",    " 8 \0",    " 9 \0"};

int color[21]={     RD,         RD,         RD,
                    CY,         CY,         GR, 
                    BU,         BU,         MA,
                    BK,         BK,         BK,
                    BK,         BK,         BK,
                    BK,         BK,         BK,
                    BK,         BK,         BK };
// D1, Port B bits 3 - 5, shift left by 3
int color1[21] = {  0x01,       0x01,       0x01,
                    0,          0,          0, 
                    0,          0,          0,  
                    0,          0,          0, 
                    0,          0,          0, 
                    0,          0,          0, 
                    0,          0,          0};

// D2, Port A bits 0 - 2
int color2[21] = {  0x00,       0x00,       0x00,
                    0x06,       0x06,       0x02,
                    0x04,       0x04,       0x05,
                    0,          0,          0, 
                    0,          0,          0, 
                    0,          0,          0, 
                    0,          0,          0};

// D3, Port A bits 3 - 5, shift left by 3
int color3[21] =   {0x00,       0x00,       0x00,
                    0x00,       0x00,       0x00,
                    0x00,       0x00,       0x00,
                    0x07,       0x07,       0x07,
                    0x07,       0x07,       0x07,
                    0x07,       0x07,       0x07,
                    0x07,       0x07,       0x07};

// D4, Port C bit 0
int color4[21] =  { 0x00,       0x00,       0x00,
                    0x00,       0x00,       0x00,
                    0x00,       0x00,       0x00,
                    0x01,       0x00,       0x00,
                    0x01,       0x01,       0x01,
                    0x01,       0x01,       0x01,
                    0x01,       0x01,       0x01};


void main()
{
    Init_UART();
    I2C_Init(100000);
    DS1621_Init();
    OSCCON = 0x70;                          // 8 Mhz
    nRBPU = 0;                              // Enable PORTB internal pull up resistor
    TRISA = 0;
    TRISB = 0x02;
    TRISC = 0x01;                           // PORTC as output
    TRISD = 0x00;
    TRISE = 0x00;
    ADCON1 = 0x0F;                          //
 
    Initialize_LCD_Screen();
    T3CON = 0x03;
    Init_Interrupt();
    Enable_INT_Interrupt();

    Nec_code = 0x0;                         // Clear code
    printf("Code Start:\r\n\n");
    
    FAN_EN = 1; 
    FANON_LED = 1;
    FAN_PWM = 1; 
    duty_cycle = 100;
    do_update_pwm(duty_cycle);
    
    
    // Part 3
    DS3231_Setup_Time();
    
    while(1)
    {
        // Part 1 Lab 11
//        int tempC = DS1621_Read_Temp();
//        int tempC1 = DS1621_Read_Temp_Bad();
//        int tempF = (tempC * 9 / 5) + 32;
//        printf(" Temperature = %d degreesC = %d degreesF\r\n", tempC, tempF);
        
        
        // Part 2
        DS3231_Read_Time();
        if(tempSecond != second)
        {
            tempSecond = second;
            int tempC = DS1621_Read_Temp();
            int tempF = (tempC * 9 / 5) + 32;
            rpm = get_RPM();
            Set_DC_RGB(duty_cycle);
            Set_RPM_RGB(rpm);     
            printf ("%02x:%02x:%02x %02x/%02x/%02x",hour,minute,second,month,day,year);
            printf (" Temperature = %d degreesC = %d degreesF\r\n", tempC, tempF);
            printf ("RPM = %d dc = %d\r\n", rpm, duty_cycle);
        }
        
        
        if (Nec_OK == 1)
        {
            Nec_OK = 0;
            Enable_INT_Interrupt();
            printf ("NEC_Button = %x \r\n", Nec_Button);  

            char found = 0xff;
            
            for (char i = 0; i < 21; i++) {
                if (array1[i] == Nec_Button) {
                    found = i;
                    break;
                }
            }
            
            if (found != 0xff) 
            {
				printf ("Key Location = %d \r\n\n", found);      
                fillCircle(Circle_X, Circle_Y, Circle_Size, color[found]); 
                drawCircle(Circle_X, Circle_Y, Circle_Size, ST7735_WHITE);  
                drawtext(Text_X, Text_Y, txt1[found], ST7735_WHITE, ST7735_BLACK,TS_1);

                switch (found) {
                    case 8: DS3231_Setup_Time(); break;
                    case 6: Decrease_Speed(); break;
                    case 7: Increase_Speed(); break;
                    case 5: Toggle_Fan(); break;    
                }
                
			
                KEY_PRESSED = 1;
                Activate_Buzzer();
                Wait_One_Sec();
                Deactivate_Buzzer();
                KEY_PRESSED = 0;
                do_update_pwm(duty_cycle);
            }
        }
    }
}