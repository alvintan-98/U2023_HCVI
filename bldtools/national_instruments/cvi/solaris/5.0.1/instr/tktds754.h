/****************************************************************************
 *                       TKTDS754 4-CH Digitizing Oscilloscope                           
 *---------------------------------------------------------------------------
 *   Copyright (c) National Instruments 1998.  All Rights Reserved.         
 *---------------------------------------------------------------------------
 *                                                                          
 * Title:    tktds754.h                                        
 * Purpose:  TKTDS754 4-CH Digitizing Oscilloscope                                       
 *           instrument driver declarations.                                
 *                                                                          
 ****************************************************************************/

#ifndef __TKTDS754_HEADER
#define __TKTDS754_HEADER

#include <ivi.h>
#include <iviscope.h>

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/****************************************************************************
 *----------------- Instrument Driver Revision Information -----------------*
 ****************************************************************************/
#define TKTDS754_MAJOR_VERSION         1     /* Instrument driver major version */
#define TKTDS754_MINOR_VERSION        10     /* Instrument driver minor version */

/**************************************************************************** 
 *------------------------------ Useful Macros -----------------------------* 
 ****************************************************************************/
 
    /* Defined values for maxTime parameter to the waveform acquisition functions */
#define TKTDS754_VAL_MAX_TIME_INFINITE         IVISCOPE_VAL_MAX_TIME_INFINITE
#define TKTDS754_VAL_MAX_TIME_NONE             IVISCOPE_VAL_MAX_TIME_NONE

    /* Defined values for the status parameter of the TKTDS754_Acquisition_Status function */
#define TKTDS754_VAL_ACQ_COMPLETE              IVISCOPE_VAL_ACQ_COMPLETE       
#define TKTDS754_VAL_ACQ_IN_PROGRESS           IVISCOPE_VAL_ACQ_IN_PROGRESS    
#define TKTDS754_VAL_ACQ_STATUS_UNKNOWN        IVISCOPE_VAL_ACQ_STATUS_UNKNOWN

    /* Define Channel Names */
#define TKTDS754_VAL_CH_1                      "CH1"
#define TKTDS754_VAL_CH_2                      "CH2"
#define TKTDS754_VAL_CH_3                      "CH3"
#define TKTDS754_VAL_CH_4                      "CH4"
#define TKTDS754_VAL_MATH_1                    "MATH1"
#define TKTDS754_VAL_MATH_2                    "MATH2"
#define TKTDS754_VAL_MATH_3                    "MATH3"
#define TKTDS754_VAL_REF_1                     "REF1"
#define TKTDS754_VAL_REF_2                     "REF2"
#define TKTDS754_VAL_REF_3                     "REF3"
#define TKTDS754_VAL_REF_4                     "REF4"

/**************************************************************************** 
 *---------------------------- Attribute Defines ---------------------------* 
 ****************************************************************************/

    /*- IVI Inherent Instrument Attributes ---------------------------------*/    

        /* User Options */
#define TKTDS754_ATTR_RANGE_CHECK                   IVI_ATTR_RANGE_CHECK                    /* ViBoolean                        */
#define TKTDS754_ATTR_QUERY_INSTR_STATUS            IVI_ATTR_QUERY_INSTR_STATUS             /* ViBoolean                        */
#define TKTDS754_ATTR_CACHE                         IVI_ATTR_CACHE                          /* ViBoolean                        */
#define TKTDS754_ATTR_SIMULATE                      IVI_ATTR_SIMULATE                       /* ViBoolean                        */
#define TKTDS754_ATTR_RECORD_COERCIONS              IVI_ATTR_RECORD_COERCIONS               /* ViBoolean                        */

        /* Instrument Capabilities */
#define TKTDS754_ATTR_NUM_CHANNELS                  IVI_ATTR_NUM_CHANNELS                   /* ViInt32,   read-only             */
#define TKTDS754_ATTR_SPECIFIC_PREFIX               IVI_ATTR_SPECIFIC_PREFIX                /* ViString,  read-only             */

        /* Version Info */
#define TKTDS754_ATTR_DRIVER_MAJOR_VERSION          IVI_ATTR_DRIVER_MAJOR_VERSION           /* ViInt32,   read-only             */
#define TKTDS754_ATTR_DRIVER_MINOR_VERSION          IVI_ATTR_DRIVER_MINOR_VERSION           /* ViInt32,   read-only             */
#define TKTDS754_ATTR_DRIVER_REVISION               IVI_ATTR_DRIVER_REVISION                /* ViString,  read-only             */
#define TKTDS754_ATTR_ENGINE_MAJOR_VERSION          IVI_ATTR_ENGINE_MAJOR_VERSION           /* ViInt32,   read-only             */
#define TKTDS754_ATTR_ENGINE_MINOR_VERSION          IVI_ATTR_ENGINE_MINOR_VERSION           /* ViInt32,   read-only             */
#define TKTDS754_ATTR_ENGINE_REVISION               IVI_ATTR_ENGINE_REVISION                /* ViString,  read-only             */

        /* Error Info */
#define TKTDS754_ATTR_PRIMARY_ERROR                 IVI_ATTR_PRIMARY_ERROR                  /* ViInt32                          */
#define TKTDS754_ATTR_SECONDARY_ERROR               IVI_ATTR_SECONDARY_ERROR                /* ViInt32                          */
#define TKTDS754_ATTR_ERROR_ELABORATION             IVI_ATTR_ERROR_ELABORATION              /* ViString                         */

        /* Advanced Session I/O */
#define TKTDS754_ATTR_VISA_RM_SESSION               IVI_ATTR_VISA_RM_SESSION                /* ViSession, read-only             */
#define TKTDS754_ATTR_IO_SESSION                    IVI_ATTR_IO_SESSION                     /* ViSession, read-only             */
#define TKTDS754_ATTR_DEFER_UPDATE                  IVI_ATTR_DEFER_UPDATE                   /* ViBoolean                        */
#define TKTDS754_ATTR_RETURN_DEFERRED_VALUES        IVI_ATTR_RETURN_DEFERRED_VALUES         /* ViBoolean                        */
    
    /*- Vertical Sub-system ------------------------------------------------*/                    
    
#define TKTDS754_ATTR_CHANNEL_ENABLED               IVISCOPE_ATTR_CHANNEL_ENABLED           /* ViBoolean, multi-channel         */
#define TKTDS754_ATTR_PROBE_ATTENUATION             IVISCOPE_ATTR_PROBE_ATTENUATION         /* ViReal64,  multi-channel         */
#define TKTDS754_ATTR_PROBE_SENSE_VALUE             IVISCOPE_ATTR_PROBE_SENSE_VALUE         /* ViReal64,  multi-channel         */
#define TKTDS754_ATTR_VERTICAL_RANGE                IVISCOPE_ATTR_VERTICAL_RANGE            /* ViReal64,  multi-channel, volts  */
#define TKTDS754_ATTR_VERTICAL_OFFSET               IVISCOPE_ATTR_VERTICAL_OFFSET           /* ViReal64,  multi-channel, volts  */
#define TKTDS754_ATTR_VERTICAL_COUPLING             IVISCOPE_ATTR_VERTICAL_COUPLING         /* ViInt32,   multi-channel         */
#define TKTDS754_ATTR_BANDWIDTH                     IVISCOPE_ATTR_BANDWIDTH                 /* ViReal64,  multi-Channel, hertz  */
#define TKTDS754_ATTR_INPUT_IMPEDANCE               IVISCOPE_ATTR_INPUT_IMPEDANCE           /* ViReal64,  multi-channel, ohms   */
#define TKTDS754_ATTR_EXTERNAL_ATTENUATION          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 2L)    /* ViReal64,  multi-channel         */
                                                                              
    /*- Horizontal Sub-system ----------------------------------------------*/
    
#define TKTDS754_ATTR_HORZ_TIME_PER_RECORD          IVISCOPE_ATTR_HORZ_TIME_PER_RECORD      /* ViReal64                         */
#define TKTDS754_ATTR_HORZ_MIN_NUM_PTS              IVISCOPE_ATTR_HORZ_MIN_NUM_PTS          /* ViInt32                          */
#define TKTDS754_ATTR_HORZ_RECORD_LENGTH            IVISCOPE_ATTR_HORZ_RECORD_LENGTH        /* ViInt32,   read-only             */
#define TKTDS754_ATTR_HORZ_RECORD_REF_POSITION      IVISCOPE_ATTR_HORZ_RECORD_REF_POSITION  /* ViReal64,  percentage of record length  */
#define TKTDS754_ATTR_HORZ_SAMPLE_RATE              IVISCOPE_ATTR_HORZ_SAMPLE_RATE          /* ViReal64,  read-only             */
#define TKTDS754_ATTR_FASTFRAME_MODE                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 3L)    /* ViBoolean                        */ 
#define TKTDS754_ATTR_FASTFRAME_LENGTH              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 4L)    /* ViInt32                          */ 
#define TKTDS754_ATTR_FASTFRAME_COUNT               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 5L)    /* ViInt32                          */ 
#define TKTDS754_ATTR_EXT_ACQUISITION_MODE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 6L)    /* ViBoolean                        */
                                                                                                                                       
    /*- Trigger Sub-system -------------------------------------------------*/
    
#define TKTDS754_ATTR_TRIGGER_TYPE                  IVISCOPE_ATTR_TRIGGER_TYPE              /* ViInt32                          */
#define TKTDS754_ATTR_TRIGGER_SOURCE                IVISCOPE_ATTR_TRIGGER_SOURCE            /* ViString                         */
#define TKTDS754_ATTR_TRIGGER_LEVEL                 IVISCOPE_ATTR_TRIGGER_LEVEL             /* ViReal64,  volts                 */
#define TKTDS754_ATTR_TRIGGER_DELAY_TIME            IVISCOPE_ATTR_TRIGGER_DELAY_TIME        /* ViReal64,  seconds               */
#define TKTDS754_ATTR_TRIGGER_HOLDOFF               IVISCOPE_ATTR_TRIGGER_HOLDOFF           /* ViReal64,  seconds               */
#define TKTDS754_ATTR_TRIGGER_MODIFIER              IVISCOPE_ATTR_TRIGGER_MODIFIER          /* ViInt32                          */
                                                                                                                                           
        /* Edge Trigger */
