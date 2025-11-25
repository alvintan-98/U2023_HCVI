#ifndef RFMP_H
#define RFMP_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  rfmp.h -- header file for rfmp driver
 *
 * Revision History:
 *
 *  03-02-28    jvf     SPR LTXun25509 - Added Low Jitter Clock PA syntax
 *  00-08-02    dlr     Created from rfp.h (along with rf_common.h)
 *  00-08-15    dlr     Added 5'th RF gen
 */  

/* place globally required definitions here */
/*#include <stdio.h>*/
#include "include/rf_common.h"


/* now, on to all the driver internal stuff */    
#define RFMP_MAX_STATES_PER_HD        RF_MAX_STATES_PER_HD       
                                                                 
#define RFMP_PROC_MEM_16MEG           RF_PROC_MEM_16MEG          
#define RFMP_BYTES_PER_KBYTE          RF_BYTES_PER_KBYTE         
#define RFMP_MAX_OBJ_NAME             RF_MAX_OBJ_NAME            
#define RFMP_ERR_BUF_SZ               RF_ERR_BUF_SZ              
#define RFMP_CAL_HDR_COMMENT_BUF_SZ   RF_CAL_HDR_COMMENT_BUF_SZ  
                                                                 
#define RFMP_HEAD_A                   RF_HEAD_A                  
#define RFMP_HEAD_B                   RF_HEAD_B                  
#define RFMP_NO_HEAD                  RF_NO_HEAD                 

#define RFMP_MAX_DBM_SLACK         10e-4    

/* RFMP SPECIFIC DEBUG FLAGS */
#define RFMP_DBG_CALS        RES_DBG_BIT1    /*  from tm_macros.h */
#define RFMP_DBG_SEQ         RES_DBG_BIT2    /*  from tm_macros.h */
#define RFMP_DBG_STATUS      RES_DBG_BIT3    /*  from tm_macros.h */
#define RFMP_DBG_SHDW_MACROS RES_DBG_BIT4    /*  from tm_macros.h */
#define RFMP_DBG_MALLOC      RES_DBG_BIT5    /*  from tm_macros.h */
#define RFMP_DBG_REGISTER    RES_DBG_BIT6    /*  from tm_macros.h */
#define RFMP_DBG_TIMING      RES_DBG_BIT7    /*  from tm_macros.h */

/*RFMP MODULATION LIMITS */
#define RFMP_MOD_DEPTH_MIN   RF_MOD_DEPTH_MIN 
#define RFMP_MOD_DEPTH_MAX   RF_MOD_DEPTH_MAX 
#define RFMP_MOD_FREQ_MIN    RF_MOD_FREQ_MIN  
#define RFMP_MOD_FREQ_MAX    RF_MOD_FREQ_MAX  

#ifdef DEBUG
extern WORD debug_flag;

#define RFMP_DEBUG_CALS_(a)     if (debug_flag & RFMP_DBG_CALS)        a
#define RFMP_DEBUG_SEQ_(a)      if (debug_flag & RFMP_DBG_SEQ)         a
#define RFMP_DEBUG_STATUS_(a)   if (debug_flag & RFMP_DBG_STATUS)      a
#define RFMP_DEBUG_SHDW_(a)     if (debug_flag & RFMP_DBG_SHDW_MACROS) a
#define RFMP_DEBUG_MALLOC_(a)   if (debug_flag & RFMP_DBG_MALLOC)      a
#define RFMP_DEBUG_REGISTER_(a) if (debug_flag & RFMP_DBG_REGISTER)    a
#define RFMP_DEBUG_TIMING_(a)   if (debug_flag & RFMP_DBG_TIMING)      a
#else
#define RFMP_DEBUG_CALS_(a)      /* a */
#define RFMP_DEBUG_SEQ_(a)       /* a */
#define RFMP_DEBUG_STATUS_(a)    /* a */
#define RFMP_DEBUG_SHDW_(a)      /* a */
#define RFMP_DEBUG_MALLOC_(a)    /* a */
#define RFMP_DEBUG_REGISTER_(a)  /* a */
#define RFMP_DEBUG_TIMING_(a)    /* a */
#endif
                       
/* define the 16 bit, and 32 bit port base addresses */


#define RFMP_CBUS_32BIT_BASE    CBUS_32BIT_BASE

#define RFMP_GPIB_CHAN0_BASE    RF_GPIB_CHAN0_BASE    
#define RFMP_GPIB_CHAN1_BASE    RF_GPIB_CHAN1_BASE    
                                                      
#define RFMP_PM_BASE            RF_PM_BASE            
                                                      
#define RFMP_MEAS_BASE          RF_MEAS_BASE          
#define RFMP_SER_BASE           RF_SER_BASE           
#define RFMP_INP_BASE           RF_INP_BASE           
#define RFMP_TH_BASE            RF_TH_BASE            

#define RFMP_GPIB_CHANS          RF_GPIB_CHANS          
#define RFMP_PM_LINES            RF_PM_LINES    

#define RFMP_MAX_MEASURE_INPUT_DB  RF_MAX_MEASURE_INPUT_DB      
#define RFMP_MAX_IF_FREQ           RF_MAX_IF_FREQ               
#define RFMP_MIN_IF_FREQ           RF_MIN_IF_FREQ               
#define RFMP_MAX_SAMPLES           RF_MAX_SAMPLES               
#define RFMP_MAX_DIVIDER           RF_MAX_DIVIDER               
#define RFMP_MIN_DIVIDER           RF_MIN_DIVIDER               
#define RFMP_MIXER_CUTOVER_FREQ    3.0e+9   /* For 6ghz modules */

/* some DSP routines add up to 2 floats to answers */
#define RFMP_RESULT_BUFFER_SIZE  RFMP_MAX_SAMPLES + 2    

/* List of ports that syntax is acting upon */

#define RFMP_MAX_PORTS           RF_COMMON_MAX_PORTS
#define RFMP_MAX_QUAD_PORTS      34
#define IS_VALID_RFMP_TM_PORT(x)   ( (0 < (x)) && (RFMP_MAX_PORTS      >= (x)) )
#define IS_VALID_RFMP_QUAD_PORT(x) ( (0 < (x)) && (RFMP_MAX_QUAD_PORTS >= (x)) )

#define RFMP_MAX_LOCAL_MEASURE_VARS  RFMP_MAX_QUAD_PORTS + 1
#define RFMP_INTERNAL_LOCAL_VAR   RFMP_MAX_LOCAL_MEASURE_VARS
#define RFMP_QUAD_PORTS_PER_PORT  4
#define PORTS_PER_RFMP_MODULE     PORTS_PER_RF_MODULE 
#define RFMP_MEAS_MOD_PER_HEAD    4
#define RFMP_MAX_DIGITIZER        4

