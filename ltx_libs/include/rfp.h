#ifndef RFP_H
#define RFP_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  rfp.h -- header file for rfp driver
 *
 * Revision History:
 *
 *    03-02-28    jvf   SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *    00-08-04    dlr   Created rf_common.h for support of new rfmp driver  
 *    00-06-15    dlr   Added local_var for rfp measure
 *    00-01-05    dlr   Added modulation ltx_only support
 *    98-11-09    gjr   Port from rf3g.h
 */  

/* place globally required definitions here */
/*#include <stdio.h>*/
#include "include/rf_common.h"


/* now, on to all the driver internal stuff */    
#define RFP_MAX_STATES_PER_HD       RF_MAX_STATES_PER_HD        
                                                               
#define RFP_PROC_MEM_16MEG          RF_PROC_MEM_16MEG           
#define RFP_BYTES_PER_KBYTE         RF_BYTES_PER_KBYTE          
#define MAX_OBJ_NAME                RF_MAX_OBJ_NAME                 
#define RFP_ERR_BUF_SZ              RF_ERR_BUF_SZ               
#define RFP_CAL_HDR_COMMENT_BUF_SZ  RF_CAL_HDR_COMMENT_BUF_SZ   
                                                               
#define RFP_HEAD_A                  RF_HEAD_A                  
#define RFP_HEAD_B                  RF_HEAD_B                  
#define RFP_NO_HEAD                 RF_NO_HEAD                 

#define RFP_MAX_LCL_VARS             255
#define RFP_MAX_LOCAL_MEASURE_VARS   35


/* NOTE: pk, 98-03-04:
// 
// per conversation with Tom Nagler and Tim Daughters, 
// allowing somewhere between 10e-3 and 10e-6 dBms accuracy should be sufficient
// to support the customers needs. This slack is used to compare user levels
// against hardware limits for the source/measure ports only. The generator limit
// checks are exact...  SOOO, using my power of editorial license, I pick 10e-4
*/

/* added to MAX range value, subtracted from min range value */
#define RFP_MAX_DBM_SLACK         10e-4    

/* RFP SPECIFIC DEBUG FLAGS */
#define RFP_DBG_CALS        RES_DBG_BIT1    /*  from tm_macros.h */
#define RFP_DBG_SEQ         RES_DBG_BIT2    /*  from tm_macros.h */
#define RFP_DBG_STATUS      RES_DBG_BIT3    /*  from tm_macros.h */
#define RFP_DBG_SHDW_MACROS RES_DBG_BIT4    /*  from tm_macros.h */
#define RFP_DBG_MALLOC      RES_DBG_BIT5    /*  from tm_macros.h */
#define RFP_DBG_REGISTER    RES_DBG_BIT6    /*  from tm_macros.h */
#define RFP_DBG_TIMING      RES_DBG_BIT7    /*  from tm_macros.h */

/*RFP MODULATION LIMITS */
#define RFP_MOD_DEPTH_MIN   RF_MOD_DEPTH_MIN   
#define RFP_MOD_DEPTH_MAX   RF_MOD_DEPTH_MAX   
#define RFP_MOD_FREQ_MIN    RF_MOD_FREQ_MIN    
#define RFP_MOD_FREQ_MAX    RF_MOD_FREQ_MAX    

#ifdef DEBUG
extern WORD debug_flag;

#define RFP_DEBUG_CALS_(a)     if (debug_flag & RFP_DBG_CALS)        a
#define RFP_DEBUG_SEQ_(a)      if (debug_flag & RFP_DBG_SEQ)         a
#define RFP_DEBUG_STATUS_(a)   if (debug_flag & RFP_DBG_STATUS)      a
#define RFP_DEBUG_SHDW_(a)     if (debug_flag & RFP_DBG_SHDW_MACROS) a
#define RFP_DEBUG_MALLOC_(a)   if (debug_flag & RFP_DBG_MALLOC)      a
#define RFP_DEBUG_REGISTER_(a) if (debug_flag & RFP_DBG_REGISTER)    a
#define RFP_DEBUG_TIMING_(a)   if (debug_flag & RFP_DBG_TIMING)      a
#else
#define RFP_DEBUG_CALS_(a)      /* a */
#define RFP_DEBUG_SEQ_(a)       /* a */
#define RFP_DEBUG_STATUS_(a)    /* a */
#define RFP_DEBUG_SHDW_(a)      /* a */
#define RFP_DEBUG_MALLOC_(a)    /* a */
#define RFP_DEBUG_REGISTER_(a)  /* a */
#define RFP_DEBUG_TIMING_(a)    /* a */
#endif
                       
