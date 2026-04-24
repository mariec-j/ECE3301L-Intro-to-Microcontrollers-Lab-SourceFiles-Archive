#include <xc.h>
#include <p18f4620.h>
#include <stdio.h>
#include <math.h>
#include <usart.h>
#pragma config OSC = INTIO67
#pragma config WDT=OFF
#pragma config LVP=OFF
#pragma config BOREN =OFF

// Defining C 0-2 ports to RGB pin colors
#define D1_RED PORTCbits.RC0
#define D1_GREEN PORTCbits.RC1
#define D1_BLUE PORTCbits.RC2

// Defining C 3-5 ports to RGB pin colors
#define D2_RED PORTCbits.RC3
#define D2_GREEN PORTCbits.RC4
#define D2_BLUE PORTCbits.RC5

// Defining E ports to RGB pin colors
#define D3_RED PORTEbits.RE0
#define D3_GREEN PORTEbits.RE1
#define D3_BLUE PORTEbits.RE2

// BCD Digit array
unsigned int BCD[10] = {0x01, 0x4F, 0x12, 0x06, 0x4C, 0x24, 0x20, 0x0F, 0x00, 0x0C};

// One second delay
void Delay_One_Sec()
{
for (int I=0; I < 17833; I++);
}

// Setting D1 function
void Set_D1_Color(int TempF) {
    unsigned char code = (TempF < 10) ? 0 : (TempF / 10);
    if (code > 7) code = 7;
    unsigned char color[8] = {
        0b000, // off
        0b100, // red
        0b010, // green
        0b110, // yellow
        0b001, // blue
        0b101, // purple
        0b011, // cyan
        0b111  // white
    };
    unsigned char c = color[code];
    D1_RED   = (c >> 2) & 1;
    D1_GREEN = (c >> 1) & 1;
    D1_BLUE  = c & 1;
}
// Setting D2 function
void Set_D2_Color(int TempF) {
    char color = (TempF < 35) ? 0 :
               (TempF <= 45) ? 1 :
               (TempF <= 55) ? 2 :
               (TempF <= 65) ? 3 :
               (TempF <= 75) ? 4 :
               (TempF <= 78) ? 5 :
               (TempF <= 82) ? 6 : 7;

    D2_RED   = color & 1;
    D2_GREEN = (color >> 1) & 1;
    D2_BLUE  = (color >> 2) & 1;
}

// Functions to set RGB LED to colors
void SET_D3_OFF() {     // 000
    D3_RED = 0;
    D3_GREEN = 0;
    D3_BLUE = 0;
}
void SET_D3_RED() {     // 001
    D3_RED = 1;
    D3_GREEN = 0;
    D3_BLUE = 0;
}
void SET_D3_GREEN() {   // 010
    D3_RED = 0;
    D3_GREEN = 1;
    D3_BLUE = 0;
}
void SET_D3_YELLOW() {  // 011
    D3_RED = 1;
    D3_GREEN = 1;
    D3_BLUE = 0;
}
void SET_D3_BLUE() {    // 100
    D3_RED = 0;
    D3_GREEN = 0;
    D3_BLUE = 1;
}
void SET_D3_PURPLE() {  // 101
    D3_RED = 1;
    D3_GREEN = 0;
    D3_BLUE = 1;
} 
void SET_D3_CYAN() {    // 110
    D3_RED = 0;
    D3_GREEN = 1;
    D3_BLUE = 1;
}
void SET_D3_WHITE() {   // 111
    D3_RED = 1;
    D3_GREEN = 1;
    D3_BLUE = 1;
}

// ADCON 0-2 setting functions
void Init_ADC(void){
    ADCON1=0x1B ; // select pins AN0 through AN3 as analog signal, VDD-VSS as
                    // reference voltage
    ADCON2=0xA9; // right justify the result. Set the bit conversion time (TAD)
                    // and acquisition time
}
// ADCON0 select pin
void Set_ADCON0 (char AN_pin)
{
    ADCON0 = AN_pin * 4 + 1;
}

// function to set TRISx values
void Init_TRIS() {
    TRISA = 0xFF; 
    TRISB = 0x00;
    TRISC = 0x00;
    TRISD = 0x00;
    TRISE = 0x00;
}

// ADC Conversion function
unsigned int get_full_ADC(void)
{
    unsigned int result;
    ADCON0bits.GO=1; // Start Conversion
    while(ADCON0bits.DONE==1); // wait for conversion to be completed
    result = (ADRESH * 0x100) + ADRESL; // combine result of upper byte and
                                        //lower byte into result
    return result; // return the result in mV
} 

// voltage to temperature conversion
float TEMP_CONVERT(float voltage) {
    // V = (-5.50 mV / oC) T + 1035 mV
    float temperature = (1035.0 - voltage)/(5.5); // V to deg C
    return (temperature*1.80) + 32.0; // return in deg F
}

// functions for making an output for TeraTerm
void putch (char c) {
    while (!TRMT);
    TXREG = c;
}
void Init_UART() {
    OpenUSART (USART_TX_INT_OFF & USART_RX_INT_OFF &
    USART_ASYNCH_MODE & USART_EIGHT_BIT & USART_CONT_RX &
    USART_BRGH_HIGH, 25);
    OSCCON = 0x60;
}


void main()
{
    Init_UART();
    Init_ADC();
    Init_TRIS();
    
    while (1) {
        Set_ADCON0(0);
        int AN0_volt_var = get_full_ADC();
        float AN0_voltage_mV = AN0_volt_var * 4.0;
        float AN0_temp_var_F = TEMP_CONVERT(AN0_voltage_mV);
        int AN0_tempF = (int)AN0_temp_var_F;
        
        // Print to TeraTerm
        printf("Voltage = %f mV \r\n", AN0_voltage_mV);
        printf("Temperature = %d F \r\n", AN0_tempF);
        
        // Temp BCD output for dual 7-segment display
        PORTD = BCD[AN0_tempF/10];  // Upper
        PORTB = BCD[AN0_tempF%10];  // Lower

        // D1 output
        Set_D1_Color(AN0_tempF);
        
        // D2 output
        Set_D2_Color(AN0_tempF);
            

        // things relating to photosensor
        Set_ADCON0(1); // changing AN pin to AN1
        int AN1_volt_var = get_full_ADC();
        float AN1_volts = (AN1_volt_var * 4.0) / 1000.0;
        // Teraterm
        printf("Light Voltage = %f V \r\n\n", AN1_volts);
        
        //D3 output
        if(AN1_volts < 2.6) { SET_D3_WHITE(); }
        if(AN1_volts >= 2.6 && AN1_volts < 2.9) { SET_D3_CYAN(); }
        if(AN1_volts >= 2.9 && AN1_volts < 3.2) { SET_D3_YELLOW(); }
        if(AN1_volts >= 3.2 && AN1_volts < 3.6) { SET_D3_RED(); }
        if(AN1_volts >= 3.6) { SET_D3_OFF(); }
        
        Delay_One_Sec();
        Delay_One_Sec();
        Delay_One_Sec();
    }   
}