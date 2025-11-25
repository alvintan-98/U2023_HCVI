/* tcif.h  -  header file for tc interface portion of dsp80 code 
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1984, LTX Corporation
 *
 * Revision History
 *
 * 98-01-19 jrm     Changed some print flags to adhere to EVX/COE streams.
 * 97-08-21 ken     Added EV_EXEC_EVENT and JMP_EV_EXEC_ERROR
 * 97-03-29 gjr     Removed inventory filenames from here to inventory/inv_top_manager.c
 * 97-02-07 ken     Added JMP_NONE so comparison to NULL is obvious,& 2.5 compiler is happy
 * 96-11-04 gjr     Added P_NO_OVERRIDE flag to the pr() flags for SPR 5274
 * 96-10-22 gjr     Added name_filter_list file name.
 * 96-04-26 bnk     Added PIF_EVENT, JMP_PIF_ERROR.
 * 96-04-12 bkd/ctucker  Added JMP_INTERRUPT_ERROR for new error handler.
 *                      (SPR #7623)
 * 96-03-06 gjr     Added P_STDHDR for printing to stdhdr
 * 96-02-22 rjn     Added long jump status for SBUS timeouts/errors in
 *                      sparc_nic  
 * 95-10-13 gjr     Added P_SYSHDR for printing to syshdr
 * 95-04-21 sherryl Changed LDLIST_T to use FULL_PATH_LEN instead of 256.
 * 04-06-95 rjn     Added long jump status for select error (part of vme change)
 * 09-14-94 dano    Switched #defines for CLOCK_EVENT and DLOG_EVENT.
 * 08-26-94 dano    Added #define for SOCKET_EVENT as part of plan to select on both
 *                      sockets and enet driver in 'tcif_tc.c'.
 * 06-14-94 JEC     Changed P_ALL to P_LTX_ALL because of name conflict with 
 *                  gnu compiler, /usr/include/sys/procset.h.
 * 06-09-94 JEC     Added NAME_PNAMLEN_MAX for SUN port. Replaces name_$pnamlen_max 
 * 06-07-94 JEC     Moved ENET names here -- needed isolation from apollo pbu stuff.
 * 05-19-94 JEC     Added JMP_DLOG_ERROR to long jmp table.
 * 05-02-94 JEC     Moved definition of OBJECT_T to tcif_objects.h
 * 07-14-92 alb     spr 164: added level member to FNAMES struct
 * 91-11-18 jfs     ANSI Conversion.
 * 03-27-90 JFS     Added pathnames for tc boot loader.
 * 03-14-90 JFS     Added constants for the hw_type routine (YECCH!!!)
 * 12-06-89 JFS     Added several new JMP_ status codes for driver packaging
 */
                 
#ifndef TCIF_H
#define TCIF_H

#include "include/ltx_names.h"
#include <stdio.h>
#include "include/dsp_msg.h"  
#include "include/paths.h"

/*  Hardware type codes for hw_type (); */

#define HW_MBIF     1
#define HW_ENET     2

/* event count stuff 
 *  TC_EVENT was the event count associated with an interrupt from the
 *      tc when the tc wrote to the command register.  Now an interrupt
 *      can be from the command register, power up or down.  
 *  To incorperate the two new interrupts, TC_EVENT will continue to be the 
 *      index into the event_count arrays signifying an interrupt from the
 *      tc.  However, three new constants will be used:
 *
 *          TC_CMD_EVENT     - interrupt from command register
 *          PWR_UP_EVENT     - interrupt from power up 
 *          PWR_DOWN_EVENT   - interrupt from power down
 */
/* Note- These defines are supposed to be order-independent, but at least some of them
   aren't.  The first four (0-3) should remain as they are because they are event count
   sources.  If changed, it may cause problems in ec2_$wait calls in tcif_tc.c */

