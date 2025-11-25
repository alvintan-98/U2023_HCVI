/*  tcif_cmds.h  - header file which contains all dsp_msg commands and their
 *                 corresponding data structures handled by tcif. 
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *          "include/head_util.h"
 *          "include/cmds.h"
 *
 *  Revision History: 
 *
 *  01-10-10    ming    LTXun17586:  Added TC_INQ_TC_TCTYPE command
 *  01-01-07    vas     Added TC_INV_EV_REQUEST_INV command
 *  00-10-10    jjl     Added partial powerup support
 *  00-07-17    alam    Added action bus commands
 *  97-08-12    gjr     Added INVENTORY_REBUILD to the dispatch consts.
 *  97-07-03    gjr     Added INVENTORY_BOARD_CHANS to the dispatch consts.
 *  96-10-21    gjr     Added the inventory function dispatch constants.
 *  96-04-26    bnk     Added new data structure for pif initialization.
 *  95-Feb-27   RTP     SPR 5059 autostart tm sims, change TC_SIMS_CONFIGURED to
 *                      TC_SIM_CONFIGURED and TC_SIM_NOT_CONFIGURED
 *  07-22-94    JEC     On 8-bit elements, replaced ALIGN_WORD with ALIGN_BYTE
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  94-Nov-08   RTP     Added TC_SIMS_CONFIGURED
 *  Jun-24-92   tga     Added TC_TH_PWR_ON & TC_R_TH_PWR_ON.
 *  06-24-92    alb     Added TC_DEL_OCS_TP and TC_R_DEL_OCS_TP
 *  92-Jan-26   RTP     Added TC_LOAD_VMS_CAL_FILE and TC_LOAD_VMS_CAL_FILE_T 
 *  05-15-91    AMM     Added TC_INQ_TP_PATH, it's response and TC_R_INQ_TP_PATH_T
 *                          structure for the message data.
 *  04-12-91    FLB     Added field tc_in_auto_mode to struct TC_R_INQ_TC_STS_T so
 *                          that it can be returned as part of the status info.
 *  01-10-91    jfs     Added #ifndef TCIF_CMDS_H protection
 *  10-10-90    FLB     Added new command TC_INQ_LOAD_FILE and struct TC_INQ_LOAD_FILE_T
 *                          to provide the ability to determine the file name used
 *                          to load a TM.
 *  10-05-90    FLB     Added new command TC_CONFIG_TM in location where
 *                          TC_ACTIVE_TPNAME was deleted.
 *                          Also added struct TC_CONFIG_TM_T to expose the correct
 *                          structure for the command.
 *  06-22-90    Alla    Added  command TC_INQ_DL_STATE and DL_STATE structure
 *                          for immediate mode dlist to printer
 *  02-05-90    FLB&AJB Added command TC_INQ_DP_INVENTORY and TC_R_INQ_DP_INVENTORY
 *                          and TC_R_INQ_DP_INVENTORY_T.
 *  02-01-90    NDG     Added TC_LWF_START, TC_LWF_END
 *  12-14-89    FLB     Deleted the tp_name and len fields from structure
 *                          TC_RUN_TPNAME_PROC_T
 *                          because the commands which it are now only able
 *                          to operate upon the currently active program since there
 *                          can only be one program loaded per head.
 *                      Changed TC_RUN_TPNAME_PROC_T to TC_RUN_ACT_TP_PROC_T so that
 *                          it matches the command it is meant for.
 *                      Deleted struct TC_RUN_TPNAME_PROC_HDR since TC_RUN_TPNAME_PROC_T
 *                          can now be used in its place.
 *                      Deleted definition for TC_ACTIVE_TPNAME and TC_R_ACTIVE_TPNAME
 *                          since there are no loaded programs other than the current
 *                          one, the currently active program cannot be changed.
 *                      Changed
 *                              TC_DEL_TPNAME        to TC_DEL_ACT_TP        
 *                              TC_R_DEL_TPNAME      to TC_R_DEL_ACT_TP        
 *                              TC_RUN_TPNAME        to TC_RUN_ACT_TP        
 *                              TC_R_RUN_TPNAME      to TC_R_RUN_ACT_TP      
 *                              TC_RUN_TPNAME_PROC   to TC_RUN_ACT_TP_PROC   and
 *                              TC_R_RUN_TPNAME_PROC to TC_R_RUN_ACT_TP_PROC 
 *                          so that the users can be found, and their use of the
 *                          TP_NAME_T structure can be eliminated.
 *  09-14-89    FLB     Added definitions for tc commands TC_INQ_SLOT_EN and
 *                          TC_R_INQ_SLOT_EN and added the definition of struct
 *                          TC_INQ_SLOT_EN_T so that the TC can get the card enable
 *                          mask for a slot of any type of crate.
 *  09-08-89    FLB     Altered the structs TC_R_INQ_DEBUG_HDR and TC_R_INQ_DEBUG_T
 *                          by deleting the field debug_head.
 *                      Altered the struct TC_R_INQ_TCIF_STS_T by removing field
 *                          'tell_dbg_of_reboot' and adding field 'head_count'.
 *                          This necessitated the requirement of needing head_util.h.
 *                      Added field tell_dbg_of_reboot to the structs 
 *                          TC_R_INQ_DEBUG_HDR and TC_R_INQ_DEBUG_T since it makes more
 *                          sense in these 'per head' structs.
 */
 
