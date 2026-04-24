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
 * Write an endless loop where the lowest three pins of the DIP Switch SW1 (pins
 * connected to port B bits 0 through 2) are 
 * read and then these three bits are outputs to the
 * port C whereas the following color will be generated on the LED D1:
 *
    *   Inputs (SW1)  |   Outputs (D1)   
    * RB2   RB1   RB0 |  RC2   RC1   RC0   Color        Color Value Reference
    *  0     0     0  |   0     0     0     No light            0
    *  0     0     1  |   0     0     1     Red                 1
    *  0     1     0  |   0     1     0     Green               2
    *  0     1     1  |   0     1     1     Yellow              3
    *  1     0     0  |   1     0     0     Blue                4
    *  1     0     1  |   1     0     1     Purple              5
    *  1     1     0  |   1     1     0     Cyan                6
    *  1     1     1  |   1     1     1     White               7
*/



void main() {
    TRISA = 0;
    TRISB = 0x07;
    TRISC = 0;
    TRISD = 0;
    ADCON1 = 0xFF;
    
    unsigned char mask = 0x07;
    unsigned char masked_in;
    
    while (1)
    {
        // making sure to only read 3 bits of the PORTs
        masked_in = PORTB;
        masked_in = mask & PORTB;
        PORTC = PORTB;
        
    }
}
