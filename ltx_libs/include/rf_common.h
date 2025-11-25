#ifndef RF_COMMON_H
#define RF_COMMON_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  rf_common.h -- header file for common definitions to rfp and rfmp drivers
 *
 * Revision History:
 *
 *  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  00-08-02    dlr     Created
 *  00-08-15    dlr     Added 5'th RF gen
 */  

/*
 *
 * Common ENUM file between RFP and RFMP will be designated by using RFC(soon)
 *
 *
 */
/* place globally required definitions here */
/*#include <stdio.h>*/
#include "include/ltx_std.h"

/* Since everything is an enum, this is safe */
#define NO_ENTRY 0xFFFF

#define RF_MAX_STATES_PER_HD        2000 
          
#define RF_PROC_MEM_16MEG           0x01000000
#define RF_BYTES_PER_KBYTE          1024
#define RF_MAX_OBJ_NAME             256
#define RF_ERR_BUF_SZ               256
#define RF_CAL_HDR_COMMENT_BUF_SZ   1024   /* Per head */
          
#define RF_HEAD_A  1
#define RF_HEAD_B  2
#define RF_NO_HEAD 0

/*      RF MODULATION LIMITS */
#define RF_MOD_DEPTH_MIN   0
#define RF_MOD_DEPTH_MAX   100
#define RF_MOD_FREQ_MIN    0.1
#define RF_MOD_FREQ_MAX    50e3

#define CBUS_32BIT_BASE        0xc2000000

#define RF_GPIB_CHAN0_BASE    (CBUS_BASE | 0x00800000)
#define RF_GPIB_CHAN1_BASE    (CBUS_BASE | 0x00800010)
          
#define RF_PM_BASE            (CBUS_BASE | 0x00800040)
          
#define RF_MEAS_BASE          (CBUS_32BIT_BASE | 0x00000000)
#define RF_SER_BASE           (CBUS_32BIT_BASE | 0x00000100)
#define RF_INP_BASE           (CBUS_32BIT_BASE | 0x00000200)
#define RF_TH_BASE            (CBUS_32BIT_BASE | 0x00000300)

#define RF_GPIB_CHANS          2
#define RF_PM_LINES            4
#define RF_MAX_MEASURE_INPUT_DB 36.0
#define RF_MAX_IF_FREQ 100.0e+6  /* 100 MHz wbif */
#define RF_MIN_IF_FREQ 0.0
#define RF_MAX_SAMPLES 4096
#define RF_MAX_DIVIDER 256
#define RF_MIN_DIVIDER 100

#define RF_COMMON_MAX_PORTS         16
#define PORTS_PER_RF_MODULE         4
#define RF_MAX_ONEPORT_MEASUREMENTS 2
#define RF_MAX_ONEPORT_CORR_TERMS   3
#define RF_MAX_TWOPORT_MEASUREMENTS 8
#define RF_MAX_TWOPORT_CORR_TERMS   16
#define NUM_RF_USER_WINDOWS         4
#define RF_MAX_REG_NAME_SIZE        20
#define RF_MAX_MEAS_IN_REGISTERS    5
#define RF_MAX_CLK_REGISTERS        8

/* Least significant byte and word masks*/
enum
    {
    LSB_MASK = 0x00ff,
    LSW_MASK = 0x0000ffff
    };

#define PPC_603_16_BIT_BASE_ADDR
#define PPC_603_32_BIT_BASE_ADDR

#define GEN_BIT(gen)   (1<<gen)
#define GEN_MASK(gen)  (~(1<<gen))

/* Command Line Args Interface Structure (used in SIMulator only) */


typedef struct
    {                      
    TEXT *program_name         ALIGN_WORD;
    WORD dbg_flag              ALIGN_WORD;
    LWORD code_size            ALIGN_WORD; 
    LWORD cpu_mem_size         ALIGN_WORD;
    OLD_BOOL create_cadence_file   ALIGN_WORD;
    TEXT *cadence_file_name    ALIGN_WORD;
    WORD find_switch_pts       ALIGN_WORD;
    }RFMP_CMD_ARGS, RFP_CMD_ARGS;




/*
/////////////////////////////////////////////////////
// Enums used with syntax statements
////////////////////////////////////////////////////
*/
typedef enum 
    {
    DO_NOT_FIND_SWITCH_PTS = 0,
    FIND_ULTIMATE_PTS,
    FIND_SPEC_PTS,
    NUM_SWITCH_PTS
    } RFP_SWITCH_PTS,RFMP_SWITCH_PTS;

typedef enum 
    {
    OFF_STATE=0,
    ON_STATE,
    NUM_RFP_MOD_STATES,
    NUM_RFMP_MOD_STATES = NUM_RFP_MOD_STATES
    } RFP_MOD_STATE,RFMP_MOD_STATE;


/* Short gen definitions */
typedef enum 
    { 
    TYPE_RF_GEN = 0, 
    TYPE_AUX_GEN, 
    NUM_SHORT_GEN_TYPES  ,
    TYPE_ANY_RF_GEN      /* doesnt count toward num types */
    } SHORT_GEN_TYPE ; 

typedef enum 
    {
    CLASS_SRC_MSR_GEN  = 0,
    CLASS_CLK_GEN         ,
    NUM_GEN_CLASSES
    } RF_GEN_CLASS;


typedef enum 
    {
    TYPE_SRC_PATH = 0,
    TYPE_SRC_TWOTONE_PATH,
    TYPE_MEASURE_PATH,
    TYPE_IF_PATH,
    TYPE_LO_PATH,
    NUM_RFP_PATH_TYPES,
    NUM_RFMP_PATH_TYPES = NUM_RFP_PATH_TYPES
    } RFP_PATH_TYPES,RFMP_PATH_TYPES ;

typedef enum 
    {
    MOD_OFF               = 0x00   ,
    AM_INTERNAL           = 0x01   ,
    AM_EXTERNAL           = 0x02   ,
    IQ_MOD                = 0x04   ,
    PULSE_MOD             = 0x08   ,
    IQ_PULSE              = (IQ_MOD |  PULSE_MOD),
    AM_INT_IQ             = (AM_INTERNAL | IQ_MOD),
    AM_INT_PULSE          = (AM_INTERNAL | PULSE_MOD),
    AM_INT_IQ_PULSE       = (AM_INTERNAL | IQ_MOD | PULSE_MOD),
    AM_EXT_IQ             = (AM_EXTERNAL | IQ_MOD),
    AM_EXT_PULSE          = (AM_EXTERNAL | PULSE_MOD),
    AM_EXT_IQ_PULSE       = (AM_EXTERNAL | IQ_MOD | PULSE_MOD)
    } RFP_MODULATION_TYPES,RFMP_MODULATION_TYPES;

#define IS_AM_MODULATION(x) ( ((x) & AM_INTERNAL) || ((x) & AM_EXTERNAL) )


typedef enum 
    {
    NO_MOD_INPUT         = 0x00 ,
    IQ_CHAN_1            = 0x01 ,
    IQ_CHAN_2            = 0x02 ,
    AM_DAC               = 0x04 ,
    AM_CHAN_1            = 0x08 ,
    AM_CHAN_2            = 0x10 ,
    PULSE_CHAN_1         = 0x20 ,
    PULSE_CHAN_2         = 0x40 ,    

    /* Derived */
    IQ_1_PULSE_1_AM_1    = ( IQ_CHAN_1    | PULSE_CHAN_1  | AM_CHAN_1    ),
    IQ_1_PULSE_1_AM_2    = ( IQ_CHAN_1    | PULSE_CHAN_1  | AM_CHAN_2    ),
    IQ_1_PULSE_1         = ( IQ_CHAN_1    | PULSE_CHAN_1                 ),
    IQ_1_PULSE_2_AM_1    = ( IQ_CHAN_1    | PULSE_CHAN_2  | AM_CHAN_1    ),
    IQ_1_PULSE_2_AM_2    = ( IQ_CHAN_1    | PULSE_CHAN_2  | AM_CHAN_2    ),
    IQ_1_PULSE_2         = ( IQ_CHAN_1    | PULSE_CHAN_2                 ),
    IQ_1_AM_1            = ( IQ_CHAN_1                    | AM_CHAN_1    ),
    IQ_1_AM_2            = ( IQ_CHAN_1                    | AM_CHAN_2    ),
    IQ_2_PULSE_1_AM_1    = ( IQ_CHAN_2    | PULSE_CHAN_1  | AM_CHAN_1    ),
    IQ_2_PULSE_1_AM_2    = ( IQ_CHAN_2    | PULSE_CHAN_1  | AM_CHAN_2    ),
    IQ_2_PULSE_1         = ( IQ_CHAN_2    | PULSE_CHAN_1                 ),
    IQ_2_PULSE_2_AM_1    = ( IQ_CHAN_2    | PULSE_CHAN_2  | AM_CHAN_1    ),
    IQ_2_PULSE_2_AM_2    = ( IQ_CHAN_2    | PULSE_CHAN_2  | AM_CHAN_2    ),
    IQ_2_PULSE_2         = ( IQ_CHAN_2    | PULSE_CHAN_2                 ),
    IQ_2_AM_1            = ( IQ_CHAN_2                    | AM_CHAN_1    ),
    IQ_2_AM_2            = ( IQ_CHAN_2                    | AM_CHAN_2    ),
    PULSE_1_AM_1         = (                PULSE_CHAN_1  | AM_CHAN_1    ),
    PULSE_1_AM_2         = (                PULSE_CHAN_1  | AM_CHAN_2    ),
    PULSE_2_AM_1         = (                PULSE_CHAN_2  | AM_CHAN_1    ),
    PULSE_2_AM_2         = (                PULSE_CHAN_2  | AM_CHAN_2    )
    } RFP_MODULATION_INPUTS,RFMP_MODULATION_INPUTS;

typedef enum 
    {
    POWER_OFF = 0,    
    POWER_DAC,
    POWER_CHAN_1,
    POWER_CHAN_2,
    NUM_RFP_MOD_POWER_INPUTS,
    NUM_RFMP_MOD_POWER_INPUTS = NUM_RFP_MOD_POWER_INPUTS
    } RFP_MODULATION_POWER_INPUTS, RFMP_MODULATION_POWER_INPUTS;



