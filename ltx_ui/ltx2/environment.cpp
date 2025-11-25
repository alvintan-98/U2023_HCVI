/*******************************************************************************
** Environment.c - environment statements 
**
**          Copyright 1988 - 1995, LTX Corporation
**
**  REVISION HISTORY: (Most Recent First)
**
**  98-04-28    cheil   Added mclk syntax.
**  97-07-31    rice    Added RF3G support.
**  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.   
**  95-07-25    jfs     Added handling of stat_name and stat_size fields in
**                          CADENCE_DRIVER_TABLE in new_tm_env. SPR 6975.
**  95-07-17    bkd     Added TM_TMUX to new_tm_env().
**  01-Mar-94   alski   Changed new_lcalloc to calloc.
**  27-Jan-94   judd    Removed unnecessary #includes.
**  92-Feb-05   RTP     Removed vms8_mode_dispatch, vms20_mode_dispatch,
**                      vms8_cal_dispatch, and vms20_cal_dispatch
**  12-10-91    HCM     Added rf02_dispatch, RF02 (as Cadence Driver), and RF02_1
**                      & RF02_2 as a driver (like UTMs).
**  10-31-91    EYM     Casted arg 2 in add_ptrlist();
**  10-18-91    HCM     Added WBS support
**  10-07-91    DRE     Extended "use stmt" for LASER in parse_use_stmt and
**                      use_hdwr_use. Added global variable "laser_type".
**  04-30-91    RTP     Set ENV_CAD_ARYS flag in vms20_read_as_volts
**  04-24-91    RTP     Added vms8_read_as_volts, vms20_read_as_volts
**  04-02-91    RTP     Added vms8_mode_dispatch, vms20_mode_dispatch,
**                      vms8_cal_dispatch, and vms20_cal_dispatch
**                      separate but equal dispatch routines for vms8 and vms20
**  03-26-91    RTP     Return FLOAT from vms_cal_dispatch and vms_mode_dispatch
**  03-15-91    RTP     Added vms_cal_dispatch and vms_mode_dispatch as cadence 
**                      calling cadence functions.  vms_cal_dispatch is temporary!
**  02-27-91    FLB     Changed routine parse_use_stmt to not alter the value of
**                          ap_set_size in case where dev=TM_ANALOG_PIN since it sets 
**                          the size used in action packets such that a program can't 
**                          pass a large chan into a module using fewer pins.
**  02-15-90    FLB     Changed the "use stmt" for TH_MATRIX back to optional.
**                          They were meant to be optional only in release 4.0 as a
**                          swing into requiring them in release 4.1, but release 4.0 is
**                          not going out to the general public so the change will wait
**                          a little while longer before becomming required.
**  01-14-90    pk      include ap.h, fix setting of ap_set_size in parse_use_stmt()
**  12-13-90    EYM     Converted into C++
**  10-03-90    FLB     Made the "use stmt" for LASER and TH_MATRIX no longer optional.
**                          They were meant to be optional only in release 4.0 as a
**                          swing into requiring them in release 4.1.
**  08-03-90  YUR&ALEX  Linked statements refering to ap1 ... ap16, to the ap 
**                      rather than the device stated, in routine "use_ap_stmt()".
**  08-02-90  YUR&ALEX  Initialized in the global TM_ENV table the entries of
**                      ap1 through ap16 with that of ap in "use_hdwr_use()".
**                      Initialized flags for ap1 through ap16 in TM_ENV table
**                      in "new_tm_env()"
**  08-01-90    YUR     Set "ap_set_size" in routine "parse_use_stmt()" to size
**                      specified by user in "use ap[...]" statement.
**  07-11-90    NDG     Allow constant expressions as filenames in use module
**  07-03-89    ALEX    Made the "use stmt" for LASER and TH_MATRIX optional.
**  05-16-89    ALEX    Added LASER and TH_MATRIX as drivers.
**  07-26-89    ALEX    Added RF01_1 and RF01_2 as a driver (like UTMs).
**  07-19-89    ALEX    Added code for parsing the Pacemaker use stmt with
**                      additional options "event", "event, counters",
**                      "event, clock gen", "event, clock gen, counters"),
**                      "event, counters, clock gen". ALSO
**                      changed the following non-standard partial member
**                      references to conform to standard C : "expr->value.set.setlen"
**                      to "expr->value.vals.set.setlen", "curval.id" to "curval.vals.id",
**                      and "s->mod_decl" to "s->typ.mod_decl".
**  07-13-89   ALEX/FLB Added RF01_? to routines parse_use_stmt and use_hdwr_use
**                          and made them require 'use' statements.
**  07-11-89   ALEX/JFS Added RF01_1, _2 to UTM statements
**	06-26-89	JTM		Added RF01 as a CADENCE driver
**  11-21-88    JFS     Implemented the short-apk to cookie feature.
**  08-04-88    JFS     altered `parse_use_stmt' not to push back L_EOL on pm and ms, since
**                          found () now does that for L_EOL automatically.
********************************************************************************
*/
  
