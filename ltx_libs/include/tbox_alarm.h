/* 
 *                   tbox_alarm.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TBOX_ALARM.H -- Alarms type, address, and macro defs for generic TM's
 *                  ************************************************
 *                  ****   Used by tm_tbox alarm routines only  ****
 *                  ************************************************
 *
 * Revision: 
 *
 * 1999-03-11   rtp     VXWORKS ie PPC603 requires different alarm addresses
 *  10-05-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  06-28-88    pbr     Generated initial for tm_alarms.h. 
 *  01-22-90    yur     Changed macros BF_BIT and BF_ELEM
 *                          to improve speed.
 *  07-23-90    SKIP    Changed value of MASK_SEGMENT from 0xFF800 to 0xF800, and
 *                          the value of MASK_INDEX from 0x007F to 0x07FF. These changes
 *                          allow fault and alarm values up to 2047, need for DP drivers.
 */

#ifndef TBOX_ALARM_H
#define TBOX_ALARM_H 

#include "include/ltx_std.h"

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
	
#ifdef VXWORKS
#include "../../PowerPCsupport/processorSupport.h"
#endif

/*******************************
*****   GLOBAL Constants   *****
*******************************/

#define  SET                    YES
#define  CLEAR                  NO

/*
 *         For Bit Field Declarations
 */
#define  TM_LBITS               32   /*  Number of bits in a LWORD.  */          
#define  TM_NUM_FIELD_ELEMENTS  2      /*  Number of LWORD need to complete the
                                                                   bit field.  */
#define  TM_BIT_FIELD_SIZE      TM_NUM_FIELD_ELEMENTS * TM_LBITS  /*  Number of
                                                        bits available for use */

/*******************************************
*****  Hardware Addresses Declaration  *****
*******************************************/

#ifndef  SIM

#ifdef VXWORKS

#define CLR_A_RESET_ADR      VOLATILE (WORD *)( CBUS_BASE16 + 0x00C0000E )
#define SET_ALARM_ADR        VOLATILE (WORD *)( CBUS_BASE16 + 0x00C00010 )
#define CLR_ALARM_ADR        VOLATILE (WORD *)( CBUS_BASE16 + 0x00C00012 )
#define RD_CLR_ALARM_ADR     VOLATILE (WORD *)( CBUS_BASE16 + 0x00C00014 )

#elif SUN_TCOS

#define CLR_A_RESET_ADR      VOLATILE (WORD *)( pVmeOffset + 0x00C0000E )
#define SET_ALARM_ADR        VOLATILE (WORD *)( pVmeOffset + 0x00C00010 )
#define CLR_ALARM_ADR        VOLATILE (WORD *)( pVmeOffset + 0x00C00012 )
#define RD_CLR_ALARM_ADR     VOLATILE (WORD *)( pVmeOffset + 0x00C00014 )

#else

#define CLR_A_RESET_ADR       (WORD *)0xC0000E
#define SET_ALARM_ADR         (WORD *)0xC00010
#define CLR_ALARM_ADR         (WORD *)0xC00012
#define RD_CLR_ALARM_ADR      (WORD *)0xC00014

#endif

#else

#define CLR_A_RESET_ADR       (&alarm_regs.reset_clear)
#define SET_ALARM_ADR         (&alarm_regs.set_hold)
#define CLR_ALARM_ADR         (&alarm_regs.reset_hold)
#define RD_CLR_ALARM_ADR      (&alarm_regs.read_alarm)

/*  ALARM Interface Shadow Register definitions (simulater only)
 */


typedef struct
    { 
    WORD   reset_clear ALIGN_WORD;
    WORD   set_hold ALIGN_WORD;
    WORD   reset_hold ALIGN_WORD;
    WORD   read_alarm ALIGN_WORD;
    } ALARM_REGS; 


extern "C" {
extern  ALARM_REGS     alarm_regs;
};

#endif

/****************************************
*****   GLOBAL MACRO Declarations   *****
****************************************/

          /*
           *    Used to generate the proper index for the array Bit Field strategy.
           */
/*#define  BF_BIT( b_no )     (b_no % TM_LBITS)*/
#define BF_BIT( b_no )    (b_no & 0x1F)
/*#define  BF_ELEM( b_no )    (TM_NUM_FIELD_ELEMENTS - 1 - b_no/TM_LBITS)*/
#define BF_ELEM( b_no )     (TM_NUM_FIELD_ELEMENTS - 1 - (b_no >> 5))

