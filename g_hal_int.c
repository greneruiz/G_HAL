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

void G_HAL_Enable_Cortex_IRQ( void )
{
	__enable_irq();
}

void G_HAL_Disable_Cortex_IRQ( void )
{
	__disable_irq();
}