/* Local var stuff */
#define RFMP_LTX_LOCAL_VARS_PER_HD    16  /* Must be at least 16 for 2-port vector */
#define RFMP_MAX_VARS_STRUNG_TOGETHER 16  /* Must be at least 16 for 2-port vector */
#define RFMP_MAX_IO_FLOATS        (RFMP_MAX_SAMPLES * RFMP_MAX_VARS_STRUNG_TOGETHER)
#define RFMP_MAX_IO_BYTES         (RFMP_MAX_IO_FLOATS * sizeof(FLOAT))

/* Oneport/Twoport measure define */
#define RFMP_MAX_ONEPORT_MEASUREMENTS  RF_MAX_ONEPORT_MEASUREMENTS 
#define RFMP_MAX_ONEPORT_CORR_TERMS    RF_MAX_ONEPORT_CORR_TERMS   
#define RFMP_MAX_TWOPORT_MEASUREMENTS  RF_MAX_TWOPORT_MEASUREMENTS 
#define RFMP_MAX_TWOPORT_CORR_TERMS    RF_MAX_TWOPORT_CORR_TERMS   

#define RFMP_MAX_QUAD_SITE_MEASURE 5

/*    This MACRO returns true if val1 and val2 are within
 *    'margin' of each other.  Margin must be positive. 
 */ 
#define RFMP_IS_WITHIN_MARGIN(val1,val2,margin) \
        ( ( ((DOUBLE)(val1) + (DOUBLE)(margin)) >= (DOUBLE)(val2) ) && \
          ( ((DOUBLE)(val1) - (DOUBLE)(margin)) <= (DOUBLE)(val2) ) )


/* We do not need source path for vector calfactors */
#define RFMP_VECTOR_SRCPATH 0


typedef enum
    {
    RFMP_3GHZ_HEAD_CARD     = 0,
    RFMP_6GHZ_HEAD_CARD        ,
    NUM_RFMP_HEAD_CARD_TYPES   
    } RFMP_HEAD_CARD_TYPE;

typedef enum
{
  RFMP_EMPTY_SITE  =0,
  RFMP_QUAD_SITE_1   ,
  RFMP_QUAD_SITE_2   ,
  RFMP_QUAD_SITE_3   ,
  RFMP_QUAD_SITE_4   ,
  RFMP_QUAD_SITE_ALL
} RFMP_SITE_NUMBER;

typedef enum 
    { 
    RFMP_GEN_1  = 0, 
    RFMP_GEN_2     , 
    RFMP_GEN_3     ,
    RFMP_GEN_4     ,  
    RFMP_LOCAL_OSC , 
    NUM_RFMP_GEN   
    } RFMP_GEN_TYPE ; 
/* This defines the connection status of each generator for a given port. */
#define IS_RFMP_MEAS_GEN(x)  ( RFMP_LOCAL_OSC == (x) )
#define IS_RFMP_SRC_GEN(x)   ( ! IS_RFMP_MEAS_GEN((x)) )

typedef enum
    {
    RFMP_CLK_GEN_1     = 0,
    RFMP_CLK_GEN_2        ,
    NUM_RFMP_CLK_GEN
    } RFMP_CLK_GEN_TYPE;

#define RFMP_TOTAL_GEN ((int)NUM_RFMP_CLK_GEN + (int)NUM_RFMP_GEN)

/* We need this enum since there will be more generator paths,
 * since the LO is now split 4 ways
 */
typedef enum 
    { 
    RFMP_GEN_PATH_1       = RFMP_GEN_1, 
    RFMP_GEN_PATH_2       = RFMP_GEN_2, 
    RFMP_GEN_PATH_3       = RFMP_GEN_3,
    RFMP_GEN_PATH_4       = RFMP_GEN_4,  
    RFMP_LOCAL_OSC_PATH_1 , 
    RFMP_LOCAL_OSC_PATH_2 , 
    RFMP_LOCAL_OSC_PATH_3 , 
    RFMP_LOCAL_OSC_PATH_4 , 
    NUM_RFMP_GEN_PATHS   
    } RFMP_GEN_PATH_TYPE ;
#define NUM_LOCAL_OSC_PATHS  (1+(RFMP_LOCAL_OSC_PATH_4 - RFMP_LOCAL_OSC_PATH_1))
#define RFMP_GEN_PATH_TO_GEN_TYPE(x) ( ((x)==RFMP_GEN_PATH_1) ? RFMP_GEN_1 : \
                                     ( ((x)==RFMP_GEN_PATH_2) ? RFMP_GEN_2 : \
                                     ( ((x)==RFMP_GEN_PATH_3) ? RFMP_GEN_3 : \
                                     ( ((x)==RFMP_GEN_PATH_4) ? RFMP_GEN_4 : RFMP_LOCAL_OSC ) ) ) )
#define IS_RFMP_LOCAL_OSC_PATH(x) ( RFMP_LOCAL_OSC == RFMP_GEN_PATH_TO_GEN_TYPE(x) )
        
/* We can do this since the sources are equivalent */
#define RFMP_SRC_GEN_TYPE_TO_PATH(x)  ((RFMP_GEN_PATH_TYPE)(x))

typedef enum 
    {
    RFMP_GEN_NOT_AVAIL =0 ,
    RFMP_GEN_DISCON,
    GEN_RFMP,
    GEN_RFMP_TT,
    RFMP_GEN_AUX,
    RFMP_GEN_AUX_TT,
    RFMP_GEN_LO
    } RFMP_GEN_CONNECT_STS;

/* 3-term oneport error term constants: */
typedef enum 
    {
    RFMP_03_EDF  = 0 ,
    RFMP_03_ERF      ,
    RFMP_03_ESF      ,
    NUM_RFMP_E_TERMS_03
    } RFMP_E_TERMS_03;

/* 8-term twoport error term constants: */
typedef enum 
    {
    RFMP_04_S11  = 0 ,     
    RFMP_04_S12      ,     
    RFMP_04_S21      ,     
    RFMP_04_S22      ,
    NUM_RFMP_E_TERMS_04
    } RFMP_E_TERMS_04;

/* 8-term twoport error term constants: */
typedef enum 
    {
    RFMP_08_01  = 0 ,
    RFMP_08_02      ,
    RFMP_08_03      ,
    RFMP_08_04      ,
    RFMP_08_05      ,
    RFMP_08_06      ,
    RFMP_08_07      ,
    RFMP_08_08      ,
    NUM_RFMP_E_TERMS_08
    } RFMP_E_TERMS_08;

