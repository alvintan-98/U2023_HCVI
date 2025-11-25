/*  cmds.h  - header file which defines of all subsystem cmd codes used
 *            by all other cmd codes and the general commands with their 
 *            corresponding data structures.
 */
/*
 *          Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *          nothing
 * 
 *  Revision History:   
 *
 *  02-05-15    phu     Disabled ALIGN_WORD/ALIGN_BYTE macros in struct defs.
 *  00-10-10    jjl     Added partial powerup support
 *  00-01-27    jhj     LTXun07690: Added general no-op command.
 *  99-11-05    stp     Added CMD_ENVIF_KILL_ENG_MODE_TOOLS request and its reply.
 *  99-10-19    yux     Added MTP_(R_)PROGRAM_CHANGED to tell is a program is changed
 *  98-08-21    jcp     Added more ENVIF commands for site information.
 *  98-07-06    jcp     Added INTERRUPT commands for ev_interrupt_daemon.
 *  98-04-23    CEA     Added ENVIF_SPAWN_TOOL command
 *  98-04-20    CEA     Added ENVIF_BREAK/TRACE/DATALOG/OVERRIDE commands
 *  98-03-24    jrm     Added EVXIO_CMDS
 *  98-02-27    alam    Added MTP_LOAD/SAVE commands
 *  98-02-05    alam    Added ENVIF related constants
 *  98-01-05    pstucki Added MTP_EVX_.... to allow enVision to evaluate
 *                      expressions and objects called from Cadence
 *  97-09-03    ero     Changed definition of SKILL_CMDS,0x4000 was used elsewhere.
 *  97-08-22    ero     Added NO_REPLY_NEEDED to CMD_SKILL.
 *  97-05-14    ero     Added Skill send and rely definitions.
 *  97-04-29    ero     SPR 9763: Added SKILL_CMDS for SkillGateway.
 *  96-04-26    bnk     Added PIF_CMDS for NIC PIF.
 *  07-22-94    JEC     On 8-bit elements, replaced ALIGN_WORD with ALIGN_BYTE
 *  03-29-94    alski   Added ALIGN_WORD to structs.
 *  11-11-91    FLB     Added macro REPLY_NEEDED because this is the most logical place
 *                          for it to reside.
 *  02-26-91    FLB     Added macro IS_COMMAND so that the enet_drvr can make this
 *                          determination without having to link with dsp_subs.c in
 *                          util where the same thing is captured in the is_command routine.
 *                      Added include of ltx_std.h in conditional code since the new
 *                          macro now needs it.
 *  02-20-91    jfs     Added "ignore" to protect for building cmd_text.blt.c
 *  01-10-91    jfs     Added #ifndef CMDS_H protector
 *  12-20-89    FLB     Added STE_CMDS in preparation for STE code becomming co-resident
 *                          in the system to aid system development and checkout.
 *  06-23-89    FLB     Removed assumption of include/dsp_msg.h since it is no longer true.
 *  11-29-88    Dick    - added cmds to set, get printer
 */
 
/* The command portion of a dsp_msg is structured as follows:
 *
 *                   ---------------
 *                  |r|modc|cmd code|
 *                   ---------------
 *
 *  (1)  r       - no_reply         (1 if no reply needed)
 *  (5)  modc    - cmd module code  (independent of status module codes)
 *  (10) code    - cmd code         (odd code means command, even means reply)
 *                                  
 *  Note that valid module codes are:   
 * 
 *           0xN000, 0xN400, 0xN800, 0xNc00 where N = 0 - 7 (0x0000 not used) 
 *
 *      and that valid cmd codes are:   0x001 - 0x3fd
 *
 *      and that valid reply codes are: 0x002 - 0x3fe
 */                                                   
#ifndef CMDS_H
/* ignore */
#define CMDS_H

#include "include/ltx_std.h"
/* end_ignore */


/* This union DSP_CMD is not used anywhere in the system as of 05/15/2002 */
typedef union /* no endian issue since it is not used in code */ 
    {
    struct
        {
        WORD  no_reply : 1,                  /* Upper bit set means no reply needed  */
              module   : 5,                  /* LTX module code for commands         */
              code     : 10 /*ALIGN_WORD*/;  /* Command code                         */ 
        } c;
    WORD all /*ALIGN_WORD*/;
    } DSP_CMD;

#define IS_COMMAND(cmd)   (((cmd) & 1) ? YES : NO)

/* Subsystem codes for commands.  These should be part of command numbers
 * to guarantee their uniqueness.
 */

#define NO_REPLY_NEEDED     0x8000 

#define REPLY_NEEDED(cmd)   (((cmd) & NO_REPLY_NEEDED) ? NO : YES)

#define C_MODULE_MASK       0x7c00
                                    /* 0..7 are legal for the 1st nibble */
#define ANY_CMDS            0x0400  /* 0,4,8,c are legal for the 2nd nibble */
#define DSP_CMDS            0x0800  
#define TCIF_CMDS           0x0c00
#define TC_CMDS             0x1000
#define DBG_CMDS            0x1400
#define IO_CMDS             0x1800  
#define PWR_CMDS            0x1c00
#define NVAR_CMDS           0x2000
#define DLOG_CMDS           0x2400
#define DLIST_CMDS          0x2800
#define MONIT_CMDS          0x2C00
#define NCMD_CMDS           0x3000
#define DPLOT_CMDS          0x3400
#define STE_CMDS            0x3800
#define PIF_CMDS            0x3c00
#define SKILL_CMDS          0x4400
#define MTP_CMDS            0x4800
#define ENVIF_CMDS          0x4c00
#define EVXIO_CMDS          0x5000 /* added by jrm - cmds are defined in evxio_cmds.h*/
#define FILEIO_CMDS         0x5400 /* added by jrm - cmds are defined in evxio_cmds.h*/

#define STATE_NOTIFY_CMDS   0x5800
#define INTERRUPT_DAEMON_CMDS  0x5c00  
#define EV_EXEC_CMDS        0x6000 /* added by ll  - defined below */
#define FAPROC_CMDS	    0x6400 /* commands for faproc */
#define CGEM_CMDS           0x6800 /*Leave room for faproc in unison */
#define COMMAND_NOTIFY_CMDS 0x6C00



/* CMD_DATA is used to denote a continuation */
                                            
#define CMD_NO_OP           0
#define CMD_DATA            1 
#define CMD_BAD_DATA        3

/* General Commands to Any Destination */
      
#define CMD_DEBUG           (ANY_CMDS + 0x001)
#define CMD_R_DEBUG         (ANY_CMDS + 0x002)
#define CMD_DEBUG_MSGS      (ANY_CMDS + 0x003)
#define CMD_R_DEBUG_MSGS    (ANY_CMDS + 0x004)
#define CMD_RESET           (ANY_CMDS + 0x005)
#define CMD_R_RESET         (ANY_CMDS + 0x006)
#define CMD_SUICIDE         (ANY_CMDS + 0x007)
#define CMD_R_SUICIDE       (ANY_CMDS + 0x008)
 
#define CMD_INQ_BLD_INFO    (ANY_CMDS + 0x009)
#define CMD_R_INQ_BLD_INFO  (ANY_CMDS + 0x00a)
#define CMD_INQ_REVISION    (ANY_CMDS + 0x00b)
#define CMD_R_INQ_REVISION  (ANY_CMDS + 0x00c)

/* SKILL Commands */
#define CMD_SKILL           (SKILL_CMDS + 0x001 + NO_REPLY_NEEDED)
#define CMD_R_SKILL         (SKILL_CMDS + 0x002)

/***********************************************************************/
/*                         MTP Commands                                */
/*                                                                     */
/*   NOTE:  Commands are ODD, and their replies are EVEN               */
/*                                                                     */
/***********************************************************************/

#define MTP_PROC_CALL       		(MTP_CMDS + 0x001 + NO_REPLY_NEEDED)
#define MTP_PROC_STOP       		(MTP_CMDS + 0x003 + NO_REPLY_NEEDED)
#define MTP_RUN_START       		(MTP_CMDS + 0x005)
#define MTP_R_RUN_START     		(MTP_CMDS + 0x006)
#define MTP_RUN_DONE        		(MTP_CMDS + 0x007)
#define MTP_R_RUN_DONE                  (MTP_CMDS + 0x008)
#define MTP_RUN_DONE_UPDATE_STS         (MTP_CMDS + 0x009 + NO_REPLY_NEEDED)

#define MTP_PROC_INFO_ALL     		(MTP_CMDS + 0x00b)
#define MTP_R_PROC_INFO_ALL   		(MTP_CMDS + 0x00c)
#define MTP_PROC_INFO_NAME    		(MTP_CMDS + 0x00d)
#define MTP_R_PROC_INFO_NAME  		(MTP_CMDS + 0x00e)
#define MTP_PROC_INFO_ONE     		(MTP_CMDS + 0x00f)
#define MTP_R_PROC_INFO_ONE   		(MTP_CMDS + 0x010)
#define MTP_PROC_INFO_ERORR   		(MTP_CMDS + 0x011 + NO_REPLY_NEEDED)
#define MTP_PROC_INFO_ADD     		(MTP_CMDS + 0x013 + NO_REPLY_NEEDED)
#define MTP_PROC_INFO_ADD_ALL 		(MTP_CMDS + 0x015 + NO_REPLY_NEEDED)
#define MTP_PROC_INFO_DEL     		(MTP_CMDS + 0x017 + NO_REPLY_NEEDED)

#define MTP_LOAD_PROGRAM      		(MTP_CMDS + 0x019)
#define MTP_R_LOAD_PROGRAM    		(MTP_CMDS + 0x01a)
#define MTP_SAVE_PROGRAM      		(MTP_CMDS + 0x01b)
#define MTP_R_SAVE_PROGRAM    		(MTP_CMDS + 0x01c)
#define MTP_PROGRAM_CHANGED             (MTP_CMDS + 0x01d)
#define MTP_R_PROGRAM_CHANGED           (MTP_CMDS + 0x01e)
#define MTP_TRANSLATE_PROGRAM           (MTP_CMDS + 0x01f)
#define MTP_R_TRANSLATE_PROGRAM   	(MTP_CMDS + 0x020)

#define POP_PROC              		(MTP_CMDS + 0x021 + NO_REPLY_NEEDED)

#define MTP_RUN_DONE_STS_UPDATED        (MTP_CMDS + 0x023 + NO_REPLY_NEEDED)

/*Cadence calling etics commands */
#define MTP_SENDING_PROC_INFO_ALL   	(MTP_CMDS + 0x025)
#define MTP_R_SENDING_PROC_INFO_ALL 	(MTP_CMDS + 0x026)

/* tells ENVISION to dump all Cadence references */
#define MTP_PROC_INFO_DEL_ALL 		(MTP_CMDS + 0x027 + NO_REPLY_NEEDED)

/* Sending RPC to enVision.  MTP commands */
#define MTP_EVAL_EXPR 			(MTP_CMDS + 0x031)
#define MTP_R_EVAL_EXPR 		(MTP_CMDS + 0x032)
#define MTP_EVAL_OBJECT    		(MTP_CMDS + 0x033)
#define MTP_R_EVAL_OBJECT  		(MTP_CMDS + 0x034)
#define MTP_EVAL_ETIC           (MTP_CMDS + 0x035)
#define MTP_R_EVAL_ETIC         (MTP_CMDS + 0x036)

/* System variable synchronization messages */
#define EVX_SYNC_CADENCE       (MTP_CMDS + 0x041 + NO_REPLY_NEEDED)
#define EVX_SYNC_CADENCE_ERROR (MTP_CMDS + 0x043 + NO_REPLY_NEEDED)
#define EVX_SYNC_EV            (MTP_CMDS + 0x045 + NO_REPLY_NEEDED)
#define EVX_SYNC_EV_ERROR      (MTP_CMDS + 0x047 + NO_REPLY_NEEDED)

/* Led X-related messages */
#define EVX_LED_VISIBLE        (MTP_CMDS + 0x051 + NO_REPLY_NEEDED)
#define EVX_LED_INVISIBLE      (MTP_CMDS + 0x053 + NO_REPLY_NEEDED)
#define EVX_LED_KILL           (MTP_CMDS + 0x055)
#define EVX_R_LED_KILL         (MTP_CMDS + 0x056)

/* Error Tool */
#define MTP_ERROR              (MTP_CMDS + 0x057 + NO_REPLY_NEEDED)
#define MTP_ERROR_RESPONSE     (MTP_CMDS + 0x059 + NO_REPLY_NEEDED)

