/**
 * @file tests.h
 * @brief Header for test functions called by UART command processor
 */
#ifndef __TESTS_H__
#define __TESTS_H__

/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include <stdint.h>
#include <stdbool.h>


/*******************************************************************************
*  P U B L I C    D E F I N I T I O N S
*******************************************************************************/
/* Configure which test functions appear in the terminal menu */
#define LED_TEST 1     /* Reset MCU with timer delay */
#define LED_TESTS 0      /* LED blink tests that mimic a main loop */


/*******************************************************************************
*  P U B L I C    F U N C T I O N    P R O T O T Y P E S
*******************************************************************************/
#ifdef __cplusplus
extern "C" {
#endif

#if (1 == PRINT_FLOAT_ENABLE)
bool test_float_io(char* cmd_str);
#endif

#if (1 == LED_TEST)
  bool test_led_toggle(char* cmd_str);
#endif

#if (1 == LED_TESTS)
  bool test_led_task(char* cmd_str);
  bool test_task_loading(char* cmd_str);
#endif

#ifdef __cplusplus
}
#endif

#endif /* #ifndef __TESTS_H__ */