/* 12-term twoport error term constants: */
typedef enum 
    {
    RFMP_12_SF  = 0 ,
    RFMP_12_LF      ,
    RFMP_12_RF      ,
    RFMP_12_TF      ,
    RFMP_12_DF      ,
    RFMP_12_XF      ,
    RFMP_12_LR      ,
    RFMP_12_SR      ,
    RFMP_12_RR      ,
    RFMP_12_TR      ,
    RFMP_12_DR      ,
    RFMP_12_XR      ,
    NUM_RFMP_E_TERMS_12
    } RFMP_E_TERMS_12;

/* 16-term twoport error term constants: */
typedef enum 
    {
    RFMP_16_01 = 0 ,
    RFMP_16_02     ,
    RFMP_16_03     ,
    RFMP_16_04     ,
    RFMP_16_05     ,
    RFMP_16_06     ,
    RFMP_16_07     ,
    RFMP_16_08     ,
    RFMP_16_09     ,
    RFMP_16_10     ,
    RFMP_16_11     ,
    RFMP_16_12     ,
    RFMP_16_13     ,
    RFMP_16_14     ,
    RFMP_16_15     ,
    RFMP_16_16     ,
    NUM_RFMP_E_TERMS_16
    } RFMP_E_TERMS_16;


typedef struct
    {
    WORD length                 ;
    WORD ports[RFMP_MAX_PORTS]  ;
    }RFMP_PORT_LIST;

typedef struct
    {
    WORD length                 ;
    WORD ports[RFMP_MAX_QUAD_PORTS]  ;
    }RFMP_QUAD_PORT_LIST;

typedef struct
    {
    WORD length                 ;
    WORD pins[RFMP_MAX_QUAD_PORTS]  ;
    }RFMP_WR_PIN_LIST;

typedef struct
   {
   LWORD               data_type;     /* The data type passed in */
   RFMP_WR_PIN_LIST    pin_list;      /* The pins passed in if multisite */
   RFMP_QUAD_PORT_LIST quad_ports;    /* The quad ports passed in or figured from pins */
   RFMP_QUAD_PORT_LIST plist_per_qp;  /* The TM ports which track with quad ports      */
   RFMP_PORT_LIST      port_list;     /* The TM ports with no duplication       */
   } RFMP_LAST_CHAN_INFO;
#define RFMP_CLEAR_LAST_CHAN_INFO_PTR(x) \
        { \
        (x)->pin_list.length       = 0;   \
        (x)->pin_list.pins[0]      = 0;   \
        (x)->quad_ports.length     = 0;   \
        (x)->quad_ports.ports[0]   = 0;   \
        (x)->plist_per_qp.length   = 0;    \
        (x)->plist_per_qp.ports[0] = 0;    \
        (x)->port_list.length      = 0;    \
        (x)->port_list.ports[0]    = 0;    \
        }

#define RFMP_IS_SERIAL_MSR(ch_infoptr) (ch_infoptr->quad_ports.length != ch_infoptr->port_list.length)

/*
/////////////////////////////////////////////////////
// Enums used with syntax statements
////////////////////////////////////////////////////
*/
typedef enum 
    {
    RFMP_MODULE_0    = 0,
    RFMP_MODULE_1       ,
    RFMP_MODULE_2       ,
    RFMP_MODULE_3       ,
    NUM_RFMP_MODULES    
    } RFMP_MODULE;

typedef enum 
    {
    RFMP_TONE_1    = 0,
    RFMP_TONE_2       ,
    NUM_RFMP_TONES    
    } RFMP_TONES;
    

typedef enum 
    {
    RFMP_GATE_OFF = 0,
    RFMP_GATE_ON,
    RFMP_GATE_LIST = 0x10,
    NUM_RFMP_GATE_MODES
    } RFMP_GATE_MODES;


typedef enum 
    {
    RFMP_AM_EXT_AC  = 0,
    RFMP_AM_EXT_DC     ,
    RFMP_NUM_AM_EXT_MODULATION_TYPES
    } RFMP_AM_EXT_MODULATION_TYPE;


#define RFMP_SRC_TO_DUT_TWOTONE_INCR  100
typedef enum 
    {
    /*
    ////////////////////////////////////////////////////////////////////////////////
    // Scalar Calfactors
    ////////////////////////////////////////////////////////////////////////////////
    */
    RFMP_SRC_ONETONE         = 0,   /* Source onetone */
    RFMP_SRC_TWOTONE            ,   /* Source twotone */
    RFMP_NOISE_FIGURE_CAL       ,   /* Scalar noise figure calfactor */
    RFMP_GAIN_BANDWIDTH         ,   /* Scalar gain bandwidth */
    RFMP_MEAS_SUB               ,   /* Scalar measure subpath from port to mixer */
    RFMP_IF_SUB                 ,   /* Scalar if subpath from mixer to digitizer/wbif */
    RFMP_SRC_TO_DUT             ,   /* Scalar source to dut calfactor */
    RFMP_DUT_TO_MEAS            ,   /* Scalar dut to measure calfactor */
    RFMP_GEN_LEVEL_CAL          ,   /* Generator level calfactors */
    RFMP_QUAD_PORT_SRC_CAL      ,   /* Quad port source atten paths */
    RFMP_SCALAR_SPARE_1         ,
    RFMP_SCALAR_SPARE_2         ,

    /*
    ////////////////////////////////////////////////////////////////////////////////
    // Vector calfactors
    ////////////////////////////////////////////////////////////////////////////////
    */
    RFMP_ONEPORT_CAL            ,   /* Oneport vector calfactors */
    RFMP_TWOPORT_08_CAL         ,   /* Twoport  8-term correction */
    RFMP_TWOPORT_12_CAL         ,   /* Twoport 12-term correction */
    RFMP_TWOPORT_16_CAL         ,   /* Twoport 16-term correction */
    
    /*
    /////////////////////////////////////////
    // User Vector Calfactors
    /////////////////////////////////////////
    */
    RFMP_USER_ONEPORT           ,   /* Vector oneport user cal */
    RFMP_USER_TWOPORT_TO_DUT    ,   /* Vector twoport src-to-dut cal */
    RFMP_USER_TWOPORT_FR_DUT    ,   /* Vector twoport dut-to-msr cal */
    RFMP_USER_TWOPORT_THRU      ,   /* Vector twoport interconnect cal */

    /*
    ///////////////////////////////////////////////
    // Vector spares
    ///////////////////////////////////////////////
    */
    RFMP_VECTOR_SPARE_1         ,
    RFMP_VECTOR_SPARE_2         ,

    NUM_RFMP_CALFACTOR_TABS     ,
    RFMP_ALL_CALFACTORS         ,   /* Useful for blanket applications */
    RFMP_NO_CALFACTORS          ,   /* Useful for working with the other head */
    FIRST_RFMP_SCALAR_CAL_TAB = RFMP_SRC_ONETONE,
    LAST_RFMP_SCALAR_CAL_TAB  = RFMP_SCALAR_SPARE_2,
    FIRST_RFMP_VECTOR_CAL_TAB = RFMP_ONEPORT_CAL,
    LAST_RFMP_VECTOR_CAL_TAB  = RFMP_VECTOR_SPARE_2
    } RFMP_CALFACTOR_TAB;