#include "include/ltx_std.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "util/ltx_trans_path.h"
#include "include/streq.h"
#include "include/symbol.h" 
#include "include/lex.h"
#include "include/ltx2.h" 
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/ptrlist.h"
#include "include/globals.h"
#include "include/environment.h"
#include "include/tm_types.h"
#include "include/tm_cookie_enable.h"
#include "include/ap.h"
#include "include/laser_opcodes.h"
#include "include/func_tab.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/teststmts.h"
#include "include/subs.h"
#include "include/strlib.h"
#include "include/cedsubs.h"
#include "include/panic.h"
/*  These next files are for CCC Drivers supporting status displays */
#include "include/rf01_status.h"
#include "include/rf02_status.h"



/*-----------------------------------------------------------------------------*/

EXPORT ENV_TAB *tm_env = NULL;      /* current tm environment */

EXPORT CADENCE_DRIVER_TABLE cadence_driver_tab[] = 
	{
	{ TM_RF01, TM_RF01_1, TM_RF01_2, 0, "rf01_dispatch", "rf01_status",  sizeof (RF01_STATUS),
          {ST_FLOAT/*, NULL*/}, 10,10,10,10 },
	{ TM_RF02, TM_RF02_1, TM_RF02_2, 0, "rf02_dispatch", "rf02_status",  sizeof (RF02_STATUS),
          {ST_FLOAT/*, NULL*/}, 10,10,10,10 },
	{ TM_SET_DP_VMS8_MODE, 0, 0, 0,     "vms8_mode_dispatch", NULL, 0, 
          {ST_FLOAT/*, NULL*/}, 10,10,10,10 },
	{ TM_SET_DP_VMS20_MODE, 0, 0, 0,    "vms20_mode_dispatch", NULL, 0, 
          {ST_FLOAT/*, NULL*/}, 10,10,10,10 },
	{ TM_WBS, 0, 0, 0,                   "wbs_dispatch",        NULL, 0,
          {ST_FLOAT/*, NULL*/}, 10,10,10,10 },
	};
EXPORT WORD laser_type;         /* laser type in use, LX85_TYPE or LX100_TYPE */


/*******************************************************************************
 *  GLOBAL ROUTINES
 *******************************************************************************
 */


