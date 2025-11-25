/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1997 LTX Corporation
 *
 *
 *  sms_status.h -- 
 *
 * Revision History:
 *
 *  03-08-13    jvf     SPR 76468 - added SMS_TIME_SAMPLES for measure delay
 *  01-04-04    jvf     LTXun13628 - included Triangle parameters into PREP_SRC
 *  00-09-27    pssm    LTXun09372 - created constants 'SMS_ANALOG_LOOPBACK' and 'SMS_PINCARD_LOOPBACK'
 *  00-05-12    yam     LTXun10958 - added source attenuator entry to SD.
 *  00-02-08    pssm    SPR LTXun08049 - added field 'commonModeInUse'  to
 *                      structs PREP_SRC and PREP_MSR.
 *  98-06-08    rice    Add internal status.
 *  98-06-01    rice    Phase 2 using switches.
 *  98-04-15    rice    Aligned structures by multiples.
 *
 */  


#ifndef SMS_STATUS_H
#define SMS_STATUS_H

#include "include/sms.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


      /*-----------------------------------------*/
      /** add following constant in sms.h LATER **/
      /** sms.h is currently checked out by gjr **/
      /*******************************************/
#define SMS_TAG_SIZE            (33)
#define SMS_MAX_NAME_LEN        (80)
#define SMS_MAX_MSG_LEN         (2048)
#define SMS_MSG_LINE_LEN        (256)

#define SMS_TIME_UNDEF          (0)
#define SMS_TIME_ONCE           (1)
#define SMS_TIME_SEC            (2)
#define SMS_TIME_UTPS           (3)
#define SMS_TIME_ETERNAL        (4)
#define SMS_TIME_SAMPLES        (5)

/* bits in the connections field of the  SMS_MAIN_STATUS_BUF struct */
#define SMS_CONN_SRC            (0x0001)
#define SMS_CONN_MSR            (0x0002)
#define SMS_CONN_AP_SRC         (0x0004)
#define SMS_CONN_AP_MSR         (0x0008)
#define SMS_CONN_AP_PRESENT     (0x0010)
#define SMS_ANALOG_LOOPBACK     (0x0020)
#define SMS_PINCARD_LOOPBACK    (0x0040)

/* action fifo status on sms distribution board */
#define SMS_DIST_ACTION_FIFO_EMPTY  (0x01)
#define SMS_DIST_ACTION_FIFO_PEMPTY (0x08)
#define SMS_DIST_ACTION_FIFO_FULL   (0x10)
#define SMS_DIST_ACTION_FIFO_PFULL  (0x80)

/*---------------------------------------------------------------*/
/*----------    SMS DISTRIBUTIOIN BOARD Status Info   -----------*/
/*---------------------------------------------------------------*/

       typedef struct
           {
/* 8 */    DOUBLE  clock_rate;
/* 4 */    FLOAT   clock_flt_rate;
/* 2 */    WORD    clock_line_num;
/* 2 */    WORD    clock_source;
/* 2 */    WORD    clock_status;
/* 2 */    WORD    pad_for_quadword[3];       	/** pad struct to highest multiple **/
/* 8 */    } CLK_STATUS; /* size is 24 bytes */

      
       typedef struct
           {
/* 8 */    CLK_STATUS  clk_line_1;
/* 8 */    CLK_STATUS  clk_line_2;
/* 4 */    LWORD       action_fifo_status;
/* 4 */    LWORD       pad;
/* 8 */    } SMS_DIST_BOARD_STATUS; /* size is 56 bytes */


/*-----------------------------------------------------*/
/*----------    SMS STATUS Info Structure   -----------*/
/*-----------------------------------------------------*/

       typedef struct
           {
/* 4 */    FLOAT   src_seq_mem;
/* 4 */    FLOAT   mea_seq_mem;
/* 4 */    FLOAT   src_wfm_mem;
/* 4 */    FLOAT   mea_wfm_mem;
/* 4 */    } MEMORY_STATUS; /* size is 16 bytes */

typedef struct
           {
/* 4 */    FLOAT       ampl;
/* 4 */    FLOAT       freq;
/* 4 */    FLOAT       phase;
/* 4 */    } AFP_SRC; /* size is 12 bytes */
    
typedef struct
           {
/* 4 */    FLOAT       filter;
/* 4 */    FLOAT       maxVolts;
/* 4 */    FLOAT       maxFreq;
/* 4 */    FLOAT       offset;
/* 4 */    FLOAT       commonModeInUse;
/* 4 */    FLOAT       duration;
/* 4 */    FLOAT       samples;
/* 4 */    FLOAT       sampRate;
/* 4 */    FLOAT       rampStart;
/* 4 */    FLOAT       rampEnd;
/* 4 */    FLOAT       triangleStart;
/* 4 */    FLOAT       triangleEnd;
/* 4 */    FLOAT       trianglePeakSample;
/* 4 */    LWORD       sourceDiv;
/* 4 */    AFP_SRC     afp[MAX_TONE_COUNT];
/* 2 */    WORD        tones;
/* 2 */    WORD        durType;
/* 2 */    WORD        analogType;
/* 2 */    WORD        sequence;
/* 1 */    TEXT        name[SMS_TAG_SIZE];
/* 1 */    TEXT        arb_name[SMS_TAG_SIZE];
/* 1 */    TEXT        output[10];
/* 1 */    TEXT        status[8];
/* 1 */    TEXT        type[6];
/* 1 */    TEXT        sampType[6];
/* 4 */    } PREP_SRC; /* size is 544 bytes */

