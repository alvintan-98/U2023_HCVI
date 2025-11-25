#ifndef PPS_SEQ_DATA_H
#define PPS_SEQ_DATA_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998 LTX Corporation
 *
 *
 *  PPS_SEQ_DATA.H -- header file for pps
 *
 *  Revision:
 *    
 *    1998/02/18    rtp created from pvi_seq_data.h and the design spec
 *
 */

typedef union
    {
    PPS_MEAS *pchan;
    LWORD    *pcbits;
    } PPS_SEQ_MEAS_PTR;

/* define Cell OP codes */

#define CELL_WAIT_MIN                            0.0            /* seconds */
#define CELL_WAIT_MAX                            3.2            /* seconds */
#define CELL_WAIT_MAX_TICKS             0x01ffffff
#define CELL_WAIT_SECONDS_PER_TICK               100.0e-9         /* 100 ns */

#define GATE_CELL_HOLD_ON                        6.4e-6           /* seconds */
#define GATE_CELL_CHANGE                        12.8e-6           /* seconds */
#define GATE_CELL_DELAY                        100.0e-6           /* seconds */
#define GATE_CELL_WAIT_MIN    (GATE_CELL_HOLD_ON+GATE_CELL_CHANGE+GATE_CELL_DELAY)

#define CELL_DLY_MIN                             3.0e-6         /* 3 us */
#define CELL_DLY_MIN_TICKS              3
#define CELL_DLY_MAX                             6.5535e-3      /* 6.5535 ms */
#define CELL_DLY_MAX_TICKS              5000 /* 0.5 ms 0x0000ffff/6.5535 */
#define CELL_DLY_SECONDS_PER_TICK                 50.0e-9       /* 50 ns */

/* Define the DATA FIFO fields, masks */      
                       
typedef enum { DATA_FIFO_SINGLE = 0,
               DATA_FIFO_AVG    = 1,
               DATA_FIFO_INDEX  = 2,
               DATA_FIFO_CBIT   = 3 } ePPS_FIFO_CMD;

typedef enum { DATA_FIFO_V_TYPE  = 1,
               DATA_FIFO_I_TYPE  = 2,
               DATA_FIFO_VI_TYPE = 3 } ePPS_FIFO_TYPE;

#endif  /* PPS_SEQ_DATA_H */