/*-h-   ENV_TAB *new_tm_env () .................................................
** 
**      new_tm_env creates and initializes a TM environment array.  It
**      is necessary to mark those TMs that require use statements,
**      and to mark those TMs which can accept cookies in place of short
**      action packets.  It is necessary to mark CADENCE drivers as 
**      such
**
** REVISION HISTORY:         
**
**  95-07-17    bkd     Added TM_TMUX.
**  10-Jan-92   HCM     Added RF02 (Cadence Driver) and RF02_1 & RF02_2 (like UTMs).
**  02-Aug-90 YUR&ALEX  Initialized flags for ap1 through ap16 in TM_ENV table
**                      in "new_tm_env()".
**  03-Jul-89   ALEX    Made the "use stmt" for LASER and TH_MATRIX optional.
**  16-May-89   ALEX    Added LASER and TH_MATRIX as drivers.
**  26-Jul-89   ALEX    Added RF01_1 and RF01_2 as a driver (like UTMs).
**  26-Jun-89   JTM     Added RF01 as a CADENCE driver
**  21-Nov-88   JFS     Enabled the short-apk to cookie feature.
**  08-JUL-88   JTM     digital statements do not need to be re-parsed when an
**                      ENVIRONMENT error occurs.
**..............................................................................
*/ 
ENV_TAB *new_tm_env ()
    { 
    FAST ENV_TAB    *local_tm_env;
    FAST WORD        init_flags; 
    FAST WORD        special; 

    local_tm_env = (ENV_TAB *) calloc (MAX_TM, sizeof (ENV));

    init_flags = special = ENV_TRACK_STMTS; 

    if (force_use_stmts)         init_flags |= ENV_USE_REQ;
                                                         
    (*local_tm_env)[TM_RF01].flags                = ENV_TRACK_STMTS | ENV_CADENCE;
    (*local_tm_env)[TM_RF02].flags                = ENV_TRACK_STMTS | ENV_CADENCE;

    (*local_tm_env)[TM_SET_DP_VMS8_MODE ].flags   = ENV_TRACK_STMTS | ENV_CADENCE;
    (*local_tm_env)[TM_SET_DP_VMS20_MODE].flags   = ENV_TRACK_STMTS | ENV_CADENCE;

    (*local_tm_env)[TM_WBS].flags                 = ENV_TRACK_STMTS | ENV_CADENCE;

    (*local_tm_env)[TM_LASER].flags      = init_flags;
    (*local_tm_env)[TM_TH_MATRIX].flags  = special;
    (*local_tm_env)[TM_TMUX].flags       = special;
    (*local_tm_env)[TM_SMS_DIST].flags  = special;

    /* The SMS should work like any other tm driver except no 'use' stmt is required.*/
    (*local_tm_env)[TM_SMS_1].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_2].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_3].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_4].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_5].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_6].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_7].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_8].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_9].flags  = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_10].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_11].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_12].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_13].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_14].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_15].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS_16].flags = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_SMS].flags    = special  | (SMS_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);
                                                              

    /* TM's requiring use statements */
    (*local_tm_env)[TM_ANALOG_PIN].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_1].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_2].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_3].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_4].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_5].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_6].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_7].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_8].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_9].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_10].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_11].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_12].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_13].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_14].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_15].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_ANALOG_PIN_16].flags = init_flags 
                                    | (AP_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_CBITS].flags      = init_flags
                                    | (CBITS_COOKIE_ENABLE ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_DPC].flags        = init_flags
                                    | (DPC_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_DPS].flags        = init_flags
                                    | (DPS_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_DC100].flags      = special
                                    | (DPS_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_MS].flags         = init_flags
                                    | (MS_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_PACEMAKER].flags  = init_flags
                                    | (PM_COOKIE_ENABLE    ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_MCLK].flags       = special
                                    | (MCLK_COOKIE_ENABLE  ? ENV_COOKIE_OK : 0);

    /*  PH CTRL does not require a use statement
     */
    (*local_tm_env)[TM_PH_CONTROL].flags = (PH_COOKIE_ENABLE ? ENV_COOKIE_OK : 0);

    (*local_tm_env)[TM_PVI].flags        = init_flags
                                    | (PVI_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_TMU].flags        = init_flags
                                    | (TMU_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
    (*local_tm_env)[TM_RF3G].flags       = init_flags
                                    | (RF3G_COOKIE_ENABLE   ? ENV_COOKIE_OK : 0);
                                                              
    /*  NOTE: init_flags changed here to speed processing of UTMs.  DO THEM LAST.
     */
    init_flags |= (UTM_COOKIE_ENABLE ? ENV_COOKIE_OK : 0);

    (*local_tm_env)[TM_USER_TM_1].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_2].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_3].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_4].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_5].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_6].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_7].flags  = init_flags;
    (*local_tm_env)[TM_USER_TM_8].flags  = init_flags;

    (*local_tm_env)[TM_RF01_1].flags     = init_flags;
    (*local_tm_env)[TM_RF01_2].flags     = init_flags;  

    (*local_tm_env)[TM_RF02_1].flags     = init_flags;
    (*local_tm_env)[TM_RF02_2].flags     = init_flags;

    (*local_tm_env)[TM_ANALOG_PIN].flags |= ENV_PARSE_CHNG; 
    (*local_tm_env)[TM_DPS].flags        |= ENV_PARSE_CHNG;
    (*local_tm_env)[TM_SMS].flags        |= ENV_PARSE_CHNG; 

