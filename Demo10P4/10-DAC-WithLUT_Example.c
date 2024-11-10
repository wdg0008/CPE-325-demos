#include <msp430.h> 
#include "sine_lut_256.h"



/**
 * main.c
 */
#define S1 P2IN&BIT1 // Defining switch 1
#define S2 P1IN&BIT1 // Defining switch 2
unsigned char index = 0;
int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
	// Timer B Configuration
	TB0CCTL0 = CCIE; // Timer Count Triggers Interrupt
	TB0CTL = TBSSEL_2 + MC_1; // SMCLK is source, and set to up mode
	TB0CCR0 = 999; // This will cause the interrupt to trigger 1000 times per second

	P3DIR = 0xFF; // Enable All pins on Port 3 as outputs.
	P3OUT = 0;

	__bis_SR_register(LPM0_bits + GIE);


	return 0;
}



#pragma vector=TIMERB0_VECTOR
__interrupt void timerISR2(void){

    index +=1;
    P3OUT = lut256[index];

}




