/*
 *             Copyright 1985, LTX Corporation, Westwood, MA
 */
/* tc_vct_rd.h  -   header defining constants used in multicast
 *                  and vectored reading functions in TC
 */

/* constants to be put in the TM`s vector mask for specific bits.
 */                                

#define LOGIC_0         0x00
#define LOGIC_1         0x08

#define TM_RDY_OFF      0x20
#define XTRA_HS2_OFF    0x21
#define XTRA_HS1_OFF    0x22
#define TM_MEM_RDY_OFF  0x23
#define SEND_RDY_OFF    0x24
#define RCV_RDY_OFF     0x25
#define AP_RDY_OFF      0x26
#define COOK_RDY_OFF    0x27
#define ALARM_OFF       0x28
#define NMI_OFF         0x29
#define MSK_INT_OFF     0x2A
#define NXT_LVL_OFF     0x2B
#define BIN_RSLT_OFF    0x2C
#define TM_BAD_OFF      0x2D
#define XTRA_ST1_OFF    0x2E
#define XTRA_ST2_OFF    0x2F

#define TM_RDY_ON       0x30
#define XTRA_HS2_ON     0x31
#define XTRA_HS1_ON     0x32
#define TM_MEM_RDY_ON   0x33
#define SEND_RDY_ON     0x34
#define RCV_RDY_ON      0x35
#define AP_RDY_ON       0x36
#define COOK_RDY_ON     0x37
#define ALARM_ON        0x38
#define NMI_ON          0x39
#define MSK_INT_ON      0x3A
#define NXT_LVL_ON      0x3B
#define BIN_RSLT_ON     0x3C
#define TM_BAD_ON       0x3D
#define XTRA_ST1_ON     0x3E
#define XTRA_ST2_ON     0x3F

#define VR_BIT_ON       0x10
#define ALL_VR_BITS     0x3F