/* JTM 08-JUL-88
 *    (*local_tm_env)[TM_DPC].flags        |= ENV_PARSE_CHNG;
 */

    return (local_tm_env);
    }
    

/*-h-   VOID    check_cadence_dev (s, dev) .....................................
**
**  STMT	*s;
**	WORD	dev;
**
**	Check to make sure that the cadence entry point for a cadence driver
**	exists and is appropriately defined.
**
**  REVISION HISTORY:
**	26-Jun-89   JTM     Added a routine to check cadence devices.
**..............................................................................
*/
VOID	check_cadence_dev (STMT    *s, WORD     dev)
	{
	CADENCE_DRIVER_TABLE    *tab;
	SYMBOL	                *sym;
	ENV	                    *tm;
    
	s->typ.write_ap.func = NULL;

    tm = & ((*tm_env)[dev]);

	if (!(tm->flags & ENV_CADENCE ))
		return;	
	
	for (tab = cadence_driver_tab; tab->device; tab++)
		if (tab->device == dev)
			break;    
	if (!tab->device)
		p_error(UNDEFINED_TM, d_find_device(dev));
	             
	sym = lookup( tab->ap_write_name );
	check_symbol_def( sym );

	if ( !is_user_proc(sym->sym_class) || sym->typ.base_typ != tab->return_type.base_typ )
		p_error(UNDEFINED_TM, d_find_device(dev));
/*!!!!!!!!!!!!!!!!!
	else if ( sym->typ.dim )
		p_error(UNDEFINED_TM, d_find_device(dev));
!!!!!!!!!!!!!!*/
	s->typ.write_ap.func =(PROC *) calloc(1,sizeof(PROC));
	s->typ.write_ap.func->args = NULL;
        s->typ.write_ap.func->proc_no = (short)sym->offset;
	s->typ.write_ap.func->proc_def = sym;
	s->typ.write_ap.func->typ = tab->return_type;
	}


/*-h-   COUNT use_mod_decl (s) .................................................
** 
**      STMT        *s          - module_type_decl statement
** 
**      Changes parent scope to type of module declaration.
**      Also, sets status to NO_ERROR and sets STMT_USERR flag to 0.
**..............................................................................
*/ 
COUNT use_mod_decl (STMT *s)
    {       
    s->status = NO_ERROR;
    s->flags &= ~STMT_USERR;
    s->scope->s_type = s->s_type;
    s->typ.pinfo = pinfo;
    
    return (NO_ERROR);
    } 
 