/* define the 16 bit, and 32 bit port base addresses */
#define RFP_GPIB_CHAN0_BASE    RF_GPIB_CHAN0_BASE    
#define RFP_GPIB_CHAN1_BASE    RF_GPIB_CHAN1_BASE    
                                                     
#define RFP_PM_BASE            RF_PM_BASE            
                                                     
#define RFP_MEAS_BASE          RF_MEAS_BASE          
#define RFP_SER_BASE           RF_SER_BASE           
#define RFP_INP_BASE           RF_INP_BASE           
#define RFP_TH_BASE            RF_TH_BASE            

#define RFP_GPIB_CHANS          RF_GPIB_CHANS  
#define RFP_PM_LINES            RF_PM_LINES    

#define RFP_MAX_MEASURE_INPUT_DB  RF_MAX_MEASURE_INPUT_DB    
#define RFP_MAX_IF_FREQ           RF_MAX_IF_FREQ             
#define RFP_MIN_IF_FREQ           RF_MIN_IF_FREQ             
#define RFP_MAX_SAMPLES           RF_MAX_SAMPLES             
#define RFP_MAX_DIVIDER           RF_MAX_DIVIDER             
#define RFP_MIN_DIVIDER           RF_MIN_DIVIDER               
#define RFP_MIXER_CUTOVER_FREQ    3.0e+9   /* For 6ghz modules */

/* Local var stuff */
#define USER_LOCAL_VARS_PER_HD   10
#define LTX_LOCAL_VARS_PER_HD    16  /* Must be at least 16 for 2-port vector */
#define MAX_VARS_STRUNG_TOGETHER 16  /* Must be at least 16 for 2-port vector */
#define RFP_MAX_IO_FLOATS        (RFP_MAX_SAMPLES * MAX_VARS_STRUNG_TOGETHER)
#define RFP_MAX_IO_BYTES         (RFP_MAX_IO_FLOATS * sizeof(FLOAT))

/* some DSP routines add up to 2 floats to answers */
#define RFP_RESULT_BUFFER_SIZE  RFP_MAX_SAMPLES + 2    

/* List of ports that syntax is acting upon */

#define RFP_MAX_PORTS         RF_COMMON_MAX_PORTS          
#define PORTS_PER_RFP_MODULE  PORTS_PER_RF_MODULE 

/* Oneport/Twoport measure define */
#define RFP_MAX_ONEPORT_MEASUREMENTS RF_MAX_ONEPORT_MEASUREMENTS 
#define RFP_MAX_ONEPORT_CORR_TERMS   RF_MAX_ONEPORT_CORR_TERMS   
#define RFP_MAX_TWOPORT_MEASUREMENTS RF_MAX_TWOPORT_MEASUREMENTS 
#define RFP_MAX_TWOPORT_CORR_TERMS   RF_MAX_TWOPORT_CORR_TERMS   

/*    This MACRO returns true if val1 and val2 are within
 *    'margin' of each other.  Margin must be positive. 
 */ 
#define RFP_IS_WITHIN_MARGIN(val1,val2,margin) \
        ( ( ((DOUBLE)(val1) + (DOUBLE)(margin)) >= (DOUBLE)(val2) ) && \
          ( ((DOUBLE)(val1) - (DOUBLE)(margin)) <= (DOUBLE)(val2) ) )


/* We do not need source path for vector calfactors */
#define RFP_VECTOR_SRCPATH 0

typedef enum
    {
    RFP_3GHZ_HEAD_CARD     = 0,
    RFP_6GHZ_HEAD_CARD        ,
    NUM_RFP_HEAD_CARD_TYPES   
    } RFP_HEAD_CARD_TYPE;

typedef enum 
    { 
    RF_GEN_1  = 0, 
    RF_GEN_2     , 
    AUX_GEN      , 
    LOCAL_OSC    , 
    NUM_RF_GEN   
    } RF_GEN_TYPE ; 

#define gen_to_short_type(x)  ( ( ((RF_GEN_TYPE)(x) == RF_GEN_1) || ((RF_GEN_TYPE)(x) == RF_GEN_2) ) ? TYPE_RF_GEN : TYPE_AUX_GEN )

typedef enum
    {
    CLK_GEN_1     = 0,
    CLK_GEN_2        ,
    NUM_CLK_GEN
    } CLK_GEN_TYPE;

#define RFP_TOTAL_GEN ((int)NUM_RF_GEN + (int)NUM_CLK_GEN)

