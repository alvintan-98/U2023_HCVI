/*
** sms_stmts.c - Parser for LTX2 sms test statements. 
**  
**      Copyright 1988-1997, LTX Corporation, Westwood, MA  
**
** Revision History:
**
** 03-05-15   jvf   SPR LTXun25942 - added support for measure bypass mode 
** 02-07-11   son   SPR LTXun22190 - Modified sms_set_stmts to handle multisite
**                                   set sms <sms_id> variable <var_string> to <multisite float/float array>
** 02-06-27   yun   SPR LTXun21430 - Modified sms_stop_stmts to add the syntax "stop sms [chan] calc"
** 02-05-23   son   SPR LTXun21340 - Modified sms_set_stmts to handle the common mode multisite
**                                   variable
** 02-05-06   son   SPR LTXun20992 - Modified sms_set_stmts to handle the attenuation multisite
**                                   variable
** 02-03-15   phud  Added CAST_OK to E_TERM pointer conversions.
** 01-11-28   son   SPR LTXun19116 - Modified the condition to check for the conformant multisite array
** 01-10-02   jvf   SPR LTXun18484 - added 'sms set <ch> ltx_internal_use_only baseline to <expr>'
**                                 - added 'sms read <ch> ltx_internal_use_only baseline into <expr>'
** 01-05-29   jvf   SPR LTXun16773 - removed sms_set_calc_timeslice()
** 01-05-18   jvf   SPR LTXun09709 - created 'read/wait sms <ch> sequence running flag' syntax
**                                 - fixed 'read/wait sms <ch> running flag' result
** 01-05-11   dlr   SPR LTXun15462 - Added support for cadence handling all data types of SMS variables
** 01-03-15   jvf   SPR LTXun12381 - changed pattern member_name handle in 'get_sms_read_pattern' to use VD String
**                                   created a new opcode SMS_READ_PATTERN_VD for backward compatibility
**                                 - changed pattern member_name handle in 'get_sms_set_pattern' to use VD String
**                                   created a new opcode SMS_SET_PATTERN_VD for backward compatibility
**                                 - corrected 'p_error' call at 'sms_set_stmts' with 3rd parameter
** 00-10-11   dlr   Fixed SPR LTXun12067(and LTXun13680) variables in array subscripts
** 00-09-19   pssm  SPR LTXun04225 - cosmetic changes in routine 'get_sms_read_temperature'
** 00-06-14   pssm  SPR LTXun11278 - added 'delay' clause to 'set sms ltx_internal_use_only' syntax
**                                 - added 'delay' and 'average'  clauses to 'read sms ltx_internal_use_only' syntax
** 00-05-18   yam   LTXun11172     - Chaged one of keywords for sms attenuator
**                                   from 'db to 'decibels.
** 00-04-27   yam   Invalidated all of LTXun09792 changes
** 00-04-21   pssm  SPR LTXun09983 - created "set sms calc[ulation] time slice to <fexpr>"
** 00-03-17   pssm  SPR LTXun09978 - changed "set sms ltx_internal_use_only" and
**                  "read sms ltx_internal_use_only" to accept wexpr/set_expr/list_expr
**                  . included "data type" in F_READ_SMS_ARRAY bif
** 00-03-03   yam   Made timeout clause of wait for sms mandatory (9792)
** 00-01-28   pssm  SPR LTXun07345 - changed "connect sms" syntax to
**                  accept <wexpr> sync port instead of 1,2,3 or 4.
** 99-01-20   ll    Conformant arrays / slices fixes
** 98-11-04   bkd   Added pin support
** 98-10-15   bkd   reworked sms_load_stmts() for load sms <file>

 *******************************************************************************
 *                                                                              
 *SYN:USR: -- SMS USER SYNTAX SUMMARY                                           
 *SYN:USR: -- =======================                                           
 *SYN:USR:                                                                      
 *SYN:LTX: -- SMS LTX-ONLY SYNTAX SUMMARY                                       
 *SYN:LTX: -- ===========================                                       
 *SYN:LTX:                                                                      
 *                                                                              
 * IMPORTANT NOTE:  Please maintain the 'SYN:' prefix.  This lets us generate   
 *                  a syntax sheet from the makefile.                           
 *                                                                              
 *******************************************************************************
 */

#include <stdio.h>
#include <stdlib.h>
#include "include/ltx2.h"
#include "include/sms.h"
#include "include/t_stmts_util.h"
#include "include/heap.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_data_types.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/globals.h"
#include "include/tc_opcodes.h"
#include "include/tc_bif_structs.h"
#include "include/sms_fcttab.h"
#include "include/sms_dist_ops.h"
#include "include/ipcm.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/statement.h"
#include "include/expr.h"
#include "include/symbol.h"
#include "include/iostmt.h" 
#include "include/io.h"
#include "include/tsc_form_subs.h"
#include "include/tsc_subs.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/sms_stmts.h"
#include "include/decs.h"
#include "include/func_tab.h"
#include "include/gen_fct.h"
#include "include/symbol_defs.h"
#include "tm_tbox/dsp_supp.dir/dsp_supp_data_types.h"


/** make sure EXECUTE_ACTION is not equal to either CALC_ONLY or LTX_FUNCTION_ONLY **/
#define EXECUTE_ACTION   ( CALC_ONLY + LTX_FUNCTION_ONLY + 1 )  

PRIVATE VOID get_sms_read_var ( STMT *s, E_TERM *e_chan ) ;
PRIVATE VOID get_read_sms_mem ( STMT *s, E_TERM *e_chan, WORD which_side ) ;
PRIVATE VOID get_sms_wait_read_stmt ( STMT *s, E_TERM *e_chan, WORD which_side ) ;
PRIVATE WORD get_clock_line_mode ( VOID )  ;
PRIVATE WORD get_clock_source_mode ( VOID );
PRIVATE WORD get_source_measure_mode ( const char * ) ;
PRIVATE WORD get_source_measure_only_mode ( const char * ) ;
PRIVATE WORD get_ap_connection_mode (VOID);
PRIVATE WORD get_calc_func_mode (VOID);
PRIVATE WORD get_atten_units_mode (VOID);
PRIVATE WORD get_read_wait_mode (VOID);
PRIVATE WORD get_typ_const(BASE_TYP ltx2_type);
PRIVATE WORD get_hr_src_dac_mode(VOID);
PRIVATE WORD get_ref_connection_mode(VOID);
PRIVATE BOOL get_sms_set_pattern (STMT *s, FP_LIST *fp_chan);
PRIVATE BOOL get_sms_read_pattern(STMT *s, E_TERM *e_chan);
PRIVATE BOOL get_sms_read_temperature (STMT *s, E_TERM *e_chan, WORD card_type);
PRIVATE BOOL sms_set_test_register(STMT *s, FP_LIST *fp_chan  );
PRIVATE BOOL sms_read_test_register(STMT *s, E_TERM *e_chan); 
PRIVATE VOID sms_set_ltx_internal_use_only (STMT *s, FP_LIST *fp_chan);
PRIVATE VOID sms_set_ltx_internal_use_only_baseline (STMT *s, FP_LIST *fp_chan);
PRIVATE VOID sms_read_ltx_internal_use_only (STMT *s, E_TERM *e_chan);
PRIVATE VOID sms_read_ltx_internal_use_only_baseline (STMT *s, E_TERM *e_chan);
PRIVATE VOID sms_read_array (STMT *s, E_TERM *e_chan, TDEF arrayType);
    
/***************************************************************
 *  SMS syntax action packets:
 ***************************************************************/


/*-h- EXPORT VOID sms_prepare_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "prepare sms ..." statement.
**
**  SYNTAX:
** 
**      prepare sms |wexpr     | [ |source  | async ]
**                  |set_expr  | [ |measure |       ]
**                  |list_expr |                     
** 
** 
**      action packet: ( SMS_DIST_PREPARE )
**
**  Note: zero passed in for pmline in case where not specified in
**  syntax
** 
**  The prepare syntax is passed to the SMS_DIST driver, which then
**  tells the SMS's to prepare the pre-selected patterns (they don't
**  need the pm line stuff, though). The SMS_DIST's prepare request
**  also tells the SMS's to return the clocking situation information
**  for the selected patterns.
** 
**  The SMS_DIST reads all the clocking information for all the
**  channels from the SMS's, and makes the decisions about the clock
**  line/rate choices, faulting if unable to satify all the
**  requirements. It then sends another AP (action packet) to the
**  SMS's, telling it what the clock line settings are.
** 
**  The SMS's choose the necessary clock lines and set their dividers,
**  and then set up a return value for the SMS_DIST so it can
**  determine when all the SMS's are finished with this.
** 
**  Next, if the "on pm line" clause was used, SMS_DIST will preset
**  the proper action (trigger) in the distribution board hardware, to
**  be clocked in by the PM.
** 
**              
 *SYN:USR: prepare sms |<wexpr>   | [|source  async|]      
 *SYN:USR:             |<setexpr> |  |measure async|     
 *SYN:USR:             |<listexpr>|                          
 *SYN:USR:      
**              
*/
EXPORT VOID sms_prepare_stmts(STMT *s)
{
    FP_LIST *fp_device       = (FP_LIST *)NULL;
    FP_LIST *fp_chan         = (FP_LIST *)NULL;
    FP_LIST *fp_data         = (FP_LIST *)NULL;

    E_LIST  *async           = (E_LIST *)NULL;
    WORD    async_mode;

    LCOUNT  main_opcode      = SMS_DIST_PREPARE;

    /* Reroute this packet to the distribution driver */
    s->typ.write_ap.device  = TM_SMS_DIST;   
    fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_DIST_CH_WORD, SMS_DIST_CH_SET,
                                    SMS_DIST_CH_LIST, SMS_DIST_VD_LIST,
                                    SMS_DIST_CH_PIN, SMS_DIST_CH_PLIST, SMS_DIST_VD_PLIST);

    /* if end-of-line found, then run it synchronously */
    if ( found ( L_EOL ) )
    {
        async_mode = (WORD)SYNC_MODE;
    }
    else
    {
        async_mode = get_source_measure_only_mode ( "'source' or 'measure'" );
	need_id ( "async" );
	async_mode = ( async_mode == SOURCE_SIDE ) ? (WORD)SRC_ASYNC_MODE : (WORD)MSR_ASYNC_MODE;
    }
    async = fill_int_elist ( ST_WORD, async_mode );

    /* Now fill in the data function packet with the src_meas_mode value */
    fp_data   = fill_fp ( main_opcode, async );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_device, fp_chan, fp_data, fp_end);
    return;
}


/*-h- EXPORT VOID sms_begin_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "begin sms ..." statement.
**
**  SYNTAX:
** 
**      begin sms |wexpr     | module <str_expr>
**                |set_expr  |
**                |list_expr |
** 
**      action packet: ( SMS_BEGIN_MOD )
**              
 *SYN:USR: begin sms |<wexpr>   | module <strexpr>       
 *SYN:USR:           |<setexpr> | 
 *SYN:USR:           |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_begin_stmts(STMT *s)
    {
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    E_LIST  *module     = (E_LIST *) NULL;
    LCOUNT  main_opcode = SMS_BEGIN_MOD;
    E_LIST  *is_vd_data = (E_LIST *) NULL;

    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr (set_list_word_pin_typ, MAX_SMS_COUNT,
                                     SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                     SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
    
    need ( K_MODULE );

    /* Get the module name string, and put it into a function packet */
    module  = get_elist ( string_typ );

    /* Is this a VD string or a constant string? */
    if (module->expr->e_type != L_SCON)
        {
        module->flags = VD_DATA;
        is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* link the elists and build the function packet */
    is_vd_data->next = module;
    fp_data = fill_fp ( main_opcode, is_vd_data );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }

/*-h- EXPORT VOID sms_connect_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "connect sms ..." statement.
**
**  SYNTAX:
** 
**      connect sms clock line |1 | to |master clock source1 |
**                             |2 | to |master clock source2 |
**                                     |local sms clock      |
**                                     |pm line <wexpr>      |
**      
**      action packet: ( SMS_DIST_SET_CLK_LINE )
**
**  SYNTAX:
** 
**      connect sms |wexpr     | |source             |, ap relay /open /
**                  |set_expr  | |measure            |           /close/
**                  |list_expr | |source and measure |
** 
**      connect sms |wexpr     | reference to |hret |
**                  |set_expr  |              |dz   |
**                  |list_expr |          
**   
**      connect sms |<wexpr>   | |measure           | direct 
**                  |set_expr  | |source and measure|
**                  |list_expr |          
**
**      action packet: ( SMS_CONN_REL )
**   
**      connect sms <wexpr> |source  | to sync port <wexpr>
**                          |measure |
**
**      action packet: ( SMS_DIST_SYNC_PORT_CONN )
**
**              
 *SYN:USR: connect sms clock line |1| to |master clock source1|      
 *SYN:USR:                        |2|    |master clock source2|
 *SYN:USR:                               |local sms clock     |
 *SYN:USR:                               |pm line <wexpr>     |
 *SYN:USR:      
 *SYN:USR: connect sms |<wexpr>   | reference to |hret|
 *SYN:USR:             |<setexpr> |              |dz  |
 *SYN:USR:             |<listexpr>|           
 *SYN:USR:      
 *SYN:USR: connect sms |<wexpr>   | |measure           | to sync port <wexpr> 
 *SYN:USR:             |<setexpr> | |source            |
 *SYN:USR:             |<listexpr>| |source and measure|
 *SYN:USR: 
 *SYN:USR: connect sms |<wexpr>   | |measure           | to action line <wexpr> 
 *SYN:USR:             |<setexpr> | |source            |
 *SYN:USR:             |<listexpr>| |source and measure|
 *SYN:USR: 
 *SYN:USR: connect sms |<wexpr>   | |measure           | , ap relay |open  |  
 *SYN:USR:             |<setexpr> | |source            |            |closed|
 *SYN:USR:             |<listexpr>| |source and measure|
 *SYN:USR: 
 *SYN:USR: connect sms |<wexpr>   | |measure           | direct 
 *SYN:USR:             |<setexpr> | |source and measure|
 *SYN:USR:             |<listexpr>|
**              
*/
EXPORT VOID sms_connect_stmts(STMT *s)
{
  FP_LIST *fp_device = (FP_LIST *)NULL;
  FP_LIST *fp_chan   = (FP_LIST *)NULL;
  FP_LIST *fp_data   = (FP_LIST *)NULL;
  E_LIST  *src_meas  = (E_LIST *) NULL;
  E_LIST  *ref_conn  = (E_LIST *) NULL;
  E_LIST  *clk_line  = (E_LIST *) NULL;
  E_LIST  *clk_src   = (E_LIST *) NULL;
  E_LIST  *pm_line   = (E_LIST *) NULL;
  E_LIST  *conn      = (E_LIST *) NULL;
  E_LIST  *sync_port = (E_LIST *) NULL;
  WORD    src_meas_mode;
  WORD    ref_conn_mode;
  WORD    clk_line_mode;
  WORD    clk_src_mode;
  WORD    conn_mode;    
  LCOUNT  main_opcode;

  if ( found ( K_CLOCK ) )
  {
    /* Override the TM_SMS device since this goes to the distribution bd */
    s->typ.write_ap.device  = TM_SMS_DIST;   
    fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

    main_opcode = SMS_DIST_SET_CLK_LINE;

    /* Get the clock line */
    clk_line_mode = get_clock_line_mode ();
    clk_line  = fill_int_elist ( ST_WORD, clk_line_mode );
    
    need ( K_TO );

    /* Get the clock source */
    clk_src_mode = get_clock_source_mode ();
    clk_src   = fill_int_elist ( ST_WORD, clk_src_mode );

    /* If it is a pacemaker, get the pm line */
    if ( PACE_MAKER_CLOCK == clk_src_mode )
    {
      pm_line = get_elist ( word_typ );
      clk_src->next = pm_line;
    }

    /* Now fill in the data function packet with the mode values */
    clk_line->next = clk_src;
    fp_data   = fill_fp ( main_opcode, clk_line );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 3, fp_device, fp_data, fp_end);
  }
  else
  {
    /* Get the channels, giving opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
    
    if ( found_id ("ltx_internal_use_only") )
    {
      need ( K_MEASURE );
      need_id ( "bypass" );
      need ( K_TEST );
      main_opcode = SMS_CONN_REL;
      src_meas = fill_int_elist ( ST_WORD, MEASURE_SIDE );
      src_meas->next = fill_int_elist ( ST_WORD, SMS_LTX_BYPASS_CONN );
      fp_data = fill_fp ( main_opcode, src_meas );
      fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end );
    }
    else if ( found_id ("reference") )
    {
      need ( K_TO );
      ref_conn_mode = get_ref_connection_mode ();
      ref_conn      = fill_int_elist ( ST_WORD, ref_conn_mode );
      fp_data   = fill_fp ( SMS_REF_CONNECTION, ref_conn );
      fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    }
    else 
    {
      /* Get the "measure", "source", or "source and measure" value. */
      /* And fill in the data function packet with the src_meas_mode value */
      src_meas_mode = get_source_measure_mode ("'reference', 'source', 'measure' or 'source and measure'" );        
      src_meas      = fill_int_elist ( ST_WORD, src_meas_mode );
      
      if ( found ( K_TO ) )
      {
        /* to sync port */
        if ( found_id ( "sync" ) )
        {
          need_id ("port");

          /* Override the TM_SMS device since this goes to the distribution bd */
          s->typ.write_ap.device  = TM_SMS_DIST;   
          fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

          /** Override the fp_chan opcodes to SMS_DIST opcodes **/
          /** It now goes to SMS_DIST                          **/
          switch ( fp_chan->opcode )
          {
            case SMS_CH_WORD:
              fp_chan->opcode = SMS_DIST_CH_WORD;    break;
            case SMS_CH_SET:
              fp_chan->opcode = SMS_DIST_CH_SET;     break;
            case SMS_CH_LIST:
              fp_chan->opcode = SMS_DIST_CH_LIST;    break;
            case SMS_VD_LIST:
              fp_chan->opcode = SMS_DIST_VD_LIST;    break;
            case SMS_CH_PIN:
              fp_chan->opcode = SMS_DIST_CH_PIN;     break;
            case SMS_CH_PLIST:
              fp_chan->opcode = SMS_DIST_CH_PLIST;   break;
            case SMS_VD_PLIST:
              fp_chan->opcode = SMS_DIST_VD_PLIST;   break;
          }

          /** opcode for sms_dist driver to be worked on **/
          main_opcode = SMS_DIST_SYNC_PORT_CONN;
          
          /* get the sync port number */
          sync_port      = get_elist (word_typ);
          src_meas->next = sync_port;
          
          fp_data   = fill_fp ( main_opcode, src_meas );
          
          fill_ap_vd_wrt ( s, 4, fp_device, fp_chan, fp_data, fp_end);
        }
        else if ( found_id ( "action" ) )
        {
          need_id ( "line" );
          main_opcode = SMS_CONNECT_ACTION;
          
          /* get the sync port number */
          sync_port      = get_elist (word_typ);
          src_meas->next = sync_port;
          
          fp_data   = fill_fp ( main_opcode, src_meas );
          
          fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
        }
        else
        {
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'sync' or 'action'");   
        }
      }
      else
      {
        main_opcode = SMS_CONN_REL;
        if ( found_id ( "direct" ) )
        {
          if (src_meas_mode != SOURCE_SIDE)
            conn_mode = SMS_BYPASS_CONN;
          else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'to', ',' or EOL");   
        }
        else
          conn_mode  = get_ap_connection_mode ();

        /* Link the two data function packets */
        conn = fill_int_elist ( ST_WORD, conn_mode );
        src_meas->next = conn;
        fp_data = fill_fp ( main_opcode, src_meas );
        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
        fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
      }
    }
  }
  return;
}


