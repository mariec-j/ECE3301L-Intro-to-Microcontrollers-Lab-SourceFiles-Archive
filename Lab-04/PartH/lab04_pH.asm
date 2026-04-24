#include<P18F4620.inc> 

    config        OSC = INTIO67 
    config         WDT = OFF 
    config        LVP = OFF 
    config        BOREN = OFF 
; Variables
    InA		EQU 0x10 ; char InA
    InB		EQU 0x11 ; char InB	
    Result	EQU 0x12 ; char rsult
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
    
MAIN_LOOP:    
; masking A
    MOVF    PORTA, W ; InA = PORTA
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   InA ; InA = W (masked)
; masking B
    MOVF    PORTB, W ; InB = PORTB
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   InB ; InB = W (masked)
    
    BTFSC   PORTE, 2 ; skip next line if PORT E bit 2 is clear (0)
    GOTO    PORTE_bit2_EQ1
    GOTO    PORTE_bit2_EQ0

PORTE_bit2_EQ1: ; E = 001 (for now)
    BTFSC   PORTE, 1 ; skip next line if PortE.bit2 = 0
    GOTO    PORTE_bit21_EQ11
    GOTO    PORTE_bit21_EQ10

PORTE_bit2_EQ0: ; E = 000
    BTFSC   PORTE, 1 ; skip next line if PortE.bit1 = 0
    GOTO    PORTE_bit21_EQ01
    GOTO    PORTE_bit21_EQ00

PORTE_bit21_EQ11: ; E = 11X
    GOTO    PERFORM_TASK_BCD 

PORTE_bit21_EQ10: ; E = 10X
    GOTO    PERFORM_TASK_AND

PORTE_bit21_EQ01: ; E = 01
    BTFSC   PORTE, 0 ; is E0 = 0?
    GOTO    PERFORM_TASK_OR ; E = 011
    GOTO    PERFORM_TASK_XOR ; E = 010

PORTE_bit21_EQ00: ; E = 00
    BTFSC   PORTE, 0 ; is E0 = 0?
    GOTO    PERFORM_TASK_ADD ; E = 001
    GOTO    PERFORM_TASK_COMP ; E = 000

PERFORM_TASK_COMP:
    BCF	    PORTD, 7 ; This is to clear the Blue LED of the RGB
    BCF	    PORTD, 6 ; This is to clear the Green LED of the RGB
    BCF	    PORTD, 5 ; This is to clear the Red LED of the RGB
    ; D = E = 000
    CALL    SUB_COMP
    GOTO    MAIN_LOOP

PERFORM_TASK_ADD:
    BCF	    PORTD, 7
    BCF	    PORTD, 6
    BSF	    PORTD, 5
    ; D = E = 001
    CALL    SUB_ADD
    GOTO    MAIN_LOOP 
    
PERFORM_TASK_XOR:
    BCF	    PORTD, 7
    BSF	    PORTD, 6
    BCF	    PORTD, 5
    ; D = E = 010
    CALL    SUB_XOR
    GOTO    MAIN_LOOP 

PERFORM_TASK_OR:
    BCF	    PORTD, 7
    BSF	    PORTD, 6
    BSF	    PORTD, 5
    ; D = E = 011
    CALL    SUB_OR
    GOTO    MAIN_LOOP 

PERFORM_TASK_AND:
    BSF	    PORTD, 7
    BCF	    PORTD, 6
    BCF	    PORTD, 5
    ; D = E = 10X
    CALL    SUB_AND
    GOTO    MAIN_LOOP 

PERFORM_TASK_BCD:
    BSF	    PORTD, 7
    BSF	    PORTD, 6
    BCF	    PORTD, 5
    ; D = E = 11X
    CALL    SUB_BCD
    GOTO    MAIN_LOOP 


SUB_COMP:
; take 1's comp 
    MOVF    InA, W ; W = InA
    COMF    InA, W ; W = ~InA
    
; masking result
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE1 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE1: 
    RETURN
    
SUB_ADD:
; A + B = Result  
    ADDWF   InA, W ; W = A + B

; masking result
    ANDLW   0x1F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)
    
; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE2 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE2:
    RETURN
     
SUB_XOR:
; A ^ B = Result  
    XORWF   InA, W ; W = A ^ B

; masking result
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE3 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE3:
    RETURN
    
SUB_OR:
; A | B = Result  
    IORWF   InA, W ; W = A | B

; masking result
    ANDLW   0x0F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE4 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE4:
    RETURN
    
SUB_AND:
; A & B = Result  
    ANDWF   InA, W ; W = A & B

; masking result
    ANDLW   0x1F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE5 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE5:
    RETURN
    
SUB_BCD:
; BCD Conversion  
    MOVLW   0x09 ; W = 0x09
    CPFSGT  InA, 1 ;
    GOTO    NGREATER ; if <= 0x09, go to there
    GOTO    GREATER ; if > 0x09, go there

NGREATER:
    MOVF    InA, W
    GOTO    BCD_DONE
    
GREATER:
    MOVLW   0x06;
    ADDWF   InA, W

    
BCD_DONE:
; masking result
    ANDLW   0x1F ; W = W & 0x0F
    MOVWF   Result; Result = W 
    MOVFF   Result, PORTC ; PORT C = Result (coppied)

; Zero Flag
    BCF	    PORTD,0 ; PortD.bit0 = 0
    BNZ	    TEST_DONE6 ; 
    BSF	    PORTD,0 ; PortD.bit0 = 1
TEST_DONE6:
    RETURN
    
END