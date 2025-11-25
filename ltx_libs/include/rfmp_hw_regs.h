/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_hw_regs.h  --  
 * 
 *  Revision History:
 * 
 *  00-08-30    dlr     Change LO path default to ECL
 *  
 *******************************************************************************
 */

#ifndef RFMP_HW_REGS_H
#define RFMP_HW_REGS_H


typedef enum 
    {
    PORT_REG1      = 0,
    PORT_REG2         ,
    NUM_RFMP_PORT_REGS
    } RFMP_PORT_REGS;

typedef enum 
    {
    MEAS_REG1      = 0,
    MEAS_REG2         ,
    NUM_RFMP_MEAS_REGS
    } RFMP_MEAS_REGS;

typedef enum 
    {
    SRC_REG1      = 0,
    SRC_REG2         ,
    SRC_REG3         ,
    SRC_REG4         ,
    NUM_RFMP_SRC_REGS
    } RFMP_SRC_REGS;

typedef enum 
    {
    MUX_MODULE_SEL         = 0x80  ,
    MUX_MODULE_OE          = 0x84  , 
    MUX_RF_MUX_CTL_1       = 0x88  , 
    MUX_RF_MUX_CTL_2       = 0x8c  , 
    MUX_IF_200KHZ          = 0x90  , 
    MUX_POWER_AMP          = 0x94  , 
    MUX_TEMP_CTL           = 0x98  , 
    MUX_MODULATION_CTL_1   = 0xa0  ,  
    MUX_MODULATION_CTL_2   = 0xa4  ,  
    MUX_MODULATION_CTL_3   = 0xa8  ,  
    MUX_DAC_1_1            = 0xb0  , 
    MUX_DAC_1_2            = 0xb4  , 
    MUX_DAC_2_1            = 0xb8  , 
    MUX_DAC_2_2            = 0xbc  
    } RFMP_MUX_CTL_REGS;

#define RFMP_PORT_RESET_BIT      1
#define RFMP_PORT_LOAD_OUTPUT    0x80

/*
///////////////////////////////////////////
////  Definitions for writing to PORT reg 1 ///
//
//   B7   B6   B5   B4      B3   B2       B1   B0
//  SW1   SW1  SW2  SW2     SW3  SW3      SW4  SW4
//                               AMP
//                               BIAS  
//  --------   --------     --------      --------
//  00 RESET   00 RESET     00 RESET       00 RESET
//  10 REF     10 VEC GAIN  10 VEC GAIN    10 SCALAR
//  01 INC     01 VEC THRU  01 VEC THRU    01 VECTOR
//  11 INVALID 11 INVALID   11 INVALID     11 INVALID
// 
// 
//
*/

/* Use an enum to get the mathematical folding (saves time) */
/* Use shifts so we do not have to convert hex in our head */
typedef enum 
    {
    /* Fundamental types */
    PORT1_SW1_MASK    = (0x3 << 6),
    PORT1_SW1_RESET   = (0x0 << 6),
    PORT1_SW1_REF     = (0x2 << 6),
    PORT1_SW1_INC     = (0x1 << 6),
    PORT1_SW1_INVALID = (0x3 << 6),

    PORT1_SW2_MASK    = (0x3 << 4),
    PORT1_SW2_RESET   = (0x0 << 4),
    PORT1_SW2_VEC_GAIN = (0x2 << 4),
    PORT1_SW2_VEC_THRU = (0x1 << 4),
    PORT1_SW2_INVALID = (0x3 << 4),

    PORT1_SW3_MASK    = (0x3 << 2),
    PORT1_SW3_RESET   = (0x0 << 2),
    PORT1_SW3_VEC_GAIN = (0x2 << 2),
    PORT1_SW3_VEC_THRU = (0x1 << 2),
    PORT1_SW3_INVALID = (0x3 << 2),

    PORT1_SW4_MASK    = (0x3     ),
    PORT1_SW4_RESET   = (0x0     ),
    PORT1_SW4_SCALAR  = (0x2     ),
    PORT1_SW4_VECTOR  = (0x1     ),
    PORT1_SW4_INVALID = (0x3     ),

    /* Derived types */

    /* This is the default state for max isolation from scalar measure paths */
    PORT1_RESET = ( PORT1_SW1_RESET | PORT1_SW2_RESET | PORT1_SW3_VEC_THRU | PORT1_SW4_RESET ),

    PORT1_VECT_MASK = (PORT1_SW2_MASK     | PORT1_SW3_MASK     | PORT1_SW4_MASK  ),
    PORT1_VECT_THRU = (PORT1_SW2_VEC_THRU | PORT1_SW3_VEC_THRU | PORT1_SW4_VECTOR),
    PORT1_VECT_GAIN = (PORT1_SW2_VEC_GAIN | PORT1_SW3_VEC_GAIN | PORT1_SW4_VECTOR),
    
    PORT1_REF_ANY   = (PORT1_SW1_REF),
    PORT1_REF_THRU  = (PORT1_SW1_REF | PORT1_VECT_THRU),
    PORT1_REF_GAIN  = (PORT1_SW1_REF | PORT1_VECT_GAIN),
    
    PORT1_INC_ANY   = (PORT1_SW1_INC),
    PORT1_INC_THRU  = (PORT1_SW1_INC | PORT1_VECT_THRU),
    PORT1_INC_GAIN  = (PORT1_SW1_INC | PORT1_VECT_GAIN),
    
    PORT1_SCALAR    = (PORT1_SW4_SCALAR),
    PORT1_VECTOR    = (PORT1_SW4_VECTOR)
    } PORT1_SWITCHES;


/*
///////////////////////////////////////////
////  Definitions for writing to PORT reg 2 ///
//        SOURCE/SCALAR Control
//   B7   B6    B5   B4    B3       B2      B1      B0
//   SW5  SW5   SW6  SW6   SW7      SW8     SW9     SW10  
//        AMP                                       AMP
//        BIAS                                      ON 
//   --------   --------   -------  -----   ------  ----
//   00 RESET   00 RESET   0 ATTEN  0 SRC   0 MEAS  0 TERM
//   10 GAIN    10 THRU    1 THRU   1 GAIN  1 SRC   1 SOURCE
//   01 ATT/THR 01 ATTEN
//   11 INVALID 11 INVALID
// 
// 
*/

/* Use an enum to get the mathematical folding (saves time) */
/* Use shifts so we do not have to convert hex in our head */
typedef enum 
    {
    /* Fundamental Types */
    PORT2_SW5_MASK    = (0x3 << 6),
    PORT2_SW5_RESET   = (0x0 << 6),    
    PORT2_SW5_GAIN    = (0x2 << 6),
    PORT2_SW5_ATT_THR = (0x1 << 6),
    PORT2_SW5_INVALID = (0x3 << 6),

    PORT2_SW6_MASK    = (0x3 << 4),
    PORT2_SW6_RESET   = (0x0 << 4),    
    PORT2_SW6_THRU    = (0x2 << 4),
    PORT2_SW6_ATTEN   = (0x1 << 4),
    PORT2_SW6_INVALID = (0x3 << 4),

    PORT2_SW7_MASK    = (0x1 << 3),
    PORT2_SW7_ATTEN   = (0x0 << 3),
    PORT2_SW7_THRU    = (0x1 << 3),

    PORT2_SW8_MASK    = (0x1 << 2),
    PORT2_SW8_SRC     = (0x0 << 2),
    PORT2_SW8_GAIN    = (0x1 << 2),

    PORT2_SW9_MASK    = (0x1 << 1),
    PORT2_SW9_MEAS    = (0x0 << 1),
    PORT2_SW9_SRC     = (0x1 << 1),

    PORT2_SW10_MASK   = (0x1     ),
    PORT2_SW10_TERM   = (0x0     ),
    PORT2_SW10_SOURCE = (0x1     ),

    /* Derived */

    /* This is the default state for max isolation from vector measure paths */
    PORT2_RESET  = ( PORT2_SW5_ATT_THR | PORT2_SW6_RESET | PORT2_SW7_ATTEN | PORT2_SW8_SRC | PORT2_SW9_MEAS | PORT2_SW10_TERM ),

    PORT2_SRC_SCAL_MASK = (PORT2_SW5_MASK    | PORT2_SW6_MASK  | PORT2_SW7_MASK  | PORT2_SW8_MASK | PORT2_SW9_MASK | PORT2_SW10_MASK ),
    PORT2_SOURCE        = (PORT2_SW8_SRC     | PORT2_SW9_SRC   | PORT2_SW10_SOURCE),
    PORT2_SCALAR_AMP    = (PORT2_SW5_GAIN    | PORT2_SW6_RESET | PORT2_SW7_ATTEN | PORT2_SW8_GAIN | PORT2_SW9_MEAS | PORT2_SW10_TERM ),
    PORT2_SCALAR_THRU   = (PORT2_SW5_ATT_THR | PORT2_SW6_THRU  | PORT2_SW7_THRU  | PORT2_SW8_SRC  | PORT2_SW9_MEAS | PORT2_SW10_TERM ),
    PORT2_SCALAR_ATTEN  = (PORT2_SW5_ATT_THR | PORT2_SW6_ATTEN | PORT2_SW7_ATTEN | PORT2_SW8_SRC  | PORT2_SW9_MEAS | PORT2_SW10_TERM )
    } PORT2_SWITCHES;


/*
/////////////////////////////////////////////////////
////  Definitions for writing to MEASURE  reg 1 ///
//   B7        B6       B5        B4       B3  B2     B1  B0
//   SW2       SW3_4    SW5       SW6      SW7 SW7    SW8 SW8
//   ---------  -------  -------  -------  ---------  -------
//   0 ATT/THR 1 THRU   0 ATT/TH  0 CH2/3  00 RESET   00 RESET
//   1 GAIN    0 ATTEN  1 GAIN    1 CH0/1  01 CH3     01 CH1
//                                         10 CH2     10 CH0
//                                         11 INVALID 11 INVALID
*/ 

