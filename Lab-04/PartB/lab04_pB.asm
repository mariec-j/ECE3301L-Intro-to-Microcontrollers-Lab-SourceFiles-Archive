#include<P18F4620.inc> 

    config        OSC = INTIO67 
    config         WDT = OFF 
    config        LVP = OFF 
    config        BOREN = OFF 
; Variables
    InA		EQU 0x08 ; char InA
    Result	EQU 0x09 ; char rsult
	ORG 0x0000
; Code begins here 
START: 

    MOVLW   0x0F ; 
    MOVWF   ADCON1 ; ADCON1 = 0x0F 
 
    MOVLW   0x0F ; 
    MOVWF   TRISA ; set PORT A as input 
 
    MOVLW   0x0F
    MOVWF   TRISB ; set PORT B as input 
 
    MOVLW   0x00
    MOVWF   TRISC ; set PORT C as output  
 
    MOVLW   0x00
    MOVWF   TRISD ; set PORT D as output 

    MOVLW   0x07
    MOVWF   TRISE ; set PORT E as input (Set bits 0-2 to be 1 only)
 
    MOVLW 0x00
    MOVWF PORTC
    MOVLW 0x00
    MOVWF PORTD    

MAIN_LOOP: ; while (1) {}
    MOVF    PORTA, W ; InA = PORTA
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   InA ; InA = W (masked)
   
; take 1's comp  
    MOVWF   InA, W ; W = InA
    COMF    InA, W ; W = ~InA

; masking result
    ANDLW    0x0F ; W = W & 0x0F
    MOVWF    Result; Result = W 
    MOVFF    Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE1 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE1: 
    
    GOTO MAIN_LOOP ;  

END