/*
**  This source file is the property of LTX Corporation.
**        Copyright 1986 - 1995, LTX Corporation.
**
** tc_setdbg   --  TC debug switches.
**
** Revision History:
**
**  02-12-04    son     ALIGNMENT: removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  00-06-01    cheil   Changed default state of check_sa_power to YES.
**  00-05-15    cheil   Added check_sa_power.
**  95-08-01    bkd     Added debug_tmux, fixed xtra to work similarly to other flags.
**  03-19-93    JHP     Added debug_drvr_verb, debug_pload_test, dbg_indent(), 
**                      and debug_pf()
**  10-21-91    FLB     Converted code to be ANSI compliant.
**                      Changed routine print_debug_switch to static since it
**                          should only be needeed here.
**  03-19-91    AMM     Added flag debug_auto to provide the ability to debug
**                          automode execution.
**  02-08-91    FLB     Added flag no_ill_exc_install to provide the ability to prevent
**                          the installation of ill_exc handlers so that the code
**                          will trap into VME rom when debugging is needed.
**  02-05-91    FLB     Added flag head_not_cr16 to provide the ability to undo the
**                          kluge while testing program upgrades.
**  01-23-91    FLB     Added assignments for cases 20 and 23 so that the
**                          debug_dump and debug_restab settings would be stored
**                          as expected.
**  10-08-90    FLB     Added debug_am7990 so that the ether_net driver printouts would
**                          not only depend upon the DEBUG conditional compile.
**  09-12-90    FLB     Deleted object ttc_wait which was declared as a COUNT because
**                          the pointer type was different that that of BOOL and it
**                          is too dangerous to simply cast it.  No use of it could be
**                          found.
**  09-07-90    FLB     Changed structure DEBUG_SWITCH such that field
**                              BOOL state;
**                          is now
**                              BOOL *state_ptr;
**                          so that the printout routines will function correctly
**                          even when the values are altered through other routines.
**                      Added routine print_debug_switch so that all drivers, etc
**                          would use the same message format when a switch is changed.
**  06-12-90    FLB     Changed case entry for debug_mm to 'print_mm' only if value
**                          is set greater than 1 rather than greater than 0 so that
**                          a bug in print_mm can be avoided until tc_mm can be fixed.
**  05-07-90    FLB     Added entry for debug_cbits so that all TC based drivers
**                          would have their own individual flags.
**                      Moved dbg_tm_comm .. ttc_wait from 26..31 to 35..40
**                          so that they can be kept together and there would be room
**                          for growth.
**  12-12-89    FLB     Added entries for
**                              {"debug_laser",     NO},    / * 26 * /
**                              {"debug_th_matrix", NO},    / * 27 * /
**                              {"debug_pm_dut_mux",NO},    / * 28 * /
**                              {"debug_sync_ports",NO},    / * 29 * /
**                              {"debug_pm",        NO},    / * 30 * /
**                              {"debug_gpib",      NO},    / * 31 * /
**                          and changed the entries for "dbg_tm_com .. ttc_wait"
**                          to 32 .. 37.
**                          This is so that the tc-based drivers can be debugged individually.
**  09-27-89    FLB     Added entries for
**                              {"dbg_tm_comm",        NO},     / * 26 * /
**                              {"dbg_tm_disp",        NO},     / * 27 * /
**                              {"tm_ev_cntr",         NO},     / * 28 * /
**                              {"debug_diag_disp",    NO},     / * 29 * /
**                              {"dbg_tm_sys_calls",   NO},     / * 30 * /
**                              {"ttc_wait",           NO},     / * 31 * /
**                          so that the sys_diag people can use this same source.
**                      Changed case entry for -1 to also print the actual value since
**                          not all are used as plain booleans.
**                          Made same change for the 'new state' report.
**  07-25-89    FLB     Removed case entry for ocs_ignore since it is no longer
**                          supported.
**  05-18-89    JFS     Added debug_ebus switch for simulation
**  05-04-89    JTM     Added debug_pmgr switch
**  08-04-88    mlh     Added debug_tm_nmi switch.
*/

#include <stdio.h>
#include <stdarg.h> 
#include <string.h> 


#include "include/tc_setdbg.ph"
#include "include/tc_resources.ph"
#include "include/tc_pr.h"

