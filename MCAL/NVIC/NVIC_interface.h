/***************************************************************************************************
 * @file:           NVIC_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the NVIC driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     01:56 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef NVIC_INTERFACE_H
#define NVIC_INTERFACE_H

#include "SCB_interface.h"	/* priority enums */

								/***********************  Enums  ***********************/
typedef enum
{
	NVIC_Exit_OK,
	NVIC_Invalid_IRQ,
	NVIC_Invalid_Priority,
	NVIC_NULL_Ptr_Err,

}NVIC_ErrorState_t;



typedef enum
{
	NVIC_WWDG_IRQ			= 0,
	NVIC_PVD_IRQ,
	NVIC_TAMPER_IRQ,
	NVIC_RTC_IRQ,
	NVIC_FLASH_IRQ,
	NVIC_RCC_IRQ,
	NVIC_EXTI0_IRQ,
	NVIC_EXTI1_IRQ,
	NVIC_EXTI2_IRQ,
	NVIC_EXTI3_IRQ,
	NVIC_EXTI4_IRQ,
	NVIC_DMA1_Channel1_IRQ,
	NVIC_DMA1_Channel2_IRQ,
	NVIC_DMA1_Channel3_IRQ,
	NVIC_DMA1_Channel4_IRQ,
	NVIC_DMA1_Channel5_IRQ,
	NVIC_DMA1_Channel6_IRQ,
	NVIC_DMA1_Channel7_IRQ,
	NVIC_ADC1_2_IRQ,
	NVIC_USB_HP_CAN_TX_IRQ,
	NVIC_USB_LP_CAN_RX0_IRQ,
	NVIC_CAN_RX1_IRQ,
	NVIC_CAN_SCE_IRQ,
	NVIC_EXTI9_5_IRQ,
	NVIC_TIM1_BRK_IRQ,
	NVIC_TIM1_UP_IRQ,
	NVIC_TIM1_TRG_COM_IRQ,
	NVIC_TIM1_CC_IRQ,
	NVIC_TIM2_IRQ,
	NVIC_TIM3_IRQ,
	NVIC_TIM4_IRQ,
	NVIC_I2C1_EV_IRQ,
	NVIC_I2C1_ER_IRQ,
	NVIC_I2C2_EV_IRQ,
	NVIC_I2C2_ER_IRQ,
	NVIC_SPI1_IRQ,
	NVIC_SPI2_IRQ,
	NVIC_USART1_IRQ,
	NVIC_USART2_IRQ,
	NVIC_USART3_IRQ,
	NVIC_EXTI15_10_IRQ,
	NVIC_RTCAlarm_IRQ,
	NVIC_USBWakeUp_IRQ,

}NVIC_IRQ_t;


typedef enum
{
	NVIC_Not_Pending	= 0,
	NVIC_Pending,

}NVIC_PendingState_t;


typedef enum
{
	NVIC_Not_Active		= 0,
	NVIC_Active,

}NVIC_ActiveState_t;



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to enable an IRQ in the NVIC
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range)
* 	Preconditions:              - None
* 	Side effects:               No side effects
* 	Post Conditions:            The IRQ can interrupt the CPU
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eEnableIRQ(NVIC_IRQ_t Copy_eIRQ);




/**
* 	Description:                This Function is used to disable an IRQ in the NVIC
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range)
* 	Preconditions:              - None
* 	Side effects:               A pending IRQ stays pending
* 	Post Conditions:            The IRQ can not interrupt the CPU
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eDisableIRQ(NVIC_IRQ_t Copy_eIRQ);




/**
* 	Description:                This Function is used to set the pending flag of an IRQ by software
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range)
* 	Preconditions:              - None
* 	Side effects:               The ISR runs at once if the IRQ is enabled and has enough priority
* 	Post Conditions:            The IRQ is pending
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eSetPendingIRQ(NVIC_IRQ_t Copy_eIRQ);




/**
* 	Description:                This Function is used to clear the pending flag of an IRQ
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range)
* 	Preconditions:              - None
* 	Side effects:               The peripheral flag is not cleared, it can set the IRQ pending again
* 	Post Conditions:            The IRQ is not pending
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eClearPendingIRQ(NVIC_IRQ_t Copy_eIRQ);




/**
* 	Description:                This Function is used to read the pending flag of an IRQ
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 								- NVIC_PendingState_t *Copy_pePendingState The output: NVIC_Pending or NVIC_Not_Pending
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range, NVIC_NULL_Ptr_Err if Copy_pePendingState is NULL)
* 	Preconditions:              - None
* 	Side effects:               No side effects
* 	Post Conditions:            *Copy_pePendingState holds the pending state
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eGetPendingIRQ(NVIC_IRQ_t Copy_eIRQ, NVIC_PendingState_t *Copy_pePendingState);




/**
* 	Description:                This Function is used to read the active flag of an IRQ (its ISR is running)
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 								- NVIC_ActiveState_t *Copy_peActiveState The output: NVIC_Active or NVIC_Not_Active
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ if the IRQ is out of range, NVIC_NULL_Ptr_Err if Copy_peActiveState is NULL)
* 	Preconditions:              - None
* 	Side effects:               No side effects
* 	Post Conditions:            *Copy_peActiveState holds the active state
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eGetActiveIRQ(NVIC_IRQ_t Copy_eIRQ, NVIC_ActiveState_t *Copy_peActiveState);




/**
* 	Description:                This Function is used to set the priority of an IRQ
* 	Parameters:                 - NVIC_IRQ_t Copy_eIRQ
* 								- SCB_PreemptPrio_t Copy_ePreempt
* 								- SCB_SubPrio_t Copy_eSub
* 	Returns:                    - NVIC_ErrorState_t Local_eErrorState The return state of the function
* 								  (NVIC_Invalid_IRQ, NVIC_Invalid_Priority if preempt or sub is out of the range of the grouping)
* 	Preconditions:              - SCB_vInit is done
* 	Side effects:               No side effects
* 	Post Conditions:            The IRQ has the new priority
* 	Sync/Async:               	Sync.
*/
NVIC_ErrorState_t NVIC_eSetPriority(NVIC_IRQ_t Copy_eIRQ, SCB_PreemptPrio_t Copy_ePreempt, SCB_SubPrio_t Copy_eSub);





#endif
