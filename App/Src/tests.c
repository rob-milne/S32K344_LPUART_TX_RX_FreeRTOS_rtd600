/**
 * @file tests.c
 * @brief Test functions called by UART command processor
 */

/*******************************************************************************
*  I N C L U D E    F I L E S
*******************************************************************************/
#include <string.h>

#if (1 == PRINT_FLOAT_ENABLE)
#include <stdlib.h> /* Req'd for test_float_io function */
extern float _printf_float;
#endif /* #if (1 == PRINT_FLOAT_ENABLE) */

#include "cmd.h"
#include "tests.h"
#include "Siul2_Port_Ip.h"
#include "Siul2_Dio_Ip.h"


/*******************************************************************************
*  C O N S T    T E X T
*******************************************************************************/
#if (1 == LED_TESTS)
const char* kbd_prompt_str = " Hit key to quit test. ";
const char* invalid_num_str = " Invalid number. ";
const char* invalid_rng_str = " Invalid range. ";
#endif /* #if (1 == LED_TESTS) */

#if (1 == RECURSION_ENABLE)
const char* stack_ptr_prefix_str = " SP:0x";
const char* rec_prompt_str = "  Press ! key to exit recursions.\r\n";
#endif /* #if (1 == RECURSION_ENABLE) */

#if (1 == LED_TEST)
const char* resetting_str = " resetting...\r\n";
#endif /* #if (1 == LED_TEST) */


/*******************************************************************************
*  P R I V A T E    D A T A
*******************************************************************************/


/*******************************************************************************
*  P R I V A T E    F U N C T I O N S
*******************************************************************************/
#if ((1 == TIMER_TYPE_TASK) & (1 == LED_TESTS))
/**
 * @brief Example task (LED toggle)
 * @param cb_param_ptr Unused
 */
static void ledTestTask(void* cb_param_ptr)
{
    (void)cb_param_ptr;
    LL_GPIO_TogglePin(GRN_LED_GPIO_Port, GRN_LED_Pin);
}
#endif


/*******************************************************************************
*  P U B L I C    F U N C T I O N S
*******************************************************************************/
#if (1 == LED_TEST)
/**
 * @brief Reset system with delay
 * @param [in] cmd_str Number of seconds before reset
 * @return false if time parameter > 60 - else no return due to reset
 */
bool test_led_toggle(char* cmd_str)
{
	(void)cmd_str;
	Siul2_Dio_Ip_TogglePins(LED_PORT, (1 << LED_PIN));
	return true;
} /* END test_led_toggle() */
#endif /* #if (1 == LED_TEST) */

#if (1 == PRINT_FLOAT_ENABLE)
/**
 * @brief Test conversion of ASCII float input to binary
 * @param cmd_str ASCII keyboard input
 * @return false if invalid float value supplied by user
 */
bool test_float_io(char* cmd_str)
{
    /* Conversion between integer and float are via union (4 bytes) */
    union {
        uint32_t i;
        float    f;
    } val_u;

#if (0 == STDIO_ENABLE)
    char float_buf[IOFUNC_FLOAT_SZ];
    char str_buf[64] = "float: ";

    /* <stdlib.h> function to get float from keyboard ASCII input. */
    val_u.f = atof(cmd_str);
    if (val_u.f == 0) {
        /* Invalid input */
        return false;
    }

    /* Print float with MAX_FLOAT_DECIMAL_PT decimal places */
    iofuncFtoa(float_buf, val_u.f, MAX_FLOAT_DECIMAL_PT);
    /* Adjust strncat max len limit for char literals */
    strncat(str_buf, float_buf, (sizeof(str_buf) - 9));
    strcat(str_buf, "\r\n");
    cmdPrintString(str_buf);

    /* Print hex and (decimal) integer */
    strcpy(str_buf, "int: ");
    /* Hex ASCII conversion */
    iofuncULtoha(float_buf, val_u.i);
    strcat(str_buf, float_buf);
    /* Decimal ASCII conversion */
    strcat(str_buf, "  (");
    iofuncULtoda(float_buf, val_u.i);
    strcat(str_buf, float_buf);
    strcat(str_buf, ")\r\n");
    cmdPrintString(str_buf);
    return true;
#else
    /*
     * <stdio.h> coverage for float required changing a line in the
     * cmake/gcc-arm-none-eabi.cmake file...
     *
     * #set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --specs=nano.specs")
     * set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --specs=nano.specs -u _printf_float -u _scanf_float")
    */
    char ch_buf[128];

    int res = sscanf(cmd_str, "%f", &(val_u.f));
    if (res > 0)
    {
        snprintf(ch_buf, sizeof(ch_buf), "float: %f\r\nint: %lx (%lu)\r\n",
                 val_u.f, val_u.i, val_u.i);
        cmdPrintString(ch_buf);
        return true;
    }
    /* Invalid input */
    return false;
#endif /* #if (0 == STDIO_ENABLE) */
} /* END test_float_io() */
#endif /*#if (1 == PRINT_FLOAT_ENABLE) */

#if (1 == LED_TESTS)
/**
 * @brief Test timer with terminal input via LED output
 * @param [in] cmd_str ASCII keyboard input
 * @return false if invalid parameter
 */
