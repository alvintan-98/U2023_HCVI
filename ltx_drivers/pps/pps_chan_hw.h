#ifndef PPS_CHAN_HW_H
#define PPS_CHAN_HW_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1998 LTX Corporation
 *
 *  PPS_CHAN_HW.H -- header file for PPS Head Amp / Return Amp board
 *                      registers
 *
 * Revision History:  
 *
 *  98-02-18    rtp Created from pvi_chan_hw.h
 *
 */

typedef struct
    {
    FLOAT          range_max;
    LWORD          cntrl_val;
   ePPS_VLOOP_COMP loop_val;  /* 1 of PPS_MIN_RISE_TIME, PPS_MIN_SETTLING_TIME, or PPS_MIN_OVERSHOOT */
    } PPS_CHAN_CAP_COMP_DATA;

#define PPS_ABSOLUTE_MAX_DELTA_V  300.0
#define CPS_ABSOLUTE_MAX_DELTA_V    8.0

#define PPS_EXTENDED_CLAMP_VMAX     120.0
#define PPS_CLAMP_VMAX     100.0 /* was before faults and alarms 48.0 */
#define PPS_CLAMP_V_50      50.0
#define CPS_CLAMP_VMAX       8.0
#define CPS_CLAMP_V_2P5      2.5

#define PPS_CLAMP_IMAX      10.0
#define CPS_CLAMP_IMAX       5.0
#define ECPS_CLAMP_IMAX     90.0 

#define ECPS_V_RANGE_MAX     4.0 
#define ECPS_I_RANGE_MAX    90.0 
#define ECPS_FV_RANGE         4  /* 8V range */
#define ECPS_MI_RANGE         17 /* maximum range number */
#define ECPS_ICLAMP_RANGE     3  /* maximum range number */
#define ECPS_ISINK_RANGE      3  /* maximum range number */
#define ECPS_RAIL_POWER_OFFSET  2.0  /* Rail Power dac should be 2.0 V above the force dac  */
#define ECPS_RAIL_POWER_DEFAULT 6.0  /* Rail Power dac should be 6.0V when booster not enabled  */
#define ECPS_RAIL_POWER_HIZ    -2.0  /* Rail Power HIZ value (Full Scale Negative)  */
#define ECPS_RAIL_POWER_LOZ     2.0  /* Rail Power LOZ value (2.0V)  */
#define RAIL_DAC_DELAY          200e-6  /* Rail Power Dac settling delay is 200usec */

#define BOOSTER_FORCE_HIZ       -3.0
#define BOOSTER_FORCE_LOZ       0.0

#define NOMINAL_ISINK_VALUE     5.0
#define BOOSTER_ISINK_OFF      -1.0
#define BOOSTER_ISINK_HIZ       BOOSTER_ISINK_OFF
#define BOOSTER_ISINK_LOZ       NOMINAL_ISINK_VALUE    

#define BOOSTER_ENABLE_POINT 5.0

/* CHANNEL CONSTANTS */
#define PPS_FV_RANGES     9 /* 128V ... 2 V down to 500mV for cal */

#define PPS_MV_RANGES     9 /* 128V ... 500 mV */

#define PPS_FI_RANGES     18 /* 16A ... 122 uA */

#define PPS_MI_RANGES     18 /* 16A ... 122 uA */

#define PPS_MI_SENSE_RES   8 /* 0.025 ... 6553.6 Ohms */

#define PPS_CLAMP_RANGES   4 /* 32A, 16A, 4A, 500 mA */

#define PPS_CLAMP_LIMIT_RANGES   6 /* 16A, 8A, 4A, 2A, 1A, 500 mA */

#define PPS_QUIESCENT_RANGES     3 /* 15V, 63V, 111V */

#define PPS_QUIESCENT_15V     0
#define PPS_QUIESCENT_63V     1
#define PPS_QUIESCENT_111V    2

#define PPS_DVM_VS_VALUES    18
#define PPS_DVM_RS_VALUES     8
#define PPS_DVM_IS_VALUES    36