typedef enum 
    {
    /* Fundamental Types */
    MEAS1_SW2_MASK       = (0x1 << 7),
    MEAS1_SW2_ATT_THR    = (0x0 << 7),
    MEAS1_SW2_GAIN       = (0x1 << 7),

    MEAS1_SW3_4_MASK     = (0x1 << 6),
    MEAS1_SW3_4_THRU     = (0x1 << 6),
    MEAS1_SW3_4_ATTEN    = (0x0 << 6),

    MEAS1_SW5_MASK       = (0x1 << 5),
    MEAS1_SW5_ATT_THR    = (0x0 << 5),
    MEAS1_SW5_GAIN       = (0x1 << 5),

    MEAS1_SW6_MASK       = (0x1 << 4),
    MEAS1_SW6_CH2_3      = (0x0 << 4),
    MEAS1_SW6_CH0_1      = (0x1 << 4),

    MEAS1_SW7_MASK       = (0x3 << 2),
    MEAS1_SW7_RESET      = (0x0 << 2),
    MEAS1_SW7_CH3        = (0x1 << 2),
    MEAS1_SW7_CH2        = (0x2 << 2),
    MEAS1_SW7_INVALID    = (0x3 << 2),

    MEAS1_SW8_MASK       = (0x3      ),
    MEAS1_SW8_RESET      = (0x0      ),
    MEAS1_SW8_CH1        = (0x1      ),
    MEAS1_SW8_CH0        = (0x2      ),
    MEAS1_SW8_INVALID    = (0x3      ),

    /* Derived */
    MEAS1_RESET  = (MEAS1_SW2_ATT_THR | MEAS1_SW3_4_ATTEN | MEAS1_SW5_ATT_THR | MEAS1_SW6_CH2_3 | MEAS1_SW7_RESET | MEAS1_SW8_RESET ),

    MEAS1_CHAN_MASK = (MEAS1_SW6_MASK  | MEAS1_SW7_MASK  | MEAS1_SW8_MASK ),
    MEAS1_CH0       = (MEAS1_SW6_CH0_1 | MEAS1_SW7_RESET | MEAS1_SW8_CH0  ),
    MEAS1_CH1       = (MEAS1_SW6_CH0_1 | MEAS1_SW7_RESET | MEAS1_SW8_CH1  ),
    MEAS1_CH2       = (MEAS1_SW6_CH2_3 | MEAS1_SW7_CH2   | MEAS1_SW8_RESET),
    MEAS1_CH3       = (MEAS1_SW6_CH2_3 | MEAS1_SW7_CH3   | MEAS1_SW8_RESET),

    MEAS1_PATH_MASK = (MEAS1_SW2_MASK    | MEAS1_SW3_4_MASK  | MEAS1_SW5_MASK    ),
    MEAS1_THRU      = (MEAS1_SW2_ATT_THR | MEAS1_SW3_4_THRU  | MEAS1_SW5_ATT_THR ),
    MEAS1_ATTEN     = (MEAS1_SW2_ATT_THR | MEAS1_SW3_4_ATTEN | MEAS1_SW5_ATT_THR ),
    MEAS1_GAIN      = (MEAS1_SW2_GAIN    | MEAS1_SW3_4_ATTEN | MEAS1_SW5_GAIN    ),
    MEAS1_DEFAULT   = MEAS1_GAIN
    } MEAS1_SWITCHES;

/*
///////////////////////////////////////////////
////  Definitions for writing to MEASURE  reg 2 up to baseline 5 ///
//   B7          B6    B5      B4     B3     B2      B1     B0
//   SW1        SW9-10 SW9_10  MEAS   LO     K1      K2     K3
//                             GAIN   GAIN   IF      IF     WBIF
//                             BIAS   BIAS   G#1     G#2    GAIN
//   ---------  -------------  -----  -----  ------  -----  -----
//   0 TO_TEST  00 RESET       0 OFF  0 OFF  0 0DB   0 0DB  0 6DB
//   1 TO-LO    01 LO-ECL      1 ON   1 ON   1 18DB  1 24DB 1 18DB
//              10 LO-THRU
//              11 INVALID
// 
///////////////////////////////////////////////
////  Definitions for writing to MEASURE  reg 2 at/after baseline 5 ///
//   B7          B6    B5      B4     B3     B2      B1     B0
//   SW1        SW9-10 SW9_10  MEAS   LO     K1      K2     K3
//                             GAIN   GAIN   WBIF    IF     WBIF
//                             BIAS   BIAS   G#1     G#2    GAIN
//   ---------  -------------  -----  -----  ------  -----  -----
//   0 TO_TEST  00 RESET       0 OFF  0 OFF  0 0DB   0 0DB  0 6DB
//   1 TO-LO    01 LO-ECL      1 ON   1 ON   1 18DB  1 24DB 1 15DB
//              10 LO-THRU
//              11 INVALID
// 
*/ 
typedef enum 
    {
    /* Fundamental Types */
    MEAS2_SW1_MASK          = (0x1 << 7),
    MEAS2_SW1_TO_TEST       = (0x0 << 7),
    MEAS2_SW1_TO_LO         = (0x1 << 7),

    MEAS2_SW9_10_MASK       = (0x3 << 5),
    MEAS2_SW9_10_RESET      = (0x0 << 5),
    MEAS2_SW9_10_LO_ECL     = (0x1 << 5),
    MEAS2_SW9_10_LO_THRU    = (0x2 << 5),
    MEAS2_SW9_10_INVALID    = (0x3 << 5),

    MEAS2_SWMGB_MASK        = (0x1 << 4),
    MEAS2_SWMGB_OFF         = (0x0 << 4),
    MEAS2_SWMGB_ON          = (0x1 << 4),
            
    MEAS2_SWLGB_MASK        = (0x1 << 3),
    MEAS2_SWLGB_OFF         = (0x0 << 3),
    MEAS2_SWLGB_ON          = (0x1 << 3),
            
    MEAS2_SWA2_MASK       = (0x1 << 2),   /* baseline <  5 */
    MEAS2_SWA2_0DB        = (0x0 << 2),   /* baseline <  5 */
    MEAS2_SWA2_18DB       = (0x1 << 2),   /* baseline <  5 */
            
    MEAS2_SWA11_MASK       = (0x1 << 2),   /* baseline >= 5 */
    MEAS2_SWA11_0DB        = (0x0 << 2),   /* baseline >= 5 */
    MEAS2_SWA11_18DB       = (0x1 << 2),   /* baseline >= 5 */
            
    MEAS2_SWA3_MASK       = (0x1 << 1),
    MEAS2_SWA3_0DB        = (0x0 << 1),
    MEAS2_SWA3_24DB       = (0x1 << 1),
            
    MEAS2_SWWBGN_MASK       = (0x1 ),
    MEAS2_SWWBGN_6DB        = (0x0 ),
    MEAS2_SWWBGN_18DB       = (0x1 ),   /* baseline <  5 */
    MEAS2_SWWBGN_15DB       = (0x1 ),   /* baseline >= 5 */

    /* Derived */
    MEAS2_RESET   = (MEAS2_SW1_TO_TEST | MEAS2_SW9_10_RESET | MEAS2_SWMGB_OFF | MEAS2_SWLGB_ON | MEAS2_SWA2_0DB | MEAS2_SWA3_0DB | MEAS2_SWWBGN_6DB ),
    MEAS2_TEST    = (MEAS2_SW1_TO_TEST),
    MEAS2_MEASURE = (MEAS2_SW1_TO_LO  ),
    MEAS2_LO_THRU = (MEAS2_SW1_TO_LO | MEAS2_SW9_10_LO_THRU),
    MEAS2_LO_ECL  = (MEAS2_SW1_TO_LO | MEAS2_SW9_10_LO_ECL ),
    MEAS2_MEAS_GAIN_BIAS_ON = (MEAS2_SWMGB_ON),
    MEAS2_A2_ON   = (MEAS2_SWA2_18DB),  /* baseline <  5 */
    MEAS2_A11_ON  = (MEAS2_SWA11_18DB), /* baseline >= 5 */
    MEAS2_A3_ON   = (MEAS2_SWA3_24DB),
    MEAS2_A9_ON   = (MEAS2_SWWBGN_18DB),
    MEAS2_MEASURE_SETUP = (MEAS2_SW1_TO_LO | MEAS2_SW9_10_LO_THRU | MEAS2_SWMGB_OFF | MEAS2_SWLGB_ON | MEAS2_SWA2_18DB | MEAS2_SWA3_24DB | MEAS2_SWWBGN_6DB ),

    /* Turns the A1 measure amp on and off with the path */
    MEAS2_PATH_MASK = (MEAS2_SWMGB_MASK),
    MEAS2_THRU      = (MEAS2_SWMGB_OFF),
    MEAS2_ATTEN     = (MEAS2_SWMGB_OFF),
    MEAS2_GAIN      = (MEAS2_SWMGB_ON)
    } MEAS2_SWITCHES;


/*
/////////////////////////////////////////////////////
////  Definitions for writing to 6GHz MEASURE  reg 1 ///
//   B7           B6       B5        B4       B3  B2     B1  B0
//                SW3_4    SW5       SW6      SW7 SW7    SW8 SW8
//   ---------    -------  -------  -------  ---------  -------
//   1 WBIF_RFSCM 1 THRU   0 ATT/TH  0 CH2/3  00 RESET   00 RESET
//   0 WBIF_TM_IF 0 ATTEN  1 GAIN    1 CH0/1  01 CH3     01 CH1
//                                            10 CH2     10 CH0
//                                            11 INVALID 11 INVALID
*/ 
typedef enum 
    {
    /* Fundamental Types */
    MEAS1_6GHZ_WBIF_MASK      = (0x1 << 7),
    MEAS1_6GHZ_WBIF_RFSCM     = (0x1 << 7),
    MEAS1_6GHZ_WBIF_TM_IF     = (0x0 << 7),

    MEAS1_6GHZ_SW3_4_MASK     = (0x1 << 6),
    MEAS1_6GHZ_SW3_4_THRU     = (0x1 << 6),
    MEAS1_6GHZ_SW3_4_ATTEN    = (0x0 << 6),

    MEAS1_6GHZ_SW5_MASK       = (0x1 << 5),
    MEAS1_6GHZ_SW5_ATT_THR    = (0x0 << 5),
    MEAS1_6GHZ_SW5_GAIN       = (0x1 << 5),

    MEAS1_6GHZ_SW6_MASK       = (0x1 << 4),
    MEAS1_6GHZ_SW6_CH2_3      = (0x0 << 4),
    MEAS1_6GHZ_SW6_CH0_1      = (0x1 << 4),

    MEAS1_6GHZ_SW7_MASK       = (0x3 << 2),
    MEAS1_6GHZ_SW7_RESET      = (0x0 << 2),
    MEAS1_6GHZ_SW7_CH3        = (0x1 << 2),
    MEAS1_6GHZ_SW7_CH2        = (0x2 << 2),
    MEAS1_6GHZ_SW7_INVALID    = (0x3 << 2),

    MEAS1_6GHZ_SW8_MASK       = (0x3      ),
    MEAS1_6GHZ_SW8_RESET      = (0x0      ),
    MEAS1_6GHZ_SW8_CH1        = (0x1      ),
    MEAS1_6GHZ_SW8_CH0        = (0x2      ),
    MEAS1_6GHZ_SW8_INVALID    = (0x3      ),

    /* Derived */
    MEAS1_6GHZ_RESET  = (MEAS1_6GHZ_WBIF_RFSCM | MEAS1_6GHZ_SW3_4_ATTEN | MEAS1_6GHZ_SW5_ATT_THR | MEAS1_6GHZ_SW6_CH2_3 | MEAS1_6GHZ_SW7_RESET | MEAS1_6GHZ_SW8_RESET ),

    MEAS1_6GHZ_CHAN_MASK = (MEAS1_6GHZ_SW6_MASK  | MEAS1_6GHZ_SW7_MASK  | MEAS1_6GHZ_SW8_MASK ),
    MEAS1_6GHZ_CH0       = (MEAS1_6GHZ_SW6_CH0_1 | MEAS1_6GHZ_SW7_RESET | MEAS1_6GHZ_SW8_CH0  ),
    MEAS1_6GHZ_CH1       = (MEAS1_6GHZ_SW6_CH0_1 | MEAS1_6GHZ_SW7_RESET | MEAS1_6GHZ_SW8_CH1  ),
    MEAS1_6GHZ_CH2       = (MEAS1_6GHZ_SW6_CH2_3 | MEAS1_6GHZ_SW7_CH2   | MEAS1_6GHZ_SW8_RESET),
    MEAS1_6GHZ_CH3       = (MEAS1_6GHZ_SW6_CH2_3 | MEAS1_6GHZ_SW7_CH3   | MEAS1_6GHZ_SW8_RESET),

    /* Paths (switches 3,4, and 5) */
    MEAS1_6GHZ_PATH_MASK = (MEAS1_6GHZ_SW3_4_MASK  | MEAS1_6GHZ_SW5_MASK    ),
    MEAS1_6GHZ_THRU      = (MEAS1_6GHZ_SW3_4_THRU  | MEAS1_6GHZ_SW5_ATT_THR ),
    MEAS1_6GHZ_ATTEN     = (MEAS1_6GHZ_SW3_4_ATTEN | MEAS1_6GHZ_SW5_ATT_THR ),
    MEAS1_6GHZ_GAIN      = (MEAS1_6GHZ_SW3_4_ATTEN | MEAS1_6GHZ_SW5_GAIN    ),

    MEAS1_6GHZ_WBIF_SCM_PATH = (MEAS1_6GHZ_WBIF_RFSCM),
    MEAS1_6GHZ_WBIF_IF_PATH  = (MEAS1_6GHZ_WBIF_TM_IF),
    MEAS1_6GHZ_DEFAULT       = (MEAS1_6GHZ_GAIN | MEAS1_6GHZ_WBIF_SCM_PATH)
    } MEAS1_6GHZ_SWITCHES;

