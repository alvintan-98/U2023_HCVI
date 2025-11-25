/*
 *  trans_cpmu.c - Stubs and implementations of cpmu translation routines
 *
 *  Revision History:
 *
 *      05-15-2009    ken     Created
 */
#include "include/trans_cpmu.h"

#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "/vobs/testscape/Extm/extm_opcodes.h"
#include "include/trans_extm.h"
//#include "/vobs/ltx_drivers/vx_driver/extm_wrapper_auto.h"
//#include "/vobs/ltx_drivers/sw_api_extm/extm_wrapper_def.h"

BOOL         cpmu_dbg_print = FALSE;
BOOL         cpmu_dbg_rtn_print = FALSE;
LWORD        cpmu_status = 0;   // If error condition is in effect so all output is commented

unsigned short count_chan, site, typ, num_site;
unsigned long len, num_elem_right, num_elem_sec_right, str_len_extm, str_act_len;
unsigned long long extm_common_flag1, extm_common_flag2;

char *extm_digital_chan_txt;
char *extm_digital_chan_txt2;

void xlt_connect_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *ival_ptr = 0;
    char *fimax_ptr = 0;
    char *vrng_ptr = 0;
    char *vmin_ptr = 0;
    char *vmax_ptr = 0;
    char *delay_ptr = 0;
    char  tmp_clamp[100];
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu fi stmt no force value\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        
    if(extm_common_flag2 & flag_connect_digital_cpmu_fi_fp_ival)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_ival)
        {
        ival_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_fimax)
        {
        fimax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_vrng)
        {
        vrng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_vmin)
        {
        vmin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_vmax)
        {
        vmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fi_fp_delay)
        {
        delay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    // If imax is set but not ival then we can't translate.

    fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string, cpmu_status ? "//":"",
             extm_digital_chan_txt );
    
    if (((ival_ptr == 0) && (fimax_ptr != 0)) || (extm_common_flag1 == flag_connect_digital_cpmu_fi_fp_fi))
        {
        fprintf (prgf, "%s%s\n", tm_indent_string, err_str);
        }

    if (ival_ptr)
        {
        if (fimax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr, fimax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr );
        }

    if ((vmax_ptr) || (vmin_ptr))
        {
        if (vmax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, vmin_ptr );
            }
        else if (vmin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, vmin_ptr );
        }

    if (vrng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureVRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vrng_ptr );
        
    if (delay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"",delay_ptr );
        
    return;
    }

void xlt_connect_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *vval_ptr = 0;
    char *fvmax_ptr = 0;
    char *irng_ptr = 0;
    char *iclamps_ptr = 0;
    char *imin_ptr = 0;
    char *imax_ptr = 0;
    char *vdelay_ptr = 0;
    char  tmp_clamp[100];
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

    
    if(extm_common_flag2 & flag_connect_digital_cpmu_fv_fp_vval)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }

    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_vval)
        {
        vval_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_fvmax)
        {
        fvmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;

        }
    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_irng)
        {
        irng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;

        }
    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_imin)
        {
        imin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;

        }
    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_imax)
        {
        imax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;

        }
    if(extm_common_flag1 & flag_connect_digital_cpmu_fv_fp_vdelay)
        {
        vdelay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;

        }

    // Now sort through the values set and create corresponding Unison syntax

    fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string, cpmu_status ? "//":"",
             extm_digital_chan_txt );

    if ((vval_ptr == 0) && (fvmax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (vval_ptr)
        {
        if (fvmax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr, fvmax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr );
        }

    if ((imax_ptr) || (imin_ptr))
        {
        if (imax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, imin_ptr );
            }
        else if (imin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, imin_ptr );
        }

    if (irng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, irng_ptr );
        
    if (vdelay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", vdelay_ptr );
        
    return;
    }

void xlt_disable_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    char *ival_ptr = 0;
    char *fimax_ptr = 0;
    char *vrng_ptr = 0;
    char *vmin_ptr = 0;
    char *vmax_ptr = 0;
    char *delay_ptr = 0;
    char  tmp_clamp[100];

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    
    if(extm_common_flag2 & flag_disable_digital_cpmu_fi_fp_ival)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }

    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_ival)
        {
        ival_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_fimax)
        {
        fimax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_vrng)
        {
        vrng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_vmin)
        {
        vmin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_vmax)
        {
        vmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fi_fp_delay)
        {
        delay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    // Now sort through the values set and create corresponding Unison syntax
    
    // Gate off all chans specified to implement disable
    fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ );\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt );
        
    if ((ival_ptr == 0) && (fimax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (ival_ptr)
        {
        if (fimax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr, fimax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr );
        }

    if ((vmax_ptr) || (vmin_ptr))
        {
        if (vmax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, vmin_ptr );
            }
        else if (vmin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, vmin_ptr );
        }

    if (vrng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureVRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vrng_ptr );
        
    if (delay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"",delay_ptr );
        
    return;
    }