#define Val_Text(val)   ((val) ? (TEXT *)"ON " : (TEXT *)"OFF")

/* Debug Switches
 */
BOOL    debug_msg            = NO;      /* 0 */
BOOL    debug_proc           = NO;      /* 1 */
BOOL    debug_dseg           = NO;      /* 2 */
BOOL    debug_drvr           = NO;      /* 3 */
BOOL    debug_rdd            = NO;      /* 4 */
BOOL    debug_vr             = NO;      /* 5 */
BOOL    debug_mm             = NO;      /* 6 */
BOOL    debug_pl             = NO;      /* 7 */
BOOL    debug_am7990         = NO;      /* 8 */
BOOL    debug_ocs_poll       = NO;      /* 9 */
BOOL    debug_vp             = NO;      /* 10 */
BOOL    debug_printf         = NO;      /* 11 */
BOOL    debug_status         = NO;      /* 12 */
BOOL    debug_no_dma         = NO;      /* 13 */
BOOL    debug_no_bomb        = NO;      /* 14 */
BOOL    debug_dbus           = NO;      /* 15 */
BOOL    debug_cache          = NO;      /* 16 */
BOOL    debug_intp           = NO;      /* 17 */
extern BOOL    debug_pwrup;//          = NO;      /* 18 */  /* defined in proc_pwrup_args.cxx */
BOOL    debug_ph_ocs         = NO;      /* 19 */
BOOL    debug_dump           = NO;      /* 20 */
BOOL    debug_tm_nmi         = NO;      /* 21 */
BOOL    debug_mux            = NO;      /* 22 */
BOOL    debug_restab         = NO;      /* 23 */
BOOL    debug_pmgr           = NO;      /* 24 */
BOOL    debug_ebus           = NO;      /* 25 */
BOOL    debug_laser          = NO;      /* 26 */
BOOL    debug_th_matrix      = NO;      /* 27 */
BOOL    debug_pm_dut_mux     = NO;      /* 28 */
BOOL    debug_sync_ports     = NO;      /* 29 */
BOOL    debug_pm             = NO;      /* 30 */
BOOL    debug_gpib           = NO;      /* 31 */
BOOL    debug_cbits          = NO;      /* 32 */
BOOL    debug_cmd_stub       = NO;      /* 33 */
BOOL    head_not_cr16        = NO;      /* 34 */
BOOL    dbg_tm_comm          = NO;      /* 35 */
BOOL    dbg_tm_disp          = NO;      /* 36 */
BOOL    tm_ev_cntr           = NO;      /* 37 */
BOOL    debug_diag_disp      = NO;      /* 38 */
BOOL    dbg_tm_sys_calls     = NO;      /* 39 */
BOOL    no_ill_exc_install   = NO;      /* 40 */
BOOL    debug_auto           = NO;      /* 41 */
BOOL    debug_drvr_verb      = NO;      /* 42 */ 
BOOL    debug_pload_test     = NO;      /* 43 */ 
BOOL    debug_tmux           = NO;      /* 44 */
BOOL    debug_sms_dist       = NO;      /* 45 */
BOOL    tc_blf_any_size      = NO;      /* 46 */
BOOL    watch_tcos_stack     = NO;      /* 47 */
BOOL    debug_pins           = NO;      /* 48 */
BOOL    check_sa_power       = YES;     /* 49 */
BOOL    debug_rfmp_quad_port = NO;      /* 50 */
BOOL    debug_stack          = NO;      /* 51 */
BOOL    debug_testtime       = NO;      /* 52 */
BOOL    debug_background     = NO;      /* 53 */



/*
** debug_xtra seems to be intended to be used as a quick, TEMPORARY debug flag, but
** while xtra is listed here and in the debug_switch table, it wasn't supported
** by the setdbg() function, which made it useless.  I have added it to
** setdbg().  If any more debug flags are added, they should be inserted
** numerically BEFORE xtra in the debug_switch table and setdbg() switch,
** and the DEBUG_SPARE macro should be set to the highest count plus one.
*/
BOOL    debug_xtra = NO;  /* for those which have not yet been assigned */
#define DEBUG_SPARE 54

