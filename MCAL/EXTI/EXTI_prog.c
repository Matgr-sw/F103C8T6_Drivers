/***************************************************************************************************
 * @file:           EXTI_prog.c
 * @brief:			This file contains the implementation of the EXTI driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     04:01 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "EXTI_prv.h"
#include "EXTI_interface.h"
#include "AFIO_interface.h"
#include "NVIC_interface.h"


							/*********************** prv vars  ***********************/
static const NVIC_IRQ_t EXTI_aeLineIRQ[EXTI_LINE_COUNT] =
{
	NVIC_EXTI0_IRQ,
	NVIC_EXTI1_IRQ,
	NVIC_EXTI2_IRQ,
	NVIC_EXTI3_IRQ,
	NVIC_EXTI4_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_EXTI15_10_IRQ,
};

static EXTI_Callback_t EXTI_apfCallback[EXTI_LINE_COUNT];



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to configure an EXTI line (port, trigger edge and callback)
* 	Parameters:                 - const EXTI_Config_t *Copy_pstConfig The line, port, trigger and callback
* 	Returns:                    - EXTI_ErrorState_t Local_eErrorState The return state of the function
* 								  (EXTI_Invalid_Line, EXTI_Invalid_Trigger,
* 								   EXTI_NULL_Ptr_Err if Copy_pstConfig or its Callback is NULL,
* 								   EXTI_AFIO_Err if the port mapping failed)
* 	Preconditions:              - The clk of the AFIO peripheral is enabled
* 								- The GPIO pin is configured as an input
* 	Side effects:               The old config of the line is replaced
* 	Post Conditions:            The line is configured but still masked, call EXTI_eEnableLine to use it
* 	Sync/Async:               	Sync.
*/
EXTI_ErrorState_t EXTI_eConfigLine(const EXTI_Config_t *Copy_pstConfig)
{
	EXTI_ErrorState_t Local_eErrorState = EXTI_Exit_OK;

	if((Copy_pstConfig == NULL) || (Copy_pstConfig->Callback == NULL))
	{
		Local_eErrorState = EXTI_NULL_Ptr_Err;
	}
	else if((uint32_t)(Copy_pstConfig->Line) >= EXTI_LINE_COUNT)
	{
		Local_eErrorState = EXTI_Invalid_Line;
	}
	else if((uint32_t)(Copy_pstConfig->Trigger) > EXTI_RisingFalling)
	{
		Local_eErrorState = EXTI_Invalid_Trigger;
	}
	else if(AFIO_eSetEXTIPort((AFIO_Pin_t)Copy_pstConfig->Line, Copy_pstConfig->Port) != AFIO_Exit_Ok)
	{
		Local_eErrorState = EXTI_AFIO_Err;
	}
	else
	{
		if(Copy_pstConfig->Trigger != EXTI_Falling)
		{
			SET_BIT(EXTI->RTSR, Copy_pstConfig->Line);
		}
		else
		{
			CLR_BIT(EXTI->RTSR, Copy_pstConfig->Line);
		}

		if(Copy_pstConfig->Trigger != EXTI_Rising)
		{
			SET_BIT(EXTI->FTSR, Copy_pstConfig->Line);
		}
		else
		{
			CLR_BIT(EXTI->FTSR, Copy_pstConfig->Line);
		}

		EXTI_apfCallback[Copy_pstConfig->Line] = Copy_pstConfig->Callback;
	}

	return Local_eErrorState;
}


/**
* 	Description:                This Function is used to enable an EXTI line and its NVIC IRQ
* 	Parameters:                 - EXTI_Line_t Copy_eLine
* 	Returns:                    - EXTI_ErrorState_t Local_eErrorState The return state of the function
* 								  (EXTI_Invalid_Line, EXTI_NVIC_Err if the NVIC IRQ could not be enabled)
* 	Preconditions:              - EXTI_eConfigLine is done for the line
* 	Side effects:               An old pending flag of the line is cleared
* 								The NVIC IRQ is shared by lines 5 to 9 and by lines 10 to 15, the priority is set by NVIC_eSetPriority
* 	Post Conditions:            The line calls its callback on the configured edge
* 	Sync/Async:               	Sync.
*/
EXTI_ErrorState_t EXTI_eEnableLine(EXTI_Line_t Copy_eLine)
{
	EXTI_ErrorState_t Local_eErrorState = EXTI_Exit_OK;

	if((uint32_t)Copy_eLine >= EXTI_LINE_COUNT)
	{
		Local_eErrorState = EXTI_Invalid_Line;
	}
	else
	{
		EXTI->PR = EXTI_LINE_MASK(Copy_eLine);
		SET_BIT(EXTI->IMR, Copy_eLine);

		if(NVIC_eEnableIRQ(EXTI_aeLineIRQ[Copy_eLine]) != NVIC_Exit_OK)
		{
			Local_eErrorState = EXTI_NVIC_Err;
		}
	}

	return Local_eErrorState;
}