/*
///////////////////////////////////////////////
////  Definitions for writing to 6GHz MEASURE  reg 2 
//   B7          B6        B5         B4     B3     B2      B1     B0
//   SW1         K8_relay  K9_relay   MEAS   LO/HI  K1      K2     K3
//               2-12GHZ   400K-3GHz  GAIN   BAND   WBIF    IF     WBIF
//               Mixer     Mixer      BIAS          G#1     G#2    GAIN
//   ---------  --------   --------   -----  -----  ------  -----  -----
//   0 TO_TEST  0 ON       0 ON       0 OFF  0 HI   0 0DB   0 0DB  0 6DB
//   1 TO-LO    1 OFF      1 OFF      1 ON   1 LO   1 18DB  1 24DB 1 15DB
// 
*/ 
typedef enum 
    {
    /* Fundamental Types */
    MEAS2_6GHZ_SW1_MASK          = (0x1 << 7),
    MEAS2_6GHZ_SW1_TO_TEST       = (0x0 << 7),
    MEAS2_6GHZ_SW1_TO_LO         = (0x1 << 7),

    MEAS2_6GHZ_HI_MIX_MASK       = (0x1 << 6),
    MEAS2_6GHZ_HI_MIX_ON         = (0x0 << 6),
    MEAS2_6GHZ_HI_MIX_OFF        = (0x1 << 6),

    MEAS2_6GHZ_LO_MIX_MASK       = (0x1 << 5),
    MEAS2_6GHZ_LO_MIX_ON         = (0x0 << 5),
    MEAS2_6GHZ_LO_MIX_OFF        = (0x1 << 5),

    MEAS2_6GHZ_SWMGB_MASK        = (0x1 << 4),
    MEAS2_6GHZ_SWMGB_OFF         = (0x0 << 4),
    MEAS2_6GHZ_SWMGB_ON          = (0x1 << 4),
            
    MEAS2_6GHZ_BAND_MASK        = (0x1 << 3),
    MEAS2_6GHZ_HI_BAND          = (0x0 << 3),
    MEAS2_6GHZ_LO_BAND          = (0x1 << 3),
            
    MEAS2_6GHZ_SWA11_MASK       = (0x1 << 2),   /* baseline >= 5 */
    MEAS2_6GHZ_SWA11_0DB        = (0x0 << 2),   /* baseline >= 5 */
    MEAS2_6GHZ_SWA11_18DB       = (0x1 << 2),   /* baseline >= 5 */
            
    MEAS2_6GHZ_SWA3_MASK        = (0x1 << 1),
    MEAS2_6GHZ_SWA3_0DB         = (0x0 << 1),
    MEAS2_6GHZ_SWA3_24DB        = (0x1 << 1),
            
    MEAS2_6GHZ_SWWBGN_MASK      = (0x1 ),
    MEAS2_6GHZ_SWWBGN_6DB       = (0x0 ),
    MEAS2_6GHZ_SWWBGN_15DB      = (0x1 ),   /* baseline >= 5 */

    /* Derived */
    MEAS2_6GHZ_FREQ_MASK  = (MEAS2_6GHZ_HI_MIX_MASK | MEAS2_6GHZ_LO_MIX_MASK | MEAS2_6GHZ_BAND_MASK), 
    MEAS2_6GHZ_FREQ_RESET = (MEAS2_6GHZ_HI_MIX_OFF  | MEAS2_6GHZ_LO_MIX_OFF  | MEAS2_6GHZ_LO_BAND),
    MEAS2_6GHZ_HI_FREQ    = (MEAS2_6GHZ_HI_MIX_ON   | MEAS2_6GHZ_LO_MIX_OFF  | MEAS2_6GHZ_HI_BAND),
    MEAS2_6GHZ_LO_FREQ    = (MEAS2_6GHZ_HI_MIX_OFF  | MEAS2_6GHZ_LO_MIX_ON   | MEAS2_6GHZ_LO_BAND),
    
    MEAS2_6GHZ_RESET   = (MEAS2_6GHZ_SW1_TO_TEST | MEAS2_6GHZ_FREQ_RESET | MEAS2_6GHZ_SWMGB_OFF | MEAS2_6GHZ_SWA11_0DB | MEAS2_6GHZ_SWA3_0DB | MEAS2_6GHZ_SWWBGN_6DB ),
    MEAS2_6GHZ_TEST    = (MEAS2_6GHZ_SW1_TO_TEST),
    MEAS2_6GHZ_MEASURE = (MEAS2_6GHZ_SW1_TO_LO  ),
    MEAS2_6GHZ_LO_THRU = (MEAS2_6GHZ_SW1_TO_LO ),
    MEAS2_6GHZ_MEAS_GAIN_BIAS_ON = (MEAS2_6GHZ_SWMGB_ON),
    MEAS2_6GHZ_A11_ON  = (MEAS2_6GHZ_SWA11_18DB), /* baseline >= 5 */
    MEAS2_6GHZ_A3_ON   = (MEAS2_6GHZ_SWA3_24DB),
    MEAS2_6GHZ_A9_ON   = (MEAS2_6GHZ_SWWBGN_15DB),
    MEAS2_6GHZ_MEASURE_SETUP = (MEAS2_6GHZ_SW1_TO_LO | MEAS2_6GHZ_LO_FREQ | MEAS2_6GHZ_SWMGB_OFF | MEAS2_6GHZ_SWA11_18DB | MEAS2_6GHZ_SWA3_24DB | MEAS2_6GHZ_SWWBGN_6DB ),

    /* Turns the A1 measure amp on and off with the path */
    MEAS2_6GHZ_PATH_MASK = (MEAS2_6GHZ_SWMGB_MASK),
    MEAS2_6GHZ_THRU      = (MEAS2_6GHZ_SWMGB_OFF),
    MEAS2_6GHZ_ATTEN     = (MEAS2_6GHZ_SWMGB_OFF),
    MEAS2_6GHZ_GAIN      = (MEAS2_6GHZ_SWMGB_ON)
    } MEAS2_6GHZ_SWITCHES;

/* Meta switch type for converting bit charts for different hw */
typedef enum
    {
    MEAS1_META_RESET         = 0   ,                
    MEAS1_META_DEFAULT       ,             
    MEAS1_META_CHAN_MASK     ,             
    MEAS1_META_CH0           ,             
    MEAS1_META_CH1           ,             
    MEAS1_META_CH2           ,             
    MEAS1_META_CH3           ,             
    MEAS1_META_PATH_MASK     ,             
    MEAS1_META_THRU          ,             
    MEAS1_META_ATTEN         ,             
    MEAS1_META_GAIN          ,             
    MEAS1_META_WBIF_MASK     ,  /* 6ghz only */       
    MEAS1_META_WBIF_SCM_PATH ,  /* 6ghz only */       
    MEAS1_META_WBIF_IF_PATH   /* 6ghz only */
    } MEAS1_META_SWITCH_TYPES;

/* Meta switch type for converting bit charts for different hw */
typedef enum
    {
    MEAS2_META_RESET               = 0   ,             
    MEAS2_META_TEST                ,             
    MEAS2_META_MEASURE             ,             
    MEAS2_META_LO_THRU             ,             
    MEAS2_META_LO_ECL              ,                /* Low freq card only */
    MEAS2_META_MEAS_GAIN_BIAS_ON   ,   
    MEAS2_META_A2_ON               ,                /* Low freq card only */
    MEAS2_META_A11_ON              ,             
    MEAS2_META_A3_ON               ,             
    MEAS2_META_A9_ON               ,             
    MEAS2_META_MEASURE_SETUP       ,       
    MEAS2_META_PATH_MASK           ,           
    MEAS2_META_THRU                ,             
    MEAS2_META_ATTEN               ,           
    MEAS2_META_GAIN                ,        
    MEAS2_META_FREQ_MASK           ,             /* 6ghz card only */
    MEAS2_META_FREQ_RESET          ,             /* 6ghz card only */
    MEAS2_META_HI_FREQ             ,             /* 6ghz card only */
    MEAS2_META_LO_FREQ                          /* 6ghz card only */
    } MEAS2_META_SWITCH_TYPES;


