/***************************************************************************************************
 * @file:           SCB_cfg.h
 * @brief:			This file contains the configuration of the SCB driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           07-12-2026
 * Last Update:     10:46 AM, Monday, December 7, 2026
 ****************************************************************************************************/
#ifndef SCB_CFG_H
#define SCB_CFG_H


/**
 *use one of the following configs (preempt bits _ sub bits)
 *
 *		- SCB_GROUP_P4_S0
 *		- SCB_GROUP_P3_S1
 *		- SCB_GROUP_P2_S2
 *		- SCB_GROUP_P1_S3
 *		- SCB_GROUP_P0_S4
 *
 */
#define     SCB_PRIORITY_GROUP			SCB_GROUP_P4_S0


#endif
