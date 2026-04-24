#include <P18F4620.inc> 

 	config 		OSC = INTIO67 
 	config 		WDT = OFF 
 	config 		LVP = OFF 
 	config		BOREN = OFF

	Counter_L 	equ 	0x20 
	Counter_H 	equ 	0x21 
	Color_Value 	equ 	0x28 
	Loop_Count 	equ 	0x29 

	; Constant declarations 

	Delay1 		equ 	0xFF 
	Delay2 		equ	0xF4 

		ORG 0x0000 

; CODE STARTS FROM THE NEXT LINE 

START: 

 	ORG 	0x0000 

START: 

 	MOVLW 	0x0F ; 
 	MOVWF 	ADCON1 ; 
 
	MOVLW 	0x00 ; 
 	MOVWF 	TRISC ; 
 
WHILE_LOOP: ; 

 	MOVLW 0x00 ; i = 0
 	MOVWF Color_Value ; 
 	MOVLW 0x08 ; max count = 8
 	MOVWF Loop_Count ; 
 
FOR_LOOP: 

 	MOVF 	Color_Value,W ; W = Color_Value
 	MOVWF 	PORTC ; PORTC = i
 	CALL 	DELAY_ONE_SEC ; delay 1 sec
 
	INCF 	Color_Value,F ; increment color val
 	DECF 	Loop_Count,F ; Loop_Count = Loop_Count - 1
 	BNZ 	FOR_LOOP ; Loop_Count == 0? If not go to FOR_LOOP
 ; 
 	GOTO 	WHILE_LOOP ; loop back to WHILE_LOOP

; Reiterating the constants of Delay1 and Delay2
	; Delay1 = 0xFF
	; Delay2 = 0xA4

DELAY_ONE_SEC: 
	MOVLW	Delay1 ; 
	MOVWF 	Counter_H ; 

    LOOP_OUTER: 
	NOP ; 
	MOVLW 	Delay2 ; 
	MOVWF 	Counter_L ; 

    LOOP_INNER: 
	NOP ; 
	DECF	Counter_L,F ; 
	BNZ 	LOOP_INNER ; 

	DECF 	Counter_H,F ; 
	BNZ 	LOOP_OUTER ; 
RETURN 

 
END