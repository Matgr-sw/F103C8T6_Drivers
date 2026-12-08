/***************************************************************************************************
 * @file:           USART_prog.c
 * @brief:			This file contains the implementation of the USART driver functions
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     04:54 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#include <stdint.h>
#include <stddef.h>

#include "BIT_MATH.h"
#include "MCAL_baseAddress.h"

#include "USART_prv.h"
#include "USART_interface.h"
#include "RCC_interface.h"


							/*********************** prv vars  ***********************/
static volatile USART_Registers_t * const USART_apstReg[USART_INSTANCE_COUNT] =
{
	USART1,
	USART2,
	USART3,
};

static const RCC_Bus_t USART_aeBus[USART_INSTANCE_COUNT] =
{
	RCC_Bus_APB2,
	RCC_Bus_APB1,
	RCC_Bus_APB1,
};


							/*********************** prv functions  ***********************/
static void USART_vEnableClk(USART_Instance_t Copy_eInstance);
static void USART_vDisableClk(USART_Instance_t Copy_eInstance);
static USART_ErrorState_t USART_eWaitFlag(USART_Instance_t Copy_eInstance, uint8_t Copy_u8Flag, uint32_t Copy_u32TimeoutUs);



							/*********************** Functions  ***********************/


/**
 * 	Description:                This Function is used to enable the clk of a USART on its bus
 * 	Parameters:                 - USART_Instance_t Copy_eInstance
 * 	Returns:                    - None
 * 	Preconditions:              - Copy_eInstance is in range
 * 	Side effects:               No side effects
 * 	Post Conditions:            The USART registers can be accessed
 * 	Sync/Async:               	Sync.
 */
static void USART_vEnableClk(USART_Instance_t Copy_eInstance)
{
	switch(Copy_eInstance)
	{
		case USART_1:	RCC_eAPB2periphEnable(RCC_APB2_USART1);		break;
		case USART_2:	RCC_eAPB1periphEnable(RCC_APB1_USART2);		break;
		case USART_3:	RCC_eAPB1periphEnable(RCC_APB1_USART3);		break;
		default:															break;
	}
}



/**
 * 	Description:                This Function is used to disable the clk of a USART on its bus
 * 	Parameters:                 - USART_Instance_t Copy_eInstance
 * 	Returns:                    - None
 * 	Preconditions:              - Copy_eInstance is in range
 * 	Side effects:               No side effects
 * 	Post Conditions:            The USART registers can not be accessed
 * 	Sync/Async:               	Sync.
 */
static void USART_vDisableClk(USART_Instance_t Copy_eInstance)
{
	switch(Copy_eInstance)
	{
		case USART_1:	RCC_eAPB2periphDisable(RCC_APB2_USART1);	break;
		case USART_2:	RCC_eAPB1periphDisable(RCC_APB1_USART2);	break;
		case USART_3:	RCC_eAPB1periphDisable(RCC_APB1_USART3);	break;
		default:															break;
	}
}



/**
 * 	Description:                This Function is used to wait on an SR flag with a timeout in us
 * 	Parameters:                 - USART_Instance_t Copy_eInstance
 * 								- uint8_t Copy_u8Flag The SR bit
 * 								- uint32_t Copy_u32TimeoutUs
 * 	Returns:                    - USART_ErrorState_t Local_eErrorState (USART_Timeout_Err if the flag is not set in time,
 * 								  USART_RCC_Err if the sysclk could not be read)
 * 	Preconditions:              - Copy_eInstance is in range
 * 	Side effects:               Blocks up to the timeout, longer if the loop is slower than USART_WAIT_LOOP_MIN_CYCLES
 * 	Post Conditions:            None
 * 	Sync/Async:               	Sync.
 */
