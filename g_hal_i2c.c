/**
 * ===================================================================
 *  File Name: g_hal_i2c.c
 *  Type     : C source file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.3
 * ===================================================================
 *  Description
 *		* Hardware abstraction layer for I2C communication.
 *		* The I2C is abstracted thru a G_HAL_I2C_Handle object,
 *		which the user should create in their main project.
 *		* The G_HAL_I2C_Handle handle object is designed to:
 *			(1) be locked to a single I2C object (as a poka-yoke
 *			 to avoid any unintentional I2C channel hopping);
 *			(2) encapsulate the user's transmission buffer;
 *			(3) hide initialization and state machine information
 *			through the I2C_Setup member; and
 *			(4) use virtual tables for functions for abstracting
 *			away the MCU drivers underneath.
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
 * Version/Date : v1.2 / 2026-Feb-08 / G.RUIZ
 * 		* Added weak callback functions for I2C interrupt states
 * 		* Changed capitalization for extern'd G_HAL functions
 * Version/Date : v1.3 / 2026-Feb-23 / G.RUIZ
 *		* Implemented sequential mode, both blocking and non-blocking 
 *		* Added DMA function pointers to G_HAL_I2C_Handle
 *		* Added I2C_Mode member to I2C_Setup
 * ===================================================================
 */


#include "g_hal_i2c.h"



/**
 * Select the hardware-level driver, according to MCU used:
 */
#if defined( STM32 )
	#include "stm32_i2c.h"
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

ReturnType g_hal_i2c_initialize( G_HAL_I2C_Handle * i2cHandle );
void g_hal_i2c_start( G_HAL_I2C_Handle * i2cHandle );
void g_hal_i2c_stop( G_HAL_I2C_Handle * i2cHandle );
void g_hal_i2c_send_dev_addr( G_HAL_I2C_Handle * i2cHandle );
void g_hal_i2c_send( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );
void g_hal_i2c_receive(  G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );
void g_hal_i2c_send_bytes( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer );
void g_hal_i2c_sequential( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer );
void g_hal_i2c_send_nb( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );
void g_hal_i2c_receive_nb( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );
void g_hal_i2c_sequential_nb( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer );
void g_hal_i2c_setup_dma_handles( G_HAL_I2C_Handle * i2cHandle, G_HAL_DMA_Handle * txDMA, G_HAL_DMA_Handle * rxDMA );
void g_hal_i2c_send_dma( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority );
void g_hal_i2c_receive_dma( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority );
ReturnType g_hal_i2c_irq_status( G_HAL_I2C_Handle * i2cHandle );


/**
 * @brief	Initialization function for the G_HAL_I2C_Handle object
 * @param	i2cHandle - pointer to the I2C handle
 * @param	channel - I2C register base address
 * @param	i2c_speed - I2C speed mode
 * @return	0x01 = Success; 0x00 = Failed
 *
 */
ReturnType G_HAL_InitializeI2CHandle( G_HAL_I2C_Handle * i2cHandle, I2C_Channel channel, I2C_Speed i2c_speed )
{
#if defined( STM32 )
	i2cHandle->start = &g_hal_i2c_start;
	i2cHandle->stop = &g_hal_i2c_stop;
	i2cHandle->send = &g_hal_i2c_send;
	i2cHandle->receive = &g_hal_i2c_receive;
	i2cHandle->send_bytes = &g_hal_i2c_send_bytes;
	i2cHandle->sequential = &g_hal_i2c_sequential;
	i2cHandle->send_nb = &g_hal_i2c_send_nb;
	i2cHandle->receive_nb = &g_hal_i2c_receive_nb;
	i2cHandle->check_irq = &g_hal_i2c_irq_status;
	i2cHandle->sequential_nb = &g_hal_i2c_sequential_nb;	
	i2cHandle->setup_dma_handles = &g_hal_i2c_setup_dma_handles;
	i2cHandle->send_dma = &g_hal_i2c_send_dma;
	i2cHandle->receive_dma = &g_hal_i2c_receive_dma;
#elif defined( SAMD21 )
	/// TODO
#elif defined( ESP32 )
	/// TODO
#else
	/* No MCU declared on pre-processor directives, lock the device */
	while(1);
#endif

	/* Default functions for I2C interrupt callbacks */
	i2cHandle->master_tx_done_callback = &G_HAL_I2C_Master_TX_Done_Callback;
	i2cHandle->master_rx_done_callback = &G_HAL_I2C_Master_RX_Done_Callback;
	i2cHandle->addr_callback = &G_HAL_I2C_Addr_Callback;
	i2cHandle->abort_callback = &G_HAL_I2C_Abort_Callback;
	i2cHandle->error_callback = &G_HAL_I2C_Error_Callback;

	i2cHandle->setup.channel = channel;
	i2cHandle->setup.i2c_speed = i2c_speed;

	i2cHandle->rxDMAHandle = NULL;
	i2cHandle->txDMAHandle = NULL;
	
	return g_hal_i2c_initialize( i2cHandle );
}