#ifndef TCIF_CMDS_H
/* ignore */
#define TCIF_CMDS_H
/* end_ignore */

#include "include/cmds.h"
#include "include/ltx_lib.h"

#define TC_LOAD_TMNAME          (TCIF_CMDS + 0x001) /* load by tm id and drvr name  */
#define TC_R_LOAD_TMNAME        (TCIF_CMDS + 0x002)        
#define TC_LD_TMNAME            (TCIF_CMDS + 0x003) /* load by slot, crate, drvr name */
#define TC_R_LD_TMNAME          (TCIF_CMDS + 0x004)        
                                
#define TC_R_LOAD_TPNAME        (TCIF_CMDS + 0x006)
#define TC_DEL_ACT_TP           (TCIF_CMDS + 0x007)
#define TC_R_DEL_ACT_TP         (TCIF_CMDS + 0x008)   

/* the space after the '#' below is required to prevent the cmd_text processor from
 * considering the line a define to be extracted. since doing so deletes only the
 * define leaving the characters preceding it causing compilation errors.
 * 
 *# define TC_ACTIVE_TPNAME        (TCIF_CMDS + 0x009) ** obsolete **
 *# define TC_R_ACTIVE_TPNAME      (TCIF_CMDS + 0x00a) ** obsolete **
 */
#define TC_CONFIG_TM            (TCIF_CMDS + 0x009)
#define TC_R_CONFIG_TM          (TCIF_CMDS + 0x00a)

#define TC_RUN_ACT_TP           (TCIF_CMDS + 0x00b)
#define TC_R_RUN_ACT_TP         (TCIF_CMDS + 0x00c)
#define TC_RUN_ACT_TP_PROC      (TCIF_CMDS + 0x00d)
#define TC_R_RUN_ACT_TP_PROC    (TCIF_CMDS + 0x00e)

/* Commands which cause the tcif to interrupt the tc */

#define FIRST_INTERRUPT_CMD     (TCIF_CMDS + 0x101) 
                                  