#define RFMP_IS_REAL_CALTAB(x)    ( (x) < NUM_RFMP_CALFACTOR_TABS )
#define RFMP_IS_SCALAR_PATH(x)    ( ((x) >= FIRST_RFMP_SCALAR_CAL_TAB) && ((x) <= LAST_RFMP_SCALAR_CAL_TAB) )
#define RFMP_IS_VECTOR_PATH(x)    ( ((x) >= FIRST_RFMP_VECTOR_CAL_TAB) && ((x) <= LAST_RFMP_VECTOR_CAL_TAB) )
#define RFMP_IS_USER_TWOPORT_CALTAB(x)  ( ((x) == RFMP_USER_TWOPORT_TO_DUT) || ((x) == RFMP_USER_TWOPORT_FR_DUT) || ((x) == RFMP_USER_TWOPORT_THRU) )
#define RFMP_IS_USER_VECTOR_CALTAB(x)   ( RFMP_IS_USER_TWOPORT_CALTAB(x) || ((x) == RFMP_USER_ONEPORT) )
#define RFMP_IS_USER_SCALAR_CALTAB(x)   ( ((x) == RFMP_SRC_TO_DUT) || ((x) == RFMP_DUT_TO_MEAS) )
#define RFMP_IS_USER_CALTAB(x)    ( RFMP_IS_USER_VECTOR_CALTAB(x) || RFMP_IS_USER_SCALAR_CALTAB(x) )
#define RFMP_IS_INTERNAL_TWOPORT_PATH(x) ( ((x) == RFMP_TWOPORT_08_CAL) || ((x) == RFMP_TWOPORT_12_CAL) || ((x) == RFMP_TWOPORT_16_CAL) )
#define RFMP_IS_TWOPORT_PATH(x)   ( RFMP_IS_INTERNAL_TWOPORT_PATH(x) || RFMP_IS_USER_TWOPORT_CALTAB(x) )
#define RFMP_USE_QUAD_PORTNUMS(x) ( (x)==RFMP_QUAD_PORT_SRC_CAL )


typedef enum 
    {
    RFMP_REFL_COEFF            = 0,
    RFMP_RETURN_LOSS              ,
    RFMP_STANDING_WAVE_RATIO      
    } RFMP_ONEPORT_VECT_MEAS;

/*This defines if mask is present in "set rfmp ltx_internal_use_only register"*/
typedef enum 
    {
    RFMP_MASK_YES = 0,
    RFMP_MASK_NO,
    RFMP_NUM_SET_REG_MODES   
    } RFMP_SET_REGISTER;

/*This defines which registers in  "set rfmp ltx_internal_use_only register"*/
typedef enum 
    {
    RFMP_RF_MOD0_REGS = 0,
    RFMP_RF_MOD1_REGS,
    RFMP_RF_MOD2_REGS,
    RFMP_RF_MOD3_REGS,
    RFMP_MUX_REGS,
    RFMP_FIFO_REGS,
    RFMP_MEAS_IN_REGS,
    RFMP_PM_CLK_REGS,
    RFMP_NUM_SET_REG_TYPES   
    } RFMP_SET_REGISTER_TYPE;

/*This defines types of arguments for action packet processing*/
typedef enum 
    {
    RFMP_LWORD_TYPE = 0,
    RFMP_FLOAT_TYPE,
    RFMP_DOUBLE_TYPE,
    RFMP_NUM_AP_DATA_TYPES  
    }  RFMP_AP_DATA_TYPES;

/* This defines the type of scalar measurement */
typedef enum 
    { 
    RFMP_LEVEL = 0, 
    RFMP_DBMLEVEL,
    RFMP_WATTLEVEL,
    RFMP_TOTAL_RMS, 
    RFMP_TOTAL_RMS_DBM, 
    RFMP_TOTAL_RMS_WATTS, 
    RFMP_SPECTRUM, 
    RFMP_MAG_SPECTRUM, 
    RFMP_DBM_MAG_SPECTRUM,
    RFMP_WATTS_MAG_SPECTRUM,
    RFMP_REFLECTION_COEFF,
    RFMP_REFLECTION_COEFF_POLAR,
    RFMP_REFLECTION_COEFF_LOGPOLAR,
    RFMP_RETURN_LOSS_CALC,
    RFMP_VSWR,
    RFMP_SCATTER_PARAM,
    RFMP_TRANSMISSION_PARAM,
    RFMP_FREQ_CALC,
    RFMP_NUM_LEVEL_CALCS  
    } RFMP_LEVEL_CALCS ;

typedef enum 
    {
    RFMP_HANNING           = 0,
    RFMP_HAMMING           ,
    RFMP_BLACKMAN          ,
    RFMP_BLACKMAN_3_TERM   ,
    RFMP_BLACKMAN_4_TERM   ,
    RFMP_ROSENFELD         ,
    RFMP_USER_1            ,
    RFMP_USER_2            ,
    RFMP_USER_3            ,
    RFMP_USER_4            ,
    NUM_RFMP_FILTER_WINDOWS,
    RFMP_NO_WINDOWING      
    } RFMP_FILTER_WINDOW;
#define NUM_RFMP_USER_WINDOWS  NUM_RF_USER_WINDOWS
#define RFMP_IS_USER_WINDOW(x) ((RFMP_USER_1==(x)) || (RFMP_USER_2==(x)) || \
                           (RFMP_USER_3==(x)) || (RFMP_USER_4==(x)) )

/* This defines the type of noise measurement */
typedef enum 
    { 
    RFMP_NOISE_FIGURE = 0, 
    RFMP_NOISE_FACTOR    ,
    RFMP_NUM_NOISE_CALCS  
    } RFMP_NOISE_CALCS ; 

/* This defines the noise measurement gain*/
typedef enum 
    { 
    RFMP_GAIN = 0, 
    RFMP_DBGAIN,
    RFMP_NUM_NOISE_GAINS  
    } RFMP_NOISE_GAIN ; 

typedef enum 
    {
    RFMP_REAL_NUM   = 0,
    RFMP_IMAG_NUM      ,
    NUM_RFMP_COMPLEX_NUM
    } RFMP_COMPLEX_NUM;

/* Used wherever either Volts or Dbm can be an option */
/* Note: Do not change the ordering.  For some reason,
 *    RFMP_VOLTS and RFMP_DBM are used as mask bits in
 *    ltx2/rfmp_stmts.c, and must remain 0 and 1
 */