#define MTP_RESET_SYSTEM_HARDWARE   (MTP_CMDS + 0x063)
#define MTP_R_RESET_SYSTEM_HARDWARE (MTP_CMDS + 0x064)
#define MTP_SOFT_RESET         (MTP_CMDS + 0x65 + NO_REPLY_NEEDED)
#define MTP_DLOG               (MTP_CMDS + 0x67 + NO_REPLY_NEEDED)
#define MTP_SOFT_RESET_ACK     (MTP_CMDS + 0x69 + NO_REPLY_NEEDED)  

/* Pinmap */
#define EVX_LOAD_PINMAP        (MTP_CMDS + 0x071)
#define EVX_R_LOAD_PINMAP      (MTP_CMDS + 0x072)
#define EVX_PIN_PROC_CALL      (MTP_CMDS + 0x073 + NO_REPLY_NEEDED)
#define EVX_PIN_PROC_STOP      (MTP_CMDS + 0x075 + NO_REPLY_NEEDED)

/* VX40 Functional Test */
#define MTP_VX40_FTEST_DLOG    (MTP_CMDS + 0x77 + NO_REPLY_NEEDED)

/* Refresh Status Page */
#define EVX_REF_STATUS_PAGE    (MTP_CMDS + 0x79 + NO_REPLY_NEEDED)

/* Read Dpro variables commands */
#define EVX_READ_DPRO_VAR          (MTP_CMDS + 0x091)
#define EVX_R_READ_DPRO_VAR        (MTP_CMDS + 0x092)
#define EVX_SET_DPRO_VAR           (MTP_CMDS + 0x093)
#define EVX_R_SET_DPRO_VAR         (MTP_CMDS + 0x094)

/* Removed commands */
/*                                 (MTP_CMDS + 0x095)
                                   (MTP_CMDS + 0x096)
 */

/* Override control commands */
#define EVX_OVERRIDE_FAILS_ON      (MTP_CMDS + 0x097 + NO_REPLY_NEEDED)
#define EVX_OVERRIDE_FAILS_OFF     (MTP_CMDS + 0x099 + NO_REPLY_NEEDED)

/* DPRO variable status display commands */
#define EVX_GET_DPRO_PINL          (MTP_CMDS + 0x0a1)
#define EVX_R_GET_DPRO_PINL        (MTP_CMDS + 0x0a2)
#define EVX_GET_DPRO_MODL          (MTP_CMDS + 0x0a3)
#define EVX_R_GET_DPRO_MODL        (MTP_CMDS + 0x0a4)
#define EVX_GET_DPRO_VARL          (MTP_CMDS + 0x0a5)
#define EVX_R_GET_DPRO_VARL        (MTP_CMDS + 0x0a6)
#define EVX_GET_DPRO_DATA          (MTP_CMDS + 0x0a7)
#define EVX_R_GET_DPRO_DATA        (MTP_CMDS + 0x0a8)

/* Added command for DSP Receive(dpro) for cadence statement */
#define EVX_EXEC_DPRO_CALC         (MTP_CMDS + 0x0a9)
#define EVX_R_EXEC_DPRO_CALC       (MTP_CMDS + 0x0aa)
#define EVX_INIT_DPRO              (MTP_CMDS + 0x0ab)
#define EVX_R_INIT_DPRO            (MTP_CMDS + 0x0ac)
#define EVX_LOAD_DPRO_MOD          (MTP_CMDS + 0x0ad)
#define EVX_R_LOAD_DPRO_MOD        (MTP_CMDS + 0x0ae)
#define EVX_PREPARE_DPRO           (MTP_CMDS + 0x0af)
#define EVX_R_PREPARE_DPRO         (MTP_CMDS + 0x0b0)
#define EVX_SELECT_DPRO_CAP        (MTP_CMDS + 0x0b1)
#define EVX_R_SELECT_DPRO_CAP      (MTP_CMDS + 0x0b2)
#define EVX_WAIT_FOR_DPRO          (MTP_CMDS + 0x0b3)
#define EVX_R_WAIT_FOR_DPRO        (MTP_CMDS + 0x0b4)

/* Added command for DSP Receive(dpro) for status display */
#define EVX_GET_DPRO_STATUS        (MTP_CMDS + 0x0b5)
#define EVX_R_GET_DPRO_STATUS      (MTP_CMDS + 0x0b6)

/* access for the digital driver - digital */
#define EVX_VX_DRVR_PACKET 		(MTP_CMDS + 0x0b9)
#define EVX_R_VX_DRVR_PACKET 		(MTP_CMDS + 0x0ba)

/* Bin name access from Cadence */
#define EVX_GET_SWBINS              (MTP_CMDS + 0x0bb)
#define EVX_R_GET_SWBINS            (MTP_CMDS + 0x0bc)

/* dpro4 pingroup sharing */
#define EVX_DPRO4_CONNECTED_PINS        (MTP_CMDS + 0x0c1)
#define EVX_R_DPRO4_CONNECTED_PINS      (MTP_CMDS + 0x0c2)

/* AWT commands      */
#define AWT_UI_START                    (MTP_CMDS + 0x0d0)
#define AWT_R_UI_START                  (MTP_CMDS + 0x0d1)

#define AWT_UI_STOP                     (MTP_CMDS + 0x0d2)
#define AWT_R_UI_STOP                   (MTP_CMDS + 0x0d3)

#define AWT_BREAKPOINT                  (MTP_CMDS + 0x0d4)
#define AWT_R_BREAKPOINT                (MTP_CMDS + 0x0d5)

#define AWT_GET_ARRAY_NAMES             (MTP_CMDS + 0x0d6)
#define AWT_R_GET_ARRAY_NAMES           (MTP_CMDS + 0x0d7)

#define AWT_GET_ARRAY_VALUE             (MTP_CMDS + 0x0d8)
#define AWT_R_GET_ARRAY_VALUE           (MTP_CMDS + 0x0d9)

#define AWT_SET_ARRAY_VALUE             (MTP_CMDS + 0x0da)
#define AWT_R_SET_ARRAY_VALUE           (MTP_CMDS + 0x0db)

#define AWT_RESUME                      (MTP_CMDS + 0x0dc)
#define AWT_R_RESUME                    (MTP_CMDS + 0x0dd)

#define AWT_LED_SHUTDOWN                (MTP_CMDS + 0x0de + NO_REPLY_NEEDED)


/* EV_EXEC commands */
#define EV_EXEC_IU_DB_RDY           	(EV_EXEC_CMDS + 0x003)
#define EV_EXEC_R_IU_DB_RDY         	(EV_EXEC_CMDS + 0x004)
#define EV_EXEC_GET_ACTION_NUMBER   	(EV_EXEC_CMDS + 0x005)
#define EV_EXEC_R_GET_ACTION_NUMBER 	(EV_EXEC_CMDS + 0x006)
#define EV_EXEC_CLEAR_ACTION_TABLE  	(EV_EXEC_CMDS + 0x007)
#define EV_EXEC_R_CLEAR_ACTION_TABLE    (EV_EXEC_CMDS + 0x008)
#define EV_EXEC_PRINT_ACTION_TABLE  	(EV_EXEC_CMDS + 0x009)
#define EV_EXEC_R_PRINT_ACTION_TABLE    (EV_EXEC_CMDS + 0x00a)
#define EV_EXEC_GET_ACTION_TABLE  		(EV_EXEC_CMDS + 0x00b)
#define EV_EXEC_R_GET_ACTION_TABLE      (EV_EXEC_CMDS + 0x00c)

