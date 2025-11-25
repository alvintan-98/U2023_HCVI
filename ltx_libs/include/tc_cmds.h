/*  
 *             Copyright 1986-1994 LTX Corporation, Westwood, MA
 *
 *  tc_cmds.h  - header file which defines of all the tc commands
 *               and their corresponding data structures.
 *
 * Revision History:
 *
 *  02-04-19    phu     Disabled ALIGN_WORD macro in TC_EEPROM_INIT_T
 *  01-01-03    yam     Added TC_GET_PIN_LIST & TC_PARTIAL_POWERUP
 *  00-07-25    bkd     Added TC_READ_SMS_VAR command.
 *  99-11-23    wbm     Added TC_SD_IS_ACTIVE
 *  99-11-18    ll      Added TC_GET_EEPROM_BY_CRATE_SLOT
 *  98-12-02    ll      Added TC_GET_SOCKET_ADAPTER
 *  98-05-14    ll      Added TC_GET_TM_ADDR_INFO
 *  97-04-23    gjr     Added vp commands
 *  96-07-15    pk      SPR #8571 - add TC_IS_SIMULATOR, and reply
 *  96-06-24    JEC     Added TC_LOAD_MCC_CAL/TC_R_LOAD_MCC_CAL command/response
 *                      for dp master clock cal file load on bootup.
 *  95-09-12    jec     Added TC_ENABLE_VIRTUAL, TC_R_ENABLE_VIRTUAL
 *                      TC_LOAD_VIRTUAL_EEPROM, TC_R_LOAD_VIRTUAL_EEPROM
 *  95-Mar-03   RTP     Added TC_LOAD_SIM_EEPROM TC_R_LOAD_SIM_EEPROM
 *  02/09/95    rjn     Removed vp80 commands and added CSPI commands 
 *  12-21-94    Ken     Added TC_REQ_POBJ_LOAD_HDR_SIZE as the explicit header size due
 *                          to compiler differences in calculations of header size.
 *  94-Nov-01   RTP     Added TC_START_SIM_TM TC_R_START_SIM_TM to start the tm simulators
 *  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
 *                      Added explicit include of cmds.h, instead of assuming
 *                          it has been included elsewhere.
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  03-24-94    alam    Added ALIGN_WORD to TC_STS_REQ_T struture to solve SUN alignment 
 *                      problem. Need to include ltx_std.h                      
 *  12/15/93    pk      SPR #2807 - move TC_CHAN_ALARM_STS, etc. to tc_tm_alarms.h
 *  11-18-93    pk      SPR #2807 - add TC_CHAN_ALARM_STS
 *  08-30-93    bkd     Added TC_LOAD_MS_CALS/TC_R_LOAD_MS_CALS command/response and
 *                      TC_LD_MS_CAL_T struct for ms dvm cal file load on bootup.
 *  07-20-93    tga     Added VP80 commands & responses.
 *  03-24-93    jhp     Added command TC_LOAD_56K_CODE to load dsp 56000 code
 *  02-25-93    JEC     Added New command TC_GET_CRATE_SW and it's reply TC_R_GET_CRATE_SW 
 *                      to read dip switches crate backplane.
 *  02-11-92    RTP     Changed TC_VMS_LOAD_CALS   to TC_DP_VMS_CAL_LOAD
 *                      Changed TC_R_VMS_LOAD_CALS to TC_R_DP_VMS_CAL_LOAD
 *  01-26-92    RTP     Added New command TC_VMS_CAL_LOAD and it's reply
 *                      TC_R_VMS_CAL_LOAD to load the vms cal factors
 *  01-24-92    JHP     Changed the length of TC_REQ_POBJ_LOAD_T.mod_name to 
 *                      MAX_PNAME.
 *  11-22-91    Ken     Added commands to load pattern objects
 *  08-29-91    SKIP    Added New command  TC_INIT_TM and it's reply  TC_R_INIT_TM
 *                      to set line freq, bank select, and head set on TMs.
 *  05-23-91    jfs     Fixed error in Tc_Mem_Ele_Size macro definition.
 *  05-21-91    FLB     Added 'ignore - end_ignore' comment syntax arround the 
 *                          definitions for the TC_Mem macros so that they are not
 *                          extracted by the command text extractor.
 *  04-18-91    FLB     Added TC_MEM_MAP along with the associated structures
 *                          TC_MEM_MAP_REPLY_HDR and TC_MEM_BLOCK_ELE_T.
 *                      Added macros TC_Mem_Block_End, TC_Mem_Block_Size and 
 *                          TC_Mem_Ele_Size to help with handling of the new command
 *                          and its structures.
 *                      Added new structure TC_INQ_MEM_T because the meaning of the
 *                          command TC_INQ_MEM has been changed to a request for the
 *                          actual size of a memory allocation.
 *                      Changed TC_INQ_MEM_REPLY_T from
 *                              typedef struct           
 *                                  {                    
 *                                  LWORD   mem_avail;   
 *                                  LWORD   mem_used;    
 *                                  LWORD   stack_size;  
 *                                  } TC_INQ_MEM_REPLY_T;
 *                          to
 *                              typedef struct           
 *                                  {                    
 *                                  LWORD   alloc_size;
 *                                  } TC_INQ_MEM_REPLY_T;
 *                          because its meaning has been changed to be a request for
 *                          the actual size of an allocation.
 *  01-16-91    FLB     Added the ignore..end_ignore directives arround the
 *                          TC_CMDS_H definition so that it will be ignored by
 *                          the tools which create the name text functions.
 *  01-16-91    AMM     Added commands TC_SET_AUTO, TC_CLEAR_AUTO, 
 *                          TC_PAUSE_AUTO, TC_RESUME_AUTO, 
 *                          TC_OCS_CONNECT, TC_OCS_DISCONNECT and their responses.
 *  01-10-91    jfs     Added #ifndef TC_CMDS_H protection
 *  06-12-90    Ken     Fixed definitions for SPG ucode loading.  
 *  03-07-90    Ken     Added definitions for SPG ucode loading.
 *  01-22-90    FLB     Replaced TC_LOAD_LASER_SEQ with TC_CLEAR_CUR_HEAD and added
 *                          TC_R_CLEAR_CUR_HEAD since the TC_LOAD_LASER_SEQ has been
 *                          implemented via TC_LOAD_TM it is not needed.  
 *                          TC_CLEAR_CUR_HEAD is needed to allow the Cadence debugger
 *                          to release the head it is using so that another head
 *                          may get the processor's attention.
 *  01-19-90    Ken     Added TC_DP_PAT_HDR_RESPONSE
 *  01-17-90    Ken     Added TC_ABORT_PAT_LOAD
 *  01-12-90    blk     Added TC_LOAD_LASER_SEQ used for loading laser code.
 *  12-06-89    Ken     Added TC_DP_IMG_HDR and TC_R_DP_IMG_HDR to use as commands to
 *                          load image files.
 *  11-28-89    FLB     Added TC_INQ_MEM, TC_R_INQ_MEM and TC_INQ_MEM_REPLY_T
 *                          to give the debugger a quick and simple inquiry
 *                          command it can use on the TC.  This was used
 *                          rather than a simple status because it has more
 *                          widespread use.
 *  09-22-89    FLB     Added TC_CONFIG_CRATES and TC_R_CONFIG_CRATES so that
 *                          the crate_data_table could be configured.
 *  09-18-89    FLB     Added field pgm_no to struct TC_DISIZE_T so that the
 *                          TC would not have to figure out which program from the
 *                          head_set in the command.
 *  06-21-89    FLB     Added command TC_INSTALL_TC_TM and the TC_INS_TC_TM_T to
 *                          support it so that TM_USER_GPIB can get installed in the 
 *                          muxed system.
 *  05-02-89    JTM     - Added Pattern Manager Load Commands seperate and distinct from image file load
 *                          commands.
 *  03-08-89    Dean    - added dsp ucode load commands
 *  11-16-88    Dean    - added commands for IPG pattern loading
 *  08-18-88    Dick    - added TC_RUN_START_T, TC_RUN_DONE_T
 */
 
