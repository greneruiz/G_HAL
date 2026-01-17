/**
 * ===================================================================
 *  File Name: g_hal_i2c.h
 *  Type     : C header file
 *  Purpose  : Hardware Abstraction Layer
 *  Version  : 1.1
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
 *  Version/Date : v1.1 / 2025-Dec-31 / G.RUIZ
 * 		* Happy new year!!
 * 		* Added function pointers for non-blocking functions 
 * ===================================================================
 */



#ifndef __G_HAL_I2C_H__
#define __G_HAL_I2C_H__


#include <stdint.h>


/* Header file containing the necessary enums and structures */
#include "g_hal_def.h"



/**
 * I2C standard speed modes
 */
typedef enum
{
	I2C_SM_100KHZ,
	I2C_FM_400KHZ,
	I2C_FMP_1MHZ
} I2C_Speed;


/**
 * I2C write/read bit
 */
typedef enum
{
	I2C_WRITE,
	I2C_READ
} I2C_RD_WRn_Bit;


/**
 * I2C channels
 */
typedef enum
{
	I2C_NONE,
	I2C_CH1,
	I2C_CH2,
	I2C_CH3
} I2C_Channel;


typedef enum
{
	I2C_STATE_OFF,
	I2C_STATE_IDLE,
	I2C_STATE_TX_BUSY,
	I2C_STATE_RX_BUSY,
	I2C_STATE_ERROR
} I2C_State;


typedef enum
{
	I2C_RESTART_DISABLED,
	I2C_RESTART_ENABLED
} I2C_EnableRestart;


/**
 * @brief	I2C object data structure, used by G_HAL_I2C_Handle for encapsulation
 * 
 */
typedef struct I2C_Setup I2C_Setup;
struct I2C_Setup
{
	I2C_Channel channel;										/* I2C register base address */
	I2C_Speed i2c_speed;										/* I2C speed mode */
	volatile I2C_State state;									/* This object's current state, used for non-blocking functions */
	volatile uint16_t xCounter;									/* Byte transmission counter */
};


/**
 * @brief	I2C Handle definition. The user must create an instance of this object.
 * 
 */
typedef struct G_HAL_I2C_Handle G_HAL_I2C_Handle;				/* Forward type definition */
struct G_HAL_I2C_Handle
{
	I2C_Setup setup;											/* I2C object as defined in g_hal_def.h */

	uint8_t * txBuffer;											/* Pointer to byte array for transmission. */
	volatile uint8_t * rxBuffer;								/* Pointer to byte array for reception. */
	uint16_t txSize;											/* Number of bytes to transmit */
	uint16_t rxSize;											/* Number of bytes to receive */
	uint8_t tgtDevAddr;											/* Target device address */
	I2C_EnableRestart restartMode;								/* If 0x00 = perform Stop sequence after transmission */

	void ( * start )( G_HAL_I2C_Handle * i2cHandle );			/* I2C start sequence */
	void ( * stop )( G_HAL_I2C_Handle * i2cHandle );			/* I2C stop sequence */

	/* Writes to the target device, blocking */
	void ( * send )( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );
	
	/* Reads from the target device, blocking */
	void ( * receive )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );

	/* Sends a byte array, no start/addr/stop sequence */
	void ( * send_bytes )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer );		
	
	/* Writes to the target device, non-blocking */
	void ( * send_nb )( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );

	/* Reads from the target device, non-blocking */
	void ( * receive_nb )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );

	/* Checks for the current I2C IRQ state */
	ReturnType ( * check_irq )( G_HAL_I2C_Handle * i2cHandle );
};


/**
 * @brief	Initialization function for the G_HAL_I2C_Object
 * @param	i2cHandle - pointer to the I2C handle
 * @param	channel - I2C register base address
 * @param	i2c_speed - I2C speed mode
 * @return	0x01 = Success; 0x00 = Failed
 *
 */
extern ReturnType G_HAL_InitializeI2CHandle( G_HAL_I2C_Handle * i2cHandle, I2C_Channel channel, I2C_Speed i2c_speed );


/**
 * @brief	Enables the Cortex-M Nested Vector Interrupt Control (NVIC) for I2C events & errors
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
extern ReturnType g_hal_i2c_enable_nvic( G_HAL_I2C_Handle * i2cHandle );


/**
 * @brief	Sets the Cortex-M Nested Vector Interrupt Control (NVIC) priorities for I2C events.
 * 			Non-zero value for the interrupt priority (0 = highest priority, 15 = lowest priority).
 * @param	i2cHandle G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	event_priority event interrupt priority (0-15)
 * @param	error_priority error interrupt priority (0-15)
 * 
 */
extern void g_hal_i2c_set_nvic_priority( G_HAL_I2C_Handle * i2cHandle, uint32_t event_priority, uint32_t error_priority );


/**
 * @brief	Disables the Cortex Nested Vector Interrupt Control (NVIC) for I2C events & errors
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
extern void g_hal_i2c_disable_nvic( G_HAL_I2C_Handle * i2cHandle );



/**
 * @brief	Function declarations for I2C Event IRQ's
 * 
 */
extern void g_hal_i2c_event_irq( G_HAL_I2C_Handle * i2cHandle );
extern void g_hal_i2c_error_irq( G_HAL_I2C_Handle * i2cHandle );


/**
 * @attention	These macros must be called whenever non-blocking
 * 				(interrupt-based) functions are used.
 * 
 */
#if defined( STM32 )
	#define STM32_I2C_EVENT_IRQ( handle )					\
		void __attribute__((used)) I2C1_EV_Handler( void )	\
		{													\
			g_hal_i2c_event_irq( &handle );					\
		}													\
		void __attribute__((used)) I2C2_EV_Handler( void )	\
		{													\
			g_hal_i2c_event_irq( &handle );					\
		}													\
		void __attribute__((used)) I2C3_EV_Handler( void )	\
		{													\
			g_hal_i2c_event_irq( &handle );					\
		}
		
	#define STM32_I2C_ERROR_IRQ( handle )					\
		void __attribute__((used)) I2C1_ER_Handler( void )	\
		{													\
			g_hal_i2c_error_irq( &handle );					\
		}													\
		void __attribute__((used)) I2C2_ER_Handler( void )	\
		{													\
			g_hal_i2c_error_irq( &handle );					\
		}													\
		void __attribute__((used)) I2C3_ER_Handler( void )	\
		{													\
			g_hal_i2c_error_irq( &handle );					\
		}
//#elif defined( SAMD21 )
//	/// TODO
//#elif defined( ESP32 )
//	/// TODO
//#else
//	/* No MCU declared on pre-processor directives, lock the device */
#endif




#endif /*__G_HAL_I2C_H__*/