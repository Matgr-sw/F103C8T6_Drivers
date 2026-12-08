/***************************************************************************************************
 * @file:           USART_interface.h
 * @brief:			This file contains the interfaces and function prototypes of the USART driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     02:26 PM, Tuesday, December 8, 2026
 ****************************************************************************************************/
#ifndef USART_INTERFACE_H
#define USART_INTERFACE_H

#include <stdint.h>

								/***********************  Enums  ***********************/
typedef enum
{
	USART_Exit_OK,
	USART_Invalid_Instance,
	USART_Invalid_Config,
	USART_NULL_Ptr_Err,
	USART_Timeout_Err,
	USART_Overrun_Err,
	USART_Framing_Err,
	USART_Noise_Err,
	USART_Parity_Err,
	USART_RCC_Err,
	USART_NVIC_Err,

}USART_ErrorState_t;


typedef enum
{
	USART_1		= 0,
	USART_2,
	USART_3,

}USART_Instance_t;


/*The word length counts the parity bit: with parity on, the parity bit takes the MSB of the word,
  so 8 data bits + parity needs USART_Word_9Bits (8 bits + parity = 7 data bits, same as the ST HAL)*/
typedef enum
{
	USART_Word_8Bits	= 0,
	USART_Word_9Bits,

}USART_WordLength_t;


typedef enum
{
	USART_Parity_None	= 0,
	USART_Parity_Even,
	USART_Parity_Odd,

}USART_Parity_t;


typedef enum
{
	USART_Stop_1Bit		= 0,
	USART_Stop_2Bits,

}USART_StopBits_t;


typedef enum
{
	USART_Mode_TxOnly	= 0,
	USART_Mode_RxOnly,
	USART_Mode_TxRx,

}USART_Mode_t;


typedef struct
{
	USART_Instance_t	Instance;
	uint32_t			BaudRate;
	USART_WordLength_t	WordLength;
	USART_Parity_t		Parity;
	USART_StopBits_t	StopBits;
	USART_Mode_t		Mode;
	uint8_t				*RxBuffer;
	uint16_t			RxSize;
	uint8_t				*TxBuffer;
	uint16_t			TxSize;

}USART_Config_t;



							/*********************** Functions  ***********************/


/**
* 	Description:                This Function is used to enable the clk of a USART, set its baud rate and frame, and turn it on
* 	Parameters:                 - const USART_Config_t *Copy_pstConfig The instance, baud rate, word length, parity, stop bits and mode,
* 								  and the optional RX/TX rings (a ring size is a power of two, 2 or more, and holds size - 1 bytes)
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_Invalid_Config for an enum out of range, a baud rate of 0
* 								   or one the bus clk cannot reach, or a ring size that is not a power of two or is below 2,
* 								   USART_NULL_Ptr_Err if Copy_pstConfig is NULL,
* 								   USART_RCC_Err if the clk could not be enabled or read,
* 								   USART_NVIC_Err if the RX or TX interrupt could not be enabled)
* 	Preconditions:              - The sysclk is set by RCC
* 								- The TX pin is AF push-pull and the RX pin is input floating (set by the application)
* 								  USART1: PA9/PA10, USART2: PA2/PA3, USART3: PB10/PB11
* 	Side effects:               The old config of the USART is replaced.
* 								With parity on, the parity bit is part of the word length (see USART_WordLength_t),
* 								and in 8-bit mode the received byte keeps the parity bit as bit 7
* 	Post Conditions:            The USART is enabled and ready for the Send/Receive functions
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eInit(const USART_Config_t *Copy_pstConfig);




/**
* 	Description:                This Function is used to turn a USART off and stop its clk
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NVIC_Err if the interrupt could not be disabled)
* 	Preconditions:              - None
* 	Side effects:               A frame that is being sent or received is cut
* 	Post Conditions:            The USART is disabled
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eDeinit(USART_Instance_t Copy_eInstance);




/**
* 	Description:                This Function is used to send one byte (the 9th bit is sent as 0 in 9-bit word length)
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint8_t Copy_u8Data
* 								- uint32_t Copy_u32TimeoutUs The max wait for the TX register to be empty, and for the end of the frame, in us
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_Timeout_Err, USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has TX
* 	Side effects:               With a TX ring the byte is queued and sent by the interrupt, and the function does not wait for it to leave the pin
* 	Post Conditions:            The byte is fully shifted out on the TX pin (with a TX ring: the byte is in the ring)
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eSendByte(USART_Instance_t Copy_eInstance, uint8_t Copy_u8Data, uint32_t Copy_u32TimeoutUs);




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
USART_ErrorState_t USART_eSendBuffer(USART_Instance_t Copy_eInstance, const uint8_t *Copy_pu8Buffer, uint32_t Copy_u32Len, uint32_t Copy_u32TimeoutUs);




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
USART_ErrorState_t USART_eSendString(USART_Instance_t Copy_eInstance, const char *Copy_pcString, uint32_t Copy_u32TimeoutUs);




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
USART_ErrorState_t USART_eReceiveByte(USART_Instance_t Copy_eInstance, uint8_t *Copy_pu8Data, uint32_t Copy_u32TimeoutUs);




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
USART_ErrorState_t USART_eReceiveBuffer(USART_Instance_t Copy_eInstance, uint8_t *Copy_pu8Buffer, uint32_t Copy_u32Len, uint32_t Copy_u32TimeoutUs);





/**
* 	Description:                This Function is used to read the number of bytes waiting in the RX ring
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint16_t *Copy_pu16Count The number of bytes (0 if the instance has no RX ring)
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NULL_Ptr_Err)
* 	Preconditions:              - USART_eInit is done
* 	Side effects:               None
* 	Post Conditions:            *Copy_pu16Count holds the count only when USART_Exit_OK is returned
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eRxAvailable(USART_Instance_t Copy_eInstance, uint16_t *Copy_pu16Count);




/**
* 	Description:                This Function is used to read the number of received bytes dropped because the RX ring was full
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint32_t *Copy_pu32Dropped The count since USART_eInit (0 if the instance has no RX ring)
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_NULL_Ptr_Err)
* 	Preconditions:              - USART_eInit is done
* 	Side effects:               None
* 	Post Conditions:            *Copy_pu32Dropped holds the count only when USART_Exit_OK is returned
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eRxOverflow(USART_Instance_t Copy_eInstance, uint32_t *Copy_pu32Dropped);



/**
* 	Description:                This Function is used to wait until the TX ring is empty and the last byte has left the TX pin
* 	Parameters:                 - USART_Instance_t Copy_eInstance
* 								- uint32_t Copy_u32TimeoutUs The max wait for the ring to empty, then the max wait for the end of the frame, in us
* 								  (the total can be up to twice this value)
* 	Returns:                    - USART_ErrorState_t Local_eErrorState The return state of the function
* 								  (USART_Invalid_Instance, USART_Timeout_Err, USART_RCC_Err if the sysclk could not be read)
* 	Preconditions:              - USART_eInit is done with a mode that has TX
* 	Side effects:               Blocks up to the timeout. An instance with no TX ring only waits for the end of the frame
* 	Post Conditions:            Nothing is left to send on the instance
* 	Sync/Async:               	Sync.
*/
USART_ErrorState_t USART_eTxWait(USART_Instance_t Copy_eInstance, uint32_t Copy_u32TimeoutUs);


#endif
