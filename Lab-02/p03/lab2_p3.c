#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <math.h>
#include <p18f4620.h>
#pragma config OSC = INTIO67
#pragma config WDT = OFF
#pragma config LVP = OFF
#pragma config BOREN = OFF

/*
 *       Instructions
 * Write an endless loop that will continuously 
 * generate the list of colors shown on Part 2)
 * with about 1 second delay between each color. 
 * There is no input to read.
 * 
 * 
 * 
 */

#define delay 17833

void Delay_One_Sec()
{
for (int I=0; I <delay; I++);
// Delay function works by using up instruction cycles
}


void main() {
    TRISA = 0;
    TRISB = 0x07;
    TRISC = 0;
    TRISD = 0;
    ADCON1 = 0xFF;
    
    // Making sure only PORT B and C is used
    PORTA = 0;
    PORTD = 0;
    
    while (1)
    {
        for (char i = 0; i<8; i++)
        {
            PORTC = i;
            Delay_One_Sec();
        }
    }
}
