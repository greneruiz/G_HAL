/**
 * ===================================================================
 *  File Name: g_hal_dma.c
 *  Type     : C source file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.0
 * ===================================================================
 *  Description
 * 		* Hardware abstraction layer for DMA.
 * 		* The DMA object is abstracted thru a G_HAL_DMA_Handle object,
 * 		which the user should create in their main project.
 * 		* The G_HAL_DMA_Handle object is designed to:
 * 			(1) be locked to a single DMA object
 * 			(2) be locked to a single direction (transmit/receive)
 * 			(3) be provided a correct channel (depending on the MCU)
 * 			(4) hide initialization and state machine information
 * 			through the DMA_Setup member
 * 			(5) use virtual tables for functions, abstracting away
 * 			the MCU drivers underneath.
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
 *	Version/Date : v1.1 / 2026-Feb-24 / G.RUIZ
 *		* At g_hal_dma_start(): changed source and destination
 *			arguments into uint32_t pointers
 * ===================================================================
 */


#include "g_hal_dma.h"



/**
 * Select the hardware-level driver, according to MCU used:
 */
#if defined( STM32 )
	#include "stm32_dma.h"
#elif defined( SAMD21 )
	/// TODO
#elif defined( ESP32 )
	/// TODO
#else
	/* No MCU declared on pre-processor directives, lock the device */
	//while(1);
#endif


/**
 * ===================================================================
 * @brief	Function declarations
 * ===================================================================
 */

ReturnType g_hal_dma_initialize( G_HAL_DMA_Handle * dmaHandle, uint8_t dmaIndex );
ReturnType g_hal_dma_start( G_HAL_DMA_Handle * dmaHandle, uintptr_t sourceAddr, uintptr_t destinationAddr, uintptr_t bufferAddr, uint32_t length );
ReturnType g_hal_dma_irq_status( G_HAL_DMA_Handle * dmaHandle );
void g_hal_dma_disarm( G_HAL_DMA_Handle * dmaHandle );


/**
 * @brief	Initialization function for the G_HAL_DMA_Handle object.
 * 			Some settings do not apply to certain MCU's, always refer to the datasheet.
 * @param	dmaHandle	Pointer to the G_HAL_DMA_Handle
 * @param	dmaIndex	DMA channel index, depending on the MCU.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_InitializeDMAHandle( G_HAL_DMA_Handle * dmaHandle, uint8_t dmaIndex )
{
	/* Set the function pointers */
	dmaHandle->start = &g_hal_dma_start;
	dmaHandle->check_state = &g_hal_dma_irq_status;
	dmaHandle->disarm = &g_hal_dma_disarm;
	
	/* Default functions for DMA interrupt callbacks */
	dmaHandle->transfer_done_callback = &G_HAL_DMA_Transfer_Done_Callback;
//	dmaHandle->tx_half_done_callback = &G_HAL_DMA_TX_Half_Done_Callback;
//	dmaHandle->abort_callback = &G_HAL_DMA_Abort_Callback;
	dmaHandle->error_callback = &G_HAL_DMA_Error_Callback;

	return g_hal_dma_initialize( dmaHandle, dmaIndex );
}



/**
 * ===================================================================
 * @brief	HAL functions - callbacks to encapsulate data handling
 * ===================================================================
 */

#if defined( STM32 )
	ReturnType g_hal_dma_initialize( G_HAL_DMA_Handle * dmaHandle, uint8_t dmaIndex )
	{
		return stm32_dma_initialize( dmaHandle, dmaIndex );
	}

	ReturnType g_hal_dma_start( G_HAL_DMA_Handle * dmaHandle, uintptr_t sourceAddr, uintptr_t destinationAddr,  uintptr_t bufferAddr, uint32_t length )
	{
		return stm32_start_dma_transaction( dmaHandle, sourceAddr, destinationAddr, bufferAddr, length );
	}

	ReturnType g_hal_dma_irq_status( G_HAL_DMA_Handle * dmaHandle )
	{
		return stm32_dma_irq_status( dmaHandle );
	}

	void G_HAL_DMA_Event_IRQ( G_HAL_DMA_Handle * dmaHandle )
	{
		STM32_DMA_EventIRQ_FSM( dmaHandle );
	}

	ReturnType G_HAL_DMA_Enable_NVIC( G_HAL_DMA_Handle * dmaHandle, uint32_t event_priority )
	{
		return stm32_dma_enable_nvic( dmaHandle, event_priority );
	}

	void G_HAL_DMA_Disable_NVIC( G_HAL_DMA_Handle * dmaHandle )
	{
		stm32_dma_disable_nvic( dmaHandle );
	}

	void g_hal_dma_disarm( G_HAL_DMA_Handle * dmaHandle )
	{
		stm32_dma_disarm( dmaHandle );
	}

#elif defined( SAMD21 )

#elif defined( ESP32 )
	/// TO-DO
#else
	/* No MCU declared on pre-processor directives, lock the device */
	while(1);
#endif


/**
 * ===================================================================
 * @brief	HAL functions - I2C interrupt callbacks
 * ===================================================================
 */


/**
 * @brief	Register a user's DMA interrupt callback function.
 * 			This will overwrite the weak pre-defined interrupt callbacks.
 * @param	dmaHandle G_HAL_DMA_Handle defined in g_hal_dma.h
 * @param	callbackID Callback ID as defined by G_HAL_DMA_Callback_ID
 * @param	callbackFunction Name of the function, with G_HAL_DMA_CallbackType data type
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_DMA_RegisterUserCallbackFn( G_HAL_DMA_Handle * dmaHandle, G_HAL_DMA_Callback_ID callbackID, G_HAL_DMA_CallbackType callbackFunction )
{
	if( callbackFunction == NULL )
		return FAIL;

	if( dmaHandle->setup.state == DMA_STATE_IDLE )
	{
		switch( callbackID )
		{
			case G_HAL_DMA_TRANSFER_DONE:		dmaHandle->transfer_done_callback			= callbackFunction; break;
//			case G_HAL_DMA_TX_HALF_DONE_CB_ID:	dmaHandle->tx_half_done_callback	= callbackFunction; break;
//			case G_HAL_DMA_ABORT_CB_ID:			dmaHandle->abort_callback			= callbackFunction; break;
			case G_HAL_DMA_ERROR_CB_ID:			dmaHandle->error_callback			= callbackFunction; break;
			default: return FAIL;
		}
	
		return PASS;
	}
	else
		return FAIL;
}

/**
 * @brief	Callback function for DMA transmit completion.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	dma G_HAL_DMA_Handle defined in g_hal_dma.h
 * 
 */
__attribute__(( weak ))  void G_HAL_DMA_Transfer_Done_Callback( G_HAL_DMA_Handle * dma )
{
	(void)dma;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for DMA half-transmit completion.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	dma G_HAL_DMA_Handle defined in g_hal_dma.h
 * 
 */
__attribute__(( weak ))  void G_HAL_DMA_TX_Half_Done_Callback( G_HAL_DMA_Handle * dma )
{
	(void)dma;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for DMA abort.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	dma G_HAL_DMA_Handle defined in g_hal_dma.h
 * 
 */
__attribute__(( weak ))  void G_HAL_DMA_Abort_Callback( G_HAL_DMA_Handle * dma )
{
	(void)dma;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for DMA errors.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	dma G_HAL_DMA_Handle defined in g_hal_dma.h
 * 
 */
__attribute__(( weak ))  void G_HAL_DMA_Error_Callback( G_HAL_DMA_Handle * dma )
{
	(void)dma;	/// This prevents an "unused function" GCC warning
}