/*
////////////////////////////////////////////////////
////  Definitions for writing to SOURCE  reg 1 ///
//
//   B7     B6     B5       B4      B3      B2       B1        B0
//   SW1_3  SW1_3  SW5      SW7     SW9     SW14     SW10_12   A1
//   ------------  -----    ------  -----   ------   --------- ----
//   00 RESET      0 THRU   0 THRU  0 G/A   0 G/A    0 20DB    0 OFF
//   01 THRU       1 COMB   1 COMB  1 PA    1 PA     1 GAIN    1 ON
//   10 ATTEN
//   11 INVALID
//
//
*/
typedef enum 
    {
    /* Fundamental Types */
    SRC1_SW1_3_MASK           = (0x3 << 6),
    SRC1_SW1_3_RESET          = (0x0 << 6),
    SRC1_SW1_3_THRU           = (0x1 << 6),
    SRC1_SW1_3_ATTEN          = (0x2 << 6),
    SRC1_SW1_3_INVALID        = (0x3 << 6),

    SRC1_SW5_MASK             = (0x1 << 5),
    SRC1_SW5_THRU             = (0x0 << 5),
    SRC1_SW5_COMB             = (0x1 << 5),

    SRC1_SW7_MASK             = (0x1 << 4),
    SRC1_SW7_THRU             = (0x0 << 4),
    SRC1_SW7_COMB             = (0x1 << 4),

    SRC1_SW9_MASK             = (0x1 << 3),
    SRC1_SW9_GAIN_ATT         = (0x0 << 3),
    SRC1_SW9_PA               = (0x1 << 3),

    SRC1_SW14_MASK            = (0x1 << 2),
    SRC1_SW14_GAIN_ATT        = (0x0 << 2),
    SRC1_SW14_PA              = (0x1 << 2),

    SRC1_SW10_12_MASK          = (0x1 << 1),
    SRC1_SW10_12_20DB          = (0x0 << 1),
    SRC1_SW10_12_GAIN          = (0x1 << 1),

    SRC1_SWA1_MASK             = (0x1),
    SRC1_SWA1_OFF              = (0x0),
    SRC1_SWA1_ON               = (0x1),

    /* Derived */
    SRC1_SW5_7_MASK         = ( SRC1_SW5_MASK | SRC1_SW7_MASK ),
    SRC1_SW5_7_THRU         = ( SRC1_SW5_THRU | SRC1_SW7_THRU ),
    SRC1_SW5_7_COMB         = ( SRC1_SW5_COMB | SRC1_SW7_COMB ), 
                             
    SRC1_SW9_14_MASK        = ( SRC1_SW9_MASK      | SRC1_SW14_MASK     ),   
    SRC1_SW9_14_GAIN_ATT    = ( SRC1_SW9_GAIN_ATT  | SRC1_SW14_GAIN_ATT ),  
    SRC1_SW9_14_PA          = ( SRC1_SW9_PA        | SRC1_SW14_PA       ),

    SRC1_SW10_12_A1_MASK    = ( SRC1_SW10_12_MASK | SRC1_SWA1_MASK ),
    SRC1_SW10_12_A1_20DB    = ( SRC1_SW10_12_20DB | SRC1_SWA1_OFF  ),
    SRC1_SW10_12_A1_GAIN    = ( SRC1_SW10_12_GAIN | SRC1_SWA1_ON   ),
    
    SRC1_RF_IN_THRU         = (SRC1_SW1_3_THRU   ),
    SRC1_RF_IN_20DB         = (SRC1_SW1_3_ATTEN  ),
    
    SRC1_RF_COMBINER        = (SRC1_SW5_7_COMB ),
    
    SRC1_RF_PA              = (SRC1_SW9_14_PA       | SRC1_SW10_12_A1_20DB ),
    SRC1_RF_ATTEN           = (SRC1_SW9_14_GAIN_ATT | SRC1_SW10_12_A1_20DB ),
    SRC1_RF_GAIN            = (SRC1_SW9_14_GAIN_ATT | SRC1_SW9_14_GAIN_ATT | SRC1_SW10_12_A1_GAIN ),
    
    SRC1_RF_RESET           = (SRC1_SW1_3_RESET | SRC1_SW5_7_THRU | SRC1_SW9_14_GAIN_ATT | SRC1_SW10_12_A1_20DB ),
    SRC1_RF_GATE_OFF        = (SRC1_RF_RESET  ),

    /* Actually, these are logical NOT masks */
    SRC1_RF_PRE_FORK_MASK   = (SRC1_SW5_7_MASK | SRC1_SW9_14_MASK | SRC1_SW10_12_A1_MASK  ),
    SRC1_RF_COMB_FORK_MASK  = (SRC1_SW1_3_MASK | SRC1_SW9_14_MASK | SRC1_SW10_12_A1_MASK  ),
    SRC1_RF_POST_FORK_MASK  = (SRC1_SW1_3_MASK | SRC1_SW5_7_MASK )
    } SRC1_SWITCHES;


/*
////////////////////////////////////////////////////
////  Definitions for writing to SOURCE  reg 2   ///
//
//   B7     B6     B5     B4     B3     B2      B1        B0
//                 SW2_4  SW2_4  SW6    SW8     SW11_13   A2
//                 ------------  -----  ------  --------  -----
//                 00 RESET      0 THRU 0 TERM   0 ATTEN  0 OFF 
//                 01 ATTEN      1 COMB 1 THRU   1 GAIN   1 ON
//                 10 THRU
//                 11 INVALID
//
//
//
*/
typedef enum 
    {
    /* Fundamental Types */
    SRC2_SW_NULL_MASK       = (0x3 << 6),
    SRC2_SW_NULL_RESET      = (0x0 << 6),
    SRC2_SW_NULL_INVALID    = (0x3 << 6),

    SRC2_SW2_4_MASK         = (0x3 << 4),
    SRC2_SW2_4_RESET        = (0x0 << 4),
    SRC2_SW2_4_ATTEN        = (0x1 << 4),
    SRC2_SW2_4_THRU         = (0x2 << 4),
    SRC2_SW2_4_INVALID      = (0x3 << 4),

    SRC2_SW6_MASK           = (0x1 << 3),
    SRC2_SW6_THRU           = (0x0 << 3),
    SRC2_SW6_COMB           = (0x1 << 3),

    SRC2_SW8_MASK           = (0x1 << 2),
    SRC2_SW8_TERM           = (0x0 << 2),
    SRC2_SW8_THRU           = (0x1 << 2),

    SRC2_SW11_13_MASK       = (0x1 << 1),
    SRC2_SW11_13_ATTEN      = (0x0 << 1),
    SRC2_SW11_13_GAIN       = (0x1 << 1),

    SRC2_SWA2_MASK          = (0x1),
    SRC2_SWA2_OFF           = (0x0),
    SRC2_SWA2_ON            = (0x1),

    /* Derived */
    SRC2_SW11_13_A2_MASK  = ( SRC2_SW11_13_MASK  | SRC2_SWA2_MASK ),
    SRC2_SW11_13_A2_ATTEN = ( SRC2_SW11_13_ATTEN | SRC2_SWA2_OFF  ),
    SRC2_SW11_13_A2_GAIN  = ( SRC2_SW11_13_GAIN  | SRC2_SWA2_ON   ),
    
    SRC2_AUX_IN_OPEN        = (SRC2_SW_NULL_RESET | SRC2_SW2_4_RESET | SRC2_SW6_THRU | SRC2_SW8_TERM | SRC2_SW11_13_A2_ATTEN ),
    SRC2_AUX_IN_THRU        = (SRC2_SW2_4_THRU  ),
    SRC2_AUX_IN_20DB        = (SRC2_SW2_4_ATTEN ),

    SRC2_AUX_COMBINER       = (SRC2_SW6_COMB  ),
    
    SRC2_AUX_TERM           = (SRC2_SW8_TERM  ),
    SRC2_AUX_ATTEN          = (SRC2_SW8_THRU | SRC2_SW11_13_A2_ATTEN  ),
    SRC2_AUX_GAIN           = (SRC2_SW8_THRU | SRC2_SW11_13_A2_GAIN   ),
    
    SRC2_AUX_RESET          = (SRC2_SW_NULL_RESET | SRC2_SW2_4_RESET | SRC2_SW6_THRU | SRC2_SW8_TERM | SRC2_SW11_13_A2_ATTEN  ),
    SRC2_AUX_GATE_OFF       = (SRC2_AUX_RESET   ),
    SRC2_AUX_PRE_FORK_MASK  = (SRC2_SW_NULL_MASK | SRC2_SW6_MASK   | SRC2_SW8_MASK | SRC2_SW11_13_A2_MASK   ),
    SRC2_AUX_COMB_FORK_MASK = (SRC2_SW_NULL_MASK | SRC2_SW2_4_MASK | SRC2_SW8_MASK | SRC2_SW11_13_A2_MASK ),
    SRC2_AUX_POST_FORK_MASK = (SRC2_SW_NULL_MASK | SRC2_SW2_4_MASK | SRC2_SW6_MASK )
    } SRC2_SWITCHES;
        
/*
////////////////////////////////////////////////////
////  Definitions for writing to SOURCE  reg 3 ///
//   B7     B6     B5      B4      B3      B2      B1      B0
//          SW16   SW19    SW20    SW21    SW22    SW23    SW24
//                                 CH0     CH1     CH2     CH3
//         ------  ------  ------  ------  ------  ------  ------
//         0 CH0/1 0 CH0   0 CH2   0 TERM  0 TERM   0 TERM  0 TERM
//         1 CH2/3 1 CH1   1 CH3   1 CONN  1 CONN   1 CONN  1 CONN
//
//
*/
typedef enum 
    {
        /* Fundamental Types */
    SRC3_SW_NULL_MASK       = (0x1 << 7),
    SRC3_SW_NULL_RESET      = (0x0 << 7),
    SRC3_SW_NULL_INVALID    = (0x1 << 7),

    SRC3_SW16_MASK          = (0x1 << 6),
    SRC3_SW16_CH0_1         = (0x0 << 6),
    SRC3_SW16_CH2_3         = (0x1 << 6),

    SRC3_SW19_MASK          = (0x1 << 5),
    SRC3_SW19_CH0           = (0x0 << 5),
    SRC3_SW19_CH1           = (0x1 << 5),

    SRC3_SW20_MASK          = (0x1 << 4),
    SRC3_SW20_CH2           = (0x0 << 4),
    SRC3_SW20_CH3           = (0x1 << 4),

    SRC3_SW21_MASK          = (0x1 << 3),
    SRC3_SW21_TERM          = (0x0 << 3),
    SRC3_SW21_CONN          = (0x1 << 3),

    SRC3_SW22_MASK          = (0x1 << 2),
    SRC3_SW22_TERM          = (0x0 << 2),
    SRC3_SW22_CONN          = (0x1 << 2),

    SRC3_SW23_MASK          = (0x1 << 1),
    SRC3_SW23_TERM          = (0x0 << 1),
    SRC3_SW23_CONN          = (0x1 << 1),

    SRC3_SW24_MASK          = (0x1     ),
    SRC3_SW24_TERM          = (0x0     ),
    SRC3_SW24_CONN          = (0x1     ),

    /* Derived */
    SRC3_RF_LAST_STAGE_CH0  = (SRC3_SW21_CONN  ),
    SRC3_RF_LAST_STAGE_CH1  = (SRC3_SW22_CONN  ),
    SRC3_RF_LAST_STAGE_CH2  = (SRC3_SW23_CONN  ),
    SRC3_RF_LAST_STAGE_CH3  = (SRC3_SW24_CONN  ),
    
    SRC3_RF_CH0             = (SRC3_SW16_CH0_1 | SRC3_SW19_CH0  | SRC3_SW21_CONN  ),
    SRC3_RF_CH1             = (SRC3_SW16_CH0_1 | SRC3_SW19_CH1  | SRC3_SW22_CONN  ),
    SRC3_RF_CH2             = (SRC3_SW16_CH2_3 | SRC3_SW20_CH2  | SRC3_SW23_CONN  ),
    SRC3_RF_CH3             = (SRC3_SW16_CH2_3 | SRC3_SW20_CH3  | SRC3_SW24_CONN  ),
    SRC3_CHAN_MASK          = (SRC3_SW21_MASK  | SRC3_SW22_MASK | SRC3_SW23_MASK | SRC3_SW24_MASK  ),
    
    SRC3_RF_RESET           = (0x00  )
    } SRC3_SWITCHES;
    