/* ENVIF Commands */
#define CMD_ENVIF_LOAD           	(ENVIF_CMDS + 0x001)
#define CMD_R_ENVIF_LOAD         	(ENVIF_CMDS + 0x002)
#define CMD_ENVIF_SAVE           	(ENVIF_CMDS + 0x003)
#define CMD_R_ENVIF_SAVE         	(ENVIF_CMDS + 0x004)
#define CMD_ENVIF_TEST           	(ENVIF_CMDS + 0x005)
#define CMD_R_ENVIF_TEST         	(ENVIF_CMDS + 0x006)
#define CMD_ENVIF_RETEST         	(ENVIF_CMDS + 0x007)
#define CMD_R_ENVIF_RETEST       	(ENVIF_CMDS + 0x008)
#define CMD_ENVIF_RESET          	(ENVIF_CMDS + 0x009)
#define CMD_R_ENVIF_RESET        	(ENVIF_CMDS + 0x00a)
#define CMD_ENVIF_SAVE_AS        	(ENVIF_CMDS + 0x00b)
#define CMD_R_ENVIF_SAVE_AS      	(ENVIF_CMDS + 0x00c)
#define CMD_ENVIF_OVERLAY        	(ENVIF_CMDS + 0x00d)
#define CMD_R_ENVIF_OVERLAY      	(ENVIF_CMDS + 0x00e)
#define CMD_ENVIF_RELEASE_RESOURCES     (ENVIF_CMDS + 0x00f)
#define CMD_R_ENVIF_RELEASE_RESOURCES   (ENVIF_CMDS + 0x010)
#define CMD_ENVIF_DEL_CACHE_FILE        (ENVIF_CMDS + 0x011)
#define CMD_R_ENVIF_DEL_CACHE_FILE      (ENVIF_CMDS + 0x012)
#define CMD_ENVIF_TERM_PROC	     	(ENVIF_CMDS + 0x013)
#define CMD_R_ENVIF_TERM_PROC		(ENVIF_CMDS + 0x014)
#define CMD_ENVIF_TERM_POWER_PROC       (ENVIF_CMDS + 0x015)
#define CMD_R_ENVIF_TERM_POWER_PROC     (ENVIF_CMDS + 0x016)
#define CMD_ENVIF_SET_BREAK             (ENVIF_CMDS + 0x017)
#define CMD_R_ENVIF_SET_BREAK           (ENVIF_CMDS + 0x018)
#define CMD_ENVIF_SET_TRACE             (ENVIF_CMDS + 0x019)
#define CMD_R_ENVIF_SET_TRACE           (ENVIF_CMDS + 0x01a)
#define CMD_ENVIF_SET_DATALOG           (ENVIF_CMDS + 0x01b)
#define CMD_R_ENVIF_SET_DATALOG         (ENVIF_CMDS + 0x01c)
#define CMD_ENVIF_SET_OVERRIDE          (ENVIF_CMDS + 0x01d)
#define CMD_R_ENVIF_SET_OVERRIDE        (ENVIF_CMDS + 0x01e)
#define CMD_ENVIF_GET_BREAK             (ENVIF_CMDS + 0x01f)
#define CMD_R_ENVIF_GET_BREAK           (ENVIF_CMDS + 0x020)
#define CMD_ENVIF_GET_TRACE             (ENVIF_CMDS + 0x021)
#define CMD_R_ENVIF_GET_TRACE           (ENVIF_CMDS + 0x022)
#define CMD_ENVIF_GET_DATALOG           (ENVIF_CMDS + 0x023)
#define CMD_R_ENVIF_GET_DATALOG         (ENVIF_CMDS + 0x024)
#define CMD_ENVIF_GET_OVERRIDE          (ENVIF_CMDS + 0x025)
#define CMD_R_ENVIF_GET_OVERRIDE        (ENVIF_CMDS + 0x026)
#define CMD_ENVIF_SPAWN_TOOL            (ENVIF_CMDS + 0x027)
#define CMD_R_ENVIF_SPAWN_TOOL          (ENVIF_CMDS + 0x028)
#define CMD_ENVIF_GET_COMMENTS          (ENVIF_CMDS + 0x029)
#define CMD_R_ENVIF_GET_COMMENTS        (ENVIF_CMDS + 0x02a)
#define CMD_ENVIF_SET_COMMENTS          (ENVIF_CMDS + 0x02b)
#define CMD_R_ENVIF_SET_COMMENTS        (ENVIF_CMDS + 0x02c)
#define CMD_ENVIF_GET_NUMBER_COUNTERS   (ENVIF_CMDS + 0x02d)
#define CMD_R_ENVIF_GET_NUMBER_COUNTERS (ENVIF_CMDS + 0x02e)
#define CMD_ENVIF_GET_COUNTER_VALUE     (ENVIF_CMDS + 0x02f)
#define CMD_R_ENVIF_GET_COUNTER_VALUE   (ENVIF_CMDS + 0x030)
#define CMD_ENVIF_SET_COUNTER_VALUE     (ENVIF_CMDS + 0x031)
#define CMD_R_ENVIF_SET_COUNTER_VALUE   (ENVIF_CMDS + 0x032)
#define CMD_ENVIF_RESET_COUNTERS        (ENVIF_CMDS + 0x033)
#define CMD_R_ENVIF_RESET_COUNTERS      (ENVIF_CMDS + 0x034)
#define CMD_ENVIF_GET_LOT_INFO          (ENVIF_CMDS + 0x035)
#define CMD_R_ENVIF_GET_LOT_INFO        (ENVIF_CMDS + 0x036)
#define CMD_ENVIF_SET_LOT_INFO          (ENVIF_CMDS + 0x037)
#define CMD_R_ENVIF_SET_LOT_INFO        (ENVIF_CMDS + 0x038)
#define CMD_ENVIF_GET_PERF_STATE        (ENVIF_CMDS + 0x039)
#define CMD_R_ENVIF_GET_PERF_STATE      (ENVIF_CMDS + 0x03a)
#define CMD_ENVIF_SET_PERF_STATE        (ENVIF_CMDS + 0x03b)
#define CMD_R_ENVIF_SET_PERF_STATE      (ENVIF_CMDS + 0x03c)
#define CMD_ENVIF_GET_PERF_STRING       (ENVIF_CMDS + 0x03d)
#define CMD_R_ENVIF_GET_PERF_STRING     (ENVIF_CMDS + 0x03e)
#define CMD_ENVIF_PROFILER_START        (ENVIF_CMDS + 0x03f)
#define CMD_R_ENVIF_PROFILER_START      (ENVIF_CMDS + 0x040)
#define CMD_ENVIF_PROFILER_STOP         (ENVIF_CMDS + 0x041)
#define CMD_R_ENVIF_PROFILER_STOP       (ENVIF_CMDS + 0x042)
#define CMD_ENVIF_PROFILER_TRANSFER     (ENVIF_CMDS + 0x043)
#define CMD_R_ENVIF_PROFILER_TRANSFER   (ENVIF_CMDS + 0x044)
#define CMD_ENVIF_PROFILER_RESET        (ENVIF_CMDS + 0x045)
#define CMD_R_ENVIF_PROFILER_RESET      (ENVIF_CMDS + 0x046)
#define CMD_ENVIF_GET_NUM_ACTIVE_OBJ    (ENVIF_CMDS + 0x047)
#define CMD_R_ENVIF_GET_NUM_ACTIVE_OBJ  (ENVIF_CMDS + 0x048)
#define CMD_ENVIF_RETURN_ACTIVE_OBJ     (ENVIF_CMDS + 0x049)
#define CMD_R_ENVIF_RETURN_ACTIVE_OBJ   (ENVIF_CMDS + 0x04a)
#define CMD_ENVIF_GET_ACTIVE_OBJ        (ENVIF_CMDS + 0x04b)
#define CMD_R_ENVIF_GET_ACTIVE_OBJ      (ENVIF_CMDS + 0x04c)
#define CMD_ENVIF_SET_ACTIVE_OBJ        (ENVIF_CMDS + 0x04d)
#define CMD_R_ENVIF_SET_ACTIVE_OBJ      (ENVIF_CMDS + 0x04e)
#define CMD_ENVIF_GET_SAMPLE_FREQ       (ENVIF_CMDS + 0x04f)
#define CMD_R_ENVIF_GET_SAMPLE_FREQ     (ENVIF_CMDS + 0x050)
#define CMD_ENVIF_SET_SAMPLE_FREQ       (ENVIF_CMDS + 0x051)
#define CMD_R_ENVIF_SET_SAMPLE_FREQ     (ENVIF_CMDS + 0x052)
#define CMD_ENVIF_GET_FUNC_FAILCOUNT    (ENVIF_CMDS + 0x053)
#define CMD_R_ENVIF_GET_FUNC_FAILCOUNT  (ENVIF_CMDS + 0x054)
#define CMD_ENVIF_SET_FUNC_FAILCOUNT    (ENVIF_CMDS + 0x055)
#define CMD_R_ENVIF_SET_FUNC_FAILCOUNT  (ENVIF_CMDS + 0x056)
#define CMD_ENVIF_GET_BEFORE_FAILCOUNT  (ENVIF_CMDS + 0x057)
#define CMD_R_ENVIF_GET_BEFORE_FAILCOUNT (ENVIF_CMDS + 0x058)
#define CMD_ENVIF_SET_BEFORE_FAILCOUNT  (ENVIF_CMDS + 0x059)
#define CMD_R_ENVIF_SET_BEFORE_FAILCOUNT (ENVIF_CMDS + 0x05a)
#define CMD_ENVIF_GET_AFTER_FAILCOUNT   (ENVIF_CMDS + 0x05b)
#define CMD_R_ENVIF_GET_AFTER_FAILCOUNT (ENVIF_CMDS + 0x05c)
#define CMD_ENVIF_SET_AFTER_FAILCOUNT   (ENVIF_CMDS + 0x05d)
#define CMD_R_ENVIF_SET_AFTER_FAILCOUNT (ENVIF_CMDS + 0x05e)
#define CMD_ENVIF_GET_DEFAULT_DATALOG   (ENVIF_CMDS + 0x05f)
#define CMD_R_ENVIF_GET_DEFAULT_DATALOG (ENVIF_CMDS + 0x060)
#define CMD_ENVIF_SET_DEFAULT_DATALOG   (ENVIF_CMDS + 0x061)
#define CMD_R_ENVIF_SET_DEFAULT_DATALOG (ENVIF_CMDS + 0x062)
#define CMD_ENVIF_GET_DFLT_DLOG_BEFORE  (ENVIF_CMDS + 0x063)
#define CMD_R_ENVIF_GET_DFLT_DLOG_BEFORE (ENVIF_CMDS + 0x064)
#define CMD_ENVIF_GET_DATALOG_STRING    (ENVIF_CMDS + 0x065)
#define CMD_R_ENVIF_GET_DATALOG_STRING  (ENVIF_CMDS + 0x066)
#define CMD_ENVIF_SET_DATALOG_STRING    (ENVIF_CMDS + 0x067)
#define CMD_R_ENVIF_SET_DATALOG_STRING  (ENVIF_CMDS + 0x068)
#define CMD_ENVIF_GET_NUM_DATALOGS      (ENVIF_CMDS + 0x069)
#define CMD_R_ENVIF_GET_NUM_DATALOGS    (ENVIF_CMDS + 0x06a)
#define CMD_ENVIF_SET_EXPRESSION        (ENVIF_CMDS + 0x06b)
#define CMD_R_ENVIF_SET_EXPRESSION      (ENVIF_CMDS + 0x06c)
#define CMD_ENVIF_DELETE_EIM            (ENVIF_CMDS + 0x06d)
#define CMD_R_ENVIF_DELETE_EIM          (ENVIF_CMDS + 0x06e)
#define CMD_ENVIF_GET_NUM_EIM_METHODS   (ENVIF_CMDS + 0x06f)
#define CMD_R_ENVIF_GET_NUM_EIM_METHODS (ENVIF_CMDS + 0x070)
#define CMD_ENVIF_GET_EIM_METHOD        (ENVIF_CMDS + 0x071)
#define CMD_R_ENVIF_GET_EIM_METHOD      (ENVIF_CMDS + 0x072)
#define CMD_ENVIF_GET_NUM_EIM_OBJECTS   (ENVIF_CMDS + 0x073)
#define CMD_R_ENVIF_GET_NUM_EIM_OBJECTS (ENVIF_CMDS + 0x074)
#define CMD_ENVIF_GET_EIM_OBJECT        (ENVIF_CMDS + 0x075)
#define CMD_R_ENVIF_GET_EIM_OBJECT      (ENVIF_CMDS + 0x076)
#define CMD_ENVIF_GET_NUM_CUR_EIM_METHODS (ENVIF_CMDS + 0x077)
#define CMD_R_ENVIF_GET_NUM_CUR_EIM_METHODS (ENVIF_CMDS + 0x078)
#define CMD_ENVIF_GET_EIM_SELECTED      (ENVIF_CMDS + 0x079)
#define CMD_R_ENVIF_GET_EIM_SELECTED    (ENVIF_CMDS + 0x07a)
#define CMD_ENVIF_INSERT_EIM            (ENVIF_CMDS + 0x07b)
#define CMD_R_ENVIF_INSERT_EIM          (ENVIF_CMDS + 0x07c)
#define CMD_ENVIF_SET_CUR_EIM_OBJECT    (ENVIF_CMDS + 0x07d)
#define CMD_R_ENVIF_SET_CUR_EIM_OBJECT  (ENVIF_CMDS + 0x07e)
#define CMD_ENVIF_GET_CUR_EIM_OBJECT    (ENVIF_CMDS + 0x07f)
#define CMD_R_ENVIF_GET_CUR_EIM_OBJECT  (ENVIF_CMDS + 0x080)
#define CMD_ENVIF_GET_CUR_EIM_METHODS   (ENVIF_CMDS + 0x081)
#define CMD_R_ENVIF_GET_CUR_EIM_METHODS (ENVIF_CMDS + 0x082)
#define CMD_ENVIF_GET_EXPRESSION        (ENVIF_CMDS + 0x083)
#define CMD_R_ENVIF_GET_EXPRESSION      (ENVIF_CMDS + 0x084)
#define CMD_ENVIF_GET_SUMMARY           (ENVIF_CMDS + 0x085)
#define CMD_R_ENVIF_GET_SUMMARY         (ENVIF_CMDS + 0x086)
#define CMD_ENVIF_SET_SUMMARY           (ENVIF_CMDS + 0x087)
#define CMD_R_ENVIF_SET_SUMMARY         (ENVIF_CMDS + 0x088)
#define CMD_ENVIF_GET_NUM_DLOG_FORMAT   (ENVIF_CMDS + 0x089)
#define CMD_R_ENVIF_GET_NUM_DLOG_FORMAT (ENVIF_CMDS + 0x08a)
#define CMD_ENVIF_GET_DLOG_FORMAT       (ENVIF_CMDS + 0x08b)
#define CMD_R_ENVIF_GET_DLOG_FORMAT     (ENVIF_CMDS + 0x08c)
#define CMD_ENVIF_GET_TESTID            (ENVIF_CMDS + 0x08d)
#define CMD_R_ENVIF_GET_TESTID          (ENVIF_CMDS + 0x08e)
#define CMD_ENVIF_SET_TESTID            (ENVIF_CMDS + 0x08f)
#define CMD_R_ENVIF_SET_TESTID          (ENVIF_CMDS + 0x090)
#define CMD_ENVIF_GET_TESTID_INT        (ENVIF_CMDS + 0x091)
#define CMD_R_ENVIF_GET_TESTID_INT      (ENVIF_CMDS + 0x092)
#define CMD_ENVIF_SET_TESTID_INT        (ENVIF_CMDS + 0x093)
#define CMD_R_ENVIF_SET_TESTID_INT      (ENVIF_CMDS + 0x094)
#define CMD_ENVIF_FORMAT_NEXT_MAJORID_DEFAULT (ENVIF_CMDS + 0x095)
#define CMD_R_ENVIF_FORMAT_NEXT_MAJORID_DEFAULT (ENVIF_CMDS + 0x096)
#define CMD_ENVIF_GET_MAJORID_TYPE      (ENVIF_CMDS + 0x097)
#define CMD_R_ENVIF_GET_MAJORID_TYPE    (ENVIF_CMDS + 0x098)
#define CMD_ENVIF_GET_MINORID_TYPE      (ENVIF_CMDS + 0x099)
#define CMD_R_ENVIF_GET_MINORID_TYPE    (ENVIF_CMDS + 0x09a)
#define CMD_ENVIF_GET_TESTID_MODE       (ENVIF_CMDS + 0x09b)
#define CMD_R_ENVIF_GET_TESTID_MODE     (ENVIF_CMDS + 0x09c)
#define CMD_ENVIF_SET_TESTID_MODE       (ENVIF_CMDS + 0x09d)
#define CMD_R_ENVIF_SET_TESTID_MODE     (ENVIF_CMDS + 0x09e)
#define CMD_ENVIF_OUTPUT_PARTIAL_SUMMARY (ENVIF_CMDS + 0x09f)
#define CMD_R_ENVIF_OUTPUT_PARTIAL_SUMMARY (ENVIF_CMDS + 0x0a0)
#define CMD_ENVIF_OUTPUT_FINAL_SUMMARY  (ENVIF_CMDS + 0x0a1)
#define CMD_R_ENVIF_OUTPUT_FINAL_SUMMARY (ENVIF_CMDS + 0x0a2)
#define CMD_ENVIF_CLEAR_PARTIAL_SUMMARY (ENVIF_CMDS + 0x0a3)
#define CMD_R_ENVIF_CLEAR_PARTIAL_SUMMARY (ENVIF_CMDS + 0x0a4)
#define CMD_ENVIF_CLEAR_FINAL_SUMMARY  (ENVIF_CMDS + 0x0a5)
#define CMD_R_ENVIF_CLEAR_FINAL_SUMMARY (ENVIF_CMDS + 0x0a6)
#define CMD_ENVIF_INSERT_OPVAR          (ENVIF_CMDS + 0x0a7)
#define CMD_R_ENVIF_INSERT_OPVAR        (ENVIF_CMDS + 0x0a8)
#define CMD_ENVIF_DELETE_OPVAR          (ENVIF_CMDS + 0x0a9)
#define CMD_R_ENVIF_DELETE_OPVAR        (ENVIF_CMDS + 0x0aa)
#define CMD_ENVIF_NUM_OPVAR             (ENVIF_CMDS + 0x0ab)
#define CMD_R_ENVIF_NUM_OPVAR           (ENVIF_CMDS + 0x0ac)
#define CMD_ENVIF_GET_OPVAR_NAME        (ENVIF_CMDS + 0x0ad)
#define CMD_R_ENVIF_GET_OPVAR_NAME      (ENVIF_CMDS + 0x0ae)
#define CMD_ENVIF_SET_OPVAR_NAME        (ENVIF_CMDS + 0x0af)
#define CMD_R_ENVIF_SET_OPVAR_NAME      (ENVIF_CMDS + 0x0b0)
#define CMD_ENVIF_GET_OPVAR_LIST        (ENVIF_CMDS + 0x0b1)
#define CMD_R_ENVIF_GET_OPVAR_LIST      (ENVIF_CMDS + 0x0b2)
#define CMD_ENVIF_SET_OPVAR_LIST        (ENVIF_CMDS + 0x0b3)
#define CMD_R_ENVIF_SET_OPVAR_LIST      (ENVIF_CMDS + 0x0b4)
#define CMD_ENVIF_START_OF_WAFER        (ENVIF_CMDS + 0x0b5)
#define CMD_R_ENVIF_START_OF_WAFER      (ENVIF_CMDS + 0x0b6)
#define CMD_ENVIF_END_OF_WAFER          (ENVIF_CMDS + 0x0b7)
#define CMD_R_ENVIF_END_OF_WAFER        (ENVIF_CMDS + 0x0b8)
#define CMD_ENVIF_SET_SELECTED_SITES    (ENVIF_CMDS + 0x0b9)
#define CMD_R_ENVIF_SET_SELECTED_SITES  (ENVIF_CMDS + 0x0ba)
#define CMD_ENVIF_SET_LOADED_SITES      (ENVIF_CMDS + 0x0bb)
#define CMD_R_ENVIF_SET_LOADED_SITES    (ENVIF_CMDS + 0x0bc)
#define CMD_ENVIF_GET_NUM_SELECT_SITES  (ENVIF_CMDS + 0x0bd)
#define CMD_R_ENVIF_GET_NUM_SELECT_SITES (ENVIF_CMDS + 0x0be)
#define CMD_ENVIF_GET_NUM_LOAD_SITES    (ENVIF_CMDS + 0x0bf)
#define CMD_R_ENVIF_GET_NUM_LOAD_SITES  (ENVIF_CMDS + 0x0c0)
#define CMD_ENVIF_GET_SELECTED_SITES    (ENVIF_CMDS + 0x0c1)
#define CMD_R_ENVIF_GET_SELECTED_SITES  (ENVIF_CMDS + 0x0c2)
#define CMD_ENVIF_GET_LOADED_SITES      (ENVIF_CMDS + 0x0c3)
#define CMD_R_ENVIF_GET_LOADED_SITES    (ENVIF_CMDS + 0x0c4)
#define CMD_ENVIF_SET_WAFER_COORDS      (ENVIF_CMDS + 0x0c5)
#define CMD_R_ENVIF_SET_WAFER_COORDS    (ENVIF_CMDS + 0x0c6)
#define CMD_ENVIF_GET_PROFILER_TPA_STATE   (ENVIF_CMDS + 0x0c7)
#define CMD_R_ENVIF_GET_PROFILER_TPA_STATE (ENVIF_CMDS + 0x0c8)
#define CMD_ENVIF_GET_PROFILER_TC_STATE   (ENVIF_CMDS + 0x0c9)
#define CMD_R_ENVIF_GET_PROFILER_TC_STATE (ENVIF_CMDS + 0x0ca)
#define CMD_ENVIF_GET_PROFILER_MODE     (ENVIF_CMDS + 0x0cb)
#define CMD_R_ENVIF_GET_PROFILER_MODE   (ENVIF_CMDS + 0x0cc)
#define CMD_ENVIF_GET_PROFILER_NAME     (ENVIF_CMDS + 0x0cd)
#define CMD_R_ENVIF_GET_PROFILER_NAME   (ENVIF_CMDS + 0x0ce)
#define CMD_ENVIF_SET_TPA_TC            (ENVIF_CMDS + 0x0cf)
#define CMD_R_ENVIF_SET_TPA_TC          (ENVIF_CMDS + 0x0d0)
#define CMD_ENVIF_SET_PROFILER_MODE     (ENVIF_CMDS + 0x0d1)
#define CMD_R_ENVIF_SET_PROFILER_MODE   (ENVIF_CMDS + 0x0d2)
#define CMD_ENVIF_SET_PROFILER_NAME     (ENVIF_CMDS + 0x0d3)
#define CMD_R_ENVIF_SET_PROFILER_NAME   (ENVIF_CMDS + 0x0d4)
#define CMD_ENVIF_RECALIBRATE_TESTER    (ENVIF_CMDS + 0x0d5)
#define CMD_R_ENVIF_RECALIBRATE_TESTER  (ENVIF_CMDS + 0x0d6)
#define CMD_ENVIF_INSERT_OPVAR_INT      (ENVIF_CMDS + 0x0d7)
#define CMD_R_ENVIF_INSERT_OPVAR_INT    (ENVIF_CMDS + 0x0d8)
#define CMD_ENVIF_DELETE_OPVAR_INT      (ENVIF_CMDS + 0x0d9)
#define CMD_R_ENVIF_DELETE_OPVAR_INT    (ENVIF_CMDS + 0x0da)
#define CMD_ENVIF_GET_OPVAR_ROW         (ENVIF_CMDS + 0x0db)
#define CMD_R_ENVIF_GET_OPVAR_ROW       (ENVIF_CMDS + 0x0dc)
#define CMD_ENVIF_SET_OPVAR_ROW         (ENVIF_CMDS + 0x0dd)
#define CMD_R_ENVIF_SET_OPVAR_ROW       (ENVIF_CMDS + 0x0de)
#define CMD_ENVIF_ADD_CLIENT            (ENVIF_CMDS + 0x0df)
#define CMD_R_ENVIF_ADD_CLIENT          (ENVIF_CMDS + 0x0e0)
#define CMD_ENVIF_DEL_CLIENT            (ENVIF_CMDS + 0x0e1)
#define CMD_R_ENVIF_DEL_CLIENT          (ENVIF_CMDS + 0x0e2)
#define CMD_ENVIF_SET_FAULT_CHECK       (ENVIF_CMDS + 0x0e3)
#define CMD_R_ENVIF_SET_FAULT_CHECK     (ENVIF_CMDS + 0x0e4)
#define CMD_ENVIF_GET_FAULT_CHECK       (ENVIF_CMDS + 0x0e5)
#define CMD_R_ENVIF_GET_FAULT_CHECK     (ENVIF_CMDS + 0x0e6)
#define CMD_ENVIF_PREPEND_LTXPATH       (ENVIF_CMDS + 0x0e7)
#define CMD_R_ENVIF_PREPEND_LTXPATH     (ENVIF_CMDS + 0x0e8)
#define CMD_ENVIF_EXECUTE_FLOW          (ENVIF_CMDS + 0x0e9)
#define CMD_R_ENVIF_EXECUTE_FLOW        (ENVIF_CMDS + 0x0ea)
#define CMD_ENVIF_SET_FORCE_PATTERN_RELOAD        (ENVIF_CMDS + 0x0eb)
#define CMD_R_ENVIF_SET_FORCE_PATTERN_RELOAD      (ENVIF_CMDS + 0x0ec)
#define CMD_ENVIF_GET_FORCE_PATTERN_RELOAD        (ENVIF_CMDS + 0x0ed)
#define CMD_R_ENVIF_GET_FORCE_PATTERN_RELOAD      (ENVIF_CMDS + 0x0ee)
#define CMD_ENVIF_SET_SKIP_PATTERN_LOAD           (ENVIF_CMDS + 0x0ef)
#define CMD_R_ENVIF_SET_SKIP_PATTERN_LOAD         (ENVIF_CMDS + 0x0f0)
#define CMD_ENVIF_GET_SKIP_PATTERN_LOAD           (ENVIF_CMDS + 0x0f1)
#define CMD_R_ENVIF_GET_SKIP_PATTERN_LOAD         (ENVIF_CMDS + 0x0f2)
#define CMD_ENVIF_OBJMAN_ABORT          (ENVIF_CMDS + 0x0f3)
#define CMD_R_ENVIF_OBJMAN_ABORT        (ENVIF_CMDS + 0x0f4)
#define CMD_ENVIF_GET_WAFER_COORDS      (ENVIF_CMDS + 0x0f5)
#define CMD_R_ENVIF_GET_WAFER_COORDS    (ENVIF_CMDS + 0x0f6)
#define CMD_ENVIF_DELETE_EIM_OBJECT     (ENVIF_CMDS + 0x0f7)
#define CMD_R_ENVIF_DELETE_EIM_OBJECT   (ENVIF_CMDS + 0x0f8)
#define CMD_ENVIF_CHECK_RESET                     (ENVIF_CMDS + 0x0f9)
#define CMD_R_ENVIF_CHECK_RESET                   (ENVIF_CMDS + 0x0fa)
#define CMD_ENVIF_CHECK_PROGRAM_CHANGE            (ENVIF_CMDS + 0x0fb)
#define CMD_R_ENVIF_CHECK_PROGRAM_CHANGE          (ENVIF_CMDS + 0x0fc)
#define CMD_ENVIF_TMS_SPAWN_SIM                   (ENVIF_CMDS + 0x0fd)
#define CMD_R_ENVIF_TMS_SPAWN_SIM                 (ENVIF_CMDS + 0x0fe)
#define CMD_ENVIF_TMS_SIM_ALIVE                   (ENVIF_CMDS + 0x0ff)
#define CMD_R_ENVIF_TMS_SIM_ALIVE                 (ENVIF_CMDS + 0x100)
#define CMD_ENVIF_TMS_KILL_SIM                    (ENVIF_CMDS + 0x101)
#define CMD_R_ENVIF_TMS_KILL_SIM                  (ENVIF_CMDS + 0x102)
#define CMD_ENVIF_KILL_ENG_MODE_TOOLS             (ENVIF_CMDS + 0x103)
#define CMD_R_ENVIF_KILL_ENG_MODE_TOOLS           (ENVIF_CMDS + 0x104)
#define CMD_ENVIF_GET_BIN_NAME                    (ENVIF_CMDS + 0x105)
#define CMD_R_ENVIF_GET_BIN_NAME                  (ENVIF_CMDS + 0x106)
#define CMD_ENVIF_GET_BIN_INFO			  (ENVIF_CMDS + 0x107)
#define CMD_R_ENVIF_GET_BIN_INFO		  (ENVIF_CMDS + 0x108)
#define CMD_ENVIF_GET_MAX_BIN_OBJECTS		  (ENVIF_CMDS + 0x109)
#define CMD_R_ENVIF_GET_MAX_BIN_OBJECTS		  (ENVIF_CMDS + 0x10a)
#define CMD_ENVIF_GET_SAMPLE_FREQ_DLOG            (ENVIF_CMDS + 0x10b)
#define CMD_R_ENVIF_GET_SAMPLE_FREQ_DLOG          (ENVIF_CMDS + 0x10c)
#define CMD_ENVIF_SET_SAMPLE_FREQ_DLOG            (ENVIF_CMDS + 0x10d)
#define CMD_R_ENVIF_SET_SAMPLE_FREQ_DLOG          (ENVIF_CMDS + 0x10e)
#define CMD_ENVIF_SET_TESTID_DLOG                 (ENVIF_CMDS + 0x10f)
#define CMD_R_ENVIF_SET_TESTID_DLOG               (ENVIF_CMDS + 0x110)
#define CMD_ENVIF_GET_TESTID_DLOG                 (ENVIF_CMDS + 0x111)
#define CMD_R_ENVIF_GET_TESTID_DLOG               (ENVIF_CMDS + 0x112)
#define CMD_ENVIF_SET_FILEFREQ_DLOG               (ENVIF_CMDS + 0x113)
#define CMD_R_ENVIF_SET_FILEFREQ_DLOG             (ENVIF_CMDS + 0x114)
#define CMD_ENVIF_GET_FILEFREQ_DLOG               (ENVIF_CMDS + 0x115)
#define CMD_R_ENVIF_GET_FILEFREQ_DLOG             (ENVIF_CMDS + 0x116)
#define CMD_ENVIF_SET_FILEDEST_DLOG               (ENVIF_CMDS + 0x117)
#define CMD_R_ENVIF_SET_FILEDEST_DLOG             (ENVIF_CMDS + 0x118)
#define CMD_ENVIF_GET_FILEDEST_DLOG               (ENVIF_CMDS + 0x119)
#define CMD_R_ENVIF_GET_FILEDEST_DLOG             (ENVIF_CMDS + 0x11a)
#define CMD_ENVIF_IS_LOG_DEFINED		  (ENVIF_CMDS + 0x11b)
#define CMD_R_ENVIF_IS_LOG_DEFINED		  (ENVIF_CMDS + 0x11c)
#define CMD_ENVIF_LOG_NUM_COLUMNS		  (ENVIF_CMDS + 0x11d)
#define CMD_R_ENVIF_LOG_NUM_COLUMNS		  (ENVIF_CMDS + 0x11e)
#define CMD_ENVIF_LOG_NUM_ROWS		          (ENVIF_CMDS + 0x11f)
#define CMD_R_ENVIF_LOG_NUM_ROWS		  (ENVIF_CMDS + 0x120)
#define CMD_ENVIF_LOG_GET_DATA_INT		  (ENVIF_CMDS + 0x121)
#define CMD_R_ENVIF_LOG_GET_DATA_INT		  (ENVIF_CMDS + 0x122)
#define CMD_ENVIF_LOG_GET_DATA_DOUBLE		  (ENVIF_CMDS + 0x123)
#define CMD_R_ENVIF_LOG_GET_DATA_DOUBLE		  (ENVIF_CMDS + 0x124)
#define CMD_ENVIF_LOG_GET_DATA_CHAR		  (ENVIF_CMDS + 0x125)
#define CMD_R_ENVIF_LOG_GET_DATA_CHAR		  (ENVIF_CMDS + 0x126)
#define CMD_ENVIF_LOG_GET_STORAGE_INT		  (ENVIF_CMDS + 0x127)
#define CMD_R_ENVIF_LOG_GET_STORAGE_INT		  (ENVIF_CMDS + 0x128)
#define CMD_ENVIF_LOG_GET_STORAGE_DOUBLE	  (ENVIF_CMDS + 0x129)
#define CMD_R_ENVIF_LOG_GET_STORAGE_DOUBLE	  (ENVIF_CMDS + 0x12a)
#define CMD_ENVIF_LOG_GET_STORAGE_CHAR		  (ENVIF_CMDS + 0x12b)
#define CMD_R_ENVIF_LOG_GET_STORAGE_CHAR	  (ENVIF_CMDS + 0x12c)
#define CMD_ENVIF_LOG_SET_DATA_INT		  (ENVIF_CMDS + 0x12d)
#define CMD_R_ENVIF_LOG_SET_DATA_INT		  (ENVIF_CMDS + 0x12e)
#define CMD_ENVIF_LOG_SET_DATA_DOUBLE		  (ENVIF_CMDS + 0x12f)
#define CMD_R_ENVIF_LOG_SET_DATA_DOUBLE		  (ENVIF_CMDS + 0x130)
#define CMD_ENVIF_LOG_SET_DATA_CHAR		  (ENVIF_CMDS + 0x131)
#define CMD_R_ENVIF_LOG_SET_DATA_CHAR		  (ENVIF_CMDS + 0x132)
#define CMD_ENVIF_LOG_RESET_DATA		  (ENVIF_CMDS + 0x133)
#define CMD_R_ENVIF_LOG_RESET_DATA		  (ENVIF_CMDS + 0x134)