#define PPS_RNG1   1
#define PPS_RNG2   2
#define PPS_RNG3   3
#define PPS_RNG4   4
#define PPS_RNG5   5
#define PPS_RNG6   6
#define PPS_RNG7   7
#define PPS_RNG8   8
#define PPS_RNG9   9
#define PPS_RNG10 10
#define PPS_RNG11 11
#define PPS_RNG12 12
#define PPS_RNG13 13
#define PPS_RNG14 14
#define PPS_RNG15 15
#define PPS_RNG16 16
#define PPS_RNG17 17
#define PPS_RNG18 18
#define PPS_INVALID_RANGE 99

/* HEAD_FVI_MI_RNG_MODE REG */
#define FMI_0R025                                                                                        0x0003 
#define FMI_0R05                                                                              0x0002
#define FMI_0R2                                                                     0x0001
#define FMI_1R6                                                           0
#define FMI_12R8                                               0x0007
#define FMI_102R4                                  0x0006
#define FMI_819R2                      0x0005
#define FMI_6553R6        0x0004
#define FMI_RANGE_MASK  ( FMI_6553R6 | FMI_819R2 | FMI_102R4 | FMI_12R8 | FMI_1R6 | FMI_0R2 | FMI_0R05 | FMI_0R025 )

#define FV_D16                          0x0008
#define FV_D2                   0x0010
#define FV_X4           0x0020
#define FV_RANGE_MASK ( FV_X4 | FV_D2 | FV_D16 )

#define CHAN_FV_MODE            0
#define CHAN_FI_MODE        0x040
#define CHAN_FI_MODE_1     (0x018)
#define CHAN_FI_MODE_2     (0x038)
#define CHAN_FI_MODE_MASK  ( CHAN_FI_MODE | CHAN_FI_MODE_1 | CHAN_FI_MODE_2 ) 
#define CHAN_FVI_MODE_MASK  0x040

#define DAC_D124_A0                         0x0080
#define DAC_D124_A1           0x0100
#define FVI_RANGE_MASK ( DAC_D124_A1 | DAC_D124_A0 )

#define DAC_D124_D1      DAC_D124_A0
#define DAC_D124_D2      DAC_D124_A1
#define DAC_D124_D4    ( DAC_D124_A0 | DAC_D124_A1 )

#define MI_X124_A0                       0x0200
#define MI_X124_A1         0x0400
#define MI_RANGE_MASK ( MI_X124_A1 | MI_X124_A0 )

#define MI_X124_X1                 0
#define MI_X124_X2        MI_X124_A0
#define MI_X124_X4        MI_X124_A1

#define CHAN_ISHARE_ON        0x0800
#define CHAN_ISHARE_OFF            0
#define CHAN_ISHARE_SLAVE     0x0800
#define CHAN_ISHARE_MASTER         0
#define CHAN_ISHARE_MASK      0x0800

#define CHAN_OUTPUT_HOLD_ON   0x1000
#define CHAN_OUTPUT_HOLD_OFF       0
#define CHAN_OUTPUT_HOLD_MASK 0x1000

#define CHAN_AMM_COMP_ON       0x2000
#define CHAN_AMM_COMP_OFF           0
#define CHAN_AMM_COMP_MASK     0x2000

#define CHAN_AMM_COMP_EXTD_ON       0xE000
#define CHAN_AMM_COMP_EXTD_OFF           0
#define CHAN_AMM_COMP_EXTD_MASK     0xE000

#define CHAN_MV_FILTER_ON      0x4000    
#define CHAN_MV_FILTER_OFF          0    
#define CHAN_MV_FILTER_MASK    0x4000    

#define CHAN_MI_FILTER_ON      0x4000    
#define CHAN_MI_FILTER_OFF          0    
#define CHAN_MI_FILTER_MASK    0x4000    

#define CHAN_FV_RNG0          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D4 | FV_X4 )  /*500mV */
#define CHAN_FV_RNG1          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D2 | FV_X4 )  /*   1V */
#define CHAN_FV_RNG2          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D1 | FV_X4 )  /*   2V */
#define CHAN_FV_RNG3          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D4 | FV_D2 )  /*   4V */
#define CHAN_FV_RNG4          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D2 | FV_D2 )  /*   8V */
#define CHAN_FV_RNG5          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D1 | FV_D2 )  /*  16V */
#define CHAN_FV_RNG6          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D4 | FV_D16 ) /*  32V */
#define CHAN_FV_RNG7          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D2 | FV_D16 ) /*  64V */
#define CHAN_FV_RNG8          ( CHAN_AMM_COMP_ON | CHAN_FV_MODE | DAC_D124_D1 | FV_D16 ) /* 128V */
#define CHAN_FV_RANGE_MASK    ( CHAN_AMM_COMP_MASK | CHAN_FVI_MODE_MASK | FVI_RANGE_MASK | FV_RANGE_MASK )

