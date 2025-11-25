/*******************************************************************************
 * teststmts.c - Parser for LTX2 test statements.
 *
 *      Copyright 1988-1995, LTX Corporation, Westwood, MA
 *******************************************************************************
 */

/*******************************************************************************
 *  TESTSTMTS.C - Parser for LTX2 User Tm test statements.
 *
 *      EXPORT  TEXT    *d_find_device (dev)
 *      EXPORT  LEX_VAL  get_device ()
 *      EXPORT  VOID     test_statements (clev, stype, s)
 *******************************************************************************
 */

/*******************************************************************************
 *  REVISION HISTORY:  (Most Recent First)
 *
 *  06-02-01    krg     Added EXTM fx1_tmu (TM_EXTM_30)
 *  06-02-08    cheil   Replaced lib21 with qtmu (TM_EXTM_21)
 *  05-03-14    mrl     Added EXTM dighsb (TM_EXTM_26)
 *  05-03-14    mrl     Added EXTM hcovi  (TM_EXTM_25)
 *  02-10-22    son     Alignment project: Removed call to dp_unload_stmts()
 *                      under K_UNLOAD
 *  02-03-01    jvf     SPR LTXun19945 - Added EXTM awghr
 *  02-02-25    jvf     SPR LTXun19945 - Added EXTM dighr
 *  00-08-02    dlr     Added rfmp syntax
 *  00-04-03    aday    Added CTMUX
 *  00-01-11    yam     Added new command poll gpib adr
 *  98-11-30    rjn     Added support for rfp
 *  98-11-??    rjn     Added rf3g support for GPIB talk/listen
 *  98-07-20    ken     Put back the execute object syntax
 *  98-04-28    cheil   Added mclk syntax.
 *  97-06-17    rice    Added support for TM_RF3G.
 *  97-01-24    jtao    Added tmu plus syntax.
 *  96-12-16    ken     Added tmu plus gpib syntax, and general hooks.
 *  96-11-01    ctucker Added TM_AWS to devtab[] and added calls to parse
 *                      aws syntax.
 *  96-10-22    bobg    SPR 8938: In d_find_device(): Check if d_find_name()
 *                          returns NULL.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  95-08-29    bkd     Added TM_TMUX to devtab[].
 *  08-16-94    Ken     Fixed bug with 'gate ws on' instruction
 *  17-May-94    bsa        made some minor changes to make the gnu compiler happy.
 *  08-Feb-94   Leo     Removed include of dp_defs.h since it wasnt used.
 *  20-Apr-92   blk     Fixed SPR 2274 rf02 store statement does not compile.
 *  11-Feb-92   FLB     Made changes to support system stored states load and store
 *                          instructions.
 *  10-Jan-92   HCM     Added support for TM_RF02, TM_RF02_1 and TM_RF02_2.
 *  05-Nov-91   Wendy   ANSI task force
 *  01-Nov-91   Wendy   added include/streq.h
 *  19-Sep-91   HCM     Added WBS support
 *  07-Oct-91   DRE     Added code in K_PREPARE to vector to laser_prepare_stmts()
 *                          to handle 'prepare' statements concerning the laser.
 *                      Added code in K_START to vector to laser_start_stmts() to
 *                          handle 'start' statements concerning the laser.
 *  23-Sep-91   JHP     Removed handling of dp define statements as these are
 *                          now handled in pattern modules only
 *  03-Aug-91   pk      merge PVI support with /user/hi
 *  26-Apr-91   RTP     Added dp_reset_stmts
 *  06-Feb-91   wendy   In "test_statements()" TM_DPC is acceptable in both
 *                      K_ENABLE and K_DISABLE
 *  27-Sep-90   pk      Added call to tmu_dcon_stmts() to support TMU using PM
 *                          for time period multiple measurements
 *  18-Sep-90   FLB     Made numerous changes in support of merging the DUT_MUX
 *                          driver with the PM.
 *  05-Sep-90   FLB     Changed routine test_statements to accept K_LOAD and K_STORE
 *                          for TM_CBITS, TM_LASER, TM_SYNC_PANEL and TM_TH_MATRIX
 *  03-Aug-90 YUR&ALEX  Added in "test_statements()" TM_ANALOG_PIN_5 through
 *                      TM_ANALOG_PIN_16 as acceptable devices in hardware stmts
 *  08-May-90   ALEX    Added in "test_statements()" call to "pm_read_stmts()".
 *  07-May-90   ALEX    Added in "test_statements()" call to "pm_clear_stmts()".
 *  03-Apr-90   ALEX    Added in "test_statements()" call to "is_const()" to
 *                      resolve crashing the compiler when a constant was found
 *                      where a device was expected.
 *  16-Jan-90   ALEX    Added code in K_PREPARE to handle parsing of laser stmts
 *                      dealing with FAST MEASURE in AP1..4, MS, TMU and DPS in
 *                      routine "test_statements()".
 *  12-Dec-89   ALEX:   Added new Keyword K_UNLOAD in "test_statements()" for
 *                      unloading patterns in TM_DPC.
 *  29-Nov-89   ALEX    Altered the K_PREPARE case to accept in addition to 'at'
 *                      the devices 'ap', 'dps', 'ms' and 'tmu' in the routine
 *                      "test_statements ()".
 *  31-Oct-89   ALEX    Introduced call to "laser_disable_stmts(s)" in K_DISABLE
 *  24-Oct-89   ALEX    Introduced calls to "laser_enable_stmts(s)" and
 *                      "laser_gate_stmts(s, g_state)" in K_ENABLE and K_GATE.
 *  13-Oct-89   ALEX    Changed call to "dsp_clr_stmts(s)" for DPC in K_CLEAR
 *                      to "dp_clear_stmts(s)" to accomodate devices other than
 *                      just VMS20 in "test_statements()".
 *  12-Oct-89   ALEX    Added call to "dp_meas_stmts(s)" in "test_statements()".
 *  22-Sep-89   ALEX    Added "TM_LASER" as a legal device in "devtab" and calls to
 *                      the appropriate routines for laser syntax in the following
 *                      K_CLEAR, K_MOVE, K_PULSE, K_READ, K_SET, K_STOP
 *  21-Aug-89   ALEX    Added "s->typ.write_ap.device = dev" for K_GATE in
 *                      "test_statements()" when the device is a cadence driver
 *                      (i.e. TM_RF01) in order to generate correct code.
 *  02-Aug-89   ALEX    Added the following routine calls for RF01 driver:
 *                      rf01_close_stmts(), rf01_init_stmts(), rf01_load_
 *                      stmts(), rf01_meas_stmts(), rf01_open_stmts(),
 *                      rf01_store_stmts() in "test_statements()".
 *  01-Aug-89   JFS     Added rf01_meas_stmts into test_statements ().
 *  11-Jul-89   ALEX    Added TM_RF01_1 and TM_RF01_2 tm ids throughout.
 *     26-Jun-89   JTM     Added RF01 driver syntax
 *  10-May-89   DAW     Changed call of pm_load_stmts in test_statements ().
 *                      Added call to pm measure routine & pm store routine.
 *  17-Apr-89   DAW     Added calls to dsp subroutines for 'clear' and
 *                          'prescale' syntax.
 *  30-Mar-89   DAW     Fixed bug with default cases of test statement error
 *                          messages.
 *  17-Mar-89   DAW     Added call to dsp_execute_stmts for vms20 syntax.
 *  13-Feb-89   DAW     Fixed all calls to ms routines in test_statements to
 *                          back_tok the device identifier.
 *                      Deleted call of ms_disabl_stmts () --> no such
 *                          functionality.
 *                      Deleted call of ms_enb_stmts () --> no such
 *                          functionality.
 *                      Deleted call of ms_map_stmts () and K_MAP case -->
 *                          no such functionality.
 *                      Deleted call of ms_open_stmts () --> no such syntax.
 *                      Deleted call of ms_step_stmts () and K_STEP case -->
 *                          no such functionality.
 *  07-Feb-89   DAW     Initialized continue field of statement in
 *                          test_statements () to fix bug with appending
 *                          read action packets to statement.
 *  06-Feb-89   DAW     Added dp_abort_stmts () to test_statements ().
 *  27-Jan-89   DAW     Added dp_gate_stmts () to test_statements ().
 *  19-Jan-89   DAW     Cleaned up include list.
 *  28-NOV-88   DAW     Added calls to ms_init_stmts and ms_reset_stmts.
 *  16-NOV-88   DAW     Changed ap_bank to fp_bank.
 *  14-Oct-88   DAW     Added parameter to call of ms_start_stmts (s, t).
 *                      Added parameter to call of ms_start_stmts (s, t).
 *                      Added parameter to call of ms_null_stmts (s, t).
 *                      Added call of ms_store_stmts (s, t).
 *  02-Sep-88   DAW     Deleted all dsp routine calls in test_statements.
 *  01-Sep-88   DAW     Added call of dsp_load_stmts in test_statements.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  23-Aug-88   DAW     Added DSP to device table and added call to
 *                          dsp_conn_stmts.
 *  15-Aug-88   KPB     Added remainder of currently defined dp statements
 *                          in parsing form only. [DEC integration]
 *  15-Aug-88   DAW     Added DP to device table and calls to
 *                          dp_set_stmts, dp_load_stmts, & dp_read_stmts.
 *  10-Aug-88   JFS     Added UTM3-8 and compound UTM
 *  01-Aug-88   DAW     Fixed error checking bug in 'gate' statements.
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  25-Jul-88   DAW     Added call of utm_mask_stmts (), utm_unmask_stmts ()
 *                          utm_upgrd_stmts (), and utm_dngrd_stmts ().
 *                      Deleted 'dev' arguement from all mask, unmask,
 *                          upgrade, and downgrade statement calls.
 *  24-Jul-88   DAW     Added call of utm_dump_stmts (s).
 *  23-Jul-88   DAW     Added call of utm_stop_stmts (s).
 *  22-Jul-88   DAW     Changed call of xxx_start_stmts (s, dev) in
 *                          test_statements () to xxx_start_stmts (s).
 *  22-Jul-88   DAW     Changed call of xxx_stop_stmts (s, dev) in
 *                          test_statements () to xxx_stop_stmts (s) and
 *                          passed device tok to ms_stop_stmts.
 *  12-Jul-88   DAW     Changed call of xxx_read_stmts (s, dev) in
 *                          test_statements () to xxx_read_stmts (s).
 *  12-Jul-88   JFS     Added utm5-utm8 as allowable devices
#include <util/ltx_trans_path.h>
 *  24-Jun-88   DAW     Changed #include <ltx_std.h> to "include/ltx_std.h".
 *  23-Jun-88   DAW     Changed call of xxx_set_stmts (s, dev) in
 *                          test_statements () to xxx_set_stmts (s).
 *  10-Jun-88   DAW     Added default case to "listen" and "talk"
 *                          test statements.
 *  08-Jun-88   DAW     Added call of utm_init_stmts (s) in test_statements.
 *                      Changed call of xxx_init_stmts (dev, s) to
 *                          xxx_init_stmts (s) in test_statements ().
 *  12-May-88   DAW     Added Header.
 *                      Changed call of utm_clear_stmts (s, dev) to
 *                          utm_clr_stmts (s) in test_statements ().
 *                      Changed call of sync_clr_stmts (s, dev) to
 *                          sync_clr_stmts (s) in test_statements ().
 *                      Added call of cbits_clr_stmts to test_statements .
 *******************************************************************************
 */