#ifndef TC_CMDS_H

/* the ignore/end_ignore commands tell create_cmd_text tool */
/* to ignore the following #defines */

/* ignore */

#define TC_CMDS_H

/* end_ignore */
                                                         
#include "include/cmds.h"

/* Commands to tc */

#define TC_LOAD_OP              (TC_CMDS + 0x001)
#define TC_R_LOAD_OP            (TC_CMDS + 0x002)
#define TC_LOAD_FFP             (TC_CMDS + 0x003)
#define TC_R_LOAD_FFP           (TC_CMDS + 0x004)
#define TC_LOAD_TM              (TC_CMDS + 0x005)
#define TC_R_LOAD_TM            (TC_CMDS + 0x006)
#define TC_LD_TM                (TC_CMDS + 0x007)
#define TC_R_LD_TM              (TC_CMDS + 0x008)
#define TC_LOAD_TP              (TC_CMDS + 0x00b)
#define TC_R_LOAD_TP            (TC_CMDS + 0x00c)

#define TC_INIT_EBUS            (TC_CMDS + 0x011)
#define TC_R_INIT_EBUS          (TC_CMDS + 0x012)
#define TC_SEND_APK             (TC_CMDS + 0x017)
#define TC_R_SEND_APK           (TC_CMDS + 0x018)
#define TC_RCV_DATA             (TC_CMDS + 0x019)
#define TC_R_RCV_DATA           (TC_CMDS + 0x01a)
#define TC_FIXRRT               (TC_CMDS + 0x01d)
#define TC_R_FIXRRT             (TC_CMDS + 0x01e)
#define TC_SETDBG               (TC_CMDS + 0x01f)
#define TC_SHOW_PL              (TC_CMDS + 0x021)
#define TC_R_SHOW_PL            (TC_CMDS + 0x022)
#define TC_INQ_MV_TAB           (TC_CMDS + 0x023)
#define TC_R_INQ_MV_TAB         (TC_CMDS + 0x024)
#define TC_INQ_MV_NAME          (TC_CMDS + 0x025)
#define TC_R_INQ_MV_NAME        (TC_CMDS + 0x026)
#define TC_SET_MV_NAME          (TC_CMDS + 0x027)
#define TC_R_SET_MV_NAME        (TC_CMDS + 0x028)
#define TC_LOAD_VP              (TC_CMDS + 0x029)
#define TC_R_LOAD_VP            (TC_CMDS + 0x02a)
#define TC_TC_INVENTORY         (TC_CMDS + 0x02d)
#define TC_R_TC_INVENTORY       (TC_CMDS + 0x02e)
#define TC_TH_INVENTORY         (TC_CMDS + 0x031)
#define TC_R_TH_INVENTORY       (TC_CMDS + 0x032)
#define TC_SET_FREQ             (TC_CMDS + 0x03d)
#define TC_R_SET_FREQ           (TC_CMDS + 0x03e)
#define TC_PWRUP_COMPLETE       (TC_CMDS + 0x03f)
#define TC_R_PWRUP_COMPLETE     (TC_CMDS + 0x040)
#define TC_POLL_OCS_ON          (TC_CMDS + 0x041)
#define TC_R_POLL_OCS_ON        (TC_CMDS + 0x042)
#define TC_POLL_OCS_OFF         (TC_CMDS + 0x043)
#define TC_R_POLL_OCS_OFF       (TC_CMDS + 0x044)
#define TC_PWRUP_DONE           (TC_CMDS + 0x047)
#define TC_R_PWRUP_DONE         (TC_CMDS + 0x048)
#define TC_RUN_CHECKER          (TC_CMDS + 0x049)
#define TC_R_RUN_CHECKER        (TC_CMDS + 0x04a)
#define TC_DEL_RESOURCE         (TC_CMDS + 0x04b)
#define TC_R_DEL_RESOURCE       (TC_CMDS + 0x04c)
#define TC_SET_HEAD_NUM         (TC_CMDS + 0x04d)
#define TC_R_SET_HEAD_NUM       (TC_CMDS + 0x04e)
#define TC_SWITCH_HEADS         (TC_CMDS + 0x04f)
#define TC_R_SWITCH_HEADS       (TC_CMDS + 0x050)
#define TC_HEAD_CT              (TC_CMDS + 0x051)
#define TC_R_HEAD_CT            (TC_CMDS + 0x052)

