#pragma config OSC = INTIO67
#pragma config WDT = OFF
#pragma config LVP = OFF
#pragma config BOREN = OFF

#include <stdio.h>
#include <stdlib.h>
#include <xc.h>
#include <math.h>
#include <p18f4620.h>
#include <string.h>

#include "main.h"
#include "utils.h"
#include "Main_Screen.h"
#include "ST7735_TFT.h"
#include "Interrupt.h"

void Set_NS(char color);
void Set_NSLT(char color);
void Set_EW(char color);
void Set_EWLT(char color);
void PED_Control( char Direction, char Num_Sec);
void Day_Mode();
void Night_Mode();
void Do_Flashing();
//void Wait_N_Seconds (char);
//void Wait_One_Second_With_Beep();
//void Wait_One_Second();

#define _XTAL_FREQ  8000000             // Set operation for 8 Mhz
#define TMR_CLOCK   _XTAL_FREQ/4        // Timer Clock 2 Mhz

char dir;
char Count;                             // RAM variable for Second Count
char PED_Count;                         // RAM variable for Second Pedestrian Count

char  MODE;
char direction;
float volt;

char Light_Sensor;
//define new vars LAB8
char INT0_Flag;
char INT1_Flag;
char INT2_Flag;

// PED vars
char NS_PED_SW = 0;
char EW_PED_SW = 0;

//LAB 08 PARTC
char Flashing_Request = 0;
char Flashing_Status = 0; 

void main(void)
{
    OSCCON = 0x70;                      // set the system clock to be 1MHz 1/4 of the 4MHz
    TRISA = 0x1F;                       //inputs RA0/AN0-RA4 inputs,RA5 output
    TRISB = 0x07;                       // outputs
    TRISC = 0x00;                       // set PORTC as outputs
    TRISD = 0x00;                       // set PORTD as outputs
    TRISE = 0x00;                       // set PORTE as outputs
    Init_ADC();
    Init_UART();

    Initialize_LCD_Screen();                        // Initialize the TFT screen
//LAB08 
    RBPU = 0; 
    init_INTERRUPT(); 
 
//    while (1) { 
//        // Do nothing, 
//        if (INT0_Flag == 1) 
//        { 
//            INT0_Flag = 0; // clear the flag 
//            printf ("INT0 interrupt pin detected \r\n"); 
//            // print a message that INT0 has occurred 
//            printf("INT0 has occurred \r\n");
//        } 
//        if (INT1_Flag == 1) 
//        { 
//            INT1_Flag = 0; // clear the flag 
//            printf ("INT1 interrupt pin detected \r\n"); 
//            // print a message that INT1 has occurred 
//            printf("INT1 has occurred \r\n");
//        } 
//        if (INT2_Flag == 1) 
//        { 
//            INT2_Flag = 0; // clear the flag 
//            printf ("INT2 interrupt pin detected \r\n"); 
//            // print a message that INT2 has occurred 
//            printf("INT2 has occurred \r\n");
//        } 
//    }    

    while(1)                                    // forever loop
    {
        volt = Read_Volt(0);                        // 
        printf("Light Voltage = %f V \r\n", volt);
        MODE = volt < 2.5 ? 1:0;                 // Mode = 1, Day_mode, Mode = 0 Night_mode
        
        if (MODE == 1)    
        {
            Day_Mode();                         // calls Day_Mode() function
            MODE_LED = 1;
        }
        else
        {
            Night_Mode();                       // calls Night_Mode() function
            MODE_LED = 0;
        }
        
        //LAB 08 PARTC 
        if (Flashing_Request == 1) 
        { 
            Flashing_Request = 0; 
            Flashing_Status = 1; 
            Do_Flashing();
        }
    }
}


void Set_NS (char color) 
{ 
    switch (color) 
    { 
        case OFF: NS_RED =0;NS_GREEN=0;break;        // Turns off the NS LED 
        case RED: NS_RED =1;NS_GREEN=0;break;       // Sets NS LED RED 
        case GREEN: NS_RED =0;NS_GREEN=1;break;      // sets NS LED GREEN 
        case YELLOW: NS_RED =1;NS_GREEN=1;break;  // sets NS LED YELLOW 
    }
    direction = NS;
    update_LCD_color (direction, color);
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
    direction = NSLT;
    update_LCD_color (direction, color);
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
    direction = EW;
    update_LCD_color (direction, color);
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
    direction = EWLT;
    update_LCD_color (direction, color);
}

void PED_Control( char direction, char Num_Sec)
{ 
    // 0 = NS
    // 1 = EW
    
    // Make sure displays are clear
    update_LCD_PED_Count(direction, 0);
    //countdown
    for(char i = Num_Sec-1; i > 0; i--) {
        if (direction == EW) {
            update_LCD_PED_Count(EW, i);
        }
        else {
            update_LCD_PED_Count(NS, i);
        }
    Wait_One_Second_With_Beep();
    }
    if (direction == EW) {
        EW_PED_SW = 0;
        }
    else {
        NS_PED_SW = 0;
        }
    update_LCD_PED_Count(direction, 0);
    Wait_One_Second_With_Beep();
}