/**
 * @brief	Register a user's I2C callback function.
 * 			This will overwrite the weak pre-defined callbacks.
 * @param	i2cHandle G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	callbackID Callback ID as defined by G_HAL_I2C_Callback_ID
 * @param	callbackFunction Name of the function, with G_HAL_I2C_CallbackType data type
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_I2C_RegisterUserCallbackFn( G_HAL_I2C_Handle * i2cHandle, G_HAL_I2C_Callback_ID callbackID, G_HAL_I2C_CallbackType callbackFunction )
{
	if( callbackFunction == NULL )
		return FAIL;

	if( i2cHandle->setup.state == I2C_STATE_IDLE )
	{
		switch( callbackID )
		{
			case G_HAL_I2C_MASTER_TX_DONE_CB_ID:	i2cHandle->master_tx_done_callback	= callbackFunction; break;
			case G_HAL_I2C_MASTER_RX_DONE_CB_ID:	i2cHandle->master_rx_done_callback	= callbackFunction; break;
			case G_HAL_I2C_ADDRESS_CB_ID:			i2cHandle->addr_callback			= callbackFunction; break;
			case G_HAL_I2C_ABORT_CB_ID:				i2cHandle->abort_callback			= callbackFunction; break;
			case G_HAL_I2C_ERROR_CB_ID:				i2cHandle->error_callback			= callbackFunction; break;
			default: return FAIL;
		}

		return PASS;
	}
	else
		return FAIL;
}


/**
 * @brief	Assign statically-defined G_HAL_DMA_Handle/s to this I2C Handler.
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	txDMAObject	Pointer to a G_HAL_DMA_Handle object to be used as Transmit-DMA. Can be NULL.
 * @param	rxDMAObject	Pointer to a G_HAL_DMA_Handle object to be used as Receive-DMA. Can be NULL.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_I2C_Assign_DMA( G_HAL_I2C_Handle * i2cHandle, G_HAL_DMA_Handle * txDMAObject, G_HAL_DMA_Handle * rxDMAObject )
{
	if( i2cHandle == NULL )
		return FAIL;

	i2cHandle->txDMAHandle = txDMAObject;
	i2cHandle->rxDMAHandle = rxDMAObject;

	if( txDMAObject != NULL )
		i2cHandle->txDMAHandle->parent_handle = (void *)i2cHandle;
	
	if( rxDMAObject != NULL )
		i2cHandle->rxDMAHandle->parent_handle = (void *)i2cHandle;

	return PASS;
}

/**
 * ===================================================================
 * @brief	HAL functions - callbacks to encapsulate data handling
 * ===================================================================
 */