#define CMD_ENVIF_GET_PROFILER_PATH     	(ENVIF_CMDS + 0x135)
#define CMD_R_ENVIF_GET_PROFILER_PATH   	(ENVIF_CMDS + 0x136)
#define CMD_ENVIF_SET_PROFILER_PATH    		(ENVIF_CMDS + 0x137)
#define CMD_R_ENVIF_SET_PROFILER_PATH   	(ENVIF_CMDS + 0x138)
#define CMD_ENVIF_GET_PROFILER_LEVEL    	(ENVIF_CMDS + 0x139)
#define CMD_R_ENVIF_GET_PROFILER_LEVEL	        (ENVIF_CMDS + 0x13a)
#define CMD_ENVIF_SET_PROFILER_LEVEL   		(ENVIF_CMDS + 0x13b)
#define CMD_R_ENVIF_SET_PROFILER_LEVEL 		(ENVIF_CMDS + 0x13c)
#define CMD_ENVIF_GET_PROFILER_WFC     		(ENVIF_CMDS + 0x13d)
#define CMD_R_ENVIF_GET_PROFILER_WFC   		(ENVIF_CMDS + 0x13e)
#define CMD_ENVIF_SET_PROFILER_WFC     		(ENVIF_CMDS + 0x13f)
#define CMD_R_ENVIF_SET_PROFILER_WFC   		(ENVIF_CMDS + 0x140)
#define CMD_ENVIF_GET_PROFILER_HTML    		(ENVIF_CMDS + 0x141)
#define CMD_R_ENVIF_GET_PROFILER_HTML   	(ENVIF_CMDS + 0x142)
#define CMD_ENVIF_SET_PROFILER_HTML     	(ENVIF_CMDS + 0x143)
#define CMD_R_ENVIF_SET_PROFILER_HTML   	(ENVIF_CMDS + 0x144)
#define CMD_ENVIF_VERIFY_PATTERN		(ENVIF_CMDS + 0x145)
#define CMD_R_ENVIF_VERIFY_PATTERN		(ENVIF_CMDS + 0x146)
#define CMD_ENVIF_VERIFY_PATTERNS		(ENVIF_CMDS + 0x147)
#define CMD_R_ENVIF_VERIFY_PATTERNS		(ENVIF_CMDS + 0x148)
#define CMD_ENVIF_GET_LOADED_PATTERNS		(ENVIF_CMDS + 0x149)
#define CMD_R_ENVIF_GET_LOADED_PATTERNS	 	(ENVIF_CMDS + 0x14a)		   
#define CMD_ENVIF_GET_NUM_LOADED_PATTERNS	(ENVIF_CMDS + 0x14b)
#define CMD_R_ENVIF_GET_NUM_LOADED_PATTERNS	(ENVIF_CMDS + 0x14c)
#define CMD_ENVIF_GET_INT_DATA			(ENVIF_CMDS + 0x14d)
#define CMD_R_ENVIF_GET_INT_DATA	       	(ENVIF_CMDS + 0x14e)
#define CMD_ENVIF_GET_EFFECTIVE_USERNAME       	(ENVIF_CMDS + 0x14f)
#define CMD_R_ENVIF_GET_EFFECTIVE_USERNAME      (ENVIF_CMDS + 0x150)
#define CMD_ENVIF_CONVERT_TO_AUTOBASE       	(ENVIF_CMDS + 0x151)
#define CMD_R_ENVIF_CONVERT_TO_AUTOBASE         (ENVIF_CMDS + 0x152)
#define CMD_ENVIF_PROGRAM_VALIDATE       	(ENVIF_CMDS + 0x153)
#define CMD_R_ENVIF_PROGRAM_VALIDATE            (ENVIF_CMDS + 0x154)