/* This defines the type of measurement  */
typedef enum 
    { 
    MM_SCALAR          = 0, 
    MM_FREQUENCY       , 
    MM_NOISE           , 
    MM_WBIF            ,
    MM_VECTOR_ONEPORT  ,
    MM_VECTOR_TWOPORT  ,
    MM_PHASE_NOISE     ,
    MM_NUM_MEASURE_MODES   
    } RFP_MEASURE_MODE ,RFMP_MEASURE_MODE;


typedef enum 
    {
    FL_NO_OPTIONS        = 0x0000,
    FL_TIMEOUT_SPECIFIED = 0x0001,
    FL_RETURN_STATUS     = 0x0002
    } RFP_MISC_FLAGS, RFMP_MISC_FLAGS;

typedef enum 
{
    FL_RAW_WORD            = 0x0001,
    FL_RAW_LWORD           = 0x0002,
    FL_RAW_POINTS          = 0x0004,
    FL_RADIANS             = 0x0001 , /* RFP_GET_SCALAR_PHASE opcode */
    FL_DEGREES             = 0x0002 , /* RFP_GET_SCALAR_PHASE opcode */
    FL_POLAR               = 0x0004 , /* RFP_MEAS_..._VECT opcode */
    FL_LOGPOLAR            = 0x0008 , /* RFP_MEAS_..._VECT opcode */
    FL_CARTESIAN           = 0x0010 , /* RFP_MEAS_..._VECT opcode */
    FL_SCALAR_LEVEL        = 0x0001 , /* RFP_MEAS_SCALAR opcode */
    FL_SCALAR_DBMLEVEL     = 0x0002 , /* RFP_MEAS_SCALAR opcode */
    FL_SCALAR_WATTS        = 0x0004 , /* RFP_MEAS_SCALAR opcode */
    FL_SCALAR_RMS          = 0x0010 , /* RFP_MEAS_SCALAR opcode */
    FL_SCALAR_RMS_DBM      = 0x0020 , /* RFP_MEAS_SCALAR opcode */
    FL_SCALAR_RMS_WATTS    = 0x0040 , /* RFP_MEAS_SCALAR opcode */
    FL_SPECTRUM            = 0x0001 , /* RFP_MEAS_SCAL_SPEC opcode */
    FL_MAG_SPEC            = 0x0010 , /* RFP_MEAS_SCAL_SPEC opcode */
    FL_DBM_MAG_SPEC        = 0x0020 , /* RFP_MEAS_SCAL_SPEC opcode */
    FL_WATTS_MAG_SPEC      = 0x0040 , /* RFP_MEAS_SCAL_SPEC opcode */
    FL_LOCAL_MEASURE       = 0x0080 , /* ALL opcodes */
    FL_NOISE_FIGURE        = 0x0100 ,
    FL_NOISE_FACTOR        = 0x0200 ,
    FL_EVENT               = 0x0400,  /* All opcodes */
    FL_LOCAL_MEASURE_1     = 0x0800 , /* ALL opcodes */
    FL_AVERAGE             = 0x1000,  /* All opcodes */
    FL_TD_LEVEL            = 0x2000,  /* All opcodes */
    FL_TD_DBMLEVEL         = 0x4000,  /* All opcodes */
    FL_TD_WATTLEVEL        = 0x8000,  /* All opcodes */
    FL_BITS_MASK           = 0xf800   /* All opcodes */
    } RFP_MEASURE_FLAGS, RFMP_MEASURE_FLAGS;



/* Constants for wbif measure mode */
typedef enum 
    { 
    IF_SPEC = 0, 
    LO_SPEC , 
    RFP_NUM_WBIF_IF_SPECS  
    } WBIF_IF_SPEC ; 


 
/* This describes possible settings one may use with a connect rfmp measure stmt */
/* Note that since incident and reflected are relative to direction,
 * these terms are only correct for the source-side of the coupler.
 * In this TM, Incident refers to the side of the coupler that is
 * away from the dut, and reflected refers to the side of the
 * coupler that is close to the dut.
 */
typedef enum 
    { 
    MEAS_SCALAR = 0, 
    MEAS_INCIDENT, 
    MEAS_REFLECTED,
    RFP_NUM_CONN_MEAS_OPTIONS     
    }RFP_CONN_MEAS_OPTIONS, RFMP_CONN_MEAS_OPTIONS ;


/* This is a short description of the connection status */
typedef enum 
    {
    GEN_NOT_CONN = 0,
    GEN_SOURCING,
    GEN_SOURCING_TT,
    GEN_MEASURING,
    NUM_RF_GEN_SHORT_STS
    } RF_GEN_SHORT_STS;


typedef enum 
{
    PORT_DISCON     = 0 ,     
    PORT_RF         = 0x1,     
    PORT_AUX        = 0x2,    
    PORT_AUX_LO     = 0x4,
    PORT_OUT_ENABLE = 0x8,
    SOURCE_MASK     = (PORT_RF | PORT_AUX | PORT_AUX_LO),
    
    PORT_TT        = PORT_RF | PORT_AUX ,    
    PORT_TT_LO     = PORT_RF | PORT_AUX_LO , 

    PORT_SCAL      = 0x10,   
    PORT_INCIDENT  = 0x20 ,      
    PORT_REFLECTED = 0x40 ,
    MEASURE_MASK   = (PORT_SCAL | PORT_INCIDENT | PORT_REFLECTED),
    
    PORT_INC_RF    = PORT_INCIDENT | PORT_RF,      
    PORT_INC_AUX   = PORT_INCIDENT | PORT_AUX,    
    PORT_INC_TT    = PORT_INCIDENT | PORT_RF | PORT_AUX, 

    PORT_REF_RF    = PORT_REFLECTED | PORT_RF, 
    PORT_REF_AUX   = PORT_REFLECTED | PORT_AUX ,
    PORT_REF_TT    = PORT_REFLECTED | PORT_RF | PORT_AUX ,  

    PORT_NOT_AVAIL = 0x80
    } RFP_PORT_STATE,RFMP_PORT_STATE ; 

#define PORT_IS_CONNECTED(a)     (a & (SOURCE_MASK | MEASURE_MASK))
#define PORT_NOT_POPULATED(a)    (a & PORT_NOT_AVAIL)

#define PORT_IS_SRC(a)           (a & SOURCE_MASK)
#define PORT_IS_NOT_SRC(a)       (!(a & SOURCE_MASK))
#define PORT_IS_TT(a)            ((a & PORT_RF) && ((a & PORT_AUX) || (a & PORT_AUX_LO)))
#define PORT_IS_RF(a)            ((a & PORT_RF) &&  !(a &(PORT_AUX | PORT_AUX_LO)))
#define PORT_IS_AUX(a)           (((a & PORT_AUX) || (a & PORT_AUX_LO)) && !(a & PORT_RF))
#define PORT_SRC_ENABLED(a)      (a & PORT_OUT_ENABLE)
#define PORT_SRC_DISABLED(a)     (!(a & PORT_OUT_ENABLE))

#define PORT_IS_MEAS(a)          (a & MEASURE_MASK)
#define PORT_IS_NOT_MEAS(a)      (!(a & MEASURE_MASK))
#define PORT_IS_SCALAR(a)        (a & PORT_SCAL)
#define PORT_IS_NOT_SCALAR(a)    (!(a & PORT_SCAL))
#define PORT_IS_VECTOR(a)        (a &(PORT_INCIDENT | PORT_REFLECTED))
#define PORT_IS_REFLECTED(a)     (a & PORT_REFLECTED)
#define PORT_IS_INCIDENT(a)      (a & PORT_INCIDENT)
#define PORT_IS_NOT_REFLECTED(a)  (!(a & PORT_REFLECTED))
#define PORT_IS_NOT_INCIDENT(a)   (!(a & PORT_INCIDENT))


typedef enum 
    {
    USE_AS_MEASURE,
    USE_AS_SOURCE
    } RFP_LO_USE, RFMP_LO_USE;

/* Possible rf generator types */
typedef enum 
    {
    RF_GEN_SMHU   = 0,
    RF_GEN_SME03     ,
    RF_GEN_SMIQ      ,
    RF_GEN_SME06     ,
    RF_GEN_SMIQ06    ,
    RF_GEN_ABSENT    ,
    NUM_RF_GEN_MODELS 
    } RF_GEN_MODEL;

typedef enum 
    {
    TYPE_SRC_GAIN_COMPONENT,
    TYPE_MEAS_GAIN_COMPONENT
    } RFP_GAIN_COMPONENT_TYPE, RFMP_GAIN_COMPONENT_TYPE;

typedef enum 
    {
    /* Source Module Gain before the combiner stage */
    PRE_RF_0_DB      = 0,
    PRE_RF_NEG_20_DB, 
    PRE_AUX_0_DB,
    PRE_AUX_NEG_20_DB, 

    /* Source Module Gain at the combiner stage */
    COMB_RF_0_DB     ,
    COMB_AUX_0_DB     ,
    COMB_NEG_06_DB, 

    /* Source Module Gain after the combiner stage */
    POST_RF_POS_30_DB,
    POST_RF_POS_17_DB,   
    POST_RF_NEG_20_DB,
    POST_AUX_POS_17_DB, 
    POST_AUX_NEG_20_DB,

    /* 3db bidirectional atten */
    PORT_SRC_NEG_03DB,

    NUM_SRC_GAIN_COMPONENTS
    } RFP_SRC_GAIN_COMPONENT, RFMP_SRC_GAIN_COMPONENT   /* Source Module Gain Components */;

