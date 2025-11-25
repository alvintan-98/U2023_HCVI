//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup_args.cxx  --  
//
// define the global args used by the power up process
//////////////////////////////////////////////////////////////////////

#include "include/proc_args.hxx"

TEXT invoke_dir[MAX_PNAME] = {'\0'};
TEXT inventory_rules[MAX_PNAME]  = {'\0'};
TEXT name_filter_binary[MAX_PNAME]  = {'\0'};
TEXT ltx_uth_file[MAX_PNAME]  = {'\0'};
TEXT user_uth_file[MAX_PNAME]  = {'\0'};
//TEXT tester_dir[MAX_PNAME];  /* = DEFAULT_TESTER; */ //defined in main module
                               
TEXT sys_pwr_up[MAX_PNAME]   = SYS_PWR_UP_FNAME;
TEXT user_pwr_up[MAX_PNAME]  = USER_PWR_UP_FNAME;
 
TEXT display_name[MAX_PNAME]    = {'\0'};
//TEXT ltx_path[MAX_PNAME]    = {'\0'}; //defined in tc_main now
TEXT sim_node[TM_LAST_INDEX][MAX_PNAME]    = {'\0'};
 
BOOL debug_g         = NO;    //general debug flag, if this is set, all others are set
extern BOOL debug_msg;               //this one is defined in tc_setdbg.c
BOOL debug_pwrup_msg = NO;
BOOL debug_pwrup     = NO ;   //set for debug power up
BOOL debug_threads   = NO;  
BOOL debug_inventory = NO;
BOOL debug_extm_inventory = NO;
BOOL skip_inventory = NO;
BOOL debug_baselines = NO ;
BOOL debug_dir_cal   = NO;
BOOL do_baselines    = YES;
BOOL dump_args       = NO;    
BOOL dump_cmds       = NO;
BOOL open_sio        = YES;
BOOL show_pnames     = NO; 
BOOL show_search     = NO;
BOOL show_warnings   = YES; 
BOOL using_log       = YES;
BOOL trace_flow      = NO; 
BOOL comm_debug      = FALSE;
BOOL divert_to_std   = FALSE;
BOOL debug_time      = NO;
BOOL debug_db        = NO;

BOOL debug_sims      = NO; 
BOOL show_sim_pads   = NO; 
BOOL start_tm_sims   = YES;
BOOL en_timeouts     = YES;  /* enable_timeouts for TM simulators*/
COUNT tm_tout        = 30;   /* tm_timeout default 30 seconds      */


//defined in tc_businit.c
//BOOL cx_tester_flag =FALSE; 

/*  The next three variables should not be used anywhere else in the tcif code.
 *  Their counterparts in the interface drivers should be used.  The main routine
 *  copies the value established here into the driver variables once the correct
 *  driver has been linked in at runtime.
 */



//
// Local Variables:
// c-file-style: "envision"
// End:
//