#include "include/ltx_std.h"
#include "include/teststmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tmethod.hxx"
#include "include/tm_types.h"
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ap_fcttab.h"
#include "include/dps_opcodes.h"
#include "include/pps_opcodes.h"
#include "include/streq.h"
#include "include/pps_stmts.h"
#include "include/pvi_stmts.h"
#include "include/statement.h"
#include "include/laser_stmts.h"
#include "include/ap_stmts.h"
#include "include/dp_stmts.h"
#include "include/ph_stmts.h"
#include "include/pm_stmts.h"
#include "include/misc_stmts.h"
#include "include/ms_stmts.h"
#include "include/th_stmts.h"
#include "include/utm_stmts.h"
#include "include/tmu_stmts.h"
#include "include/tmu_plus_stmts.h"
#include "include/gbl_stmts.h"
#include "include/wbs_stmts.h"
#include "include/dps_stmts.h"
#include "include/dsp_stmts.h"
#include "include/rf01_stmts.h"
#include "include/rf02_stmts.h"
#include "include/rf3g_stmts.h"
#include "include/rfp_stmts.h"
#include "include/rfmp_stmts.h"
#include "include/cbits_stmts.h"
#include "include/gbl_stmts.h"
#include "include/t_stmts_util.h"
#include "include/globals.h"
#include "include/heap.h"
#include "include/statement.h"
#include "include/tsc_subs.h"
#include "include/environment.h"
#include "include/subs.h"
#include "include/ltx2_debug.h"
#include "include/gen_lib.h"
#include "include/aws_stmts.h"
#include "include/mclk_stmts.ph"
#include "include/mclk_opcodes.h"
#include "include/aws_stmts.h"
#include "include/evx_stmts.ph"
#include "include/dpro_stmts.ph"
#include "include/sms_stmts.h"
#include "include/dc100_stmts.h"
#include "include/cedsubs.h"
#include "include/extm_stmts.h"
#include "include/extm_parse_stmts.h"
#include <dlfcn.h>
/*************************************************************
*************************************************************
 * This is the table of tm-keywords.  This means that they
 * must be the first token in a line, and are selectively
 * matched if the next token is a tm in devtab
 *************************************************************/
PRIVATE DEF_TAB tm_keytab[] = {
    {"\03add",      K_ADD},
    {"\06create",   K_CREATE},
    {"\06select",   K_SELECT},
    {"\07compile",  K_COMPILE},
    };
#define N_TM_KEYS (sizeof (tm_keytab) / sizeof (DEF_TAB))



/* legal devices
 */

#if 0
#define TM_EXTM_OVI 45  /* who said this is legal ??  same as TM_EXTM_13 or TM_VX_DRIVER */
#endif

int extm_found = 0;
int extm_sub_index = -1;

PRIVATE DEF_TAB extm_devtab[] = {
/* MUST be sorted by string length */
/* devices with the same string length
 * MUST be sorted alphabetically WHEN ADDED TO THIS FILE */
    {"\02pp",       TM_EXTM_22},
    {"\02ps",       TM_EXTM_23},
    {"\03hss",      TM_EXTM_16},
    {"\03msr",      TM_EXTM_29},
    {"\03sia",      TM_EXTM_20},
    {"\03src",      TM_EXTM_28},
    {"\04cbit",     TM_EXTM_32},
    {"\04dctm",     TM_EXTM_12},
    {"\04dpro",     TM_EXTM_18},
    {"\04hsio",     TM_EXTM_33},
    {"\04qfvi",     TM_EXTM_31},
    {"\04qtmu",     TM_EXTM_21},
    {"\05awghr",    TM_EXTM_15},
    {"\05dighr",    TM_EXTM_14},
    {"\05gto_m",    TM_EXTM_24},
    {"\05hcovi",    TM_EXTM_25},
    {"\06awghsb",   TM_EXTM_27},
    {"\06dighsb",   TM_EXTM_26},
    {"\06serdes",   TM_EXTM_34},
    {"\06vx_gto",   TM_EXTM_11},
    {"\07digital",  TM_EXTM_13},
    {"\07fx1_tmu",  TM_EXTM_30}, 
    {"\10extm_op1", TM_EXTM_17} 
};

#define NEXTM_DEVS (sizeof (extm_devtab) / sizeof (DEF_TAB))

PRIVATE DEF_TAB devtab[] = {
    {"\02ap", TM_ANALOG_PIN},
    {"\02ph", TM_PH_CONTROL},
    {"\02pm", TM_PACEMAKER},
    {"\03ap1", TM_ANALOG_PIN_1},
    {"\03ap2", TM_ANALOG_PIN_2},
    {"\03ap3", TM_ANALOG_PIN_3},
    {"\03ap4", TM_ANALOG_PIN_4},
    {"\03ap5", TM_ANALOG_PIN_5},
    {"\03ap6", TM_ANALOG_PIN_6},
    {"\03ap7", TM_ANALOG_PIN_7},
    {"\03ap8", TM_ANALOG_PIN_8},
    {"\03ap9", TM_ANALOG_PIN_9},
    {"\03aws", TM_AWS},
    {"\03cps", TM_CPS},
    {"\03dps", TM_DPS},
    {"\03dut", TM_PACEMAKER},
    {"\03ocs", TM_OCS},
    {"\03pps", TM_PPS},
    {"\03rfp", TM_RFP},
    {"\03sms", TM_SMS},
    {"\04ap10", TM_ANALOG_PIN_10},
    {"\04ap11", TM_ANALOG_PIN_11},
    {"\04ap12", TM_ANALOG_PIN_12},
    {"\04ap13", TM_ANALOG_PIN_13},
    {"\04ap14", TM_ANALOG_PIN_14},
    {"\04ap15", TM_ANALOG_PIN_15},
    {"\04ap16", TM_ANALOG_PIN_16},
    {"\04dps1", TM_DPS_1},
    {"\04dps2", TM_DPS_2},
    {"\04gpib", TM_USER_GPIB},
    {"\04mclk", TM_MCLK},
    {"\04phif", TM_PH_CONTROL},
    {"\04rfmp", TM_RFMP},
    {"\04sms1", TM_SMS_1},
    {"\04sms2", TM_SMS_2},
    {"\04sms3", TM_SMS_3},
    {"\04sms4", TM_SMS_4},
    {"\04sms5", TM_SMS_5},
    {"\04sms6", TM_SMS_6},
    {"\04sms7", TM_SMS_7},
    {"\04sms8", TM_SMS_8},
    {"\04sms9", TM_SMS_9},
    {"\04sync", TM_SYNC_PANEL},
    {"\05laser", TM_LASER},
    {"\05rs232", TM_RS232},
    {"\05sms10", TM_SMS_10},
    {"\05sms11", TM_SMS_11},
    {"\05sms12", TM_SMS_12},
    {"\05sms13", TM_SMS_13},
    {"\05sms14", TM_SMS_14},
    {"\05sms15", TM_SMS_15},
    {"\05sms16", TM_SMS_16},
    {"\06vxtrig", TM_PACEMAKER},
    {"\07extm_01",  TM_EXTM_01},
    {"\07extm_02",  TM_EXTM_02},
    {"\07extm_03",  TM_EXTM_03},
    {"\07extm_04",  TM_EXTM_04},
    {"\07extm_05",  TM_EXTM_05},
    {"\07extm_06",  TM_EXTM_06},
    {"\07extm_07",  TM_EXTM_07},
    {"\07extm_08",  TM_EXTM_08},
    {"\07extm_09",  TM_EXTM_09},
    {"\07extm_10",  TM_EXTM_10},
    {"\10sms_dist", TM_SMS_DIST},
    {"\12analog_pin", TM_ANALOG_PIN},
    {"\12swap_block", TM_PH_CONTROL},
    {"\13dsp_receive", TM_DPRO},
    {"\13system_gpib", TM_SYS_GPIB},
    {"\16rfmp_quad_port", TM_RFMP_QUAD_PORT},
    {"\16socket_adapter", TM_PH_CONTROL}
    };

