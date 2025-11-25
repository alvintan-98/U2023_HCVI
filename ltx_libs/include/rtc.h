/*
 *  This source file is the property of LTX Corporation.
 *           Copyright 1987, LTX Corporation
 *
 * rtc.h  -  header file for real time clock portion of 68020 TC code 
 *
 *  Revision History:
 *
 *  05-16-02    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros from struct defs
 *  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
 *                          enable correct struct alignment on SUNs.
 *  04-06-92    FLB     Changed MIN_WAIT_PERIODS from 11 to 7 to make small waits
 *                          more accurate.
 *  11-21-91    FLB     Added multiple inclusion protection.
 *                      Added type defs TIME_VAL_T and DATE_VAL_T to help with
 *                          interfaces to set and get functions.
 */
#ifndef RTC_H 
#define RTC_H 

#include "include/ltx_std.h"

#define RTCADDR  0xfb0000
        
/* control register bits */
#define DATA_CHANGED_BIT 0x08    /* R   set when time data has changed       */
#define INTRPT_FLAG_BIT  0x01    /* R   set when interrupt timer times out   */
#define TEST_MODE_BIT    0x08    /* W   zero test mode on, one test mode off */
#define CLOCK_STOP_BIT   0x04    /* W   zero starts clock, one stops clock   */
#define INT_SEL_BIT      0x02    /* W   zero selects clock setting register  
                                        at address 1 5, one selects interrupt
                                        register.                            */
#define INT_STOP_BIT     0x01    /* W   zero starts interrupt timing, one 
                                        stops it, and resets the timer.      */

/* clock setting (REG 15) defines */  

#define LEAP_YR_MASK     0x0c  /* R/W number of years since last leap year    */
#define AM_PM_BIT        0x02  /* R/W zero = AM, one = PM, zero in 24 hr mode */
#define HOUR_MODE_BIT    0x01  /* R/W zero = 12 hour mode, one = 24 hour mode */

/* interrupt control register (REG 15) defines */

#define NO_INTERRUPT     0x00  /* interrupt output cleared                  */
#define REPEAT_MODE_BIT  0x08  /* multiple interrupts, 1 = repeat, 0 = once */ 

#define INT_1_TENTH      0x01  /* interrupt at tenth of a second            */
#define INT_5_TENTHS     0x02  /* interrupt at 5 tenths of a second         */
#define INT_1_SEC        0x03  /* interrupt at one second                   */
#define INT_5_SEC        0x04  /* interrupt at five seconds                 */
#define INT_10_SEC       0x05  /* interrupt at ten seconds                  */
#define INT_30_SEC       0x06  /* interrupt at thirty seconds               */
#define INT_60_SEC       0x07  /* interrupt at sixty seconds                */


/* MM5274 clock registers, time data in BCD, only lower nibble is significant */           

typedef struct
    {
    BYTE cntrl ;         /* R/W control register  */
    BYTE sec_tenths ;    /* R   tenths of seconds */
    BYTE sec_units ;     /* R/W units of seconds  */
    BYTE sec_tens ;      /* R/W tens of seconds   */
    BYTE min_units ;     /* R/W units of minutes  */
    BYTE min_tens ;      /* R/W tens of minutes   */   
    BYTE hour_units ;    /* R/W units of hours    */
    BYTE hour_tens ;     /* R/W tens of hours     */
    BYTE day_units ;     /* R/W units of days     */
    BYTE day_tens ;      /* R/W tens of days      */
    BYTE month_units ;   /* R/W units of months   */
    BYTE month_tens ;    /* R/W tens of months    */
    BYTE year_units ;    /* R/W units of years    */
    BYTE year_tens ;     /* R/W tens of years     */
    BYTE day_of_week ;   /* R/W day of week       */
    BYTE clk_int_set ;   /* R/W clock/int setting */
    } RTC_T;


/*
 *  The define below must be changed every new century!
 */ 
#define CENTURY 1900     


typedef struct
    {
    INT     hours ;
    INT     minutes ;
    INT     seconds ;
    } TIME_VAL_T;



typedef struct
    {
    INT     year ;
    INT     month ;
    INT     day ;
    } DATE_VAL_T;


#ifndef TCOS

#define MIN_WAIT_ADJUST   (1000.0)

#else              

#define  MIN_WAIT_PERIODS       (7)
/*  WAS ***
 * #define  MIN_WAIT_ADJUST        (76912.0)
 */
#define MIN_WAIT_ADJUST   (76922.8)

#endif                                

#endif