typedef struct
    {
    TEXT *name;
    BOOL *state_ptr;
    } DEBUG_SWITCH;

static DEBUG_SWITCH debug_switch [] =  {
    {(TEXT *)"debug_msg",           &debug_msg       },     /*  0 */
    {(TEXT *)"debug_proc",          &debug_proc      },     /*  1 */
    {(TEXT *)"debug_dseg",          &debug_dseg      },     /*  2 */
    {(TEXT *)"debug_drvr",          &debug_drvr      },     /*  3 */
    {(TEXT *)"debug_rdd",           &debug_rdd       },     /*  4 */
    {(TEXT *)"debug_vr",            &debug_vr        },     /*  5 */
    {(TEXT *)"debug_mm",            &debug_mm        },     /*  6 */
    {(TEXT *)"debug_pl",            &debug_pl        },     /*  7 */
    {(TEXT *)"debug_am7990",        &debug_am7990    },     /*  8 */
    {(TEXT *)"debug_ocs_poll",      &debug_ocs_poll  },     /*  9 */
    {(TEXT *)"debug_vp",            &debug_vp        },     /* 10 */
    {(TEXT *)"debug_printf",        &debug_printf    },     /* 11 */
    {(TEXT *)"debug_status",        &debug_status    },     /* 12 */
    {(TEXT *)"debug_no_dma",        &debug_no_dma    },     /* 13 */
    {(TEXT *)"debug_no_bomb",       &debug_no_bomb   },     /* 14 */
    {(TEXT *)"debug_dbus",          &debug_dbus      },     /* 15 */
    {(TEXT *)"debug_cache",         &debug_cache     },     /* 16 */
    {(TEXT *)"debug_intp",          &debug_intp      },     /* 17 */
    {(TEXT *)"debug_pwrup",         &debug_pwrup     },     /* 18 */
    {(TEXT *)"debug_ph_ocs",        &debug_ph_ocs    },     /* 19 */
    {(TEXT *)"debug_dump",          &debug_dump      },     /* 20 */
    {(TEXT *)"debug_tm_nmi",        &debug_tm_nmi    },     /* 21 */
    {(TEXT *)"debug_mux",           &debug_mux       },     /* 22 */
    {(TEXT *)"debug_restab",        &debug_restab    },     /* 23 */
    {(TEXT *)"debug_pmgr",          &debug_pmgr      },     /* 24 */
    {(TEXT *)"debug_ebus",          &debug_ebus      },     /* 25 */
    {(TEXT *)"debug_laser",         &debug_laser     },     /* 26 */
    {(TEXT *)"debug_th_matrix",     &debug_th_matrix },     /* 27 */
    {(TEXT *)"debug_pm_dut_mux",    &debug_pm_dut_mux},     /* 28 */
    {(TEXT *)"debug_sync_ports",    &debug_sync_ports},     /* 29 */
    {(TEXT *)"debug_pm",            &debug_pm        },     /* 30 */
    {(TEXT *)"debug_gpib",          &debug_gpib      },     /* 31 */
    {(TEXT *)"debug_cbits",         &debug_cbits     },     /* 32 */
    {(TEXT *)"debug_cmd_stub",      &debug_cmd_stub  },     /* 33 */
    {(TEXT *)"head_not_cr16",       &head_not_cr16   },     /* 34 */
    {(TEXT *)"dbg_tm_comm",         &dbg_tm_comm     },     /* 35 */
    {(TEXT *)"dbg_tm_disp",         &dbg_tm_disp     },     /* 36 */
    {(TEXT *)"tm_ev_cntr",          &tm_ev_cntr      },     /* 37 */
    {(TEXT *)"debug_diag_disp",     &debug_diag_disp },     /* 38 */
    {(TEXT *)"dbg_tm_sys_calls",    &dbg_tm_sys_calls},     /* 39 */      
    {(TEXT *)"no_ill_exc_install",  &no_ill_exc_install},   /* 40 */      
    {(TEXT *)"debug_auto",          &debug_auto      },     /* 41 */      
    {(TEXT *)"debug_drvr_verb",     &debug_drvr_verb },     /* 42 */
    {(TEXT *)"debug_pload_test",    &debug_pload_test},     /* 43 */
    {(TEXT *)"debug_tmux",          &debug_tmux      },     /* 44 */
    {(TEXT *)"debug_sms_dist",      &debug_sms_dist  },     /* 45 */
    {(TEXT *)"tc_blf_any_size",     &tc_blf_any_size },     /* 46 */      
    {(TEXT *)"watch_tcos_stack",    &watch_tcos_stack },    /* 47 */      
    {(TEXT *)"debug_pins",          &debug_pins      },     /* 48 */
    {(TEXT *)"check_sa_power",      &check_sa_power  },     /* 49 */
    {(TEXT *)"debug_rfmp_quad_port",&debug_rfmp_quad_port}, /* 50 */
    {(TEXT *)"debug_stack",         &debug_stack     },     /* 51 */
    {(TEXT *)"debug_testtime",      &debug_testtime},       /* 52 */
    {(TEXT *)"debug_background",    &debug_background},     /* 53 */
    {(TEXT *)"spare",               &debug_xtra      },     /* DEBUG_SPARE */      
    };