/* These components are actually multiple component subpaths */
typedef enum 
    {
    /* Pre-MIXER path stuff */
    /* Port Module grouped components */
    PORT_DIRECT_ATT_NEG_26DB = 0,
    PORT_DIRECT_THRU_NEG_6DB,
    PORT_DIRECT_AMP_POS_26DB,
    PORT_INC_ATT_AMP_POS_8DB,
    PORT_INC_ATT_THRU_NEG_10DB,
    PORT_REFL_ATT_AMP_POS_8DB,
    PORT_REFL_ATT_THRU_NEG_10DB,
    
    /* Source Module Grouped Components */
    MEAS_ATT_NEG_23DB,
    MEAS_THRU_NEG_3DB,
    MEAS_AMP_POS_15DB,

    /* IF A2 Components - baseline < 4 */
    IF_A2_0DB,
    IF_A2_POS_18DB,

    /* IF A9 Components */
    IF_A9_POS_6DB,
    IF_A9_POS_18DB,

    /* IF A3 Components */
    IF_A3_0DB,
    IF_A3_POS_24DB,

    /* IF PGA Components */
    IF_PGA_MULTIPLY_1,
    IF_PGA_MULTIPLY_2,
    IF_PGA_MULTIPLY_4,
    IF_PGA_MULTIPLY_8,

    /*  LO subpaths */
    LO_THRU_POS_8DB,
    LO_INTEG2_POS_8DB,

    /* A11 Components - baseline >= 4 */
    IF_A11_0DB,
    IF_A11_POS_18DB,
    
    NUM_MEAS_GAIN_COMPONENTS
    } RFP_MEAS_GAIN_COMPONENT, RFMP_MEAS_GAIN_COMPONENT;


typedef enum 
    {
    /* Key - params are separated by underscores.
     * Param 1: SCAL/INCI/REFL - Direct, incident, or reflected path
     * Param 2: Port module param
     * Param 3: Measure module param into the mixer
     */
        
    /* Scalar subpaths */
    SCAL_ATTN_ATTN   = 0  ,
    SCAL_ATTN_THRU        ,
    SCAL_ATTN_GAIN        ,
    SCAL_THRU_ATTN        ,
    SCAL_THRU_THRU        ,
    SCAL_THRU_GAIN        ,
    SCAL_GAIN_ATTN        ,
    SCAL_GAIN_THRU        ,
    SCAL_GAIN_GAIN        ,

    /* Incident subpaths */
    INCI_THRU_ATTN        ,
    INCI_THRU_THRU        ,
    INCI_THRU_GAIN        ,
    INCI_GAIN_ATTN        ,
    INCI_GAIN_THRU        ,
    INCI_GAIN_GAIN        ,

    /* Reflected subpaths */
    REFL_THRU_ATTN        ,
    REFL_THRU_THRU        ,
    REFL_THRU_GAIN        ,
    REFL_GAIN_ATTN        ,
    REFL_GAIN_THRU        ,
    REFL_GAIN_GAIN        ,
    
    NUM_MEAS_GAIN_SUBPATHS,
    FIRST_VECT_SUBPATH = INCI_THRU_ATTN
    } RFP_MEAS_GAIN_SUBPATH, RFMP_MEAS_GAIN_SUBPATH;

#define NUM_VECT_SUBPATH (NUM_MEAS_GAIN_SUBPATHS - FIRST_VECT_SUBPATH)

typedef enum 
    {
    /* Key - params are separated by underscores.
     * Param 1: A2 or A9(wbif) setting 
     * Param 2: A3 setting (non-wbif) 
     * Param 3: PGA amp setting (non-wbif) 
     */
    /* Scalar and Vector */
    IF_A2HI_A3HI_x1  = 0   ,  
    IF_A2HI_A3HI_x2        ,  
    IF_A2HI_A3HI_x4        ,
    IF_A2HI_A3HI_x8        ,
    IF_A2HI_A3LO_x1        ,
    IF_A2HI_A3LO_x2        ,
    IF_A2HI_A3LO_x4        ,
    IF_A2HI_A3LO_x8        ,

    /* Scalar only -- never used */
    IF_A2LO_A3HI_x1        ,
    IF_A2LO_A3HI_x2        ,
    IF_A2LO_A3HI_x4        ,
    IF_A2LO_A3HI_x8        ,
    IF_A2LO_A3LO_x1        ,
    IF_A2LO_A3LO_x2        ,
    IF_A2LO_A3LO_x4        ,
    IF_A2LO_A3LO_x8        ,
    WBIF_A9HI              ,  /* baseline < 4 */
    WBIF_A9LO              ,  /* baseline < 4 */
    WBIF_A11HI_A9HI        ,  /* baseline >= 4 */
    WBIF_A11HI_A9LO        ,  /* baseline >= 4 */
    WBIF_A11LO_A9HI        ,  /* baseline >= 4 */
    WBIF_A11LO_A9LO        ,  /* baseline >= 4 */

    NUM_IF_GAIN_SUBPATHS,
    FIRST_VECT_IF_GAIN_SUBPATH = IF_A2HI_A3HI_x1,
    LAST_VECT_IF_GAIN_SUBPATH  = IF_A2HI_A3LO_x8,
    
    FIRST_WBIF_IF_GAIN_SUBPATH = WBIF_A9HI      ,
    LAST_WBIF_IF_GAIN_SUBPATH  = WBIF_A9LO      ,
    
    FIRST_NEW_WBIF_IF_GAIN_SUBPATH = WBIF_A11HI_A9HI        ,
    LAST_NEW_WBIF_IF_GAIN_SUBPATH  = WBIF_A11LO_A9LO
    } RFP_IF_GAIN_SUBPATH, RFMP_IF_GAIN_SUBPATH;

#define NUM_VECT_IF_SUBPATH ( 1 + (LAST_VECT_IF_GAIN_SUBPATH - FIRST_VECT_IF_GAIN_SUBPATH) )



