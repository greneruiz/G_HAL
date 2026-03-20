/**
 * ===================================================================
 *  File Name: g_hal_def.h
 *  Type     : C header file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.3
 * ===================================================================
 *  Description
 *		* Definitions file for my custom HAL
 *		* Each MCU-specific driver should be dependent on this header;
 *		the hardware-level header files should always #include this.
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
 *	Version/Date : v1.1 / 2026-Feb-12 / G.RUIZ
 *		* Added NULL definition
 *		* Added G_HAL_HandleType typedef
 *	Version/Date : v1.2 / 2026-Feb-24 / G.RUIZ
 *		* Added G_HAL_InterruptPriority type enumeration
 *	Version/Date : v1.3 / 2026-Mar-14 / G.RUIZ
 *		* Added NVIC priority list
 * ===================================================================
 */


#ifndef __G_HAL_DEF_H__
#define __G_HAL_DEF_H__

#include <stdint.h>


#ifndef NULL
	#ifdef __cplusplus
		#define NULL	( 0	)
	#else
		#define NULL	( (void*) 0	)
	#endif
#endif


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


/**
 * Priority definitions (general-purpose).
 * If using for interrupts: For MCU's, lower number = higher priority
 * If using for FreeRTOS: lower number = lower priority
 */
 typedef enum
{
	G_HAL_PRIORITY_LOW,
	G_HAL_PRIORITY_MEDIUM,
	G_HAL_PRIORITY_HIGH,
	G_HAL_PRIORITY_VERY_HIGH
} G_HAL_Priority;


/**
 * TypeDef for all available G_HAL Handlers
 */
typedef enum
{
	G_HAL_I2C,
	G_HAL_SPI,
	G_HAL_USART,
	G_HAL_IWDG,
	G_HAL_SDIO,
	G_HAL_ADC
} G_HAL_HandleType;


/**
 * ===================================================================
 * @brief	NVIC definitions
 * ===================================================================
 */

#define G_HAL_CONST_NVIC_PRIORITY_I2C_EVENT 1
#define G_HAL_CONST_NVIC_PRIORITY_I2C_ERROR 1
#define G_HAL_CONST_NVIC_PRIORITY_DMA_EVENT G_HAL_CONST_NVIC_PRIORITY_I2C_EVENT + 1



#endif /*__G_HAL_DEF_H__*/