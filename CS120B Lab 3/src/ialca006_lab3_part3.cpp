/*        Your Name & E-mail: Isaiah Alcayde

*          Discussion Section: 022

 *         Assignment: Lab 3  Exercise 2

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

unsigned char SetBit(unsigned char x, unsigned char k, unsigned char b) {
  return (b ? (x | (0x01 << k)) : (x & ~(0x01 << k)) );
  // Set bit to 1 Set bit to 0
}

unsigned char GetBit(unsigned char x, unsigned char k) {
  return ((x & (0x01 << k)) != 0);
}

// the last bit is used for decimal point - used for exercise 3
// 7 bits, last 8th bit is decimal point
int nums[16] = {0b0111111, // 0
                0b0000110, // 1
                0b1011011, // 2
                0b1001111, // 3 
                0b1100110, // 4
                0b1101101, // 5
                0b1111101, // 6
                0b0000111, // 7
                0b1111111, // 8
                0b1101111, // 9
                0b1110111, // a
                0b1111100, // b
                0b0111001, // c 
                0b1011110, // d
                0b1111001, // e
                0b1110001  // f 
                }; 

//TODO: complete outNum()
void outNum(int num){
    unsigned char temp = nums[num]; // put our counter variable into the nums array to find the proper 8 bits

    // assign temp to portb and portd for the 7 seg display
	  PORTB = (temp & 0b00011111); // depends on your wiring. Assign bits (e-a), which are bits (4-0) from nums[] to register PORTB
    PORTD = ((temp & 0b01100000) << 1 | (PORTD & 0b00111100)); // Assign bits (g & f) which are bits 6 & 5 of nums[] to register PORTD

    //f and g are pin 6 and 7 respectively
    // shift the bits into those place
}

// Provided ADC functions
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

// Provided map()
long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

enum states {Start, AM, FM} state; //TODO: finish the enum for the SM

void Tick() {
  unsigned int potentiometer = ADC_read(1); //  potentiomer is connected A1 on arduino, read channel 1
  
  // State Transistions
  switch (state) {
    case Start:
      state = AM;
      break;

    case AM:
      if((PINC >> 0) & 0x01){ // if button press = 1, switch to next FM
        state = FM; // transition into FM state when button press
        break;
      }
      else{ // no button press, therefore just stay here
        state = AM;
        break;
      }
    case FM:
      if((PINC >> 0) & 0x01){ // if button press = 1, switch to AM
        state = AM;
        break;
      }
      else{
        state = FM;
        break;
      }
    default:
      state = Start;
      break;
  }

  // State Actions
  switch (state) {
    case AM: // state action, when in AM state, set LED to green and ID7S to 0-9 format
      outNum(map(potentiometer, 0, 1023, 0, 9));  // display 0-9 on the ID7S
      
      // if outNum is is 4, then we must switch the LED to red
      if(map(potentiometer, 0, 1023, 0, 9) == 4){
        PORTD = SetBit(PORTD, 2, 1); // turn buzzer on
        PORTD = (0b00100100) | (PORTD & 0b11000000); // set PORT D pin 5 on with 1 for red
      }
      else{
        PORTD = SetBit(PORTD, 2, 0); // turn buzzer off
        PORTD = (0b00010000) | (PORTD & 0b11000000); // set PORT D pin 4 on with 1 for green
      }
      break;
    case FM:
      outNum(map(potentiometer, 0, 1023, 10, 15)); // display A-F on the ID7S
      if(map(potentiometer, 0, 1023, 10, 15) == 14){
        PORTD = SetBit(PORTD, 2, 1); // turn buzzer on
        PORTD = (0b00100100) | (PORTD & 0b11000000); // set PORT D pin 5 on with 1 for red
      }
      else{
        PORTD = SetBit(PORTD, 2, 0); // turn buzzer off
        PORTD = (0b00001000) | (PORTD & 0b11000000); // set PORT d pin 3 on with 1 for blue
      }
      break;
    default:
      break;
  }
}

int main(void) {
  //TODO: initialize all outputs and inputs
  DDRC = 0x00; // initialize analog inputs
  PORTC = 0x03; // PORTC initialized to read potentiometer, PC1 is A1 on arduino, 0b00000011, PC 0 is the button input

  DDRB = 0x1F;
  PORTB = 0x00;

  // port D has ~5, 4, and 3 for the RGB LED respectively
  DDRD = 0b11111100;
  PORTD = 0x00;

  ADC_init();
  TimerSet(100); 
  TimerOn();

  while (1){
    Tick(); // Execute one synchSM tick
    while (!TimerFlag){} // Wait for SM period
    TimerFlag = 0; // Lower flag
  }

  return 0;
}