void xlt_disable_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *vval_ptr = 0;
    char *fvmax_ptr = 0;
    char *irng_ptr = 0;
    char *iclamps_ptr = 0;
    char *imin_ptr = 0;
    char *imax_ptr = 0;
    char *vdelay_ptr = 0;
    char  tmp_clamp[100];
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    
    
    if(extm_common_flag2 & flag_disable_digital_cpmu_fv_fp_vval)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }
    
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_vval)
        {
        vval_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_fvmax)
        {
        fvmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_irng)
        {
        irng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_imin)
        {
        imin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_imax)
        {
        imax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disable_digital_cpmu_fv_fp_vdelay)
        {
        vdelay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    // Gate off all chans specified to implement disable
    fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ );\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt );
        
    if ((vval_ptr == 0) && (fvmax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (vval_ptr)
        {
        if (fvmax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr, fvmax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr );
        }

    if ((imax_ptr) || (imin_ptr))
        {
        if (imax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, imin_ptr );
            }
        else if (imin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                 cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, imin_ptr );
        }

    if (irng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, irng_ptr );
        
    if (vdelay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", vdelay_ptr );
        
    return;
    }

void xlt_disconnect_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *ival_ptr = 0;
    char *fimax_ptr = 0;
    char *vrng_ptr = 0;
    char *vmin_ptr = 0;
    char *vmax_ptr = 0;
    char *delay_ptr = 0;
    char  tmp_clamp[100];
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    
    if(extm_common_flag2 & flag_disconnect_digital_cpmu_fi_fp_ival)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }


    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_ival)
        {
        ival_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_fimax)
        {
        fimax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_vrng)
        {
        vrng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_vmin)
        {
        vmin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_vmax)
        {
        vmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fi_fp_delay)
        {
        delay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    
    // If imax is set but not ival then we can't translate.

    if ((ival_ptr == 0) && (fimax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (ival_ptr)
        {
        if (fimax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr, fimax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr );
        }

    if ((vmax_ptr) || (vmin_ptr))
        {
        if (vmax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, vmin_ptr );
            }
        else if (vmin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, vmin_ptr );
        }

    if (vrng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureVRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vrng_ptr );
        
    if (delay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"",delay_ptr );
        
    fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string, cpmu_status ? "//":"",
             extm_digital_chan_txt );
    
    return;
    }

void xlt_disconnect_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *vval_ptr = 0;
    char *fvmax_ptr = 0;
    char *irng_ptr = 0;
    char *iclamps_ptr = 0;
    char *imin_ptr = 0;
    char *imax_ptr = 0;
    char *vdelay_ptr = 0;
    char  tmp_clamp[100];
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

    if(extm_common_flag2 & flag_disconnect_digital_cpmu_fv_fp_vval)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }

    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_vval)
        {
        vval_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_fvmax)
        {
        fvmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_irng)
        {
        irng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_imin)
        {
        imin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_imax)
        {
        imax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_disconnect_digital_cpmu_fv_fp_vdelay)
        {
        vdelay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    if ((vval_ptr == 0) && (fvmax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (vval_ptr)
        {
        if (fvmax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr, fvmax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr );
        }

    if ((imax_ptr) || (imin_ptr))
        {
        if (imax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, imin_ptr );
            }
        else if (imin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, imin_ptr );
        }

    if (irng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, irng_ptr );
        
        
    fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string, cpmu_status ? "//":"",
             extm_digital_chan_txt );

    if (vdelay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", vdelay_ptr );

    return;
    }

void xlt_enable_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    char *ival_ptr = 0;
    char *fimax_ptr = 0;
    char *vrng_ptr = 0;
    char *vmin_ptr = 0;
    char *vmax_ptr = 0;
    char *delay_ptr = 0;
    char  tmp_clamp[100];

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    
    if(extm_common_flag2 & flag_enable_digital_cpmu_fi_fp_ival)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }

    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_ival)
        {
        ival_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_fimax)
        {
        fimax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_vrng)
        {
        vrng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_vmin)
        {
        vmin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_vmax)
        {
        vmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fi_fp_delay)
        {
        delay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    // Gate on all chans specified to implement enable
    fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON );\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt );
        
    if ((ival_ptr == 0) && (fimax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (ival_ptr)
        {
        if (fimax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr, fimax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr );
        }

    if ((vmax_ptr) || (vmin_ptr))
        {
        if (vmax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, vmin_ptr );
            }
        else if (vmin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, vmin_ptr );
        }

    if (vrng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureVRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vrng_ptr );
        
    if (delay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", delay_ptr );
        
    return;
    }

void xlt_enable_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *vval_ptr = 0;
    char *fvmax_ptr = 0;
    char *irng_ptr = 0;
    char *iclamps_ptr = 0;
    char *imin_ptr = 0;
    char *imax_ptr = 0;
    char *vdelay_ptr = 0;
    char  tmp_clamp[100];
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    
    
    if(extm_common_flag2 & flag_enable_digital_cpmu_fv_fp_vval)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }
    
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_vval)
        {
        vval_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_fvmax)
        {
        fvmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_irng)
        {
        irng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_imin)
        {
        imin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_imax)
        {
        imax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_enable_digital_cpmu_fv_fp_vdelay)
        {
        vdelay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    // Gate on all chans specified to implement enable
    fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON );\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt );
        
    if ((vval_ptr == 0) && (fvmax_ptr != 0))
        {
        xlt_error = 1;
        fprintf (prgf, "%s%s// Force range set but not force value cannot translate\n",
                 tm_indent_string, cpmu_status ? "//":"" );
        }

    if (vval_ptr)
        {
        if (fvmax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr, fvmax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr );
        }

    if ((imax_ptr) || (imin_ptr))
        {
        if (imax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, imin_ptr );
            }
        else if (imin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, imin_ptr );
        }

    if (irng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, irng_ptr );
        
    if (vdelay_ptr)
        fprintf (prgf, "%s%sTIME.Wait(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", vdelay_ptr );
        
    return;
    }

