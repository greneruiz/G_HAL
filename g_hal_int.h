/**
 * ===================================================================
 *  File Name: g_hal_int.h
 *  Type     : C header file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *		* Common interrupt functions for Cortex-M.
 *
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2026-Jan-04 / G.RUIZ
 * 		* Initial release
 * ===================================================================
 */



#ifndef __G_HAL_INT_H__
#define __G_HAL_INT_H__


#include "g_hal_def.h"



extern void G_HAL_Enable_Cortex_IRQ( void );
extern void G_HAL_Disable_Cortex_IRQ( void );



#endif /*__G_HAL_INT_H__*/