/*-h-   VOID parse_use_stmt (s) ................................................
** 
**      STMT        *s          - statement to fill 
** 
**      Parse_use_stmt parses the use statements.  Those 
**      statements specify what things (generally hardware and 
**      other modules) are used by the program 
**
** REVISION HISTORY:
**
**  98-04-28    cheil   Added TM_MCLK.
**  95-07-17    bkd     Removed OBSOLETE'd code.
**  10-Jan-92   HCM     Added RF02_1 & RF02_2 as driver (like UTMs).
**  07-Oct-91   DRE     Extend use for LASER.
**  01-Aug-90   YUR     Set "ap_set_size" to size specified by user.
**  16-May-89   ALEX    Added LASER and TH_MATRIX as drivers, removed the
**                      "accelerator" option from the MS, and all the options
**                      from the PACEMAKER.
**  26-Jul-89   ALEX    Added RF01_1 and RF01_2 as a driver (like UTMs).
**  19-Jul-89   ALEX    Added code for parsing the Pacemaker use stmt with
**                      additional options "event", "event, counters",
**                      "event, clock gen", "event, clock gen, counters",
**                      "event, counters, clock gen".
**..............................................................................
*/ 
VOID parse_use_stmt (STMT *s)
    { 
    WORD        dev; 
    E_TERM     *expr;
    LEX_VAL     t;
    TEXT       *p;

    if (found (K_MODULE))
        {
        s->s_type = USE_MODULE;

        expr = need_constant_expr (string_typ, DEFAULT_TC);
        s->typ.use_mod.name     = strmake (expr->value.vals.str.sptr);
        s->typ.use_mod.name_pos = expr->ch_pos;

        // BOBG (2/3/03): Following is a temporary fix -- no time to analyze why a crash
        //                occurs without it.  
        //    
        // Here's the crash duplication:
        //     load /user/dc/methods/CTM_demo/Prog/plot_fool.eva
        //     Debugger ->Test Method panel -> New Method -> give "fool" as the name of the method
        // But if you give "fool1" as name of method, there is no crash.
        //    
        // Temporarily fix: Don't allow "//" to appear in the path of a test method module file because of
        //                  Damon's "New Method..." button in led.uic's "Test Method Panel".
        if (strstr(s->typ.use_mod.name, "//"))
            {
            if (strstr(s->typ.use_mod.name, "//") && (p = strrchr(s->typ.use_mod.name, '.')) && strcmp(p, ".tmod") == 0) 
                s->status = BAD_MODULE_PATH;
            }

        if (found (K_UNSHARED))
            s->typ.use_mod.unshared = YES;
        }    
    else if ((dev = get_device ())) 
        { 
        s->s_type = USE_HDWR;
        s->typ.use_hdwr.device = dev;
        switch (dev) 
            { 
            case TM_ANALOG_PIN: 
                /* Set the global variable "ap_set_size" to the size required by the AP
                 * driver which will handle all the channels the driver is responsible
                 * for, based on the number specified by the user in the 'environment'
                 * page;
                 * and set the size in global tm table for the ap to the number of
                 * controllers needed.
                 */
                expr = need_constant_expr (set_typ, DEFAULT_TC);
/********************************************************************
                s->typ.use_hdwr.size = expr->value.vals.set.setlen;
                ap_set_size = expr->value.vals.set.setlen;           
*********************************************************************/
          
                s->typ.use_hdwr.size = (((expr->value.vals.set.setlen + (AP_NO_CHANS - 1)) / AP_NO_CHANS) * AP_NO_CHANS);
/*******
 * Don't do this, it causes bad side effects across modules
 *                ap_set_size = s->typ.use_hdwr.size;
 ******/
                break; 
                                            
            case TM_DPC:
            case TM_DPS:
                expr = need_constant_expr (set_typ, DEFAULT_TC);
                s->typ.use_hdwr.size = expr->value.vals.set.setlen;
                break; 

            case TM_TH_MATRIX:
                need_id ("matrix");
                expr = need_constant_expr (set_typ, DEFAULT_TC);
                if (expr->value.vals.set.setlen <= (COUNT) th_mtx_set_size)
                    s->typ.use_hdwr.size = expr->value.vals.set.setlen;
                else
                    p_error (BAD_CHAN_VAL, expr->value.vals.set.setlen); 
                break; 
 
            case TM_LASER:
                if (found_id ("lx85") || found_id ("LX85"))
                    {
                    s->typ.use_hdwr.size = LX85_TYPE;
                    laser_type = LX85_TYPE;
                    }
                else if (found_id ("lx100") || found_id ("LX100"))
                    {
                    s->typ.use_hdwr.size = LX100_TYPE;
                    laser_type = LX100_TYPE;
                    }
                else if (found (L_EOL))
                    p_error (MISSING_OPTION, "lx85 or lx100", "'use laser'");
                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                            "'lx85', 'LX85', 'lx100' or 'LX100'");
                break;
                    
            case TM_CBITS:
            case TM_MS: 
            case TM_PACEMAKER: 
            case TM_RF01_1:
            case TM_RF01_2:
            case TM_RF02_1:
            case TM_RF02_2:
            case TM_TMU:
            case TM_USER_TM_1: 
            case TM_USER_TM_2:
            case TM_USER_TM_3:
            case TM_USER_TM_4:
            case TM_USER_TM_5:
            case TM_USER_TM_6:
            case TM_USER_TM_7:
            case TM_USER_TM_8: 
            case TM_PVI:
            case TM_PPS:
            case TM_CPS:
            case TM_RF3G:
            case TM_MCLK:
	    case TM_SMS:
	    case TM_SMS_DIST:
	      break;

            case TM_DPS_1: /* ~ TM_DC100 */ 
                if (streq_nc(curval.vals.id, "dc100"))
                    break;
                /* fall through */
            default:                 
                p_error (UNKNOWN_USE_DEV, curval.vals.id); 
                break;
            } 
        } 
    else /* unknown */             
        { 
        t = get_tok(); 
        p_error (UNKNOWN_USE, cur_lex_txt (t)); 
        } 
    } 
 

