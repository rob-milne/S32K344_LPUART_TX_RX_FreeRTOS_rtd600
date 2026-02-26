/**
 * @file iofunc.h
 * @brief Header for reentrant string conversion routines that do not
 *        require stdio.h
 */
#ifndef __IOFUNC_H__
#define	__IOFUNC_H__


/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>


/*******************************************************************************
*  P U B L I C    D E F I N I T I O N S
*******************************************************************************/
/* Minimum safe char buffer sizes for integer to string conversion routines */
#define IOFUNC_SLTODA_SZ (12u)
#define IOFUNC_ULTODA_SZ (11u)
#define IOFUNC_ULTOHA_SZ (9u)
#define IOFUNC_FLOAT_SZ  (20u)

#define MAX_FLOAT_DECIMAL_PT 6


/*******************************************************************************
*  P U B L I C    F U N C T I O N   P R O T O T Y P E S
*******************************************************************************/
#ifdef __cplusplus
extern "C" {
#endif

bool iofuncDAtob(uint8_t *dst_ptr, char ascii_byte);
void utiULtoda(char *dst_ptr, uint32_t val);
void iofuncULtoda(char *dst_ptr, uint32_t src_val) ;
void iofuncULtoha(char *dst_ptr, uint32_t val);

#if (1 == PRINT_FLOAT_ENABLE)
void iofuncFtoa(char* dst_ptr, float val, int num_dec_places);
#endif

#ifdef __cplusplus
}
#endif

#endif	/* #ifndef __IOFUNC_H__ */
