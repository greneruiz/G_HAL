/**
 * ===================================================================
 *  File Name: g_hal_def.h
 *  Type     : C header file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 *		* Definitions file for my custom HAL
 *		* Each MCU-specific driver should be dependent on this header;
 *		the hardware-level header files should always #include this.
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
 * ===================================================================
 */


#ifndef __G_HAL_DEF_H__
#define __G_HAL_DEF_H__

#include <stdint.h>


/**
 * ===================================================================
 * @brief	General-use type definitions
 * ===================================================================
 */


 /**
 * In-use tracker. 0x01 = object is in use
 */
typedef enum
{
	HAL_OBJ_IDLE,
	HAL_OBJ_BUSY
} ObjectStatus;


/**
 * Return types. 0x01 = Pass
 */
typedef enum
{
	FAIL,
	PASS
} ReturnType;





#endif /*__G_HAL_DEF_H__*/