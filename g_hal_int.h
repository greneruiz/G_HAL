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



extern void g_hal_enable_cortex_irq( void );
extern void g_hal_disable_cortex_irq( void );



#endif /*__G_HAL_INT_H__*/