bool test_led_task(char* cmd_str)
{
    uint16_t val;
    uint8_t kbd_input;

    /* Get LED blink period (1 - 10000)*/
    if (!cmdCnvStringToUint16(cmd_str, &val))
    {
        cmdPrintString((char*)invalid_num_str);
        return false;
    }
    if ((val < 1) || (val > 10000))
    {
        cmdPrintString((char*)invalid_rng_str);
        return false;
    }

    /*  Prompt for key hit to quit test . */
    cmdPrintString((char*)kbd_prompt_str);
#if (1 == TIMER_TYPE_TASK)
    /* Handle is used to verify creation of the task. */
    timer_handle test_hndl;

    /* Create LED blink task */
    test_hndl = timerCreateTask(val, ledTestTask, ((void*)0),
                        TIMER_CREATE_CYCLIC, TIMER_CREATE_START_NOW);
    /* Validate if task is within MAX_TIMER_TASKS (main.h configuration) */
    CMD_ASSERT(TIMER_INVALID_HANDLE != test_hndl);

    /* Stop terminal task so that it cannot be used by taskProc() */
    cmdStop();

    /* main-like loop that executes until keyboard event */
    for (;;)
    {
        if (uartReadByte(&kbd_input))
        {
            /* Key hit - delete test task and exit loop */
            timerDeleteTask(test_hndl);
            break;
        }

        taskProc();
    }
    /* Restart terminal task */
    cmdStart();

#else

    app_timer_t test_timer;

    timerStamp(&test_timer);
    /* Blocking loop  - main super loop not running */
    for (;;)
    {
        /* Keep USER_BUTTON controlled loop running */
        blinkProc();

        timerElapsed(&test_timer);
        if (test_timer.elapsed >= val)
        {
            LL_GPIO_TogglePin(GRN_LED_GPIO_Port, GRN_LED_Pin);
            timerStamp(&test_timer);
        }
        if (uartReadByte(&kbd_input))
        {
            /* Key hit - exit loop */
            break;
        }
    }
#endif /* #if (1 == TIMER_TYPE_TASK) */
    /* Turn off LED */
    LL_GPIO_ResetOutputPin(GRN_LED_GPIO_Port, GRN_LED_Pin);
    return true;
} /* END test_led_task() */

#define TEST_LOAD_MAX_TASK 100
/**
 * @brief Test to run up to 100 ledTestTask tasks (MAX_TIMER_TASKS permitting)
 * @param [in] cmd_str ASCII keyboard input
 * @return false if invalid parameter
 */
bool test_task_loading(char* cmd_str)
{
    uint16_t val;
    uint8_t kbd_input;
    uint32_t period = 500;
#if (1 == TIMER_TYPE_TASK)
    timer_handle hndl_arr[TEST_LOAD_MAX_TASK];
#else /* #if (1 == TIMER_TYPE_TASK) */
    app_timer_t test_timers[TEST_LOAD_MAX_TASK];
    uint32_t timer_period[TEST_LOAD_MAX_TASK];
#endif /* #if (1 == TIMER_TYPE_TASK) */

    /* Get number of tasks to run */
     if (!cmdCnvStringToUint16(cmd_str, &val))
    {
        cmdPrintString((char*)invalid_num_str);
        return false;
    }
    if ((val < 1) || (val > TEST_LOAD_MAX_TASK))
    {
        cmdPrintString((char*)invalid_rng_str);
        return false;
    }
#if (1 == TIMER_TYPE_TASK)
    for (int i = 0; i < val; i++)
    {
        /* Create LED blink tasks with 500 + ((i - 1) * 100) period*/
        hndl_arr[i] = timerCreateTask(period, ledTestTask, ((void*)0),
                            TIMER_CREATE_CYCLIC, TIMER_CREATE_START_NOW);
        /* Validate if task is within MAX_TIMER_TASKS (main.h configuration) */
        CMD_ASSERT(TIMER_INVALID_HANDLE != hndl_arr[i]);
        period += 100;

    }
    /*  Prompt for key hit to quit test. */
    cmdPrintString((char*)kbd_prompt_str);

    /* Stop terminal task so that it cannot be used by taskProc() */
    cmdStop();

    /* main-like loop that executes until keyboard event */
    for (;;)
    {
        if (uartReadByte(&kbd_input))
        {
            for (int i = 0; i < val; i++)
            {   /* Key hit - delete tasks and exit loop */
                timerDeleteTask(hndl_arr[i]);
            }
            LL_GPIO_ResetOutputPin(GRN_LED_GPIO_Port, GRN_LED_Pin);
            break;
        }

        taskProc();
    }
    /* Restart terminal task */
    cmdStart();

#else

    /*  Prompt for key hit to quit test  */
    cmdPrintString((char*)kbd_prompt_str);
    for (int i = 0; i < val; i++)
    {
        /* Create LED blink periods with 500 + ((i - 1) * 100) value */
        timerStamp(&test_timers[i]);
        timer_period[i] = period + (i * 100);
    }
    for (;;)
    {
        /* Keep USER_BUTTON controlled loop running */
        blinkProc();

        for (int i = 0; i < val; i++)
        {
            timerElapsed(&test_timers[i]);
            if (test_timers[i].elapsed >= timer_period[i])
            {
                LL_GPIO_TogglePin(GRN_LED_GPIO_Port, GRN_LED_Pin);
                timerStamp(&test_timers[i]);
            }
        }
        if (uartReadByte(&kbd_input))
        {
            break;
        }
    }
#endif /* #if (1 == TIMER_TYPE_TASK) */
    /* Turn off LED */
    LL_GPIO_ResetOutputPin(GRN_LED_GPIO_Port, GRN_LED_Pin);
    return true;
} /* END bool test_task_loading() */
#endif /* #if (1 == LED_TESTS) */