typedef enum 
    { 
    RFMP_VOLTS = 0, 
    RFMP_DBM,
    RFMP_WATTS,
    RFMP_NUM_VOLTS_DBM   
    } RFMP_VOLTS_DBM ;

/* Used to define offsets from freq vals */
typedef enum 
    {
    RFMP_F2_IS_FREQ = 0,
    RFMP_F2_IS_OFFSET, 
    RFMP_NUM_FREQ_OFFSETS   
    } RFMP_FREQ_OFFSET;

/* Distinguishes the channels of the gpib */
typedef enum 
    { 
    RFMP_GPIB_CHAN_0 = 0, 
    RFMP_GPIB_CHAN_1,
    RFMP_MAX_GPIB_CHANS   
    } RFMP_GPIB_CHAN ; 



/* Short tone definitions */
typedef enum 
    {
    RFMP_ONETONE = 0,
    RFMP_TWOTONE,
    NUM_RFMP_TONE_TYPES
    } RFMP_TONE_TYPE;

/* This describes the main programming modes of the generator */
typedef enum 
    {
    RFMP_STANDARD_MODE = 0 ,
    RFMP_FAST_CW_ALC_ON    , 
    RFMP_FAST_CW_ALC_OFF   , 
    RFMP_FAST_CW_IQ_ATT    , 
    RFMP_FAST_IQ_MOD       , 
    RFMP_FAST_WB_AM        ,
    RFMP_NUM_RANGE_MODES
    } RFMP_RANGE_MODE;

/* This describes the rfmp attenuator modes */
typedef enum 
    {
    RFMP_GEN_FIXED_MODE = 0,
    RFMP_GEN_AUTO_MODE,
    RFMP_GEN_ELECTRONIC_MODE,
    RFMP_NUM_GEN_ATTEN_MODES  
    } RFMP_GEN_ATTEN_MODES;


/* Constants for wbif ltx-only syntax */
typedef enum 
    { 
    RFMP_WBIF_OUTPUT = 0, 
    RFMP_ONBOARD_DIGITIZER,
    RFMP_WBIF_NEW_HW,
    RFMP_NUM_WBIF_OUTPUT_OPTS  
    } RFMP_WBIF_OUTPUT_OPTS ; 

typedef enum
    {
    RFMP_LTX_RF_PATH                   = 0,
    RFMP_LTX_AUX_PATH                  ,
    RFMP_LTX_MEAS_SCAL_PATH            ,
    RFMP_LTX_MEAS_INCI_PATH            ,
    RFMP_LTX_MEAS_REFL_PATH            ,
    RFMP_LTX_WBIF_OUTPUT_PORT_PATH     ,
    RFMP_LTX_WBIF_DIGITIZER_PATH       ,
    NUM_RFMP_LTX_ONLY_PATH             
    } RFMP_LTX_ONLY_PATH;


/* Constants for IF ltx-only syntax */
typedef enum 
    { 
    RFMP_IF_TESTHEAD = 0, 
    RFMP_IF_DIGITIZER, 
    RFMP_IF_BYPASS, 
    RFMP_NUM_IF_OUTPUT_OPTS 
    } RFMP_IF_OUTPUT_OPTS ; 


/* Resolution Bandwidth type for measure hw setup and calculation */
typedef enum 
    { 
    RFMP_RESBW_28        = 0 , 
    RFMP_RESBW_112           , 
    RFMP_RESBW_200           , 
    RFMP_RESBW_450           , 
    RFMP_RESBW_1000          , 
    RFMP_RESBW_3125          , 
    RFMP_RMS_4000            , 
    RFMP_RMS_1000            , 
    RFMP_RMS_4000_64K        , 
    RFMP_RMS_1000_64K        ,
    RFMP_RMS_NOISE           ,
    RFMP_RESBW_QUAD_30       ,
    RFMP_RESBW_QUAD_122      ,
    RFMP_RESBW_QUAD_488      ,
    RFMP_RESBW_QUAD_3906     ,
    RFMP_RESBW_USER          ,
    RFMP_RESBW_INTERNAL_1    ,
    RFMP_NUM_RESBW_MODES   
    } RFMP_RESBW_MODE ; 

/* The type of dsp calculation to perform on the data */
typedef enum 
    { 
    RFMP_FFT = 0, 
    RFMP_FSVM, 
    RFMP_RMS , 
    RFMP_NUM_DSP_MEASUREMENT_TYPES     
    } RFMP_DSP_MEASUREMENT_TYPE ; 

/* Mainly for parsing limitations */
typedef enum 
    {
    RFMP_NO_RESBW_LIMITS  = 0,
    RFMP_ONLY_FFT_OR_FVM     ,
    RFMP_ONLY_FFT            ,
    NUM_RFMP_RESBW_LIMITS
    } RFMP_RESBW_LIMITS;


/* The type of bandpass filter to set the measure hardware to */
typedef enum 
    {
    RFMP_16K_FILT = 0,
    RFMP_32K_FILT, 
    RFMP_64K_FILT, 
    RFMP_128K_FILT, 
    RFMP_NUM_BANDPASS_FILTERS    
    } RFMP_BANDPASS_FILTER ; 
  
/* This describes source or measure options */
typedef enum 
    { 
    RFMP_SOURCE = 0, 
    RFMP_MEASURE, 
    RFMP_SRC_AND_MEAS, 
    RFMP_NUM_CONNECT_TYPES     
    } RFMP_CONNECT_TYPE ; 

/* This describes settings for functionality requiring degrees or radians */
typedef enum 
    { 
    RFMP_DEGREE = 0, 
    RFMP_RAD , 
    RFMP_NUM_ANGLE_UNITS      
    } RFMP_ANGLE_UNITS ;

typedef enum 
    {
    RFMP_RATIO_LINEAR    = 0,
    RFMP_RATIO_PCT          ,
    RFMP_RATIO_DB           ,
    NUM_RFMP_RATIO_UNITS    
    } RFMP_RATIO_UNITS;

typedef enum 
    {
    RFMP_ALL_CHANS  = 0,
    RFMP_CHANS_SENT    ,
    NUM_RFMP_CHAN_FLAGS
    } RFMP_CHAN_FLAG;

/* This describes which calfactors are to be used */
/* If this is changed, change the status display as well */
typedef enum 
    { 
    RFMP_NOMINAL   = 0,
    RFMP_FLASH        , 
    RFMP_NUM_CALFACTOR_SOURCES,     
    RFMP_NULL_CAL          /* This should be treated separately 
                           * since it does not do a lookup */
    } RFMP_CALFACTOR_SOURCE ;