/*
////////////////////////////////////////////////////
////  Definitions for writing to SOURCE  reg 4 ///
//   B7     B6     B5      B4      B3      B2      B1      B0
//          SW15   SW17    SW18    SW25    SW26    SW27    SW28
//                                 CH0     CH1     CH2     CH3
//         ------  ------  ------  ------  ------  ------  ------
//         1 CH0/1 1 CH0   1 CH2   0 RF    0 RF     0 RF    0 RF  
//         0 CH2/3 0 CH1   0 CH3   1 AUX   1 AUX    1 AUX   1 AUX 
//
//
*/
typedef enum 
    {
        /* Fundamental Types */
    SRC4_SW_NULL_MASK       = (0x1 << 7),
    SRC4_SW_NULL_RESET      = (0x0 << 7),
    SRC4_SW_NULL_INVALID    = (0x1 << 7),

    SRC4_SW15_MASK          = (0x1 << 6),
    SRC4_SW15_CH0_1         = (0x1 << 6),
    SRC4_SW15_CH2_3         = (0x0 << 6),

    SRC4_SW17_MASK          = (0x1 << 5),
    SRC4_SW17_CH0           = (0x1 << 5),
    SRC4_SW17_CH1           = (0x0 << 5),

    SRC4_SW18_MASK          = (0x1 << 4),
    SRC4_SW18_CH2           = (0x1 << 4),
    SRC4_SW18_CH3           = (0x0 << 4),

    SRC4_SW25_MASK          = (0x1 << 3),
    SRC4_SW25_RF            = (0x0 << 3),
    SRC4_SW25_AUX           = (0x1 << 3),

    SRC4_SW26_MASK          = (0x1 << 2),
    SRC4_SW26_RF            = (0x0 << 2),
    SRC4_SW26_AUX           = (0x1 << 2),

    SRC4_SW27_MASK          = (0x1 << 1),
    SRC4_SW27_RF            = (0x0 << 1),
    SRC4_SW27_AUX           = (0x1 << 1),

    SRC4_SW28_MASK          = (0x1 ),
    SRC4_SW28_RF            = (0x0 ),
    SRC4_SW28_AUX           = (0x1 ),

    /* Derived */
    SRC4_AUX_LAST_STAGE_CH0 = (SRC4_SW25_AUX   ),
    SRC4_AUX_LAST_STAGE_CH1 = (SRC4_SW26_AUX   ),
    SRC4_AUX_LAST_STAGE_CH2 = (SRC4_SW27_AUX   ),
    SRC4_AUX_LAST_STAGE_CH3 = (SRC4_SW28_AUX   ),
    
    SRC4_AUX_CH0            = (SRC4_SW15_CH0_1 | SRC4_SW17_CH0 | SRC4_SW25_AUX ),
    SRC4_AUX_CH1            = (SRC4_SW15_CH0_1 | SRC4_SW17_CH1 | SRC4_SW26_AUX ),
    SRC4_AUX_CH2            = (SRC4_SW15_CH2_3 | SRC4_SW18_CH2 | SRC4_SW27_AUX ),
    SRC4_AUX_CH3            = (SRC4_SW15_CH2_3 | SRC4_SW18_CH3 | SRC4_SW28_AUX ),
    SRC4_AUX_RESET          = (0x0  )
    } SRC4_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_MODULE_SEL_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1 hdAmod1 1 hdAmod2 1 hdAmod3 1 hdAmod4 1 hdBmod1 1 hdBmod2 1 hdBmod3 1 hdBmod4
//
//  Encodes the head and testhead module that is being talked to.
//  NOTE: Only 1 can be selected.  These should not be or'ed
*/
typedef enum 
    {
    MUX_HEAD_A_MOD_SEL_1     = (0x01 << 7) ,
    MUX_HEAD_A_MOD_SEL_2     = (0x01 << 6) ,
    MUX_HEAD_A_MOD_SEL_3     = (0x01 << 5) ,
    MUX_HEAD_A_MOD_SEL_4     = (0x01 << 4) ,
    MUX_HEAD_B_MOD_SEL_1     = (0x01 << 3) ,
    MUX_HEAD_B_MOD_SEL_2     = (0x01 << 2) ,
    MUX_HEAD_B_MOD_SEL_3     = (0x01 << 1) ,
    MUX_HEAD_B_MOD_SEL_4     = (0x01)      ,
    MUX_MODULE_SEL_HD_A_MASK     = (0xf0 ) ,
    MUX_MODULE_SEL_HD_B_MASK     = (0x0f ) ,
    MUX_MODULE_SEL_RESET = 0               
    } MUX_MODULE_SEL_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_MODULE_OE_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1 hdAmod1 1 hdAmod2 1 hdAmod3 1 hdAmod4 1 hdBmod1 1 hdBmod2 1 hdBmod3 1 hdBmod4
//
//  Encodes the head and testhead module that is being listened to.
//  NOTE: Only 1 can be selected.  These should not be or'ed
*/
typedef enum 
    {
    MUX_HEAD_A_MOD_OE_1         = (0x01 << 7) ,
    MUX_HEAD_A_MOD_OE_2         = (0x01 << 6) ,
    MUX_HEAD_A_MOD_OE_3         = (0x01 << 5) ,
    MUX_HEAD_A_MOD_OE_4         = (0x01 << 4) ,
    MUX_HEAD_B_MOD_OE_1         = (0x01 << 3) ,
    MUX_HEAD_B_MOD_OE_2         = (0x01 << 2) ,
    MUX_HEAD_B_MOD_OE_3         = (0x01 << 1) ,
    MUX_HEAD_B_MOD_OE_4         = (0x01)      ,
    MUX_MODULE_OE_HD_A_MASK     = (0xf0 ) ,
    MUX_MODULE_OE_HD_B_MASK     = (0x0f ) ,
    MUX_MODULE_OE_RESET = 0               
    } MUX_MODULE_OE_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_RF_CTL_1_SWITCHES ///
// B7          B6          B5          B4          B3          B2          B1          B0       
// ---------   ---------   ---------   ---------   ----------  ----------  ----------  ----------
// 0 SRC3_B_3  0 SRC3_A_3  0 SRC4_B_4  0 SRC4_A_4  0 SRC2_B_2  0 SRC2_A_2  0 SRC1_B_1  0 SRC1_A_1
// 1 SRC3_B_1  1 SRC3_A_1  1 SRC4_B_2  1 SRC4_A_2  1 SRC2_B_4  1 SRC2_A_4  1 SRC1_B_3  1 SRC1_A_3
//
// Encodes the connection between the <gen>_<hd>_<module>.  
//
*/
typedef enum 
    {
    MUX_CTL_SRC3_B_3    = (0x00   << 7) ,
    MUX_CTL_SRC3_B_1    = (0x01   << 7) ,
    MUX_CTL_SRC3_A_3    = (0x00   << 6) ,
    MUX_CTL_SRC3_A_1    = (0x01   << 6) ,
    MUX_CTL_SRC4_B_4    = (0x00   << 5) ,
    MUX_CTL_SRC4_B_2    = (0x01   << 5) ,
    MUX_CTL_SRC4_A_4    = (0x00   << 4) ,
    MUX_CTL_SRC4_A_2    = (0x01   << 4) ,
    MUX_CTL_SRC2_B_2    = (0x00   << 3) ,
    MUX_CTL_SRC2_B_4    = (0x01   << 3) ,
    MUX_CTL_SRC2_A_2    = (0x00   << 2) ,
    MUX_CTL_SRC2_A_4    = (0x01   << 2) ,
    MUX_CTL_SRC1_B_1    = (0x00   << 1) ,
    MUX_CTL_SRC1_B_3    = (0x01   << 1) ,
    MUX_CTL_SRC1_A_1    = (0x00   ) ,
    MUX_CTL_SRC1_A_3    = (0x01   ) 
    } MUX_RF_CTL_1_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_RF_CTL_2_SWITCHES ///
// B7        B6        B5/B4              B3        B2        B1        B0      
// --------  --------  ---------------    --------  --------  --------  --------
// 0 LO_ODD  0 LO_MEAS 00 AUX_TO_EVEN     0 LO_B_2  0 LO_A_2  0 LO_B_1  0 LO_A_1
// 1 LO_EVEN 1 LO_SRC  01 N/A             1 LO_B_4  1 LO_A_4  1 LO_B_3  1 LO_A_3
//                     10 N/A
//                     11 AUX_ODD_LO_EVEN
*/
typedef enum 
    {
    MUX_RF_CTL_2_LO_ODD            = (0x00 << 7) ,
    MUX_RF_CTL_2_LO_EVEN           = (0x01 << 7) ,
    MUX_RF_CTL_2_LO_MEAS           = (0x00 << 6) ,
    MUX_RF_CTL_2_LO_SRC            = (0x01 << 6) ,
    MUX_RF_CTL_2_AUX_TO_EVEN       = (0x00 << 4) ,
    MUX_RF_CTL_2_AUX_ODD_LO_EVEN   = (0x03 << 4) ,
    MUX_RF_CTL_2_LO_B_2            = (0x00 << 3) ,
    MUX_RF_CTL_2_LO_B_4            = (0x01 << 3) ,
    MUX_RF_CTL_2_LO_A_2            = (0x00 << 2) ,
    MUX_RF_CTL_2_LO_A_4            = (0x01 << 2) ,
    MUX_RF_CTL_2_LO_B_1            = (0x00 << 1) ,
    MUX_RF_CTL_2_LO_B_3            = (0x01 << 1) ,
    MUX_RF_CTL_2_LO_A_1            = (0x00 ) ,
    MUX_RF_CTL_2_LO_A_3            = (0x01 ) 
    } MUX_RF_CTL_2_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_IF_200KHZ_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_IF_200KHZ
    } MUX_IF_200KHZ_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_POWER_AMP_SWITCHES ///