#define TC_REBOOT               (TCIF_CMDS + 0x101) 
#define TC_R_REBOOT             (TCIF_CMDS + 0x102) 
#define TC_ABORT                (TCIF_CMDS + 0x103) 
#define TC_R_ABORT              (TCIF_CMDS + 0x104) 
#define TC_HALT                 (TCIF_CMDS + 0x105) 
#define TC_R_HALT               (TCIF_CMDS + 0x106) 
#define TC_STOP                 (TCIF_CMDS + 0x107) 
#define TC_R_STOP               (TCIF_CMDS + 0x108) 
#define TC_TRAP_TO_LTXMON       (TCIF_CMDS + 0x109) 
#define TC_R_TRAP_TO_LTXMON     (TCIF_CMDS + 0x10a) 
#define TC_RST_TO_LTXMON        (TCIF_CMDS + 0x10b) 
#define TC_R_RST_TO_LTXMON      (TCIF_CMDS + 0x10c) 
#define TC_ASYNC_REBOOT         (TCIF_CMDS + 0x10d + NO_REPLY_NEEDED)
#define TC_ASYNC_ABORT          (TCIF_CMDS + 0x10f + NO_REPLY_NEEDED)
#define TC_ASYNC_HALT           (TCIF_CMDS + 0x111 + NO_REPLY_NEEDED)
#define TC_ASYNC_STOP           (TCIF_CMDS + 0x113 + NO_REPLY_NEEDED)
#define PARTIAL_POWERUP         (TCIF_CMDS + 0x115 + NO_REPLY_NEEDED)

#define LAST_INTERRUPT_CMD      (TCIF_CMDS + 0x1ff)
                                 
/* commands handled solely by tcif  */

#define FIRST_TCIF_CMD          (TCIF_CMDS + 0x201)

#define TC_INQ_ACTIVE_TP        (TCIF_CMDS + 0x201)
#define TC_R_INQ_ACTIVE_TP      (TCIF_CMDS + 0x202)
#define TC_INQ_DEBUG            (TCIF_CMDS + 0x203)
#define TC_R_INQ_DEBUG          (TCIF_CMDS + 0x204)
#define TC_INQ_LOADED_TP        (TCIF_CMDS + 0x205)
#define TC_R_INQ_LOADED_TP      (TCIF_CMDS + 0x206)
#define TC_INQ_TC_STATUS        (TCIF_CMDS + 0x207)
#define TC_R_INQ_TC_STATUS      (TCIF_CMDS + 0x208)
#define TC_INQ_TCIF_STS         (TCIF_CMDS + 0x209)
#define TC_R_INQ_TCIF_STS       (TCIF_CMDS + 0x20a)

#define TC_LOCK                 (TCIF_CMDS + 0x20b)
#define TC_R_LOCK               (TCIF_CMDS + 0x20c)
#define TC_UNLOCK               (TCIF_CMDS + 0x20d)
#define TC_R_UNLOCK             (TCIF_CMDS + 0x20e)

#define TC_SET_SYS_P            (TCIF_CMDS + 0x20f)
#define TC_R_SET_SYS_P          (TCIF_CMDS + 0x210)
#define TC_SET_USER_P           (TCIF_CMDS + 0x211)
#define TC_R_SET_USER_P         (TCIF_CMDS + 0x212)
#define TC_SET_SYS_R            (TCIF_CMDS + 0x213)
#define TC_R_SET_SYS_R          (TCIF_CMDS + 0x214)
#define TC_SET_USER_R           (TCIF_CMDS + 0x215)
#define TC_R_SET_USER_R         (TCIF_CMDS + 0x216)
#define TC_INQ_CMDF             (TCIF_CMDS + 0x217)
#define TC_R_INQ_CMDF           (TCIF_CMDS + 0x218)
                        
#define TC_TIMEOUT              (TCIF_CMDS + 0x219)
#define TC_R_TIMEOUT            (TCIF_CMDS + 0x21a)
#define TC_SET_DBUS_TO          (TCIF_CMDS + 0x21b)
#define TC_R_SET_DBUS_TO        (TCIF_CMDS + 0x21c)
#define TC_SET_TC_TO            (TCIF_CMDS + 0x21d)
#define TC_R_SET_TC_TO          (TCIF_CMDS + 0x21e)

#define TC_LWF_START            (TCIF_CMDS + 0x21f)
#define TC_R_LWF_START          (TCIF_CMDS + 0x220)
#define TC_LWF_END              (TCIF_CMDS + 0x221)
#define TC_R_LWF_END            (TCIF_CMDS + 0x222)
                                                      
#define TC_INQ_LOAD_FILE        (TCIF_CMDS + 0x225)
#define TC_R_INQ_LOAD_FILE      (TCIF_CMDS + 0x226)

