/**
 * ===================================================================
 *  File Name: g_hal_i2c.h
 *  Type     : C header file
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
 * Version/Date : v1.2 / 2026-Feb-08 / G.RUIZ
 * 		* Added weak callback functions for I2C interrupt states
 * 		* Changed capitalization for extern'd G_HAL functions
 * Version/Date : v1.3 / 2026-Feb-23 / G.RUIZ
 *		* Implemented sequential mode, both blocking and non-blocking 
 *		* Renamed I2C_RD_WRn_Bit to I2C_RD_WRn
 *		* Added type I2C_Mode (Master, Slave)
 *		* Added DMA function pointers to G_HAL_I2C_Handle
 *		* Added I2C_Mode member to I2C_Setup
 *		* Replaced STM32_I2C_EVENT_IRQ() with 
 			G_HAL_DEFINE_I2C_EVENT_IRQ()
 *		* Replaced STM32_I2C_ERROR_IRQ() with
			G_HAL_DEFINE_I2C_ERROR_IRQ()
		* Added section headers
 * ===================================================================
 */



#ifndef __G_HAL_I2C_H__
#define __G_HAL_I2C_H__


#include <stdint.h>


/* Header file containing the necessary enums and structures */
#include "g_hal_def.h"
#include "g_hal_dma.h"



/**
 * ===================================================================
 * @brief	Type enumerations
 * ===================================================================
 */

typedef enum
{
	I2C_SM_100KHZ,
	I2C_FM_400KHZ,
	I2C_FMP_1MHZ
} I2C_Speed;


typedef enum
{
	I2C_WRITE,
	I2C_READ
} I2C_RD_WRn_Type;


typedef enum
{
	I2C_MODE_MASTER,
	I2C_MODE_SLAVE
} I2C_Mode;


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
 * ===================================================================
 * @brief	Object declarations
 * ===================================================================
 */

/**
 * @brief	I2C object data structure, used by G_HAL_I2C_Handle for encapsulation
 * 
 */
typedef struct I2C_Setup I2C_Setup;
struct I2C_Setup
{
	I2C_Mode mode;												/* Master or slave mode */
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

	volatile uint8_t * txBuffer;								/* Pointer to byte array for transmission. */
	volatile uint8_t * rxBuffer;								/* Pointer to byte array for reception. */
	uint16_t txSize;											/* Number of bytes to transmit */
	uint16_t rxSize;											/* Number of bytes to receive */
	uint8_t tgtDevAddr;											/* Target device address */
	I2C_EnableRestart restartMode;								/* If 0x00 = perform Stop sequence after transmission */

	G_HAL_DMA_Handle * txDMAHandle;								/* DMA handle for transmission. Must be initialized by calling G_HAL_InitializeDMAHandle(). */
	G_HAL_DMA_Handle * rxDMAHandle;								/* DMA handle for reception. Must be initialized by calling G_HAL_InitializeDMAHandle(). */

	/* I2C start sequence */
	void ( * start )( G_HAL_I2C_Handle * i2cHandle );			

	/* I2C stop sequence */
	void ( * stop )( G_HAL_I2C_Handle * i2cHandle );			

	/* Writes to the target device, blocking */
	void ( * send )( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );
	
	/* Reads from the target device, blocking */
	void ( * receive )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );

	/* Sends a byte array, no start/addr/stop sequence */
	void ( * send_bytes )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * wrBuffer );		

	/* Complete send and receive sequence, blocking */
	void ( * sequential )( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer );

	/* Writes to the target device, non-blocking */
	void ( * send_nb )( G_HAL_I2C_Handle * i2cHandle, I2C_EnableRestart restartMode, uint16_t size, uint8_t * wrBuffer );

	/* Reads from the target device, non-blocking */
	void ( * receive_nb )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * rdBuffer );

	/* Complete send and receive sequence, non-blocking */
	void ( * sequential_nb )( G_HAL_I2C_Handle * i2cHandle, uint16_t txSize, uint8_t * wrBuffer, uint16_t rxSize, uint8_t * rdBuffer );

	/* Set up the G_HAL_DMA_Handles */
	void ( * setup_dma_handles )( G_HAL_I2C_Handle * i2cHandle, G_HAL_DMA_Handle * txDMA, G_HAL_DMA_Handle * rxDMA );

	/* Begins a non-blocking I2C write using DMA */
	void ( * send_dma )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority );

	/* Begins a non-blocking I2C read using DMA */
	void ( * receive_dma )( G_HAL_I2C_Handle * i2cHandle, uint16_t size, uint8_t * data, uint8_t priority );

	/* Callback function for I2C Master transmit completion */
	void ( * master_tx_done_callback )( G_HAL_I2C_Handle * i2cHandle );

	/* Callback function for I2C Master receive completion */
	void ( * master_rx_done_callback )( G_HAL_I2C_Handle * i2cHandle );

	/* Callback function for I2C address sent completion */
	void ( * addr_callback )( G_HAL_I2C_Handle * i2cHandle );

	/* Callback function for I2C abort */
	void ( * abort_callback )( G_HAL_I2C_Handle * i2cHandle );

	/* Callback function for I2C error */
	void ( * error_callback )( G_HAL_I2C_Handle * i2cHandle );

	/* Checks for the current I2C IRQ state */
	ReturnType ( * check_irq )( G_HAL_I2C_Handle * i2cHandle );
};



/**
 * ===================================================================
 * @brief	Factory function
 * ===================================================================
 */

/**
 * @brief	Initialization function for the G_HAL_I2C_Object
 * @param	i2cHandle - pointer to the I2C handle
 * @param	channel - I2C register base address
 * @param	i2c_speed - I2C speed mode
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 *
 */