/* commands to serve evtc for session user environment variables information */
#define CMD_ENVIF_GET_USER_ENV                  (ENVIF_CMDS + 0x155)
#define CMD_R_ENVIF_GET_USER_ENV                (ENVIF_CMDS + 0x156)

#define CMD_ENVIF_ENVDEBUG_OPTION           (ENVIF_CMDS + 0x167)
#define CMD_R_ENVIF_ENVDEBUG_OPTION         (ENVIF_CMDS + 0x168)

/* commnads sent from ncif to tell envif that nicif is terminated because
 * the tester is restarted */
#define CMD_ENVIF_TESTER_RESTARTED		(ENVIF_CMDS + 0x157 + NO_REPLY_NEEDED)                  
#define CMD_ENVIF_EXEC_PAUSE                	(ENVIF_CMDS + 0x159)
#define CMD_R_ENVIF_EXEC_PAUSE			(ENVIF_CMDS + 0x15a)
#define CMD_ENVIF_EXEC_RESUME			(ENVIF_CMDS + 0x15b)
#define CMD_R_ENVIF_EXEC_RESUME			(ENVIF_CMDS + 0x15c)
#define CMD_ENVIF_IS_EXEC_PAUSED                (ENVIF_CMDS + 0x15d)
#define CMD_R_ENVIF_IS_EXEC_PAUSED              (ENVIF_CMDS + 0x15e)
#define CMD_ENVIF_START_OF_LOT                  (ENVIF_CMDS + 0x15f)
#define CMD_R_ENVIF_START_OF_LOT                (ENVIF_CMDS + 0x160)
#define CMD_ENVIF_END_OF_LOT                    (ENVIF_CMDS + 0x161) 
#define CMD_R_ENVIF_END_OF_LOT                  (ENVIF_CMDS + 0x162) 
#define CMD_ENVIF_EXECUTE_TEST_FLOW             (ENVIF_CMDS + 0x163)
#define CMD_R_ENVIF_EXECUTE_TEST_FLOW           (ENVIF_CMDS + 0x164)

/* commands to tell envif to abort loading */
#define CMD_ENVIF_ABORT_LOAD                    (ENVIF_CMDS + 0x165 + NO_REPLY_NEEDED)

#define CMD_ENVIF_SET_LOT_TYPE_SUMMARY          (ENVIF_CMDS + 0x169)
#define CMD_R_ENVIF_SET_LOT_TYPE_SUMMARY        (ENVIF_CMDS + 0x16a)
#define CMD_ENVIF_GET_LOT_TYPE_SUMMARY          (ENVIF_CMDS + 0x16b)
#define CMD_R_ENVIF_GET_LOT_TYPE_SUMMARY        (ENVIF_CMDS + 0x16c)
#define CMD_ENVIF_EXECUTE_FLOW_WITH_RESET       (ENVIF_CMDS + 0x16d)
#define CMD_R_ENVIF_EXECUTE_FLOW_WITH_RESET     (ENVIF_CMDS + 0x16e)

#define CMD_ENVIF_GET_MAIN_BGC_RESULT           (ENVIF_CMDS + 0x16f)
#define CMD_R_ENVIF_GET_MAIN_BGC_RESULT         (ENVIF_CMDS + 0x170) 
#define CMD_ENVIF_ENABLE_MAIN_BGC_RESULT        (ENVIF_CMDS + 0x171)
#define CMD_R_ENVIF_ENABLE_MAIN_BGC_RESULT      (ENVIF_CMDS + 0x172)
#define CMD_ENVIF_DISABLE_MAIN_BGC_RESULT       (ENVIF_CMDS + 0x173)
#define CMD_R_ENVIF_DISABLE_MAIN_BGC_RESULT     (ENVIF_CMDS + 0x174)
#define CMD_ENVIF_SET_SHOW_ALL_EXEC_TIME        (ENVIF_CMDS + 0x175)
#define CMD_R_ENVIF_SET_SHOW_ALL_EXEC_TIME      (ENVIF_CMDS + 0x176)
#define CMD_ENVIF_GET_SHOW_ALL_EXEC_TIME        (ENVIF_CMDS + 0x177)
#define CMD_R_ENVIF_GET_SHOW_ALL_EXEC_TIME      (ENVIF_CMDS + 0x178)