void xlt_measure_digital_cpmu_i_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    const char* err_gang_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu measure ganged found\\n\", __FILE__, __LINE__);";
    char  sitevar[100], tmp_meas[100];
    char *imax_ptr = 0;
    char *avg_ptr = 0;
    char *lolim_ptr = 0;
    char *hilim_ptr = 0;
    char *dlog_msg_ptr = 0;
    char *delay_ptr = 0;
    char *lval_ptr = 0;
    PROC *proc_ptr = 0;
    ARG_LIST *args = 0;
    STMT *continue_s = s->cont;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu missing limit\\n\", __FILE__, __LINE__);";

    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

/*     fprintf (prgf, "%s%s// XLT_INFO Flags: 1 = [%08X]  2 = [%08X]\n", tm_indent_string, */
/*              cpmu_status ? "//":"", extm_common_flag1, extm_common_flag2 ); */
    
    if(extm_common_flag2 == 0)
	{
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_imax)
            {
            imax_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_avg)
            {
            avg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_delay)
            {
            delay_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_lolim)
            {
            lolim_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_hilim)
            {
            hilim_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_dlog_msg)
            {
            xel_tmp = xel_tmp->next;  // Skip flag
            dlog_msg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        }
    
    // Gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_bbm)
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);

    if(extm_common_flag1 & (flag_measure_digital_cpmu_i_fp_bbm | flag_measure_digital_cpmu_i_fp_dcl |
           flag_measure_digital_cpmu_i_fp_mbb ))
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
    
    fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt);
        
    if(extm_common_flag1 & (flag_measure_digital_cpmu_i_fp_bbm | flag_measure_digital_cpmu_i_fp_dcl |
           flag_measure_digital_cpmu_i_fp_mbb ))
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_mbb)
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);

     // Now sort through the values set and create corresponding Unison syntax

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_ser)
        fprintf (prgf, "%s%sCPMU.SetMeasureMethod(MEASURE_SERIAL);\n", tm_indent_string,
                 cpmu_status ? "//":"");

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_par)
        fprintf (prgf, "%s%sCPMU.SetMeasureMethod(MEASURE_PARALLEL);\n", tm_indent_string,
                 cpmu_status ? "//":"");

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_gang)
        fprintf (prgf, "%s%s%s \n", tm_indent_string, cpmu_status ? "//":"", err_gang_str);


        
    if (imax_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr );
        
    if (avg_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureSamples(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, avg_ptr );
        
    if (dlog_msg_ptr)
        fprintf (prgf, "%s%sDLOG.Text(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", dlog_msg_ptr );

    if (delay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, delay_ptr );

    if (continue_s == NULL)
        {
        xlt_error = 1;
        fprintf (prgf, "XLT_ERROR in xlt_measure_digital_cpmu_i_fp, no read action packet");
        return;
        }
    
    // The continuation statement had better be an extm read array!
    
    proc_ptr = &continue_s->typ.proc;
    args = proc_ptr->args;
    lval_ptr = translate_single_arg(args);

    sprintf (sitevar, "XLT__TMP_SITE_VAR_%04d", tmp_var_index++);
    sprintf (tmp_meas, "XLT__TMP_MEAS_VAR_%04d", tmp_var_index++);
    
    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_fintob)  // Boolean result
        {
        fprintf (prgf, "%s%sFloatM %s;\n", tm_indent_string,
                 cpmu_status ? "//":"", tmp_meas );
        fprintf (prgf, "%s%sCPMU.MeasureIAverage(%s, %s, UTL_VOID);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tmp_meas );

        if ((lolim_ptr == 0)||(hilim_ptr ==0))
            {
            fprintf (prgf, "%s%s\n", tm_indent_string, err_str);
            xlt_error = 1;
            return;
            }
        else
            {
            fprintf (prgf, "%s%sfor (SiteIter %s = ActiveSites.Begin(); !%s.End(); %s++)\n%s%s    {\n",
                     tm_indent_string, cpmu_status ? "//":"", sitevar, sitevar, sitevar,
                     tm_indent_string , cpmu_status ? "//":"");
            fprintf (prgf, "%s%s    %s[*%s] = (%s > %s[*%s]) || (%s[*%s] > %s);\n",
                     tm_indent_string, cpmu_status ? "//":"",lval_ptr, sitevar, lolim_ptr,
                     tmp_meas, sitevar, tmp_meas, sitevar, hilim_ptr);
            fprintf (prgf, "%s%s    }\n", tm_indent_string , cpmu_status ? "//":"");
            }
        }
    else
        {
        fprintf (prgf, "%s%sCPMU.MeasureIAverage(%s, %s, UTL_VOID);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, lval_ptr );
        }
    
    // More gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_bbm)
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_mbb )
        {
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_i_fp_dcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        
    return;
    }

void xlt_measure_digital_cpmu_ti_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    char *timax_ptr = 0;
    char *tavg_ptr = 0;
    char *tdelay_ptr = 0;
    char *limit_struct_ptr = 0;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu using limit struct\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

/*     fprintf (prgf, "%s%s// XLT_INFO Flags: 1 = [%08X]  2 = [%08X]\n", tm_indent_string, */
/*              cpmu_status ? "//":"", extm_common_flag1, extm_common_flag2 ); */
/*     fprintf (prgf, "xlt_measure_digital_cpmu_ti_fp\n"); */

    if(extm_common_flag2 == 0)
	{
        if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_timax)
            {
            timax_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tavg)
            {
            tavg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tdelay)
            {
            tdelay_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tiwithf)
            {
            limit_struct_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
	}

    // Gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tbbm)
        {
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tmbb )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tdcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);


    if (timax_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, timax_ptr );
        
    if (tavg_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureSamples(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tavg_ptr );
        
    if (tdelay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tdelay_ptr );

    if (limit_struct_ptr)
        fprintf (prgf, "%s%s\n", tm_indent_string, err_str);


    // More gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tbbm)
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tmbb )
        {
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_ti_fp_tdcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        
    return;
    }

