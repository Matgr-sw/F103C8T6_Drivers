/***************************************************************************************************
 * @file:           SYSTICK_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the SYSTICK driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           06-12-2026
 * Last Update:     02:18 PM, Tuesday, December 8, 2026
 ****************************************************************************************************/
#ifndef SYSTICK_INTERFACE_H
#define SYSTICK_INTERFACE_H

#include <stdint.h>

								/***********************  Enums  ***********************/
typedef enum
{
	SYSTICK_Exit_OK,
	SYSTICK_NULL_Ptr_Err,
	SYSTICK_Invalid_Duration,
	SYSTICK_Not_Initialized,
	SYSTICK_Busy,
	SYSTICK_RCC_Err,

}SYSTICK_ErrorState_t;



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
SYSTICK_ErrorState_t SYSTICK_eInit(void);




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
SYSTICK_ErrorState_t SYSTICK_eDelayUs(uint32_t Copy_u32Us);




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
SYSTICK_ErrorState_t SYSTICK_eDelayMs(uint32_t Copy_u32Ms);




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
SYSTICK_ErrorState_t SYSTICK_eStartPeriodic(uint32_t Copy_u32PeriodUs, void (*Copy_pvCallback)(void));




/**
* 	Description:                This Function is used to stop the counter and its interrupt
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - None
* 	Side effects:               No side effects
* 	Post Conditions:            The counter is stopped and free for the delays
* 	Sync/Async:               	Sync.
*/
void SYSTICK_vStop(void);






#endif