typedef struct
           {
/* 4 */    FLOAT       filter;
/* 4 */    FLOAT       maxVolts;
/* 4 */    FLOAT       maxFreq;
/* 4 */    FLOAT       offset;
/* 4 */    FLOAT       commonModeInUse;
/* 4 */    FLOAT       samples;
/* 4 */    FLOAT       sampRate;
/* 4 */    FLOAT       delay;
/* 4 */    LWORD       measureDiv;
/* 4 */    LWORD       sampleDiv;
/* 2 */    WORD        tones;
/* 2 */    WORD        analogType;
/* 2 */    WORD        delayType;
/* 2 */    WORD        sequence;
/* 1 */    TEXT        name[SMS_TAG_SIZE];
/* 1 */    TEXT        output[9];
/* 1 */    TEXT        status[8];
/* 1 */    TEXT        termination[8];
/* 1 */    TEXT        sampType[4];
/* 4 */    } PREP_MSR; /* size is 108 bytes */

typedef struct
           {
/* 4 */    FLOAT       gate_terminator;
/* 4 */    LWORD       src_div;
/* 4 */    LWORD       msr_div;
/* 4 */    LWORD       sample_div;
/* 4 */    LWORD       gate_status;
/* 2 */    WORD        sample_clk_line;
/* 2 */    WORD        src_clk_line;
/* 2 */    WORD        msr_clk_line;
/* 2 */    WORD        pad;
/* 4 */    } CLK_SETTINGS; /* size is 28 bytes */

typedef struct
           {
/* 2 */    WORD        units ;
/* 4 */    FLOAT       attenuation ;
/* 4 */    } ATTEN_SETTINGS; /* size is 6 bytes */

/*-------------------------------------------------------------*/
/*----------    SMS main status Display Structure   -----------*/
/*-------------------------------------------------------------*/

       typedef struct
           {
/* 4 */    CLK_SETTINGS     clk;
/* 4 */    PREP_SRC         src;
/* 4 */    PREP_MSR         msr;
/* 4 */    MEMORY_STATUS    percent_used;
/* 2 */    WORD             sms_num;
/* 2 */    WORD             connections;
/* 4 */    ATTEN_SETTINGS   attenuations;
/* 4 */    } SMS_MAIN_STATUS_BUF; /* size is 646 bytes */

/*----------------------------------------------------------*/
/*----------    SMS Compiler Message Structure   -----------*/
/*----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048];
/* 2 */    } SMS_COMPILER_MSGS_BUF; /* size is 2052 bytes */


/*-----------------------------------------------------------*/
/*----------    SMS Pattern (Compiled) Messages   -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048 * 8];
/* 2 */    } SMS_PATTERN_STATUS_BUF; /* size is 2048 * 8 + 4 bytes */


/*-----------------------------------------------------------*/
/*----------    SMS ACTION LINE INFO              -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  src_action_line;
/* 2 */    WORD  msr_action_line;
/* 2 */    WORD  pad;
/* 2 */    } SMS_ACTION_STATUS_BUF; /* size is  8 bytes */


/*-----------------------------------------------------------*/
/*------------------    SMS PM Messages   -------------------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048];
/* 2 */    } SMS_PM_MSGS_BUF; /* size is 2052 bytes */

/*-----------------------------------------------------------*/
/*---------    SMS Cal Factor Message Structure   -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048];
/* 2 */    } SMS_CALFACT_MSGS_BUF; /* size is 2052 bytes */

/*-----------------------------------------------------------*/
/*----------    SMS Stored State Message Structure   -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 2 */    WORD  sms_num;
/* 2 */    WORD  msgLength;
/* 1 */    TEXT  messages[2048];
/* 2 */    } SMS_STATE_MSGS_BUF; /* size is 2052 bytes */

/*-----------------------------------------------------------*/
/*----------    SMS Internal Message Structure   -----------*/
/*-----------------------------------------------------------*/

       typedef struct
           {
/* 4 */    LWORD  analogType;
/* 176 */    LWORD  digital_bd_reg[MAX_REGISTER_COUNT];    /** 4*44 = 176 **/
/* 70 */   WORD   hs_analog_bd_reg[MAX_HS_ANALOG_REG];   /** 2*35 = 70 **/
/* 58 */   WORD   hr_analog_bd_reg[MAX_HR_ANALOG_REG];   /** 2*29 = 58 **/
/* 2 */    WORD   sms_num;
/* 2 */    WORD   msgLength;
/* 4 */    } SMS_INTERNAL_MSGS_BUF; /* size is 136  bytes */


/*******************/
/*** Status Type ***/
/*******************/
 
#define SMS_MAIN_STATUS                 (1)
#define SMS_PATTERN_STATUS              (2)
#define SMS_COMPILER_MSGS               (3)
#define SMS_PM_STATUS                   (4)
#define SMS_CALFACT_STATUS              (5)
#define SMS_STR_STATE_STATE             (6)
#define SMS_INTERNAL_STATUS             (7)
#define SMS_ACTION_STATUS               (8)


/********************************/
/*** Action Packet Structures ***/
/********************************/

       typedef struct 
           {
/* 2 */    WORD    sms_number;      /* sms number                */
/* 2 */    WORD    status_type;     /* requested status messages */
/* 2 */    WORD    status_size;     /* requested status size     */
/* 2 */    } SMS_APK_STRUCT; /* size is 6 bytes */


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    }
#endif

    
#endif /* SMS_STATUS_H */