#define TKTDS754_ATTR_TRIGGER_COUPLING              IVISCOPE_ATTR_TRIGGER_COUPLING          /* ViInt32                          */
#define TKTDS754_ATTR_TRIGGER_SLOPE                 IVISCOPE_ATTR_TRIGGER_SLOPE             /* ViInt32                          */
                                                                                                                                            
        /* TV Trigger */
#define TKTDS754_ATTR_TV_TRIGGER_SIGNAL_TYPE        IVISCOPE_ATTR_TV_TRIGGER_SIGNAL_TYPE    /* ViInt32                          */
#define TKTDS754_ATTR_TV_TRIGGER_FIELD              IVISCOPE_ATTR_TV_TRIGGER_FIELD          /* ViInt32                          */
#define TKTDS754_ATTR_TV_TRIGGER_LINE               IVISCOPE_ATTR_TV_TRIGGER_LINE           /* ViInt32                          */
#define TKTDS754_ATTR_TV_TRIGGER_POLARITY           IVISCOPE_ATTR_TV_TRIGGER_POLARITY       /* ViInt32                          */
#define TKTDS754_ATTR_HDTV_FORMAT                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 7L)    /* ViInt32                          */ 

        /* Flexible-Video TV Triggering */
#define TKTDS754_ATTR_FLEX_VIDEO_FIELD_RATE         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 106L)  /* ViReal64,  hertz                 */ 
#define TKTDS754_ATTR_FLEX_VIDEO_FIELDS             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 107L)  /* ViInt32                          */ 
#define TKTDS754_ATTR_FLEX_VIDEO_LINES              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 108L)  /* ViInt32                          */ 
#define TKTDS754_ATTR_FLEX_VIDEO_NEG_SYNC_WIDTH     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 109L)  /* ViReal64,  seconds               */
#define TKTDS754_ATTR_FLEX_VIDEO_V1_STOP_TIME       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 110L)  /* ViReal64,  seconds               */
#define TKTDS754_ATTR_FLEX_VIDEO_V2_STOP_TIME       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 111L)  /* ViReal64,  seconds               */
#define TKTDS754_ATTR_FLEX_VIDEO_V1_START_TIME      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 112L)  /* ViReal64,  seconds               */
#define TKTDS754_ATTR_FLEX_VIDEO_V2_START_TIME      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 113L)  /* ViReal64,  seconds               */
    
        /* Runt Trigger */
#define TKTDS754_ATTR_RUNT_HIGH_THRESHOLD           IVISCOPE_ATTR_RUNT_HIGH_THRESHOLD       /* ViReal64,  volts                 */
#define TKTDS754_ATTR_RUNT_LOW_THRESHOLD            IVISCOPE_ATTR_RUNT_LOW_THRESHOLD        /* ViReal64,  volts                 */
#define TKTDS754_ATTR_RUNT_POLARITY                 IVISCOPE_ATTR_RUNT_POLARITY             /* ViInt32                          */
#define TKTDS754_ATTR_RUNT_WHEN                     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 8L)    /* ViInt32                          */
#define TKTDS754_ATTR_RUNT_WIDTH                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 9L)    /* ViReal64                         */

        /* Glitch Trigger */
#define TKTDS754_ATTR_GLITCH_WIDTH                  IVISCOPE_ATTR_GLITCH_WIDTH              /* ViReal64,  seconds               */
#define TKTDS754_ATTR_GLITCH_POLARITY               IVISCOPE_ATTR_GLITCH_POLARITY           /* ViInt32                          */
#define TKTDS754_ATTR_GLITCH_ACCEPT                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 10L)   /* ViBoolean                        */

        /* Width Trigger */
#define TKTDS754_ATTR_WIDTH_CONDITION               IVISCOPE_ATTR_WIDTH_CONDITION           /* ViInt32                          */
#define TKTDS754_ATTR_WIDTH_HIGH_THRESHOLD          IVISCOPE_ATTR_WIDTH_HIGH_THRESHOLD      /* ViReal64,  seconds               */
#define TKTDS754_ATTR_WIDTH_LOW_THRESHOLD           IVISCOPE_ATTR_WIDTH_LOW_THRESHOLD       /* ViReal64,  seconds               */
#define TKTDS754_ATTR_WIDTH_POLARITY                IVISCOPE_ATTR_WIDTH_POLARITY            /* ViInt32                          */      

        /* Delay Trigger */
/* #define TKTDS754_ATTR_TRIGGER_DELAY_TIME          DEFINED ABOVE */
#define TKTDS754_ATTR_DELAY_TRIGGER_MODE            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 11L)   /* ViInt32                          */
#define TKTDS754_ATTR_DELAY_TRIGGER_EVENTS          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 12L)   /* ViInt32                          */
#define TKTDS754_ATTR_DELAY_TRIGGER_SOURCE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 13L)   /* ViString                         */
#define TKTDS754_ATTR_DELAY_TRIGGER_COUPLING        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 14L)   /* ViInt32                          */
#define TKTDS754_ATTR_DELAY_TRIGGER_SLOPE           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 15L)   /* ViInt32                          */
#define TKTDS754_ATTR_DELAY_TRIGGER_LEVEL           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 16L)   /* ViReal64                         */

        /* Slew Rate Trigger */
#define TKTDS754_ATTR_SLEW_POLARITY                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 17L)   /* ViInt32                          */
#define TKTDS754_ATTR_SLEW_WHEN                     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 18L)   /* ViInt32                          */
#define TKTDS754_ATTR_SLEW_DELTA_TIME               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 19L)   /* ViReal64,  seconds               */
#define TKTDS754_ATTR_SLEW_HIGH_THRESHOLD           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 20L)   /* ViReal64,  volts                 */
#define TKTDS754_ATTR_SLEW_LOW_THRESHOLD            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 21L)   /* ViReal64,  volts                 */
                                                                                
        /* Timeout Trigger */
#define TKTDS754_ATTR_TIMEOUT_POLARITY              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 22L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_TIMEOUT_TIME                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 23L)   /* ViReal64,  seconds               */

        /* Pattern Trigger */
#define TKTDS754_ATTR_PATTERN_LEVEL                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 24L)   /* ViInt32,   multi-channel         */
#define TKTDS754_ATTR_PATTERN_THRESHOLD             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 25L)   /* ViReal64,  multi-channel         */
#define TKTDS754_ATTR_PATTERN_FUNCTION              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 26L)   /* ViInt32                          */
#define TKTDS754_ATTR_PATTERN_WHEN                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 27L)   /* ViInt32                          */
#define TKTDS754_ATTR_PATTERN_MINTIME               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 28L)   /* ViReal64                         */
#define TKTDS754_ATTR_PATTERN_MAXTIME               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 29L)   /* ViReal64                         */

        /* State Trigger */
#define TKTDS754_ATTR_STATE_LEVEL                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 30L)   /* ViInt32,   multi-channel         */
#define TKTDS754_ATTR_STATE_THRESHOLD               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 31L)   /* ViReal64,  multi-channel         */
#define TKTDS754_ATTR_STATE_FUNCTION                (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 32L)   /* ViInt32                          */
#define TKTDS754_ATTR_STATE_CLOCK_SOURCE            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 33L)   /* ViString                         */
#define TKTDS754_ATTR_STATE_CLOCK_EDGE              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 34L)   /* ViInt32                          */
#define TKTDS754_ATTR_STATE_CLOCK_THRESHOLD         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 35L)   /* ViReal64                         */
#define TKTDS754_ATTR_STATE_WHEN                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 36L)   /* ViInt32                          */

        /* Setup and Hold Trigger */
#define TKTDS754_ATTR_SETUP_HOLD_SETUPTIME          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 37L)   /* ViReal64,  seconds               */
#define TKTDS754_ATTR_SETUP_HOLD_HOLDTIME           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 38L)   /* ViReal64,  seconds               */
#define TKTDS754_ATTR_SETUP_HOLD_DATA_SOURCE        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 39L)   /* ViString                         */
#define TKTDS754_ATTR_SETUP_HOLD_DATA_THRESHOLD     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 40L)   /* ViReal64,  volts                 */
#define TKTDS754_ATTR_SETUP_HOLD_CLOCK_SOURCE       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 41L)   /* ViString                         */
#define TKTDS754_ATTR_SETUP_HOLD_CLOCK_EDGE         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 42L)   /* ViInt32                          */
#define TKTDS754_ATTR_SETUP_HOLD_CLOCK_THRESHOLD    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 43L)   /* ViReal64,   volts                */
                                                                                
        /* Comm Trigger */
#define TKTDS754_ATTR_COMM_CODE                     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 44L)   /* ViInt32                          */
#define TKTDS754_ATTR_COMM_STANDARD                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 45L)   /* ViInt32                          */
#define TKTDS754_ATTR_COMM_CUSTOM_BIT_RATE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 46L)   /* ViReal64,  bytes per second      */
#define TKTDS754_ATTR_COMM_PULSE_FORM               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 47L)   /* ViInt32                          */
#define TKTDS754_ATTR_COMM_HIGH_THRESHOLD           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 48L)   /* ViReal64,  volts                 */
#define TKTDS754_ATTR_COMM_LOW_THRESHOLD            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 49L)   /* ViReal64,  volts                 */

    /*- Acquisition Sub-system ---------------------------------------------*/
    
