/***************************************************************************************************
 * @file:           IWDG_prog.c
 * @brief:			This file contains the implementation of the IWDG driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           09-12-2026
 * Last Update:     05:26 PM, Wednesday, December 9, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "IWDG_cfg.h"
#include "IWDG_prv.h"
#include "IWDG_interface.h"
#include "RCC_interface.h"


							/*********************** prv vars  ***********************/
static const uint16_t IWDG_au16Divider[IWDG_PRESCALER_COUNT] =
{
	4u, 8u, 16u, 32u, 64u, 128u, 256u,
};


							/*********************** prv functions  ***********************/
static IWDG_ErrorState_t IWDG_eGetWaitLoops(uint32_t Copy_u32TimeoutUs, uint32_t *Copy_pu32Loops);
static IWDG_ErrorState_t IWDG_eWaitUpdate(uint32_t Copy_u32WaitLoops);



/**
 * 	Description:                This Function is used to convert a timeout in us to a number of wait loops (saturated to UINT32_MAX)
 * 	Parameters:                 - uint32_t Copy_u32TimeoutUs
 * 								- uint32_t *Copy_pu32Loops The number of loops
 * 	Returns:                    - IWDG_ErrorState_t Local_eErrorState (IWDG_RCC_Err if the sysclk could not be read)
 * 	Preconditions:              - Copy_pu32Loops is not NULL
 * 	Side effects:               No side effects
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static IWDG_ErrorState_t IWDG_eGetWaitLoops(uint32_t Copy_u32TimeoutUs, uint32_t *Copy_pu32Loops)
{
	IWDG_ErrorState_t Local_eErrorState = IWDG_Exit_OK;
	uint32_t Local_u32SysClkHz = 0u;
	uint64_t Local_u64Loops = 0u;

	if(RCC_eGetBusClkFreq(RCC_Bus_SysClk, &Local_u32SysClkHz) != RCC_Exit_OK)
	{
		Local_eErrorState = IWDG_RCC_Err;
	}
	else
	{
		Local_u64Loops = (((uint64_t)(Local_u32SysClkHz / IWDG_HZ_PER_MHZ)) * Copy_u32TimeoutUs) / IWDG_WAIT_LOOP_MIN_CYCLES;

		*Copy_pu32Loops = (Local_u64Loops > UINT32_MAX) ? UINT32_MAX : (uint32_t)Local_u64Loops;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to wait until the prescaler and reload updates are finished (PVU and RVU cleared)
 * 	Parameters:                 - uint32_t Copy_u32WaitLoops The number of wait loops from IWDG_eGetWaitLoops
 * 	Returns:                    - IWDG_ErrorState_t Local_eErrorState (IWDG_Update_Timeout if the flags are not cleared in time)
 * 	Preconditions:              - The watchdog is started (the update flags only clear while the LSI runs), PR and RLR were written
 * 	Side effects:               Blocks up to the loops, longer if the loop is slower than IWDG_WAIT_LOOP_MIN_CYCLES
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static IWDG_ErrorState_t IWDG_eWaitUpdate(uint32_t Copy_u32WaitLoops)
{
	IWDG_ErrorState_t Local_eErrorState = IWDG_Exit_OK;
	uint32_t Local_u32TimeOutCounter = 0u;

	while((GET_BIT((IWDG->SR), SR_PVU) || GET_BIT((IWDG->SR), SR_RVU)) && (Local_u32TimeOutCounter < Copy_u32WaitLoops))
	{
		Local_u32TimeOutCounter++;
	}

	if(GET_BIT((IWDG->SR), SR_PVU) || GET_BIT((IWDG->SR), SR_RVU))
	{
		Local_eErrorState = IWDG_Update_Timeout;
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to configure and start the independent watchdog,
 * 								the real timeout is at least Copy_u32TimeoutMs (up to 2x because the LSI varies 30-60 kHz)
 * 	Parameters:                 - uint32_t Copy_u32TimeoutMs (1 to about 17400 ms)
 * 	Returns:                    - IWDG_ErrorState_t Local_eErrorState (IWDG_Invalid_Timeout if out of range, IWDG_RCC_Err if the sysclk
 * 								  could not be read, IWDG_Update_Timeout if the PR/RLR update did not finish in time)
 * 	Preconditions:              - The application init is finished and the timeout is longer than the worst case main loop iteration
 * 	Side effects:               - Blocks up to IWDG_UPDATE_TIMEOUT_US
 * 								- The watchdog is started before PR/RLR are written (the LSI only runs after the start key), so until the
 * 								  update finishes it runs on the reset defaults (about 0.27 to 0.55 s)
 * 								- The watchdog can not be stopped after it starts, except by a reset
 * 	Post Conditions:            IWDG_Invalid_Timeout and IWDG_RCC_Err leave the watchdog not started. IWDG_Update_Timeout leaves it
 * 								running on the default timeout, so the MCU resets unless IWDG_vRefresh is called
 * 	Sync/Async:               	Sync.
 */
