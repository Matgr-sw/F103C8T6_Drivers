/***************************************************************************************************
 * @file:           NVIC_prv.h
 * @brief:			This file contains the private definitions of the NVIC driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     12:56 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef NVIC_PRV_H
#define NVIC_PRV_H


								/*********************** prv MACROS  ***********************/
#define 	NVIC_MAX_IRQ				42u		
#define 	NVIC_IRQ_PER_REG			32u		

#define 	NVIC_PRIO_BITS				4u		
#define 	NVIC_PRIO_SHIFT				4u		/* 8 - NVIC_PRIO_BITS */

/*PRIGROUP of SCB->AIRCR, the value is the number of sub bits + 3*/
#define 	NVIC_PRIGROUP_P4_S0			3u
#define 	NVIC_AIRCR_PRIGROUP_MASK	0x7u


								/*********************** Bits  ***********************/
#define 	AIRCR_PRIGROUP				8u		/* bits 10:8 */





#endif