/* This defines the connection status of each generator for a given port. */
typedef enum 
    {
    GEN_NOT_AVAIL =0 ,
    GEN_DISCON,
    GEN_RF,
    GEN_RF_TT,
    GEN_AUX,
    GEN_AUX_TT,
    GEN_AUX_LO,
    GEN_AUX_LO_TT,
    GEN_LO
    } RF_GEN_CONNECT_STS;

/* 3-term oneport error term constants: */
typedef enum 
    {
    RFP_03_EDF  = 0 ,
    RFP_03_ERF      ,
    RFP_03_ESF      ,
    NUM_RFP_E_TERMS_03
    } RFP_E_TERMS_03;

/* 8-term twoport error term constants: */
typedef enum 
    {
    RFP_04_S11  = 0 ,     
    RFP_04_S12      ,     
    RFP_04_S21      ,     
    RFP_04_S22      ,
    NUM_RFP_E_TERMS_04
    } RFP_E_TERMS_04;

/* 8-term twoport error term constants: */
typedef enum 
    {
    RFP_08_01  = 0 ,
    RFP_08_02      ,
    RFP_08_03      ,
    RFP_08_04      ,
    RFP_08_05      ,
    RFP_08_06      ,
    RFP_08_07      ,
    RFP_08_08      ,
    NUM_RFP_E_TERMS_08
    } RFP_E_TERMS_08;

/* 12-term twoport error term constants: */
typedef enum 
    {
    RFP_12_SF  = 0 ,
    RFP_12_LF      ,
    RFP_12_RF      ,
    RFP_12_TF      ,
    RFP_12_DF      ,
    RFP_12_XF      ,
    RFP_12_LR      ,
    RFP_12_SR      ,
    RFP_12_RR      ,
    RFP_12_TR      ,
    RFP_12_DR      ,
    RFP_12_XR      ,
    NUM_RFP_E_TERMS_12
    } RFP_E_TERMS_12;

/* 16-term twoport error term constants: */
typedef enum 
    {
    RFP_16_01 = 0 ,
    RFP_16_02     ,
    RFP_16_03     ,
    RFP_16_04     ,
    RFP_16_05     ,
    RFP_16_06     ,
    RFP_16_07     ,
    RFP_16_08     ,
    RFP_16_09     ,
    RFP_16_10     ,
    RFP_16_11     ,
    RFP_16_12     ,
    RFP_16_13     ,
    RFP_16_14     ,
    RFP_16_15     ,
    RFP_16_16     ,
    NUM_RFP_E_TERMS_16
    } RFP_E_TERMS_16;






typedef struct
{
    WORD length                 ALIGN_WORD;
    WORD ports[RFP_MAX_PORTS]   ALIGN_WORD;
}RFP_PORT_LIST;



/*
/////////////////////////////////////////////////////
// Enums used with syntax statements
////////////////////////////////////////////////////
*/
typedef enum 
    {
    RFP_MODULE_0    = 0,
    RFP_MODULE_1       ,
    RFP_MODULE_2       ,
    RFP_MODULE_3       ,
    NUM_RFP_MODULES    
    } RFP_MODULE;

typedef enum 
    {
    RFP_TONE_1    = 0,
    RFP_TONE_2       ,
    NUM_RFP_TONES    
    } RFP_TONES;   


typedef enum 
    {
    RFP_GATE_OFF = 0,
    RFP_GATE_ON,
    RFP_GATE_LIST = 0x10,
    NUM_RFP_GATE_MODES
    } RFP_GATE_MODES;


typedef enum 
    {
    RFP_AM_EXT_AC  = 0,
    RFP_AM_EXT_DC     ,
    NUM_AM_EXT_MODULATION_TYPES
    } AM_EXT_MODULATION_TYPE;


