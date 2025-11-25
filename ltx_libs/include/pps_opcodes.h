#ifndef PPS_OPCODES_H
#define PPS_OPCODES_H

/*  pps_opcodes.h
 *
 *  Revision:
 *
 *  98-02-16    rtp Created from pvi_opcodes and the design spec
 *
 */

typedef enum { PPS_FILTER_DEFAULT = 0,
	       PPS_V_FILTER_ON    = 1,
               PPS_V_FILTER_OFF   = 2,
               PPS_I_FILTER_ON    = 3,
               PPS_I_FILTER_OFF   = 4 } ePPS_FILTER_MODE;

typedef enum { PPS_NO_CHAN_OR_PIN = 0,
               PPS_ON_CHAN        = 1,
               PPS_ON_PIN         = 2,
               PPS_ON_ALL_CHAN    = 3 } ePPS_PIN_CHAN;

typedef enum { PPS_UNDEF_SEQ_LABEL   = 0,
               PPS_WORD_SEQ_LABEL    = 1,
               PPS_TEXT_SEQ_LABEL    = 2,
               PPS_VD_TEXT_SEQ_LABEL = 3 } ePPS_SEQ_LABEL_TYPE;

#define PPS_START_NO_FIFO_READ         0x8000 /* used with ePPS_SEQ_LABEL_TYPE */

/* set pps chan <i> voltage loop for */
typedef enum { PPS_INVALID_LOOP_COMP = 0,
               PPS_MIN_RISE_TIME     = 1,
               PPS_MIN_SETTLING_TIME = 2,
               PPS_MIN_OVERSHOOT     = 3,
               PPS_VCC_MODE          = 4,
               PPS_MIN_R_LOAD        = 5 } ePPS_VLOOP_COMP;

/* set pps flag   */
typedef enum { PPS_FLAG_HIGH        = 1,
               PPS_FLAG_LOW         = 2,
               PPS_FLAG_LOW_TO_HIGH = 4,
               PPS_FLAG_HIGH_TO_LOW = 8 } ePPS_FLAG;

/* power pps */
typedef enum { PPS_TRACE_OFF = 0,
               PPS_TRACE_ON  = 1 } ePPS_TRACE;

/* connect pps chan <i> ls/hs/ms */
typedef enum { PPS_SENSE_ERROR  = 0,
               PPS_SENSE_LOCAL  = 1,
               PPS_SENSE_REMOTE = 2,
               PPS_DISCO_MS     = 3 } ePPS_SENSE;

typedef enum { PPS_NO_SENSE      = 1,
               PPS_LOW_SENSE     = 2,
               PPS_HIGH_SENSE    = 3,
               PPS_MS_SENSE      = 4,
               PPS_MEASURE_SENSE = 5 } ePPS_FIRST_SENSE;

/* load pps cal factors */
typedef enum { PPS_RD_WR_SERIAL_REG    = 0,
               PPS_RD_WR_FPGA_REG      = 1,
               PPS_RD_WR_SEQUENCER_REG = 2,
               PPS_RD_WR_SEQUENCER_MEM = 3,
               PPS_RD_WR_TRIGGER_MEM   = 4,
               PPS_RD_WR_TEMPERATURE   = 5 } eCTRL_SERIAL_REG;

/* load pps cal factors */
typedef enum { PPS_ACTUAL_CALS  = 1,
               PPS_NOMINAL_CALS = 2 } eCAL_NOM_ACT;

typedef enum { PPS_HEAD_AMP_CALS     = 1,
               PPS_HEAD_DVM_CALS     = 2,
               PPS_ALL_HEAD_AMP_CALS = 3,
               PPS_PMPC_CALS         = 4,
               PPS_PMPC_SNUM_CALS    = 8,
               PPS_ALL_PMPC_CALS     = 0xc,
               PPS_ALL_CALS          = 0xf,
               PPS_PMPC_ID_EEPROM    = 0x10,
	       PPS_QUIESCENT_SETTINGS= 0x20 } ePPS_CAL_HEAD_RAIL;

/* read pps ... sequencer memory into <lwexpr> */
typedef enum { PPS_USED_SEQ_MEM   = 1,
               PPS_UNUSED_SEQ_MEM = 2 } ePPS_SEQ_MEM;