/* THESE 2 ARE FOR GATE OFF HIZ ONLY */
#define CHAN_FI_RNGM2         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_6553R6 )   /* 30 uAmp */
#define CHAN_FI_RNGM1         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_6553R6 )   /* 61 uAmp */
/* THESE 5 ARE FOR CAL ONLY */
#define CHAN_FI_RNG0          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D1 | FMI_6553R6 )   /*122 uAmp */
#define CHAN_FI_RNG1          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_819R2 )    /*244 uAmp */
#define CHAN_FI_RNG2          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_819R2 )    /*488 uAmp */
#define CHAN_FI_RNG3          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D1 | FMI_819R2 )    /*977 uAmp */
#define CHAN_FI_RNG4          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_102R4 )    /*  2 mAmp */

#define CHAN_FI_RNG5          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_102R4 )    /*  4 mAmp */
#define CHAN_FI_RNG6          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D1 | FMI_102R4 )    /*  8 mAmp */
#define CHAN_FI_RNG7          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_12R8 )     /* 16 mAmp */
#define CHAN_FI_RNG8          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_12R8 )     /* 31 mAmp */
#define CHAN_FI_RNG9          ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D1 | FMI_12R8 )     /* 62 mAmp */
#define CHAN_FI_RNG10         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_1R6 )      /*125 mAmp */
#define CHAN_FI_RNG11         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_1R6 )      /*250 mAmp */
#define CHAN_FI_RNG12         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D1 | FMI_1R6 )      /*500 mAmp */
#define CHAN_FI_RNG13         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_0R2 )      /*   1 Amp */
#define CHAN_FI_RNG14         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_0R2 )      /*   2 Amp */
#define CHAN_FI_RNG15         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_0R05 )     /*   4 Amp */
#define CHAN_FI_RNG16         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D4 | FMI_0R025 )    /*   8 Amp */
#define CHAN_FI_RNG17         ( CHAN_AMM_COMP_OFF | CHAN_FI_MODE | DAC_D124_D2 | FMI_0R025 )    /*  16 Amp */
#define CHAN_FI_RANGE_MASK    ( CHAN_AMM_COMP_MASK | CHAN_FVI_MODE_MASK | FVI_RANGE_MASK | FMI_RANGE_MASK )

#define CHAN_MI_RNG0           ( MI_X124_X1 | FMI_6553R6 )   /*122 uAmp */
#define CHAN_MI_RNG1           ( MI_X124_X4 | FMI_819R2 )    /*244 uAmp */
#define CHAN_MI_RNG2           ( MI_X124_X2 | FMI_819R2 )    /*488 uAmp */
#define CHAN_MI_RNG3           ( MI_X124_X1 | FMI_819R2 )    /*977 uAmp */
#define CHAN_MI_RNG4           ( MI_X124_X4 | FMI_102R4 )    /*  2 mAmp */
#define CHAN_MI_RNG5           ( MI_X124_X2 | FMI_102R4 )    /*  4 mAmp */
#define CHAN_MI_RNG6           ( MI_X124_X1 | FMI_102R4 )    /*  8 mAmp */
#define CHAN_MI_RNG7           ( MI_X124_X4 | FMI_12R8 )     /* 16 mAmp */
#define CHAN_MI_RNG8           ( MI_X124_X2 | FMI_12R8 )     /* 31 mAmp */
#define CHAN_MI_RNG9           ( MI_X124_X1 | FMI_12R8 )     /* 62 mAmp */
#define CHAN_MI_RNG10          ( MI_X124_X4 | FMI_1R6 )      /*125 mAmp */
#define CHAN_MI_RNG11          ( MI_X124_X2 | FMI_1R6 )      /*250 mAmp */
#define CHAN_MI_RNG12          ( MI_X124_X1 | FMI_1R6 )      /*500 mAmp */
#define CHAN_MI_RNG13          ( MI_X124_X4 | FMI_0R2 )      /*   1 Amp */
#define CHAN_MI_RNG14          ( MI_X124_X2 | FMI_0R2 )      /*   2 Amp */
#define CHAN_MI_RNG15          ( MI_X124_X4 | FMI_0R05 )     /*   4 Amp */
#define CHAN_MI_RNG16          ( MI_X124_X4 | FMI_0R025 )    /*   8 Amp */
#define CHAN_MI_RNG17          ( MI_X124_X2 | FMI_0R025 )    /*  16 Amp */
#define CHAN_MEAS_I_RANGE_MASK ( MI_RANGE_MASK | FMI_RANGE_MASK )