#define RFP_SRC_TO_DUT_TWOTONE_INCR  100
typedef enum 
    {
    /*
    ////////////////////////////////////////////////////////////////////////////////
    // Scalar Calfactors
    ////////////////////////////////////////////////////////////////////////////////
    */
    RFP_SRC_ONETONE         = 0,   /* Source onetone */
    RFP_SRC_TWOTONE            ,   /* Source twotone */
    RFP_NOISE_FIGURE_CAL       ,   /* Scalar noise figure calfactor */
    RFP_GAIN_BANDWIDTH         ,   /* Scalar gain bandwidth */
    RFP_MEAS_SUB               ,   /* Scalar measure subpath from port to mixer */
    RFP_IF_SUB                 ,   /* Scalar if subpath from mixer to digitizer/wbif */
    RFP_SRC_TO_DUT             ,   /* Scalar source to dut calfactor */
    RFP_DUT_TO_MEAS            ,   /* Scalar dut to measure calfactor */
    RFP_GEN_LEVEL_CAL          ,   /* Generator level calfactors */
    
    /*
    ////////////////////////////////////////////////////////////////////////////////
    // Vector calfactors
    ////////////////////////////////////////////////////////////////////////////////
    */
    RFP_ONEPORT_CAL            ,   /* Oneport vector calfactors */
    RFP_TWOPORT_08_CAL         ,   /* Twoport  8-term correction */
    RFP_TWOPORT_12_CAL         ,   /* Twoport 12-term correction */
    RFP_TWOPORT_16_CAL         ,   /* Twoport 16-term correction */

    /*
    /////////////////////////////////////////
    // User Vector Calfactors
    /////////////////////////////////////////
    */
    RFP_USER_ONEPORT           ,   /* Vector oneport user cal */
    RFP_USER_TWOPORT_TO_DUT    ,   /* Vector twoport src-to-dut cal */
    RFP_USER_TWOPORT_FR_DUT    ,   /* Vector twoport dut-to-msr cal */
    RFP_USER_TWOPORT_THRU      ,   /* Vector twoport interconnect cal */
    
    
    NUM_RFP_CALFACTOR_TABS     ,
    RFP_ALL_CALFACTORS         ,   /* Useful for blanket applications */
    RFP_NO_CALFACTORS          ,   /* Useful for working with the other head */
    FIRST_RFP_SCALAR_CAL_TAB = RFP_SRC_ONETONE,
    LAST_RFP_SCALAR_CAL_TAB  = RFP_GEN_LEVEL_CAL,
    FIRST_RFP_VECTOR_CAL_TAB = RFP_ONEPORT_CAL,
    LAST_RFP_VECTOR_CAL_TAB  = RFP_USER_TWOPORT_THRU
    } RFP_CALFACTOR_TAB;
#define IS_REAL_CALTAB(x)    ( (x) < NUM_RFP_CALFACTOR_TABS )
#define IS_SCALAR_PATH(x)    ( ((x) >= FIRST_RFP_SCALAR_CAL_TAB) && ((x) <= LAST_RFP_SCALAR_CAL_TAB) )
#define IS_VECTOR_PATH(x)    ( ((x) >= FIRST_RFP_VECTOR_CAL_TAB) && ((x) <= LAST_RFP_VECTOR_CAL_TAB) )
#define IS_USER_TWOPORT_CALTAB(x)  ( ((x) == RFP_USER_TWOPORT_TO_DUT) || ((x) == RFP_USER_TWOPORT_FR_DUT) || ((x) == RFP_USER_TWOPORT_THRU) )
#define IS_USER_VECTOR_CALTAB(x)   ( IS_USER_TWOPORT_CALTAB(x) || ((x) == RFP_USER_ONEPORT) )
#define IS_USER_SCALAR_CALTAB(x)   ( ((x) == RFP_SRC_TO_DUT) || ((x) == RFP_DUT_TO_MEAS) )
#define IS_USER_CALTAB(x)    ( IS_USER_VECTOR_CALTAB(x) || IS_USER_SCALAR_CALTAB(x) )
#define IS_INTERNAL_TWOPORT_PATH(x) ( ((x) == RFP_TWOPORT_08_CAL) || ((x) == RFP_TWOPORT_12_CAL) || ((x) == RFP_TWOPORT_16_CAL) )
#define IS_TWOPORT_PATH(x)   ( IS_INTERNAL_TWOPORT_PATH(x) || IS_USER_TWOPORT_CALTAB(x) )

/* #define NUM_PORT_TO_DUT_TABS 1 
 * #define NUM_SCALAR_CAL_TABS  ( (LAST_RFP_SCALAR_CAL_TAB - FIRST_RFP_SCALAR_CAL_TAB) + 1 )
 * #define NUM_VECTOR_CAL_TABS  ( (LAST_RFP_VECTOR_CAL_TAB - FIRST_RFP_VECTOR_CAL_TAB) + 1 )
 */

typedef enum 
    {
    RFP_REFL_COEFF            = 0,
    RFP_RETURN_LOSS              ,
    RFP_STANDING_WAVE_RATIO      
    } RFP_ONEPORT_VECT_MEAS;

/*This defines if mask is present in "set rfp ltx_internal_use_only register"*/
typedef enum 
    {
    RFP_MASK_YES = 0,
    RFP_MASK_NO,
    RFP_NUM_SET_REG_MODES   
    } RFP_SET_REGISTER;

