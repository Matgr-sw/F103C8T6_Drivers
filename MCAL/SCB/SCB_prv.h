/***************************************************************************************************
 * @file:           SCB_prv.h
 * @brief:			This file contains the private definitions of the SCB driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     12:05 PM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef SCB_PRV_H
#define SCB_PRV_H


								/*********************** prv MACROS  ***********************/
/*cfg tokens (PRIGROUP field (P = preempt bits, S = sub bits))*/
#define 	SCB_GROUP_P4_S0				3u
#define 	SCB_GROUP_P3_S1				4u
#define 	SCB_GROUP_P2_S2				5u
#define 	SCB_GROUP_P1_S3				6u
#define 	SCB_GROUP_P0_S4				7u

#define 	SCB_PRIO_BITS				4u		/*the upper 4 bits of each priority byte */
#define 	SCB_SHPR_FIRST_HANDLER		4u		/* handler number of SHPR[0] */
#define 	SCB_PRIO_SHIFT				4u		/* 8 - SCB_PRIO_BITS */

#define 	SCB_AIRCR_VECTKEY			0x05FA0000u
#define 	SCB_AIRCR_KEY_MASK			0xFFFF0000u
#define 	SCB_AIRCR_PRIGROUP_MASK		0x7u


								/*********************** Bits  ***********************/
#define 	AIRCR_SYSRESETREQ			2u
#define 	AIRCR_PRIGROUP				8u		/* bits 10:8 */





#endif
