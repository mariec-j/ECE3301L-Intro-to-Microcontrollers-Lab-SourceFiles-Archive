#include <xc.h>
#include <p18f4620.h>
#include "Interrupt.h"

// extern means that it's looking to another vari from a different file
// When interrupt flag 1, itll toggle those extern vari for later use in the main file

extern char INT0_Flag;
extern char INT1_Flag;
extern char INT2_Flag;
extern char EW_PED_SW;
extern char NS_PED_SW;
extern char MODE;

extern char Flashing_Request;
extern char Light_Sensor;



void init_INTERRUPT()
{
    //set flags to zero
    INTCONbits.INT0IF = 0;
    INTCON3bits.INT1IF = 0;
    INTCON3bits.INT2IF = 0;
    //1 for low to high and 0 for high to low
    INTCON2bits.INTEDG0 = 0;
    INTCON2bits.INTEDG1 = 0;
    INTCON2bits.INTEDG2 = 0;
    //program all IE for IF flags
    INTCONbits.INT0IE = 1;
    INTCON3bits.INT1IE = 1;
    INTCON3bits.INT2IE = 1;
    //enable GIE
    INTCONbits.GIE = 1;

/*
1. 
Look at the Interrupt Flag section above showing the ‘IF” flags. Write
the code to set those flags to logic 0. We need to clear those flags
before we can start any interrupt operations.
2. 
Do the same for the ‘INTEDGx’ flags by setting them with the proper
logic. A ‘1’ for low-to-high interrupt versus a ‘0’ for a high-to-low
interrupt. Since we are using a push-button, therefore when the switch
is pressed down, the logic of the signal to that switch will transition
from high to low. Choose the proper value (‘0’ or ‘1’) to program this
‘INTEDGx’ flag.
3. 
Next is to program all the ‘IE’ flags to 1 to enable each individual
INTx interrupt.
4. 
Finally, set the ‘GIE’ flag to 1 to enable the interrupt operation.
5. 
That will conclude that routine.                 */

}

void interrupt  high_priority chkisr()
{
//// For the Testing Phase
//    if (INTCONbits.INT0IF == 1) INT0_ISR(); // check if INT0 has occurred			
//    if (INTCON3bits.INT1IF == 1) INT1_ISR(); // check if INT1 has occurred
//    if (INTCON3bits.INT2IF == 1) INT2_ISR(); // check if INT2 has occurred	
    
//// For the Traffic Control
        if (INTCONbits.INT0IF == 1) INT0_ISR(); // check if INT0 has occurred			
        if (INTCON3bits.INT1IF == 1) INT1_ISR(); // check if INT1 has occurred	
        
        
    if (INTCON3bits.INT2IF == 1) INT2_ISR(); // check if INT2 has occurred
/*
1. 
A line was provided to check if INT0IF flag is set to 1. If so, call the
function INT0_ISR() to service that interrupt.
2. 
Add additional lines to take care of the other interrupts INT1 and INT2
and by calling the appropriate service routines for those interrupts.        */
}


// INTX ISR FUNCTIONS

void INT0_ISR() {
    INTCONbits.INT0IF=0; // Clear the interrupt 0 flag
    //replace INT0_Flag with NS_PED_SW
    if (MODE ==1) {
    NS_PED_SW = 1;
    INT0_Flag= 1;  
    }
}

void INT1_ISR() {
    INTCON3bits.INT1IF=0; // Clear the interrupt 1 flag
    //Replace INT1_Flag with EW_PED_SW
    if (MODE ==1) {
    EW_PED_SW = 1;
    INT1_Flag= 1;  
    }
}

void INT2_ISR() {
    INTCON3bits.INT2IF=0; // Clear the interrupt 2 flag
    //LAB 08 replace INT_Flag with Flashing_Request
    Flashing_Request = 1;
    INT2_Flag= 1; 
}