typedef enum 
    {
    RFMP_SRC_RF_CALPATH = 0,
    RFMP_SRC_AUX_CALPATH,
    RFMP_MEAS_RF_CALPATH,
    RFMP_MEAS_IF_CALPATH,
    RFMP_MEAS_FULL_CALPATH,
    NUM_RFMP_CAL_PATH_TYPES
    } RFMP_CAL_PATH_TYPE;



typedef enum 
    {
    RFMP_ONLY,
    RFMP_GEN,
    RFMP_ALL
    } RFMP_RESET_TYPE;


typedef struct _rfmp_serial_internal_var_entry
    {
    LWORD qport;
    LWORD data_pts;                     /* The number of data points */
    FLOAT data_buf[RFMP_MAX_SAMPLES];   /* The processed data        */
    LWORD td_pts;                       /* The number of time domain points */
    FLOAT td_volts[RFMP_MAX_SAMPLES];   /* The time domain data      */
    } RFMP_SERIAL_INTERNAL_VAR_ENTRY;

#define RFMP_MAX_SERIAL_INTERNAL_VARS 4
typedef struct _rfmp_serial_internal_var_tbl
    {
    WORD num_entries;
    RFMP_SERIAL_INTERNAL_VAR_ENTRY tbl[RFMP_MAX_SERIAL_INTERNAL_VARS]; 
    } RFMP_SERIAL_INTERNAL_VAR_TBL;


/* This is the definition of a local variable*/
struct RFMP_LOCAL_VAR
    {
    struct RFMP_LOCAL_VAR *next;
    BOOL            var_is_busy;
    LWORD           meas_samp;
    RFMP_RESBW_MODE      resbw;
    FLOAT           meas_data[RFMP_MAX_DIGITIZER][RFMP_RESULT_BUFFER_SIZE];  /*volts*/
    };

    
/* Init macro for local variable pointer */
#define RFMP_LOCAL_VAR_CLEAR(x) { (x)->next        = NULL         ; \
                             (x)->var_is_busy = NO           ; \
                             (x)->meas_samp   = 0            ; \
                             (x)->resbw       = RFMP_RESBW_28 ; }                        

typedef enum 
 {
    RFMP_LOCAL_DEFAULT = 0,
    RFMP_LOCAL_FLOAT_TYPE,
    RFMP_LOCAL_DOUBLE_TYPE,
    RFMP_LOCAL_ARRAY,
    RFMP_LOCAL_ARRAY_2,
    RFMP_LOCAL_ARRAY_2x2x2,
    RFMP_LOCAL_ARR_INDETERM   /* Used for serialized measure only */
    }  RFMP_AP_LOCAL_DATA_TYPES;


#define RFMP_QUAD_SERIAL_LOCAL_VAR (1 << 15)

/* This structure may be different even for the same loaded HW state,
 * so we group it here so we can ignore it when comparing status pages
 * in the SQA suite.
 */
typedef struct
    {
    LWORD               tm_free_mem;
    TEXT                ltx_only_err_buf[RFMP_ERR_BUF_SZ];
    } RFMP_VARIABLE_STATUS;

typedef struct
    {
    INT            gen_type  ;  /* generator type ( aux, lo ... )  */
    RF_GEN_MODEL   gen_model ;  /* What model?  ( smhu, sme, ... ) */
    RFMP_GPIB_CHAN gpib      ;  /* The gpib bus this generator is on */
    RFMP_MODULATION_TYPES   mod_type  ;  /* modulation type (off,am_int ... )  */    
    RFMP_MODULATION_INPUTS   mod_input  ;  /* modulation input (no_mod, iq_chan_1 ... )  */
    RFMP_MODULATION_POWER_INPUTS   mod_power  ;  /* modulation power ( off,dac  ... )  */
    RFMP_AM_EXT_MODULATION_TYPE am_coup;  /* Ac or Dc coupling for am external */
    INT    gpib_addr        ;  /* GPIB device ID on this channel */
    LWORD  serial_no        ;  /* What serial number */
    DOUBLE af_freq          ;  /* af_frequency for modulation */
    FLOAT  depth            ;  /* depth percentage for modulation  */
    DOUBLE freq             ;  /* The frequency of the gen */
    FLOAT  phase_rad        ;  /* The phase relative to reference */
    FLOAT  out_level        ;  /* dbm output of the gen    */
    FLOAT  max_level        ;  /* ??? */
    FLOAT  min_level        ;  /* ??? */
    BOOL   is_valid         ;  /* If the gen is in the system */
    RFMP_RANGE_MODE       range_mode; /* Fast or standard mode */
    RFMP_PA_MODES pa_mode   ;  /* PA mode (on/standby) */
    } RFMP_GEN_STATUS;

typedef struct
    {
    RFMP_GEN_PATH_TYPE   path_type  ;  /* generator type ( aux, lo ... )  */
    DOUBLE port_freq        ;  /* The frequency of the gen at the port */
    FLOAT  calgain          ;  /* Calfactor used to determine output */
    FLOAT  port_io_level    ;  /* dbm input/output(meas/src) at the port   */
    WORD   atten_path       ;  /* The number path being used  */
    BOOL   att_path_locked  ;  /* If the attenuation path is locked */
    BOOL   is_gated_on      ;  /* If the path is gated on */
    } RFMP_EXT_ATT_STATUS;


typedef struct
    {
    RFMP_CALFACTOR_SOURCE cal_type[NUM_RFMP_CALFACTOR_TABS];
    LWORD                     flash_bytes[NUM_RFMP_CALFACTOR_TABS];
    LWORD                     ram_bytes[NUM_RFMP_CALFACTOR_TABS];
    LWORD                     ram_bytes_nom[NUM_RFMP_CALFACTOR_TABS];
    LWORD                     ram_bytes_used_nominal;
    LWORD                     ram_bytes_used;
    LWORD                     flash_bytes_used;
    LWORD                     max_flash_bytes;
    LWORD                     flash_bytes_left;
    RFMP_CALFACTOR_TAB    twoport_mode;
    } RFMP_CAL_STATUS;

typedef struct
    {
    WORD                  meas_path;    
    RFMP_MEASURE_MODE     meas_mode;
    RFMP_RESBW_MODE       resbw;
    LWORD                 samples;
    WORD                  port[RFMP_MAX_DIGITIZER];
    WORD                  digitizer[RFMP_MAX_DIGITIZER];
    FLOAT                 calfactor[RFMP_MAX_DIGITIZER];
    FLOAT                 noise_fig[RFMP_MAX_DIGITIZER];
    FLOAT                 gain_bw[RFMP_MAX_DIGITIZER];
    FLOAT                 dut_gain;
    BOOL                  overflow;
    } RFMP_MEAS_STATUS;

typedef struct
    {
    RFMP_PORT_STATE    state;
    WORD              gen;        
    } RFMP_CONN_STATUS;

