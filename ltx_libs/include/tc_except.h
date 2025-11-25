/* 
 *  tc_except.h -   include file containing ADDRESS constants for
 *                  exception handlers
 */
/*  68000 - specific addresses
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
#define UN_ASGN_2       0x00000034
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
                                      
/* MC68901 Interrupt vectors
 *
 * Note: Gaps in sequence are due to GPIO pins used as outputs
 */
#define MFP_DDTR        0x00000300
#define MFP_VME_BERR    0x00000304
#define MFP_LTO         0x00000308
#define MFP_TD          0x00000310
#define MFP_TC          0x00000314
#define MFP_TB          0x00000320
#define MFP_XMIT_ERR    0x00000324
#define MFP_XMIT_BE     0x00000328
#define MFP_RCV_ERR     0x0000032c
#define MFP_RCV_FULL    0x00000330
#define MFP_TA          0x00000334
#define MFP_OIRQ        0x00000338
#define MFP_SYSFAIL     0x0000033c

/* LTX TC Specific Addresses
 */
/* Dbif interrupts
 */
#define INT_E0          0x00000380
#define INT_E1          0x00000384
#define INT_E2          0x00000388
#define INT_E3          0x0000038c
#define INT_E4          0x00000390
/* VP interrupts
 */
#define INT_E8          0x000003A0
#define INT_E9          0x000003A4
#define INT_EA          0x000003A8
#define INT_EB          0x000003AC
/* Lbif interrupts
 */
#define INT_F1          0x000003C4
#define INT_F2          0x000003C8
#define INT_F3          0x000003CC
#define INT_F4          0x000003D0
#define INT_F5          0x000003D4
#define INT_F6          0x000003D8
#define INT_F7          0x000003DC

#define INT_FA          0x000003E8
#define INT_FB          0x000003EC
#define INT_FC          0x000003F0
#define INT_FD          0x000003F4
#define INT_FF          0x000003FC

#define INT_B5          0x000002D4
#define INT_B6          0x000002D8
#define INT_B7          0x000002DC
#define INT_B8          0x000002E0
#define INT_B9          0x000002E4
#define INT_BA          0x000002E8

/* EXCEPTION CODES USED BY THE INTERRUPT HANDLERS
 */
#define TM_INT          0x0001
#define LBIF_GPIB_INT   0x0002
#define VCT_RD_INT      0x0003
#define DMA_DONE        0x0004
#define F4_INT          0x0005
#define TM_NMI          0x0006
#define EBUS_CABLE_INT  0x0007
#define EBUS_TIMEOUT    0x0008
#define DMA_ERROR       0x0009
#define BUS_ARB_ERROR   0x000A
#define ILLEGAL_VME_INT 0x000F
#define VP_DONE         0x0010
#define VP_ERROR        0x0011