/* These are in order of highest to lowest input level.  */ 
/* If this is changed, change the status display as well */
typedef enum 
    {
    /* Key - params are separated by underscores.
     * Param 1: DIR/INC/REFL - Direct, incident, or reflected path
     * Param 2: LN/LD  - low noise/distortion
     * Param 3: Port module param
     * Param 4: Measure module param into the mixer 
     * Param 5: A2 or A9(wbif) setting 
     * Param 6: A3 setting (non-wbif) 
     * Param 7: PGA amp setting (non-wbif) 
     */
    /* Low noise paths */
    DIR_LN_ATTN_ATTN_A2HI_A3LO_x1 = 0 ,
    DIR_LN_ATTN_ATTN_A2HI_A3LO_x2     ,
    DIR_LN_ATTN_ATTN_A2HI_A3LO_x4     ,
    DIR_LN_ATTN_ATTN_A2HI_A3LO_x8     ,
    DIR_LN_ATTN_ATTN_A2HI_A3HI_x1     ,
    DIR_LN_ATTN_ATTN_A2HI_A3HI_x2     ,
    DIR_LN_ATTN_ATTN_A2HI_A3HI_x4     ,
    DIR_LN_ATTN_ATTN_A2HI_A3HI_x8     ,

    DIR_LN_ATTN_THRU_A2HI_A3LO_x1     ,
    DIR_LN_ATTN_THRU_A2HI_A3LO_x2     ,
    DIR_LN_ATTN_THRU_A2HI_A3LO_x4     ,
    DIR_LN_ATTN_THRU_A2HI_A3LO_x8     ,
    DIR_LN_ATTN_THRU_A2HI_A3HI_x1     ,
    DIR_LN_ATTN_THRU_A2HI_A3HI_x2     ,
    DIR_LN_ATTN_THRU_A2HI_A3HI_x4     ,
    DIR_LN_ATTN_THRU_A2HI_A3HI_x8     ,

    DIR_LN_ATTN_GAIN_A2HI_A3LO_x1     ,
    DIR_LN_ATTN_GAIN_A2HI_A3LO_x2     ,
    DIR_LN_ATTN_GAIN_A2HI_A3LO_x4     ,
    DIR_LN_ATTN_GAIN_A2HI_A3LO_x8     ,
    DIR_LN_ATTN_GAIN_A2HI_A3HI_x1     ,
    DIR_LN_ATTN_GAIN_A2HI_A3HI_x2     ,
    DIR_LN_ATTN_GAIN_A2HI_A3HI_x4     ,
    DIR_LN_ATTN_GAIN_A2HI_A3HI_x8     ,

    DIR_LN_THRU_GAIN_A2HI_A3LO_x1     ,
    DIR_LN_THRU_GAIN_A2HI_A3LO_x2     ,
    DIR_LN_THRU_GAIN_A2HI_A3LO_x4     ,
    DIR_LN_THRU_GAIN_A2HI_A3LO_x8     ,
    DIR_LN_THRU_GAIN_A2HI_A3HI_x1     ,
    DIR_LN_THRU_GAIN_A2HI_A3HI_x2     ,
    DIR_LN_THRU_GAIN_A2HI_A3HI_x4     ,
    DIR_LN_THRU_GAIN_A2HI_A3HI_x8     ,

    DIR_LN_GAIN_THRU_A2HI_A3LO_x1     ,
    DIR_LN_GAIN_THRU_A2HI_A3LO_x2     ,
    DIR_LN_GAIN_THRU_A2HI_A3LO_x4     ,
    DIR_LN_GAIN_THRU_A2HI_A3LO_x8     ,
    DIR_LN_GAIN_THRU_A2HI_A3HI_x1     ,
    DIR_LN_GAIN_THRU_A2HI_A3HI_x2     ,
    DIR_LN_GAIN_THRU_A2HI_A3HI_x4     ,
    DIR_LN_GAIN_THRU_A2HI_A3HI_x8     ,

    DIR_LN_GAIN_GAIN_A2HI_A3LO_x1     ,
    DIR_LN_GAIN_GAIN_A2HI_A3LO_x2     ,
    DIR_LN_GAIN_GAIN_A2HI_A3LO_x4     ,
    DIR_LN_GAIN_GAIN_A2HI_A3LO_x8     ,
    DIR_LN_GAIN_GAIN_A2HI_A3HI_x1     ,
    DIR_LN_GAIN_GAIN_A2HI_A3HI_x2     ,
    DIR_LN_GAIN_GAIN_A2HI_A3HI_x4     ,
    DIR_LN_GAIN_GAIN_A2HI_A3HI_x8     ,


    /* Low distortion paths */
    DIR_LD_ATTN_ATTN_A2HI_A3LO_x4     ,
    DIR_LD_ATTN_ATTN_A2HI_A3LO_x8     ,

    DIR_LD_ATTN_ATTN_A2HI_A3HI_x1     ,
    DIR_LD_ATTN_ATTN_A2HI_A3HI_x2     ,
    DIR_LD_ATTN_ATTN_A2HI_A3HI_x4     ,

    DIR_LD_ATTN_THRU_A2HI_A3HI_x1     ,
    DIR_LD_ATTN_THRU_A2HI_A3HI_x2     ,
    DIR_LD_ATTN_THRU_A2HI_A3HI_x4     ,

    DIR_LD_ATTN_GAIN_A2HI_A3HI_x1     ,
    DIR_LD_ATTN_GAIN_A2HI_A3HI_x2     ,
    DIR_LD_ATTN_GAIN_A2HI_A3HI_x4     ,

    DIR_LD_THRU_GAIN_A2HI_A3HI_x1     ,
    DIR_LD_THRU_GAIN_A2HI_A3HI_x2     ,
    DIR_LD_THRU_GAIN_A2HI_A3HI_x4     ,

    DIR_LD_GAIN_THRU_A2HI_A3HI_x1     ,
    DIR_LD_GAIN_THRU_A2HI_A3HI_x2     ,
    DIR_LD_GAIN_THRU_A2HI_A3HI_x4     ,

    DIR_LD_GAIN_GAIN_A2HI_A3HI_x1     ,
    DIR_LD_GAIN_GAIN_A2HI_A3HI_x2     ,
    DIR_LD_GAIN_GAIN_A2HI_A3HI_x4     ,
    DIR_LD_GAIN_GAIN_A2HI_A3HI_x8     ,

    /* Low Noise wbif direct paths */
    DIR_LN_WBIF_ATTN_ATTN_A9HI        ,    /* baseline < 4 */

    DIR_LN_WBIF_ATTN_THRU_A9LO        ,    /* baseline < 4 */
    DIR_LN_WBIF_ATTN_THRU_A9HI        ,    /* baseline < 4 */

    DIR_LN_WBIF_ATTN_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LN_WBIF_ATTN_GAIN_A9HI        ,    /* baseline < 4 */

    DIR_LN_WBIF_THRU_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LN_WBIF_THRU_GAIN_A9HI        ,    /* baseline < 4 */

    DIR_LN_WBIF_GAIN_THRU_A9LO        ,    /* baseline < 4 */
    DIR_LN_WBIF_GAIN_THRU_A9HI        ,    /* baseline < 4 */

    DIR_LN_WBIF_GAIN_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LN_WBIF_GAIN_GAIN_A9HI        ,    /* baseline < 4 */

    /* Low Distortion wbif direct paths */
    DIR_LD_WBIF_ATTN_ATTN_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_ATTN_ATTN_A9HI        ,    /* baseline < 4 */
                                 
    DIR_LD_WBIF_ATTN_THRU_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_ATTN_THRU_A9HI        ,    /* baseline < 4 */
                                 
    DIR_LD_WBIF_ATTN_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_ATTN_GAIN_A9HI        ,    /* baseline < 4 */
                                 
    DIR_LD_WBIF_THRU_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_THRU_GAIN_A9HI        ,    /* baseline < 4 */
                                 
    DIR_LD_WBIF_GAIN_THRU_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_GAIN_THRU_A9HI        ,    /* baseline < 4 */
                                 
    DIR_LD_WBIF_GAIN_GAIN_A9LO        ,    /* baseline < 4 */
    DIR_LD_WBIF_GAIN_GAIN_A9HI        ,    /* baseline < 4 */

    /* incident low noise paths         */
    INC_LN_THRU_ATTN_A2HI_A3LO_x1     ,
    INC_LN_THRU_ATTN_A2HI_A3LO_x2     ,
    INC_LN_THRU_ATTN_A2HI_A3LO_x4     ,
    INC_LN_THRU_ATTN_A2HI_A3LO_x8     ,
    INC_LN_THRU_ATTN_A2HI_A3HI_x1     ,
    INC_LN_THRU_ATTN_A2HI_A3HI_x2     ,
    INC_LN_THRU_ATTN_A2HI_A3HI_x4     ,
    INC_LN_THRU_ATTN_A2HI_A3HI_x8     ,
                                  
    INC_LN_THRU_THRU_A2HI_A3LO_x1     ,
    INC_LN_THRU_THRU_A2HI_A3LO_x2     ,
    INC_LN_THRU_THRU_A2HI_A3LO_x4     ,
    INC_LN_THRU_THRU_A2HI_A3LO_x8     ,
    INC_LN_THRU_THRU_A2HI_A3HI_x1     ,
    INC_LN_THRU_THRU_A2HI_A3HI_x2     ,
    INC_LN_THRU_THRU_A2HI_A3HI_x4     ,
    INC_LN_THRU_THRU_A2HI_A3HI_x8     ,
                                  
    INC_LN_THRU_GAIN_A2HI_A3LO_x1     ,
    INC_LN_THRU_GAIN_A2HI_A3LO_x2     ,
    INC_LN_THRU_GAIN_A2HI_A3LO_x4     ,
    INC_LN_THRU_GAIN_A2HI_A3LO_x8     ,
    INC_LN_THRU_GAIN_A2HI_A3HI_x1     ,
    INC_LN_THRU_GAIN_A2HI_A3HI_x2     ,
    INC_LN_THRU_GAIN_A2HI_A3HI_x4     ,
    INC_LN_THRU_GAIN_A2HI_A3HI_x8     ,
                                  
    INC_LN_GAIN_GAIN_A2HI_A3LO_x1     ,
    INC_LN_GAIN_GAIN_A2HI_A3LO_x2     ,
    INC_LN_GAIN_GAIN_A2HI_A3LO_x4     ,
    INC_LN_GAIN_GAIN_A2HI_A3LO_x8     ,
    INC_LN_GAIN_GAIN_A2HI_A3HI_x1     ,
    INC_LN_GAIN_GAIN_A2HI_A3HI_x2     ,
    INC_LN_GAIN_GAIN_A2HI_A3HI_x4     ,
    INC_LN_GAIN_GAIN_A2HI_A3HI_x8     ,
                                  
    /* reflected low noise paths         */
    REF_LN_THRU_ATTN_A2HI_A3LO_x1     ,
    REF_LN_THRU_ATTN_A2HI_A3LO_x2     ,
    REF_LN_THRU_ATTN_A2HI_A3LO_x4     ,
    REF_LN_THRU_ATTN_A2HI_A3LO_x8     ,
    REF_LN_THRU_ATTN_A2HI_A3HI_x1     ,
    REF_LN_THRU_ATTN_A2HI_A3HI_x2     ,
    REF_LN_THRU_ATTN_A2HI_A3HI_x4     ,
    REF_LN_THRU_ATTN_A2HI_A3HI_x8     ,
                                  
    REF_LN_THRU_THRU_A2HI_A3LO_x1     ,
    REF_LN_THRU_THRU_A2HI_A3LO_x2     ,
    REF_LN_THRU_THRU_A2HI_A3LO_x4     ,
    REF_LN_THRU_THRU_A2HI_A3LO_x8     ,
    REF_LN_THRU_THRU_A2HI_A3HI_x1     ,
    REF_LN_THRU_THRU_A2HI_A3HI_x2     ,
    REF_LN_THRU_THRU_A2HI_A3HI_x4     ,
    REF_LN_THRU_THRU_A2HI_A3HI_x8     ,
                                  
    REF_LN_THRU_GAIN_A2HI_A3LO_x1     ,
    REF_LN_THRU_GAIN_A2HI_A3LO_x2     ,
    REF_LN_THRU_GAIN_A2HI_A3LO_x4     ,
    REF_LN_THRU_GAIN_A2HI_A3LO_x8     ,
    REF_LN_THRU_GAIN_A2HI_A3HI_x1     ,
    REF_LN_THRU_GAIN_A2HI_A3HI_x2     ,
    REF_LN_THRU_GAIN_A2HI_A3HI_x4     ,
    REF_LN_THRU_GAIN_A2HI_A3HI_x8     ,
                                  
    REF_LN_GAIN_GAIN_A2HI_A3LO_x1     ,
    REF_LN_GAIN_GAIN_A2HI_A3LO_x2     ,
    REF_LN_GAIN_GAIN_A2HI_A3LO_x4     ,
    REF_LN_GAIN_GAIN_A2HI_A3LO_x8     ,
    REF_LN_GAIN_GAIN_A2HI_A3HI_x1     ,
    REF_LN_GAIN_GAIN_A2HI_A3HI_x2     ,
    REF_LN_GAIN_GAIN_A2HI_A3HI_x4     ,
    REF_LN_GAIN_GAIN_A2HI_A3HI_x8     ,
    
    /**************************************************************
     * OBSOLETE WBIF Paths
     *
     * These paths were obsoleted because:
     *   1) They did not account for the full possibilities of IF paths
     *   2) They were not calibrated paths, so they had no calfactors 
     *      attached to them.  Hence, no consequences.
     *
     *  Still, we have to keep them in to prevent other calibrated paths
     *  from being renumbered.
     ***************************************************************/
    /* Obsoleted Low Noise wbif direct paths - new hardware */
    OBSOLETE_LN_ATTN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_ATTN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_ATTN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_ATTN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_ATTN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_THRU_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_THRU_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LN_GAIN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */

    /* Obsoleted Low Distortion wbif direct paths - new hardware */
    OBSOLETE_LD_ATTN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_ATTN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_THRU_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_THRU_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_GAIN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_GAIN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    OBSOLETE_LD_GAIN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    OBSOLETE_LD_GAIN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */

    /* incident low distortion paths         */
    INC_LD_THRU_ATTN_A2HI_A3LO_x1     ,
    INC_LD_THRU_ATTN_A2HI_A3LO_x2     ,
    INC_LD_THRU_ATTN_A2HI_A3LO_x4     ,
    INC_LD_THRU_ATTN_A2HI_A3LO_x8     ,
    INC_LD_THRU_ATTN_A2HI_A3HI_x1     ,
    INC_LD_THRU_ATTN_A2HI_A3HI_x2     ,
    INC_LD_THRU_ATTN_A2HI_A3HI_x4     ,
    INC_LD_THRU_ATTN_A2HI_A3HI_x8     ,
                                  
    INC_LD_THRU_THRU_A2HI_A3LO_x1     ,
    INC_LD_THRU_THRU_A2HI_A3LO_x2     ,
    INC_LD_THRU_THRU_A2HI_A3LO_x4     ,
    INC_LD_THRU_THRU_A2HI_A3LO_x8     ,
    INC_LD_THRU_THRU_A2HI_A3HI_x1     ,
    INC_LD_THRU_THRU_A2HI_A3HI_x2     ,
    INC_LD_THRU_THRU_A2HI_A3HI_x4     ,
    INC_LD_THRU_THRU_A2HI_A3HI_x8     ,
                                  
    INC_LD_THRU_GAIN_A2HI_A3LO_x1     ,
    INC_LD_THRU_GAIN_A2HI_A3LO_x2     ,
    INC_LD_THRU_GAIN_A2HI_A3LO_x4     ,
    INC_LD_THRU_GAIN_A2HI_A3LO_x8     ,
    INC_LD_THRU_GAIN_A2HI_A3HI_x1     ,
    INC_LD_THRU_GAIN_A2HI_A3HI_x2     ,
    INC_LD_THRU_GAIN_A2HI_A3HI_x4     ,
    INC_LD_THRU_GAIN_A2HI_A3HI_x8     ,
                                  
    INC_LD_GAIN_GAIN_A2HI_A3LO_x1     ,
    INC_LD_GAIN_GAIN_A2HI_A3LO_x2     ,
    INC_LD_GAIN_GAIN_A2HI_A3LO_x4     ,
    INC_LD_GAIN_GAIN_A2HI_A3LO_x8     ,
    INC_LD_GAIN_GAIN_A2HI_A3HI_x1     ,
    INC_LD_GAIN_GAIN_A2HI_A3HI_x2     ,
    INC_LD_GAIN_GAIN_A2HI_A3HI_x4     ,
    INC_LD_GAIN_GAIN_A2HI_A3HI_x8     ,
                                  
    /* reflected low distortion paths         */
    REF_LD_THRU_ATTN_A2HI_A3LO_x1     ,
    REF_LD_THRU_ATTN_A2HI_A3LO_x2     ,
    REF_LD_THRU_ATTN_A2HI_A3LO_x4     ,
    REF_LD_THRU_ATTN_A2HI_A3LO_x8     ,
    REF_LD_THRU_ATTN_A2HI_A3HI_x1     ,
    REF_LD_THRU_ATTN_A2HI_A3HI_x2     ,
    REF_LD_THRU_ATTN_A2HI_A3HI_x4     ,
    REF_LD_THRU_ATTN_A2HI_A3HI_x8     ,
                                  
    REF_LD_THRU_THRU_A2HI_A3LO_x1     ,
    REF_LD_THRU_THRU_A2HI_A3LO_x2     ,
    REF_LD_THRU_THRU_A2HI_A3LO_x4     ,
    REF_LD_THRU_THRU_A2HI_A3LO_x8     ,
    REF_LD_THRU_THRU_A2HI_A3HI_x1     ,
    REF_LD_THRU_THRU_A2HI_A3HI_x2     ,
    REF_LD_THRU_THRU_A2HI_A3HI_x4     ,
    REF_LD_THRU_THRU_A2HI_A3HI_x8     ,
                                  
    REF_LD_THRU_GAIN_A2HI_A3LO_x1     ,
    REF_LD_THRU_GAIN_A2HI_A3LO_x2     ,
    REF_LD_THRU_GAIN_A2HI_A3LO_x4     ,
    REF_LD_THRU_GAIN_A2HI_A3LO_x8     ,
    REF_LD_THRU_GAIN_A2HI_A3HI_x1     ,
    REF_LD_THRU_GAIN_A2HI_A3HI_x2     ,
    REF_LD_THRU_GAIN_A2HI_A3HI_x4     ,
    REF_LD_THRU_GAIN_A2HI_A3HI_x8     ,
                                  
    REF_LD_GAIN_GAIN_A2HI_A3LO_x1     ,
    REF_LD_GAIN_GAIN_A2HI_A3LO_x2     ,
    REF_LD_GAIN_GAIN_A2HI_A3LO_x4     ,
    REF_LD_GAIN_GAIN_A2HI_A3LO_x8     ,
    REF_LD_GAIN_GAIN_A2HI_A3HI_x1     ,
    REF_LD_GAIN_GAIN_A2HI_A3HI_x2     ,
    REF_LD_GAIN_GAIN_A2HI_A3HI_x4     ,
    REF_LD_GAIN_GAIN_A2HI_A3HI_x8     ,
    
    /* Low Noise wbif incident paths */
    INC_LN_WBIF_THRU_ATTN_A9LO        ,
    INC_LN_WBIF_THRU_ATTN_A9HI        ,
    INC_LN_WBIF_THRU_THRU_A9LO        ,
    INC_LN_WBIF_THRU_THRU_A9HI        ,
    INC_LN_WBIF_THRU_GAIN_A9LO        ,
    INC_LN_WBIF_THRU_GAIN_A9HI        ,
    INC_LN_WBIF_GAIN_ATTN_A9LO        ,
    INC_LN_WBIF_GAIN_ATTN_A9HI        ,
    INC_LN_WBIF_GAIN_THRU_A9LO        ,
    INC_LN_WBIF_GAIN_THRU_A9HI        ,
    INC_LN_WBIF_GAIN_GAIN_A9LO        ,
    INC_LN_WBIF_GAIN_GAIN_A9HI        ,
    
    /* Low Noise wbif incident paths - new hardware */
    INC_LN_WBIF_THRU_ATTN_A11LO_A9LO  ,
    INC_LN_WBIF_THRU_ATTN_A11LO_A9HI  ,
    INC_LN_WBIF_THRU_ATTN_A11HI_A9LO  ,
    INC_LN_WBIF_THRU_ATTN_A11HI_A9HI  ,
    INC_LN_WBIF_THRU_THRU_A11LO_A9LO  ,
    INC_LN_WBIF_THRU_THRU_A11LO_A9HI  ,
    INC_LN_WBIF_THRU_THRU_A11HI_A9LO  ,
    INC_LN_WBIF_THRU_THRU_A11HI_A9HI  ,
    INC_LN_WBIF_THRU_GAIN_A11LO_A9LO  ,
    INC_LN_WBIF_THRU_GAIN_A11LO_A9HI  ,
    INC_LN_WBIF_THRU_GAIN_A11HI_A9LO  ,
    INC_LN_WBIF_THRU_GAIN_A11HI_A9HI  ,
    INC_LN_WBIF_GAIN_ATTN_A11LO_A9LO  ,
    INC_LN_WBIF_GAIN_ATTN_A11LO_A9HI  ,
    INC_LN_WBIF_GAIN_ATTN_A11HI_A9LO  ,
    INC_LN_WBIF_GAIN_ATTN_A11HI_A9HI  ,
    INC_LN_WBIF_GAIN_THRU_A11LO_A9LO  ,
    INC_LN_WBIF_GAIN_THRU_A11LO_A9HI  ,
    INC_LN_WBIF_GAIN_THRU_A11HI_A9LO  ,
    INC_LN_WBIF_GAIN_THRU_A11HI_A9HI  ,
    INC_LN_WBIF_GAIN_GAIN_A11LO_A9LO  ,
    INC_LN_WBIF_GAIN_GAIN_A11LO_A9HI  ,
    INC_LN_WBIF_GAIN_GAIN_A11HI_A9LO  ,
    INC_LN_WBIF_GAIN_GAIN_A11HI_A9HI  ,

    /* Low Distortion wbif incident paths */
    INC_LD_WBIF_THRU_ATTN_A9LO        ,
    INC_LD_WBIF_THRU_ATTN_A9HI        ,
    INC_LD_WBIF_THRU_THRU_A9LO        ,
    INC_LD_WBIF_THRU_THRU_A9HI        ,
    INC_LD_WBIF_THRU_GAIN_A9LO        ,
    INC_LD_WBIF_THRU_GAIN_A9HI        ,
    INC_LD_WBIF_GAIN_ATTN_A9LO        ,
    INC_LD_WBIF_GAIN_ATTN_A9HI        ,
    INC_LD_WBIF_GAIN_THRU_A9LO        ,
    INC_LD_WBIF_GAIN_THRU_A9HI        ,
    INC_LD_WBIF_GAIN_GAIN_A9LO        ,
    INC_LD_WBIF_GAIN_GAIN_A9HI        ,

    /* Low Distortion wbif incident paths - new hardware */
    INC_LD_WBIF_THRU_ATTN_A11LO_A9LO  ,
    INC_LD_WBIF_THRU_ATTN_A11LO_A9HI  ,
    INC_LD_WBIF_THRU_ATTN_A11HI_A9LO  ,
    INC_LD_WBIF_THRU_ATTN_A11HI_A9HI  ,
    INC_LD_WBIF_THRU_THRU_A11LO_A9LO  ,
    INC_LD_WBIF_THRU_THRU_A11LO_A9HI  ,
    INC_LD_WBIF_THRU_THRU_A11HI_A9LO  ,
    INC_LD_WBIF_THRU_THRU_A11HI_A9HI  ,
    INC_LD_WBIF_THRU_GAIN_A11LO_A9LO  ,
    INC_LD_WBIF_THRU_GAIN_A11LO_A9HI  ,
    INC_LD_WBIF_THRU_GAIN_A11HI_A9LO  ,
    INC_LD_WBIF_THRU_GAIN_A11HI_A9HI  ,
    INC_LD_WBIF_GAIN_ATTN_A11LO_A9LO  ,
    INC_LD_WBIF_GAIN_ATTN_A11LO_A9HI  ,
    INC_LD_WBIF_GAIN_ATTN_A11HI_A9LO  ,
    INC_LD_WBIF_GAIN_ATTN_A11HI_A9HI  ,
    INC_LD_WBIF_GAIN_THRU_A11LO_A9LO  ,
    INC_LD_WBIF_GAIN_THRU_A11LO_A9HI  ,
    INC_LD_WBIF_GAIN_THRU_A11HI_A9LO  ,
    INC_LD_WBIF_GAIN_THRU_A11HI_A9HI  ,
    INC_LD_WBIF_GAIN_GAIN_A11LO_A9LO  ,
    INC_LD_WBIF_GAIN_GAIN_A11LO_A9HI  ,
    INC_LD_WBIF_GAIN_GAIN_A11HI_A9LO  ,
    INC_LD_WBIF_GAIN_GAIN_A11HI_A9HI  ,

    /* Low Noise wbif reflected paths */
    REF_LN_WBIF_THRU_ATTN_A9LO        ,
    REF_LN_WBIF_THRU_ATTN_A9HI        ,
    REF_LN_WBIF_THRU_THRU_A9LO        ,
    REF_LN_WBIF_THRU_THRU_A9HI        ,
    REF_LN_WBIF_THRU_GAIN_A9LO        ,
    REF_LN_WBIF_THRU_GAIN_A9HI        ,
    REF_LN_WBIF_GAIN_ATTN_A9LO        ,
    REF_LN_WBIF_GAIN_ATTN_A9HI        ,
    REF_LN_WBIF_GAIN_THRU_A9LO        ,
    REF_LN_WBIF_GAIN_THRU_A9HI        ,
    REF_LN_WBIF_GAIN_GAIN_A9LO        ,
    REF_LN_WBIF_GAIN_GAIN_A9HI        ,

    /* Low Noise wbif reflected paths - new hardware */
    REF_LN_WBIF_THRU_ATTN_A11LO_A9LO  ,
    REF_LN_WBIF_THRU_ATTN_A11LO_A9HI  ,
    REF_LN_WBIF_THRU_ATTN_A11HI_A9LO  ,
    REF_LN_WBIF_THRU_ATTN_A11HI_A9HI  ,
    REF_LN_WBIF_THRU_THRU_A11LO_A9LO  ,
    REF_LN_WBIF_THRU_THRU_A11LO_A9HI  ,
    REF_LN_WBIF_THRU_THRU_A11HI_A9LO  ,
    REF_LN_WBIF_THRU_THRU_A11HI_A9HI  ,
    REF_LN_WBIF_THRU_GAIN_A11LO_A9LO  ,
    REF_LN_WBIF_THRU_GAIN_A11LO_A9HI  ,
    REF_LN_WBIF_THRU_GAIN_A11HI_A9LO  ,
    REF_LN_WBIF_THRU_GAIN_A11HI_A9HI  ,
    REF_LN_WBIF_GAIN_ATTN_A11LO_A9LO  ,
    REF_LN_WBIF_GAIN_ATTN_A11LO_A9HI  ,
    REF_LN_WBIF_GAIN_ATTN_A11HI_A9LO  ,
    REF_LN_WBIF_GAIN_ATTN_A11HI_A9HI  ,
    REF_LN_WBIF_GAIN_THRU_A11LO_A9LO  ,
    REF_LN_WBIF_GAIN_THRU_A11LO_A9HI  ,
    REF_LN_WBIF_GAIN_THRU_A11HI_A9LO  ,
    REF_LN_WBIF_GAIN_THRU_A11HI_A9HI  ,
    REF_LN_WBIF_GAIN_GAIN_A11LO_A9LO  ,
    REF_LN_WBIF_GAIN_GAIN_A11LO_A9HI  ,
    REF_LN_WBIF_GAIN_GAIN_A11HI_A9LO  ,
    REF_LN_WBIF_GAIN_GAIN_A11HI_A9HI  ,

    /* Low Distortion wbif reflected paths */
    REF_LD_WBIF_THRU_ATTN_A9LO        ,
    REF_LD_WBIF_THRU_ATTN_A9HI        ,
    REF_LD_WBIF_THRU_THRU_A9LO        ,
    REF_LD_WBIF_THRU_THRU_A9HI        ,
    REF_LD_WBIF_THRU_GAIN_A9LO        ,
    REF_LD_WBIF_THRU_GAIN_A9HI        ,
    REF_LD_WBIF_GAIN_ATTN_A9LO        ,
    REF_LD_WBIF_GAIN_ATTN_A9HI        ,
    REF_LD_WBIF_GAIN_THRU_A9LO        ,
    REF_LD_WBIF_GAIN_THRU_A9HI        ,
    REF_LD_WBIF_GAIN_GAIN_A9LO        ,
    REF_LD_WBIF_GAIN_GAIN_A9HI        ,

    /* Low Distortion wbif reflected paths - new hardware */
    REF_LD_WBIF_THRU_ATTN_A11LO_A9LO  ,
    REF_LD_WBIF_THRU_ATTN_A11LO_A9HI  ,
    REF_LD_WBIF_THRU_ATTN_A11HI_A9LO  ,
    REF_LD_WBIF_THRU_ATTN_A11HI_A9HI  ,
    REF_LD_WBIF_THRU_THRU_A11LO_A9LO  ,
    REF_LD_WBIF_THRU_THRU_A11LO_A9HI  ,
    REF_LD_WBIF_THRU_THRU_A11HI_A9LO  ,
    REF_LD_WBIF_THRU_THRU_A11HI_A9HI  ,
    REF_LD_WBIF_THRU_GAIN_A11LO_A9LO  ,
    REF_LD_WBIF_THRU_GAIN_A11LO_A9HI  ,
    REF_LD_WBIF_THRU_GAIN_A11HI_A9LO  ,
    REF_LD_WBIF_THRU_GAIN_A11HI_A9HI  ,
    REF_LD_WBIF_GAIN_ATTN_A11LO_A9LO  ,
    REF_LD_WBIF_GAIN_ATTN_A11LO_A9HI  ,
    REF_LD_WBIF_GAIN_ATTN_A11HI_A9LO  ,
    REF_LD_WBIF_GAIN_ATTN_A11HI_A9HI  ,
    REF_LD_WBIF_GAIN_THRU_A11LO_A9LO  ,
    REF_LD_WBIF_GAIN_THRU_A11LO_A9HI  ,
    REF_LD_WBIF_GAIN_THRU_A11HI_A9LO  ,
    REF_LD_WBIF_GAIN_THRU_A11HI_A9HI  ,
    REF_LD_WBIF_GAIN_GAIN_A11LO_A9LO  ,
    REF_LD_WBIF_GAIN_GAIN_A11LO_A9HI  ,
    REF_LD_WBIF_GAIN_GAIN_A11HI_A9LO  ,
    REF_LD_WBIF_GAIN_GAIN_A11HI_A9HI  ,

    /* Low Noise wbif direct paths - new hardware */
    DIR_LN_WBIF_ATTN_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_ATTN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_THRU_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LN_WBIF_GAIN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    
    /* Low Distortion wbif direct paths - new hardware */
    DIR_LD_WBIF_ATTN_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_ATTN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_ATTN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_ATTN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_ATTN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_ATTN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_THRU_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_THRU_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_THRU_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_THRU_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_THRU_A11HI_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_GAIN_A11LO_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_GAIN_A11LO_A9HI  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_GAIN_A11HI_A9LO  ,    /* baseline >= 4 */
    DIR_LD_WBIF_GAIN_GAIN_A11HI_A9HI  ,    /* baseline >= 4 */

    NUM_RFP_MEASURE_PATHS             ,
    NUM_RFMP_MEASURE_PATHS             =    NUM_RFP_MEASURE_PATHS ,

    /* The following are used to keep track of the ranges of paths */
    FIRST_DIRECT_LOW_NOISE_PATH    = DIR_LN_ATTN_ATTN_A2HI_A3LO_x1    ,
    LAST_DIRECT_LOW_NOISE_PATH     = DIR_LN_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_DIRECT_LOW_DIST_PATH         = DIR_LD_ATTN_ATTN_A2HI_A3LO_x4    ,
    LAST_DIRECT_LOW_DIST_PATH          = DIR_LD_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_DIRECT_LOW_NOISE_WBIF_PATH   = DIR_LN_WBIF_ATTN_ATTN_A9HI       ,
    LAST_DIRECT_LOW_NOISE_WBIF_PATH    = DIR_LN_WBIF_GAIN_GAIN_A9HI       ,

    FIRST_DIRECT_LN_WBIF_PATH_NEW_HW   = DIR_LN_WBIF_ATTN_ATTN_A11LO_A9LO ,
    LAST_DIRECT_LN_WBIF_PATH_NEW_HW    = DIR_LN_WBIF_GAIN_GAIN_A11HI_A9HI ,
                                                                         
    FIRST_DIRECT_LOW_DIST_WBIF_PATH    = DIR_LD_WBIF_ATTN_ATTN_A9LO       ,
    LAST_DIRECT_LOW_DIST_WBIF_PATH     = DIR_LD_WBIF_GAIN_GAIN_A9HI       ,

    FIRST_DIRECT_LD_WBIF_PATH_NEW_HW   = DIR_LD_WBIF_ATTN_ATTN_A11LO_A9LO ,
    LAST_DIRECT_LD_WBIF_PATH_NEW_HW    = DIR_LD_WBIF_GAIN_GAIN_A11HI_A9HI ,

    FIRST_INCIDENT_LOW_NOISE_PATH  = INC_LN_THRU_ATTN_A2HI_A3LO_x1    ,
    LAST_INCIDENT_LOW_NOISE_PATH   = INC_LN_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_INCIDENT_LOW_DIST_PATH  = INC_LD_THRU_ATTN_A2HI_A3LO_x1    ,
    LAST_INCIDENT_LOW_DIST_PATH   = INC_LD_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_INCIDENT_LOW_NOISE_WBIF_PATH   = INC_LN_WBIF_THRU_ATTN_A9LO ,
    LAST_INCIDENT_LOW_NOISE_WBIF_PATH    = INC_LN_WBIF_GAIN_GAIN_A9HI ,
                                           
    FIRST_INCIDENT_LN_WBIF_PATH_NEW_HW   = INC_LN_WBIF_THRU_ATTN_A11LO_A9LO ,
    LAST_INCIDENT_LN_WBIF_PATH_NEW_HW    = INC_LN_WBIF_GAIN_GAIN_A11HI_A9HI ,
                                           
    FIRST_INCIDENT_LOW_DIST_WBIF_PATH    = INC_LD_WBIF_THRU_ATTN_A9LO        ,
    LAST_INCIDENT_LOW_DIST_WBIF_PATH     = INC_LD_WBIF_GAIN_GAIN_A9HI        ,
                                           
    FIRST_INCIDENT_LD_WBIF_PATH_NEW_HW   = INC_LD_WBIF_THRU_ATTN_A11LO_A9LO  ,
    LAST_INCIDENT_LD_WBIF_PATH_NEW_HW    = INC_LD_WBIF_GAIN_GAIN_A11HI_A9HI  ,

    FIRST_REFLECTED_LOW_NOISE_PATH = REF_LN_THRU_ATTN_A2HI_A3LO_x1    ,
    LAST_REFLECTED_LOW_NOISE_PATH  = REF_LN_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_REFLECTED_LOW_DIST_PATH = REF_LD_THRU_ATTN_A2HI_A3LO_x1    ,
    LAST_REFLECTED_LOW_DIST_PATH  = REF_LD_GAIN_GAIN_A2HI_A3HI_x8    ,

    FIRST_REFLECTED_LOW_NOISE_WBIF_PATH   = REF_LN_WBIF_THRU_ATTN_A9LO         ,
    LAST_REFLECTED_LOW_NOISE_WBIF_PATH    = REF_LN_WBIF_GAIN_GAIN_A9HI         ,
                                            
    FIRST_REFLECTED_LN_WBIF_PATH_NEW_HW   = REF_LN_WBIF_THRU_ATTN_A11LO_A9LO   ,
    LAST_REFLECTED_LN_WBIF_PATH_NEW_HW    = REF_LN_WBIF_GAIN_GAIN_A11HI_A9HI   ,
                                            
    FIRST_REFLECTED_LOW_DIST_WBIF_PATH    = REF_LD_WBIF_THRU_ATTN_A9LO         ,
    LAST_REFLECTED_LOW_DIST_WBIF_PATH     = REF_LD_WBIF_GAIN_GAIN_A9HI         ,
                                            
    FIRST_REFLECTED_LD_WBIF_PATH_NEW_HW   = REF_LD_WBIF_THRU_ATTN_A11LO_A9LO   ,
    LAST_REFLECTED_LD_WBIF_PATH_NEW_HW    = REF_LD_WBIF_GAIN_GAIN_A11HI_A9HI
    } RFP_MEASURE_PATHS, RFMP_MEASURE_PATHS;