#define  SET_LBIT( b_no )   (LWORD)( b_no < 32? 1 << b_no : 0 )

          /*
           *    Used for manipulation of alarm status codes
           */
#define  MASK_SEGMENT    0xF800  /*  Covers only the error code segment bits */

          /*
           *    Used to insure the extraction of the Segment bit flag
           */
#define  SEGMENT_TYPE( stat_code ) (WORD)((LWORD)MASK_SEGMENT & (LWORD)stat_code)


#define  MASK_INDEX      0x07ff  /*  Covers only the error code index numbers */

          /*
           *    Used to insure the extract of the index number from the status code
           */
#define  STAT_CODE_INDEX( stat_code ) (WORD)((LWORD)MASK_INDEX & (LWORD)stat_code)

          /*
           *    Used to insure the array index associated with the status code
           */
#define  ARRAY_INDEX( stat_code )     STAT_CODE_INDEX( stat_code ) - 1

          /*        Used to set transient alarms
           *   Hold Alarm Latch is cleard only if there are no permanent alarms
           *   pending .
           */
#define  RESET_CLEAR_ALARM_LATCH   *CLR_A_RESET_ADR = 1
#define  SET_HOLD_ALARM_LATCH      *SET_ALARM_ADR = 1
#define  RESET_HOLD_ALARM_LATCH    *CLR_ALARM_ADR = 1
#define  READ_ALARM_LATCHES        *RD_CLR_ALARM_ADR = 1

#define  SET_T_ALARM()              SET_HOLD_ALARM_LATCH;       \
                                    if( pending_p_alarms == 0 ) \
                                       RESET_HOLD_ALARM_LATCH

          /*
           *    Used to set the permanent alarm
           */
#define  SET_P_ALARM()              SET_HOLD_ALARM_LATCH

          /*
           *    Used to clear the read alarm latch
           */
#define  READ_CLEAR_ALARM_LATCH()   (*RD_CLR_ALARM_ADR & BIT1)

          /*
           *    Used to reset the hardware alarm
           */
#define  CLR_TC_ALARM_FLAG()        RESET_CLEAR_ALARM_LATCH


/*******************************************
*****   GLOBAL Structures Declaration  *****
*******************************************/



typedef union
{
    struct
    {
  BITFIELD2(    /* Linux Endian issue */
        WORD     module ALIGN_WORD;,     /* module code */
        WORD     code ALIGN_WORD;       /* module specific error */
       )
    } s ALIGN_WORD;

    LWORD all ALIGN_WORD;               /* used for testing for specific value */
} TM_STATUS_TYPE;




typedef struct
{
    LWORD  size ALIGN_WORD;                 /* Number of bits in the bit field    */
    LWORD  bit_field[TM_BIT_FIELD_SIZE] ALIGN_WORD;  /*  Bit fields               */
}TM_BIT_FIELD, *TM_BIT_FIELD_PTR;





typedef struct
{
    LWORD  tc_flags ALIGN_WORD;            /* Flags to tell TC what to do about the fault */
}TM_FAULT, *TM_FAULT_PTR;



#ifdef PIN_BASED



   typedef struct     /* For Pin based TM's. */
   {
       LWORD  tc_flags ALIGN_WORD;            /* flags to tell TC what to do about the fault */
#ifdef VXWORKS
       LWORD  alarm_flags;                    /* Alarm mask and upgrade flags */
#else
       WORD   alarm_flags ALIGN_WORD;         /* Alarm mask and upgrade flags                */
#endif
       LWORD  chan_set ALIGN_WORD;            /* Set of channels alarming                    */
       LWORD  chan_mask ALIGN_WORD;           /* Channels to ignore alarms on                */
       LWORD  upgrade_set ALIGN_WORD;         /* Set of channels with upgraded alarms        */
   }TM_ALARM, *TM_ALARM_PTR;



#else



   typedef struct     /* For Non Pin based TM's. */
   {
       LWORD  tc_flags ALIGN_WORD;            /* Flags to tell TC what to do about the fault */
#ifdef VXWORKS
       LWORD  alarm_flags;                    /* Alarm mask and upgrade flags */
#else
       WORD   alarm_flags ALIGN_WORD;         /* Alarm mask and upgrade flags       */
#endif
   }TM_ALARM, *TM_ALARM_PTR;



#endif 


#endif
