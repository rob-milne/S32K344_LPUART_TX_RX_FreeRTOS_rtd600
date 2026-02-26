/*==================================================================================================
 * Copyright 2020 - 2025 NXP
 *
 * All rights reserved.
 *
 * THIS SOFTWARE IS PROVIDED BY NXP "AS IS" AND ANY EXPRESSED OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL NXP OR ITS CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 */
/*==================================================================================================
* File:             main.c
* Owner:            PetrS
* SW Version:       6.0.0
* Date:             Jul-24-2025
* Classification:   General Business Information
* Brief:            UART RX/TX under FreeRTOS
* ==================================================================================================
Detailed Description:
* This example shows how to implement the UART RX/TX using interrupt/callback under FreeRTOS.
* LPUART6 is set for 115200, 8N1 using interrupt processing. Callback is called for single byte received.
* Reception is advanced until buffer is full or "\n" is received.
* 2 tasks (receive/send) and 1 Queue are created.
* ReceiveTask starts new UART reception, waits for completion and puts received message into Queue.
* SendTask gets the message from Queue, echoes it back and toggle pin (LED_PIN <-> PTA29).
* ==================================================================================================
* Test HW:         S32K3x4EVB-T172 Rev B
* MCU:             S32K344_172HDQFP
* Compiler:        S32DS 3.6.2
* RTD release:     S32K3_S32M27x Real-Time Drivers ASR R21-11 Version 6.0.0
* Debugger:        On-Board Debugger (J41)
* Target:          Internal_FLASH
* Serial:          115200, 8N1
* ==================================================================================================
Revision History:
1.0     Jul-24-2025     PetrS       Initial Version
==================================================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Clock_Ip.h"
#if 0
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#endif
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"
#if 0
#include "Lpuart_Uart_Ip.h"
#include "Lpuart_Uart_Ip_Irq.h"
#endif
#include "IntCtrl_Ip.h"
#include "string.h"

#include "uart6.h"
#include "cmd.h"
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#if 0
#define main_TASK_PRIORITY   ( tskIDLE_PRIORITY + 2 )

/* Welcome messages displayed at the console */
#define WELCOME_MSG_1 "Hello, This message is sent via Uart!\r\n"

/* Define channel */
#define UART_INSTANCE  6

#define BUFFER_SIZE 50
#endif
/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      LOCAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/
#if 0
uint8_t Rx_Buffer[BUFFER_SIZE];
uint32_t bufferIdx=0;
uint32 remainingBytes;

/* Queue used to send and receive */
QueueHandle_t xQueue = NULL;
#endif
/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/*==================================================================================================
*                                  GLOBAL FUNCTIONS PROTOTYPES
==================================================================================================*/
#if 0
void ReceiveTask( void *pvParameters );
void SendTask( void *pvParameters );
void Uart_Callback(const uint8 HwInstance, const Lpuart_Uart_Ip_EventType Event, const void *UserData);
#endif
/*==================================================================================================
*                                       GLOBAL FUNCTIONS
==================================================================================================*/

#if 0
/**
* @brief   ReceiveTask starts new UART reception, waits for completion and put Rx_Buffer into Queue
*/
void ReceiveTask( void *pvParameters )
{
    (void)pvParameters;
    //BaseType_t operation_status;

    for( ;; )
    {
        bufferIdx = 0;
        Lpuart_Uart_Ip_AsyncReceive(UART_INSTANCE, Rx_Buffer, 1);
        /* Wait for transfer to be completed */
        while(LPUART_UART_IP_STATUS_BUSY == Lpuart_Uart_Ip_GetReceiveStatus(UART_INSTANCE, &remainingBytes));

        xQueueSend( /* The handle of the queue. */
                          xQueue,
                          /* sizeof( Rx_Buffer ) bytes are copied into the queue. */
                          ( void * ) &Rx_Buffer,
                          /* Block time of 0 says don't block if the queue is already full.
                             Check the value returned by xQueueSend() to know if the message
                             was sent to the queue successfully. */
                          ( TickType_t ) 0 );


        /* Not very exciting - just delay... */
        //vTaskDelay(pdMS_TO_TICKS(100));
    }
}


