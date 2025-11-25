/*
 *
 *             Copyright 1989, LTX Corporation, Westwood, MA
 *
 *  dp_ap_ipg_const.h   -- This header file contains the constants of the digital
 *                         pin drivers function packets.
 *
 *  Revision:  
 *      Dan     11/02/92    Added DP_IPG_CYCLE_COUNTER_LOG, DP_IPG_VIOLATION_LOG,
 *                          DP_IPG_CYCLE_COUNTER_A, & DP_IPG_CYCLE_COUNTER_B
 *                          spr's 3423 & 3424.
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      Ross    03-Apr-90   Changed DP_IPG_SYNC_FLAG to BIT5 from BIT3
 *      Ross    12-Mar-90   Added DP_CRATE_LOG and IPG_LOG_CTR definitions
 *  	Ross    05-Jul-89   Created.
 *
 *
 *  Depends on "include/util.h"
 *          or "include/tm_util.h"
 */                                 

#ifndef DP_AP_IPG_CONST_H 
#define DP_AP_IPG_CONST_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif



/*
 *  read dp ipg <ipg_id> pattern | cpa      | into <w_array> count into <word>
 *                               | wca      |
 *                               | fail     |
 *                               | dp_crate |
 */
#define DP_CPA_LOG          BIT0
#define DP_WCA_LOG          BIT1
#define DP_FAIL_LOG         BIT2 
#define DP_CRATE_LOG        BIT3


 /*  COUNTERS for simulator and syntax    */
#define IPG_CTR1        1 
#define IPG_CTR2        2
#define IPG_CTR3        3
#define IPG_CTR4        4
#define IPG_REPEAT_CTR  5
#define IPG_LOG_CTR     6

#define MAX_CTRS        IPG_REPEAT_CTR  /* for sim. (log ctr not included in this count) */

      
/*  set dp {ipg <word> flag {[<flag>] |on |} {[,]} {[,]}                   
 *                                    |off|                                
 *
 *  wait for dp {ipg <word> [flag {<flag> |on |} {[,]} {[,]}     
 *                                        |off|                  
 *
 *  read dp ipg <word> flag <flag> into <bool>                                
 */ 
#define DP_IPG_F1           BIT0
#define DP_IPG_F2           BIT1
#define DP_IPG_F3           BIT2
#define DP_IPG_SYNC_FLAG    BIT7

#define DP_IPG_FLAG_MASK    (DP_IPG_F1 | DP_IPG_F2 | DP_IPG_F3 | DP_IPG_SYNC_FLAG)
#define DP_NUM_IPG_FLAGS    4


                       
/** Stop on fail masks **/
#define IPG_STFAIL_MASK_FAIL1   0x01
#define IPG_STFAIL_MASK_FAIL2   0x02
#define IPG_STFAIL_MASK_FAIL3   0x04
#define IPG_STFAIL_MASK_FAIL4   0x08
#define IPG_STFAIL_MASK_SPGF1   0x10
#define IPG_STFAIL_MASK_SPGF2   0x20

/* Cycle counter & violation log constants */
#define DP_IPG_CYCLE_COUNTER_LOG  0x00
#define DP_IPG_VIOLATION_LOG      0x04
#define DP_IPG_A_CYCLE_COUNTER    0x00
#define DP_IPG_B_CYCLE_COUNTER    0x04

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_AP_IPG_CONST_H  */

