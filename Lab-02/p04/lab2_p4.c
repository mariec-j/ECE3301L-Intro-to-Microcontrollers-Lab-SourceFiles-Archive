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
 * 
 * Step #      Color @RGB LED D1      Color @RGB LED D2
 *   0               xPurple               xCyan
 *   1               xYellow               xWhite
 *   2               xBlue                 xGreen
 *   3               xCyan                 xNo Light (off)
 *   4               xRed                  xWhite
 *   5               xGreen                xBlue
 *   6               xWhite                xPurple
 *   7               xNo light (off)       xRed 
 * 
 * Color           Color Val Reference
 *   0                  No Light
 *   1                  Red
 *   2                  Green
 *   3                  Yellow
 *   4                  Blue
 *   5                  Purple
 *   6                  Cyan
 *   7                  White
 * 
 */

#define delay 17833

void Delay_One_Sec()
{
for (int I=0; I <delay; I++);
}

#define size_color 8

void main() {
    TRISC = 0;
    TRISD = 0;
    ADCON1 = 0x0F;
    
    PORTA = 0;
    
    // Arrays that the PORTs will cycle through
    unsigned char D1_array[] = {0x05, 0x03, 0x04, 0x06, 0x01, 0x02, 0x07, 0x00};    
    unsigned char D2_array[] = {0x06, 0x07, 0x02, 0x00, 0x07, 0x04, 0x05, 0x01};
    
    while (1)
    {
        for (char i = 0; i<8; i++)
        {
            PORTC = D1_array[i];
            PORTD = D2_array[i]<<3; 
            //shift left 3 bits since we aren't using D0-2, but instead 3-5
            Delay_One_Sec();
        }
    }
}
