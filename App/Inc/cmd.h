/**
 * @file cmd.h
 * @brief Header for UART based test task and unit test helper functions
 */
#ifndef __CMD_H__
#define	__CMD_H__

/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include <string.h>
/* Entire file is ignored if TERMINAL_ENABLE is 0 */
#include "uart6.h"
#include "iofunc.h"


/*******************************************************************************
*  P U B L I C    D E F I N I T I O N S
*******************************************************************************/
#if 1
#define CMD_ASSERT(expr) ((expr) ? (void)0U : cmdPrintAssert((uint8_t *)__FILE__, __LINE__))
#else
#define CMD_ASSERT(expr)
#endif /* #if (1 == TERMINAL_ENABLE) */


/*******************************************************************************
*  P U B L I C    F U N C T I O N    P R O T O T Y P E S
*******************************************************************************/
#ifdef	__cplusplus
extern "C" {
#endif

void cmdProc(void);
bool cmdPrintString(char* str);
void cmdPrintHexBuffer(uint8_t* src_ptr, int len);
void cmdPrintAssert(uint8_t* filename, int line_num);
bool cmdCnvStringToUint16(char* src_ptr, uint16_t* dst_ptr);

#ifdef	__cplusplus
}
#endif

#endif	/* #ifndef __CMD_H__ */