/*This defines which registers in  "set rfp ltx_internal_use_only register"*/
typedef enum 
    {
    RFP_RF_MOD0_REGS = 0,
    RFP_RF_MOD1_REGS,
    RFP_RF_MOD2_REGS,
    RFP_RF_MOD3_REGS,
    RFP_MUX_REGS,
    RFP_FIFO_REGS,
    RFP_MEAS_IN_REGS,
    RFP_PM_CLK_REGS,
    RFP_NUM_SET_REG_TYPES   
    } RFP_SET_REGISTER_TYPE;

/*This defines types of arguments for action packet processing*/
typedef enum 
    {
    RFP_LWORD_TYPE = 0,
    RFP_FLOAT_TYPE,
    RFP_DOUBLE_TYPE,
    RFP_NUM_AP_DATA_TYPES  
    }  RFP_AP_DATA_TYPES;

/* This defines the type of scalar measurement */
typedef enum 
    { 
    RFP_LEVEL = 0, 
    RFP_DBMLEVEL,
    RFP_WATTLEVEL,
    RFP_TOTAL_RMS, 
    RFP_TOTAL_RMS_DBM, 
    RFP_TOTAL_RMS_WATTS, 
    RFP_SPECTRUM, 
    RFP_MAG_SPECTRUM, 
    RFP_DBM_MAG_SPECTRUM,
    RFP_WATTS_MAG_SPECTRUM,
    RFP_REFLECTION_COEFF,
    RFP_REFLECTION_COEFF_POLAR,
    RFP_REFLECTION_COEFF_LOGPOLAR,
    RFP_RETURN_LOSS_CALC,
    RFP_VSWR,
    RFP_SCATTER_PARAM,
    RFP_TRANSMISSION_PARAM,
    RFP_FREQ_CALC,
    RFP_NUM_LEVEL_CALCS  
    } RFP_LEVEL_CALCS ;

typedef enum 
    {
    RFP_HANNING           = 0,
    RFP_HAMMING           ,
    RFP_BLACKMAN          ,
    RFP_BLACKMAN_3_TERM   ,
    RFP_BLACKMAN_4_TERM   ,
    RFP_ROSENFELD         ,
    RFP_USER_1            ,
    RFP_USER_2            ,
    RFP_USER_3            ,
    RFP_USER_4            ,
    NUM_RFP_FILTER_WINDOWS,
    RFP_NO_WINDOWING      
    } RFP_FILTER_WINDOW;
#define NUM_RFP_USER_WINDOWS  NUM_RF_USER_WINDOWS
#define IS_USER_WINDOW(x) ((RFP_USER_1==(x)) || (RFP_USER_2==(x)) || \
                           (RFP_USER_3==(x)) || (RFP_USER_4==(x)) )

/* This defines the type of noise measurement */
typedef enum 
    { 
    RFP_NOISE_FIGURE = 0, 
    RFP_NOISE_FACTOR    ,
    RFP_NUM_NOISE_CALCS  
    } RFP_NOISE_CALCS ; 

/* This defines the noise measurement gain*/
typedef enum 
    { 
    RFP_GAIN = 0, 
    RFP_DBGAIN,
    RFP_NUM_NOISE_GAINS  
    } RFP_NOISE_GAIN ; 

typedef enum 
    {
    RFP_REAL_NUM   = 0,
    RFP_IMAG_NUM      ,
    NUM_RFP_COMPLEX_NUM
    } RFP_COMPLEX_NUM;

/* Used wherever either Volts or Dbm can be an option */
/* Note: Do not change the ordering.  For some reason,
 *    RFP_VOLTS and RFP_DBM are used as mask bits in
 *    ltx2/rfp_stmts.c, and must remain 0 and 1
 */
typedef enum 
    { 
    RFP_VOLTS = 0, 
    RFP_DBM,
    RFP_WATTS,
    RFP_NUM_VOLTS_DBM   
    } RFP_VOLTS_DBM ;

/* Used to define offsets from freq vals */
typedef enum 
    {
    RFP_F2_IS_FREQ = 0,
    RFP_F2_IS_OFFSET, 
    RFP_NUM_FREQ_OFFSETS   
    } RFP_FREQ_OFFSET;

/* Distinguishes the channels of the gpib */
typedef enum 
    { 
    RFP_GPIB_CHAN_0 = 0, 
    RFP_GPIB_CHAN_1,
    RFP_MAX_GPIB_CHANS   
    } RFP_GPIB_CHAN ; 



/* Short tone definitions */
typedef enum 
    {
    RFP_ONETONE = 0,
    RFP_TWOTONE,
    NUM_RFP_TONE_TYPES
    } RFP_TONE_TYPE;