/*-h-   VOID use_hdwr_use (s) ..................................................
** 
**      STMT        *s          - hardware use statement 
** 
**      Use_hdwr_use sets the global variables associated with 
**      a particular hardware use statement.  It returns its 
**      status.
**------------------------------------------------------------------------------
**                  IMPORTANT NOTE
**------------------------------------------------------------------------------
** The values of "TM_ANALOG_PIN_1" through "TM_ANALOG_PIN_16" are used as loop
** variable values in a "FOR" loop and correspond to indices in a table,
** therefore SHOULD be CONSECUTIVE integers in "tm_types.h".
**------------------------------------------------------------------------------
**------------------------------------------------------------------------------
**
**  REVISION HISTORY:
**
**  98-04-28    cheil   Added TM_MCLK.
**  95-07-18    bkd     Added TM_TMUX.
**  10-Jan-92   HCM     Added RF02_1 and RF02_2 as a driver (like UTMs).
**  07-Oct-91   DRE     Extend use for LASER.
**  02-Aug-90 YUR&ALEX  Initialize in the global TM_ENV table the
**                      entries of ap1 through ap16 with that of ap.
**                      Care should be taken to ensure that in the
**                      "tm_types.h" the values of "TM_ANALOG_PIN_1"
**                      through "TM_ANALOG_PIN_16" are consecutive.
**  16-May-89   ALEX    Added LASER and TH_MATRIX as drivers.
**  26-Jul-89   ALEX    Added RF01_1 and RF01_2 as a driver (like UTMs).
**..............................................................................
*/ 

COUNT  use_hdwr_use (STMT *s)
    { 
    WORD     dev, i; 
    ENV     *tm, *tm_ptr;
 
  /*determine the device*/
    dev = s->typ.use_hdwr.device; 
    tm = & ((*tm_env)[dev]);

  /*make sure that this device is not already declared*/ 
    if (tm->active_decl && tm->active_decl != s) 
        {
        s->status = setup_error_info (MULTIPLY_DEF_USE, 1, d_find_device (dev));
        s->flags |= STMT_USERR;
        tm->declared = add_stmt_list (tm->declared, s);
          return ( s->status); 
        }

  /*this statement is now the active declaration*/
    tm->active_decl = s; 
    tm->declared = del_stmt_list (tm->declared, s);
    tm->use_hdwr = & (s->typ.use_hdwr);

    switch (dev)
        { 
        case TM_ANALOG_PIN:
            tm->size = (tm->use_hdwr->size + 23)/24; 
            break; 

        case TM_DPS: 
            tm->size = (tm->use_hdwr->size + 23)/24; 
            break; 

        case TM_DPC: 
            tm->size = tm->use_hdwr->size;
            break; 

        case TM_TH_MATRIX: 
            tm->size = tm->use_hdwr->size;
            break; 
 
        case TM_LASER:
            tm->size = tm->use_hdwr->size;
            laser_type = (WORD) tm->size;
            break;
                    
        case TM_CBITS:
        case TM_TMUX:
        case TM_MS: 
        case TM_PACEMAKER: 
        case TM_RF01_1:
        case TM_RF01_2:
        case TM_RF02_1:
        case TM_RF02_2:
        case TM_TMU: 
        case TM_USER_TM_1: 
        case TM_USER_TM_2: 
        case TM_USER_TM_3:
        case TM_USER_TM_4:
        case TM_USER_TM_5:
        case TM_USER_TM_6:
        case TM_USER_TM_7:
        case TM_USER_TM_8:
        case TM_PVI:
        case TM_PPS:
        case TM_CPS:
        case TM_RF3G:
        case TM_MCLK:
	case TM_SMS:
	case TM_SMS_DIST:
        case TM_DC100: 
            break; 
 
        default: 
            panic ("unknown device in use_hdwr_use: %s", d_find_device (dev)); 
            break; 
        }

    /* The following code is necessary to take care of the
     * inconsistency of allowing in a hardware statement as device
     * "ap1" ... "ap16" but we don't allow these devices in a "use"
     * statement, therefore causing the statements of the type
     * "set ap1 ..." to be allowed without the existence of any
     * "use" statement. Hence we initialize in the global TM_ENV
     * table the entries of ap1 through ap16 with that of ap.
     */
    if (dev == TM_ANALOG_PIN)
        {
        for (i = TM_ANALOG_PIN_1; i <= TM_ANALOG_PIN_16; i++)
            {
            tm_ptr = & ((*tm_env)[i]);
            tm_ptr->flags       = tm->flags;
            tm_ptr->size        = tm->size;
            tm_ptr->use_hdwr    = tm->use_hdwr;
            tm_ptr->active_decl = tm->active_decl;
            tm_ptr->declared    = tm->declared;
            tm_ptr->used        = tm->used;
            }
        }

    s->status = NO_ERROR; 
    s->flags &= ~STMT_USERR; 
     return ( NO_ERROR);

    } 
 

