#include <xc.h>
#include <p18f4620.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <usart.h>
#pragma config OSC = INTIO67
#pragma config WDT=OFF
#pragma config LVP=OFF
#pragma config BOREN =OFF

#define OFF 0 
#define RED 1
#define GREEN 2
#define YELLOW 3

#define SEC_LED PORTEbits.RE2
#define MODE_LED PORTEbits.RE1

#define NS_RED PORTAbits.RA1
#define NS_GREEN PORTAbits.RA2

#define NSLT_RED PORTCbits.RC2
#define NSLT_GREEN PORTCbits.RC3

#define EW_RED PORTCbits.RC4
#define EW_GREEN PORTCbits.RC5

#define EWLT_RED PORTBbits.RB7
#define EWLT_GREEN PORTEbits.RE0

/* Switch inputs */
#define NSPED_SW PORTAbits.RA3
#define EWPED_SW PORTAbits.RA4
#define NSLT_SW PORTAbits.RA5
#define EWLT_SW PORTCbits.RC0

unsigned int LIGHT_IN = 0;

const unsigned int BCD[] = {
    0xFF,  //OFF
    0x4F, // 1
    0x12, // 2
    0x06, // 3
    0x4C, // 4
    0x24, // 5
    0x20, // 6
    0x0F, // 7
    0x00, // 8
    0x04, // 9
};
/* 7-Seg Display Functions*/
void DO_DISPLAY_7SEG_LOWER (unsigned int digit) {
    PORTB = (PORTB&0x80) |(BCD[digit] & 0x7F);
}
void DO_DISPLAY_7SEG_UPPER (unsigned int digit) {
    PORTD = BCD[digit];
}
/* Beeping functions */
void Activate_Beep() {
    PR2 = 0b11111001;
    T2CON = 0b00000101;
    CCPR2L = 0b01001010;
    CCP2CON = 0b00111100;
}

void Deactivate_Beep() {
    CCP2CON = 0x0;
    PORTCbits.RC1 = 0;
}

/* Wait Functions */
void Wait_Half_Second () 
{ 
    T0CON = 0x03;   
    TMR0L = 0xDB;   ///////////// last
    TMR0H = 0xB;   //0xBD;   ///////////// first
    INTCONbits.TMR0IF = 0;  
    T0CONbits.TMR0ON = 1;  

while (INTCONbits.TMR0IF == 0);  
    T0CONbits.TMR0ON = 0;  
} 

void Wait_One_Second () 
{ 
    SEC_LED = 1;   
    Wait_Half_Second ();   
    SEC_LED = 0;   
    Wait_Half_Second ();   
} 

void Wait_One_Second_With_Beep () {
    SEC_LED = 1;
    Activate_Beep();
    Wait_Half_Second();
    SEC_LED = 0;
    Deactivate_Beep();
    Wait_Half_Second();
}

void Wait_N_Seconds (char seconds) 
{ 
char I; 
 for (I = 0; I< seconds; I++) 
 { 
  Wait_One_Second (); 
 } 
} 

/* UART initialization */
void init_UART () 
{ 
OpenUSART (USART_TX_INT_OFF & USART_RX_INT_OFF & 
USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX & 
USART_BRGH_HIGH, 25); 
OSCCON = 0x70; 
} 
void putch(char c) {
    while (!TRMT);
    TXREG = c;
}

/* ADCON Initialization */
void Init_ADCON() {
    ADCON0 = 0x01; 
    ADCON1 = 0x0E; // AN0 analog
    ADCON2 = 0xA9; 
}

/* ADCON input */
unsigned int get_full_ADC(void)
{
    unsigned int result;
    ADCON0bits.GO=1; // Start Conversion
    while(!ADCON0bits.DONE); // wait for conversion to be completed
    // Combine result of upper and lower bytes
    result = ((unsigned int)ADRESH * 0x100) + ADRESL; 
    return result; // return the result, to be divided by stepsize
} 
void Set_ADCON0 (char AN_pin) {
    ADCON0 = AN_pin * 4 + 1;
}

/* TRIS Initialization */
void Init_TRIS() {
    TRISA = 0xF9; //11111001
    TRISB = 0x00;
    TRISC = 0x01;
    TRISD = 0x00;
    TRISE = 0x00;
}

/* PART 3: Setting Direction*/
void Set_NS (char color) 
{ 
    switch (color) 
    { 
        case OFF: NS_RED =0;NS_GREEN=0;break;        // Turns off the NS LED 
        case RED: NS_RED =1;NS_GREEN=0;break;       // Sets NS LED RED 
        case GREEN: NS_RED =0;NS_GREEN=1;break;      // sets NS LED GREEN 
        case YELLOW: NS_RED =1;NS_GREEN=1;break;  // sets NS LED YELLOW 
    } 
} 

void Set_NSLT (char color) 
{ 
    switch (color) 
    { 
        case OFF: NSLT_RED =0;NSLT_GREEN=0;break;        // Turns off the NS LED 
        case RED: NSLT_RED =1;NSLT_GREEN=0;break;       // Sets NS LED RED 
        case GREEN: NSLT_RED =0;NSLT_GREEN=1;break;      // sets NS LED GREEN 
        case YELLOW: NSLT_RED =1;NSLT_GREEN=1;break;  // sets NS LED YELLOW 
    } 
} 

void Set_EW (char color) 
{ 
    switch (color) 
    { 
        case OFF: EW_RED =0;EW_GREEN=0;break;        // Turns off the NS LED 
        case RED: EW_RED =1;EW_GREEN=0;break;       // Sets NS LED RED 
        case GREEN: EW_RED =0;EW_GREEN=1;break;      // sets NS LED GREEN 
        case YELLOW: EW_RED =1;EW_GREEN=1;break;  // sets NS LED YELLOW 
    } 
}