/* This describes the main programming modes of the generator */
typedef enum 
    {
    RFP_STANDARD_MODE = 0 ,
    RFP_FAST_CW_ALC_ON    , 
    RFP_FAST_CW_ALC_OFF   , 
    RFP_FAST_CW_IQ_ATT    , 
    RFP_FAST_IQ_MOD       , 
    RFP_FAST_WB_AM        ,
    RFP_NUM_RANGE_MODES
    } RFP_RANGE_MODE;

/* This describes the rfp attenuator modes */
typedef enum 
    {
    RFP_GEN_FIXED_MODE = 0,
    RFP_GEN_AUTO_MODE,
    RFP_GEN_ELECTRONIC_MODE,
    RFP_NUM_GEN_ATTEN_MODES  
    } RFP_GEN_ATTEN_MODES;

/* Used when there are several possible attenuator paths */
typedef enum 
    { 
    MODE_CW = 0, 
    MODE_LOW_INTERMOD,
    RFP_NUM_ATTEN_PATH_MODES  
    } RFP_ATTEN_PATH_MODE ; 


/* Constants for wbif ltx-only syntax */
typedef enum 
    { 
    RFP_WBIF_OUTPUT = 0, 
    RFP_ONBOARD_DIGITIZER,
    RFP_WBIF_NEW_HW,
    RFP_NUM_WBIF_OUTPUT_OPTS  
    } WBIF_OUTPUT_OPTS ; 

typedef enum
    {
    RFP_LTX_RF_PATH                   = 0,
    RFP_LTX_AUX_PATH                  ,
    RFP_LTX_MEAS_SCAL_PATH            ,
    RFP_LTX_MEAS_INCI_PATH            ,
    RFP_LTX_MEAS_REFL_PATH            ,
    RFP_LTX_WBIF_OUTPUT_PORT_PATH     ,
    RFP_LTX_WBIF_DIGITIZER_PATH       ,
    NUM_RFP_LTX_ONLY_PATH             
} RFP_LTX_ONLY_PATH;
/* Constants for IF ltx-only syntax */
typedef enum 
    { 
    RFP_IF_TESTHEAD = 0, 
    RFP_IF_DIGITIZER, 
    RFP_IF_BYPASS, 
    RFP_NUM_IF_OUTPUT_OPTS 
    } IF_OUTPUT_OPTS ; 


/* Resolution Bandwidth type for measure hw setup and calculation */
typedef enum 
    { 
    RFP_RESBW_28        = 0 , 
    RFP_RESBW_112           , 
    RFP_RESBW_200           , 
    RFP_RESBW_450           , 
    RFP_RESBW_1000          , 
    RFP_RESBW_3125          , 
    RFP_RMS_4000            , 
    RFP_RMS_1000            , 
    RFP_RMS_4000_64K        , 
    RFP_RMS_1000_64K        ,
    RFP_RMS_NOISE           ,
    RFP_RESBW_QUAD_30       ,
    RFP_RESBW_QUAD_122      ,
    RFP_RESBW_QUAD_488      ,
    RFP_RESBW_QUAD_3906     ,
    RFP_RESBW_USER          ,
    RFP_RESBW_INTERNAL_1    ,
    RFP_NUM_RESBW_MODES   
    } RESBW_MODE ; 

/* The type of dsp calculation to perform on the data */
typedef enum 
    { 
    RFP_FFT = 0, 
    RFP_FSVM, 
    RFP_RMS , 
    RFP_NUM_DSP_MEASUREMENT_TYPES     
    } DSP_MEASUREMENT_TYPE ; 

/* Mainly for parsing limitations */
typedef enum 
    {
    RFP_NO_RESBW_LIMITS  = 0,
    RFP_ONLY_FFT_OR_FVM     ,
    RFP_ONLY_FFT            ,
    NUM_RFP_RESBW_LIMITS
    } RFP_RESBW_LIMITS;


/* The type of bandpass filter to set the measure hardware to */
typedef enum 
    {
    RFP_16K_FILT = 0,
    RFP_32K_FILT, 
    RFP_64K_FILT, 
    RFP_128K_FILT, 
    RFP_NUM_BANDPASS_FILTERS    
    } BANDPASS_FILTER ; 
  
/* This describes source or measure options */
typedef enum 
    { 
    RFP_SOURCE = 0, 
    RFP_MEASURE, 
    RFP_SRC_AND_MEAS, 
    RFP_NUM_CONNECT_TYPES     
    } RFP_CONNECT_TYPE ; 

/* This describes settings for functionality requiring degrees or radians */
typedef enum 
    { 
    RFP_DEGREE = 0, 
    RFP_RAD , 
    RFP_NUM_ANGLE_UNITS      
    } RFP_ANGLE_UNITS ;