#define INITIAL_FVI_MI (CHAN_AMM_COMP_ON | MI_X124_X1 | CHAN_FI_MODE | DAC_D124_D2 | FV_D2 | FMI_1R6)
#define ECPS_INITIAL_FVI_MI  0x0000

/* HEAD_MV_RNG_MODE REG */

#define MV_SEL_A2                                     0x0004
#define MV_SEL_A1                         0x0002
#define MV_SEL_A0             0x0001

#define MV_SEL_X4    MV_SEL_A1
#define MV_SEL_D2    MV_SEL_A0
#define MV_SEL_D16   0

#define MV_SEL         0x800
#define MV_MS_SEL_MASK 0x800

#define MV_MS_RANGE_MASK ( MV_MS_SEL_MASK | MV_SEL_A0 | MV_SEL_A1 | MV_SEL_A2 )
#define M_POS_RAIL            0x0003
#define M_NEG_RAIL            0x0007

#define MV_X124_A1                        0x0010
#define MV_X124_A0           0x0008
#define MVS_RANGE_MASK ( MV_X124_A0 | MV_X124_A1 )

#define MV_X124_X1    0
#define MV_X124_X2    MV_X124_A0
#define MV_X124_X4    MV_X124_A1

#define CHAN_MS_CONNECT       0x0020
#define CHAN_MS_OPEN        ( 0x0000 | MV_SEL )                /* LTXun17386 */
#define CHAN_MS_MASK        ( 0x0020 | MV_MS_SEL_MASK )        /* LTXun17386 */
#define CHAN_MS_CONN_RLY_MASK 0x0020 
#define CHAN_MS_SHIFT              5

#define CHAN_HS_LOCAL              0
#define CHAN_HS_LOCAL_MASK    0x0080
#define CHAN_HS_REMOTE        0x00c0
#define CHAN_HS_REMOTE_MASK   0x0040
#define CHAN_HS_OPEN          0x0080
#define CHAN_HS_BOTH          0x0040
#define CHAN_HS_MASK          0x00c0
#define CHAN_HS_SHIFT              6

#define CHAN_LS_LOCAL              0
#define CHAN_LS_LOCAL_MASK    0x0200
#define CHAN_LS_REMOTE        0x0300
#define CHAN_LS_REMOTE_MASK   0x0100
#define CHAN_LS_OPEN          0x0200
#define CHAN_LS_BOTH          0x0100
#define CHAN_LS_MASK          0x0300
#define CHAN_LS_SHIFT              8

#define CHAN_CONN_F_OPEN           0
#define CHAN_CONN_HF_LF       0x0400
#define CHAN_CONN_FRC_MASK    0x0400
#define CAL_LF_GROUND         0x0800
#define CAL_LF_OPEN_GROUND    0x0000
#define CAL_LF_GROUND_MASK    0x0800