#define CMD_ENVIF_GET_BREAKPOINT_LIST           (ENVIF_CMDS + 0x179)
#define CMD_R_ENVIF_GET_BREAKPOINT_LIST         (ENVIF_CMDS + 0x17a) /* 125788 */
#define CMD_ENVIF_SET_BREAKPOINT_STATUS         (ENVIF_CMDS + 0x17b)
#define CMD_R_ENVIF_SET_BREAKPOINT_STATUS       (ENVIF_CMDS + 0x17c)
#define CMD_ENVIF_GET_BREAKPOINT_STATUS         (ENVIF_CMDS + 0x17d)
#define CMD_R_ENVIF_GET_BREAKPOINT_STATUS       (ENVIF_CMDS + 0x17e)
#define CMD_ENVIF_GET_BREAKPOINT_STATE          (ENVIF_CMDS + 0x17f)
#define CMD_R_ENVIF_GET_BREAKPOINT_STATE        (ENVIF_CMDS + 0x180)

/* ROBOT interface cmds  */
#define CMD_ENVIF_SET_CURI_EQUIP_LIST	        (ENVIF_CMDS + 0x181)
#define CMD_R_ENVIF_SET_CURI_EQUIP_LIST	        (ENVIF_CMDS + 0x182)
#define CMD_ENVIF_GET_NUM_ROBOTS	        (ENVIF_CMDS + 0x183)
#define CMD_R_ENVIF_GET_NUM_ROBOTS	        (ENVIF_CMDS + 0x184)
#define CMD_ENVIF_GET_ROBOT_NAMES	        (ENVIF_CMDS + 0x185)
#define CMD_R_ENVIF_GET_ROBOT_NAMES	        (ENVIF_CMDS + 0x186)
#define CMD_ENVIF_GET_ROBOT_NAME	        (ENVIF_CMDS + 0x187)
#define CMD_R_ENVIF_GET_ROBOT_NAME	        (ENVIF_CMDS + 0x188)
#define CMD_ENVIF_DELETE_CURI_EQUIP	        (ENVIF_CMDS + 0x189)
#define CMD_R_ENVIF_DELETE_CURI_EQUIP	        (ENVIF_CMDS + 0x18a)
#define CMD_ENVIF_INSERT_CURI_EQUIP	        (ENVIF_CMDS + 0x18b)
#define CMD_R_ENVIF_INSERT_CURI_EQUIP	        (ENVIF_CMDS + 0x18c)
#define CMD_ENVIF_DELETE_ROBOT_OPTIONS	        (ENVIF_CMDS + 0x18d)
#define CMD_R_ENVIF_DELETE_ROBOT_OPTIONS        (ENVIF_CMDS + 0x18e)
#define CMD_ENVIF_SET_ROBOT_OPTIONS	        (ENVIF_CMDS + 0x18f)
#define CMD_R_ENVIF_SET_ROBOT_OPTIONS        	(ENVIF_CMDS + 0x190)
#define CMD_ENVIF_GET_ROBOT_EQUIP_OBJECT        (ENVIF_CMDS + 0x191)
#define CMD_R_ENVIF_GET_ROBOT_EQUIP_OBJECT      (ENVIF_CMDS + 0x192)
#define CMD_ENVIF_GET_ROBOT_OPTION_OBJECT       (ENVIF_CMDS + 0x193)
#define CMD_R_ENVIF_GET_ROBOT_OPTION_OBJECT     (ENVIF_CMDS + 0x194)
#define CMD_ENVIF_SET_ACT_EXTINTF_OBJECT      	(ENVIF_CMDS + 0x195)
#define CMD_R_ENVIF_SET_ACT_EXTINTF_OBJECT	(ENVIF_CMDS + 0x196)
#define CMD_ENVIF_GET_ACT_EXTINTF_OBJECT       	(ENVIF_CMDS + 0x197)
#define CMD_R_ENVIF_GET_ACT_EXTINTF_OBJECT	(ENVIF_CMDS + 0x198)
#define CMD_ENVIF_DELETE_EXTINTF_OBJECT	       	(ENVIF_CMDS + 0x199)
#define CMD_R_ENVIF_DELETE_EXTINTF_OBJECT      	(ENVIF_CMDS + 0x19a)
#define CMD_ENVIF_INSERT_EXTINTF_OBJECT	       	(ENVIF_CMDS + 0x19b)
#define CMD_R_ENVIF_INSERT_EXTINTF_OBJECT      	(ENVIF_CMDS + 0x19c)
#define CMD_ENVIF_GET_NUM_EXTINTF_OBJECTS      	(ENVIF_CMDS + 0x19d)
#define CMD_R_ENVIF_GET_NUM_EXTINTF_OBJECTS    	(ENVIF_CMDS + 0x19e)
#define CMD_ENVIF_GET_EXTINTF_NAME       	(ENVIF_CMDS + 0x19f)
#define CMD_R_ENVIF_GET_EXTINTF_NAME     	(ENVIF_CMDS + 0x1a0)
#define CMD_ENVIF_GET_EXTINTF_NAMES       	(ENVIF_CMDS + 0x1a1)
#define CMD_R_ENVIF_GET_EXTINTF_NAMES     	(ENVIF_CMDS + 0x1a2)
#define CMD_ENVIF_GET_NUM_DLOG_ATTRIBUTES       (ENVIF_CMDS + 0x1a3)
#define CMD_R_ENVIF_GET_NUM_DLOG_ATTRIBUTES     (ENVIF_CMDS + 0x1a4)
#define CMD_ENVIF_GET_DLOG_ATTRIBUTE_STRING     (ENVIF_CMDS + 0x1a5)
#define CMD_R_ENVIF_GET_DLOG_ATTRIBUTE_STRING   (ENVIF_CMDS + 0x1a6)
#define CMD_ENVIF_SET_DLOG_ATTRIBUTE            (ENVIF_CMDS + 0x1a7)
#define CMD_R_ENVIF_SET_DLOG_ATTRIBUTE          (ENVIF_CMDS + 0x1a8)

#define CMD_ENVIF_GET_NUM_SELECT_SITES_MODULE  	(ENVIF_CMDS + 0x1a9)
#define CMD_R_ENVIF_GET_NUM_SELECT_SITES_MODULE	(ENVIF_CMDS + 0x1aa)
#define CMD_ENVIF_GET_NUM_LOAD_SITES_MODULE    	(ENVIF_CMDS + 0x1ab)
#define CMD_R_ENVIF_GET_NUM_LOAD_SITES_MODULE  	(ENVIF_CMDS + 0x1ac)
#define CMD_ENVIF_GET_SELECTED_SITES_MODULE    	(ENVIF_CMDS + 0x1ad)
#define CMD_R_ENVIF_GET_SELECTED_SITES_MODULE  	(ENVIF_CMDS + 0x1ae)
#define CMD_ENVIF_GET_LOADED_SITES_MODULE      	(ENVIF_CMDS + 0x1af)
#define CMD_R_ENVIF_GET_LOADED_SITES_MODULE    	(ENVIF_CMDS + 0x1b0)

#define CMD_ENVIF_GET_BIN_COUNTS                (ENVIF_CMDS + 0x1b1)
#define CMD_R_ENVIF_GET_BIN_COUNTS              (ENVIF_CMDS + 0x1b2)

#define CMD_ENVIF_GET_PROFILER_MAKECSV    	(ENVIF_CMDS + 0x1b3)
#define CMD_R_ENVIF_GET_PROFILER_MAKECSV	(ENVIF_CMDS + 0x1b4)
#define CMD_ENVIF_SET_PROFILER_MAKECSV   	(ENVIF_CMDS + 0x1b5)
#define CMD_R_ENVIF_SET_PROFILER_MAKECSV 	(ENVIF_CMDS + 0x1b6)

#define CMD_ENVIF_GET_PROFILER_ENABLE_STATS     (ENVIF_CMDS + 0x1b7)
#define CMD_R_ENVIF_GET_PROFILER_ENABLE_STATS   (ENVIF_CMDS + 0x1b8)
#define CMD_ENVIF_SET_PROFILER_ENABLE_STATS     (ENVIF_CMDS + 0x1b9)
#define CMD_R_ENVIF_SET_PROFILER_ENABLE_STATS   (ENVIF_CMDS + 0x1ba)

#define CMD_ENVIF_SET_WAFER_INFORMATION		(ENVIF_CMDS + 0x1bb)
#define CMD_R_ENVIF_SET_WAFER_INFORMATION	(ENVIF_CMDS + 0x1bc)
#define CMD_ENVIF_SET_WAFER_CENTER_DIE		(ENVIF_CMDS + 0x1bd)
#define CMD_R_ENVIF_SET_WAFER_CENTER_DIE	(ENVIF_CMDS + 0x1be)
#define CMD_ENVIF_SET_WAFER_COORD_DIRECTION	(ENVIF_CMDS + 0x1bf)
#define CMD_R_ENVIF_SET_WAFER_COORD_DIRECTION	(ENVIF_CMDS + 0x1c0)
#define CMD_ENVIF_SET_WAFER_FIRST_DIE		(ENVIF_CMDS + 0x1c1)
#define CMD_R_ENVIF_SET_WAFER_FIRST_DIE		(ENVIF_CMDS + 0x1c2)
#define CMD_ENVIF_SET_WAFER_REFERENCE_DIE	(ENVIF_CMDS + 0x1c3)
#define CMD_R_ENVIF_SET_WAFER_REFERENCE_DIE	(ENVIF_CMDS + 0x1c4)

#define CMD_ENVIF_GET_PROFILER_SAMPLE_SIZE      (ENVIF_CMDS + 0x1c5)
#define CMD_R_ENVIF_GET_PROFILER_SAMPLE_SIZE    (ENVIF_CMDS + 0x1c6)
#define CMD_ENVIF_SET_PROFILER_SAMPLE_SIZE      (ENVIF_CMDS + 0x1c7)
#define CMD_R_ENVIF_SET_PROFILER_SAMPLE_SIZE    (ENVIF_CMDS + 0x1c8)

#define CMD_ENVIF_SET_QA_MODE                   (ENVIF_CMDS + 0x1c9)
#define CMD_R_ENVIF_SET_QA_MODE                 (ENVIF_CMDS + 0x1ca)
#define CMD_ENVIF_GET_QA_MODE                   (ENVIF_CMDS + 0x1cb)
#define CMD_R_ENVIF_GET_QA_MODE                 (ENVIF_CMDS + 0x1cc)

#define CMD_ENVIF_SET_TYPE_DLOG                 (ENVIF_CMDS + 0x1cd)
#define CMD_R_ENVIF_SET_TYPE_DLOG               (ENVIF_CMDS + 0x1ce)
#define CMD_ENVIF_GET_TYPE_DLOG                 (ENVIF_CMDS + 0x1cf)
#define CMD_R_ENVIF_GET_TYPE_DLOG               (ENVIF_CMDS + 0x1d0)

#define CMD_ENVIF_SET_SAMPLING_ENABLE                       (ENVIF_CMDS + 0x1d1)
#define CMD_R_ENVIF_SET_SAMPLING_ENABLE                   (ENVIF_CMDS + 0x1d2)
#define CMD_ENVIF_SET_SAMPLING_ENABLE_PER_TEST      (ENVIF_CMDS + 0x1d3)
#define CMD_R_ENVIF_SET_SAMPLING_ENABLE_PER_TEST  (ENVIF_CMDS + 0x1d4)

#define CMD_ENVIF_GET_SAMPLING_ENABLE                           (ENVIF_CMDS + 0x1d5)
#define CMD_R_ENVIF_GET_SAMPLING_ENABLE                       (ENVIF_CMDS + 0x1d6)
#define CMD_ENVIF_GET_SAMPLING_ENABLE_PER_TEST          (ENVIF_CMDS + 0x1d7)
#define CMD_R_ENVIF_GET_SAMPLING_ENABLE_PER_TEST      (ENVIF_CMDS + 0x1d8)

#define CMD_ENVIF_GET_SAMPLING_START_AFTER                   (ENVIF_CMDS + 0x1d9)
#define CMD_R_ENVIF_GET_SAMPLING_START_AFTER               (ENVIF_CMDS + 0x1da)
#define CMD_ENVIF_GET_SAMPLING_INTERVAL                         (ENVIF_CMDS + 0x1db)
#define CMD_R_ENVIF_GET_SAMPLING_INTERVAL                      (ENVIF_CMDS + 0x1dc)

#define CMD_ENVIF_SET_SKIPPING_ENABLE                            (ENVIF_CMDS + 0x1dd)
#define CMD_R_ENVIF_SET_SKIPPING_ENABLE                        (ENVIF_CMDS + 0x1de)
#define CMD_ENVIF_GET_SKIPPING_ENABLE                            (ENVIF_CMDS + 0x1df)
#define CMD_R_ENVIF_GET_SKIPPING_ENABLE                        (ENVIF_CMDS + 0x1e0)