typedef enum 
    {
    RFP_RATIO_LINEAR    = 0,
    RFP_RATIO_PCT          ,
    RFP_RATIO_DB           ,
    NUM_RFP_RATIO_UNITS    
    } RFP_RATIO_UNITS;

typedef enum 
    {
    RFP_ALL_CHANS  = 0,
    RFP_CHANS_SENT    ,
    NUM_RFP_CHAN_FLAGS
    } RFP_CHAN_FLAG;

/* This describes which calfactors are to be used */
/* If this is changed, change the status display as well */
typedef enum 
    { 
    RFP_NOMINAL   = 0,
    RFP_FLASH        , 
    RFP_NUM_CALFACTOR_SOURCES,     
    RFP_NULL_CAL          /* This should be treated separately 
                           * since it does not do a lookup */
    } RFP_CALFACTOR_SOURCE ;

/* This describes possible settings one may use with a connect rfp source stmt */
typedef enum 
    { 
    SRC_RF = 0, 
    SRC_AUX, 
    SRC_TWOTONE, 
    RFP_NUM_CONN_SRC_OPTIONS     
    } RFP_CONN_SRC_OPTIONS ; 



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




typedef enum 
    {
    RFP_SRC_RF_CALPATH = 0,
    RFP_SRC_AUX_CALPATH,
    RFP_MEAS_RF_CALPATH,
    RFP_MEAS_IF_CALPATH,
    RFP_MEAS_FULL_CALPATH,
    NUM_RFP_CAL_PATH_TYPES
    } RFP_CAL_PATH_TYPE;



typedef enum 
    {
    RFP_ONLY,
    RFP_GEN,
    RFP_ALL
    } RFP_RESET_TYPE;



/* This is the definition of a local variable*/
struct RFP_LOCAL_VAR
    {
    struct RFP_LOCAL_VAR *next;
    BOOL                 var_is_busy;
    LWORD                meas_samp;
    RESBW_MODE           resbw;
    FLOAT                meas_data[RFP_RESULT_BUFFER_SIZE];  /*volts*/
    };


/* Init macro for local variable pointer */
#define LOCAL_VAR_CLEAR(x) { (x)->next        = NULL         ; \
                             (x)->var_is_busy = NO           ; \
                             (x)->meas_samp   = 0            ; \
                             (x)->resbw       = RFP_RESBW_28 ; }
                            

typedef enum 
 {
    RFP_LOCAL_DEFAULT = 0,
    RFP_LOCAL_FLOAT_TYPE,
    RFP_LOCAL_DOUBLE_TYPE,
    RFP_LOCAL_ARRAY,
    RFP_LOCAL_ARRAY_2,
    RFP_LOCAL_ARRAY_2x2x2 
    }  RFP_AP_LOCAL_DATA_TYPES;


typedef struct
    {
    INT           gen_type  ;  /* generator type ( aux, lo ... )  */
    RF_GEN_MODEL  gen_model ;  /* What model?  ( smhu, sme, ... ) */
    RFP_GPIB_CHAN gpib      ;  /* The gpib bus this generator is on */
    RFP_MODULATION_TYPES   mod_type  ;  /* modulation type (off,am_int ... )  */    
    RFP_MODULATION_INPUTS   mod_input  ;  /* modulation input (no_mod, iq_chan_1 ... )  */
    RFP_MODULATION_POWER_INPUTS   mod_power  ;  /* modulation power ( off,dac  ... )  */
    AM_EXT_MODULATION_TYPE am_coup;  /* Ac or Dc coupling for am external */
    INT    gpib_addr        ;  /* GPIB device ID on this channel */
    LWORD  serial_no        ;  /* What serial number */
    DOUBLE af_freq          ;  /* af_frequency for modulation */
    FLOAT  depth            ;  /* depth percentage for modulation  */
    DOUBLE freq             ;  /* The frequency of the gen */
    DOUBLE port_freq        ;  /* The frequency of the gen at the port */
    FLOAT  phase_rad        ;  /* generator phase relative to reference */
    FLOAT  out_level        ;  /* dbm output of the gen    */
    FLOAT  calgain          ;  /* Calfactor used to determine output */
    FLOAT  port_io_level    ;  /* dbm input/output(meas/src) at the port   */
    FLOAT  max_level        ;  /* ??? */
    FLOAT  min_level        ;  /* ??? */
    WORD   atten_path       ;  /* The number path being used  */
    BOOL   att_path_locked  ;  /* If the attenuation path is locked */
    BOOL   is_valid         ;  /* If the gen is in the system */
    BOOL   is_gated_on      ;  /* If the path is gated on */
    RFP_RANGE_MODE       range_mode; /* Fast or standard mode */
    RFP_PA_MODES pa_mode    ;  /* PA mode (on/standby) */
    } RFP_GEN_STATUS;


