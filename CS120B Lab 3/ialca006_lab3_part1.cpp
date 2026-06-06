/*        Your Name & E-mail: Isaiah Alcayde ialca006@ucr.edu

*          Discussion Section: 022

 *         Assignment: Lab 3  Exercise 1

 *         Exercise Description:

 *        

 *         I acknowledge all content contained herein, excluding template or example code, is my own original work.

 *

 *         Demo Link: 

 */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "timerISR-4.h"
#include "serialATmega-3-1.h"

void ADC_init() {
  ADMUX = 0x40;
  ADCSRA = 0x87;
  ADCSRB = 0x00;
}

unsigned int ADC_read(unsigned char chnl){ // used when getting 0-1023 from an analog pin
//                                  ^^^^ unsigned char chnl selects which pin you're reading the analog signal from 
    ADMUX |= 0xFF & chnl;
    ADCSRA = ADCSRA | 0x40;
    while((ADCSRA >> 6)&0x01) {} 

    uint8_t low, high;

    low = ADCL;
    high = ADCH;

    return ((high << 8) | low);
}

// Make sure to at least understand what these functions are doing

long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void Tick() {
  // TODO: Implement your Tick Function
  unsigned int potentiometer = ADC_read(1); //  potentiomer is connected A1 on arduino, read channel 1
  serial_println(potentiometer, 10); // set to 10 just like function parameter
}

int main(void){
  // TODO: Initialize your I/O pins
  DDRC = 0x00; // initialize analog inputs
  PORTC = 0x02; // PORTC initialized to read potentiometer, PC1 is A1 on arduino, 0b00000010

  DDRB = 0x00; // not used
  PORTB = 0x00;

  DDRD = 0x00;
  PORTD = 0x00; // not used 

  ADC_init();
  serial_init(9600);
  TimerSet(500); // set 500ms period
  TimerOn(); // turn on timer
  while (1){
    Tick(); // Execute one synchSM tick
    while (!TimerFlag){} // Wait for SM period
    TimerFlag = 0;
  }
  return 0;
}
