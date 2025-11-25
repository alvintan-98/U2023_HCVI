/* 
 * Debugger.h - debugger related types and constants 
 *
 *  Revision History:
 *
 *      02-08-27    phu     Alignment proj: modified code to use pc.hxx
 *      02-04-25    ming    ALIGNMENT project: Removed MODEV related stuff.
 *      98-03-01    alam    Changed return type of load_main_program() for
 *                          the load command in the led server.
 *      05/14/97    ero     Added send_skill prototype 
 *      97-03-18    lembo   SPR 9512 Added check_host_nic_versions().
 *      96-09-10    jtao    SPR 8579 - added delete_current_proc_bp().
 *      96-02-09    sherryl SPR 7484 - added set_debug(), took out obsolete #ifdefs
 *      95-07-13    alb     Added prototype for delete_all_breakpoints
 *      25-Jan-95   jhp     Added debug_proc_name
 *      9-Jan-95    alb     Added prototype for debug_session_cleanup
 *      21-Oct-94   alb     Added prototype for display_main_module
 *      03/05/94    alb     Changed status_page to use_status_page, moved
 *                          font_id symbols here from disp.h.
 *      02/16/94    Alski   Changed tb_list struct to tb_list_t struct since
 *                          using tb_list as a variable name violates name
 *                          space conventions on the Sun.
 *      12/16/91    JHP     Added tester_ipc
 *      01/28/91    rah     modified for ansi
 *      05/08/89    JTM     Added RECONNECT
 */
                                             
#ifndef DEBUGGER_H
#define DEBUGGER_H

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>   