void xlt_measure_digital_cpmu_v_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char  sitevar[100], tmp_meas[100];
    char *vmax_ptr = 0;
    char *vavg_ptr = 0;
    char *vlolim_ptr = 0;
    char *vhilim_ptr = 0;
    char *vdlog_msg_ptr = 0;
    char *vdelay_ptr = 0;
    char *lval_ptr = 0;
    PROC *proc_ptr = 0;
    ARG_LIST *args = 0;
    STMT *continue_s = s->cont;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu missing limit\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

/*     fprintf (prgf, "%s%s// XLT_INFO Flags: 1 = [%08X]  2 = [%08X]\n", tm_indent_string, */
/*              cpmu_status ? "//":"", extm_common_flag1, extm_common_flag2 ); */
/*     fprintf (prgf, "xlt_measure_digital_cpmu_v_fp\n"); */
    
   
    if(extm_common_flag2 == 0)
	{
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vmax)
            {
            vmax_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vavg)
            {
            vavg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vdelay)
            {
            vdelay_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vlolim)
            {
            vlolim_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vhilim)
            {
            vhilim_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vdlog_msg)
            {
            xel_tmp = xel_tmp->next;  // Skip flag
            vdlog_msg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        }

    // Gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vbbm)
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);

    if(extm_common_flag1 & (flag_measure_digital_cpmu_v_fp_vbbm | flag_measure_digital_cpmu_v_fp_vdcl |
           flag_measure_digital_cpmu_v_fp_vmbb ))
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
    
    fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
             cpmu_status ? "//":"", extm_digital_chan_txt);
        
    if(extm_common_flag1 & (flag_measure_digital_cpmu_v_fp_vbbm | flag_measure_digital_cpmu_v_fp_vdcl |
           flag_measure_digital_cpmu_v_fp_vmbb ))
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);

    if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vmbb)
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);


    // Now sort through the values set and create corresponding Unison syntax

    if (vmax_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr );
        
    if (vavg_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureSamples(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vavg_ptr );
        
    if (vdlog_msg_ptr)
        fprintf (prgf, "%s%sDLOG.Text(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", vdlog_msg_ptr );

    if (vdelay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vdelay_ptr );

    if (continue_s == NULL)
        {
        xlt_error = 1;
        fprintf (prgf, "XLT_ERROR in xlt_measure_digital_cpmu_v_fp, no read action packet");
        return;
        }
    
    // The continuation statement had better be an extm read array!
    
    proc_ptr = &continue_s->typ.proc;
    args = proc_ptr->args;
    lval_ptr = translate_single_arg(args);

    sprintf (sitevar, "XLT__TMP_SITE_VAR_%04d", tmp_var_index++);
    sprintf (tmp_meas, "XLT__TMP_MEAS_VAR_%04d", tmp_var_index++);
    
    if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vfintob)  // Boolean result
        {
        fprintf (prgf, "%s%sFloatM %s;\n", tm_indent_string,
                 cpmu_status ? "//":"", tmp_meas );
        fprintf (prgf, "%s%sCPMU.MeasureVAverage(%s, %s, UTL_VOID);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tmp_meas );

        if ((vlolim_ptr == 0)||(vhilim_ptr ==0))
            {
            fprintf (prgf, "%s%s\n", tm_indent_string, err_str);
            xlt_error = 1;
            return;
            }
        else
            {
            fprintf (prgf, "%s%sfor (SiteIter %s = ActiveSites.Begin(); !%s.End(); %s++)\n%s%s    {\n",
                     tm_indent_string, cpmu_status ? "//":"", sitevar, sitevar, sitevar,
                     tm_indent_string , cpmu_status ? "//":"");
            fprintf (prgf, "%s%s    %s[*%s] = (%s > %s[*%s]) || (%s[*%s] > %s);\n",
                     tm_indent_string, cpmu_status ? "//":"",lval_ptr, sitevar, vlolim_ptr,
                     tmp_meas, sitevar, tmp_meas, sitevar, vhilim_ptr);
            fprintf (prgf, "%s%s    }\n", tm_indent_string , cpmu_status ? "//":"");
            }
        }
    else
        {
        fprintf (prgf, "%s%sCPMU.MeasureVAverage(%s, %s, UTL_VOID);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, lval_ptr );
        }
    
    // More gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vbbm)
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vmbb )
        {
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_v_fp_vdcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        
    return;
    }

void xlt_measure_digital_cpmu_tv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *tvmax_ptr = 0;
    char *tvavg_ptr = 0;
    char *tvdelay_ptr = 0;
    char *limit_struct_ptr = 0;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu using limit struct\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

/*     fprintf (prgf, "%s%s// XLT_INFO Flags: 1 = [%08X]  2 = [%08X]\n", tm_indent_string, */
/*              cpmu_status ? "//":"", extm_common_flag1, extm_common_flag2 ); */
/*     fprintf (prgf, "xlt_measure_digital_cpmu_tv_fp\n"); */

    if(extm_common_flag2 == 0)
	{
        if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvmax)
            {
            tvmax_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvavg)
            {
            tvavg_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvdelay)
            {
            tvdelay_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
        if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvwithf)
            {
            limit_struct_ptr = xel_tmp->expr_str;
            xel_tmp = xel_tmp->next;
            }
	}

    // Gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvbbm)
        {
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvmbb )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Disconnect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvdcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_ON);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Connect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);


    if (tvmax_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tvmax_ptr );
        
    if (tvavg_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureSamples(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tvavg_ptr );
        
    if (tvdelay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, tvdelay_ptr );

    if (limit_struct_ptr)
        fprintf (prgf, "%s%s\n", tm_indent_string, err_str);


    // More gating and connecting stuff

    if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvbbm)
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvmbb )
        {
        fprintf (prgf, "%s%sDIGITAL.Connect(%s, DIGITAL_DCL_TO_DUT);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else if(extm_common_flag1 & flag_measure_digital_cpmu_tv_fp_tvdcl )
        {
        fprintf (prgf, "%s%sCPMU.Gate(%s, VI_GATE_OFF_LOZ);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        }
    else
        fprintf (prgf, "%s%sCPMU.Disconnect(%s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt);
        
    return;
    }

void xlt_read_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char  sitevar[100], tmp_conn_var[100], tmp_gate_var[100];
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu connect state found\\n\", __FILE__, __LINE__);";
    char *tmp_lval;
    PROC *proc_ptr = 0;
    ARG_LIST *args = 0;
    STMT *continue_s = s->cont;
    
    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

    sprintf (tmp_conn_var, "XLT__TMP_CONN_VAR_%04d", tmp_var_index++);
    fprintf (prgf, "%s%sConnectStateM %s;\n", tm_indent_string,
             cpmu_status ? "//":"", tmp_conn_var );

    sprintf (tmp_gate_var, "XLT__TMP_GATE_VAR_%04d", tmp_var_index++);
    fprintf (prgf, "%s%sVIGateStateM %s;\n", tm_indent_string,
             cpmu_status ? "//":"", tmp_gate_var );

    sprintf (sitevar, "XLT__TMP_SITE_VAR_%04d", tmp_var_index++);

    // All of the reads are done by continuation statements

    if(extm_common_flag2 == 0)
	{
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_ival )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetForceI(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_fimax )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetForceIRange(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_vrng )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetMeasureVRange(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_vmin )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetClampVMin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_vmax )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetClampVMax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_state )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetGateState(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_gate_var, extm_digital_chan_txt );
            fprintf (prgf, "%s%s%s = CPMU.GetConnectState(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_conn_var, extm_digital_chan_txt );
            fprintf (prgf, "%s%sfor (SiteIter %s = ActiveSites.Begin(); !%s.End(); %s++)\n%s%s    {\n",
                     tm_indent_string, cpmu_status ? "//":"", sitevar, sitevar, sitevar,
                     tm_indent_string , cpmu_status ? "//":"");
            fprintf (prgf, "%s%s    if ((%s[*%s] == CONNECT_ON) && (%s[*%s] == VI_GATE_ON))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 1; // ev_RTLS_on_off:APPLY value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else if ((%s[*%s] == CONNECT_OFF) && (%s[*%s] == VI_GATE_ON))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 6; // ev_RTLS_on_off:POWER_UP value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else if ((%s[*%s] == CONNECT_OFF) && (%s[*%s] == VI_GATE_OFF_LOZ))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 0; // ev_RTLS_on_off:REMOVE value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else \n", tm_indent_string, cpmu_status ? "//":"");
            fprintf (prgf, "%s%s        %s \n", tm_indent_string, cpmu_status ? "//":"", err_str);
            fprintf (prgf, "%s%s    }\n", tm_indent_string, cpmu_status ? "//":"");

            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fi_fp_delay )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetMeasureDelay(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
        }
    return;
    }

void xlt_read_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char  sitevar[100], tmp_conn_var[100], tmp_gate_var[100];
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu connect state found\\n\", __FILE__, __LINE__);";
    char *tmp_lval;
    PROC *proc_ptr = 0;
    ARG_LIST *args = 0;
    STMT *continue_s = s->cont;

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

    sprintf (tmp_conn_var, "XLT__TMP_CONN_VAR_%04d", tmp_var_index++);
    fprintf (prgf, "%s%sConnectStateM %s;\n", tm_indent_string,
             cpmu_status ? "//":"", tmp_conn_var );

    sprintf (tmp_gate_var, "XLT__TMP_GATE_VAR_%04d", tmp_var_index++);
    fprintf (prgf, "%s%sVIGateStateM %s;\n", tm_indent_string,
             cpmu_status ? "//":"", tmp_gate_var );

    sprintf (sitevar, "XLT__TMP_SITE_VAR_%04d", tmp_var_index++);

    // All of the reads are done by continuation statements

    if(extm_common_flag2 == 0)
	{
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rvval )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetForceV(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rfvmax )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetForceVRange(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rirng )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetMeasureIRange(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rimin )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetClampIMin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rimax )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetClampIMax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rvstate )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetGateState(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_gate_var, extm_digital_chan_txt );
            fprintf (prgf, "%s%s%s = CPMU.GetConnectState(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_conn_var, extm_digital_chan_txt );
            fprintf (prgf, "%s%sfor (SiteIter %s = ActiveSites.Begin(); !%s.End(); %s++)\n%s%s    {\n",
                     tm_indent_string, cpmu_status ? "//":"", sitevar, sitevar, sitevar,
                     tm_indent_string , cpmu_status ? "//":"");
            fprintf (prgf, "%s%s    if ((%s[*%s] == CONNECT_ON) && (%s[*%s] == VI_GATE_ON))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 1; // ev_RTLS_on_off:APPLY value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else if ((%s[*%s] == CONNECT_OFF) && (%s[*%s] == VI_GATE_ON))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 6; // ev_RTLS_on_off:POWER_UP value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else if ((%s[*%s] == CONNECT_OFF) && (%s[*%s] == VI_GATE_OFF_LOZ))\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_conn_var, sitevar, tmp_gate_var, sitevar);
            fprintf (prgf, "%s%s        %s[*%s] = 0; // ev_RTLS_on_off:REMOVE value\n",
                     tm_indent_string, cpmu_status ? "//":"",tmp_lval, sitevar);
            fprintf (prgf, "%s%s    else \n", tm_indent_string, cpmu_status ? "//":"");
            fprintf (prgf, "%s%s        %s \n", tm_indent_string, cpmu_status ? "//":"", err_str);
            fprintf (prgf, "%s%s    }\n", tm_indent_string, cpmu_status ? "//":"");

            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
	if ( extm_common_flag1 & flag_read_digital_cpmu_fv_fp_rvdelay )
            {
            proc_ptr = &continue_s->typ.proc;
            args = proc_ptr->args;
            tmp_lval = translate_single_arg(args);
            fprintf (prgf, "%s%s%s = CPMU.GetMeasureDelay(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_lval, extm_digital_chan_txt );
            if ((continue_s = continue_s->cont) == 0)
                return;  // Shouldn't happen
            }
        }
    return;
    }

void xlt_set_digital_cpmu_fi_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *ival_ptr = 0;
    char *fimax_ptr = 0;
    char *vrng_ptr = 0;
    char *vmin_ptr = 0;
    char *vmax_ptr = 0;
    char *delay_ptr = 0;
    char  tmp_clamp[100];
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu fi stmt no force value\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

/*     fprintf (prgf, "%s%s// XLT_INFO Flags: 1 = [%08X]  2 = [%08X]\n", tm_indent_string, */
/*              cpmu_status ? "//":"", extm_common_flag1, extm_common_flag2 ); */
/*     fprintf (prgf, "xlt_measure_digital_cpmu_fi_fp\n"); */

    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_ival)
        {
        ival_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_fimax)
        {
        fimax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_vrng)
        {
        vrng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_vmin)
        {
        vmin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_vmax)
        {
        vmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fi_fp_delay)
        {
        delay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    // Now sort through the values set and create corresponding Unison syntax

    if (((ival_ptr == 0) && (fimax_ptr != 0)) || (extm_common_flag1 == flag_set_digital_cpmu_fi_fp_fi))
        {
        fprintf (prgf, "%s%s\n", tm_indent_string, err_str);
        }

    if (ival_ptr)
        {
        if (fimax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr, fimax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceI(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, ival_ptr );
        }

    if ((vmax_ptr) || (vmin_ptr))
        {
        if (vmax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, vmin_ptr );
            }
        else if (vmin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampVmin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vmax_ptr, vmin_ptr );
        }

    if (vrng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureVRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vrng_ptr );
        
    if (delay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, delay_ptr );
        
    return;
    }