/* measure pps chan <i> ... into local  */
typedef enum { PPS_SINGLE_MEAS  = 1,
               PPS_AVG_MEAS     = 2,
               PPS_INDEXED_MEAS = 3 } ePPS_MEAS_TYPE;

typedef enum { PPS_CHAN_IMAX   = 1,
               PPS_CHAN_VMAX   = 2,
               PPS_CHAN_NO_MAX = 3 } ePPS_IV_MAX;

typedef enum { PPS_CHAN_ILOOP_RMIN    = 1,
               PPS_CHAN_ILOOP_NO_RMIN = 2 } ePPS_ILOOP_RMIN;

typedef enum { PPS_MEAS_RAW_POINTS = 1,
               PPS_MEAS_RAW_AVG    = 2 } ePPS_MEAS_AV_RAW;

typedef enum { PPS_DISABLE_CMD = 0,
               PPS_ENABLE_CMD  = 1,
               CPS_DISABLE_CMD = 2,
               CPS_ENABLE_CMD  = 3 } ePPS_ENABLE_CMD;

typedef enum { PPS_HIGH_V_DISABLED = 0,
               CPS_NOT_PPS_PRESENT = 1,
               PPS_NOT_ALLOWED     = 2,
               PPS_HIGH_V_ENABLED  = 3 } ePPS_HV_MODE;

#define EN_DISABLE_ALARMS         4
#define EN_DISABLE_RAW            8
#define EN_DISABLE_ISHARE      0x10
#define EN_DISABLE_CAP_COMP    0x20
#define EN_DISABLE_I_LIMIT_DAC 0x40
#define EN_DISABLE_QUIESC_DAC  0x80
#define EN_DISABLE_INTERLOCK  0x100
#define EN_DISABLE_ALARM_INT  0x200
#define EN_DISABLE_FAULT_INT  0x400
#define EN_DISABLE_HW_FAULT   0x800
#define EN_DISABLE_FVI_MI_RNG_REG (0x1000)   /* register 0x21 */
#define EN_DISABLE_TEMP_FAULT 0x2000   

typedef enum { PPS_CONTINUOUS_MODE = 1,
               PPS_PULSE_MODE      = 2,
               PPS_IDDQ_MODE       = 3,
               PPS_I_NORMAL_MODE   = 4 } ePPS_PULSE_MODE;

typedef enum { PPS_AS_INDEPENDENT = 1,
               PPS_AS_PARALLEL    = 2,
               PPS_AS_SERIES      = 4,
               PPS_MIXED_SIZES    = 8 } ePPS_MULTI_CHAN;

typedef enum { PPS_GATE_OFF_HIZ_T = 1,
               PPS_GATE_OFF_LOZ_T = 2,
               PPS_GATE_ON_T      = 3 } ePPS_AMP_GATE_TOK;

typedef enum { PPS_RAIL_GATE_OFF = 0,
               PPS_RAIL_GATE_ON  = 1 } ePPS_RAIL_GATE;

typedef enum { PPS_RAIL_PWR_OFF = 0,
               PPS_RAIL_PWR_ON  = 1 } ePPS_RAIL_PWR;

typedef enum { PPS_MODE_FI =     1,
               PPS_MODE_FV =     2,
               PPS_MODE_FV_VCC = 3 } ePPS_FORCE_MODE;

typedef enum { PPS_SEQ_CLK_SYS = 1,
               PPS_FLAG_SYS    = 2 } ePPS_PM_CONN;

typedef enum { PPS_PM_CLK_SET  = 2,
               PPS_EXT_TRIGGER = 4 } ePPS_EXT_TRIG_SRC;

typedef enum { PPS_VERNIER = 1,
               PPS_DAC     = 2,
               PPS_FILTER  = 3,
               PPS_CAL_CON = 4,
               PPS_DELAY   = 5,
               PPS_RANGES  = 6 } ePPS_CTRL;

typedef enum { PPS_SOURCE  = 1,
               PPS_MEASURE = 2,
               PPS_SUPPLY  = 3 } ePPS_SRC_MEAS;

typedef enum { PPS_CBIT_OFF = 0,
               PPS_CBIT_ON  = 1 } ePPS_CBIT;

typedef enum { PPS_I_MODE    = 1,
               PPS_V_MODE    = 2,
               PPS_V_I_MODE  = 3,
               PPS_MS_MODE   = 4,
               PPS_MS_I_MODE = 5 } ePPS_MEAS_WHAT;