/*-h- EXPORT VOID sms_disconnect_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "disconnect sms ..." statement.
**
**  SYNTAX:
** 
**      disconnect sms |wexpr     | |source             |
**                     |set_expr  | |measure            |
**                     |list_expr | |source and measure |
** 
** 
**      action packet: ( SMS_DISC_REL )
**
**
**
**      disconnect sms |wexpr     | |source  | from sync port
**                     |set_expr  | |measure |
**                     |list_expr |
**
**      action packet: ( SMS_DIST_SYNC_PORT_DISCONN )
**
**              
 *SYN:USR: disconnect sms |<wexpr>   | |source            | , ap relay |open  |       
 *SYN:USR:                |<setexpr> | |measure           |            |closed|
 *SYN:USR:                |<listexpr>| |source and measure|     
 *SYN:USR:      
 *SYN:USR: disconnect sms |wexpr     | |source             | from action line
 *SYN:USR:                |set_expr  | |measure            |
 *SYN:USR:                |list_expr | |source and measure |
 *SYN:USR:
**              
*/
EXPORT VOID sms_disconnect_stmts(STMT *s)
    {
    FP_LIST *fp_device   = (FP_LIST *)NULL;
    FP_LIST *fp_chan     = (FP_LIST *)NULL;
    FP_LIST *fp_data     = (FP_LIST *)NULL;
    E_LIST  *src_meas    = (E_LIST *) NULL;
    E_LIST  *ap_conn     = (E_LIST *) NULL;
    E_LIST  *action_line = (E_LIST *) NULL;
    WORD    src_meas_mode;
    WORD    ap_conn_mode;
    LCOUNT  main_opcode;
    
    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    /* Get the "measure", "source", or "source and measure" value. */
    /* Now fill in the data function packet with the src_meas_mode value */
    src_meas_mode = get_source_measure_mode ( "'source' or 'measure'" );
    src_meas  = fill_int_elist ( ST_WORD, src_meas_mode );

    if ( found_id ("from") )
      {
        /* from sync port */
        if ( found_id ( "sync" ) )
          {
            need_id ( "port" );
        
            /** Override the fp_chan opcodes to SMS_DIST opcodes **/
            /** It now goes to SMS_DIST                          **/
            switch ( fp_chan->opcode )
              {
              case SMS_CH_WORD:
                fp_chan->opcode = SMS_DIST_CH_WORD;
                break;
              case SMS_CH_SET:
                fp_chan->opcode = SMS_DIST_CH_SET;
                break;
              case SMS_CH_LIST:
                fp_chan->opcode = SMS_DIST_CH_LIST;
                break;
              case SMS_VD_LIST:
                fp_chan->opcode = SMS_DIST_VD_LIST;
                break;
              case SMS_CH_PIN:
                fp_chan->opcode = SMS_DIST_CH_PIN;
                break;
              case SMS_CH_PLIST:
                fp_chan->opcode = SMS_DIST_CH_PLIST;
                break;
              case SMS_VD_PLIST:
                fp_chan->opcode = SMS_DIST_VD_PLIST;
                break;
              }
            
            /** opcode for sms_dist driver to be worked on **/
            main_opcode = SMS_DIST_SYNC_PORT_DISCONN;
            
            /* Override the TM_SMS device since this goes to the distribution bd */
            s->typ.write_ap.device  = TM_SMS_DIST;   
            fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);
            
            fp_data   = fill_fp ( main_opcode, src_meas );
            /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
            fill_ap_vd_wrt ( s, 4, fp_device, fp_chan, fp_data, fp_end);
          }
        else if ( found_id ( "action" ) )
          {
            need_id ( "line" );

            main_opcode = SMS_DISCONNECT_ACTION;
            
            if ( found ( L_EOL ) )
              {
                /* disconnect from all action lines */
                action_line  = fill_int_elist ( ST_WORD, 0x00FF );
              }
            else
              {
                p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                          "end of line");

                /* this is not valid option - error **/
                /* get the action line to disconnect from */
                /* action_line    = get_elist (word_typ); */
              }

            src_meas->next = action_line;
            
            fp_data   = fill_fp ( main_opcode, src_meas );
        
            /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
            fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
            
          }
        else
          {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'sync' or 'action'");   
          }
      }
    else 
      {
        main_opcode = SMS_DISC_REL;

        /* Get the ap connection "open" or "close" */
        /* And fill in the data function packet with the ap_conn_mode value */
        ap_conn_mode  = get_ap_connection_mode ();        
        ap_conn       = fill_int_elist ( ST_WORD, ap_conn_mode );
        
        /* Link the two data function packets */
        src_meas->next = ap_conn;
        
        fp_data   = fill_fp ( main_opcode, src_meas );
        
        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
        fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
      }
        return;
    }


/*-h- EXPORT VOID sms_end_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "end sms ..." statement.
**
**  SYNTAX:
** 
**      end sms |wexpr     | module
**              |set_expr  |        
**              |list_expr |        
** 
**      action packet: ( SMS_END_MOD )
**              
 *SYN:USR: end sms |<wexpr>   | module         
 *SYN:USR:         |<setexpr> | 
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_end_stmts(STMT *s)
    {
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    LCOUNT  main_opcode = SMS_END_MOD;
    
    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    need ( K_MODULE );
    
    /* Now fill in the data function packet with the src_meas_mode value */
    fp_data   = fill_fp ( main_opcode, (E_LIST *) NULL );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }

    
/*-h- EXPORT VOID sms_execute_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "execute sms ..." statement.
**
**  SYNTAX:
** 
**      execute sms |wexpr     | |calc         | <str_expr>
**                  |set_expr  | |ltx_function |
**                  |list_expr |
** 
**      action packet: ( SMS_EXEC_FUNC )
**
**
**      execute sms action <word>
**      
**      action packet  ( SMS_DIST_EXECUTE_ACTION )
**
**              
 *SYN:USR: execute sms action <wexpr>      
 *SYN:USR:      
 *SYN:USR: execute sms |<wexpr>   | |calc        | <strexpr>
 *SYN:USR:             |<setexpr> | |ltx_function|
 *SYN:USR:             |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_execute_stmts(STMT *s)
    {
    FP_LIST *fp_device = (FP_LIST *)NULL;
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    E_LIST  *calc_func  = (E_LIST *) NULL;
    E_LIST  *code_str   = (E_LIST *) NULL;
    E_LIST  *action_num = (E_LIST *) NULL;
    WORD    calc_func_mode;
    LCOUNT  main_opcode = SMS_EXEC_FUNC;
    E_LIST  *is_vd_data = (E_LIST *) NULL;


    if ( found_id ( "action" ) )
    {
	s->typ.write_ap.device  = TM_SMS_DIST;   
	fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

	action_num = get_elist ( word_typ );

        fp_data = fill_fp ( SMS_DIST_EXECUTE_ACTION, action_num );
        
        fill_ap_vd_wrt ( s, 3, fp_device, fp_data, fp_end );

        return;
        }

    else 

    {
      /* Get the channels, giving different opcodes to word, set, list, or variable list */
      fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
				      SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
				      SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

      /* Get the calc or ltx_function value and build the e_list */
      calc_func_mode = get_calc_func_mode ();

      calc_func  = fill_int_elist ( ST_WORD, calc_func_mode );

      /* Get the string that follows */
      code_str = get_elist ( string_typ );
      if (code_str->expr->e_type != L_SCON)
	{
	  code_str->flags = VD_DATA;
	  is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
	}
      else
	{
	  is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
	}
      
      /* Add code_str to calc_func so they can reside in a single function packet */
      calc_func->next = is_vd_data;
      is_vd_data->next = code_str;
      
      fp_data   = fill_fp ( main_opcode, calc_func );
      
      /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
      fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
      return;
    }
    
    }


/*-h- EXPORT VOID sms_init_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "initialize sms ..." statement.
**
**  SYNTAX:
** 
**      initialize sms |wexpr     | hardware [and memory]
**                     |set_expr  |
**                     |list_expr |
** 
** 
**      action packet: ( SMS_CAD_INIT )
**              
 *SYN:USR: initialize sms |<wexpr>   | hardware [and memory]     
 *SYN:USR:                |<setexpr> | 
 *SYN:USR:                |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_init_stmts(STMT *s)
    {
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    E_LIST  *init_hdw   = (E_LIST *) NULL;
    WORD    init_hdw_mode;
    
    LCOUNT  main_opcode = SMS_CAD_INIT;
    
    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    need_id ( "hardware" );

    /* Get the "and memory" function if necessary */
    if ( found ( K_AND ) )
        {
        need_id ( "memory" );
        init_hdw_mode = HARDWARE_AND_MEMORY;
        }
    else
        {
        init_hdw_mode = HARDWARE_ONLY;
        }
    
    /* Now fill in the data function packet with the initialization mode value */
    init_hdw  = fill_int_elist ( ST_WORD, init_hdw_mode );
    fp_data   = fill_fp ( main_opcode, init_hdw );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_load_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "load sms ..." statement.
**
**  SYNTAX:
** 
**      load sms state <wexpr> on chan |wexpr     |
**                                     |set_expr  |
**                                     |list_expr |
** 
**      action packet: ( SMS_LOAD_ST )
**      action packet: ( SMS_DIST_LOAD_ST )
**
**  SYNTAX:
** 
**      load sms |wexpr     | module <filename_expr>
**               |set_expr  |
**               |list_expr |
** 
** 
**      action packet: ( SMS_LOAD_PAT )
**
**  SYNTAX:
** 
**      load sms |wexpr     | with nominal cal factors
**               |set_expr  |
**               |list_expr |
**
**      load sms |wexpr     | with cal factors
**               |set_expr  |
**               |list_expr |
** 
** 
**      action packet: ( SMS_LOAD_CAL_FACTORS )
**
**
**  This syntax causes the tester to call a TCIF command to ship the contents of
**  the specified file to the TM.
**              
 *SYN:USR: load sms state <wexpr> on chan |<wexpr>   |        
 *SYN:USR:                                |<setexpr> | 
 *SYN:USR:                                |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: load sms |<wexpr>   | module <strexpr>      -- <strexpr> was <filename>     
 *SYN:USR:          |<setexpr> | 
 *SYN:USR:          |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: load sms |<wexpr>   | with [nominal] cal factors  
 *SYN:USR:          |<setexpr> | 
 *SYN:USR:          |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_load_stmts(STMT *s)
    {
    ARG_LIST *arg_list              = (ARG_LIST *) NULL;
    ARG_LIST *alptr                 = (ARG_LIST *) NULL;
    FP_LIST  *fp_chan_begin         = (FP_LIST *)  NULL;
    FP_LIST  *fp_file_begin         = (FP_LIST *)  NULL;
    FP_LIST  *fp_chan_end           = (FP_LIST *)  NULL;
    FP_LIST  *fp_end_op             = (FP_LIST *)  NULL;
    FP_LIST  *fp_device             = (FP_LIST *)  NULL;
    FP_LIST  *fp_dist_chan          = (FP_LIST *)  NULL;
    FP_LIST  *fp_dist_data          = (FP_LIST *)  NULL;
    FP_LIST  *fp_chan               = (FP_LIST *)  NULL;
    FP_LIST  *fp_data               = (FP_LIST *)  NULL;
    E_LIST   *sms_state             = (E_LIST *)   NULL;
    E_LIST   *dist_state            = (E_LIST *)   NULL;
    E_LIST   *el_chan               = (E_LIST *)   NULL;
    E_LIST   *el_end_chan           = (E_LIST *)   NULL;
    E_LIST   *el_file_name          = (E_LIST *)   NULL;
    E_TERM   *state                 = (E_TERM *)   NULL;
    E_TERM   *e_chan                = (E_TERM *)   NULL;
    E_TERM   *file_name             = (E_TERM *)   NULL;
    FP_LIST  *file_fptr             = (FP_LIST *)  NULL;
    E_LIST   *is_vd_data            = (E_LIST *)   NULL;

    WORD     cal_factors            = CAL_FACTORS;
    E_LIST   *el_cal_factors        = (E_LIST *)   NULL;

    E_TERM   *chan;
    
    E_LIST   *dist_chan             = (E_LIST *)   NULL;;
    E_LIST   *sms_chan              = (E_LIST *)   NULL;;
    
    if ( found_id ("state") )
        {
        /* Create and set up a statement for the distribution driver */
        s->cont = new_stmt();
        s->cont->typ.write_ap.device  = TM_SMS_DIST;   
        fp_device                     = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

        /* Get the state number */
        state        = get_expr ( word_typ, DEFAULT_TC );
        dist_state   = fill_eterm_elist ( state );
        sms_state    = fill_eterm_elist ( state );
        fp_dist_data = fill_fp ( SMS_DIST_LOAD_ST, dist_state );
        fp_data      = fill_fp ( SMS_LOAD_ST, sms_state );
            
        /* Now get the channels of sms.   */
        need_id ( "on" );
        if (found_id("chan"))
        {
	  chan = get_expr ( set_list_word_pin_typ, DEFAULT_TC);

	  dist_chan    = fill_eterm_elist (chan);
	  fp_dist_chan = tsc_make_ch_pin_expr ( dist_chan, MAX_SMS_COUNT,
						SMS_DIST_CH_WORD, SMS_DIST_CH_SET, SMS_DIST_CH_LIST, SMS_DIST_VD_LIST,
						0, 0, 0);
	  
	  sms_chan     = fill_eterm_elist (chan);
	  fp_chan      = tsc_make_ch_pin_expr ( sms_chan, MAX_SMS_COUNT,
						SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
						0, 0, 0);
        }
	else if (found_id("pin"))
	{
	    chan = get_expr ( set_list_word_pin_typ, DEFAULT_TC);
	    
	    dist_chan    = fill_eterm_elist (chan);
	    fp_dist_chan = tsc_make_ch_pin_expr ( dist_chan, MAX_SMS_COUNT,
						  0, 0, 0, 0,
						  SMS_DIST_CH_PIN, SMS_DIST_CH_PLIST, SMS_DIST_VD_PLIST);
	    
	    sms_chan     = fill_eterm_elist (chan);
	    fp_chan      = tsc_make_ch_pin_expr ( sms_chan, MAX_SMS_COUNT,
						  0, 0, 0, 0, 
						  SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
        }
        else
            {
            p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'chan' or 'pin'");
            }

        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
        fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);      /* sms bound */

        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
        fill_ap_vd_wrt    ( s->cont, 4, fp_device, fp_dist_chan, fp_dist_data, fp_end); /* sms dist bound */
        }


    else  /* load sms <wexpr> .... */
        {
        /* Now get the channels of sms */
        e_chan  = get_expr(set_list_word_pin_typ, DEFAULT_TC);

        if ( found( K_MODULE ) )    /** it is 'load sms [] module <filename>' **/
	  {

	    /* Get the file name */
	    file_name    = get_expr(string_typ, DEFAULT_TC);
        
	    /* Push the TMID on the TC stack */
	    alptr = arg_list = fill_expr_arg(tsc_fill_int_expr (ST_WORD, TM_SMS));

	    /* Push the channel data on the TC stack */
	    alptr = alptr->next = fill_expr_arg(e_chan);

	    /* Push the channel data type on the TC stack */
	    alptr = alptr->next =
	      fill_expr_arg (
                tsc_fill_int_expr (
                    ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ) ) );

	    /*
	    ** Push the max TM count on the TC stack (so we know max list size to alloc in TC)
	    ** If we didn't want to use channels, we would skip
	    ** the above chan stuff and put a 0 here.
	    */
	    alptr = alptr->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, MAX_SMS_COUNT));

	    /* Push the 'end sms file' opcode on the TC stack */
	    alptr = alptr->next =
	      fill_expr_arg (tsc_fill_int_expr (ST_WORD, SMS_END_FILE));

	    /* Push the 'load sms file' opcode on the TC stack */
	    alptr = alptr->next =
	      fill_expr_arg (tsc_fill_int_expr (ST_WORD, SMS_LOAD_FILE));

	    /* Push the 'begin sms file' opcode on the TC stack */
	    alptr = alptr->next =
	      fill_expr_arg (tsc_fill_int_expr (ST_WORD, SMS_BEGIN_FILE));

	    /* Push the filename to load on the TC stack */
	    alptr = alptr->next = fill_expr_arg (file_name);

	    /* Ship it! */
	    s->s_type = PROC_CALL;
	    fill_proc_call (s, F_SEND_TM_FILE, no_typ, arg_list);
	  }
	else if ( found_id ("with") )      /* 'load sms[] with ...' */
	  {
	    if ( found_id ("nominal") )    /* 'load sms[] with nominal cal factors' */
	      {
		need_id ("cal");
		need_id ("factors");
		cal_factors = NOMINAL_FACTORS;
	      }
	    else if ( found_id ("cal") )   /* 'load sms[] with cal factors' */
	      {
		need_id ("factors");
		cal_factors = CAL_FACTORS;
	      }
	    else
	      {
		p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'nominal' or 'cal'");
	      }

	    /** now pack to data to be sent **/
	    el_cal_factors = fill_int_elist (ST_WORD, cal_factors);
	    fp_data        = fill_fp ( SMS_LOAD_CAL_FACTORS, el_cal_factors);

	    /** ship it **/
	    fill_ap_vd_wrt ( s, 4,fp_dev, fp_chan, fp_data, fp_end);
	  }
	else
	  {
	    p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'module' or 'with'");
	  }

        }
    
    return;
    }


