/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Descriptions:        Interrupt handlers for TIMER0, TIMER1, TIMER2, and TIMER3 (MR0 - MR3)
** Correlated files:    timer.h, led.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "timer.h"
#include "led.h"

/******************************************************************************
** Function name:		TIMER0_IRQHandler
** Descriptions:		Timer/Counter 0 interrupt handler
******************************************************************************/
volatile int collision;
volatile unsigned int Number = 0;
void TIMER0_IRQHandler(void)
{
    if (LPC_TIM0->IR & (1 << 0)) {         /* MR0 match */
        /* TODO: Action on TIMER0 MR0 match */
        LPC_TIM0->IR = (1 << 0);           /* Clear MR0 interrupt flag */
    }
    if (LPC_TIM0->IR & (1 << 1)) {         /* MR1 match */
        /* TODO: Action on TIMER0 MR1 match */
        LPC_TIM0->IR = (1 << 1);           /* Clear MR1 interrupt flag */
    }
    if (LPC_TIM0->IR & (1 << 2)) {         /* MR2 match */
        /* TODO: Action on TIMER0 MR2 match */
        LPC_TIM0->IR = (1 << 2);           /* Clear MR2 interrupt flag */
    }
    if (LPC_TIM0->IR & (1 << 3)) {         /* MR3 match */
        /* TODO: Action on TIMER0 MR3 match */
        LPC_TIM0->IR = (1 << 3);           /* Clear MR3 interrupt flag */
    }
    return;
}

/******************************************************************************
** Function name:		TIMER1_IRQHandler
** Descriptions:		Timer/Counter 1 interrupt handler
******************************************************************************/
void TIMER1_IRQHandler(void)
{
    if (LPC_TIM1->IR & (1 << 0)) {         /* MR0 match */
					
				collision = 1; // writing collision at 1 to signal that an interupt happen here
	
        LPC_TIM1->IR = (1 << 0);           /* Clear MR0 interrupt flag */
    }
    if (LPC_TIM1->IR & (1 << 1)) {         /* MR1 match */
        /* TODO: Action on TIMER1 MR1 match */
        LPC_TIM1->IR = (1 << 1);           /* Clear MR1 interrupt flag */
    }
    if (LPC_TIM1->IR & (1 << 2)) {         /* MR2 match */
        /* TODO: Action on TIMER1 MR2 match */
        LPC_TIM1->IR = (1 << 2);           /* Clear MR2 interrupt flag */
    }
    if (LPC_TIM1->IR & (1 << 3)) {         /* MR3 match */
        /* TODO: Action on TIMER1 MR3 match */
        LPC_TIM1->IR = (1 << 3);           /* Clear MR3 interrupt flag */
    }
    return;
}

/******************************************************************************
** Function name:		TIMER2_IRQHandler
** Descriptions:		Timer/Counter 2 interrupt handler
******************************************************************************/
void TIMER2_IRQHandler(void)
{
    if (LPC_TIM2->IR & (1 << 0)) {         /* MR0 match */
        if(collision == 1){
						
					Number++;
					
						if(Number > 255){ //check if number is already the maximum value if yes reset to 0 
								Number = 0;
						}	
						
					LED_Out(Number);
				}
				collision = 0; //writing 0 to collision to signify that timer 2 is the last interupt
				
        LPC_TIM2->IR = (1 << 0);           /* Clear MR0 interrupt flag */
    }
    if (LPC_TIM2->IR & (1 << 1)) {         /* MR1 match */
        LPC_TIM2->IR = (1 << 1);           /* Clear MR1 interrupt flag */
    }
    if (LPC_TIM2->IR & (1 << 2)) {         /* MR2 match */
        /* TODO: Action on TIMER2 MR2 match */
        LPC_TIM2->IR = (1 << 2);           /* Clear MR2 interrupt flag */
    }
    if (LPC_TIM2->IR & (1 << 3)) {         /* MR3 match */
        /* TODO: Action on TIMER2 MR3 match */
        LPC_TIM2->IR = (1 << 3);           /* Clear MR3 interrupt flag */
    }
    return;
}

/******************************************************************************
** Function name:		TIMER3_IRQHandler
** Descriptions:		Timer/Counter 3 interrupt handler
******************************************************************************/
void TIMER3_IRQHandler(void)
{
    if (LPC_TIM3->IR & (1 << 0)) {         /* MR0 match */
        LED_Off(1);
        LPC_TIM3->IR = (1 << 0);           /* Clear MR0 interrupt flag */
    }
    if (LPC_TIM3->IR & (1 << 1)) {         /* MR1 match */
        LED_On(1);
        LPC_TIM3->IR = (1 << 1);           /* Clear MR1 interrupt flag */
    }
    if (LPC_TIM3->IR & (1 << 2)) {         /* MR2 match */
        /* TODO: Action on TIMER3 MR2 match */
        LPC_TIM3->IR = (1 << 2);           /* Clear MR2 interrupt flag */
    }
    if (LPC_TIM3->IR & (1 << 3)) {         /* MR3 match */
        /* TODO: Action on TIMER3 MR3 match */
        LPC_TIM3->IR = (1 << 3);           /* Clear MR3 interrupt flag */
    }
    return;
}