#define IS_DIRECT_LOW_NOISE_PATH(x) ( ( FIRST_DIRECT_LOW_NOISE_PATH<= (x) ) && \
                                      ( LAST_DIRECT_LOW_NOISE_PATH >= (x) ) )
#define IS_DIRECT_LOW_DIST_PATH(x)  ( ( FIRST_DIRECT_LOW_DIST_PATH<= (x) ) && \
                                      ( LAST_DIRECT_LOW_DIST_PATH >= (x) ) )
#define IS_DIRECT_LOW_NOISE_WBIF_PATH(x) ( ( FIRST_DIRECT_LOW_NOISE_WBIF_PATH<= (x) ) && \
                                           ( LAST_DIRECT_LOW_NOISE_WBIF_PATH >= (x) ) )
#define IS_DIRECT_LN_WBIF_PATH_NEW_HW(x) ( ( FIRST_DIRECT_LN_WBIF_PATH_NEW_HW<= (x) ) && \
                                           ( LAST_DIRECT_LN_WBIF_PATH_NEW_HW >= (x) ) )
#define IS_DIRECT_LOW_DIST_WBIF_PATH(x) ( ( FIRST_DIRECT_LOW_DIST_WBIF_PATH<= (x) ) && \
                                          ( LAST_DIRECT_LOW_DIST_WBIF_PATH >= (x) ) )
