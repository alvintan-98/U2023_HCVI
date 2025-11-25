/* pm_sts.h - contains status codes and messages from pacemaker
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */
/*
 *  Revision History:
 *
 *  98-03-26    cheil   Added PM_COMBO_ONLY for cases of trying to use a feature
 *                      available only to the PM Combo in a PM Event board. Added
 *                      DIRECT_DUT_ONLY for cases of trying to use DUT option
 *                      when the PH board is present and/or the PM Combo board is
 *                      not present.
 *  96-08-07    rtp     SPR#8519 Added PM_INACTIVE_STATE for the case of trying
 *                          to load an unstored state
 *  09-21-90    FLB     Added PM_NO_DUT_MUX as part of the DUT_MUX driver merging.
 *                      Added PM_BAD_USE_STATES as part of adding stored states.
 *  07-03-90    FLB     Altered message for PM_BAD_LBL_JMP_M and PM_BAD_ABS_JMP_M 
 *                          to be more descriptive of the actual problem.
 *                      Added PM_EXCESS_UND_JMPS and PM_EXCESS_UND_JMPS_M since this
 *                          is now being checked for explicitly.
 *  05-01-90    FLB     Added PM_INTERNAL_ERROR and PM_INTERNAL_ERROR_M so that
 *                          there would be a means of returning a bad status when an
 *                          internal error caused a state which could not be recovered
 *                          from gracefully.
 *                      Added PM_BIDIR_OVERFLOW and PM_BIDIR_OVERFLOW_M so that this
 *                          fault can be properly reported.
 *  04-10-90    FLB     Added PM_NON_ALLOT_RES and PM_NON_ALLOT_RES_M so that there
 *                          would be a means of complaining about this without
 *                          needing a different error for each resource.
 *  04-09-90    FLB     Added PM_BAD_APK and PM_BAD_APK_M
 *                          so there would be a generic panic status.
 *  03-22-90    FLB     Added PM_REQ_RES_MISSING, PM_REQ_RES_MISSING_M,
 *                          PM_REQ_RES_IN_USE and PM_REQ_RES_IN_USE_M to support
 *                          errors caused by 'reserve' statements.
 */

#define PM_TL_TOO_SMALL         (PM_STS + 0x0001)
#define PM_TL_TOO_SMALL_M       "time line too small (ltx/pm)"

#define PM_BAD_ARG              (PM_STS + 0x0002)
#define PM_BAD_ARG_M            "argument out of range (ltx/pm)"

#define PM_BAD_LINE_NUM         (PM_STS + 0x0003)
#define PM_BAD_LINE_NUM_M       "bad clock line number (ltx/pm)"
  
#define PM_BAD_CLK_MUX          (PM_STS + 0x0004)
#define PM_BAD_CLK_MUX_M        "bad clock mux input (ltx/pm)"

#define PM_BAD_GATE_NUM         (PM_STS + 0x0005)        
#define PM_BAD_GATE_NUM_M       "bad gate number (ltx/pm)"

#define PM_BAD_OPCODE           (PM_STS + 0x0006)        
#define PM_BAD_OPCODE_M         "unimplemented instruction (ltx/pm)"

#define PM_TIME_OUT             (PM_STS + 0x0007)         
#define PM_TIME_OUT_M           "time out occurred before PM finished (ltx/pm)"

#define PM_RUNNING              (PM_STS + 0x0008)
#define PM_RUNNING_M            "attempt to start PM while running (ltx/pm)"
 
#define PM_BAD_EVENT_NUM        (PM_STS + 0x0009)
#define PM_BAD_EVENT_NUM_M      "event number out of range (ltx/pm)"

#define PM_GATING_BAD           (PM_STS + 0x000A)        
#define PM_GATING_BAD_M         "gating not in default state (ltx/pm)"

#define PM_SEQ_BAD_EV_NUM       (PM_STS + 0x000B)
#define PM_SEQ_BAD_EV_NUM_M     "timeline event number out of range (ltx/pm)"

#define PM_SEQ_ILL_CLK          (PM_STS + 0x000C)
#define PM_SEQ_ILL_CLK_M        "timeline contains illegal clock line (ltx/pm)"

