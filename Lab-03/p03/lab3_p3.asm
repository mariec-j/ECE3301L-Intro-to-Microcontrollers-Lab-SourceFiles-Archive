#include <P18F4620.inc> 
 	config 		OSC = INTIO67 
 	config 		WDT = OFF 
 	config 		LVP = OFF 
 	config 		BOREN = OFF 

 		ORG 0x0000
START:

	MOVLW 	0x0F ; 
 	MOVWF 	ADCON1 ;

	MOVLW 	0xFF; 
 	MOVWF 	TRISB ; 
 	MOVLW 	0x00 ; 
 	MOVWF 	TRISC ; 

MAIN_LOOP: ; 

 	MOVF 	PORTB, W ; W = PORTB
	ANDLW 	0x07 ; W & 0x07
 	MOVWF 	PORTC ; PORTC = W


	GOTO 	MAIN_LOOP ;  
 	END 
