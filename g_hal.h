/**
 * ===================================================================
 *  File Name: g_hal.h
 *  Type     : C header file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.1
 * ===================================================================
 *  Description
 *		* Main header file for my custom hardware abstraction layer.
 *
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
 *	Version/Date : v.1.1 / 2026-Feb-14 / G.RUIZ
 *		* Added g_hal_dma.h
 * ===================================================================
 */



#ifndef __G_HAL_H__
#define __G_HAL_H__


/* Header file containing the necessary enums and structures */
#include "g_hal_def.h"

/**
 * Enable the peripherals to be used in the main project:
 */
#include "g_hal_dma.h"
#include "g_hal_int.h"
#include "g_hal_i2c.h"
//#include "g_hal_delay.h"
//#include "g_hal_uart.h"



#endif /*__G_HAL_H__*/