/* Fusion Inventory commands */
#define TC_INV_EV_RUN_INV           (TCIF_CMDS + 0x229)
#define TC_R_INV_EV_RUN_INV         (TCIF_CMDS + 0x22a)
#define TC_INV_EV_RPC_END           (TCIF_CMDS + 0x22b)
#define TC_R_INV_EV_RPC_END         (TCIF_CMDS + 0x22c)
#define TC_INV_RPC_ADD_DELTA_BDS    (TCIF_CMDS + 0x22d)
#define TC_R_INV_RPC_ADD_DELTA_BDS  (TCIF_CMDS + 0x22e)
#define TC_INV_DATA_ADD_DELTA_BDS   (TCIF_CMDS + 0x22f)
#define TC_R_INV_DATA_ADD_DELTA_BDS (TCIF_CMDS + 0x230)
#define TC_INV_RPC_GET_IU_BD_DATA   (TCIF_CMDS + 0x231)
#define TC_R_INV_RPC_GET_IU_BD_DATA (TCIF_CMDS + 0x232)
#define TC_INV_DATA_GET_IU_BD_DATA  (TCIF_CMDS + 0x233)
#define TC_R_INV_DATA_GET_IU_BD_DATA (TCIF_CMDS+ 0x234)

#define TC_RUN_FUSION_PROG      (TCIF_CMDS + 0x235 + NO_REPLY_NEEDED)
#define TC_RUN_FUSION_SUBFLOW   (TCIF_CMDS + 0x237 + NO_REPLY_NEEDED)

/* Action Bus Commands */
#define CMD_GET_ACTION_BUS_START_CHAN    (TCIF_CMDS + 0x239)
#define CMD_R_GET_ACTION_BUS_START_CHAN  (TCIF_CMDS + 0x23a)

/* Fusion Inventory command */
#define TC_INV_EV_REQUEST_INV       (TCIF_CMDS + 0x241 + NO_REPLY_NEEDED)

#define LAST_TCIF_CMD           (TCIF_CMDS + 0x2ff)
      
/* commands from tc */
                      
#define TC_INQ_OCS_TP           (TCIF_CMDS + 0x307)
#define TC_R_INQ_OCS_TP         (TCIF_CMDS + 0x308)
#define TC_LD_OCS_TP            (TCIF_CMDS + 0x309)
#define TC_R_LD_OCS_TP          (TCIF_CMDS + 0x30a)
#define TC_INQ_TP_NAME          (TCIF_CMDS + 0x30b)
#define TC_R_INQ_TP_NAME        (TCIF_CMDS + 0x30c) 
#define TC_INQ_CRATE_EEPROM     (TCIF_CMDS + 0x30d)
#define TC_R_INQ_CRATE_EEPROM   (TCIF_CMDS + 0x30e)
#define TC_INQ_BOARD_EEPROM     (TCIF_CMDS + 0x30f)
#define TC_R_INQ_BOARD_EEPROM   (TCIF_CMDS + 0x310)
#define TC_AUTO_MODE            (TCIF_CMDS + 0x311)
#define TC_R_AUTO_MODE          (TCIF_CMDS + 0x312)

#define TC_CRATE_POWERED_UP     (TCIF_CMDS + 0x313 + NO_REPLY_NEEDED)

    /* remember that commands must be odd */

#define TC_INQ_SLOT_EN          (TCIF_CMDS + 0x315)
#define TC_R_INQ_SLOT_EN        (TCIF_CMDS + 0x316)

#define TC_INQ_DP_INVENTORY     (TCIF_CMDS + 0x317)
#define TC_R_INQ_DP_INVENTORY   (TCIF_CMDS + 0x318)    
   
#define TC_INQ_TP_PATH          (TCIF_CMDS + 0x319)
#define TC_R_INQ_TP_PATH        (TCIF_CMDS + 0x31a)
#define TC_DEL_OCS_TP           (TCIF_CMDS + 0x31b)
#define TC_R_DEL_OCS_TP         (TCIF_CMDS + 0x31c)
#define TC_TH_PWR_ON            (TCIF_CMDS + 0x31d)
#define TC_R_TH_PWR_ON          (TCIF_CMDS + 0x31e)
#define TC_SIM_CONFIGURED       (TCIF_CMDS + 0x31f + NO_REPLY_NEEDED)
#define TC_SIM_NOT_CONFIGURED   (TCIF_CMDS + 0x321 + NO_REPLY_NEEDED)

