/* cex_routines.h    -   prototype header for cex_routines.c
 *
 *              Copyright @ 1990,1991 LTX Corporation
 *              All rights reserved.
 */
/*  Revision History
 *
 *  02-04-25    ming    ALIGNMENT project: Removed MODEV related stuff. 
 *  01-06-05    vodov   SPR 12196 - added new looping support 
 *  00-10-10    jjl     added partial powerup support
 *  97-03-27    sherryl SPR 9825 - added do_timeout()
 *  96-10-20    sherryl SPR 4422 - added do_nic_build_version()
 *  96-06-13    bnk     Added do_pif_reinit.
 *  31-aug-94   sherryl Took out "rtn" and put in cex_routines.cxx
 *  22-may-93   sherryl Massive rewrite of all routines when tkn package used and other
 *                          logic changed.
 *                      Added minibug functionality.
 *  22-Nov-91   sherryl Added do_filter () and  do_dlog_filter ();
 *  08-13-91    jfs     Added do_printer ();
 *  12-18-90    jfs     Original Coding
 */
#ifndef CEX_ROUTINES_H
#define CEX_ROUTINES_H
#include "stdio.h"
#include "malloc.h"
#include "list.hxx"

#include "classlib/hstring.hxx"

// Delimiters used in tokenizing
#define CEX_LEFT_SET        TKN_MAX_TYP + 1      // [
#define CEX_RIGHT_SET       TKN_MAX_TYP + 2      // ]
#define CEX_LEFT_LIST       TKN_MAX_TYP + 3      // <:
#define CEX_RIGHT_LIST      TKN_MAX_TYP + 4      // :>
#define CEX_RANGE           TKN_MAX_TYP + 5      // ..
#define CEX_COMMA           TKN_MAX_TYP + 6      // ,


// Maximum length in characters for command lines to be parsed
// At the time of writing this seemed to be a reasonable length
const INT MAXLINELEN = 1024;

// Maximum length for a cex option

#define OPTION_MAXLEN       100

extern BOOL tp_looping;

DEFINE_LIST (HString *, STRING_LIST, NULL);

/* prototypes */
char*           add_single_quotes   (char* buff);
VOID    	cexerr              (LWORD code, const char *fmt, ...);
VOID    	check_ambiguous     ( const char *argument, const char *amb_chars, ...);
VOID    	check_arg 	    ( TEXT *argument);
VOID    	process_cmd  	    ( TEXT *command_line, TEXT **environment_pointer);

// VOID            main_loop          (int sock_id);

VOID    do_add_stream       	( );
VOID    do_close_output     	( );
VOID    do_cmdf             	( TEXT **envp);
VOID    do_dbg_end          	( ); 
VOID    do_debugging_info   	( WORD cmd);
VOID    do_del_stream       	( );
VOID    do_dlog_to_file         ( );
VOID    do_dlog_to_printer      ( );
VOID    do_evx_dfilter          ( );
VOID    do_evx_dlog_clear_methods    ( );
VOID    do_evx_dlog_methods     ( );
VOID    do_evx_dlog_failcount   ( );
VOID    do_evx_dlog_before_failcount ( );
VOID    do_evx_dlog_after_failcount  ( );
VOID    do_evx_dlog_file_destination ( );
VOID    do_evx_dlog_type      ( );
VOID    do_evx_dlog_file_freq ( );
VOID    do_evx_dlog_sample_rate ( );
VOID    do_evx_dlog_testID      ( );
VOID    do_evx_summary		( );
VOID    do_execute_flow         ( );
VOID    do_filter           	( COUNT dst );
VOID    do_get_exp              ( );
VOID    do_get_head         	( );
VOID    do_get_name         	( );
VOID    do_get_lot_info         ( );
VOID    do_get_nic_ltxhome  	( );
VOID    do_get_skip_pattern_load( );
VOID    do_get_stream       	( );
VOID    do_help             	( BOOL cex_usage, BOOL released_commands, BOOL internal_commands );
VOID    do_is_connected     	( );
VOID    do_is_head_powered  	( );
VOID    do_is_program_loaded	( );
VOID    do_is_program_load_done	( );
VOID    do_list             	( );
VOID    do_list_active_objects 	( );
VOID	do_list_clients	    	( );
VOID    do_list_extintf_objects     ( );
VOID    do_load             	( );
VOID    do_ltxenv           	( TEXT **envp );
VOID    do_nic_build_version	( );
VOID    do_output_to_file   	( );
VOID    do_output_to_printer	( );
VOID	do_overlay		( );
VOID    do_override         	( );
VOID    do_pif_reinit       	( );
VOID    do_power_hdwr           ( );
VOID    do_restart          	( );
VOID    do_save		    	( );
VOID    do_save_as              ( );
VOID    do_send_cmd         	( );
VOID    do_set_active_object    ( );
VOID    do_set_extintf_object       ( );
VOID    do_set_exp		( );
VOID    do_set_expr             ( );
VOID    do_set_lot_info         ( );
VOID    do_set_start_of_lot     ( );
VOID    do_set_end_of_lot       ( );
VOID    do_set_start_of_wafer   ( );
VOID    do_set_end_of_wafer     ( );
VOID    do_set_skip_pattern_load( );
VOID    do_set_stream       	( );
VOID    do_start            	( );
VOID    do_start_profiler   	( );
VOID    do_enable_profiler   	( );
VOID    do_disable_profiler   	( );
VOID    do_stored_state     	( );
VOID    do_timeout          	( );
VOID    do_trace            	( );
VOID    do_user_info        	( );
VOID    do_unload           	( );
VOID    do_version          	( );
VOID    do_clear_memories       ( );
VOID    do_printer              ( );
VOID    do_reset_program        ( );
VOID    do_reset_tester         ( );
VOID    do_program_state        ( );
VOID    do_tester_state         ( );
VOID    do_total_crashes        ( );
VOID    do_process_status       ( );
VOID    do_processes_hung       ( );
VOID    do_tester_health_dump   ( );
VOID    do_get_plugin_list      ( );
VOID    do_set_qa_mode          ( );
VOID    do_set_qa_retest_count();
VOID    do_set_sampling  ();
VOID    do_set_skipping  ();
VOID    do_set_retest_count();
#endif /* CEX_ROUTINES_H */