#define CMD_ENVIF_SET_SKIPPING                                          (ENVIF_CMDS + 0x1e1)
#define CMD_R_ENVIF_SET_SKIPPING                                      (ENVIF_CMDS + 0x1e2)
#define CMD_ENVIF_GET_SKIPPING                                         (ENVIF_CMDS + 0x1e3)
#define CMD_R_ENVIF_GET_SKIPPING                                     (ENVIF_CMDS + 0x1e4)

#define CMD_ENVIF_GET_TEST_NUMBERS              (ENVIF_CMDS + 0x1e5)
#define CMD_R_ENVIF_GET_TEST_NUMBERS            (ENVIF_CMDS + 0x1e6)

#define CMD_ENVIF_SET_QA_RETEST_COUNT       (ENVIF_CMDS + 0x1e7)
#define CMD_R_ENVIF_SET_QA_RETEST_COUNT   (ENVIF_CMDS + 0x1e8)
#define CMD_ENVIF_GET_QA_RETEST_COUNT       (ENVIF_CMDS + 0x1e9)
#define CMD_R_ENVIF_GET_QA_RETEST_COUNT   (ENVIF_CMDS + 0x1ea)

#define CMD_ENVIF_SET_SUMMARY_QA        (ENVIF_CMDS + 0x1eb)
#define CMD_R_ENVIF_SET_SUMMARY_QA      (ENVIF_CMDS + 0x1ec)

// BSB 150549 11-20-2013 TransientDetect support
#define CMD_ENVIF_SET_TRANSIENT_DETECT          (ENVIF_CMDS + 0x1ed)
#define CMD_R_ENVIF_SET_TRANSIENT_DETECT        (ENVIF_CMDS + 0x1ee)
#define CMD_ENVIF_GET_TRANSIENT_DETECT          (ENVIF_CMDS + 0x1ef)
#define CMD_R_ENVIF_GET_TRANSIENT_DETECT        (ENVIF_CMDS + 0x1f0)

#define CMD_ENVIF_SET_SUBSTRATE_INFORMATION	(ENVIF_CMDS + 0x1f1)
#define CMD_R_ENVIF_SET_SUBSTRATE_INFORMATION	(ENVIF_CMDS + 0x1f2)

#define CMD_ENVIF_GET_SCAN_FAILCOUNT      (ENVIF_CMDS + 0x1f3)
#define CMD_R_ENVIF_GET_SCAN_FAILCOUNT    (ENVIF_CMDS + 0x1f4)
#define CMD_ENVIF_SET_SCAN_FAILCOUNT      (ENVIF_CMDS + 0x1f5)
#define CMD_R_ENVIF_SET_SCAN_FAILCOUNT    (ENVIF_CMDS + 0x1f6)

#define CMD_ENVIF_GET_PROFILER_PRESENTATION   (ENVIF_CMDS + 0x1f7)
#define CMD_R_ENVIF_GET_PROFILER_PRESENTATION (ENVIF_CMDS + 0x1f8)
#define CMD_ENVIF_SET_PROFILER_PRESENTATION   (ENVIF_CMDS + 0x1f9)
#define CMD_R_ENVIF_SET_PROFILER_PRESENTATION (ENVIF_CMDS + 0x1fa)
#define CMD_ENVIF_SET_LOT_RETEST              (ENVIF_CMDS + 0x1fb)
#define CMD_R_ENVIF_SET_LOT_RETEST            (ENVIF_CMDS + 0x1fc)
#define CMD_ENVIF_GET_LOT_RETEST              (ENVIF_CMDS + 0x1fd)
#define CMD_R_ENVIF_GET_LOT_RETEST            (ENVIF_CMDS + 0x1fe)

#define CMD_ENVIF_GET_PLUGIN_LIST       (ENVIF_CMDS + 0x1ff)
#define CMD_R_ENVIF_GET_PLUGIN_LIST     (ENVIF_CMDS + 0x200)

#define CMD_ENVIF_MULTISITE_SET_EXPRESSION     (ENVIF_CMDS + 0x201)
#define CMD_R_ENVIF_MULTISITE_SET_EXPRESSION   (ENVIF_CMDS + 0x202)

#define CMD_ENVIF_GET_PROTECTED_PROGRAM        (ENVIF_CMDS + 0x203)
#define CMD_R_ENVIF_GET_PROTECTED_PROGRAM      (ENVIF_CMDS + 0x204)

 
/* State Notification Commands */
#define CMD_PROG_CHANGE                 (STATE_NOTIFY_CMDS + 0x001 + NO_REPLY_NEEDED)
#define CMD_PROG_RUN_DONE               (STATE_NOTIFY_CMDS + 0x003 + NO_REPLY_NEEDED)
#define CMD_TC_BOOTING                  (STATE_NOTIFY_CMDS + 0x005 + NO_REPLY_NEEDED)
#define CMD_TESTER_READY                (STATE_NOTIFY_CMDS + 0x007 + NO_REPLY_NEEDED)
#define CMD_AUTOMODE_CHANGE             (STATE_NOTIFY_CMDS + 0x009 + NO_REPLY_NEEDED)
#define CMD_EXPR_CHANGE                 (STATE_NOTIFY_CMDS + 0x00b + NO_REPLY_NEEDED)
#define CMD_DLOG_CHANGE                 (STATE_NOTIFY_CMDS + 0x00d + NO_REPLY_NEEDED)
#define CMD_STREAM_CHANGE               (STATE_NOTIFY_CMDS + 0x00f + NO_REPLY_NEEDED)
#define CMD_OBJECT_CHANGE               (STATE_NOTIFY_CMDS + 0x011 + NO_REPLY_NEEDED)

#define CMD_NEW_STATE_NOTIFICATION      (STATE_NOTIFY_CMDS + 0x013)
#define CMD_R_NEW_STATE_NOTIFICATION    (STATE_NOTIFY_CMDS + 0x014)
#define CMD_APPEND_STATE_NOTIFICATION   (STATE_NOTIFY_CMDS + 0x015)
#define CMD_R_APPEND_STATE_NOTIFICATION (STATE_NOTIFY_CMDS + 0x016)
#define CMD_DELETE_STATE_NOTIFICATION   (STATE_NOTIFY_CMDS + 0x017)
#define CMD_R_DELETE_STATE_NOTIFICATION (STATE_NOTIFY_CMDS + 0x018)
#define CMD_APPEND_EXPRESSION           (STATE_NOTIFY_CMDS + 0x019)
#define CMD_R_APPEND_EXPRESSION         (STATE_NOTIFY_CMDS + 0x01a)
#define CMD_DELETE_EXPRESSION           (STATE_NOTIFY_CMDS + 0x01b)
#define CMD_R_DELETE_EXPRESSION         (STATE_NOTIFY_CMDS + 0x01c)
#define CMD_APPEND_OBJECT               (STATE_NOTIFY_CMDS + 0x01d)
#define CMD_R_APPEND_OBJECT             (STATE_NOTIFY_CMDS + 0x01e)
#define CMD_DELETE_OBJECT               (STATE_NOTIFY_CMDS + 0x01f)
#define CMD_R_DELETE_OBJECT             (STATE_NOTIFY_CMDS + 0x020)
#define CMD_CLOSE_STATE_NOTIFICATION    (STATE_NOTIFY_CMDS + 0x021)
#define CMD_R_CLOSE_STATE_NOTIFICATION  (STATE_NOTIFY_CMDS + 0x022)

#define CMD_MODVAR_CHANGE               (STATE_NOTIFY_CMDS + 0x023 + NO_REPLY_NEEDED)

#define CMD_EVTC_CONNECTED              (STATE_NOTIFY_CMDS + 0x025 + NO_REPLY_NEEDED)
#define CMD_EVTC_DISCONNECTED           (STATE_NOTIFY_CMDS + 0x027 + NO_REPLY_NEEDED)

#define CMD_OP_MODE_CHANGED             (STATE_NOTIFY_CMDS + 0x029 + NO_REPLY_NEEDED)

#define CMD_ALARM_CHANGE                (STATE_NOTIFY_CMDS + 0x031 + NO_REPLY_NEEDED)
#define CMD_GEM_RUNNING                 (STATE_NOTIFY_CMDS + 0x033 + NO_REPLY_NEEDED)
#define CMD_WAFER_CHANGE	       	(STATE_NOTIFY_CMDS + 0x035 + NO_REPLY_NEEDED)
#define CMD_TESTER_STATE_CHANGE         (STATE_NOTIFY_CMDS + 0x037 + NO_REPLY_NEEDED)
#define CMD_LOT_CHANGE                  (STATE_NOTIFY_CMDS + 0x039 + NO_REPLY_NEEDED)
#define CMD_SELECTED_SITES_CHANGE       (STATE_NOTIFY_CMDS + 0x03b + NO_REPLY_NEEDED)
#define CMD_LOADED_SITES_CHANGE       	(STATE_NOTIFY_CMDS + 0x03d + NO_REPLY_NEEDED)
#define CMD_TESTER_MESSAGE       	(STATE_NOTIFY_CMDS + 0x03f + NO_REPLY_NEEDED)
#define CMD_GEM_STATE_CHANGE            (STATE_NOTIFY_CMDS + 0x041 + NO_REPLY_NEEDED)
#define CMD_GEM_TERMINAL_MESSAGE        (STATE_NOTIFY_CMDS + 0x043 + NO_REPLY_NEEDED)
#define CMD_RECIPE_DECODE	        (STATE_NOTIFY_CMDS + 0x045 + NO_REPLY_NEEDED)
#define CMD_DECODED_RECIPE	        (STATE_NOTIFY_CMDS + 0x047 + NO_REPLY_NEEDED)
#define CMD_RECIPE_STATUS	        (STATE_NOTIFY_CMDS + 0x049 + NO_REPLY_NEEDED)
#define CMD_DATALOG_CHANGE	        (STATE_NOTIFY_CMDS + 0x04b + NO_REPLY_NEEDED)


/* ev_interrupt_daemon commands */
#define CMD_INTERRUPT_CONNECT          (INTERRUPT_DAEMON_CMDS + 0x001)
#define CMD_R_INTERRUPT_CONNECT        (INTERRUPT_DAEMON_CMDS + 0x002)
#define CMD_INTERRUPT_REGISTER         (INTERRUPT_DAEMON_CMDS + 0x003)
#define CMD_R_INTERRUPT_REGISTER       (INTERRUPT_DAEMON_CMDS + 0x004)


typedef struct
    {
    TEXT    build_path[256] /*ALIGN_BYTE*/;
    TEXT    build_time[256] /*ALIGN_BYTE*/;
    } CMD_R_INQ_BLD_INFO_T;

/* As of 05/15/2002, this struct doesn't appear to be used in the system */
typedef struct
    {
    LCOUNT  rev /*ALIGN_WORD*/;            /* ?? */
    } CMD_R_INQ_REVISION_T;

/*-h- VOID cmd_set_my_type (type)
 *
 *      WORD    type    - 
 *
 *      Cmd_set_my_type established the type of the program attached.
 */

#define CMD_SET_MY_TYPE     (ANY_CMDS + 0x00d)
#define CMD_R_SET_MY_TYPE   (ANY_CMDS + 0x00e)

typedef struct                                        
    {
    WORD    type /*ALIGN_WORD*/;
    } CMD_SET_MY_TYPE_T;

/*-h- VOID cmd_add_dbg_flgs (dflags, sflags)
 *
 *      LWORD   dflags  - standard debug flags
 *      LWORD   sflags  - subsystem flags
 *
 *      Cmd_add_dbg_flags ORs the flags with the current set.
 */

#define CMD_ADD_DBG_FLGS    (ANY_CMDS + 0x00f)
#define CMD_R_ADD_DBG_FLGS  (ANY_CMDS + 0x010)

typedef struct
    {
    LWORD    dflags /*ALIGN_WORD*/; 
    LWORD    sflags /*ALIGN_WORD*/;
    } CMD_DBG_FLGS_T;

/*-f- CMD_DBG_FLGS_T cmd_inq_dbg_flgs ()
 *
 *      Cmd_inq_dbg_flags returns the current value for debug and sybsystem 
 *      flags.
 */

#define CMD_INQ_DBG_FLGS    (ANY_CMDS + 0x011)
#define CMD_R_INQ_DBG_FLGS  (ANY_CMDS + 0x012)

/*-f- VOID cmd_clr_dbg_flgs ()
 *
 *      Cmd_clr_dbg_flags sets all debug flags off.
 */

