/*
 *  trans_ppvi.c - Stubs and implementations of ppvi translation routines
 *
 *  Revision History:
 *
 *      05-15-2009    ken     Created
 */
#include "include/trans_ppvi.h"

#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "/vobs/testscape/Extm/sti.h"
#include "/vobs/testscape/Extm/ppvi_ops.h"
//#include "/vobs/testscape/Source/IDrivers/Ppvi/PpviBoard.h"
#include "include/trans_extm.h"

BOOL         ppvi_dbg_print = FALSE;
BOOL         ppvi_dbg_rtn_print = FALSE;
LWORD        ppvi_status = 0;   // If error condition is in effect so all output is commented


const char *ppvi_range_to_val(PPVI_RANGES range)
    {
    switch (range)
        {
        case PPVI_RANGE_NO_CHANGE:
            return ("XLT_ERROR - PPVI_RANGE_NO_CHANGE" );
        case PPVI_RANGE_AUTO:
            return("XLT_ERROR - PPVI_RANGE_AUTO");
        case PPVI_RANGE_5UA:
            return("5 uA");
        case PPVI_RANGE_50UA:
            return("50 uA");
        case PPVI_RANGE_500UA:
            return("500 uA");
        case PPVI_RANGE_5MA:
            return("5 mA");
        case PPVI_RANGE_50MA:
            return("50 mA");
        case PPVI_RANGE_500MA:
            return("500 mA");
        case PPVI_RANGE_10A:
            return("10 A");
        case PPVI_RANGE_2P5V:
            return("2.5 V");
        case PPVI_RANGE_5V:
            return("5 V");
        case PPVI_RANGE_10V:
            return("10 V");
        case PPVI_RANGE_25V:
            return("25 V");
        case PPVI_RANGE_50V:
            return("50 V");
        case PPVI_RANGE_X5_MOD_NEG:
            return("XLT_ERROR - PPVI_RANGE_X5_MOD_NEG");
        case PPVI_RANGE_X5_MOD_POS:
            return("XLT_ERROR - PPVI_RANGE_X5_MOD_POS");
        case PPVI_RANGE_X50_MOD_NEG:
            return("XLT_ERROR - PPVI_RANGE_X50_MOD_NEG");
        case PPVI_RANGE_X50_MOD_POS:
            return("XLT_ERROR - PPVI_RANGE_X50_MOD_POS");
        case PPVI_RANGE_100V:
            return("100 V");
        default:
            return("XLT_ERROR - Unknown PPVI range enumeration");
        }
    }


const char *ppvi_rail_to_val(PPVI_POWER_RAIL rail)
    {
    switch (rail)
        {
        case PPVI_RAIL_40V:
            return("40 V");
        case PPVI_RAIL_100V:
            return("100 V");
        default:
            return("XLT_ERROR - Unknown PPVI rail enumeration");
        }
    }

void xlt_ppvi_init( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    BOOL         chan_flag;

    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_init\n");
    
    chan_flag = (xlt_fp->elist->expr->value.vals.val != 0);  // True if pin/chan specified
    if (chan_flag && extm_chan_txt)
        fprintf (prgf, "%s%sVI.Initialize(%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    else
        {
        const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Pin type value required\\n\",  __FILE__, __LINE__);";
        fprintf (prgf, "%s\n", err_str);
        fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);
        fprintf (prgf, "%s//VI.Initialize(<Pin type arg needed>);\n", tm_indent_string);
        }
    }

void xlt_ppvi_gate( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        on_flag;
    LWORD        mode;

    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_gate\n");
    
    fprintf (prgf, "%s%sVI.Gate (", tm_indent_string, ppvi_status ? "//":"");
    
    xel_tmp = xlt_fp->elist;
    on_flag = xel_tmp->expr->value.vals.val;

    if (on_flag == PPVI_GATE_OFF )
        {
        xel_tmp = xel_tmp->next;
        mode = (PPVI_GATEOFF_MODE)xel_tmp->expr->value.vals.val;
        }

    if (extm_chan_txt)
        fprintf (prgf, "%s, ", extm_chan_txt);
    else  // THIS MAY BE AN ERROR.
        fprintf (prgf, " , ");
        
    if (on_flag == PPVI_GATE_ON )
        fprintf (prgf, "VI_GATE_ON);\n", extm_chan_txt);
    else
        {
        if (mode ==  PPVI_GATEOFF_HIGH_Z)
            fprintf (prgf, "VI_GATE_OFF_HIZ);\n", extm_chan_txt);
        else if (mode ==  PPVI_GATEOFF_LOW_Z)
            fprintf (prgf, "VI_GATE_OFF_LOZ);\n", extm_chan_txt);
        else if (mode ==  PPVI_GATEOFF_DEFAULT)   
            fprintf (prgf, "VI_GATE_OFF_LOZ);\n", extm_chan_txt);
        }
    }