#define MAX_SWITCH (sizeof(debug_switch) / sizeof(DEBUG_SWITCH))

INT debug_indent = 0;        /* default indent for debug stmts */


BOOL set_debug_switch(COUNT switch_num, WORD state)
{
    INT i;

    switch (switch_num)
        {
        case 0:     debug_msg       = state;
                    break;                    
        case 1:     debug_proc      = state;
                    break;                    
        case 2:     debug_dseg      = state;
                    break;                    
        case 3:     debug_drvr      = state;
                    break;                    
        case 4:     debug_rdd       = state;
                    break;                    
        case 5:     debug_vr        = state;
                    break;                    
        case 6:     /*debug_mm        = state;     */ /* not used anymore*/
                    break;                    
        case 7:     debug_pl        = state;
                    break;                    
        case 8:     debug_am7990    = state;
                    break;                    
        case 9:     debug_ocs_poll  = state; 
                    break;                    
        case 10:    debug_vp        = state; 
                    break;                    
        case 11:    debug_printf    = state; 
                    break;                    
        case 12:    debug_status    = state; 
                    break;                    
        case 13:    debug_no_dma    = state;
                    break;                    
        case 14:    debug_no_bomb   = state;
                    break;                    
        case 15:    debug_dbus      = state;
                    break;                                                           
        case 17:    debug_intp      = state;
                    break;                    
        case 18:    debug_pwrup     = state;
                    break;                    
        case 19:    debug_ph_ocs    = state;
                    break;                    
        case 20:    debug_dump      = state;
            {
            //need to decide what to do here, maybe
            //call all the cadence engine show_context?
            //        if (state)             
            //            show_context();
            }
                    break;                    
        case 21:    debug_tm_nmi    = state;
                    break;                     
        case 22:    debug_mux       = state;
                    break;                    
        case 23:    debug_restab    = state;
                    if (state)             
                        show_resources();
                    break;                    
        case 24:    debug_pmgr      = state;
                    break;                    
        case 25:    debug_ebus      = state;
                    break;
        case 26:    debug_laser     = state;
                    break;
        case 27:    debug_th_matrix = state;
                    break;
        case 28:    debug_pm_dut_mux= state;
                    break;                     
        case 29:    debug_sync_ports= state;
                    break;                     
        case 30:    debug_pm        = state;        
                    break;                     
        case 31:    debug_gpib      = state;      
                    break;                     
        case 32:    debug_cbits     = state;      
                    break;                     
        case 33:    debug_cmd_stub  = state;      
                    break;                     
        case 34:    head_not_cr16   = state;      
                    break;                     
        case 35:    dbg_tm_comm     = state;
                    break;                     
        case 36:    dbg_tm_disp     = state;
                    break;                     
        case 37:    tm_ev_cntr      = state;
                    break;                     
        case 38:    debug_diag_disp = state;
                    break;                          
        case 39:    dbg_tm_sys_calls= state;
                    break;                           
        case 40:    no_ill_exc_install = state;
                    break;
        case 41:    debug_auto      = state;
                    break;
        case 42:    debug_drvr_verb = state;
                    break; 
        case 43:    debug_pload_test= state; 
                    break;
        case 44:    debug_tmux      = state;
                    break;
        case 45:    debug_sms_dist  = state;
                    break;
        case 46:    tc_blf_any_size = state;
                    break;
        case 47:    watch_tcos_stack = state;
                    break;
        case 48:    debug_pins = state;
                    break;
        case 49:    check_sa_power = state;
                    break;
        case 50:    debug_rfmp_quad_port = state;
                    break;
        case 51:    debug_stack = state;
                    break;
        case 52:    debug_testtime = state;
                    break;
        case 53:    debug_background = state;
                    break;
        case DEBUG_SPARE:
                    debug_xtra      = state;
                    break;
        case -1:
            pr (P_LOG,"TC Debug Switches: \n");
            for (i = 0; i < MAX_SWITCH; i++)
                {
                pr (P_LOG,"\t%2d: %25s %s (0x%04x)\n", 
                        i, debug_switch[i].name,
                        Val_Text(*(debug_switch[i].state_ptr)),
                        *(debug_switch[i].state_ptr));
                }
            break;

        default:    
            if (debug_msg)
                pr (P_LOG,"Invalid debug switch, %d (0x%04x).\n", switch_num, switch_num);
            return NO;
        }

    if (switch_num >= 0)
        {
        print_debug_switch(debug_switch[switch_num].name, 
                           *(debug_switch[switch_num].state_ptr));
        }

    return YES;
}


