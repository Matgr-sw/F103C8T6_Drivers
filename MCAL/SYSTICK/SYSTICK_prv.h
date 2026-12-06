/***************************************************************************************************
 * @file:           SYSTICK_prv.h
 * @brief:			This file contains the private definitions of the SYSTICK driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           06-12-2026
 * Last Update:     3:37 PM, Sunday, December 6, 2026
 ****************************************************************************************************/
#ifndef SYSTICK_PRV_H
#define SYSTICK_PRV_H


								/*********************** prv MACROS  ***********************/
/*cfg tokens*/
#define 	SYSTICK_CLK_AHB				1u
#define 	SYSTICK_CLK_AHB_DIV_8		2u

#define 	SYSTICK_AHB_DIV_8_VALUE		8u

#define 	SYSTICK_MAX_LOAD			0x00FFFFFFu

#define 	SYSTICK_US_PER_SEC			1000000u
#define 	SYSTICK_MS_PER_SEC			1000u


								/*********************** Bits  ***********************/
#define 	CTRL_ENABLE					0u
#define 	CTRL_TICKINT				1u
#define 	CTRL_CLKSOURCE				2u
#define 	CTRL_COUNTFLAG				16u





#endif
