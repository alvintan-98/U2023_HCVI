/*******************************************************************************
 *             Copyright 2009, LTX Corporation, Westwood, MA
 *
 * Author: Ken Basque
 * trans_extm.c  --  
 * 
 *******************************************************************************
 */

#include "include/trans_extm.h"
#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/extm_opcodes.h"
#include "include/tm_types.h"
#include "include/trans_extm.h"
#include "include/trans_ppvi.h"
#include "include/trans_cpmu.h"
#include "include/trans_digital.h"
#include "include/trans_dctm.h"
#include "include/trans_cbit.h"
#include "include/trans_dighr.h"


char *extm_chan_txt;
char *extm_chan_txt2;

char *xlt_extm_gen_status (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_gen_status", xlt_fp->elist->expr_str);
    return (ans); 
    }

char *xlt_get_chan (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel value";
    const char* err_str2 = "found where pin type value required\\n\",  __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_set (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel set value";
    const char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_list_c (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
    const char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_list_v (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
   const  char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
   const  char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_chan2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel value";
    const char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_set2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    const char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel set value";
    const char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_list_c2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
   const  char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
   const  char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_list_v2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    strcpy (ans, xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
   const  char* err_str = "IO.Print(stdout, \"CADXLT: \%s:\%d: Channel list value";
   const  char* err_str2 = "found where pin type value required\\n\", __FILE__, __LINE__);";
    fprintf (prgf, "%s %s %s\n", err_str, ans, err_str2);
    status = 1;  // Set channel error
    return (ans);
    }

char *xlt_get_pin (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    return (ans);
    }

char *xlt_get_pinlist_c (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    return (ans);
    }

char *xlt_get_pinlist_v (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt = ans;
    return (ans);
    }

char *xlt_get_pin2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt2 = ans;
    return (ans);
    }

char *xlt_get_pinlist2_c (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt2 = ans;
    return (ans);
    }

char *xlt_get_pinlist2_v (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s", xlt_fp->elist->expr_str);
    extm_chan_txt2 = ans;
    return (ans);
    }

char *xlt_extm_get_status_args (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_get_status_args", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_get_inventory (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_get_inventory", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_gen_user_config (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_gen_user_config", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_get_dut_pwr (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_get_dut_pwr", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_get_th_pwr (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_get_th_pwr", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_get_dut_eeprom1 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_get_dut_eeprom1", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_get_dut_eeprom2 (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_get_dut_eeprom2", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_dummy (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_dummy", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_get_dut_pwr_for_env (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_get_dut_pwr_for_env", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_check_power (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_check_power", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_set_tip (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_set_tip", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_clr_tip (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_clr_tip", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_dut_eeprom_read_processAction (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_dut_eeprom_read_processAction", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_dut_eeprom_write_processAction (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_dut_eeprom_write_processAction", xlt_fp->elist->expr_str);
    return (ans);
    }

char *xlt_extm_dut_eeprom_write_header_processAction (XLT_FP_LIST *xlt_fp, FILE *prgf, LWORD &status)
    {
    char *ans = (char *)calloc(1024, 1);
    sprintf (ans, "%s(%s)", "xlt_extm_dut_eeprom_write_header_processAction", xlt_fp->elist->expr_str);
    return (ans);
    }

static XLT_EXTM_SYS_FPTR xlt_extm_sys_func[]=
{
    xlt_extm_gen_status,           /*EXTM_STATUS*/
    xlt_get_chan,                  /*EXTM_CHAN_WORD*/
    xlt_get_set,                   /*EXTM_CHAN_SET*/
    xlt_get_list_c,                /*EXTM_CHAN_LIST_C*/
    xlt_get_list_v,                /*EXTM_CHAN_LIST_V*/
    xlt_get_chan2,                 /*EXTM_CHAN_WORD_TWO*/
    xlt_get_set2,                  /*EXTM_CHAN_SET_TWO*/
    xlt_get_list_c2,               /*EXTM_CHAN_LIST_C_TWO*/
    xlt_get_list_v2,               /*EXTM_CHAN_LIST_V_TWO*/
    xlt_get_pin,                   /*EXTM_PIN==*/
    xlt_get_pinlist_c,             /*EXTM_PIN_LIST_C==++TMID*/
    xlt_get_pinlist_v,             /*EXTM_PIN_LIST_V==++*/
    xlt_get_pin2,                  /*EXTM_PIN_TWO==++*/
    xlt_get_pinlist2_c,            /*EXTM_PIN_LIST_C_TWO==++*/
    xlt_get_pinlist2_v,            /*EXTM_PIN_LIST_V_TWO==++*/
    xlt_extm_get_status_args,      /*EXTM_SWITCHES*/
    xlt_extm_get_inventory,        /*EXTM_GET_INVENTORY*/
    xlt_extm_gen_user_config,      /*EXTM_SEND_USER_CONFIG*/
    xlt_get_dut_pwr,               /*EXTM_READ_POWER_1*/
    xlt_get_th_pwr,                /*EXTM_READ_POWER_2*/
    xlt_get_dut_eeprom1,           /*EXTM_EXTM_READ_DUT_EEPROM_1*/
    xlt_get_dut_eeprom2,            /*EXTM_EXTM_READ_DUT_EEPROM_2*/
    xlt_extm_dummy,            /*EXTM_LOAD_PINNAME*/
    xlt_get_dut_pwr_for_env,        /*EXTM_READ_POWER_3*/
    xlt_extm_check_power,            /*EXTM_CHECK_POWER_OK*/
    xlt_extm_set_tip,	       /*EXTM_SET_TIP*/
    xlt_extm_clr_tip,	       /*EXTM_CLR_TIP*/
    xlt_extm_dut_eeprom_read_processAction,   /* EXTM_DUT_EEPROM_READ_PROCESS_ACTION */
    xlt_extm_dut_eeprom_write_processAction,   /* EXTM_DUT_EEPROM_WRITE_PROCESS_ACTION */
    xlt_extm_dut_eeprom_write_header_processAction,   /* EXTM_DUT_EEPROM_WRITE_HEADER_PROCESS_ACTION */
};

char *trans_extm_sys ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp, LWORD &status)
    {
    XLT_FP_LIST *fp_tmp;
    XLT_E_LIST  *xel_tmp;

    XLT_EXTM_SYS_FPTR  fptr;
    int          f_idx = EXTM_FIRST_OPCODE;
    int          f_base;
    char        *result;

    f_base = (int)(xlt_fp->opcode);
    f_idx = f_base - f_idx;  
        
    fptr = xlt_extm_sys_func[f_idx];

    result = ((*fptr)(xlt_fp, prgf, status));

    if (status != 0)  // unable to translate into legal Unison
        fprintf (prgf, "IO.Print(stdout, \"CADXLT: %s\\n\");\n", s->txt);

    return (result);
    }

char *trans_extm ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
    {
    XLT_FP_LIST *fp_tmp;
    XLT_E_LIST  *xel_tmp;

    XLT_EXTM_SYS_FPTR  fptr;
    int          f_idx = 0;

    extm_chan_txt = NULL;
    extm_chan_txt2 = NULL;
    
    if (xlt_fp->opcode == TM_EXTM_06) // ppvi
        {
        // Step past the ppvi opcode
        xlt_fp = xlt_fp->next;

        trans_ppvi(prgf, hdrf, procf, s, xlt_fp);
        }

    if (xlt_fp->opcode == TM_EXTM_13) // digital
        {
        // Step past the ppvi opcode
        xlt_fp = xlt_fp->next;

        trans_digital(prgf, hdrf, procf, s, xlt_fp);
        }

    if (xlt_fp->opcode == TM_EXTM_12) // dctm
        {
        // Step past the dctm opcode
        xlt_fp = xlt_fp->next;

        trans_dctm(prgf, hdrf, procf, s, xlt_fp);
        }

    if (xlt_fp->opcode == TM_EXTM_32) // cbit
        {
        // Step past the cbit opcode
        xlt_fp = xlt_fp->next;

        trans_cbit(prgf, hdrf, procf, s, xlt_fp);
        }

    if (xlt_fp->opcode == TM_EXTM_14) // dighr
        {
        // Step past the dighr opcode
        xlt_fp = xlt_fp->next;

        trans_dighr(prgf, hdrf, procf, s, xlt_fp);
        }



    if (extm_chan_txt)
        free (extm_chan_txt);
    if (extm_chan_txt2)
        free (extm_chan_txt2);
    
    return (0);
    }