#define TC_SET_TM_TIMEOUT       (TC_CMDS + 0x053)
#define TC_R_SET_TM_TIMEOUT     (TC_CMDS + 0x054)

#define TC_DP_LOAD_END          (TC_CMDS + 0x05b)
#define TC_R_DP_LOAD_END        (TC_CMDS + 0x05c)

#define TC_DP_VMS_CAL_LOAD      (TC_CMDS + 0x05f)
#define TC_R_DP_VMS_CAL_LOAD    (TC_CMDS + 0x060)

#define TC_DP_PAT_HDR           (TC_CMDS + 0x061)
#define TC_R_DP_PAT_HDR         (TC_CMDS + 0x062)

#define TC_DP_WCM_A_LD          (TC_CMDS + 0x063)
#define TC_R_DP_WCM_A_LD        (TC_CMDS + 0x064)

#define TC_DP_WCM_B_LD          (TC_CMDS + 0x065)
#define TC_R_DP_WCM_B_LD        (TC_CMDS + 0x066)
#define TC_DP_TEACH_LD          (TC_CMDS + 0x067)
#define TC_R_DP_TEACH_LD        (TC_CMDS + 0x068)
#define TC_DP_CPM_UCODE_LD      (TC_CMDS + 0x069)
#define TC_R_DP_CPM_UCODE_LD    (TC_CMDS + 0x06a)
#define TC_DP_CPM_A_LD          (TC_CMDS + 0x06b)
#define TC_R_DP_CPM_A_LD        (TC_CMDS + 0x06c)
#define TC_DP_CPM_B_LD          (TC_CMDS + 0x06d)
#define TC_R_DP_CPM_B_LD        (TC_CMDS + 0x06e)
#define TC_DP_DPM_UCODE_LD      (TC_CMDS + 0x06f)
#define TC_R_DP_DPM_UCODE_LD    (TC_CMDS + 0x070)
#define TC_DP_DPM_A_LD          (TC_CMDS + 0x071)
#define TC_R_DP_DPM_A_LD        (TC_CMDS + 0x072)
#define TC_DP_DPM_B_LD          (TC_CMDS + 0x073)
#define TC_R_DP_DPM_B_LD        (TC_CMDS + 0x074)

