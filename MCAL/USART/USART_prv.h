/***************************************************************************************************
 * @file:           USART_prv.h
 * @brief:			This file contains the private definitions of the USART driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     04:53 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef USART_PRV_H
#define USART_PRV_H


								/*********************** prv MACROS  ***********************/
#define 	USART_INSTANCE_COUNT		3u


#define 	USART_WAIT_LOOP_MIN_CYCLES	4u
#define 	USART_HZ_PER_MHZ			1000000u

#define 	USART_DIV_ROUND(NUM, DEN)	(((NUM) + ((DEN) / 2u)) / (DEN))
#define 	USART_BRR_MIN				16u
#define 	USART_BRR_MAX				0xFFFFu

#define 	USART_RX_BYTE_MASK			0xFFu


								/*********************** Registers bits  ***********************/
/*SR*/
#define 	USART_SR_PE					0u
#define 	USART_SR_FE					1u
#define 	USART_SR_NE					2u
#define 	USART_SR_ORE				3u
#define 	USART_SR_RXNE				5u
#define 	USART_SR_TC					6u
#define 	USART_SR_TXE				7u

/*CR1*/
#define 	USART_CR1_RE				2u
#define 	USART_CR1_TE				3u
#define 	USART_CR1_PS				9u
#define 	USART_CR1_PCE				10u
#define 	USART_CR1_M					12u
#define 	USART_CR1_UE				13u

/*CR2*/
#define 	USART_CR2_STOP0				12u
#define 	USART_CR2_STOP_MASK			0b11u
#define 	USART_STOP_1BIT				0b00u
#define 	USART_STOP_2BITS			0b10u





#endif