#define TKTDS754_ATTR_ACQUISITION_TYPE              IVISCOPE_ATTR_ACQUISITION_TYPE          /* ViInt32                          */
#define TKTDS754_ATTR_INITIATE_CONTINUOUS           IVISCOPE_ATTR_INITIATE_CONTINUOUS       /* ViBoolean                        */
#define TKTDS754_ATTR_INTERPOLATION                 IVISCOPE_ATTR_INTERPOLATION             /* ViInt32                          */
#define TKTDS754_ATTR_NUM_AVERAGES                  IVISCOPE_ATTR_NUM_AVERAGES              /* ViInt32                          */
#define TKTDS754_ATTR_NUM_ENVELOPES                 IVISCOPE_ATTR_NUM_ENVELOPES             /* ViInt32                          */
#define TKTDS754_ATTR_SAMPLE_MODE                   IVISCOPE_ATTR_SAMPLE_MODE               /* ViInt32,   read-only             */
#define TKTDS754_ATTR_SINGLE_SEQUENCE_MODE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 50L)   /* ViInt32                          */

    /*- Waveform Measurement -----------------------------------------------*/
    
#define TKTDS754_ATTR_MEAS_HIGH_REF                 IVISCOPE_ATTR_MEAS_HIGH_REF             /* ViReal64,  percentage            */
#define TKTDS754_ATTR_MEAS_LOW_REF                  IVISCOPE_ATTR_MEAS_LOW_REF              /* ViReal64,  percentage            */
#define TKTDS754_ATTR_MEAS_MID_REF                  IVISCOPE_ATTR_MEAS_MID_REF              /* ViReal64,  percentage            */
#define TKTDS754_ATTR_MEAS_MID2_REF                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 51L)   /* ViReal64,  percentage            */
#define TKTDS754_ATTR_MEAS_REF_CALC_METH            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 52L)   /* ViInt32                          */
#define TKTDS754_ATTR_MEAS_SOURCE                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 53L)   /* ViString                         */ 
#define TKTDS754_ATTR_MEAS_FUNCTION                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 54L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_MEAS_GATING                   (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 55L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_MEAS_SOURCE2                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 56L)   /* ViString                         */ 
#define TKTDS754_ATTR_MEAS_DELAY_EDGE1              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 57L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_MEAS_DELAY_EDGE2              (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 58L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_MEAS_DELAY_DIRECTION          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 59L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_MEAS_VALUE                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 60L)   /* ViReal64,  read-only             */ 

    /*- Models and Options -------------------------------------------------*/
    
#define TKTDS754_ATTR_MODEL                         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 61L)   /* ViInt32                          */ 
#define TKTDS754_ATTR_OPT_VIDEO_TRIGGER             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 62L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_OPT_EXT_RECORD_LEN            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 63L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_OPT_EXT_ACQUISITION_LEN       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 64L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_OPT_ADV_MATH                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 65L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_OPT_COMM_SIG_ANALYZER         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 66L)   /* ViBoolean                        */
    
    /*- Math Channels ------------------------------------------------------*/
    
#define TKTDS754_ATTR_MATH_WAVEFORM_AVERAGING       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 67L)   /* ViBoolean, multi-channel         */   
#define TKTDS754_ATTR_MATH_NUM_AVERAGES             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 68L)   /* ViInt32,   multi-channel         */   

    /*- Limit Test ---------------------------------------------------------*/
    
#define TKTDS754_ATTR_LIMIT_MODE_ENABLED            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 77L)   /* ViBoolean                        */ 
#define TKTDS754_ATTR_LIMIT_RING_BELL               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 78L)   /* ViBoolean                        */
#define TKTDS754_ATTR_LIMIT_SOURCE                  (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 79L)   /* ViString                         */
#define TKTDS754_ATTR_LIMIT_TEMPLATE_DESTINATION    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 80L)   /* ViString                         */
#define TKTDS754_ATTR_LIMIT_TEMPLATE_SOURCE         (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 81L)   /* ViString                         */
#define TKTDS754_ATTR_LIMIT_TEMPLATE_HORZ_TOLERANCE (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 82L)   /* ViReal64                         */
#define TKTDS754_ATTR_LIMIT_TEMPLATE_VERT_TOLERANCE (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 83L)   /* ViReal64                         */

    /*- Vertical Cursors ---------------------------------------------------*/
    
#define TKTDS754_ATTR_CURSOR_FUNCTION               (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 84L)   /* ViInt32                          */
#define TKTDS754_ATTR_CURSOR_VERT_1_POSITION        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 86L)   /* ViReal64                         */
#define TKTDS754_ATTR_CURSOR_VERT_2_POSITION        (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 87L)   /* ViReal64                         */

    /*- Reference Channels -------------------------------------------------*/
    
#define TKTDS754_ATTR_REF_EMPTY                     (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 88L)   /* ViBoolean                        */

    /*- Histograms ---------------------------------------------------------*/
    
#define TKTDS754_ATTR_HISTO_COORDINATE_SYSTEM       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 89L)   /* ViInt32                          */
#define TKTDS754_ATTR_HISTO_BOX_TOP_POS             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 90L)   /* ViReal64                         */
#define TKTDS754_ATTR_HISTO_BOX_BOTTOM_POS          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 91L)   /* ViReal64                         */
#define TKTDS754_ATTR_HISTO_BOX_LEFT_POS            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 92L)   /* ViReal64                         */
#define TKTDS754_ATTR_HISTO_BOX_RIGHT_POS           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 93L)   /* ViReal64                         */
#define TKTDS754_ATTR_HISTO_CHANNEL_SOURCE          (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 94L)   /* ViString                         */
#define TKTDS754_ATTR_HISTO_DISPLAY                 (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 95L)   /* ViInt32                          */
#define TKTDS754_ATTR_HISTO_MODE                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 96L)   /* ViInt32                          */
#define TKTDS754_ATTR_HISTO_SIZE                    (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 97L)   /* ViReal64                         */

    /*- Masks --------------------------------------------------------------*/
    
#define TKTDS754_ATTR_MASK_AUTO_AUTOSET_ENABLE      (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 98L)   /* ViBoolean                        */
#define TKTDS754_ATTR_MASK_AUTO_OFFSET_ENABLE       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 99L)   /* ViBoolean                        */
#define TKTDS754_ATTR_MASK_DISPLAY_ENABLE           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 100L)  /* ViBoolean                        */
#define TKTDS754_ATTR_MASK_FILTER_ENABLE            (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 101L)  /* ViBoolean                        */
#define TKTDS754_ATTR_MASK_CHANNEL_SOURCE           (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 102L)  /* ViStromg                         */
#define TKTDS754_ATTR_MASK_TIME_BASE_POSITION       (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 103L)  /* ViReal64                         */
#define TKTDS754_ATTR_MASK_COUNT_ENABLE             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 104L)  /* ViBoolean, write-only            */

    /*- Miscellaneous ------------------------------------------------------*/
    
#define TKTDS754_ATTR_ID_QUERY_RESPONSE             (IVI_SPECIFIC_PUBLIC_ATTR_BASE + 1L)    /* ViString,  read-only             */

/**************************************************************************** 
 *------------------------ Attribute Value Defines -------------------------* 
 ****************************************************************************/

    /*- Defined values for attribute TKTDS754_ATTR_PROBE_ATTENUATION -*/
    
#define TKTDS754_VAL_PROBE_SENSE_ON                 IVISCOPE_VAL_PROBE_SENSE_ON

    /*- Defined values for attribute TKTDS754_ATTR_VERTICAL_COUPLING -*/
    
#define TKTDS754_VAL_AC                             IVISCOPE_VAL_AC
#define TKTDS754_VAL_DC                             IVISCOPE_VAL_DC
#define TKTDS754_VAL_GND                            IVISCOPE_VAL_GND

    /*- Defined values for attribute TKTDS754_ATTR_INPUT_IMPEDANCE -*/
    
#define TKTDS754_VAL_50_OHMS                        IVISCOPE_VAL_50_OHMS
#define TKTDS754_VAL_1_MEG_OHM                      IVISCOPE_VAL_1_MEG_OHM

    /*- Defined values for attribute TKTDS754_ATTR_TRIGGER_TYPE -*/
    
#define TKTDS754_VAL_EDGE                           IVISCOPE_VAL_EDGE
#define TKTDS754_VAL_WIDTH                          IVISCOPE_VAL_WIDTH
#define TKTDS754_VAL_RUNT                           IVISCOPE_VAL_RUNT
#define TKTDS754_VAL_GLITCH                         IVISCOPE_VAL_GLITCH
#define TKTDS754_VAL_STATE                          IVISCOPE_VAL_STATE
#define TKTDS754_VAL_PATTERN                        IVISCOPE_VAL_PATTERN
#define TKTDS754_VAL_TV                             IVISCOPE_VAL_TV
#define TKTDS754_VAL_SETUP_HOLD                     (IVISCOPE_VAL_TRIGGER_TYPE_SPECIFIC_EXT_BASE + 1L)               
#define TKTDS754_VAL_SLEW_RATE                      (IVISCOPE_VAL_TRIGGER_TYPE_SPECIFIC_EXT_BASE + 2L)
#define TKTDS754_VAL_TIME_OUT                       (IVISCOPE_VAL_TRIGGER_TYPE_SPECIFIC_EXT_BASE + 3L)
#define TKTDS754_VAL_COMM                           (IVISCOPE_VAL_TRIGGER_TYPE_SPECIFIC_EXT_BASE + 4L)

    /*- Defined values for attribute TKTDS754_ATTR_TRIGGER_SOURCE -*/
    
#define TKTDS754_VAL_EXTERNAL                       IVISCOPE_VAL_EXTERNAL
#define TKTDS754_VAL_SW_TRIG_FUNC                   IVISCOPE_VAL_SW_TRIG_FUNC
#define TKTDS754_VAL_AC_LINE                        IVISCOPE_VAL_AC_LINE
#define TKTDS754_VAL_GPIB_GET                       IVISCOPE_VAL_GPIB_GET
/* #define TKTDS754_VAL_CH_1                        Defined Above */
/* #define TKTDS754_VAL_CH_2                        Defined Above */  
/* #define TKTDS754_VAL_CH_3                        Defined Above */  
/* #define TKTDS754_VAL_CH_4                        Defined Above */  

    /*- Defined values for attribute TKTDS754_ATTR_TRIGGER_MODIFIER -*/
    