#define TC_DP_VMS20_UCODE_LD    (TC_CMDS + 0x075)
#define TC_R_DP_VMS20_UCODE_LD  (TC_CMDS + 0x076)
#define TC_DP_VMS20_INPUT_LD    (TC_CMDS + 0x077)
#define TC_R_DP_VMS20_INPUT_LD  (TC_CMDS + 0x078)
#define TC_DP_VMS20_OBLK_LD     (TC_CMDS + 0x079)
#define TC_R_DP_VMS20_OBLK_LD   (TC_CMDS + 0x07a)

#define TC_DP_VMS8_UCODE_LD     (TC_CMDS + 0x07b)
#define TC_R_DP_VMS8_UCODE_LD   (TC_CMDS + 0x07c)
#define TC_DP_VMS8_INPUT_LD     (TC_CMDS + 0x07d)
#define TC_R_DP_VMS8_INPUT_LD   (TC_CMDS + 0x07e)
#define TC_DP_VMS8_OBLK_LD      (TC_CMDS + 0x07f)
#define TC_R_DP_VMS8_OBLK_LD    (TC_CMDS + 0x080)

#define TC_DP_FAST_SEQ_LD       (TC_CMDS + 0x081)
#define TC_R_DP_FAST_SEQ_LD     (TC_CMDS + 0x082)
#define TC_DP_SMART_SEQ_LD      (TC_CMDS + 0x083)
#define TC_R_DP_SMART_SEQ_LD    (TC_CMDS + 0x084)
#define TC_DP_SMART_TBL_LD      (TC_CMDS + 0x085)
#define TC_R_DP_SMART_TBL_LD    (TC_CMDS + 0x086)
#define TC_RESET_DNUM           (TC_CMDS + 0x087 + NO_REPLY_NEEDED)
#define TC_R_RESET_DNUM         (TC_CMDS + 0x088)
#define TC_DP_NORMAL_WCM_RESPONSE   (TC_CMDS + 0x089 + NO_REPLY_NEEDED)
#define TC_DP_SHARED_WCM_RESPONSE   (TC_CMDS + 0x08b + NO_REPLY_NEEDED)
#define TC_DP_INQ_CPM_LABELS    (TC_CMDS + 0x08d)
#define TC_R_DP_INQ_CPM_LABELS  (TC_CMDS + 0x08e)
#define TC_DP_INQ_DPM_LABELS    (TC_CMDS + 0x08f)
#define TC_R_DP_INQ_DPM_LABELS  (TC_CMDS + 0x090)
#define TC_DP_INQ_EXPRESSIONS   (TC_CMDS + 0x091)
#define TC_R_DP_INQ_EXPRESSIONS (TC_CMDS + 0x092) 
#define TC_DP_DSP56000_LD       (TC_CMDS + 0x093)
#define TC_R_DP_DSP56000_LD     (TC_CMDS + 0x094)
#define TC_DP_VMS8_MEASURE_LD   (TC_CMDS + 0x095)
#define TC_R_DP_VMS8_MEASURE_LD (TC_CMDS + 0x096)
#define TC_DP_VMS8_MEASURE      (TC_CMDS + 0x97 + NO_REPLY_NEEDED)
#define TC_DP_VMS8_DSP56000I    (TC_CMDS + 0x99 + NO_REPLY_NEEDED)
#define TC_DP_VMS8_DSP56000O    (TC_CMDS + 0x9b + NO_REPLY_NEEDED)
#define TC_DP_VMS20_DSP56000I   (TC_CMDS + 0x9d + NO_REPLY_NEEDED)
#define TC_DP_VMS20_DSP56000O   (TC_CMDS + 0x9f + NO_REPLY_NEEDED)

#define TC_INSTALL_TC_TM        (TC_CMDS + 0x0a1)
#define TC_R_INSTALL_TC_TM      (TC_CMDS + 0x0a2)
#define TC_CONFIG_CRATES        (TC_CMDS + 0x0a3) /* struct's are in tc_crate_data.h */
#define TC_R_CONFIG_CRATES      (TC_CMDS + 0x0a4)
#define TC_INQ_MEM              (TC_CMDS + 0x0a5)
#define TC_R_INQ_MEM            (TC_CMDS + 0x0a6)

