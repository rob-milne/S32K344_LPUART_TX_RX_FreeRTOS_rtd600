/**
 * @file uart6.c
 * @brief
 */

/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include "uart6.h"


/*******************************************************************************
*  P R I V A T E    D E F I N I T I O N S
*******************************************************************************/
#define UART_INSTANCE  6

#define uart6_tx_bufFER_SZ    32
#define uart6_rx_bufFER_SZ    32

#define ENABLE_RX_IT Lpuart_Uart_Ip_SetIntMode(IP_LPUART_6, LPUART_UART_IP_INT_RX_DATA_REG_FULL, TRUE)
#define DISABLE_RX_IT Lpuart_Uart_Ip_SetIntMode(IP_LPUART_6, LPUART_UART_IP_INT_RX_DATA_REG_FULL, FALSE)

#define ENABLE_TX_IT Lpuart_Uart_Ip_SetIntMode(IP_LPUART_6, LPUART_UART_IP_INT_TX_DATA_REG_EMPTY, TRUE);
#define DISABLE_TX_IT Lpuart_Uart_Ip_SetIntMode(IP_LPUART_6, LPUART_UART_IP_INT_TX_DATA_REG_EMPTY, FALSE);


/*******************************************************************************
*  P R I V A T E    D A T A   T Y P E S
*******************************************************************************/
/**
 * @brief Ring buffer control structure
 */
typedef struct
{
	uint8_t*	p_buf;	/*!< Pointer to array */
	volatile uint16_t	size;	/*!< Size of array */
	volatile uint16_t	head;	/*!< Array index of next free location in array */
	volatile uint16_t 	tail;	/*!< Array index of first used location in array */
	volatile uint16_t	count;	/*!< Number of locations used */
} uart_buf_ctl_t;

/**
 * @brief UART buffers
 */
enum
{
  UART_TX_BUF,
  UART_RX_BUF,
  /***********/
  NUM_UART_BUFS
};


/*******************************************************************************
*  P R I V A T E    D A T A
*******************************************************************************/
static uint8_t uart6_tx_buf[uart6_tx_bufFER_SZ];
static uint8_t uart6_rx_buf[uart6_rx_bufFER_SZ];

static uart_buf_ctl_t uart6_bufs[NUM_UART_BUFS] =
{
    {   .p_buf = uart6_tx_buf,
        .size = uart6_tx_bufFER_SZ,
        .head = 0,
        .tail = 0,
        .count = 0
    },
    {   .p_buf = uart6_rx_buf,
        .size = uart6_rx_bufFER_SZ,
        .head = 0,
        .tail = 0,
        .count = 0
    }
};


/*******************************************************************************
*  P U B L I C    F U N C T I O N S
*******************************************************************************/
void uart6Init(void)
{
	/* Initializes an UART driver, LPUART6 on PTA15/PTA16 pins, 115200/8N1 */
	Lpuart_Uart_Ip_Init(UART_INSTANCE, &Lpuart_Uart_Ip_xHwConfigPB_6);

    Lpuart_Uart_Ip_AsyncReceive(UART_INSTANCE, &uart6_bufs[UART_RX_BUF].p_buf[uart6_bufs[UART_RX_BUF].head], 1);
} /* END uart6Init() */

/**
* @brief   Uart_Callback is called for every single byte received.
*          Reception is advanced until buffer is full or "\n" is received.
*
* This callback is set in the Peripherals->Lpuart Uart Configuration of the .mex file
*/
void uart6ISRCallback(const uint8 HwInstance, const Lpuart_Uart_Ip_EventType Event, const void *UserData)
{
	( void )UserData;
    if(HwInstance == UART_INSTANCE)
    {
    	switch(Event){
    	case LPUART_UART_IP_EVENT_RX_FULL:
    		{
    		uart_buf_ctl_t* buf_ptr = &uart6_bufs[UART_RX_BUF];

            if (++buf_ptr->count < buf_ptr->size) {
                /* Adjust the buffer head (wrap if necessary) and count */
                if (++buf_ptr->head == buf_ptr->size) {
                    buf_ptr->head = 0;
                }
                /* Inform system that UART buffer is available */
                Lpuart_Uart_Ip_SetRxBuffer(UART_INSTANCE, &buf_ptr->p_buf[buf_ptr->head], 1);
            }
            else {
            	ASM_KEYWORD(" nop ");
            }
    		}
    		break;
    	case LPUART_UART_IP_EVENT_TX_EMPTY:
#if 0
    	    {
    	    uart_buf_ctl_t* buf_ptr = &uart6_bufs[UART_TX_BUF];

            /* Check if TX buffer is empty */
            if (buf_ptr->count > 0)
            {
                //Lpuart_Uart_Ip_Putchar(UartBase, buf_ptr->p_buf[buf_ptr->tail]);
                //Lpuart_Uart_Ip_SyncSend(UART_INSTANCE, &buf_ptr->p_buf[buf_ptr->tail], 1, 50000);
                Lpuart_Uart_Ip_AsyncSend(UART_INSTANCE, &buf_ptr->p_buf[buf_ptr->tail], 1);
                /* Adjust the buffer tail (wrap if necessary) and count */
                if (++buf_ptr->tail == buf_ptr->size) {
                    buf_ptr->tail = 0;
                }
                buf_ptr->count--;
            }
            else
            {
                /* Empty buffer - disable TXE interrupt */
                DISABLE_TX_IT;
            }
    	    }
#endif
    		break;
    	case LPUART_UART_IP_EVENT_END_TRANSFER:

    		break;
    	case LPUART_UART_IP_EVENT_ERROR:

    		break;
    	//case LPUART_UART_IP_EVENT_IDLE_STATE:

    	//	break;
    	default:
    		break;
    	}
    }
} /* END uart6ISRCallback() */

/**
 * @brief Copy and remove a byte from the tail of the rx ring buffer
 * @param dst_ptr Pointer to copy destination
 * @return true if rx data copied to dst_ptr
 */
bool uart6ReadByte(uint8_t* dst_ptr)
{
    uart_buf_ctl_t* buf_ptr = &uart6_bufs[UART_RX_BUF];

    /* Disable interrupt to prevent contention for ring buffer controls */
    DISABLE_RX_IT;
    if (buf_ptr->count > 0)
    {
        *dst_ptr = buf_ptr->p_buf[buf_ptr->tail];
        /* Adjust the buffer tail (wrap if necessary) and count */
        if (++buf_ptr->tail == buf_ptr->size) {
            buf_ptr->tail = 0;
        }
        buf_ptr->count--;
        ENABLE_RX_IT;
        return true;
    }
    else
    {
        ENABLE_RX_IT;
        return false;
    }
} /* END uart6ReadByte() */


/**
 * @brief Copy tx data to tx queue
 * @param src_ptr Pointer to data for transmission
 * @param length Number of bytes to transmit
 */
void uart6Write(uint8_t *src_ptr, uint16_t length)
{
    Lpuart_Uart_Ip_SyncSend(UART_INSTANCE, src_ptr, length, 50000);
} /* END uart6Write() */