/*-h- EXPORT VOID sms_set_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "set sms ..." statement.
**
**  SYNTAX:
** 
**      set sms local clock to <dexpr>
** 
**      action packet: ( SMS_DIST_SET_LCL_CLK )
**
**  SYNTAX:
** 
**       set sms debug flag to <wexpr>
**
**       action packet: ( TM_SET_DEBUG_FLAG )
**
**  SYNTAX:
** 
**
**      set sms |wexpr     | variable <str_expr> to |fexpr  |
**              |set_expr  |                        |farray |
**              |list_expr |                        |wexpr  |
**                                                  |warray |
**                                                  |dexpr  |
**                                                  |darray |
**                                                  |lexpr  |  
**                                                  |larray |
**
** 
**      action packet: ( SMS_SET_VAR )
**
**  SYNTAX:
** 
**      set sms |wexpr     | to force |voltage <fexpr> |
**              |set_expr  |          |pattern         |
**              |list_expr |
** 
**      action packet: ( SMS_SET_FRC_VOLT )
**      action packet: ( SMS_SET_FRC_PAT )
** 
**  SYNTAX:
** 
**      set sms |wexpr     | |source  | common mode to <fexpr>
**              |set_expr  | |measure |                <farray>
**              |list_expr |
** 
**      action packet: ( SMS_COMM_MODE )
**
**  SYNTAX:
** 
**      set sms |wexpr     | source attenuator to <fexpr>  [|dB      |]
**              |set_expr  |                      <farray>  |percent |
**              |list_expr |
** 
**      action packet: ( SMS_SET_ATTEN )
** 
**  SYNTAX:
** 
**      set sms [|wexpr     |] ltx_internal_use_only [delay <fexpr>] |w_adr | <lexpr> to |<wexpr> |
**               |set_expr  |                                        |l_adr |            |<lexpr> |
**               |list_expr |                                        |f_adr |            |<fexpr> |
**                                                                   |d_adr |            |<dexpr> |
**                                                                                       |<warray>|
**                                                                                       |<larray>|
**                                                                                       |<farray>|
**                                                                                       |<darray>|
**
**      action packet:   SMS_SET_REG or SMS_SET_LTX_INTERN
**
**  SYNTAX:
** 
**      set sms |wexpr    | pattern <string> <VarName> <Mod> to |<fexpr>|
**              |set_expr |            
**              |list_expr|            
**
**      action packet:   SMS_SET_PATTERN_VD
**
**  SYNTAX:
** 
**      set sms |wexpr     | | source  | flag
**              |set_expr  | | measure |
**              |list_expr |
** 
**      action packet: ( SMS_SET_FLAG )
**
**  SYNTAX:
** 
**      set sms |wexpr     | immediate jump to <label>
**              |set_expr  |
**              |list_expr |
** 
**      action packet: ( SMS_JUMP_IMM )
**
**  SYNTAX:
** 
**      set sms calc[ulation] sampling period to <fexpr>
** 
**      action packet: SMS_SET_CALC_PERIOD
**
**              
 *SYN:USR: set sms local clock to <dexpr>      
 *SYN:USR:      
 *SYN:USR: set sms debug flag to <wexpr>     
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | test register to <lexpr>       
 *SYN:USR:         |<setexpr> |                                
 *SYN:USR:         |<listexpr>|                                
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | pattern <strvar> <strexpr> [tone <wexpr>] to <fexpr> 
 *SYN:USR:         |<setexpr> |                                                               
 *SYN:USR:         |<listexpr>|                                                         
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | action addr[ess] to <strexpr> on action <wexpr>          
 *SYN:USR:         |<setexpr> | 
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | variable <strexpr> to |<fexpr>|      
 *SYN:USR:         |<setexpr> |                       |<farray>|
 *SYN:USR:         |<listexpr>|                       |<wexpr>|
 *SYN:USR:                                            |<warray>|
 *SYN:USR:                                            |<dexpr>|
 *SYN:USR:                                            |<darray>|
 *SYN:USR:                                            |<lexpr>|
 *SYN:USR:                                            |<larray>|
 *SYN:USR:                                            
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | flag      
 *SYN:USR:         |<setexpr> | 
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | immediate jump to <strexpr>      
 *SYN:USR:         |<setexpr> | 
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | dac mode to |single with deglitcher|     
 *SYN:USR:         |<setexpr> |             |single                |
 *SYN:USR:         |<listexpr>|             |dual                  |
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | to force |voltage <fexpr>|      
 *SYN:USR:         |<setexpr> |          |pattern        |
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: set sms |<wexpr>   | |source | |flag <wexpr>                              |
 *SYN:USR:         |<setexpr> | |measure| |common mode to <fexpr>                    |
 *SYN:USR:         |<listexpr>|           |attenuator to <fexpr> calc         <wexpr>|
 *SYN:USR:                                |attenuator to <fexpr> ltx_function <wexpr>|
 *SYN:USR:      
 *SYN:LTX: set sms |<wexpr>   | ltx_internal_use_only [delay <fexpr>] |w_adr <lexpr> to <wexpr> |      
 *SYN:LTX:         |<setexpr> |                                       |l_adr <lexpr> to <lexpr> |     
 *SYN:LTX:         |<listexpr>|                                       |f_adr <lexpr> to <fexpr> |     
 *SYN:LTX:                                                            |d_adr <lexpr> to <dexpr> |     
 *SYN:LTX:                                                              
 *SYN:LTX: set sms ltx_internal_use_only |w_adr <lexpr> to <wexpr> |   
 *SYN:LTX:                               |l_adr <lexpr> to <lexpr> |   
 *SYN:LTX:                               |f_adr <lexpr> to <fexpr> |   
 *SYN:LTX:                               |d_adr <lexpr> to <dexpr> |       
 *SYN:LTX:
 *SYN:LTX: set sms [|wexpr     |] ltx_internal_use_only baseline to |<wexpr> |
 *SYN:LTX:          |set_expr  |                                    |<warray> |
 *SYN:LTX:          |list_expr |
 *SYN:LTX:
**              
*/
EXPORT VOID sms_set_stmts(STMT *s)
    {
    FP_LIST *fp_device        = (FP_LIST *)NULL;
    FP_LIST *fp_dist_data     = (FP_LIST *)NULL;
    FP_LIST *fp_chan          = (FP_LIST *)NULL;
    FP_LIST *fp_data          = (FP_LIST *)NULL;
    FP_LIST *fp_data_1        = (FP_LIST *)NULL;
    E_LIST  *loc_clk_rate     = (E_LIST *) NULL;
    E_LIST  *var_string       = (E_LIST *) NULL;
    E_LIST  *var_elist        = (E_LIST *) NULL;
    E_LIST  *var_dim          = (E_LIST *) NULL;
    E_LIST  *volt_fexpr       = (E_LIST *) NULL;
    E_LIST  *com_mode_fexpr   = (E_LIST *) NULL;
    E_LIST  *atten_fexpr      = (E_LIST *) NULL;
    E_LIST  *atten_units_expr = (E_LIST *) NULL;
    E_LIST  *src_meas         = (E_LIST *) NULL;
    E_LIST  *hr_dac           = (E_LIST *) NULL;
    E_LIST  *label            = (E_LIST *) NULL;
    E_LIST  *pattern_label_str= (E_LIST *) NULL;
    E_LIST  *action_number    = (E_LIST *) NULL;
    E_LIST  *flag_on_off      = (E_LIST *) NULL;
    E_TERM  *register_expr    = (E_TERM *) NULL;
    WORD    src_meas_mode;
    WORD    hr_dac_mode;
    WORD    atten_units;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;
    E_LIST  *is_vd_array      = (E_LIST *) NULL;
    E_LIST  *multisite_flag   = (E_LIST *) NULL;
    DIM_LIST *dim_list_ptr    = NULL;
    WORD    nr_dims           = 0;
    E_TERM  *expr_ptr         = NULL;
    LVAL    *lval_ptr         = NULL;
    ARG_LIST *arg_list        = NULL;
    BOOL    read_flag         = FALSE;
    BOOL    ap_sent           = FALSE;
    BOOL    conformant;
    LCOUNT  main_opcode       = SMS_SET_VAR;
    E_LIST  *what_data_type   = (E_LIST *) NULL;
    E_LIST  *data_type_flag   = (E_LIST *) NULL;
    LWORD     multisite       = FALSE;

    if ( found ( K_LOCAL ) )
        {
        need ( K_CLOCK );
        need ( K_TO );

        /* Get the local clock rate and pack it */
        loc_clk_rate = get_elist ( double_typ );
        fp_data  = fill_fp ( SMS_DIST_SET_LCL_CLK, loc_clk_rate );

        /* This goes to the distribution board */
        s->typ.write_ap.device  = TM_SMS_DIST;   
        fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
        fill_ap_vd_wrt ( s, 3, fp_device, fp_data, fp_end);
        }
    else if ( tsc_form_set_debug_flag(s) )
        {
	   return;
        }
    else if ( found_id ("ltx_internal_use_only") )
        {
	  /* It is the 'set sms ltx_internal_use_only <adr_type> <lexpr> to <expr>' syntax */
	  sms_set_ltx_internal_use_only (s, (FP_LIST *) NULL);
        }
    else
        {
        /* Get channel numbers for all */
        fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                        SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                        SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

        if (found_id ("ltx_internal_use_only"))
          {
            if (found_id ("baseline"))
              {
                sms_set_ltx_internal_use_only_baseline (s, fp_chan);
              }
            else
              {
                sms_set_ltx_internal_use_only (s, fp_chan);
              }
            return;
          }

        if ( found(K_TEST))
	  {
	    /* "set .... test register"*/
	    sms_set_test_register(s, fp_chan );
	    return ;
	  }   

	if ( found(K_PATTERN))
	  {
	    /* "set .... test register"*/
	    get_sms_set_pattern(s, fp_chan );
	    return ;
	  } 
        else if ( found_id ("action") )
          {
            /** set sms [ch] action addr[ess] to <sms_pattern_label_string> on action <action_word> **/
            if ( found_id ("address") || found_id ("addr") )
              {
                need ( K_TO );
                
                /** Get the sms_pattern_label_string, and put it into a functions packet */
                pattern_label_str = get_elist ( string_typ );
                
                /* Is this a VD string or a constant string? */
                if (pattern_label_str->expr->e_type != L_SCON)
                  {
                    pattern_label_str->flags = VD_DATA;
                    is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
                  }
                else
                  {
                    is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                  }
                
                is_vd_data->next = pattern_label_str;
                
                need_id ( "on" );
                need_id ( "action" );
                
                action_number = get_elist ( word_typ );
                
                pattern_label_str->next  = action_number;
                
                fp_data = fill_fp ( SMS_SET_ACTION, is_vd_data );
                
                /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
                fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
                
                ap_sent = TRUE;
              }
            else if (found_id ("flag"))
              {
                if (found_id ("on"))
                  flag_on_off = fill_int_elist ( ST_WORD, TRUE);
                else if (found_id ("off"))
                  flag_on_off = fill_int_elist ( ST_WORD, FALSE);
                else
                  p_error (MISSING_TOK, cur_lex_txt (get_tok ()),"'on' or 'off'");   
                
                need_id ( "on" );
                need_id ( "action" );
                action_number = get_elist ( word_typ );
                
                flag_on_off->next = action_number;
                
                fp_data = fill_fp ( SMS_SET_FLAG1_ON_ACTION, flag_on_off );
              }
            else
              {
                p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),"'address', 'addr' or 'flag'");   
              }
          } 
        else if ( found_id ("variable") )
            {
            read_flag = TRUE;
            /* Get the string, and the array or single <float, int or double> */
            var_string = get_elist ( string_typ );

            if (var_string->expr->e_type != L_SCON)
                {
                var_string->flags = VD_DATA;
                is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
                }
            else
                {
                is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                }
              
            need ( K_TO );  
            var_elist  = get_elist_flg (all_num_array_typ,SCALAR); 
              
           /* Force one_type if # is expressed */ 
            var_elist->expr->typ.base_typ= one_type (var_elist->expr->typ.base_typ);

	     /* check if the input array is multisite */
	    if (var_elist->expr->typ.base_typ & ST_MULTISITE)
		{  
		multisite = TRUE;
		var_elist->expr->typ.base_typ &= ~ST_MULTISITE;
		}

            switch ( var_elist->expr->typ.base_typ)
                {
                case  ST_INTEGER :
                    what_data_type = fill_int_elist ( ST_WORD, DV_INTEG_VAR ); 
                    break;
                case  ST_LWORD :
                     what_data_type = fill_int_elist ( ST_WORD, DV_INTEG_VAR ); 
                     break;
                case  ST_FLOAT:
                     what_data_type = fill_int_elist ( ST_WORD, DV_FLOAT_VAR ); 
                     break;
                case  ST_DOUBLE:
                     what_data_type = fill_int_elist ( ST_WORD, DV_DOUBLE_VAR ); 
                     break;
                default:
                    what_data_type = fill_int_elist ( ST_WORD, DV_FLOAT_VAR );
                    break;
                } 

            /* If there are dimensions - this is an array */
            if ((dim_list_ptr = var_elist->expr->typ.dim))
                {
                /* try to find LVAL for this expression */
                lval_ptr = find_arr_lval( var_elist->expr );
                
                /* find number of dims and determine if it is a conformant */
                conformant = FALSE;
                nr_dims=0;
                for( ;; )
                    {
                    ++nr_dims;
                    /* hi field set to 0 or less - conformant */
                    if( dim_list_ptr->hi <= ANY_HI )
                        conformant = TRUE;
		    /* break the loop if this is the last dimension */
                    if( !dim_list_ptr->next ) break;

                    /* proceed to the next dimension */
                    dim_list_ptr = dim_list_ptr->next;                    
                    }
                
                if( nr_dims > 1 && !multisite )
                    {
                    p_error(GENERIC, "Only a one-dimensional or multisite array allowed here");
                    }
  
                if( conformant )
                    {                    
                    if( ! lval_ptr )
                        {
                        /* we are unable to determine the size of the conformant array which doesn't have LVAL */
                        /* example - an array returned by a function call - e.g. fft( arr ) */
                        p_error( GENERIC, "The size of the Cadence array cannot be determined");
                        }
                    
                    /* check if size expresion exists */
                    if( ! lval_ptr->size )
                        {
                        /* if not get the dimension */
                        var_dim = fill_eterm_elist(
                                     fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                                     (CAST_OK E_TERM *)lval_ptr,
                                                      fill_int_expr( ST_INTEGER, 1)));
                        }
                    else
                        {
                        /* if exists the right subtree contains the number of elements */
                        var_dim = fill_eterm_elist( lval_ptr->size->right );
                        }
                    }
                else
                    {
                    /* regular array - get the dimension directly from DIM_LIST */
                        var_dim = fill_int_elist (ST_LWORD, dim_list_ptr->hi);
                    }
                
                var_elist->flags  = VD_DATA; /* var_elist is a float array */
                is_vd_array       = fill_int_elist ( ST_WORD, IS_VD_DATA );
                }
             else
                {
                /* Scalar dimension is 1 */
                var_dim         = fill_int_elist (ST_LWORD, 1 );
                is_vd_array     = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                }

            is_vd_data->next     = var_string;
            data_type_flag       = fill_int_elist  (ST_LWORD, LWORD (DATA_TYPE_FLAG));
            var_string->next     = data_type_flag; 
            data_type_flag->next = what_data_type;     
            what_data_type->next = is_vd_array;
            is_vd_array->next    = var_dim;
            var_dim->next        = var_elist; 
	    multisite_flag       = fill_int_elist (ST_LWORD, multisite);
	    if(!multisite)
		fp_data  = fill_fp ( main_opcode, is_vd_data );            
            }
        else if ( found_id ("flag") )
		    {
		    src_meas_mode = SOURCE_AND_MEASURE;
            src_meas = fill_int_elist ( ST_WORD, src_meas_mode );
		    fp_data = fill_fp ( SMS_SET_FLAG, src_meas );
		    }
        else if ( found_id ("immediate") )
			{
			need_id ( "jump" );
			need ( K_TO );

			/* Get the label string, and put it into a function packet */
			label  = get_elist ( string_typ );

			/* Is this a VD string or a constant string? */
			if (label->expr->e_type != L_SCON)
				{
				label->flags = VD_DATA;
				is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
				}
			else
				{
				is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
				}

			/* link the elists and build the function packet */
			is_vd_data->next = label;
			fp_data = fill_fp ( SMS_JUMP_IMM, is_vd_data );
			}
        else if ( found_id ("dac") )
            {
		need ( K_MODE );
		need ( K_TO );
	    
		hr_dac_mode = get_hr_src_dac_mode();
		hr_dac = fill_int_elist ( ST_WORD, hr_dac_mode );
            
		fp_data = fill_fp ( SMS_DAC_MODE, hr_dac );
            }
        else if ( found ( K_TO ) )
            {
            need_id ( "force" );
            if ( found_id ("voltage") )
                {
                  volt_fexpr = get_elist ( float_typ );
		  fp_data = fill_fp ( SMS_SET_FRC_VOLT, volt_fexpr );
                }
            else
                {
                  need ( K_PATTERN );
                  fp_data = fill_fp ( SMS_SET_FRC_PAT, (E_LIST *) NULL );
                }
            }
        else
            {
            /* These two pieces of syntax both have "source" as a possibility */
            src_meas_mode = get_source_measure_only_mode( "'variable', 'force', 'source' or 'measure'" );
            
            if ( found_id ("flag") )
                {
		    src_meas = fill_int_elist ( ST_WORD, src_meas_mode );
		    fp_data = fill_fp ( SMS_SET_FLAG, src_meas );
		}
            else if ( found_id ("common") )
                {
                    src_meas = fill_int_elist ( ST_WORD, src_meas_mode );
		    need ( K_MODE );
		    need ( K_TO );
		    com_mode_fexpr = get_elist_flg ( flt_array_typ, SCALAR ); /* new code to handle multisite */
               
                    /* if multisite */
                    if(com_mode_fexpr->expr->typ.dim)
                        {
			if (!is_multisite_type(com_mode_fexpr->expr->typ.base_typ))
			    {
			    p_error(GENERIC, "Only scalars and multisite scalars are allowed here");
			    }
                        var_dim                = fill_int_elist(ST_LWORD,com_mode_fexpr->expr->typ.dim->hi);
                        com_mode_fexpr->flags  = VD_DATA;                     /* var_elist is a float array  */
                        is_vd_array            = fill_int_elist ( ST_WORD, IS_VD_DATA );

                        }
                    /* single float value */
                    else
                        {
                        var_dim     = fill_int_elist (ST_LWORD, 1);
                        is_vd_array = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                        }
	      
                    is_vd_array->next    = var_dim;
                    var_dim->next        = com_mode_fexpr;
                    com_mode_fexpr->next = src_meas;
              
                    fp_data = fill_fp ( SMS_COMM_MODE, is_vd_array );
                }
            else if ( (SOURCE_SIDE == src_meas_mode) && found_id ("attenuator") )
                {
		    need ( K_TO );
                    atten_fexpr = get_elist_flg(flt_array_typ, SCALAR); /* new code to handle multisite */

                    /* if multisite */
                    if(atten_fexpr->expr->typ.dim)
                        {
			if (!is_multisite_type(atten_fexpr->expr->typ.base_typ))
			    {
			    p_error(GENERIC, "Only scalars and multisite scalars are allowed here");
			    }
                        var_dim             = fill_int_elist(ST_LWORD,atten_fexpr->expr->typ.dim->hi);
                        atten_fexpr->flags  = VD_DATA; /* var_elist is a float array */
                        is_vd_array         = fill_int_elist ( ST_WORD, IS_VD_DATA );

                        }
                    /* single float value */
                    else
                        {
                        var_dim     = fill_int_elist (ST_LWORD, 1);
                        is_vd_array = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                        }
		    atten_units = get_atten_units_mode();
		    atten_units_expr = fill_int_elist ( ST_WORD, atten_units );
		    atten_units_expr->next = is_vd_array;
                    is_vd_array->next = var_dim;
                    var_dim->next = atten_fexpr;
                    fp_data = fill_fp ( SMS_SET_ATTEN, atten_units_expr);
                }
            else
                {
                  /* NULL string message included to correct SIGSEGV at LED */        
		    p_error ( (LCOUNT)BAD_OPTION, cur_lex_txt (get_tok ()), "" );
                }
            }

        /* read 0 bytes from TM (synchronization) */
        if( read_flag )
            {
	    if(multisite)
		{
		/* push the var/array on the stack */
		arg_list = fill_expr_arg(var_elist->expr);
		/* push var/array type on stack */
		arg_list->next = fill_expr_arg(what_data_type->expr);
		/* push var/array type flag on stack */
		arg_list->next->next = fill_expr_arg(data_type_flag->expr);
		/* push the variable's name on the stack */
		arg_list->next->next->next = fill_expr_arg(var_string->expr);
		/* push the multisite flag on stack */
		arg_list->next->next->next->next = fill_expr_arg(multisite_flag->expr);
		/* get channel expression */
		expr_ptr = fp_chan->elist->expr;
		/* push channel set on the TC stack */
		arg_list->next->next->next->next->next = fill_expr_arg( expr_ptr );

		/* push the channel data type on the TC stack */
		arg_list->next->next->next->next->next->next =
		    fill_expr_arg(
			tsc_fill_int_expr( ST_WORD,
					   (LCOUNT) get_typ_const ( expr_ptr->typ.base_typ)) );

		s->s_type = PROC_CALL;
		/* engage ! */
		fill_proc_call( s, F_WAIT_SMS_AP_DONE, no_typ, arg_list );
		}
	    else
		{  
		/* push the multisite flag on stack */
		arg_list = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, multisite));
		/* get channel expression */
		expr_ptr = fp_chan->elist->expr;

		/* push channel set on the TC stack */
		arg_list->next = fill_expr_arg( expr_ptr );

		/* push the channel data type o the TC stack */
		arg_list->next->next =
		    fill_expr_arg(
			tsc_fill_int_expr( ST_WORD,
					   (LCOUNT) get_typ_const ( expr_ptr->typ.base_typ)) );
                                                               
		/* set up a statement */
		s->cont = new_stmt();
		s->cont->s_type = PROC_CALL;
		/* engage ! */
		fill_proc_call( s->cont, F_WAIT_SMS_AP_DONE, no_typ, arg_list );
		}
            }


        /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
	if ( !ap_sent && !multisite )
	  {
	    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
	  }
        }
    }


/*-h- EXPORT VOID sms_clear_stmts (STMT *s) 
 * 
 *       *s - the statement that is parsed
 * 
 *  Parses a "clear sms ..." statement.
 *
 *  SYNTAX:
 * 
 *      clear sms |wexpr     | | source  | flag
 *                |set_expr  | | measure |
 *                |list_expr |        
 * 
 *      action packet: ( SMS_CLR_FLAG )
**              
 *SYN:USR: clear sms |<wexpr>   | |measure| flag      
 *SYN:USR:           |<setexpr> | |source |
 *SYN:USR:           |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_clear_stmts     (STMT *s)
    {
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    E_LIST  *src_meas   = (E_LIST *) NULL;
    WORD    src_meas_mode;
    
    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_expr (set_list_word_typ, MAX_SMS_COUNT,
                                 SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST);

    if ( found ( K_MEASURE ) )
        {
        src_meas_mode = MEASURE_SIDE;
        }
    else if ( found_id ( "source" ) )
        {
        src_meas_mode = SOURCE_SIDE;
        }
	else
		{
		src_meas_mode = SOURCE_AND_MEASURE;
		}

    need_id ("flag");
    
	/* Now fill in the data function packet with data */
	src_meas = fill_int_elist ( ST_WORD, src_meas_mode );
	fp_data  = fill_fp ( SMS_CLR_FLAG, src_meas );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);

    return;
    }

    
/*-h- EXPORT VOID sms_dist_set_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "set sms ..." statement.
**
**  SYNTAX:
** 
**      set sms_dist ltx_internal_use_only |w_adr | <lexpr> to |<wexpr>|
**                                         |l_adr |            |<lexpr>|
**                                         |f_adr |            |<fexpr>|
**                                         |d_adr |            |<dexpr>|
**             
**      
**      action packet:   SMS_DIST_SET_REG
**              
 *SYN:USR:       
 *SYN:USR:      
 *SYN:LTX: set sms_dist ltx_internal_use_only |w_adr <lexpr> to <wexpr>|      
 *SYN:LTX:                                    |l_adr <lexpr> to <lexpr>|
 *SYN:LTX:                                    |f_adr <lexpr> to <fexpr>|
 *SYN:LTX:                                    |d_adr <lexpr> to <dexpr>|
 *SYN:LTX:      
**              
*/         
EXPORT VOID sms_dist_set_stmts(STMT *s)
    {
    need_id ("ltx_internal_use_only");
    tsc_form_set_adr(s);
    }