#define CMD_CLR_DBG_FLGS    (ANY_CMDS + 0x013)
#define CMD_R_CLR_DBG_FLGS  (ANY_CMDS + 0x014)

/*-h- VOID cmd_set_tester (tester)
 *
 *      COUNT   len     - walign (strlen (tester) + 1)
 *      TEXT    *tester 
 *
 *      Cmd_set_tester changes the tester currently connected to.
 */

#define CMD_SET_TESTER        (ANY_CMDS + 0x0015)
#define CMD_R_SET_TESTER      (ANY_CMDS + 0x0016)

typedef struct
    {
    COUNT   len /*ALIGN_WORD*/;
    } CMD_TESTER_T;

/*-f- TEXT *cmd_get_tester (len)
 *
 *      COUNT   len     - walign (strlen (tester) + 1)
 *
 *      Cmd_get_tester returns the tester currently connected to.
 *
 *      Uses CMD_TESTER_T structure
 */

#define CMD_GET_TESTER        (ANY_CMDS + 0x0017)
#define CMD_R_GET_TESTER      (ANY_CMDS + 0x0018)

/*-h- VOID cmd_set_printer (printer)
 *
 *      COUNT   len     - walign (strlen (printer) + 1)
 *      TEXT    *printer 
 *
 *      Cmd_set_printer changes the printer currently connected to.
 */

#define CMD_SET_PRINTER        (ANY_CMDS + 0x0019)
#define CMD_R_SET_PRINTER      (ANY_CMDS + 0x001A)

typedef struct
    {
    COUNT   len /*ALIGN_WORD*/;
    } CMD_PRINTER_T;

/*-f- TEXT *cmd_get_printer (len)
 *
 *      COUNT   len     - walign (strlen (printer) + 1)
 *
 *      Cmd_get_printer returns the printer currently connected to.
 *
 *      Uses CMD_PRINTER_T structure
 */

#define CMD_GET_PRINTER        (ANY_CMDS + 0x001B)
#define CMD_R_GET_PRINTER      (ANY_CMDS + 0x001C)       


/* FAPROC Commands */
#define CMD_FAPROC_INVOKE_STRING           	(FAPROC_CMDS + 0x001)
#define CMD_R_FAPROC_INVOKE_STRING           	(FAPROC_CMDS + 0x002)
#define CMD_FAPROC_INVOKE_STRING_SITE          	(FAPROC_CMDS + 0x003)
#define CMD_R_FAPROC_INVOKE_STRING_SITE         (FAPROC_CMDS + 0x004)
#define CMD_FAPROC_INVOKE_STRING_PARAM          (FAPROC_CMDS + 0x005)
#define CMD_R_FAPROC_INVOKE_STRING_PARAM        (FAPROC_CMDS + 0x006)
#define CMD_FAPROC_INVOKE_STRING_PARAM_SITE     (FAPROC_CMDS + 0x007)
#define CMD_R_FAPROC_INVOKE_STRING_PARAM_SITE   (FAPROC_CMDS + 0x008)
#define CMD_FAPROC_SET_LONG     		(FAPROC_CMDS + 0x009)
#define CMD_R_FAPROC_SET_LONG   		(FAPROC_CMDS + 0x00a)
#define CMD_FAPROC_SET_LONG_SITE     		(FAPROC_CMDS + 0x00b)
#define CMD_R_FAPROC_SET_LONG_SITE   		(FAPROC_CMDS + 0x00c)
#define CMD_FAPROC_SET_STRING    		(FAPROC_CMDS + 0x00d)
#define CMD_R_FAPROC_SET_STRING   		(FAPROC_CMDS + 0x00e)
#define CMD_FAPROC_SET_STRING_SITE    		(FAPROC_CMDS + 0x00f)
#define CMD_R_FAPROC_SET_STRING_SITE   		(FAPROC_CMDS + 0x010)
#define CMD_FAPROC_GET_STRING    		(FAPROC_CMDS + 0x011)
#define CMD_R_FAPROC_GET_STRING   		(FAPROC_CMDS + 0x012)
#define CMD_FAPROC_GET_STRING_SITE    		(FAPROC_CMDS + 0x013)
#define CMD_R_FAPROC_GET_STRING_SITE   		(FAPROC_CMDS + 0x014)
#define CMD_FAPROC_GET_LONG    			(FAPROC_CMDS + 0x015)
#define CMD_R_FAPROC_GET_LONG   		(FAPROC_CMDS + 0x016)
#define CMD_FAPROC_GET_LONG_SITE    		(FAPROC_CMDS + 0x017)
#define CMD_R_FAPROC_GET_LONG_SITE   		(FAPROC_CMDS + 0x018)
#define CMD_FAPROC_GET_EQUIP_LIST    		(FAPROC_CMDS + 0x019)
#define CMD_R_FAPROC_GET_EQUIP_LIST   		(FAPROC_CMDS + 0x01a)
#define CMD_FAPROC_SERVER_CONNECTION    	(FAPROC_CMDS + 0x01b)
#define CMD_R_FAPROC_SERVER_CONNECTION   	(FAPROC_CMDS + 0x01c)
#define CMD_FAPROC_LOAD_LIBRARY    		(FAPROC_CMDS + 0x01d)
#define CMD_R_FAPROC_LOAD_LIBRARY   		(FAPROC_CMDS + 0x01e)
#define CMD_FAPROC_UNLOAD_LIBRARY    		(FAPROC_CMDS + 0x01f)
#define CMD_R_FAPROC_UNLOAD_LIBRARY   		(FAPROC_CMDS + 0x020)
#define CMD_FAPROC_GET_LIBRARY_LIST    		(FAPROC_CMDS + 0x021)
#define CMD_R_FAPROC_GET_LIBRARY_LIST   	(FAPROC_CMDS + 0x022)
#define CMD_FAPROC_GENERIC_BD    		(FAPROC_CMDS + 0x023)
#define CMD_R_FAPROC_GENERIC_BD   		(FAPROC_CMDS + 0x024)
#define CMD_FAPROC_SEND_COMMAND    		(FAPROC_CMDS + 0x025)
#define CMD_R_FAPROC_SEND_COMMAND   		(FAPROC_CMDS + 0x026)

// CGEM Commands
#define CMD_CGEM_GET_STATUS			(CGEM_CMDS + 0x001)
#define CMD_R_CGEM_GET_STATUS			(CGEM_CMDS + 0x002)
#define CMD_CGEM_GET_RECIPE_LIST       		(CGEM_CMDS + 0x003)
#define CMD_R_CGEM_GET_RECIPE_LIST     		(CGEM_CMDS + 0x004)
#define CMD_CGEM_UPLOAD_RECIPE			(CGEM_CMDS + 0x005)
#define CMD_R_CGEM_UPLOAD_RECIPE       		(CGEM_CMDS + 0x006)
#define CMD_CGEM_DOWNLOAD_RECIPE	       	(CGEM_CMDS + 0x007)
#define CMD_R_CGEM_DOWNLOAD_RECIPE	       	(CGEM_CMDS + 0x008)
#define CMD_CGEM_CREATE_RECIPE			(CGEM_CMDS + 0x009)
#define CMD_R_CGEM_CREATE_RECIPE	       	(CGEM_CMDS + 0x00A)
#define CMD_CGEM_DELETE_RECIPE			(CGEM_CMDS + 0x00B)
#define CMD_R_CGEM_DELETE_RECIPE	       	(CGEM_CMDS + 0x00C)
#define CMD_CGEM_LOAD_RECIPE			(CGEM_CMDS + 0x00D)
#define CMD_R_CGEM_LOAD_RECIPE			(CGEM_CMDS + 0x00E)
#define CMD_CGEM_SELECT_RECIPE			(CGEM_CMDS + 0x00F)
#define CMD_R_CGEM_SELECT_RECIPE	       	(CGEM_CMDS + 0x010)
#define CMD_CGEM_OPEN_RECIPE			(CGEM_CMDS + 0x011)
#define CMD_R_CGEM_OPEN_RECIPE			(CGEM_CMDS + 0x012)
#define CMD_CGEM_CLOSE_RECIPE			(CGEM_CMDS + 0x013)
#define CMD_R_CGEM_CLOSE_RECIPE			(CGEM_CMDS + 0x014)
#define CMD_CGEM_GET_LINK_STATE			(CGEM_CMDS + 0x015)
#define CMD_R_CGEM_GET_LINK_STATE	       	(CGEM_CMDS + 0x016)
#define CMD_CGEM_GET_DEFAULT_LINK_STATE	       	(CGEM_CMDS + 0x017)
#define CMD_R_CGEM_GET_DEFAULT_LINK_STATE    	(CGEM_CMDS + 0x018)
#define CMD_CGEM_GET_CONTROL_STATE		(CGEM_CMDS + 0x019)
#define CMD_R_CGEM_GET_CONTROL_STATE	       	(CGEM_CMDS + 0x01A)
#define CMD_CGEM_GET_DEFAULT_CONTROL_STATE    	(CGEM_CMDS + 0x01B)
#define CMD_R_CGEM_GET_DEFAULT_CONTROL_STATE   	(CGEM_CMDS + 0x01C)
#define CMD_CGEM_GET_SPOOL_STATE		(CGEM_CMDS + 0x01D)
#define CMD_R_CGEM_GET_SPOOL_STATE	       	(CGEM_CMDS + 0x01E)
#define CMD_CGEM_SET_LINK_STATE			(CGEM_CMDS + 0x01F)
#define CMD_R_CGEM_SET_LINK_STATE	       	(CGEM_CMDS + 0x020)
#define CMD_CGEM_SET_DEFAULT_LINK_STATE	       	(CGEM_CMDS + 0x021)
#define CMD_R_CGEM_SET_DEFAULT_LINK_STATE	(CGEM_CMDS + 0x022)
#define CMD_CGEM_SET_CONTROL_STATE	       	(CGEM_CMDS + 0x023)
#define CMD_R_CGEM_SET_CONTROL_STATE	       	(CGEM_CMDS + 0x024)
#define CMD_CGEM_SET_CONTROL_SUB_STATE	       	(CGEM_CMDS + 0x025)
#define CMD_R_CGEM_SET_CONTROL_SUB_STATE       	(CGEM_CMDS + 0x026)
#define CMD_CGEM_SET_DEFAULT_CONTROL_STATE     	(CGEM_CMDS + 0x027)
#define CMD_R_CGEM_SET_DEFAULT_CONTROL_STATE	(CGEM_CMDS + 0x028)
#define CMD_CGEM_MSG_TO_HOST			(CGEM_CMDS + 0x029)
#define CMD_R_CGEM_MSG_TO_HOST			(CGEM_CMDS + 0x02A)
#define CMD_CGEM_ACK_MSG_RECEIVED		(CGEM_CMDS + 0x02B)
#define CMD_R_CGEM_ACK_MSG_RECEIVED	       	(CGEM_CMDS + 0x02C)


// COMMAND_NOTIFY cmds.
#define CMD_NEW_COMMAND_NOTIFICATION      (COMMAND_NOTIFY_CMDS + 0x001)
#define CMD_R_NEW_COMMAND_NOTIFICATION    (COMMAND_NOTIFY_CMDS + 0x002)
#define CMD_APPEND_COMMAND_NOTIFICATION   (COMMAND_NOTIFY_CMDS + 0x003)
#define CMD_R_APPEND_COMMAND_NOTIFICATION (COMMAND_NOTIFY_CMDS + 0x004)
#define CMD_DELETE_COMMAND_NOTIFICATION   (COMMAND_NOTIFY_CMDS + 0x005)
#define CMD_R_DELETE_COMMAND_NOTIFICATION (COMMAND_NOTIFY_CMDS + 0x006)
#define CMD_CLOSE_COMMAND_NOTIFICATION    (COMMAND_NOTIFY_CMDS + 0x007)
#define CMD_R_CLOSE_COMMAND_NOTIFICATION  (COMMAND_NOTIFY_CMDS + 0x008)

#define CMD_RECIPE_AVAILABLE_NOTIFICATION  	(COMMAND_NOTIFY_CMDS + 0x009)
#define CMD_R_RECIPE_AVAILABLE_NOTIFICATION	(COMMAND_NOTIFY_CMDS + 0x00A)
#define CMD_RECIPE_DECODE_NOTIFICATION		(COMMAND_NOTIFY_CMDS + 0x00B + NO_REPLY_NEEDED)
#define CMD_RECIPE_STATUS_NOTIFICATION		(COMMAND_NOTIFY_CMDS + 0x00D + NO_REPLY_NEEDED)

#endif /* CMDS_H */