#define TKTDS754_VAL_NO_TRIGGER_MOD                 IVISCOPE_VAL_NO_TRIGGER_MOD
#define TKTDS754_VAL_AUTO                           IVISCOPE_VAL_AUTO

    /*- Defined values for attribute TKTDS754_ATTR_TRIGGER_COUPLING -*/
    
/* #define TKTDS754_VAL_AC                          DEFINED ABOVE */
/* #define TKTDS754_VAL_DC                          DEFINED ABOVE */
#define TKTDS754_VAL_HFREQ_REJ                      (IVISCOPE_VAL_TRIGGER_COUPLING_SPECIFIC_EXT_BASE +1L)
#define TKTDS754_VAL_LFREQ_REJ                      (IVISCOPE_VAL_TRIGGER_COUPLING_SPECIFIC_EXT_BASE +2L)
#define TKTDS754_VAL_NOISE_REJ                      (IVISCOPE_VAL_TRIGGER_COUPLING_SPECIFIC_EXT_BASE +3L)
/* 
   Note: The following value is used by TKTDS754_ATTR_DELAY_TRIGGER_COUPLING only.
   it is included here to keep its value from conflicting with the other values
   also used by this attribute. See TKTDS754_ATTR_DELAY_TRIGGER_COUPLING values
   below
*/
#define TKTDS754_VAL_MAIN_TRIGGER                   (IVISCOPE_VAL_TRIGGER_COUPLING_SPECIFIC_EXT_BASE +4L)

    /*- Defined values for attribute TKTDS754_ATTR_TRIGGER_SLOPE -*/
    
#define TKTDS754_VAL_POSITIVE                       IVISCOPE_VAL_POSITIVE
#define TKTDS754_VAL_NEGATIVE                       IVISCOPE_VAL_NEGATIVE

    /*- Defined values for attribute TKTDS754_ATTR_TV_TRIGGER_SIGNAL_TYPE -*/
    
#define TKTDS754_VAL_NTSC                           IVISCOPE_VAL_NTSC
#define TKTDS754_VAL_PAL                            IVISCOPE_VAL_PAL
#define TKTDS754_VAL_SECAM                          IVISCOPE_VAL_SECAM
#define TKTDS754_VAL_NTSC_MONO                      (IVISCOPE_VAL_TV_SIGNAL_TYPE_SPECIFIC_EXT_BASE +1L)
#define TKTDS754_VAL_PAL_MONO                       (IVISCOPE_VAL_TV_SIGNAL_TYPE_SPECIFIC_EXT_BASE +2L)  
#define TKTDS754_VAL_HDTV                           (IVISCOPE_VAL_TV_SIGNAL_TYPE_SPECIFIC_EXT_BASE +3L)
#define TKTDS754_VAL_FLEX_FORMAT                    (IVISCOPE_VAL_TV_SIGNAL_TYPE_SPECIFIC_EXT_BASE +4L)

    /*- Defined values for attribute TKTDS754_ATTR_TV_TRIGGER_FIELD -*/
    
#define TKTDS754_VAL_TV_FIELD1                      IVISCOPE_VAL_TV_FIELD1
#define TKTDS754_VAL_TV_FIELD2                      IVISCOPE_VAL_TV_FIELD2
#define TKTDS754_VAL_TV_FIELD3                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 1)    
#define TKTDS754_VAL_TV_FIELD4                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 2)  
#define TKTDS754_VAL_TV_FIELD5                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 3)  
#define TKTDS754_VAL_TV_FIELD6                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 4)
#define TKTDS754_VAL_TV_FIELD7                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 5)  
#define TKTDS754_VAL_TV_FIELD8                      (IVISCOPE_VAL_TV_TRIGGER_FIELD_SPECIFIC_EXT_BASE + 6)   

    /*- Defined values for attribute TKTDS754_ATTR_ACQUISITION_TYPE -*/
    
#define TKTDS754_VAL_NORMAL                         IVISCOPE_VAL_NORMAL 
#define TKTDS754_VAL_PEAK_DETECT                    IVISCOPE_VAL_PEAK_DETECT
#define TKTDS754_VAL_HI_RES                         IVISCOPE_VAL_HI_RES
#define TKTDS754_VAL_ENVELOPE                       IVISCOPE_VAL_ENVELOPE
#define TKTDS754_VAL_AVERAGE                        IVISCOPE_VAL_AVERAGE

    /*- Defined values for attribute TKTDS754_ATTR_INTERPOLATION -*/
    
#define TKTDS754_VAL_SINE_X                         IVISCOPE_VAL_SINE_X   
#define TKTDS754_VAL_LINEAR                         IVISCOPE_VAL_LINEAR         

    /*- TKTDS754_NUM_AVERAGES -*/
    
#define TKTDS754_VAL_INFINITE                       IVISCOPE_VAL_INFINITE
    
    /*- TKTDS754_NUM_ENVELOPES -*/
    
/* #define  TKTDS754_VAL_INFINITE                   DEFINED ABOVE */ 

    /*- Defined values for attribute TKTDS754_ATTR_SAMPLE_MODE -*/
    
#define TKTDS754_VAL_REAL_TIME                      IVISCOPE_VAL_REAL_TIME          
#define TKTDS754_VAL_EQUIVALENT_TIME                IVISCOPE_VAL_EQUIVALENT_TIME

    /*- Defined values for attribute TKTDS754_ATTR_RUNT_WHEN -*/
    
#define TKTDS754_VAL_RUNT_WHEN_OCCURS               1
#define TKTDS754_VAL_RUNT_WHEN_WIDER_THAN           2
                                            
    /*- Defined values for attribute TKTDS754_ATTR_GLITCH_POLARITY -*/
    
#define TKTDS754_VAL_GLITCH_POSITIVE                IVISCOPE_VAL_GLITCH_POSITIVE
#define TKTDS754_VAL_GLITCH_NEGATIVE                IVISCOPE_VAL_GLITCH_NEGATIVE
#define TKTDS754_VAL_GLITCH_EITHER                  IVISCOPE_VAL_GLITCH_EITHER  

    /*- Defined values for attribute TKTDS754_ATTR_WIDTH_CONDITION -*/
    
#define TKTDS754_VAL_WIDTH_WITHIN                   IVISCOPE_VAL_WIDTH_WITHIN 
#define TKTDS754_VAL_WIDTH_OUTSIDE                  IVISCOPE_VAL_WIDTH_OUTSIDE

    /*- Defined values for attribute TKTDS754_ATTR_WIDTH_POLARITY -*/
    
#define TKTDS754_VAL_WIDTH_POSITIVE                 IVISCOPE_VAL_WIDTH_POSITIVE
#define TKTDS754_VAL_WIDTH_NEGATIVE                 IVISCOPE_VAL_WIDTH_NEGATIVE

    /*- Defined values for attribute TKTDS754_ATTR_MODEL -*/
    
#define TKTDS754_VAL_TDS_754A                       1
#define TKTDS754_VAL_TDS_754C                       2   
/* #define TKTDS754_VAL_TDS_782A                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_784A                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_520B                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_540B                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_520C                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_540C                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_724C                    DEFINED ABOVE */
/* #define TKTDS754_VAL_TDS_784C                    DEFINED ABOVE */

    /*- Defined values for attribute TKTDS754_ATTR_MATH_FUNCTION -*/
    
#define TKTDS754_VAL_MATH_INVERT                    1
#define TKTDS754_VAL_MATH_ADD                       2
#define TKTDS754_VAL_MATH_SUBTRACT                  3
#define TKTDS754_VAL_MATH_MULTIPLY                  4
#define TKTDS754_VAL_MATH_DIVIDE                    5
#define TKTDS754_VAL_MATH_INTEGRATE                 101   /* Only With Adv Math Option 2F */
#define TKTDS754_VAL_MATH_DIFFERENTIATE             102   /* Only With Adv Math Option 2F */
#define TKTDS754_VAL_MATH_FFT                       103   /* Only With Adv Math Option 2F */

    /*- Defined values for attribute TKTDS754_ATTR_FFT_VERT_SCALE Values (Only With Adv Math Option 2F) -*/
    
#define TKTDS754_VAL_MATH_DBV_RMS                   1
#define TKTDS754_VAL_MATH_LINEAR_RMS                2
#define TKTDS754_VAL_MATH_PHASE_DEG                 3
#define TKTDS754_VAL_MATH_PHASE_RAD                 4

    /*- Defined values for attribute TKTDS754_ATTR_FFT_WINDOW Values (Only With Adv Math Option 2F) -*/
    
#define TKTDS754_VAL_MATH_RECTANGULAR               1
#define TKTDS754_VAL_MATH_BLACK_HARRIS              2
#define TKTDS754_VAL_MATH_HANNING                   3
#define TKTDS754_VAL_MATH_HAMMING                   4

    /*- Defined values for attribute TKTDS754_ATTR_RUNT_POLARITY -*/
    
#define TKTDS754_VAL_RUNT_POSITIVE                  IVISCOPE_VAL_RUNT_POSITIVE
#define TKTDS754_VAL_RUNT_NEGATIVE                  IVISCOPE_VAL_RUNT_NEGATIVE
#define TKTDS754_VAL_RUNT_EITHER                    IVISCOPE_VAL_RUNT_EITHER  

    /*- Defined values for attribute TKTDS754_ATTR_SLEW_POLARITY -*/
    
#define TKTDS754_VAL_SLEW_POSITIVE                  1
#define TKTDS754_VAL_SLEW_NEGATIVE                  2
#define TKTDS754_VAL_SLEW_EITHER                    3

    /*- Defined values for attribute TKTDS754_ATTR_SLEW_WHEN Values-*/
    
#define TKTDS754_VAL_SLEW_FASTER_THAN               1
#define TKTDS754_VAL_SLEW_SLOWER_THAN               2

    /*- Defined values for attribute TKTDS754_ATTR_TIMEOUT_POLARITY -*/
    
