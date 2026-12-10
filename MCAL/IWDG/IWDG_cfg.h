/***************************************************************************************************
 * @file:           IWDG_cfg.h
 * @brief:			This file contains the configuration of the IWDG driver
 * @author:         Ibrahim Saber
 * @version:        1.0
 * @date:           09-12-2026
 * Last Update:     03:15 PM, Wednesday, December 9, 2026
 ****************************************************************************************************/
#ifndef IWDG_CFG_H
#define IWDG_CFG_H


/**
 *	LSI maximum frequency in Hz (datasheet: 30 kHz min, 40 kHz typ, 60 kHz max)
 */
#define     IWDG_LSI_MAX_HZ				60000u

/**
 *	Max time in us to wait for the prescaler/reload update (PVU/RVU) before IWDG_eStart gives up without starting
 *	worst case is about 43 ms (5 LSI cycles at 30 kHz with divider 256)
 */
#define     IWDG_UPDATE_TIMEOUT_US		100000u


#endif
