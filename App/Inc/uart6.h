/**
 * @file uart6.h
 * @brief
 */
#ifndef __UART6_H__
#define __UART6_H__

/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "Lpuart_Uart_Ip.h"
#include "Lpuart_Uart_Ip_Irq.h"


/*******************************************************************************
*  P U B L I C    F U N C T I O N    P R O T O T Y P E S
*******************************************************************************/
#ifdef	__cplusplus
extern "C" {
#endif

void	uart6ISRCallback(const uint8 HwInstance, const Lpuart_Uart_Ip_EventType Event, const void *UserData);
void	uart6Init(void);
void 	uart6Write(uint8_t *pData, uint16_t Size);
bool	uart6WriteString(char* str);
bool	uart6ReadByte(uint8_t *dst_ptr);

#ifdef	__cplusplus
}
#endif

#endif /* #ifndef __UART6_H__ */