/*-h- EXPORT VOID sms_start_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "start sms ..." statement.
**
**  SYNTAX:
** 
**  start sms [[|wexpr     |] on pm line <wexpr>]
**              |set_expr  |
**              |list_expr |
**  
**      action packet: ( SMS_DIST_START )
** 
**              
 *SYN:USR: start sms   
 *SYN:USR:           
 *SYN:USR:           
 *SYN:USR: start sms |<wexpr>   | |source | async [on pm line <wexpr>]    
 *SYN:USR:           |<setexpr> | |measure|
 *SYN:USR:           |<listexpr>| 
 *SYN:USR:           
 *SYN:LTX:      
 *SYN:LTX:      
**              
*/
EXPORT VOID sms_start_stmts(STMT *s)
    {
    FP_LIST *fp_device  = (FP_LIST *)NULL;
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    E_LIST  *pm_line    = (E_LIST *) NULL;
    E_LIST  *in_chan    = (E_LIST *) NULL;
    E_LIST  *pm_omit    = (E_LIST *) NULL;
    E_LIST  *chan_omit  = (E_LIST *) NULL;
    E_LIST  *action_omit  = (E_LIST *) NULL;
    E_LIST  *action_number  = (E_LIST *) NULL;

    E_LIST  *async      = (E_LIST *) NULL;
    WORD    async_mode  = (WORD) SYNC_MODE;

    LCOUNT  main_opcode = SMS_DIST_START;

    /* Override the TM_SMS device since this goes to the distribution bd */
    s->typ.write_ap.device  = TM_SMS_DIST;   
    fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

    if ( found ( L_EOL ) )
        {
        chan_omit     = fill_int_elist (ST_WORD, SMS_CHANS_OMITTED);
        in_chan       = fill_int_elist (ST_WORD, 1);  /* This is ignored */
        pm_omit       = fill_int_elist (ST_WORD, PM_LINE_OMITTED);
        pm_line       = fill_int_elist (ST_WORD, 0);  /* This is ignored */
	async         = fill_int_elist (ST_WORD, async_mode);
        action_omit   = fill_int_elist (ST_WORD, ACTION_OMITTED);
        action_number = fill_int_elist (ST_WORD, 0);    /* This is ignored */
        }
    else
        {
        /* Get the channels, giving different opcodes for each data type */
        in_chan = get_elist(set_list_word_pin_typ);
        chan_omit = fill_int_elist (ST_WORD, SMS_CHANS_PROVIDED);

	async_mode = (WORD)SYNC_MODE;

	if ( found_id ( "source" ) )
	  {
	    need_id ( "async" );
	    async_mode = (WORD)SRC_ASYNC_MODE;
	  }
	else if ( found ( K_MEASURE ) )
	  {
	    need_id ( "async" );
	    async_mode = (WORD)MSR_ASYNC_MODE;
	  }
	async = fill_int_elist ( ST_WORD, async_mode );

       /* If there is something out there ... */
        if ( found_id ( "on" ) )
            {
            if (found_id ( "pm" ))
                {
                need_id ( "line" );
                pm_omit = fill_int_elist (ST_WORD, PM_LINE_PROVIDED);
                pm_line = get_elist ( word_typ );

                /* fill in the null actions */
                action_omit   = fill_int_elist (ST_WORD, ACTION_OMITTED);
                action_number = fill_int_elist (ST_WORD, 0);    /* This is ignored */
                }
            else if ( found_id ("action") )
                {
                need_id ( "line" );
                action_omit   = fill_int_elist (ST_WORD, ACTION_PROVIDED);
                action_number = get_elist ( word_typ );

                /* Fill in the null pms */
                pm_omit   = fill_int_elist (ST_WORD, PM_LINE_OMITTED);
                pm_line  = fill_int_elist (ST_WORD, 0);    /* This is ignored */
                }
            else
                p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'pm' or 'action'");

            }
        else  /* fill with nulls */
            {
            action_omit   = fill_int_elist (ST_WORD, ACTION_OMITTED);
            action_number = fill_int_elist (ST_WORD, 0);    /* This is ignored */
            pm_omit   = fill_int_elist (ST_WORD, PM_LINE_OMITTED);
            pm_line  = fill_int_elist (ST_WORD, 0);    /* This is ignored */
            }
        }
    
    /* Set the channel opcodes for each data type */
    fp_chan = tsc_make_ch_pin_expr(in_chan, MAX_SMS_COUNT,
                                   SMS_DIST_CH_WORD, SMS_DIST_CH_SET,
                                   SMS_DIST_CH_LIST, SMS_DIST_VD_LIST,
                                   SMS_DIST_CH_PIN, SMS_DIST_CH_PLIST, SMS_DIST_VD_PLIST);

    /* Make the data links */
    action_number->next = action_omit;
    action_omit->next   = pm_line;
    pm_line->next       = pm_omit;
    pm_omit->next       = chan_omit;
    chan_omit->next     = async;

    fp_data = fill_fp ( main_opcode, action_number );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_device, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_stop_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "stop sms ..." statement.
**
**  SYNTAX:
** 
**      stop sms |wexpr     | [|source  |]
**               |set_expr  |  |measure |
**               |list_expr |
** 
** 
**      action packet: ( SMS_STOP )
**              
 *SYN:USR: stop sms |<wexpr>   | [|source |]        
 *SYN:USR:          |<setexpr> |  |measure|
 *SYN:USR:          |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_stop_stmts(STMT *s)
    {
    FP_LIST *fp_chan    = (FP_LIST *)NULL;
    FP_LIST *fp_data    = (FP_LIST *)NULL;
    E_LIST  *src_meas   = (E_LIST *) NULL;
    WORD    src_meas_mode;
    LCOUNT  main_opcode = SMS_STOP;

    /* Get the channels, giving different opcodes to word, set, list, or variable list */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    if ( found ( L_EOL ) )
        {
        src_meas_mode = SOURCE_AND_MEASURE;
        }
    else if ( found_id ( "calc" ) )
        {
        src_meas_mode = CALC_ONLY;
        }
    else
        {
        /* Get the source/measure mode, and put it into a function packet */
        src_meas_mode = get_source_measure_only_mode ( "'source' or 'measure'" );
        }
    src_meas      = fill_int_elist ( ST_WORD, src_meas_mode );
    fp_data       = fill_fp ( main_opcode, src_meas );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_store_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "store sms ..." statement.
**
**  SYNTAX:
** 
**      store sms state <wexpr> on chan |wexpr     |
**                                      |set_expr  |
**                                      |list_expr |
** 
**      action packet: ( SMS_STORE_ST )
**      action packet: ( SMS_DIST_STORE_ST )
**              
 *SYN:USR: store sms state <wexpr> on chan |<wexpr>   |       
 *SYN:USR:                                 |<setexpr> | 
 *SYN:USR:                                 |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_store_stmts(STMT *s)
    {
    FP_LIST *fp_device     = (FP_LIST *)NULL;
    FP_LIST *fp_dist_chan  = (FP_LIST *)NULL;
    FP_LIST *fp_dist_data  = (FP_LIST *)NULL;
    E_LIST  *dist_chan     = (E_LIST *) NULL;

    FP_LIST *fp_chan       = (FP_LIST *)NULL;
    FP_LIST *fp_data       = (FP_LIST *)NULL;
    E_LIST  *sms_chan      = (E_LIST *) NULL;
    E_LIST  *state         = (E_LIST *) NULL;

    E_TERM  *chan;

    /* Allocate a continuation statement so we can send to the clock
     * distribution driver as well as the sms's
     */
    s->cont = new_stmt();

    /* Send the data to the distribution board     */
    s->cont->typ.write_ap.device  = TM_SMS_DIST;   
    fp_device                     = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);


    need_id ( "state" );
    /* Get the state number */
    state        = get_elist ( word_typ );
    fp_data      = fill_fp ( SMS_STORE_ST     , state );  /* sms bound */
    fp_dist_data = fill_fp ( SMS_DIST_STORE_ST, state );  /* distribution bd bound */

    /* Now get the channels of sms */
    need_id ( "on" );
    if (found_id("chan"))
        {
	chan = get_expr ( set_list_word_pin_typ, DEFAULT_TC);

	dist_chan    = fill_eterm_elist (chan);
	fp_dist_chan = tsc_make_ch_pin_expr ( dist_chan, MAX_SMS_COUNT,
					      SMS_DIST_CH_WORD, SMS_DIST_CH_SET, SMS_DIST_CH_LIST, SMS_DIST_VD_LIST,
					      0, 0, 0);

	sms_chan     = fill_eterm_elist (chan);
	fp_chan      = tsc_make_ch_pin_expr ( sms_chan, MAX_SMS_COUNT,
					      SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
					      0, 0, 0);
        }
    else if (found_id("pin"))
        {
	chan = get_expr ( set_list_word_pin_typ, DEFAULT_TC);

	dist_chan    = fill_eterm_elist (chan);
	fp_dist_chan = tsc_make_ch_pin_expr ( dist_chan, MAX_SMS_COUNT,
					      0, 0, 0, 0,
					      SMS_DIST_CH_PIN, SMS_DIST_CH_PLIST, SMS_DIST_VD_PLIST);

	sms_chan     = fill_eterm_elist (chan);
	fp_chan      = tsc_make_ch_pin_expr ( sms_chan, MAX_SMS_COUNT,
					      0, 0, 0, 0, 
					      SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
        }
    else
        {
        p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "'chan' or 'pin'");
        }

    /* Ship it to the sms's */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    

    /* Ship it to the clock distribution driver */
    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s->cont, 4, fp_device, fp_dist_chan, fp_dist_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_create_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "create sms ..." statement.
**
**  SYNTAX:
** 
**      create sms |wexpr     | [|<float   >|] variable  <str_expr>
**                 |set_expr  |  |<integer >|          
**                 |list_expr |  |<double  >|       
** 
** 
**      action packet: ( SMS_CREATE_VAR )
** 
**  Default variable type is float 
**             
 *SYN:USR: create sms |<wexpr>   | [<float   >] variable  <strexpr>      
 *SYN:USR:            |<setexpr> |  <integer >         
 *SYN:USR:            |<listexpr>|  <double  >        
 *SYN:USR:      
**              
*/
EXPORT VOID sms_create_stmts(STMT *s)
    {
    FP_LIST *fp_chan          = (FP_LIST *)NULL;
    FP_LIST *fp_data          = (FP_LIST *)NULL;
    E_LIST  *var_string       = (E_LIST *) NULL;
    LCOUNT  main_opcode       = SMS_CREATE_VAR;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;
    E_LIST  *what_data_type       = (E_LIST *) NULL;
    E_LIST  *data_type_flag  = (E_LIST *) NULL;


    /* Get channel numbers for all */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
    if ( found ( K_INTEGER ) )
        what_data_type = fill_int_elist ( ST_WORD, DV_INTEG_VAR );
    else if ( found ( K_DOUBLE ) )
        what_data_type = fill_int_elist ( ST_WORD, DV_DOUBLE_VAR );
    else  if ( found ( K_FLOAT ) )
        what_data_type = fill_int_elist ( ST_WORD, DV_FLOAT_VAR );


    need_id ("variable");
    /* Get the string */
    var_string = get_elist ( string_typ );

    if (var_string->expr->e_type != L_SCON)
        {
        var_string->flags = VD_DATA;
        is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* link the elists and build the function packet */
    is_vd_data->next = var_string;

    if (what_data_type != NULL) /*if var type specified, flag it to SMS */
        {
        data_type_flag = fill_int_elist  (ST_LWORD, LWORD (DATA_TYPE_FLAG));
        var_string->next = data_type_flag;
        data_type_flag->next = what_data_type;       
        }

    fp_data = fill_fp ( main_opcode, is_vd_data );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_add_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "add sms ..." statement.
**
**  SYNTAX:
** 
**      add sms |wexpr     | module code <str_expr>
**              |set_expr  |       
**              |list_expr |       
** 
**      action packet: ( SMS_ADD_MOD )
**              
 *SYN:USR: add sms |<wexpr>   | module code <strexpr>      
 *SYN:USR:         |<setexpr> | 
 *SYN:USR:         |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_add_stmts(STMT *s)
    {
    FP_LIST *fp_chan          = (FP_LIST *)NULL;
    FP_LIST *fp_data          = (FP_LIST *)NULL;
    E_LIST  *var_string       = (E_LIST *) NULL;
    LCOUNT  main_opcode       = SMS_ADD_MOD;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;

    /* Get channel numbers for all */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    need ( K_MODULE );
    need_id ("code");

    /* Get the string */
    var_string = get_elist ( string_typ );
    if (var_string->expr->e_type != L_SCON)
        {
        var_string->flags = VD_DATA;
        is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* link the elists and build the function packet */
    is_vd_data->next = var_string;
    fp_data = fill_fp ( main_opcode, is_vd_data );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_compile_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "compile sms ..." statement.
**
**  SYNTAX:
** 
**      compile sms |wexpr     | [| all modules      |]
**                  |set_expr  |  | module <strexpr> |
**                  |list_expr |
** 
** 
**      action packet: ( SMS_COMPILE or SMS_COMPILE_ALL )
**  Note: For case of no string, pass in NULL
**              
 *SYN:USR: compile sms |<wexpr>   | |all modules      |
 *SYN:USR:             |<setexpr> | |pattern <strexpr>|
 *SYN:USR:             |<listexpr>| |module <strexpr> |
 *SYN:USR:      
**              
*/
EXPORT VOID sms_compile_stmts(STMT *s)
    {
    FP_LIST *fp_chan          = (FP_LIST *)NULL;
    FP_LIST *fp_data          = (FP_LIST *)NULL;
    E_LIST  *var_string       = (E_LIST *) NULL;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;
    E_LIST  *var_opcode       = (E_LIST *) NULL;

    LCOUNT  main_opcode ;
    WORD    quick = 1 ;
   
    
    var_opcode = fill_int_elist ( ST_WORD, quick );
    
    /* Get channel numbers for all */
    fp_chan = tsc_parse_ch_pin_expr(set_list_word_pin_typ, MAX_SMS_COUNT,
                                    SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                    SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    /* If 'all' is found, then put "all" in the function packet. Else, get string */
 
    if ( found_id ( "all" ) )
        {
	  //	  var_opcode = fill_int_elist ( ST_WORD,(WORD)0 );
	  /* old compile version */
	  main_opcode = SMS_COMPILE_ALL;
	  need_id ( "modules" );
	  fp_data  = fill_fp ( main_opcode,  var_opcode );            
        }
    else if ( found ( K_PATTERN ) && ( quick == 1 ) ) 
        {
	  //  var_opcode = fill_int_elist ( ST_WORD,(WORD)0 );
	  /* old compile version */
	   main_opcode = SMS_COMPILE;
	   var_string = get_elist ( string_typ );

          /* Is this a VD string or a constant string? */
	   if (var_string->expr->e_type != L_SCON)
	     {
	       var_string->flags = VD_DATA;
	       is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
	     }
	   else
	     {
	       is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
	     }

	   /* link the elists and build the function packet */
	   var_string->next = var_opcode;
	   is_vd_data->next = var_string;

	   fp_data  = fill_fp ( main_opcode, is_vd_data );            
        }
    else
        {
	  //  var_opcode = fill_int_elist ( ST_WORD,(WORD)0 );
	  /* old compile version */
	   main_opcode = SMS_COMPILE;
	   need ( K_MODULE );
	   var_string = get_elist ( string_typ );

	   /* Is this a VD string or a constant string? */
	   if (var_string->expr->e_type != L_SCON)
	     {
	       var_string->flags = VD_DATA;
	       is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
	     }
	   else
	     {
	       is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
	     }

	   /* link the elists and build the function packet */
	   var_string->next = var_opcode;
	   is_vd_data->next = var_string;

	   fp_data  = fill_fp ( main_opcode, is_vd_data );            
        }

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_select_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "select sms ..." statement.
**
**  SYNTAX:
** 
**      select sms |wexpr     | <pat_name>
**                 |set_expr  |
**                 |list_expr |
** 
** 
**      action packet: ( SMS_SELECT )
**              
 *SYN:USR: select sms |<wexpr>   | <strexpr>  -- <strexpr> was <pathname>       
 *SYN:USR:            |<setexpr> | 
 *SYN:USR:            |<listexpr>| 
 *SYN:USR:      
**              
*/
EXPORT VOID sms_select_stmts(STMT *s)
    {
    /* common stuff */
    E_TERM  *chan            = (E_TERM *) NULL;
    E_TERM  *pat_name        = (E_TERM *) NULL;

    /* sms dist stuff */
    FP_LIST *fp_dist_data    = (FP_LIST *)NULL;
    FP_LIST *fp_device       = (FP_LIST *)NULL;
    FP_LIST *fp_dist_chan    = (FP_LIST *)NULL;
    E_LIST  *dist_chan       = (E_LIST *) NULL;
    E_LIST  *dist_pat_name   = (E_LIST *) NULL;
    E_LIST  *is_dist_vd_data = (E_LIST *) NULL;

    /* sms stuff */
    FP_LIST *fp_data         = (FP_LIST *)NULL;
    FP_LIST *fp_chan         = (FP_LIST *)NULL;
    E_LIST  *sms_chan        = (E_LIST *) NULL;
    E_LIST  *sms_pat_name    = (E_LIST *) NULL;
    E_LIST  *is_sms_vd_data  = (E_LIST *) NULL;

    /* Create a continuation statement because we are sending out 2 action
     * packets from here.  Create a device fp for the sms_dist.
     */   
    s->cont = new_stmt();
    s->cont->typ.write_ap.device  = TM_SMS_DIST;   

    fp_device               = fill_fp (TM_SMS_DIST, (E_LIST *)NULL);

    /* Get the channels and the pattern name */ 
    chan     = get_expr ( set_list_word_pin_typ, DEFAULT_TC );
    pat_name = get_expr ( string_typ       , DEFAULT_TC );

    /* Create function packet for the sms & sms_dist driver channels. */
    dist_chan    = fill_eterm_elist ( chan );
    fp_dist_chan = tsc_make_ch_pin_expr(dist_chan, MAX_SMS_COUNT,
                                        SMS_DIST_CH_WORD, SMS_DIST_CH_SET,
                                        SMS_DIST_CH_LIST, SMS_DIST_VD_LIST,
                                        SMS_DIST_CH_PIN, SMS_DIST_CH_PLIST, SMS_DIST_VD_PLIST);

    sms_chan = fill_eterm_elist ( chan );
    fp_chan = tsc_make_ch_pin_expr(sms_chan, MAX_SMS_COUNT,
                                   SMS_CH_WORD, SMS_CH_SET,
                                   SMS_CH_LIST, SMS_VD_LIST,
                                   SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);


    /* Create elist for the sms & sms_dist driver pattern name */
    dist_pat_name = fill_eterm_elist ( pat_name );
    sms_pat_name = fill_eterm_elist ( pat_name );
    
    /* Is this a VD string or a constant string? */
    if (pat_name->e_type != L_SCON)
        {
        sms_pat_name->flags  = VD_DATA;
        dist_pat_name->flags = VD_DATA;
        is_sms_vd_data       = fill_int_elist ( ST_WORD, IS_VD_DATA );
        is_dist_vd_data      = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_sms_vd_data       = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        is_dist_vd_data      = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* link the elists and build the function packet */
    is_sms_vd_data->next  = sms_pat_name;
    is_dist_vd_data->next = dist_pat_name;

    /* Create function packets from the opcodes and the pattern name */
    fp_dist_data = fill_fp ( SMS_DIST_SELECT, is_dist_vd_data );
    fp_data      = fill_fp ( SMS_SELECT     , is_sms_vd_data );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS
     *       HOWEVER, we can't do it twice in a  row to the same elists
     *       because the fill_ap_vd_wrt reverses the order of the vd data
     *       and the second one would switch it back.
     */
    fill_ap_vd_wrt  ( s      , 4, fp_dev   , fp_chan     , fp_data     , fp_end);

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt     ( s->cont, 4, fp_device, fp_dist_chan, fp_dist_data, fp_end);
    return;
    }


/*-h- EXPORT VOID sms_wait_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "wait for sms ..." statement.
**
**  SYNTAX:
** 
**      wait for sms |wexpr     | [|measurement   | <strexpr>]  timeout <fexpr>  into <boolean>
**                   |set_expr  |  |calc[ulation] |                                             
**                   |list_expr |  |sequence      |
** 
**  SYNTAX:
** 
**      wait for sms |wexpr     | | source  | flag  |on  |  timeout <fexpr>  into <boolean>
**                   |set_expr  | | measure |       |off |                                 
**                   |list_expr |
** 
**  Note: The behavior of the "wait for" syntax needs to be
**  implemented in the TC, using the query_flag AP to implement
**  polling.
**              
 *SYN:USR: wait for sms |<wexpr>   | |source | flag |on | timeout <fexpr> into <boolvar>      
 *SYN:USR:              |<setexpr> | |measure|      |off|                                 
 *SYN:USR:              |<listexpr>| 
 *SYN:USR:       
 *SYN:USR: wait for sms |<wexpr>   | [|measurement   | <strexpr>] timeout <fexpr> into <boolvar>      
 *SYN:USR:              |<setexpr> |  |calc[ulation] |                                            
 *SYN:USR:              |<listexpr>|  |sequence      |
 *SYN:USR:      
**              
*/
EXPORT VOID sms_wait_stmts(STMT *s)
    {
    E_TERM   *e_chan   = (E_TERM   *) NULL;
    WORD      which_side = NO_SIDE;
   

    /* Get the channels of sms */
    e_chan = get_expr(set_list_word_pin_typ, DEFAULT_TC);

	if ( found_id( "source" ) )
	    {
		which_side = SOURCE_SIDE;
		}
	else if ( found( K_MEASURE ) )
	    {
		which_side = MEASURE_SIDE;
		}
		
    get_sms_wait_read_stmt(s, e_chan, which_side );
    }


/*-h- EXPORT VOID sms_read_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "read sms ..." statement.
**
**  SYNTAX:
** 
**          read sms |wexpr     | variable < str_expr > into  |fexpr  |
**                   |set_expr  |                             |farray |
**                   |list_expr |                             |wexp   |
**                                                            |warray |
**                                                            |dexpr  |
**                                                            |darray |
**                                                            |lexpr  |
**                                                            |larray |
**
**
** 
**      action packet: ( SMS_READ_VAR )
** 
**  This statement allows for automatic parallel readback of data from
**  several different pins into the appropriate data type. This
**  command will be intelligent enough to sense the data type that is
**  requested and fault if it is the wrong type, otherwise, it will
**  readback the data into the variable.
** 
** 
**  Behind the scenes, this syntax will have several operating modes:
**     + If a single sms is specified, then the output can be either a
**       single float, or a float array, depending upon what the
**       waveform specifies.
**     + If multiple sms's are specified, then the output can be
**       either a 1-dimensional or 2-dimensional array of floats,
**       depending upon the waveform. If the all waveforms return a
**       single data point in a measurement, then a 1-dimensional
**       array will be returned. If multiple data points are returned
**       for each waveform, then a 2-dimensional array of data is
**       returned. In cases where different waveforms specify
**       different numbers of data points (including only 1 data
**       point), then the data will be returned as a 2-dimensional
**       array with a dimension not less than the largest array size.
** 
**       When measuring multiple channels, the channels' results are
**       stored sequentially in the array when identified by a set
**       (i.e., the lowest number channel result is in the first array
**       element, etc.). If a list is used to identify channels, the
**       array elements contain the channel results in the order
**       specified by the list.
** 
**       Example: "float_array" is a 2-d array, and there are 3 data
**       points coming from each sms:
** 
**                    Set of sms pins:
**                    read sms [6,5,4] variable "result" into float_array
** 
**                        float_array [1,1] = sms 4, data pt 1
**                        float_array [1,2] = sms 4, data pt 2
**                        float_array [1,3] = sms 4, data pt 3
**                        float_array [2,1] = sms 5, data pt 1
**                        float_array [2,2] = sms 5, data pt 2
**                        float_array [2,3] = sms 5, data pt 3
**                        float_array [3,1] = sms 6, data pt 1
**                        float_array [3,2] = sms 6, data pt 2
**                        float_array [3,3] = sms 6, data pt 3
** 
**                    List of sms pins:
**                    read sms <:6,5,4:> variable "result" into float_array
** 
**                        float_array [1,1] = sms 6, data pt 1
**                        float_array [1,2] = sms 6, data pt 2
**                        float_array [1,3] = sms 6, data pt 3
**                        float_array [2,1] = sms 5, data pt 1
**                        float_array [2,2] = sms 5, data pt 2
**                        float_array [2,3] = sms 5, data pt 3
**                        float_array [3,1] = sms 4, data pt 1
**                        float_array [3,2] = sms 4, data pt 2
**                        float_array [3,3] = sms 4, data pt 3
**
**  SYNTAX:
** 
**      read sms |wexpr     | [|measurement   | <strexpr> ] running flag into <boolean>
**               |set_expr  |  |calc[ulation] |
**               |list_expr |  |sequence      |
** 
**      action packet: ( SMS_QUERY_FLAG )
**
**  SYNTAX:
** 
**      read sms |wexpr     | | source  | flag into <boolean>
**               |set_expr  | | measure |
**               |list_expr |
** 
**      action packet: ( SMS_QUERY_FLAG )
**
**  SYNTAX:
** 
**      read sms [|wexpr     |] ltx_internal_use_only [delay <fexpr> [average <iexpr>]] |w_adr | <lexpr> into |<wexpr> |
**                |set_expr  |                                                          |l_adr |              |<lexpr> |
**                |list_expr |                                                          |f_adr |              |<fexpr> |
**                                                                                      |d_adr |              |<dexpr> |
**                                                                                                            |<warray>|
**                                                                                                            |<larray>|
**                                                                                                            |<farray>|
**                                                                                                            |<darray>|
**
**       action packet: ( SMS_READ_REG or SMS_READ_LTX_INTERN )
**              
 *SYN:USR: read sms |<wexpr>   | test register into <larray>       
 *SYN:USR:          |<setexpr> |                          
 *SYN:USR:          |<listexpr>|                                    
 *SYN:USR:      
 *SYN:USR: read sms |<wexpr>   | variable <strexpr> into   |<fvar>  |      
 *SYN:USR:          |<setexpr> |                           |<farray>|
 *SYN:USR:          |<listexpr>|                           |<wvar>  |
 *SYN:USR:                                                 |<warry> |
 *SYN:USR:                                                 |<dvar>  |
 *SYN:USR:                                                 |<darray>|
 *SYN:USR:                                                 |<lvar>  |
 *SYN:USR:                                                 |<larray>|
 *SYN:USR:
 *SYN:USR:  
 *SYN:USR: read sms |<wexpr>   | |source | flag into <boolvar>
 *SYN:USR:          |<setexpr> | |measure|
 *SYN:USR:          |<listexpr>| 
 *SYN:USR:      
 *SYN:USR: read sms |<wexpr>   | |source |  log  memory into <larray>       
 *SYN:USR:          |<setexpr> | |measure|                                 
 *SYN:USR:          |<listexpr>|                                           
 *SYN:USR:      
 *SYN:USR: read sms |<wexpr>   | [|measurement   | <strexpr>] running flag into <boolean>       
 *SYN:USR:          |<setexpr> |  |calc[ulation] |                                 
 *SYN:USR:          |<listexpr>|  |sequence      |                                    
 *SYN:USR:      
 *SYN:USR: read sms |<wexpr>   | |pin card    | temperature [delay <fexpr>] [average <wexpr>] into |<fvar>  | 
 *SYN:USR:          |<setexpr> | |analog board|                                                    |<farray>| 
 *SYN:USR:          |<listexpr>|                                                                                  
 *SYN:USR:            
 *SYN:USR: read sms |<wexpr>   | pattern <strexpr> <strexpr> [tone <wexpr>] into <fvar>              
 *SYN:USR:          |<setexpr> |                                                                      
 *SYN:USR:          |<listexpr>|                                                                      
 *SYN:USR:            
 *SYN:LTX: read sms |<wexpr>   | ltx_internal_use_only [delay <fexpr> [average <intexpr>]] |w_adr <lexpr> into <wvar>|   
 *SYN:LTX:          |<setexpr> |                                                           |l_adr <lexpr> into <lvar>| 
 *SYN:LTX:          |<listexpr>|                                                           |f_adr <lexpr> into <fvar>| 
 *SYN:LTX:                                                                                 |d_adr <lexpr> into <dvar>| 
 *SYN:LTX:   
 *SYN:LTX: read sms ltx_internal_use_only |w_adr <lexpr> into <wvar>|   
 *SYN:LTX:                                |l_adr <lexpr> into <lvar>|   
 *SYN:LTX:                                |f_adr <lexpr> into <fvar>|   
 *SYN:LTX:                                |d_adr <lexpr> into <dvar>| 
 *SYN:LTX:           
 *SYN:LTX: read sms [|wexpr     |] ltx_internal_use_only baseline into |<warray>|
 *SYN:LTX:           |set_expr  |
 *SYN:LTX:           |list_expr |
 *SYN:LTX:
 *SYN:LTX:    
**              
*/         
EXPORT VOID sms_read_stmts(STMT *s)
    {
    E_TERM   *e_chan                = (E_TERM   *) NULL;

    if ( found_id ( "ltx_internal_use_only" ) )
        {
          /* It is the 'read sms ltx_internal_use_only <adr_type> <lexpr> to <expr> syntax */
          sms_read_ltx_internal_use_only (s, (E_TERM *) NULL);
        }
    else
        {
        /* Get the channels of sms */
        e_chan = get_expr(set_list_word_pin_typ, DEFAULT_TC);

        if (found_id ("ltx_internal_use_only"))
          {
            if (found_id ("baseline"))
              {
                sms_read_ltx_internal_use_only_baseline (s, e_chan);
              }
            else
              {
                sms_read_ltx_internal_use_only (s, e_chan);
              }
            return;
          }

	if (found(K_PATTERN))
	  {
	     get_sms_read_pattern( s, e_chan );
	     return;
	  }
        if ( found(K_TEST) )
	  {
	    sms_read_test_register(s, e_chan);
	    return ;
	  }

        else if ( found_id ( "variable" ) ) 
            {
            /* It is the 'read sms expr variable < str_expr > into fexpr' syntax */
            get_sms_read_var(s, e_chan);
            }
        else if ( found_id ( "source" ) )
            {
			if ( found_id ( "flag" ) )
				{
				/* It is the 'read sms [] source flag into <boolean>' */
				get_sms_wait_read_stmt(s, e_chan, SOURCE_SIDE );
				}
			else
				{
				/* It is the 'read sms [] source log memory into ' syntax */
				get_read_sms_mem (s, e_chan, SOURCE_SIDE);
				}
            }
        else if ( found ( K_MEASURE ) )
            {
			if ( found_id ( "flag" ) )
				{
				/* It is the 'read sms [] measure flag into <boolean>' */
				get_sms_wait_read_stmt(s, e_chan, MEASURE_SIDE );
				}
			else
				{
				/* It is the 'read sms [] measure log memory into ' syntax */
				get_read_sms_mem(s, e_chan, MEASURE_SIDE);
				}
			}
        else if ( found_id ( "flag" ) )
            {
        	/* 
			**	It is the 'read sms [] flag into <boolean>'
			**
			** NOTE : 	
			**		swallow the 'flag' here so that the wait and read
			**		can be differentiated in the parse routine
			*/
            get_sms_wait_read_stmt(s, e_chan, SOURCE_AND_MEASURE );
            }
        else if (found_id ("pin"))
	  {
	    need_id ("card");
            /* read sms <ch> head card temperature */
	    get_sms_read_temperature (s, e_chan, HEAD_CARD_T);
	  }
        else if (found_id ("analog"))
	  {
            need_id ("board");
            /* read sms <ch> analog board temperature */
	    get_sms_read_temperature (s, e_chan, ANALOG_CARD_T);
	  }
        
        else  /* It is the read sms [] expr [ ] running flag into <boolean> */
            {
            get_sms_wait_read_stmt(s, e_chan, NO_SIDE );
            }
        }
    }


/*-h- EXPORT VOID sms_dist_read_stmts (STMT *s) 
** 
**       *s - the statement that is parsed
** 
**  Parses a "read sms ..." statement.
**
**  SYNTAX:
** 
**      read sms_dist ltx_internal_use_only |w_adr | <lexpr> into |<wexpr>|
**                                          |l_adr |              |<lexpr>|
**                                          |f_adr |              |<fexpr>|
**                                          |d_adr |              |<dexpr>|
**      
**              
 *SYN:USR:       
 *SYN:USR:      
 *SYN:LTX: read sms_dist ltx_internal_use_only |w_adr <lexpr> into <wvar>|
 *SYN:LTX:                                     |l_adr <lexpr> into <lvar>|
 *SYN:LTX:                                     |f_adr <lexpr> into <fvar>|
 *SYN:LTX:                                     |d_adr <lexpr> into <dvar>|
 *SYN:LTX:      
**              
*/
EXPORT VOID sms_dist_read_stmts(STMT *s)
    {
    need_id("ltx_internal_use_only");
    tsc_form_read_adr(s);
    }


/*-h- PRIVATE VOID get_sms_read_var ( STMT *s, E_TERM *e_chan ) 
** 
**       *s      - the statement that is parsed
**       *e_chan - the channel number e_term
**
**  This routine carries out the rest of the parsing and packaging
**  for the stmt: 
**                                                    Done in the TC
**                                                  vvvvvvvvvvvvvvvvvvvv
**      read sms |wexpr     | variable < str_expr > into  |fexpr  |
**               |set_expr  |                             |farray |
**               |list_expr |                             |wexpr  |
**                                                        |warray |
**                                                        |dexpr  |
**                                                        |darray |
**                                                        |lexpr  |
**                                                        |larray |
**
**  Basically, we are sending an action packet containing the channels
**  and the string.  Then we are reading the data back with a TC routine
**  because it is so odd that it requires special treatment.  This is so
**  since the dimensions of the variable are specified in the string,
**  which only the sms compiler understands.
** 
 *      read sms |<wexpr>     | variable < str_expr > into  |<fexpr>  |
 *               |<set_expr>  |                             |<farray> |
 *               |<list_expr> |                             |<wexpr>  |
 *                                                          |<warray> |
 *                                                          |<dexpr>  |
 *                                                          |<darray> |  
 *                                                          |<lexpr>  |
 *                                                          |<larray> |  
 *  
**              
*/
PRIVATE VOID  get_sms_read_var(STMT *s, E_TERM *e_chan)
    {
    FP_LIST *fp_chan     = (FP_LIST *)NULL;
    FP_LIST *fp_data     = (FP_LIST *)NULL;
    E_LIST   *el_chan    = (E_LIST *)   NULL;
    E_LIST   *el_var_str = (E_LIST *)   NULL;
    ARG_LIST *arg_list;
    ARG_LIST *walk_list;    /* This term picks up the arg_list->next... term */
    LWORD    dim_count = 0; /* This counts the dimensions of the array */
    E_LIST  *is_vd_data = (E_LIST *) NULL;
    LCOUNT  desc_off;
    LVAL   *lval_ptr;
    TDEF     arrayType;
    E_LIST  *what_data_type       = (E_LIST *) NULL;
    E_LIST  *data_type_flag       = (E_LIST *) NULL;
    BOOL     conform_arry;

    /*****************************************************************/
    /* Build the READ_VAR command to the sms */
    /*****************************************************************/
    el_chan = fill_eterm_elist ( e_chan );
    /*
    ** don't need to use _RB opcodes, because although this apk broadcasts to
    ** all SMS pins, the readback portion only reads from the specific channels
    ** on the list (not all channels)
    */
    fp_chan = tsc_make_ch_pin_expr(el_chan, MAX_SMS_COUNT,
                                   SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                   SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    /* Get the variable name string */
    el_var_str = get_elist ( string_typ );
    
    /* Is this a VD string or a constant string? */
    if (el_var_str->expr->e_type != L_SCON)
        {
        el_var_str->flags = VD_DATA;
        is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

 
    /*****************************************************************/
    /* Now build the command to the TC to read stuff back */
    /*****************************************************************/
    
    /* get the float array lval in an arg_list */
    need_id ( "into" );           
     
    arg_list = getf_lval_arg ( all_num_array_typ, SCALAR );
    arg_list->arg.lval->typ.base_typ &= ~ST_MULTISITE;  // Remove multisite modifier

    switch ( arg_list->arg.lval->typ.base_typ)
        {
        case  ST_INTEGER :
            arrayType=lwd_array_typ;
            what_data_type = fill_int_elist ( ST_WORD, DV_INTEG_VAR ); 
            break;
        case  ST_LWORD :
            arrayType=lwd_array_typ;
            what_data_type = fill_int_elist ( ST_WORD, DV_INTEG_VAR ); 
            break;
        case  ST_FLOAT:
            arrayType=std_flt_array_typ;
            what_data_type = fill_int_elist ( ST_WORD, DV_FLOAT_VAR ); 
            break;
        case  ST_DOUBLE:
            arrayType=dbl_array_typ;
            what_data_type = fill_int_elist ( ST_WORD, DV_DOUBLE_VAR ); 
            break;
        default:
            arrayType=std_flt_array_typ;
            what_data_type = fill_int_elist ( ST_WORD, DV_FLOAT_VAR );
            break;
        }


    /* link the elists and build the function packet */
    is_vd_data->next = el_var_str;
    data_type_flag = fill_int_elist  (ST_LWORD, LWORD (DATA_TYPE_FLAG));    
    el_var_str->next = data_type_flag;
    data_type_flag->next =  what_data_type;
    fp_data = fill_fp ( SMS_READ_VAR, is_vd_data );

             
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);

    /* get the pointer to the array's SYMBOL stucture */
    lval_ptr = arg_list->arg.lval;

    /* get all the array dimensions and push them one by one */
    dim_count = 0;
    walk_list = tsc_push_all_lval_array_dims ( arg_list, arg_list->arg.lval->typ.dim, &dim_count );

    /* Push the number of array dimensions */
    walk_list->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, dim_count ) );
    
    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, LWORD(IMMED) ) );

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;

    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */

    if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi == 0))
        conform_arry = TRUE;
    
    else if((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi != 0) && (lval_ptr->typ.dim->next != NULL ) && (lval_ptr->typ.dim->next->hi == 0))
            conform_arry = TRUE;
    else
        conform_arry = FALSE;

    if (conform_arry) 
        {
        /* calculate the array descriptor's offset */
        desc_off = lval_ptr->sym->offset - conf_descriptor_size( lval_ptr->sym->typ.dim );

        /* conformant array descriptor */
        walk_list->next  = fill_expr_arg( tsc_fill_int_expr(ST_LWORD, LWORD(desc_off)) );
        
        /* push flag - in case of regular array there'd be IMMED flag after channel data */
        /* zero for conformant, one for a slice */
        if( lval_ptr->sym->flags & ST_CONF_ARR )  
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(0)) );
        else 
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(1)) );

        /* advance pointer */
        walk_list = walk_list->next->next;
        }

    /* Push the data type on the TC stack */
    walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, (LWORD) get_typ_const (arrayType.base_typ)));

    /* push data type flag */
    walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (DATA_TYPE_FLAG)));

    /* Push the channel set or word on the TC stack */
    walk_list->next->next->next = fill_expr_arg ( e_chan );

    /* Push the channel data type on the TC stack */
    walk_list->next->next->next->next =
        fill_expr_arg (
            tsc_fill_int_expr (
                ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ) ) );
    
    ///* set up a dummy read from the TM in order to make a synchronization */
    //s->cont = new_stmt()
    //fill_ap_rd( s->cont, RD_SINGLE_VAL, 0 , lval_ptr );

    /* Create and set up a statement */
    s->cont = new_stmt();
    s->cont->s_type = PROC_CALL;

    /* Ship it! */
    fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);
    }
    

