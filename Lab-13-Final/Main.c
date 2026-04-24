#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <math.h>
#include <p18f4620.h>
#include <usart.h>
#include <string.h>

#include "I2C.h"
#include "I2C_Support.h"
#include "Interrupt.h"
#include "Fan_Support.h"
#include "Main.h"
#include "ST7735_TFT.h"
#include "utils.h"
#include "Main_Screen.h"
#include "Setup_Time.h"
#include "Setup_Fan_Temp.h"

#pragma config OSC = INTIO67
#pragma config BOREN =OFF
#pragma config WDT=OFF
#pragma config LVP=OFF


char second = 0x00;
char minute = 0x00;
char hour = 0x00;
char dow = 0x00;
char day = 0x00;
char month = 0x00;
char year = 0x00;

char found;
char tempSecond = 0xff; 
signed char tempC, tempF;
char setup_second, setup_minute, setup_hour, setup_day, setup_month, setup_year;

unsigned char fan_set_temp = 16;
unsigned char Nec_state = 0;
float volt;
char INT0_flag, INT1_flag, INT2_flag;
char light_flag;

short Nec_OK = 0;
char Nec_Button = 0;
char FAN;
char duty_cycle;
int rps;
int rpm;

char FANMODE = 0;
char FAN_TIMER_MODE = 0;
char FAN_TIMER_TIME = 0;
char SYSTEM_ON = 0;

char buffer[35]     = "                     \0";
char *nbr;
char *txt;
char tempC_Txt[]    = "+25";
char tempF_Txt[]    = "+077";
char time_Txt[]     = "00:00:00";
char date_Txt[]     = "00/00/00";
char Fan_Timer_Mode_Txt[] = "OFF";
char Fan_Timer_Txt[] = "000";
char Fan_Set_Temp_Txt[] = "77F";
char Fan_Mode_Txt[]  = "MANU";              // text storage for Fan Mode
char Fan_SW_Txt[]   = "OFF";                // text storage for Fan On/Off

    
char DC_Txt[]       = "000";                // text storage for Duty Cycle value
char Volt_Txt[]     = "0.00V";
char RTC_ALARM_Txt[]= "0";                  //
char RPM_Txt[]      = "0000";               // text storage for RPM

char setup_time[]       = "00:00:00";
char setup_date[]       = "01/01/00";

char setup_fan_set_text[]   = "077F";



void Do_Init()                      // Initialize the ports 
{ 
    Init_UART();                    // Initialize the uart
    Init_ADC();
    OSCCON=0x70;                    // Set oscillator to 8 MHz 
    
    ADCON1= 0x0E;
    TRISA = 0x01;
    TRISB = 0x07;
    TRISC = 0x01;
    TRISD = 0x00;
    TRISE = 0x00;
    PORTE = 0x00;

    FAN = 0;
    RBPU =0;

    I2C_Init(100000); 

    DS1621_Init();
    Init_Interrupt();
    duty_cycle = 50;
    Turn_Off_Fan();
    fan_set_temp = 77;
}


