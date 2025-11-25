/* 
 * pr_rf01_hw.h
 *
 *      Function prototype and external variable declarations fo
 *          pr_rf_hw.c
 *
 *    Revision History:
 *      96-05-06   pk  SPR# 8837, created

 */

#ifndef PR_RF01_HW_H
#define PR_RF01_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
COUNT pr_rf01(COUNT cur_row, COUNT col);
FLOAT voltsToDbm (FLOAT volts);
VOID check_and_print_real (PR_TYP *val, COUNT type, const char *units, COUNT col, COUNT row);

#else /* not_LTX_PROTOTYPES */ 

#endif  

#ifdef  _LTX_CXX
    }
#endif          
#endif
