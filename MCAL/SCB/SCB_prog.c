/***************************************************************************************************
 * @file:           SCB_prog.c
 * @brief:			This file contains the implementation of the SCB driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     12:42 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "SCB_prv.h"
#include "SCB_cfg.h"
#include "SCB_interface.h"


/*cfg check*/
#if((SCB_PRIORITY_GROUP < SCB_GROUP_P4_S0) || (SCB_PRIORITY_GROUP > SCB_GROUP_P0_S4))
	#error "SCB_PRIORITY_GROUP is invalid, use a SCB_GROUP_Px_Sx token from _cfg.h"
#endif


							/*********************** prv vars  ***********************/
/*active PRIGROUP, the reset value acts like P4_S0*/
static uint8_t SCB_u8PriGroup = SCB_GROUP_P4_S0;



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to apply the priority grouping from SCB_cfg.h
* 	Parameters:                 - void
* 	Returns:                    - void
* 	Preconditions:              - None
* 	Side effects:               Priorities already set are reinterpreted by the new grouping
* 	Post Conditions:            SCB_PRIORITY_GROUP is applied
* 	Sync/Async:               	Sync.
*/
void SCB_vInit(void)
{
	uint32_t Local_u32Aircr = SCB->AIRCR;

	Local_u32Aircr &= ~(SCB_AIRCR_KEY_MASK | (SCB_AIRCR_PRIGROUP_MASK << AIRCR_PRIGROUP));
	Local_u32Aircr |= SCB_AIRCR_VECTKEY | ((uint32_t)SCB_PRIORITY_GROUP << AIRCR_PRIGROUP);

	SCB->AIRCR = Local_u32Aircr;
	SCB_u8PriGroup = (uint8_t)SCB_PRIORITY_GROUP;
}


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
SCB_ErrorState_t SCB_eSetHandlerPriority(SCB_Handler_t Copy_eHandler, SCB_PreemptPrio_t Copy_ePreempt, SCB_SubPrio_t Copy_eSub)
{
	SCB_ErrorState_t Local_eErrorState = SCB_Exit_OK;
	uint8_t Local_u8PreemptBits = SCB_PRIO_BITS - (SCB_u8PriGroup - SCB_GROUP_P4_S0);
	uint8_t Local_u8SubBits = SCB_PRIO_BITS - Local_u8PreemptBits;

	switch(Copy_eHandler)
	{
		case SCB_MemManage_Handler:
		case SCB_BusFault_Handler:
		case SCB_UsageFault_Handler:
		case SCB_SVCall_Handler:
		case SCB_PendSV_Handler:
		case SCB_SysTick_Handler:
			
			if(((Copy_ePreempt >> Local_u8PreemptBits) == 0u) && ((Copy_eSub >> Local_u8SubBits) == 0u))
			{
				SCB->SHPR[Copy_eHandler - SCB_SHPR_FIRST_HANDLER] =
					(uint8_t)(((Copy_ePreempt << Local_u8SubBits) | Copy_eSub) << SCB_PRIO_SHIFT);
			}
			else
			{
				Local_eErrorState = SCB_Invalid_Priority;
			}
			break;

		default:
			Local_eErrorState = SCB_Invalid_Handler;
			break;
	}

	return Local_eErrorState;
}


/**
* 	Description:                This Function is used to reset the MCU
* 	Parameters:                 - void
* 	Returns:                    - void (it never returns)
* 	Preconditions:              - None
* 	Side effects:               The whole MCU is reset, RAM content is lost
* 	Post Conditions:            None
* 	Sync/Async:               	Sync.
*/
void SCB_vSystemReset(void)
{
	uint32_t Local_u32Aircr = SCB->AIRCR & (SCB_AIRCR_PRIGROUP_MASK << AIRCR_PRIGROUP);

	/*finish pending memory writes before reset*/
	__asm volatile ("dsb");

	SCB->AIRCR = Local_u32Aircr | SCB_AIRCR_VECTKEY | (1u << AIRCR_SYSRESETREQ);

	__asm volatile ("dsb");

	/*wait for reset*/
	for(;;)
	{
	}
}
