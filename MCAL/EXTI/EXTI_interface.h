/***************************************************************************************************
 * @file:           EXTI_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the EXTI driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     03:35 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef EXTI_INTERFACE_H
#define EXTI_INTERFACE_H

#include "AFIO_interface.h"	/* AFIO_Port_t */

								/***********************  Enums  ***********************/
typedef enum
{
	EXTI_Exit_OK,
	EXTI_Invalid_Line,
	EXTI_Invalid_Trigger,
	EXTI_NULL_Ptr_Err,
	EXTI_AFIO_Err,
	EXTI_NVIC_Err,

}EXTI_ErrorState_t;


typedef enum
{
	EXTI_Line0		= 0,
	EXTI_Line1,
	EXTI_Line2,
	EXTI_Line3,
	EXTI_Line4,
	EXTI_Line5,
	EXTI_Line6,
	EXTI_Line7,
	EXTI_Line8,
	EXTI_Line9,
	EXTI_Line10,
	EXTI_Line11,
	EXTI_Line12,
	EXTI_Line13,
	EXTI_Line14,
	EXTI_Line15,

}EXTI_Line_t;


typedef enum
{
	EXTI_Rising		= 0,
	EXTI_Falling,
	EXTI_RisingFalling,

}EXTI_Trigger_t;


typedef void (*EXTI_Callback_t)(void);


typedef struct
{
	EXTI_Line_t			Line;
	AFIO_Port_t			Port;
	EXTI_Trigger_t		Trigger;
	EXTI_Callback_t		Callback;

}EXTI_Config_t;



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
EXTI_ErrorState_t EXTI_eConfigLine(const EXTI_Config_t *Copy_pstConfig);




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
EXTI_ErrorState_t EXTI_eEnableLine(EXTI_Line_t Copy_eLine);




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
EXTI_ErrorState_t EXTI_eDisableLine(EXTI_Line_t Copy_eLine);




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
EXTI_ErrorState_t EXTI_eSoftwareTrigger(EXTI_Line_t Copy_eLine);





#endif
