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
 * ===================================================================
 */



#ifndef __G_HAL_DMA_H__
#define __G_HAL_DMA_H__


#include <stdint.h>


/* Header file containing the necessary enums and structures */
#include "g_hal_def.h"



/**
 * ===================================================================
 * @brief	Type enumerations
 * ===================================================================
 */

typedef enum
{
	DMA_TRANSMIT,
	DMA_RECEIVE
} DMA_Direction;


typedef enum
{
	DMA_PER_TO_MEM,
	DMA_MEM_TO_PER,
	DMA_MEM_TO_MEM,
	DMA_PER_TO_PER		/// Not applicable for STM32 devices
} DMA_TransferDirection;


typedef enum
{
	DMA_ADDR_MANUAL,
	DMA_ADDR_AUTO_INC
} DMA_AddressingMode;


typedef enum
{
	DMA_STATE_OFF,
	DMA_STATE_IDLE,
	DMA_STATE_BUSY,
	DMA_STATE_ERROR
} DMA_State;


typedef enum
{
	DMA_SINGLE_BUFFER,
	DMA_DOUBLE_BUFFER
} DMA_BufferMode;


typedef enum
{
	DMA_CIRCULAR_MODE_OFF,
	DMA_CIRCULAR_MODE_ON
} DMA_CircularMode;


typedef enum
{
	FLOW_CONTROL_DMA,
	FLOW_CONTROL_PERIPHERAL
} DMA_FlowControllerSelect;




/**
 * ===================================================================
 * @brief	Object declarations
 * ===================================================================
 */

/**
 * @brief	DMA object data structure, used by G_HAL_DMA_Handle for encapsulation
 * 			For simplicity, only supports byte transfer modes, and single burst transfers
 * 
 */
typedef struct DMA_Setup DMA_Setup;
struct DMA_Setup
{
	/* Helper pointers/indices */
	void * stream;								/* Address to the DMA stream, provided in the device header file */			
	uint8_t channel;							/* DMA channel */

	/* Setup */
	DMA_BufferMode bufferMode;
	uint8_t priority;
	DMA_AddressingMode memory_autoinc;
	DMA_AddressingMode periph_autoinc;
	DMA_CircularMode circularMode;
	DMA_TransferDirection transferDirection;
	DMA_FlowControllerSelect flowController;
	
	volatile DMA_State state;
};


/**
 * @brief	DMA Handle definition. The user must create an instance of this object.
 * 
 */
typedef struct G_HAL_DMA_Handle G_HAL_DMA_Handle;
struct G_HAL_DMA_Handle
{
	DMA_Setup setup;
	uint8_t buffer_select;	/// For double buffer mode (STM32 only)

	/* Pointer to the G_HAL Parent handle object */
	void * parent_handle;

	ReturnType ( * start )( G_HAL_DMA_Handle * dmaHandle, uintptr_t sourceAddr, uintptr_t destinationAddr,  uintptr_t bufferAddr, uint32_t length );
	void ( * abort )( G_HAL_DMA_Handle * dmaHandle );	/// TODO:
	ReturnType ( * check_state )( G_HAL_DMA_Handle * dmaHandle );
	void ( * disarm )( G_HAL_DMA_Handle * dmaHandle );

	/* DMA Interrupt Callbacks */
	void( * transfer_done_callback )( G_HAL_DMA_Handle * dmaHandle );
//	void( * abort_callback )( G_HAL_DMA_Handle * dmaHandle );
	void( * error_callback )( G_HAL_DMA_Handle * dmaHandle );
};



/**
 * ===================================================================
 * @brief	Factory function
 * ===================================================================
 */

/**
 * @brief	Initialization function for the G_HAL_DMA_Handle object.
 * 			Some settings do not apply to certain MCU's, always refer to the datasheet.
 * @param	dmaHandle	Pointer to the G_HAL_DMA_Handle
 * @param	dmaIndex	DMA channel index, depending on the MCU.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_InitializeDMAHandle( G_HAL_DMA_Handle * dmaHandle, uint8_t dmaIndex );



/**
 * ===================================================================
 * @brief	NVIC-related functions
 * ===================================================================
 */

/**
 * @brief	Enables the Cortex-M Nested Vector Interrupt Control (NVIC) for DMA events
 * @param	dmaHandle	Pointer to the G_HAL_DMA_Handle
 * @param	event_priority event interrupt priority (0 = highest priority, 15 = lowest priority)
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType G_HAL_DMA_Enable_NVIC( G_HAL_DMA_Handle * dmaHandle, uint32_t event_priority );


/**
 * @brief	Disables the Cortex Nested Vector Interrupt Control (NVIC) for DMA events
 * @param	dmaHandle	Pointer to the G_HAL_DMA_Handle
 * 
 */
void G_HAL_DMA_Disable_NVIC( G_HAL_DMA_Handle * dmaHandle );



/**
 * ===================================================================
 * @brief	Interrupt functions
 * ===================================================================
 */

/**
 * @brief	Function declarations for DMA Event IRQ's
 * @param	dmaHandle	Pointer to the G_HAL_DMA_Handle
 * 
 */
void G_HAL_DMA_Event_IRQ( G_HAL_DMA_Handle * dmaHandle );


/**
 * @attention	These macros must be called whenever non-blocking
 * 				(interrupt-based) functions are used.
 * 
 */
#if defined( STM32 )
	#define G_HAL_DEFINE_DMA_EVENT_IRQ( handle )				\
		void __attribute__((used)) DMA1_Stream0_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream1_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream2_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream3_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream4_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream5_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream6_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA1_Stream7_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream0_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream1_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream2_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream3_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream4_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream5_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream6_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
		}														\
		void __attribute__((used)) DMA2_Stream7_Handler( void )	\
		{														\
			G_HAL_DMA_Event_IRQ( &handle );						\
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
	G_HAL_DMA_TRANSFER_DONE = 0x00,
//	G_HAL_DMA_TX_HALF_DONE_CB_ID = 0x01,
//	G_HAL_DMA_ABORT_CB_ID = 0x02,
	G_HAL_DMA_ERROR_CB_ID = 0x03
} G_HAL_DMA_Callback_ID;


/**
 * @brief	I2C callback pointer definition
 * 
 */
typedef void ( * G_HAL_DMA_CallbackType )( G_HAL_DMA_Handle * dma );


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
ReturnType G_HAL_DMA_RegisterUserCallbackFn( G_HAL_DMA_Handle * dmaHandle, G_HAL_DMA_Callback_ID callbackID, G_HAL_DMA_CallbackType callbackFunction );


/**
 * @brief	Default callback functions for DMA.
 * 			The user can create an implementation of this in their driver level code,
 * 			as an alternative to using G_HAL_DMA_RegisterUserCallbackFn.
 * @param	i2c G_HAL_DMA_Handle defined in g_hal_dma.h
 * 
 */
void G_HAL_DMA_Transfer_Done_Callback( G_HAL_DMA_Handle * dma );
void G_HAL_DMA_TX_Half_Done_Callback( G_HAL_DMA_Handle * dma );
void G_HAL_DMA_Abort_Callback( G_HAL_DMA_Handle * dma );
void G_HAL_DMA_Error_Callback( G_HAL_DMA_Handle * dma );



#endif /*__G_HAL_DMA_H__*/