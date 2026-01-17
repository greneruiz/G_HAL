/**
 * ===================================================================
 *  File Name: g_hal_i2c.c
 *  Type     : C source file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.0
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
 *			through the I2C_Object member; and
 *			(4) use virtual tables for functions for abstracting
 *			away the MCU drivers underneath.
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Dec-20 / G.RUIZ
 * 		* Initial release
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
	while(1);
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
void g_hal_i2c_send_nb( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );
void g_hal_i2c_receive_nb( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );
ReturnType g_hal_i2c_irq_status( G_HAL_I2C_Handle * i2cHandle );


/**
 * @brief	Initialization function for the G_HAL_I2C_Object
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
	i2cHandle->send_nb = &g_hal_i2c_send_nb;
	i2cHandle->receive_nb = &g_hal_i2c_receive_nb;
	i2cHandle->check_irq = &g_hal_i2c_irq_status;
#elif defined( SAMD21 )
	/// TODO
#elif defined( ESP32 )
	/// TODO
#else
	/* No MCU declared on pre-processor directives, lock the device */
	while(1);
#endif

	i2cHandle->setup.channel = channel;
	i2cHandle->setup.i2c_speed = i2c_speed;
	
	return g_hal_i2c_initialize( i2cHandle );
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
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->restartMode = restartMode;
		stm32_i2c_send( i2cHandle );
	}

	void g_hal_i2c_receive( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer )
	{
		i2cHandle->rxSize = size;
		i2cHandle->rxBuffer = rdBuffer;
		stm32_i2c_receive( i2cHandle );
	}

	void g_hal_i2c_send_bytes( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->txBuffer = wrBuffer;
		i2cHandle->restartMode = I2C_RESTART_DISABLED;
		stm32_i2c_send_bytes( i2cHandle );
	}

	void g_hal_i2c_send_nb( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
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

	ReturnType g_hal_i2c_irq_status( G_HAL_I2C_Handle * i2cHandle )
	{
		return stm32_i2c_irq_status( i2cHandle );
	}

	void g_hal_i2c_event_irq( G_HAL_I2C_Handle * i2cHandle )
	{
		STM32_I2C_EventIRQ_FSM( i2cHandle );
	}

	void g_hal_i2c_error_irq( G_HAL_I2C_Handle * i2cHandle )
	{
		STM32_I2C_ErrorIRQ_FSM( i2cHandle );
	}

	ReturnType g_hal_i2c_enable_nvic( G_HAL_I2C_Handle * i2cHandle )
	{
		return stm32_i2c_enable_nvic( i2cHandle );
	}

	void g_hal_i2c_set_nvic_priority( G_HAL_I2C_Handle * i2cHandle, uint32_t event_priority, uint32_t error_priority )
	{
		stm32_i2c_set_nvic_priority( i2cHandle, event_priority, error_priority );
	}

	void g_hal_i2c_disable_nvic( G_HAL_I2C_Handle * i2cHandle )
	{
		stm32_i2c_disable_nvic( i2cHandle );
	}

#elif defined( SAMD21 )
	/// TO-DO
	ReturnType g_hal_i2c_initialize( G_HAL_I2C_Handle * i2cHandle )
	{
		/* MCU_CLOCK_SPEED should be declared at CMakeLists.txt */
		return samd21_i2c_initialize( &i2cHandle, ( MCU_CLOCK_SPEED / 1e6 ));
	}

	void g_hal_i2c_start( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: start function here
	}

	void g_hal_i2c_stop( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: stop function here
	}

	void g_hal_i2c_send( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->txBuffer = &wrBuffer;
		/// TODO: send function here
	}

	void g_hal_i2c_receive( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer )
	{
		i2cHandle->rxSize = size;
		i2cHandle->rxBuffer = &rdBuffer;
		/// TODO: receive function here
	}

	void g_hal_i2c_send_bytes( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer )
	{
		i2cHandle->txSize = size;
		i2cHandle->txBuffer = &wrBuffer;
		/// TODO: send byte function here
	}

	ReturnType stm32_i2c_irq_status( G_HAL_I2C_Handle * i2c )
	{
		/// TODO: send byte function here
	}

	void g_hal_i2c_event_irq( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: send byte function here
	}

	void g_hal_i2c_error_irq( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: send byte function here
	}

	ReturnType g_hal_i2c_enable_nvic( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: send byte function here
	}

	void g_hal_i2c_set_nvic_priority( G_HAL_I2C_Handle * i2cHandle, uint32_t event_priority, uint32_t error_priority )
	{
		/// TODO: send byte function here
	}

	void g_hal_i2c_disable_nvic( G_HAL_I2C_Handle * i2cHandle )
	{
		/// TODO: send byte function here
	}


#elif defined( ESP32 )
	/// TO-DO
#else
	/* No MCU declared on pre-processor directives, lock the device */
	while(1);
#endif