#define TKTDS754_VAL_TIMEOUT_HIGH                   1
#define TKTDS754_VAL_TIMEOUT_LOW                    2
#define TKTDS754_VAL_TIMEOUT_EITHER                 3

    /*- Defined values for attribute TKTDS754_ATTR_SINGLE_SEQUENCE_MODE -*/
    
#define TKTDS754_VAL_SINGLE_SEQUENCE                2 
#define TKTDS754_VAL_LIMIT                          3
    
    /*- Defined values for attribute TKTDS754_ATTR_HDTV_FORMAT -*/
    
#define TKTDS754_VAL_HDTV_FORMAT_787                1 /* format: 787/59.94/2:1  */ 
#define TKTDS754_VAL_HDTV_FORMAT_1050               2 /* format: 1050/59.94/2:1 */
#define TKTDS754_VAL_HDTV_FORMAT_1125               3 /* format: 1125/60/2:1    */ 
#define TKTDS754_VAL_HDTV_FORMAT_1250               4 /* format: 1250/50/2:1    */

    /*- Defined values for attribute TKTDS754_ATTR_TV_TRIGGER_POLARITY -*/
    
#define TKTDS754_VAL_TV_POSITIVE                    IVISCOPE_VAL_TV_POSITIVE
#define TKTDS754_VAL_TV_NEGATIVE                    IVISCOPE_VAL_TV_NEGATIVE

    /*- Defined values for attribute TKTDS754_ATTR_DELAY_TRIGGER_MODE -*/
    
#define TKTDS754_VAL_RUNS_AFTER_MAIN                1
#define TKTDS754_VAL_TRIG_AFTER_TIME                2
#define TKTDS754_VAL_TRIG_AFTER_EVENTS              3
#define TKTDS754_VAL_TRIG_AFTER_EVENTS_TIME         4

    /*- Defined values for attribute TKTDS754_ATTR_DELAY_TRIGGER_COUPLING -*/
    
/* #define TKTDS754_VAL_AC                          DEFINED ABOVE */
/* #define TKTDS754_VAL_DC                          DEFINED ABOVE */
/* #define TKTDS754_VAL_HFREQ_REJ                   DEFINED ABOVE */
/* #define TKTDS754_VAL_LFREQ_REJ                   DEFINED ABOVE */
/* #define TKTDS754_VAL_NOISE_REJ                   DEFINED ABOVE */
/* #define TKTDS754_VAL_MAIN_TRIGGER                DEFINED ABOVE */    

    /*- Defined values for attribute TKTDS754_ATTR_DELAY_TRIGGER_SLOPE -*/
    
/* #define TKTDS754_VAL_POSITIVE                    DEFINED ABOVE */
/* #define TKTDS754_VAL_NEGATIVE                    DEFINED ABOVE */

    /*- Defined values for attribute TKTDS754_ATTR_PATTERN_LEVEL -*/
    
#define TKTDS754_VAL_PATTERN_HIGH                   1
#define TKTDS754_VAL_PATTERN_LOW                    2
#define TKTDS754_VAL_PATTERN_DONT_CARE              3
    
    /*- Defined values for attribute TKTDS754_ATTR_PATTERN_FUNCTION -*/
    
#define TKTDS754_VAL_PATTERN_AND                    1
#define TKTDS754_VAL_PATTERN_OR                     2
#define TKTDS754_VAL_PATTERN_NAND                   3
#define TKTDS754_VAL_PATTERN_NOR                    4

    /*- Defined values for attribute TKTDS754_ATTR_PATTERN_WHEN -*/
    
#define TKTDS754_VAL_PATTERN_WHEN_GOES_TRUE         1
#define TKTDS754_VAL_PATTERN_WHEN_GOES_FALSE        2
#define TKTDS754_VAL_PATTERN_WHEN_TRUE_LESS_THAN    3
#define TKTDS754_VAL_PATTERN_WHEN_TRUE_MORE_THAN    4

    /*- Defined values for attribute TKTDS754_ATTR_STATE_LEVEL -*/
    
#define TKTDS754_VAL_STATE_HIGH                     1
#define TKTDS754_VAL_STATE_LOW                      2
#define TKTDS754_VAL_STATE_DONT_CARE                3

    /*- Defined values for attribute TKTDS754_ATTR_STATE_FUNCTION -*/
    
#define TKTDS754_VAL_STATE_AND                      1
#define TKTDS754_VAL_STATE_OR                       2
#define TKTDS754_VAL_STATE_NAND                     3
#define TKTDS754_VAL_STATE_NOR                      4

    /*- Defined values for attribute TKTDS754_ATTR_STATE_WHEN -*/
    
#define TKTDS754_VAL_STATE_WHEN_GOES_TRUE           1
#define TKTDS754_VAL_STATE_WHEN_GOES_FALSE          2

    /*- Defined values for attribute TKTDS754_ATTR_STATE_CLOCK_EDGE -*/
    
#define TKTDS754_VAL_STATE_RISING                   1
#define TKTDS754_VAL_STATE_FALLING                  2

    /*- Defined values for attribute TKTDS754_ATTR_SETUP_HOLD_CLOCK_EDGE -*/
    
#define TKTDS754_VAL_SETUP_HOLD_RISING              1
#define TKTDS754_VAL_SETUP_HOLD_FALLING             2

    /*- Defined values for attribute TKTDS754_ATTR_MEAS_FUNCTION -*/
    
#define TKTDS754_VAL_RISE_TIME                      IVISCOPE_VAL_RISE_TIME                 
#define TKTDS754_VAL_FALL_TIME                      IVISCOPE_VAL_FALL_TIME                 
#define TKTDS754_VAL_FREQUENCY                      IVISCOPE_VAL_FREQUENCY              
#define TKTDS754_VAL_PERIOD                         IVISCOPE_VAL_PERIOD             
#define TKTDS754_VAL_VOLTAGE_RMS                    IVISCOPE_VAL_VOLTAGE_RMS            
#define TKTDS754_VAL_VOLTAGE_PEAK_TO_PEAK           IVISCOPE_VAL_VOLTAGE_PEAK_TO_PEAK   
#define TKTDS754_VAL_VOLTAGE_MAX                    IVISCOPE_VAL_VOLTAGE_MAX                    
#define TKTDS754_VAL_VOLTAGE_MIN                    IVISCOPE_VAL_VOLTAGE_MIN            
#define TKTDS754_VAL_VOLTAGE_HIGH                   IVISCOPE_VAL_VOLTAGE_HIGH                   
#define TKTDS754_VAL_VOLTAGE_LOW                    IVISCOPE_VAL_VOLTAGE_LOW            
#define TKTDS754_VAL_VOLTAGE_AVERAGE                IVISCOPE_VAL_VOLTAGE_AVERAGE        
#define TKTDS754_VAL_WIDTH_NEG                      IVISCOPE_VAL_WIDTH_NEG              
#define TKTDS754_VAL_WIDTH_POS                      IVISCOPE_VAL_WIDTH_POS              
#define TKTDS754_VAL_DUTY_CYCLE_NEG                 IVISCOPE_VAL_DUTY_CYCLE_NEG     
#define TKTDS754_VAL_DUTY_CYCLE_POS                 IVISCOPE_VAL_DUTY_CYCLE_POS     
#define TKTDS754_VAL_AMPLITUDE                      IVISCOPE_VAL_AMPLITUDE              
#define TKTDS754_VAL_VOLTAGE_CYCLE_RMS              IVISCOPE_VAL_VOLTAGE_CYCLE_RMS      
#define TKTDS754_VAL_VOLTAGE_CYCLE_AVERAGE          IVISCOPE_VAL_VOLTAGE_CYCLE_AVERAGE
#define TKTDS754_VAL_POSITIVE_OVERSHOOT             (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  1)
#define TKTDS754_VAL_NEGATIVE_UNDERSHOOT            (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  2)
#define TKTDS754_VAL_VOLTAGE_AREA                   (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  3)
#define TKTDS754_VAL_VOLTAGE_CYCLE_AREA             (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  4)
#define TKTDS754_VAL_TIMING_DELAY                   (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  5)
#define TKTDS754_VAL_TIMING_PHASE                   (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  6)
#define TKTDS754_VAL_TIMING_BURST_WIDTH             (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  7)
#define TKTDS754_VAL_EXTINCTION_RATIO               (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  8)
#define TKTDS754_VAL_EXTINCTION_PERCENT             (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE +  9)
#define TKTDS754_VAL_EXTINCTION_DB                  (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 10)
#define TKTDS754_VAL_MEAN_DBM                       (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 11)
#define TKTDS754_VAL_HIST_HITS                      (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 12)
#define TKTDS754_VAL_HIST_MEDIAN                    (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 13)
#define TKTDS754_VAL_HIST_PEAK_HITS                 (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 14)
#define TKTDS754_VAL_HIST_SIGMA1                    (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 15)
#define TKTDS754_VAL_HIST_SIGMA2                    (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 16)
#define TKTDS754_VAL_HIST_SIGMA3                    (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 17)
#define TKTDS754_VAL_HIST_WAVEFORMS                 (IVISCOPE_VAL_CALCULATION_SPECIFIC_DRIVER_BASE + 18)

    /*- Defined values for attribute TKTDS754_ATTR_MEAS_DELAY_EDGE  -*/
    /*- Defined values for attribute TKTDS754_ATTR_MEAS_DELAY_EDGE2 -*/
    
#define TKTDS754_VAL_MEAS_RISING                    1
#define TKTDS754_VAL_MEAS_FALLING                   2

    /*- Defined values for attribute TKTDS754_ATTR_MEAS_DELAY_DIRECTION -*/
    
#define TKTDS754_VAL_MEAS_FORWARD                   1
#define TKTDS754_VAL_MEAS_BACKWARD                  2

    /*- Defined values for attribute TKTDS754_ATTR_COMM_CODE -*/
    
