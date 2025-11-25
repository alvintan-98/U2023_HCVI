#ifndef GLOBAL_OPCODES_H
#define GLOBAL_OPCODES_H
/*******************************************************************************
 *             Copyright 1990, LTX Corporation, Westwood, MA
 *
 *  include/global_opcodes.h    --  Global TM Opcodes for General
 *                                  Purpose Functions.
 *******************************************************************************
 */

/*******************************************************************************
 *
 *
 * REVISION HISTORY:
 *
 *  02-04-08    phud    Removed ALIGN_WORD macros from structure defs.
 *  98-11-06    bobg    Added global opcode: TM_ACTIVE_SITES
 *  98-07-31    bobg    Added global opcode: TM_LOAD_PINMAP
 *  97-01-02    pk      add new global opcode: TM_LOAD_BOOTROMS (PPC only)
 *  97-12-31    pk      add new global opcode: TM_GET_ARCHITECTURE
 *  95-10-16    bnk     Added new global cookie: CK_CLR_ALL_ALARM_FLT
 *  10/05/94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  11/11/93    pk      SPR #2807 - add cookie for reporting alarms with their
 *                          associated channel list
 *  06-24-92    tga     Added CK_RESTORE_TH_STATE & CK_CLEAR_ALARMS.
 *  10-12-90    FLB     Added TM_VALIDATE_CONFIG to support MS configuration
 *                          problem which cannot be identified at load time.
 *  09-25-90    FLB     Added TM_CHAN_CONFIG to support High Voltage Digital Pins, etc.
 *                      Added TM_CHAN_CONFIG_T to describe the format of the action
 *                          packet for the new command.
 *  03-15-90    FLB     Added TM_CONFIGURATION, ALLOT_MEM_PCT_BASE and
 *                          MEM_ALLOTMENT(tot,pct).
 *  03-09-90    ALEX    Added TM_ALLOT_SS, TM_ALLOT_MEM  and, TM_ALLOT_PINS.
 *  11-17-88    DAW     Added TM_SET_DEBUG_FLAG opcode.
 *  11-17-88    Dean    Added function names in comments for global cookies
 *  08-03-88    Sumi    Added TM_SET_ACTIVE_HEAD and TM_ASSIGN_HEAD Opcodes.
 *******************************************************************************
 */

/*******************************************************************************
 *
 *  GLOBAL_OPCODES.H
 *
 *      The opcodes in this set are RESERVED:  that is, no TM may
 *      legally use one of them for a function which is specific to
 *      itself.  The Cadence compiler will not generate one of these
 *      opcodes for any given TM within one of its test statements.
 *      
 *      These opcodes serve three purposes.  First, for software which
 *      must deal with many TMs, only this header file need be 
 *      included to get the correct command code.  E.g., the hardware 
 *      status display module does not need ap_opcodes.h, pm_opcodes.h, 
 *      etc., since it will only always send the RESERVED OPCODE 
 *      TM_RPT_STS_BIG to any TM.  This does not imply that the status 
 *      reporting code for any TM must be the same, only that the 
 *      necessary opcode is.
 *      
 *          Second, for those functions which can be described to any
 *      TM with the same parameters, these opcodes may be put in
 *      Action Packets which may be broadcast simultaneously to a list
 *      of TMs.
 *      
 *          Finally, for those functions which require NO parameters
 *      it suffices to send them as COOKIEs, which cuts down on the
 *      transmission of data significantly and is less restrictive in
 *      the handshaking, requiring only COOK_RDY, and not AP_RDY from
 *      the TM list.
 *      
 *          Each TM should allocate the positions 0..TM_MAX_GLOBAL_OP
 *      in their AP Dispatcher tables for the RESERVED OPCODES, and
 *      implement a cookie driver with positions 0..TM_MAX_GLB_COOK for
 *      the RESERVED COOKIEs.
 *
 *******************************************************************************
 */
#include "ltx_std.h"

/* RESERVED COOKIES
 */
#define CK_BAD_COOKIE            0   /* ill_opcode */
#define CK_RPT_ROM_VERS          1   /* rpt_rom_vers */
#define CK_RPT_DRVR_VERS         2   /* rpt_drvr_vers */
#define CK_RPT_BLD_DATE          3   /* rpt_bld_date */
#define CK_REINITIALIZE          4   /* reinitialize */
#define CK_EXIT_DRIVER           5   /* exit_driver */
#define CK_EV_RAM_CLEAR          6   /* clr_events */
#define CK_EV_ENABLE             7   /* enb_event */
#define CK_EV_DISABLE            8   /* dis_event */
#define CK_GATE_ON               9   /* gate_on */
#define CK_GATE_OFF             10   /* gate_off */
#define CK_TM_RD_ALARMS         11   /* tm_rd_alarms */
#define CK_ALARM_OPEN_ACK       12   /* nop_opcode */
#define CK_ALARM_CLOSE_ACK      13   /* nop_opcode */
#define CK_FAIL_CLEAR           14   /* nop_opcode */
#define CK_RESTORE_TH_STATE     15   /* th_restore_state */
#define CK_CLEAR_ALARMS         16   /* clear_software_alarms */
#define CK_RD_ALARMS_CHANNELS   17   /* return alarms with offending channels */
#define CK_CLR_ALL_ALARM_FLT    18   /* clear_all_alarm_fault */
#define CK_LAST_GLB_CKY         19   /* nop_opcode */
#define CK_MAX_GLB_CKY          31   /* nop_opcode */

/*  RESERVED OPCODES
 */
/*  Very Generic
 */