#define CHAN_MV_RNG0            ( MV_X124_X4 | MV_SEL | MV_SEL_X4 ) /* 0.5V */
#define CHAN_MV_RNG1            ( MV_X124_X2 | MV_SEL | MV_SEL_X4 ) /*   1V */
#define CHAN_MV_RNG2            ( MV_X124_X1 | MV_SEL | MV_SEL_X4 ) /*   2V */
#define CHAN_MV_RNG3            ( MV_X124_X4 | MV_SEL | MV_SEL_D2 ) /*   4V */
#define CHAN_MV_RNG4            ( MV_X124_X2 | MV_SEL | MV_SEL_D2 ) /*   8V */
#define CHAN_MV_RNG5            ( MV_X124_X1 | MV_SEL | MV_SEL_D2 ) /*  16V */
#define CHAN_MV_RNG6            ( MV_X124_X4 | MV_SEL | MV_SEL_D16 ) /*  32V */
#define CHAN_MV_RNG7            ( MV_X124_X2 | MV_SEL | MV_SEL_D16 ) /*  64V */
#define CHAN_MV_RNG8            ( MV_X124_X1 | MV_SEL | MV_SEL_D16 ) /* 128V */

#define CHAN_MS_RNG0            ( MV_X124_X4 | MV_SEL_X4 ) /* 0.5V */
#define CHAN_MS_RNG1            ( MV_X124_X2 | MV_SEL_X4 ) /*   1V */
#define CHAN_MS_RNG2            ( MV_X124_X1 | MV_SEL_X4 ) /*   2V */
#define CHAN_MS_RNG3            ( MV_X124_X4 | MV_SEL_D2 ) /*   4V */
#define CHAN_MS_RNG4            ( MV_X124_X2 | MV_SEL_D2 ) /*   8V */
#define CHAN_MS_RNG5            ( MV_X124_X1 | MV_SEL_D2 ) /*  16V */
#define CHAN_MS_RNG6            ( MV_X124_X4 | MV_SEL_D16 ) /*  32V */
#define CHAN_MS_RNG7            ( MV_X124_X2 | MV_SEL_D16 ) /*  64V */
#define CHAN_MS_RNG8            ( MV_X124_X1 | MV_SEL_D16 ) /* 128V */
#define CHAN_MEAS_VS_RANGE_MASK ( MVS_RANGE_MASK | MV_MS_RANGE_MASK )
#define CHAN_MEAS_MS_RANGE_MASK ( MVS_RANGE_MASK | MV_SEL_A0 | MV_SEL_A1 | MV_SEL_A2 )

/* HA_FILTER_CNTRL   cap load bits */
#define PPS_CHAN_CC_MASK       0x0007
#define PPS_CC0                0x0001
#define PPS_CC1                0x0002
#define PPS_CC2                0x0004

#define LOOP_SPEED_A0          0x0008
#define LOOP_SPEED_A1          0x0010
#define LOOP_SPEED_A2          0x0020
#define LOOP_SPEED_MASK        0x0038

#define ECPS_LOOP_SPEED_0      0x0102
#define ECPS_LOOP_SPEED_1      0x0103
#define ECPS_LOOP_SPEED_2      0x0105
#define ECPS_LOOP_SPEED_3      0x0109
#define ECPS_LOOP_SPEED_4      0x0111
#define ECPS_LOOP_SPEED_5      0x0121
#define ECPS_LOOP_SPEED_LO     0x0101

#define ECPS_CAL_CAP_ON        0x0400
#define ECPS_CAL_CAP_OFF       0x0000
#define ECPS_CAL_CAP_MASK      0x0400

#define ECPS_COMP_RANGE_X2     0x0800
#define ECPS_COMP_RANGE_X8     0x0000
#define ECPS_COMP_RANGE_MASK   0x0800

#define ECPS_LOOP_SPEED_MASK   0x0d3f

#define ECPS_BOOSTER_ENABLE    0x0080
#define ECPS_BOOSTER_DISABLE   0x0000
#define ECPS_BOOSTER_ENABLE_MASK 0x0080

#define ECPS_ISINK_ON          0x0200
#define ECPS_ISINK_OFF         0x0000
#define ECPS_ISINK_ON_MASK     0x0200

#define ECPS_DEFAULT_HA_FILTER_CNTRL (ECPS_BOOSTER_ENABLE | ECPS_ISINK_OFF | ECPS_LOOP_SPEED_4 | ECPS_CAL_CAP_OFF | ECPS_COMP_RANGE_X2)
#define ECPS_DEFAULT_BASE_HA_FILTER_CNTRL (CHAN_FEEDBACK_LF_ON | LOOP_SPEED_A2 | PPS_CC2)

#define CHAN_AMP_TEST_ON       0x0040
#define CHAN_AMP_TEST_OFF           0
#define CHAN_AMP_TEST_MASK     0x0040

