/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * tm_baselines.h  --  
 * 
 *******************************************************************************
 */

#ifndef TM_BASELINES_H
#define TM_BASELINES_H


#include "include/tm_util.h"

/* If no baseline entry is set, send back a string of 1s */
#define NO_BASELINE_ENTRY ((WORD)~0)
#define ULTIMATE_MAX_IU_LEN     255

/* Limits to make this thing work reasonably in not a lot of memory */
#define MAX_IU_STRING_LEN        48
#define MAX_BASELINE_ARRAY_ELEM  24  /* arbitrary */
#define MAX_BASELINE             ( ((WORD)~0 ) - 1 )

/* NOTE: Only add on to the end of this list.  These are compiled
 *       into test programs.
 */
typedef enum
   {
   TM_ADD_HD_BASELINE = 0,   /* Adds a baseline entry for a head */
   TM_CLR_HD_BASELINE,       /* Clears the baseline table for a head */
   TM_GET_HD_BASELINE,       /* gets a baseline entry of an IU for a head */
   TM_DONE_HD_BASELINE,      /* Signals the end of data for a head */
   TM_DONE_ALL_BASELINE,     /* Signals the end of data for all heads */
   TM_DISABLE_BASELINE,      /* Sets the IU baseline to 0 */
   TM_RE_ENABLE_BASELINE     /* Re-enables baselines on a head */
   }  TM_BASELINE_OPCODES;


/* There are two modes of behavior for baselines, baseline and forcebase.
 * In the event of an actual hardware baseline being lower than the
 *  user-specific baseline, the following actions will occur: 
 *
 *      If the '-baseline' flag is sent: 
 *
 *              A powerup error will occur and print out, but the system
 *              will still boot. 
 *              The TM will be sent the actual baseline level. 
 *
 *      If the '-forcebase' flag is sent: 
 *
 *              A powerup error will occur and print out, but the
 *              system will still boot. 
 *             The TM will be sent the user-specified baseline level. 
 *
 *      In the event of the actual hardware baseline being higher than
 *      the user-specified baseline, the user-specified baseline will
 *      be sent to the TM to give the user the expected performance. 
 *
 *      If no baseline is specified, then the highest baseline level as
 *      supported by the inventoried hardware will be sent to the TM. 
 */
enum TM_BASELINE_MODE
    {
    TM_NOBASE_BEHAV,
    TM_BASELINE_BEHAV,
    TM_FORCEBASE_BEHAV
    };

/* This function is only good inside the TM */
#ifdef _LTX_CXX
extern "C"
    {
#endif

extern
WORD get_current_tm_baseline ( WORD hd, TEXT *iu, WORD chan );
    
extern
APK_RET_TYPE call_tm_done_hd_baseline ( VOID );

extern
APK_RET_TYPE call_tm_done_all_baseline ( VOID );
    
#ifdef _LTX_CXX
    }
#endif


#endif  /* TM_BASELINES_H */

