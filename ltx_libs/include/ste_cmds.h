/*  ste_cmds.h  - header file which defines of all the tc commands used by ste
 *               and their corresponding data structures.
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *          "include/cmds.h"
 *
 *  Revision History:
 *  
 *  12-20-89    FLB     Created file from /user/bet/sds_tm/include/sys_diag_cmds.h 
 *                          with changes to match standard format for system tools
 *                          in preparation for STE being able to become
 *                          co-resident within the system to make system checkout
 *                          and development easier.
 */
/* 
 * Note that all command definitions must start with a TC_ and all
 * command group boundaries, such as TM_SDC_GROUP_START, must not contain
 * a TC_ in order for the automatic tools to function correctly in the system.
 */

#define TC_DIAG_INIT            (STE_CMDS + 0x001)
#define TC_R_DIAG_INIT          (STE_CMDS + 0x002)

#define TC_SERV_TM              (STE_CMDS + 0x003)
#define TC_R_SERV_TM            (STE_CMDS + 0x004)
#define TC_CONNECT_TM           (STE_CMDS + 0x005)
#define TC_R_CONNECT_TM         (STE_CMDS + 0x006)
#define TC_DISCONNECT           (STE_CMDS + 0x007)
#define TC_R_DISCONNECT         (STE_CMDS + 0x008)

#define TC_SDC_CONNECT          (STE_CMDS + 0x009)
#define TC_R_SDC_CONNECT        (STE_CMDS + 0x00a)
#define TC_SHUT_SDC             (STE_CMDS + 0x00b)
#define TC_R_SHUT_SDC           (STE_CMDS + 0x00c)
#define TC_SDC_READ             (STE_CMDS + 0x00d)
#define TC_R_SDC_READ           (STE_CMDS + 0x00e)
#define TC_SDC_WRITE            (STE_CMDS + 0x00f + NO_REPLY_NEEDED)

#define TC_SDC_TST_PASS         (STE_CMDS + 0x011)
#define TC_SDC_R_TST_PASS       (STE_CMDS + 0x012)
#define TC_SDC_TST_FAIL         (STE_CMDS + 0x013)
#define TC_SDC_R_TST_FAIL       (STE_CMDS + 0x014)
#define TC_SDC_SOF_RES          (STE_CMDS + 0x015)
#define TC_SDC_R_SOF_RES        (STE_CMDS + 0x016)
#define TC_SDC_IN_LOOP          (STE_CMDS + 0x017)
#define TC_SDC_R_IN_LOOP        (STE_CMDS + 0x018)

#define TC_SDC_WRT_PATTERN      (STE_CMDS + 0x019)
#define TC_R_SDC_WRT_PATTERN    (STE_CMDS + 0x01a)
#define TC_SDC_RD_PATTERN       (STE_CMDS + 0x01b)
#define TC_R_SDC_RD_PATTERN     (STE_CMDS + 0x01c)

 
#define TC_SDC_STRT_PATTERN     (STE_CMDS + 0x01d)
#define TC_R_SDC_STRT_PATTERN   (STE_CMDS + 0x01e)


#define TC_SDC_RESTART          (STE_CMDS + 0x01f)
#define TC_R_SDC_RESTART        (STE_CMDS + 0x020)
#define TC_SDC_TST_NOT_RUN      (STE_CMDS + 0x021)
#define TC_SDC_R_TST_NOT_RUN    (STE_CMDS + 0x022)                                             

#define TC_SDC_DISCONNECT       (STE_CMDS + 0x023 + NO_REPLY_NEEDED)
#define TC_SDC_S_RES_DAT        (STE_CMDS + 0x025 + NO_REPLY_NEEDED)
#define TC_SDC_PARTIAL_RES_DAT  (STE_CMDS + 0x027 + NO_REPLY_NEEDED)
#define TC_SDC_EXIT             (STE_CMDS + 0x029 + NO_REPLY_NEEDED)