#define TC_DP_IMG_HDR           (TC_CMDS + 0x0a7)
#define TC_R_DP_IMG_HDR         (TC_CMDS + 0x0a8)
#define TC_CLEAR_CUR_HEAD       (TC_CMDS + 0x0a9)
#define TC_R_CLEAR_CUR_HEAD     (TC_CMDS + 0x0aa)

#define TC_ABORT_PAT_LOAD       (TC_CMDS + 0x0ab)
#define TC_R_ABORT_PAT_LOAD     (TC_CMDS + 0x0ac)
#define TC_DP_PAT_HDR_RESPONSE  (TC_CMDS + 0x0ad + NO_REPLY_NEEDED)

#define TC_DP_SPGS_UCODE_LD     (TC_CMDS + 0x0af)
#define TC_R_DP_SPGS_UCODE_LD   (TC_CMDS + 0x0b0)
#define TC_DP_SPGR_UCODE_LD     (TC_CMDS + 0x0b1)
#define TC_R_DP_SPGR_UCODE_LD   (TC_CMDS + 0x0b2)
#define TC_DP_SPGS_OBLK_LD      (TC_CMDS + 0x0b3)
#define TC_R_DP_SPGS_OBLK_LD    (TC_CMDS + 0x0b4)
#define TC_DP_SPGR_OBLK_LD      (TC_CMDS + 0x0b5)
#define TC_R_DP_SPGR_OBLK_LD    (TC_CMDS + 0x0b6)

#define TC_SET_AUTO             (TC_CMDS + 0x0b7)
#define TC_R_SET_AUTO           (TC_CMDS + 0x0b8)
#define TC_CLEAR_AUTO           (TC_CMDS + 0x0b9)
#define TC_R_CLEAR_AUTO         (TC_CMDS + 0x0ba)
#define TC_RESUME_AUTO          (TC_CMDS + 0x0bb)
#define TC_R_RESUME_AUTO        (TC_CMDS + 0x0bc)
#define TC_PAUSE_AUTO           (TC_CMDS + 0x0bd)
#define TC_R_PAUSE_AUTO         (TC_CMDS + 0x0be)
#define TC_OCS_CONNECT          (TC_CMDS + 0x0bf)
#define TC_R_OCS_CONNECT        (TC_CMDS + 0x0c0)
#define TC_OCS_DISCONNECT       (TC_CMDS + 0x0c1)
#define TC_R_OCS_DISCONNECT     (TC_CMDS + 0x0c2)
#define TC_R_GET_CRATE_SW       (TC_CMDS + 0x0c8)
#define TC_LOAD_56K_CODE        (TC_CMDS + 0x0c9) 
#define TC_R_LOAD_56K_CODE      (TC_CMDS + 0x0cA)
#define TC_LOAD_MS_CALS         (TC_CMDS + 0x0cb)
#define TC_R_LOAD_MS_CALS       (TC_CMDS + 0x0cc)
#define TC_START_SIM_TM         (TC_CMDS + 0x0cd)
#define TC_R_START_SIM_TM       (TC_CMDS + 0x0ce)

/* 
 *  Commands used to load patterns from object file.  The TC sends the command 
 *  TC_REQ_POBJ_LOAD to the tcif when it wants to load a particular pattern. 
 *  The command contains the full name of the module file and the pattern number 
 *  to be loaded.  The TC obtains this information from the pattern table. 
 * 
 *  The TCIF will return a good status if it is able to find and open the module 
 *  and the specified pattern exists.  It will then send the messages TC_POBJ_HDR 
 *  and TC_POBJ_LOAD to the TC.  The first command contains the pattern header 
 *  (see obj_file.h).  If the TC decides it does not want to load the pattern 
 *  after examining the header it should return a bad status.  If it does want 
 *  to load the pattern it returns a good status and the TCIF will send the 
 *  TC_POBJ_LOAD command with the entire pattern as data.  There is no way 
 *  to abort this load once it has started.   
 * 
 *  The load command contains all of the pattern information from the object 
 *  file.  See obj_file.h for a complete description of object file format. 
 *  The TCIF understands only the module header and the pattern header from the 
 *  object file.  The module header tells it where the pattern is in the 
 *  object file, and the pattern header tells it how long the pattern is.  All 
 *  other load information is transparent to the TCIF
 * 
 *  KPB - 2/2/93 - 
 *      Added TC_INC_POBJ_HDR which works the same way as TC_POBJ_HDR except it
 *  passes along a boolean to inform the pattern loading logic that this is an 
 *  incremental load.
 * 
 */ 
 