/*-h- PRIVATE VOID get_sms_wait_read_stmt ( STMT *s, E_TERM *e_chan, WORD which_side ) 
** 
**       *s         - the statement that is parsed
**       *e_chan    - the channel number e_term
**       which_side - source or measure
**
**  This routine carries out the rest of the parsing and packaging
**  for the sms_wait and sms_read stmts.
**              
**              
*/
PRIVATE VOID get_sms_wait_read_stmt(STMT *s, E_TERM *e_chan, WORD which_side )
    {
    ARG_LIST *arg_list              = (ARG_LIST *) NULL;
    E_TERM   *e_read_wait_mode      = (E_TERM   *) NULL;
    E_TERM   *e_strexp              = (E_TERM   *) NULL;
    E_TERM   *e_timeout             = (E_TERM   *) NULL;
    E_TERM   *e_stmt_type           = (E_TERM   *) NULL;
    WORD     read_wait_mode;
    BOOL     isWaitStmt             = FALSE;    // set to true on 'wait for sms ...'
    BOOL     multisite              = FALSE;

    /*****************************************************************/
    /* First get everything into expressions */
    /*****************************************************************/

    /* if we parsed so far "wait for sms []  source | measure " then we need "flag" token now */
    if( which_side == SOURCE_SIDE || which_side == MEASURE_SIDE )
        {
	  if ( found_id ( "flag" ) )
	    {
	      isWaitStmt = TRUE;
	    }
        read_wait_mode = SRC_MSR_FLAGS;
        }
    else
        {
        /* Get the calc/measurement mode */
        read_wait_mode = get_read_wait_mode ();
	isWaitStmt = TRUE;
        }

    /* If there is a read_wait mode, get the string, else, set it to "" */
	if ( read_wait_mode == NO_SIDE )
		{
		e_strexp = fill_str_expr ( "" );
		}
	else if ( ( SRC_MSR_FLAGS == read_wait_mode ) && ( isWaitStmt ) )
		{
		/*	since the string is unused, use it to pass the flag state */
		if ( found_id( "on" ) )
			{
			e_strexp = fill_str_expr ( "1" );	/*	looking for on flag */
			}
		else if ( found_id( "off" ) )
			{
			e_strexp = fill_str_expr ( "0" );	/*	looking for off flag */
			}
		else
			{
			p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'on' or 'off' ");
			}
		if ( SOURCE_SIDE == which_side )
			{
			read_wait_mode = SRC_FLAG_ONLY;			
			}
		else if ( MEASURE_SIDE == which_side )
			{
			read_wait_mode = MSR_FLAG_ONLY;			
			}
		}
	else if ( isWaitStmt )
		{
		e_strexp = get_expr ( string_typ, DEFAULT_TC );
		}
    
    /* It is a wait stmt if timeout is found */
    if ( found_id ( "timeout" ) )
        {
        e_timeout   = get_expr ( float_typ, DEFAULT_TC );
        /* I am commenting out these changes, so we would not have to change checkers and
           I could not recreate the bug. DVM
         if (e_timeout->value.vals.dn < 1.0 )
             p_error(GENERIC, "Timeout has to be > 1.0 sec");
        fix for spr #03569 as recomended in it's description */
        e_stmt_type = tsc_fill_int_expr ( ST_WORD, TYPE_WAIT_STMT );
        }
    else /* It is a read statement */
        {
		if ( found_id ( "running" ) )		/*	running flag  */
			{
			need_id ( "flag" );
			}
		else
			{
			e_strexp = fill_str_expr ( "R" );	/* 	looking to read flag  */

			/*
			**	kind of a kludge but want to read a flag,
			**	not a measure or calc so we do this mode change here
			*/
			if ( SOURCE_SIDE == which_side )
				{
				read_wait_mode = SRC_FLAG_ONLY;			
				}
			else if ( MEASURE_SIDE == which_side )
				{
				read_wait_mode = MSR_FLAG_ONLY;			
				}
			else
				{
				read_wait_mode = SRC_MSR_FLAGS;			
				}
			}
		e_timeout   = tsc_fill_flt_expr ( ST_FLOAT , 0.0 );
		e_stmt_type = tsc_fill_int_expr ( ST_WORD, TYPE_READ_STMT );
		}
    e_read_wait_mode = tsc_fill_int_expr ( ST_WORD, read_wait_mode );

    /*****************************************************************/
    /* Now put them into the arg_list */
    /*****************************************************************/
    /* get 'into' and boolean arg */
    need_id ( "into" );
    
    arg_list = getf_lval_arg(bool_array_typ, SCALAR);
       if ((arg_list->arg.lval->typ.base_typ & ST_MULTISITE) >> 31)     
          multisite = TRUE;
   
    /* Push the TMID on the TC stack */
    arg_list->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, TM_SMS));
    
    /* Push the channel set or word on the TC stack */
    arg_list->next->next = fill_expr_arg ( e_chan );
    
    /* Push the channel data type on the TC stack */
    arg_list->next->next->next = 
            fill_expr_arg (
                tsc_fill_int_expr (
                    ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ) ) );

    /* Push the opcode on the TC stack */
    arg_list->next->next->next->next  =
        fill_expr_arg (tsc_fill_int_expr (ST_WORD, SMS_QUERY_FLAG));

    /* Push the multisite flag on the TC stack */
    arg_list->next->next->next->next->next  =
        fill_expr_arg (tsc_fill_int_expr (ST_WORD, multisite));
    
    /* Push the read_wait_mode on the TC stack */
    arg_list->next->next->next->next->next->next = fill_expr_arg ( e_read_wait_mode );

    /* Push the meas_calc string on the TC stack */
    arg_list->next->next->next->next->next->next->next = fill_expr_arg ( e_strexp );
    
    /* Push the timeout on the TC stack */
    arg_list->next->next->next->next->next->next->next->next = fill_expr_arg ( e_timeout );

    /* Push the statement type on the TC stack */
    arg_list->next->next->next->next->next->next->next->next->next =
        fill_expr_arg ( e_stmt_type );

    /* Ship it! */
    s->s_type = PROC_CALL;
    fill_proc_call (s, F_QUERY_SMS_WAIT, no_typ, arg_list);
    }


