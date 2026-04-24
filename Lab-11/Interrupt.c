
    #include <xc.h>
    #include <p18f4620.h>
    #include "Interrupt.h"

    unsigned char bit_count;
    unsigned int Time_Elapsed;

    unsigned long long Nec_code;
    unsigned char Nec_State = 0;

    extern char Nec_Button;
    extern short Nec_OK;

    void Init_Interrupt()
    {
        INTCON3bits.INT1IF = 0;                 // Clear external interrupt INT1IF
        INTCON2bits.INTEDG1 = 0;                // Edge programming for INT 1 falling edge H to L
        INTCON3bits.INT1IE = 1;                 // Enable external interrupt INT1IE

        TMR1H = 0;                              // Reset Timer1
        TMR1L = 0;                              //
        PIE1bits.TMR1IE = 1;                    // Enable Timer 1 interrupt
        PIR1bits.TMR1IF = 0;                    // Clear timer 1 interrupt flag
        INTCONbits.PEIE = 1;                    // Enable Peripheral interrupt
        INTCONbits.GIE = 1;                     // Enable global interrupts
    }

    void Enable_INT_Interrupt()
    {
        INTCON3bits.INT1IE = 1;          		// Enable external interrupt
        INTCON2bits.INTEDG1 = 0;        		// Edge programming for INT1 falling edge
    }    

    void interrupt high_priority chkisr()
    {
        if (PIR1bits.TMR1IF == 1) TIMER1_isr();
        if (INTCON3bits.INT1IF == 1) INTx_isr();
    }

    void TIMER1_isr(void)
    {
        Nec_State = 0;                          // Reset decoding process
        INTCON2bits.INTEDG1 = 0;                // Edge programming for INT 1 falling edge
        T1CONbits.TMR1ON = 0;                   // Disable T1 Timer
        PIR1bits.TMR1IF = 0;                    // Clear interrupt flag
    }

    void Reset_Nec_State()
    {
        Nec_State = 0;
        T1CONbits.TMR1ON = 0;
    }

    //put code here for lab 10 in the function below 
    void INTx_isr(void)
    {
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

            //Lab 10 additions below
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