//
// B7        B6        B5        B4        B3        B2        B1        B0      
// 0 = OFF
// 1 = ON
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1 hdAmod1 1 hdAmod2 1 hdAmod3 1 hdAmod4 1 hdBmod1 1 hdBmod2 1 hdBmod3 1 hdBmod4
//
//  Encodes the head and testhead module that the power amp is on for
*/
typedef enum 
    {
    POWER_AMP_HD_A_MOD_1_OFF           = (0x00 << 7) ,
    POWER_AMP_HD_A_MOD_1_ON            = (0x01 << 7) ,
    POWER_AMP_HD_A_MOD_2_OFF           = (0x00 << 6) ,
    POWER_AMP_HD_A_MOD_2_ON            = (0x01 << 6) ,
    POWER_AMP_HD_A_MOD_3_OFF           = (0x00 << 5) ,
    POWER_AMP_HD_A_MOD_3_ON            = (0x01 << 5) ,
    POWER_AMP_HD_A_MOD_4_OFF           = (0x00 << 4) ,
    POWER_AMP_HD_A_MOD_4_ON            = (0x01 << 4) ,
    POWER_AMP_HD_B_MOD_1_OFF           = (0x00 << 3) ,
    POWER_AMP_HD_B_MOD_1_ON            = (0x01 << 3) ,
    POWER_AMP_HD_B_MOD_2_OFF           = (0x00 << 2) ,
    POWER_AMP_HD_B_MOD_2_ON            = (0x01 << 2) ,
    POWER_AMP_HD_B_MOD_3_OFF           = (0x00 << 1) ,
    POWER_AMP_HD_B_MOD_3_ON            = (0x01 << 1) ,
    POWER_AMP_HD_B_MOD_4_OFF           = (0x00 ) ,
    POWER_AMP_HD_B_MOD_4_ON            = (0x01 ) ,
    POWER_AMP_HD_A_MASK                = (0xf0 ) ,
    POWER_AMP_HD_B_MASK                = (0x0f ) 
    } MUX_POWER_AMP_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_TEMP_CTL_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_TEMP_CTL
    } MUX_TEMP_CTL_SWITCHES;

/*
////  Definitions for writing to MUX_MODULATION_CTL_1_SWITCHES ///
//
//                                                                          
//                                                          aux_gen_1      
//                                                          +--------+  0                     +-------------------------+                            
//                                                          |     o--|-----+------------------| Gen 1 - I signal input  |                                                                       
//               mod_ctrl_0      +--------------------------|--o---  |                        +-------------------------+                                                                            
//               +--------+  0   |                          |     o--|-----+      aux_mod                                   
//               |     o--|------+                          +--------+  1  |  0  +--------+                                 
//   I_Chan_1 ---|--o---  |                                                +-----|--o     |   +-------------------------+   
//               |     o--|------+                                               |  ---o--|---| AuxGen - I signal input |   
//               +--------+  1   |                                         +-----|--o     |   +-------------------------+   
//				 |                                         |  1  +--------+                                 
//                               |                                         |                                             
//                               |       mod_ctrl_1         aux_gen_2      |                          
//                               |    1  +--------+         +--------+  1  |
//                               +-------|--o     |         |     o--|-----+                                                                              
//				         |  ---o--|---------|--o---  |                        +-------------------------+ 
//   I_Chan_2 ---------------------------|--o     |    	    |     o--|------------------------| Gen 2 - I signal input  |              
//                                    0  +--------+         +--------+  0                     +-------------------------+         
//                                                                          
//                                                                          
//                                                          aux_gen_1      
//                                                          +--------+  0                     +-------------------------+                            
//                                                          |     o--|-----+------------------| Gen 1 - Q signal input  |                                                                       
//               mod_ctrl_2      +--------------------------|--o---  |                        +-------------------------+                                                                            
//               +--------+  0   |                          |     o--|-----+      aux_mod                                   
//               |     o--|------+                          +--------+  1  |  0  +--------+                                 
//   Q_Chan_1 ---|--o---  |                                                +-----|--o     |   +-------------------------+   
//               |     o--|------+                                               |  ---o--|---| AuxGen - Q signal input |   
//               +--------+  1   |                                         +-----|--o     |   +-------------------------+   
//				 |                                         |  1  +--------+                                 
//                               |                                         |                                             
//                               |       mod_ctrl_3         aux_gen_2      |                          
//                               |    1  +--------+         +--------+  1  |
//                               +-------|--o     |         |     o--|-----+                                                                              
//				         |  ---o--|---------|--o---  |                        +-------------------------+ 
//   Q_Chan_2 ---------------------------|--o     |    	    |     o--|------------------------| Gen 2 - Q signal input  |              
//                                    0  +--------+         +--------+  0                     +-------------------------+         
//                                                                          
//                                                                          
//
// B7        B6          B5           B4          B3          B2           B1           B0      
// UNUSED    aux_mod     aux_gen_2    aux_gen_1   mod_ctrl_3  mod_ctrl_2   mod_ctrl_1   mod_ctrl_0                                                       
// --------  --------    --------     --------    --------    --------     --------     --------
// 0         0 AUXIQ_1   0 GEN2_IQ12  0 GEN1_IQ1  0 Q12_Q2    0 Q1_Q1      0 I12_I2     0 I1_I1      
// 1         1 AUXIQ_12  1 AUX_IQ12   1 AUX_IQ1   1 Q12_Q1    1 Q12_Q1     1 I12_I1     1 I12_I1 
//
// This incredibly cryptic bit chart sets up IQ modulation as per the diagram
// above.  
*/
typedef enum 
    {
    AUX_MOD_AUXIQ_1        = (0x00 << 6) ,
    AUX_MOD_AUXIQ_12       = (0x01 << 6) ,
    AUX_MOD_AUXIQ_MASK     = (0x01 << 6) ,

    AUX_GEN_2_GEN2_IQ12    = (0x00 << 5) ,
    AUX_GEN_2_AUX_IQ12     = (0x01 << 5) ,
    AUX_GEN_2_IQ12_MASK    = (0x01 << 5) ,
    
    AUX_GEN_1_GEN1_IQ1     = (0x00 << 4) ,
    AUX_GEN_1_AUX_IQ1      = (0x01 << 4) ,
    AUX_GEN_1_IQ1_MASK     = (0x01 << 4) ,
    
    MOD_CTRL_3_Q12_Q2      = (0x00 << 3) ,
    MOD_CTRL_3_Q12_Q1      = (0x01 << 3) ,
    MOD_CTRL_3_Q12_MASK    = (0x01 << 3) ,
    
    MOD_CTRL_2_Q1_Q1       = (0x00 << 2) ,
    MOD_CTRL_2_Q12_Q1      = (0x01 << 2) ,
    MOD_CTRL_2_Q1_MASK     = (0x01 << 2) ,
    
    MOD_CTRL_1_I12_I2      = (0x00 << 1) ,
    MOD_CTRL_1_I12_I1      = (0x01 << 1) ,
    MOD_CTRL_1_I12_MASK    = (0x01 << 1) ,
    
    MOD_CTRL_0_I1_I1       = (0x00 ) ,
    MOD_CTRL_0_I12_I1      = (0x01 ) ,
    MOD_CTRL_0_I1_MASK     = (0x01 ) ,

    /* Derived */
    GEN1_IQ_CHAN1          = (                       AUX_GEN_1_GEN1_IQ1  | MOD_CTRL_2_Q1_Q1  | MOD_CTRL_0_I1_I1 ) ,
    AUX_IQ_CHAN1_VIA_GEN1  = ( AUX_MOD_AUXIQ_1     | AUX_GEN_1_AUX_IQ1   | MOD_CTRL_2_Q1_Q1  | MOD_CTRL_0_I1_I1 ) ,
    AUX_IQ_CHAN1_VIA_GEN2  = ( AUX_MOD_AUXIQ_12    | AUX_GEN_2_AUX_IQ12  | MOD_CTRL_1_I12_I1 | MOD_CTRL_3_Q12_Q1 | MOD_CTRL_2_Q12_Q1 | MOD_CTRL_0_I12_I1 ),
    GEN2_IQ_CHAN1          = (                       AUX_GEN_2_GEN2_IQ12 | MOD_CTRL_1_I12_I1 | MOD_CTRL_3_Q12_Q1 | MOD_CTRL_2_Q12_Q1 | MOD_CTRL_0_I12_I1 ),
    AUX_IQ_CHAN2           = ( AUX_MOD_AUXIQ_12    | AUX_GEN_2_AUX_IQ12  | MOD_CTRL_1_I12_I2 | MOD_CTRL_3_Q12_Q2 ),
    GEN2_IQ_CHAN2          = (                       AUX_GEN_2_GEN2_IQ12 | MOD_CTRL_1_I12_I2 | MOD_CTRL_3_Q12_Q2 ),
    IQ_CHAN1_VIA_GEN1_MASK = ( AUX_GEN_1_IQ1_MASK  | MOD_CTRL_2_Q1_MASK  | MOD_CTRL_0_I1_MASK ),
    IQ_CHAN1_VIA_GEN2_MASK = ( AUX_GEN_2_IQ12_MASK | MOD_CTRL_3_Q12_MASK | MOD_CTRL_2_Q1_MASK  | MOD_CTRL_1_I12_MASK | MOD_CTRL_0_I1_MASK ),
    IQ_CHAN2_MASK          = ( AUX_GEN_2_IQ12_MASK | MOD_CTRL_3_Q12_MASK | MOD_CTRL_1_I12_MASK ),
    AUX_IQ_CHAN1_VIA_GEN1_MASK = ( IQ_CHAN1_VIA_GEN1_MASK | AUX_MOD_AUXIQ_MASK ),
    AUX_IQ_CHAN1_VIA_GEN2_MASK = ( IQ_CHAN1_VIA_GEN2_MASK | AUX_MOD_AUXIQ_MASK ),
    AUX_IQ_CHAN2_MASK          = ( IQ_CHAN2_MASK          | AUX_MOD_AUXIQ_MASK ),
    MUX_MODULATION_IQ_RESET    = ( AUX_MOD_AUXIQ_12 | AUX_GEN_2_GEN2_IQ12 | AUX_GEN_1_AUX_IQ1 | MOD_CTRL_3_Q12_Q1 | MOD_CTRL_2_Q1_Q1 | MOD_CTRL_1_I12_I1 | MOD_CTRL_0_I1_I1 ),
    
    MC1_TOTAL_RESET = MUX_MODULATION_IQ_RESET 
    } MUX_MODULATION_CTL_1_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_MODULATION_CTL_2_SWITCHES ///
