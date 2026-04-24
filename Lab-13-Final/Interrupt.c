#include <xc.h>
#include <p18f4620.h>
#include "Interrupt.h"
#include "stdio.h"

unsigned char bit_count;
unsigned int Time_Elapsed;

unsigned char Nec_State;
extern short Nec_OK;
unsigned long long Nec_code;

extern char Nec_Button;
extern char Nec_state;
extern char INT0_flag;
extern char INT1_flag;
extern char INT2_flag;

extern char duty_cycle;

void Init_Interrupt(void)
{
                                                    // put the code to initialize the INT0, INT1, INT2 
    INTCONbits.INT0IF = 0 ;                         // interrupts
    INTCON3bits.INT1IF = 0;             
    INTCON3bits.INT2IF = 0; 
    
    INTCONbits.INT0IE = 1;           
    INTCON3bits.INT1IE = 1;            
    INTCON3bits.INT2IE = 1;   
    
    INTCON2bits.INTEDG0 = 0;         
    INTCON2bits.INTEDG1 = 0;          
    INTCON2bits.INTEDG2 = 0;  
    TMR1H = 0;                              // Reset Timer1
    TMR1L = 0;                              //
    PIR1bits.TMR1IF = 0;                    // Clear timer 1 interrupt flag
    PIE1bits.TMR1IE = 1;                    // Enable Timer 1 interrupt
    INTCONbits.PEIE = 1;                    // Enable Peripheral interrupt
    INTCONbits.GIE = 1;                     // Enable global interrupts

}
void Enable_INT_Interrupt() {
    INTCON3bits.INT1IE = 1;
    INTCON2bits.INTEDG1 = 0;  
}

void interrupt  high_priority chkisr() 
{    
    if (PIR1bits.TMR1IF == 1) TIMER1_isr();
    if (INTCONbits.INT0IF == 1) INT0_isr();         // check the INT0 interrupt
    if (INTCON3bits.INT1IF == 1) INT1_isr();        // check the INT1 interrupt
    if (INTCON3bits.INT2IF == 1) INT2_isr();        // check the INT2 interrupt
}

void TIMER1_isr(void)
{
    Nec_state = 0;                          // Reset decoding process
    INTCON2bits.INTEDG1 = 0;                // Edge programming for INT0 falling edge
    T1CONbits.TMR1ON = 0;                   // Disable T1 Timer
    PIR1bits.TMR1IF = 0;                    // Clear interrupt flag
}

void force_nec_state0()
{
    Nec_state=0;
    T1CONbits.TMR1ON = 0;
}


void INT1_isr() 
{  
// put your code from your IR lab here
    INTCON3bits.INT1IF = 0;                  // Clear external interrupt INT1IF
        if (Nec_State != 0)
        {
            Time_Elapsed = (TMR1H << 8) | TMR1L;// Store Timer1 value
            TMR1H = 0;                          // Reset Timer1
            TMR1L = 0;
        }

        switch(Nec_State)
        {
            case 0 :
            {
                                                // Clear Timer 1
                TMR1H = 0;                      // Reset Timer1
                TMR1L = 0;                      //
                PIR1bits.TMR1IF = 0;            //
                T1CON = 0x90;                   // Program Timer1 mode with count = 1usec using System clock running at 8Mhz
                T1CONbits.TMR1ON = 1;           // Enable Timer 1
                bit_count = 0;                  // Force bit count (bit_count) to 0
                Nec_code = 0;                   // Set Nec_code = 0
                Nec_State = 1;                  // Set Nec_State to state 1
                PORTE = Nec_State;				// 
                INTCON2bits.INTEDG1 = 1;        // Change Edge interrupt of INT 1 to Low to High            
                return;
            }

            case 1 :
            {
                if((8500 <= Time_Elapsed) && (Time_Elapsed <= 9500)){
                    Nec_State = 2;
                    PORTE = Nec_State;
                }
                else{
                    Reset_Nec_State(); //call function
                }
                INTCON2bits.INTEDG1 = 0;  // Change Edge interrupt of INT 1 to High to Low
                return;
            }

            case 2 :                            // Add your code here
            {
                if((4000 <= Time_Elapsed) && (Time_Elapsed <= 5000)){
                    Nec_State = 3;
                    PORTE = Nec_State;
                }
                else{
                    Reset_Nec_State();
                }
                INTCON2bits.INTEDG1 = 1;        // Change Edge interrupt of INT 1 to Low to High
                return;
            }

            case 3 :                            // Add your code here
            {
               if((400 <= Time_Elapsed) && (Time_Elapsed <= 700)){
                    Nec_State = 4;
                    PORTE = Nec_State;
               } 
               else{
                    Reset_Nec_State();
                }
                INTCON2bits.INTEDG1 = 0;  // Change Edge interrupt of INT 1 to High to Low
                return;
            }

            case 4 :                            // Add your code here
            {
                if((400 <= Time_Elapsed) && (Time_Elapsed <= 1800)) {
                    Nec_code = Nec_code << 1; //shift left by 1 and store new value back

                    if(1000 < Time_Elapsed) {
                        Nec_code = (Nec_code + 1);
                    }

                    bit_count = (bit_count + 1);

                    if(31 < bit_count){
                        Nec_Button = Nec_code >> 8; //set and shift right by 8
                        Nec_State = 0;
                        PORTE = Nec_State;
                        Nec_OK = 1;
                        INTCON3bits.INT1IE = 0; // Prob Register 3 idk
                    } 
                    else{
                        Nec_State = 3;
                        PORTE = Nec_State;
                    }    
                }
                else{
                    Reset_Nec_State();
                }
                INTCON2bits.INTEDG1 = 1;        // Change Edge interrupt of INT 1 to Low to High
                return;
            }
        }

}

void Reset_Nec_State()
{
    Nec_State = 0;
    T1CONbits.TMR1ON = 0;
}

void INT2_isr() 
{
    int k;
    for (k=0; k<20000;k++);
    INTCON3bits.INT2IF = 0; 		
    INT2_flag = 1;
} 

void INT0_isr() 
{  
    INTCONbits.INT0IF == 0;
    INT0_flag = 1;
    
} 