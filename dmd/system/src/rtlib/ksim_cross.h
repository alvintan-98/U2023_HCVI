/*
 * Declarations used on Sun/Solaris, PC/Linux, NT, and Tester Controller 
 * for Kalos2 Verilog Simulation.
 *
 * This file must be written in ANSI C.
 */


#define KSIM_PORT  4000
#define MAXNUMETX  4

#define CMD_NONE       0
#define CMD_READ       1
#define CMD_WRITE      2
#define CMD_MODIFY     3
#define CMD_QUIT       4
#define CMD_BURSTREAD  5
#define CMD_BURSTWRITE 6
#define CMD_SS_OPEN    7
#define CMD_SS_ON      8
#define CMD_SS_OFF     9
#define CMD_SS_CLOSE   10

/*
 * Verilog codes from tb_top.v
 */
#define V_ASIC_ID_1    0
#define V_ASIC_ID_ALL  3

#define V_SLICE_ID_1   0
#define V_SLICE_ID_2   1
#define V_SLICE_ID_3   2
#define V_SLICE_ID_4   3
#define V_SLICE_ID_5   4
#define V_SLICE_ID_6   5
#define V_SLICE_ID_7   6
#define V_SLICE_ID_8   7
#define V_SLICE_ID_9   8
#define V_SLICE_ID_10  9
#define V_SLICE_ID_11  10
#define V_SLICE_ID_12  11
#define V_SLICE_ID_13  12
#define V_SLICE_ID_14  13
#define V_SLICE_ID_15  14
#define V_SLICE_ID_16  15
#define V_SLICE_ID_17  16
#define V_SLICE_ID_18  17

#define V_SLICE_ID_NOMCAST 29
#define V_SLICE_ID_MCAST   30
#define V_SLICE_ID_ALL     31

#define V_ASIC_OMNI    0
#define V_ASIC_IC      1
#define V_ASIC_MCFPGA  2
#define V_ASIC_BIF     3
#define V_ASIC_ALL     7
#define V_ASIC_NA      100