//                                                            
//                    mod_ctl_15
//                 0  +--------+                       +---- Gen1 Pwr Ramp                         
//  Onboard DAC1 -----|--o     |                       |                                        
//                    |  ---o--|-----+-----------------+---- Gen1 AM      
//  AM_CHAN_1    -----|--o     |     |
//                 1  +--------+     |                                     
//                                   |     mod_ctl_4         
//                    mod_ctl_16     |  1  +--------+   +---- Gen2 Pwr Ramp 
//                 0  +--------+     +-----|--o     |   |
//  Onboard DAC2 -----|--o     |           |  ---o--|---+---- Gen2 AM      
//                    |  ---o--|-----------|--o     |                                     
//  AM_CHAN_2    -----|--o     |        0  +--------+  
//                 1  +--------+                                          
//                                                            
//                        
// B7       B6       B5       B4       B3       B2              B1          B0      
// UNUSED   UNUSED   UNUSED   UNUSED   UNUSED   mod_ctl_4       mod_ctl_16  mod_ctl_15
// -------- -------- -------- -------- -------- --------        --------    --------
// 0        0        0        0        0        0 AMDAC2_GEN2   0 DAC2      0 DAC1   
// 1        1        1        1        1        1 AMDAC1_GEN12  1 AM_2      1 AM_1      
//                                                                                   
*/
typedef enum 
    {
    MC2_AMDAC2_GEN2       = ( 0x00 << 2),
    MC2_AMDAC1_GEN12      = ( 0x01 << 2),
    MC2_AMDAC_MASK        = ( 0x01 << 2),

    MC2_DAC2              = ( 0x00 << 1),
    MC2_AM_2              = ( 0x01 << 1),
    MC2_AMDAC2_MASK       = ( 0x01 << 1),

    MC2_DAC1              = ( 0x00 ),
    MC2_AM_1              = ( 0x01 ),
    MC2_AMDAC1_MASK       = ( 0x01 ),

    /* Derived */
    MC2_DAC1_GEN1  = ( MC2_DAC1 ),
    MC2_AM_1_GEN1  = ( MC2_AM_1 ),
    MC2_GEN1_MASK  = ( MC2_AMDAC1_MASK ),

    MC2_DAC1_GEN12  = ( MC2_DAC1 | MC2_AMDAC1_GEN12),
    MC2_AM_1_GEN12  = ( MC2_AM_1 | MC2_AMDAC1_GEN12),
    MC2_GEN12_MASK  = ( MC2_AMDAC_MASK | MC2_AMDAC1_MASK ),
    
    MC2_DAC2_GEN2   = ( MC2_DAC2 | MC2_AMDAC2_GEN2),
    MC2_AM_2_GEN2   = ( MC2_AM_2 | MC2_AMDAC2_GEN2),
    MC2_GEN2_MASK   = ( MC2_AMDAC_MASK | MC2_AMDAC2_MASK ),

    MC2_AM_EXT_RESET = ( MC2_DAC1 | MC2_DAC2 | MC2_AMDAC2_GEN2 ),
    MC2_TOTAL_RESET  = ( MC2_AM_EXT_RESET )
    } MUX_MODULATION_CTL_2_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_MODULATION_CTL_3_SWITCHES ///
//                        
//                          mod_ctl_10
//                       0  +--------+ 
//                          |  o     | 
//                          |  ---o--|-------- Pulse Gen 1
//    Dig Ch 1 -----+-------|--o     | 
//                  |    1  +--------+ 
//                  |   
//                  |       mod_ctl_9
//                  |    0  +--------+  
//                  |       |  o     |  
//                  |       |  ---o--|----+
//                  +-------|--o     |    |
//                       1  +--------+    |
//                                        |
//                  +---------------------+
//                  |   
//                  |       mod_ctl_12
//                  |    0  +--------+  
//                  |       |  o     |  
//                  |       |  ---o--|----+
//                  +-------|--o     |    |
//                       1  +--------+    |
//                                        |
//                          mod_ctl_11    |
//                       0  +--------+    |
//                          |  o     |    |
//                          |  ---o--|----+--- Pulse Gen 2
//    Dig Ch 2 -------------|--o     | 
//                       1  +--------+ 
//                        
//                        
//   B7       B6       B5       B4       B3                 B2                  B1                  B0
//   UNUSED   UNUSED   UNUSED   UNUSED   mod_ctl_11         mod_ctl_12          mod_ctl_9           mod_ctl_10                                                  
//   -------- -------- -------- -------- --------           --------            --------            --------
//   0        0        0        0        0 PULSE2_GEN2_OFF  0 PULSE1B_GEN2_OFF  0 PULSE1A_GEN2_OFF  0 PULSE1_GEN1_OFF          
//   1        1        1        1        1 PULSE2_GEN2_ON   1 PULSE1B_GEN2_ON   1 PULSE1A_GEN2_ON   1 PULSE1_GEN1_ON         
//
*/
typedef enum 
    {
    MC3_PULSE2_GEN2_OFF       = ( 0x00 << 3),
    MC3_PULSE2_GEN2_ON        = ( 0x01 << 3),
    MC3_PULSE2_GEN2_MASK      = ( 0x01 << 3),

    MC3_PULSE1B_GEN2_OFF      = ( 0x00 << 2),
    MC3_PULSE1B_GEN2_ON       = ( 0x01 << 2),
    MC3_PULSE1B_GEN2_MASK     = ( 0x01 << 2),
                              
    MC3_PULSE1A_GEN2_OFF      = ( 0x00 << 1),
    MC3_PULSE1A_GEN2_ON       = ( 0x01 << 1),
    MC3_PULSE1A_GEN2_MASK     = ( 0x01 << 1),

    MC3_PULSE1_GEN1_OFF       = ( 0x00 ),
    MC3_PULSE1_GEN1_ON        = ( 0x01 ),
    MC3_PULSE1_GEN1_MASK      = ( 0x01 ),

    /* Derived */
    MC3_GEN1_PULSE_OFF  = ( MC3_PULSE1_GEN1_OFF ),
    MC3_GEN1_PULSE_MASK = ( MC3_PULSE1_GEN1_MASK ),
    MC3_GEN2_PULSE_OFF  = ( MC3_PULSE1B_GEN2_OFF  | MC3_PULSE1A_GEN2_OFF  | MC3_PULSE1_GEN1_OFF ),
    MC3_GEN2_PULSE_MASK = ( MC3_PULSE1B_GEN2_MASK | MC3_PULSE1A_GEN2_MASK | MC3_PULSE1_GEN1_MASK ),

    MC3_GEN1_PULSE1_ON = ( MC3_PULSE1_GEN1_ON ),
    MC3_GEN2_PULSE2_ON = ( MC3_PULSE2_GEN2_ON ),
    MC3_GEN2_PULSE1_ON = ( MC3_PULSE1B_GEN2_ON | MC3_PULSE1A_GEN2_ON | MC3_PULSE1_GEN1_ON ),
    
    MC3_PULSE_RESET = ( MC3_PULSE2_GEN2_OFF | MC3_PULSE1B_GEN2_OFF | MC3_PULSE1A_GEN2_OFF | MC3_PULSE1_GEN1_OFF ),
    MC3_TOTAL_RESET = ( MC3_PULSE_RESET )
    } MUX_MODULATION_CTL_3_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_RESERVED_1_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_RESERVED_1
    } MUX_RESERVED_1_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_RESERVED_2_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_RESERVED_2
    } MUX_RESERVED_2_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_DAC_1_1_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_DAC_1_1
    } MUX_DAC_1_1_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to  ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_DAC_1_2
    } MUX_DAC_1_2_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_DAC_2_1_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_DAC_2_1
    } MUX_DAC_2_1_SWITCHES;

/*
////////////////////////////////////////////////////
////  Definitions for writing to MUX_DAC_2_2_SWITCHES ///
// B7        B6        B5        B4        B3        B2        B1        B0      
// --------  --------  --------  --------  --------  --------  --------  --------
// 0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET   0 RESET 
// 1         1         1         1         1         1         1         1       
//
//
*/
typedef enum 
    {
    NUM_MUX_DAC_2_2
    } MUX_DAC_2_2_SWITCHES;

