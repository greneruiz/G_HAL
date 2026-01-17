/**
 * ===================================================================
 *  File Name: g_hal_int.c
 *  Type     : C source file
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




#include "g_hal_def.h"
#include "cmsis_gcc.h"

void g_hal_enable_cortex_irq( void )
{
	__enable_irq();
}

void g_hal_disable_cortex_irq( void )
{
	__disable_irq();
}