/*-h-   COUNT use_ap_stmt (s) ..................................................
** 
**      STMT        *s          - read or write action packet statement 
** 
**      use_ap_stmt checks hardware statements to insure that 
**      their corresponding use statement exists (if required) 
**      A use error is generated if the use statement is missing.  
**      This is implemented as a use error rather than a parse  
**      error so that parsing can be done only once.
**
**  REVISION HISTORY:
**  03-Aug-90 YUR&ALEX  Linked statements refering to ap1 ... ap16, to the ap 
**                      rather than the device stated.
**..............................................................................
*/ 
COUNT use_ap_stmt (STMT *s)
    { 
    WORD    dev;
    ENV     *tm, *tm_ptr;

  /*determine the device*/
    if (s->s_type == AP_WRITE)    
        dev = s->typ.write_ap.device; 
    else /* ap_read */ 
        dev = s->typ.read_ap.device;
    
    tm = & ((*tm_env)[dev]);

    /* add the statement into the list of statements for this device
     */ 

    if (tm->flags & ENV_TRACK_STMTS) 
        {
        switch (dev)
            {
            /* The following code is necessary to take care of the
             * inconsistency of allowing in a hardware statement as device
             * "ap1" ... "ap16" but we don't allow these devices in a "use"
             * statement, therefore causing the statements of the type
             * "set ap1 ..." to be allowed without the existence of any
             * "use" statement. Hence we link these statements to the ap rather
             * than ap1 ... ap16.
             */
            case TM_ANALOG_PIN_1:
            case TM_ANALOG_PIN_2:
            case TM_ANALOG_PIN_3:
            case TM_ANALOG_PIN_4:
            case TM_ANALOG_PIN_5:
            case TM_ANALOG_PIN_6:
            case TM_ANALOG_PIN_7:
            case TM_ANALOG_PIN_8:
            case TM_ANALOG_PIN_9:
            case TM_ANALOG_PIN_10:
            case TM_ANALOG_PIN_11:
            case TM_ANALOG_PIN_12:
            case TM_ANALOG_PIN_13:
            case TM_ANALOG_PIN_14:
            case TM_ANALOG_PIN_15:
            case TM_ANALOG_PIN_16:
                tm_ptr = & ((*tm_env)[TM_ANALOG_PIN]);
                tm_ptr->used = add_ptrlist (tm_ptr->used, (BYTE *)s);
                break;
    
            default:
                tm->used = add_ptrlist (tm->used, (BYTE *)s);
                break;
            }
        }

  /*generate a use error if this device requires one*/ 
    if ((tm->flags & ENV_USE_REQ) && !tm->active_decl)
        {
        s->status = setup_error_info (UNDEFINED_TM, 1, d_find_device (dev));         
        s->flags |= STMT_USERR;
        }
    else /* no use error */
        {
        s->status = NO_ERROR;
        s->flags &= ~STMT_USERR; 
        }

    return (s->status);
    }


