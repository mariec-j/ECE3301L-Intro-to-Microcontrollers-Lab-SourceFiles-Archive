#include <P18F4620.inc> 

 	config 		OSC = INTIO67 
 	config 		WDT = OFF 
 	config 		LVP = OFF 
 	config		BOREN = OFF
	
	Counter_L 	equ 	0x20 
	Counter_H 	equ 	0x21
	Loop_Count 	equ 	0x29

	;constants
	Delay1 		equ 	0xFF 
	Delay2 		equ	0xF4 
		
ORG 0x0000
	
	
START: 

	ORG 	0x0000 

START: 
    
 	MOVLW 	0x0F ; 
 	MOVWF 	ADCON1 ; 
 
	MOVLW 	0x00 ; 
 	MOVWF 	TRISC ;
	MOVLW	0x00 ;
	MOVWF	TRISD ;
	
	; array for C
	MOVLW	0x05 ;
	MOVWF	0x40 ;
	
	MOVLW	0x03 ;
	MOVWF	0x41 ;
	
	MOVLW	0x04 ;
	MOVWF	0x42 ;
	
	MOVLW	0x06 ;
	MOVWF	0x43 ;
	
	MOVLW	0x01 ;
	MOVWF	0x44 ;
	
	MOVLW	0x02 ;
	MOVWF	0x45 ;
	
	MOVLW	0x07 ;
	MOVWF	0x46 ;
	
	MOVLW	0x00 ;
	MOVWF	0x47 ;
	
	; array for D
	
	MOVLW	0x30
	MOVWF	0x50
	
	MOVLW	0x38
	MOVWF	0x51
	
	MOVLW	0x10
	MOVWF	0x52
	
	MOVLW	0x00
	MOVWF	0x53
	
	MOVLW	0x38
	MOVWF	0x54
	
	MOVLW	0x20
	MOVWF	0x55
	
	MOVLW	0x28
	MOVWF	0x56
	
	MOVLW	0x08
	MOVWF	0x57
 
WHILE_LOOP: ; 

 	
	MOVLW 0x08 ; 
 	MOVWF Loop_Count ; i = 8 
	
	LFSR	0,0x0040 ; array1 index = 0
	LFSR	1,0x0050 ; array2 index = 0;
 
FOR_LOOP: 

	MOVF	INDF0,W ; 
	MOVWF	PORTC ; PORTC = array1[i]
	MOVF 	INDF1,W ; 
 	MOVWF 	PORTD ; PORTD = array2[i]
	
 	CALL 	DELAY_ONE_SEC ; 
 
	INCF 	FSR0L,F ; array1 index++
	INCF 	FSR1L,F ; array2 index++
 	DECF 	Loop_Count,F ; i--
 	BNZ 	FOR_LOOP ; i == 0? if no go to FOR_LOOP
 ; 
 	GOTO 	WHILE_LOOP ;
	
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