#ifdef UNUSED_CADENCE
/*-h- VOID setdbg ()
**
**  Sets debug switch states.
*/
VOID setdbg(VOID)
    {
    BOOL    okay;
    COUNT   switch_num;                      
    WORD    state;
    STS     sts;

    for (;;)
        {
        if (tc_msg.read_data (&switch_num, sizeof (COUNT), sts) == FALSE || !sts.ok())
            break;
        if (tc_msg.read_data (&state, sizeof (WORD), sts) == FALSE || !sts.ok())
            break;

        okay = set_debug_switch(switch_num, state);
        if (!okay)
            {
            tc_msg.reply_nodata_cmd (TC_R_SETDBG, TC_BAD_DEBUG_SWITCH);
            return;
            }
        }

    tc_msg.reply_nodata_cmd (TC_R_SETDBG, STS_OK);
    return;
    }
#endif // UNUSED_CADENCE


/*-h- VOID print_debug_switch (name, value)
**
**  TEXT    *name   -- the name of the switch
**  BOOL    value   -- the current value of the switch
**
**  prints standard message to identify the value of a debug switch.
**  This routine is used by both TC based drivers and the routine above
**  The interface to this routine allows the implementation of the array
**  above and its indexes to not be known to the TC drivers.
*/
VOID print_debug_switch(const char *name, BOOL value)
    {
    pr (P_LOG,"> Debug Switch [%s] is now %s (0x%04x).\n", name, Val_Text(value), value);
    }


/*-h-   VOID debug_pf (TEXT *fmt, ...) 
** 
**      TEXT        *fmt        - format of message to print 
**       
**      debug_pf prints out a debug message.  The current indent (debug_indent) 
**      is added to the beginning of each line.  Each line is limited to 
**      1000 characters
*/ 
VOID debug_pf(const char *fmt, ...) 
    { 
    TEXT    buffer[1024];  
    TEXT    buff[1024];
    TEXT    *sb; 
    TEXT    *db;
    INT     id;
    INT     size; 

    static BOOL    line_start = YES;

  /*create the line to print*/
    va_list args; 
    va_start (args, fmt); 
    vsprintf (buffer, fmt, args); 
    va_end (args); 

    sb = buffer;
    size = strlen (buffer); 

    if (debug_indent) 
        { 
        id = 0;
        db = buff;
        if (line_start) 
            id = debug_indent * 4;
        while (size)
            { 
            if (id) 
                {
                *db++ = ' '; 
                id--; 
                } 
            else /* no current indent */
                {
                if (*sb == '\n') 
                    {
                    id = debug_indent * 4; 
                    line_start = YES; 
                    }
                else 
                    line_start = NO;
                *db++ = *sb++; 
                size--;
                } 
            }                 
        *db = EOS;
        pr (P_LOG,"%s", buff); 
        } 
    else 
        pr (P_LOG,"%s", buffer);
    } 
 