void xlt_ppvi_connect( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_CONNECTION_MODE mode;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_connect\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    mode = (PPVI_CONNECTION_MODE)xel_tmp->expr->value.vals.val;

    if ( flag )
        fprintf (prgf, "%s%sVI.ConnectMS (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
        
    fprintf (prgf, "%s%sVI.Connect (%s, VI_TO_DUT, ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    switch (mode)
        {
        case PPVI_LOCAL:
            fprintf (prgf, "VI_MODE_LOCAL);\n");
            break;
        case PPVI_REMOTE:
            fprintf (prgf, "VI_MODE_REMOTE);\n");
            break;
        case PPVI_VM:
            fprintf (prgf, "VI_MODE_VM);\n");
            break;
        case PPVI_DISCONNECTED:
            fprintf (prgf, "XLT_ERROR - PPVI_DISCONNECTED);\n");
            break;
        }
    }

void xlt_ppvi_disconnect( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_disconnect\n");
    
    fprintf (prgf, "%s%sVI.DisconnectMS (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    fprintf (prgf, "%s%sVI.Disconnect (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    }

void xlt_ppvi_connectms( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_connectms\n");
    
    fprintf (prgf, "%s%sVI.ConnectMS (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    }

void xlt_ppvi_disconnectms( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_disconnect_ms\n");
    
    fprintf (prgf, "%s%sVI.DisconnectMS (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    }

void xlt_ppvi_modconnect_incomplete( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_MODULATION_SOURCE_INCOMPLETE source;    
    PPVI_MODULATION mode;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_modconnect_incomplete\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    source = (PPVI_MODULATION_SOURCE_INCOMPLETE)xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    mode = (PPVI_MODULATION)xel_tmp->expr->value.vals.val;

    fprintf (prgf, "%s%sVI.ConnectRipple (%s, ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    
    switch (source)
        {
        case PPVI_MOD_DUT:
            fprintf (prgf, "VI_RIPPLE_TO_DUT, ");
            break;
        case PPVI_MOD_DGS:
            fprintf (prgf, "XLT_ERROR - PPVI_MOD_DGS , ");
            break;
        case PPVI_MOD_ABUS3:
            fprintf (prgf, "XLT_ERROR - PPVI_MOD_ABUS3, ");
            break;
        case PPVI_MOD_ABUS4:
            fprintf (prgf, "XLT_ERROR - PPVI_MOD_ABUS4, ");
            break;
        case PPVI_MOD_DISC:
            fprintf (prgf, "XLT_ERROR - PPVI_MOD_DISC, ");
            break;
        }

    switch (mode)
        {
        case PPVI_MOD_100V_NORMAL:
            fprintf (prgf, "VI_RIPPLE_NONINVERTED);\n");
            fprintf (prgf, "%s%sVI.SetRippleGain (%s, 50.0);\n ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
            break;
        case PPVI_MOD_100V_INVERTED:
            fprintf (prgf, "VI_RIPPLE_INVERTED);\n");
            fprintf (prgf, "%s%sVI.SetRippleGain (%s, 50.0);\n ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
            break;
        case PPVI_MOD_10V_NORMAL:
            fprintf (prgf, "VI_RIPPLE_NONINVERTED);\n");
            fprintf (prgf, "%s%sVI.SetRippleGain (%s, 5.0);\n ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
            break;
        case PPVI_MOD_10V_INVERTED:
            fprintf (prgf, "VI_RIPPLE_INVERTED);\n");
            fprintf (prgf, "%s%sVI.SetRippleGain (%s, 5.0);\n ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
            break;
        }
    }

void xlt_ppvi_modconnect( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_MODULATION_SOURCE source;    
    PPVI_MODULATION mode;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_modconnect\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    source = (PPVI_MODULATION_SOURCE)xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    mode = (PPVI_MODULATION)xel_tmp->expr->value.vals.val;

    fprintf (prgf, "%s%sVI.ConnectRipple (%s, ", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    
    switch (source)
        {
        case PPVI_MODULATION_DUT:
            fprintf (prgf, "VI_RIPPLE_TO_DUT, ");
            break;
        case PPVI_MODULATION_ABUS:
            fprintf (prgf, "VI_RIPPLE_TO_ABUS, ");
            break;
        case PPVI_MODULATION_DISC:
            fprintf (prgf, "XLT_ERROR - PPVI_MOD_DISC, ");
            break;
        }

    switch (mode)
        {
        case PPVI_MOD_100V_NORMAL:
            fprintf (prgf, "VI_RIPPLE_NONINVERTED);\n");
            break;
        case PPVI_MOD_100V_INVERTED:
            fprintf (prgf, "VI_RIPPLE_INVERTED);\n");
            break;
        case PPVI_MOD_10V_NORMAL:
            fprintf (prgf, "VI_RIPPLE_NONINVERTED);\n");
            break;
        case PPVI_MOD_10V_INVERTED:
            fprintf (prgf, "VI_RIPPLE_INVERTED);\n");
            break;
        }
    }

void xlt_ppvi_conn_ground_sense( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_conn_ground_sense\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%sVI.Connect (%s, VI_TO_DUT, UTL_VOID, ", tm_indent_string, ppvi_status ? "//":"",
             extm_chan_txt);
    
    if (flag & PPVI_CONN_GS_LOCAL)
        fprintf (prgf, "VI_MODE_LOCAL);\n");
    else
        fprintf (prgf, "VI_MODE_REMOTE);\n");
    }

void xlt_ppvi_connect_cal_bus( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_connect_cal_bus\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%s//VI.Connect on (%s) to cal bus is not yet supported\n", tm_indent_string,
             ppvi_status ? "//":"", extm_chan_txt);
    }

void xlt_ppvi_disconnect_cal_bus( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_disconnect_cal_bus\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s//VI.Disconnect on (%s) from cal bus is not yet supported\n", tm_indent_string, extm_chan_txt);

    }

void xlt_ppvi_setclamps( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;

    xlt_error = 1;
    
    fprintf (prgf, "%s//Obsolete opcode PPVI_OP_SETCLAMPS\n", tm_indent_string);
    }

void xlt_ppvi_setmeasure( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_CHANNEL_MODE mode;
    char *       frange;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_measure\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    mode = (PPVI_CHANNEL_MODE)xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    frange = xel_tmp->expr_str;

    switch (mode)
        {
        case PPVI_MODE_VOLTAGE:
            fprintf (prgf, "%s%sVI.SetMeasureVRange(%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, frange);
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_VOLTAGE\n", tm_indent_string);
            break;
        case PPVI_MODE_CURRENT:
            fprintf (prgf, "%s%sVI.SetMeasureIRange(%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, frange);
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_CURRENT\n", tm_indent_string);
            break;
        case PPVI_MODE_DIFFERENTIAL:
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_DIFFERENTIAL\n", tm_indent_string);
            break;
        case PPVI_MODE_VMETER_LS:
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_VMETER_LS\n", tm_indent_string);
            break;
        case PPVI_MODE_VMETER_HS:
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_VMETER_HS\n", tm_indent_string);
            break;
        case PPVI_MODE_POS_RAIL:
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_POS_RAIL\n", tm_indent_string);
            break;
        case PPVI_MODE_NEG_RAIL:
            fprintf (prgf, "%s //Measure mode set to PPVI_MODE_NEG_RAIL\n", tm_indent_string);
            break;
        }
    }

void xlt_ppvi_setvoltage( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    char        *val_txt;
    PPVI_RANGES  range = PPVI_RANGE_AUTO;
    float        bandwidth = PPVI_BAND_DEFAULT;
    const char        *rvalue;

    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_voltage\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    val_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    if ( flag & PPVI_SET_VRANGE )
        {
        range = (PPVI_RANGES) xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        }
    
    if ( flag & PPVI_SET_BANDARRAY )
        {
        bandwidth = ( (float)xel_tmp->expr->value.vals.val) ;
        xel_tmp = xel_tmp->next;
        }

    if ( flag & PPVI_SET_AMMETER )
        fprintf (prgf, "%s%sVI.SetAmmeterCompensation (%s, TRUE);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    if ( flag & PPVI_SET_BANDARRAY )
        fprintf (prgf, "%s%sVI.SetBandwidth (%s, %f Khz);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, bandwidth);
    if ( flag & PPVI_SET_VRANGE )
        {
        rvalue = ppvi_range_to_val(range);
        
        fprintf (prgf, "%s%sVI.ForceV (%s, %s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, val_txt, rvalue);
        }
    else
        fprintf (prgf, "%s%sVI.ForceV (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, val_txt);
    }

void xlt_ppvi_setcurrent( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    double       value;
    char        *val_txt;
    PPVI_RANGES  range = PPVI_RANGE_AUTO;
    float        bandwidth = PPVI_BAND_DEFAULT;
    const char        *rvalue = "0.0";

    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_current\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    value = xel_tmp->expr->value.vals.dn;
    val_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    if ( flag & PPVI_SET_IRANGE )
        {
        range = (PPVI_RANGES) xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        }
    
    if ( flag & PPVI_SET_BANDARRAY )
        {
        bandwidth = ( (float)xel_tmp->expr->value.vals.val) ;
        xel_tmp = xel_tmp->next;
        }

    if ( flag & PPVI_SET_AMMETER )
        fprintf (prgf, "%s%sVI.SetAmmeterCompensation (%s, TRUE);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    if ( flag & PPVI_SET_BANDARRAY )
        fprintf (prgf, "%s%sVI.SetBandwidth (%s, %f Khz);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, bandwidth);
    if ( flag & PPVI_SET_IRANGE )
        {
        rvalue = ppvi_range_to_val(range);
        
        fprintf (prgf, "%s%sVI.ForceI (%s, %s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, val_txt, rvalue);
        }
    else
        fprintf (prgf, "%s%sVI.ForceI (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, val_txt);
    }

void xlt_ppvi_measure( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp, *samples_elist, *period_elist;
    LWORD        flag;
    double       period;
    const char        *period_txt;
    LWORD        period_valid;
    LWORD        samples;
    char        *samples_txt;
    char        *lval_ptr;
   
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_measure\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    samples_elist = xel_tmp = xel_tmp->next;
    period_elist = xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;


    samples_txt = samples_elist->expr_str;
    samples = samples_elist->expr->value.vals.val;
    period_txt = period_elist->expr_str;
    period = period_elist->expr->value.vals.dn;
    period_valid = period_elist->expr->value.vals.val;
    
    if (( flag & PPVI_MEASURE_KEEP_FIFO ) == 0)
        fprintf (prgf, "%s%sVI.ClearMeasurements (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);

    if ( samples == 0x4321 )
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, 1);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    else
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, samples_txt);

    if ( period_valid == 0x87654321 )
        {
        period_txt = "5.04 us";  // Defined as SAMPLE_PERIOD_MINIMUM
        //        xel_tmp = xel_tmp->next;  // Fake a double by using 2 LWORD expresssions
        }
    fprintf (prgf, "%s%sVI.SetMeasureDelay (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, period_txt);
    
    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);

    if ( flag & PPVI_MEASURE_DIFF )
        {
        fprintf (prgf, "%s%sVI.MeasureVdiffSamples (%s, %s, %s, UTL_VOID);\n", tm_indent_string, ppvi_status ? "//":"",
                 extm_chan_txt, extm_chan_txt2, lval_ptr );
        }
    else
        {
        fprintf (prgf, "%s%sVI.MeasureVSamples (%s, %s, UTL_VOID);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, lval_ptr);
        fprintf (prgf, "%s// Measure mode is indeterminate could be VI.MeasureISamples\n\n", tm_indent_string);
        }
    free (lval_ptr);
    }

void xlt_ppvi_measure_average( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp, *samples_elist, *period_elist;
    LWORD        flag;
    double       period;
    const char        *period_txt;
    LWORD        period_valid;
    LWORD        samples;
    char        *samples_txt;
    char        *lval_ptr;
   
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_measure_average\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    samples_elist = xel_tmp = xel_tmp->next;
    period_elist = xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;


    samples_txt = samples_elist->expr_str;
    samples = samples_elist->expr->value.vals.val;
    period_txt = period_elist->expr_str;
    period = period_elist->expr->value.vals.dn;
    period_valid = period_elist->expr->value.vals.val;

    if (( flag & PPVI_MEASURE_KEEP_FIFO ) == 0)
        fprintf (prgf, "%s%sVI.ClearMeasurements (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);

    if ( samples == 0x4321 )
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, 1);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    else
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, samples_txt);

    if ( period_valid == 0x87654321 )
        {
        period_txt = "5.04 us";  // Defined as SAMPLE_PERIOD_MINIMUM
        //        xel_tmp = xel_tmp->next;  // Fake a double by using 2 LWORD expresssions
        }
    fprintf (prgf, "%s%sVI.SetMeasureDelay (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, period_txt);
    
    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);

    if ( flag & PPVI_MEASURE_DIFF )
        {
        fprintf (prgf, "%s%sVI.MeasureVdiffAverage (%s, %s, %s, UTL_VOID);\n", tm_indent_string, ppvi_status ? "//":"", 
                 extm_chan_txt, extm_chan_txt2, lval_ptr );
        }
    else
        {
        fprintf (prgf, "%s%sVI.MeasureVAverage (%s, %s, UTL_VOID);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, lval_ptr);
        fprintf (prgf, "%s// Measure mode is indeterminate could be VI.MeasureIAverage\n\n", tm_indent_string);
        }
    free (lval_ptr);
    }

void xlt_ppvi_measure_setup( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp, *samples_elist, *period_elist;
    LWORD        flag;
    double       period;
    const char        *period_txt;
    LWORD        period_valid;
    LWORD        samples;
    char        *samples_txt;
    char        *lval_ptr;
    PPVI_MEASURE_MODE  mode;
    SYNCBUS_LINE sync = SYNCBUS_LINE_1;
    char        *syncref, *sync_txt;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_measure_setup\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    samples_elist = xel_tmp = xel_tmp->next;
    period_elist = xel_tmp = xel_tmp->next;
    xel_tmp = xel_tmp->next;

    samples_txt = samples_elist->expr_str;
    samples = samples_elist->expr->value.vals.val;
    period_txt = period_elist->expr_str;
    period = period_elist->expr->value.vals.dn;
    period_valid = period_elist->expr->value.vals.val;

    if (( flag & PPVI_MEASURE_KEEP_FIFO ) == 0)
        fprintf (prgf, "%s%sVI.ClearMeasurements (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);

    if ( samples == 0x4321 )
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, 1);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);
    else
        fprintf (prgf, "%s%sVI.SetMeasureSamples (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, samples_txt);


    if ( period_valid == 0x87654321 )
        {
        period_txt = "5.04 us";  // Defined as SAMPLE_PERIOD_MINIMUM
        xel_tmp = xel_tmp->next;  // Fake a double by using 2 LWORD expresssions
        }
    fprintf (prgf, "%s%sVI.SetMeasureDelay (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, period_txt);


    mode = (PPVI_MEASURE_MODE) xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    if (flag & PPVI_MEAS_SYNCBUS_NUMBER)         // number
        {
        const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Sync bus number used, please define and use Sync References.\\n\",  __FILE__, __LINE__);";
        fprintf (prgf, "%s\n", err_str);
        fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);

        sync_txt = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        switch (mode)
            {
            case PPVI_INTERNAL:
                break;
            case PPVI_ASYNC_TRIGGER:
                fprintf (prgf, "%s//VI.ConnectSourceTrigger(%s, VI_TRIGGER_START, %s);\n",
                         tm_indent_string, extm_chan_txt, sync_txt);
                break;
            case PPVI_SYNC:
                fprintf (prgf, "%s//VI.ConnectSourceTrigger(%s, VI_TRIGGER_STEP, %s);\n",
                         tm_indent_string, extm_chan_txt, sync_txt);
                break;
            }
        }
    else if (flag & PPVI_MEAS_SYNCBUS_STRING)    // string ref
        {
        if ((xel_tmp->flags && VD_DATA) == 0)
            xel_tmp = xel_tmp->next;           // Skip pointer
        syncref = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        switch (mode)
            {
            case PPVI_INTERNAL:
                break;
            case PPVI_ASYNC_TRIGGER:
                fprintf (prgf, "%s%sVI.ConnectSourceTrigger(%s, VI_TRIGGER_START, %s);\n",
                         tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, syncref);
                break;
            case PPVI_SYNC:
                fprintf (prgf, "%s%sVI.ConnectSourceTrigger(%s, VI_TRIGGER_STEP, %s);\n",
                         tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, syncref);
                break;
            }
        }
    else
        {
        sync = (SYNCBUS_LINE) xel_tmp->expr->value.vals.val;  //enum
        if (sync != SYNCBUS_LINE_DISABLED)
            {
            const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Sync bus enumeration used, please define and use Sync References.\\n\",  __FILE__, __LINE__);";
            fprintf (prgf, "%s\n", err_str);
            fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);

            switch (mode)
                {
                case PPVI_INTERNAL:
                    break;
                case PPVI_ASYNC_TRIGGER:
                    fprintf (prgf, "%s//VI.ConnectSourceTrigger(%s, VI_TRIGGER_START, sync%d);\n",
                             tm_indent_string, extm_chan_txt, sync+1);
                    break;
                case PPVI_SYNC:
                    fprintf (prgf, "%s//VI.ConnectSourceTrigger(%s, VI_TRIGGER_STEP, sync%d);\n",
                             tm_indent_string, extm_chan_txt, sync+1);
                break;
                }
            }
        }

    if ( flag & PPVI_MEASURE_DIFF )
        {
            
        }
    else
        {
       switch (mode)
            {
            case PPVI_INTERNAL:
                fprintf (prgf, "%s//Measure mode set to PPVI_INTERNAL;\n", tm_indent_string);
                break;
            case PPVI_ASYNC_TRIGGER:
                fprintf (prgf, "%s//Measure mode set to PPVI_ASYNC_TRIGGER;\n", tm_indent_string);
                break;
            case PPVI_SYNC:
                fprintf (prgf, "%s//Measure mode set to PPVI_SYNC;\n", tm_indent_string);
                break;
            }
        }
    fprintf (prgf, "%s%sVI.StartMeasure(%s, VI_MEASURE_V /* Possibly VI_MEASURE_I */, VI_MEASURE_SAMPLES);\n",
             tm_indent_string, ppvi_status ? "//":"", extm_chan_txt );
    
    }

void xlt_ppvi_read_measure( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    XLT_E_LIST  *samples_elist;
    LWORD        flag;
    LWORD        samples;
    char        *samples_txt;
    char        *lval_ptr;
    char        tmp_var[128];
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_read_measure\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    samples_elist = xel_tmp = xel_tmp->next;

    samples_txt = samples_elist->expr_str;
    samples = samples_elist->expr->value.vals.val;

    if (samples_txt != NULL)
        fprintf (prgf, "%s//%s samples were specified in ppvi read instruction;\n", tm_indent_string, samples_txt );

    if (( flag & PPVI_MEASURE_KEEP_FIFO ) == 0)
        fprintf (prgf, "%s%sVI.ClearMeasurements (%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt);

    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);
    fprintf (prgf, "%s%s%s = VI.ReadMeasureSamples(%s, UTL_VOID);\n", tm_indent_string,
             ppvi_status ? "//":"", lval_ptr, extm_chan_txt );
    free (lval_ptr);

    }

void xlt_ppvi_read_measure_average( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    XLT_E_LIST  *samples_elist;
    LWORD        flag;
    LWORD        samples;
    char        *samples_txt;
    char        *lval_ptr;
    char        tmp_var[128];
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_read_mneasure_average\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    samples_elist = xel_tmp = xel_tmp->next;

    samples_txt = samples_elist->expr_str;
    samples = samples_elist->expr->value.vals.val;

    if (samples_txt != NULL)
        fprintf (prgf, "%s//%s samples were specified in ppvi read average instruction;\n",
                 tm_indent_string, samples_txt );

    if (( flag & PPVI_MEASURE_KEEP_FIFO ) == 0)
        fprintf (prgf, "%sVI.ClearMeasurements (%s);\n", tm_indent_string, extm_chan_txt);

    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);
    fprintf (prgf, "%s%s%s = VI.ReadMeasureAverage(%s, UTL_VOID);\n",
             tm_indent_string, ppvi_status ? "//":"", lval_ptr, extm_chan_txt );
    free (lval_ptr);

    }

void xlt_ppvi_readalarms( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    STMT        *rd_stmt;
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    LWORD        alarms;
    PPVI_CLAMP_ALARM_STATE calarm;
    
    PPVI_GATE_ALARM_STATE  galarm;
    char *      lval_ptr;
    char        tmp_var[128];
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_readalarms\n");
    
    //flag = getLWdFrmAP();
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    
    //alarms = getLWdFrmAP();
    alarms = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    if (s->cont == NULL)
        {
        xlt_error = 1;
        fprintf (prgf, "XLT_ERROR in xlt_ppvi_readalarms, no read action packet");
        return;
        }
    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);

    fprintf (prgf, "%s%s%s = VI.ReadAlarms(%s)", tm_indent_string, ppvi_status ? "//":"", lval_ptr, extm_chan_txt );
    switch ( alarms )
        {
        case PPVI_GATE_ALARM:
            fprintf (prgf, " & VI_ALARM_GATE;  \t//NOTE ReadAlarms clears all alarms\n");
            break;

        case PPVI_DUTY_ALARM:
            fprintf (prgf, " & VI_ALARM_DUTY_CYCLE;  \t//NOTE ReadAlarms clears all alarms\n");
            break;

        case PPVI_POS_ALARM:
            fprintf (prgf, " & VI_ALARM_CLAMP_MAX;  \t//NOTE ReadAlarms clears all alarms\n");
            break;

        case PPVI_NEG_ALARM:
            fprintf (prgf, " & VI_ALARM_CLAMP_MIN;  \t//NOTE ReadAlarms clears all alarms\n");
            break;

        case PPVI_CLAMP_ALARMS:
            fprintf (prgf, " & VI_ALARM_CLAMP;  \t//NOTE ReadAlarms clears all alarms\n");
            break;

        default:
            fprintf (prgf, ";  \t//NOTE ReadAlarms clears all alarms\n");
            
        }
    free (lval_ptr);
    }

void xlt_ppvi_clearalarm( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    LWORD        state;
    char        tmp_var[128];

    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_clearalarm\n");
    
    //flag = getLWdFrmAP();
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    
    //state = getLWdFrmAP();
    state = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    
    fprintf (prgf, "%s%sVI.ReadAlarms(%s);   //NOTE ReadAlarms clears all alarms\n", tm_indent_string,
             ppvi_status ? "//":"", extm_chan_txt );
    }

void xlt_ppvi_ammeter( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    
    fprintf (prgf, "%s//Ppvi ammeter syntax not supported\n", tm_indent_string );
    }

void xlt_ppvi_measure_fifo( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    WORD        tempw;
    char        tmp_var[128];

    fprintf (prgf, "%s//Ppvi measure into fifo(%s) instruction here\n", tm_indent_string, extm_chan_txt );
    }

void xlt_ppvi_wait_pulse( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;

    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_wait_pulse\n");
    
    //flag = getLWdFrmAP();
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    
    fprintf (prgf, "%s%sVI.WaitForCharge(%s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt );
    }

void xlt_ppvi_set_bandwidth( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    LWORD        bandwidth;
   
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_bandwidth\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    bandwidth = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%sVI.SetBandwidth(%s, %f Khz);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, (float)bandwidth);
    }

void xlt_ppvi_set_iclamps( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_RANGES  range = PPVI_RANGE_AUTO;
    char        *imax_txt, *imin_txt;
    const char        *rvalue = "0.0";
   
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_iclamps\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    if ( flag & PPVI_SET_IRANGE )
        {
        range = (PPVI_RANGES) xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        rvalue = ppvi_range_to_val(range);
        fprintf (prgf, "%s%sVI.SetMeasureIRange (%s, %s);\n",tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, rvalue);
        }

    imax_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    imin_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%sVI.SetClampsI (%s, %s * ((%s)/100.0), -%s * ((%s)/100.0));\n",
             tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, rvalue, imax_txt, rvalue, imin_txt);
    }

void xlt_ppvi_set_vclamps( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_RANGES  range = PPVI_RANGE_AUTO;
    char        *vmax_txt, *vmin_txt;
    const char        *rvalue = "0.0";
   
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_vclamps\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    if ( flag & PPVI_SET_VRANGE )
        {
        range = (PPVI_RANGES) xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        rvalue = ppvi_range_to_val(range);
        fprintf (prgf, "%s%sVI.SetMeasureVRange (%s, %s);\n",tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, rvalue);
        }

    vmax_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    vmin_txt = xel_tmp->expr_str;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%sVI.SetClampsV (%s, %s * ((%s)/100.0), -%s * ((%s)/100.0));\n",
             tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, rvalue, vmax_txt, rvalue, vmin_txt);
    }

void xlt_ppvi_set_rails( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_POWER_RAIL posrail, negrail;
    const char        *pos_txt, *neg_txt;

    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_rails\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    posrail = (PPVI_POWER_RAIL) xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    pos_txt = ppvi_rail_to_val(posrail);

    negrail = (PPVI_POWER_RAIL) xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    neg_txt = ppvi_rail_to_val(negrail);

    fprintf (prgf, "%s%sVI.SetRailsV (%s, %s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, pos_txt, neg_txt);
    }

void xlt_ppvi_check_calibration( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;

    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s// Cal factor status is not supported\n", tm_indent_string);
    }

void xlt_ppvi_set_pulse( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    PPVI_GATE_TRIG_MODE  trigger;
    PPVI_GATE_SOURCE  source;
    SYNCBUS_LINE line = SYNCBUS_LINE_1;
    char        *syncref, *sync_txt, *onTime;
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_set_pulse\n");
    
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    if (flag & PPVI_PULSE_SYNC)
        {
        onTime = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        fprintf (prgf, "%s%sVI.SetGateTime (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, onTime);
        }

    source = (PPVI_GATE_SOURCE)xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;

    fprintf (prgf, "%s%sVI.SetGateMode (%s, %s);\n", tm_indent_string, ppvi_status ? "//":"", extm_chan_txt,
             (source == PPVI_SYNCBUS) ? "VI_GATE_TRIGGERED" : "VI_GATE_NO_AUTO_OFF");

    if (flag & PPVI_MEAS_SYNCBUS_NUMBER)         // number
        {
        const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Sync bus number used, please define and use Sync References.\\n\",  __FILE__, __LINE__);";
        fprintf (prgf, "%s\n", err_str);
        fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);

        sync_txt = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        trigger = (PPVI_GATE_TRIG_MODE)xel_tmp->expr->value.vals.val;
        fprintf (prgf, "%s//VI.ConnectSourceTrigger (%s, VI_TRIGGER_GATE, %s);  // Trigger mode %s\n",
                 tm_indent_string, extm_chan_txt, sync_txt, (trigger == PPVI_EDGE)? "edge" : "level");
        }
    
    else if (flag & PPVI_MEAS_SYNCBUS_STRING)    // string ref
        {
        if ((xel_tmp->flags && VD_DATA) == 0)
            xel_tmp = xel_tmp->next;           // Skip pointer
        syncref = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        trigger = (PPVI_GATE_TRIG_MODE)xel_tmp->expr->value.vals.val;
        fprintf (prgf, "%s%sVI.ConnectSourceTrigger (%s, VI_TRIGGER_GATE, %s);  // Trigger mode %s\n",
                 tm_indent_string, ppvi_status ? "//":"", extm_chan_txt, syncref, (trigger == PPVI_EDGE)? "edge" : "level");
        }
    else
        {
        const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Sync bus enumeration used, please define and use Sync References.\\n\",  __FILE__, __LINE__);";
        fprintf (prgf, "%s\n", err_str);
        fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);
        
        line = (SYNCBUS_LINE) xel_tmp->expr->value.vals.val;  //enum
        xel_tmp = xel_tmp->next;
        trigger = (PPVI_GATE_TRIG_MODE)xel_tmp->expr->value.vals.val;
        if (line != SYNCBUS_LINE_DISABLED)
            {
            fprintf (prgf, "%s//VI.ConnectSourceTrigger (%s, VI_TRIGGER_GATE, sync%d);  // Trigger mode %s\n",
                     tm_indent_string, extm_chan_txt, line + 1, (trigger == PPVI_EDGE)? "edge" : "level");
            }
        else
            fprintf (prgf, "%s//VI.ConnectSourceTrigger (%s, VI_TRIGGER_GATE, /*Syncline Disabled*/);  // Trigger mode %s\n",
                     tm_indent_string, extm_chan_txt, (trigger == PPVI_EDGE)? "edge" : "level");
        }
    }

void xlt_ppvi_read_fifo_capture_count( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp)
    {
    STMT        *rd_stmt;
    XLT_E_LIST  *xel_tmp;
    LWORD        flag;
    LWORD        alarms;
    char *      lval_ptr;
    char        tmp_var[128];
    
    if (ppvi_dbg_rtn_print)
        fprintf (prgf, "PPVI_DBG: xlt_ppvi_read_fifo_capture_count\n");
    
    //flag = getLWdFrmAP();
    xel_tmp = xlt_fp->elist;
    flag = xel_tmp->expr->value.vals.val;
    xel_tmp = xel_tmp->next;
    
    if (s->cont == NULL)
        {
        xlt_error = 1;
        fprintf (prgf, "XLT_ERROR in xlt_ppvi_readalarms, no read action packet");
        return;
        }
    // Get the variable to read into
    lval_ptr = xlt_ap_read_var (s->cont);

    fprintf (prgf, "%s%s%s = VI.ReadMeasureCount(%s, UTL_VOID);\n", tm_indent_string,
             ppvi_status ? "//":"", lval_ptr, extm_chan_txt );
    free (lval_ptr);
    }


      
XLT_EXTM_FPTR xlt_extm_func[] = 
{ 
  xlt_ppvi_init,                 // PPVI_OP_INIT
  xlt_ppvi_gate,                 // PPVI_OP_GATE
  xlt_ppvi_connect,              // PPVI_OP_CONNECT
  xlt_ppvi_disconnect,           // PPVI_OP_DISCONNECT
  xlt_ppvi_connectms,            // PPVI_OP_CONNECTMS
  xlt_ppvi_disconnectms,         // PPVI_OP_DISCONNECTMS
  xlt_ppvi_modconnect_incomplete,// PPVI_OP_MODCONNECT_INCOMPLETE
  xlt_ppvi_modconnect,           // PPVI_OP_MODCONNECT
  xlt_ppvi_conn_ground_sense,    // PPVI_OP_CONN_GROUND_SENSE,
  xlt_ppvi_connect_cal_bus,      // PPVI_OP_CONNECT_CAL,
  xlt_ppvi_disconnect_cal_bus,   // PPVI_OP_DISCONNECT_CAL,
  xlt_ppvi_setclamps,            // PPVI_OP_SETCLAMPS      -- Obsolete
  xlt_ppvi_setmeasure,           // PPVI_OP_SETMEASURE
  xlt_ppvi_setvoltage,           // PPVI_OP_SETVOLTAGE
  xlt_ppvi_setcurrent,           // PPVI_OP_SETCURRENT

  xlt_ppvi_measure,              // PPVI_OP_MEAS
  xlt_ppvi_measure_average,      // PPVI_OP_MEASAVE
  xlt_ppvi_measure_setup,        // PPVI_OP_MEASSETUP
  xlt_ppvi_read_measure,         // PPVI_OP_READMEAS
  xlt_ppvi_read_measure_average, // PPVI_OP_READMEASAVE

  xlt_ppvi_readalarms,           // PPVI_OP_READALARMS
  xlt_ppvi_clearalarm,           // PPVI_OP_CLEARALARM
  xlt_ppvi_ammeter,              // PPVI_OP_AMMETER

  xlt_ppvi_measure_fifo,         // PPVI_OP_MEASFIFO
  xlt_ppvi_wait_pulse,           // PPVI_OP_WAITPULSE

  xlt_ppvi_set_bandwidth,        // PPVI_OP_SETBANDWIDTH
  xlt_ppvi_set_iclamps,          // PPVI_OP_ICLAMPS
  xlt_ppvi_set_vclamps,          // PPVI_OP_VCLAMPS

  xlt_ppvi_set_rails,            // PPVI_OP_SETRAIL
  xlt_ppvi_check_calibration,    // PPVI_CHECK_CAL
  xlt_ppvi_set_pulse,            // PPVI_OP_SETPULSE
  xlt_ppvi_read_fifo_capture_count // PPVI_OP_READ_FIFO_CAPTURE_COUNT SPR114552_DROTH
};

void  trans_ppvi ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
    {
    XLT_FP_LIST *fp_ptr;
    XLT_E_LIST  *xel_tmp;
    XLT_EXTM_FPTR  fptr;
    int          f_idx = 0;
    char        *sys_txt;

    ppvi_status = 0;  //Starts out OK

    for (fp_ptr = xlt_fp ; fp_ptr; fp_ptr = fp_ptr->next)
        {
        if (ppvi_dbg_print)
            fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
        if ((fp_ptr->opcode >= PPVI_FIRST_OPCODE) && (fp_ptr->opcode <= PPVI_LAST_OPCODE))
            {
            f_idx = fp_ptr->opcode - PPVI_FIRST_OPCODE;  
            fptr = xlt_extm_func[f_idx];
        
            ((*fptr)(prgf, hdrf, procf, s, fp_ptr));
            }
        else if ((fp_ptr->opcode < PPVI_FIRST_OPCODE) && (fp_ptr->opcode > TM_MAX_GLOBAL_OP))
            {
            sys_txt = trans_extm_sys(prgf, hdrf, procf, s, fp_ptr, ppvi_status);
            if (ppvi_dbg_print)
                fprintf (prgf, "\t\tFP opcode = %s\n", sys_txt);
            // Since this is an extm function sys_txt gets freed when trans_extm
            // exits.
            }
        else
            {
            if (fp_ptr->opcode == EXTM_EOAP)
                if (ppvi_dbg_print)
                    fprintf (prgf, "\t\tFP opcode = EXTM_EOAP (end of action packet)\n");
            else
                {
                if (ppvi_dbg_print)
                    fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
                for (xel_tmp = fp_ptr->elist; xel_tmp; xel_tmp = xel_tmp->next)
                    if (ppvi_dbg_print)
                        fprintf (prgf, "\t\t\t Arg = %s\n", xel_tmp->expr_str);
                }
            }
        }
    if (ppvi_dbg_print)
        fprintf (prgf, "\n\n");
    
    }