/**
* @brief   SendTask gets the queue, echoes received message and toggle pin (LED_PIN <-> PTA29)
*/
void SendTask( void *pvParameters )
{
    (void)pvParameters;
    uint8_t Rxed_Buffer[BUFFER_SIZE];

    for( ;; )
    {
        if( xQueue != NULL )
            {
                /* Receive a message from the created queue. Block for 10 ticks if a message is not immediately available.
                   The value is read into a Rxed_Buffer variable, so after calling
                   xQueueReceive() Rxed_Buffer will hold a copy of Rx_Buffer. */
                if( xQueueReceive( xQueue, &( Rxed_Buffer ), ( TickType_t ) 10 ) == pdPASS )
                {
                    /* Rxed_Buffer now contains a copy of Rx_Buffer. */
                    /*Send out what ever is received.*/
                    Lpuart_Uart_Ip_SyncSend(UART_INSTANCE, Rxed_Buffer, strlen((void*)Rxed_Buffer),50000);

                    Siul2_Dio_Ip_TogglePins(LED_PORT, (1 << LED_PIN));
                }
            }
    }
}

/**
* @brief   Uart_Callback is called for every single byte received.
*          Reception is advanced until buffer is full or "\n" is received.
*/
void Uart_Callback(const uint8 HwInstance, const Lpuart_Uart_Ip_EventType Event, const void *UserData)
{
    ( void )UserData;
    if(HwInstance == UART_INSTANCE)
    {
        switch(Event){
        case LPUART_UART_IP_EVENT_RX_FULL:
            /* The reception stops when newline is received or the buffer is full */
            if (bufferIdx != (BUFFER_SIZE - 4U))
            {
                if(Rx_Buffer[bufferIdx] != '\n')
                {
                    /* Update the buffer index and the rx buffer */
                    bufferIdx++;
                    Lpuart_Uart_Ip_SetRxBuffer(UART_INSTANCE, &Rx_Buffer[bufferIdx], 1);
                }
                else /* Append string terminator to the received data */
                    Rx_Buffer[bufferIdx+1]=0U;
            }
            else
            {
                /* Append CR+LF to the received data */
                Rx_Buffer[bufferIdx+1]='\r';
                Rx_Buffer[bufferIdx+2]='\n';
                Rx_Buffer[bufferIdx+3]=0U;
            }
            break;
        case LPUART_UART_IP_EVENT_TX_EMPTY:

            break;
        case LPUART_UART_IP_EVENT_END_TRANSFER:

            break;
        case LPUART_UART_IP_EVENT_ERROR:

            break;
        //case LPUART_UART_IP_EVENT_IDLE_STATE:

        //  break;
        default:
            break;
        }
    }

}
#endif

/**
* @brief        Main function of the example
* @details      Initializes the used drivers and uses 1 Queue and
*               2 tasks to receive/send message.
*/
int main(void)
{
    /* Initialize Clock */
    Clock_Ip_StatusType Status_Init_Clock = CLOCK_IP_ERROR;
    Status_Init_Clock = Clock_Ip_Init(Clock_Ip_aClockConfig);

    if (Status_Init_Clock != CLOCK_IP_SUCCESS)
    {
        while(1); /* Error during initialization. */
    }

    /* Initialize all pins using the Port driver */
    Siul2_Port_Ip_PortStatusType Status_Init_Port = SIUL2_PORT_ERROR;
    Status_Init_Port = Siul2_Port_Ip_Init(NUM_OF_CONFIGURED_PINS_PortContainer_0_BOARD_InitPeripherals, g_pin_mux_InitConfigArr_PortContainer_0_BOARD_InitPeripherals);

    if(Status_Init_Port != SIUL2_PORT_SUCCESS)
    {
        while(1); /* Error during initialization. */
    }

    /* Initialize IRQs */
    IntCtrl_Ip_Init(&IntCtrlConfig_0);
#if 1
    uart6Init();

    for( ;; )
    {
        cmdProc();
    }
#else
    /* Initializes an UART driver, LPUART6 on PTA15/PTA16 pins, 115200/8N1 */
    Lpuart_Uart_Ip_Init(UART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);
    /*Send a welcome message*/
    Lpuart_Uart_Ip_SyncSend(UART_INSTANCE, (void*)WELCOME_MSG_1, strlen(WELCOME_MSG_1),50000);

    /* create Queue to hold 10 items of Rx_Buffer */
    xQueue = xQueueCreate( 10, sizeof( Rx_Buffer ) );
    if( ( xQueue == NULL ) )
    {
        /* One or more queues were not created successfully as there was not enough
           heap memory available. Handle the error here. */
        while(1); /* Error during initialization. */
    }
    xTaskCreate( ReceiveTask, ( const char * const ) "RecTask" , configMINIMAL_STACK_SIZE, (void*)0, main_TASK_PRIORITY, NULL );
    xTaskCreate( SendTask   , ( const char * const ) "SendTask", configMINIMAL_STACK_SIZE, (void*)0, main_TASK_PRIORITY + 1, NULL );
    vTaskStartScheduler();

    for( ;; );
#endif

    return 0;
}

/** @} */