#define CHAN_FEEDBACK_V_ON     0x0080
#define CHAN_FEEDBACK_V_OFF         0
#define CHAN_FEEDBACK_V_MASK   0x0080

#define CHAN_FEEDBACK_I_ON     0x0100
#define CHAN_FEEDBACK_I_OFF         0
#define CHAN_FEEDBACK_I_MASK   0x0100

#define CHAN_FEEDBACK_LF_ON    0x0200
#define CHAN_FEEDBACK_LF_OFF        0
#define CHAN_FEEDBACK_LF_MASK  0x0200

#define CHAN_RG_LOW_ON         0x0400
#define CHAN_RG_LOW_OFF             0
#define CHAN_RG_LOW_MASK       0x0400

#define ECPS_COMP_RANGE_LOW    0x0800
#define ECPS_COMP_RANGE_HIGH   0x0000
#define ECPS_COMP_RANGE_MASK   0x0800

#define CHAN_INNER_GBW_HI_ON   0x0800
#define CHAN_INNER_GBW_HI_OFF       0
#define CHAN_INNER_GBW_HI_MASK 0x0800

/*  ECPS LOOP_COMPENSATION REGISTER 3E */
#define ECPS_T1_MASK           0x000F
#define ECPS_T2_MASK           0x00F0
#define ECPS_GAIN_3_MASK       0x0F00
#define ECPS_GAIN_2_MASK       0x1000
#define ECPS_GAIN_1_MASK       0x2000
#define ECPS_GAIN_MASK         (ECPS_GAIN_1_MASK | ECPS_GAIN_2_MASK | ECPS_GAIN_3_MASK)

#define ECPS_T2_DC_VALUE       226.8e-6
#define ECPS_T1_DEFAULT        0.619e-6
#define ECPS_T2_DEFAULT        ECPS_T2_DC_VALUE
#define ECPS_GAIN_DEFAULT      40.0

#define ECPS_LOAD_COMP_MASK    (ECPS_GAIN_MASK | ECPS_T1_MASK | ECPS_T2_MASK)
#define ECPS_LOAD_COMP_DEFAULT 0x00f0

/* HEAD_GATE_CTRL REG */

typedef enum { PPS_GATE_OFF_LOZ = 0,
               PPS_GATE_OFF_HIZ = 1,
               PPS_GATE_ON      = 2,
               PPS_GATE_UNKNOWN = 3 } ePPS_AMP_GATE;

#define CHAN_GATE_MASK     0x0003

/* PMPC MODE REGISTER */
#define PMPC_MODE_MASK         0x0001
#define PMPC_PWR_BIT_MASK      0x0002
#define PMPC_GATE_MASK         0x0004

/* CHANNEL CBIT REGISTER BIT, FILED MACROS */
#define PPS_CHAN_CBIT_DATA_MASK         0x0001
#define PPS_CHAN_CBIT_DATA_OPEN              0
#define PPS_CHAN_CBIT_DATA_CLOSE        0x0001

#define PPS_CHAN_CBIT_RD_DATA_MASK      0x0002
#define PPS_CHAN_CBIT_RD_DATA_HIGH      0x0002
#define PPS_CHAN_CBIT_RD_DATA_LOW            0


/* PPS CHANNEL REGISTER BIT MASKS */
#define PPS_CHAN_ENABLE              0
#define PPS_CHAN_DISABLE        0x8000


/* HEAD AMP STATUS REGISTER BIT FIELDS, MASKS */
#define PPS_HA_CPS_ONLY         0x0001
#define PPS_HA_VALID_SCM        0X0002

#define PPS_HA_SCM_STATUS       0X0004
#define PPS_HA_INTERLOCK_STATUS 0x0800
#define PPS_HA_POWER_CYCLED     0x1000

#define PPS_HA_OVER_TEMP        0x0008
#define PPS_HA_ICLAMP           0x0010
#define PPS_HA_VCLAMP           0x0020
#define PPS_HA_LS_OPEN          0x0040
#define PPS_HA_HS_OPEN          0x0080
#define PPS_HA_CLAMP_FAULT      0x0100
#define PPS_HA_INTERLOCK_NOT_SAFE 0x0200
#define PPS_HA_IXT_CLAMP        0x0400