#define TKTDS754_VAL_COMM_AMI                       1  /* Alternate Mark Inversion */
#define TKTDS754_VAL_COMM_CMI                       2  /* Coded Mark Inversion     */
#define TKTDS754_VAL_COMM_NRZ                       3  /* Non-Return to Zero       */
    
    /*- Defined values for attribute TKTDS754_ATTR_COMM_STANDARD -*/
    
#define TKTDS754_VAL_COMM_DS1                       1
#define TKTDS754_VAL_COMM_DS1A                      2
#define TKTDS754_VAL_COMM_DS1C                      3
#define TKTDS754_VAL_COMM_DS2                       4
#define TKTDS754_VAL_COMM_DS3                       5
#define TKTDS754_VAL_COMM_DS3R                      6
#define TKTDS754_VAL_COMM_DS4NA                     7
#define TKTDS754_VAL_COMM_E1                        8
#define TKTDS754_VAL_COMM_E2                        9
#define TKTDS754_VAL_COMM_E3                        10
#define TKTDS754_VAL_COMM_E4                        11
#define TKTDS754_VAL_COMM_E5                        12
#define TKTDS754_VAL_COMM_STS1                      13
#define TKTDS754_VAL_COMM_STS3                      14
#define TKTDS754_VAL_COMM_OC1                       15
#define TKTDS754_VAL_COMM_OC3                       16
#define TKTDS754_VAL_COMM_OC12                      17
#define TKTDS754_VAL_COMM_STM1E                     18
#define TKTDS754_VAL_COMM_FC133                     19
#define TKTDS754_VAL_COMM_FC266                     20
#define TKTDS754_VAL_COMM_FC531                     21
#define TKTDS754_VAL_COMM_FC1063                    22
#define TKTDS754_VAL_COMM_FDDI                      23
#define TKTDS754_VAL_COMM_D1                        24
#define TKTDS754_VAL_COMM_D2                        25
#define TKTDS754_VAL_COMM_VIDEO360                  26
#define TKTDS754_VAL_COMM_10_BASE_T                 27 
#define TKTDS754_VAL_COMM_100_BASE_T                28
#define TKTDS754_VAL_COMM_GB_ETHERNET               29
#define TKTDS754_VAL_COMM_CUSTOM                    30

    /*- Defined values for attribute TKTDS754_ATTR_COMM_PULSE_FORM -*/
    
#define TKTDS754_VAL_COMM_ZERO                      1
#define TKTDS754_VAL_COMM_ISOLATED_PLUS_ONE         2
#define TKTDS754_VAL_COMM_ISOLATED_MINUS_ONE        3
#define TKTDS754_VAL_COMM_PLUS_ONE                  4
#define TKTDS754_VAL_COMM_MINUS_ONE                 5
#define TKTDS754_VAL_COMM_EYE_DIAGRAM               6
#define TKTDS754_VAL_COMM_RISE                      7
#define TKTDS754_VAL_COMM_FALL                      8
#define TKTDS754_VAL_PATTERN0                       10
#define TKTDS754_VAL_PATTERN1                       11
#define TKTDS754_VAL_PATTERN2                       12
#define TKTDS754_VAL_PATTERN3                       13
#define TKTDS754_VAL_PATTERN4                       14
#define TKTDS754_VAL_PATTERN5                       15
#define TKTDS754_VAL_PATTERN6                       16
#define TKTDS754_VAL_PATTERN7                       17

    /*- Defined values for attribute TKTDS754_ATTR_LIMIT_SOURCE -*/
    
#define TKTDS754_VAL_NO_SOURCE                      "NO_SOURCE"

   /*- Defined values for attribute TKTDS754_ATTR_MEAS_SOURCE -*/
   /*- Defined values for attribute TKTDS754_ATTR_MEAS_SOURCE2 -*/
   
/* #define TKTDS754_VAL_CH_1                        Defined Above */
/* #define TKTDS754_VAL_CH_2                        Defined Above */
/* #define TKTDS754_VAL_CH_3                        Defined Above */
/* #define TKTDS754_VAL_CH_4                        Defined Above */
/* #define TKTDS754_VAL_REF_1                       Defined Above */
/* #define TKTDS754_VAL_REF_2                       Defined Above */
/* #define TKTDS754_VAL_REF_3                       Defined Above */
/* #define TKTDS754_VAL_REF_4                       Defined Above */
/* #define TKTDS754_VAL_MATH_1                      Defined Above */
/* #define TKTDS754_VAL_MATH_2                      Defined Above */
/* #define TKTDS754_VAL_MATH_3                      Defined Above */
#define TKTDS754_VAL_HISTOGRAM                      "HISTOGRAM"

    /*- Defined values for attribute TKTDS754_ATTR_MEAS_LEVEL_SETUP -*/
    
#define TKTDS754_VAL_MEAS_HISTOGRAM                 1
#define TKTDS754_VAL_MEAS_MIN_MAX                   2

    /*- Defined values for attribute TKTDS754_ATTR_CURSOR_MODE -*/ 
    
#define TKTDS754_VAL_CURSORS_OFF                    1
#define TKTDS754_VAL_CURSORS_VERT_BAR               2
#define TKTDS754_VAL_CURSORS_HORZ_BAR               3


    /*- Defined values for attribute TKTDS754_ATTR_CURSOR_VERT_UNITS -*/
    
#define TKTDS754_VAL_CURSOR_SECONDS                 1
#define TKTDS754_VAL_CURSOR_HERTZ                   2
#define TKTDS754_VAL_CURSOR_VIDEO_LINE              3  /* Only With Option 05 (video trigger) */


    /*- Defined values for attribute TKTDS754_ATTR_HISTO_COORDINATE_SYSTEM -*/
    
#define TKTDS754_VAL_WAVEFORM_COORDINATES           1
#define TKTDS754_VAL_PERCENTAGE_COORDINATES         2

    /*- Defined values for attribute TKTDS754_ATTR_HISTO_DISPLAY -*/
    
#define TKTDS754_VAL_OFF                            1
#define TKTDS754_VAL_LOG                            2
/* #define TKTDS754_VAL_LINEAR                      Defined Above (3)

    /*- Defined values for attribute TKTDS754_ATTR_HISTO_CHANNEL_SOURCE -*/
    /*- Defined values for attribute TKTDS754_ATTR_MASK_CHANNEL_SOURCE -*/
    
#define TKTDS754_VAL_CHANNEL_1                      1
#define TKTDS754_VAL_CHANNEL_2                      2
#define TKTDS754_VAL_CHANNEL_3                      3
#define TKTDS754_VAL_CHANNEL_4                      4

    /*- Defined values for attribute TKTDS754_ATTR_HISTO_MODE -*/
    
#define TKTDS754_VAL_HORIZONTAL                     3
#define TKTDS754_VAL_VERTICAL                       2

    /*- Defined values for attribute TKTDS754_ATTR_MASK_COORDINATE_SYSTEM -*/
    
#define TKTDS754_VAL_MASK_OC1                       1
#define TKTDS754_VAL_MASK_OC3                       2
#define TKTDS754_VAL_MASK_OC12                      3
#define TKTDS754_VAL_MASK_DS0_SINGLE                4
#define TKTDS754_VAL_MASK_DS0_DOUBLE                5
#define TKTDS754_VAL_MASK_DS0_DATA                  6
#define TKTDS754_VAL_MASK_DS0_TIMING                7
#define TKTDS754_VAL_MASK_E1_SYM                    8
#define TKTDS754_VAL_MASK_E1_COAX                   9
#define TKTDS754_VAL_MASK_E2                        10
#define TKTDS754_VAL_MASK_E3                        11
#define TKTDS754_VAL_MASK_E4_0                      12
#define TKTDS754_VAL_MASK_E4_1                      13
#define TKTDS754_VAL_MASK_E5                        14
#define TKTDS754_VAL_MASK_STM1E_0                   15
#define TKTDS754_VAL_MASK_STM1E_1                   16
#define TKTDS754_VAL_MASK_DS1                       17
#define TKTDS754_VAL_MASK_DS1A                      18
#define TKTDS754_VAL_MASK_DS1C                      19
#define TKTDS754_VAL_MASK_DS2                       20
#define TKTDS754_VAL_MASK_DS3                       21
#define TKTDS754_VAL_MASK_DS4NA                     22
#define TKTDS754_VAL_MASK_DS4NA_MAX                 23
#define TKTDS754_VAL_MASK_STS1_EYE                  24
#define TKTDS754_VAL_MASK_STS1_PULSE                25
#define TKTDS754_VAL_MASK_STS3_EYE                  26
#define TKTDS754_VAL_MASK_STS3_MAX                  27
#define TKTDS754_VAL_MASK_FC133                     28
#define TKTDS754_VAL_MASK_FC266                     29
#define TKTDS754_VAL_MASK_FC531                     30
#define TKTDS754_VAL_MASK_FC1063                    31
#define TKTDS754_VAL_MASK_FC133E                    32
#define TKTDS754_VAL_MASK_FC266E                    33
#define TKTDS754_VAL_MASK_FC531E                    34
#define TKTDS754_VAL_MASK_FC1063E                   35
#define TKTDS754_VAL_MASK_D2                        36
#define TKTDS754_VAL_MASK_D1                        37
#define TKTDS754_VAL_MASK_FDDI                      38
#define TKTDS754_VAL_MASK_NONE                      39
#define TKTDS754_VAL_MASK_USER                      40

    /* Defined return values for the FL45_Mask related functions -*/
    
#define TKTDS754_VAL_MASK_ALL                       0
#define TKTDS754_VAL_MASK_1                         1
#define TKTDS754_VAL_MASK_2                         2
#define TKTDS754_VAL_MASK_3                         3
#define TKTDS754_VAL_MASK_4                         4
#define TKTDS754_VAL_MASK_5                         5
#define TKTDS754_VAL_MASK_6                         6
#define TKTDS754_VAL_MASK_7                         7
#define TKTDS754_VAL_MASK_8                         8

/**************************************************************************** 
 *---------------- Instrument Driver Function Declarations -----------------* 
 ****************************************************************************/

    /*- Init and Close Functions -------------------------------------------*/
    
