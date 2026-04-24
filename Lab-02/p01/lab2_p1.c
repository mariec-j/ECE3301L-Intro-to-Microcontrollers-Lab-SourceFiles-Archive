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
* Write a program that will input from a bank of 3 switches (DIP switches) and output each
* corresponding input to an equivalent LED. There would be a total of 3 LEDs. The input
* switches are connected from PORT B bits 0-2 while the output LEDs are tied to PORT A
* bits 0-2.
*/

void main() {
    TRISA = 0;
    TRISB = 0x07;
    TRISC = 0;
    TRISD = 0;
    ADCON1 = 0x0F;
    
    // Making sure only PORT A and B is used
    PORTC = 0;
    PORTD = 0;
    
    unsigned char mask = 0x07;
    unsigned char masked_in;
    
    while (1)
    {
        masked_in = PORTB; 
        masked_in = mask & PORTB; // a mask is used to make sure we are reading the first 3 bits of PORTB
        // AND operator with the mask amkes it so only the first 3 bits is read
        // x&1 = x
        PORTA = PORTB;
        
    }
}