static USART_ErrorState_t USART_eWaitFlag(USART_Instance_t Copy_eInstance, uint8_t Copy_u8Flag, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32SysClkHz = 0u;
	uint32_t Local_u32WaitLoops = 0u;
	uint32_t Local_u32TimeOutCounter = 0u;

	if(RCC_eGetBusClkFreq(RCC_Bus_SysClk, &Local_u32SysClkHz) != RCC_Exit_OK)
	{
		Local_eErrorState = USART_RCC_Err;
	}
	else
	{
		Local_u32WaitLoops = ((Local_u32SysClkHz / USART_HZ_PER_MHZ) * Copy_u32TimeoutUs) / USART_WAIT_LOOP_MIN_CYCLES;

		while(!(GET_BIT((USART_apstReg[Copy_eInstance]->SR), Copy_u8Flag)) && (Local_u32TimeOutCounter < Local_u32WaitLoops))
		{
			Local_u32TimeOutCounter++;
		}

		if(!(GET_BIT((USART_apstReg[Copy_eInstance]->SR), Copy_u8Flag)))
		{
			Local_eErrorState = USART_Timeout_Err;
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to enable the clk of a USART, set its baud rate and frame, and turn it on
* 	Parameters:                 - const USART_Config_t *Copy_pstConfig The instance, baud rate, word length, parity, stop bits and mode
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_Invalid_Config for an enum out of range or a baud rate of 0
* 								   or one the bus clk cannot reach,
* 								   USART_NULL_Ptr_Err if Copy_pstConfig is NULL,
* 								   USART_RCC_Err if the clk could not be enabled or read)
* 	Preconditions:              - The sysclk is set by RCC
* 								- The TX pin is AF push-pull and the RX pin is input floating (set by the application)
* 								  USART1: PA9/PA10, USART2: PA2/PA3, USART3: PB10/PB11
* 	Side effects:               The old config of the USART is replaced
* 	Post Conditions:            The USART is enabled and ready for the Send/Receive functions
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eInit(const USART_Config_t *Copy_pstConfig)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32BusClkHz = 0u;
	uint32_t Local_u32Brr = 0u;
	uint32_t Local_u32Cr1 = 0u;
	volatile USART_Registers_t *Local_pstUsart = NULL;

	if(Copy_pstConfig == NULL)
	{
		Local_eErrorState = USART_NULL_Ptr_Err;
	}
	else if((uint32_t)(Copy_pstConfig->Instance) >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else if(((uint32_t)(Copy_pstConfig->WordLength) > USART_Word_9Bits)
		 || ((uint32_t)(Copy_pstConfig->Parity)     > USART_Parity_Odd)
		 || ((uint32_t)(Copy_pstConfig->StopBits)   > USART_Stop_2Bits)
		 || ((uint32_t)(Copy_pstConfig->Mode)       > USART_Mode_TxRx)
		 || (Copy_pstConfig->BaudRate == 0u))
	{
		Local_eErrorState = USART_Invalid_Config;
	}
	else if(RCC_eGetBusClkFreq(USART_aeBus[Copy_pstConfig->Instance], &Local_u32BusClkHz) != RCC_Exit_OK)
	{
		Local_eErrorState = USART_RCC_Err;
	}
	else
	{
		Local_u32Brr = USART_DIV_ROUND(Local_u32BusClkHz, Copy_pstConfig->BaudRate);

		if((Local_u32Brr < USART_BRR_MIN) || (Local_u32Brr > USART_BRR_MAX))
		{
			Local_eErrorState = USART_Invalid_Config;
		}
		else
		{
			Local_pstUsart = USART_apstReg[Copy_pstConfig->Instance];

			USART_vEnableClk(Copy_pstConfig->Instance);

			if(Copy_pstConfig->WordLength == USART_Word_9Bits)
			{
				SET_BIT(Local_u32Cr1, USART_CR1_M);
			}

			if(Copy_pstConfig->Parity != USART_Parity_None)
			{
				SET_BIT(Local_u32Cr1, USART_CR1_PCE);
			}

			if(Copy_pstConfig->Parity == USART_Parity_Odd)
			{
				SET_BIT(Local_u32Cr1, USART_CR1_PS);
			}

			if(Copy_pstConfig->Mode != USART_Mode_RxOnly)
			{
				SET_BIT(Local_u32Cr1, USART_CR1_TE);
			}

			if(Copy_pstConfig->Mode != USART_Mode_TxOnly)
			{
				SET_BIT(Local_u32Cr1, USART_CR1_RE);
			}

			Local_pstUsart->CR1 = 0u;
			Local_pstUsart->BRR = Local_u32Brr;
			Local_pstUsart->CR2 = ((Copy_pstConfig->StopBits == USART_Stop_2Bits) ? USART_STOP_2BITS : USART_STOP_1BIT) << USART_CR2_STOP0;
			Local_pstUsart->CR3 = 0u;
			Local_pstUsart->CR1 = Local_u32Cr1;
			SET_BIT(Local_pstUsart->CR1, USART_CR1_UE);
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to turn a USART off and stop its clk
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance)
* 	Preconditions:              - None
* 	Side effects:               A frame that is being sent or received is cut
* 	Post Conditions:            The USART is disabled
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eDeinit(USART_Instance_t Copy_eInstance)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;

	if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		CLR_BIT(USART_apstReg[Copy_eInstance]->CR1, USART_CR1_UE);
		USART_vDisableClk(Copy_eInstance);
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to send one byte (the 9th bit is sent as 0 in 9-bit word length)
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint8_t Copy_u8Data
* 								- uint32_t Copy_u32TimeoutUs The max wait for the TX register to be empty, and for the end of the frame, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_Timeout_Err, USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has TX
* 	Side effects:               None
* 	Post Conditions:            The byte is fully shifted out on the TX pin
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eSendByte(USART_Instance_t Copy_eInstance, uint8_t Copy_u8Data, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;

	if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		Local_eErrorState = USART_eWaitFlag(Copy_eInstance, USART_SR_TXE, Copy_u32TimeoutUs);

		if(Local_eErrorState == USART_Exit_OK)
		{
			USART_apstReg[Copy_eInstance]->DR = Copy_u8Data;

			Local_eErrorState = USART_eWaitFlag(Copy_eInstance, USART_SR_TC, Copy_u32TimeoutUs);
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to send a buffer of bytes
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- const uint8_t *Copy_pu8Buffer
* 								- uint32_t Copy_u32Len The number of bytes
* 								- uint32_t Copy_u32TimeoutUs The max wait for each byte, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NULL_Ptr_Err, USART_Timeout_Err, USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has TX
* 	Side effects:               None
* 	Post Conditions:            All bytes are sent, or the sending stopped at the first error
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eSendBuffer(USART_Instance_t Copy_eInstance, const uint8_t *Copy_pu8Buffer, uint32_t Copy_u32Len, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32Index = 0u;

	if(Copy_pu8Buffer == NULL)
	{
		Local_eErrorState = USART_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		while((Local_u32Index < Copy_u32Len) && (Local_eErrorState == USART_Exit_OK))
		{
			Local_eErrorState = USART_eSendByte(Copy_eInstance, Copy_pu8Buffer[Local_u32Index], Copy_u32TimeoutUs);
			Local_u32Index++;
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to send a NULL-terminated string (the NULL is not sent)
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- const char *Copy_pcString
* 								- uint32_t Copy_u32TimeoutUs The max wait for each byte, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NULL_Ptr_Err, USART_Timeout_Err, USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has TX
* 	Side effects:               None
* 	Post Conditions:            The string is sent, or the sending stopped at the first error
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eSendString(USART_Instance_t Copy_eInstance, const char *Copy_pcString, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32Index = 0u;

	if(Copy_pcString == NULL)
	{
		Local_eErrorState = USART_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		while((Copy_pcString[Local_u32Index] != '\0') && (Local_eErrorState == USART_Exit_OK))
		{
			Local_eErrorState = USART_eSendByte(Copy_eInstance, (uint8_t)Copy_pcString[Local_u32Index], Copy_u32TimeoutUs);
			Local_u32Index++;
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to receive one byte
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint8_t *Copy_pu8Data The received byte
* 								- uint32_t Copy_u32TimeoutUs The max wait for a byte, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NULL_Ptr_Err, USART_Timeout_Err,
* 								   USART_Overrun_Err, USART_Framing_Err, USART_Noise_Err, USART_Parity_Err,
* 								   USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has RX
* 	Side effects:               The error flags are cleared, the bad byte is dropped and not returned
* 	Post Conditions:            *Copy_pu8Data holds the byte only when USART_Exit_OK is returned
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eReceiveByte(USART_Instance_t Copy_eInstance, uint8_t *Copy_pu8Data, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32Sr = 0u;
	uint32_t Local_u32Dr = 0u;

	if(Copy_pu8Data == NULL)
	{
		Local_eErrorState = USART_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		Local_eErrorState = USART_eWaitFlag(Copy_eInstance, USART_SR_RXNE, Copy_u32TimeoutUs);

		if(Local_eErrorState == USART_Exit_OK)
		{
			Local_u32Sr = USART_apstReg[Copy_eInstance]->SR;
			Local_u32Dr = USART_apstReg[Copy_eInstance]->DR;

			if(GET_BIT(Local_u32Sr, USART_SR_ORE))
			{
				Local_eErrorState = USART_Overrun_Err;
			}
			else if(GET_BIT(Local_u32Sr, USART_SR_FE))
			{
				Local_eErrorState = USART_Framing_Err;
			}
			else if(GET_BIT(Local_u32Sr, USART_SR_NE))
			{
				Local_eErrorState = USART_Noise_Err;
			}
			else if(GET_BIT(Local_u32Sr, USART_SR_PE))
			{
				Local_eErrorState = USART_Parity_Err;
			}
			else
			{
				*Copy_pu8Data = (uint8_t)(Local_u32Dr & USART_RX_BYTE_MASK);
			}
		}
	}

	return Local_eErrorState;
}



/**
* 	Description:                This Function is used to receive a number of bytes
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint8_t *Copy_pu8Buffer
* 								- uint32_t Copy_u32Len The number of bytes to receive
* 								- uint32_t Copy_u32TimeoutUs The max wait for each byte, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (same as USART_eReceiveByte, USART_NULL_Ptr_Err if Copy_pu8Buffer is NULL)
* 	Preconditions:              - USART_eInit is done with a mode that has RX
* 	Side effects:               The receiving stops at the first error, the bytes before it stay in the buffer
* 	Post Conditions:            The buffer holds Copy_u32Len bytes only when USART_Exit_OK is returned
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eReceiveBuffer(USART_Instance_t Copy_eInstance, uint8_t *Copy_pu8Buffer, uint32_t Copy_u32Len, uint32_t Copy_u32TimeoutUs)
{
	USART_ErrorState_t Local_eErrorState = USART_Exit_OK;
	uint32_t Local_u32Index = 0u;

	if(Copy_pu8Buffer == NULL)
	{
		Local_eErrorState = USART_NULL_Ptr_Err;
	}
	else if((uint32_t)Copy_eInstance >= USART_INSTANCE_COUNT)
	{
		Local_eErrorState = USART_Invalid_Instance;
	}
	else
	{
		while((Local_u32Index < Copy_u32Len) && (Local_eErrorState == USART_Exit_OK))
		{
			Local_eErrorState = USART_eReceiveByte(Copy_eInstance, &Copy_pu8Buffer[Local_u32Index], Copy_u32TimeoutUs);
			Local_u32Index++;
		}
	}

	return Local_eErrorState;
}