ReturnType G_HAL_InitializeI2CHandle( G_HAL_I2C_Handle * i2cHandle, I2C_Channel channel, I2C_Speed i2c_speed );



/**
 * ===================================================================
 * @brief	NVIC-related functions
 * ===================================================================
 */

/**
 * @brief	Enables the Cortex-M Nested Vector Interrupt Control (NVIC) for I2C events & errors
 *			This disables the I2C NVIC, sets the priorities, then enables the NVIC.
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	event_priority event interrupt priority (0-15)
 * @param	error_priority error interrupt priority (0-15)
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_I2C_Enable_NVIC( G_HAL_I2C_Handle * i2cHandle, uint32_t event_priority, uint32_t error_priority );


/**
 * @brief	Disables the Cortex Nested Vector Interrupt Control (NVIC) for I2C events & errors
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
void G_HAL_I2C_Disable_NVIC( G_HAL_I2C_Handle * i2cHandle );



/**
 * ===================================================================
 * @brief	Interrupt functions
 * ===================================================================
 */

/**
 * @brief	Function declarations for I2C Event IRQ's
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
void G_HAL_I2C_Event_IRQ( G_HAL_I2C_Handle * i2cHandle );
void G_HAL_I2C_Error_IRQ( G_HAL_I2C_Handle * i2cHandle );


/**
 * @attention	These macros must be called whenever non-blocking
 * 				(interrupt-based) functions are used.
 * 
 */
#if defined( STM32 )
	#define G_HAL_DEFINE_I2C_EVENT_IRQ( handle )			\
		void __attribute__((used)) I2C1_EV_Handler( void )	\
		{													\
			G_HAL_I2C_Event_IRQ( &handle );					\
		}													\
		void __attribute__((used)) I2C2_EV_Handler( void )	\
		{													\
			G_HAL_I2C_Event_IRQ( &handle );					\
		}													\
		void __attribute__((used)) I2C3_EV_Handler( void )	\
		{													\
			G_HAL_I2C_Event_IRQ( &handle );					\
		}
		
	#define G_HAL_DEFINE_I2C_ERROR_IRQ( handle )			\
		void __attribute__((used)) I2C1_ER_Handler( void )	\
		{													\
			G_HAL_I2C_Error_IRQ( &handle );					\
		}													\
		void __attribute__((used)) I2C2_ER_Handler( void )	\
		{													\
			G_HAL_I2C_Error_IRQ( &handle );					\
		}													\
		void __attribute__((used)) I2C3_ER_Handler( void )	\
		{													\
			G_HAL_I2C_Error_IRQ( &handle );					\
		}
//#elif defined( SAMD21 )
//	/// TODO
//#elif defined( ESP32 )
//	/// TODO
//#else
//	/* No MCU declared on pre-processor directives, lock the device */
#endif


/**
 * ===================================================================
 * @brief	Interrupt callback functions
 * ===================================================================
 */

/**
 * @brief	I2C Callback ID's
 * 
 */
typedef enum
{
	G_HAL_I2C_MASTER_TX_DONE_CB_ID = 0x00,
	G_HAL_I2C_MASTER_RX_DONE_CB_ID = 0x01,
	G_HAL_I2C_ADDRESS_CB_ID = 0x02,
	G_HAL_I2C_ABORT_CB_ID = 0x03,
	G_HAL_I2C_ERROR_CB_ID = 0x04
} G_HAL_I2C_Callback_ID;


/**
 * @brief	I2C callback pointer definition
 * 
 */
typedef void ( * G_HAL_I2C_CallbackType )( G_HAL_I2C_Handle * i2c );


/**
 * @brief	Register a user's I2C interrupt callback function.
 * 			This will overwrite the weak pre-defined interrupt callbacks.
 * @param	i2cHandle G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	callbackID Callback ID as defined by G_HAL_I2C_Callback_ID
 * @param	callbackFunction Name of the function, with G_HAL_I2C_CallbackType data type
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_I2C_RegisterUserCallbackFn( G_HAL_I2C_Handle * i2cHandle, G_HAL_I2C_Callback_ID callbackID, G_HAL_I2C_CallbackType callbackFunction );


/**
 * @brief	Default callback functions for non-blocking, interrupt-based I2C.
 * 			The user can create an implementation of this in their driver level code,
 * 			as an alternative to using G_HAL_I2C_RegisterUserCallbackFn.
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * 
 */
void G_HAL_I2C_Master_TX_Done_Callback( G_HAL_I2C_Handle * i2c );
void G_HAL_I2C_Master_RX_Done_Callback( G_HAL_I2C_Handle * i2c );
void G_HAL_I2C_Addr_Callback( G_HAL_I2C_Handle * i2c );
void G_HAL_I2C_Abort_Callback( G_HAL_I2C_Handle * i2c );
void G_HAL_I2C_Error_Callback( G_HAL_I2C_Handle * i2c );


/**
 * ===================================================================
 * @brief	DMA functions
 * ===================================================================
 */

/**
 * @brief	Assign statically-defined G_HAL_DMA_Handle/s to this I2C Handler.
 * @param	i2cHandle	G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @param	txDMAObject	Pointer to a G_HAL_DMA_Handle object to be used as Transmit-DMA. Can be NULL.
 * @param	rxDMAObject	Pointer to a G_HAL_DMA_Handle object to be used as Receive-DMA. Can be NULL.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_I2C_Assign_DMA( G_HAL_I2C_Handle * i2cHandle, G_HAL_DMA_Handle * txDMAObject, G_HAL_DMA_Handle * rxDMAObject );




#endif /*__G_HAL_I2C_H__*/