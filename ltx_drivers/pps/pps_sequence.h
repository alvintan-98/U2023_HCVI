#ifndef PPS_SEQUENCE_H
#define PPS_SEQUENCE_H

/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998 LTX Corporation
 *
 *
 *  PPS_SEQUENCE.H -- header file for pps
 *
 *  Revision:
 *              
 *  98-02-18    rtp     Created file from pvi_sequence.h and the design spec
 */

/* SEQUENCER DEFINITIONS */

#define  SEQ_CMD_MASK   0xC1000000
#define  LD_CMD_MASK    0xF0000000
#define  TYPE_0_HALT_MASK 0xFF0000

#define  CMD_SEQ_REQ_HALT  0xF0000
#define  CMD_SEQ_HALT   0xFFFF0000

#define  WR_REG_CMD     0x41000000
#define  RD_REG_CMD     0x81000000
#define  WR_LVAR_CMD    0x01000000

#define  REG_SHIFT              16

#define  LD_CMD         0xC0000000

#define  LD_AR0I         (0 << 25)
#define  LD_AR1I         (1 << 25)
#define  LD_PCA0         (2 << 25)
#define  LD_PCA1         (3 << 25)
#define  LD_TIM0         (4 << 25)
#define  LD_TIM1         (5 << 25)
#define  LD_CTR0         (6 << 25)
#define  LD_CTR1         (7 << 25)

#define  WAIT_JMP_CMD   0xE0000000

#define  SEQ_CLK_PULSE    (1 << 8)
#define  SET_RESET_FLAG   (1 << 9)

#define  CPU_RESET_FLAG   (1 << 15)
#define  CPU_SET_FLAG     (1 << 14)

#define  RESET_FLAG      ((1 << 24) | SET_RESET_FLAG)
#define  SET_FLAG        ((1 << 25) | SET_RESET_FLAG)
#define  STROBE_RANK_TWO (1 << 26)

#define  RELOAD_NOT      (0 << 22)
#define  RELOAD_TIM0     (1 << 22) 
#define  RELOAD_TIM1     (2 << 22)
#define  RELOAD_BOTH_TIM (3 << 22)

#define  WAIT_NOT        (0 << 20)
#define  WAIT_TIM0       (1 << 20)
#define  WAIT_TIM1       (2 << 20)
#define  WAIT_EXT        (3 << 20)

#define  INC_PC          (0 << 18)
#define  DBNZ_CTR0       (1 << 18)
#define  DBNZ_CTR1       (2 << 18)
#define  BRANCH          (3 << 18)

#define  PC_INC          (0 << 16)
#define  AR0             (1 << 16)
#define  AR1             (2 << 16)
#define  EXT_REG         (3 << 16)

#define  EVENT_0         (1 <<  8)
#define  EVENT_1         (1 <<  9)
#define  EVENT_2         (1 << 10)
#define  EVENT_3         (1 << 11)
#define  EVENT_4         (1 << 12)
#define  EVENT_5         (1 << 13)
#define  EVENT_6         (1 << 14)
#define  EVENT_7         (1 << 15)

/* external wait selections */
#define  PPS_FLAG_0       (1 << 0)
#define  PPS_FLAG_1       (1 << 1)
#define  PPS_FLAG_2       (1 << 2)
#define  PPS_FLAG_3       (1 << 3)
#define  EXT_TRIG_W       (1 << 4)
#define  INVERT_WAIT     (1 << 15)

/* USED INTERNALLY BY THE DRIVER FOR PULSE
   CANNOT CONFLICT WITH THE ABOVE BITS */
#define  EXT_TRIG_PULSE_FLAG (1 << 5)

#define  CMD_LD_SEQ_COUNT  (LD_CMD       | LD_CTR0 )
#define  CMD_LD_SEQ_BEGIN  (LD_CMD       | LD_PCA0 )

#define  CMD_SET_FLAG_N    (WAIT_JMP_CMD | SET_FLAG )
#define  CMD_CLR_FLAG_N    (WAIT_JMP_CMD | RESET_FLAG )

#define  CMD_SET_FRC_DAC   (WR_REG_CMD   | (FORCE_DAC << REG_SHIFT) )