/* Used when there are several possible attenuator paths */
typedef enum 
    { 
    RFMP_MODE_CW = 0, 
    RFMP_MODE_LOW_INTERMOD,
    RFMP_NUM_ATTEN_PATH_MODES  
    } RFMP_ATTEN_PATH_MODE;

/* This describes possible settings one may use with a connect rfmp source stmt */
typedef enum 
    { 
    RFMP_SRC_RF = 0, 
    RFMP_SRC_AUX, 
    RFMP_CONN_SRC_TWOTONE, 
    RFMP_NUM_CONN_SRC_OPTIONS     
    } RFMP_CONN_SRC_OPTIONS ;
 
#define RFMP_MAX_REG_NAME_SIZE RF_MAX_REG_NAME_SIZE
typedef struct
    {
    TEXT name[RFMP_MAX_REG_NAME_SIZE];
    LWORD val;
    }RFMP_REG_STATUS;

#define RFMP_MAX_FIFO_REGISTERS 17
#define RFMP_MAX_MEAS_IN_REGISTERS RF_MAX_MEAS_IN_REGISTERS
#define RFMP_MAX_CLK_REGISTERS     RF_MAX_CLK_REGISTERS

enum RFMP_MUX_REGISTER
    {
    RFMP_MUX_MODULE_SEL      = 0 ,
    RFMP_MUX_RF_MUX_CTL_1        , 
    RFMP_MUX_RF_MUX_CTL_2        , 
    RFMP_MUX_IF_200KHZ           , 
    RFMP_MUX_POWER_AMP           , 
    RFMP_MUX_TEMP_CTL            , 
    RFMP_MUX_MODULATION_CTL_1    ,  
    RFMP_MUX_MODULATION_CTL_2    ,  
    RFMP_MUX_MODULATION_CTL_3    ,  
    RFMP_MUX_DAC_1_1             , 
    RFMP_MUX_DAC_1_2             , 
    RFMP_MUX_DAC_2_1             , 
    RFMP_MUX_DAC_2_2             ,
    RFMP_MAX_MUX_REGISTERS       
    };

typedef struct
    {
    LWORD              th_card_typ[RFMP_MEAS_MOD_PER_HEAD];
    LWORD              ports[16][2];
    LWORD              src[RFMP_MEAS_MOD_PER_HEAD][4];
    LWORD              meas[RFMP_MEAS_MOD_PER_HEAD][2];
    LWORD              temp[RFMP_MEAS_MOD_PER_HEAD];
    LWORD              mux[RFMP_MAX_MUX_REGISTERS];
    RFMP_REG_STATUS     fifo[RFMP_MAX_FIFO_REGISTERS];
    RFMP_REG_STATUS     meas_in[RFMP_MAX_MEAS_IN_REGISTERS];
    RFMP_REG_STATUS     clk[RFMP_MAX_CLK_REGISTERS];
    }RFMP_REGISTER_STATUS;

typedef struct
    {
    WORD  tm_2p_src_port;
    FLOAT tm_2p_pre_cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
    FLOAT tm_2p_adj_cals[RFMP_MAX_TWOPORT_CORR_TERMS][NUM_RFMP_COMPLEX_NUM];
    FLOAT tm_user_to_dut[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM];
    FLOAT tm_user_fr_dut[NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM];
    FLOAT tm_user_thru  [NUM_RFMP_E_TERMS_04][NUM_RFMP_COMPLEX_NUM];
    }  RFMP_TM_OBJ_STATUS;

typedef struct  
    {
    RFMP_VARIABLE_STATUS var_status;
    RFMP_TM_OBJ_STATUS   tm_obj_status[RFMP_MAX_DIGITIZER];
    RFMP_CONN_STATUS     port_status[RFMP_MAX_PORTS];
    RFMP_GEN_STATUS      gen_status[NUM_RFMP_GEN];
    RFMP_GEN_STATUS      clk_status[NUM_RFMP_CLK_GEN];
    RFMP_EXT_ATT_STATUS  ext_att_status[NUM_RFMP_GEN_PATHS];
    RFMP_CAL_STATUS      cal_status;
    RFMP_MEAS_STATUS     meas_status;
    BOOL                src_output_status[RFMP_MAX_PORTS];
    RFMP_REGISTER_STATUS registers;
    WORD                rfmp_baselines[RFMP_MAX_QUAD_PORTS];
    BOOL                quad_port_present;
    } RFMP_STATUS;                                          


/*********************************************************/
/*                 RFMP_QUAD PORT section                */
/*********************************************************/
/* Quad port Index (1-34) mapped to TM chans(1-16) */
/*                        Port->   1   2   3   4   5   6   7   8   9  10  11  12  13  14  15  16         */
/*                                17  18  19  20  21  22  23  24  25  26  27  28  29  30  31  32  33  34 */
#define RFMP_QUAD_TO_PORT_MAP    { 7,  1,  3,  4, 12,  5,  8, 11,  4,  3,  9,  8,  7, 12, 13, 11, \
                                   3, 10,  7,  8, 11, 14,  4, 12,  8,  7,  2, 11,  4, 12,  6,  3, 15, 16 }

/*                               Port->  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16  */
#define RFMP_PORT_TO_MEAS_MOD_MAP      { 0, 1, 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3, 2, 3 }

/*                            Meas_mod-> 0  1  2  3 */
#define RFMP_MEAS_MOD_TO_DIGITIZER_MAP { 0, 1, 2, 3 }

typedef enum
    {
    RFMP_QUAD_SET_VOLT_OFFSET     = 0,
    RFMP_QUAD_SET_LINEAR_GAIN        ,
    RFMP_QUAD_SET_DB_GAIN            ,
    NUM_RFMP_QUAD_GAIN_TYPES
    } RFMP_QUAD_GAIN_TYPE;

typedef enum
    {
    RFMP_QUAD_SET_SRC        = 0,
    RFMP_QUAD_SET_MSR           ,
    RFMP_QUAD_SET_RESET         ,
    RFMP_QUAD_SET_OFFSET        ,
    NUM_RFMP_QUAD_SET_TYPES
    } RFMP_QUAD_SET_TYPE;

typedef enum
    {
    RFMP_QUAD_IDLE_SRC       = 0,
    RFMP_QUAD_INTERNAL_SRC      ,
    RFMP_QUAD_EXTERNAL_SRC      ,
    NUM_RFMP_QUAD_SRC_TYPES
    } RFMP_QUAD_SRC_TYPE;

/*                                mod1   mod2    mod3    mod4    mod5    mod6  */
#define RFMP_QUAD_MODULE_ADDRS {0x0400, 0x0200, 0x0600, 0x0100, 0x0500, 0x0300}