#define PPS_HA_IXT_ON           0x8000
#define PPS_HA_IXT_OFF               0
#define PPS_HA_IXT_MASK         0x8000

#define PPS_HA_RESET                 1
#define PPS_HA_SUSPENDED        0x8000

#define PPS_HA_ALARM_MASK (PPS_HA_ICLAMP | PPS_HA_VCLAMP | PPS_HA_LS_OPEN | PPS_HA_HS_OPEN)

/* HEAD_PER_MOD_CAL REG */
#define CAL_CALBUS_HF_OPEN_RELAY         0
#define CAL_CALBUS_HF_HRET_RELAY    0x0001
#define CAL_CALBUS_HF_LF_RELAY      0x0002
#define CAL_CALBUS_HF_MASK          0x0003
#define CAL_CALBUS_HF_SHIFT              0

#define CAL_CALBUS_LF_OPEN_RELAY         0
#define CAL_CALBUS_LF_HRET_RELAY    0x0004
#define CAL_CALBUS_LF_MASK          0x0004
#define CAL_CALBUS_LF_SHIFT              2

#define MODULE_CAL_RLYS_MASK    ( CAL_CALBUS_HF_MASK | CAL_CALBUS_LF_MASK )

/* HEAD_MEASURE_CMD */
#define CHAN_START_MEAS_V      0x0020
#define CHAN_START_MEAS_I      0x0040

/* HEAD_IDDQ_CNTRL */
#define CHAN_IDDQ_OFF               0
#define CHAN_IDDQ_R025_SWITCH       1
#define CHAN_IDDQ_CHARGE_SHUNT      2
#define CHAN_IDDQ_MASK              3

#define PPS_MASK_HA_VALID_SCM          0X0002
#define PPS_MASK_HA_INTERLOCK_NOT_SAFE 0x0200

/* HEAD_PER_CHAN_CAL REG */
#define CAL_AMM_HS_OPEN_RELAY       0
#define CAL_AMM_HS_DVM_RELAY   0x0001
#define CAL_AMM_HS_MASK        0x0001
#define CAL_AMM_HS_SHIFT            0

#define CAL_AMM_LF_OPEN_RELAY       0
#define CAL_AMM_LF_DVM_RELAY   0x0002
#define CAL_AMM_LF_MASK        0x0002
#define CAL_AMM_LF_SHIFT            1

#define CAL_AMM_LS_OPEN_RELAY       0
#define CAL_AMM_LS_DVM_RELAY   0x0004
#define CAL_AMM_LS_MASK        0x0004
#define CAL_AMM_LS_SHIFT            2

#define CAL_HF_OPEN_RELAY           0
#define CAL_HF_DVM_RELAY       0x0010
#define CAL_HF_MASK            0x0010
#define CAL_HF_SHIFT                4

#define CAL_HF_LF_OPEN_RELAY        0
#define CAL_HF_LF_CALBUS_RELAY 0x0008
#define CAL_HF_LF_MASK         0x0008
#define CAL_HF_LF_SHIFT             3

#define CAL_HS_ZERO_A_RELAY    0x0020
#define CAL_HS_CALBUS_RELAY    0x0040
#define CAL_HS_LOCAL_RELAY     0x0080
#define CAL_HS_MASK            0x00e0
#define CAL_HS_SHIFT                5

#define CAL_LF_OPEN_RELAY           0
#define CAL_LF_DVM_RELAY       0x0200
#define CAL_LF_MASK            0x0200
#define CAL_LF_SHIFT                9

#define CAL_LS_LOCAL_RELAY          0
#define CAL_LS_CALBUS_RELAY    0x0400
#define CAL_LS_MASK            0x0400
#define CAL_LS_SHIFT               10

#define CAL_MS_OPEN_RELAY           0
#define CAL_MS_CALBUS_RELAY    0x0800
#define CAL_MS_MASK            0x0800
#define CAL_MS_SHIFT               11

#define CAL_SRC_DAC_RELAY           0
#define CAL_SRC_DAC_HOLD       0x1000
#define CAL_SRC_POS_REF_RELAY  0x2000
#define CAL_SRC_NEG_REF_RELAY  0x3000
#define CAL_SRC_MASK           0x3000
#define CAL_SRC_SHIFT              12

