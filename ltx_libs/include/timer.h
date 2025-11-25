/*
**      Copyright 1984-1994, LTX Corporation, Westwood, MA
**
**  timer.h  - the include file containing the code definitions
**                  for setting/controlling the MC68230 timer.
**
** Revision History:
**  
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-18-91    FLB     Added multiple inclusion protection.
*/
#ifndef TIMER_H
#define TIMER_H

#include "include/ltx_std.h"

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 


typedef struct
    {
    WORD  port_genl_cntl_reg ;        /* 00 */
    WORD  port_serv_req_reg ;         /* 02 */
    WORD  A_data_dir_reg ;            /* 04 */
    WORD  B_data_dir_reg ;            /* 06 */
    WORD  C_data_dir_reg ;            /* 08 */
    WORD  port_int_vector_reg ;       /* 0A */
    WORD  A_cntl_reg ;                /* 0C */
    WORD  B_cntl_reg ;                /* 0E */
    WORD  A_data_reg ;                /* 10 */
    WORD  B_data_reg ;                /* 12 */
    WORD  A_alt_reg ;                 /* 14 */
    WORD  B_alt_reg ;                 /* 16 */
    WORD  C_data_reg ;                /* 18 */
    WORD  port_status_reg ;           /* 1A */
    LWORD junk              ALIGN_WORD;
    WORD  timer_cntl_reg ;            /* 20 */
    WORD  timer_ivct_reg ;            /* 22 */
    WORD  junk1 ;                     
    WORD  ctr_high_preld_reg ;        /* 26 */
    WORD  ctr_mid_preld_reg ;         /* 28 */
    WORD  ctr_low_preld_reg ;         /* 2A */
    WORD  junk2 ;
    WORD  high_cnt_reg ;              /* 2E */
    WORD  middle_cnt_reg ;            /* 30 */
    WORD  low_cnt_reg ;               /* 32 */
    WORD  timer_status_reg ;          /* 34 */
    } TIMER_REG_SET;


 
/*  Port General Control Register
 */
#define MODE0           0x00      /* 8 bit unidirectional */
#define IN_ENB_34       0x20
#define IN_ENB_12       0x10
#define HSENSE          0x08     /* 1,2,3 active low, 4 active high */

/*  Port Service Request Register
 */
#define NO_DMA         ~0x40
#define PIRQ_VECTORED   0x18
#define PRI_3412        0x04
#define PRI_3421        0x05
#define PRI_4312        0x06
#define PRI_4321        0x07

/* Port Interrupt Vector Register
 */
#define PORT_INT_VEC   0xE0


/* Port Status Register
 */
#define CLR_INT_1        0x01
#define CLR_INT_2        0x02
#define CLR_INT_3        0x04
#define CLR_INT_4        0x08

#define INT_1            0x01
#define INT_2            0x02
#define INT_3            0x04
#define INT_4            0x08

#define POWER_DOWN_DSP   0x80
#define LVL_7_INT        0x02

/*     Port Control Registers
 */
#define SUBMODE1X        0x80    /* bit I/O */
#define STATUS_INPUT    ~0x10

#define ENB_INT_1        0x02
#define ENB_INT_2        0X04
#define ENB_INT_3        0x02
#define ENB_INT_4        0x04
                          
#define DIS_INT_1       ~0x02
#define DIS_INT_2       ~0X04
#define DIS_INT_3       ~0x02
#define DIS_INT_4       ~0x04                        

/*     Timer Register Constants
 */
#define TOUT_AS_TIRQ         0xA0
#define ZERO_DETECT          0x10
#define EXT_CLK_PRESCALER    0x04
#define EXT_CLK_NO_PRESCALER 0x06
#define TIMER_ENB            0x01
#define TIMER_DIS           ~0x01

#define TIMER_INT_VEC      0xE4
#define ZERO_DETECT_STATUS 0x01
#define MAX_COUNT          0xFF
#define CLEAR_TRS          0x01

#define ACCURACY_ERROR      -1
#define INTERRUPT_ERROR     -2
#define  ALL_OK              0

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* TIMER_H */

