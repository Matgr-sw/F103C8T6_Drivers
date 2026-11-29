/***************************************************************************************************
 * @file:           GPIO_prv.h
 * @brief:			This file contains the private definitions of the GPIO driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           22-11-2026
 * Last Update:     11:07 AM, Thursday, November 26, 2026
 ****************************************************************************************************/
#ifndef GPIO_PRV_H
#define GPIO_PRV_H

								/*********************** prv MACROS  ***********************/
#define 	CR_HL_SHIFTING			8u
#define 	CR_4BITS_SHIFTING		4u
#define 	BSRR_BR_SHIFTING		16u

								/*********************** MASKS  ***********************/
#define 	GPIO_1BIT_MASK				1u
#define 	GPIO_2BIT_MASK				0b11u
#define 	GPIO_4BIT_MASK				0b1111u
#define 	GPIO_8BIT_MASK				0xFFu
#define 	GPIO_16BIT_MASK				0xFFFFu



								/*********************** Bits  ***********************/









#endif