#define IS_DIRECT_LD_WBIF_PATH_NEW_HW(x) ( ( FIRST_DIRECT_LD_WBIF_PATH_NEW_HW<= (x) ) && \
                                           ( LAST_DIRECT_LD_WBIF_PATH_NEW_HW >= (x) ) )
#define IS_INCIDENT_LOW_NOISE_PATH(x) ( ( FIRST_INCIDENT_LOW_NOISE_PATH<= (x) ) && \
                                        ( LAST_INCIDENT_LOW_NOISE_PATH >= (x) ) )
#define IS_INCIDENT_LOW_DIST_PATH(x) ( ( FIRST_INCIDENT_LOW_DIST_PATH<= (x) ) && \
                                       ( LAST_INCIDENT_LOW_DIST_PATH >= (x) ) )
#define IS_INCIDENT_LOW_NOISE_WBIF_PATH(x) ( ( FIRST_INCIDENT_LOW_NOISE_WBIF_PATH<= (x) ) && \
                                             ( LAST_INCIDENT_LOW_NOISE_WBIF_PATH >= (x) ) )
#define IS_INCIDENT_LN_WBIF_PATH_NEW_HW(x) ( ( FIRST_INCIDENT_LN_WBIF_PATH_NEW_HW<= (x) ) && \
                                             ( LAST_INCIDENT_LN_WBIF_PATH_NEW_HW >= (x) ) )