/*-h- PRIVATE WORD get_clock_line_mode ( VOID ) 
** 
**  This syntax parses the line:
**      ... line |1 | ...
**               |2 |
**
**  If the line is not 1 or 2, then the function prints an error
**  and does NOT return.
**              
**              
*/
PRIVATE WORD get_clock_line_mode(VOID)
    {
    WORD    clk_line_mode;

    need_id ( "line" );
    get_tok();
    
    if      ( 1 == curval.vals.val )  clk_line_mode = SMS_CLK_LINE_1;
    else if ( 2 == curval.vals.val )  clk_line_mode = SMS_CLK_LINE_2;
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'1', or '2'");
        }

    return clk_line_mode;
    }


/*-h- PRIVATE WORD get_clock_source_mode (VOID) 
** 
**  This syntax parses the line:
**
**   ... |master clock source1 | ...
**       |master clock source2 |
**       |local sms clock      |
**       |pm line              |
**
**  If the text is not able to be parsed, then the function 
**  prints an error and does NOT return.
** 
**              
**              
*/
PRIVATE WORD get_clock_source_mode(VOID)
    {
    WORD    clk_src_mode;
    if ( found_id ( "master" ) )
        {
        need ( K_CLOCK );
        if      ( found_id ( "source1" ) )   clk_src_mode = MASTER_CLOCK_1;
        else if ( found_id ( "source2" ) )   clk_src_mode = MASTER_CLOCK_2;
        else
            {
            p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                      "'source1', or 'source2'");
            }
        }
    else if ( found ( K_LOCAL ) )
        {
        need_id ( "sms" );
        need ( K_CLOCK );
        clk_src_mode = LOCAL_CLOCK;
        }
    else
        {
        need_id ( "pm" );
        need_id ( "line" );
        clk_src_mode = PACE_MAKER_CLOCK;
        }
    return clk_src_mode;
    }


/*-h- PRIVATE WORD get_ap_connection_mode (VOID) 
** 
**  This syntax parses the line:
**
**      , ap relay  |open  |
**                  |closed|
**
**  If the text is not able to be parsed, then the function 
**  prints an error and does NOT return.
**              
**              
*/
PRIVATE WORD get_ap_connection_mode(VOID)
    {
    WORD        ap_connection_mode;
    
    if ( found ( L_EOL ) )
        {
        /** not specifed, so leave the connection open **/
        ap_connection_mode = SMS_AP_CONN_OPEN;
        }
    else if ( found ( O_COMMA ) )
        {
        need_id ("ap");
        need_id ("relay");
        if ( found ( K_OPEN ) )
            {
            ap_connection_mode = SMS_AP_CONN_OPEN;
            }
        else if ( found_id ( "closed" ) )
            {
            ap_connection_mode = SMS_AP_CONN_CLOSE;
            }
        else
            {
            p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                      "'open', or 'closed'");
            } 
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "',', or 'EOL'");
        }

    return ap_connection_mode;
    }


/*-h- PRIVATE WORD get_source_measure_mode ( const char * ) 
 * 
 *  This syntax parses the line:
 *
 *      ... |source             | ...
 *          |measure            |
 *          |source and measure |
 *          
 *
 *  If the text is not able to be parsed, then the function 
 *  prints an error and does NOT return.
**             
**              
*/

PRIVATE WORD get_source_measure_mode ( const char *errMsg )
    {
    WORD        src_meas_mode;
    
    if ( found ( K_MEASURE ) )
        {
        src_meas_mode = MEASURE_SIDE;
        }
    else if ( found_id ( "source" ) )
        {
        if ( found ( K_AND ) )
            {
            need ( K_MEASURE );
            src_meas_mode = SOURCE_AND_MEASURE;
            }
        else
            {
            src_meas_mode = SOURCE_SIDE;
            }
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), errMsg );
        }

    return src_meas_mode;
    }


/*-h- PRIVATE WORD get_source_measure_only_mode ( const char * ) 
 * 
 *  This syntax parses the line:
 *
 *      ... |source             | ...
 *          |measure            |
 *          
 *
 *  If the text is not able to be parsed, then the function 
 *  prints an error and does NOT return.
**               
**              
*/

PRIVATE WORD get_source_measure_only_mode ( const char *errMsg )
    {
    WORD        src_meas_mode;
    
    if ( found ( K_MEASURE ) )
        {
        src_meas_mode = MEASURE_SIDE;
        }
    else if ( found_id ( "source" ) )
        {
        src_meas_mode = SOURCE_SIDE;
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()), errMsg );
        }

    return src_meas_mode;
    }





/*-h- PRIVATE WORD get_hr_src_dac_mode (VOID) 
 * 
 *  This syntax parses the line:
 *
 *      ... |single with deglitcher |
 *          |single                 |
 *          |dual                   |
 *
 *  If the text is not able to be parsed, then the function 
 *  prints an error and does NOT return.
**               
**              
*/
PRIVATE WORD get_hr_src_dac_mode(VOID)
    {
    WORD        dacMode;
    
    if ( found_id ( "dual" ) )
        {
        dacMode = 4;
        }
    else if ( found_id ( "single" ) )
        {
        if ( found ( L_EOL ) )
	    {
	    dacMode = 0;
	    }
	else if ( found_id ( "with" ) )
	    {
	    need_id ( "deglitcher" );
	    dacMode = 1;
	    }
        else 
	    {
	    p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
		      "'end of line', or 'with deglitcher'");
	    }
        
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'single', or 'dual'");
        }

    return dacMode;
    }




/*-h- PRIVATE WORD get_ref_connection_mode (VOID) 
 * 
 *  This syntax parses the line:
 *
 *      ... |hret |
 *          |dz   |
 *
 *  If the text is not able to be parsed, then the function 
 *  prints an error and does NOT return.
**              
**              
*/
PRIVATE WORD get_ref_connection_mode(VOID)
    {
    BOOL ref_connected_to_hret = TRUE;
    
    if ( found_id ( "hret" ) )
        {
        ref_connected_to_hret = TRUE;
        }
    else if ( found_id ( "dz" ) )
        {
        ref_connected_to_hret = FALSE;
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'hret', or 'dz'");
        }

    return ( (ref_connected_to_hret) ? 1 : 0 );
    }




/*-h- PRIVATE WORD get_calc_func_mode (VOID)
** 
**  This syntax parses the line:
**
**      ... |calc         | ...
**          |ltx_function |
**
**  If the text is not able to be parsed, then the function 
**  prints an error and does NOT return.
**              
**              
*/
PRIVATE WORD get_calc_func_mode(VOID)
    {
    WORD        calc_func_mode;
    
    if ( found_id ( "ltx_function" ) )
        {
        calc_func_mode = LTX_FUNCTION_ONLY;
        }
    else if ( found_id ( "calc" ) )
        {
        calc_func_mode = CALC_ONLY;
        }
    else if ( found_id ( "action" ) )
      {
	calc_func_mode = EXECUTE_ACTION;
      }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'calc', 'ltx_function' or 'action'");
        }

    return calc_func_mode;
    }
    

/*-h- PRIVATE WORD get_atten_units_mode (VOID)
** 
**  This syntax parses the line:
**
**      ... |calc         | ...
**          |ltx_function |
**
**  If the text is not able to be parsed, then the function 
**  prints an error and does NOT return.
**              
**              
*/
PRIVATE WORD get_atten_units_mode(VOID)
    {
    WORD        atten_units_mode;
    
    if ( found_id ( "decibels" ) )
        {
        atten_units_mode = UNITS_DECIBELS;
        }
    else if ( found_id ( "percent" ) )
        {
        atten_units_mode = UNITS_PERCENT;
        }
    else if ( found ( L_EOL ) )
        {
        atten_units_mode = UNITS_RATIO;
        }
    else
        {
        p_error ( (LCOUNT)MISSING_TOK, cur_lex_txt (get_tok ()),
                  "'decibels', 'percent', or end of line");
        }

    return atten_units_mode;
    }


/*-h- PRIVATE WORD get_read_wait_mode (VOID)
** 
**  This syntax parses the line:
**
**      ... |measurement   | ...
**          |calc[ulation] |
**          |sequence      |
**          |flag          |
**
**  If the text is not able to be parsed, then the function 
**  prints an error and does NOT return.
**              
**              
*/
PRIVATE WORD get_read_wait_mode (VOID)
    {
    WORD        read_wait_mode;

    if ( found_id ( "measurement" ) )
        {
        read_wait_mode = MEASURE_SIDE;
        }
    else if ( found_id ( "calc" ) || found_id ( "calculation" ) )
        {
        read_wait_mode = CALC_ONLY;
        }
    else if ( found_id ( "sequence" ) )
        {
        read_wait_mode = SEQUENCE_OPER;
        }
    else if ( found_id ( "flag" ) )
        {
        read_wait_mode = SRC_MSR_FLAGS;
        }
    else
        {
        read_wait_mode = NO_SIDE;
        }

    return read_wait_mode;
    }
 
/*-h- PRIVATE WORD get_typ_const(BASE_TYP ltx2_type)
** 
**       ltx2_type - ST_WORD, ST_SET, ST_LIST
**
**  This function returns the sms constant corresponding to the ltx2 parsing
**  function.  This prevents the ltx2 constants from being used in other
**  directories.
**              
**              
*/
PRIVATE WORD get_typ_const(BASE_TYP ltx2_type)
    {
    WORD result;
    
    switch (ltx2_type)
        {
        case ST_WORD:
            result = TM_WORD;
            break;
        case ST_LWORD:
            result = TM_LWORD;
            break;                             
        case ST_FLOAT:
            result = TM_FLOAT;
            break;                             
        case ST_DOUBLE:
            result = TM_DOUBLE;
            break;                             
        case ST_SET:         
            result = TM_SET;
            break;                             
        case ST_LIST:        
            result = TM_LIST;
            break;
        case ST_PIN:
            result = TM_PIN;
            break;
        case ST_PIN_LIST:
            result = TM_PIN_LIST;
            break;
        case ST_INTEGER:
            result = TM_INTEGER;
            break;
        default:
            result = 0;   /* Error condition */
            break;
        }
    return result;
    } 


/*-h- PRIVATE VOID get_read_sms_mem ( STMT *s, E_TERM *e_chan, WORD which_side ) 
** 
**       *s         - the statement that is parsed
**       *e_chan    - the channel number e_term
**       which_side - source or measure
**
**  This routine carries out the rest of the parsing and packaging
**  for the stmt: 
**                                                        
**      read sms |wexpr     | |source |  log memory into |larray |
**               |set_expr  | |measure| 
**               |list_expr |           
**
**  Basically, we are sending an action packet containing the channels
**  and the string.  Then we are reading the data back with a TC routine
**  because it is so odd that it requires special treatment.  This is so
**  since the dimensions of the variable are specified in the string,
**  which only the sms compiler understands.
**              
 * read sms |<wexpr>   | |source |  log  memory into <larray>      
 *          |<setexpr> | |measure|                            
 *          |<listexpr>|                                      
 *      
**              
*/
PRIVATE VOID get_read_sms_mem(STMT *s, E_TERM *e_chan, WORD which_side)
    {
    FP_LIST  *fp_chan      = (FP_LIST *)NULL;
    FP_LIST  *fp_data      = (FP_LIST *)NULL;
    E_LIST   *el_chan      = (E_LIST *)NULL;
    E_LIST   *which_memory = (E_LIST *)NULL;
    E_LIST   *array_len    = (E_LIST *)NULL;
    DIM_LIST *tmp_dim_ptr  = (DIM_LIST *)NULL;
    E_TERM   *size_expr    = NULL;

    ARG_LIST *arg_list;
    LWORD    dim_count = 0; /* This counts the dimensions of the array */
    ARG_LIST *walk_list;    /* This term picks up the arg_list->next... term */
    LWORD    array_size = 0;
    WORD     memIndex;
    LVAL    *lval_ptr;
    LCOUNT  desc_off;
    WORD    num_dims,i;

    /*
    ** Check for the proper syntax;  need "log memory into <larray>"
    */
    if ( found_id( "log" ) )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_LOG : MEM_MSR_LOG;
      }
    else if ( found_id("igen_A") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_IGEN_A : MEM_MSR_IGEN_A;
      }
    else if ( found_id("igen_B") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_IGEN_B : MEM_MSR_IGEN_B;
      }
    else if ( found_id("agen_A") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_AGEN_A : MEM_MSR_AGEN_A;
      }
    else if ( found_id("agen_B") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_AGEN_B : MEM_MSR_AGEN_B;
      }
    else if ( found_id("data_A") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_DATA_A : MEM_MSR_DATA_A;
      }
    else if ( found_id("data_B") )
      {
	memIndex = ( which_side == SOURCE_SIDE ) ? MEM_SRC_DATA_B : MEM_MSR_DATA_B;
      }
    else
      {
	p_error(MISSING_TOK, cur_lex_txt (get_tok ()), "log");	
      }


    need_id ( "memory" );

    need_id ( "into" );
    arg_list = getf_lval_arg ( std_lwd_array_typ, SCALAR );

    /* set pointer to LVAL structure */
    lval_ptr = arg_list->arg.lval;

    /* get array's dimensions */
    tmp_dim_ptr = lval_ptr->typ.dim;

    if( tmp_dim_ptr )
        {
        /* OK - we've got an array */
        num_dims = 1;
        while( tmp_dim_ptr->next )
            {
            tmp_dim_ptr = tmp_dim_ptr->next;
            num_dims++;
            }
    
        if( num_dims>2 )
            {
            p_error( GENERIC, "Cadence array has too many dimensions" );
            }
    
        /* when conformant array - use size expression to calculate number of elements */
      
    if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI))  
            {
            array_len = (E_LIST*)calloc(1, sizeof(E_LIST));

            /* check if size expression exists */
            size_expr = lval_ptr->size;
            if( size_expr )
                {
                /* size expression exists - slices */
                if( num_dims > 1 )
                    {
                    /* get the last dimension */
                    size_expr = fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                                (CAST_OK E_TERM *)lval_ptr,
                                                fill_int_expr( ST_INTEGER, num_dims ) );
                
                    /* multiply by all dimensions except first */
                    for( i=num_dims-1; i>1; i-- )
                        {
                        size_expr = tree_typ( MULTIPLY_OP, ST_INTEGER, 0,
                                              size_expr,
                                              fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                                              (CAST_OK E_TERM *)lval_ptr,
                                                              fill_int_expr( ST_INTEGER, i )) );
                        }                                    
                    }
                else
                    {
                    /* one dimension - right subtree of the size contains the number of elements */
                    size_expr = size_expr->right;
                    }
                }
            else
                {
                /* size expression doesn't exist - we're dealing with a whole array */
                size_expr = fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                            (CAST_OK E_TERM *)lval_ptr,
                                            fill_int_expr( ST_INTEGER, num_dims));
                /* if number of dimensions > 1 multiply all dimensions except the first one */
                /* to get number of elements per channel */
                if( num_dims > 1 )
                    {
                    for( i=num_dims-1; i>1; i-- )
                        {
                        size_expr = tree_typ( MULTIPLY_OP, ST_INTEGER, 0,
                                              size_expr,
                                              fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                                              (CAST_OK E_TERM *)lval_ptr,
                                                              fill_int_expr( ST_INTEGER, i )) );
                        }
                    }
                }

            array_len->expr = size_expr;

            }
        else
            {
            /*
            ** Get the size of the array specified.
            */
            while (tmp_dim_ptr->next)
                {
                tmp_dim_ptr = tmp_dim_ptr->next;
                }
     
            array_size = (LWORD) (tmp_dim_ptr->hi);
            array_len    = fill_int_elist ( ST_LWORD, array_size );
            }
        }
    else
        {
        /* we've got a single variable */
        array_len = fill_int_elist( ST_LWORD, 1 );
        }

    
    /*****************************************************************/
    /* Build the READ_VAR command to the sms */
    /*****************************************************************/
    el_chan = fill_eterm_elist ( e_chan );
    /*
    ** don't need to use _RB opcodes, because although this apk broadcasts to
    ** all SMS pins, the readback portion only reads from the specific channels
    ** on the list (not all channels)
    */
    fp_chan = tsc_make_ch_pin_expr(el_chan, MAX_SMS_COUNT,
                                   SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                   SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    which_memory = fill_int_elist ( ST_WORD,  memIndex );
    //array_len    = fill_int_elist ( ST_LWORD, array_size );

    /** link the data to be shipped to TM **/
    which_memory->next = array_len;

    fp_data = fill_fp ( SMS_READ_MEM, which_memory );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);


    /*****************************************************************/
    /* Now build the command to the TC to read stuff back */
    /*****************************************************************/
    
  
    /* get all the array dimensions and push them one by one */
    dim_count = 0;
    walk_list = tsc_push_all_lval_array_dims ( arg_list, arg_list->arg.lval->typ.dim, &dim_count );

    /* Push the number of array dimensions */
    walk_list->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, dim_count ) );
    
    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, LWORD(IMMED) ) );

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;
    
    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */
   
    if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI)) 
        {
        /* calculate the array descriptor's offset */
        desc_off = lval_ptr->sym->offset - conf_descriptor_size( lval_ptr->sym->typ.dim );

        /* conformant array descriptor */
        walk_list->next  = fill_expr_arg( tsc_fill_int_expr(ST_LWORD, LWORD(desc_off)) );
        
        /* push flag - in case of regular array there'd be IMMED flag after channel data */
        /* zero for conformant, one for a slice */
        if( lval_ptr->sym->flags & ST_CONF_ARR )  
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(0)) );
        else 
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(1)) );
        
        /* advance pointer */
        walk_list = walk_list->next->next;
        }
      
    /* Push the channel set or word on the TC stack */
    walk_list->next = fill_expr_arg ( e_chan );

    /* Push the channel data type on the TC stack */
    walk_list->next->next =
        fill_expr_arg (
            tsc_fill_int_expr (
                ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ) ) );

    /* Create and set up a statement */
    s->cont = new_stmt();
    s->cont->s_type = PROC_CALL;

    /* Ship it! */
    fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);

    }

/*-h- PRIVATE VOID get_sms_read_pattern ( STMT *s) 
** 
**       *s      - the statement that is parsed
**       *e_chan - the channel number e_term
**
**  This routine carries out the rest of the parsing and packaging
**  for the stmt: 
**                                                                                                  Done in the TC
**                                                                                                  vvvvvvvvvvvvvv
**      read sms ltx_internal_use_only |wexpr     | pattern < str_expr > <str_expr> [ tone <wexpr>] into |fexpr  |
**                                     |set_expr  |                            
**                                     |list_expr |
**              
 * read sms  ltx_internal_use_only  |<wexpr>   | pattern <strexpr> <strexpr> [tone <wexpr>] into <fexpr>     
 *                                  |<setexpr> |                                                         
 *                                  |<listexpr>|                                                         
 *      
**              
*/
PRIVATE BOOL  get_sms_read_pattern(STMT *s, E_TERM *e_chan )
    {
    FP_LIST *fp_chan     = (FP_LIST *)NULL;
    FP_LIST *fp_data     = (FP_LIST *)NULL;
   
    E_LIST   *el_chan= (E_LIST *)   NULL;
    E_LIST   *e_patt_name= (E_LIST *)   NULL;
    E_LIST   *e_var_name = (E_LIST *)   NULL;
    E_LIST   *e_modifier = (E_LIST *)   NULL;
    E_LIST   *is_vd_data = (E_LIST *)   NULL;
    /* included to handle VD String for pattern member name */
    E_LIST   *is_vd_data_var = (E_LIST *)   NULL;

    E_TERM   *expr_ptr   = (E_TERM *)   NULL;

    ARG_LIST *arg_list;
    ARG_LIST *walk_list;    /* This term picks up the arg_list->next... term */
    LWORD    dim_count = 0; /* This counts the dimensions of the array */
    LVAL   *lval_ptr;

    /*****************************************************************/
    /* Build the READ_VAR command to the sms */
    /*****************************************************************/
    el_chan = fill_eterm_elist ( e_chan );
    /*
    ** don't need to use _RB opcodes, because although this apk broadcasts to
    ** all SMS pins, the readback portion only reads from the specific channels
    ** on the list (not all channels)
    */
    fp_chan = tsc_make_ch_pin_expr(el_chan, MAX_SMS_COUNT,
                                   SMS_CH_WORD, SMS_CH_SET,
                                   SMS_CH_LIST, SMS_VD_LIST,
                                   SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);
    
    /*
    ** if we parsed so far "read sms [] pattern"
    ** then we need "pattern_name" token now
    */
    e_patt_name = get_elist ( string_typ );
    
    /* Is this a VD string or a constant string? */
    if (e_patt_name->expr->e_type != L_SCON)
        {
        e_patt_name->flags = VD_DATA;
        is_vd_data    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* we got "pattern_name", now "var_name" */
    /* code changed to handle VD String and correct INTERNAL SOFTWARE ERROR at LED */
    e_var_name = get_elist ( string_typ );
    
    /* Is this a VD string or a constant string? */
    if (e_var_name->expr->e_type != L_SCON)
        {
        e_var_name->flags = VD_DATA;
        is_vd_data_var    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data_var    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }
    
    /* now optional tone number modifier, will return 0 if none */
    if ( found_id("tone"))
        e_modifier = fill_eterm_elist(get_expr ( word_typ, DEFAULT_TC ));
    else
        e_modifier = fill_int_elist(ST_WORD, 0);
  
    /* link the elists and build the function packet */
    /* links were changed to handle VD Strings for pattern member name */
    e_var_name->next =  e_modifier   ;
    is_vd_data_var->next = e_var_name;
    e_patt_name->next = is_vd_data_var   ;
    is_vd_data->next  = e_patt_name ;

    /* opcode changed to solve INTERNAL SOFTWARE ERROR at LED */
    fp_data = fill_fp ( SMS_READ_PATTERN_VD, is_vd_data );

   
    expr_ptr = fp_chan->elist->expr;

    /*
    ** NOTE: fill_ap_vd_write screws up the
    ** led 'dp_stmt' for SAPS for non-TC drivers
    */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);

    /*****************************************************************/
    /* Now build the command to the TC to read stuff back */
    /*****************************************************************/
    
    /* get the float array lval in an arg_list */
    need_id ( "into" );

    //arg_list = getf_lval_arg ( std_flt_array_typ, SCALAR );
    arg_list = getf_lval_arg ( std_flt_array_typ, SCALAR );
    /* get the pointer to the array's SYMBOL stucture */
    lval_ptr = arg_list->arg.lval;

    /* get all the array dimensions and push them one by one */
    dim_count = 0 ;
    walk_list =
        tsc_push_all_lval_array_dims(arg_list,
                                 arg_list->arg.lval->typ.dim, &dim_count);
   
    /* Push the number of array dimensions */
    walk_list->next =
        fill_expr_arg(tsc_fill_int_expr (ST_LWORD, dim_count));
    
    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next =
        fill_expr_arg(tsc_fill_int_expr(ST_LWORD, LWORD(IMMED)));

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;
        
    /* Push the channel set or word on the TC stack */
    walk_list->next = fill_expr_arg ( expr_ptr );

    /* Push the channel data type on the TC stack */
    walk_list->next->next =
        fill_expr_arg(tsc_fill_int_expr(ST_WORD,
            (LCOUNT)get_typ_const(expr_ptr->typ.base_typ)));

    /* Create and set up a statement */
    s->cont = new_stmt();
    s->cont->s_type = PROC_CALL;

    /* Ship it! */
    fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);
    return(YES);
    }