/* Inventory commands */
#define INVENTORY_ALL_CHANS         (TCIF_CMDS + 0x323) 
#define INVENTORY_ALL_CHANS_R       (TCIF_CMDS + 0x324) 
#define INVENTORY_GET_BOARD         (TCIF_CMDS + 0x325) 
#define INVENTORY_GET_BOARD_R       (TCIF_CMDS + 0x326) 
#define INVENTORY_IU_PRESENT        (TCIF_CMDS + 0x327) 
#define INVENTORY_IU_PRESENT_R      (TCIF_CMDS + 0x328) 
#define INVENTORY_GET_BD_INFO       (TCIF_CMDS + 0x329) 
#define INVENTORY_GET_BD_INFO_R     (TCIF_CMDS + 0x32a) 
#define INVENTORY_GET_EE_DATA       (TCIF_CMDS + 0x32b) 
#define INVENTORY_GET_EE_DATA_R     (TCIF_CMDS + 0x32c) 
#define INVENTORY_SELECT_BDS        (TCIF_CMDS + 0x32d) 
#define INVENTORY_SELECT_BDS_R      (TCIF_CMDS + 0x32e) 
#define INVENTORY_BOARD_CHANS       (TCIF_CMDS + 0x32f)
#define INVENTORY_BOARD_CHANS_R     (TCIF_CMDS + 0x330) 
#define INVENTORY_REBUILD           (TCIF_CMDS + 0x331)
#define INVENTORY_REBUILD_R         (TCIF_CMDS + 0x332) 
#define INVENTORY_GET_ALL_CRATES    (TCIF_CMDS + 0x333)
#define INVENTORY_GET_ALL_CRATES_R  (TCIF_CMDS + 0x334)
#define INVENTORY_SCM_CHANS         (TCIF_CMDS + 0x335) 
#define INVENTORY_SCM_CHANS_R       (TCIF_CMDS + 0x336) 



/* This tells the TCIF to send the contents of a file */
#define TCIF_SEND_FILE              (TCIF_CMDS + 0x341)
#define TCIF_R_SEND_FILE            (TCIF_CMDS + 0x342)

/* This tells the TCIF to perform specific powerup commands */
#define TCIF_PWR_CMD                (TCIF_CMDS + 0x343 + NO_REPLY_NEEDED)

/* Tester Archive commands */
#define TC_ARCHIVE_DLOG_FILE             (TCIF_CMDS + 0x351)
#define TC_R_ARCHIVE_DLOG_FILE           (TCIF_CMDS + 0x352)
#define TC_ARCHIVE_ENABLED               (TCIF_CMDS + 0x353)
#define TC_R_ARCHIVE_ENABLED             (TCIF_CMDS + 0x354)
#define TC_ARCHIVE_LOG_EVENT             (TCIF_CMDS + 0x355)
#define TC_R_ARCHIVE_LOG_EVENT           (TCIF_CMDS + 0x356)