typedef struct
    {
    RFP_CALFACTOR_SOURCE cal_type[NUM_RFP_CALFACTOR_TABS];
    LWORD                     flash_bytes[NUM_RFP_CALFACTOR_TABS];
    LWORD                     ram_bytes[NUM_RFP_CALFACTOR_TABS];
    LWORD                     ram_bytes_nom[NUM_RFP_CALFACTOR_TABS];
    LWORD                     ram_bytes_used_nominal;
    LWORD                     ram_bytes_used;
    LWORD                     flash_bytes_used;
    LWORD                     max_flash_bytes;
    LWORD                     flash_bytes_left;
    RFP_CALFACTOR_TAB    twoport_mode;
    } RFP_CAL_STATUS;

typedef struct
    {
    WORD                  meas_path;    
    RFP_MEASURE_MODE meas_mode;
    RESBW_MODE       resbw;
    LWORD                 samples;
    FLOAT                 calfactor;
    FLOAT                 noise_fig;
    FLOAT                 gain_bw;
    FLOAT                 dut_gain;
    BOOL                  overflow;
    } RFP_MEAS_STATUS;

typedef struct
    {
    RFP_PORT_STATE    state;
    WORD              gen;        
    } RFP_CONN_STATUS;

#define RFP_MAX_REG_NAME_SIZE RF_MAX_REG_NAME_SIZE
typedef struct
    {
    TEXT name[RFP_MAX_REG_NAME_SIZE];
    LWORD val;
    }RFP_REG_STATUS;

#define RFP_MAX_FIFO_REGISTERS 8
#define RFP_MAX_MEAS_IN_REGISTERS RF_MAX_MEAS_IN_REGISTERS
#define RFP_MAX_CLK_REGISTERS     RF_MAX_CLK_REGISTERS

enum RFP_MUX_REGISTER
    {
    RFP_MUX_MODULE_SEL      = 0 ,
    RFP_MUX_RF_MUX_CTL_1        , 
    RFP_MUX_RF_MUX_CTL_2        , 
    RFP_MUX_IF_200KHZ           , 
    RFP_MUX_POWER_AMP           , 
    RFP_MUX_TEMP_CTL            , 
    RFP_MUX_MODULATION_CTL_1    ,  
    RFP_MUX_MODULATION_CTL_2    ,  
    RFP_MUX_MODULATION_CTL_3    ,  
    RFP_MUX_DAC_1_1             , 
    RFP_MUX_DAC_1_2             , 
    RFP_MUX_DAC_2_1             , 
    RFP_MUX_DAC_2_2             ,
    RFP_MAX_MUX_REGISTERS       
    };

typedef struct
    {
    LWORD              th_card_typ[4];
    LWORD              ports[16][2];
    LWORD              src[4][4];
    LWORD              meas[4][2];
    LWORD              temp[4];
    LWORD              mux[RFP_MAX_MUX_REGISTERS];
    RFP_REG_STATUS     fifo[RFP_MAX_FIFO_REGISTERS];
    RFP_REG_STATUS     meas_in[RFP_MAX_MEAS_IN_REGISTERS];
    RFP_REG_STATUS     clk[RFP_MAX_CLK_REGISTERS];
    }RFP_REGISTER_STATUS;

typedef struct
    {
    WORD  tm_2p_src_port;
    FLOAT tm_2p_pre_cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    FLOAT tm_2p_adj_cals[RFP_MAX_TWOPORT_CORR_TERMS][NUM_RFP_COMPLEX_NUM];
    FLOAT tm_user_to_dut[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM];
    FLOAT tm_user_fr_dut[NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM];
    FLOAT tm_user_thru  [NUM_RFP_E_TERMS_04][NUM_RFP_COMPLEX_NUM];
    }  RFP_TM_OBJ_STATUS;

typedef struct
    {
    LWORD               tm_free_mem;
    RFP_TM_OBJ_STATUS   tm_obj_status;
    RFP_CONN_STATUS     port_status[RFP_MAX_PORTS];
    RFP_GEN_STATUS      gen_status[NUM_RF_GEN];
    RFP_GEN_STATUS      clk_status[NUM_CLK_GEN];
    RFP_CAL_STATUS      cal_status;
    RFP_MEAS_STATUS     meas_status;
    BOOL                src_output_status[RFP_MAX_PORTS];
    RFP_REGISTER_STATUS registers;
    WORD                rfp_baselines[RFP_MAX_PORTS];
    } RFP_STATUS;                                          


#endif /* ifdef RFP_H */