#define TC_REQ_POBJ_LOAD        (TC_CMDS + 0x0d1) 
#define TC_R_REQ_POBJ_LOAD      (TC_CMDS + 0x0d2)
#define TC_POBJ_HDR             (TC_CMDS + 0x0d3) 
#define TC_R_POBJ_HDR           (TC_CMDS + 0x0d4)
#define TC_POBJ_LOAD            (TC_CMDS + 0x0d5) 
#define TC_R_POBJ_LOAD          (TC_CMDS + 0x0d6) 
#define TC_INC_POBJ_HDR         (TC_CMDS + 0x0d7)
#define TC_R_INC_POBJ_HDR       (TC_CMDS + 0x0d8)

/*************************************************************************************/
/***** NOTE!!!  If you change the size or number of elements before mod_name in ******/
/*****            in the TC_REQ_POBJ_LOAD_T struct below, you MUST also change  ******/
/*****            the definition of TC_REQ_POBJ_LOAD_HDR_SIZE that follows it.  ******/

typedef struct  
    {  
    WORD pat_no ALIGN_WORD;              /* pattern number to load */ 
    WORD name_len ALIGN_WORD;            /* length of module name (characters) */ 
    TEXT mod_name[MAX_PNAME] ALIGN_BYTE; /* 
                                         ** module name, BYTE aligned, no NULL termination  
                                         **  the name is in the same format used by 
                                         **  STRM.read_lstr and STRM.write_lstr 
                                         */                            
    } TC_REQ_POBJ_LOAD_T;

#define TC_REQ_POBJ_LOAD_HDR_SIZE   4   /* Change in struct above changes */
/*****                                                                          ******/
/*************************************************************************************/

/* CSPI Commands */

#define TC_LOAD_COFF            (TC_CMDS + 0x0d9)
#define TC_R_LOAD_COFF          (TC_CMDS + 0x0da)
#define TC_COFF_BSS             (TC_CMDS + 0x0db)
#define TC_R_COFF_BSS           (TC_CMDS + 0x0dc)
#define TC_START_CSPI           (TC_CMDS + 0x0dd)
#define TC_R_START_CSPI         (TC_CMDS + 0x0de)
#define TC_RESET_CSPI           (TC_CMDS + 0x0df)
#define TC_R_RESET_CSPI         (TC_CMDS + 0x0e0)         

/* Commands from tcif_sim for simulating the eeproms */

#define TC_LOAD_SIM_EEPROM      (TC_CMDS + 0x0e1)
#define TC_R_LOAD_SIM_EEPROM    (TC_CMDS + 0x0e2)

/* Commands for virtual_inventory */
#define TC_ENABLE_VIRTUAL        (TC_CMDS + 0x0f1)
#define TC_R_ENABLE_VIRTUAL      (TC_CMDS + 0x0f2)
#define TC_LOAD_VIRTUAL_EEPROM   (TC_CMDS + 0x0f3)
#define TC_R_LOAD_VIRTUAL_EEPROM (TC_CMDS + 0x0f4)

/* Commands for loading dp master clock cal factor */
#define TC_LOAD_MCC_CAL          (TC_CMDS + 0x0f5)
#define TC_R_LOAD_MCC_CAL        (TC_CMDS + 0x0f6)

/* inventory vp commands */
#define TC_VP_TYPE               (TC_CMDS + 0x0f9)
#define TC_R_VP_TYPE             (TC_CMDS + 0x0fa)

/* inventory tm commands */
#define TC_GET_TM_RESOURCES      (TC_CMDS + 0x0fb)
#define TC_R_GET_TM_RESOURCES    (TC_CMDS + 0x0fc)

/* inventory gpib commands */
#define TC_GET_GPIB_READ         (TC_CMDS + 0x0fd)
#define TC_R_GET_GPIB_READ       (TC_CMDS + 0x0fe)

/* inventory commands to the local TC iu database */
#define TC_ADD_SOME_IUS          (TC_CMDS + 0x0ff)
#define TC_R_ADD_SOME_IUS        (TC_CMDS + 0x100)
#define TC_CLEAR_IUDB            (TC_CMDS + 0x101)
#define TC_R_CLEAR_IUDB          (TC_CMDS + 0x102)

/****  OOPS!  0x10b..0x110 were skipped here! ****/

/* this one is used in Fusion inventory to get TM addresing info */
/* from the TC (lbif_regs table and PH controller base addresses */
#define TC_GET_TM_ADDR_INFO      (TC_CMDS + 0x111)
#define TC_R_GET_TM_ADDR_INFO    (TC_CMDS + 0x112)

/* command to start receiving file from TCIF to send to TM */
#define TC_RECV_TM_FILE          (TC_CMDS + 0x113)
#define TC_R_RECV_TM_FILE        (TC_CMDS + 0x114)