void Set_EWLT (char color) 
{ 
    switch (color) 
    { 
        case OFF: EWLT_RED =0;EWLT_GREEN=0;break;        // Turns off the NS LED 
        case RED: EWLT_RED =1;EWLT_GREEN=0;break;       // Sets NS LED RED 
        case GREEN: EWLT_RED =0;EWLT_GREEN=1;break;      // sets NS LED GREEN 
        case YELLOW: EWLT_RED =1;EWLT_GREEN=1;break;  // sets NS LED YELLOW 
    } 
}

/* Pedestrian control */
void PED_Control (char Direction, char Num_Sec) {
    // 0 = NS
    // 1 = EW
    
    // Make sure displays are clear
    DO_DISPLAY_7SEG_UPPER(0);
    DO_DISPLAY_7SEG_LOWER(0);
    //countdown
    for(char i = Num_Sec-1; i > 0; i--) {
        if (Direction == 0)
            DO_DISPLAY_7SEG_UPPER(i);
        else
            DO_DISPLAY_7SEG_LOWER(i);
    Wait_One_Second_With_Beep();
    }
    //clear displays again
    DO_DISPLAY_7SEG_UPPER(0);
    DO_DISPLAY_7SEG_LOWER(0);
    Wait_One_Second_With_Beep();
}

/* Night and Day Modes*/
void Night_Mode(){
    printf("Night Mode\r\n\n");
    Set_EW(RED);
    Set_EWLT(RED);

    Set_NSLT(RED);
    Set_NS(GREEN);

    Wait_N_Seconds(6);
    
    Set_NS(YELLOW);
    Wait_N_Seconds(3);
    
    Set_NS(RED);
    /////step 5 chekc logic state of EWLT_SW
    if(EWLT_SW == 1) {      // Step 5 do instructions 6-8
       Set_EWLT(GREEN);     //step 6
       Wait_N_Seconds(7);   //Step 6
       Set_EWLT(YELLOW);    //Step 7
       Wait_N_Seconds(3);   //Step 7
       Set_EWLT(RED);       //Step 8
    }
    else {//Step 5; else do instructions 9-end?
        Set_EW(GREEN);      //S9
        Wait_N_Seconds(6);  //S9
        Set_EW(YELLOW);     //S10
        Wait_N_Seconds(3);  //S10
        Set_EW(RED);        //S11
    }
    if(NSLT_SW == 1){ //S12 ; S13-S15
        Set_NSLT(GREEN);//S13
        Wait_N_Seconds(8); //S13
        Set_NSLT(YELLOW); //S14
        Wait_N_Seconds(3);//S14
        Set_NSLT(RED);//S15
        return;
    }
    else if (NSLT_SW == 0){
        return;
    }
}

void Day_Mode(){
    printf("Day Mode\r\n\n");
    Set_EW(RED);
    Set_EWLT(RED);
    Set_NSLT(RED);
    Set_NS(GREEN);
    if(NSPED_SW == 1)// STEP 2
        PED_Control(0,8);// check arguments

    Wait_N_Seconds(7);//S2//S3 
    Set_NS(YELLOW);
    Wait_N_Seconds(3);
    Set_NS(RED);//S5
    if(EWLT_SW == 1){//7-9
        Set_EWLT(GREEN);
        Wait_N_Seconds(8);
        Set_EWLT(YELLOW);
        Wait_N_Seconds(3);
        Set_EWLT(RED);
    }
    //10 - end
    Set_EW(GREEN);
    if(EWPED_SW == 1) //Ped count down
        PED_Control(1,7);
          
    //S11
    Wait_N_Seconds(6);  
    Set_EW(YELLOW);     //S12
    Wait_N_Seconds(3);
    Set_EW(RED);        //S13
    if(NSLT_SW == 1){   //S14 
        Set_NSLT(GREEN);    //Step 15-17
        Wait_N_Seconds(7);
        Set_NSLT(YELLOW);
        Wait_N_Seconds(3);
        Set_NSLT(RED);
        return;
    }
    else if (NSLT_SW == 0){//Step 18 so just end day mode
        return;
    }
            
}

void main(void) { 
  OSCCON = 0x70;  
  Init_ADCON();
  Init_TRIS();
  init_UART();
  
  
while (1) { 
    
    // Set_XX() and PED_Control() testing
    /* for (int i=0; i<4;i++) { 
        Set_EW(i);  
        Set_EWLT(i);
        Set_NS(i); 
        Set_NSLT(i);// Set color for North-South Left-Turn direction 
        Wait_N_Seconds(1); // call Wait-N-Second routine to wait for 1 second 
    } 
    
    PED_Control(0,8);
    PED_Control(1,6); */
    
    // Main Traffic control code
    ADCON0 = 0x01; // Set ADC On
    Set_ADCON0(0); // Picking Channel AN0
    LIGHT_IN = get_full_ADC(); // Getting analog converted to digital number
    float volt = LIGHT_IN * 5 / 1024.0; // obtaining voltage
    int MODE = volt > 2.5 ? 1:0; 
    printf("Light Voltage = %f V \r\n", volt);
    
    /**
     * When...
     * volt > 2.5 -->  MODE = 1, Night_Mode()
     * volt <= 2.5 --> MODE = 0, Day_Mode()
     */
    if(MODE){
        MODE_LED = 0;
        Night_Mode();
    }
    else {
        MODE_LED = 1;
        Day_Mode();
    }
}
  
    return;
}