#define TM_BAD_OPCODE        0
#define TM_EOAP              1
#define TM_EXEC_COOKIE       2
#define TM_SET_WORD          3
#define TM_SET_LWORD         4
#define TM_SET_FLOAT         5
#define TM_SET_DOUBLE        6
#define TM_SET_ARRAY         7
#define TM_READ_WORD         8
#define TM_READ_LWORD        9
#define TM_READ_FLOAT       10
#define TM_READ_DOUBLE      11
#define TM_READ_ARRAY       12
#define TM_RPT_STS_BIG      13
#define TM_RPT_STS_HUGE     14
#define TM_LOAD_CODE        15
#define TM_EXEC_CODE        16

/*  System Setup Information, etc
 */
#define TM_SET_LINE_FREQ    17
#define TM_SET_CTRL_NO      18
                                      
/* Alarm & Fault Functions
 */
#define TM_ALARM_CLEAR      19
#define TM_ALARM_READ       20
#define TM_ALARM_ENABLE     21
#define TM_ALARM_DISABLE    22
#define TM_ALARM_IGNORE     23
#define TM_ALARM_UPGRADE    24
#define TM_FAULT_DNGRADE    25
#define TM_ALARM_SET        26

/* Event Functions
 */
#define TM_EV_CLEAR         27
#define TM_EV_LIST_CLEAR    28
#define TM_EV_PREPARE_TO    29

/*  PM Clock Line Functions
 */
#define TM_PMCLK_ENABLE     30
#define TM_PMCLK_DISABLE    31
#define TM_PMCLK_DRIVE      32
#define TM_PMCLK_RELEASE    33
#define TM_PMCLK_CONNECT    34
#define TM_PMCLK_DISCONN    35

/* System Interconnect Functions
 */
#define TM_MX_CONN_LINE     36
#define TM_MX_DSCON_LINE    37
#define TM_MX_CONN_PIN      38
#define TM_MX_DSCON_PIN     39

/* Stored Action Packet Functions
 */
#define TM_STORE_AP         40
#define TM_STORE_STATE      41
#define TM_RESTORE_STATE    42
#define TM_XEQ_STORED_AP    43

/* Active head functions
 */
#define TM_SET_ACTIVE_HEAD  44
#define TM_ASSIGN_HEAD      45 

/*  Debug flag Functions
 */
#define TM_SET_DEBUG_FLAG   46

/*  Allot Hardware Functions (Reserve Statement)
 */
#define TM_ALLOT_SS         47
#define TM_ALLOT_MEM        48
#define TM_ALLOT_PINS       49

/* Hardware configuration functions
 */
#define TM_CONFIGURATION    50
#define TM_CHAN_CONFIG      51
#define TM_VALIDATE_CONFIG  52

/* opcodes added as a result of PowerPC / vxWorks driver implementation */
#define TM_GET_ARCHITECTURE 53
#define TM_LOAD_BOOTROMS    54	/* VXWORKS based TM's only */

/* Pinmaps and multisite messages */
#define TM_LOAD_PINMAP      55
#define TM_ACTIVE_SITES     56

/* TM inventory global opcodes */
#define TM_IU_INVENTORY_FUNCTIONS  57

/* TM Baselines */
#define TM_BASELINE_FUNCTIONS   58

/* Directed calibration */
#define TM_DIRECTED_CAL_FUNCTIONS 59

#define TM_LAST_GLB_OP      59

/* NOTE: We are getting near the end of our global opcodes.
 *       This is not necessarily a problem if we use a single
 *       global opcode and then branch from there.  The performance
 *       hit from putting a second specifier should be minimal.
 */

/*  All codes up to and including TM_MAX_GLOBAL_OP are
 *  reserved for this function.  Individual driver opcodes
 *  may begin with (TM_MAX_GLOBAL_OP + 1)
 */
#define TM_MAX_GLOBAL_OP    63

/* Since the data supplied with the TM_ALLOT_MEM opcode contains an integer which
 * is meant to represent a percentage, the following macro can be used to calculate
 * the requested amount of memory based upon the given total available for sharing.
 * This is done so that the syntax may change to allow a floating point percentage
 * in the future without having to alter each TM individually.  Only this macro need
 * be changed to account for the shift in fixed point precision of the WORD sent
 * in the function packet.
 */
#define ALLOT_MEM_PCT_BASE  100
#define MEM_ALLOTMENT(tot,pct)  ((tot * pct) / ALLOT_MEM_PCT_BASE)


typedef struct
    {
    WORD    which_mem ;
    WORD    mem_type ;
    WORD    mem_pct ;
    } TM_ALLOT_MEM_T;


/* In order for the TM_CHAN_CONFIG command to be generic, its format must be described
 * here in a manner which allows others to use it generically.  The opcode shall be
 * followed by a word indicating the number of TM_CHAN_CONFIG_T records follow it.  If
 * this word is 0 then there are none.  The TM is expected to drive its interpretation
 * of the action packet using this number.
 * Each TM_CHAN_CONFIG_T is meant to describe the type of a contiguous group of 
 * channels.  The value placed in the 'chan_type' field is therefore TM specific.
 */

typedef struct
    {
    WORD    first_chan ; /* first channel in group being described     */
    WORD    last_chan ;  /* last channel in group being described      */
    WORD    chan_type ;  /* type of channel which describes this group */
    } TM_CHAN_CONFIG_T;


/* In order for the TM_VALIDATE_CONFIG command to be generic, its format must
 * allow it to be gobbled in a generic manner regardless of what data it might
 * need to contain for a particuler TM.
 * The format will be that it will contain a single WORD indicating the number of
 * WORDs of configuration data which follow.
 */

/*linked list structure used to build the config_tm action packet*/

typedef struct
    {
    TM_CHAN_CONFIG_T card_type  ;
    VOID            *next  ;
    } TM_CC_T_LIST;



#endif /* GLOBAL_OPCODES_H */