/* Async commands that TCIF converts to the sync commands: */
/*     CMD_ENVIF_TEST and TC_CMD_ENVIF_RETEST              */
#define TC_CMD_ENVIF_TEST        (TC_CMDS + 0x117 + NO_REPLY_NEEDED)
#define TC_CMD_ENVIF_RETEST      (TC_CMDS + 0x119 + NO_REPLY_NEEDED)
/****  OOPS!  0x11A..0x11E were skipped here! ****/
#define TC_UNC_ENVIF_TEST        (TC_CMDS + 0x11F + NO_REPLY_NEEDED)
#define TC_UNC_ENVIF_RETEST      (TC_CMDS + 0x121 + NO_REPLY_NEEDED)

/* partial powerup */
#define TC_PARTIAL_POWERUP   (TC_CMDS + 0x12D)
#define TC_R_PARTIAL_POWERUP (TC_CMDS + 0x12E)

#define TC_SCM_EVXA          (TC_CMDS + 0x131)
#define TC_R_SCM_EVXA        (TC_CMDS + 0x132)

/*
** Commands from tc
*/
#define TC_IM_ALIVE         (TC_CMDS + 0x301 + NO_REPLY_NEEDED)
#define TC_RUN_START        (TC_CMDS + 0x303 + NO_REPLY_NEEDED)
#define TC_RUN_DONE         (TC_CMDS + 0x305 + NO_REPLY_NEEDED)
#define TC_BAD_REPLY        (TC_CMDS + 0x307 + NO_REPLY_NEEDED)

#define TC_FG_RUN_DONE      (TC_CMDS + 0x30d + NO_REPLY_NEEDED)
#define TC_BET_FAULT        (TC_CMDS + 0x30f + NO_REPLY_NEEDED)

typedef struct
    {
    BOOL  chans_present;
    } TC_SCM_EVXA_T;

#define IU_LEN 80

typedef struct
    {
    TEXT   iu_name[IU_LEN];
    } TC_EVXA_IU_NAME_T;

typedef struct
    {
    COUNT   pcd_no;
    } TC_RUN_START_T;

typedef struct
    {
    LCOUNT  pcd_no;
    LCOUNT  rel_pc;
    } TC_RUN_DONE_T;

typedef struct
    {
    WORD    tmid;
    } TC_LOAD_TM_T,TC_INIT_TM_T;

typedef struct
    {
    WORD    tmid;    
    WORD    cmd;
    WORD    len;
    TEXT    fname[MAX_PNAME] /*ALIGN_BYTE*/;
    } TC_LD_SEQ_T;

typedef struct
    {
    WORD tmid ;                      /* Which tm (if multiple MS's (ha-ha)) */
    BOOL nom;                       /* Use nominals, or load real cals? */
    } TC_LD_MS_CAL_T;

typedef struct
    {
    WORD  tmid ;
    LWORD code_size ;
    LWORD load_addr ;
    } TC_LOAD_DRVR_T ;
          
typedef struct
    {
    WORD    crate ;
    WORD    slot ;
    } TC_LD_TM_T;
          
typedef struct
    {
    COUNT   pgm_no ;        /* program number of tp just loaded */
    } TC_R_LOAD_T;

typedef struct
    {
    COUNT   pgm_no ; 
    } TC_DEL_TP_T;
                   
typedef struct
    {
    LCOUNT  pcd_no;        /* Procedure number     */
    LWORD   tmd_data;      /* Address of test method data (0 if not a test method) */
    LWORD   expr_site;     /* if this is an expression function, the site being executed */
    LWORD   npatch_args;   /* # of args needing addresses patched */
    LWORD   data_size;     /* Size of data section */
    LWORD   out_arg_size;  /* Total size of out arguments */
    LWORD   data;          /* Marks start of data  */
    } MTP_PROC_CALL_T;               
  
#define  MTP_PROC_CALL_HDRSIZE  (sizeof(MTP_PROC_CALL_T) - sizeof(LWORD))

typedef struct
    {
    LWORD   tmd_data;      /* Address of test method data (0 if not a test method) */
    LWORD   data_size ;     /* Size of data section */
    LWORD   rtnval_size ;   /* Size of return value  */
    LWORD   data ;          /* Marks start of data   */
    } MTP_PROC_REPLY_T;

#define  MTP_PROC_REPLY_HDRSIZE  (sizeof(MTP_PROC_REPLY_T) - sizeof(LWORD))

typedef struct
    {
    COUNT   pgm_no ;                 /* program number   */
    COUNT   pcd_no ;                 /* procedure number */
    LCOUNT  rel_pc ;                 /* where to begin   */
    } TC_PROG_CMD_T;                /* For TC_RUN_TP    */
  
typedef struct
    {
    LCOUNT  disize ;
    COUNT   pgm_no ;
    } TC_DISIZE_T;              /* What command does this go with ?? */

