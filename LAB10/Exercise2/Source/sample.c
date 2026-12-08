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
	enable_RIT();													/* RIT enabled												*/  // RIT manages buttons.  // i disable the priority on key2, INT0 bcs i am not ing them here and i 
																																									// changed the priority of RIT from 4 -> 2 to have the same prio as key2 bcs i manage the interupt of button in RIT
	
	//timer 1
	init_timer(1,0x507D78);                // bcs count = 0.211sec * 25Mhz = 0x507D78
																					// i set a priority here of 0 because normally timer 1 has to has an exeption before timer 2
	enable_timer(1);
	
	
	//timer 2
	init_timer(2,0x751C78);                // bcs count = 0.307sec * 25Mhz = 0x751C78
																					// I set a priority here of 1 
	enable_timer(2);
	
	
	LPC_SC->PCON |= 0x1;		/* sleep mode */								
	LPC_SC->PCON &= 0xFFFFFFFD; 
	SCB->SCR |= 0x2;				/* set SLEEPONEXIT */
	
  while (1) {                           /* Loop forever                       */	
		__asm("wfi");
  }

}