void xlt_set_digital_cpmu_fv_fp( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    char *vval_ptr = 0;
    char *fvmax_ptr = 0;
    char *irng_ptr = 0;
    char *iclamps_ptr = 0;
    char *imin_ptr = 0;
    char *imax_ptr = 0;
    char *vdelay_ptr = 0;
    char  tmp_clamp[100];
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Untranslatable cpmu fv stmt no force value\\n\", __FILE__, __LINE__);";

    xel_tmp = xlt_fp->elist;
    extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;

    if(extm_common_flag2 & flag_set_digital_cpmu_fv_fp_vval)
        {
        typ = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_site = (unsigned short)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        len =  (unsigned)xel_tmp->expr->value.vals.val;
        xel_tmp = xel_tmp->next;
        num_elem_right = len/(sizeof(float)*num_site);
        }
    
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_vval)
        {
        vval_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_fvmax)
        {
        fvmax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_irng)
        {
        irng_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_imin)
        {
        imin_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_imax)
        {
        imax_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }
    if(extm_common_flag1 & flag_set_digital_cpmu_fv_fp_vdelay)
        {
        vdelay_ptr = xel_tmp->expr_str;
        xel_tmp = xel_tmp->next;
        }

    // Now sort through the values set and create corresponding Unison syntax

    if (((vval_ptr == 0) && (fvmax_ptr != 0)) || (extm_common_flag1 == flag_set_digital_cpmu_fi_fp_fi))
        {
        fprintf (prgf, "%s%s\n", tm_indent_string, err_str);
        }

    if (vval_ptr)
        {
        if (fvmax_ptr)
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr, fvmax_ptr );
        else
            fprintf (prgf, "%s%sCPMU.ForceV(%s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, vval_ptr );
        }

    if ((imax_ptr) || (imin_ptr))
        {
        if (imax_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImax(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, tmp_clamp, imin_ptr );
            }
        else if (imin_ptr == 0)
            {
            sprintf (tmp_clamp, "XLT__TMP_CLAMP_VAR_%04d", tmp_var_index++);
            fprintf (prgf, "%s%sFloatM1D %s;\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp );
            fprintf (prgf, "%s%s%s = CPMU.GetClampImin(%s);\n", tm_indent_string,
                     cpmu_status ? "//":"", tmp_clamp, extm_digital_chan_txt );
            
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, tmp_clamp );
            }
        else
            fprintf (prgf, "%s%sCPMU.SetClampsI(%s, %s, %s);\n", tm_indent_string,
                     cpmu_status ? "//":"", extm_digital_chan_txt, imax_ptr, imin_ptr );
        }

    if (irng_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureIRange(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, irng_ptr );
        
    if (vdelay_ptr)
        fprintf (prgf, "%s%sCPMU.SetMeasureDelay(%s, %s);\n", tm_indent_string,
                 cpmu_status ? "//":"", extm_digital_chan_txt, vdelay_ptr );
        
    return;
    }