#define TC_SDC_RUN_ONE          (STE_CMDS + 0x02b)
#define TC_R_SDC_RUN_ONE        (STE_CMDS + 0x02c)
#define TC_SDC_S_GEN_DAT        (STE_CMDS + 0x02d)
#define TC_R_SDC_S_GEN_DAT      (STE_CMDS + 0x02e)
#define TC_SDC_S_RNG_DAT        (STE_CMDS + 0x02f)
#define TC_R_SDC_S_RNG_DAT      (STE_CMDS + 0x030)
#define TC_SDC_RUN_RANGE        (STE_CMDS + 0x031)
#define TC_R_SDC_RUN_RANGE      (STE_CMDS + 0x032)
#define TC_SDC_SET_LVL          (STE_CMDS + 0x033)
#define TC_R_SDC_SET_LVL        (STE_CMDS + 0x034)
#define TC_SDC_SET_RMODE        (STE_CMDS + 0x035)
#define TC_R_SDC_SET_RMODE      (STE_CMDS + 0x036)
#define TC_SDC_SET_PMODE        (STE_CMDS + 0x037)
#define TC_R_SDC_SET_PMODE      (STE_CMDS + 0x038)
#define TC_SDC_SET_RANGE        (STE_CMDS + 0x039)
#define TC_R_SDC_SET_RANGE      (STE_CMDS + 0x03a)
#define TC_SDC_S_EEPROM         (STE_CMDS + 0x03b)
#define TC_R_SDC_S_EEPROM       (STE_CMDS + 0x03c)

            /* The following are comands for TM based diagnostics */
           
/* TMIF control group */

#define TC_TMIF_CONNECT         (STE_CMDS + 0x03d)
#define TC_R_TMIF_CONNECT       (STE_CMDS + 0x03e)
#define TC_TMIF_SRV_LST         (STE_CMDS + 0x03f)
#define TC_R_TMIF_SRV_LST       (STE_CMDS + 0x040)
#define TC_SHUT_TMIF            (STE_CMDS + 0x041)
#define TC_R_SHUT_TMIF          (STE_CMDS + 0x042)
                      
/* TC control group */

#define TM_SDC_GROUP_START      (TC_TM_SDC_READ)

#define TC_TM_SDC_READ          (STE_CMDS + 0x043 + NO_REPLY_NEEDED)
#define TC_TM_R_SDC_READ        (STE_CMDS + 0x045 + NO_REPLY_NEEDED) /*????*/
#define TC_TM_SDC_WRITE         (STE_CMDS + 0x047)
#define TC_TM_R_SDC_WRITE       (STE_CMDS + 0x048)

/*  */

#define TM_CONTROL_GROUP_START  (TC_TM_SDC_TM_RESET)

#define TC_TM_SDC_TM_RESET      (STE_CMDS + 0x04b)
#define TC_TM_R_SDC_TM_RESET    (STE_CMDS + 0x04c)
#define TC_TM_SDC_TM_ABORT      (STE_CMDS + 0x04d)
#define TC_TM_R_SDC_TM_ABORT    (STE_CMDS + 0x04e)
#define TC_TM_SDC_CONTINUE      (STE_CMDS + 0x04f)
#define TC_TM_R_SDC_CONTINUE    (STE_CMDS + 0x050)

#define TM_CONTROL_GROUP_END    (TC_TM_SDC_CONTINUE)
                     
/* TM control group */

#define TC_TM_SDC_SOF_RES            (STE_CMDS + 0x051)   
#define TC_TM_R_SDC_SOF_RES          (STE_CMDS + 0x052)   
#define TC_TM_SDC_TST_PASS           (STE_CMDS + 0x053)   
#define TC_TM_R_SDC_TST_PASS         (STE_CMDS + 0x054)
#define TC_TM_SDC_TST_NOT_RUN        (STE_CMDS + 0x055)
#define TC_TM_R_SDC_TST_NOT_RUN      (STE_CMDS + 0x056)
#define TC_TM_SDC_TST_FAIL           (STE_CMDS + 0x057)   
#define TC_TM_R_SDC_TST_FAIL         (STE_CMDS + 0x058)
#define TC_TM_SDC_IN_LOOP            (STE_CMDS + 0x059)   
#define TC_TM_R_SDC_IN_LOOP          (STE_CMDS + 0x05a)
#define TC_TM_SDC_PARTIAL_RES_DAT    (STE_CMDS + 0x05b)
#define TC_TM_R_SDC_PARTIAL_RES_DAT  (STE_CMDS + 0x05c)
#define TC_TM_SDC_SETUP_OVER         (STE_CMDS + 0x05d)
#define TC_TM_R_SDC_SETUP_OVER       (STE_CMDS + 0x05e)
#define TC_TM_SDC_SEND_GEN_DAT       (STE_CMDS + 0x05f)
#define TC_TM_R_SDC_SEND_GEN_DAT     (STE_CMDS + 0x060)
#define TC_TM_SDC_SEND_RNG_DAT       (STE_CMDS + 0x061)
#define TC_TM_R_SDC_SEND_RNG_DAT     (STE_CMDS + 0x062)
#define TC_TM_SDC_RUN_ONE            (STE_CMDS + 0x063)
#define TC_TM_R_SDC_RUN_ONE          (STE_CMDS + 0x064)
#define TC_TM_SDC_RUN_RNG            (STE_CMDS + 0x065)
#define TC_TM_R_SDC_RUN_RNG          (STE_CMDS + 0x066)
#define TC_TM_SDC_SET_LVL            (STE_CMDS + 0x067)
#define TC_TM_R_SDC_SET_LVL          (STE_CMDS + 0x068)
#define TC_TM_SDC_SET_PMODE          (STE_CMDS + 0x069)
#define TC_TM_R_SDC_SET_PMODE        (STE_CMDS + 0x06a)
#define TC_TM_SDC_SET_RMODE          (STE_CMDS + 0x06b)
#define TC_TM_R_SDC_SET_RMODE        (STE_CMDS + 0x06c)

