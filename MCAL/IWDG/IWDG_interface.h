/***************************************************************************************************
 * @file:           IWDG_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the IWDG driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           09-12-2026
 * Last Update:     05:27 PM, Wednesday, December 9, 2026
 ****************************************************************************************************/
#ifndef IWDG_INTERFACE_H
#define IWDG_INTERFACE_H

#include <stdint.h>

								/***********************  Enums  ***********************/
typedef enum
{
	IWDG_Exit_OK,
	IWDG_Invalid_Timeout,
	IWDG_Update_Timeout,
	IWDG_RCC_Err,

}IWDG_ErrorState_t;




/*********************** Functions  ***********************/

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
IWDG_ErrorState_t IWDG_eStart(uint32_t Copy_u32TimeoutMs);


/**
 * 	Description:                This Function is used to reload the watchdog counter
 * 	Parameters:                 - None
 * 	Returns:                    - void
 * 	Preconditions:              - Call it from the main loop only, not from a timer ISR (it would hide a hung main loop)
 * 	Side effects:               No side effects
 * 	Post Conditions:            The counter restarts from the reload value
 * 	Sync/Async:               	Sync.
 */
void IWDG_vRefresh(void);


#endif