void  trans_cpmu ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
    {
    XLT_FP_LIST *fp_ptr;
    XLT_E_LIST  *xel_tmp;
    XLT_EXTM_FPTR  fptr;
    int          f_idx = 0;
    char        *sys_txt;

    cpmu_status = 0;  //Starts out OK

    fp_ptr = xlt_fp;

    if (cpmu_dbg_print)
        fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));

    switch (fp_ptr->opcode)
        {
        case 6008:  /* connect_digital_cpmu_fi_fp */
            xlt_connect_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6007:  /* connect_digital_cpmu_fv_fp */
            xlt_connect_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6014:  /* disable_digital_cpmu_fi_fp */
            xlt_disable_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6013:  /* disable_digital_cpmu_fv_fp */
            xlt_disable_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6010:  /* disconnect_digital_cpmu_fi_fp */
            xlt_disconnect_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6009:  /* disconnect_digital_cpmu_fv_fp */
            xlt_disconnect_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6012:  /* enable_digital_cpmu_fi_fp */
            xlt_enable_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6011:  /* enable_digital_cpmu_fv_fp */
            xlt_enable_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6006:  /* measure_digital_cpmu_i_fp */
            xlt_measure_digital_cpmu_i_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6016:  /* measure_digital_cpmu_ti_fp */
            xlt_measure_digital_cpmu_ti_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6005:  /* measure_digital_cpmu_v_fp */
            xlt_measure_digital_cpmu_v_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6015:  /* measure_digital_cpmu_tv_fp */
            xlt_measure_digital_cpmu_tv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6004:  /* read_digital_cpmu_fi_fp */
            xlt_read_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6002:  /* read_digital_cpmu_fv_fp */
            xlt_read_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6003:  /* set_digital_cpmu_fi_fp */
            xlt_set_digital_cpmu_fi_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        case 6001:  /* set_digital_cpmu_fv_fp */
            xlt_set_digital_cpmu_fv_fp(prgf, hdrf, procf, s, fp_ptr);
            break;
        }
    if (cpmu_dbg_print)
        fprintf (prgf, "\n\n");
    }

