/*
 *  include/cbits_ops.h     ---     Opcode definitions for
 *                                  the Cbits-64 Driver.
 *
 *  NOTE:  requires include/global_opcodes.h
 *
 *  Revision:
 *  
 *  02-20-91    EYM     Modified for ansi c and c++
 *  08-30-90    FLB     Added definition for CBITS_MAX_STATES to support stored
 *                          states in the CBITS driver.
 *                      Added definition of CB_ALL_BITS to possible data flags
 *                          so that the compiler would not have to generate the
 *                          set automatically.
 *  06-14-90    FLB     Added opcode CBITS_READ_STS_REG and CBITS_READ_ALARM_FLAG
 *                          to allow reading of the status register.
 *                      Added opcode CBITS_ALARM_TEST to provide checkers with
 *                          this functionality without having to determine which
 *                          CBITS board is being used.
 *  04-24-89    AJB     Moved cbits status definitions from cbits.h
 *                      Moved MAX_NO_CBITS from hsd_tab.h to here
 *  ??-??-??    ???     Original
 */                                                

#ifndef CBITS_OPS_H
#define CBITS_OPS_H

#ifdef  _LTX_CXX
    extern "C" {
#endif


#define MAX_NO_CBITS        64
#define CBITS_MAX_STATES    200

/* Opcodes:
 */
#define  CBITS_SET              (TM_MAX_GLOBAL_OP + 1)
#define  CBITS_SET_NL           (TM_MAX_GLOBAL_OP + 2)
#define  CBITS_CLOSE            (TM_MAX_GLOBAL_OP + 3)
#define  CBITS_CLOSE_NL         (TM_MAX_GLOBAL_OP + 4)
#define  CBITS_OPEN             (TM_MAX_GLOBAL_OP + 5)
#define  CBITS_OPEN_NL          (TM_MAX_GLOBAL_OP + 6)
#define  CBITS_READ             (TM_MAX_GLOBAL_OP + 7)
#define  CBITS_READ_NL          (TM_MAX_GLOBAL_OP + 8)
#define  CBITS_CLR_ALMS         (TM_MAX_GLOBAL_OP + 9)
#define  CBITS_READ_ALMS        (TM_MAX_GLOBAL_OP + 10)
#define  CBITS_READ_ALMS_NL     (TM_MAX_GLOBAL_OP + 11)
#define  CBITS_STATUS           (TM_MAX_GLOBAL_OP + 12)
#define  CBITS_DIAG             (TM_MAX_GLOBAL_OP + 13)
#define  CBITS_SIM_ALARM        (TM_MAX_GLOBAL_OP + 14)
#define  CBITS_READ_STS_REG     (TM_MAX_GLOBAL_OP + 15)
#define  CBITS_READ_ALARM_FLAG  (TM_MAX_GLOBAL_OP + 16)
#define  CBITS_ALARM_TEST       (TM_MAX_GLOBAL_OP + 17)

#define  MAX_CBITS_OP           (TM_MAX_GLOBAL_OP + 17)

/* Flags:
 */
#define  CB_ALL_BITS           0    /* use default set of all cbits         */
#define  CB_VALUE              1    /* only a 32 bit set value is being used*/

#ifndef CB_H
#define  CB_SET                2    /* a full 64 bit set is being used      */
#endif

#define  CB_C_LIST             3    /* list is constant passed by value     */
#define  CB_V_LIST             4    /* list is variable passed by reference */


/* Cbits Status.
 */
#define CBITS_HI    0       /* inverted */
#define CBITS_LO    1
#define CBITS_ALM   2   

#ifdef  _LTX_CXX
    }
#endif


#endif /* CBITS_OPS_H */
