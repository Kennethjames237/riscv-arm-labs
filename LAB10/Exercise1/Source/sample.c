/*----------------------------------------------------------------------------
 * Name:    sample.c
 * Purpose: to control led through debounced buttons and Joystick
 *        	- key1 switches on the led at the left of the current led on, 
 *					- it implements a circular led effect,
 * 					- joystick UP function returns to initial configuration (led11 on) .
 * Note(s): this version supports the LANDTIGER Emulator
 * Author: 	Paolo BERNARDI - PoliTO - last modified 15/12/2020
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
#include "timer.h"
#include "RIT.h"
#include "joystick.h"

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif
/*----------------------------------------------------------------------------
  Main Program
 *----------------------------------------------------------------------------*/
int main (void) {
  	
	SystemInit();  												/* System Initialization (i.e., PLL)  */
  LED_init();                           /* LED Initialization                 */
  BUTTON_init();												/* BUTTON Initialization              */
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       	*/
	enable_RIT();													/* RIT enabled												*/  // RIT manages buttons.
	
	
	//selecting LEDs for timer 2 and 3
	
	LED_On(0); // for timer 2
	LED_On(1); // for timer 3
	
	
	// timer 2
	init_timer(2,0x3D090);                // because i need 100Hz below the threshold of 60Hz to not avoid the visible flicker T=1/F 
																				// i chosed 10Hz so t = 1/10hz = 0.01sec 
																				// so to know the number of count to pass i just do 0.1sec * 25000000 = 250000 => 0x3D090    (25MHz is the frequency of the PCONP)
	enable_timer(2);
	
	//timer 3
	init_timer(3,0x2625A0);								// because i need 10Hz below the threshold of 60Hz to not avoid the visible flicker T=1/F 
																				// i chosed 10Hz so t = 1/10hz = 0.1sec 
																				// so to know the number of count to pass i just do 0.1sec * 25000000 = 2500000 => 0x2625A0    (25MHz is the frequency of the PCONP)
	enable_timer(3);
	
	
	
	LPC_SC->PCON |= 0x1;		/* sleep mode */								
	LPC_SC->PCON &= 0xFFFFFFFD; 
	SCB->SCR |= 0x2;				/* set SLEEPONEXIT */
	
  while (1) {                           /* Loop forever                       */	
		__asm("wfi");
  }

}