/*-h-   COUNT use_dp_stmt (s) ..................................................
** 
**      STMT        *s          - Some digital pin statement
** 
**      use_dp_stmt checks digital pin statements to insure that 
**      their corresponding use statement exists (if required) 
**      A use error is generated if the use statement is missing.  
**      This is implemented as a parse error because it doesn't make
**      any sense to build data structures until you know how many pins. 
**..............................................................................
*/ 
COUNT use_dp_stmt (STMT *s)
    {
    ENV     *tm;

    tm = &((*tm_env)[TM_DPC]);

  /*add the statement into the list of statements for this device*/ 
    if (tm->flags & ENV_TRACK_STMTS) 
        tm->used = add_ptrlist (tm->used, (BYTE *)s);

  /*generate a use error if this device requires one*/ 
    if ((tm->flags & ENV_USE_REQ) && !tm->active_decl)
        {     
        s->flags |= STMT_USERR;
        s->status = setup_error_info (UNDEFINED_TM, 0, "dp");         
        }
    else /* no use error */
        {
        s->status = NO_ERROR;
        s->flags &= ~STMT_USERR; 
        }

    return (s->status);
    }


/*-h-   ENV *get_tm_env (dev) ..................................................
** 
**      COUNT       dev         - TM device number 
** 
**      Get_tm_env returns a pointer to the tm descriptor for the 
**      specified device 
**..............................................................................
*/ 
ENV *get_tm_env (COUNT dev)
    { 
    return (& (*tm_env)[dev]); 
    }


/*-h-   ENV *get_ap_tm (s) .....................................................
** 
**      STMT        *s          - action packet statement 
** 
**      Get_ap_tm returns the TM descriptor that corresponds to
**      the device in the statement 
**..............................................................................
*/ 
ENV *get_ap_tm (STMT *s)
    {
    COUNT   dev;

    if (s->s_type == AP_WRITE)    
        dev = s->typ.write_ap.device; 
    else /* ap_read */ 
        dev = s->typ.read_ap.device;
 
    return (get_tm_env (dev)); 
    }


/*-h-   VOID d_tm_env () .......................................................
** 
**      D_tm_env dumps out the tm environment array 
**..............................................................................
*/ 
VOID d_tm_env ()
    { 
    INT         i; 
    ENV         *tm;
    const char  *dev;
 
    for (i = 1; i < MAX_TM; i++) 
        { 
        tm = & ((*tm_env)[i]); 
        dev = d_find_device (i);
        if (dev)
            {
            printf ("Device = %s\n", dev);
            printf ("   flags          = %s\n", env_flags_txt (tm->flags));
            printf ("   size           = %d\n", (int)tm->size); 
            printf ("   &use_hdwr      = %08X\n", (unsigned int)tm->use_hdwr); 
            printf ("   &active_decl   = %08X\n", (unsigned int)tm->active_decl); 
            printf ("   used           = \n"); 
            dump_ptrlist (tm->used, 2);
            }
        } 
 
    }
 

/*-h-   TEXT *env_flags_txt (flags) ............................................
** 
**      WORD        flags       - env flags 
** 
**      Env_flags_txt returns a text string that describes the 
**      environment flag word 
**..............................................................................
*/ 
TEXT *env_flags_txt (WORD flags)
    { 
    PRIVATE TEXT    txt[150]; 
    TEXT            hex[150];
 
    *txt = '\0'; 
    if (flags & ENV_USE_REQ)        strcat (txt, "ENV_USE_REQ, "); 
    if (flags & ENV_TRACK_STMTS)    strcat (txt, "ENV_TRACK_STMTS, "); 
    if (flags & ENV_PARSE_CHNG)     strcat (txt, "ENV_PARSE_CHNG, ");
    if (flags & ENV_COOKIE_OK)      strcat (txt, "ENV_COOKIE_OK, ");
     
    flags &= ~ENV_MASK; 
    if (flags) 
        { 
        sprintf (hex, "%04X", flags); 
        strcat (txt, hex); 
        } 
    else /* no unknown flags - remove spurious comma*/ 
        if (*txt) 
            txt[strlen(txt)-2] = '\0';
 
    return (txt);

    }