#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/head_util.h" 
#include "include/dsp_msg.h"   
#include "include/statpage_type.h" 
#include "include/sock_ipc.hxx" 
#include "include/sd_line.h" 


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
extern VOID set_breakpoint (STMT *statement, TOK_LINE *cmd_line = NULL);

    extern "C" {
#endif

typedef struct tb_list_t TB_LIST; /* list of routines on the stack */
struct tb_list_t { 
    TB_LIST     *next;          /* next procedure up the calling stack */
    BUFF_INFO   *binfo;         /* buffer statement is in */    
    STMT        *s;             /* calling statement in binfo */
    LWORD       pcd_no;         /* procedure number */
    LWORD       fp;             /* frame pointer in TC (physical address)  */
    PROGRAM_COUNTER  return_ptr;     /* original return pointer */
    LWORD       pc_offset;      /* offset from s that return pointer is at */
    LWORD       site;           /* if non_zero then in foreground loop */
    }; 
 
/*
 * Possible actions to take when errors are encountered in the middle of things
 */ 
#define NO_RESUME           1   /* don't allow resumes */ 
#define NONE                2   /* don't do anything */
#define RECONNECT           3   /* Force a reconnection before executing anything */
#define NO_RESUME_NO_RESET  4   /* don't allow resumes, but don't send reset */
#define SHOW_ERROR          5   /* raise debugger to show the error message */
  
typedef struct tmmp_link TMMP_LINK;

struct tmmp_link {                 /* generic linked list manipulator */
    TMMP_LINK               *next;
    } ; 
        
extern VOID     signal_debugger_err_handler (int sig);
extern VOID     debug_session_startup (TEXT *fname);
extern VOID     debug_session_cleanup (void);
extern BOOL     debug_session_terminate (BOOL ok_to_quit=YES, BOOL ok_to_unload=YES);
extern VOID     connect_tester (TOK_LINE *line);
extern VOID     disconnect (TOK_LINE *line);
extern BOOL     load_main_program (TOK_LINE *line);
extern VOID     unload_main_program (TOK_LINE *line);
extern BOOL     load_tmethod_mod (TOK_LINE *line);
extern VOID     run_cmd (TOK_LINE *line);
extern VOID     run_proc (TEXT *name);
extern VOID     resume_cmd (TOK_LINE *line);
extern VOID     step_cmd (TOK_LINE *line);
extern VOID     execute_stmt (TOK_LINE *line);
extern VOID     reset_execution_pointer (void);  
extern VOID     print_traceback (void);
extern VOID     display_prog_line (LWORD pcd_no, LCOUNT rel_pc);
extern VOID     get_stack_hwm (void);
extern VOID     get_environment (TOK_LINE *cmd_line);
extern VOID     write_vti (TEXT *fname);
extern VOID     del_breakpoint (STMT *s);
extern VOID     delete_all_breakpoints (BOOL silent);
extern VOID     delete_current_proc_bp();
extern BRK_PT   *get_brkpt (void);
extern LCOUNT   load_new_procs (EDBUFF *buffs);
extern LCOUNT   add_tmethod_module(MOD_BUFF *mbuff);
extern VOID     load_prog_changes (void);
extern LCOUNT   load_proc_changes (EDBUFF *buff);
extern LWORD    load_dlog_info (void);
extern VOID     bld_pblk (EDBUFF *buff);
extern LCOUNT   del_proc (PROC_BLOCK *pb);
extern LCOUNT   grow_dseg (LWORD size);
extern VOID     resume_check (STMT *s);
extern VOID     get_dsp_reply (IPC_MSG *ipc, DSP_HDR *buff, COUNT reply);
extern VOID     lwf_cmds (TOK_LINE *line);
extern VOID     dbg_recover (BOOL return_to_caller, LWORD dsp_status, COUNT action, COUNT error, ... );
extern VOID     clear_head (BOOL immed) ;
extern VOID     no_tester_connection (void) ;
extern VOID     display_main_module();
extern VOID     set_debug(TOK_LINE *line);
extern VOID     check_host_nic_versions(void);
extern BOOL     send_skill(TEXT *cmd_line);
extern STMT     *get_next_exec (IPC_MSG &msg, DSP_HDR &hdr, EDBUFF **pbuff, LWORD* site_ref = NULL);
extern VOID     term_execution (EDBUFF *buff, STMT *prev, STMT *s, LWORD trap, BOOL immed);
extern VOID     wait_run_done (IPC_MSG &msg, DSP_HDR &hdr, STS &sts, EDBUFF *pbuff);
extern VOID     evx_brk_cmd (TOK_LINE *line);
extern void     set_led_client_sock(SOCK_IPC* input = NULL);
extern void     update_status_page(void);

/* The following are PinMapPlus related calls */
extern VOID     update_pinmap(WORD* data, int length);
extern VOID     process_pinmap(int message = 0);
extern VOID     pinmap_needs_processing();
extern BOOL     is_pinmap_valid();
extern int      is_pinmap_processed();
extern BOOL     is_channel_valid(int channel, const char* hw_name);
extern char*    apply_sd_flags(char* flag_list, int tmid);
extern void     set_sd_site_setup(char* list);
extern void     dump_chan_table();
extern void     dump_pinmap();
extern void     dump_ipin_chan_array();
extern int      get_site_from_chan(int chan, int tmid);
extern const char* get_pin_from_chan(int chan, int tmid);
extern void     make_full_chan_list(const char* hw_name);
extern char*    get_full_chan_list();
extern const char* pm_get_full_chan_list(char* site_list, char* pin_list, char* chan_list, int tmid);
extern void     del_sd_hardware(char* hw_name);
extern void     del_chan_from_list(int chan, char* hw);
extern const char* get_chan_list_from_pgid_and_site(int pgid, int site, int tmid = -1);
extern const char* get_chan_list_from_site(int site, int tmid);
extern const char* get_chan_list_from_pgid(int pgid, int tmid = -1);     

extern char*    replace_allocated_string(char* buffer, const char* old_string, const char* new_string);
extern char*    check_and_replace(char* buffer, const char* old_string, const char* new_string);
extern EDBUFF  *find_binfo(BUFF_INFO   *buff_info);


    
extern   BOOL            debug_exec;
extern   BOOL            debug_immed;
extern   BOOL            debug_run; 
extern   BOOL            debug_proc_name;
extern   COUNT           head;
extern   TEXT            tester_name[];

extern SOCK_IPC *tester_ipc;  /* ipc for tester socket */
extern SOCK_IPC *evtc_ipc;
extern SOCK_IPC *awt_ipc;

extern BOOL     awt_present;        
extern COUNT    head;            /* current head number */
extern TB_LIST  *tb_list;        /* current traceback list */
extern STMT     *ovflow;         /* Statement where overflow occured */
extern STMT     *next_exec;      /* next statement to execute when resuming */
extern BOOL     last_status;        /* last status returned by 
                                    the executing program */
extern BOOL     waiting_tc_run;    /* Waiting for a TC RUN to finish */


extern TEXT     tester_name[MAX_PNAME+1]; /* Directory where tester mailbox is located */ 

extern BOOL     debug_mode;  /* YES indicates that we want to have a debugging
                                           session 
                                         */
extern BOOL     force_debug;      /* terminate any previous debug sessions */

extern BOOL     use_status_page;  /* YES indicates that we want to have a 
                                         *     status page in our debugging session           
                                         */
extern BOOL     sd_connected;     /* flag showing that the status page is 
                                         * connected to the debugging session
                                         */

extern BOOL     debugger_connected;

extern BOOL     fsp;          /* ????? */    
extern BOOL     debug_hwstat;      /* ????? used in status display */
extern BOOL     sd_pinmap_filter;  /* Status Display filter setting for html hw tables */
extern BOOL     immed_trap;        /* last immediate execution ended in 
                                       an unexpected trap.  Setup_execution 
                                       should reset the frame for next_exec */

/* Attribute strings 
 */         
extern TEXT exec_att[];      /* next statement to execute */

// Following were moved from disp.h which is now obsolete.  A large number
// of status page routines pass them as arguments even thought they have no
// real effect even in the old status display. (alb) 

extern COUNT  norm_fid;
extern COUNT  inv_fid;
extern COUNT  bold_fid;
extern COUNT  big_fid;


#ifdef  _LTX_CXX
    }
#endif


#endif