#define PM_SEQ_BAD_ARG          (PM_STS + 0x000D)
#define PM_SEQ_BAD_ARG_M        "timeline EOR nonzero (ltx/pm)"
                                                     
#define PM_SEQ_BAD_ID           (PM_STS + 0x000E)
#define PM_SEQ_BAD_ID_M         "timeline id not valid (ltx/pm)"
                                                     
#define PM_SEQ_OUT_OF_MEM       (PM_STS + 0x000F)
#define PM_SEQ_OUT_OF_MEM_M     "out of event sequencer memory(ltx/pm)"
                                                     
#define PM_EVENT_INT            (PM_STS + 0x0010)
#define PM_EVENT_INT_M          "illegal event interrupt(ltx/pm)"
                 
#define PM_STOP_INT             (PM_STS + 0x0011) 
#define PM_STOP_INT_M           "event sequencer has completed sequence (ltx/pm)"

#define PM_BAD_INT               (PM_STS + 0x0012) 
#define PM_BAD_INT_M             "Undetermined interrupt from pacemaker(ltx/pm)"

#define PM_ILL_DRIVE_REQ         (PM_STS + 0x0013) 
#define PM_ILL_DRIVE_REQ_M       "Drive/release request involving invalid line(ltx/pm)" 

#define PM_ILL_NESTING_CNT       (PM_STS + 0x0014)
#define PM_ILL_NESTING_CNT_M     "Attempt to nest too many loops in a timeline(ltx/pm)"
                 
#define PM_ILL_LOOP_END          (PM_STS + 0x0015)
#define PM_ILL_LOOP_END_M        "Attempt to terminate nonexistent loop(ltx/pm)"

#define PM_ILL_LOOP_CNT          (PM_STS + 0x0016)
#define PM_ILL_LOOP_CNT_M        "Loop count exceeded 65535(ltx/pm)"

#define PM_ILL_CON_LOOP_END      (PM_STS + 0x0017)
#define PM_ILL_CON_LOOP_END_M    "Attempt to terminate nonexistent conditional loop(ltx/pm)"

#define PM_ILL_CON_LOOP          (PM_STS + 0x0018)
#define PM_ILL_CON_LOOP_M        "Loop conditional on illegal clock line(ltx/pm)" 

#define PM_CL_G_ILL_REF          (PM_STS + 0x0019)
#define PM_CL_G_ILL_REF_M        "PM clock gen illegal reference(ltx/pm)" 

#define PM_DDS_ILL_REF          (PM_STS + 0x001A)   /*yury*/
#define PM_DDS_ILL_REF_M        "PM dds illegal reference(ltx/pm)" 

#define PM_PLL_ILL_REF          (PM_STS + 0x001B)   /*yury*/
#define PM_PLL_ILL_REF_M        "PM pll illegal reference(ltx/pm)" 

#define PM_PLL_BAD_LINE_NO      (PM_STS + 0x001C)   /*yury*/
#define PM_PLL_BAD_LINE_NO_M    "PM pll bad line number(ltx/pm)" 

#define PM_BAD_PLL_RATIO        (PM_STS + 0x001D)   /*yury*/
#define PM_BAD_PLL_RATIO_M      "PM pll bad ratio number(s) (ltx/pm)"

#define PM_BAD_START_STOP_DEV   (PM_STS + 0x001E)   /*yury*/
#define PM_BAD_START_STOP_DEV_M "PM clock gen bad start/stop device (ltx/pm)"
                            
#define PM_BAD_EN_DIS_DEV       (PM_STS + 0x001F)   /*yury*/
#define PM_BAD_EN_DIS_DEV_M     "PM clock gen bad enable/disable device (ltx/pm)"

#define PM_BAD_MEAS_DEV         (PM_STS + 0x0020)  /*yury*/
#define PM_BAD_MEAS_DEV_M       "PM clock gen bad measure device (ltx/pm)"  

#define PM_CLK_GEN_BAD_TYPE     (PM_STS + 0x0021) /*yury*/
#define PM_CLK_GEN_BAD_TYPE_M   "PM clock gen bad result type (ltx/pm)"
  
