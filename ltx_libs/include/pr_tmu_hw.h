/* 
 * pr_tmu_hw.h
 *
 *      Function prototype and external variable declarations fo
 *          pr_tmu_hw.c
 *
 *    Revision History:
 *      01/31/94    pk  created

 */

#ifndef PR_TMU_HW_H
#define PR_TMU_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern COUNT pr_tmu(BYTE *p_hwstat, BOOL rcl_request, COUNT cur_row, COUNT col);

#else /* not_LTX_PROTOTYPES */ 
extern COUNT pr_pvi();

#endif  
extern HTTAB tmu_tab[];

#ifdef  _LTX_CXX
    }
#endif          
#endif