IWDG_ErrorState_t IWDG_eStart(uint32_t Copy_u32TimeoutMs)
{
	IWDG_ErrorState_t Local_eErrorState = IWDG_Exit_OK;
	uint64_t Local_u64Ticks = 0u;
	uint64_t Local_u64Reload = 0u;
	uint32_t Local_u32WaitLoops = 0u;
	uint8_t Local_u8Prescaler = 0u;

	if(Copy_u32TimeoutMs == 0u)
	{
		Local_eErrorState = IWDG_Invalid_Timeout;
	}
	else
	{
		/* round up at the fastest LSI so the real timeout is never shorter than requested */
		Local_u64Ticks = (((uint64_t)Copy_u32TimeoutMs * IWDG_LSI_MAX_HZ) + (IWDG_MS_PER_S - 1u)) / IWDG_MS_PER_S;

		Local_u64Reload = (Local_u64Ticks + IWDG_au16Divider[Local_u8Prescaler] - 1u) / IWDG_au16Divider[Local_u8Prescaler];

		while((Local_u64Reload >= IWDG_RLR_MAX_TICKS) && (Local_u8Prescaler < (IWDG_PRESCALER_COUNT - 1u)))
		{
			Local_u8Prescaler++;
			Local_u64Reload = (Local_u64Ticks + IWDG_au16Divider[Local_u8Prescaler] - 1u) / IWDG_au16Divider[Local_u8Prescaler];
		}

		if(Local_u64Reload >= IWDG_RLR_MAX_TICKS)
		{
			Local_eErrorState = IWDG_Invalid_Timeout;
		}
		else
		{
			/* the loops are read before the start so a clock error leaves the watchdog not started */
			Local_eErrorState = IWDG_eGetWaitLoops(IWDG_UPDATE_TIMEOUT_US, &Local_u32WaitLoops);

			if(Local_eErrorState == IWDG_Exit_OK)
			{
				/* the start key turns the LSI on, the PR/RLR update only completes after it */
				IWDG->KR = IWDG_KEY_START;

				IWDG->KR = IWDG_KEY_UNLOCK;
				IWDG->PR = (Local_u8Prescaler & PR_PR_MASK);
				IWDG->RLR = ((uint32_t)Local_u64Reload & RLR_RL_MASK);

				Local_eErrorState = IWDG_eWaitUpdate(Local_u32WaitLoops);

				/* any key but unlock locks PR/RLR again, also on the error path */
				IWDG->KR = IWDG_KEY_RELOAD;
			}
		}
	}

	return Local_eErrorState;
}



/**
 * 	Description:                This Function is used to reload the watchdog counter
 * 	Parameters:                 - None
 * 	Returns:                    - void
 * 	Preconditions:              - Call it from the main loop only, not from a timer ISR (it would hide a hung main loop)
 * 	Side effects:               No side effects
 * 	Post Conditions:            The counter restarts from the reload value
 * 	Sync/Async:               	Sync.
 */
void IWDG_vRefresh(void)
{
	IWDG->KR = IWDG_KEY_RELOAD;
}
