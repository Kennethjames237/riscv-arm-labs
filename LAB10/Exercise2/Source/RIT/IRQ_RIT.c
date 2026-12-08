/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"



/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
extern volatile unsigned int Number;

volatile int down_KEY1=0;
volatile int down_KEY2=0;
volatile int down_INTO=0;


void RIT_IRQHandler (void)
{	
	
	static int duty = 50;

		
	static int up=0;
	static int right=0;
	static int position=0;
	static int left=0;
  static int DOWN_joystick=0;
	static int SELECT_joystick=0;
	
	
	/* joystick management */
	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	/* UP pressed */
		/* Joytick UP pressed */
		up++;
		switch(up){
			case 1:
				LED_Off(position);
				LED_On(0);
				position = 0;
				break;
			case 60:	//3sec = 3000ms/50ms = 60
				LED_Off(position);
				LED_On(7);
				position = 7;
				break;
			default:
				break;
		}
	}
	else{ // release up
			up=0;
	}
	
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	/* RIGHT pressed */
		/* Joytick RIGHT pressed */
		right++;
		switch(right){
			case 1:
				LED_Off(position);
				LED_On(7);
				position = 7;
				break;
			case 60:	//3sec = 3000ms/50ms = 60
				LED_Off(position);
				LED_On(7);
				position = 7;
				break;
			default:
				break;
		}
	}
	else{ // release right
			right=0;
	}
	
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	/* LEFT pressed */
		/* Joytick LEFT pressed */
		left++;
		switch(left){
			case 1:
				LED_Off(position);
				LED_On(3);
				position = 3;
				break;
			case 60:	//3sec = 3000ms/50ms = 60
				LED_Off(position);
				LED_On(3);
				position = 3;
				break;
			default:
				break;
		}
	}
	else{ // release left
			left=0;
	}
	
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	/* DOWN_joystick pressed */
		/* Joytick DOWN_joystick pressed */
		DOWN_joystick++;
		switch(DOWN_joystick){
			case 1:
				LED_Off(position);
				LED_On(5);
				position = 5;
				break;
			case 60:	//3sec = 3000ms/50ms = 60
				LED_Off(position);
				LED_On(5);
				position = 5;
				break;
			default:
				break;
		}
	}
	else{ // Release DOWN_joystick 
			DOWN_joystick=0;
	}
	
	if((LPC_GPIO1->FIOPIN & (1<<25)) == 0){	/* SELECT_joystick pressed */
		/* Joytick SELECT_joystick pressed */
		SELECT_joystick++;
		switch(SELECT_joystick){
			case 1:
				LED_Off(position);
				LED_On(6);
				position = 6;
				break;
			case 60:	//3sec = 3000ms/50ms = 60
				LED_Off(position);
				LED_On(6);
				position = 6;
				break;
			default:
				break;
		}
	}
	else{ // release SELECT_joystick
			SELECT_joystick=0;
	}
	
	
	
	
	
	/* button management */
	if(down_KEY1 >= 1){ 
		if((LPC_GPIO2->FIOPIN & (1<<11)) == 0){	/* KEY1 pressed */
			switch(down_KEY1){				
				case 1:				/* Since the first polling read can be unreliable, the confirmation of the pressure is given after one polling cycle */
						if(Number > 0){ Number--; }
						LED_Out(Number);
					break;
					
					break;
				default:
					break;
			}
			down_KEY1++;
		}
		else {	/* button released */
			down_KEY1=0;			
			LPC_PINCON->PINSEL4 |= (1 << 22);         /* 1. Restore EINT pin function */
			LPC_SC->EXTINT = (1 << 1);                /* 2. Clear any spurious edge flag */
			NVIC_EnableIRQ(EINT1_IRQn);               /* 3. Re-enable interrupt in NVIC */
			NVIC_SetPriority(EINT1_IRQn, 2);
		}	
	}
	
	
	// FOR key_2 
		if(down_KEY2 >= 1){ 
		if((LPC_GPIO2->FIOPIN & (1<<12)) == 0){	/* KEY2 pressed */
			switch(down_KEY2){				
				case 1:				/* Since the first polling read can be unreliable, the confirmation of the pressure is given after one polling cycle */
				if(duty > 25){
					duty -= 25;
					LPC_TIM2->MR0 = (LPC_TIM2->MR1 * duty)/100;
					LPC_TIM3->MR0 = (LPC_TIM3->MR1 * duty)/100;
				}
				break;
				case 20: // the user presses the button for like 20 * 50ms = 1000ms == 1sec
					
					break;
				default:
					break;
			}
			down_KEY2++;
		}
		else {	/* button released */
			down_KEY2=0;			
			
			LPC_PINCON->PINSEL4 |= (1 << 24);         /* 1. Restore EINT pin function */
			LPC_SC->EXTINT = (1 << 2);                /* 2. Clear any spurious edge flag */
			NVIC_EnableIRQ(EINT2_IRQn);               /* 3. Re-enable interrupt in NVIC */
		}	
	}
		
	//For INTO
	if(down_INTO >= 1){ 
		if((LPC_GPIO2->FIOPIN & (1<<10)) == 0){	/* INTO pressed */
			switch(down_INTO){				
				case 1:				/* Since the first polling read can be unreliable, the confirmation of the pressure is given after one polling cycle */
				if(duty < 100 ){
					duty += 25;
					LPC_TIM2->MR0 = (LPC_TIM2->MR1 * duty)/100;
					LPC_TIM3->MR0 = (LPC_TIM3->MR1 * duty)/100;
				}
				
					break;
				case 20: // the user presses the button for like 20 * 50ms = 1000ms == 1sec
					
					break;
				default:
					break;
			}
			down_INTO++;
		}
		else {	/* button released */
			down_INTO=0;			
			
			LPC_PINCON->PINSEL4 |= (1 << 20);         /* 1. Restore EINT pin function */
			LPC_SC->EXTINT = (1 << 0);                /* 2. Clear any spurious edge flag */
			NVIC_EnableIRQ(EINT0_IRQn);               /* 3. Re-enable interrupt in NVIC */
		}	
	}

	
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