#define TC_TM_SDC_SEND_RES_DAT       (STE_CMDS + 0x06d + NO_REPLY_NEEDED) 

#define TC_TM_SDC_START_PATTERN      (STE_CMDS + 0x06f)
#define TC_TM_R_SDC_START_PATTERN    (STE_CMDS + 0x070)  
#define TC_TM_SDC_WRT_PATTERN        (STE_CMDS + 0x071)
#define TC_TM_R_SDC_WRT_PATTERN      (STE_CMDS + 0x072)  
#define TC_TM_SDC_RD_PATTERN         (STE_CMDS + 0x073)
#define TC_TM_R_SDC_RD_PATTERN       (STE_CMDS + 0x074)
#define TC_TM_SDC_READY              (STE_CMDS + 0x075 + NO_REPLY_NEEDED)
#define TC_TM_SDC_TST_ABORTED        (STE_CMDS + 0x077)
#define TC_TM_R_SDC_TST_ABORTED      (STE_CMDS + 0x078)

#define TM_SDC_GROUP_END            (TC_TM_R_SDC_TST_ABORTED)

#define TM_SERV_GROUP_START         (TC_TM_PUTFMT)

#define TC_TM_PUTFMT                 (STE_CMDS + 0x079)
#define TC_TM_R_PUTFMT               (STE_CMDS + 0x07a)
#define TC_TM_GETFMT                 (STE_CMDS + 0x07b)
#define TC_TM_R_GETFMT               (STE_CMDS + 0x07c)
#define TC_TM_LD_TC_DRVR             (STE_CMDS + 0x07d)
#define TC_TM_R_LD_TC_DRVR           (STE_CMDS + 0x07e)
#define TC_TM_CALL_DRVR              (STE_CMDS + 0x07f)
#define TC_TM_R_CALL_DRVR            (STE_CMDS + 0x080)
#define TC_TM_IN_LOOP                (STE_CMDS + 0x081)
#define TC_TM_R_IN_LOOP              (STE_CMDS + 0x082)
#define TC_TM_FLK_TRIG               (STE_CMDS + 0x083)
#define TC_TM_R_FLK_TRIG             (STE_CMDS + 0x084)
#define TC_TM_FLK_SETUP              (STE_CMDS + 0x085)
#define TC_TM_R_FLK_SETUP            (STE_CMDS + 0x086)
#define TC_TM_FLK_READ               (STE_CMDS + 0x087)
#define TC_TM_R_FLK_READ             (STE_CMDS + 0x088)
#define TC_TM_FLK_WRT                (STE_CMDS + 0x089)
#define TC_TM_R_FLK_WRT              (STE_CMDS + 0x08a)
#define TC_TM_SYS_CALL               (STE_CMDS + 0x08b)
#define TC_TM_R_SYS_CALL             (STE_CMDS + 0x08c)

#define TM_SERV_GROUP_END           (TC_TM_R_SYS_CALL)

                                            /**********************************/
                                            /* last should not exceed '+0xff' */
                                            /**********************************/
