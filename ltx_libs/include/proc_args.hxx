//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_args.hxx  --  
//
// This file declares the global variables that are related with the
// argument of a process that handles power up and inventory. The main
// module must define these global variables to be able to link with
// the power up and inventory modules
//////////////////////////////////////////////////////////////////////
#ifndef PROC_ARGS_HXX
#define PROC_ARGS_HXX

#include "include/tm_utils.hxx"

//global tester dir and tester name
extern  TEXT tester_dir[MAX_PNAME];
extern  TEXT sim_tester_name[MAX_PNAME-13];
extern  BOOL cx_tester_flag;
extern  BOOL hss_device_present;
extern  BOOL using_sim; //I'm simulator
extern  BOOL ex_hf_adapter_flag;

extern  TEXT inventory_rules[MAX_PNAME];
extern  TEXT name_filter_binary[MAX_PNAME];
extern  TEXT sys_pwr_up[MAX_PNAME];
extern  TEXT user_pwr_up[MAX_PNAME];
extern  TEXT ltx_uth_file[MAX_PNAME];
extern  TEXT user_uth_file[MAX_PNAME];

//what is this for?
extern  TEXT display_name[MAX_PNAME];
extern  TEXT ltx_path[MAX_PNAME];

//TM simulator related stuff
extern  TEXT sim_node[TM_LAST_INDEX][MAX_PNAME];
extern  BOOL debug_sims;
extern  BOOL show_sim_pads; //show simulator in a terminal
extern  BOOL start_tm_sims;

extern  INT dpro_pids[8]; //dpro simulator pids
extern  BOOL vx_digital_driver_installed;
//debug flags
extern  BOOL debug_g;         //general debug flag
extern  BOOL debug_msg;      //debug message
extern  BOOL divert_to_std;   //divert message to stdout
extern  BOOL debug_pwrup;     //debug power up
extern  BOOL debug_threads;
extern  BOOL debug_inventory;
extern  BOOL debug_extm_inventory;
extern  BOOL skip_inventory;
extern  BOOL debug_time;      //add time stamp to a message
extern  BOOL debug_db;
extern  BOOL debug_dir_cal;   //debug directed cal
extern  BOOL debug_baselines; //debug baseline info
extern  BOOL dump_args;       //dump process args
extern  BOOL open_sio;        //open OCS serial line connection
extern  BOOL show_pnames;     //show file path
extern  BOOL show_warnings;   //show general warning message
//IMPORT (proc_args)  BOOL using_log; //use log file
extern  BOOL do_baselines;
extern  BOOL trace_flow;
extern  BOOL en_timeouts;   /* enable_timeouts for TM simulators */
extern  COUNT tm_tout;       /* tm_timeout value     */

//power up files
#define SYS_PWR_UP_FNAME    "sys_pwr_up"
#define USER_PWR_UP_FNAME   "user_pwr_up"

//inventory rule files
#define DEFAULT_INV_RULES   "inventory.rules"
#define DEFAULT_NAME_FILTER "name_filter_bin"
#define DEFAULT_LTX_UTH     "ltx_uth_definitions"
#define DEFAULT_USER_UTH    "user_uth_definitions"

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

