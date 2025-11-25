#ifndef PPS_FP_EXCEPT_H
#define PPS_FP_EXCEPT_H
/* 
 *  pps_except.h -   include file containing ADDRESS constants for
 *                  exception handlers
 *
 *  Revision History:
 *
 *      02/05/92    pk  ported to PPS subsystem from tc
 */
/*  68030 - specific addresses
 */
#define RESET_SSP       0x00000000
#define RESET_PC        0x00000004
#define BUS_ERROR       0x00000008
#define ADDR_ERROR      0x0000000C
#define ILL_INST        0x00000010
#define ZERO_DIV        0x00000014
#define CHK_INST        0x00000018
#define TRAPV_INST      0x0000001C
#define PRIV_VIOL       0x00000020
#define TRACE           0x00000024
#define LN_1010EM       0x00000028
#define LN_1111EM       0x0000002C
#define UN_ASGN_1       0x00000030
#define CO_PROC_PROTO   0x00000034
#define FORMAT_ERR      0x00000038
#define UNINIT_INT      0x0000003C
#define SPURIOUS        0x00000060
#define AUTO_1          0x00000064
#define AUTO_2          0x00000068
#define AUTO_3          0x0000006C
#define AUTO_4          0x00000070
#define AUTO_5          0x00000074
#define AUTO_6          0x00000078
#define AUTO_7          0x0000007C
#define TRAP_0          0x00000080
#define TRAP_1          0x00000084
#define TRAP_2          0x00000088
#define TRAP_3          0x0000008C
#define TRAP_4          0x00000090
#define TRAP_5          0x00000094
#define TRAP_6          0x00000098
#define TRAP_7          0x0000009C
#define TRAP_8          0x000000A0
#define TRAP_9          0x000000A4
#define TRAP_10         0x000000A8
#define TRAP_11         0x000000AC
#define TRAP_12         0x000000B0
#define TRAP_13         0x000000B4
#define TRAP_14         0x000000B8
#define TRAP_15         0x000000BC

/* MC68881 Floating-Point Coprocessor Exception Vectors
 */                    
#define FP_BAD_BRANCH   0x000000C0
#define FP_INEXACT_RES  0x000000C4
#define FP_DIV_BY_ZERO  0x000000C8
#define FP_UNDERFLOW    0x000000CC
#define FP_BAD_OPERAND  0x000000D0
#define FP_OVERFLOW     0x000000D4
#define FP_BAD_NUM      0x000000D8
                                    
#endif  /* PPS_FP_EXCEPT_H */