typedef struct
    { 
    WORD    dev_id ;     /* whose status is it anyway?              */
    LWORD   size ;       /* How big can it be?                      */
    WORD    flags ;      /* What is the type of the returned data?  */
    WORD    apsize ;     /* tell TC how long sts ap following is    */
    } TC_STS_REQ_T;

typedef struct
    { 
    LWORD   cmdsts ;     /* Did any errors cccur?    */
    } TC_R_STS_REQ_T;


#define SWITCHES_LEN 512
typedef struct
    { 
    WORD    dev_id ;     /* whose status is it anyway?              */
    WORD    opcode;  
    TEXT    switches[SWITCHES_LEN];
    } TC_SEND_SWITCHES_T;

typedef struct
    { 
    LWORD   cmdsts ;     /* Did any errors cccur?    */
    } TC_R_SEND_SWITCHES_T;

/* 
 * Alarm status types  
 */
typedef struct 
    { 
    LWORD  long_sts ;           /* long alarm status requested (list alarms) */ 
    } TC_ALARM_STS_T; 
 
typedef struct 
    { 
    BOOL    alarms ;             /* YES if alarms, NO if not */ 
    } TC_SHORT_ALARM_STS_T;     /* returned if short alarm status chosen */
 
typedef struct 
    { 
    INT     num_alarms ;         /* number of alarms */ 
    } TC_LONG_ALARM_STS_H;      /* returned if long alarm status chosen */

typedef struct 
    { 
    INT     num_alarms ;         /* number of alarms */ 
    LWORD   alarms[1] ;          /* list of actual alarms */ 
    } TC_LONG_ALARM_STS_T;      /* returned if long alarm status chosen */
               
typedef struct
    {             
    LWORD alarm_code ;           /* alarm_code */
    BOOL channels_present ;      /* TRUE if any channels set in chan_set[] */
    WORD len ;                   /* number of bits in channel set */
    WORD chan_set[10] ;          /* actual bit array (big enough for 160 pins) */
    } TC_ALARM_CHAN_STS; 

typedef struct 
    { 
    INT     num_alarms ;             /* number of alarms */ 
    TC_ALARM_CHAN_STS *al_chans ;    /* list of actual alarms, and channels */ 
    } TC_ALARM_CHAN_STS_T;          /* returned if long alarm status chosen */

typedef struct
    {
    WORD  tmid ;         /* TM_? from tm_types.h is valid entry here */
    LWORD size ;         /* size of entire packet in BYTES */
    /* Actual array of WORDS goes here */
    } TC_SEND_APK_T;

typedef struct
    {
    WORD  tmid ;
    LWORD max_size ;
    } TC_RCV_DATA_T;

typedef struct
    {
    LWORD  data_size ;    /* total size in bytes */
    /* data follows here */
    } TC_R_RCV_DATA_T;

/* Initialize eeproms.
 * Note: A similar struct is also defined in tc_ph.h
 */
typedef struct
    {
    LWORD  crate_num     ALIGN_WORD;
    WORD   eeprom_mask   ALIGN_WORD;
    WORD   id            ALIGN_WORD;
    WORD   rev           ALIGN_WORD;
    LWORD  snum          ALIGN_WORD;
    WORD   var           ALIGN_WORD;
    WORD   store_ct      ALIGN_WORD;
    LWORD  tr_num        ALIGN_WORD;
    WORD   man_date      ALIGN_WORD;
    LWORD  err_code      ALIGN_WORD;
    WORD   err_date      ALIGN_WORD;
    WORD   soft_vers     ALIGN_WORD;
    WORD   soft_rev      ALIGN_WORD;
    WORD   rework        ALIGN_WORD;
    }  TC_EEPROM_INIT_T ;


/* Install TC-based TMs
 */
typedef struct
    {
    COUNT   tmid  ;
    LWORD   base_address  ;
    COUNT   driver_tmid  ;
    }   TC_INS_TC_TM_T ;


/* Request for actual size of a memory allocation:
 *  This request must be accompanied by the address of an allocation 
 *  (TC_INQ_MEM_T).  The address is then checked for validity and the number of
 *  bytes actually allocated is returned via TC_INQ_MEM_REPLY_T.  If the given
 *  address turns out to be invalid, then zero is returned along with STS_OK.
 *  STS_OK is used because the debugger uses this command to determine if the TC
 *  is still alive prior to attempting a large block transfer in order to 
 *  eliminate the need to gobble the large block when there is no TC available
 *  to send it to.
 */
typedef struct
    {
    LWORD   alloc_size ;
    } TC_INQ_MEM_REPLY_T;

typedef struct
    {
    LWORD   alloc_addr ;
    } TC_INQ_MEM_T;

#endif /* TC_CMDS_H */