#define NDEVS (sizeof (devtab) / sizeof (DEF_TAB))


/*-h-   const char *d_find_device (dev) ..............................................
 *                                                                             :
 *      LEX_VAL     dev     - the device whose name is desired                 :
 *                                                                             :
 *      Returns the string that is associated with a particular                :
 *      device constant                                                        :
 *                                                                             :
 *.............................................................................:
 */
const char *d_find_device (LEX_VAL dev)
    {
    TEXT *name;
    const char *errmsg = "INTERNAL SOFTWARE ERROR: d_find_name returned NULL";

    if (dev == TM_TC_GLOBAL)
        return ("GLOBAL DRIVER");
    else
        {
        name = d_find_name (dev, devtab, NDEVS);
        if (name == NULL)
            name = d_find_name (dev, extm_devtab, NEXTM_DEVS);
        if (name == NULL)
            return (errmsg);
        else
            return (name);
        }
    }


/*-h- LEX_VAL check_if_device_stmt (LEX_VAL in)
 *
 *       in - The token passed in to check.
 *
 *    This function checks to see if the current token is in the tm_keytab
 *    table.  If it is, then it checks to see if it is a device.  If it is, then
 *    return the type of token of the tm_keytab keyword.  Else, return L_IDENT.
 */
LEX_VAL check_if_device_stmt (LEX_VAL in)
    {
    LEX_VAL t;

    if ( L_IDENT != in )   return in;

    t = scntab (tm_keytab, N_TM_KEYS, curval.vals.id, strlen (curval.vals.id));
    if ( t )
        {
        if ( ! next_tok_is_device () )    t = L_IDENT;
        }
    else
        {
        t =  L_IDENT;
        }

    return t;
    }

/*-h-   LEX_VAL next_tok_is_device (VOID) ...............................
 *                                                                             :
 *      Returns device code of device id that is next token.                   :
 *      Returns 0 if no match is found.                                        :
 *                                                                             :
 *.............................................................................:
 */
LEX_VAL next_tok_is_device (VOID)
    {
    LEX_VAL dev;
    LEX_VAL t;

    if ((t = get_tok ()) == L_IDENT)
        {
        dev = scntab (devtab, NDEVS, curval.vals.id, strlen (curval.vals.id));
        if(dev == 0)
            dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
        if(dev == 0)
            dev = get_extm_tmid(curval.vals.id, extm_sub_index);
        }
    else if(curval.vals.id)
        {
        dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
        if(dev == 0)
            dev = get_extm_tmid(curval.vals.id, extm_sub_index);
        }
    else  dev = 0;

    back_tok (t);
    return (dev);
    }

/*-h-   LEX_VAL get_tok_is_device (VOID) ...............................
 *                                                                             :
 *      Returns device code of device id that is next token.                   :
 *      Returns 0 if no match is found.                                        :
 *                                                                             :
 *.............................................................................:
 */
LEX_VAL get_tok_is_device (VOID)
    {
    LEX_VAL dev = 0;

    get_tok ();
    dev = scntab (devtab, NDEVS, curval.vals.str.sptr, curval.vals.str.slen );
    if(dev == 0)
        dev = get_extm_tmid(curval.vals.id, extm_sub_index);

    return (dev);
    }

/*-h-   LEX_VAL get_device () ..................................................
 *                                                                             :
 *      Returns device code of device id that is next token                    :
 *      Returns 0 & does back_tok if no match is found.                        :
 *                                                                             :
 *.............................................................................:
 */
LEX_VAL get_device ()
    {
    LEX_VAL dev;
    LEX_VAL t;

    if ((t = get_tok ()) == L_IDENT)
        {
        dev = scntab (devtab, NDEVS, curval.vals.id, strlen (curval.vals.id));
        if (dev == 0)
            back_tok (t);
        }

    else
        {
        dev = 0;
        back_tok (t);
        }

    return (dev);
    }

/*-h-   LEX_VAL get_new_extm_device (TEXT *devName) .........................................
 *                                                                             :
 *      Returns EXTM device ID by device name                                  :
 *      Returns 0 if no match is found.                                        :
 *                                                                             :
 *.............................................................................:
 */
LEX_VAL get_new_extm_device (TEXT *devName)
{
    LEX_VAL dev;

    dev = scntab (extm_devtab, NEXTM_DEVS, devName, strlen (devName));
    if(dev == 0)
        dev = get_extm_tmid(curval.vals.id, extm_sub_index);

    return dev;
}

/*-h-   LEX_VAL get_extm_device () ............................................
 *                                                                             :
 *      Returns device code of device that is next token  for extm devices     :
 *      Returns 0 & does back_tok if no match is found.                        :
 *                                                                             :
 *.............................................................................:
 */
EXPORT LEX_VAL get_extm_device (char * devName, int size)
{
    int i,j;
    LEX_VAL dev = 0;
    int done    =0;

    if (devName == NULL)
        {/* This case is when the reload_syntax led command has been entered */
        extm_close_libs();
        extm_open_libs();
        return (0);
        }
    if(extm_first_pass==1)
        extm_open_libs();
    if(extm_first_pass==0)
    {
        for(i=0; i<NUM_EXTM_DRIVERS; i++)
        {
            if((extm_lib[i].dev_tab_ptr!=NULL) && (extm_lib[i].dev_tab_size!=NULL))
            {
                for(j=0; j<*extm_lib[i].dev_tab_size; j++)
                {
                    if( strncmp(extm_lib[i].dev_tab_ptr[j].name,devName,size)  ==0)
                    {
                        dev        = extm_lib[i].dev_tab_ptr[j].type;
                        extm_tm_id = extm_lib[i].dev_tab_ptr[j].extm_tm_id;
                        j          = *extm_lib[i].dev_tab_size;
                        done       =1;
                    }
                }
                if(done)
                    i= NUM_EXTM_DRIVERS;
            }
        }
    }
    return(dev);
}


/*-h-   VOID test_statements (clev, stype, s) ..................................
 *
 *      LEX_VAL     clev        - level of the enclosing statement
 *      LEX_VAL     stype       - lexical value of the first token
 *                                in this test statement
 *      STMT        *s          - the statement that is parsed
 *
 *      Parses a test statement and returns it
 *
 *  REVISION HISTORY:
 *
 *  97-06-17    rice    Added following routine calls for RF3G driver:
 *                      rf3g_set_stmts, rf3g_connect_stmts, rf3g_disconnect_stmts,
 *                      rf3g_store_stmts, rf3g_load_stmts,
 *                      rf3g_measure_stmts, and rf3g_reset_stmts,
 *                      rf3g_read_stmts, rf3g_store_stmts.
 *  10-Jan-92   HCM     Added following routine calls for RF02 driver:
 *                      rf02_set_stmts, rf02_connect_stmts, rf02_disconnect_stmts,
 *                      rf02_gate_stmts, rf02_store_stmts, rf02_load_stmts,
 *                      rf02_measure_stmts, and rf02_init_stmts.
 *  06-Feb-91  wendy    In "test_statements()" TM_DPC is acceptable in both
 *                      K_ENABLE and K_DISABLE
 *  03-Aug-90 YUR&ALEX  Added in "test_statements()" TM_ANALOG_PIN_5 through
 *                      TM_ANALOG_PIN_16 as acceptable devices in hardware stmts
 *  08-May-90   ALEX    Added call to "pm_read_stmts()".
 *  03-Apr-90   ALEX    Added call to "is_const()" to see if the token picked up
 *                      is a constant rather than the expected device (L_IDENT).
 *  16-Jan-90   ALEX    Added code in K_PREPARE to handle parsing of laser stmts
 *                      dealing with FAST MEASURE in AP1..4, MS, TMU and DPS.
 *  12-Dec-89   ALEX    Added new Keyword K_UNLOAD for unloading patterns.
 *  31-Oct-89   ALEX    Introduced call to laser_disable_stmts(s) in K_DISABLE
 *  13-Oct-89   ALEX    Changed call to "dsp_clr_stmts(s)" for DPC in K_CLEAR
 *                      to "dp_clear_stmts(s)" to accomodate devices other than
 *                      just VMS20.
 *  22-Sep-89   ALEX    Added calls to the appropriate routines for laser
 *                      syntax in the following cases:
 *                      K_CLEAR, K_MOVE, K_PULSE, K_READ, K_SET, K_STOP
 *  21-Aug-89   Alex    Added "s->typ.write_ap.device = dev" in K_GATE when
 *                      the device is a cadence driver (i.e. TM_RF01)
 *  02-Aug-89   ALEX    Added the following routine calls for RF01 driver:
 *                      rf01_close_stmts(), rf01_init_stmts(), rf01_load_
 *                      stmts(), rf01_meas_stmts(), rf01_open_stmts(),
 *                      rf01_store_stmts().
 *..............................................................................
 */
