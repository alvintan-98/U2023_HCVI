#ifndef VECTORS_H
#define VECTORS_H
/********************************************************************
 *                                                                  *
 *  VECTORS.H                                                       *
 *                                                                  *
 *  Revision: Thursday, July 12,  1984   4:57:27 pm (EDT)           *
 *            Friday, December 8, 1989   4:22:07 pm (EDT) JEZ       *
 *                                                                  *
 *  vectors.h - contains addr definitions of 68k exception vectors  *
 *                                                                  *
 ********************************************************************
 */
/*  VECTOR NUMBER DEFINITIONS
 */
#define  RESET_SSP_NO    0
#define  RESET_PC_NO     1
#define  BUS_ERROR_NO    2
#define  ADDR_ERROR_NO   3
#define  ILL_INST_NO     4
#define  ZERO_DIV_NO     5
#define  CHK_INST_NO     6
#define  TRAPV_INST_NO   7
#define  PRIV_VIOL_NO    8
#define  TRACE_NO        9
#define  LN_1010EM_NO   10
#define  LN_1111EM_NO   11
#define  UNINIT_INT_NO  15
#define  SPURIOUS_NO    24
#define  AUTO_1_NO      25
#define  AUTO_2_NO      26
#define  AUTO_3_NO      27
#define  AUTO_4_NO      28
#define  AUTO_5_NO      29
#define  AUTO_6_NO      30
#define  AUTO_7_NO      31
#define  TRAP_0_NO      32
#define  TRAP_1_NO      33
#define  TRAP_2_NO      34
#define  TRAP_3_NO      35
#define  TRAP_4_NO      36
#define  TRAP_5_NO      37
#define  TRAP_6_NO      38
#define  TRAP_7_NO      39
#define  TRAP_8_NO      40
#define  TRAP_9_NO      41
#define  TRAP_10_NO     42
#define  TRAP_11_NO     43
#define  TRAP_12_NO     44
#define  TRAP_13_NO     45
#define  TRAP_14_NO     46
#define  TRAP_15_NO     47
#define  USER_INT_NO    64
#define  PORT_H1_NO     64
#define  PORT_H2_NO     65
#define  PORT_H3_NO     66
#define  PORT_H4_NO     67
#define  TMR_INT_NO     68


/*  VECTOR ADDRESS DEFINITIONS
 */
#ifdef SIM

#ifdef _LTX_CXX
extern "C" 
    {
#endif
extern   LWORD   vec_bus_error;
extern   LWORD   vec_addr_error;
#ifdef _LTX_CXX
    }
#endif

#define  BUS_ERROR_AD    &(vec_bus_error)
#define  ADDR_ERROR_AD   &(vec_addr_error)
#define  USER_INT_AD     0x00000100

#else

#define  RESET_SSP_AD    0x00000000
#define  RESET_PC_AD     0x00000004
#define  BUS_ERROR_AD    0x00000008
#define  ADDR_ERROR_AD   0x0000000C
#define  ILL_INST_AD     0x00000010
#define  ZERO_DIV_AD     0x00000014
#define  CHK_INST_AD     0x00000018
#define  TRAPV_INST_AD   0x0000001C
#define  PRIV_VIOL_AD    0x00000020
#define  TRACE_AD        0x00000024
#define  LN_1010EM_AD    0x00000028
#define  LN_1111EM_AD    0x0000002C
#define  UNINIT_INT_AD   0x0000003C
#define  SPURIOUS_AD     0x00000060
#define  AUTO_1_AD       0x00000064
#define  AUTO_2_AD       0x00000068
#define  AUTO_3_AD       0x0000006C
#define  AUTO_4_AD       0x00000070
#define  AUTO_5_AD       0x00000074
#define  AUTO_6_AD       0x00000078
#define  AUTO_7_AD       0x0000007C
#define  TRAP_0_AD       0x00000080
#define  TRAP_1_AD       0x00000084
#define  TRAP_2_AD       0x00000088
#define  TRAP_3_AD       0x0000008C
#define  TRAP_4_AD       0x00000090
#define  TRAP_5_AD       0x00000094
#define  TRAP_6_AD       0x00000098
#define  TRAP_7_AD       0x0000009C
#define  TRAP_8_AD       0x000000A0
#define  TRAP_9_AD       0x000000A4
#define  TRAP_10_AD      0x000000A8
#define  TRAP_11_AD      0x000000AC
#define  TRAP_12_AD      0x000000B0
#define  TRAP_13_AD      0x000000B4
#define  TRAP_14_AD      0x000000B8
#define  TRAP_15_AD      0x000000BC
#define  USER_INT_AD     0x00000100
#define  PORT_H1_AD      0x00000100
#define  PORT_H2_AD      0x00000104
#define  PORT_H3_AD      0x00000108
#define  PORT_H4_AD      0x0000010C
#define  TMR_INT_AD      0x00000110

#endif


#endif /* VECTORS_H */