typedef enum
    {
    RFMP_QUAD_DAC_1    = 0,
    RFMP_QUAD_DAC_2       ,
    RFMP_QUAD_DAC_3       ,
    RFMP_QUAD_DAC_4       ,
    NUM_RFMP_QUAD_DACS
    } RFMP_QUAD_DAC;

/* This uses a linear distribution for lack of anything better. Note that the
 * attenuation increases with voltage.  The frequency was not noted.
 *  Offset Volts        dBm
 *  ============        ===
 *  0                   -17.93
 *  0.1                 -18.56
 *  0.25                -19.14
 *  0.5                 -19.64
 *  1                   -20.05
 *  2                   -20.34
 *  3                   -20.45
 *  4                   -20.50
 *  5                   -20.55
 */
/* This enum defines unique 'paths' for the quad port cals */
typedef enum
    {
    RFMP_QUAD_DAC_0_00_VOLT   = 0,
    RFMP_QUAD_DAC_0_05_VOLT      ,
    RFMP_QUAD_DAC_0_10_VOLT      ,
    RFMP_QUAD_DAC_0_20_VOLT      ,
    RFMP_QUAD_DAC_0_30_VOLT      ,
    RFMP_QUAD_DAC_0_40_VOLT      ,
    RFMP_QUAD_DAC_0_50_VOLT      ,
    RFMP_QUAD_DAC_0_70_VOLT      , 
    RFMP_QUAD_DAC_1_00_VOLT      ,
    RFMP_QUAD_DAC_2_00_VOLT      ,
    RFMP_QUAD_DAC_5_00_VOLT      ,
    NUM_RFMP_QUAD_DAC_VOLTS
    } RFMP_QUAD_DAC_VOLT_PATH;

#define RFMP_QUAD_PATH_TO_VOLT_TAB { 0, .05, .1, .2, .3, .4, .5, .7, 1.0, 2.0, 5.0 }
#define RFMP_QUAD_PATH_TO_VOLT_50_PCT   0.4    /*init value*/

/*                          dac1     dac2    dac3     dac4 */
#define RFMP_QUAD_DAC_BITS {0x0000, 0x0040, 0x0080, 0x00c0}
#define RFMP_QUAD_SITE_TO_DAC(site) ((RFMP_QUAD_DAC)(site - 1))
                                     
/* This is the setting mode of the dac */
#define RFMP_QUAD_DAC_MOD  0x0020


#define DAC_VOLTAGE_STEP(min,max)         (((max)-(min))/((FLOAT)((1 << 12) - 1)))
#define DAC_VOLTS_TO_DAC_WORD(v,min,max)  (0x0fff & ((WORD)((v)/DAC_VOLTAGE_STEP((min),(max)))))
#define DAC_WORD_TO_DAC_VOLTS(w,min,max)  (DAC_VOLTAGE_STEP((min),(max)) * (FLOAT)((w)&0x0fff))

#define RFMP_QUAD_DAC_MIN_VOLTS     0
#define RFMP_QUAD_DAC_MAX_VOLTS     5
#define RFMP_QUAD_DAC_INIT_VOLTS    RFMP_QUAD_PATH_TO_VOLT_50_PCT
#define RFMP_QUAD_DAC_INIT_WORD    (DAC_VOLTS_TO_DAC_WORD(RFMP_QUAD_DAC_INIT_VOLTS,RFMP_QUAD_DAC_MIN_VOLTS,RFMP_QUAD_DAC_MAX_VOLTS))

#define RFMP_QUAD_BASE_ADDR   0x4000
#define RFMP_QUAD_PARALLEL    0x0800
#define RFMP_QUAD_SERIAL      0x0000

#define RFMP_QUAD_PORT_MAX_STATES  RFMP_MAX_STATES_PER_HD
#define RFMP_QUAD_PORT_MAX_SITES 4
#define NUM_RFMP_QUAD_MODULES 6


#define RFMP_QUAD_STATE_IN_RANGE(x)  ((0!=(x))&&(RFMP_QUAD_PORT_MAX_STATES>=(x)))
#define RFMP_QUAD_PORT_IN_RANGE(x)   ((0!=(x))&&(RFMP_MAX_QUAD_PORTS>=(x)))
#define RFMP_QUAD_SITE_IN_RANGE(x)   ((0!=(x))&&(RFMP_QUAD_PORT_MAX_SITES>=(x)))
#define RFMP_QUAD_MODULE_IN_RANGE(x) ((0!=(x))&&(NUM_RFMP_QUAD_MODULES>=(x)))

typedef struct
    {
    FLOAT dac_db_offset[NUM_RFMP_QUAD_DACS];
    WORD  dac_data[NUM_RFMP_QUAD_DACS];
    BYTE  switch_state;
    } RFMP_QUAD_PORT_MOD_ST;
/* keep in offsets in mid-range 0-5V */
#define NULL_RFMP_QUAD_PORT_MOD_ST {{0,0,0,0},\
                                    {RFMP_QUAD_DAC_INIT_WORD,\
                                     RFMP_QUAD_DAC_INIT_WORD,\
                                     RFMP_QUAD_DAC_INIT_WORD,\
                                     RFMP_QUAD_DAC_INIT_WORD},\
                                    (BYTE)RFMP_QUAD_PORT_RESET_HW}

/* The same as the state, only 8-byte aligned */
typedef struct
    {
    LWORD switch_state;
    LWORD pad;
    FLOAT dac_db_offset[NUM_RFMP_QUAD_DACS];
    FLOAT dac_offset[NUM_RFMP_QUAD_DACS];
    WORD  dac_data[NUM_RFMP_QUAD_DACS];
    } RFMP_QUAD_PORT_MOD_STS;

typedef struct
    {
    RFMP_QUAD_PORT_MOD_ST mod_state[NUM_RFMP_QUAD_MODULES];
    } RFMP_QUAD_PORT_STATE;
    
typedef struct
    {
    RFMP_QUAD_PORT_MOD_STS mod_state[NUM_RFMP_QUAD_MODULES];
    } RFMP_QUAD_PORT_STATUS;

typedef struct
    {
    LWORD size;
    LWORD pad;  /** Warning: In the SUN environment, The RFMP_QUAD_PORT_BOARD_STATUS struct
                 **          needs to be 8-byte aligned so we will explicitly add pad
                 **          bytes after the size field to align this correctly and
                 **          make the software compatible with 68K environment.
                 **/
    RFMP_QUAD_PORT_STATUS rfmp_quad_port_status;
    } RFMP_QUAD_PORT_STS_BUF;

#define RFMP_QUAD_PORT_DEFAULT_STATE    {{\
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        NULL_RFMP_QUAD_PORT_MOD_ST, \
                                        }}

#endif /* ifdef RFMP_H */