/*-h- PRIVATE BOOL get_sms_set_pattern (STMT *s, FP_LIST *fp_chan) 
** 
**  SYNTAX:
** 
**  set sms |wexpr    | patern <string> <VarName> [tone <Mod>] to |<fexpr>|
**          |set_expr |
**          |list_expr|
**                                               
**      action packet:   SMS_SET_PATTERN_VD
**
**              
 * set sms |<wexpr>   | pattern <strvar> <strexpr> [tone <strexpr>] to <fexpr>       
 *         |<setexpr> |                                                        
 *         |<listexpr>|                                                         
 *      
**              
*/
PRIVATE BOOL get_sms_set_pattern(STMT *s, FP_LIST *fp_chan)
    {
    FP_LIST *fp_data          = (FP_LIST *)NULL;

    E_LIST  *e_var_name       = (E_LIST *) NULL;  
    E_LIST  *e_patt_name      = (E_LIST *) NULL;
    E_LIST  *e_modifier       = (E_LIST *) NULL;
    E_LIST  *e_fval           = (E_LIST *) NULL;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;
    /* included to handle VD String for pattern member name */
    E_LIST   *is_vd_data_var = (E_LIST *)   NULL;

    E_LIST  *var_dim          = (E_LIST *) NULL;
    E_LIST  *is_vd_array      = (E_LIST *) NULL;
    DIM_LIST *dim_list_ptr    = NULL;
    LVAL    *lval_ptr         = NULL;
    WORD    nr_dims           = 0;
    BOOL    conformant;

 
    /*
    ** if we parsed so far "set sms [] pattern "
    ** then we need "pattern_name" token now
    */
    /* Get the variable name string */
    e_patt_name = get_elist ( string_typ );
    
    /* Is this a VD string or a constant string? */
    if (e_patt_name->expr->e_type != L_SCON)
        {
        e_patt_name->flags = VD_DATA;
        is_vd_data = fill_int_elist(ST_WORD, IS_VD_DATA);
        }
    else
        {
        is_vd_data = fill_int_elist(ST_WORD, NOT_VD_DATA);
        }

    /* we got "pattern_name", now "var_name" */
    /* code changed to handle VD String and correct INTERNAL SOFTWARE ERROR at LED */
    e_var_name = get_elist ( string_typ );
    
    /* Is this a VD string or a constant string? */
    if (e_var_name->expr->e_type != L_SCON)
        {
        e_var_name->flags = VD_DATA;
        is_vd_data_var    = fill_int_elist ( ST_WORD, IS_VD_DATA );
        }
    else
        {
        is_vd_data_var    = fill_int_elist ( ST_WORD, NOT_VD_DATA );
        }

    /* now optional tone number modifier, will return 0 if none */
    if ( found_id("tone"))
        e_modifier = fill_eterm_elist(get_expr ( word_typ, DEFAULT_TC ));
    else
        e_modifier = fill_int_elist(ST_WORD, 0);

    /* need to set it "to" smthng    */ 
    need(K_TO);

    /*
    ** old version:
    **
    ** e_fval =  fill_eterm_elist(get_expr ( float_typ, DEFAULT_TC ));
    */               

    /* new code for handling multisite */

    e_fval = get_elist_flg(flt_array_typ, SCALAR);

    /* If there are dimensions - this is an array */
    if ((dim_list_ptr = e_fval->expr->typ.dim))
        {
        if (!is_multisite_type(e_fval->expr->typ.base_typ))
            {
            p_error(GENERIC, "Only scalars and multisite scalars are allowed here");
            }

        /* try to find LVAL for this expression */
        lval_ptr = find_arr_lval(e_fval->expr);
                
        /* find number of dims and determine if it is a conformant */
        conformant = FALSE;
        nr_dims=0;
        for (;;)
            {
            ++nr_dims;
            /* hi field set to 0 or less - conformant */
            if( dim_list_ptr->hi <= ANY_HI )
                conformant = TRUE;
            /* break the loop if this is the last dimension */
            if( !dim_list_ptr->next ) break;

            /* proceed to the next dimension */
            dim_list_ptr = dim_list_ptr->next;                    
            }
                
        if (nr_dims > 1)
            {
            p_error(GENERIC, "Only scalars and multisite scalars are allowed here");
            }
  
        if (conformant)
            {                    
            p_error(GENERIC, "Conformant arrays are not allowed here");
            }
        else
            {
            /* regular array - get the dimension directly from DIM_LIST */
            var_dim = fill_int_elist(ST_LWORD, dim_list_ptr->hi);
            }
                
        e_fval->flags = VD_DATA; /* e_fval is a float array */
        is_vd_array = fill_int_elist(ST_WORD, IS_VD_DATA);

        var_dim->next = is_vd_array;
        is_vd_array->next = e_fval;
        }
    else
        {
        /* Scalar dimension is 0 */
        var_dim = fill_int_elist (ST_LWORD, 0 );
        var_dim->next = e_fval;
        }


#ifdef STUFF_FROM_SET_VAR    
    FP_LIST *fp_device        = (FP_LIST *)NULL;
    FP_LIST *fp_dist_data     = (FP_LIST *)NULL;
    FP_LIST *fp_chan          = (FP_LIST *)NULL;
    FP_LIST *fp_data          = (FP_LIST *)NULL;
    FP_LIST *fp_data_1        = (FP_LIST *)NULL;
    E_LIST  *loc_clk_rate     = (E_LIST *) NULL;
    E_LIST  *var_string       = (E_LIST *) NULL;
    E_LIST  *var_elist        = (E_LIST *) NULL;
    E_LIST  *var_dim          = (E_LIST *) NULL;
    E_LIST  *volt_fexpr       = (E_LIST *) NULL;
    E_LIST  *com_mode_fexpr   = (E_LIST *) NULL;
    E_LIST  *atten_fexpr      = (E_LIST *) NULL;
    E_LIST  *atten_units_expr = (E_LIST *) NULL;
    E_LIST  *src_meas         = (E_LIST *) NULL;
    E_LIST  *hr_dac           = (E_LIST *) NULL;
    E_LIST  *label            = (E_LIST *) NULL;
    E_LIST  *pattern_label_str= (E_LIST *) NULL;
    E_LIST  *action_number    = (E_LIST *) NULL;
    E_TERM  *register_expr    = (E_TERM *) NULL;
    WORD    src_meas_mode;
    WORD    hr_dac_mode;
    WORD    atten_units;
    E_LIST  *is_vd_data       = (E_LIST *) NULL;
    E_LIST  *is_vd_array      = (E_LIST *) NULL;
    DIM_LIST *dim_list_ptr    = NULL;
    WORD    nr_dims           = 0;
    E_TERM  *expr_ptr         = NULL;
    LVAL    *lval_ptr         = NULL;
    ARG_LIST *arg_list        = NULL;
    BOOL    read_flag         = FALSE;
    BOOL    ap_sent           = FALSE;
    BOOL    conformant;

    var_elist  = get_elist_flg ( flt_array_typ, SCALAR );

            /* If there are dimensions - this is an array */
            if ((dim_list_ptr = var_elist->expr->typ.dim))
                {
                /* try to find LVAL for this expression */
                lval_ptr = find_arr_lval( var_elist->expr );
                
                /* find number of dims and determine if it is a conformant */
                conformant = FALSE;
                nr_dims=0;
                for( ;; )
                    {
                    ++nr_dims;
                    /* hi field set to 0 or less - conformant */
                    if( dim_list_ptr->hi <= ANY_HI )
                        conformant = TRUE;
                    /* break the loop if this is the last dimension */
                    if( !dim_list_ptr->next ) break;

                    /* proceed to the next dimension */
                    dim_list_ptr = dim_list_ptr->next;                    
                    }
                
                if( nr_dims > 1 )
                    {
                    p_error(GENERIC, "Only a one-dimensional array allowed here");
                    }
  
                if( conformant )
                    {                    
                    if( ! lval_ptr )
                        {
                        /* we are unable to determine the size of the conformant array which doesn't have LVAL */
                        /* example - an array returned by a function call - e.g. fft( arr ) */
                        p_error( GENERIC, "The size of the Cadence array cannot be determined");
                        }
                    
                    /* check if size expresion exists */
                    if( ! lval_ptr->size )
                        {
                        /* if not get the dimension */
                        var_dim = fill_eterm_elist(
                                     fill_func_call( F_GET_DIM_SIZE, p_get_dim_size, ST_INTEGER, 0, 2,
                                                     (CAST_OK E_TERM *)lval_ptr,
                                                      fill_int_expr( ST_INTEGER, 1)));
                        }
                    else
                        {
                        /* if exists the right subtree contains the number of elements */
                        var_dim = fill_eterm_elist( lval_ptr->size->right );
                        }
                    }
                else
                    {
                    /* regular array - get the dimension directly from DIM_LIST */
                        var_dim = fill_int_elist (ST_LWORD, dim_list_ptr->hi);
                    }
                
                var_elist->flags  = VD_DATA; /* var_elist is a float array */
                is_vd_array       = fill_int_elist ( ST_WORD, IS_VD_DATA );
                }
             else
                {
                /* Scalar dimension is 1 */
                var_dim         = fill_int_elist (ST_LWORD, 1 );
                is_vd_array     = fill_int_elist ( ST_WORD, NOT_VD_DATA );
                }

            is_vd_data->next  = var_string;
            var_string->next  = is_vd_array;
            is_vd_array->next = var_dim;
            var_dim->next     = var_elist;                              

            fp_data  = fill_fp ( SMS_SET_VAR, is_vd_data );            
#endif /* STUFF_FROM_SET_VAR */            








/* old code resumes here */



    /* link the elists and build the function packet */

    /* links were changed to handle VD Strings for pattern member name */
    is_vd_data->next  = e_patt_name;
    e_patt_name->next = is_vd_data_var;
    is_vd_data_var->next = e_var_name;
    e_var_name->next  = e_modifier; 
    e_modifier->next  = var_dim;  /* var_dim already set to point to rest of float info */

    /* opcode changed to solve INTERNAL SOFTWARE ERROR at LED */
    fp_data = fill_fp(SMS_SET_PATTERN_VD, is_vd_data);

    /*
    ** NOTE: fill_ap_vd_write screws up the
    ** led 'dp_stmt' for SAPS for non-TC drivers
    */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
    return(YES);  
    }


/*-h- PRIVATE VOID get_sms_read_temperature (STMT *s, E_TERM *e_chan, WORD card_type)
**
**       *s      - the statement that is parsed
**       *e_chan - the channel number e_term
**     card_type - pin card (HEAD_CARD_T) or analog board (ANALOG_CARD_T)
**
**  This routine carries out the rest of the parsing and packaging
**  for the stmt:
**                                                                                          Done in the TC
**                                                                                          vvvvvvvvvvvvvv
**      read sms |wexpr     | |pin card     | temperature [delay <fexpr>] [average <wexpr>] into |fexpr  |
**               |set_expr  | |analog board |                                                    |farray |
**               |list_expr |
**
**              
*/
PRIVATE BOOL get_sms_read_temperature (STMT *s, E_TERM *e_chan, WORD card_type)
{
  FP_LIST *fp_chan     = (FP_LIST *) NULL;
  FP_LIST *fp_data     = (FP_LIST *) NULL;
  E_LIST   *el_chan    = (E_LIST  *) NULL;
  E_LIST   *el_var_str = (E_LIST  *) NULL;

  ARG_LIST *arg_list;
  ARG_LIST *walk_list;      /* This term picks up the arg_list->next... term */
  LWORD    dim_count   = 0; /* This counts the dimensions of the array */
  E_LIST  *e_modifier  = (E_LIST *) NULL;
  E_LIST  *e_delay     = (E_LIST *) NULL;
  E_LIST  *e_average   = (E_LIST *) NULL;
  LCOUNT  desc_off;
  LVAL   *lval_ptr;

  /*****************************************************************/
  /* Build the READ_VAR command to the sms */
  /*****************************************************************/
  el_chan = fill_eterm_elist (e_chan);
  /*
  ** don't need to use _RB opcodes, because although this apk broadcasts to
  ** all SMS pins, the readback portion only reads from the specific channels
  ** on the list (not all channels)
  */
  fp_chan = tsc_make_ch_pin_expr (el_chan, MAX_SMS_COUNT, SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                  SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

  e_modifier = fill_int_elist (ST_WORD, card_type);

  need_id ("temperature");

  if (found_id ("delay"))
    {
      e_delay = fill_eterm_elist (get_expr (float_typ, DEFAULT_TC));
    }
  else
    {
      e_delay = fill_flt_elist (ST_FLOAT, 0.0);
    }

  if (found_id ("average"))
    {
      e_average = fill_eterm_elist (get_expr (word_typ, DEFAULT_TC));
    }
  else
    {
      e_average = fill_int_elist (ST_WORD, 0);
    }

  e_delay->next  = e_average;
  e_modifier->next = e_delay;

  fp_data = fill_fp (SMS_TEMPERATURE_FUNC, e_modifier);

  /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
  fill_ap_vd_wrt (s, 4, fp_dev, fp_chan, fp_data, fp_end);

  /*****************************************************************/
  /* Now build the command to the TC to read stuff back */
  /*****************************************************************/

  /* get the float array lval in an arg_list */
  need_id ("into");
  arg_list = getf_lval_arg (std_flt_array_typ, SCALAR);

  /* get the pointer to the array's SYMBOL stucture */
  lval_ptr = arg_list->arg.lval;

  /* get all the array dimensions and push them one by one */
  dim_count = 0;
  walk_list = tsc_push_all_lval_array_dims (arg_list, arg_list->arg.lval->typ.dim, &dim_count);

  /* Push the number of array dimensions */
  walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, dim_count));

  /* Push on the IMMED flag so this can be read as a list at the TC */
  walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (IMMED)));

  /* advance walk_list pointer */
  walk_list = walk_list->next->next;

  /* if we deal with a conformant array - push the offset of the conformant array descriptor */
  /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */
  if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI)) 
    {
    /* calculate the array descriptor's offset */
    desc_off = lval_ptr->sym->offset - conf_descriptor_size (lval_ptr->sym->typ.dim);

    /* conformant array descriptor */
    walk_list->next  = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (desc_off)));

    /* push zero flag - in case of regular array there'd be IMMED flag after channel data */
    walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (0)));

    /* advance pointer */
    walk_list = walk_list->next->next;
    }
  
  /* Push the channel set or word on the TC stack */
  walk_list->next = fill_expr_arg (e_chan);

  /* Push the channel data type on the TC stack */
  walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ)));

  /* Create and set up a statement */
  s->cont = new_stmt();
  s->cont->s_type = PROC_CALL;

  /* Ship it! */
  fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);
  return (YES);
}

/*-h- PRIVATE VOID sms_read_test_register ( STMT *s, E_TERM *e_chan) 
** 
**       *s      - the statement that is parsed
**       *e_chan - the channel number e_term
**
**  This routine carries out the rest of the parsing and packaging
**  for the stmt: 
**                                                Done in the TC
**                                                vvvvvvvvvvvvvv
**      read sms |wexpr     | test register into |fexpr  |
**               |set_expr  |                    |farray |
**               |list_expr |
**
**              
 * read sms |<wexpr>   | test register into |<fexpr> |       
 *          |<setexpr> |                    |<farray>| 
 *          |<listexpr>|                                
 *      
**              
*/


PRIVATE BOOL  sms_read_test_register(STMT *s, E_TERM *e_chan)
    {
    FP_LIST *fp_chan     = (FP_LIST *) NULL;
    FP_LIST *fp_data     = (FP_LIST *) NULL;
    E_LIST   *el_chan    = (E_LIST  *) NULL;
    E_LIST   *el_var_str = (E_LIST  *) NULL;

    ARG_LIST *arg_list  ;
    ARG_LIST *walk_list ;    /* This term picks up the arg_list->next... term */
    LWORD    dim_count   = 0; /* This counts the dimensions of the array */
    E_LIST  *e_modifier  = (E_LIST *) NULL;
    LCOUNT  desc_off;
    LVAL   *lval_ptr;

    /*****************************************************************/
    /* Build the READ_VAR command to the sms */
    /*****************************************************************/
    el_chan = fill_eterm_elist ( e_chan );
    /*
    ** don't need to use _RB opcodes, because although this apk broadcasts to
    ** all SMS pins, the readback portion only reads from the specific channels
    ** on the list (not all channels)
    */
    fp_chan = tsc_make_ch_pin_expr(el_chan, MAX_SMS_COUNT,
                                   SMS_CH_WORD, SMS_CH_SET, SMS_CH_LIST, SMS_VD_LIST,
                                   SMS_CH_PIN, SMS_CH_PLIST, SMS_VD_PLIST);

    e_modifier = fill_int_elist(ST_WORD,0 ); 

    need_id("register");
   

    fp_data = fill_fp ( SMS_READ_TEST_REG, e_modifier );

    /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
    fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);

    /*****************************************************************/
    /* Now build the command to the TC to read stuff back */
    /*****************************************************************/
    
    /* get the float array lval in an arg_list */
    need_id ( "into" );

    arg_list = getf_lval_arg ( std_lwd_array_typ, SCALAR );

    /* get the pointer to the array's SYMBOL stucture */
    lval_ptr = arg_list->arg.lval;

    /* get all the array dimensions and push them one by one */
    dim_count = 0;
    walk_list = tsc_push_all_lval_array_dims ( arg_list, arg_list->arg.lval->typ.dim, &dim_count );

    /* Push the number of array dimensions */
    walk_list->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, dim_count ) );
    
    /* Push on the IMMED flag so this can be read as a list at the TC */
    walk_list->next->next = fill_expr_arg ( tsc_fill_int_expr (ST_LWORD, LWORD(IMMED) ) );

    /* advance walk_list pointer */
    walk_list = walk_list->next->next;

    /* if we deal with a conformant array - push the offset of the conformant array descriptor */
    /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */     
    if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI))   
      {
      /* calculate the array descriptor's offset */
      desc_off = lval_ptr->sym->offset - conf_descriptor_size( lval_ptr->sym->typ.dim );

      /* conformant array descriptor */
      walk_list->next  = fill_expr_arg( tsc_fill_int_expr(ST_LWORD, LWORD(desc_off)) );
        
      /* push flag - in case of regular array there'd be IMMED flag after channel data */
      /* zero for conformant, one for a slice */
      if( lval_ptr->sym->flags & ST_CONF_ARR )  
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(0)) );
      else 
            walk_list->next->next = fill_expr_arg( tsc_fill_int_expr (ST_LWORD, LWORD(1)) );
        
      /* advance pointer */
      walk_list = walk_list->next->next;
      }

    /* Push the channel set or word on the TC stack */
    walk_list->next = fill_expr_arg ( e_chan );

    /* Push the channel data type on the TC stack */
    walk_list->next->next =
        fill_expr_arg (
            tsc_fill_int_expr (
                ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ) ) );
    
    /* Create and set up a statement */
    s->cont = new_stmt();
    s->cont->s_type = PROC_CALL;

    /* Ship it! */
    fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);
    return (YES);
 }

