/*------------------------------------------------------------------------------
 * File:        UART_noSerialCable.c
 * Function:    Prints Hello in putty every second
 * Description: Doesn't need extra serial cable
 * Clocks:      ACLK = LFXT1 = 32768Hz, MCLK = SMCLK = default DCO
 *
 * Instructions: Set the following parameters in putty
 * Port: COM<NUM> check from the Device Manager -> Ports
 * Baud rate: 115200
 * Data bits: 8
 * Parity: None
 * Stop bits: 1
 * Flow Control: None
 *----------------------------------------------------------------------------*/
#include <msp430.h>
#include <stdint.h>
#define printMainMenu() PrintString("Hello")


void UART_setup(void) {
    //P3SEL |= BIT3 | BIT4;       // Set UC0TXD and UC0RXD to transmit and receive data
    P4SEL |= BIT4 + BIT5;   // Set USCI_A1 RXD/TXD to receive/transmit data
       UCA1CTL1 |= UCSWRST;    // Set software reset during initialization
       UCA1CTL0 = 0;           // USCI_A1 control register
       UCA1CTL1 |= UCSSEL_2;   // Clock source SMCLK

       UCA1BR0 = 0x09;         // 1048576 Hz  / 115200 lower byte
       UCA1BR1 = 0x00;         // upper byte
       UCA1MCTL = 0x02;        // Modulation (UCBRS0=0x01, UCOS16=0)
       UCA1CTL1 &= ~UCSWRST;   // Clear software reset to initialize USCI state machine
}

void UARTA1_putchar(char c) {
    while (!(UCA1IFG&UCTXIFG)); // Wait for previous character to transmit
        UCA1TXBUF = c;               // Put character into tx buffer
}

void PrintString(char * msg) {
    register int i = 0;
    for(i=0; i<strlen(msg); i++ ) UARTA1_putchar(msg[i]);
}

int main() {
    WDTCTL = WDT_ADLY_1000;
    UART_setup();                // Initialize USCI_A0 module in UART mode
    SFRIE1 |= WDTIE;                // Enable watchdog interrupts


    __bis_SR_register(LPM0_bits + GIE);
}


#pragma vector = WDT_VECTOR
__interrupt void watchdog_timer(void) {
    printMainMenu();
    PrintString("\r\n");
}