#define  CMD_LD_MEAS_COUNT (LD_CMD       | LD_CTR1 )
#define  CMD_LD_MEAS_DELAY (LD_CMD       | LD_TIM1 )
#define  CMD_LD_MEAS_BEGIN (LD_CMD       | LD_PCA1 )
#define  CMD_MEAS_WAIT     (WAIT_JMP_CMD | WAIT_TIM1 | RELOAD_TIM1 )
#define  CMD_MEAS_LOOP     (WAIT_JMP_CMD | DBNZ_CTR1 | AR1 )
#define  CMD_LD_CELL_WAIT  (LD_CMD       | LD_TIM0 )
#define  CMD_CELL_WAIT     (WAIT_JMP_CMD | WAIT_TIM0 )
#define  CMD_END_OF_SEQ    (WAIT_JMP_CMD | DBNZ_CTR0 | AR0 )

#define SOFT_ABORT 0xFF

/* SEQUENCER STRUCTURES */

/* Define Sequencer Cell Types */
typedef enum {PPS_SEQ_UNDEFINED           = 0x0000
    /* Keep these here */
             ,PPS_CELL_EMPTY              = 0x0001
             ,PPS_SEQ_CHAN_GATE           = 0x0002

             ,PPS_SEQ_CHAN_FVI            = 0x0004
             ,PPS_SEQ_CBIT_SET            = 0x0008
             ,PPS_SEQ_FLAG                = 0x0010

    /* Keep these in the middle */
             ,PPS_SEQ_CHAN_MVI            = 0x0020
             ,PPS_SEQ_CHAN_MVI_AVE        = 0x0040
             ,PPS_SEQ_CHAN_MVI_INDEXD_RPT = 0x0080

    /* Keep these last */
             ,PPS_SEQ_WAIT                = 0x0100
             ,PPS_SEQ_COND_WAIT           = 0x0200
             ,PPS_SEQ_EOC                 = 0x0400
             ,PPS_SEQ_EOS                 = 0x0800
             } eSEQ_CELL_TYPE;

/* Define Sequencer Cell Argument Structures */

/* SEQUENCER GATE CHANNEL */
typedef struct
    {
   ePPS_AMP_GATE on_off;
    } PPS_SEQ_GATE_CELL;

/* SEQUENCER SET CHANNEL FORCE [VI] */
typedef struct
    {             
    LCOUNT  dac_code;
    } PPS_SEQ_FORCE_CELL;
            
/* SEQUENCER MEASURE CHANNEL [VI] INTO LOCAL*/
typedef struct
    {
    LWORD          lcl_var_num;
    LCOUNT         meas_ave;
    LCOUNT         seq_meas_ticks;
    LWORD          seq_meas_v_i;
   ePPS_MEAS_TYPE  seq_meas_sing_indx_ave;
    } PPS_SEQ_MEAS_CELL;

/* SEQUENCER SET CBIT */
typedef struct
    {
    LWORD cbit_val;  /* set or clear */
    } PPS_SEQ_CBIT_CELL;

/* SEQUENCER SET FLAG */
typedef struct                                                       
    {
    LWORD state;
    } PPS_SEQ_FLAG_CELL;

/* SEQUENCER WAIT */
typedef struct
    {
    LCOUNT ticks;    /* 'set pps seq wait <fexpr>' - convert fexpr to LCOUNT ticks */
    LWORD  condition;
    } PPS_SEQ_WAIT_CELL;

/* Now, tie it all together */
typedef struct
    {
    eSEQ_CELL_TYPE cell_type;
    LWORD          chan_num;
    union
        {
        PPS_SEQ_GATE_CELL   sg_cell;
        PPS_SEQ_FORCE_CELL  sf_cell;
        PPS_SEQ_MEAS_CELL   sm_cell;
        PPS_SEQ_CBIT_CELL   scb_cell;
        PPS_SEQ_FLAG_CELL   sfl_cell;
        PPS_SEQ_WAIT_CELL   sw_cell;
         } cell_data ;
    } PPS_SEQ_CELL;


#endif /* PPS_SEQUENCE_H */

