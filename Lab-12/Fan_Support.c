#include <p18f4620.h>
#include "main.h"
#include "Fan_Support.h"
#include "stdio.h"
#include "utils.h"

extern char FAN;
extern char duty_cycle;


int get_RPM()
{
    int RPS = TMR3L / 2;    // read the count. Since there are 2 pulses per rev 
                            // then RPS = count /2 
    TMR3L = 0;              // clear out the count 
    return (RPS * 60);      // return RPM = 60 * RPS 
}

void Toggle_Fan()
{
    if (FAN==1)
        Turn_On_Fan();
    else 
        Turn_Off_Fan();
}

void Turn_Off_Fan()
{
    FAN = 1;
    do_update_pwm(duty_cycle);
    FAN_EN = 1;
    FANON_LED = 1;
}

void Turn_On_Fan()
{
    FAN = 0;
    FAN_EN = 0;
    FANON_LED = 0;
}

void Increase_Speed()
{
    if(duty_cycle==100) {
        Do_Beep();
        do_update_pwm(100);
    }
    else {
        duty_cycle = duty_cycle+5;
        do_update_pwm(duty_cycle);
    }
//    printf("Case 7 switch\n\r");
}

void Decrease_Speed()
{
    if(duty_cycle==0) {
        Do_Beep();
        do_update_pwm(0);
    }
    else {
        duty_cycle = duty_cycle-5;
        do_update_pwm(duty_cycle);
    }
//    printf("Case 6 switch\n\r");
}

void do_update_pwm(char duty_cycle) 
{ 
    float dc_f; 
    int dc_I; 
    PR2 = 0b00000100 ; // set the frequency for 25 Khz 
    T2CON = 0b00000111 ; // 
    dc_f = ( 4.0 * duty_cycle / 20.0) ; // calculate factor of duty cycle versus a 25 Khz 
    // signal 
    dc_I = (int) dc_f; // get the integer part 
    if (dc_I > duty_cycle) dc_I++; // round up function 
    CCP1CON = ((dc_I & 0x03) << 4) | 0b00001100; 
    CCPR1L = (dc_I) >> 2; 
}

void Set_DC_RGB(int duty_cycle)
{
    char color = duty_cycle / 10;
    PORTB = (PORTB & 0x07) | color<<3;
    if (duty_cycle > 70)
        PORTB = (PORTB & 0x07) | 7<<3;
}

void Set_RPM_RGB(int rpm)
{
    if (rpm > 0) {
        int color = (rpm / 500) + 1;
        PORTA = (PORTA & 0xF8) | color;
    }
    else
        PORTA = PORTA & 0xF8;
}