#define TC_EVENT         0
#define DSPIF_EVENT      1       /* obsolete sr5.0 */
#define NICIF_EVENT      1       /* new sr5.0      */
#define SOCKET_EVENT     1       /* For tcif_tc.c select on sockets using ec2_$wait(). */
#define CLOCK_EVENT      2
#define POLL_CLOCK_EVENT 3      /* Poll timeout */
#define DLOG_EVENT       3
/* a TC_CMD_EVENT is a message from the TC, not to be confused with
 * stuff like TC_REBOOT and I_CRASHED these are 'special commands'
 * according to the orginal TC docs.  These special commands are a
 * TC_SPECIAL_EVENT.  Isn't that special!
 */
#define TC_CMD_EVENT      4

#define PWR_UP_EVENT      5
#define PWR_DOWN_EVENT    6
#define TC_OPEN_EVENT     7 /* mailbox equivalent of
power up */
#define TC_CLOSE_EVENT    8       /* mailbox equivalent of power down */
#define NET_EVENT         9
#define PIF_EVENT         10
#define EV_EXEC_H1_EVENT  11
#define CADENCE_H1_EVENT  12
#define TC_SPECIAL_EVENT  13
#define EV_EXEC_H1_NEW_CONNECTION_EVENT 14
#define EV_EXEC_H2_EVENT  15
#define EV_EXEC_H2_NEW_CONNECTION_EVENT 16
#define ANY_EV_EXEC_EVENT 17
#define CADENCE_H2_EVENT  18
#define ANY_CADENCE_EVENT 19
#define NO_EVENT         20
#define ANY_EVENT         -1  

#define EC_CLK_ONE_SEC  4       /* clock event is .25 secs */

#define DLOG_BUFSIZE    100000

/* long jump status */
#define JMP_NONE             0
#define JMP_PWR_UP          11
#define JMP_PWR_DOWN        12
#define JMP_TC_OPEN         13
#define JMP_TC_CLOSE        14
#define JMP_TIME_OUT        15
#define JMP_TC_REBOOT       16 
#define JMP_TC_RESET        17
#define JMP_DBUS_ERROR      18  
#define JMP_LOAD_ERROR      19 
#define JMP_SIM_ERROR       20  
#define JMP_TC_CRASHED      21
#define JMP_CMDF_ERROR      22
#define JMP_POWERUP_ERROR   23
#define JMP_ILL_RESET       24
#define JMP_DATA_LEN_ERROR  25
#define JMP_ILL_CONTINUE    26
#define JMP_DLOG_ERROR      27
#define JMP_UNKNOWN_CMD     28
#define JMP_SELECT_ERROR    29
#define JMP_SBUS_TIMEOUT    30
#define JMP_SBUS_BUSSERR    31
#define JMP_SBUS_UNKNOWN_ERR 32
#define JMP_PIF_ERROR       33
#define JMP_INTERRUPT_ERROR 34
#define JMP_EV_EXEC_ERROR   35
#define JMP_CADENCE_ERROR   36
#define JMP_CADENCE_SOCK_EOF 37
#define JMP_PROC_ERROR      38
#define JMP_WRONG_LTXtc     39


/* return status to tcif.c */

#define ERROR_DURING_BOOT   0xff000001
                           
/* types of global initialization */

#define PWR_UP_INIT     1
#define PWR_DOWN_INIT   2   

/* dbus states */

#define DS_NEED_SEND_BUFFER     1
#define DS_NEED_BUFFER_EMPTY    2
#define DS_NEED_SEND_BUFFER_C   3
#define DS_NEED_BUFFER_EMPTY_C  4 
#define DS_WAIT_FOR_REPLY       5
#define DS_GETTING_BUFFER       6
#define DS_RESETTING_TC         7
#define DS_DBUS_CHECKER         8
#define DS_SENDING_BUFFER       9  
#define DS_INTERRUPTING_TC      10
#define DS_NEED_I_WAS_RESET     11

/* timeout constants */

#define NO_TIMEOUT  -1

/* load list definition */