typedef enum { PPS_RELAY_OPEN   = 0,
               PPS_RELAY_CLOSED = 1 } ePPS_RELAY;

typedef enum { PPS_CONTROL_INT     = 0,
               PPS_CONTROL_EXT     = 1,
               PPS_CONTROL_EXT_INT = 2,
               PPS_CONTROL_GND     = 3 } ePPS_CONTROL;

typedef enum { PPS_SITE_ENABLED  = 0,
               PPS_SITE_DISABLED = 1 } eSITE_DISABLE;

typedef enum { SEQ_NOT_VALID          = 1,
               SEQ_UNDER_CONSTRUCTION = 2,
               SEQ_VALID              = 3 } eSEQ_VALIDITY;

typedef enum { PPS_NON_CAL_STMT         = 0,
               PPS_DISCO_MS_STMT        = 1,
               PPS_CAL_STMT             = 2,
               PPS_CONN_HOT_SW_STMT     = 3,
               PPS_CONN_HOT_SW_OPT_STMT = 4 } eCAL_STMT;

typedef enum { CAL_END            = 0,

/* The per module connects KEEP TOGETHER AND FIRST */
               CAL_CALBUS_HF_HRET = 1,
               CAL_CALBUS_HF_LF   = 2,
               CAL_CALBUS_HF_OPEN = 3,
               CAL_CALBUS_LF_HRET = 4,
               CAL_CALBUS_LF_OPEN = 5,

/* The per channel connects KEEP TOGETHER */
               CAL_AMM_HS_DVM     = 6, /* KEEP this FIRST of per channel connects */
               CAL_AMM_HS_OPEN    = 7,
               CAL_AMM_LF_DVM     = 8,
               CAL_AMM_LF_OPEN    = 9,
               CAL_AMM_LS_DVM     = 10,
               CAL_AMM_LS_OPEN    = 11,
               CAL_HF_DVM         = 12,
               CAL_HF_OPEN        = 13,
               CAL_HF_LF_CALBUS   = 14,
               CAL_HF_LF_OPEN     = 15,
               CAL_HS_CALBUS      = 16,
               CAL_HS_LOCAL       = 17,
               CAL_HS_ZERO_A      = 18,
               CAL_LF_DVM         = 19,
               CAL_LF_OPEN        = 20,
               CAL_LS_CALBUS      = 21,
               CAL_LS_LOCAL       = 22,
               CAL_MS_CALBUS      = 23,
               CAL_MS_OPEN        = 24,
               CAL_SRC_DAC        = 25,
               CAL_SRC_NEG_REF    = 26,
               CAL_SRC_POS_REF    = 27,
               CAL_HS_OPEN        = 28,
               CAL_LS_CALBUS_LCL  = 29,
               CAL_HS_CALBUS_LCL  = 30,
	       CAL_HF_LF_CALBUS_DVM = 31,
	       CAL_HF_LF_REMOTE   = 32,
	       CAL_HS_REMOTE      = 33,
	       CAL_LS_REMOTE      = 34,
	       CAL_LF_GND         = 35,
               CAL_DUMMY          = 36 } eCAL_SUB_TYPE;

typedef enum { CAL_GROUP_NONE   = 0,
               CAL_GROUP_CALBUS = 1,
               CAL_GROUP_OTHER  = 2 } ePPS_CAL_GROUP;

typedef enum { PPS_LOAD_COMP_T1         = 1,
               PPS_LOAD_COMP_T2         = 2,
               PPS_LOAD_COMP_GAIN       = 4,
               PPS_LOAD_COMP_CAL_CAP_ON = 8,
               PPS_LOAD_COMP_T2_DC      = 16 } ePPS_LOAD_COMP_FLAGS;


#define PPS_FI_STMT                 0x0001
#define PPS_MI_STMT                 PPS_FI_STMT

#define PPS_FV_STMT                 0x0002
#define PPS_MV_STMT                 PPS_FV_STMT

#define PPS_F_STMT_MAX              0x0004

#define PPS_F_STMT_WORD_VAL         0x0008 /* same as PPS_WORD_VAL and ST_WORD */