#if defined( STM32 )
	ReturnType g_hal_i2c_initialize( G_HAL_I2C_Handle * i2cHandle )
	{
		/* MCU_CLOCK_SPEED should be declared at CMakeLists.txt */
		return stm32_i2c_initialize( i2cHandle, ( MCU_CLOCK_SPEED / 1e6 ));
	}

	void g_hal_i2c_start( G_HAL_I2C_Handle * i2cHandle )
	{
		stm32_i2c_start( i2cHandle );
	}

	void g_hal_i2c_stop( G_HAL_I2C_Handle * i2cHandle )
	{
		stm32_i2c_stop( i2cHandle );
	}

	void g_hal_i2c_send( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->rxSize = 0U;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->restartMode = restartMode;
		stm32_i2c_send( i2cHandle );
	}

	void g_hal_i2c_receive( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer )
	{
		i2cHandle->rxSize = size;
		i2cHandle->txSize = 0U;
		i2cHandle->rxBuffer = rdBuffer;
		stm32_i2c_receive( i2cHandle );
	}

	void g_hal_i2c_send_bytes( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->rxSize = 0U;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->restartMode = I2C_RESTART_DISABLED;
		stm32_i2c_send_bytes( i2cHandle );
	}

	void g_hal_i2c_sequential( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer )
	{
		i2cHandle->txSize = txSize;
		i2cHandle->rxSize = rxSize;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->rxBuffer = rdBuffer;
		i2cHandle->restartMode = I2C_RESTART_ENABLED;
		stm32_i2c_sequential( i2cHandle );
	}

	void g_hal_i2c_send_nb( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->rxSize = 0U;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->restartMode = restartMode;
		stm32_i2c_send_nb( i2cHandle );
	}

	void g_hal_i2c_receive_nb( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer )
	{
		i2cHandle->rxSize = size;
		i2cHandle->txSize = 0U;
		i2cHandle->rxBuffer = rdBuffer;
		stm32_i2c_receive_nb( i2cHandle );
	}

	void g_hal_i2c_sequential_nb( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer )
	{
		i2cHandle->txSize = txSize;
		i2cHandle->rxSize = rxSize;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->rxBuffer = rdBuffer;
		i2cHandle->restartMode = I2C_RESTART_ENABLED;
		stm32_i2c_sequential_nb( i2cHandle );
	}
	
	void g_hal_i2c_setup_dma_handles( G_HAL_I2C_Handle * i2cHandle, G_HAL_DMA_Handle * txDMA, G_HAL_DMA_Handle * rxDMA )
	{
		i2cHandle->txDMAHandle = txDMA;
		i2cHandle->rxDMAHandle = rxDMA;
	}

	void g_hal_i2c_send_dma( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority )
	{
		i2cHandle->txSize = size;
		i2cHandle->rxSize = 0U;
		i2cHandle->txBuffer = data;
		stm32_i2c_begin_dma( i2cHandle, priority );
	}

	void g_hal_i2c_receive_dma( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority )
	{
		i2cHandle->rxSize = size;
		i2cHandle->txSize = 0U;
		i2cHandle->rxBuffer = data;
		stm32_i2c_begin_dma( i2cHandle, priority );
	}

	ReturnType g_hal_i2c_irq_status( G_HAL_I2C_Handle * i2cHandle )
	{
		return stm32_i2c_irq_status( i2cHandle );
	}

	void G_HAL_I2C_Event_IRQ( G_HAL_I2C_Handle * i2cHandle )
	{
		STM32_I2C_EventIRQ_FSM( i2cHandle );
	}

	void G_HAL_I2C_Error_IRQ( G_HAL_I2C_Handle * i2cHandle )
	{
		STM32_I2C_ErrorIRQ_FSM( i2cHandle );
	}

	ReturnType G_HAL_I2C_Enable_NVIC( G_HAL_I2C_Handle * i2cHandle, uint32_t event_priority, uint32_t error_priority )
	{
		stm32_i2c_disable_nvic( i2cHandle );
		stm32_i2c_set_nvic_priority( i2cHandle, event_priority, error_priority );
		return stm32_i2c_enable_nvic( i2cHandle );
	}

	void G_HAL_I2C_Disable_NVIC( G_HAL_I2C_Handle * i2cHandle )
	{
		stm32_i2c_disable_nvic( i2cHandle );
	}


#elif defined( SAMD21 )
	/// TODO:

#elif defined( ESP32 )
	/// TODO:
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
 * @brief	Callback function for I2C Master transmit completion.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
__attribute__(( weak )) void G_HAL_I2C_Master_TX_Done_Callback( G_HAL_I2C_Handle * i2c )
{
	(void)i2c;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for I2C Master receive completion.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
__attribute__(( weak )) void G_HAL_I2C_Master_RX_Done_Callback( G_HAL_I2C_Handle * i2c )
{
	(void)i2c;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for I2C address sent completion.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
__attribute__(( weak )) void G_HAL_I2C_Addr_Callback( G_HAL_I2C_Handle * i2c )
{
	(void)i2c;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for I2C abort.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
__attribute__(( weak )) void G_HAL_I2C_Abort_Callback( G_HAL_I2C_Handle * i2c )
{
	(void)i2c;	/// This prevents an "unused function" GCC warning
}


/**
 * @brief	Callback function for I2C error.
 * 			The user can create an implementation of this in their driver level code.
 * 			The user must NOT edit this weak function implementation!
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
__attribute__(( weak )) void G_HAL_I2C_Error_Callback( G_HAL_I2C_Handle * i2c )
{
	(void)i2c;	/// This prevents an "unused function" GCC warning
}