/* Tells the tcif to bring back directed cal stuff 0x371 - 0x38f */
#define TC_DIR_CAL_GET_CALSPECS     (TCIF_CMDS + 0x371)
#define TC_DIR_CAL_GET_CALSPECS_R   (TCIF_CMDS + 0x372)
#define TC_DIR_CAL_GET_CF_SPECS     (TCIF_CMDS + 0x373)
#define TC_DIR_CAL_GET_CF_SPECS_R   (TCIF_CMDS + 0x374)
#define TC_DIR_CAL_GET_AP_SPECS     (TCIF_CMDS + 0x375)
#define TC_DIR_CAL_GET_AP_SPECS_R   (TCIF_CMDS + 0x376)
#define TC_DIR_CAL_GET_LD_SPECS     (TCIF_CMDS + 0x377)
#define TC_DIR_CAL_GET_LD_SPECS_R   (TCIF_CMDS + 0x378)
#define TC_DIR_CAL_CALFILE_NAME     (TCIF_CMDS + 0x379)
#define TC_DIR_CAL_CALFILE_NAME_R   (TCIF_CMDS + 0x37a)
#define TC_DIR_CAL_GET_HEADER_STR   (TCIF_CMDS + 0x37b)
#define TC_DIR_CAL_GET_HEADER_STR_R (TCIF_CMDS + 0x37c)
#define TC_DIR_CAL_GET_CAL_AGE      (TCIF_CMDS + 0x37d)
#define TC_DIR_CAL_GET_CAL_AGE_R    (TCIF_CMDS + 0x37e)
#define TC_DIR_CAL_CAL_IS_PRESENT   (TCIF_CMDS + 0x37f)
#define TC_DIR_CAL_CAL_IS_PRESENT_R (TCIF_CMDS + 0x380)

//digital subsystem support
#define TC_INQ_DIGITAL_BASELINE       (TC_CMDS + 0x393)
#define TC_R_INQ_DIGITAL_BASELINE     (TC_CMDS + 0x394)


/* These commands are for partial powerup */
#define POWER_HDWR_CRATE            (TCIF_CMDS + 0x401 + NO_REPLY_NEEDED)
#define POWER_HDWR_TH               (TCIF_CMDS + 0x403 + NO_REPLY_NEEDED)
#define POWER_HDWR_NO_INV           (TCIF_CMDS + 0x405 + NO_REPLY_NEEDED)


typedef struct
    {
    BOOL    debug_session;
    BOOL    tell_dbg_of_reboot;
    WORD    debug_id; 
    COUNT   len;                    /* walign (strlen(debug_tp) + 1) */
    TEXT    debug_tp[MAX_PATH_LEN + 1];
    } TC_R_INQ_DEBUG_T; 


//note: the header is natually aligned
typedef struct
    {
    BOOL    debug_session;
    BOOL    tell_dbg_of_reboot;
    WORD    debug_id; 
    COUNT   len;
    } TC_R_INQ_DEBUG_HDR;    

#ifdef UNUSED_CADENCE
typedef struct
    {
    BOOL    using_suntc;
    } TC_R_INQ_TC_TCTYPE_T;
#endif // UNUSED_CADENCE

typedef struct
    {
    BOOL    tc_on;           
    BOOL    tc_alive;
    BOOL    tc_running; 
    BOOL    debug_session;
    BOOL    locked; 
    BOOL    enable_timeouts;
    COUNT   dbus_timeout;
    COUNT   tc_timeout;
    } TC_R_INQ_TC_STS_T;


typedef struct
    {
    TEXT    cmdf[2];                /* command file name */
    } TC_SET_CMDF_T;


typedef struct
    {
    TEXT    sys_pwr_up[200];        /* 200 instead of MAX_PNAME so all of   */
    TEXT    user_pwr_up[200];       /* these will fit in one dsp_msg buffer */
    TEXT    sys_reboot[200];
    TEXT    user_reboot[200];
    } TC_R_INQ_CMDF_T;  



typedef struct
    {
    COUNT   year;
    COUNT   month;
    COUNT   day;
    } TC_R_INQ_DATE_T;


typedef struct
    {
    COUNT   hour;
    COUNT   minute;
    COUNT   second;
    } TC_R_INQ_TIME_T;


typedef struct
    {  
    BOOL      dlog;                 /* dlog on or off                        */
    BOOL      dlist_to_io;          /* dlist to dnif on or off               */  
    BOOL      dlist_to_printer;     /* dlist to printer on or off            */ 
    BOOL      dlist_fmt;           /* current page format                   */   
    BOOL      filter_fail_alarm;    /* dlist only fails and alarms           */
    WORD      skip_filter;          /* number of parts to skip between prints*/       
    BOOL      filter_other;         /* other filters                         */
    } DL_STATE;   


#endif /* TCIF_CMDS_H */