void main() 
{
    Do_Init();                                                  // Initialization 

    Initialize_Screen();
    
    TMR3L = 0x00;                   
    T3CON = 0x03;


    tempSecond = 0xff;
    
    while (1)
    {
        DS3231_Read_Time();

        if(tempSecond != second)
        {
            tempSecond = second;
            rpm = get_RPM();            
 

            volt = Read_Volt(0);
            if (volt > 3.000) light_flag = 1;
            tempC = DS1621_Read_Temp();
            tempF = (tempC * 9 / 5) + 32;
            Set_D1_RGB(duty_cycle);
            Set_D2_RGB(rpm);
            Set_D3_RGB(FAN_TIMER_MODE);    
			
            printf ("%02x:%02x:%02x %02x/%02x/%02x\r\n",hour,minute,second,month,day,year);
            printf (" Temp = %d C = %d F \r\n", tempC, tempF);
            printf ("Light Sensor = %f V\r\n", volt);
            printf (" RPM = %d  dc = %d ls = %d\r\n\n", rpm, duty_cycle, light_flag);
            Monitor_Fan();

            Update_Screen();
        }
 
// add code here to do the following tasks:

// Task #1
// The function 'check_for_button_input()' is provided to check if a remote button has been pressed.
// Write a conditional if statement to check when that mentioned function
// returns a 1 and the variable 'SYSTEM_ON' is 1, then do the following check:                
// first printout using printf the value of 'found'
// Next, set the variable Nec_OK = 0 so acknowledge receipt of the just pressed remote button
// Then, use a case statement that will decide using the variable 'found'
//   case Ch_Minus: generate a good beep (use DO_Beep_GOOD(), then call the function Do_Setup_Time();
//   case Ch_Plus: generate a good beep, then call the function Setup_Fan_Temp();  
//   case Prev: call the function Do_Change_Fan_Timer_Mode_Minus();
//   case Next: call the function Do_Change_Fan_Timer_Mode_Plus();  
//   case Play/Pause: generate a good beep, then call the function Toggle_Fan();
//   case Minus: generate a good beep, then call the function Decrease_Duty_Cycle(); 
//   case Plus: generate a good beep, then call the function Increase_Duty_Cycle();
//	 case EQ: check if FANMODE is on. If so, change it to 0 else change it to 1. In other words, toggle FANMODE;
//   case default: call Do_Beep_Bad(); to indicate illegal remote button
        if ( check_for_button_input() == 1 && SYSTEM_ON == 1) {
            printf ("button %d\r\n", found);
            Nec_OK = 0;
            switch (found) {
                case(Ch_Minus):
                    Do_Beep_Good();
                    Do_Setup_Time();
                    break;
                
                case(Ch_Plus):
                    Do_Beep_Good();
                    Setup_Fan_Temp();
                    break;
                
                case(Prev):
                    Do_Beep_Good();
                    Do_Change_Fan_Timer_Mode_Minus();
                    break;
                
                case(Next):
                    Do_Beep_Good();
                    Do_Change_Fan_Timer_Mode_Plus();
                    break;
                
                case(Play_Pause):
                    Do_Beep_Good();
                    Toggle_Fan();
                    break;
                
                case(Minus):
                    Do_Beep_Good();
                    Decrease_Duty_Cycle();
                    break;
                
                case(Plus):
                    Do_Beep_Good();
                    Increase_Duty_Cycle();
                    break;
                
                case(EQ):
                    Do_Beep_Good();
                    if(FANMODE == 1) {
                        FANMODE = 0;
                        duty_cycle = (duty_cycle/5) * 5;
                    }
                    else FANMODE = 1;
                    
                    break;
                
                default: Do_Beep_Bad();
            }
        }
        
// Task #2
// using another if statement to check if both either variable INT1flag or light_flag  is 1.
// If either variable is 1, clear both variables to 0. Then check if the SYSTEM_ON is 1. 
// If 1, print a message on TeraTerm that the system is now turn off. See SYSTEM_ON to 0, turn off
// the fan, clear the variables FAN_TIMER_MODE and FAN_TIMER_TIME to 0, printf ("System is now turn OFF\r\n") 
// and call the function Initialize_Screen() to change the display.
// On the other hand, if SYSTEM_ON is 0, then print a message on TT to say that the system is now on and then set the
// variable SYSTEM_ON to 1 and also call the function Initialize_Screen()
        if (INT2_flag || light_flag) {
            INT2_flag = 0;
            light_flag = 0;
            if (SYSTEM_ON == 1) {
                printf("System is now turned OFF\r\n");
                SYSTEM_ON = 0;
                FAN = 0;
                FAN_EN = 0;
                FANON_LED = 0;
                FAN_TIMER_MODE = 0;
                FAN_TIMER_TIME = 0;
                Initialize_Screen();
            }
            else {
                printf("System is now turned ON\r\n");
                SYSTEM_ON = 1;
                Initialize_Screen();
            }
        }
    }
}


void Set_D1_RGB(char duty_cycle)
{
   // add code from lab 12 for RGB D1
    char color = duty_cycle / 10;
    if (color > 7)
        color = 7;
    PORTB = (PORTB & 0x07) | color<<3;
}

void Set_D2_RGB(int rpm)
{
   // add code from lab 12 for RGB D2
    if (rpm > 0) {
        int color = (rpm / 500) + 1;
        color = (color>7)? 7:color;
        PORTA = (PORTA & 0xC7) | color<<3;
    }
    else 
        PORTA = PORTA & 0xC7;
}

void Set_D3_RGB(char FAN_TIMER_MODE)
{
    switch (FAN_TIMER_MODE) {
        case FAN_TIMER_MODE0:
            PORTA = (PORTA & 0xF9) | (0<<1);
            break;
        case FAN_TIMER_MODE1:
            PORTA = (PORTA & 0xF9) | (1<<1);
            break;
        case FAN_TIMER_MODE2:
            PORTA = (PORTA & 0xF9) | (2<<1);
            break;
        case FAN_TIMER_MODE3:
            PORTA = (PORTA & 0xF9) | (3<<1);
            break;
        default: PORTA = PORTA;
        
    }
           
}