/*
////////////////////////////////////////////////////
////  DEFINITIONS FOR TC-BASED QUAD PORT MODULES
//
// B7 (SW_1A)      B6 (SW_1B)      B5 (SW_2A)    B4 (SW_2B)    B3 (SW_3A)    B2 (SW_3B)    B1            B0      
// ----------      ----------      ----------    ----------    ----------    ----------    --------      --------
// 0 SW1_1_2_GND   0 SW1_3_4_CONN  0 SW2_1_GND   0 SW2_2_CONN  0 SW3_3_GND   0 SW3_4_CONN  0 RX_MEASURE  0 EXT_SRC
// 1 SW1_1_2_CONN  1 SW1_3_4_GND   1 SW2_1_CONN  1 SW2_2_GND   1 SW3_3_CONN  1 SW3_4_GND   1 TX_SOURCE   1 TM_SRC
//
//   Note that the 4-1 mux (Bits 7-2) consists of 3 pairs of switches, each
//   one is keyed as follows:
// 
//   up = 0      GND<--o up
//   dn = 1            ----o---- Bits 7,5,3
//                 +---o dn
//                 |
//           ------+
//                 |
//                 +---o up
//                     ----o---- Bits 6,4,2
//               GND<--o dn
//
//   The switches in the TM are laid out as follows:
//                                                                                           
//                                 +------------------------------------- Site 1 SRC/MSR (Bit 1) --                                                       
//                                 |                                         |                
//                                 |                       +-----------------+                                 
//                                 |                       |               
//                                 +-----------------------(------------- Site 2 SRC/MSR (Bit 1) --                                                                       
//                                 |                       |                 |                 
//                                 |                       |   +-------------+
//                      +----------+ 1:4 Splitter          |   |                           
//                      |SRC       |                       |   |                           
//                      |          +-----------------------(---(--------- Site 3 SRC/MSR (Bit 1) --                                                 
//                      |          |                       |   |             |                  
//                      |          |                       |   |   +---------+                          
//                      |          |                       |   |   |       
//                      |          +-----------------------(---(---(----- Site 4 SRC/MSR (Bit 1) --                          
//                      |                                  |   |   |         |                   
//                      |                                  |   |   |   +-----+
//   TM/EXT SRC --- SRC/MSR (Bit 1)                        |   |   |   |
//    (Bit 0)           |                                  |   |   |   |
//                      |                         +--------+   |   |   |
//                      |                         |            |   |   |
//                      |              +-----SW2 (Bits 5,4)    |   |   |
//                      |              |          |            |   |   |
//                      | MSR          |          +------------+   |   |
//                      +---------SW1 (Bits 7,6)                   |   |
//                                     |          +----------------+   |
//                                     |          |                    |
//                                     +-----SW3 (Bits 3,2)            |
//                                                |                    |
//                                                +--------------------+
//
////////////////////////////////////////////////////
*/
typedef enum
    {
    /* Fundamental */
    RFMP_QUAD_TM_SRC         = ( 1 << 0 ),
    RFMP_QUAD_EXT_SRC        = ( 0 << 0 ),
    RFMP_QUAD_SRC_RELAY_MASK = ( 1 << 0 ),

    RFMP_QUAD_TX_SOURCE      = ( 1 << 1 ),
    RFMP_QUAD_RX_MEASURE     = ( 0 << 1 ),
    RFMP_QUAD_SRC_MSR_MASK   = ( 1 << 1 ),
                             
    RFMP_QUAD_SW3_4_CONN      = ( 0 << 2 ),
    RFMP_QUAD_SW3_4_GND       = ( 1 << 2 ),
    RFMP_QUAD_SW3_4_MASK      = ( 1 << 2 ),
                             
    RFMP_QUAD_SW3_3_CONN      = ( 1 << 3 ),
    RFMP_QUAD_SW3_3_GND       = ( 0 << 3 ),
    RFMP_QUAD_SW3_3_MASK      = ( 1 << 3 ),
                             
    RFMP_QUAD_SW2_2_CONN      = ( 0 << 4 ),
    RFMP_QUAD_SW2_2_GND       = ( 1 << 4 ),
    RFMP_QUAD_SW2_2_MASK      = ( 1 << 4 ),
                             
    RFMP_QUAD_SW2_1_CONN      = ( 1 << 5 ),
    RFMP_QUAD_SW2_1_GND       = ( 0 << 5 ),
    RFMP_QUAD_SW2_1_MASK      = ( 1 << 5 ),
                             
    RFMP_QUAD_SW1_3_4_CONN    = ( 0 << 6 ),
    RFMP_QUAD_SW1_3_4_GND     = ( 1 << 6 ),
    RFMP_QUAD_SW1_3_4_MASK    = ( 1 << 6 ),
                             
    RFMP_QUAD_SW1_1_2_CONN    = ( 1 << 7 ),
    RFMP_QUAD_SW1_1_2_GND     = ( 0 << 7 ),
    RFMP_QUAD_SW1_1_2_MASK    = ( 1 << 7 ),

    /* Derived Definitions */
    RFMP_QUAD_MSR_SW_3_4_RESET  = ( RFMP_QUAD_SW3_4_GND | RFMP_QUAD_SW3_3_GND | RFMP_QUAD_SW1_3_4_GND ),
    RFMP_QUAD_MSR_SW_1_2_RESET  = ( RFMP_QUAD_SW2_2_GND | RFMP_QUAD_SW2_1_GND | RFMP_QUAD_SW1_1_2_GND ),
    RFMP_QUAD_MSR_MUX_RESET     = ( RFMP_QUAD_MSR_SW_3_4_RESET | RFMP_QUAD_MSR_SW_1_2_RESET ),

    RFMP_QUAD_RX_MUX_SEL1_2 = ( RFMP_QUAD_SW1_3_4_GND | RFMP_QUAD_SW1_1_2_CONN ),
    RFMP_QUAD_RX_MUX_SEL3_4 = ( RFMP_QUAD_SW1_1_2_GND | RFMP_QUAD_SW1_3_4_CONN ),
    RFMP_QUAD_RX_MUX_SEL1_3 = ( RFMP_QUAD_SW2_1_CONN | RFMP_QUAD_SW2_2_GND  | RFMP_QUAD_SW3_3_CONN | RFMP_QUAD_SW3_4_GND),
    RFMP_QUAD_RX_MUX_SEL2_4 = ( RFMP_QUAD_SW2_1_GND  | RFMP_QUAD_SW2_2_CONN | RFMP_QUAD_SW3_3_GND  | RFMP_QUAD_SW3_4_CONN),
    
    RFMP_QUAD_RX_MUX_SEL1   = ( RFMP_QUAD_RX_MUX_SEL1_2 | RFMP_QUAD_RX_MUX_SEL1_3),
    RFMP_QUAD_RX_MUX_SEL2   = ( RFMP_QUAD_RX_MUX_SEL1_2 | RFMP_QUAD_RX_MUX_SEL2_4),
    RFMP_QUAD_RX_MUX_SEL3   = ( RFMP_QUAD_RX_MUX_SEL3_4 | RFMP_QUAD_RX_MUX_SEL1_3),
    RFMP_QUAD_RX_MUX_SEL4   = ( RFMP_QUAD_RX_MUX_SEL3_4 | RFMP_QUAD_RX_MUX_SEL2_4),

    RFMP_QUAD_MSR_SW_3_4_MASK   = ( RFMP_QUAD_SW3_4_MASK | RFMP_QUAD_SW3_3_MASK | RFMP_QUAD_SW1_3_4_MASK ),
    RFMP_QUAD_MSR_SW_1_2_MASK   = ( RFMP_QUAD_SW2_2_MASK | RFMP_QUAD_SW2_1_MASK | RFMP_QUAD_SW1_1_2_MASK ),
    RFMP_QUAD_MSR_MUX_MASK      = ( RFMP_QUAD_MSR_SW_3_4_MASK | RFMP_QUAD_MSR_SW_1_2_MASK ),

    RFMP_QUAD_PORT_MSR_SEL1234 = ( RFMP_QUAD_TM_SRC | RFMP_QUAD_RX_MEASURE ),
    RFMP_QUAD_PORT_SWITCH_MASK = ( RFMP_QUAD_MSR_MUX_MASK | RFMP_QUAD_SRC_RELAY_MASK | RFMP_QUAD_SRC_MSR_MASK ),
    RFMP_QUAD_PORT_RESET_HW    = ( RFMP_QUAD_TM_SRC  | RFMP_QUAD_TX_SOURCE | RFMP_QUAD_SW3_4_GND | RFMP_QUAD_SW1_1_2_CONN)
    } RFMP_QUAD_PORT_SWITCHES;
/* Related Macros */
#define RFMP_QUAD_SET_TO_RESET(reg)  {reg = (RFMP_QUAD_PORT_RESET_HW);}

#define RFMP_QUAD_SET_TO_TM_SRC(reg) \
    {reg = (RFMP_QUAD_TM_SRC  | RFMP_QUAD_TX_SOURCE | RFMP_QUAD_SW3_4_GND | RFMP_QUAD_SW1_1_2_CONN);}

#define RFMP_QUAD_SET_TO_SRC_OFF(reg) \
    {reg = (RFMP_QUAD_TM_SRC | RFMP_QUAD_RX_MEASURE);}

#define RFMP_QUAD_SET_TO_EXT_SRC(reg) \
    {reg = (RFMP_QUAD_EXT_SRC | RFMP_QUAD_TX_SOURCE | RFMP_QUAD_MSR_MUX_RESET);}

#define RFMP_QUAD_SET_TO_MSR(reg,site) \
    {\
    if      (site==1) reg = (RFMP_QUAD_PORT_MSR_SEL1234 | RFMP_QUAD_RX_MUX_SEL1);   \
    else if (site==2) reg = (RFMP_QUAD_PORT_MSR_SEL1234 | RFMP_QUAD_RX_MUX_SEL2);   \
    else if (site==3) reg = (RFMP_QUAD_PORT_MSR_SEL1234 | RFMP_QUAD_RX_MUX_SEL3);   \
    else if (site==4) reg = (RFMP_QUAD_PORT_MSR_SEL1234 | RFMP_QUAD_RX_MUX_SEL4);   \
    else  /*do not connect any site*/  reg = (RFMP_QUAD_PORT_MSR_SEL1234);          \
    }

#define RFMP_QUAD_SET_MSR_OFF(reg,site) \
    {\
    if      (site==1) reg = ((reg & ~RFMP_QUAD_SW2_1_MASK) | RFMP_QUAD_SW2_1_GND);   \
    else if (site==2) reg = ((reg & ~RFMP_QUAD_SW2_2_MASK) | RFMP_QUAD_SW2_2_GND);   \
    else if (site==3) reg = ((reg & ~RFMP_QUAD_SW3_3_MASK) | RFMP_QUAD_SW3_3_GND);   \
    else if (site==4) reg = ((reg & ~RFMP_QUAD_SW3_4_MASK) | RFMP_QUAD_SW3_4_GND);   \
    }

#define RFMP_QUAD_IS_SOURCING(reg)  ((reg & RFMP_QUAD_SRC_MSR_MASK)   == RFMP_QUAD_TX_SOURCE)
#define RFMP_QUAD_IS_MEASURING(reg) ((reg & RFMP_QUAD_SRC_MSR_MASK)   == RFMP_QUAD_RX_MEASURE)
#define RFMP_QUAD_IS_INT_SRC(reg)   ((reg & RFMP_QUAD_SRC_RELAY_MASK) == RFMP_QUAD_TM_SRC)
#define RFMP_QUAD_IS_EXT_SRC(reg)   ((reg & RFMP_QUAD_SRC_RELAY_MASK) == RFMP_QUAD_EXT_SRC)

#define RFMP_QUAD_SITE1_IS_MEASURING(reg) ((reg & (RFMP_QUAD_SW1_1_2_MASK | RFMP_QUAD_SW2_1_MASK) ) == \
                                                  (RFMP_QUAD_SW1_1_2_CONN | RFMP_QUAD_SW2_1_CONN) )
#define RFMP_QUAD_SITE2_IS_MEASURING(reg) ((reg & (RFMP_QUAD_SW1_1_2_MASK | RFMP_QUAD_SW2_2_MASK) ) == \
                                                  (RFMP_QUAD_SW1_1_2_CONN | RFMP_QUAD_SW2_2_CONN) )
#define RFMP_QUAD_SITE3_IS_MEASURING(reg) ((reg & (RFMP_QUAD_SW1_3_4_MASK | RFMP_QUAD_SW3_3_MASK) ) == \
                                                  (RFMP_QUAD_SW1_3_4_CONN | RFMP_QUAD_SW3_3_CONN) )
#define RFMP_QUAD_SITE4_IS_MEASURING(reg) ((reg & (RFMP_QUAD_SW1_3_4_MASK | RFMP_QUAD_SW3_4_MASK) ) == \
                                                  (RFMP_QUAD_SW1_3_4_CONN | RFMP_QUAD_SW3_4_CONN) )
#endif