#define PPS_F_STMT_MEAS_I           0x0010
#define PPS_F_STMT_MEAS_I_MAX       (PPS_F_STMT_MEAS_I*2)

#define PPS_F_STMT_MEAS_V           0x0040
#define PPS_F_STMT_MEAS_V_MAX       (PPS_F_STMT_MEAS_V*2)

#define PPS_F_STMT_MEAS_MS          0x0100
#define PPS_F_STMT_MEAS_MS_MAX      (PPS_F_STMT_MEAS_MS*2)

#define PPS_F_STMT_MEAS_POS_RAIL    0x0400
#define PPS_F_STMT_MEAS_POS_RAIL_MAX (PPS_F_STMT_MEAS_POS_RAIL*2)

#define PPS_F_STMT_MEAS_NEG_RAIL    0x1000
#define PPS_F_STMT_MEAS_NEG_RAIL_MAX (PPS_F_STMT_MEAS_NEG_RAIL*2)

#define PPS_F_STMT_MEAS             0x4000

#define PPS_F_STMT_NO_HOLD         0x10000

#define PPS_F_STMT_LW_COMP         0x20000

#define PPS_F_STMT_MEAS_MSV_MAX     (PPS_F_STMT_MEAS_V_MAX|PPS_F_STMT_MEAS_MS_MAX)

#define PPS_RECHARGE_PERCENT 0x0001
#define PPS_RECHARGE_TIMEOUT 0x0002

/* used to tell the hardware what to measure */
#define PPS_MEASURE_VOLTS    (0x1 << 5)
#define PPS_MEASURE_AMPS     (0x2 << 5)
#define PPS_MEASURE_AVERAGE  (0x4 << 5)
#define PPS_MEASURE_INTO_LCL (0x8 << 5)
#define PPS_MEASURE_INDEXED (0x10 << 5)
#define PPS_MEASURE_IDDQ    (0x20 << 5)
#define PPS_MEASURE_INDEXED_FOR (0x40 << 5)
#define PPS_WAIT_NO_INTO_BOOL (0x80 << 5)
#define PPS_MEASURE_MS      (0x100 << 5)

#define SEQUENCER_WAIT_RESOLUTION 10.0e-6

#define RECHARGE_WAIT_RESOLUTION  50.0e-6
#define DEFAULT_RECHARGE_WAIT    100.0e-3

/*********************************************************************************/

#define PPS_ARRAY_VAL                     0x8000

#define PPS_NO_DATA_VAL                   0x0000

#define PPS_BYTE_VAL                      0x0080
#define PPS_BYTE_ARRAY_VAL                0x8080
#define PPS_WORD_VAL                      0x0008
#define PPS_WORD_ARRAY_VAL                0x8008
#define PPS_INT_VAL                       0x0002
#define PPS_INT_ARRAY_VAL                 0x8002
#define PPS_SHORT_VAL                     0x0004
#define PPS_SHORT_ARRAY_VAL               0x8004
#define PPS_LWORD_VAL                     0x0010
#define PPS_LWORD_ARRAY_VAL               0x8010
#define PPS_FLOAT_VAL                     0x0020
#define PPS_FLOAT_ARRAY_VAL               0x8020
#define PPS_FLT_VAL                       0x0020
#define PPS_FLT_ARRAY_VAL                 0x8020

#define PPS_FLT_PAIR_VAL                  0x4020

#define PPS_CALBUS_HF_OPT     0x1
#define PPS_CALBUS_LF_OPT     0x2

#define PPS_CALBUS_OPT_MASK   0x3

#define PPS_CALBUS_NUM          2

#define PPS_FIRST_CAL_BIT     0x4
#define PPS_CAL_AMM_HS_OPT    0x4
#define PPS_CAL_AMM_LF_OPT    0x8
#define PPS_CAL_AMM_LS_OPT   0x10
#define PPS_CAL_HF_OPT       0x20
#define PPS_CAL_HF_LF_OPT    0x40
#define PPS_CAL_LF_OPT       0x80
#define PPS_CAL_HS_OPT      0x100
#define PPS_CAL_LS_OPT      0x200
#define PPS_CAL_MS_OPT      0x400
#define PPS_CAL_VALUE_OPT   0x800

#define PPS_CAL_OPT_MASK    0xffc

#define PPS_CAL_NUM            10

#endif  /* PPS_OPCODES_H */
