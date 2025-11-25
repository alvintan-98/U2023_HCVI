/*
 *  trans_bifs.c - Stubs and implementations of bif translation routines
 *
 *  Revision History:
 *
 *      02-25-2009    ken     Created
 *      03-26-2009    ken     Added STMT *s to args in case bif has to
 *                            reparse the txt like print does.
 */
#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/sock_ipc.hxx" 
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/gen.h"
#include "include/gen.h"
#include "include/expr.h"
#include "include/translator.h"
#include "include/globals.h"
#include "include/lex.h"

/*    Miscellaneous                        */
char *xlt_inline_bif (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024,1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_inline_bif");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*    0 * F_NOT_A_BIF                      */
char *xlt_bad_bif (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024,1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bad_bif");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*    1 * F_SET_PRIORITY                   */
char *xlt_spl (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_spl");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*    2 * F_EXEC_PROC                      */
char *xlt_exec (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_exec");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   10 * F_IO_ERRNUM                      */
char *xlt_get_io_errnum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_io_errnum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   11 * F_GET_ERRNUM                     */
char *xlt_get_errnum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_errnum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   12 * F_CLR_ERRNUM                     */
char *xlt_clr_errnum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_clr_errnum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   13 * F_ERRNUM_TEXT                    */
char *xlt_errnum_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_errnum_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   14 * F_GENERATE_FAULT                 */
char *xlt_generate_fault (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_generate_fault");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   15 * F_HALT_ON_MATH_ERROR             */
char *xlt_halt_on_math_error (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_halt_on_math_error");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   16 * F_MATH_ERROR_OCCURRED            */
char *xlt_math_error_occurred (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_math_error_occurred");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   17 * F_REPORT_FAULT_TEXT              */
char *xlt_report_fault_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_report_fault_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   18 * F_MISSING_RETURN                 */
char *xlt_missing_return (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_missing_return");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   20 * F_RD_ALARMS_ARRAY                */
char *xlt_rd_al_ar (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rd_al_ar");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   21 * F_RD_ALARMS_BOOL                 */
char *xlt_rd_al_b (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rd_al_b");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   22 * F_RD_ALARMS_BFUNC                */
char *xlt_b_rd_al (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_b_rd_al");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   23 * F_ENABLE_ALARMS                  */
char *xlt_alm_ena (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_alm_ena");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   24 * F_DISABLE_ALARMS                 */
char *xlt_alm_dis (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_alm_dis");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   25 * F_CLEAR_ALARMS                   */
char *xlt_clear_alms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_clear_alms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   26 * F_OPEN_ALARM_WINDOW              */
char *xlt_wndw_opn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wndw_opn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   27 * F_CLOSE_ALARM_WINDOW             */
char *xlt_wndw_cls (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wndw_cls");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   40 * F_TIME                           */
char *xlt_time_bif (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.GetTime");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   41 * F_DATE                           */
char *xlt_date_bif (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.GetDate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   50 * F_APOLLO_CMD                     */
char *xlt_apollo_cmd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_apollo_cmd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   51 * F_TESTER_NAME                    */
char *xlt_tester_name (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.GetTesterName");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   52 * F_PROGRAM_NAME                   */
char *xlt_tp_name (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.GetProgramName");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   56 * F_HEAD_NUMBER                    */
char *xlt_head_number (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_head_number");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   57 * F_PROGRAM_DATE                   */
char *xlt_prog_date (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_prog_date");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   58 * F_PROGRAM_TIME                   */
char *xlt_prog_time (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_prog_time");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   60 * F_TM_LOAD_FILE                   */
char *xlt_tm_load_file (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tm_load_file");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   61 * F_PROGRAM_LOAD_PATH              */
char *xlt_tp_path (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.GetProgramPath");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   62 * F_SIM_QUERY                      */
char *xlt_tester_simulated (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.TesterSimulated");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   63 * F_NIC_SHELL_COMMAND              */
char *xlt_nic_shell_command (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_nic_shell_command");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   64 * F_WAIT_FOR_NIC_SHELL_COMMAND     */
char *xlt_wait_for_nic_shell_command (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wait_for_nic_shell_command");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   65 * F_TESTER_OS                      */
char *xlt_tester_os (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.GetTesterOS");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   66 * F_TC_TYPE                        */
char *xlt_tc_type (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tc_type");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   67 * F_LTX_DMPSTK                     */
char *xlt_ltx_dmpstk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_dmpstk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   68 * F_LTX_SETDBG                     */
char *xlt_ltx_setdbg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_setdbg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   69 * F_TESTER_TYPE                    */
char *xlt_tester_type (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tester_type");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   70 * F_TESTHEAD_TYPE                  */
char *xlt_testhead_type (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "SYS.GetTestHeadType");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   71 * F_DIGITAL_USE_MODEL              */
char *xlt_digital_use_model (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_digital_use_model");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   80 * F_CRATES_PRESENT                 */
char *xlt_crates_present (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_crates_present");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   81 * F_BOARDS_PRESENT                 */
char *xlt_boards_present (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_boards_present");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   82 * F_READ_EEPROM                    */
char *xlt_id_eeprom (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_id_eeprom");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   83 * F_READ_EE_ADDR                   */
char *xlt_rd_eeprom_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rd_eeprom_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   84 * F_SET_EE_ADDR                    */
char *xlt_wr_eeprom_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wr_eeprom_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   85 * F_DUT_EEPROM_READ                */
char *xlt_dut_eeprom_read_eefct (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dut_eeprom_read_eefct");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   86 * F_DUT_EEPROM_WRITE               */
char *xlt_dut_eeprom_write_eefct (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dut_eeprom_write_eefct");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*   87 * F_DUT_EEPROM_WRITE_HEADER        */
char *xlt_dut_eeprom_write_header_eefct (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dut_eeprom_write_header_eefct");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  100 * F_START_TIMER                    */
char *xlt_f_start_timer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.StartTimer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  101 * F_STOP_TIMER                     */
char *xlt_f_stop_timer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.StopTimer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  102 * F_SNAP_TIMER                     */
char *xlt_f_snap_timer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.GetTimer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  110 * F_WORD_WAIT                      */
char *xlt_w_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    if (bif_args)
        {
        sprintf (bif_txt, "TIME.Wait (FloatS %s)", bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  111 * F_LWORD_WAIT                     */
char *xlt_u_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    if (bif_args)
        {
        sprintf (bif_txt, "TIME.Wait (FloatS %s)", bif_args);

        free (bif_args);
        }
    return (bif_txt);
    }

/*  112 * F_SHORT_WAIT                     */
char *xlt_s_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    if (bif_args)
        {
        sprintf (bif_txt, "TIME.Wait (FloatS %s)", bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  113 * F_INTEGER_WAIT                   */
char *xlt_i_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    if (bif_args)
        {
        sprintf (bif_txt, "TIME.Wait (FloatS %s)", bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  114 * F_FLOAT_WAIT                     */
char *xlt_f_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.Wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  115 * F_DOUBLE_WAIT                    */
char *xlt_d_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "TIME.Wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  120 * F_SEND_AP                        */
char *xlt_xmit_apk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_xmit_apk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  121 * F_RCV_DATA                       */
char *xlt_rcv_data (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rcv_data");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  130 * F_COPY_DATA                      */
char *xlt_cpy_data (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cpy_data");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  131 * F_SET_ARR                        */
char *xlt_set_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  132 * F_READ_ARR                       */
char *xlt_rd_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rd_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  133 * F_SET_ADR                        */
char *xlt_set_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  134 * F_READ_ADR                       */
char *xlt_rd_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rd_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  135 * F_LTX_SET_ADR                    */
char *xlt_ltx_set_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_set_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  136 * F_LTX_READ_ADR                   */
char *xlt_ltx_rd_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_rd_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  137 * F_LTX_IS_MEM                     */
char *xlt_ltx_is_mem (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_is_mem");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  138 * F_LTX_SET_L_ADR                  */
char *xlt_ltx_set_l_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_set_l_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  139 * F_LTX_READ_L_ADR                 */
char *xlt_ltx_rd_l_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ltx_rd_l_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  140 * F_DELETE                         */
char *xlt_fio_delete (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.Delete");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  141 * F_OPEN                           */
char *xlt_fio_open (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char** bif_args = translate_bif_args_array(args);
    if (bif_args[0])
        {
        strcpy (bif_txt, bif_args[0]);
        strcat (bif_txt, " = IO.Open (");
        free (bif_args[0]);
        }
    else
        {
        free (bif_args);
        xlt_error = 1;
        strcat (bif_txt, "Expected filevar");
        return (bif_txt);
        }
    
    if (bif_args[1])
        {
        strcat(bif_txt, bif_args[1]);
        free (bif_args[1]);
        }
    else
        {
        free (bif_args);
        xlt_error = 1;
        strcat (bif_txt, "Expected filename");
        return (bif_txt);
        }
    if (bif_args[2])
        {
        if (strlen(bif_args[2]) > 0)
            {
            strcat(bif_txt, ", ");
            strcat(bif_txt, bif_args[2]);
            }
        free (bif_args[2]);
        }
    free (bif_args);
    strcat (bif_txt, ")");
    return (bif_txt);
    }

/*  142 * F_CLOSE                          */
char *xlt_fio_close (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char** bif_args = translate_bif_args_array(args);
    if (bif_args[0])
        {
        strcpy (bif_txt, "IO.Close (");
        strcat (bif_txt, bif_args[0]);
        free (bif_args[0]);
        }
    else
        {
        free (bif_args);
        xlt_error = 1;
        strcat (bif_txt, "Expected filename");
        return (bif_txt);
        }
    
    if (bif_args[1])
        {
        strcat (bif_txt, "/* ,");
        strcat (bif_txt, bif_args[1]);
        strcat (bif_txt, " */");
        free (bif_args[1]);
        }
    free (bif_args);
    strcat (bif_txt, ")");
    return (bif_txt);
    }

/*  143 * F_EXIST                          */
char *xlt_fio_exist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.Exist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  144 * F_SEEK                           */
char *xlt_fio_seek (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.SetPosition");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  145 * F_TRUNCATE                       */
char *xlt_fio_truncate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char** bif_args = translate_bif_args_array(args);
    strcpy (bif_txt, "IO.Truncate (");
    if (bif_args[0])
        {
        strcat (bif_txt, bif_args[0]);
        strcat (bif_txt, ", IO.GetPosition (");
        strcat (bif_txt, bif_args[0]);
        strcat (bif_txt, ")");
        free (bif_args[0]);
        }
    else
        {
        free (bif_args);
        xlt_error = 1;
        strcat (bif_txt, "Expected filevar");
        return (bif_txt);
        }
    
    free (bif_args);
    strcat (bif_txt, ")");
    return (bif_txt);
    }

/*  146 * F_FLUSH                          */
char *xlt_fio_flush (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.Flush");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  147 * F_INQUIRE                        */
char *xlt_fio_inquire (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.Inquire");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  148 * F_LOCATE                         */
char *xlt_fio_locate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "IO.GetPosition");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  149 * F_WRITE                          */
char *xlt_fio_write (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* filevar = (char *)calloc(1024, 1);
    char* stmt    = (char *)calloc(1024, 1);   
    char** bif_args = translate_bif_args_array(args);
    BOOL  first = YES;
    int   arg_end = 0;

    // The arguments are backwards for stack pushing, find the end
    for (arg_end = 0; bif_args[arg_end]; arg_end++)
        ;

    arg_end -= 1;   // Point to last argument, the file desc.
    strcpy (filevar, bif_args[arg_end]);
    free (bif_args[arg_end]);

    arg_end -= 1;   // Free the unneeded format arg
    free (bif_args[arg_end]);
    
    for (int i = arg_end - 1; i >= 0; i--)
        {
        if (!first)
            {
            sprintf (stmt, ");\n%s", tm_indent_string);
            strcat (bif_txt, stmt);
            }
        else
            first = NO;
        
        sprintf(stmt, "IO.Write (%s, %s", filevar, bif_args[i]);
        strcat (bif_txt, stmt);
        free (bif_args[i]);
        }
    free (bif_args);
    strcat (bif_txt, ")");
    return (bif_txt);
    }

/*  150 * F_READ                           */
char *xlt_fio_read (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* filevar = (char *)calloc(1024, 1);
    char* stmt    = (char *)calloc(1024, 1);   
    char** bif_args = translate_bif_args_array(args);
    BOOL  first = YES;
    int   arg_end = 0;

    // The arguments are backwards for stack pushing, find the end
    for (arg_end = 0; bif_args[arg_end]; arg_end++)
        ;

    arg_end -= 1;   // Point to last argument, the file desc.
    strcpy (filevar, bif_args[arg_end]);
    free (bif_args[arg_end]);

    arg_end -= 1;   // Free the unneeded format arg
    free (bif_args[arg_end]);
    
    for (int i = arg_end - 1; i >= 0; i--)
        {
        if (!first)
            {
            sprintf (stmt, ");\n%s", tm_indent_string);
            strcat (bif_txt, stmt);
            }
        else
            first = NO;
        
        sprintf(stmt, "IO.Read (%s, %s", filevar, bif_args[i]);
        strcat (bif_txt, stmt);
        free (bif_args[i]);
        }
    free (bif_args);
    strcat (bif_txt, ")");
    return (bif_txt);
    }

/*  151 * F_PRINT                          */
char *xlt_fio_print (PROC *proc, STMT *s)
    {
    LEX_VAL         t;
    E_TERM *e = 0;
    char   *fptr = 0, *tmp_ptr = 0;
    ARG_LIST *args = proc->args;
    BOOL  end_cr = FALSE;
    
    char* bif_txt = (char *)calloc(1024, 1);
    char* fmt_txt = (char *)calloc(1024, 1);
    char* arg_txt = (char *)calloc(1024, 1);
    
    sprintf (bif_txt, "%sIO.Print (", tm_indent_string);
    set_line (s->txt);
    
    //    char* bif_args = translate_bif_args(args);
    cur_stmt = s;
    t = get_tok();
    if (strcmp (curval.vals.id, "println") == 0)
        end_cr = TRUE;
    
    t = get_tok();
    if (t != O_LPAREN)
        {
        xlt_error = 1;
        strcat (bif_txt, "Expected left paren");
        return (bif_txt);
        }

    // Assuming the file ptr is a token, not an expression
    t = get_tok();
    strcat (bif_txt, curval.vals.id);
    strcat (bif_txt, ", \"");

    for (t = get_tok(); t == O_COMMA; t = get_tok())
        {
        e = get_expr(all_typ_arrays, FORCE_TYP + SCALAR + NO_CHECK_OBJECT_TYPE);
        if (e->e_type == L_SCON)
            {
            fptr = xlt_format_str(e->value.vals.str.slen, e->value.vals.str.sptr );
            if (fptr)
                {
                strcat (fmt_txt, fptr);
                free (fptr);
                }
            }
        else
            {
            tmp_ptr = xlt_tree(e);
            if (tmp_ptr)
                {
                strcat (arg_txt, ", ");
                strcat (arg_txt, tmp_ptr);
                free (tmp_ptr);
                if (is_string_type(e->typ.base_typ))
                    strcat (fmt_txt, "%s");
                else if (e->typ.base_typ & ST_INT)
                    strcat (fmt_txt, "%d");
                else if (e->typ.base_typ & ST_REAL)
                    strcat (fmt_txt, "%f");
                }
            }
        }
    strcat (bif_txt, fmt_txt);
    if (end_cr)
        strcat (bif_txt, "\\n");
    strcat (bif_txt, "\"");
    strcat (bif_txt, arg_txt);
    strcat (bif_txt, ")");
    free (fmt_txt);
    free (arg_txt);
        
    return (bif_txt);
    }

/*  152 * F_SPRINT                         */
char *xlt_fio_sprint (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_sprint");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  153 * F_INPUT                          */
char *xlt_fio_input (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_input");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  154 * F_SINPUT                         */
char *xlt_fio_sinput (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_sinput");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  155 * F_CONTROL                        */
char *xlt_fio_control (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_control");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  156 * F_AREAD                          */
char *xlt_fio_ar_read (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_ar_read");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  157 * F_AWRITE                         */
char *xlt_fio_ar_write (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_ar_write");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  158 * F_CHMOD                          */
char *xlt_fio_chmod (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fio_chmod");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  210 * F_PM_CLR_TIMELINE                */
char *xlt_pm_clr_timeline (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_clr_timeline");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  211 * F_PM_ADD_EVENT                   */
char *xlt_pm_add_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  212 * F_PM_ADD_D_TIME                  */
char *xlt_pm_add_time_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_time_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  213 * F_PM_ADD_CLK                     */
char *xlt_pm_add_clk_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_clk_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  214 * F_PM_FMT_EVENT                   */
char *xlt_pm_fmt_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fmt_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  215 * F_PM_FMT_D_TIME                  */
char *xlt_pm_fmt_time_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fmt_time_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  216 * F_PM_FMT_CLK                     */
char *xlt_pm_fmt_clk_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fmt_clk_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  217 * F_PM_ADD_LOOP                    */
char *xlt_pm_lp_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_lp_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  218 * F_PM_ADD_LOOP_END                */
char *xlt_pm_lp_end (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_lp_end");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  219 * F_PM_FMT_LOOP                    */
char *xlt_pm_fm_loop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fm_loop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  220 * F_PM_FMT_LOOP_END                */
char *xlt_pm_fm_end_loop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fm_end_loop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  221 * F_PM_ADD_COND_LOOP               */
char *xlt_pm_c_lp_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_c_lp_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  222 * F_PM_ADD_COND_LOOP_END_HI        */
char *xlt_pm_c_lp_end_hi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_c_lp_end_hi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  223 * F_PM_FMT_COND_LOOP               */
char *xlt_pm_fm_c_lp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fm_c_lp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  224 * F_PM_FMT_COND_LOOP_END           */
char *xlt_pm_fm_c_end_lp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_fm_c_end_lp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  225 * F_PM_ADD_LABEL                   */
char *xlt_pm_add_label (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_label");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  226 * F_PM_ADD_JUMP_LABEL_HI           */
char *xlt_pm_add_jump_label_hi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_jump_label_hi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  227 * F_PM_ADD_JUMP_ID_HI              */
char *xlt_pm_add_jump_id_hi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_jump_id_hi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  228 * F_PM_ADD_COND_LOOP_END_LO        */
char *xlt_pm_c_lp_end_lo (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_c_lp_end_lo");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  229 * F_PM_ADD_JUMP_LABEL_LO           */
char *xlt_pm_add_jump_label_lo (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_jump_label_lo");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  230 * F_PM_ADD_JUMP_ID_LO              */
char *xlt_pm_add_jump_id_lo (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pm_add_jump_id_lo");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  240 * F_TEST_BLOCK                     */
char *xlt_test_block (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_test_block");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  241 * F_TEST_END                       */
char *xlt_test_end (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_test_end");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  242 * F_TEST_SET_NAME                  */
char *xlt_test_set_name (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_test_set_name");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  264 * F_SET_STOP_RETEST                */
char *xlt_set_stop_retest (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_stop_retest");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  265 * F_SET_STOP_RESTART               */
char *xlt_set_stop_restart (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_stop_restart");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  310 * F_RND                            */
char *xlt_rnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  311 * F_RANDOMIZE                      */
char *xlt_randomize (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_randomize");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  313 * F_SET_VIRTUAL_INVENTORY          */
char *xlt_set_virtual_inventory (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_virtual_inventory");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  314 * F_INQ_VIRTUAL_INVENTORY          */
char *xlt_inq_virtual_inventory (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_inq_virtual_inventory");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  315 * F_ATN2_ARRAY_F                   */
char *xlt_atn2_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_atn2_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  316 * F_ATN2_ARRAY_D                   */
char *xlt_atn2_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_atn2_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  317 * F_SGN_SHORT_TO_INT               */
char *xlt_s_sgn_to_int (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sgn_to_int");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  318 * F_TAN_ARRAY_F                    */
char *xlt_tan_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tan_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  319 * F_TAN_ARRAY_D                    */
char *xlt_tan_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tan_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  320 * F_SIN_FLOAT                      */
char *xlt_f_sin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.sin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  321 * F_SIN_DOUBLE                     */
char *xlt_d_sin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.sin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  322 * F_COS_FLOAT                      */
char *xlt_f_cos (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.cos");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  323 * F_COS_DOUBLE                     */
char *xlt_d_cos (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.cos");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  324 * F_TAN_FLOAT                      */
char *xlt_f_tan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.tan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  325 * F_TAN_DOUBLE                     */
char *xlt_d_tan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "MATH.tan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  326 * F_ACS_FLOAT                      */
char *xlt_f_acs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_acs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  327 * F_ACS_DOUBLE                     */
char *xlt_d_acs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_acs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  328 * F_ASN_FLOAT                      */
char *xlt_f_asn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_asn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  329 * F_ASN_DOUBLE                     */
char *xlt_d_asn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_asn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  330 * F_ATN_FLOAT                      */
char *xlt_f_atn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_atn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  331 * F_ATN_DOUBLE                     */
char *xlt_d_atn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_atn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  332 * F_DEG_FLOAT                      */
char *xlt_f_deg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_deg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  333 * F_DEG_DOUBLE                     */
char *xlt_d_deg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_deg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  334 * F_RAD_FLOAT                      */
char *xlt_f_rad (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_rad");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  335 * F_RAD_DOUBLE                     */
char *xlt_d_rad (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_rad");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  336 * F_EXP_FLOAT                      */
char *xlt_f_exp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_exp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  337 * F_EXP_DOUBLE                     */
char *xlt_d_exp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_exp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  338 * F_LN_FLOAT                       */
char *xlt_f_ln (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_ln");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  339 * F_LN_DOUBLE                      */
char *xlt_d_ln (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_ln");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  340 * F_LOG_FLOAT                      */
char *xlt_f_log (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_log");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  341 * F_LOG_DOUBLE                     */
char *xlt_d_log (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_log");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  342 * F_SGN_SHORT                      */
char *xlt_s_sgn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sgn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  343 * F_SGN_INTEGER                    */
char *xlt_i_sgn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sgn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  344 * F_SGN_FLOAT                      */
char *xlt_f_sgn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sgn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  345 * F_SGN_DOUBLE                     */
char *xlt_d_sgn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sgn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  346 * F_ABS_SHORT                      */
char *xlt_s_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  347 * F_ABS_INTEGER                    */
char *xlt_i_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  348 * F_ABS_FLOAT                      */
char *xlt_f_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  349 * F_ABS_DOUBLE                     */
char *xlt_d_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  350 * F_SQR_WORD                       */
char *xlt_w_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  351 * F_SQR_UNSIGNED                   */
char *xlt_u_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  352 * F_SQR_SHORT                      */
char *xlt_s_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  353 * F_SQR_INTEGER                    */
char *xlt_i_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  354 * F_SQR_FLOAT                      */
char *xlt_f_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  355 * F_SQR_DOUBLE                     */
char *xlt_d_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  356 * F_POW_WORD                       */
char *xlt_w_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  357 * F_POW_UNSIGNED                   */
char *xlt_u_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  358 * F_POW_SHORT                      */
char *xlt_s_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  359 * F_POW_INTEGER                    */
char *xlt_i_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  360 * F_POW_FLOAT                      */
char *xlt_f_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  361 * F_POW_DOUBLE                     */
char *xlt_d_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  362 * F_L_SHIFT_WORD                   */
char *xlt_w_l_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_l_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  363 * F_L_SHIFT_UNSIGNED               */
char *xlt_u_l_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_l_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  364 * F_L_SHIFT_SHORT                  */
char *xlt_s_l_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_l_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  365 * F_L_SHIFT_INTEGER                */
char *xlt_i_l_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_l_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  366 * F_R_SHIFT_WORD                   */
char *xlt_w_r_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_r_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  367 * F_R_SHIFT_UNSIGNED               */
char *xlt_u_r_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_r_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  368 * F_R_SHIFT_SHORT                  */
char *xlt_s_r_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_r_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  369 * F_R_SHIFT_INTEGER                */
char *xlt_i_r_shft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_r_shft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  370 * F_L_ROTATE_WORD                  */
char *xlt_w_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  371 * F_L_ROTATE_UNSIGNED              */
char *xlt_u_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  372 * F_L_ROTATE_SHORT                 */
char *xlt_s_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  373 * F_L_ROTATE_INTEGER               */
char *xlt_i_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  374 * F_R_ROTATE_WORD                  */
char *xlt_w_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  375 * F_R_ROTATE_UNSIGNED              */
char *xlt_u_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  376 * F_R_ROTATE_SHORT                 */
char *xlt_s_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  377 * F_R_ROTATE_INTEGER               */
char *xlt_i_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  378 * F_ATN2_FLOAT                     */
char *xlt_f_atn2 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_atn2");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  379 * F_ATN2_DOUBLE                    */
char *xlt_d_atn2 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_atn2");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  380 * F_LINEAR_REGRESSION_F            */
char *xlt_linear_regression_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_linear_regression_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  381 * F_LINEAR_REGRESSION_D            */
char *xlt_linear_regression_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_linear_regression_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  382 * F_LINEAR_REGRESSION_I            */
char *xlt_linear_regression_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_linear_regression_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  383 * F_BEST_FIT_LINE_F                */
char *xlt_best_fit_line_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_best_fit_line_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  384 * F_BEST_FIT_LINE_D                */
char *xlt_best_fit_line_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_best_fit_line_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  385 * F_BEST_FIT_LINE_I                */
char *xlt_best_fit_line_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_best_fit_line_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  386 * F_ABS_ARRAY_F                    */
char *xlt_abs_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_abs_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  387 * F_ABS_ARRAY_D                    */
char *xlt_abs_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_abs_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  388 * F_ABS_ARRAY_I                    */
char *xlt_abs_array_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_abs_array_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  389 * F_ABS_ARRAY_S                    */
char *xlt_abs_array_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_abs_array_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  390 * F_ACS_ARRAY_F                    */
char *xlt_acs_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_acs_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  391 * F_ACS_ARRAY_D                    */
char *xlt_acs_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_acs_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  392 * F_ASN_ARRAY_F                    */
char *xlt_asn_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_asn_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  393 * F_ASN_ARRAY_D                    */
char *xlt_asn_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_asn_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  394 * F_ATN_ARRAY_F                    */
char *xlt_atn_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_atn_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  395 * F_ATN_ARRAY_D                    */
char *xlt_atn_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_atn_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  396 * F_COS_ARRAY_F                    */
char *xlt_cos_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cos_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  397 * F_COS_ARRAY_D                    */
char *xlt_cos_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cos_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  398 * F_DEG_ARRAY_F                    */
char *xlt_deg_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_deg_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  399 * F_DEG_ARRAY_D                    */
char *xlt_deg_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_deg_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  400 * F_EXP_ARRAY_F                    */
char *xlt_exp_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_exp_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  401 * F_EXP_ARRAY_D                    */
char *xlt_exp_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_exp_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  402 * F_LN_ARRAY_F                     */
char *xlt_ln_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ln_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  403 * F_LN_ARRAY_D                     */
char *xlt_ln_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ln_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  404 * F_LOG_ARRAY_F                    */
char *xlt_log_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  405 * F_LOG_ARRAY_D                    */
char *xlt_log_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  406 * F_RAD_ARRAY_F                    */
char *xlt_rad_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rad_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  407 * F_RAD_ARRAY_D                    */
char *xlt_rad_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rad_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  408 * F_SGN_ARRAY_S                    */
char *xlt_sgn_array_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sgn_array_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  409 * F_SGN_ARRAY_I                    */
char *xlt_sgn_array_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sgn_array_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  410 * F_SGN_ARRAY_F                    */
char *xlt_sgn_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sgn_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  411 * F_SGN_ARRAY_D                    */
char *xlt_sgn_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sgn_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  412 * F_SIN_ARRAY_F                    */
char *xlt_sin_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sin_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  413 * F_SIN_ARRAY_D                    */
char *xlt_sin_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sin_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  414 * F_SQR_ARRAY_W                    */
char *xlt_sqr_array_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  415 * F_SQR_ARRAY_L                    */
char *xlt_sqr_array_l (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_l");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  416 * F_SQR_ARRAY_S                    */
char *xlt_sqr_array_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  417 * F_SQR_ARRAY_I                    */
char *xlt_sqr_array_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  418 * F_SQR_ARRAY_F                    */
char *xlt_sqr_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  419 * F_SQR_ARRAY_D                    */
char *xlt_sqr_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sqr_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  420 * F_ASC                            */
char *xlt_asc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_asc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  421 * F_CHR_WORD                       */
char *xlt_w_chr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_chr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  422 * F_CHR_UNSIGNED                   */
char *xlt_u_chr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_chr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  424 * F_CHR_INTEGER                    */
/* char *xlt_u_chr (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_chr"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  425 * F_LEN_STRING                     */
char *xlt_str_len (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_len");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  426 * F_MAXLEN_STRING                  */
char *xlt_str_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  427 * F_POS_STRING                     */
char *xlt_pos (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pos");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  428 * F_ADJUST_STR_SIZE                */
char *xlt_str_adjust_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_adjust_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  429 * F_STR_INDEX                      */
char *xlt_str_index (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_index");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  430 * F_CLR_STR                        */
char *xlt_str_clear (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_clear");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  431 * F_RETURN_STRING                  */
char *xlt_str_return (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_return");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  432 * F_STOSH                          */
char *xlt_str_to_short (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_short");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  433 * F_STOW                           */
char *xlt_str_to_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  434 * F_STOI                           */
char *xlt_str_to_int (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_int");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  435 * F_STOU                           */
char *xlt_str_to_uns (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_uns");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  436 * F_STOF                           */
char *xlt_str_to_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  437 * F_STOD                           */
char *xlt_str_to_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_to_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  438 * F_STORI                          */
/* char *xlt_str_to_int (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_str_to_int"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  439 * F_SHTOS                          */
char *xlt_short_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_short_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  440 * F_DTOS                           */
char *xlt_double_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_double_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  441 * F_FTOS                           */
char *xlt_float_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_float_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  442 * F_ITOS                           */
char *xlt_int_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_int_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  443 * F_WTOS                           */
char *xlt_word_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_word_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  444 * F_UTOS                           */
char *xlt_uns_to_str (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_uns_to_str");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  445 * F_S_TO_A_STRING                  */
char *xlt_str_array_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_array_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  446 * F_INSERT_STRING                  */
char *xlt_str_insert (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_insert");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  447 * F_SUBSTRING                      */
char *xlt_str_substring (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_str_substring");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  470 * F_AND_SET                        */
char *xlt_set_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  471 * F_OR_SET                         */
char *xlt_set_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  472 * F_XOR_SET                        */
char *xlt_set_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  473 * F_REMOVE_SET                     */
char *xlt_set_remove (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_remove");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  474 * F_NOT_SET                        */
char *xlt_set_not (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_not");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  475 * F_EQUALITY_SET                   */
char *xlt_set_equal (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_equal");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  476 * F_INCLUSION_SET                  */
char *xlt_set_subset (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_subset");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  477 * F_INCLUSION_SETELEM              */
char *xlt_set_element (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_element");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  478 * F_MAX_SET                        */
char *xlt_set_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  479 * F_MIN_SET                        */
char *xlt_set_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  480 * F_RIGHT_SHIFT_SET                */
char *xlt_set_right_shift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_right_shift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  481 * F_LEFT_SHIFT_SET                 */
char *xlt_set_left_shift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_left_shift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  482 * F_RT_ROTATE_SET                  */
char *xlt_set_rt_rotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_rt_rotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  483 * F_LFT_ROTATE_SET                 */
char *xlt_set_lf_rotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_lf_rotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  484 * F_ADJUST_SET_SIZE                */
char *xlt_set_adjust_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_adjust_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  485 * F_POP_SET                        */
char *xlt_set_pop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_pop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  486 * F_PUSH_SET                       */
char *xlt_set_push (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_push");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  487 * F_CLR_SET                        */
char *xlt_set_clear (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_clear");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  488 * F_RETURN_SET                     */
char *xlt_set_return (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_return");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  489 * F_S_TO_A_SET                     */
char *xlt_set_array_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_array_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  490 * F_BUILD_SET                      */
char *xlt_set_build (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_build");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  491 * F_WORD_TO_SET                    */
char *xlt_set_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  492 * F_SHORT_TO_SET                   */
/* char *xlt_set_word (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_set_word"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  493 * F_NUM_TO_SET                     */
char *xlt_set_num (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_num");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  494 * F_LIST_TO_SET                    */
char *xlt_set_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  495 * F_SET_TO_WORD                    */
char *xlt_set_to_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_to_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  496 * F_SET_TO_LWORD                   */
char *xlt_set_to_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_to_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  497 * F_SET_TO_SHORT                   */
/* char *xlt_set_to_word (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_set_to_word"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  498 * F_SET_TO_INTEGER                 */
/* char *xlt_set_to_lword (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_set_to_lword"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  501 * F_MAXLEN_SET                     */
char *xlt_maxlen_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_maxlen_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  502 * F_POP_SET_INTO_AP                */
char *xlt_set_pop_into_ap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_pop_into_ap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  530 * F_LIST_INDEX                     */
char *xlt_list_element (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_element");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  531 * F_SUBLIST                        */
char *xlt_list_group (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_group");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  532 * F_BUILD_LIST                     */
char *xlt_list_build (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_build");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  533 * F_SET_TO_LIST                    */
char *xlt_list_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  534 * F_LEN_LIST                       */
char *xlt_list_len (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_len");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  535 * F_ADD_LIST                       */
char *xlt_list_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  536 * F_REMOVE_LIST                    */
char *xlt_list_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  537 * F_EQUALITY_LIST                  */
char *xlt_list_equal (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_equal");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  538 * F_INCLUSION_LIST                 */
char *xlt_list_include (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_include");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  539 * F_MAX_LIST                       */
char *xlt_list_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  540 * F_MIN_LIST                       */
char *xlt_list_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  541 * F_S_TO_A_LIST                    */
char *xlt_list_array_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_array_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  542 * F_CLR_LIST                       */
char *xlt_list_clear (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_clear");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  543 * F_RETURN_LIST                    */
char *xlt_list_return (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_return");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  544 * F_POP_LIST                       */
char *xlt_list_pop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_pop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  545 * F_FIX_LIST_ON_STK                */
char *xlt_list_fix (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_fix");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  546 * F_MAXLEN_LIST                    */
char *xlt_maxlen_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_maxlen_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  547 * F_INSERT_LIST                    */
char *xlt_list_insert (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_list_insert");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  580 * F_A_RROTATE_WORD                 */
char *xlt_w_a_rrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_a_rrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  581 * F_A_RROTATE_UNSIGNED             */
char *xlt_u_a_rrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_a_rrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  583 * F_A_RROTATE_INTEGER              */
char *xlt_i_a_rrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_a_rrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  584 * F_A_LROTATE_WORD                 */
char *xlt_w_a_lrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_a_lrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  585 * F_A_LROTATE_UNSIGNED             */
char *xlt_u_a_lrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_a_lrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  587 * F_A_LROTATE_INTEGER              */
char *xlt_i_a_lrotate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_a_lrotate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  588 * F_A_RSHIFT_WORD                  */
char *xlt_w_a_rshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_a_rshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  589 * F_A_RSHIFT_UNSIGNED              */
char *xlt_u_a_rshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_a_rshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  591 * F_A_RSHIFT_INTEGER               */
char *xlt_i_a_rshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_a_rshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  592 * F_A_LSHIFT_WORD                  */
char *xlt_w_a_lshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_a_lshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  593 * F_A_LSHIFT_UNSIGNED              */
char *xlt_u_a_lshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_a_lshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  595 * F_A_LSHIFT_INTEGER               */
char *xlt_i_a_lshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_a_lshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  596 * F_AVG_WORD                       */
char *xlt_w_arr_avg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_arr_avg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  597 * F_AVG_UNSIGNED                   */
char *xlt_u_arr_avg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_arr_avg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  599 * F_AVG_INTEGER                    */
char *xlt_i_arr_avg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_arr_avg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  600 * F_AVG_FLOAT                      */
char *xlt_f_arr_avg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_arr_avg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  601 * F_AVG_DOUBLE                     */
char *xlt_d_arr_avg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_arr_avg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  602 * F_SUM_WORD                       */
char *xlt_w_arr_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_arr_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  603 * F_SUM_UNSIGNED                   */
char *xlt_u_arr_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_arr_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  605 * F_SUM_INTEGER                    */
char *xlt_i_arr_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_arr_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  606 * F_SUM_FLOAT                      */
char *xlt_f_arr_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_arr_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  607 * F_SUM_DOUBLE                     */
char *xlt_d_arr_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_arr_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  608 * F_XTRM_WORD                      */
char *xlt_w_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  609 * F_XTRM_UNSIGNED                  */
char *xlt_u_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  610 * F_XTRM_SHORT                     */
char *xlt_s_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  611 * F_XTRM_INTEGER                   */
char *xlt_i_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  612 * F_XTRM_FLOAT                     */
char *xlt_f_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  613 * F_XTRM_DOUBLE                    */
char *xlt_d_arr_xtrm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_arr_xtrm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  614 * F_RMS_WORD                       */
char *xlt_w_arr_rms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_arr_rms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  615 * F_RMS_UNSIGNED                   */
char *xlt_u_arr_rms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_arr_rms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  617 * F_RMS_INTEGER                    */
char *xlt_i_arr_rms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_arr_rms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  618 * F_RMS_FLOAT                      */
char *xlt_f_arr_rms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_arr_rms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  619 * F_RMS_DOUBLE                     */
char *xlt_d_arr_rms (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_arr_rms");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  620 * F_POLAR_FLOAT                    */
char *xlt_f_arr_polar (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_arr_polar");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  621 * F_POLAR_DOUBLE                   */
char *xlt_d_arr_polar (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_arr_polar");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  622 * F_POP_ARRAY                      */
char *xlt_array_pop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_pop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  623 * F_FIX_ARRAY_ON_STK               */
char *xlt_array_fix (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_fix");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  624 * F_CLR_ARRAY                      */
char *xlt_array_clear (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_clear");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  625 * F_RETURN_ARRAY                   */
char *xlt_array_return (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_return");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  626 * F_FIX_SAP_STK_ARRAY              */
char *xlt_fix_sap_array (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fix_sap_array");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  627 * F_GATHER_1D                      */
char *xlt_gather_1d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_gather_1d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  628 * F_SCATTER_1D                     */
char *xlt_scatter_1d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_scatter_1d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  629 * F_TRANSPOSE                      */
char *xlt_transpose (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_transpose");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  630 * F_PICK_ELEMENTS_F                */
char *xlt_pick_elements_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_elements_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  631 * F_PICK_ELEMENTS_D                */
char *xlt_pick_elements_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_elements_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  632 * F_PICK_ELEMENTS_I                */
char *xlt_pick_elements_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_elements_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  633 * F_PICK_SEGMENTS_F                */
char *xlt_pick_segments_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_segments_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  634 * F_PICK_SEGMENTS_D                */
char *xlt_pick_segments_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_segments_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  635 * F_PICK_SEGMENTS_I                */
char *xlt_pick_segments_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_segments_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  636 * F_MASK_BITS                      */
char *xlt_mask_bits (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mask_bits");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  637 * F_WORDS_INTO_LWORD               */
char *xlt_pack_words_into_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pack_words_into_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  638 * F_LWORD_INTO_WORDS               */
char *xlt_split_lword_into_words (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_split_lword_into_words");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  639 * F_PICK_ELEMENTS_W                */
char *xlt_pick_elements_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_elements_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  640 * F_PICK_SEGMENTS_W                */
char *xlt_pick_segments_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pick_segments_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  641 * F_DSP_RAMP                       */
char *xlt_dsp_ramp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_ramp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  642 * F_DSP_TRIANGLE                   */
char *xlt_dsp_triangle (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_triangle");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  643 * F_DSP_SINE_BIN_F                 */
char *xlt_dsp_sine_bin_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_sine_bin_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  644 * F_DSP_SINE_FREQ_F                */
char *xlt_dsp_sine_freq_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_sine_freq_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  645 * F_DSP_SINE_BIN_D                 */
char *xlt_dsp_sine_bin_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_sine_bin_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  646 * F_DSP_SINE_FREQ_D                */
char *xlt_dsp_sine_freq_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_sine_freq_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  647 * F_FLOAT_TO_LWORD                 */
char *xlt_dsp_float_to_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_float_to_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  648 * F_DOUBLE_TO_LWORD                */
char *xlt_dsp_double_to_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dsp_double_to_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  649 * F_GET_TAG_ARRAY_FLOAT            */
char *xlt_get_tag_array_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  650 * F_GET_TAG_ARRAY_DOUBLE           */
char *xlt_get_tag_array_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  651 * F_GET_TAG_ARRAY_WORD             */
char *xlt_get_tag_array_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  652 * F_GET_TAG_ARRAY_KEEP_LWORD       */
char *xlt_get_tag_array_keep_lw (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_keep_lw");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  653 * F_GET_TAG_ARRAY_KEEP_WORD        */
char *xlt_get_tag_array_keep_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_keep_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  654 * F_GET_TAG_ARRAY_LWORD            */
char *xlt_get_tag_array_lw (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_tag_array_lw");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  655 * F_MAX_ARRAY_SHORT                */
char *xlt_array_max_short (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_short");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  656 * F_MAX_ARRAY_INTEGER              */
char *xlt_array_max_integer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_integer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  657 * F_MAX_ARRAY_WORD                 */
char *xlt_array_max_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  658 * F_MAX_ARRAY_LWORD                */
char *xlt_array_max_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  659 * F_MAX_ARRAY_FLOAT                */
char *xlt_array_max_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  660 * F_MAX_ARRAY_DOUBLE               */
char *xlt_array_max_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_max_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  661 * F_MIN_ARRAY_SHORT                */
char *xlt_array_min_short (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_short");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  662 * F_MIN_ARRAY_INTEGER              */
char *xlt_array_min_integer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_integer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  663 * F_MIN_ARRAY_WORD                 */
char *xlt_array_min_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  664 * F_MIN_ARRAY_LWORD                */
char *xlt_array_min_lword (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_lword");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  665 * F_MIN_ARRAY_FLOAT                */
char *xlt_array_min_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  666 * F_MIN_ARRAY_DOUBLE               */
char *xlt_array_min_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_array_min_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  667 * F_EXPAND_SEGMENTS_F              */
char *xlt_expand_segments_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_expand_segments_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  668 * F_EXPAND_SEGMENTS_D              */
char *xlt_expand_segments_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_expand_segments_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  669 * F_EXPAND_SEGMENTS_I              */
char *xlt_expand_segments_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_expand_segments_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  670 * F_EXPAND_SEGMENTS_S              */
char *xlt_expand_segments_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_expand_segments_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  680 * F_ADD_AS_WORD                    */
char *xlt_w_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  681 * F_ADD_AS_UNSIGNED                */
char *xlt_u_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  682 * F_ADD_AS_SHORT                   */
char *xlt_s_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  683 * F_ADD_AS_INTEGER                 */
char *xlt_i_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  684 * F_ADD_AS_FLOAT                   */
char *xlt_f_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  685 * F_ADD_AS_DOUBLE                  */
char *xlt_d_sc_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  686 * F_DIV_AS_WORD                    */
char *xlt_w_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  687 * F_DIV_AS_UNSIGNED                */
char *xlt_u_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  688 * F_DIV_AS_SHORT                   */
char *xlt_s_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  689 * F_DIV_AS_INTEGER                 */
char *xlt_i_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  690 * F_DIV_AS_FLOAT                   */
char *xlt_f_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  691 * F_DIV_AS_DOUBLE                  */
char *xlt_d_sc_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  692 * F_DIV_SA_WORD                    */
char *xlt_w_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  693 * F_DIV_SA_UNSIGNED                */
char *xlt_u_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  694 * F_DIV_SA_SHORT                   */
char *xlt_s_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  695 * F_DIV_SA_INTEGER                 */
char *xlt_i_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  696 * F_DIV_SA_FLOAT                   */
char *xlt_f_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  697 * F_DIV_SA_DOUBLE                  */
char *xlt_d_scv_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_scv_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  698 * F_MUL_AS_WORD                    */
char *xlt_w_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  699 * F_MUL_AS_UNSIGNED                */
char *xlt_u_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  700 * F_MUL_AS_SHORT                   */
char *xlt_s_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  701 * F_MUL_AS_INTEGER                 */
char *xlt_i_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  702 * F_MUL_AS_FLOAT                   */
char *xlt_f_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  703 * F_MUL_AS_DOUBLE                  */
char *xlt_d_sc_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  704 * F_SUB_AS_WORD                    */
char *xlt_w_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  705 * F_SUB_AS_UNSIGNED                */
char *xlt_u_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  706 * F_SUB_AS_SHORT                   */
char *xlt_s_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  707 * F_SUB_AS_INTEGER                 */
char *xlt_i_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  708 * F_SUB_AS_FLOAT                   */
char *xlt_f_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  709 * F_SUB_AS_DOUBLE                  */
char *xlt_d_sc_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  710 * F_SUB_SA_WORD                    */
char *xlt_w_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  711 * F_SUB_SA_UNSIGNED                */
char *xlt_u_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  712 * F_SUB_SA_SHORT                   */
char *xlt_s_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  713 * F_SUB_SA_INTEGER                 */
char *xlt_i_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  714 * F_SUB_SA_FLOAT                   */
char *xlt_f_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  715 * F_SUB_SA_DOUBLE                  */
char *xlt_d_scv_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_scv_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  716 * F_PWR_AS_WORD                    */
char *xlt_w_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  717 * F_PWR_AS_UNSIGNED                */
char *xlt_u_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  718 * F_PWR_AS_SHORT                   */
char *xlt_s_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  719 * F_PWR_AS_INTEGER                 */
char *xlt_i_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  720 * F_PWR_AS_FLOAT                   */
char *xlt_f_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  721 * F_PWR_AS_DOUBLE                  */
char *xlt_d_sc_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  722 * F_PWR_SA_WORD                    */
char *xlt_w_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  723 * F_PWR_SA_UNSIGNED                */
char *xlt_u_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  724 * F_PWR_SA_SHORT                   */
char *xlt_s_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  725 * F_PWR_SA_INTEGER                 */
char *xlt_i_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  726 * F_PWR_SA_FLOAT                   */
char *xlt_f_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  727 * F_PWR_SA_DOUBLE                  */
char *xlt_d_scv_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_scv_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  728 * F_AND_AS_WORD                    */
char *xlt_w_sc_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  729 * F_AND_AS_UNSIGNED                */
char *xlt_u_sc_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  730 * F_AND_AS_SHORT                   */
char *xlt_s_sc_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  731 * F_AND_AS_INTEGER                 */
char *xlt_i_sc_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  732 * F_OR_AS_WORD                     */
char *xlt_w_sc_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  733 * F_OR_AS_UNSIGNED                 */
char *xlt_u_sc_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  734 * F_OR_AS_SHORT                    */
char *xlt_s_sc_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  735 * F_OR_AS_INTEGER                  */
char *xlt_i_sc_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  736 * F_XOR_AS_WORD                    */
char *xlt_w_sc_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  737 * F_XOR_AS_UNSIGNED                */
char *xlt_u_sc_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  738 * F_XOR_AS_SHORT                   */
char *xlt_s_sc_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  739 * F_XOR_AS_INTEGER                 */
char *xlt_i_sc_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  740 * F_S_TO_A_WORD                    */
char *xlt_w_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  741 * F_S_TO_A_UNSIGNED                */
char *xlt_u_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  742 * F_S_TO_A_SHORT                   */
char *xlt_s_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  743 * F_S_TO_A_INTEGER                 */
char *xlt_i_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  744 * F_S_TO_A_FLOAT                   */
char *xlt_f_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  745 * F_S_TO_A_DOUBLE                  */
char *xlt_d_sc_assign (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_assign");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  746 * F_S_TO_A_BOOL                    */
/* char *xlt_w_sc_assign (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_sc_assign"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  766 * F_LS_AS_WORD                     */
char *xlt_w_sc_ls (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_ls");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  767 * F_LS_AS_UNSIGNED                 */
char *xlt_u_sc_ls (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_ls");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  768 * F_LS_AS_SHORT                    */
char *xlt_s_sc_ls (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_ls");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  769 * F_LS_AS_INTEGER                  */
char *xlt_i_sc_ls (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_ls");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  774 * F_RS_AS_WORD                     */
char *xlt_w_sc_rs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_rs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  775 * F_RS_AS_UNSIGNED                 */
char *xlt_u_sc_rs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_rs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  776 * F_RS_AS_SHORT                    */
char *xlt_s_sc_rs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_rs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  777 * F_RS_AS_INTEGER                  */
char *xlt_i_sc_rs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_rs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  782 * F_ROTL_AS_WORD                   */
char *xlt_w_sc_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  783 * F_ROTL_AS_UNSIGNED               */
char *xlt_u_sc_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  784 * F_ROTL_AS_SHORT                  */
char *xlt_s_sc_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  785 * F_ROTL_AS_INTEGER                */
char *xlt_i_sc_l_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_l_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  790 * F_ROTR_AS_WORD                   */
char *xlt_w_sc_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  791 * F_ROTR_AS_UNSIGNED               */
char *xlt_u_sc_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  792 * F_ROTR_AS_SHORT                  */
char *xlt_s_sc_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  793 * F_ROTR_AS_INTEGER                */
char *xlt_i_sc_r_rot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_r_rot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  798 * F_EQU_AS_WORD                    */
char *xlt_w_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  799 * F_EQU_AS_UNSIGNED                */
char *xlt_u_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  800 * F_EQU_AS_SHORT                   */
char *xlt_s_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  801 * F_EQU_AS_INTEGER                 */
char *xlt_i_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  802 * F_EQU_AS_FLOAT                   */
char *xlt_f_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  803 * F_EQU_AS_DOUBLE                  */
char *xlt_d_sc_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  807 * F_NEQ_AS_WORD                    */
char *xlt_w_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  808 * F_NEQ_AS_UNSIGNED                */
char *xlt_u_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  809 * F_NEQ_AS_SHORT                   */
char *xlt_s_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  810 * F_NEQ_AS_INTEGER                 */
char *xlt_i_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  811 * F_NEQ_AS_FLOAT                   */
char *xlt_f_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  812 * F_NEQ_AS_DOUBLE                  */
char *xlt_d_sc_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  816 * F_LT_AS_WORD                     */
char *xlt_w_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  817 * F_LT_AS_UNSIGNED                 */
char *xlt_u_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  818 * F_LT_AS_SHORT                    */
char *xlt_s_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  819 * F_LT_AS_INTEGER                  */
char *xlt_i_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  820 * F_LT_AS_FLOAT                    */
char *xlt_f_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  821 * F_LT_AS_DOUBLE                   */
char *xlt_d_sc_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  823 * F_LT_SA_WORD                     */
char *xlt_w_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  824 * F_LT_SA_UNSIGNED                 */
char *xlt_u_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  825 * F_LT_SA_SHORT                    */
char *xlt_s_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  826 * F_LT_SA_INTEGER                  */
char *xlt_i_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  827 * F_LT_SA_FLOAT                    */
char *xlt_f_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  828 * F_LT_SA_DOUBLE                   */
char *xlt_d_sc_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  830 * F_GT_AS_WORD                     */
/* char *xlt_w_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  831 * F_GT_AS_UNSIGNED                 */
/* char *xlt_u_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  832 * F_GT_AS_SHORT                    */
/* char *xlt_s_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_s_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  833 * F_GT_AS_INTEGER                  */
/* char *xlt_i_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_i_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  834 * F_GT_AS_FLOAT                    */
/* char *xlt_f_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_f_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  835 * F_GT_AS_DOUBLE                   */
/* char *xlt_d_sc_gt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_d_sc_gt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  837 * F_GT_SA_WORD                     */
/* char *xlt_w_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  838 * F_GT_SA_UNSIGNED                 */
/* char *xlt_u_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  839 * F_GT_SA_SHORT                    */
/* char *xlt_s_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_s_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  840 * F_GT_SA_INTEGER                  */
/* char *xlt_i_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_i_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  841 * F_GT_SA_FLOAT                    */
/* char *xlt_f_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_f_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  842 * F_GT_SA_DOUBLE                   */
/* char *xlt_d_sc_lt (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_d_sc_lt"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  844 * F_GE_AS_WORD                     */
char *xlt_w_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  845 * F_GE_AS_UNSIGNED                 */
char *xlt_u_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  846 * F_GE_AS_SHORT                    */
char *xlt_s_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  847 * F_GE_AS_INTEGER                  */
char *xlt_i_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  848 * F_GE_AS_FLOAT                    */
char *xlt_f_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  849 * F_GE_AS_DOUBLE                   */
char *xlt_d_sc_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  852 * F_GE_SA_WORD                     */
char *xlt_w_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  853 * F_GE_SA_UNSIGNED                 */
char *xlt_u_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  854 * F_GE_SA_SHORT                    */
char *xlt_s_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  855 * F_GE_SA_INTEGER                  */
char *xlt_i_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  856 * F_GE_SA_FLOAT                    */
char *xlt_f_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  857 * F_GE_SA_DOUBLE                   */
char *xlt_d_sc_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_sc_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  860 * F_LE_AS_WORD                     */
/* char *xlt_w_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  861 * F_LE_AS_UNSIGNED                 */
/* char *xlt_u_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  862 * F_LE_AS_SHORT                    */
/* char *xlt_s_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_s_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  863 * F_LE_AS_INTEGER                  */
/* char *xlt_i_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_i_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  864 * F_LE_AS_FLOAT                    */
/* char *xlt_f_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_f_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  865 * F_LE_AS_DOUBLE                   */
/* char *xlt_d_sc_le (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_d_sc_le"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  868 * F_LE_SA_WORD                     */
/* char *xlt_w_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  869 * F_LE_SA_UNSIGNED                 */
/* char *xlt_u_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  870 * F_LE_SA_SHORT                    */
/* char *xlt_s_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_s_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  871 * F_LE_SA_INTEGER                  */
/* char *xlt_i_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_i_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  872 * F_LE_SA_FLOAT                    */
/* char *xlt_f_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_f_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  873 * F_LE_SA_DOUBLE                   */
/* char *xlt_d_sc_ge (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_d_sc_ge"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  880 * F_ADD_A_WORD                     */
char *xlt_w_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  881 * F_ADD_A_UNSIGNED                 */
char *xlt_u_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  882 * F_ADD_A_SHORT                    */
char *xlt_s_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  883 * F_ADD_A_INTEGER                  */
char *xlt_i_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  884 * F_ADD_A_FLOAT                    */
char *xlt_f_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  885 * F_ADD_A_DOUBLE                   */
char *xlt_d_vec_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  886 * F_DIV_A_WORD                     */
char *xlt_w_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  887 * F_DIV_A_UNSIGNED                 */
char *xlt_u_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  888 * F_DIV_A_SHORT                    */
char *xlt_s_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  889 * F_DIV_A_INTEGER                  */
char *xlt_i_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  890 * F_DIV_A_FLOAT                    */
char *xlt_f_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  891 * F_DIV_A_DOUBLE                   */
char *xlt_d_vec_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  892 * F_MUL_A_WORD                     */
char *xlt_w_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  893 * F_MUL_A_UNSIGNED                 */
char *xlt_u_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  894 * F_MUL_A_SHORT                    */
char *xlt_s_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  895 * F_MUL_A_INTEGER                  */
char *xlt_i_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  896 * F_MUL_A_FLOAT                    */
char *xlt_f_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  897 * F_MUL_A_DOUBLE                   */
char *xlt_d_vec_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  898 * F_SUB_A_WORD                     */
char *xlt_w_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  899 * F_SUB_A_UNSIGNED                 */
char *xlt_u_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  900 * F_SUB_A_SHORT                    */
char *xlt_s_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  901 * F_SUB_A_INTEGER                  */
char *xlt_i_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  902 * F_SUB_A_FLOAT                    */
char *xlt_f_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  903 * F_SUB_A_DOUBLE                   */
char *xlt_d_vec_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  904 * F_PWR_A_WORD                     */
char *xlt_w_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  905 * F_PWR_A_UNSIGNED                 */
char *xlt_u_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  906 * F_PWR_A_SHORT                    */
char *xlt_s_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  907 * F_PWR_A_INTEGER                  */
char *xlt_i_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  908 * F_PWR_A_FLOAT                    */
char *xlt_f_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  909 * F_PWR_A_DOUBLE                   */
char *xlt_d_vec_pow (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_pow");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  910 * F_AND_A_WORD                     */
char *xlt_w_vec_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  911 * F_AND_A_UNSIGNED                 */
char *xlt_u_vec_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  912 * F_AND_A_SHORT                    */
/* char *xlt_w_vec_and (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_and"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  913 * F_AND_A_INTEGER                  */
/* char *xlt_u_vec_and (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_vec_and"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  914 * F_AND_A_BOOL                     */
/* char *xlt_w_vec_and (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_and"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  915 * F_OR_A_WORD                      */
char *xlt_w_vec_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  916 * F_OR_A_UNSIGNED                  */
char *xlt_u_vec_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  917 * F_OR_A_SHORT                     */
/* char *xlt_w_vec_or (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_or"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  918 * F_OR_A_INTEGER                   */
/* char *xlt_u_vec_or (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_vec_or"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  919 * F_OR_A_BOOL                      */
/* char *xlt_w_vec_or (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_or"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  920 * F_XOR_A_WORD                     */
char *xlt_w_vec_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  921 * F_XOR_A_UNSIGNED                 */
char *xlt_u_vec_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  922 * F_XOR_A_SHORT                    */
/* char *xlt_w_vec_xor (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_xor"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  923 * F_XOR_A_INTEGER                  */
/* char *xlt_u_vec_xor (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_vec_xor"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  924 * F_XOR_A_BOOL                     */
/* char *xlt_w_vec_xor (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_xor"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  925 * F_NOT_A_WORD                     */
char *xlt_w_vec_not (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_not");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  926 * F_NOT_A_UNSIGNED                 */
char *xlt_u_vec_not (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_not");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  927 * F_NOT_A_SHORT                    */
/* char *xlt_w_vec_not (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_w_vec_not"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  928 * F_NOT_A_INTEGER                  */
/* char *xlt_u_vec_not (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_u_vec_not"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/*  929 * F_NOT_A_BOOL                     */
char *xlt_b_vec_not (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_b_vec_not");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  930 * F_LT_A_WORD                      */
char *xlt_w_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  931 * F_LT_A_UNSIGNED                  */
char *xlt_u_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  932 * F_LT_A_SHORT                     */
char *xlt_s_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  933 * F_LT_A_INTEGER                   */
char *xlt_i_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  934 * F_LT_A_FLOAT                     */
char *xlt_f_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  935 * F_LT_A_DOUBLE                    */
char *xlt_d_vec_lt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_lt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  936 * F_GT_A_WORD                      */
char *xlt_w_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  937 * F_GT_A_UNSIGNED                  */
char *xlt_u_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  938 * F_GT_A_SHORT                     */
char *xlt_s_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  939 * F_GT_A_INTEGER                   */
char *xlt_i_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  940 * F_GT_A_FLOAT                     */
char *xlt_f_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  941 * F_GT_A_DOUBLE                    */
char *xlt_d_vec_gt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_gt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  946 * F_MOD_A_SHORT                    */
char *xlt_s_vec_mod (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_mod");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  947 * F_MOD_A_INTEGER                  */
char *xlt_i_vec_mod (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_mod");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  948 * F_MOD_A_UNSIGNED                 */
char *xlt_u_vec_mod (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_mod");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  949 * F_MOD_A_WORD                     */
char *xlt_w_vec_mod (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_mod");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  952 * F_RS_A_SHORT                     */
char *xlt_s_vec_rsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_rsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  953 * F_RS_A_INTEGER                   */
char *xlt_i_vec_rsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_rsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  954 * F_RS_A_UNSIGNED                  */
char *xlt_u_vec_rsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_rsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  955 * F_RS_A_WORD                      */
char *xlt_w_vec_rsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_rsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  956 * F_LS_A_SHORT                     */
char *xlt_s_vec_lsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_lsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  957 * F_LS_A_INTEGER                   */
char *xlt_i_vec_lsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_lsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  958 * F_LS_A_UNSIGNED                  */
char *xlt_u_vec_lsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_lsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  959 * F_LS_A_WORD                      */
char *xlt_w_vec_lsh (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_lsh");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  968 * F_EQU_A_SHORT                    */
char *xlt_s_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  969 * F_EQU_A_INTEGER                  */
char *xlt_i_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  970 * F_EQU_A_UNSIGNED                 */
char *xlt_u_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  971 * F_EQU_A_WORD                     */
char *xlt_w_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  972 * F_EQU_A_FLOAT                    */
char *xlt_f_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  973 * F_EQU_A_DOUBLE                   */
char *xlt_d_vec_equ (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_equ");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  977 * F_NEQ_A_SHORT                    */
char *xlt_s_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  978 * F_NEQ_A_INTEGER                  */
char *xlt_i_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  979 * F_NEQ_A_UNSIGNED                 */
char *xlt_u_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  980 * F_NEQ_A_WORD                     */
char *xlt_w_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  981 * F_NEQ_A_FLOAT                    */
char *xlt_f_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  982 * F_NEQ_A_DOUBLE                   */
char *xlt_d_vec_neq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_neq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  986 * F_GE_A_SHORT                     */
char *xlt_s_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  987 * F_GE_A_INTEGER                   */
char *xlt_i_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  988 * F_GE_A_UNSIGNED                  */
char *xlt_u_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  989 * F_GE_A_WORD                      */
char *xlt_w_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  990 * F_GE_A_FLOAT                     */
char *xlt_f_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  991 * F_GE_A_DOUBLE                    */
char *xlt_d_vec_ge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_ge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  995 * F_LE_A_SHORT                     */
char *xlt_s_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_s_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  996 * F_LE_A_INTEGER                   */
char *xlt_i_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  997 * F_LE_A_UNSIGNED                  */
char *xlt_u_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  998 * F_LE_A_WORD                      */
char *xlt_w_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  999 * F_LE_A_FLOAT                     */
char *xlt_f_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1000 * F_LE_A_DOUBLE                    */
char *xlt_d_vec_le (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_vec_le");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1080 * F_DOT_MTX_WORD                   */
char *xlt_w_mtx_dot_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_mtx_dot_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1081 * F_DOT_MTX_UNSIGNED               */
char *xlt_u_mtx_dot_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_u_mtx_dot_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1083 * F_DOT_MTX_INTEGER                */
char *xlt_i_mtx_dot_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_i_mtx_dot_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1084 * F_DOT_MTX_FLOAT                  */
char *xlt_f_mtx_dot_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_mtx_dot_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1085 * F_DOT_MTX_DOUBLE                 */
char *xlt_d_mtx_dot_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_mtx_dot_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1180 * F_MUDEC_WORD                     */
char *xlt_mudec_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mudec_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1181 * F_MUDEC_LWORD                    */
char *xlt_mudec_l (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mudec_l");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1182 * F_ADEC_WORD                      */
char *xlt_adec_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adec_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1183 * F_ADEC_LWORD                     */
char *xlt_adec_l (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adec_l");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1184 * F_MUCODE_FLOAT                   */
char *xlt_mucode_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mucode_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1185 * F_MUCODE_DOUBLE                  */
char *xlt_mucode_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mucode_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1186 * F_ACODE_FLOAT                    */
char *xlt_acode_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_acode_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1187 * F_ACODE_DOUBLE                   */
char *xlt_acode_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_acode_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1230 * F_FFT_FLOAT                      */
char *xlt_fft_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fft_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1231 * F_FFT_DOUBLE                     */
char *xlt_fft_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fft_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1232 * F_COMPLX_FFT_FLOAT               */
char *xlt_fft_c_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fft_c_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1233 * F_COMPLX_FFT_DOUBLE              */
char *xlt_fft_c_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fft_c_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1234 * F_IFFT_FLOAT                     */
char *xlt_ifft_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ifft_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1235 * F_IFFT_DOUBLE                    */
char *xlt_ifft_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ifft_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1236 * F_COMPLX_IFFT_FLOAT              */
char *xlt_ifft_c_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ifft_c_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1237 * F_COMPLX_IFFT_DOUBLE             */
char *xlt_ifft_c_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ifft_c_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1238 * F_MAG_FFT_FLOAT                  */
char *xlt_mfft_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mfft_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1239 * F_MAG_FFT_DOUBLE                 */
char *xlt_mfft_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mfft_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1240 * F_PWR_FFT_FLOAT                  */
char *xlt_pfft_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pfft_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1241 * F_PWR_FFT_DOUBLE                 */
char *xlt_pfft_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pfft_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1242 * F_FVM_FLOAT                      */
char *xlt_fvm_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fvm_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1243 * F_FVM_DOUBLE                     */
char *xlt_fvm_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fvm_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1244 * F_FIR_FILTER_FLOAT               */
char *xlt_filter_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_filter_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1245 * F_FIR_FILTER_DOUBLE              */
char *xlt_filter_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_filter_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1246 * F_FIR_FOPEN_FLOAT                */
char *xlt_filter_open_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_filter_open_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1247 * F_FIR_FOPEN_DOUBLE               */
char *xlt_filter_open_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_filter_open_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1248 * F_CPCM_FLOAT                     */
char *xlt_CPCM_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_CPCM_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1249 * F_CPCM_DOUBLE                    */
char *xlt_CPCM_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_CPCM_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1250 * F_PPCM_FLOAT                     */
char *xlt_PPCM_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_PPCM_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1251 * F_PPCM_DOUBLE                    */
char *xlt_PPCM_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_PPCM_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1252 * F_CORREL_S_FLOAT                 */
char *xlt_correlation_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlation_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1253 * F_CORREL_S_DOUBLE                */
char *xlt_correlation_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlation_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1254 * F_DFT_FLOAT                      */
char *xlt_dft_r_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dft_r_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1255 * F_DFT_DOUBLE                     */
char *xlt_dft_r_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dft_r_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1256 * F_CORREL_A_FLOAT                 */
char *xlt_correlated_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlated_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1257 * F_CORREL_A_DOUBLE                */
char *xlt_correlated_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlated_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1258 * F_OCORREL_A_FLOAT                */
char *xlt_correlated_open_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlated_open_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1259 * F_OCORREL_A_DOUBLE               */
char *xlt_correlated_open_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_correlated_open_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1260 * F_BARTLETT_WND_F                 */
char *xlt_bartlett_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bartlett_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1261 * F_BARTLETT_WND_D                 */
char *xlt_bartlett_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bartlett_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1262 * F_HANN_WND_F                     */
char *xlt_hann_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hann_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1263 * F_HANN_WND_D                     */
char *xlt_hann_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hann_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1264 * F_HAMMING_WND_F                  */
char *xlt_hamming_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hamming_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1265 * F_HAMMING_WND_D                  */
char *xlt_hamming_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hamming_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1266 * F_BLACKMAN_WND_F                 */
char *xlt_blackman_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1267 * F_BLACKMAN_WND_D                 */
char *xlt_blackman_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1268 * F_BLACKMAN_3TERM_WND_F           */
char *xlt_blackman_3term_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_3term_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1269 * F_BLACKMAN_3TERM_WND_D           */
char *xlt_blackman_3term_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_3term_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1270 * F_BLACKMAN_HARRIS_WND_F          */
char *xlt_blackman_harris_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_harris_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1271 * F_BLACKMAN_HARRIS_WND_D          */
char *xlt_blackman_harris_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_blackman_harris_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1272 * F_ROSENFELD_WND_F                */
char *xlt_rosenfeld_wnd_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rosenfeld_wnd_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1273 * F_ROSENFELD_WND_D                */
char *xlt_rosenfeld_wnd_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rosenfeld_wnd_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1274 * F_OFDM_EVM_F                     */
char *xlt_ofdm_evm_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ofdm_evm_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1275 * F_DEMOD_80211B_FLOAT             */
char *xlt_demod_80211b_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_demod_80211b_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1276 * F_DEMOD_80211B_DOUBLE            */
char *xlt_demod_80211b_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_demod_80211b_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1277 * F_MEAS_FREQ_F                    */
char *xlt_meas_freq_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_meas_freq_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1278 * F_MEAS_FREQ_D                    */
char *xlt_meas_freq_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_meas_freq_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1279 * F_OPEN_C_LIBRARY                 */
char *xlt_open_c_library (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_open_c_library");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1280 * F_CALL_C_LIBRARY                 */
char *xlt_call_c_library (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_call_c_library");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1281 * F_CLOSE_C_LIBRARY                */
char *xlt_close_c_library (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_close_c_library");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1282 * F_SUMSQ_LWORD                    */
char *xlt_sumsq_u32 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sumsq_u32");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1283 * F_SUMSQ_INTEGER                  */
char *xlt_sumsq_s32 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sumsq_s32");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1284 * F_SUMSQ_FLOAT                    */
char *xlt_sumsq_f32 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sumsq_f32");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1285 * F_SUMSQ_DOUBLE                   */
char *xlt_sumsq_f64 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sumsq_f64");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1286 * F_OFDM_EVM_2_F                   */
char *xlt_ofdm_evm_2_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ofdm_evm_2_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1287 * F_SIGMA_FLOAT                    */
char *xlt_sigma_f32 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sigma_f32");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1288 * F_SIGMA_DOUBLE                   */
char *xlt_sigma_f64 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sigma_f64");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1289 * F_SIGMA_INTEGER                  */
char *xlt_sigma_s32 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sigma_s32");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1290 * F_CHAN_IMBAL_F                   */
char *xlt_chan_imbal_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_chan_imbal_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1291 * F_CHAN_IMBAL_D                   */
char *xlt_chan_imbal_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_chan_imbal_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1292 * F_GTOML_WAVE_F                   */
char *xlt_p_gtoml_wave_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_wave_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1293 * F_GTOML_WAVE_D                   */
char *xlt_p_gtoml_wave_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_wave_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1294 * F_GTOML_RAND_JIT_F               */
char *xlt_p_gtoml_rand_jit_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_rand_jit_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1295 * F_GTOML_RAND_JIT_D               */
char *xlt_p_gtoml_rand_jit_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_rand_jit_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1296 * F_GTOML_EYE_DDJ_F                */
char *xlt_p_gtoml_eye_ddj_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_eye_ddj_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1297 * F_GTOML_EYE_DDJ_D                */
char *xlt_p_gtoml_eye_ddj_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_eye_ddj_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1298 * F_GTOML_TJ_BER_F                 */
char *xlt_p_gtoml_tj_ber_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_tj_ber_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1299 * F_GTOML_TJ_BER_D                 */
char *xlt_p_gtoml_tj_ber_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_tj_ber_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1300 * F_GTOML_JIT_SPECTRM_F            */
char *xlt_p_gtoml_jit_spectrm_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_jit_spectrm_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1301 * F_GTOML_JIT_SPECTRM_D            */
char *xlt_p_gtoml_jit_spectrm_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_jit_spectrm_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1302 * F_GTOML_SUBRATE_JIT_F            */
char *xlt_p_gtoml_subrate_jit_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_subrate_jit_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1303 * F_GTOML_SUBRATE_JIT_D            */
char *xlt_p_gtoml_subrate_jit_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_p_gtoml_subrate_jit_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1304 * F_CALL_C_LIBRARY_QSAFE           */
char *xlt_call_c_library_qsafe (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_call_c_library_qsafe");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1305 * F_GET_C_LIBRARY_FUNCTION         */
char *xlt_get_c_library_function (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_c_library_function");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1306 * F_CALL_C_LIBRARY_HANDLE          */
char *xlt_call_c_library_handle (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_call_c_library_handle");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1307 * F_UP_SAMPLE_F                    */
char *xlt_up_sample_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_up_sample_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1308 * F_UP_SAMPLE_D                    */
char *xlt_up_sample_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_up_sample_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1309 * F_UTP_AVERAGE_F                  */
char *xlt_utp_average_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_utp_average_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1310 * F_UTP_AVERAGE_D                  */
char *xlt_utp_average_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_utp_average_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1311 * F_DECIMATE_F                     */
char *xlt_decimate_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_decimate_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1312 * F_DECIMATE_D                     */
char *xlt_decimate_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_decimate_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1313 * F_SETTLING_TIME_CALC_F           */
char *xlt_settling_time_calc_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_settling_time_calc_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1314 * F_MAG_COMPLEX_FFT_FLOAT          */
char *xlt_mag_power_fft_c_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mag_power_fft_c_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1315 * F_MAG_COMPLEX_FFT_DOUBLE         */
char *xlt_mag_power_fft_c_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mag_power_fft_c_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1316 * F_POWER_COMPLEX_FFT_FLOAT        */
/* char *xlt_mag_power_fft_c_f (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_mag_power_fft_c_f"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/* 1317 * F_POWER_COMPLEX_FFT_DOUBLE       */
/* char *xlt_mag_power_fft_c_d (PROC *proc, STMT *s) */
/*     { */
/* ARG_LIST *args = proc->args; */
/* char* bif_txt = (char *)calloc(1024, 1); */
/* char* bif_args = translate_bif_args(args); */
/* strcpy (bif_txt, "xlt_mag_power_fft_c_d"); */
/* if (bif_args) */
/*     { */
/*     strcat (bif_txt, bif_args); */
/*     free (bif_args); */
/*     } */
/*     return (bif_txt); */
/*     } */

/* 1331 * F_VP_NOP                         */
char *xlt_vp_nop (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_nop");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1332 * F_VP_WAIT                        */
char *xlt_vp_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1333 * F_V_F_ABS                        */
char *xlt_v_f_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1334 * F_V_F_ADD                        */
char *xlt_v_f_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1335 * F_V_F_ATAN                       */
char *xlt_v_f_atan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_atan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1336 * F_V_F_ATN2                       */
char *xlt_v_f_atan2 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_atan2");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1337 * F_V_F_BND                        */
char *xlt_v_f_bnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_bnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1338 * F_V_F_CLIP                       */
char *xlt_v_f_clip (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_clip");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1339 * F_V_F_CMUL                       */
char *xlt_v_f_cmul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cmul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1340 * F_V_F_CONV                       */
char *xlt_v_f_conv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_conv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1341 * F_V_F_COS                        */
char *xlt_v_f_cos (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cos");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1342 * F_V_F_DIV                        */
char *xlt_v_f_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1343 * F_V_F_DOT                        */
char *xlt_v_f_dot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_dot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1344 * F_V_F_EXPE                       */
char *xlt_v_f_expe (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_expe");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1345 * F_V_F_IBND                       */
char *xlt_v_f_ibnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_ibnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1346 * F_V_F_LOGD                       */
char *xlt_v_f_logd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_logd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1347 * F_V_F_LOGE                       */
char *xlt_v_f_loge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_loge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1348 * F_V_F_MAX                        */
char *xlt_v_f_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1349 * F_V_F_MAXI                       */
char *xlt_v_f_maxi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_maxi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1350 * F_V_F_MAXV                       */
char *xlt_v_f_maxv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_maxv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1351 * F_V_F_MGSQ                       */
char *xlt_v_f_mgsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mgsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1352 * F_V_F_MIN                        */
char *xlt_v_f_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1353 * F_V_F_MINI                       */
char *xlt_v_f_mini (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mini");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1354 * F_V_F_MINV                       */
char *xlt_v_f_minv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_minv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1355 * F_V_F_MNMI                       */
char *xlt_v_f_mnmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mnmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1356 * F_V_F_MNMV                       */
char *xlt_v_f_mnmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mnmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1357 * F_V_F_MOV                        */
char *xlt_v_f_mov (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mov");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1358 * F_V_F_MUL                        */
char *xlt_v_f_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1359 * F_V_F_MXMI                       */
char *xlt_v_f_mxmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mxmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1360 * F_V_F_MXMV                       */
char *xlt_v_f_mxmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mxmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1361 * F_V_F_NEG                        */
char *xlt_v_f_neg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_neg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1362 * F_V_F_POLY                       */
char *xlt_v_f_poly (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_poly");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1363 * F_V_F_RAMP                       */
char *xlt_v_f_ramp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_ramp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1364 * F_V_F_SADD                       */
char *xlt_v_f_sadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1365 * F_V_F_SDIV                       */
char *xlt_v_f_sdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1366 * F_V_F_SET                        */
char *xlt_v_f_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1367 * F_V_F_SFFT                       */
char *xlt_v_f_sfft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sfft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1368 * F_V_F_SIFT                       */
char *xlt_v_f_sift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1369 * F_V_F_SIN                        */
char *xlt_v_f_sin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1370 * F_V_F_SMAX                       */
char *xlt_v_f_smax (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_smax");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1371 * F_V_F_SMIN                       */
char *xlt_v_f_smin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_smin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1372 * F_V_F_SMUL                       */
char *xlt_v_f_smul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_smul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1373 * F_V_F_SQR                        */
char *xlt_v_f_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1374 * F_V_F_SQRT                       */
char *xlt_v_f_sqrt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sqrt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1375 * F_V_F_SUB                        */
char *xlt_v_f_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1376 * F_V_F_SUM                        */
char *xlt_v_f_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1377 * F_V_F_SWAP                       */
char *xlt_v_f_swap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_swap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1378 * F_V_F_TAN                        */
char *xlt_v_f_tan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_tan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1379 * F_V_F_XPWY                       */
char *xlt_v_f_xpwy (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_xpwy");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1380 * F_V_D_ADD                        */
char *xlt_v_d_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1381 * F_V_D_CONV                       */
char *xlt_v_d_conv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_conv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1382 * F_V_D_DOT                        */
char *xlt_v_d_dot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_dot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1383 * F_V_D_MGSQ                       */
char *xlt_v_d_mgsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mgsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1384 * F_V_D_MUL                        */
char *xlt_v_d_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1385 * F_V_D_SADD                       */
char *xlt_v_d_sadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1386 * F_V_D_SET                        */
char *xlt_v_d_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1387 * F_V_D_SMUL                       */
char *xlt_v_d_smul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_smul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1389 * F_V_D_SQR                        */
char *xlt_v_d_sqr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sqr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1390 * F_V_D_SUB                        */
char *xlt_v_d_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1391 * F_V_D_SUM                        */
char *xlt_v_d_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1392 * F_V_L_AND                        */
char *xlt_v_l_and (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_and");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1394 * F_V_L_OR                         */
char *xlt_v_l_or (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_or");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1395 * F_V_L_XOR                        */
char *xlt_v_l_xor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_xor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1396 * F_V_S_I2SP                       */
char *xlt_v_s2sp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_s2sp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1397 * F_V_I_I2SP                       */
char *xlt_v_i2sp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i2sp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1398 * F_V_D_PICK                       */
char *xlt_v_d_pick (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_pick");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1399 * F_V_F_PICK                       */
char *xlt_v_f_pick (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_pick");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1400 * F_V_S_SFR2SP                     */
char *xlt_v_sfr2sp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_sfr2sp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1401 * F_V_F_SP2I                       */
char *xlt_v_sp2i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_sp2i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1402 * F_V_F_SPDP                       */
char *xlt_v_spdp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_spdp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1403 * F_V_D_DPSP                       */
char *xlt_v_dpsp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_dpsp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1404 * F_V_F_SP2S                       */
char *xlt_v_sp2s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_sp2s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1405 * F_V_D_SQRT                       */
char *xlt_v_d_sqrt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sqrt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1406 * F_V_D_SWAP                       */
char *xlt_v_d_swap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_swap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1407 * F_V_I_SWAP                       */
char *xlt_v_i_swap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_swap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1408 * F_V_L_SWAP                       */
char *xlt_v_l_swap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_swap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1409 * F_V_D_ABS                        */
char *xlt_v_d_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1410 * F_V_I_ABS                        */
char *xlt_v_i_abs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_abs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1411 * F_V_I_NEG                        */
char *xlt_v_i_neg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_neg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1412 * F_V_D_NEG                        */
char *xlt_v_d_neg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_neg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1413 * F_V_I_MOV                        */
char *xlt_v_i_mov (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_mov");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1414 * F_V_L_MOV                        */
char *xlt_v_l_mov (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_mov");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1415 * F_V_D_MOV                        */
char *xlt_v_d_mov (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mov");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1416 * F_V_D_EXPE                       */
char *xlt_v_d_expe (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_expe");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1417 * F_V_D_LOGD                       */
char *xlt_v_d_logd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_logd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1418 * F_V_D_LOGE                       */
char *xlt_v_d_loge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_loge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1419 * F_V_D_RECP                       */
char *xlt_v_d_recp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_recp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1420 * F_V_I_RECP                       */
char *xlt_v_i_recp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_recp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1421 * F_V_L_RECP                       */
char *xlt_v_l_recp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_recp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1422 * F_V_I_REVR                       */
char *xlt_v_i_revr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_revr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1423 * F_V_L_REVR                       */
char *xlt_v_l_revr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_revr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1424 * F_V_D_REVR                       */
char *xlt_v_d_revr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_revr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1425 * F_V_F_SP2SFR                     */
char *xlt_v_sp2sfr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_sp2sfr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1426 * F_V_F_CORR                       */
char *xlt_v_f_corr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_corr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1427 * F_V_D_CORR                       */
char *xlt_v_d_corr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_corr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1428 * F_V_D_SIFT                       */
char *xlt_v_d_sift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1429 * F_V_D_ATN2                       */
char *xlt_v_d_atan2 (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_atan2");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1430 * F_V_D_ATAN                       */
char *xlt_v_d_atan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_atan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1431 * F_V_D_TAN                        */
char *xlt_v_d_tan (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_tan");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1432 * F_V_D_COS                        */
char *xlt_v_d_cos (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cos");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1433 * F_V_D_ASIN                       */
char *xlt_v_d_asin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_asin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1434 * F_V_D_SIN                        */
char *xlt_v_d_sin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1435 * F_V_D_SFFT                       */
char *xlt_v_d_sfft (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sfft");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1436 * F_V_D_MXML                       */
char *xlt_v_d_mxml (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mxml");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1437 * F_V_L_INDX                       */
char *xlt_v_l_indx (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_indx");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1438 * F_V_I_INDX                       */
char *xlt_v_i_indx (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_indx");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1439 * F_V_D_INDX                       */
char *xlt_v_d_indx (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_indx");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1440 * F_V_L_COMP                       */
char *xlt_v_l_comp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_comp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1441 * F_V_I_COMP                       */
char *xlt_v_i_comp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_comp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1442 * F_V_D_COMP                       */
char *xlt_v_d_comp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_comp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1443 * F_V_L_GATH                       */
char *xlt_v_l_gath (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_gath");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1444 * F_V_I_GATH                       */
char *xlt_v_i_gath (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_gath");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1445 * F_V_D_GATH                       */
char *xlt_v_d_gath (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_gath");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1446 * F_V_L_SCATT                      */
char *xlt_v_l_scatt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_scatt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1447 * F_V_I_SCATT                      */
char *xlt_v_i_scatt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_scatt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1448 * F_V_D_SCATT                      */
char *xlt_v_d_scatt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_scatt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1449 * F_V_L_SCADD                      */
char *xlt_v_l_scadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_scadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1450 * F_V_I_SCADD                      */
char *xlt_v_i_scadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_scadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1451 * F_V_D_SCADD                      */
char *xlt_v_d_scadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_scadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1452 * F_V_I_IBND                       */
char *xlt_v_i_ibnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_ibnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1453 * F_V_D_IBND                       */
char *xlt_v_d_ibnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_ibnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1454 * F_V_I_BND                        */
char *xlt_v_i_bnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_bnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1455 * F_V_D_BND                        */
char *xlt_v_d_bnd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_bnd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1456 * F_V_I_HIST                       */
char *xlt_v_i_hist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_hist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1457 * F_V_L_HIST                       */
char *xlt_v_l_hist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_hist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1458 * F_V_I_TBLK                       */
char *xlt_v_i_tblk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_tblk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1459 * F_V_L_TBLK                       */
char *xlt_v_l_tblk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_tblk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1460 * F_V_I_RAMP                       */
char *xlt_v_i_ramp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_ramp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1461 * F_V_L_RAMP                       */
char *xlt_v_l_ramp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_ramp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1462 * F_V_I_LINE                       */
char *xlt_v_i_line (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_line");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1463 * F_V_L_LINE                       */
char *xlt_v_l_line (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_line");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1464 * F_V_I_NMXMI                      */
char *xlt_v_i_nmxmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_nmxmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1465 * F_V_L_NMXMI                      */
char *xlt_v_l_nmxmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_nmxmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1466 * F_V_F_NMXMI                      */
char *xlt_v_f_nmxmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_nmxmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1467 * F_V_I_NMNMI                      */
char *xlt_v_i_nmnmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_nmnmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1468 * F_V_L_NMNMI                      */
char *xlt_v_l_nmnmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_nmnmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1469 * F_V_F_NMNMI                      */
char *xlt_v_f_nmnmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_nmnmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1470 * F_V_I_NMINI                      */
char *xlt_v_i_nmini (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_nmini");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1471 * F_V_L_NMINI                      */
char *xlt_v_l_nmini (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_nmini");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1472 * F_V_F_NMINI                      */
char *xlt_v_f_nmini (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_nmini");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1473 * F_V_I_DOT                        */
char *xlt_v_i_dot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_dot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1474 * F_V_L_DOT                        */
char *xlt_v_l_dot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_dot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1475 * F_V_I_SET                        */
char *xlt_v_i_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1476 * F_V_L_SET                        */
char *xlt_v_l_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1477 * F_V_I_SADD                       */
char *xlt_v_i_sadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1478 * F_V_L_SADD                       */
char *xlt_v_l_sadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_sadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1479 * F_V_I_SDIV                       */
char *xlt_v_i_sdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1480 * F_V_L_SDIV                       */
char *xlt_v_l_sdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_sdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1481 * F_V_I_SMUL                       */
char *xlt_v_i_smul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_smul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1482 * F_V_L_SMUL                       */
char *xlt_v_l_smul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_smul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1483 * F_V_L_CMPEQ                      */
char *xlt_v_l_cmpeq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_cmpeq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1484 * F_V_I_CMPEQ                      */
char *xlt_v_i_cmpeq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_cmpeq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1485 * F_V_L_CMPGE                      */
char *xlt_v_l_cmpge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_cmpge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1486 * F_V_I_CMPGE                      */
char *xlt_v_i_cmpge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_cmpge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1487 * F_V_L_CMPGT                      */
char *xlt_v_l_cmpgt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_cmpgt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1488 * F_V_I_CMPGT                      */
char *xlt_v_i_cmpgt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_cmpgt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1489 * F_V_L_PICK                       */
char *xlt_v_l_pick (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_pick");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1490 * F_V_I_PICK                       */
char *xlt_v_i_pick (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_pick");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1491 * F_V_I_MERG                       */
char *xlt_v_i_merg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_merg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1492 * F_V_L_SMAX                       */
char *xlt_v_l_smax (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_smax");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1493 * F_V_I_SMAX                       */
char *xlt_v_i_smax (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_smax");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1494 * F_V_L_SMIN                       */
char *xlt_v_l_smin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_smin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1495 * F_V_I_SMIN                       */
char *xlt_v_i_smin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_smin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1496 * F_V_L_MAXV                       */
char *xlt_v_l_maxv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_maxv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1497 * F_V_I_MAXV                       */
char *xlt_v_i_maxv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_maxv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1498 * F_V_L_MINV                       */
char *xlt_v_l_minv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_minv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1499 * F_V_I_MINV                       */
char *xlt_v_i_minv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_minv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1500 * F_V_L_MXMV                       */
char *xlt_v_l_mxmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_mxmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1501 * F_V_I_MXMV                       */
char *xlt_v_i_mxmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_mxmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1502 * F_V_L_MNMV                       */
char *xlt_v_l_mnmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_mnmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1503 * F_V_I_MNMV                       */
char *xlt_v_i_mnmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_mnmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1504 * F_V_I_CLIP                       */
char *xlt_v_i_clip (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_clip");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1505 * F_V_L_NRSHIFT                    */
char *xlt_v_l_nrshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_nrshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1506 * F_V_I_NRSHIFT                    */
char *xlt_v_i_nrshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_nrshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1507 * F_V_F_NMAXI                      */
char *xlt_v_f_nmaxi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_nmaxi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1508 * F_V_L_NMAXI                      */
char *xlt_v_l_nmaxi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_nmaxi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1509 * F_V_I_NMAXI                      */
char *xlt_v_i_nmaxi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_nmaxi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1510 * F_V_F_ROUND                      */
char *xlt_v_round (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_round");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1511 * F_V_F_TRUNC                      */
char *xlt_v_trunc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_trunc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1512 * F_V_F_MXML                       */
char *xlt_v_f_mxml (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_mxml");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1513 * F_V_F_TBLK                       */
char *xlt_v_f_tblk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_tblk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1514 * F_V_F_CDIV                       */
char *xlt_v_f_cdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1515 * F_V_I_ADD                        */
char *xlt_v_i_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1516 * F_V_I_MUL                        */
char *xlt_v_i_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1517 * F_V_INEG                         */
char *xlt_v_ineg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_ineg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1518 * F_V_I_SUB                        */
char *xlt_v_i_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1519 * F_V_F_LINE                       */
char *xlt_v_f_line (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_line");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1521 * F_V_F_INDX                       */
char *xlt_v_f_indx (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_indx");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1522 * F_V_F_MERG                       */
char *xlt_v_f_merg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_merg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1523 * F_V_F_GATH                       */
char *xlt_v_f_gath (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_gath");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1524 * F_V_F_RAND                       */
char *xlt_v_f_rand (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_rand");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1525 * F_V_F_ASIN                       */
char *xlt_v_f_asin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_asin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1526 * F_V_F_REVR                       */
char *xlt_v_f_revr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_revr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1527 * F_V_F_SCATT                      */
char *xlt_v_f_scatt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_scatt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1528 * F_V_F_APICK                      */
char *xlt_v_f_apick (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_apick");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1529 * F_V_F_COMP                       */
char *xlt_v_f_comp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_comp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1530 * F_V_F_ENVE                       */
char *xlt_v_f_enve (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_enve");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1531 * F_V_F_SIMPS                      */
char *xlt_v_f_simps (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_simps");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1532 * F_V_F_HIST                       */
char *xlt_v_f_hist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_hist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1533 * F_V_F_CMPEQ                      */
char *xlt_v_f_cmpeq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cmpeq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1534 * F_V_F_CMPGE                      */
char *xlt_v_f_cmpge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cmpge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1535 * F_V_F_CMPGT                      */
char *xlt_v_f_cmpgt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cmpgt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1536 * F_V_F_COSGEN                     */
char *xlt_v_f_cosgen (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_cosgen");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1537 * F_V_I_LSHIFT                     */
char *xlt_v_i_lshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_lshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1538 * F_V_F_RECP                       */
char *xlt_v_f_recp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_recp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1539 * F_V_F_RECT                       */
char *xlt_v_f_rect (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_rect");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1540 * F_V_I_RSHIFT                     */
char *xlt_v_i_rshift (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_rshift");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1541 * F_V_F_TRAP                       */
char *xlt_v_f_trap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_trap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1542 * F_V_F_PUWRAP                     */
char *xlt_v_f_puwrap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_puwrap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1543 * F_V_F_SCADD                      */
char *xlt_v_f_scadd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_scadd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1544 * F_V_I_RSHIFTA                    */
char *xlt_v_i_rshifta (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_rshifta");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1545 * F_V_F_PUWRAPRAD                  */
char *xlt_v_f_puwraprad (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_puwraprad");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1546 * F_V_D_CMUL                       */
char *xlt_v_d_cmul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cmul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1547 * F_V_D_CDIV                       */
char *xlt_v_d_cdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1548 * F_V_D_RECT                       */
char *xlt_v_d_rect (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_rect");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1549 * F_V_D_CMPEQ                      */
char *xlt_v_d_cmpeq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cmpeq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1550 * F_V_D_CMPGE                      */
char *xlt_v_d_cmpge (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cmpge");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1551 * F_V_D_CMPGT                      */
char *xlt_v_d_cmpgt (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cmpgt");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1552 * F_V_D_DIV                        */
char *xlt_v_d_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1553 * F_V_D_XPWY                       */
char *xlt_v_d_xpwy (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_xpwy");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1554 * F_V_D_MAX                        */
char *xlt_v_d_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1555 * F_V_D_MIN                        */
char *xlt_v_d_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1556 * F_V_D_ROUND                      */
char *xlt_v_d_round (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_round");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1557 * F_V_D_TRUNC                      */
char *xlt_v_d_trunc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_trunc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1558 * F_V_D_MERG                       */
char *xlt_v_d_merg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_merg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1559 * F_V_L_ADD                        */
char *xlt_v_l_add (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_add");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1560 * F_V_L_SUB                        */
char *xlt_v_l_sub (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_sub");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1561 * F_V_I_DIV                        */
char *xlt_v_i_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1562 * F_V_L_DIV                        */
char *xlt_v_l_div (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_div");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1563 * F_V_L_MUL                        */
char *xlt_v_l_mul (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_mul");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1564 * F_V_I_MIN                        */
char *xlt_v_i_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1565 * F_V_L_MIN                        */
char *xlt_v_l_min (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_min");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1566 * F_V_I_MAX                        */
char *xlt_v_i_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1567 * F_V_L_MAX                        */
char *xlt_v_l_max (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_max");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1568 * F_V_D_SDIV                       */
char *xlt_v_d_sdiv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sdiv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1569 * F_V_D_SMAX                       */
char *xlt_v_d_smax (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_smax");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1570 * F_V_D_SMIN                       */
char *xlt_v_d_smin (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_smin");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1571 * F_V_D_MAXV                       */
char *xlt_v_d_maxv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_maxv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1572 * F_V_D_MINV                       */
char *xlt_v_d_minv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_minv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1573 * F_V_D_NMAXI                      */
char *xlt_v_d_nmaxi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_nmaxi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1574 * F_V_D_NMINI                      */
char *xlt_v_d_nmini (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_nmini");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1575 * F_V_D_NMNMI                      */
char *xlt_v_d_nmnmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_nmnmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1576 * F_V_D_NMXMI                      */
char *xlt_v_d_nmxmi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_nmxmi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1577 * F_V_D_MXMV                       */
char *xlt_v_d_mxmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mxmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1578 * F_V_D_MNMV                       */
char *xlt_v_d_mnmv (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_mnmv");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1579 * F_V_D_RAND                       */
char *xlt_v_d_rand (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_rand");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1580 * F_V_D_CLIP                       */
char *xlt_v_d_clip (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_clip");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1581 * F_V_D_LINE                       */
char *xlt_v_d_line (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_line");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1582 * F_V_F_NPOLY                      */
char *xlt_v_f_npoly (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_npoly");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1583 * F_V_D_NPOLY                      */
char *xlt_v_d_npoly (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_npoly");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1584 * F_V_D_RAMP                       */
char *xlt_v_d_ramp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_ramp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1585 * F_V_D_TRAP                       */
char *xlt_v_d_trap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_trap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1586 * F_V_D_PUWRAP                     */
char *xlt_v_d_puwrap (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_puwrap");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1587 * F_V_D_PUWRAPRAD                  */
char *xlt_v_d_puwraprad (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_puwraprad");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1588 * F_V_D_COSGEN                     */
char *xlt_v_d_cosgen (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_cosgen");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1589 * F_V_D_TBLK                       */
char *xlt_v_d_tblk (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_tblk");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1590 * F_V_D_SIMPS                      */
char *xlt_v_d_simps (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_simps");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1591 * F_V_D_HIST                       */
char *xlt_v_d_hist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_hist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1592 * F_V_I_SUM                        */
char *xlt_v_i_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1593 * F_V_L_SUM                        */
char *xlt_v_l_sum (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_sum");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1594 * F_V_F_SUMSQ                      */
char *xlt_v_f_sumsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sumsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1595 * F_V_D_SUMSQ                      */
char *xlt_v_d_sumsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sumsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1596 * F_V_I_SUMSQ                      */
char *xlt_v_i_sumsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sumsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1597 * F_V_L_SUMSQ                      */
char *xlt_v_l_sumsq (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_l_sumsq");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1598 * F_V_F_SIGMA                      */
char *xlt_v_f_sigma (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_f_sigma");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1599 * F_V_D_SIGMA                      */
char *xlt_v_d_sigma (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_d_sigma");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1600 * F_V_I_SIGMA                      */
char *xlt_v_i_sigma (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_v_i_sigma");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1601 * F_PHASE_NOISE                    */
char *xlt_phase_noise (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_phase_noise");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1630 * F_USE_VP                         */
char *xlt_use_vp (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_use_vp");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1631 * F_VP_PRESENT                     */
char *xlt_vp_present (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_present");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1632 * F_VP_TYPE                        */
char *xlt_vp_type (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_type");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1633 * F_VP_READ_ACC                    */
char *xlt_vp_read_acc_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_read_acc_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1634 * F_VP_SET_ACC                     */
char *xlt_vp_set_acc_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vp_set_acc_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1660 * F_READ_N_DIM_ARRAY               */
char *xlt_read_N_dim_array (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_read_N_dim_array");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1701 * F_GET_DIM_SIZE                   */
char *xlt_get_dim_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_dim_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1720 * F_CONF_OFFSET                    */
char *xlt_conf_offset (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_conf_offset");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1721 * F_N_ELEM                         */
char *xlt_n_elem (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_n_elem");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1722 * F_CONF_SIZE                      */
char *xlt_conf_size (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_conf_size");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1753 * F_FIND_OBJECT                    */
char *xlt_find_object (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_find_object");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1754 * F_VALID_OBJECT                   */
char *xlt_valid_object (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_valid_object");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1801 * F_CRATE_NUM                      */
char *xlt_crate_num (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_crate_num");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1802 * F_SLOT_NUM                       */
char *xlt_slot_num (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_slot_num");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1803 * F_CARD_BASE_ADDR                 */
char *xlt_card_base_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_card_base_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1804 * F_ALL_TM_LIST                    */
char *xlt_all_tm_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_all_tm_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1805 * F_TM_LIST                        */
char *xlt_tm_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tm_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1850 * F_LOG_FIND_COLUMN                */
char *xlt_log_find_column (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_find_column");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1851 * F_LOG_FIND_ROW                   */
char *xlt_log_find_row (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_find_row");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1852 * F_LOG_READ_REAL                  */
char *xlt_log_read_real (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_read_real");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1853 * F_LOG_READ_INTEGER               */
char *xlt_log_read_integer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_read_integer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1854 * F_LOG_READ_TEXT                  */
char *xlt_log_read_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_read_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1855 * F_LOG_WRITE_REAL                 */
char *xlt_log_write_real (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_write_real");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1856 * F_LOG_WRITE_INTEGER              */
char *xlt_log_write_integer (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_write_integer");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 1857 * F_LOG_WRITE_TEXT                 */
char *xlt_log_write_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_write_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2051 * F_ALL_CHANS                      */
char *xlt_inventory_all_chans (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_inventory_all_chans");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2052 * F_IU_PRESENT                     */
char *xlt_iu_present (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_iu_present");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2053 * F_RESTRICTED_GET_BOARDS          */
char *xlt_restricted_get_boards (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_get_boards");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2054 * F_OBSOLETE_SELECT_BOARDS         */
char *xlt_obsolete_select_boards (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_obsolete_select_boards");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2055 * F_RESTRICTED_BOARD_CHANS         */
char *xlt_restricted_board_chans (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_chans");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2056 * F_RESTRICTED_BOARD_BASE_ADDR     */
char *xlt_restricted_board_base_addr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_base_addr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2057 * F_RESTRICTED_BOARD_NAME          */
char *xlt_restricted_board_name (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_name");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2058 * F_RESTRICTED_BOARD_FILTER        */
char *xlt_restricted_board_filter (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_filter");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2059 * F_RESTRICTED_BOARD_CRATE         */
char *xlt_restricted_board_crate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_crate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2060 * F_RESTRICTED_BOARD_SLOT          */
char *xlt_restricted_board_slot (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_slot");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2061 * F_RESTRICTED_BOARD_PART          */
char *xlt_restricted_board_part (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_part");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2062 * F_RESTRICTED_BOARD_REV           */
char *xlt_restricted_board_rev (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_rev");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2063 * F_RESTRICTED_BOARD_SERIAL        */
char *xlt_restricted_board_serial (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_serial");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2064 * F_RESTRICTED_BOARD_VAR           */
char *xlt_restricted_board_var (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_var");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2065 * F_RESTRICTED_BOARD_MFG           */
char *xlt_restricted_board_mfg (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_mfg");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2066 * F_RESTRICTED_BOARD_EEPROM        */
char *xlt_restricted_board_eeprom (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_board_eeprom");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2067 * F_GET_SOCKET_ADAPTER             */
char *xlt_get_socket_adapter (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_socket_adapter");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2068 * F_CHECK_SOCKET_ADAPTER_PWR       */
char *xlt_check_socket_adapter_pwr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_check_socket_adapter_pwr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2069 * F_CHECK_TESTHEAD_PWR             */
char *xlt_check_testhead_pwr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_check_testhead_pwr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2070 * F_IU_PRESENT_FAULT               */
char *xlt_iu_present_fault (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_iu_present_fault");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2071 * F_SET_UTH_ADDR_ARRAY_SET         */
char *xlt_set_uth_adr_array_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_uth_adr_array_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2072 * F_SET_UTH_ADDR_ARRAY_WORD        */
char *xlt_set_uth_adr_array_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_uth_adr_array_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2073 * F_SET_UTH_ADDR_WORD_SET          */
char *xlt_set_uth_adr_word_set (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_uth_adr_word_set");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2074 * F_SET_UTH_ADDR_WORD_WORD         */
char *xlt_set_uth_adr_word_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_uth_adr_word_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2075 * F_READ_UTH_ADDR_WORD             */
char *xlt_read_uth_addr_word (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_read_uth_addr_word");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2076 * F_RESTRICTED_SELECT_BOARDS       */
char *xlt_restricted_select_boards (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_restricted_select_boards");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2077 * F_RESET_UTH_BUS                  */
char *xlt_reset_uth_bus (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_reset_uth_bus");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2078 * F_CONNECT_DVM_HEAD               */
char *xlt_connect_dvm_head (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_head");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2079 * F_DISCONNECT_DVM_HEAD            */
char *xlt_disconnect_dvm_head (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disconnect_dvm_head");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2080 * F_CONNECT_DVM_CRATE              */
char *xlt_connect_dvm_crate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_crate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2081 * F_CHK_HD_STS                     */
char *xlt_chk_hd_sts (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_chk_hd_sts");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2082 * F_CHK_SA_STS                     */
char *xlt_chk_sa_sts (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_chk_sa_sts");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2083 * F_CONNECT_DVM_2WIRE              */
char *xlt_connect_dvm_2wire (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_2wire");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2084 * F_DISCONNECT_DVM_CRATE           */
char *xlt_disconnect_dvm_crate (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disconnect_dvm_crate");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2085 * F_CONNECT_DVM_MODULE             */
char *xlt_connect_dvm_module (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_module");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2086 * F_CONNECT_DVM_MODULE_2WIRE       */
char *xlt_connect_dvm_module_2wire (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_module_2wire");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2087 * F_CONNECT_DVM_SOCKET             */
char *xlt_connect_dvm_socket (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_socket");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2088 * F_CONNECT_DVM_SOCKET_2WIRE       */
char *xlt_connect_dvm_socket_2wire (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dvm_socket_2wire");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2089 * F_CONNECT_DZ_HRET                */
char *xlt_connect_dz_hret (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_connect_dz_hret");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2090 * F_DISCONNECT_DZ_HEAD_RET         */
char *xlt_disconnect_dz_head_ret (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disconnect_dz_head_ret");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2091 * F_DISCONNECT_DVM_MODULE          */
char *xlt_disconnect_dvm_module (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disconnect_dvm_module");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2092 * F_DISCONNECT_DVM_SOCKET          */
char *xlt_disconnect_dvm_socket (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disconnect_dvm_socket");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2093 * F_SCM_INVENTORY                  */
char *xlt_get_scm_chans (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_scm_chans");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2101 * F_SEND_TM_FILE                   */
char *xlt_load_generic_tm_file (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_load_generic_tm_file");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2102 * F_QUERY_SMS_WAIT                 */
char *xlt_query_sms_wait (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_query_sms_wait");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2103 * F_READ_SMS_ARRAY                 */
char *xlt_read_sms_array (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_read_sms_array");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2104 * F_WAIT_SMS_AP_DONE               */
char *xlt_wait_sms_ap_done (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wait_sms_ap_done");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2111 * F_ARCHIVE_DLOG_FILE              */
char *xlt_archive_dlog_file (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_archive_dlog_file");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2112 * F_ARCHIVE_ENABLED                */
char *xlt_archive_enabled (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_archive_enabled");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2113 * F_ARCHIVE_LOG_EVENT              */
char *xlt_archive_log_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_archive_log_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2121 * F_W_FRAC_TO_FLOAT                */
char *xlt_w_frac_to_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_frac_to_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2122 * F_FLOAT_TO_W_FRAC                */
char *xlt_float_to_w_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_float_to_w_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2123 * F_LW_FRAC_TO_FLOAT               */
char *xlt_lw_frac_to_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_lw_frac_to_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2124 * F_FLOAT_TO_LW_FRAC               */
char *xlt_float_to_lw_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_float_to_lw_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2125 * F_INT_FRAC_TO_FLOAT              */
char *xlt_int_frac_to_float (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_int_frac_to_float");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2126 * F_FLOAT_TO_INT_FRAC              */
char *xlt_float_to_int_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_float_to_int_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2127 * F_W_FRAC_TO_DOUBLE               */
char *xlt_w_frac_to_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_w_frac_to_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2128 * F_DOUBLE_TO_W_FRAC               */
char *xlt_double_to_w_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_double_to_w_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2129 * F_LW_FRAC_TO_DOUBLE              */
char *xlt_lw_frac_to_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_lw_frac_to_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2130 * F_DOUBLE_TO_LW_FRAC              */
char *xlt_double_to_lw_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_double_to_lw_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2131 * F_INT_FRAC_TO_DOUBLE             */
char *xlt_int_frac_to_double (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_int_frac_to_double");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2132 * F_DOUBLE_TO_INT_FRAC             */
char *xlt_double_to_int_frac (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_double_to_int_frac");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2133 * F_FLIP_BITS_WD                   */
char *xlt_flip_bits_wd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_flip_bits_wd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2134 * F_FLIP_BITS_LWD                  */
char *xlt_flip_bits_lwd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_flip_bits_lwd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2201 * F_EVX_GET_EXPR                   */
char *xlt_evx_get_expr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_get_expr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2202 * F_EVX_SET_EXPR                   */
char *xlt_evx_set_expr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_set_expr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }


/* 2204 * F_EVX_EVAL_OBJECT                */
char *xlt_evx_eval_object (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_eval_object");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2205 * F_EVX_EVAL_ETIC                  */
char *xlt_evx_eval_etic (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_eval_etic");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2206 * F_EVX_BREAKPOINT                 */
char *xlt_evx_exec_breakpoint (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_exec_breakpoint");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2207 * F_EVX_GET_EXPR_SLICE             */
char *xlt_evx_get_expr_slice (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_get_expr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2208 * F_EVX_GET_SWBINS                 */
char *xlt_evx_get_swbins (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_get_swbins");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2209 * F_EVX_OUTPUT_SUMMARY                 */
char *xlt_evx_output_summary (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_output_summary");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2210 * F_EVX_SUMMARY_EVENT                 */
char *xlt_evx_summary_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_summary_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2211 * F_EVX_END_OF_LOT_EVENT                 */
char *xlt_evx_end_of_lot_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_end_of_lot_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2212 * F_EVX_END_OF_WAFER_EVENT                 */
char *xlt_evx_end_of_wafer_event (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_evx_end_of_wafer_event");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2250 * F_EVX_READ_DPRO                  */
char *xlt_read_dpro_variables (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_read_dpro_variables");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2251 * F_EVX_SET_DPRO                   */
char *xlt_set_dpro_variables (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_dpro_variables");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2253 * F_EVX_EXEC_DPRO_CALC             */
char *xlt_execute_dpro_calc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_execute_dpro_calc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2254 * F_EVX_INIT_DPRO                  */
char *xlt_init_dpro (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_init_dpro");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2255 * F_EVX_LOAD_DPRO_MOD              */
char *xlt_load_dpro_module (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_load_dpro_module");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2256 * F_EVX_PREPARE_DPRO               */
char *xlt_prepare_dpro (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_prepare_dpro");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2257 * F_EVX_SELECT_DPRO                */
char *xlt_select_dpro_capture (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_select_dpro_capture");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2258 * F_EVX_WAIT_DPRO                  */
char *xlt_wait_for_dpro (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wait_for_dpro");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2301 * F_PIN_RESOURCE                   */
char *xlt_pin_resource (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_resource");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2302 * F_PIN_CONNECTION                 */
char *xlt_pin_connection (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_connection");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2303 * F_AP_PTC                         */
char *xlt_ap_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ap_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2304 * F_APCBITS_PTC                    */
char *xlt_apcbits_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_apcbits_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2305 * F_AWS_PTC                        */
char *xlt_aws_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_aws_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2306 * F_CBITS_PTC                      */
char *xlt_cbits_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cbits_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2307 * F_DP_PTC                         */
char *xlt_dp_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dp_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2308 * F_DPS_PTC                        */
char *xlt_dps_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dps_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2309 * F_FXCBITS_PTC                    */
char *xlt_fxcbits_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fxcbits_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2310 * F_PPS_PTC                        */
char *xlt_pps_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pps_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2315 * F_SMS_PTC                        */
char *xlt_sms_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sms_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2318 * F_USER_INSTRUMENT_PTC            */
char *xlt_user_instrument_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_user_instrument_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2322 * F_AP_PTC_LIST                    */
char *xlt_ap_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ap_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2323 * F_APCBITS_PTC_LIST               */
char *xlt_apcbits_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_apcbits_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2324 * F_AWS_PTC_LIST                   */
char *xlt_aws_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_aws_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2325 * F_CBITS_PTC_LIST                 */
char *xlt_cbits_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cbits_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2326 * F_DP_PTC_LIST                    */
char *xlt_dp_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dp_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2327 * F_DPS_PTC_LIST                   */
char *xlt_dps_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dps_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2328 * F_FXCBITS_PTC_LIST               */
char *xlt_fxcbits_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fxcbits_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2329 * F_PPS_PTC_LIST                   */
char *xlt_pps_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pps_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2334 * F_SMS_PTC_LIST                   */
char *xlt_sms_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sms_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2337 * F_USER_INSTRUMENT_PTC_LIST       */
char *xlt_user_instrument_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_user_instrument_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2341 * F_USER_INSTRUMENT_ID             */
char *xlt_user_instrument_id (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_user_instrument_id");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2342 * F_PIN_TEST_VALUE                 */
char *xlt_pin_test_value (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_test_value");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2343 * F_PIN_ACTIVATE_CONN              */
char *xlt_pin_activate_conn (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_activate_conn");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2344 * F_PIN_ACTIVATE_SITE              */
char *xlt_pin_activate_site (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_activate_site");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2345 * F_CONVERT_MULTISITE              */
char *xlt_convert_multisite (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_convert_multisite");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2346 * F_GET_ACTIVE_SITES               */
char *xlt_get_active_sites (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_active_sites");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2347 * F_GET_EXPR_SITE                  */
char *xlt_get_expr_site (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_expr_site");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2348 * F_VREF_PTC                       */
char *xlt_vref_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vref_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2349 * F_VREF_PTC_LIST                  */
char *xlt_vref_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vref_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2350 * F_SERVO_PTC                      */
char *xlt_servo_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_servo_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2351 * F_SERVO_PTC_LIST                 */
char *xlt_servo_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_servo_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2352 * F_SAMPVM_PTC                     */
char *xlt_sampvm_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sampvm_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2353 * F_SAMPVM_PTC_LIST                */
char *xlt_sampvm_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sampvm_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2354 * F_QDCL_PTC                       */
char *xlt_qdcl_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_qdcl_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2355 * F_QDCL_PTC_LIST                  */
char *xlt_qdcl_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_qdcl_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2356 * F_HSDVR_PTC                      */
char *xlt_hsdvr_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hsdvr_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2357 * F_HSDVR_PTC_LIST                 */
char *xlt_hsdvr_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hsdvr_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2358 * F_DFILTER_PTC                    */
char *xlt_dfilter_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dfilter_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2359 * F_DFILTER_PTC_LIST               */
char *xlt_dfilter_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dfilter_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2360 * F_DCLOAD_PTC                     */
char *xlt_dcload_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dcload_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2361 * F_DCLOAD_PTC_LIST                */
char *xlt_dcload_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dcload_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2362 * F_AG_PTC                         */
char *xlt_ag_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ag_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2363 * F_AG_PTC_LIST                    */
char *xlt_ag_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ag_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2366 * F_RFP_PTC                        */
char *xlt_rfp_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rfp_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2367 * F_RFP_PTC_LIST                   */
char *xlt_rfp_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rfp_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2368 * F_CPS_PTC                        */
char *xlt_cps_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cps_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2369 * F_CPS_PTC_LIST                   */
char *xlt_cps_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cps_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2370 * F_RFMP_PTC                       */
char *xlt_rfmp_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rfmp_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2371 * F_RFMP_PTC_LIST                  */
char *xlt_rfmp_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_rfmp_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2372 * F_DEBUG_TEXT                     */
char *xlt_debug_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_debug_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2373 * F_DLOG_TEXT                      */
char *xlt_dlog_text (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dlog_text");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2374 * F_VXGTO_PTC                      */
char *xlt_vxgto_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vxgto_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2375 * F_VXGTO_PTC_LIST                 */
char *xlt_vxgto_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vxgto_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2376 * F_EXTMOP_PTC                     */
char *xlt_extmop_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extmop_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2377 * F_EXTMOP_PTC_LIST                */
char *xlt_extmop_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extmop_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2378 * F_DIGHR_PTC                      */
char *xlt_dighr_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighr_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2379 * F_DIGHR_PTC_LIST                 */
char *xlt_dighr_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighr_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2380 * F_AWGHR_PTC                      */
char *xlt_awghr_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghr_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2381 * F_AWGHR_PTC_LIST                 */
char *xlt_awghr_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghr_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2382 * F_OVI_PTC                        */
char *xlt_ovi_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ovi_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2383 * F_OVI_PTC_LIST                   */
char *xlt_ovi_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ovi_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2384 * F_AWG_PTC                        */
char *xlt_awg_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awg_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2385 * F_AWG_PTC_LIST                   */
char *xlt_awg_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awg_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2386 * F_DIG_PTC                        */
char *xlt_dig_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dig_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2387 * F_DIG_PTC_LIST                   */
char *xlt_dig_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dig_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2388 * F_CXRF_PTC                       */
char *xlt_cxrf_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cxrf_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2389 * F_CXRF_PTC_LIST                  */
char *xlt_cxrf_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cxrf_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2390 * F_DDP_PTC                        */
char *xlt_ddp_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ddp_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2391 * F_DDP_PTC_LIST                   */
char *xlt_ddp_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ddp_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2392 * F_PPVI_PTC                       */
char *xlt_ppvi_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ppvi_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2393 * F_PPVI_PTC_LIST                  */
char *xlt_ppvi_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ppvi_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2394 * F_VI16_PTC                       */
char *xlt_vi16_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vi16_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2395 * F_VI16_PTC_LIST                  */
char *xlt_vi16_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vi16_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2396 * F_OVICBIT_PTC                    */
char *xlt_ovicb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ovicb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2397 * F_OVICBIT_PTC_LIST               */
char *xlt_ovicb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ovicb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2398 * F_DIGHS_PTC                      */
char *xlt_dighs_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighs_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2399 * F_DIGHS_PTC_LIST                 */
char *xlt_dighs_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighs_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2400 * F_AWGHS_PTC                      */
char *xlt_awghs_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghs_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2401 * F_AWGHS_PTC_LIST                 */
char *xlt_awghs_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghs_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2402 * F_HVVI_PTC                       */
char *xlt_hvvi_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hvvi_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2403 * F_HVVI_PTC_LIST                  */
char *xlt_hvvi_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hvvi_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2404 * F_CXHVDP_PTC                     */
char *xlt_cxhvdp_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cxhvdp_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2405 * F_CXHVDP_PTC_LIST                */
char *xlt_cxhvdp_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cxhvdp_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2406 * F_TEST_VALUE                     */
char *xlt_test_value (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_test_value");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2407 * F_GET_TEST_PINS                  */
char *xlt_get_test_pins (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_test_pins");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2408 * F_PIN_INSTRUMENT                 */
char *xlt_pin_instrument (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_instrument");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2409 * F_SET_SITES                      */
char *xlt_set_sites (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_sites");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2410 * F_DPRO_PTC                       */
char *xlt_dpro_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dpro_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2411 * F_DPRO_PTC_LIST                  */
char *xlt_dpro_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dpro_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2412 * F_SIA_PTC                        */
char *xlt_sia_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sia_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2413 * F_SIA_PTC_LIST                   */
char *xlt_sia_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_sia_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2416 * F_FCS_PTC                        */
char *xlt_fcs_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fcs_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2417 * F_FCS_PTC_LIST                   */
char *xlt_fcs_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fcs_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2418 * F_TEST_VALUE_WITH_MODE           */
char *xlt_test_value_with_mode (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_test_value_with_mode");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2419 * F_GTOM_PTC                       */
char *xlt_gtom_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_gtom_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2420 * F_GTOM_PTC_LIST                  */
char *xlt_gtom_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_gtom_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2421 * F_HCOVI_PTC                      */
char *xlt_hcovi_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hcovi_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2422 * F_HCOVI_PTC_LIST                 */
char *xlt_hcovi_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hcovi_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2423 * F_DIGHSB_PTC                     */
char *xlt_dighsb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighsb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2424 * F_DIGHSB_PTC_LIST                */
char *xlt_dighsb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dighsb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2425 * F_HCOVICBIT_PTC                  */
char *xlt_hcovicb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hcovicb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2426 * F_HCOVICBIT_PTC_LIST             */
char *xlt_hcovicb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_hcovicb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2427 * F_AWGHSB_PTC                     */
char *xlt_awghsb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghsb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2428 * F_AWGHSB_PTC_LIST                */
char *xlt_awghsb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_awghsb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2429 * F_VI16B_PTC                      */
char *xlt_vi16b_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vi16b_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2430 * F_VI16B_PTC_LIST                 */
char *xlt_vi16b_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_vi16b_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2431 * F_PIN_TO_PINLIST                 */
char *xlt_pin_to_pinlist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pin_to_pinlist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2432 * F_PIN_LIST_TO_PINLIST            */
char *xlt_pinlist_to_pinlist (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_pinlist_to_pinlist");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2433 * F_FX1TMU_PTC                     */
char *xlt_fx1tmu_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fx1tmu_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2434 * F_FX1TMU_PTC_LIST                */
char *xlt_fx1tmu_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_fx1tmu_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2435 * F_QTMU_PTC                       */
char *xlt_qtmu_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_qtmu_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2436 * F_QTMU_PTC_LIST                  */
char *xlt_qtmu_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_qtmu_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2437 * F_GPCB_PTC                       */
char *xlt_gpcb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_gpcb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2438 * F_GPCB_PTC_LIST                  */
char *xlt_gpcb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_gpcb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2439 * F_GET_B_PASSING_SITES            */
char *xlt_get_boolean_passing_sites (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_boolean_passing_sites");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2440 * F_ECPS_PTC                       */
char *xlt_ecps_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ecps_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2441 * F_ECPS_PTC_LIST                  */
char *xlt_ecps_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_ecps_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2442 * F_SWGHSB_PTC                     */
char *xlt_swghsb_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_swghsb_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2443 * F_SWGHSB_PTC_LIST                */
char *xlt_swghsb_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_swghsb_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2444 * F_DCTM_PTC                */
char *xlt_dctm_ptc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dctm_ptc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 2445 * F_DCTM_PTC_LIST                */
char *xlt_dctm_ptc_list (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dctm_ptc_list");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3000 * F_VOLTS_TO_DBM                   */
char *xlt_volts_to_dbm (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_volts_to_dbm");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3001 * F_DBM_TO_VOLTS                   */
char *xlt_dbm_to_volts (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dbm_to_volts");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3002 * F_DB_TO_MAG_RATIO                */
char *xlt_db_to_mag_ratio (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_db_to_mag_ratio");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3003 * F_MAG_RATIO_TO_DB                */
char *xlt_mag_ratio_to_db (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_mag_ratio_to_db");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3004 * F_DB_TO_POWER_RATIO              */
char *xlt_db_to_power_ratio (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_db_to_power_ratio");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3005 * F_POWER_RATIO_TO_DB              */
char *xlt_power_ratio_to_db (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_power_ratio_to_db");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3006 * F_COMPLEX_MULTIPLY_FLOAT         */
char *xlt_f_complex_multiply (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_complex_multiply");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3007 * F_COMPLEX_MULTIPLY_DOUBLE        */
char *xlt_d_complex_multiply (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_complex_multiply");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3008 * F_COMPLEX_DIVIDE_FLOAT           */
char *xlt_f_complex_divide (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_complex_divide");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3009 * F_COMPLEX_DIVIDE_DOUBLE          */
char *xlt_d_complex_divide (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_complex_divide");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3010 * F_CARTESIAN_TO_POLAR_FLOAT       */
char *xlt_f_cartesian_to_polar (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_cartesian_to_polar");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3011 * F_CARTESIAN_TO_POLAR_DOUBLE      */
char *xlt_d_cartesian_to_polar (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_cartesian_to_polar");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3012 * F_POLAR_TO_CARTESIAN_FLOAT       */
char *xlt_f_polar_to_cartesian (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_polar_to_cartesian");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3013 * F_POLAR_TO_CARTESIAN_DOUBLE      */
char *xlt_d_polar_to_cartesian (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_polar_to_cartesian");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3014 * F_MAG_TO_DBC_FLOAT               */
char *xlt_f_mag_to_dbc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_f_mag_to_dbc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3015 * F_MAG_TO_DBC_DOUBLE              */
char *xlt_d_mag_to_dbc (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_d_mag_to_dbc");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3020 * F_GET_TM_BASELINE                */
char *xlt_bif_get_current_tm_baseline (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bif_get_current_tm_baseline");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3021 * F_DISABLE_TM_BASELINE            */
char *xlt_bif_disable_tm_baseline (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bif_disable_tm_baseline");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3030 * F_ALLOC_SSID                     */
char *xlt_alloc_ssid (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_alloc_ssid");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3031 * F_DEALLOC_SSID                   */
char *xlt_dealloc_ssid (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dealloc_ssid");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3032 * F_ALLOC_SYSTEM_SSID              */
char *xlt_alloc_system_ssid (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_alloc_system_ssid");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3033 * F_DEALLOC_SYSTEM_SSID            */
char *xlt_dealloc_system_ssid (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dealloc_system_ssid");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3034 * F_SET_SSIDS                      */
char *xlt_set_ssids (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_set_ssids");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3035 * F_LOG_PARAM_ERROR                */
char *xlt_log_param_error (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_log_param_error");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3036 * F_GET_CCT_PHASE                  */
char *xlt_get_cct_phase (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_get_cct_phase");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3070 * F_DC_GET_USER_CALSPECS           */
char *xlt_dc_get_user_calspecs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_get_user_calspecs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3071 * F_DC_GET_CALFILE_CALSPECS        */
char *xlt_dc_get_calfile_calspecs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_get_calfile_calspecs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3072 * F_DC_GET_APPEND_CALSPECS         */
char *xlt_dc_get_append_calspecs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_get_append_calspecs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3073 * F_DC_GET_LOADED_CALSPECS         */
char *xlt_dc_get_loaded_calspecs (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_get_loaded_calspecs");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3074 * F_DC_OPEN_CALFILE                */
char *xlt_dc_open_calfile (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_open_calfile");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3075 * F_DC_ADD_CAL_INVENTORY           */
char *xlt_dc_add_cal_inventory (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_add_cal_inventory");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3076 * F_DC_WRITE_CALFACTOR             */
char *xlt_dc_write_calfactor (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_write_calfactor");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3077 * F_DC_GET_CAL_AGE_DAYS            */
char *xlt_dc_get_cal_age_days (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_get_cal_age_days");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3078 * F_DC_IS_CAL_PRESENT              */
char *xlt_dc_is_cal_present (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dc_is_cal_present");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3086 * F_EXTM_ARRAY                     */
char *xlt_extm_array (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_array");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3087 * F_EXTM_READ_ARRAY                */
char *xlt_extm_read_array (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "//XLT info only - xlt_extm_read_array");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3088 * F_EXTM_READ_STRING_S             */
char *xlt_extm_read_string_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_read_string_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3089 * F_EXTM_READ_STRING_M             */
char *xlt_extm_read_string_m (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_read_string_m");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3090 * F_EXTM_READ_ARRAY_M              */
char *xlt_extm_read_array_m (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_read_array_m");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3091 * F_EXTM_LIMIT_STRUCT              */
char *xlt_extm_limit_struct (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_limit_struct");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3092 * F_EXTM_READ_LIMIT_STRUCT         */
char *xlt_extm_read_limit_struct (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_extm_read_limit_struct");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3100 * F_ADC_ENDPOINT_ANALYSIS_F        */
char *xlt_adc_endpoint_analysis_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_endpoint_analysis_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3101 * F_ADC_ENDPOINT_ANALYSIS_D        */
char *xlt_adc_endpoint_analysis_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_endpoint_analysis_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3102 * F_ADC_ENDPOINT_CHARACTER_F       */
char *xlt_adc_endpoint_characterization_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_endpoint_characterization_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3103 * F_ADC_ENDPOINT_CHARACTER_D       */
char *xlt_adc_endpoint_characterization_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_endpoint_characterization_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3104 * F_ADC_BEST_FIT_ANALYSIS_F        */
char *xlt_adc_best_fit_analysis_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_best_fit_analysis_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3105 * F_ADC_BEST_FIT_ANALYSIS_D        */
char *xlt_adc_best_fit_analysis_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_best_fit_analysis_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3106 * F_ADC_BEST_FIT_CHARACTER_F       */
char *xlt_adc_best_fit_characterization_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_best_fit_characterization_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3107 * F_ADC_BEST_FIT_CHARACTER_D       */
char *xlt_adc_best_fit_characterization_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_adc_best_fit_characterization_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3108 * F_DAC_ENDPOINT_ANALYSIS_F        */
char *xlt_dac_endpoint_analysis_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_endpoint_analysis_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3109 * F_DAC_ENDPOINT_ANALYSIS_D        */
char *xlt_dac_endpoint_analysis_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_endpoint_analysis_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3110 * F_DAC_ENDPOINT_CHARACTER_F       */
char *xlt_dac_endpoint_characterization_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_endpoint_characterization_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3111 * F_DAC_ENDPOINT_CHARACTER_D       */
char *xlt_dac_endpoint_characterization_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_endpoint_characterization_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3112 * F_DAC_BEST_FIT_ANALYSIS_F        */
char *xlt_dac_best_fit_analysis_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_best_fit_analysis_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3113 * F_DAC_BEST_FIT_ANALYSIS_D        */
char *xlt_dac_best_fit_analysis_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_best_fit_analysis_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3114 * F_DAC_BEST_FIT_CHARACTER_F       */
char *xlt_dac_best_fit_characterization_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_best_fit_characterization_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3115 * F_DAC_BEST_FIT_CHARACTER_D       */
char *xlt_dac_best_fit_characterization_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_dac_best_fit_characterization_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3116 * F_TALLY_F                        */
char *xlt_tally_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3117 * F_TALLY_D                        */
char *xlt_tally_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3118 * F_TALLY_I                        */
char *xlt_tally_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3119 * F_WEIGHT_F                       */
char *xlt_weight_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3120 * F_WEIGHT_D                       */
char *xlt_weight_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3121 * F_WEIGHT_I                       */
char *xlt_weight_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3122 * F_CUM_HIST_F                     */
char *xlt_cum_hist_f (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_f");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3123 * F_CUM_HIST_D                     */
char *xlt_cum_hist_d (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_d");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3124 * F_CUM_HIST_I                     */
char *xlt_cum_hist_i (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_i");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3125 * F_AVERAGE_EVERY_N_FF             */
char *xlt_average_every_n_ff (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_ff");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3126 * F_AVERAGE_EVERY_N_DF             */
char *xlt_average_every_n_df (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_df");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3127 * F_AVERAGE_EVERY_N_IF             */
char *xlt_average_every_n_if (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_if");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3128 * F_AVERAGE_EVERY_N_FD             */
char *xlt_average_every_n_fd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_fd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3129 * F_AVERAGE_EVERY_N_DD             */
char *xlt_average_every_n_dd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_dd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3130 * F_AVERAGE_EVERY_N_ID             */
char *xlt_average_every_n_id (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_id");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3131 * F_AVERAGE_EVERY_N_FI             */
char *xlt_average_every_n_fi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_fi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3132 * F_AVERAGE_EVERY_N_DI             */
char *xlt_average_every_n_di (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_di");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3133 * F_AVERAGE_EVERY_N_II             */
char *xlt_average_every_n_ii (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_average_every_n_ii");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3134 * F_RUNNING_AVERAGE_FF             */
char *xlt_running_average_ff (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_ff");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3135 * F_RUNNING_AVERAGE_DF             */
char *xlt_running_average_df (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_df");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3136 * F_RUNNING_AVERAGE_IF             */
char *xlt_running_average_if (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_if");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3137 * F_RUNNING_AVERAGE_FD             */
char *xlt_running_average_fd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_fd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3138 * F_RUNNING_AVERAGE_DD             */
char *xlt_running_average_dd (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_dd");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3139 * F_RUNNING_AVERAGE_ID             */
char *xlt_running_average_id (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_id");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3140 * F_RUNNING_AVERAGE_FI             */
char *xlt_running_average_fi (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_fi");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3141 * F_RUNNING_AVERAGE_DI             */
char *xlt_running_average_di (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_di");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3142 * F_RUNNING_AVERAGE_II             */
char *xlt_running_average_ii (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_running_average_ii");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3150 * F_NUMERIC_ARR_TO_WORD_ARR        */
char *xlt_numeric_arr_to_word_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_word_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3151 * F_NUMERIC_ARR_TO_SHORT_ARR       */
char *xlt_numeric_arr_to_short_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_short_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3152 * F_NUMERIC_ARR_TO_INT_ARR         */
char *xlt_numeric_arr_to_int_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_int_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3153 * F_NUMERIC_ARR_TO_LWORD_ARR       */
char *xlt_numeric_arr_to_lword_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_lword_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3154 * F_NUMERIC_ARR_TO_FLOAT_ARR       */
char *xlt_numeric_arr_to_float_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_float_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3155 * F_NUMERIC_ARR_TO_DOUBLE_ARR      */
char *xlt_numeric_arr_to_double_arr (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_numeric_arr_to_double_arr");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3160 * F_TALLY_W                        */
char *xlt_tally_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3161 * F_TALLY_LW                       */
char *xlt_tally_lw (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_lw");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3162 * F_TALLY_S                        */
char *xlt_tally_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_tally_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3163 * F_WEIGHT_W                       */
char *xlt_weight_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3164 * F_WEIGHT_LW                      */
char *xlt_weight_lw (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_lw");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3165 * F_WEIGHT_S                       */
char *xlt_weight_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_weight_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3166 * F_CUM_HIST_W                     */
char *xlt_cum_hist_w (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_w");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3167 * F_CUM_HIST_LW                    */
char *xlt_cum_hist_lw (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_lw");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3168 * F_CUM_HIST_S                     */
char *xlt_cum_hist_s (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_cum_hist_s");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3200 * F_IS_BACKGROUND                  */
char *xlt_bool_is_background (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bool_is_background");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3201 * F_IS_BACKGROUND_ENABLED          */
char *xlt_bool_is_bgc_enabled (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_bool_is_bgc_enabled");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3202 * F_WAIT_FOR_BACKGROUND            */
char *xlt_wait_for_background (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_wait_for_background");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3203 * F_ENABLE_BACKGROUND              */
char *xlt_enable_background (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_enable_background");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3204 * F_DISABLE_BACKGROUND             */
char *xlt_disable_background (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_disable_background");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/* 3205 * F_PROFILER_MARK                  */
char *xlt_profiler_marker (PROC *proc, STMT *s)
    {
    ARG_LIST *args = proc->args;
    char* bif_txt = (char *)calloc(1024, 1);
    char* bif_args = translate_bif_args(args);
    strcpy (bif_txt, "xlt_profiler_marker");
    if (bif_args)
        {
        strcat (bif_txt, bif_args);
        free (bif_args);
        }
    return (bif_txt);
    }

/*  * xlt_dig_rf_send_support                        */
char *xlt_dig_rf_send_support (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "xlt_dig_rf_send_support");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  * xlt_debug_dig_rf_send_support                        */
char *xlt_debug_dig_rf_send_support (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "xlt_debug_dig_rf_send_support");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  dig_rf_gen_header_word                         */
char *xlt_dig_rf_gen_header_word (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "xlt_dig_rf_gen_header_word");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }

/*  real2complex_f                         */
char *xlt_real2complex_f (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "real2complex_f");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  real2complex_d                         */
char *xlt_real2complex_d (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "real2complex_d");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  complex2real_f                         */
char *xlt_complex2real_f (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "complex2real_f");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  complex2real_d                         */
char *xlt_complex2real_d (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "complex2real_d");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  get_pin_name                         */
char *xlt_get_pin_name (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "get_pin_name");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  qfvi_ptc                         */
char *xlt_qfvi_ptc (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "qfvi_ptc");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  qfvi_ptc_list                         */
char *xlt_qfvi_ptc_list (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "qfvi_ptc_list");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  vs1k_ptc                         */
char *xlt_vs1k_ptc (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "vs1k_ptc");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  vs1k_ptc_list                         */
char *xlt_vs1k_ptc_list (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "vs1k_ptc_list");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  awt_pathname                         */
char *xlt_awt_pathname (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "awt_pathname");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  awt_write_wave                         */
char *xlt_awt_write_wave (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "awt_write_wave");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
/*  awt_read_wave                         */
char *xlt_awt_read_wave (PROC *proc, STMT *s)
     {
     ARG_LIST *args = proc->args;
     char* bif_txt = (char *)calloc(1024, 1);
     char* bif_args = translate_bif_args(args);
     strcpy (bif_txt, "awt_read_wave");
     if (bif_args)
         {
         strcat (bif_txt, bif_args);
         free (bif_args);
         }
     return (bif_txt);
     }
