/*----------------------------------------------------------------------------
 * Name:    sample.c
 * Purpose: to control led through EINT buttons 
 *        	- key1 switches on LED10 
 *				  - key2 switches off all LEDs 
 *			    - int0 switches on LED 11
 * Note(s): this version supports the LANDTIGER Emulator
 * Author: 	Paolo BERNARDI - PoliTO - last modified 07/12/2020
 *----------------------------------------------------------------------------
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2017 Politecnico di Torino. All rights reserved.
 *----------------------------------------------------------------------------*/
                  
#include <stdio.h>
#include "LPC17xx.h"                    /* LPC17xx definitions                */
#include "led.h"
#include "button.h"

/* Led external variables from funct_led */
extern unsigned char led_value;					/* defined in funct_led								*/
#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif
unsigned int lfsr_step(unsigned char current_state, unsigned char tap);

void delay (int seconds){
volatile unsigned long count = 200000UL * seconds;
	volatile int i;
	for(i = 0; i < count; i++){}
}

void LED_DISPLAY(unsigned char display_value){
	volatile int i;
	for (i = 0; i < 8; i++ ){
		if(display_value & (1U<<i)){
			LED_On(i);
		}
	}
}
	


/*----------------------------------------------------------------------------
  Main Program
 *----------------------------------------------------------------------------*/
int main (void) {
  
  SystemInit();  												/* System Initialization (i.e., PLL)  */
  LED_init();                           /* LED Initialization                 */
  BUTTON_init();												/* BUTTON Initialization              */
	
	unsigned char seed = 0xAA;
	const unsigned char tap_masks[] = {0x1E, 0x1D};
	volatile int j;
	volatile int i;
	volatile int k;
	volatile unsigned char output_Array [2] = {};
	volatile int steps = 0;
	

	
	if(seed != 0){
		
		
		// to display the seed on the leds  if the seed is not zero 
	LED_DISPLAY(seed);
	delay(1);
	
	unsigned char current_state = seed;
	
	
	for(k = 0; k < 2; k++){
		volatile unsigned char tap = tap_masks[k];
		
		//to show the tap on the led 
		LED_init();
		LED_DISPLAY(tap);
		delay(1);
		
	
	
	// to initialize the leds at every iterations
	for (j = 0; j < 256; j++){
		LED_init();
	volatile unsigned char output = lfsr_step(current_state, tap);
	steps++;
	
		
		// here to loop on the result obtain and get the the position where there is a 1 and set the let at that position	
		LED_DISPLAY(output);
		delay(1);
		
		//seed never come back that is the previous state == new state
		if(current_state == output){
		output_Array[0] = steps;
		output_Array[1] = current_state;
			break;
	
		}
		
	
	// to get the current state for the next iteration if any 
	current_state = output;
	
		
		
	}
	
	//return of the computation 
		output_Array[0] = j;
		output_Array[1] = current_state;
	
	
	

}
	//display the sequence length
		LED_init();
		LED_DISPLAY(steps);
	
  while (1) {                           /* Loop forever                       */	
  }

}
	


}