ViStatus _VI_FUNC  tktds754_init (ViRsrc resourceName, ViBoolean IDQuery,
                                  ViBoolean resetDevice, ViSession *vi);
ViStatus _VI_FUNC  tktds754_InitWithOptions (ViRsrc resourceName, ViBoolean IDQuery,
                                             ViBoolean resetDevice, ViString optionString, 
                                             ViSession *newVi);
ViStatus _VI_FUNC  tktds754_close (ViSession vi);   

    /*- Locking Functions --------------------------------------------------*/
    
ViStatus _VI_FUNC  tktds754_LockSession (ViSession vi, ViBoolean *callerHasLock);   
ViStatus _VI_FUNC  tktds754_UnlockSession (ViSession vi, ViBoolean *callerHasLock);

    /*- Vertical Subsystem Configuration -----------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureVertical (ViSession vi,
                                               ViConstString channel,
                                               ViReal64 range,
                                               ViReal64 offset, 
                                               ViInt32 coupling,
                                               ViReal64 probeAttenuation,
                                               ViBoolean enabled);
ViStatus _VI_FUNC tktds754_ConfigureChanCharacteristics (ViSession vi,
                                                         ViConstString channel,
                                                         ViReal64 inputImpedance,
                                                         ViReal64 bandwidth);
ViStatus _VI_FUNC tktds754_AutoProbeSenseValue (ViSession vi,
                                                ViConstString channel,
                                                ViReal64 *autoProbeSenseValue);
ViStatus _VI_FUNC tktds754_ConfigureVerticalCursors (ViSession vi, ViInt32 cursorMode, 
                                                     ViReal64 vert1Position, 
                                                     ViReal64 vert2Position);

    /*- Horizontal Subsystem Configuration ---------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureHorizontal (ViSession vi, 
                                                 ViReal64 timePerRecord, 
                                                 ViInt32 minimumRecordLength,
                                                 ViReal64 triggerPosition);
ViStatus _VI_FUNC tktds754_ActualRecordLength (ViSession vi, 
                                               ViInt32 *actualRecordLength);

    /*- Triggering Subsystem Configuration ---------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureTriggerSource (ViSession vi, 
                                                    ViConstString triggerSource,
                                                    ViInt32 triggerType, 
                                                    ViReal64 triggerDelay, 
                                                    ViReal64 holdoff);
ViStatus _VI_FUNC  tktds754_ConfigureEdgeTrigger (ViSession vi, 
                                                  ViReal64 level, 
                                                  ViInt32 triggerCoupling, 
                                                  ViInt32 slope);
ViStatus _VI_FUNC tktds754_ConfigureTVTrigger (ViSession vi,
                                               ViInt32 TVSignalType,
                                               ViInt32 TVField,
                                               ViInt32 TVLine,
                                               ViInt32 TVPolarity);
ViStatus _VI_FUNC tktds754_ConfigureFlexibleVideoTrigger (ViSession vi,
                                                          ViReal64 fieldRate,
                                                          ViInt32 numFields,
                                                          ViInt32 numLines,
                                                          ViReal64 negSyncWidth,
                                                          ViReal64 v1StartTime,
                                                          ViReal64 v1StopTime,
                                                          ViReal64 v2StartTime,
                                                          ViReal64 v2StopTime);
ViStatus _VI_FUNC tktds754_ConfigureRuntTrigger (ViSession vi,
                                                 ViReal64 runtLowThreshold,
                                                 ViReal64 runtHighThreshold,
                                                 ViInt32 runtPolarity);
ViStatus _VI_FUNC tktds754_ConfigureGlitchTrigger (ViSession vi,
                                                   ViReal64 level,
                                                   ViReal64 glitchWidth,
                                                   ViInt32 glitchPolarity);
ViStatus _VI_FUNC tktds754_ConfigureWidthTrigger (ViSession vi,
                                                  ViReal64 level,
                                                  ViReal64 widthLowThreshold,
                                                  ViReal64 widthHighThreshold,
                                                  ViInt32 widthPolarity,
                                                  ViInt32 widthCondition);
ViStatus _VI_FUNC tktds754_ConfigureCommTrigger ( ViSession vi, ViInt32 commCode,
                                                  ViInt32 commStandard, 
                                                  ViInt32 commPulseForm,
                                                  ViReal64 customBitRate, 
                                                  ViReal64 highThreshold,
                                                  ViReal64 lowThreshold);
ViStatus _VI_FUNC tktds754_ConfigureSlewRateTrigger (ViSession vi,
                                                    ViInt32 polarity,
                                                    ViInt32 when,
                                                    ViReal64 deltaTime,
                                                    ViReal64 lowThreshold,
                                                    ViReal64 highThreshold);
ViStatus _VI_FUNC tktds754_ConfigureTimeoutTrigger (ViSession vi,
                                                    ViInt32 polarity,
                                                    ViReal64 time);
ViStatus _VI_FUNC tktds754_ConfigureSetupHoldTrigger (ViSession vi, 
                                                      ViReal64 setupTime,
                                                      ViReal64 holdTime,
                                                      ViConstString clockSource,
                                                      ViInt32 clockEdge,
                                                      ViReal64 clockThreshold,
                                                      ViConstString dataSource,
                                                      ViReal64 dataThreshold);

    /*- Waveform Acquisition Subsystem -------------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureAcquisition (ViSession vi,
                                                  ViInt32 acquisitionType);
ViStatus _VI_FUNC  tktds754_ConfigureNumAverages (ViSession vi,
                                                  ViInt32 numberOfAverages);
ViStatus _VI_FUNC  tktds754_ConfigureNumEnvelopes (ViSession vi,
                                                   ViInt32 numberOfEnvelopes);
ViStatus _VI_FUNC  tktds754_ConfigureInterpolation (ViSession vi,
                                                    ViInt32 interpolation);
ViStatus _VI_FUNC  tktds754_SampleMode (ViSession vi, ViInt32 *sampleMode);
ViStatus _VI_FUNC  tktds754_SendSWTrigger (ViSession vi);
ViStatus _VI_FUNC  tktds754_ReadWaveform (ViSession vi, 
                                          ViConstString channel,
                                          ViInt32 waveformSize,
                                          ViInt32 maxTime,
                                          ViReal64 waveform[],
                                          ViPInt32 actualPoints, 
                                          ViPReal64 initialX,
                                          ViPReal64 xIncrement);

ViStatus _VI_FUNC  tktds754_InitiateAcquisition (ViSession vi);
ViStatus _VI_FUNC  tktds754_AcquisitionStatus (ViSession vi, ViInt32 *status);
ViStatus _VI_FUNC  tktds754_Abort (ViSession vi);
ViStatus _VI_FUNC  tktds754_FetchWaveform (ViSession vi,
                                           ViConstString channel,
                                           ViInt32 waveformSize,
                                           ViReal64 waveform[],
                                           ViPInt32 actualPoints,
                                           ViPReal64 initialX,
                                           ViPReal64 xIncrement);

    /* 
        Used when TKTDS754_ATTR_ACQUISTION_TYPE is either 
        TKTDS754_VAL_PEAK_DETECT or TKTDS754_VAL_ENVELOPE 
    */
ViStatus _VI_FUNC  tktds754_ReadMinMaxWaveform (ViSession vi,
                                                ViConstString channel, 
                                                ViInt32 waveformSize,
                                                ViInt32 maxTime,
                                                ViReal64 minWaveform[],
                                                ViReal64 maxWaveform[],
                                                ViPInt32 actualPoints,
                                                ViPReal64 initialX, 
                                                ViPReal64 xIncrement);

    /* 
        Used when TKTDS754_ATTR_ACQUISTION_TYPE is either
        TKTDS754_VAL_PEAK_DETECT or TKTDS754_VAL_ENVELOPE 
    */
ViStatus _VI_FUNC  tktds754_FetchMinMaxWaveform (ViSession vi,
                                                 ViConstString channel, 
                                                 ViInt32 waveformSize,
                                                 ViReal64 minWaveform[], 
                                                 ViReal64 maxWaveform[],
                                                 ViPInt32 actualPoints, 
                                                 ViPReal64 initialX,
                                                 ViPReal64 xIncrement);
                                    
    /*- Waveform Measurements ----------------------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureRefLevels (ViSession vi,
                                                ViReal64 lowRef, 
                                                ViReal64 midRef,
                                                ViReal64 highRef);
ViStatus _VI_FUNC  tktds754_ConfigureMeasurement (ViSession instrumentHandle,
                                                  ViInt32 referenceLevelCalcMethod,
                                                  ViBoolean gating);
ViStatus _VI_FUNC tktds754_ConfigureVerticalCursors (ViSession vi, ViInt32 cursorMode, 
                                                     ViReal64 vert1Position, 
                                                     ViReal64 vert2Position);
ViStatus _VI_FUNC  tktds754_ReadWaveformMeasurement (ViSession vi,
                                                     ViConstString channel, 
                                                     ViInt32 measurementFunction,
                                                     ViInt32 maxTime, 
                                                     ViPReal64 measurement);
ViStatus _VI_FUNC tktds754_ReadMaskMeasurement (ViSession instrumentHandle,
                                                ViInt32 mask,
                                                ViInt32 maximumTimems,
                                                ViInt32 *maskHits);

ViStatus _VI_FUNC tktds754_ReadMaskCountMeasurement (ViSession instrumentHandle,
                                                     ViInt32 maximumTimems,
                                                     ViInt32 *waveformCount,
                                                     ViInt32 *totalHits);
ViStatus _VI_FUNC  tktds754_ReadDelayMeasurement (ViSession vi,
                                                  ViConstString measureSource1,
                                                  ViInt32 delayEdge1, 
                                                  ViConstString measureSource2,
                                                  ViInt32 delayEdge2, 
                                                  ViInt32 delayDirection,
                                                  ViInt32 maxTime, 
                                                  ViReal64 *measurement);
ViStatus _VI_FUNC  tktds754_ReadPhaseMeasurement (ViSession vi,
                                                  ViConstString measureSource1,
                                                  ViReal64 midRef1,
                                                  ViConstString measureSource2,
                                                  ViReal64 midRef2, 
                                                  ViInt32 maxTime, 
                                                  ViReal64 *measurement);
ViStatus _VI_FUNC  tktds754_FetchWaveformMeasurement (ViSession vi,
                                                      ViConstString channel, 
                                                      ViInt32 measurementFunction, 
                                                      ViPReal64 measurement);
ViStatus _VI_FUNC  tktds754_FetchDelayMeasurement (ViSession vi,
                                                   ViConstString measureSource1,
                                                   ViInt32 delayEdge1, 
                                                   ViConstString measureSource2,
                                                   ViInt32 delayEdge2, 
                                                   ViInt32 delayDirection,
                                                   ViReal64 *measurement);
ViStatus _VI_FUNC  tktds754_FetchPhaseMeasurement (ViSession vi,
                                                   ViConstString measureSource1,
                                                   ViReal64 midRef1,
                                                   ViConstString measureSource2,
                                                   ViReal64 midRef2, 
                                                   ViReal64 *measurement);

    /*- Auto Setup ---------------------------------------------------------*/