typedef struct ldlist LDLIST_T;
typedef struct ldlist 
    {
    LDLIST_T    *next;
    COUNT       tp_no;                  /* test plan number */
    TEXT        tp_name[FULL_PATH_LEN]; /* name of test plan */
    };                     

/* file list */

typedef struct fl_list FL_LIST;
typedef struct fl_list
    {
    FL_LIST *next;
    FILE    *fv;
    };        

/* File name array */

typedef struct
    { 
    COUNT   level;
    TEXT    leaf[MAX_FNAME];
    TEXT    path[MAX_PNAME];
    } FNAMES;
                 
/* queue for commands */
                          
#define ADD_TO_TOP      1
#define ADD_TO_BOTTOM   2 

typedef struct cmd_list CMD_LIST;   /* for command + continuations */
typedef struct cmd_list
    {
    CMD_LIST    *next;
    DSP_MSG     cmd;
    };

typedef struct cmd_q CMD_Q;     /* command queue */
typedef struct cmd_q
    {
    CMD_Q       *next;              /* next item in queue           */
    COUNT       source;             /* event type for this command  */
    CMD_LIST    *cmd_list;          /* command + continuations      */
    };                         

/* String to init OCS 40 char display */

#define OCS_INIT_STR        "\nOCS Display Init:\024\016\022\n" 

/* pr() & pr_queue() flags */

#define P_NO_OVERRIDE   0x0000
#define P_OCS           0x0001
#define P_STD           0x0002  /* STDOUT */
#define P_FILE          0x0004
#define P_PRT           0x0008  /* printf */
#define P_BOOT          0x0010  /* BOOTUP_MSG */
#define P_ERROR         0x0040  /* STDERR */

#define P_BTUP      (P_BOOT | P_FILE)
#define P_IO        (P_OCS | P_STD)
#define P_MSG       (P_PRT | P_STD)
#define P_LOG       (P_FILE | P_PRT)
#define P_LTX_ALL   (P_OCS | P_PRT | P_FILE | P_STD)
#define P_DBG       (P_OCS | P_STD | P_PRT) /* till we get monit */
#define P_DBG_M     (P_OCS | P_STD)         /* till we get monit */
#define P_FOUT      (P_STD | P_FILE)        /* head dependant and file. */

           
/* default tcif file names */

#define TCIF_MAIN_FNAME     "tcif_main"
#define TCIF_SUNTC_FNAME    "tcif_suntc"
#define TCIF_SIM_FNAME      "tcif_sim"
#define TCIF_LOG_FILE       "tcif_log"
#define LOG_FILE_LEN        30000         
#define ENET_DDF_NAME       "enet.ddf"

/*TCIF_MAIN_PNAME, TCIF_SUNTC_PNAME, TCIF_SIM_PNAME, ENET_UCODE_NAME
 * are declared in ltx_names.h*/

                                                 
/* default tc file names */

#define TC_OP_FNAME         "tc.blf"
#define TC_SUN_FNAME        "tc_sun"
#define TC_SIM_FNAME        "tc"
#define FFP_FNAME           "ffp.bin"
#define VP_FNAME            "vp.blf"
#define TC_BOOT_FNAME       "tcboot.blf"

/*TC_OP_PNAME, TC_SUN_PNAME, TC_SIM_PNAME, FFP_PNAME, VP_PNAME, TC_BOOT_PNAME
 *are declaredin ltx_names.h*/

/* startup file names */

#define SYS_PWR_UP_FNAME    "sys_pwr_up"
#define USER_PWR_UP_FNAME   "user_pwr_up"
#define SYS_REBOOT_FNAME    "sys_reboot"
#define USER_REBOOT_FNAME   "user_reboot"

/*SYS_PWR_UP_PNAME, USER_PWR_UP_PNAME, SYS_REBOOT_PNAME, USER_REBOOT_PNAME
 *are declared in ltx_names.h*/

/* Moved here as part of Domain-to-Unix Port */
#define NAME_PNAMLEN_MAX 256  /* was name_$pnamlen_max in apollo/base.h */

#endif /* TCIF_H */

