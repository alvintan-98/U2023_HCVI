/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987-1994, LTX Corporation
 *
 *
 *  TM_EVENTS.H --  contains structures for generic TM's
 *
 *  Assumes :
 *      "include/tm_timer_macros.h"
 *      
 *  Revision: 
 *
 *	97/11/17   pk	    remove definitions contained in tm_timer.h
 *      10/05/94   bkd      Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                              struct alignment on SUNs.
 *      11/05/91    tga     Deleted IMPORT references - now included in .ph
 *                          files as part of ANSIfication.
 *      02/08/91    pk      convert to Microtec Compiler
 *  	06/22/87 	DAW  	copied event structures from ap.h
 *      10/20/87 	DB   	added defines of numeric constants
 *      01/24/89    DST     Changed event subroutines to macros here
 *      03/21/89    pbr     Added elements 'int_range_no', 'int_cnt' &
 *                              'exec_low_int' to  MEAS_REC
 *      07/05/89    blk     fixed paul's macro problems.
 *      12/15/89    DST     Added conditional define of TIMER_BASE
 *      
 */


#ifndef TM_EVENTS_H
#define TM_EVENTS_H

#include "include/ltx_std.h"

/*-----  Structures used in events processing  -----*/



typedef struct
    {
    WORD     options ALIGN_WORD;             /* Options word of measure          */
    WORD     size ALIGN_WORD;                /* # of channels in set             */
    WORD     int_range ALIGN_WORD;           /* integration range for LI meas    */
    WORD     int_range_no ALIGN_WORD;        /* integration range hardware index */
    WORD     int_cnt ALIGN_WORD;             /* integration range Seq count      */
    OLD_BOOL     exec_low_int ALIGN_WORD;        /* Extended Low I operations Flag   */
    LWORD    chset ALIGN_WORD;               /* Channel set to operate on        */
    WORD     lvar_no ALIGN_WORD;             /* Index into lvars[] table         */
    } MEAS_REC;






typedef struct event_rec
    {
    WORD             *ap_store ALIGN_WORD;   /* Ptr to Action Packet to execute*/
    MEAS_REC         *measure ALIGN_WORD;    /* Values of measurement          */
    struct event_rec *next ALIGN_WORD;       /* Linked list pointer            */
    } EVENT_REC;




/*-----  Constants used in events processing  -----*/

/**************************************************************/
/************************  EVENT DATA VALUES   ****************/
/**************************************************************/
            
#define EVENT_INT               0x80
#define EVENT_DIG               0x80
#define EVENT_MEAS              0x04
#define EVENT_2ND_RANK          0x02
#define EVENT_2ND_VI_HOLD       0x01
#define TM_NO_ACTIVE_EVENTS     128
   

/*-----  Macros used in events processing  -----*/

#define ENABLE_EVENTS()				   SET_PCDR_PM_EVENT_ENB( ENABLE )

#define DISABLE_EVENTS()    		   SET_PCDR_PM_EVENT_ENB( DISABLE )

#define ENABLE_EVENT_LATCH()    	   SET_PGCR_H34_ENABLE( ENABLE )

#define DISABLE_EVENT_LATCH()   	   SET_PGCR_H34_ENABLE( DISABLE )

/*
#define ENB_EVENT_INTRP()              SET_PBCR_ENABLE()

#define DIS_EVENT_INTRP()              SET_PBCR_DISABLE()
*/

#define ENB_EVENT_INTRP()     {(*(BYTE *)(TMR_PBCR)  = 0x03); EIEIO_SYNC;}
#define DIS_EVENT_INTRP()     {(*(BYTE *)(TMR_PBCR)  = 0x00); EIEIO_SYNC;}

#define EVENT_LATCHED()         	   GET_PSR_H3S()

#define READ_LATCHED_EVENT()          (BYTE)GET_PBDR()

#define SELECT_PM_EVENT_PAGE( page )  SET_PADR_PM_RAM_PAGE( page )

#define ENB_TC_EVENTS()      {( PM_EVENT_CTRL = PM_EVENT_ENB | PM_ADR_EVT); EIEIO_SYNC;}
#define DIS_TC_EVENTS()       {(PM_EVENT_CTRL = PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define ENB_TM_EVENT_RAM()    {(PM_EVENT_CTRL = PM_EVENT_CLR | PM_ADR_TM); EIEIO_SYNC;}

#define ENB_EVENT_LATCH()              ENABLE_EVENT_LATCH()


#define ENABLE_EVENT_INTERRUPTS()\
    {\
    set_h3_int_vec (_evt_int);\
    SET_PBCR_SVCRQ_ENB( ENABLE );\
    EIEIO_SYNC; \
    }

#define DISABLE_EVENT_INTERRUPTS()\
    {\
    set_h3_int_vec ( ill_h3 );\
    SET_PBCR_SVCRQ_ENB( DISABLE );\
    EIEIO_SYNC; \
    }
                                   
#define TM_ACCESS_EVENT_RAM()\
    {\
    DISABLE_EVENTS();\
    SET_PCDR_PM_MEM_ENB( TM_TO_PM_RAM );\
    EIEIO_SYNC; \
    }                                  

#define PM_ACCESS_EVENT_RAM()\
    {\
    DISABLE_EVENTS();\
    SET_PCDR_PM_MEM_ENB( PM_TO_PM_RAM );\
    EIEIO_SYNC; \
    }
  /*-----  NON STRUCTURE BASED ADDRESS DEFINITION  -----*/        

#define PM_EVENT_CTRL       *(BYTE *)(TMR_PCDR)

#ifdef OBSOLETE
#ifndef  TIMER_BASE
#define  TIMER_BASE     0xEC0000
#endif

#define  TMR_PGCR       0xEC0001
#define  TMR_PSRR       0xEC0003
#define  TMR_PADDR      0xEC0005
#define  TMR_PBDDR      0xEC0007
#define  TMR_PCDDR      0xEC0009
#define  TMR_PIVR       0xEC000B
#define  TMR_PACR       0xEC000D
#define  TMR_PBCR       0xEC000F
#define  TMR_PADR       0xEC0011
#define  TMR_PBDR       0xEC0013
#define  TMR_PAAR       0xEC0015
#define  TMR_PBAR       0xEC0017
#define  TMR_PCDR       0xEC0019
#define  TMR_PSR        0xEC001B
#define  TMR_NULL0      0xEC001D
#define  TMR_NULL1      0xEC001F
#define  TMR_TCR        0xEC0021
#define  TMR_TIVR       0xEC0023
#define  TMR_NULL2      0xEC0025
#define  TMR_CPRH       0xEC0027
#define  TMR_CPRM       0xEC0029
#define  TMR_CPRL       0xEC002B
#define  TMR_NULL3      0xEC002D
#define  TMR_CNTRH      0xEC002F
#define  TMR_CNTRM      0xEC0031
#define  TMR_CNTRL      0xEC0033
#define  TMR_TSR        0xEC0035

#endif	/* OBSOLETE */

#endif	/* TM_EVENTS_H */