#define PM_PLL_CNTR_NO_STRT     (PM_STS + 0X0022) /*yury*/
#define PM_PLL_CNTR_NO_STRT_M   "PM clock gen counter start fault (ltx/pm)"   

#define PM_BAD_DDS_FREQ_RANGE   (PM_STS + 0X0023) /*YURY*/
#define PM_BAD_DDS_FREQ_RANGE_M "PM dds frequency range fault (ltx/pm)"

#define PM_BAD_DDS_NO           (PM_STS + 0X0024) /*yury*/  
#define PM_BAD_DDS_NO_M         "PM dds bad number (ltx/pm)"

#define PM_CL_GEN_TIMEOUT       (PM_STS + 0X0025) /*yury*/
#define PM_CL_GEN_TIMEOUT_M     "PM clock gen measure timeout (ltx/pm)"

#define PM_BAD_LABEL_NO         (PM_STS + 0X0026) /*YUR*/
#define PM_BAD_LABEL_NO_M       "PM event sequencer bad label number (ltx/pm)" 

#define PM_BAD_LBL_JMP          (PM_STS + 0X0027) /*yur*/
#define PM_BAD_LBL_JMP_M        "timeline attempts jump to undefined label (ltx/pm)"

#define PM_BAD_ABS_JMP          (PM_STS + 0X0028) /*yur*/
#define PM_BAD_ABS_JMP_M        "timeline attempts abs jump out of memory (ltx/pm)"

#define PM_ILL_CLK_JMP          (PM_STS + 0X0029)
#define PM_ILL_CLK_JMP_M        "Pm event sequencer jump on illegal clock number(ltx/pm)"

#define PM_REQ_RES_MISSING      (PM_STS + 0X002A)
#define PM_REQ_RES_MISSING_M    "Required PaceMaker resource not found in system (ltx/pm)"

#define PM_REQ_RES_IN_USE       (PM_STS + 0X002B)
#define PM_REQ_RES_IN_USE_M     "Requested PaceMaker resource in use by other head (ltx/pm)"

#define PM_BAD_APK              (PM_STS + 0X002C)
#define PM_BAD_APK_M            "Illegal action packet sent to PaceMaker (intnl/pm-led)"

#define PM_NON_ALLOT_RES        (PM_STS + 0X002D)
#define PM_NON_ALLOT_RES_M      "Illegal attempt to use unreserved resources (ltx/pm)"

#define PM_INTERNAL_ERROR       (PM_STS + 0X002E)
#define PM_INTERNAL_ERROR_M     "Internal PaceMaker driver error (intnl/pm)"

#define PM_BIDIR_OVERFLOW       (PM_STS + 0X002F)
#define PM_BIDIR_OVERFLOW_M     "Attempt to exceed max PaceMaker BiDir line drivers (ltx/pm)"

#define PM_EXCESS_UND_JMPS      (PM_STS + 0X0030)
#define PM_EXCESS_UND_JMPS_M    "Max number of timeline forward jumps exceeded (ltx/pm)"

#define PM_NO_DUT_MUX           (PM_STS + 0X0031)
#define PM_NO_DUT_MUX_M         "No hardware present to provide DUT_MUX hardware (ltx/pm)"

#define PM_BAD_USE_STATES       (PM_STS + 0X0032)
#define PM_BAD_USE_STATES_M     "Stored states number exceeded allowed total (ltx/pm)"

#define PM_INACTIVE_STATE       (PM_STS + 0X0033)
#define PM_INACTIVE_STATE_M     "Illegal stored state id (ltx/pm)"

#define PM_COMBO_ONLY           (PM_STS + 0X0034)
#define PM_COMBO_ONLY_M         "Option valid only for the PM Combo board (ltx/pm)"

#define PM_DIRECT_DUT_ONLY      (PM_STS + 0X0035)
#define PM_DIRECT_DUT_ONLY_M    "Option valid only when PH controller is not present (ltx/pm)"

#define PM_BAD_REGISTER         (PM_STS + 0X0036)
#define PM_BAD_REGISTER_M       "Bad register number (ltx/pm)"

/*  generate code until end of record encountered 
 */
/* Back Compatibility */

#define TRAP_TL_TOO_SMALL       PM_TL_TOO_SMALL

