/*
 *
 *             Copyright 1989, LTX Corporation, Westwood, MA
 *
 *  dp_ap_spg_const.h   -- This header file contains the constants of the 
 *                         digital pin drivers function packets for the SPG.
 *
 *  Revision:  
 *
 *      08/05/92    Dan     Added SPG_ALL_VIOLATIONS & SPG_NUM_VIOLATIONS
 *      07/29/92    Dan     Added DP_SPG_ODD_PARITY, DP_SPG_EVEN_PARITY, DP_SPG_SET_PARITY
 *      07/23/92    Dan     Added DP_SPG_WORD_ID, DP_SPG_SET_ID, DP_SPG_LIST_ID,
 *                          and DP_SPG_VAR_LIST_ID to identify channel ID's.
 *      01/22/91    BET     Added define CYC_WORD_COUNT
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      02/22/91    Dan     Changed bit definitions & added array types
 *      18-Sep-89   DST     Changed BIT_MODEs to 1,2
 *      11-Sep-89   ALEX    Added DP_SPG_NO_SIGN_EXT and DP_SPG_SIGN_EXT.
 *  	28-Aug-89   DST		Created
 *
 *
 */                                 
#ifndef DP_AP_SPG_CONST_H 
#define DP_AP_SPG_CONST_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#define CYC_WORD_COUNT          2

#define DP_SPG_SEND             0                       
#define DP_SPG_RECV             (BIT0)

#define DP_SPG_ONE_BIT_MODE     0
#define DP_SPG_TWO_BIT_MODE     (BIT8)

#define DP_SPG_WORD_ARRAY       0
#define DP_SPG_LWORD_ARRAY      (BIT0)

#define DP_SPG_FOR_PTS_OPTION   0
#define DP_SPG_TO_ADR_OPTION    1

#define DP_SPG_NO_SIGN_EXT      0
#define DP_SPG_SIGN_EXT         (BIT1)

#define DP_SPG_FUNC_SET         (BIT6)
#define DP_SPG_FUNC_CLR         0

#define DP_SPG_SET_PARITY       (BIT7)
#define DP_SPG_ODD_PARITY       DP_SPG_SET_PARITY
#define DP_SPG_EVEN_PARITY      (DP_SPG_SET_PARITY | BIT0)

/* SPG channel types used to identify spg_id in '... dp spg send/recv <spg_id> ...' */
#define DP_SPG_WORD_ID          0
#define DP_SPG_SET_ID           1
#define DP_SPG_VAR_LIST_ID      2
#define DP_SPG_LIST_ID          3

/* *** SPG PREPROCESSOR FUNCTIONS *** */
#define DP_SPG_NOR_1                1
#define DP_SPG_H_NOT_1              3
#define DP_SPG_L_NOT_1              5
#define DP_SPG_XOR_1                6
#define DP_SPG_NAND_1               7
#define DP_SPG_AND_1                8
#define DP_SPG_XNOR_1               9
#define DP_SPG_L_1                  0xA
#define DP_SPG_H_1                  0xC
#define DP_SPG_OR_1                 0xE

#define DP_SPG_H_2H                 (0 << 3)
#define DP_SPG_H_NOT_2H             (1 << 3)
#define DP_SPG_AND_2H               (4 << 3)
#define DP_SPG_NAND_2H              (5 << 3)
#define DP_SPG_OR_2H                (6 << 3)
#define DP_SPG_NOR_2H               (7 << 3)

#define DP_SPG_L_2L                 0
#define DP_SPG_L_NOT_2L             1
#define DP_SPG_AND_2L               2
#define DP_SPG_NAND_2L              3
#define DP_SPG_OR_2L                4
#define DP_SPG_NOR_2L               5
#define DP_SPG_XOR_2L               6
#define DP_SPG_XNOR_2L              7

/* *** SPG VIOLATIONS *** */     
#define SPG_COMPARE                 BIT0
#define SPG_DIFF                    BIT1
#define SPG_PARITY                  BIT2
#define SPG_AMI1                    BIT3
/* #define SPG_AMI2                    BIT4 */
#define SPG_ALL_VIOLATIONS          (SPG_COMPARE | SPG_DIFF | SPG_PARITY | SPG_AMI1)
#define SPG_NUM_VIOLATIONS          4

#define SPG_FAIL1                   0
#define SPG_FAIL2                   BIT5

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_AP_SPG_CONST_H  */