char *xlt_digital_reset (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    fprintf (prgf, "// XLT - Digital Reset Opcode encountered\n");
    return (0); 
    }

char *xlt_digital_new_status (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    fprintf (prgf, "// XLT - Digital New Status Opcode encountered\n");
    return (0); 
    }

char *xlt_digital_set_active_sites (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    fprintf (prgf, "// XLT - Digital Set active sites Opcode encountered\n");
    return (0); 
    }

char *xlt_digital_new_switches (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    fprintf (prgf, "// XLT - Digital New Switches Opcode encountered\n");
    return (0); 
    }

char *xlt_digital_new_chan_word (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel value";
    const char * err_str2 = "found where pin type value required\\n\",  __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_set (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel set value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_set2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel set value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_list (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_list2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_list_value (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_chan_list_value2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    const char * err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
    const char * err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_digital_new_pin (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_v (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_v2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

char *xlt_digital_new_pin_pgid (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin_pgid2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_c_pgid (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_c_pgid2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_v_pgid (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt = ans;
    return (ans);
    }

char *xlt_digital_new_pin_list_v_pgid2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_digital_chan_txt2 = ans;
    return (ans);
    }

void  trans_digital_sys ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp, int *total_chans)
    {
    XLT_FP_LIST *fp_ptr;
    XLT_E_LIST  *xel_tmp;
    XLT_EXTM_FPTR  fptr;
    int          f_idx = 0;
    
    char        *sys_txt;
    
    cpmu_status = 0;  //Starts out OK

    if (cpmu_dbg_print)
        fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
    switch (xlt_fp->opcode)
        {
        case 4:  /* CK_REINITIALIZE */
            xlt_digital_reset(xlt_fp, prgf, cpmu_status);
            break;
        case 64:  /* EXTM_NEW_STATUS */
            xlt_digital_new_status(xlt_fp, prgf, cpmu_status);
            break;
        case 56:  /* TM_ACTIVE_SITES */
            xlt_digital_set_active_sites(xlt_fp, prgf, cpmu_status);
            break;
        case 79: /* EXTM_NEW_SWITCHES */
            xlt_digital_new_switches(xlt_fp, prgf, cpmu_status);
            break;
        case 65:  /* EXTM_NEW_CHAN_WORD */
            xlt_digital_new_chan_word(xlt_fp, prgf, cpmu_status);
            break;
        case 66:  /* EXTM_NEW_CHAN_SET */
            if((*total_chans) == 0)
                xlt_digital_new_chan_set(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_chan_set2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 67:  /* EXTM_NEW_CHAN_LIST_C */
            if((*total_chans) == 0)
                xlt_digital_new_chan_list(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_chan_list2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 68:  /* EXTM_NEW_CHAN_LIST_V */
            if((*total_chans) == 0)
                xlt_digital_new_chan_list_value(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_chan_list_value2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 73:  /* EXTM_NEW_PIN */
            if((*total_chans) == 0)
                xlt_digital_new_pin(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 74:  /* EXTM_NEW_PIN_LIST_C */
            if((*total_chans) == 0)
                xlt_digital_new_pin_list(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin_list2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 75:  /* EXTM_NEW_PIN_LIST_V */
            if((*total_chans) == 0)
                xlt_digital_new_pin_list_v(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin_list_v2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 82:  /* EXTM_NEW_PIN_PGID */
            if((*total_chans) == 0)
                xlt_digital_new_pin_pgid(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin_pgid2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 83:  /* EXTM_NEW_PIN_LIST_C_PGID */
            if((*total_chans) == 0)
                xlt_digital_new_pin_list_c_pgid(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin_list_c_pgid2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        case 84:  /* EXTM_NEW_PIN_LIST_V_PGID */
            if((*total_chans) == 0)
                xlt_digital_new_pin_list_v_pgid(xlt_fp, prgf, cpmu_status);
            else
                xlt_digital_new_pin_list_v_pgid2(xlt_fp, prgf, cpmu_status);
            (*total_chans)++;
            break;
        }
    }
