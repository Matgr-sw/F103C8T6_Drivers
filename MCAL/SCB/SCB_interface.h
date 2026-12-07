/***************************************************************************************************
 * @file:           SCB_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the SCB driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     12:30 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef SCB_INTERFACE_H
#define SCB_INTERFACE_H

								/***********************  Enums  ***********************/
typedef enum
{
	SCB_Exit_OK,
	SCB_Invalid_Handler,
	SCB_Invalid_Priority,

}SCB_ErrorState_t;


/* only the handlers with a settable priority, the value is the handler number */
typedef enum
{
	SCB_MemManage_Handler	= 4,
	SCB_BusFault_Handler	= 5,
	SCB_UsageFault_Handler	= 6,
	SCB_SVCall_Handler		= 11,
	SCB_PendSV_Handler		= 14,
	SCB_SysTick_Handler		= 15,

}SCB_Handler_t;


typedef enum
{
	SCB_Preempt_0	= 0,
	SCB_Preempt_1,
	SCB_Preempt_2,
	SCB_Preempt_3,
	SCB_Preempt_4,
	SCB_Preempt_5,
	SCB_Preempt_6,
	SCB_Preempt_7,
	SCB_Preempt_8,
	SCB_Preempt_9,
	SCB_Preempt_10,
	SCB_Preempt_11,
	SCB_Preempt_12,
	SCB_Preempt_13,
	SCB_Preempt_14,
	SCB_Preempt_15,

}SCB_PreemptPrio_t;


typedef enum
{
	SCB_Sub_0		= 0,
	SCB_Sub_1,
	SCB_Sub_2,
	SCB_Sub_3,
	SCB_Sub_4,
	SCB_Sub_5,
	SCB_Sub_6,
	SCB_Sub_7,
	SCB_Sub_8,
	SCB_Sub_9,
	SCB_Sub_10,
	SCB_Sub_11,
	SCB_Sub_12,
	SCB_Sub_13,
	SCB_Sub_14,
	SCB_Sub_15,

}SCB_SubPrio_t;



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to apply the priority grouping from SCB_cfg.h
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - None
* 	Side effects:               Priorities already set are reinterpreted by the new grouping
* 	Post Conditions:            SCB_PRIORITY_GROUP from _cfg.h is applied
* 	Sync/Async:               	Sync.
*/
void SCB_vInit(void);




/**
* 	Description:                This Function is used to set the priority of a system handler
* 	Parameters:                 - SCB_Handler_t Copy_eHandler
* 								- SCB_PreemptPrio_t Copy_ePreempt
* 								- SCB_SubPrio_t Copy_eSub
* 	Returns:                    - SCB_ErrorState_t Local_eErrorState The return state of the function
* 								  (SCB_Invalid_Handler, SCB_Invalid_Priority if preempt or sub is out of the range of the grouping)
* 	Preconditions:              - SCB_vInit is done
* 	Side effects:               No side effects
* 	Post Conditions:            The handler has the new priority
* 	Sync/Async:               	Sync.
*/
SCB_ErrorState_t SCB_eSetHandlerPriority(SCB_Handler_t Copy_eHandler, SCB_PreemptPrio_t Copy_ePreempt, SCB_SubPrio_t Copy_eSub);




/**
* 	Description:                This Function is used to reset the MCU
* 	Parameters:                 - void
* 	Returns:                    - void (it never returns)
* 	Preconditions:              - None
* 	Side effects:               The whole MCU is reset, RAM content is lost
* 	Post Conditions:            None
* 	Sync/Async:               	Sync.
*/
void SCB_vSystemReset(void);






#endif
