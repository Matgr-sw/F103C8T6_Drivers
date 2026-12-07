/***************************************************************************************************
 * @file:           NVIC_prog.c
 * @brief:			This file contains the implementation of the NVIC driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     01:58 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "NVIC_prv.h"
#include "NVIC_interface.h"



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
NVIC_ErrorState_t NVIC_eEnableIRQ(NVIC_IRQ_t Copy_eIRQ)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		NVIC->ISER[Copy_eIRQ / NVIC_IRQ_PER_REG] = (1u << (Copy_eIRQ % NVIC_IRQ_PER_REG));
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eDisableIRQ(NVIC_IRQ_t Copy_eIRQ)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		NVIC->ICER[Copy_eIRQ / NVIC_IRQ_PER_REG] = (1u << (Copy_eIRQ % NVIC_IRQ_PER_REG));
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eSetPendingIRQ(NVIC_IRQ_t Copy_eIRQ)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		NVIC->ISPR[Copy_eIRQ / NVIC_IRQ_PER_REG] = (1u << (Copy_eIRQ % NVIC_IRQ_PER_REG));
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eClearPendingIRQ(NVIC_IRQ_t Copy_eIRQ)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		NVIC->ICPR[Copy_eIRQ / NVIC_IRQ_PER_REG] = (1u << (Copy_eIRQ % NVIC_IRQ_PER_REG));
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eGetPendingIRQ(NVIC_IRQ_t Copy_eIRQ, NVIC_PendingState_t *Copy_pePendingState)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if(Copy_pePendingState == NULL)
	{
		Local_eErrorState = NVIC_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		*Copy_pePendingState = (NVIC_PendingState_t)GET_BIT(NVIC->ISPR[Copy_eIRQ / NVIC_IRQ_PER_REG], Copy_eIRQ % NVIC_IRQ_PER_REG);
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eGetActiveIRQ(NVIC_IRQ_t Copy_eIRQ, NVIC_ActiveState_t *Copy_peActiveState)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;

	if(Copy_peActiveState == NULL)
	{
		Local_eErrorState = NVIC_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eIRQ <= NVIC_MAX_IRQ)
	{
		*Copy_peActiveState = (NVIC_ActiveState_t)GET_BIT(NVIC->IABR[Copy_eIRQ / NVIC_IRQ_PER_REG], Copy_eIRQ % NVIC_IRQ_PER_REG);
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}

	return Local_eErrorState;
}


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
NVIC_ErrorState_t NVIC_eSetPriority(NVIC_IRQ_t Copy_eIRQ, SCB_PreemptPrio_t Copy_ePreempt, SCB_SubPrio_t Copy_eSub)
{
	NVIC_ErrorState_t Local_eErrorState = NVIC_Exit_OK;
	uint8_t Local_u8PriGroup = (uint8_t)GET_BITS(SCB->AIRCR, AIRCR_PRIGROUP, NVIC_AIRCR_PRIGROUP_MASK);
	uint8_t Local_u8SubBits;
	uint8_t Local_u8PreemptBits;

	if(Local_u8PriGroup < NVIC_PRIGROUP_P4_S0)
	{
		Local_u8PriGroup = NVIC_PRIGROUP_P4_S0;
	}

	Local_u8SubBits = Local_u8PriGroup - NVIC_PRIGROUP_P4_S0;
	Local_u8PreemptBits = NVIC_PRIO_BITS - Local_u8SubBits;

	if((uint32_t)Copy_eIRQ > NVIC_MAX_IRQ)
	{
		Local_eErrorState = NVIC_Invalid_IRQ;
	}
	else if(((Copy_ePreempt >> Local_u8PreemptBits) == 0u) && ((Copy_eSub >> Local_u8SubBits) == 0u))
	{
		NVIC->IP[Copy_eIRQ] = (uint8_t)(((Copy_ePreempt << Local_u8SubBits) | Copy_eSub) << NVIC_PRIO_SHIFT);
	}
	else
	{
		Local_eErrorState = NVIC_Invalid_Priority;
	}

	return Local_eErrorState;
}