#define CHAN_CAL_RLYS_MASK    ( CAL_AMM_HS_MASK | CAL_AMM_LF_MASK | CAL_AMM_LS_MASK | CAL_HF_MASK | CAL_HS_MASK | CAL_LF_MASK | CAL_LS_MASK | CAL_MS_MASK | YCAL_SRC_MASK )

/* HEAD_TEMPERATURE PMPC_TEMPERATURE commands (LTX) */ /* Dallas commands */
#define PPS_1620_READ_TEMPERATURE       0x1000 /* 0xaa */
#define PPS_1620_WRITE_TEMPERATURE_HIGH 0x8000 /* 0x01 */
#define PPS_1620_WRITE_TEMPERATURE_LOW  0x9000 /* 0x02 */
#define PPS_1620_READ_TEMPERATURE_HIGH  0x4000 /* 0xa1 */
#define PPS_1620_READ_TEMPERATURE_LOW   0x5000 /* 0xa2 */
#define PPS_1620_READ_COUNTER           0x2000 /* 0xa0 */
#define PPS_1620_READ_SLOPE             0x3000 /* 0xa9 */
#define PPS_1620_START_CONVERT_T        0xe000 /* 0xee */
#define PPS_1620_STOP_CONVERT_T         0xf000 /* 0x22 */
#define PPS_1620_WRITE_CONFIG           0xc000 /* 0x0c */
#define PPS_1620_READ_CONFIG            0x7000 /* 0xac */

#define PPS_1620_CPU_OPERATION          0x02

#define PPS_1620_CONVERSION_DONE        0x80
#define PPS_1620_TEMPERATURE_HIGH_FLAG  0x40
#define PPS_1620_TEMPERATURE_LOW_FLAG   0x20
#define PPS_1620_NONVOLATILE_MEM_BUSY   0x10
#define PPS_1620_CPU_BUSY               0x02
#define PPS_1620_SINGLE_CONVERT_MODE    0x01

/* PMPC MODE REGISTER */
#define PMPC_MODE_MASK         0x0001
#define PMPC_PWR_BIT_MASK      0x0002
#define PMPC_GATE_MASK         0x0004

/********************************************************************/
/** The following definitions were put in so that make would work: **/
typedef LWORD PPS_CHAN ;
/********************************************************************/

/* Head Amp Channel Hardware Register / Shadow Register  MACROS */
#include "include/pps.h"

#define PULSE_CHAN_SET(reg,chan_set,pulse)     pulse_chan_set(reg,chan_set,pulse);

#define WR_CHAN_SET(reg,chan_set,val)          wr_chan_set(reg,chan_set,val);
#define WR_CHAN_SET_MSK(reg,chan_set,mask,val) wr_chan_set_msk(reg,chan_set,mask,val);

#define WR_CHAN(reg,chan,val)            wr_chan(reg,chan,val);
#define WR_CHAN_MSK(reg,chan,mask,val)   wr_chan_msk(reg,chan,mask,val);

#define RD_CHAN_REG(reg,chan)                rd_chan_reg(reg,chan)
#define RD_CHAN_REG_LIST(reg,chan_list,answer) rd_chan_reg_list(reg,chan_list,answer)

#define RD_CHAN_SHDW(reg,chan)         pstate->state_per_chan[chan].w_reg_wrd[reg]
#define WR_CHAN_SHDW(reg,chan,val)     pstate->state_per_chan[chan].w_reg_wrd[reg] = val;

#define STROBE_MEAS_CKT()              ;

#ifdef DEBUG

#ifdef SIM
#define STROBE_SECOND_RANK() DEBUG_(pr("STROBE SECOND RANK\n"));
#else
#define STROBE_SECOND_RANK() SEND_TO_SERIALIZER( 0xe4000000 ); DEBUG_(pr("STROBE SECOND RANK\n")); 
#endif

#else

#ifdef SIM
#define STROBE_SECOND_RANK() ;
#else
#define STROBE_SECOND_RANK() SEND_TO_SERIALIZER( 0xe4000000 );
#endif

#endif

#endif  /* PPS_CHAN_HW_H */