#define IS_INCIDENT_LOW_DIST_WBIF_PATH(x) ( ( FIRST_INCIDENT_LOW_DIST_WBIF_PATH<= (x) ) && \
                                            ( LAST_INCIDENT_LOW_DIST_WBIF_PATH >= (x) ) )
#define IS_INCIDENT_LD_WBIF_PATH_NEW_HW(x) ( ( FIRST_INCIDENT_LD_WBIF_PATH_NEW_HW<= (x) ) && \
                                             ( LAST_INCIDENT_LD_WBIF_PATH_NEW_HW >= (x) ) )
#define IS_REFLECTED_LOW_NOISE_PATH(x) ( ( FIRST_REFLECTED_LOW_NOISE_PATH<= (x) ) && \
                                         ( LAST_REFLECTED_LOW_NOISE_PATH >= (x) ) )
#define IS_REFLECTED_LOW_DIST_PATH(x) ( ( FIRST_REFLECTED_LOW_DIST_PATH<= (x) ) && \
                                        ( LAST_REFLECTED_LOW_DIST_PATH >= (x) ) )
#define IS_REFLECTED_LOW_NOISE_WBIF_PATH(x) ( ( FIRST_REFLECTED_LOW_NOISE_WBIF_PATH<= (x) ) && \
                                              ( LAST_REFLECTED_LOW_NOISE_WBIF_PATH >= (x) ) )
#define IS_REFLECTED_LN_WBIF_PATH_NEW_HW(x) ( ( FIRST_REFLECTED_LN_WBIF_PATH_NEW_HW<= (x) ) && \
                                              ( LAST_REFLECTED_LN_WBIF_PATH_NEW_HW >= (x) ) )
#define IS_REFLECTED_LOW_DIST_WBIF_PATH(x) ( ( FIRST_REFLECTED_LOW_DIST_WBIF_PATH<= (x) ) && \
                                             ( LAST_REFLECTED_LOW_DIST_WBIF_PATH >= (x) ) )
#define IS_REFLECTED_LD_WBIF_PATH_NEW_HW(x) ( ( FIRST_REFLECTED_LD_WBIF_PATH_NEW_HW<= (x) ) && \
                                              ( LAST_REFLECTED_LD_WBIF_PATH_NEW_HW >= (x) ) )

#define IS_IF_PATH(x)        ( IS_DIRECT_LOW_NOISE_PATH(x)    || \
                               IS_DIRECT_LOW_DIST_PATH(x)     || \
                               IS_INCIDENT_LOW_NOISE_PATH(x)  || \
                               IS_INCIDENT_LOW_DIST_PATH(x)   || \
                               IS_REFLECTED_LOW_NOISE_PATH(x) || \
                               IS_REFLECTED_LOW_DIST_PATH(x) )
                               
#define IS_WBIF_PATH(x)      ( IS_DIRECT_LOW_NOISE_WBIF_PATH(x)    || \
                               IS_DIRECT_LOW_DIST_WBIF_PATH(x)     || \
                               IS_INCIDENT_LOW_NOISE_WBIF_PATH(x)  || \
                               IS_INCIDENT_LOW_DIST_WBIF_PATH(x)   || \
                               IS_REFLECTED_LOW_NOISE_WBIF_PATH(x) || \
                               IS_REFLECTED_LOW_DIST_WBIF_PATH(x) )
        
#define IS_NEW_WBIF_PATH(x)  ( IS_DIRECT_LN_WBIF_PATH_NEW_HW(x)     || \
                               IS_DIRECT_LD_WBIF_PATH_NEW_HW(x)     || \
                               IS_INCIDENT_LN_WBIF_PATH_NEW_HW(x)   || \
                               IS_INCIDENT_LD_WBIF_PATH_NEW_HW(x)   || \
                               IS_REFLECTED_LN_WBIF_PATH_NEW_HW(x)  || \
                               IS_REFLECTED_LD_WBIF_PATH_NEW_HW(x) )

/* These are used as indices on subpath queries */
typedef enum 
    {
    TYPE_RFPATH = 0,
    TYPE_IFPATH,
    NUM_MEAS_SUBPATH_INDICES
    } RFP_MEAS_SUBPATH_INDICES, RFMP_MEAS_SUBPATH_INDICES;

/* These are used for quick lookup of components */
typedef enum 
    {
    PORT_MOD_GAIN_STAGE = 0,
    MEAS_MOD_GAIN_STAGE,
    IF_A2_A9_GAIN_STAGE,
    IF_A3_A11_GAIN_STAGE,
    IF_PGA_GAIN_STAGE,
    NUM_MEAS_COMPONENT_INDICES
    } RFP_MEAS_COMPONENT_INDICES, RFMP_MEAS_COMPONENT_INDICES;




/* Measure Input Control 
 * These bit definitions cannot change, they match bit assignments
 *in the MEAS_INPUT register on the RFMP controller board
 */
