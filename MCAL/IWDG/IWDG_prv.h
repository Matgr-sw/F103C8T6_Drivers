/***************************************************************************************************
 * @file:           IWDG_prv.h
 * @brief:			This file contains the private definitions of the IWDG driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           09-12-2026
 * Last Update:     03:11 PM, Wednesday, December 9, 2026
 ****************************************************************************************************/
#ifndef IWDG_PRV_H
#define IWDG_PRV_H


								/*********************** prv MACROS  ***********************/
#define IWDG_KEY_UNLOCK				0x5555u
#define IWDG_KEY_RELOAD				0xAAAAu
#define IWDG_KEY_START				0xCCCCu

#define IWDG_PRESCALER_COUNT		7u
#define IWDG_RLR_MAX_TICKS			4096u

#define IWDG_WAIT_LOOP_MIN_CYCLES	4u
#define IWDG_HZ_PER_MHZ				1000000u
#define IWDG_MS_PER_S				1000u


								/*********************** MASKS  ***********************/
#define PR_PR_MASK		0b111u
#define RLR_RL_MASK		0xFFFu


								/*********************** Bits  ***********************/
#define SR_PVU		0u
#define SR_RVU		1u


#endif