/*-h- PRIVATE BOOL sms_set_test_register (STMT *s) 
** 
**  SYNTAX:
** 
**      set sms |wexpr    | test register to |<wexpr>|
**              |set_expr |            
**              |list_expr|            
**                                               
**      
**      action packet:   SMS_SET_PATTERN
**
**              
 * set sms |<wexpr>   | test register to <wexpr>       
 *         |<setexpr> |                           
 *         |<listexpr>|                           
 *      
**              
*/

PRIVATE BOOL sms_set_test_register(STMT *s, FP_LIST *fp_chan  )
    {
   
    FP_LIST *fp_data          = (FP_LIST *)NULL ;
    E_LIST  *e_modifier       = (E_LIST *) NULL ;
    //  E_LIST  *is_vd_data       = (E_LIST *) NULL ;

  
        need_id ("register" );
     
	e_modifier = fill_int_elist(ST_LWORD, 0);

         /* need to set it "to" smthng    */ 
         need(K_TO);

  
         e_modifier = fill_eterm_elist(get_expr ( lword_typ, DEFAULT_TC ));

         fp_data = fill_fp ( SMS_SET_TEST_REG,  e_modifier );
      
	 /* NOTE: fill_ap_vd_write screws up the led 'dp_stmt' for SAPS for non-TC drivers */
	 fill_ap_vd_wrt ( s, 4, fp_dev, fp_chan, fp_data, fp_end);
	 return(YES);  
    }

/*-h- PRIVATE VOID sms_set_ltx_internal_use_only (STMT *s, FP_LIST *fp_chan)
**  SYNTAX:
** 
**      set sms [|wexpr     |] ltx_internal_use_only [delay <fexpr>] |w_adr | <lexpr> to |<wexpr> |
**               |set_expr  |                                        |l_adr |            |<lexpr> |
**               |list_expr |                                        |f_adr |            |<fexpr> |
**                                                                   |d_adr |            |<dexpr> |
**                                                                                       |<warray>|
**                                                                                       |<larray>|
**                                                                                       |<farray>|
**                                                                                       |<darray>|
**      
**      action packet: SMS_SET_REG or SMS_SET_LTX_INTERN
**
**              
 * set sms [|<wexpr>   |] ltx_internal_use_only [delay <fexpr>] |w_adr| <lexpr> to |<wexpr> |      
 *          |<setexpr> |                                        |l_adr|            |<lexpr> |
 *          |<listexpr>|                                        |f_adr|            |<fexpr> |
 *                                                              |d_adr|            |<dexpr> |
 *                                                                                 |<warray>|
 *                                                                                 |<larray>|
 *                                                                                 |<farray>|
 *                                                                                 |<darray>| 
**              
*/

PRIVATE VOID sms_set_ltx_internal_use_only (STMT *s, FP_LIST *fp_chan)
{
  if (NULL == fp_chan)
    {
      // no channel specified (original syntax - prior LTXun09978)
      tsc_form_set_adr (s);
    }
  else
    {
      FP_LIST  *fp_data      = (FP_LIST *)  NULL;
      E_LIST   *e_type       = (E_LIST *)   NULL;
      E_LIST   *e_address    = (E_LIST *)   NULL;
      E_LIST   *e_val        = (E_LIST *)   NULL;
      E_LIST   *var_dim      = (E_LIST *)   NULL;
      E_LIST   *vd_array     = (E_LIST *)   NULL;
      E_LIST   *e_delay      = (E_LIST *)   NULL;
      E_TERM   *expr_ptr     = (E_TERM *)   NULL;
      ARG_LIST *arg_list     = (ARG_LIST *) NULL;
      DIM_LIST *dim_list_ptr = (DIM_LIST *) NULL;
      LVAL     *lval_ptr     = (LVAL *)     NULL;
      WORD     nr_dims       = 0;
      BOOL     conformant    = FALSE;
      TDEF     arrayType;
      E_TERM   *e_t;

      /* check for syntax */
      if (found_id ("delay"))
        {
          e_delay = fill_eterm_elist (get_expr (float_typ, DEFAULT_TC));
        }
      else // default to 0.0 seconds
        {
          e_delay = fill_flt_elist (ST_FLOAT, 0.0);
        }

      if (found_id ("w_adr"))
        {
          arrayType = wd_array_typ;
        }
      else if (found_id ("l_adr"))
        {
          arrayType = lwd_array_typ;
        }
      else if (found_id ("f_adr"))
        {
          arrayType = flt_array_typ;
        }
      else if (found_id ("d_adr"))
        {
          arrayType = dbl_array_typ;
        }
      else
        {
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'w_adr', 'l_adr', 'f_adr' or 'd_adr'");
        }

      e_type        = fill_int_elist (ST_LWORD, get_typ_const (arrayType.base_typ));
      e_delay->next = e_type;
      e_address     = fill_eterm_elist (get_expr (lword_typ, DEFAULT_TC));
      e_type->next  = e_address;

      need (K_TO);

      e_val = get_elist_flg (arrayType, SCALAR);

      /* If there are dimensions - this is an array */
      if ((dim_list_ptr = e_val->expr->typ.dim))
        {
          /* try to find LVAL for this expression */
          lval_ptr = find_arr_lval (e_val->expr);

          /* find number of dims and determine if it is a conformant */
          for (;;)
            {
              nr_dims++;

              /* hi field set to 0 or less - conformant */
              if (dim_list_ptr->hi <= ANY_HI) conformant = TRUE;

              /* break the loop if this is the last dimension */
              if (!dim_list_ptr->next) break;

              /* proceed to the next dimension */
              dim_list_ptr = dim_list_ptr->next;
            }
                
          if (nr_dims > 1)
            {
              p_error (GENERIC, "Only scalars and one-dimensional arrays are allowed here");
            }
  
          if (conformant)
            {
              p_error (GENERIC, "Conformant arrays are not allowed here");
            }

          /* regular array - get the dimension directly from DIM_LIST */
          var_dim = fill_int_elist (ST_LWORD, dim_list_ptr->hi);

          e_val->flags = VD_DATA; /* e_val is an array */

          vd_array = fill_int_elist (ST_WORD, IS_VD_DATA);
          vd_array->next = e_val;

          var_dim->next = vd_array;
        }
      else
        {
          /* Scalar dimension is 0 */
          var_dim = fill_int_elist (ST_LWORD, 0);
          var_dim->next = e_val;
        }

      e_address->next = var_dim;
      e_t = (E_TERM *)calloc(1, sizeof(E_TERM));
      memcpy(e_t, fp_chan->elist->expr, sizeof(E_TERM)); 
      fp_data = fill_fp (SMS_SET_LTX_INTERN, e_delay);
      fill_ap_vd_wrt (s, 4, fp_dev, fp_chan, fp_data, fp_end);
      /* F_WAIT_SMS_AP_DONE - wait_sms_ap_done was modified to handle
       * multisite, as a result this was added to be compatible
       */
      /* push the multisite flag on stack */
      arg_list = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, 0));

      /* get channel expression */
      expr_ptr = e_t;

      /* push channel set on the TC stack */
      arg_list->next = fill_expr_arg (expr_ptr);

      /* push the channel data type o the TC stack */
      arg_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, (LCOUNT) get_typ_const (expr_ptr->typ.base_typ)));

      /* set up a statement */
      s->cont = new_stmt();
      s->cont->s_type = PROC_CALL;

      /* engage ! */
      fill_proc_call (s->cont, F_WAIT_SMS_AP_DONE, no_typ, arg_list);
    }
}

/*-h- PRIVATE VOID sms_set_ltx_internal_use_only_baseline (STMT *s, FP_LIST *fp_chan)
**  SYNTAX:
** 
**      set sms [|wexpr     |] ltx_internal_use_only baseline to |<wexpr> |
**               |set_expr  |                                    |<warray> |
**               |list_expr |
**      
**      action packet: SMS_SET_LTX_BASELINE
**
 * set sms [|wexpr     |] ltx_internal_use_only baseline to |<wexpr> |
 *          |set_expr  |                                    |<warray> |
 *          |list_expr |
 *
**
*/

PRIVATE VOID sms_set_ltx_internal_use_only_baseline (STMT *s, FP_LIST *fp_chan)
{
  FP_LIST  *fp_data      = (FP_LIST *)  NULL;
  E_LIST   *e_val        = (E_LIST *)   NULL;
  E_LIST   *var_dim      = (E_LIST *)   NULL;
  E_LIST   *vd_array     = (E_LIST *)   NULL;
  E_TERM   *expr_ptr     = (E_TERM *)   NULL;
  ARG_LIST *arg_list     = (ARG_LIST *) NULL;
  DIM_LIST *dim_list_ptr = (DIM_LIST *) NULL;
  LVAL     *lval_ptr     = (LVAL *)     NULL;
  WORD     nr_dims       = 0;
  BOOL     conformant    = FALSE;
  E_TERM   *e_t;

  /* check for syntax */
  need ( K_TO );

  e_val = get_elist_flg (wd_array_typ, SCALAR);

  /* If there are dimensions - this is an array */
  if ((dim_list_ptr = e_val->expr->typ.dim))
    {
      /* try to find LVAL for this expression */
      lval_ptr = find_arr_lval (e_val->expr);

      /* find number of dims and determine if it is a conformant */
      for (;;)
        {
          nr_dims++;

          /* hi field set to 0 or less - conformant */
          if (dim_list_ptr->hi <= ANY_HI) conformant = TRUE;

          /* break the loop if this is the last dimension */
          if (!dim_list_ptr->next) break;

          /* proceed to the next dimension */
          dim_list_ptr = dim_list_ptr->next;
        }

      if (nr_dims > 1)
        {
          p_error (GENERIC, "Only scalars and one-dimensional arrays are allowed here");
        }

      if (conformant)
        {
          p_error (GENERIC, "Conformant arrays are not allowed here");
        }

      /* regular array - get the dimension directly from DIM_LIST */
      var_dim = fill_int_elist (ST_LWORD, dim_list_ptr->hi);

      e_val->flags = VD_DATA; /* e_val is an array */

      vd_array = fill_int_elist (ST_WORD, IS_VD_DATA);
      vd_array->next = e_val;

      var_dim->next = vd_array;
    }
  else
    {
      /* Scalar dimension is 0 */
      var_dim = fill_int_elist (ST_LWORD, 0);
      var_dim->next = e_val;
    }

  e_t = (E_TERM *)calloc(1, sizeof(E_TERM));
  memcpy(e_t, fp_chan->elist->expr, sizeof(E_TERM));
  fp_data  = fill_fp (SMS_SET_LTX_BSL, var_dim);
  fill_ap_vd_wrt (s, 4, fp_dev, fp_chan, fp_data, fp_end);

  /* F_WAIT_SMS_AP_DONE - wait_sms_ap_done was modified to handle
   * multisite, as a result this was added to be compatible
   */
  /* push the multisite flag on stack */
  arg_list = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, 0));
  /* get channel expression */
  expr_ptr = e_t;

  /* push channel set on the TC stack */
  arg_list->next = fill_expr_arg (expr_ptr);

  /* push the channel data type o the TC stack */
  arg_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, (LCOUNT) get_typ_const (expr_ptr->typ.base_typ)));

  /* set up a statement */
  s->cont = new_stmt();
  s->cont->s_type = PROC_CALL;

  /* engage ! */
  fill_proc_call (s->cont, F_WAIT_SMS_AP_DONE, no_typ, arg_list);
}

/*-h- PRIVATE VOID sms_read_ltx_internal_use_only (STMT *s, E_TERM *e_chan)
**
**  SYNTAX:
** 
**      read sms [|wexpr     |] ltx_internal_use_only [delay <fexpr> [average <iexpr>]] |w_adr | <lexpr> [ with serial address <wexpr> ] into |<wexpr> |
**                |set_expr  |                                                          |l_adr |                                              |<lexpr> |
**                |list_expr |                                                          |f_adr |                                              |<fexpr> |
**                                                                                      |d_adr |                                              |<dexpr> |
**                                                                                                                                            |<warray>|
**                                                                                                                                            |<larray>|
**                                                                                                                                            |<farray>|
**                                                                                                                                            |<darray>|
**
**       action packet: SMS_READ_LTX_INTERN
**        
 * read sms [|<wexpr>   |] ltx_internal_use_only [delay <fexpr> [average <intexpr>]] |w_adr| <lexpr> [ with serial address <wexpr> ] into |<wexpr> |      
 *           |<setexpr> |                                                            |l_adr|                                              |<lexpr> |
 *           |<listexpr>|                                                            |f_adr|                                              |<fexpr> |
 *                                                                                   |d_adr|                                              |<dexpr> |
 *                                                                                                                                        |<warray>|
 *                                                                                                                                        |<larray>|
 *                                                                                                                                        |<farray>|
 *                                                                                                                                        |<darray>|
**              
*/

PRIVATE VOID sms_read_ltx_internal_use_only (STMT *s, E_TERM *e_chan)
{
  if (NULL == e_chan)
    {
      // no channel specified (original syntax - prior LTXun09978)
      tsc_form_read_adr (s);
    }
  else
    {
      /****************************************************/
      /* Build the SMS_READ_LTX_INTERN command to the sms */
      /****************************************************/

      FP_LIST  *fp_chan     = (FP_LIST *) NULL;
      FP_LIST  *fp_data     = (FP_LIST *) NULL;
      E_LIST   *e_type      = (E_LIST *)  NULL;
      E_LIST   *e_address   = (E_LIST *)  NULL;
      E_LIST   *e_delay     = (E_LIST *)  NULL;
      E_LIST   *e_average   = (E_LIST *)  NULL;
      E_LIST   *e_ret_type  = (E_LIST *)  NULL;
      E_LIST   *e_serial_address = (E_LIST *)  NULL;
      TDEF     valueType;
      TDEF     retValueType = { ST_NONE, 0x0, 0x0};

      /* check for syntax */
      if (found_id ("delay"))
        {
          e_delay = fill_eterm_elist (get_expr (float_typ, DEFAULT_TC));

          if (found_id ("average"))
            {
              e_average = fill_eterm_elist (get_expr (integer_typ, DEFAULT_TC));
            }
          else if (found_id ("w_avg"))
            {
              retValueType = wd_array_typ;
              e_average = fill_eterm_elist (get_expr (integer_typ, DEFAULT_TC));
            }
          else if (found_id ("l_avg"))
            {
              retValueType = lwd_array_typ;
              e_average = fill_eterm_elist (get_expr (integer_typ, DEFAULT_TC));
            }
          else if (found_id ("f_avg"))
            {
              retValueType = flt_array_typ;
              e_average = fill_eterm_elist (get_expr (integer_typ, DEFAULT_TC));
            }
          else if (found_id ("d_avg"))
            {
              retValueType = dbl_array_typ;
              e_average = fill_eterm_elist (get_expr (integer_typ, DEFAULT_TC));
            }
          else // default = 1 read
            {
              e_average = fill_int_elist (ST_INTEGER, 1);
            }
        }
      else // default = no delay and 1 read
        {
          e_delay = fill_flt_elist (ST_FLOAT, 0.0);
          e_average = fill_int_elist (ST_INTEGER, 1);
        }

      e_delay->next = e_average;

      if (found_id ("w_adr"))
        {
          valueType = wd_array_typ;
        }
      else if (found_id ("l_adr"))
        {
          valueType = lwd_array_typ;
        }
      else if (found_id ("f_adr"))
        {
          valueType = flt_array_typ;
        }
      else if (found_id ("d_adr"))
        {
          valueType = dbl_array_typ;
        }
      else
        {
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'w_adr', 'l_adr', 'f_adr' or 'd_adr'");
        }

      // pre LTXun14198 will not have retValueType.base_typ set, 
      // just set it equal to valueType  
      if ( ST_NONE == retValueType.base_typ )
        {
          retValueType = valueType;
        }

      e_type          = fill_int_elist (ST_LWORD, get_typ_const (valueType.base_typ));
      e_average->next = e_type;

      e_address    = fill_eterm_elist (get_expr (lword_typ, DEFAULT_TC));
      e_type->next = e_address;

      if ( found_id ("with") )
        {
          need_id ("serial");
          need_id ("address");

          e_serial_address = get_elist ( word_typ );
        }
      else
        {
          e_serial_address = fill_int_elist (ST_WORD, 0x0000);
        }


      e_ret_type      = fill_int_elist (ST_LWORD, get_typ_const (retValueType.base_typ));
      e_address->next = e_ret_type;

      e_ret_type->next = e_serial_address;

      fp_data = fill_fp (SMS_READ_LTX_INTERN_1, e_delay);
      fp_chan = tsc_make_ch_pin_expr (fill_eterm_elist (e_chan), MAX_SMS_COUNT, SMS_CH_WORD,
                                      SMS_CH_SET,                SMS_CH_LIST,   SMS_VD_LIST,
                                      SMS_CH_PIN,                SMS_CH_PLIST,  SMS_VD_PLIST
                                     );

      fill_ap_vd_wrt (s, 4, fp_dev, fp_chan, fp_data, fp_end);
      sms_read_array (s, e_chan, retValueType);
    }
}

/*-h- PRIVATE VOID sms_read_ltx_internal_use_only_baseline (STMT *s, E_TERM *e_chan)
**  SYNTAX:
** 
**      read sms [|wexpr     |] ltx_internal_use_only baseline into |<warray>|
**               |set_expr  |
**               |list_expr |
**      
**      action packet: SMS_READ_LTX_BSL
**
 * read sms [|wexpr     |] ltx_internal_use_only baseline into |<warray>|
 *           |set_expr  |
 *           |list_expr |
 *
**
*/

PRIVATE VOID sms_read_ltx_internal_use_only_baseline (STMT *s, E_TERM *e_chan)
{
  FP_LIST  *fp_chan     = (FP_LIST *) NULL;
  FP_LIST  *fp_data     = (FP_LIST *) NULL;

  fp_data = fill_fp (SMS_READ_LTX_BSL, NULL);
  fp_chan = tsc_make_ch_pin_expr (fill_eterm_elist (e_chan), MAX_SMS_COUNT, SMS_CH_WORD,
                                  SMS_CH_SET,                SMS_CH_LIST,   SMS_VD_LIST,
                                  SMS_CH_PIN,                SMS_CH_PLIST,  SMS_VD_PLIST);

  fill_ap_vd_wrt (s, 4, fp_dev, fp_chan, fp_data, fp_end);
  sms_read_array (s, e_chan, wd_array_typ);
}

/*-h- PRIVATE VOID sms_read_array (STMT *s, E_TERM *e_chan, LWORD arrayType)
** 
**       *s        - the statement that is parsed
**       *e_chan   - the channel number e_term
**       arrayType - type of array
**
**  This routine carries out the syntax:
**
**                   ... into <array>
**
**              
**              
*/
PRIVATE VOID sms_read_array (STMT *s, E_TERM *e_chan, TDEF arrayType)
{
  ARG_LIST *arg_list;
  ARG_LIST *walk_list;
  LVAL     *lval_ptr;
  LWORD    dim_count;
  LCOUNT   desc_off;

  /**************************************************/
  /* Build the command to the TC to read stuff back */
  /**************************************************/

  /* get the array lval in an arg_list */
  need_id ("into");
  arg_list = getf_lval_arg (arrayType, SCALAR);

  /* get the pointer to the array's SYMBOL stucture */
  lval_ptr = arg_list->arg.lval;

  /* get all the array dimensions and push them one by one */
  dim_count = 0;
  walk_list = tsc_push_all_lval_array_dims (arg_list, arg_list->arg.lval->typ.dim, &dim_count);

  /* Push the number of array dimensions */
  walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, dim_count));

  /* Push on the IMMED flag so this can be read as a list at the TC */
  walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (IMMED)));

  /* advance walk_list pointer */
  walk_list = walk_list->next->next;

  /* if we deal with a conformant array - push the offset of the conformant array descriptor */
  /* and a zero flag (to help bif recognize that conformant array has been passed to the syntax */
  if ((lval_ptr->typ.dim) && (lval_ptr->typ.dim->hi <= ANY_HI)) 
    {
      /* calculate the array descriptor's offset */
      desc_off = lval_ptr->sym->offset - conf_descriptor_size (lval_ptr->sym->typ.dim);

      /* conformant array descriptor */
      walk_list->next  = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (desc_off)));

      /* push zero flag - in case of regular array there'd be IMMED flag after channel data */
      walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (0)));

      /* advance pointer */
      walk_list = walk_list->next->next;
    }
    
  /* Push the data type on the TC stack */
  walk_list->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, (LWORD) get_typ_const (arrayType.base_typ)));

  /* push data type flag */

  walk_list->next->next = fill_expr_arg (tsc_fill_int_expr (ST_LWORD, LWORD (DATA_TYPE_FLAG)));
  
  /* Push the channel set or word on the TC stack */
  walk_list->next->next->next = fill_expr_arg (e_chan);

  /* Push the channel data type on the TC stack */
  walk_list->next->next->next->next = fill_expr_arg (tsc_fill_int_expr (ST_WORD, (LCOUNT) get_typ_const (e_chan->typ.base_typ)));

  /* Create and set up a statement */
  s->cont = new_stmt();
  s->cont->s_type = PROC_CALL;

  /* Ship it! */
  fill_proc_call (s->cont, F_READ_SMS_ARRAY, no_typ, arg_list);
}