VOID test_statements (LEX_VAL , LEX_VAL stype, STMT *s)
    {
    TEXT     id[MAX_FNAME];
    LEX_VAL  dev;
    WORD     g_state;
    LEX_VAL  t;
    BOOL     ws_bool = NO;
    WORD     dps = FALSE;
    TEXT dev_name[MAX_FNAME];
    BOOL  old_extm_found;

    s->s_type                   = AP_WRITE;
    s->typ.write_ap.w_ap_flags  = 0;

    lfree ( (TEXT *)s->cont);
    s->cont = (STMT *)NULL;


    // If this is inside a queue_safe proc, no hardware instructions allowed
    if (inside_queue_safe_scope)
        {
        // Check for exceptions to the test statements being illegal
        // in queue_safe procedures
        if (!((stype == K_EXECUTE) &&
              ((next_tok_id (id) == L_IDENT) && (streq_nc (id, "bin")))))
            p_error(GEN_ERR_IN_Q_SAFE, "test instrument instructions");
        }
    /*  First check for "prepare at event", or "prepare <device> for fast measure"
     *  or "measure fast <device>" or "read fast <device>" or "clear fast <device>"
     *  which are special statements (the last four are associated with the laser).
     */

    if (stype == K_PREPARE)
        {
        if (found (K_AT))
            {
            need_id ("event");
            s->typ.write_ap.prep_event  = get_elist (word_typ);
            s->typ.write_ap.w_ap_flags  = PREPARE_TO;
            need (K_TO);
            stype = get_tok ();
            }

        else if ((t = get_tok ()) == L_IDENT)
            {
            dev = scntab (devtab, NDEVS, curval.vals.id, strlen (curval.vals.id));
            s->typ.write_ap.device  = dev;
            fp_dev                  = fill_fp (dev, (E_LIST *)NULL);
            fp_end                  = fill_fp (TM_EOAP, (E_LIST *)NULL);
            fp_bank                 = (FP_LIST *)NULL;

            switch (dev)
                {
                case TM_ANALOG_PIN:
                    ap_prep_stmts (s);
                    break;

                case TM_DPS:
                    dps_prep_stmts (s);
                    break;

                case TM_MS:
                    ms_prep_stmts (s);
                    break;

                case TM_TMU:
                    tmu_prep_stmts (s);
                    break;

                case TM_LASER:
                    laser_prepare_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_prepare_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_prepare_stmts (s);
                    break;

                default:
                    p_error_2str (BAD_DEVICE, curval.vals.id, "prepare");
                    break;
                }

            return;
            }

        else
            p_error (GENERIC, "'at', 'ap', 'dps', 'dsp_receive', 'ms', 'tmu' or 'laser' expected");
        }

    else if (stype == K_CLEAR)
        {
        if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "fast")) )
            {
            s->typ.write_ap.device = TM_LASER;
            fp_dev                 = fill_fp (TM_LASER, (E_LIST *)NULL);
            fp_end                 = fill_fp (TM_EOAP, (E_LIST *)NULL);
            fp_bank                = (FP_LIST *)NULL;

            laser_fast_clear_stmts (s);
            return;
            }
        }

    else if (stype == K_MEASURE)
        {
        if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "fast")) )
            {
            s->typ.write_ap.device = TM_LASER;
            fp_dev                 = fill_fp (TM_LASER, (E_LIST *)NULL);
            fp_end                 = fill_fp (TM_EOAP, (E_LIST *)NULL);
            fp_bank                = (FP_LIST *)NULL;

            laser_fast_meas_stmts (s);
            return;
            }
        }

    /* Gotta step over the "for" in "wait for ..." statements so the next token
     *  is the device name.
     */
    else if (stype == K_WAIT)
        {
        need (K_FOR);
        }

    else if (stype == K_READ)
        {
        if ( (next_tok_id (id) == L_IDENT) && (streq_nc (id, "fast")) )
            {
            s->typ.write_ap.device = TM_LASER;
            fp_dev                 = fill_fp (TM_LASER, (E_LIST *)NULL);
            fp_end                 = fill_fp (TM_EOAP, (E_LIST *)NULL);
            fp_bank                = (FP_LIST *)NULL;

            laser_fast_read_stmts (s);
            return;
            }
        }

    /*  Now go get the device and don't forget to check for Cadence Driver.
     */

    old_extm_found =FALSE;
    extm_found     = 0;
    extm_sub_index = -1;

    if ((t = get_tok ()) == L_IDENT)
        {
        dev = scntab (devtab, NDEVS, curval.vals.id, strlen (curval.vals.id));
        /* check for new extm instruments */
        if (dev == 0)
            {
            dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
            if (dev || (dev = get_extm_tmid(curval.vals.id, extm_sub_index)))
                {
                extm_found = 1;
                strcpy(dev_name, curval.vals.id);
                }
            }

        if (dev == 0)
            {
            extm_dev = dev =get_extm_device(curval.vals.id,strlen(curval.vals.id));
            if(dev==0)
                back_tok(t);
            else
                old_extm_found =TRUE;
            }
        }

    else if (t == K_GPIB)
        dev = TM_USER_GPIB;

    /*  Call "is_const()" to avoid crashing the compiler when a constant is
     *  found where a device was expected.
     */
    else if (is_const ((WORD) t))
        {
        p_error (MISSING_TOK, cur_lex_txt (t), "a 'device name' was");
        return;
        }

    /*  If none of the above set the device to 0 and check if it is a CADENCE
     *  DRIVER.
     */
    else
        {
        /* check for new extm instruments */
        if (curval.vals.id)
            {
            dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
            if (dev || (dev = get_extm_tmid(curval.vals.id, extm_sub_index)))
                {
                extm_found = 1;
                strcpy(dev_name, curval.vals.id);
                }
            }

        if(extm_found == 0)
            {
            dev = 0;
            back_tok (t);
            }
        }

    s->typ.write_ap.device  = dev;
    fp_dev                  = fill_fp ((dev ? dev : TM_TC_GLOBAL), (E_LIST *)NULL);
    fp_end                  = fill_fp (TM_EOAP, (E_LIST *)NULL);
    fp_bank                 = (FP_LIST *)NULL;

    check_cadence_dev(s,dev);

    /*  Switch on the statement type and for each one switch on the device calling
     *  the appropriate routine that will do the parsing and will build the ap.
     */

    if(extm_found == 1)
        {
        extm_parse_stmts(s, stype, dev, dev_name, extm_sub_index);
        return;
        }

    switch (stype)
        {
        case K_ABORT:
            switch (dev)
                {
                case TM_PACEMAKER:
                    pm_abrt_stmts (s);
                    break;

                case TM_DPC:
                    dp_abort_stmts (s);
                    break;

                case TM_PVI:
                    pvi_abort_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_abort_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,ABORT,dev);
                    break;
                default:
                    if (streq ("abort", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "abort");
                    break;
                }
            break;

        case K_BEGIN:
            switch (dev)
                {
                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_begin_stmts (s);
                    break;

                case TM_PVI:
                    pvi_begin_stmts(s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_begin_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_begin_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,BEGIN,dev);
                    break;
                default:
                    if (streq ("begin", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "begin");
                    break;
                }
            break;

        case K_CLEAR:
            switch (dev)
                {
                case TM_GLOBAL:
                    gbl_clr_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_clr_stmts (s);
                    break;

                case TM_TMU:
                    tmu_clr_stmts (s);
                    break;

                case TM_RFP:
                    rfp_clr_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_clr_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_clr_stmts (s);
                    break;

                case TM_SYNC_PANEL:
                    sync_clr_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_clr_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_clr_stmts (s);
                    break;

                case TM_DPC:
                    dp_clear_stmts (s);
                    break;

                case TM_LASER:
                    laser_clear_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_clear_stmts (s);
                    break;

                case TM_PVI:
                    pvi_clear_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_clear_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_clear_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,CLEAR,dev);
                    break;

                default:
                    if (streq ("clear", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "clear");
                    break;
                }
            break;

        case K_CLOCK:
            switch (dev)
                {
                case TM_MS:
                    back_tok (t);
                    ms_clock_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,CLOCK,dev);
                    break;
                default:
                    if (streq ("clock", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "clock");
                    break;
                }
            break;

        case K_CLOSE:
            switch (dev)
                {
                case TM_RS232:
                    rs_close_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_close_stmts (s);
                    break;

                case TM_RF01:
                    rf01_close_stmts (s);
                    break;

                case TM_TMU:
                    tmu_close_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_close_stmts (s);
                    break;

                case TM_TH_MATRIX:
                    th_close_stmts (s);
                    break;

                case TM_PVI:
                    pvi_close_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_close_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,CLOSE,dev);
                    break;

                default:
                    if (streq ("close", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "close");
                    break;
                }
            break;

        case K_CONNECT:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_conn_stmts (s);
                    break;

                case TM_TMU_PLUS:
                    tmu_p_conn_stmts (s);
                    break;

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_conn_stmts (s);
                    else
                        tmu_conn_stmts (s, t);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_conn_stmts (s);
                    break;

                case TM_PACEMAKER:
                    if (streq_nc(curval.vals.id, "pm"))
                        {
                        /***  wendy too many arguments  pm_conn_stmts (s, t); ***/
                        pm_conn_stmts (s);
                        }
                    else if (streq_nc(curval.vals.id, "vxtrig"))
                        {
                        vxtrig_conn_stmts (s);
                        }
                    else if (streq_nc(curval.vals.id, "dut"))
                        {
                        mux_conn_stmts (s);
                        }
                    else
                        {
                        p_error (UNKNOWN_STMT, curval.vals.id);
                        }
                    break;

                case TM_DPS:
                case TM_DPS_1: /* ~ TM_DC100 */
                case TM_DPS_2:
                    if (streq_nc(curval.vals.id, "dc100"))
                        dc100_conn_stmts (s);
                    else
                        dps_conn_stmts (s, t);
                    break;

                case TM_SYNC_PANEL:
                    sync_conn_stmts (s);
                    break;

                case TM_DPC:
                    dp_conn_stmts (s);
                    break;

                case TM_RF01:
                    rf01_conn_stmts (s);
                    break;

                case TM_RF02:
                    rf02_connect_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_connect_stmts (s);
                    break;

                case TM_PVI:
                    pvi_conn_stmts (s, t);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_conn_stmts (s, t);
                    break;

                case TM_WBS:
                    wbs_connect_stmts (s);
                    break;

                case TM_RFP:
                    rfp_connect_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_connect_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_connect_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:
                    extm_stmts(s,CONN,dev);
                    break;

                default:
                    if ((dev == 0) || (dev == TM_TC_GLOBAL))
                        {
                        if (glbl_connect_stmts (s))
                            {
                            // check if we really were at EOL or not
                            if (streq ("connect", curval.vals.id))
                                sprintf (curval.vals.id, "%s", "end of line");
                            p_error_2str (BAD_DEVICE, curval.vals.id, "connect");
                            }
                        }
                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "connect");
                    break;
                }
            break;

        case K_DEFINE:
            switch (dev)
                {
                case TM_PPS:
                case TM_CPS:
                    pps_define_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,DEFINE,dev);
                    break;

                default:
                    if (streq ("define", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "define");
                    break;
                }
            break;

        case K_DISABLE:
            switch (dev)
                {
                case TM_GLOBAL:
                    gbl_disabl_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_disabl_stmts (s);
                    break;

                case TM_DPC:
                    dp_disable_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_disabl_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_disabl_stmts (s);
                    break;

                case TM_LASER:
                    laser_disable_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_disable_stmts (s);
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_disable_stmts (s);
                    break;

                case TM_RFP:
                    rfp_disable_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_disable_stmts(s);
                    break;

                case TM_CPS:
                    pps_enable_disable_stmts (s, CPS_DISABLE_CMD );
                    break;

                case TM_PPS:
                    pps_enable_disable_stmts (s, PPS_DISABLE_CMD );
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,DISABLE,dev);
                    break;

                default:
                    if (streq ("disable", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "disable");
                    break;
                }
            break;

        case K_DISCARD:
            switch (dev)
                {
                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_discard_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,DISCARD,dev);
                    break;

                default:
                    if (streq ("discard", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "discard");
                    break;
                }
            break;

        case K_DISCONNECT:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_dcon_stmts (s);
                    break;

                case TM_PACEMAKER:
                    if (streq_nc(curval.vals.id, "pm"))
                        {
                        /** wendy too many arg.   pm_dcon_stmts (s, t); **/
                        pm_dcon_stmts (s);
                        }
                    else if (streq_nc(curval.vals.id, "vxtrig"))
                        {
                        vxtrig_dcon_stmts (s);
                        }
                    else if (streq_nc(curval.vals.id, "dut"))
                        {
                        mux_dcon_stmts (s);
                        }
                    else
                        {
                        p_error (UNKNOWN_STMT, curval.vals.id);
                        }
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_dcon_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1: /* ~ TM_DC100 */
                case TM_DPS_2:
                    if (streq_nc(curval.vals.id, "dc100"))
                        dc100_dcon_stmts (s);
                    else
                        /** wendy too few arg      dps_dcon_stmts (s);**/
                        dps_dcon_stmts (s, t);
                    break;

                case TM_DPC:
                    dp_dcon_stmts (s);
                    break;

                case TM_RF01:
                    rf01_dcon_stmts (s);
                    break;

                case TM_RF02:
                    rf02_disconnect_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_disconnect_stmts (s);
                    break;

                case TM_TMU:
                    tmu_dcon_stmts(s);
                    break;

                case TM_PVI:
                    pvi_disconn_stmts(s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_disconn_stmts(s);
                    break;

                case TM_WBS:
                    wbs_disconnect_stmts (s);
                    break;

                case TM_RFP:
                    rfp_disconnect_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_disconnect_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_disconnect_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:
                    extm_stmts(s,DISCONN,dev);
                    break;

                default:
                    if ((dev == 0) || (dev == TM_TC_GLOBAL))
                        {
                        if (glbl_disconnect_stmts (s))
                            {
                            // check if we really were at EOL or not
                            if (streq ("disconnect", curval.vals.id))
                                sprintf (curval.vals.id, "%s", "end of line");
                            p_error_2str (BAD_DEVICE, curval.vals.id, "disconnect");
                            }
                        }
                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "disconnect");
                    break;
                }
            break;

        case K_DOWNGRADE:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_dngrd_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_dngrd_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_dngrd_stmts (s);
                    break;

                case TM_TMU:
                    tmu_dngrd_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_dngrd_stmts (s);
                    break;
                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,DOWNGRADE,dev);
                    break;

                default:
                    if (streq ("downgrade", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "downgrade");
                    break;
                }
            break;

        case K_DUMP:
            switch (dev)
                {
                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_dump_stmts (s);
                    break;

                default:
                    if (streq ("dump", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "dump");
                    break;
                }
            break;

        case K_ENABLE:
            switch (dev)
                {
                case TM_GLOBAL:
                    gbl_enb_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_enb_stmts (s);
                    break;

                case TM_DPC:
                    dp_enb_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_enb_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_enable_stmts (s);
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_enable_stmts (s);
                    else
                        tmu_enb_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_enb_stmts (s);
                    break;

                case TM_LASER:
                    laser_enable_stmts (s);
                    break;

                case TM_RFP:
                    rfp_enable_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_enable_stmts(s);
                    break;

                case TM_CPS:
                    pps_enable_disable_stmts (s, CPS_ENABLE_CMD );
                    break;

                case TM_PPS:
                    pps_enable_disable_stmts (s, PPS_ENABLE_CMD );
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,ENABLE,dev);
                    break;

                default:
                    if (streq ("enable", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "enable");
                    break;
                }
            break;

        case K_END:
            switch (dev)
                {
                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_end_stmts (s);
                    break;

                case TM_PVI:
                    pvi_end_stmts(s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_end_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_end_stmts(s);
                    break;
                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,END,dev);
                    break;

                default:
                    if (streq ("end", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "end");
                    break;
                }
            break;

        case K_EXECUTE:
            switch (dev)
                {
                case TM_DPC:
                    dsp_execute_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_execute_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_execute_stmts (s);
                    break;
                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,EXECUTE,dev);
                    break;

                default:
                    if  (evx_exec_objects (s))
                        break;
                    else if (streq ("execute", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");
                    p_error_2str (BAD_DEVICE, curval.vals.id, "execute");
                    break;
                }
            break;

        case K_GATE:
            if (dev == TM_PVI)
                {
                pvi_gate_stmts(s);
                break;
                }
            if (dev == TM_PPS)
                {
                pps_gate_stmts(s);
                break;
                }
            if (dev == TM_CPS)
                {
                pps_gate_stmts(s);
                break;
                }
            if (dev == TM_MS)
                {
                back_tok (t);
                need_id ("ws");

                ws_bool = YES;
                }

            if((dev>=TM_EXTM_01)&& (dev<=TM_EXTM_10))
                {
                extm_stmts(s,GATE,dev);
                break;
                }

            if (found_id ("on"))
                g_state = 1;

            else if (found_id ("off"))
                g_state = 0;

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on', or 'off'");

            if (dev == 0)
                {
                dev = get_device ();
                s->typ.write_ap.device = dev;
                fp_dev = fill_fp (dev, (E_LIST *)NULL);
                check_cadence_dev(s,dev);
                if (dev == TM_MS)
                    ws_bool = YES;
                }

            switch (dev)
                {
                case TM_GLOBAL:
                    fp_dev  = fill_fp (TM_TC_GLOBAL, (E_LIST *)NULL);
                    gbl_gate_stmts (s, g_state);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_gate_stmts (s, g_state);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_gate_stmts (s, g_state);
                    break;

                case TM_MS:
                    if (!ws_bool)
                        need_id ("ws");

                    ms_gate_stmts (s, g_state);
                    break;

                case TM_DPC:
                    dp_gate_stmts (s, g_state);
                    break;

                case TM_RF01:
                    rf01_gate_stmts( s, g_state );
                    break;

                case TM_RF02:
                    rf02_gate_stmts( s, g_state );
                    break;

                case TM_RFP:
                    rfp_gate_stmts(s, g_state);
                    break;

                case TM_RFMP:
                    rfmp_gate_stmts(s, g_state);
                    break;

                case TM_LASER:
                    laser_gate_stmts (s, g_state);
                    break;


                default:
                    if (streq ("gate", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "gate");
                    break;
                }
            break;

        case K_GENERATE:
            switch (dev)
                {
                case TM_PACEMAKER:
                    pm_genr_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,GENERATE,dev);
                    break;



                default:
                    if (streq ("generate", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "generate");
                    break;
                }
            break;

        case K_GET:
            switch (dev)
                {
                case TM_SYS_GPIB:
                    sgpib_get_stmts (s);
                    break;

                default:
                    if (streq ("get", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "get");
                    break;
                }
            break;

        case K_GPIB:
            gpib_stmts (s);
            break;

        case K_INITIALIZE:
            switch (dev)
                {
                case TM_RF01:
                    rf01_init_stmts (s);
                    break;

                case TM_RF02:
                    rf02_init_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_init_stmts (s);
                    break;

                case TM_SYS_GPIB:
                    sgpib_init_stmts (s);
                    break;

                case TM_USER_GPIB:
                    gpib_init_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_init_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_init_stmts (s);
                    break;

                case TM_TMU_PLUS:
                    need (K_GPIB);
                    fp_dev                  = fill_fp (TM_TMU, (E_LIST *)NULL);
                    s->typ.write_ap.device  = TM_TMU;
                    tmu_p_init_stmts (s);
                    break;

                case TM_AWS:
                    aws_init_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_init_stmts(s);
                    break;

                    //these case statements are not quite ordered
                case TM_DPRO:
                    dpro_init_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,INITIALIZE,dev);
                    break;

                default:
                    if (streq ("initialize", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "initialize");
                    break;
                }
            break;

        case K_INTERRUPT:
            intrp_stmts (s);
            break;

        case K_LISTEN:
            if(old_extm_found)
                {
                extm_stmts(s,LISTEN,dev);
                break;
                }
            need (K_TO);
            if (found_id ("ph"))
                {
                fp_dev                  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_PH_CONTROL;

                lstn_stmts (s);
                }

            else if (found_id ("system_gpib"))
                {
                fp_dev                  = fill_fp (TM_SYS_GPIB, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_SYS_GPIB;

                sgpib_lstn_stmts (s);
                }

            else if (found (K_GPIB))
                {
                fp_dev                  = fill_fp (TM_USER_GPIB, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_USER_GPIB;

                gpib_lstn_stmts (s);
                }

            else if (found_id ("tmu"))   /*** TMU PLUS GPIB LISTEN...***/
                {
                need_id ("plus");
                need (K_GPIB);
                fp_dev                  = fill_fp (TM_TMU, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_TMU;

                tmu_p_lstn_stmts (s);
                }

            else if (found_id ("rf3g"))
                {
                fp_dev                  = fill_fp (TM_RF3G, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RF3G;
                rf3g_lstn_stmts (s);
                }

            else if(found_id ("rfp"))
                {
                fp_dev                  = fill_fp (TM_RFP, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RFP;
                rfp_lstn_stmts (s);
                }

            else if(found_id ("rfmp"))
                {
                fp_dev                  = fill_fp (TM_RFMP, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RFMP;
                rfmp_lstn_stmts (s);
                }
            else
                {
                dev =0;
                if ((t = get_tok ()) == L_IDENT)
                    {
                    dev =get_extm_device(curval.vals.id,strlen(curval.vals.id));
                    if(dev==0)
                        back_tok(t);
                    else
                        {
                        fp_dev = fill_fp (dev, (E_LIST *)NULL);
                        extm_stmts(s,LISTEN,dev);
                        }
                    }
                else
                    back_tok(t);
                if (dev==0)
                    {
                    /* add support for Open Platform */
                    if ((t = get_tok ()) == L_IDENT || curval.vals.id)
                        {
                        dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
                        if (dev || (dev = get_extm_tmid(curval.vals.id, extm_sub_index)))
                            {
                            strcpy(dev_name, curval.vals.id);
                            fp_dev = fill_fp (dev, (E_LIST *)NULL);
                            s->typ.write_ap.device  = dev;
                            extm_parse_stmts(s, stype, dev, dev_name, extm_sub_index);
                            return;
                            }
                        }
                    back_tok(t);

                    if(found (L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                 "'ph', 'system_gpib', 'gpib', or 'tmu plus gpib'");

                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "listen");
                    }
                }

            break;

        case K_LOAD:
            switch (dev)
                {
                case TM_GLOBAL:
                case TM_TC_GLOBAL:
                    gbl_load_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    /** wendy too few arg  ap_load_stmts (s);**/
                    ap_load_stmts (s, t);
                    break;

                case TM_CBITS:
                    cbits_load_stmts (s);
                    break;

                case TM_LASER:
                    laser_load_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_load_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_load_stmts (s);
                    break;

                case TM_RF01:
                    rf01_load_stmts (s);
                    break;

                case TM_RF02:
                    rf02_load_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_load_stmts (s);
                    break;

                case TM_SYNC_PANEL:
                    sync_load_stmts (s);
                    break;

                case TM_TH_MATRIX:
                    th_load_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_load_stmts (s);
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_load_stmts (s);
                    else
                        tmu_load_stmts (s, t);
                    break;


                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_load_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1: /* ~ TM_DC100 */
                case TM_DPS_2:
                    if (streq_nc(curval.vals.id, "dc100"))
                        dc100_load_stmts (s);
                    else
                        dps_load_stmts (s, t);
                    break;

                case TM_PVI:
                    pvi_load_stmts (s, t);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_load_stmts (s, t);
                    break;

                case TM_WBS:
                    wbs_load_stmts (s);
                    break;

                case TM_AWS:
                    aws_load_stmts (s);
                    break;

                case TM_RFP:
                    rfp_load_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_load_stmts(s);
                    break;

                case TM_MCLK:
                    mclk_load_store_stmts(s, MCLK_LD_STATE);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_load_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_load_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,LOAD,dev);
                    break;

                default:
                    if (streq ("load", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "load");
                    break;
                }
            break;

        case K_LOCK:
            switch (dev)
                {
                case TM_PACEMAKER:
                    pm_lock_stmts (s);
                    break;

                default:
                    if (streq ("lock", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "lock");
                    break;
                }
            break;

        case K_MASK:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_mask_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_mask_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_mask_stmts (s);
                    break;

                case TM_TMU:
                    tmu_mask_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_mask_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,MASK,dev);
                    break;
                default:
                    if (streq ("mask", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "mask");
                    break;
                }
            break;

        case K_MEASURE:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_meas_stmts (s);
                    break;

                case TM_DPS:
                    fp_bank = tsc_parse_bank_option (DPS_PK_BANK);
                    /* this is not for dc100 so set dps to YES */
                    dps = YES;
                    /* fall through */
                case TM_DPS_1: /* ~ TM_DC100 */
                    if (!dps && streq_nc(curval.vals.id, "dc100"))
                        {
                        dc100_meas_stmts (s);
                        break;
                        }
                    /* fall through */
                case TM_DPS_2:
                    dps_meas_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_meas_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_meas_stmts (s);
                    break;

                case TM_RF01:
                    rf01_meas_stmts (s);
                    break;

                case TM_RF02:
                    rf02_measure_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_measure_stmts (s);
                    break;

                case TM_RFP:
                    rfp_measure_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_measure_stmts (s);
                    break;

                case TM_DPC:
                    dp_meas_stmts (s);
                    break;

                case TM_PVI:
                    pvi_meas_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_meas_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    /*back_tok (t);*/
                    extm_stmts(s,MEASURE,dev);
                    break;

                default:
                    if (streq ("measure", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "measure");
                    break;
                }
            break;

        case K_MOVE:
            switch (dev)
                {
                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_move_stmts (s);
                    break;

                case TM_DPC:
                    dp_move_stmts (s);
                    break;

                case TM_LASER:
                    laser_move_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,MOVE,dev);
                    break;
                default:
                    if (streq ("move", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "move");
                    break;
                }
            break;

        case K_NULL:
            switch (dev)
                {
                case TM_MS:
                    back_tok (t);
                    ms_null_stmts (s);
                    break;

                case TM_DC100:
                    dc100_null_stmts (s);
                    break;

                default:
                    if (streq ("null", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "null");
                    break;
                }
            break;

        case K_OPEN:
            switch (dev)
                {
                case TM_RS232:
                    rs_open_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_open_stmts (s);
                    break;

                case TM_RF01:
                    rf01_open_stmts (s);
                    break;

                case TM_TH_MATRIX:
                    th_open_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_open_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_open_stmts (s);
                    break;

                case TM_TMU:
                    tmu_open_stmts (s);
                    break;

                case TM_PVI:
                    pvi_open_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_open_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,OPEN,dev);
                    break;

                default:
                    if (streq ("open", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "open");
                    break;
                }
            break;

        case K_PASS:
            switch (dev)
                {
                case TM_USER_GPIB:
                    gpib_pass_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,PASS,dev);
                    break;
                default:
                    if (streq ("pass", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "pass");
                    break;

                }
            break;

        case K_POLL:
            switch (dev)
                {
                case TM_PH_CONTROL:
                    ph_poll_stmts (s);
                    break;

                case TM_SYS_GPIB:
                    sgpib_poll_stmts (s);
                    break;

                case TM_USER_GPIB:
                    gpib_poll_stmts (s) ;
                    break ;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,POLL,dev);
                    break;

                default:
                    if (streq ("poll", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "poll");
                    break;

                }
            break;

        case K_PRESCALE:
            switch (dev)
                {
                case TM_MS:
                    back_tok (t);
                    ms_prescale_stmts (s);
                    break;


                case TM_DPC:
                    dsp_prescale_stmts (s);
                    break;

                case TM_AWS:
                    aws_prescale_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,PRESCALE,dev);
                    break;
                default:
                    if (streq ("prescale", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "prescale");
                    break;
                }
            break;

        case K_PULSE:
            switch (dev)
                {
                case TM_SYNC_PANEL:
                    sync_pulse_stmts (s);
                    break;

                case TM_LASER:
                    laser_pulse_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,PULSE,dev);
                    break;
                default:
                    if (streq ("pulse", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "pulse");
                    break;
                }
            break;

        case K_PUT:
            switch (dev)
                {
                default:
                    if (streq ("put", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "put");
                    break;
                }
            break;

        case K_READ:
            switch (dev)
                {
                case TM_GLOBAL:
                    /**wendy too few arg   gbl_read_stmts (s); **/
                    gbl_read_stmts (s, t);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_read_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_read_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_read_stmts (s, t, TRUE );
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_read_stmts (s, t, FALSE );
                    else
                        tmu_read_stmts (s, t);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_read_stmts (s);
                    break;

                case TM_DPC:
                    dp_read_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_read_stmts (s);
                    break;

                case TM_DPS:
                    fp_bank = tsc_parse_bank_option (DPS_PK_BANK);
                    /* this is not for dc100 so set dps to YES */
                    dps = YES;
                    /* fall through */
                case TM_DPS_1:
                    if ( !dps && streq_nc(curval.vals.id, "dc100"))
                        {
                        dc100_read_stmts (s);
                        break;
                        }
                    /* fall through */
                case TM_DPS_2:
                    dps_read_stmts (s, t);
                    break;

                case TM_RS232:
                    rs_read_stmts (s, t);
                    break;

                case TM_PH_CONTROL:
                    ph_read_stmts (s, t);
                    break;

                case TM_LASER:
                    laser_read_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_read_stmts (s);
                    break;

                case TM_PVI:
                    pvi_read_stmts (s, t);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_read_stmts (s, t);
                    break;

                case TM_AWS:
                    aws_read_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_read_stmts (s);
                    break;

                case TM_SMS_DIST:
                    sms_dist_read_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_read_stmts (s);
                    break;

                case TM_RFP:
                    rfp_read_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_read_stmts (s);
                    break;

                case TM_MCLK:
                    mclk_read_stmts(s);
                    break;

                case TM_USER_GPIB:
                    gpib_read_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_read_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,READ,dev);
                    break;

                default:
                    if (streq ("read", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "read");
                    break;
                }
            break;

        case K_RESET:
            switch (dev)
                {
                case TM_PACEMAKER:
                    pm_rst_stmts (s);
                    break;

                case TM_SYNC_PANEL:
                    sync_rst_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_reset_stmts (s);
                    break;

                case TM_DPC:
                    dp_reset_stmts (s);
                    break;

                case TM_PVI:
                    pvi_reset_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_reset_stmts (s);
                    break;

                case TM_RFP:
                    rfp_reset_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_reset_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_reset_stmts (s);
                    break;

                case TM_MCLK:
                    mclk_reset_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,RESET,dev);
                    break;

                default:
                    if ((dev == 0) || (dev == TM_TC_GLOBAL))
                        {
                        if (glbl_reset_stmts (s))
                            {
                            // check if we really were at EOL or not
                            if (streq ("reset", curval.vals.id))
                                sprintf (curval.vals.id, "%s", "end of line");
                            p_error_2str (BAD_DEVICE, curval.vals.id, "reset");
                            }
                        }

                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "reset");
                    break;
                }
            break;

        case K_SEND:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_send_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_send_stmts (s);
                    break;

                case TM_RFP:
                    rfp_send_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_send_stmts (s);
                    break;

                case TM_SYS_GPIB:
                    sgpib_send_stmts (s);
                    break;

                case TM_USER_GPIB:
                    gpib_send_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_send_stmts (s);
                    break;

                case TM_TMU_PLUS:
                    fp_dev                  = fill_fp (TM_TMU, (E_LIST *)NULL);
                    s->typ.write_ap.device  = TM_TMU;
                    tmu_p_send_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,SEND,dev);
                    break;


                default:
                    if (streq ("send", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "send");
                    break;
                }
            break;

        case K_SET:
            // If dev is not "system" (not 0 and not TM_TC_GLOBAL), then use lexer
            // to see if it is a "set <dev> stored states ids" statement.
            if (dev != 0 && dev != TM_TC_GLOBAL &&
                next_tokens_are_identifiers((char *) "stored state ids"))
                {
                parse_set_stored_state_ids(s, dev);
                return;
                }

            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_set_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_set_stmts (s);
                    break;

                case TM_DPS:
                    fp_bank = tsc_parse_bank_option (DPS_PK_BANK);
                    /* this is not for dc100 so set dps to YES */
                    dps = YES;
                    /* fall through */
                case TM_DPS_1: /* ~ TM_DC100 */
                    if ( !dps && streq_nc(curval.vals.id, "dc100"))
                        {
                        dc100_set_stmts (s);
                        break;
                        }
                    /* fall through */
                case TM_DPS_2:
                    dps_set_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_set_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_set_stmts (s, TRUE );
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))       /* Check for 'tmu plus' device */
                        tmu_p_set_stmts (s, FALSE );
                    else
                        tmu_set_stmts (s);
                    break;

                case TM_RS232:
                    rs_set_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_set_stmts (s);
                    break;

                case TM_DPC:
                    dp_set_stmts (s);
                    break;

                case TM_PH_CONTROL:
                    ph_set_stmts (s);
                    break;

                case TM_TH_MATRIX:
                    th_set_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_set_stmts (s);
                    break;

                case TM_SYS_GPIB:
                    sgpib_set_stmts (s);
                    break;

                case TM_USER_GPIB:
                    gpib_set_stmts (s);
                    break;

                case TM_SYNC_PANEL:
                    sync_set_stmts (s);
                    break;

                case TM_RF01:
                    rf01_set_stmts(s);
                    break;

                case TM_RF02:
                    rf02_set_stmts(s);
                    break;

                case TM_RF3G:
                    rf3g_set_stmts (s);
                    break;

                case TM_LASER:
                    laser_set_stmts (s);
                    break;

                case TM_PVI:
                    pvi_set_stmts (s);
                    break;

                case TM_PPS:
                    pps_set_stmts (s, PPS_ENABLE_CMD);
                    break;

                case TM_CPS:
                    pps_set_stmts (s, CPS_ENABLE_CMD);
                    break;

                case TM_WBS:
                    wbs_set_stmts (s);
                    break;

                case TM_AWS:
                    aws_set_stmts (s);
                    break;

                case TM_RFP:
                    rfp_set_stmts(s);
                    break;

                case TM_RFMP:
                    rfmp_set_stmts(s);
                    break;

                case TM_RFMP_QUAD_PORT:
                    rfmp_quad_port_set_stmts(s);
                    break;

                case TM_MCLK:
                    mclk_set_stmts(s);
                    break;


                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_set_stmts (s);
                    break;

                case TM_SMS_DIST:
                    sms_dist_set_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_set_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,SET,dev);
                    break;

                default:
                    if (found (K_NEXT))
                        set_next_stmts (s);
                    else if ((dev == 0) || (dev == TM_TC_GLOBAL))
                        {
                        if (glbl_set_stmts (s))
                            {
                            // check if we really were at EOL or not
                            if (streq ("set", curval.vals.id))
                                sprintf (curval.vals.id, "%s", "end of line");
                            p_error_2str (BAD_DEVICE, curval.vals.id, "set");
                            }
                        }

                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "set");
                    break;
                }
            break;

        case K_START:
            switch (dev)
                {

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_start_stmts (s);
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_start_stmts (s);
                    else
                        tmu_start_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_start_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_start_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_start_stmts (s);
                    break;

                case TM_DPC:
                    dp_start_stmts (s);
                    break;

                case TM_PVI:
                    pvi_start_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_start_stmts (s);
                    break;

                case TM_LASER:
                    laser_start_stmts (s);
                    break;

                case TM_WBS:
                    wbs_start_stmts (s);
                    break;

                case TM_AWS:
                    aws_start_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_start_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,START,dev);
                    break;

                default:
                    if (streq ("start", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "start");
                    break;
                }
            break;

        case K_STOP:
            switch (dev)
                {
                case TM_PACEMAKER:
                    pm_stop_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_stop_stmts (s);
                    break;

                case TM_TMU:
                    tmu_stop_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_stop_stmts (s);
                    break;

                case TM_DPC:
                    dp_stop_stmts (s);
                    break;

                case TM_LASER:
                    laser_stop_stmts (s);
                    break;

                case TM_PVI:
                    pvi_stop_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_stop_stmts (s);
                    break;

                case TM_AWS:
                    aws_stop_stmts(s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_stop_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,STOP,dev);
                    break;

                default:
                    if (streq ("stop", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "stop");
                    break;
                }
            break;

        case K_STORE:
            switch (dev)
                {
                case TM_GLOBAL:
                case TM_TC_GLOBAL:
                    gbl_store_stmts (s);
                    break;

                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_store_stmts (s);
                    break;

                case TM_CBITS:
                    cbits_store_stmts (s);
                    break;

                case TM_DPC:
                    dp_store_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1: /* ~ TM_DC100 */
                case TM_DPS_2:
                    if (streq_nc(curval.vals.id, "dc100"))  /* jrm */
                        dc100_store_stmts (s);
                    else
                        dps_store_stmts (s);

                    break;

                case TM_LASER:
                    laser_store_stmts (s);
                    break;

                case TM_MS:
                    back_tok (t);
                    ms_store_stmts (s);
                    break;

                case TM_PACEMAKER:
                    pm_store_stmts (s);
                    break;

                case TM_RF01:
                    rf01_store_stmts (s);
                    break;

                case TM_RF02:
                    rf02_store_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_store_stmts (s);
                    break;

                case TM_RFP:
                    rfp_store_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_store_stmts (s);
                    break;

                case TM_SYNC_PANEL:
                    sync_store_stmts (s);
                    break;

                case TM_TH_MATRIX:
                    th_store_stmts (s);
                    break;

#ifdef  CTMUX_UNCANCELLED
                case TM_DTMU:
                    fp_dev->opcode = TM_TMU;
                    tmu_p_store_stmts (s);
                    break;
#endif

                case TM_TMU:
                    if (found_id("plus"))   /* Check for 'tmu plus' device */
                        tmu_p_store_stmts (s);
                    else
                        tmu_store_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_store_stmts (s);
                    break;

                case TM_PVI:
                    pvi_store_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_store_stmts (s);
                    break;

                case TM_WBS:
                    wbs_store_stmts (s);
                    break;

                case TM_AWS:
                    aws_store_stmts (s);
                    break;

                case TM_MCLK:
                    mclk_load_store_stmts(s, MCLK_ST_STATE);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_store_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,STORE,dev);
                    break;
                default:
                    if (streq ("store", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "store");
                    break;
                }
            break;

        case K_TALK:
            if(old_extm_found)
                {
                extm_stmts(s,TALK,dev);
                break;
                }
            need (K_TO);
            if (found_id ("ph"))
                {
                fp_dev                  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_PH_CONTROL;

                talk_stmts (s);
                }

            else if (found_id ("system_gpib"))
                {
                fp_dev                  = fill_fp (TM_SYS_GPIB, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_SYS_GPIB;

                sgpib_talk_stmts (s);
                }

            else if (found (K_GPIB))
                {
                fp_dev                  = fill_fp (TM_USER_GPIB, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_USER_GPIB;

                gpib_talk_stmts (s);
                }

            else if (found_id("rf3g"))
                {
                fp_dev                  = fill_fp (TM_RF3G, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RF3G;
                rf3g_talk_stmts (s);
                }

            else if (found_id ("tmu"))   /*** TMU PLUS GPIB TALK...***/
                {
                need_id ("plus");
                need (K_GPIB);
                fp_dev                  = fill_fp (TM_TMU, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_TMU;

                tmu_p_talk_stmts (s);
                }

            else if (found_id ("rfp"))   /*** RFP GPIB TALK...***/
                {
                fp_dev                  = fill_fp (TM_RFP, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RFP;

                rfp_talk_stmts (s);
                }

            else if (found_id ("rfmp"))   /*** RFMP GPIB TALK...***/
                {
                fp_dev                  = fill_fp (TM_RFMP, (E_LIST *)NULL);
                s->typ.write_ap.device  = TM_RFMP;

                rfmp_talk_stmts (s);
                }

            else
                {
                dev =0;
                if ((t = get_tok ()) == L_IDENT)
                    {
                    dev =get_extm_device(curval.vals.id,strlen(curval.vals.id));
                    if(dev==0)
                        back_tok(t);
                    else
                        {
                        fp_dev = fill_fp (dev, (E_LIST *)NULL);
                        extm_stmts(s,TALK,dev);
                        }
                    }
                else
                    back_tok(t);
                if (dev==0)
                    {
                    /* add support for Open Platform */
                    if ((t = get_tok ()) == L_IDENT || curval.vals.id)
                        {
                        dev = scntab (extm_devtab, NEXTM_DEVS, curval.vals.id, strlen (curval.vals.id));
                        if (dev || (dev = get_extm_tmid(curval.vals.id, extm_sub_index)))
                            {
                            strcpy(dev_name, curval.vals.id);
                            fp_dev = fill_fp (dev, (E_LIST *)NULL);
                            s->typ.write_ap.device  = dev;
                            extm_parse_stmts(s, stype, dev, dev_name, extm_sub_index);
                            return;
                            }
                        }
                    back_tok(t);
                    if(found (L_EOL))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                                 "'ph', 'system_gpib', 'gpib', or 'tmu plus gpib'");

                    else
                        p_error_2str (BAD_DEVICE, curval.vals.id, "talk");
                    }

                }

            break;

        case K_UFLOW:
            need_id ("method");
            break;

        case K_UNLOAD:
            switch (dev)
                {

                case TM_AWS:
                    aws_unload_stmts(s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_unload_stmts(s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,UNLOAD,dev);
                    break;
                default:
                    if (streq ("unload", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "unload");
                    break;
                }
            break;

        case K_UNMASK:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_unmask_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_unmask_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_unmask_stmts (s);
                    break;

                case TM_TMU:
                    tmu_unmask_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_unmask_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,UNMASK,dev);
                    break;
                default:
                    if (streq ("unmask", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "unmask");
                    break;
                }
            break;

        case K_UPGRADE:
            switch (dev)
                {
                case TM_ANALOG_PIN:
                    fp_bank = tsc_parse_bank_option (AP_PK_BANK);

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
                    ap_upgrd_stmts (s);
                    break;

                case TM_DPS:
                case TM_DPS_1:
                case TM_DPS_2:
                    dps_upgrd_stmts (s);
                    break;

                case TM_CPS:
                case TM_PPS:
                    pps_upgrd_stmts (s);
                    break;

                case TM_TMU:
                    tmu_upgrd_stmts (s);
                    break;

                case TM_USER_TM:
                case TM_USER_TM_1:
                case TM_USER_TM_2:
                case TM_USER_TM_3:
                case TM_USER_TM_4:
                case TM_USER_TM_5:
                case TM_USER_TM_6:
                case TM_USER_TM_7:
                case TM_USER_TM_8:
                case TM_RF01_1:
                case TM_RF01_2:
                case TM_RF02_1:
                case TM_RF02_2:
                    utm_upgrd_stmts (s);
                    break;

                default:
                    if (streq ("upgrade", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "upgrade");
                    break;
                }
            break;

        case K_WRITE:
            switch (dev)
                {
                case TM_RS232:
                    rs_write_stmts (s);
                    break;

                case TM_PVI:
                    pvi_write_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_write_stmts (s);
                    break;

                case TM_RFP:
                    rfp_write_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_write_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_write_stmts (s);
                    break;

                case TM_DPS:
                    fp_bank = tsc_parse_bank_option (DPS_PK_BANK);
                    dps = YES;
                    /* fall through */
                case TM_DPS_1: /* ~ TM_DC100 */
                    if (!dps && streq_nc(curval.vals.id, "dc100"))
                        {
                        dc100_write_stmts (s);
                        break;
                        }
                    /* fall through */
                case TM_DPS_2:
                    dps_write_stmts (s);
                    break;
                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,WRITE,dev);
                    break;

                default:
                    if (found (K_TO))
                        ph_write_stmts (s);

                    else
                        {
                        if (streq ("write", curval.vals.id))
                            sprintf (curval.vals.id, "%s", "end of line");

                        p_error_2str (BAD_DEVICE, curval.vals.id, "write");
                        }

                    break;
                }
            break;

        case K_WAIT:
            switch (dev)
                {
                case TM_DC100:
                    dc100_wait_for_stmts (s);
                    break;

                case TM_PPS:
                case TM_CPS:
                    pps_wait_stmts (s);
                    break;

                case TM_RFP:
                    rfp_wait_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_wait_stmts (s);
                    break;

                case TM_RF3G:
                    rf3g_wait_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_wait_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_wait_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,WAIT,dev);
                    break;

                default:
                    wait_stmts (s);
                    break;
                }
            break;

        case K_CREATE:
            switch (dev)
                {
                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_create_stmts (s);
                    break;

                default:
                    if (streq ("create", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "create");
                    break;
                }
            break;

        case K_ADD:
            switch (dev)
                {
                case TM_RFP:
                    rfp_add_stmts (s);
                    break;

                case TM_RFMP:
                    rfmp_add_stmts (s);
                    break;

                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_add_stmts (s);
                    break;

                default:
                    if (streq ("add", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "add");
                    break;
                }
            break;

        case K_COMPILE:
            switch (dev)
                {
                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_compile_stmts (s);
                    break;

                default:
                    if (streq ("compile", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "compile");
                    break;
                }
            break;

        case K_SELECT:
            switch (dev)
                {
                case TM_SMS:
                case TM_SMS_1:
                case TM_SMS_2:
                case TM_SMS_3:
                case TM_SMS_4:
                case TM_SMS_5:
                case TM_SMS_6:
                case TM_SMS_7:
                case TM_SMS_8:
                case TM_SMS_9:
                case TM_SMS_10:
                case TM_SMS_11:
                case TM_SMS_12:
                case TM_SMS_13:
                case TM_SMS_14:
                case TM_SMS_15:
                case TM_SMS_16:
                    sms_select_stmts (s);
                    break;

                case TM_DPRO:
                    dpro_select_stmts (s);
                    break;

                case TM_EXTM_01:
                case TM_EXTM_02:
                case TM_EXTM_03:
                case TM_EXTM_04:
                case TM_EXTM_05:
                case TM_EXTM_06:
                case TM_EXTM_07:
                case TM_EXTM_08:
                case TM_EXTM_09:
                case TM_EXTM_10:

                    extm_stmts(s,SELECT,dev);
                    break;

                default:
                    if (streq ("select", curval.vals.id))
                        sprintf (curval.vals.id, "%s", "end of line");

                    p_error_2str (BAD_DEVICE, curval.vals.id, "select");
                    break;
                }
            break;

        default:
            p_error_str (UNKNOWN_STMT, curval.vals.id);
            break;
        }
    }