void Night_Mode(){
    printf("Night Mode\r\n\n");
    EW_PED_SW = 0;
    NS_PED_SW = 0;
    Set_EW(RED);
    Set_EWLT(RED);
    Set_NSLT(RED);
    Set_NS(GREEN);
    Wait_N_Seconds(NIGHT_NS_WAIT);
    
    Set_NS(YELLOW);
    Wait_N_Seconds(3);
    
    Set_NS(RED);
    /////step 5 chekc logic state of EWLT_SW
    if(EW_LT_SW == 1) {      // Step 5 do instructions 6-8
       Set_EWLT(GREEN);     //step 6
       Wait_N_Seconds(NIGHT_EW_LT_WAIT);   //Step 6
       Set_EWLT(YELLOW);    //Step 7
       Wait_N_Seconds(3);   //Step 7
       Set_EWLT(RED);       //Step 8
    }
    //Step 5; else do instructions 9-end?
    Set_EW(GREEN);          //S9
    Wait_N_Seconds(NIGHT_EW_WAIT);      //S9
    Set_EW(YELLOW);         //S10
    Wait_N_Seconds(3);      //S10
    Set_EW(RED);            //S11

    if(NS_LT_SW == 1){ //S12 ; S13-S15
        Set_NSLT(GREEN);//S13
        Wait_N_Seconds(NIGHT_NS_LT_WAIT); //S13
        Set_NSLT(YELLOW); //S14
        Wait_N_Seconds(3);//S14
        Set_NSLT(RED);//S15
        return;
    }
    else
        return;
}

void Day_Mode(){
    printf("Day Mode\r\n\n");
    Set_EW(RED);
    Set_EWLT(RED);
    Set_NSLT(RED);
    Set_NS(GREEN);
    
    if(NS_PED_SW == 1)// STEP 2
        PED_Control(NS, PEDESTRIAN_NS_WAIT);// check arguments

    Wait_N_Seconds(NS_WAIT);//S2//S3 
    Set_NS(YELLOW);
    Wait_N_Seconds(3);
    Set_NS(RED);//S5
    if(EW_LT_SW == 1){//7-9
        Set_EWLT(GREEN);
        Wait_N_Seconds(EW_LT_WAIT);
        Set_EWLT(YELLOW);
        Wait_N_Seconds(3);
        Set_EWLT(RED);
    }
    //10 - end
    Set_EW(GREEN);
    if(EW_PED_SW == 1) //Ped count down
        PED_Control(EW,PEDESTRIAN_EW_WAIT);
          
    //S11
    Wait_N_Seconds(EW_WAIT);  
    Set_EW(YELLOW);     //S12
    Wait_N_Seconds(3);
    Set_EW(RED);        //S13
    if(NS_LT_SW == 1){   //S14 
        Set_NSLT(GREEN);    //Step 15-17
        Wait_N_Seconds(NS_LT_WAIT);
        Set_NSLT(YELLOW);
        Wait_N_Seconds(3);
        Set_NSLT(RED);
        return;
    }
    
    else if (NS_LT_SW == 0){//Step 18 so just end day mode
        return;
    }
            
}

void Do_Flashing() {
    
    while(Flashing_Status == 1){
            if(Flashing_Request == 0){
                Set_EW(RED);
                Set_EWLT(RED);
                Set_NSLT(RED);
                Set_NS(RED);
                Wait_One_Second();
                Set_EW(OFF);
                Set_EWLT(OFF);
                Set_NSLT(OFF);
                Set_NS(OFF);
                Wait_One_Second();
            }
            else {
                //code for else
                Flashing_Request = 0;
                Flashing_Status = 0;
            }
        }
    
}
//void Wait_One_Second()							//creates one second delay and blinking asterisk
//{
//    SEC_LED = 1;
//    Draw_Star();
//    Wait_Half_Second();                         // Wait for half second (or 500 msec)
//    SEC_LED = 0;
//    Erase_Star();
//    Wait_Half_Second();                         // Wait for half second (or 500 msec)
//	// add code here
//}

//void Wait_One_Second_With_Beep()				//creates one second delay as well as sound buzzer
//{
//    SEC_LED = 1;
//    Draw_Star();
//    Activate_Buzzer();
//    Wait_Half_Second();                         // Wait for half second (or 500 msec)
//
//    SEC_LED = 0;
//    Erase_Star();
//    Deactivate_Buzzer();
//    Wait_Half_Second();                         // Wait for half second (or 500 msec)
//	// add code here;
//}
 

//void Wait_N_Seconds (char seconds)
//{
//    char I;
//    for (I = seconds; I> 0; I--)
//    {
//		// add code here;
//        Wait_One_Second();          			// calls Wait_One_Second for x number of times
//        
//    }
//	// add code here;
//}
  