/**
* 	Description:                This Function is used to disable an EXTI line
* 	Parameters:                 - EXTI_Line_t Copy_eLine
* 	Returns:                    - EXTI_ErrorState_t Local_eErrorState The return state of the function
* 								  (EXTI_Invalid_Line, EXTI_NVIC_Err if the NVIC IRQ could not be disabled)
* 	Preconditions:              - None
* 	Side effects:               The NVIC IRQ is disabled only if no other line that shares it is still enabled
* 	Post Conditions:            The line does not call its callback
* 	Sync/Async:               	Sync.
*/
EXTI_ErrorState_t EXTI_eDisableLine(EXTI_Line_t Copy_eLine)
{
	EXTI_ErrorState_t Local_eErrorState = EXTI_Exit_OK;
	uint8_t Local_u8Line;
	uint8_t Local_u8IRQUsers = 0u;

	if((uint32_t)Copy_eLine >= EXTI_LINE_COUNT)
	{
		Local_eErrorState = EXTI_Invalid_Line;
	}
	else
	{
		CLR_BIT(EXTI->IMR, Copy_eLine);

		for(Local_u8Line = 0u; Local_u8Line < EXTI_LINE_COUNT; Local_u8Line++)
		{
			if(EXTI_aeLineIRQ[Local_u8Line] == EXTI_aeLineIRQ[Copy_eLine])
			{
				Local_u8IRQUsers += (uint8_t)GET_BIT(EXTI->IMR, Local_u8Line);
			}
		}

		if(Local_u8IRQUsers == 0u)
		{
			if(NVIC_eDisableIRQ(EXTI_aeLineIRQ[Copy_eLine]) != NVIC_Exit_OK)
			{
				Local_eErrorState = EXTI_NVIC_Err;
			}
		}
	}

	return Local_eErrorState;
}


/**
* 	Description:                This Function is used to trigger an EXTI line by software
* 	Parameters:                 - EXTI_Line_t Copy_eLine
* 	Returns:                    - EXTI_ErrorState_t Local_eErrorState The return state of the function
* 								  (EXTI_Invalid_Line)
* 	Preconditions:              - None
* 	Side effects:               The callback runs at once if the line is enabled and has enough priority
* 	Post Conditions:            The line is pending
* 	Sync/Async:               	Sync.
*/
EXTI_ErrorState_t EXTI_eSoftwareTrigger(EXTI_Line_t Copy_eLine)
{
	EXTI_ErrorState_t Local_eErrorState = EXTI_Exit_OK;

	if((uint32_t)Copy_eLine >= EXTI_LINE_COUNT)
	{
		Local_eErrorState = EXTI_Invalid_Line;
	}
	else
	{
		SET_BIT(EXTI->SWIER, Copy_eLine);
	}

	return Local_eErrorState;
}


/**
* 	Description:                This Function is used by the EXTI handlers to serve the lines from the first to the last line
* 	Parameters:                 - EXTI_Line_t Copy_eFirstLine
* 								- EXTI_Line_t Copy_eLastLine
* 	Returns:                    - void
* 	Preconditions:              - Called from an EXTI handler only
* 	Side effects:               The pending flag of every served line is cleared
* 	Post Conditions:            The callback of every enabled and pending line is called once
* 	Sync/Async:               	Async.
*/
static void EXTI_vServeLines(EXTI_Line_t Copy_eFirstLine, EXTI_Line_t Copy_eLastLine)
{
	uint8_t Local_u8Line;

	for(Local_u8Line = (uint8_t)Copy_eFirstLine; Local_u8Line <= (uint8_t)Copy_eLastLine; Local_u8Line++)
	{
		if(GET_BIT(EXTI->PR, Local_u8Line) && GET_BIT(EXTI->IMR, Local_u8Line))
		{
			EXTI->PR = EXTI_LINE_MASK(Local_u8Line);

			if(EXTI_apfCallback[Local_u8Line] != NULL)
			{
				EXTI_apfCallback[Local_u8Line]();
			}
		}
	}
}


/**
* 	Description:                This is the EXTI line 0 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI0_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line0, EXTI_Line0);
}


/**
* 	Description:                This is the EXTI line 1 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI1_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line1, EXTI_Line1);
}


/**
* 	Description:                This is the EXTI line 2 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI2_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line2, EXTI_Line2);
}


/**
* 	Description:                This is the EXTI line 3 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI3_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line3, EXTI_Line3);
}


/**
* 	Description:                This is the EXTI line 4 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI4_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line4, EXTI_Line4);
}


/**
* 	Description:                This is the EXTI lines 5 to 9 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI9_5_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line5, EXTI_Line9);
}


/**
* 	Description:                This is the EXTI lines 10 to 15 interrupt handler, it calls the callback of every enabled and pending line
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - EXTI_eConfigLine and EXTI_eEnableLine are done for the line
* 	Side effects:               The pending flag of the served line is cleared
* 	Post Conditions:            The callback is called once per pending line
* 	Sync/Async:               	Async.
*/
void EXTI15_10_IRQHandler(void)
{
	EXTI_vServeLines(EXTI_Line10, EXTI_Line15);
}