ViStatus _VI_FUNC  tktds754_AutoSetup (ViSession vi);
    
    /*- Math Channels ------------------------------------------------------*/
ViStatus _VI_FUNC tktds754_ConfigureMathChannel (ViSession vi, ViConstString mathChannel,
                                                 ViConstString mathSource1, ViInt32 mathFunction,
                                                 ViConstString mathSource2);
ViStatus _VI_FUNC tktds754_ConfigureMathChannelFFT (ViSession vi, ViConstString mathChannel, 
                                                    ViConstString mathSource1, ViInt32 fftWindow,
                                                    ViInt32 fftScale, ViInt32 fftPhaseSuppression);
ViStatus _VI_FUNC tktds754_ConfigureMathAveraging (ViSession vi, ViConstString mathChannel,
                                                   ViBoolean mathAveraging,
                                                   ViInt32 numAverages);
ViStatus _VI_FUNC tktds754_EnableMathChannel (ViSession vi, ViConstString mathChannel,
                                              ViBoolean enableMathChannel);
ViStatus _VI_FUNC tktds754_EnableReferenceChannel (ViSession vi, ViConstString refChannel,
                                                   ViBoolean enableRefChannel);

    /*- Reference Channels -------------------------------------------------*/
ViStatus _VI_FUNC tktds754_ClearReferenceChannel (ViSession vi, ViConstString channelName);


ViStatus _VI_FUNC tktds754_StoreLimitTemplateToRef (ViSession vi, ViConstString sourceChannel,
                                                    ViConstString refChannel,
                                                    ViReal64 horzTolerance,
                                                    ViReal64 vertTolerance);
ViStatus _VI_FUNC tktds754_StoreWfmToRefChannel (ViSession vi, 
                                                 ViConstString sourceChannel,
                                                 ViConstString refChannel);
    /*- Error Functions ----------------------------------------------------*/
ViStatus _VI_FUNC  tktds754_error_query (ViSession vi, ViInt32 *errorCode,
                                         ViChar errorMessage[]);
ViStatus _VI_FUNC  tktds754_GetErrorInfo (ViSession vi, ViStatus *primaryError, 
                                          ViStatus *secondaryError, 
                                          ViChar errorElaboration[256]);
ViStatus _VI_FUNC  tktds754_ClearErrorInfo (ViSession vi);
ViStatus _VI_FUNC  tktds754_error_message (ViSession vi, ViStatus errorCode,
                                           ViChar errorMessage[256]);
    
    /*- Utility Functions --------------------------------------------------*/

ViStatus _VI_FUNC  tktds754_reset (ViSession vi);
ViStatus _VI_FUNC  tktds754_self_test (ViSession vi, ViInt16 *selfTestResult,
                                       ViChar selfTestMessage[]);
ViStatus _VI_FUNC  tktds754_revision_query (ViSession vi, 
                                            ViChar instrumentDriverRevision[],
                                            ViChar firmwareRevision[]);
ViStatus _VI_FUNC  tktds754_WriteInstrData (ViSession vi, ViConstString writeBuffer); 
ViStatus _VI_FUNC  tktds754_ReadInstrData  (ViSession vi, ViInt32 numBytes, 
                                            ViChar rdBuf[], ViInt32 *bytesRead);

    /*- Masks and Histograms -----------------------------------------------*/
ViStatus _VI_FUNC  tktds754_ConfigureMask (ViSession vi, ViConstString channelSource,
                                           ViBoolean displayEnable,
                                           ViBoolean autoAutoSetEnable,
                                           ViBoolean autoOffsetEnable, 
                                           ViBoolean filterEnable);
ViStatus _VI_FUNC  tktds754_ConfigureMaskCount (ViSession vi, ViBoolean countEnable);
ViStatus _VI_FUNC  tktds754_CreateUserDefinedMask (ViSession vi, ViInt32 mask,
                                                   ViInt32 coordinateSystem, 
                                                   ViInt32 maskSize,
                                                   ViReal64 horizontalArray[],
                                                   ViReal64 verticalArray[]);
ViStatus _VI_FUNC  tktds754_CreateStandardMask (ViSession vi, ViInt32 maskStandard);
ViStatus _VI_FUNC  tktds754_QueryMask (ViSession vi, ViInt32 mask, 
                                       ViInt32 coordinateSystem, 
                                       ViInt32 *maskSize,
                                       ViReal64 horizontalCoordinatesArray[],
                                       ViReal64 verticalCoordinatesArray[]);
ViStatus _VI_FUNC  tktds754_ClearMask (ViSession vi, ViInt32 mask);
ViStatus _VI_FUNC  tktds754_ConfigureHistogram (ViSession vi, ViConstString channelSource,
                                                ViInt32 histogramMode, 
                                                ViInt32 display, 
                                                ViReal64 sizedivs);
ViStatus _VI_FUNC  tktds754_ConfigureHistogramBox (ViSession vi, 
                                                   ViInt32 coordinateSystem,
                                                   ViReal64 leftPosition, 
                                                   ViReal64 topPosition, 
                                                   ViReal64 rightPosition,
                                                   ViReal64 bottomPosition);
ViStatus _VI_FUNC  tktds754_ResetHistogramCount (ViSession vi);
ViStatus _VI_FUNC  tktds754_ResetMaskCount (ViSession vi);
ViStatus _VI_FUNC  tktds754_FetchMaskMeasurement (ViSession vi, ViInt32 mask, 
                                                  ViInt32 *maskHits);
ViStatus _VI_FUNC  tktds754_FetchMaskCountMeasurement (ViSession vi,
                                                      ViInt32 *waveformCount,
                                                      ViInt32 *totalHits);
    
    /*- Utility -------------------------------------------------------------*/
ViStatus _VI_FUNC tktds754_IsInvalidWfmElement (ViSession vi,
                                                ViReal64 elementValue,
                                                ViBoolean *isInvalid);

    /*- Set, Get, and Check Attribute Functions ----------------------------*/
    
ViStatus _VI_FUNC  tktds754_GetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 *value);
ViStatus _VI_FUNC  tktds754_GetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 *value);
ViStatus _VI_FUNC  tktds754_GetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 bufSize, ViChar value[]); 
ViStatus _VI_FUNC  tktds754_GetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession *value);
ViStatus _VI_FUNC  tktds754_GetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean *value);

ViStatus _VI_FUNC  tktds754_SetAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  tktds754_SetAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  tktds754_SetAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  tktds754_SetAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  tktds754_SetAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

ViStatus _VI_FUNC  tktds754_CheckAttributeViInt32 (ViSession vi, ViConstString channelName, ViAttr attribute, ViInt32 value);
ViStatus _VI_FUNC  tktds754_CheckAttributeViReal64 (ViSession vi, ViConstString channelName, ViAttr attribute, ViReal64 value);
ViStatus _VI_FUNC  tktds754_CheckAttributeViString (ViSession vi, ViConstString channelName, ViAttr attribute, ViConstString value); 
ViStatus _VI_FUNC  tktds754_CheckAttributeViSession (ViSession vi, ViConstString channelName, ViAttr attribute, ViSession value);
ViStatus _VI_FUNC  tktds754_CheckAttributeViBoolean (ViSession vi, ViConstString channelName, ViAttr attribute, ViBoolean value);

    /*********************************************************
        Functions reserved for class driver use only.
        End-users should not call these functions.  
     *********************************************************/
ViStatus _VI_FUNC  tktds754_IviInit (ViRsrc resourceName, ViBoolean IDQuery, 
                                     ViBoolean reset, ViSession vi);
ViStatus _VI_FUNC  tktds754_IviClose (ViSession vi);   
                                         
/****************************************************************************
 *------------------------ Error And Completion Codes ----------------------*
 ****************************************************************************/
#define TKTDS754_WARN_INVALID_WFM_ELEMENT              IVISCOPE_WARN_INVALID_WFM_ELEMENT

#define TKTDS754_ERROR_CHANNEL_NOT_ENABLED             IVISCOPE_ERROR_CHANNEL_NOT_ENABLED              
#define TKTDS754_ERROR_UNABLE_TO_PERFORM_MEASUREMENT   IVISCOPE_ERROR_UNABLE_TO_PERFORM_MEASUREMENT    
#define TKTDS754_ERROR_MAX_TIME_EXCEEDED               IVISCOPE_ERROR_MAX_TIME_EXCEEDED
#define TKTDS754_ERROR_NOT_VALID_FOR_MODEL             (IVI_SPECIFIC_ERROR_BASE + 1)
#define TKTDS754_ERROR_OPTION_NOT_INSTALLED            (IVI_SPECIFIC_ERROR_BASE + 2)

/**************************************************************************** 
 *---------------------------- End Include File ----------------------------* 
 ****************************************************************************/
#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif
#endif /* __TKTDS754_HEADER */
