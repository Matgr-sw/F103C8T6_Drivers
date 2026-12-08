/***************************************************************************************************
 * @file:           SYSTICK_prog.c
 * @brief:			This file contains the implementation of the SYSTICK driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           06-12-2026
 * Last Update:     02:18 PM, Tuesday, December 8, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "RCC_interface.h"

#include "SYSTICK_prv.h"
#include "SYSTICK_cfg.h"
#include "SYSTICK_interface.h"


							/*********************** prv vars  ***********************/
/*counter freq: AHB or AHB/8, 0 = not initialized*/
static uint32_t SYSTICK_u32CounterFreqHz = 0u;

/*1 = periodic tick running*/
static uint8_t SYSTICK_u8PeriodicFlag = 0u;

static void (* volatile SYSTICK_pvCallback)(void) = NULL;



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to init the SysTick counter clk
* 	Parameters:                 - void
* 	Returns:                    - SYSTICK_ErrorState_t Local_eErrorState The return state of the function
* 								  (SYSTICK_RCC_Err if the AHB freq can't be read)
* 	Preconditions:              - The RCC driver is initialized and working
* 	Side effects:               The counter and its interrupt are stopped
* 	Post Conditions:            Clk source from SYSTICK_cfg.h is applied and the AHB freq is stored
* 	Sync/Async:               	Sync.
*/
SYSTICK_ErrorState_t SYSTICK_eInit(void)
{
	SYSTICK_ErrorState_t Local_eErrorState = SYSTICK_Exit_OK;
	uint32_t Local_u32AhbFreqHz = 0u;

	if(RCC_eGetBusClkFreq(RCC_Bus_AHB, &Local_u32AhbFreqHz) == RCC_Exit_OK)
	{
		/*stops the counter and its interrupt*/
		SYSTICK->CTRL = 0u;
		SYSTICK_u8PeriodicFlag = 0u;
		SYSTICK_pvCallback = NULL;

		#if(SYSTICK_CLK_SRC == SYSTICK_CLK_AHB)
			SET_BIT((SYSTICK->CTRL), CTRL_CLKSOURCE);
			SYSTICK_u32CounterFreqHz = Local_u32AhbFreqHz;
		#elif(SYSTICK_CLK_SRC == SYSTICK_CLK_AHB_DIV_8)
			CLR_BIT((SYSTICK->CTRL), CTRL_CLKSOURCE);
			SYSTICK_u32CounterFreqHz = (Local_u32AhbFreqHz / SYSTICK_AHB_DIV_8_VALUE);
		#else
			#error "Invalid SYSTICK clk config"
		#endif
	}

	else
	{
		Local_eErrorState = SYSTICK_RCC_Err;
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to stop the counter and its interrupt
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - None
* 	Side effects:               No side effects
* 	Post Conditions:            The counter is stopped and free for the delays
* 	Sync/Async:               	Sync.
*/
void SYSTICK_vStop(void)
{
	/*clk source bit is kept*/
	CLR_BIT((SYSTICK->CTRL), CTRL_ENABLE);
	CLR_BIT((SYSTICK->CTRL), CTRL_TICKINT);
	SYSTICK_u8PeriodicFlag = 0u;
	SYSTICK_pvCallback = NULL;
}



/**
* 	Description:                This Function is used to wait for a number of counter ticks
* 	Parameters:                 - uint32_t Copy_u32Ticks
* 	Returns:                    - void
* 	Preconditions:              - Copy_u32Ticks is up to (SYSTICK_MAX_LOAD + 1), a value below SYSTICK_MIN_TICKS waits SYSTICK_MIN_TICKS
* 	Side effects:               Blocks for the whole time
* 	Post Conditions:            The counter is stopped
* 	Sync/Async:               	Sync.
*/
static void SYSTICK_vWaitTicks(uint32_t Copy_u32Ticks)
{
	if(Copy_u32Ticks < SYSTICK_MIN_TICKS)
	{
		Copy_u32Ticks = SYSTICK_MIN_TICKS;
	}

	/*N ticks -> LOAD = N - 1*/
	SYSTICK->LOAD = (Copy_u32Ticks - 1u);
	/*any write clears the count and COUNTFLAG*/
	SYSTICK->VAL = 0u;
	SET_BIT((SYSTICK->CTRL), CTRL_ENABLE);

	/*COUNTFLAG is set when the count reaches 0, reading CTRL clears it*/
	while(!GET_BIT((SYSTICK->CTRL), CTRL_COUNTFLAG))
	{
		/*NOP*/
	}

	CLR_BIT((SYSTICK->CTRL), CTRL_ENABLE);
}



/**
* 	Description:                This Function is used to wait for any number of counter ticks
* 	Parameters:                 - uint64_t Copy_u64Ticks
* 	Returns:                    - SYSTICK_ErrorState_t Local_eErrorState The return state of the function
* 								  (SYSTICK_Not_Initialized, SYSTICK_Busy if the periodic tick is running, SYSTICK_Invalid_Duration if 0)
* 	Preconditions:              - None
* 	Side effects:               Blocks for the whole time
* 	Post Conditions:            The counter is stopped
* 	Sync/Async:               	Sync.
*/
static SYSTICK_ErrorState_t SYSTICK_eDelayTicks(uint64_t Copy_u64Ticks)
{
	SYSTICK_ErrorState_t Local_eErrorState = SYSTICK_Exit_OK;
	uint64_t Local_u64Remaining = Copy_u64Ticks;
	uint32_t Local_u32Chunk;

	if(SYSTICK_u32CounterFreqHz == 0u)
	{
		Local_eErrorState = SYSTICK_Not_Initialized;
	}

	else if(SYSTICK_u8PeriodicFlag == 1u)
	{
		Local_eErrorState = SYSTICK_Busy;
	}

	else if(Copy_u64Ticks == 0u)
	{
		Local_eErrorState = SYSTICK_Invalid_Duration;
	}

	else
	{
		while(Local_u64Remaining > 0u)
		{
			if(Local_u64Remaining > (SYSTICK_MAX_LOAD + 1u))
			{
				Local_u32Chunk = (SYSTICK_MAX_LOAD + 1u);
			}
			else
			{
				Local_u32Chunk = (uint32_t)Local_u64Remaining;
			}

			SYSTICK_vWaitTicks(Local_u32Chunk);
			Local_u64Remaining -= Local_u32Chunk;
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to block for a time in us
* 	Parameters:                 - uint32_t Copy_u32Us
* 	Returns:                    - SYSTICK_ErrorState_t Local_eErrorState The return state of the function
* 								  (SYSTICK_Invalid_Duration if 0, SYSTICK_Not_Initialized, SYSTICK_Busy if the periodic tick is running)
* 	Preconditions:              - SYSTICK_eInit is done and the AHB freq is not changed after it
* 	Side effects:               Blocks for the whole time
* 	Post Conditions:            The counter is stopped
* 	Sync/Async:               	Sync.
*/
SYSTICK_ErrorState_t SYSTICK_eDelayUs(uint32_t Copy_u32Us)
{
	/*ticks = us * freq / 1e6*/
	uint64_t Local_u64Ticks = (((uint64_t)Copy_u32Us * SYSTICK_u32CounterFreqHz) + (SYSTICK_US_PER_SEC - 1u)) / SYSTICK_US_PER_SEC;

	return SYSTICK_eDelayTicks(Local_u64Ticks);
}




/**
* 	Description:                This Function is used to block for a time in ms
* 	Parameters:                 - uint32_t Copy_u32Ms
* 	Returns:                    - SYSTICK_ErrorState_t Local_eErrorState The return state of the function
* 								  (SYSTICK_Invalid_Duration if 0, SYSTICK_Not_Initialized, SYSTICK_Busy if the periodic tick is running)
* 	Preconditions:              - SYSTICK_eInit is done and the AHB freq is not changed after it
* 	Side effects:               Blocks for the whole time
* 	Post Conditions:            The counter is stopped
* 	Sync/Async:               	Sync.
*/
SYSTICK_ErrorState_t SYSTICK_eDelayMs(uint32_t Copy_u32Ms)
{
	/*ticks = ms * freq / 1e3*/
	uint64_t Local_u64Ticks = (((uint64_t)Copy_u32Ms * SYSTICK_u32CounterFreqHz) + (SYSTICK_MS_PER_SEC - 1u)) / SYSTICK_MS_PER_SEC;

	return SYSTICK_eDelayTicks(Local_u64Ticks);
}



/**
* 	Description:                This Function is used to call a function every period from the SysTick ISR
* 	Parameters:                 - uint32_t Copy_u32PeriodUs
* 								- void (*Copy_pvCallback)(void)
* 	Returns:                    - SYSTICK_ErrorState_t Local_eErrorState The return state of the function
* 								  (SYSTICK_NULL_Ptr_Err, SYSTICK_Invalid_Duration if shorter than 2 counter ticks or longer than the 24-bit counter allows,
* 								   SYSTICK_Not_Initialized, SYSTICK_Busy if already running)
* 	Preconditions:              - SYSTICK_eInit is done and the AHB freq is not changed after it
* 	Side effects:               The callback runs in the ISR, keep it short
* 	Post Conditions:            The tick is running until SYSTICK_vStop
* 	Sync/Async:               	Async.
*/
SYSTICK_ErrorState_t SYSTICK_eStartPeriodic(uint32_t Copy_u32PeriodUs, void (*Copy_pvCallback)(void))
{
	SYSTICK_ErrorState_t Local_eErrorState = SYSTICK_Exit_OK;
	uint64_t Local_u64Ticks;

	if(Copy_pvCallback == NULL)
	{
		Local_eErrorState = SYSTICK_NULL_Ptr_Err;
	}

	else if(SYSTICK_u32CounterFreqHz == 0u)
	{
		Local_eErrorState = SYSTICK_Not_Initialized;
	}

	else if(SYSTICK_u8PeriodicFlag == 1u)
	{
		Local_eErrorState = SYSTICK_Busy;
	}

	else
	{
		/*ticks = us * freq / 1e6*/
		Local_u64Ticks = (((uint64_t)Copy_u32PeriodUs * SYSTICK_u32CounterFreqHz) + (SYSTICK_US_PER_SEC - 1u)) / SYSTICK_US_PER_SEC;

		if((Local_u64Ticks < SYSTICK_MIN_TICKS) || (Local_u64Ticks > (SYSTICK_MAX_LOAD + 1u)))
		{
			Local_eErrorState = SYSTICK_Invalid_Duration;
		}
		else
		{
			SYSTICK_pvCallback = Copy_pvCallback;
			SYSTICK_u8PeriodicFlag = 1u;

			SYSTICK->LOAD = ((uint32_t)Local_u64Ticks - 1u);
			SYSTICK->VAL = 0u;
			SET_BIT((SYSTICK->CTRL), CTRL_TICKINT);
			SET_BIT((SYSTICK->CTRL), CTRL_ENABLE);
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This is the SysTick exception handler, it calls the periodic callback
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - SYSTICK_eStartPeriodic is done
* 	Side effects:               No side effects
* 	Post Conditions:            The callback is called once
* 	Sync/Async:               	Async.
*/
void SysTick_Handler(void)
{
	if(SYSTICK_pvCallback != NULL)
	{
		SYSTICK_pvCallback();
	}
}