typedef enum 
{
    MI_HEAD_B      = 0x0001,
    MI_HEAD_A      = 0x0000,
    MI_HEAD_MASK   = 0x0001,

    MI_PC1_AUDIOHI = 0x0008,
    MI_PC1_AUDIOLO = 0x0010,
    MI_PC1_AUDIO   = 0x0018, 

    MI_PC2_AUDIOHI = 0x000a,
    MI_PC2_AUDIOLO = 0x0012,
    MI_PC2_AUDIO   = 0x001a,
    
    MI_PC1_DCHI = 0x000c,    
    MI_PC1_DCLO = 0x0014,
    MI_PC1_DC   = 0x1c,
    
    MI_PC2_DCHI = 0x000e,
    MI_PC2_DCLO = 0x0016,
    MI_PC2_DC   = 0x001e,
    
    MI_MUX_MASK = 0x001e
    } MEASURE_INPUT;
    

/* Measure Input Control for Diagnostics/Cal 
 * These bit definitions cannot change, they match bit assignments
 *in the MEAS_INPUT register on the RFMP controller board
 */
typedef enum 
    {
    AUDIO_SRC2HI  = 0x0100,
    AUDIO_SRC2LO  = 0x1000,
    AUDIO_SRC2    = (AUDIO_SRC2HI | AUDIO_SRC2LO),
    
    AUDIO_SRC4HI  = 0x0120,
    AUDIO_SRC4LO  = 0x1200,
    AUDIO_SRC4    = (AUDIO_SRC4HI | AUDIO_SRC4LO),
    
    DDS_OUTHI     = 0x0140,
    DDS_OUTLO     = 0x1400,
    DDS_OUT       = ( DDS_OUTHI | DDS_OUTLO),
    
    REF2_5HI      = 0x0160,
    REF2_5LO      = 0x1600,
    REF2_5        = (REF2_5HI |  REF2_5LO),
    
    DAC_OUTHI     = 0x0180,
    DAC_OUTLO     = 0x1800,
    DAC_OUT       = (DAC_OUTHI | DAC_OUTLO),
    
    GNDHI         = 0x01e0,
    GNDLO         = 0x1e00,
    GND           = (GNDHI | GNDLO),
    
    DIAG_MUX_MASK = 0x1fe0
    } MEASURE_DIAG_INPUT;

typedef enum 
    {
    MEAS_COMPLETE        = 0x0001,
    MEAS_TIMING_ERROR    = 0x0002,    /* FAULT !!! */
    FIFO_ALMOST_EMPTY    = 0x0010,
    FIFO_EMPTY           = 0x0020,
    FIFO_ALMOST_FULL     = 0x0040,
    FIFO_FULL            = 0x0080,
    MUX_HEAD_B           = 0x0100,
    MUX_HEAD_A           = 0x0200,
    HD_IS_RFPS           = 0x0400,
    HD_IS_RF02           = ~(HD_IS_RFPS),
    TH_FIFO_BUSY         = 0x0800    /* this bit is a 1 as long as the the    */
                                     /* data fifo is feeding the CS test head */
    } MEAS_FIFO_STATUS;

/* Measure Input Control for PGA input gain 
 * These bit definitions cannot change, they match bit assignments
 *in the MEAS_INPUT register on the RFMP controller board
 */
typedef enum 
    {
    PGA_INP_GAIN_X1   = 0x0000,
    PGA_INP_GAIN_X2   = 0x4000,
    PGA_INP_GAIN_X4   = 0x8000,
    PGA_INP_GAIN_X8   = 0xC000,
    PGA_INP_GAIN_MASK = 0xC000
    } PGA_INPUT_GAIN;

/* Filter on output of PGA 
 * These bit definitions cannot change, they match bit assignments
 *in the fltr_adc_in_mux register on the RFMP controller board
 */
typedef enum 
    {
    FILTER_128KHZ = 0x0000,
    FILTER_64KHZ  = 0x0001,
    FILTER_32KHZ  = 0x0002,
    FILTER_16KHZ  = 0x0003,
    FILTER_MASK   = 0x0003
    } POST_PGA_FILTER;


/* This lists the different paths that are possible - used in the cal 
 * Please list them from highest to lowest powers as some algorithms
 * depend on this.  The exceptions are the Power amp paths, which are
 * modified to switch in ahead of the 17dB amp.  We only want to use
 * the 17dB amp when absolutely necessary 
 */
typedef enum 
    {
    /* RF uncombined gain path */
    RF_THRU_THRU_PA        = 0  ,
    RF_ATTN_THRU_PA             ,
    RF_THRU_THRU_AMP            ,
    RF_ATTN_THRU_AMP            ,
    RF_THRU_THRU_ATTN           ,
    RF_ATTN_THRU_ATTN           ,

    /* AUX uncombined gain path */
    AUX_THRU_THRU_AMP          ,
    AUX_ATTN_THRU_AMP          ,
    AUX_THRU_THRU_ATTN         ,
    AUX_ATTN_THRU_ATTN         ,

    NUM_RFP_SRC_PATHS          ,
    NUM_RFMP_SRC_PATHS           = NUM_RFP_SRC_PATHS ,

    /* Please maintain these!! */
    FIRST_RF_ONETONE_PATH  = RF_THRU_THRU_PA             ,
    LAST_RF_ONETONE_PATH   = RF_ATTN_THRU_ATTN           ,
    FIRST_AUX_ONETONE_PATH = AUX_THRU_THRU_AMP           ,
    LAST_AUX_ONETONE_PATH  = AUX_ATTN_THRU_ATTN          
    } RFP_SRC_PATHS, RFMP_SRC_PATHS;


typedef enum 
    {
     /* RF combined gain path */
    RF_THRU_COMB_PA        = 0   ,
    RF_ATTN_COMB_PA              ,
    RF_THRU_COMB_AMP             ,
    RF_ATTN_COMB_AMP             ,
    RF_THRU_COMB_ATTN            ,
    RF_ATTN_COMB_ATTN            ,

    /* AUX combined gain path */
    AUX_THRU_COMB_PA          ,
    AUX_ATTN_COMB_PA          ,
    AUX_THRU_COMB_AMP         ,
    AUX_ATTN_COMB_AMP         ,
    AUX_THRU_COMB_ATTN        ,
    AUX_ATTN_COMB_ATTN        ,
        
    NUM_RFP_SRC_TWOTONE_PATHS,
    NUM_RFMP_SRC_TWOTONE_PATHS   = NUM_RFP_SRC_TWOTONE_PATHS,
    
    /* Please maintain these!! */
    FIRST_RF_COMB_PATH        =  RF_THRU_COMB_PA    ,
    LAST_RF_COMB_PATH         =  RF_ATTN_COMB_ATTN  ,
    FIRST_AUX_COMB_PATH       =  AUX_THRU_COMB_PA   ,
    LAST_AUX_COMB_PATH        =  AUX_ATTN_COMB_ATTN
    } RFP_SRC_TWOTONE_PATHS, RFMP_SRC_TWOTONE_PATHS;

/* A little conservative, but easy to implement */
enum { RFP_MAX_SRC_PATHS  = ((int)NUM_RFP_SRC_TWOTONE_PATHS  | (int)NUM_RFP_SRC_PATHS) };
enum { RFMP_MAX_SRC_PATHS = ((int)NUM_RFMP_SRC_TWOTONE_PATHS | (int)NUM_RFMP_SRC_PATHS) };

enum
    {
    RFP_MAX_NUMBER_OF_PATHS = ( (int)NUM_RFP_MEASURE_PATHS  |
                                (int)NUM_RFP_SRC_PATHS      |
                                (int)NUM_RFP_SRC_TWOTONE_PATHS )
    };
enum
    {
    RFMP_MAX_NUMBER_OF_PATHS = ( (int)NUM_RFMP_MEASURE_PATHS  |
                                 (int)NUM_RFMP_SRC_PATHS      |
                                 (int)NUM_RFMP_SRC_TWOTONE_PATHS )
    };

/* These are used for quick lookup of components */
typedef enum 
    {
    SRC_PRE_COMB_STAGE = 0,
    SRC_COMB_STAGE,
    SRC_POST_COMB_STAGE,
    SRC_PORT_ATTEN_STAGE,
    NUM_RFP_SRC_COMPONENT_INDICES,
    NUM_RFMP_SRC_COMPONENT_INDICES = NUM_RFP_SRC_COMPONENT_INDICES
    } RFP_SRC_COMPONENT_INDICES, RFMP_SRC_COMPONENT_INDICES;

/* Input to the ADC on the controller board 
 * These bit definitions cannot change, they match bit assignments
 * in the fltr_adc_in_mux register on the RFMP controller board
 */
typedef enum 
    {
    PGA_OUTPUT    = 0x0000,
    ANA_GND       = 0x0004,
    LOWP_OUTPUT   = 0x0008,
    BD_TEMP1      = 0x000C,
    BD_TEMP2      = 0x0010,
    REF_2         = 0x0014,
    DAC_OUTPUT    = 0x0018,
    INP_MASK      = 0x001C
    } ADC_INP;

typedef enum 
    {
    CLK_MASK     = 0x0001,
    SEL_RF_CLK1  = 0x0001,
    SEL_RF_CLK2  = (~SEL_RF_CLK1 & CLK_MASK),
    
    ENABLE_FLAG1 = 0x0002,
    ENABLE_FLAG2 = 0x0008,
    SET_RF_FLAG1 = 0x0004,
    SET_RF_FLAG2 = 0x0010,
    FLAG_MASK    = 0x001e
    } PM_FLAG_CLK;

  

typedef enum 
    {
    SAMPLES_FLAG    = 0x0001,
    DIVIDER_FLAG    = 0x0002,
    START_MEAS_FLAG = 0x0004
    } RFP_LTX_FIFO, RFMP_LTX_FIFO;

/* low jitter clock PA modes */
typedef enum
    {
    PA_STANDBY = 0,
    PA_ON
    } RFP_PA_MODES, RFMP_PA_MODES;

#endif /* ifdef RF_COMMON.H*/
