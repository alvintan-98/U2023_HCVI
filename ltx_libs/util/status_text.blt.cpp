/* status_text.blt.cpp      
 * 
 *
 *             Copyright 1986-2025, LTX Corporation, Westwood, MA
 *
 */

#include <stdio.h>

#include "include/ltx_std.h"
#include "include/token.h"
#include "include/streq.h"

#include "include/status_text.h"

#include "include/status.h"
#include "include/tm_alarm.h"
#include "include/cmd_sts.h"
#include "include/admin_sts.h"
#include "include/ap_sts.blt.h"
#include "include/dlog_sts.h"
#include "include/dps_sts.blt.h"
#include "include/dsp_sts.h"
#include "include/ee_sts.h"
#include "include/exc_sts.h"
#include "include/glb_sts.h"
#include "include/ppc603_sts.blt.h"
#include "include/gpib_sts.h"
#include "include/laser_sts.h"
#include "include/intp_sts.h"
#include "include/io_sts.h"
#include "include/math_sts.h"
#include "include/ph_sts.h"
#include "include/pif_sts.h"
#include "include/pm_sts.h"
#include "include/pps_sts.blt.h"
#include "include/sim_sts.h"
#include "include/tc_sts.h"
#include "include/tc_sts.h"
#include "include/tm_sts.h"
#include "include/trp_sts.h"
#include "include/vp_sts.h"
#include "include/cbits_sts.blt.h"
#include "include/sms_sts.blt.h"
#include "include/sms_dist_sts.blt.h"
#include "include/sync_sts.h"
#include "include/thm_sts.h"
#include "include/cex_sts.h"
#include "include/ste_sts.h"
#include "include/aws_sts.blt.h"
#include "include/inventory_sts.h"
#include "include/directed_cal_sts.h"
#include "include/rfp_sts.blt.h"
#include "include/rfmp_sts.blt.h"
#include "include/rfmp_quad_port_sts.blt.h"
#include "include/ta_sts.h"
#include "include/mclk_sts.h"
#include "include/awav_sts.h"

/*-h- const char *dsp_status_text (status)
 *
 *      LWORD status - dsp_msg.status to return text for
 *
 *      dsp_status_text returns the text corresponding to status.
 */

const char *dsp_status_text(LWORD status)
    {
    static TEXT    str[80] = "";
    TEXT            comma[2] = ""; 
/* handle status sent with a command as a special case */

    if ((status & S_MODULE_MASK) == CMD_STS)
        { 
        strcpy (str, "[");
        strcpy (comma, "");
        if (status & QUEUE_WHILE_RUNNING_B)
            { 
            strcat (str, "q");
            strcpy (comma, ",");
            }
        if (status & FORCE_COMMAND_B)
            { 
            strcat (str, comma);
            strcat (str, "f");
            strcpy (comma, ",");
            }
        if (status & LONG_TIMEOUT_B)
            { 
            strcat (str, comma);
            strcat (str, "l");
            strcpy (comma, ",");
            } 
        strcat (str, "]");
        return (str); 
        } 

    switch (status)     /* status with a reply */
        {
        /* from include/status.h */
        case STS_OK              : return ("STS_OK"); 
        case STS_BAD_STS             : return ("STS_BAD_STS"); 
        case STS_BAD_HEAD            : return ("STS_BAD_HEAD"); 
        case STS_UNKNOWN_CMD         : return ("STS_UNKNOWN_CMD"); 
        case STS_EXCESS_DATA         : return ("STS_EXCESS_DATA"); 
        case STS_INSUFFICIENT_DATA   : return ("STS_INSUFFICIENT_DATA"); 
        case STS_BAD_REPLY           : return ("STS_BAD_REPLY"); 
        case STS_NON_DATA_CONT       : return ("STS_NON_DATA_CONT"); 
        case STS_BAD_DATA_FOUND      : return ("STS_BAD_DATA_FOUND"); 
        case STS_SOCK_EOF            : return ("STS_SOCK_EOF"); 

        /* from include/tm_alarm.h */

        /* from include/cmd_sts.h */
        case CMD_FORCE_CMD           : return ("CMD_FORCE_CMD"); 
        case CMD_QUEUE_CMD           : return ("CMD_QUEUE_CMD"); 
        case CMD_LONG_TIMEOUT        : return ("CMD_LONG_TIMEOUT"); 
        case CMD_SEND_RUNNING_TP     : return ("CMD_SEND_RUNNING_TP"); 
        case CMD_FORCE_N_Q_CMD       : return ("CMD_FORCE_N_Q_CMD"); 
        case CMD_QUEUE_W_LT          : return ("CMD_QUEUE_W_LT"); 
        case CMD_FORCE_W_LT          : return ("CMD_FORCE_W_LT"); 
        case CMD_FORCE_N_Q_W_LT      : return ("CMD_FORCE_N_Q_W_LT"); 

        /* from include/admin_sts.h */
        case ADMIN_CANT_OPEN_FILE        : return ("ADMIN_CANT_OPEN_FILE"); 
        case ADMIN_NO_SRC                : return ("ADMIN_NO_SRC"); 
        case ADMIN_NO_NODE               : return ("ADMIN_NO_NODE"); 

        /* from include/ap_sts.blt.h */
        case AP_BAD_EVENT                     : return ("AP_BAD_EVENT"); 
        case AP_BAD_NORMAL_MODE               : return ("AP_BAD_NORMAL_MODE"); 
        case AP_BAD_COMMAND                   : return ("AP_BAD_COMMAND"); 
        case AP_BAD_COOKIE                    : return ("AP_BAD_COOKIE"); 
        case AP_BAD_OPCODE_FOUND              : return ("AP_BAD_OPCODE_FOUND"); 
        case AP_BAD_HANDSHAKE                 : return ("AP_BAD_HANDSHAKE"); 
        case AP_PANIC                         : return ("AP_PANIC"); 
        case AP_BAD_BANK                      : return ("AP_BAD_BANK"); 
        case AP_PM_EVENT_FAIL                 : return ("AP_PM_EVENT_FAIL"); 
        case AP_BAD_LCL_VAR                   : return ("AP_BAD_LCL_VAR"); 
        case AP_BAD_LCL_LST                   : return ("AP_BAD_LCL_LST"); 
        case AP_BAD_STORED_STATE              : return ("AP_BAD_STORED_STATE"); 
        case AP_ALARMED_STATE                 : return ("AP_ALARMED_STATE"); 
        case AP_BAD_ADDRESS                   : return ("AP_BAD_ADDRESS"); 
        case AP_BAD_LIST2                     : return ("AP_BAD_LIST2"); 
        case AP_ILLEGAL_TIMER_READ            : return ("AP_ILLEGAL_TIMER_READ"); 
        case AP_OUT_OF_MEMORY                 : return ("AP_OUT_OF_MEMORY"); 
        case AP_BUS_ERROR                     : return ("AP_BUS_ERROR"); 
        case AP_ADR_ERROR                     : return ("AP_ADR_ERROR"); 
        case AP_NO_ACTIVE_HEAD                : return ("AP_NO_ACTIVE_HEAD"); 
        case AP_BAD_USE_STATES                : return ("AP_BAD_USE_STATES"); 
        case AP_BAD_USE_DYN_MEM               : return ("AP_BAD_USE_DYN_MEM"); 
        case AP_MATH_OVERFLOW                 : return ("AP_MATH_OVERFLOW"); 
        case AP_MATH_UNDERFLOW                : return ("AP_MATH_UNDERFLOW"); 
        case AP_LOGIC_ERR                     : return ("AP_LOGIC_ERR"); 
        case AP_FAST_FFT_NO_SINE_TABLES       : return ("AP_FAST_FFT_NO_SINE_TABLES"); 
        case AP_FFT_BAD_LENGTH                : return ("AP_FFT_BAD_LENGTH"); 
        case AP_BAD_HEAD_NUMBER               : return ("AP_BAD_HEAD_NUMBER"); 
        case AP_BAD_IU_NAME                   : return ("AP_BAD_IU_NAME"); 
        case AP_STRING_TOO_LONG               : return ("AP_STRING_TOO_LONG"); 
        case AP_BASELINE_OVERFLOW             : return ("AP_BASELINE_OVERFLOW"); 
        case AP_BAD_GB_DATA                   : return ("AP_BAD_GB_DATA"); 
        case AP_ONLY_CTRL1                    : return ("AP_ONLY_CTRL1"); 
        case AP_BAD_AVERAGE                   : return ("AP_BAD_AVERAGE"); 
        case AP_PINCARD_FAULT                 : return ("AP_PINCARD_FAULT"); 
        case AP_BAD_DPAT_LEN                  : return ("AP_BAD_DPAT_LEN"); 
        case AP_UNEXPECTED_CMD                : return ("AP_UNEXPECTED_CMD"); 
        case AP_ILL_CMD_F_MODE                : return ("AP_ILL_CMD_F_MODE"); 
        case AP_HA_ZERO_AVER                  : return ("AP_HA_ZERO_AVER"); 
        case AP_HA_ZERO_SEC_PASSES            : return ("AP_HA_ZERO_SEC_PASSES"); 
        case AP_BAD_F_ARRAY_SIZE              : return ("AP_BAD_F_ARRAY_SIZE"); 
        case AP_ILLEGAL_TIMER_PERIOD          : return ("AP_ILLEGAL_TIMER_PERIOD"); 
        case AP_ILLEGAL_ALARM_STS_CODE        : return ("AP_ILLEGAL_ALARM_STS_CODE"); 
        case AP_BAD_M_RANGE                   : return ("AP_BAD_M_RANGE"); 
        case AP_BAD_RANGE_CH                  : return ("AP_BAD_RANGE_CH"); 
        case AP_BAD_F_RANGE                   : return ("AP_BAD_F_RANGE"); 
        case AP_VALUE_OVERRANGE               : return ("AP_VALUE_OVERRANGE"); 
        case AP_BAD_CLAMP                     : return ("AP_BAD_CLAMP"); 
        case AP_BAD_RAIL_VHI                  : return ("AP_BAD_RAIL_VHI"); 
        case AP_BAD_RAIL_VLO                  : return ("AP_BAD_RAIL_VLO"); 
        case AP_BAD_LIMITS                    : return ("AP_BAD_LIMITS"); 
        case AP_BAD_MTX_RLY                   : return ("AP_BAD_MTX_RLY"); 
        case AP_BAD_SNS_RLY                   : return ("AP_BAD_SNS_RLY"); 
        case AP_BAD_GRD_RLY                   : return ("AP_BAD_GRD_RLY"); 
        case AP_NESTED_EVENTS                 : return ("AP_NESTED_EVENTS"); 
        case AP_INTR_HANDLER_NOT_INIT         : return ("AP_INTR_HANDLER_NOT_INIT"); 
        case AP_WATCHDOG_TIMEOUT              : return ("AP_WATCHDOG_TIMEOUT"); 
        case AP_MANY_USE_STATES               : return ("AP_MANY_USE_STATES"); 
        case AP_LARGE_USE_MEM                 : return ("AP_LARGE_USE_MEM"); 
        case AP_BAD_MEASURE                   : return ("AP_BAD_MEASURE"); 
        case AP_DUP_CHAN_ID                   : return ("AP_DUP_CHAN_ID"); 
        case AP_BAD_COMPARE                   : return ("AP_BAD_COMPARE"); 
        case AP_CBIT_ALARM                    : return ("AP_CBIT_ALARM"); 
        case AP_HA_RANGE                      : return ("AP_HA_RANGE"); 

        /* from include/dlog_sts.h */
        case DLOG_ERROR              : return ("DLOG_ERROR"); 
        case DLOG_ALREADY_EXISTS     : return ("DLOG_ALREADY_EXISTS"); 
        case DLOG_BOF_ERROR          : return ("DLOG_BOF_ERROR"); 
        case DLOG_DIR_NOT_FOUND      : return ("DLOG_DIR_NOT_FOUND"); 
        case DLOG_END_OF_FILE        : return ("DLOG_END_OF_FILE"); 
        case DLOG_INVALID_PATHNAME   : return ("DLOG_INVALID_PATHNAME"); 
        case DLOG_NAME_NOT_FOUND     : return ("DLOG_NAME_NOT_FOUND"); 
        case DLOG_NEVER_CLOSED       : return ("DLOG_NEVER_CLOSED"); 
        case DLOG_NO_MORE_STREAMS    : return ("DLOG_NO_MORE_STREAMS"); 
        case DLOG_NO_RIGHTS          : return ("DLOG_NO_RIGHTS"); 
        case DLOG_NOT_OPEN           : return ("DLOG_NOT_OPEN"); 
        case DLOG_UNIMPL_FOR_PADS    : return ("DLOG_UNIMPL_FOR_PADS"); 
        case DLOG_UNIMPL_FOR_OCS     : return ("DLOG_UNIMPL_FOR_OCS"); 
        case DLOG_OCS_NOT_READY      : return ("DLOG_OCS_NOT_READY"); 
        case DLOG_INVALID_ACCESS     : return ("DLOG_INVALID_ACCESS"); 
        case DLOG_STR_TOO_LONG       : return ("DLOG_STR_TOO_LONG"); 
        case DLOG_INVALID_CHAR       : return ("DLOG_INVALID_CHAR"); 
        case DLOG_ILLEGAL_OP         : return ("DLOG_ILLEGAL_OP"); 
        case DLOG_IN_USE             : return ("DLOG_IN_USE"); 
        case DLOG_ALREADY_REPORTING  : return ("DLOG_ALREADY_REPORTING"); 
        case DLOG_NOT_REPORTING      : return ("DLOG_NOT_REPORTING"); 
        case DLOG_RPT_STUCK_ON       : return ("DLOG_RPT_STUCK_ON"); 
        case DLOG_BAD_SIGNATURE      : return ("DLOG_BAD_SIGNATURE"); 
        case DLOG_OLD_VERSION        : return ("DLOG_OLD_VERSION"); 
        case DLOG_BAD_FORMAT         : return ("DLOG_BAD_FORMAT"); 
        case DLOG_NO_DEF_PR          : return ("DLOG_NO_DEF_PR"); 
        case DLOG_BAD_DQF_DST        : return ("DLOG_BAD_DQF_DST"); 
        case DLOG_KEY_NOT_PRESENT    : return ("DLOG_KEY_NOT_PRESENT"); 
        case DLOG_NO_SUMMARY_INFO         : return ("DLOG_NO_SUMMARY_INFO"); 
        case DLOG_CANT_OPN_SUMMARY_F      : return ("DLOG_CANT_OPN_SUMMARY_F"); 
        case DLOG_ERROR_DURING_SUMMARY    : return ("DLOG_ERROR_DURING_SUMMARY"); 
        case DLOG_CANT_OPN_SUMMARY_EACCES_F   : return ("DLOG_CANT_OPN_SUMMARY_EACCES_F"); 
        case DLOG_CANT_OPN_SUMMARY_ENOENT_F   : return ("DLOG_CANT_OPN_SUMMARY_ENOENT_F"); 
        case DLOG_CMD_OBSOLETE            : return ("DLOG_CMD_OBSOLETE"); 
        case DLOG_MULTIPLE_HEADS          : return ("DLOG_MULTIPLE_HEADS"); 
        case DLOG_ERROR_DURING_CLOSE      : return ("DLOG_ERROR_DURING_CLOSE"); 
        case DLOG_ERROR_DURING_READ       : return ("DLOG_ERROR_DURING_READ"); 
        case DLOG_ERROR_DURING_WRITE      : return ("DLOG_ERROR_DURING_WRITE"); 
        case DLOG_NO_DATA_IN_FILE         : return ("DLOG_NO_DATA_IN_FILE"); 
        case DLOG_FILT_NUMERIC            : return ("DLOG_FILT_NUMERIC"); 
        case DLOG_FILT_NUMERIC_OR_PAT     : return ("DLOG_FILT_NUMERIC_OR_PAT"); 
        case DLOG_FILT_PAT_ERR            : return ("DLOG_FILT_PAT_ERR"); 
        case DLOG_SIGN_ERR                : return ("DLOG_SIGN_ERR"); 
        case DLOG_RANGE_SEQ_ERR           : return ("DLOG_RANGE_SEQ_ERR"); 
        case DLOG_RANGE_IN_ERR            : return ("DLOG_RANGE_IN_ERR"); 
        case DLOG_DOT_ERR                 : return ("DLOG_DOT_ERR"); 
        case DLOG_NON_NUMERIC_ERR         : return ("DLOG_NON_NUMERIC_ERR"); 
        case DLOG_DUP_MBX_ERR             : return ("DLOG_DUP_MBX_ERR"); 
        case DLOG_CHN_MBX_ERR             : return ("DLOG_CHN_MBX_ERR"); 
        case DLOG_BAD_MBX_ERR             : return ("DLOG_BAD_MBX_ERR"); 
        case DLOG_SETUP_MC_BEFORE_SETUP   : return ("DLOG_SETUP_MC_BEFORE_SETUP"); 
        case DLOG_SETUP_MC_NOT_BOOLEAN    : return ("DLOG_SETUP_MC_NOT_BOOLEAN"); 
        case DLOG_SETUP_MC_NOT_SET        : return ("DLOG_SETUP_MC_NOT_SET"); 
        case DLOG_CHAN_NUM_MSMTCH         : return ("DLOG_CHAN_NUM_MSMTCH"); 
        case DLOG_MULT_DEF_CHAN           : return ("DLOG_MULT_DEF_CHAN"); 
        case DLOG_OUT_OF_MEMORY           : return ("DLOG_OUT_OF_MEMORY"); 
        case DLOG_MAP_DOES_NOT_EXIST      : return ("DLOG_MAP_DOES_NOT_EXIST"); 
        case DLOG_CHANNEL_OUT_OF_RNG      : return ("DLOG_CHANNEL_OUT_OF_RNG"); 
        case DLOG_SITE_OUT_OF_RNG         : return ("DLOG_SITE_OUT_OF_RNG"); 
        case DLOG_NO_CHAN_MAP_DEFINED     : return ("DLOG_NO_CHAN_MAP_DEFINED"); 
        case DLOG_CHAN_NOT_IN_SITE1       : return ("DLOG_CHAN_NOT_IN_SITE1"); 
        case DLOG_PIN_NAME_TOO_LONG       : return ("DLOG_PIN_NAME_TOO_LONG"); 
        case DLOG_CHANNEL_NOT_IN_MAP      : return ("DLOG_CHANNEL_NOT_IN_MAP"); 
        case DLOG_NO_SETUP_MC             : return ("DLOG_NO_SETUP_MC"); 
        case DLOG_BAD_PIN_NAME            : return ("DLOG_BAD_PIN_NAME"); 

        /* from include/dps_sts.blt.h */
        case DPS_BAD_EVENT                    : return ("DPS_BAD_EVENT"); 
        case DPS_BAD_NORMAL_MODE              : return ("DPS_BAD_NORMAL_MODE"); 
        case DPS_BAD_COMMAND                  : return ("DPS_BAD_COMMAND"); 
        case DPS_BAD_COOKIE                   : return ("DPS_BAD_COOKIE"); 
        case DPS_BAD_OPCODE_FOUND             : return ("DPS_BAD_OPCODE_FOUND"); 
        case DPS_BAD_HANDSHAKE                : return ("DPS_BAD_HANDSHAKE"); 
        case DPS_PANIC                        : return ("DPS_PANIC"); 
        case DPS_BAD_BANK                     : return ("DPS_BAD_BANK"); 
        case DPS_PM_EVENT_FAIL                : return ("DPS_PM_EVENT_FAIL"); 
        case DPS_BAD_LCL_VAR                  : return ("DPS_BAD_LCL_VAR"); 
        case DPS_BAD_LCL_LST                  : return ("DPS_BAD_LCL_LST"); 
        case DPS_BAD_STORED_STATE             : return ("DPS_BAD_STORED_STATE"); 
        case DPS_ALARMED_STATE                : return ("DPS_ALARMED_STATE"); 
        case DPS_BAD_ADDRESS                  : return ("DPS_BAD_ADDRESS"); 
        case DPS_BAD_LIST2                    : return ("DPS_BAD_LIST2"); 
        case DPS_ILLEGAL_TIMER_READ           : return ("DPS_ILLEGAL_TIMER_READ"); 
        case DPS_OUT_OF_MEMORY                : return ("DPS_OUT_OF_MEMORY"); 
        case DPS_BUS_ERROR                    : return ("DPS_BUS_ERROR"); 
        case DPS_ADR_ERROR                    : return ("DPS_ADR_ERROR"); 
        case DPS_NO_ACTIVE_HEAD               : return ("DPS_NO_ACTIVE_HEAD"); 
        case DPS_BAD_USE_STATES               : return ("DPS_BAD_USE_STATES"); 
        case DPS_BAD_USE_DYN_MEM              : return ("DPS_BAD_USE_DYN_MEM"); 
        case DPS_MATH_OVERFLOW                : return ("DPS_MATH_OVERFLOW"); 
        case DPS_MATH_UNDERFLOW               : return ("DPS_MATH_UNDERFLOW"); 
        case DPS_LOGIC_ERR                    : return ("DPS_LOGIC_ERR"); 
        case DPS_FAST_FFT_NO_SINE_TABLES      : return ("DPS_FAST_FFT_NO_SINE_TABLES"); 
        case DPS_FFT_BAD_LENGTH               : return ("DPS_FFT_BAD_LENGTH"); 
        case DPS_BAD_HEAD_NUMBER              : return ("DPS_BAD_HEAD_NUMBER"); 
        case DPS_BAD_IU_NAME                  : return ("DPS_BAD_IU_NAME"); 
        case DPS_STRING_TOO_LONG              : return ("DPS_STRING_TOO_LONG"); 
        case DPS_BASELINE_OVERFLOW            : return ("DPS_BASELINE_OVERFLOW"); 
        case DPS_ONLY_CTRL1                   : return ("DPS_ONLY_CTRL1"); 
        case DPS_DC100_BAD_CHAN               : return ("DPS_DC100_BAD_CHAN"); 
        case DPS_BAD_AVERAGE                  : return ("DPS_BAD_AVERAGE"); 
        case DPS_ILL_CMD_F_MODE               : return ("DPS_ILL_CMD_F_MODE"); 
        case DPS_BAD_F_ARRAY_SIZE             : return ("DPS_BAD_F_ARRAY_SIZE"); 
        case DPS_ILLEGAL_TIMER_PERIOD         : return ("DPS_ILLEGAL_TIMER_PERIOD"); 
        case DPS_ILLEGAL_ALARM_STS_CODE       : return ("DPS_ILLEGAL_ALARM_STS_CODE"); 
        case DPS_BAD_M_RANGE                  : return ("DPS_BAD_M_RANGE"); 
        case DPS_BAD_RANGE_CH                 : return ("DPS_BAD_RANGE_CH"); 
        case DPS_BAD_F_RANGE                  : return ("DPS_BAD_F_RANGE"); 
        case DPS_VALUE_OVERRANGE              : return ("DPS_VALUE_OVERRANGE"); 
        case DPS_BAD_CLAMP                    : return ("DPS_BAD_CLAMP"); 
        case DPS_BAD_RAIL_VHI                 : return ("DPS_BAD_RAIL_VHI"); 
        case DPS_BAD_RAIL_VLO                 : return ("DPS_BAD_RAIL_VLO"); 
        case DPS_BAD_LIMITS                   : return ("DPS_BAD_LIMITS"); 
        case DPS_BAD_GAIN                     : return ("DPS_BAD_GAIN"); 
        case DPS_DC100_BAD_CAL_RANGE          : return ("DPS_DC100_BAD_CAL_RANGE"); 
        case DPS_DC100_BAD_CAL_VAL            : return ("DPS_DC100_BAD_CAL_VAL"); 
        case DPS_DC100_BAD_CMRR_VAL           : return ("DPS_DC100_BAD_CMRR_VAL"); 
        case DPS_DC100_MAX_DEV_OB             : return ("DPS_DC100_MAX_DEV_OB"); 
        case DPS_NESTED_EVENTS                : return ("DPS_NESTED_EVENTS"); 
        case DPS_INTR_HANDLER_NOT_INIT        : return ("DPS_INTR_HANDLER_NOT_INIT"); 
        case DPS_WATCHDOG_TIMEOUT             : return ("DPS_WATCHDOG_TIMEOUT"); 
        case DPS_MANY_USE_STATES              : return ("DPS_MANY_USE_STATES"); 
        case DPS_LARGE_USE_MEM                : return ("DPS_LARGE_USE_MEM"); 
        case DPS_BAD_MEASURE                  : return ("DPS_BAD_MEASURE"); 
        case DPS_DUP_CHAN_ID                  : return ("DPS_DUP_CHAN_ID"); 
        case DPS_BAD_COMPARE                  : return ("DPS_BAD_COMPARE"); 
        case DPS_CBIT_ALARM                   : return ("DPS_CBIT_ALARM"); 
        case DPS_DC100_NO_NULL                : return ("DPS_DC100_NO_NULL"); 
        case DPS_DC100_BAD_NULL               : return ("DPS_DC100_BAD_NULL"); 

        /* from include/dsp_sts.h */
        case DSP_OBJECT_DOWN         : return ("DSP_OBJECT_DOWN"); 
        case DSP_BAD_OBJECT          : return ("DSP_BAD_OBJECT"); 
        case DSP_BAD_OBJECT_ID       : return ("DSP_BAD_OBJECT_ID"); 
        case DSP_PGM_NOT_FOUND       : return ("DSP_PGM_NOT_FOUND"); 
        case DSP_NO_STDIN            : return ("DSP_NO_STDIN"); 
        case DSP_PGM_INV_BUSY        : return ("DSP_PGM_INV_BUSY"); 

        /* from include/ee_sts.h */
        case EE_BAD_CRATE_NUM                : return ("EE_BAD_CRATE_NUM"); 
        case EE_CRATE_NOT_PRESENT            : return ("EE_CRATE_NOT_PRESENT"); 
        case EE_BAD_SLOT_NUM                 : return ("EE_BAD_SLOT_NUM"); 
        case EE_BAD_EEPROM_ADDR              : return ("EE_BAD_EEPROM_ADDR"); 
        case EE_BOARD_NOT_PRESENT            : return ("EE_BOARD_NOT_PRESENT"); 
        case EE_MAX_STORE_CT                 : return ("EE_MAX_STORE_CT"); 
        case EE_WRITE_FAILED                 : return ("EE_WRITE_FAILED"); 
        case EE_BAD_TH_CALL                  : return ("EE_BAD_TH_CALL"); 
        case EE_UNKNOWN_CRATE                : return ("EE_UNKNOWN_CRATE"); 
        case EE_UNKNOWN_SLOT                 : return ("EE_UNKNOWN_SLOT"); 
        case EE_LENGTH_NON_POSITIVE        : return ("EE_LENGTH_NON_POSITIVE"); 
        case EE_START_ADDRESS_NEGATIVE       : return ("EE_START_ADDRESS_NEGATIVE"); 
        case EE_OPTION_NEITHER_1_NOR_2       : return ("EE_OPTION_NEITHER_1_NOR_2"); 
        case EE_COMPANY_NAME_GREATER_THAN_8   : return ("EE_COMPANY_NAME_GREATER_THAN_8"); 
        case EE_PART_NUMBER_GREATER_THAN_8   : return ("EE_PART_NUMBER_GREATER_THAN_8"); 
        case EE_BOARD_VERSION_GREATER_THAN_2   : return ("EE_BOARD_VERSION_GREATER_THAN_2"); 
        case EE_BOARD_REVISION_GREATER_THAN_2   : return ("EE_BOARD_REVISION_GREATER_THAN_2"); 
        case EE_SERIAL_NUMBER_GREATER_THAN_8   : return ("EE_SERIAL_NUMBER_GREATER_THAN_8"); 
        case EE_TIME_STAMP_GREATER_THAN_18   : return ("EE_TIME_STAMP_GREATER_THAN_18"); 
        case EE_SERIAL_ALPHA_GREATER_THAN_2   : return ("EE_SERIAL_ALPHA_GREATER_THAN_2"); 
        case EE_LENGTH_GREATER_THAN_ARRAY_LENGTH     : return ("EE_LENGTH_GREATER_THAN_ARRAY_LENGTH"); 
        case EE_START_ADDRESS_INVALID       : return ("EE_START_ADDRESS_INVALID"); 
        case EE_CANNOT_WRITE_TO_AUX_EEPROM       : return ("EE_CANNOT_WRITE_TO_AUX_EEPROM"); 

        /* from include/exc_sts.h */
        case EXC_ILL_TM_INT          : return ("EXC_ILL_TM_INT"); 
        case EXC_TM_NMI              : return ("EXC_TM_NMI"); 
        case EXC_ILL_VME_INT         : return ("EXC_ILL_VME_INT"); 
        case EXC_ILL_INT             : return ("EXC_ILL_INT"); 
        case EXC_DMA_ERROR           : return ("EXC_DMA_ERROR"); 
        case EXC_DMA_TIMEOUT         : return ("EXC_DMA_TIMEOUT"); 
        case EXC_EBUS_CABLE_INT      : return ("EXC_EBUS_CABLE_INT"); 
        case EXC_EBUS_TIMEOUT        : return ("EXC_EBUS_TIMEOUT"); 
        case EXC_LBIF_GPIB_INT       : return ("EXC_LBIF_GPIB_INT"); 
        case EXC_BUS_ARB_ERR         : return ("EXC_BUS_ARB_ERR"); 
        case EXC_LASER_TRIM_TERM     : return ("EXC_LASER_TRIM_TERM"); 
        case EXC_LASER_STOP          : return ("EXC_LASER_STOP"); 
        case EXC_LASER_UNDEF_EVENT   : return ("EXC_LASER_UNDEF_EVENT"); 
        case EXC_LASER_BUFF_LOCKED   : return ("EXC_LASER_BUFF_LOCKED"); 

        /* from include/glb_sts.h */
        case GLB_BAD_OPCODE      : return ("GLB_BAD_OPCODE"); 
        case GLB_BAD_TM_LIST     : return ("GLB_BAD_TM_LIST"); 
        case GLB_NO_TM_LIST      : return ("GLB_NO_TM_LIST"); 
        case GLB_BAD_APK_SIZE    : return ("GLB_BAD_APK_SIZE"); 

        /* from include/ppc603_sts.blt.h */
        case PPC603_BAD_EVENT                 : return ("PPC603_BAD_EVENT"); 
        case PPC603_BAD_NORMAL_MODE           : return ("PPC603_BAD_NORMAL_MODE"); 
        case PPC603_BAD_COMMAND               : return ("PPC603_BAD_COMMAND"); 
        case PPC603_BAD_COOKIE                : return ("PPC603_BAD_COOKIE"); 
        case PPC603_BAD_OPCODE_FOUND          : return ("PPC603_BAD_OPCODE_FOUND"); 
        case PPC603_BAD_HANDSHAKE             : return ("PPC603_BAD_HANDSHAKE"); 
        case PPC603_PANIC                     : return ("PPC603_PANIC"); 
        case PPC603_BAD_BANK                  : return ("PPC603_BAD_BANK"); 
        case PPC603_PM_EVENT_FAIL             : return ("PPC603_PM_EVENT_FAIL"); 
        case PPC603_BAD_LCL_VAR               : return ("PPC603_BAD_LCL_VAR"); 
        case PPC603_BAD_LCL_LST               : return ("PPC603_BAD_LCL_LST"); 
        case PPC603_BAD_STORED_STATE          : return ("PPC603_BAD_STORED_STATE"); 
        case PPC603_ALARMED_STATE             : return ("PPC603_ALARMED_STATE"); 
        case PPC603_BAD_ADDRESS               : return ("PPC603_BAD_ADDRESS"); 
        case PPC603_BAD_LIST2                 : return ("PPC603_BAD_LIST2"); 
        case PPC603_ILLEGAL_TIMER_READ        : return ("PPC603_ILLEGAL_TIMER_READ"); 
        case PPC603_OUT_OF_MEMORY             : return ("PPC603_OUT_OF_MEMORY"); 
        case PPC603_BUS_ERROR                 : return ("PPC603_BUS_ERROR"); 
        case PPC603_ADR_ERROR                 : return ("PPC603_ADR_ERROR"); 
        case PPC603_NO_ACTIVE_HEAD            : return ("PPC603_NO_ACTIVE_HEAD"); 
        case PPC603_BAD_USE_STATES            : return ("PPC603_BAD_USE_STATES"); 
        case PPC603_BAD_USE_DYN_MEM           : return ("PPC603_BAD_USE_DYN_MEM"); 
        case PPC603_MATH_OVERFLOW             : return ("PPC603_MATH_OVERFLOW"); 
        case PPC603_MATH_UNDERFLOW            : return ("PPC603_MATH_UNDERFLOW"); 
        case PPC603_LOGIC_ERR                 : return ("PPC603_LOGIC_ERR"); 
        case PPC603_FAST_FFT_NO_SINE_TABLES   : return ("PPC603_FAST_FFT_NO_SINE_TABLES"); 
        case PPC603_FFT_BAD_LENGTH            : return ("PPC603_FFT_BAD_LENGTH"); 
        case PPC603_BAD_HEAD_NUMBER           : return ("PPC603_BAD_HEAD_NUMBER"); 
        case PPC603_BAD_IU_NAME               : return ("PPC603_BAD_IU_NAME"); 
        case PPC603_STRING_TOO_LONG           : return ("PPC603_STRING_TOO_LONG"); 
        case PPC603_BASELINE_OVERFLOW         : return ("PPC603_BASELINE_OVERFLOW"); 
        case PPC603_BAD_GB_DATA               : return ("PPC603_BAD_GB_DATA"); 
        case PPC603_BAD_LCL_VAR_MAX           : return ("PPC603_BAD_LCL_VAR_MAX"); 
        case PPC603_INVALID_LCL_VAR           : return ("PPC603_INVALID_LCL_VAR"); 
        case PPC603_BAD_CAL_FACTOR_OFFSET     : return ("PPC603_BAD_CAL_FACTOR_OFFSET"); 
        case PPC603_MATH_BAD_FP_OPER          : return ("PPC603_MATH_BAD_FP_OPER"); 
        case PPC603_MATH_DIV_BY_ZERO          : return ("PPC603_MATH_DIV_BY_ZERO"); 
        case PPC603_MATH_BAD_LOG_RNG          : return ("PPC603_MATH_BAD_LOG_RNG"); 
        case PPC603_LCL_VAR_DEPTH_EXCEEDED    : return ("PPC603_LCL_VAR_DEPTH_EXCEEDED"); 
        case PPC603_UNEXPECTED_ERROR          : return ("PPC603_UNEXPECTED_ERROR"); 
        case PPC603_ILLEGAL_TIMER_PERIOD      : return ("PPC603_ILLEGAL_TIMER_PERIOD"); 
        case PPC603_ILLEGAL_ALARM_STS_CODE    : return ("PPC603_ILLEGAL_ALARM_STS_CODE"); 
        case PPC603_BAD_TIMEOUT_VAL           : return ("PPC603_BAD_TIMEOUT_VAL"); 
        case PPC603_NESTED_EVENTS             : return ("PPC603_NESTED_EVENTS"); 
        case PPC603_INTR_HANDLER_NOT_INIT     : return ("PPC603_INTR_HANDLER_NOT_INIT"); 
        case PPC603_WATCHDOG_TIMEOUT          : return ("PPC603_WATCHDOG_TIMEOUT"); 
        case PPC603_MANY_USE_STATES           : return ("PPC603_MANY_USE_STATES"); 
        case PPC603_LARGE_USE_MEM             : return ("PPC603_LARGE_USE_MEM"); 
        case PPC603_MEAS_INT_ALARM            : return ("PPC603_MEAS_INT_ALARM"); 
        case PPC603_BAD_MEAS_MODE             : return ("PPC603_BAD_MEAS_MODE"); 
        case PPC603_BAD_LCL_VAR_NUM           : return ("PPC603_BAD_LCL_VAR_NUM"); 
        case PPC603_EEROM_CAL_LOAD_FAILED     : return ("PPC603_EEROM_CAL_LOAD_FAILED"); 

        /* from include/gpib_sts.h */
        case GPIB_SYS_BAD_OPCODE         : return ("GPIB_SYS_BAD_OPCODE"); 
        case GPIB_SYS_NO_DATA            : return ("GPIB_SYS_NO_DATA"); 
        case GPIB_SYS_BAD_TIMEOUT        : return ("GPIB_SYS_BAD_TIMEOUT"); 
        case GPIB_SYS_TIMEOUT            : return ("GPIB_SYS_TIMEOUT"); 

        /* from include/laser_sts.h */
        case LASER_VEL_ERROR         : return ("LASER_VEL_ERROR"); 
        case LASER_BAD_OPCODE        : return ("LASER_BAD_OPCODE"); 
        case LASER_MOV_ERROR         : return ("LASER_MOV_ERROR"); 
        case LASER_VEL_TO_LARGE      : return ("LASER_VEL_TO_LARGE"); 
        case LASER_OFFSET_ERROR      : return ("LASER_OFFSET_ERROR"); 
        case LASER_TV_ERROR          : return ("LASER_TV_ERROR"); 
        case LASER_TV_TOUT_ERROR     : return ("LASER_TV_TOUT_ERROR"); 
        case LASER_POWER_ERROR       : return ("LASER_POWER_ERROR"); 
        case LASER_PULSE_ERROR       : return ("LASER_PULSE_ERROR"); 
        case LASER_TRIM_ERROR        : return ("LASER_TRIM_ERROR"); 
        case LASER_TRIM_LM_ERROR     : return ("LASER_TRIM_LM_ERROR"); 
        case LASER_CLEAR_ERROR       : return ("LASER_CLEAR_ERROR"); 
        case LASER_HEAD_ERROR        : return ("LASER_HEAD_ERROR"); 
        case LASER_SET_ADR_ERROR     : return ("LASER_SET_ADR_ERROR"); 
        case LASER_GATE_ERROR        : return ("LASER_GATE_ERROR"); 
        case LASER_START_ERROR       : return ("LASER_START_ERROR"); 
        case LASER_STOP_ERROR        : return ("LASER_STOP_ERROR"); 
        case LASER_BUTTON_ERROR      : return ("LASER_BUTTON_ERROR"); 
        case LASER_ENB_XING_ERROR    : return ("LASER_ENB_XING_ERROR"); 
        case LASER_ANGLE_MV_ERROR    : return ("LASER_ANGLE_MV_ERROR"); 
        case LASER_WAFER_MV_ERROR    : return ("LASER_WAFER_MV_ERROR"); 
        case LASER_PRP_S_TRM_ERROR   : return ("LASER_PRP_S_TRM_ERROR"); 
        case LASER_CLR_S_TRM_ERROR   : return ("LASER_CLR_S_TRM_ERROR"); 
        case LASER_TV_MAG_ERROR      : return ("LASER_TV_MAG_ERROR"); 
        case LASER_ENERGY_ERROR      : return ("LASER_ENERGY_ERROR"); 
        case LASER_ANGLE_TRM_ERROR   : return ("LASER_ANGLE_TRM_ERROR"); 
        case LASER_TARGET_ERROR      : return ("LASER_TARGET_ERROR"); 
        case LASER_PARAM_ERROR       : return ("LASER_PARAM_ERROR"); 
        case LASER_PROBER_ERROR      : return ("LASER_PROBER_ERROR"); 
        case LASER_ALIGN_ERROR       : return ("LASER_ALIGN_ERROR"); 
        case LASER_FOCUS_ERROR       : return ("LASER_FOCUS_ERROR"); 
        case LASER_CHUCK_TMP_ERROR   : return ("LASER_CHUCK_TMP_ERROR"); 
        case LASER_WAFER_ST_ERROR    : return ("LASER_WAFER_ST_ERROR"); 
        case LASER_DIE_STRT_ERROR    : return ("LASER_DIE_STRT_ERROR"); 
        case LASER_VAL_ILL_ERROR     : return ("LASER_VAL_ILL_ERROR"); 
        case LASER_VAL_OPT_ERROR     : return ("LASER_VAL_OPT_ERROR"); 
        case LASER_UPDATE_ERROR      : return ("LASER_UPDATE_ERROR"); 
        case LASER_LX100_TYP_ERROR   : return ("LASER_LX100_TYP_ERROR"); 
        case LASER_UTILITY_ERROR     : return ("LASER_UTILITY_ERROR"); 
        case LASER_PRB_ALGN_ERROR    : return ("LASER_PRB_ALGN_ERROR"); 
        case LASER_PRB_PARAM_ERROR   : return ("LASER_PRB_PARAM_ERROR"); 
        case LASER_PRB_PLATE_ERROR   : return ("LASER_PRB_PLATE_ERROR"); 
        case LASER_Z_STAGE_ERROR     : return ("LASER_Z_STAGE_ERROR"); 

        /* from include/intp_sts.h */
        case INTP_ABORT              : return ("INTP_ABORT"); 
        case INTP_HALT               : return ("INTP_HALT"); 
        case INTP_ILLEGAL_OP         : return ("INTP_ILLEGAL_OP"); 
        case INTP_UNIMPL_OP          : return ("INTP_UNIMPL_OP"); 
        case INTP_BAD_BIF            : return ("INTP_BAD_BIF"); 
        case INTP_UNIMPL_BIF         : return ("INTP_UNIMPL_BIF"); 
        case INTP_BAD_PROC_NUM       : return ("INTP_BAD_PROC_NUM"); 
        case INTP_BAD_TM_ID          : return ("INTP_BAD_TM_ID"); 
        case INTP_BAD_APK_SIZE       : return ("INTP_BAD_APK_SIZE"); 
        case INTP_BAD_RD_TYPE        : return ("INTP_BAD_RD_TYPE"); 
        case INTP_BAD_SAP_DATA       : return ("INTP_BAD_SAP_DATA"); 
        case INTP_BAD_INDEX          : return ("INTP_BAD_INDEX"); 
        case INTP_ILL_BLOCK_XFER     : return ("INTP_ILL_BLOCK_XFER"); 
        case INTP_BAD_FOR_STEP       : return ("INTP_BAD_FOR_STEP"); 
        case INTP_BAD_ARR_SIZE       : return ("INTP_BAD_ARR_SIZE"); 
        case INTP_BAD_ARR_DIM        : return ("INTP_BAD_ARR_DIM"); 
        case INTP_BAD_SIZE           : return ("INTP_BAD_SIZE"); 
        case INTP_ABORT_IDLE         : return ("INTP_ABORT_IDLE"); 
        case INTP_UNCLOSED_STMT      : return ("INTP_UNCLOSED_STMT"); 
        case INTP_BAD_MEM_ADR        : return ("INTP_BAD_MEM_ADR"); 
        case INTP_BAD_MEM_ADDR       : return ("INTP_BAD_MEM_ADDR"); 
        case INTP_MAP_FAILED         : return ("INTP_MAP_FAILED"); 
        case INTP_UNMAP_FAILED       : return ("INTP_UNMAP_FAILED"); 
        case INTP_SUN_TC_ONLY        : return ("INTP_SUN_TC_ONLY"); 
        case INTP_INLINE_BIF         : return ("INTP_INLINE_BIF"); 
        case INTP_STACK_UNALIGNED    : return ("INTP_STACK_UNALIGNED"); 
        case INTP_BAD_LIST_INDEX     : return ("INTP_BAD_LIST_INDEX"); 
        case INTP_BAD_STRING_INDEX   : return ("INTP_BAD_STRING_INDEX"); 
        case INTP_BAD_TM_TYPE        : return ("INTP_BAD_TM_TYPE"); 
        case INTP_OBSOLETE_INSTM     : return ("INTP_OBSOLETE_INSTM"); 
        case INTP_BAD_INPUT_ARG      : return ("INTP_BAD_INPUT_ARG"); 
        case INTP_ILL_PROG_CNTR      : return ("INTP_ILL_PROG_CNTR"); 
        case INTP_SA_POWER_TOGGLED   : return ("INTP_SA_POWER_TOGGLED"); 
        case INTP_STACK_EXCEEDED     : return ("INTP_STACK_EXCEEDED"); 
        case INTP_STACK_TOO_SMALL     : return ("INTP_STACK_TOO_SMALL"); 

        /* from include/io_sts.h */
        case IO_ERROR                : return ("IO_ERROR"); 
        case IO_ALREADY_EXISTS       : return ("IO_ALREADY_EXISTS"); 
        case IO_BOF_ERROR            : return ("IO_BOF_ERROR"); 
        case IO_DIR_NOT_FOUND        : return ("IO_DIR_NOT_FOUND"); 
        case IO_END_OF_FILE          : return ("IO_END_OF_FILE"); 
        case IO_INVALID_PATHNAME     : return ("IO_INVALID_PATHNAME"); 
        case IO_NAME_NOT_FOUND       : return ("IO_NAME_NOT_FOUND"); 
        case IO_NEVER_CLOSED         : return ("IO_NEVER_CLOSED"); 
        case IO_NO_MORE_STREAMS      : return ("IO_NO_MORE_STREAMS"); 
        case IO_NO_RIGHTS            : return ("IO_NO_RIGHTS"); 
        case IO_NOT_OPEN             : return ("IO_NOT_OPEN"); 
        case IO_UNIMPL_FOR_PADS      : return ("IO_UNIMPL_FOR_PADS"); 
        case IO_UNIMPL_FOR_OCS       : return ("IO_UNIMPL_FOR_OCS"); 
        case IO_OCS_NOT_READY        : return ("IO_OCS_NOT_READY"); 
        case IO_INVALID_ACCESS       : return ("IO_INVALID_ACCESS"); 
        case IO_INVALID_IOVAR        : return ("IO_INVALID_IOVAR"); 
        case IO_STR_TOO_LONG         : return ("IO_STR_TOO_LONG"); 
        case IO_INVALID_CHAR         : return ("IO_INVALID_CHAR"); 
        case IO_NO_MORE_IOVARS       : return ("IO_NO_MORE_IOVARS"); 
        case IO_ILLEGAL_OP           : return ("IO_ILLEGAL_OP"); 
        case IO_DLOG_IN_USE          : return ("IO_DLOG_IN_USE"); 
        case IO_THSIO1_NOT_OPEN      : return ("IO_THSIO1_NOT_OPEN"); 
        case IO_THSIO1_NOT_READY     : return ("IO_THSIO1_NOT_READY"); 
        case IO_BUF_TRUNC            : return ("IO_BUF_TRUNC"); 
        case IO_INV_CLOSE_MDE        : return ("IO_INV_CLOSE_MDE"); 
        case IO_BUF_TOO_SMALL        : return ("IO_BUF_TOO_SMALL"); 
        case IO_OBJECT_IN_USE        : return ("IO_OBJECT_IN_USE"); 
        case IO_BAD_SEEK_POS         : return ("IO_BAD_SEEK_POS"); 
        case IO_OBJECT_DELETED       : return ("IO_OBJECT_DELETED"); 
        case IO_NOT_THRU_LINK        : return ("IO_NOT_THRU_LINK"); 
        case IO_NOT_MAILBOX          : return ("IO_NOT_MAILBOX"); 
        case IO_INVALID_CALL          : return ("IO_INVALID_CALL"); 
        case IO_UNIMPLEMENTED_TYPE    : return ("IO_UNIMPLEMENTED_TYPE"); 
        case IO_UNIX_EPERM            : return ("IO_UNIX_EPERM"); 
        case IO_UNIX_ENOENT           : return ("IO_UNIX_ENOENT"); 
        case IO_UNIX_ESRCH            : return ("IO_UNIX_ESRCH"); 
        case IO_UNIX_EINTR            : return ("IO_UNIX_EINTR"); 
        case IO_UNIX_EIO              : return ("IO_UNIX_EIO"); 
        case IO_UNIX_ENXIO            : return ("IO_UNIX_ENXIO"); 
        case IO_UNIX_E2BIG            : return ("IO_UNIX_E2BIG"); 
        case IO_UNIX_ENOEXEC          : return ("IO_UNIX_ENOEXEC"); 
        case IO_UNIX_EBADF            : return ("IO_UNIX_EBADF"); 
        case IO_UNIX_ECHILD           : return ("IO_UNIX_ECHILD"); 
        case IO_UNIX_EAGAIN           : return ("IO_UNIX_EAGAIN"); 
        case IO_UNIX_ENOMEM           : return ("IO_UNIX_ENOMEM"); 
        case IO_UNIX_EACCES           : return ("IO_UNIX_EACCES"); 
        case IO_UNIX_EFAULT           : return ("IO_UNIX_EFAULT"); 
        case IO_UNIX_ENOTBLK          : return ("IO_UNIX_ENOTBLK"); 
        case IO_UNIX_EBUSY            : return ("IO_UNIX_EBUSY"); 
        case IO_UNIX_EEXIST           : return ("IO_UNIX_EEXIST"); 
        case IO_UNIX_EXDEV            : return ("IO_UNIX_EXDEV"); 
        case IO_UNIX_ENODEV           : return ("IO_UNIX_ENODEV"); 
        case IO_UNIX_ENOTDIR          : return ("IO_UNIX_ENOTDIR"); 
        case IO_UNIX_EISDIR           : return ("IO_UNIX_EISDIR"); 
        case IO_UNIX_EINVAL           : return ("IO_UNIX_EINVAL"); 
        case IO_UNIX_ENFILE           : return ("IO_UNIX_ENFILE"); 
        case IO_UNIX_EMFILE           : return ("IO_UNIX_EMFILE"); 
        case IO_UNIX_ENOTTY           : return ("IO_UNIX_ENOTTY"); 
        case IO_UNIX_ETXTBSY          : return ("IO_UNIX_ETXTBSY"); 
        case IO_UNIX_EFBIG            : return ("IO_UNIX_EFBIG"); 
        case IO_UNIX_ENOSPC           : return ("IO_UNIX_ENOSPC"); 
        case IO_UNIX_ESPIPE           : return ("IO_UNIX_ESPIPE"); 
        case IO_UNIX_EROFS            : return ("IO_UNIX_EROFS"); 
        case IO_UNIX_EMLINK           : return ("IO_UNIX_EMLINK"); 
        case IO_UNIX_EPIPE            : return ("IO_UNIX_EPIPE"); 
        case IO_UNIX_UNSPECIFIED      : return ("IO_UNIX_UNSPECIFIED"); 
        case IO_CHMOD_INVALID_PERMISSIONS    : return ("IO_CHMOD_INVALID_PERMISSIONS"); 
        case IO_UNIX_ENAMETOOLONG      : return ("IO_UNIX_ENAMETOOLONG"); 
        case IO_UNIX_ELOOP             : return ("IO_UNIX_ELOOP"); 
        case IO_UNIX_EOVERFLOW         : return ("IO_UNIX_EOVERFLOW"); 

        /* from include/math_sts.h */
        case MATH_OVERFLOW           : return ("MATH_OVERFLOW"); 
        case MATH_UNDERFLOW          : return ("MATH_UNDERFLOW"); 
        case MATH_DIV_ZERO           : return ("MATH_DIV_ZERO"); 
        case MATH_BAD_INDEX          : return ("MATH_BAD_INDEX"); 
        case MATH_BAD_SQRT_RNG       : return ("MATH_BAD_SQRT_RNG"); 
        case MATH_BAD_TRIG_RNG       : return ("MATH_BAD_TRIG_RNG"); 
        case MATH_BAD_LOG_RNG        : return ("MATH_BAD_LOG_RNG"); 
        case MATH_BAD_POW_RNG        : return ("MATH_BAD_POW_RNG"); 
        case MATH_BAD_SET_RNG        : return ("MATH_BAD_SET_RNG"); 
        case MATH_BAD_FFT_LEN        : return ("MATH_BAD_FFT_LEN"); 
        case MATH_COMPAND_ERR        : return ("MATH_COMPAND_ERR"); 
        case MATH_BAD_CHAR           : return ("MATH_BAD_CHAR"); 
        case MATH_BAD_FP_OPER        : return ("MATH_BAD_FP_OPER"); 
        case MATH_BAD_VEC_LEN        : return ("MATH_BAD_VEC_LEN"); 
        case MATH_UNDEFINED_ERROR    : return ("MATH_UNDEFINED_ERROR"); 
        case MATH_FRAC_BAD_NR_BITS   : return ("MATH_FRAC_BAD_NR_BITS"); 
        case MATH_FRAC_INVALID_DATA  : return ("MATH_FRAC_INVALID_DATA"); 
        case MATH_FRAC_INTERNAL_ERR  : return ("MATH_FRAC_INTERNAL_ERR"); 
        case MATH_LIST_BAD_INDEX     : return ("MATH_LIST_BAD_INDEX"); 
        case MATH_FLIP_BIT_ILL_MSB   : return ("MATH_FLIP_BIT_ILL_MSB"); 
        case MATH_FLIP_BIT_ILL_LSB   : return ("MATH_FLIP_BIT_ILL_LSB"); 
        case MATH_FLIP_BIT_MSB_GT    : return ("MATH_FLIP_BIT_MSB_GT"); 
        case MATH_OFDM_EVM_SIZE_NE   : return ("MATH_OFDM_EVM_SIZE_NE"); 
        case MATH_OFDM_EVM_PWR_2     : return ("MATH_OFDM_EVM_PWR_2"); 
        case MATH_OFDM_EVM_CONST_TOO_SMALL   : return ("MATH_OFDM_EVM_CONST_TOO_SMALL"); 
        case MATH_OFDM_EVM_TOO_MANY_SYM      : return ("MATH_OFDM_EVM_TOO_MANY_SYM"); 
        case MATH_FFT_INTERNAL_ERROR      : return ("MATH_FFT_INTERNAL_ERROR"); 
        case MATH_HISTOGRAM_ERROR      : return ("MATH_HISTOGRAM_ERROR"); 
        case MATH_NEG_VALUE_ERROR      : return ("MATH_NEG_VALUE_ERROR"); 
        case MATH_SETTLING_TIME_CALC  : return ("MATH_SETTLING_TIME_CALC"); 
        case MATH_SETTLING_WHICH_CALC  : return ("MATH_SETTLING_WHICH_CALC"); 
        case MATH_SETTLING_SMOOTH_SZ  : return ("MATH_SETTLING_SMOOTH_SZ"); 
        case MATH_SETTLING_SAMPLE_FREQ  : return ("MATH_SETTLING_SAMPLE_FREQ"); 
        case MATH_SETTLING_SETTLED_PCT  : return ("MATH_SETTLING_SETTLED_PCT"); 
        case MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR      : return ("MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR"); 
        case MATH_ARRAY_LENGTH_ODD_ERROR      : return ("MATH_ARRAY_LENGTH_ODD_ERROR"); 
        case MATH_SETUP_SAMPLE_RATE  : return ("MATH_SETUP_SAMPLE_RATE"); 
        case MATH_SETUP_SAMPLE_FREQ  : return ("MATH_SETUP_SAMPLE_FREQ"); 

        /* from include/ph_sts.h */
        case PH_ADDRESS_ERROR          : return ("PH_ADDRESS_ERROR"); 
        case PH_SPUR_INT               : return ("PH_SPUR_INT"); 
        case PH_BUS_ERROR              : return ("PH_BUS_ERROR"); 
        case PH_BAD_OPCODE             : return ("PH_BAD_OPCODE"); 
        case PH_BAD_COMMAND            : return ("PH_BAD_COMMAND"); 
        case PH_DATA_NOT_ACCEPTED      : return ("PH_DATA_NOT_ACCEPTED"); 
        case PH_NO_OCS_INPUT           : return ("PH_NO_OCS_INPUT"); 
        case PH_UNACK_ABORT            : return ("PH_UNACK_ABORT"); 
        case PH_BAD_COOKIE             : return ("PH_BAD_COOKIE"); 
        case PH_HALT                   : return ("PH_HALT"); 
        case PH_FLT_NOT_CLEARED        : return ("PH_FLT_NOT_CLEARED"); 
        case PH_BAD_RS232_BPC          : return ("PH_BAD_RS232_BPC"); 
        case PH_BAD_RS232_STOP_BITS    : return ("PH_BAD_RS232_STOP_BITS"); 
        case PH_BAD_RS232_BAUD_RATE    : return ("PH_BAD_RS232_BAUD_RATE"); 
        case PH_FAULTY_TH_SWITCH       : return ("PH_FAULTY_TH_SWITCH"); 
        case PH_UNKNOWN_PORT_INT       : return ("PH_UNKNOWN_PORT_INT"); 
        case PH_RS232_T_TOUT           : return ("PH_RS232_T_TOUT"); 
        case PH_RS232_R_TOUT           : return ("PH_RS232_R_TOUT"); 
        case PH_ILL_PROBER_PROMPT      : return ("PH_ILL_PROBER_PROMPT"); 
        case PH_UNSUPP_PR_IF           : return ("PH_UNSUPP_PR_IF"); 
        case PH_PROBER_DEAD            : return ("PH_PROBER_DEAD"); 
        case PH_BAD_PRB_RESPONSE       : return ("PH_BAD_PRB_RESPONSE"); 
        case PH_PRB_ERROR              : return ("PH_PRB_ERROR"); 
        case PH_CONTROL_NOT_READY      : return ("PH_CONTROL_NOT_READY"); 
        case PH_GETPOS_NOT_ENABLED     : return ("PH_GETPOS_NOT_ENABLED"); 
        case PH_RS232_BAD_DPLX         : return ("PH_RS232_BAD_DPLX"); 
        case PH_RS232_SIO_IN_USE       : return ("PH_RS232_SIO_IN_USE"); 
        case PH_BAD_RS232_MODE_KEY     : return ("PH_BAD_RS232_MODE_KEY"); 
        case PH_GPIB_TIMEOUT           : return ("PH_GPIB_TIMEOUT"); 
        case PH_PROBER_DIED            : return ("PH_PROBER_DIED"); 
        case PH_STATUS_SA_POWER_OFF    : return ("PH_STATUS_SA_POWER_OFF"); 
        case PH_AUTO_MODE_NOT_ENABLED  : return ("PH_AUTO_MODE_NOT_ENABLED"); 

        /* from include/pif_sts.h */
        case PIF_PROBER_BUSY                : return ("PIF_PROBER_BUSY"); 
        case PIF_GETPOS_NOT_ENABLED         : return ("PIF_GETPOS_NOT_ENABLED"); 
        case PIF_UNKNOWN_PROTOCOL           : return ("PIF_UNKNOWN_PROTOCOL"); 
        case PIF_UNEXPECTED_PROBER_RSP      : return ("PIF_UNEXPECTED_PROBER_RSP"); 
        case PIF_ZERO_BIN_SITES_FOUND       : return ("PIF_ZERO_BIN_SITES_FOUND"); 
        case PIF_GPIB_COMM_ERROR            : return ("PIF_GPIB_COMM_ERROR"); 
        case PIF_NOT_LOADED                 : return ("PIF_NOT_LOADED"); 

        /* from include/pm_sts.h */
        case PM_TL_TOO_SMALL         : return ("PM_TL_TOO_SMALL"); 
        case PM_BAD_ARG              : return ("PM_BAD_ARG"); 
        case PM_BAD_LINE_NUM         : return ("PM_BAD_LINE_NUM"); 
        case PM_BAD_CLK_MUX          : return ("PM_BAD_CLK_MUX"); 
        case PM_BAD_GATE_NUM         : return ("PM_BAD_GATE_NUM"); 
        case PM_BAD_OPCODE           : return ("PM_BAD_OPCODE"); 
        case PM_TIME_OUT             : return ("PM_TIME_OUT"); 
        case PM_RUNNING              : return ("PM_RUNNING"); 
        case PM_BAD_EVENT_NUM        : return ("PM_BAD_EVENT_NUM"); 
        case PM_GATING_BAD           : return ("PM_GATING_BAD"); 
        case PM_SEQ_BAD_EV_NUM       : return ("PM_SEQ_BAD_EV_NUM"); 
        case PM_SEQ_ILL_CLK          : return ("PM_SEQ_ILL_CLK"); 
        case PM_SEQ_BAD_ARG          : return ("PM_SEQ_BAD_ARG"); 
        case PM_SEQ_BAD_ID           : return ("PM_SEQ_BAD_ID"); 
        case PM_SEQ_OUT_OF_MEM       : return ("PM_SEQ_OUT_OF_MEM"); 
        case PM_EVENT_INT            : return ("PM_EVENT_INT"); 
        case PM_STOP_INT             : return ("PM_STOP_INT"); 
        case PM_BAD_INT               : return ("PM_BAD_INT"); 
        case PM_ILL_DRIVE_REQ         : return ("PM_ILL_DRIVE_REQ"); 
        case PM_ILL_NESTING_CNT       : return ("PM_ILL_NESTING_CNT"); 
        case PM_ILL_LOOP_END          : return ("PM_ILL_LOOP_END"); 
        case PM_ILL_LOOP_CNT          : return ("PM_ILL_LOOP_CNT"); 
        case PM_ILL_CON_LOOP_END      : return ("PM_ILL_CON_LOOP_END"); 
        case PM_ILL_CON_LOOP          : return ("PM_ILL_CON_LOOP"); 
        case PM_CL_G_ILL_REF          : return ("PM_CL_G_ILL_REF"); 
        case PM_DDS_ILL_REF          : return ("PM_DDS_ILL_REF"); 
        case PM_PLL_ILL_REF          : return ("PM_PLL_ILL_REF"); 
        case PM_PLL_BAD_LINE_NO      : return ("PM_PLL_BAD_LINE_NO"); 
        case PM_BAD_PLL_RATIO        : return ("PM_BAD_PLL_RATIO"); 
        case PM_BAD_START_STOP_DEV   : return ("PM_BAD_START_STOP_DEV"); 
        case PM_BAD_EN_DIS_DEV       : return ("PM_BAD_EN_DIS_DEV"); 
        case PM_BAD_MEAS_DEV         : return ("PM_BAD_MEAS_DEV"); 
        case PM_CLK_GEN_BAD_TYPE     : return ("PM_CLK_GEN_BAD_TYPE"); 
        case PM_PLL_CNTR_NO_STRT     : return ("PM_PLL_CNTR_NO_STRT"); 
        case PM_BAD_DDS_FREQ_RANGE   : return ("PM_BAD_DDS_FREQ_RANGE"); 
        case PM_BAD_DDS_NO           : return ("PM_BAD_DDS_NO"); 
        case PM_CL_GEN_TIMEOUT       : return ("PM_CL_GEN_TIMEOUT"); 
        case PM_BAD_LABEL_NO         : return ("PM_BAD_LABEL_NO"); 
        case PM_BAD_LBL_JMP          : return ("PM_BAD_LBL_JMP"); 
        case PM_BAD_ABS_JMP          : return ("PM_BAD_ABS_JMP"); 
        case PM_ILL_CLK_JMP          : return ("PM_ILL_CLK_JMP"); 
        case PM_REQ_RES_MISSING      : return ("PM_REQ_RES_MISSING"); 
        case PM_REQ_RES_IN_USE       : return ("PM_REQ_RES_IN_USE"); 
        case PM_BAD_APK              : return ("PM_BAD_APK"); 
        case PM_NON_ALLOT_RES        : return ("PM_NON_ALLOT_RES"); 
        case PM_INTERNAL_ERROR       : return ("PM_INTERNAL_ERROR"); 
        case PM_BIDIR_OVERFLOW       : return ("PM_BIDIR_OVERFLOW"); 
        case PM_EXCESS_UND_JMPS      : return ("PM_EXCESS_UND_JMPS"); 
        case PM_NO_DUT_MUX           : return ("PM_NO_DUT_MUX"); 
        case PM_BAD_USE_STATES       : return ("PM_BAD_USE_STATES"); 
        case PM_INACTIVE_STATE       : return ("PM_INACTIVE_STATE"); 
        case PM_COMBO_ONLY           : return ("PM_COMBO_ONLY"); 
        case PM_DIRECT_DUT_ONLY      : return ("PM_DIRECT_DUT_ONLY"); 
        case PM_BAD_REGISTER         : return ("PM_BAD_REGISTER"); 

        /* from include/pps_sts.blt.h */
        case PPS_BAD_EVENT                    : return ("PPS_BAD_EVENT"); 
        case PPS_BAD_NORMAL_MODE              : return ("PPS_BAD_NORMAL_MODE"); 
        case PPS_BAD_COMMAND                  : return ("PPS_BAD_COMMAND"); 
        case PPS_BAD_COOKIE                   : return ("PPS_BAD_COOKIE"); 
        case PPS_BAD_OPCODE_FOUND             : return ("PPS_BAD_OPCODE_FOUND"); 
        case PPS_BAD_HANDSHAKE                : return ("PPS_BAD_HANDSHAKE"); 
        case PPS_PANIC                        : return ("PPS_PANIC"); 
        case PPS_BAD_BANK                     : return ("PPS_BAD_BANK"); 
        case PPS_PM_EVENT_FAIL                : return ("PPS_PM_EVENT_FAIL"); 
        case PPS_BAD_LCL_VAR                  : return ("PPS_BAD_LCL_VAR"); 
        case PPS_BAD_LCL_LST                  : return ("PPS_BAD_LCL_LST"); 
        case PPS_BAD_STORED_STATE             : return ("PPS_BAD_STORED_STATE"); 
        case PPS_ALARMED_STATE                : return ("PPS_ALARMED_STATE"); 
        case PPS_BAD_ADDRESS                  : return ("PPS_BAD_ADDRESS"); 
        case PPS_BAD_LIST2                    : return ("PPS_BAD_LIST2"); 
        case PPS_ILLEGAL_TIMER_READ           : return ("PPS_ILLEGAL_TIMER_READ"); 
        case PPS_OUT_OF_MEMORY                : return ("PPS_OUT_OF_MEMORY"); 
        case PPS_BUS_ERROR                    : return ("PPS_BUS_ERROR"); 
        case PPS_ADR_ERROR                    : return ("PPS_ADR_ERROR"); 
        case PPS_NO_ACTIVE_HEAD               : return ("PPS_NO_ACTIVE_HEAD"); 
        case PPS_BAD_USE_STATES               : return ("PPS_BAD_USE_STATES"); 
        case PPS_BAD_USE_DYN_MEM              : return ("PPS_BAD_USE_DYN_MEM"); 
        case PPS_MATH_OVERFLOW                : return ("PPS_MATH_OVERFLOW"); 
        case PPS_MATH_UNDERFLOW               : return ("PPS_MATH_UNDERFLOW"); 
        case PPS_LOGIC_ERR                    : return ("PPS_LOGIC_ERR"); 
        case PPS_FAST_FFT_NO_SINE_TABLES      : return ("PPS_FAST_FFT_NO_SINE_TABLES"); 
        case PPS_FFT_BAD_LENGTH               : return ("PPS_FFT_BAD_LENGTH"); 
        case PPS_BAD_HEAD_NUMBER              : return ("PPS_BAD_HEAD_NUMBER"); 
        case PPS_BAD_IU_NAME                  : return ("PPS_BAD_IU_NAME"); 
        case PPS_STRING_TOO_LONG              : return ("PPS_STRING_TOO_LONG"); 
        case PPS_BASELINE_OVERFLOW            : return ("PPS_BASELINE_OVERFLOW"); 
        case PPS_PMPC_NOT_OKAY                : return ("PPS_PMPC_NOT_OKAY"); 
        case PPS_SEQ_FI_RANGE_CHANGE          : return ("PPS_SEQ_FI_RANGE_CHANGE"); 
        case PPS_SEQ_FV_RANGE_CHANGE          : return ("PPS_SEQ_FV_RANGE_CHANGE"); 
        case PPS_SEQ_ALARMED_STATE            : return ("PPS_SEQ_ALARMED_STATE"); 
        case PPS_FORCE_MODE_NOT_SET           : return ("PPS_FORCE_MODE_NOT_SET"); 
        case PPS_SEQ_REUSED_LCL_VAR           : return ("PPS_SEQ_REUSED_LCL_VAR"); 
        case PPS_SEQ_FORCE_MODE_CHANGE        : return ("PPS_SEQ_FORCE_MODE_CHANGE"); 
        case PPS_CPS_CLAMP_PGM_ERROR          : return ("PPS_CPS_CLAMP_PGM_ERROR"); 
        case PPS_NO_AVERAGE_CHANGE_IN_CELL    : return ("PPS_NO_AVERAGE_CHANGE_IN_CELL"); 
        case PPS_NO_AVERAGE_CHANGE_IN_SEQ     : return ("PPS_NO_AVERAGE_CHANGE_IN_SEQ"); 
        case PPS_SEQ_DEF_COMMAND_CONTEXT      : return ("PPS_SEQ_DEF_COMMAND_CONTEXT"); 
        case PPS_ILLEGAL_COMMAND_CONTEXT      : return ("PPS_ILLEGAL_COMMAND_CONTEXT"); 
        case PPS_NEED_SEQ_DEF_CONTEXT         : return ("PPS_NEED_SEQ_DEF_CONTEXT"); 
        case PPS_NEED_SEQ_RUN_CONTEXT         : return ("PPS_NEED_SEQ_RUN_CONTEXT"); 
        case PPS_SEQ_RUN_COMMAND_CONTEXT      : return ("PPS_SEQ_RUN_COMMAND_CONTEXT"); 
        case PPS_SEQ_CELL_GATE_CMD_PLUS       : return ("PPS_SEQ_CELL_GATE_CMD_PLUS"); 
        case PPS_INVALID_SITE_GROUP           : return ("PPS_INVALID_SITE_GROUP"); 
        case PPS_SEQ_STATE_MISMATCH           : return ("PPS_SEQ_STATE_MISMATCH"); 
        case PPS_BAD_AVERAGE_VALUE            : return ("PPS_BAD_AVERAGE_VALUE"); 
        case PPS_INVALID_SEQUENCE             : return ("PPS_INVALID_SEQUENCE"); 
        case PPS_SEQ_INVALID_WAIT_TIME        : return ("PPS_SEQ_INVALID_WAIT_TIME"); 
        case PPS_MAX_LVAR_DEPTH_EXCEEDED      : return ("PPS_MAX_LVAR_DEPTH_EXCEEDED"); 
        case PPS_INVALID_LCL_VAR              : return ("PPS_INVALID_LCL_VAR"); 
        case PPS_INVALID_SER_PAR_COMBO        : return ("PPS_INVALID_SER_PAR_COMBO"); 
        case PPS_INVALID_REGISTER_NUMBER      : return ("PPS_INVALID_REGISTER_NUMBER"); 
        case PPS_INVALID_SITE_MAP_LIST        : return ("PPS_INVALID_SITE_MAP_LIST"); 
        case PPS_MEAS_DELAY_NOT_IN_SEQ        : return ("PPS_MEAS_DELAY_NOT_IN_SEQ"); 
        case PPS_MEAS_DELAY_TOO_LARGE         : return ("PPS_MEAS_DELAY_TOO_LARGE"); 
        case PPS_MEAS_DELAY_TOO_SMALL         : return ("PPS_MEAS_DELAY_TOO_SMALL"); 
        case PPS_MEAS_DELAY_XN_TOO_LARGE      : return ("PPS_MEAS_DELAY_XN_TOO_LARGE"); 
        case PPS_MEAS_DLY_W_AVE_TOO_SMALL     : return ("PPS_MEAS_DLY_W_AVE_TOO_SMALL"); 
        case PPS_MEAS_IN_SEQ_WO_LOCAL         : return ("PPS_MEAS_IN_SEQ_WO_LOCAL"); 
        case PPS_SEQ_NO_WAIT_BEFORE_END       : return ("PPS_SEQ_NO_WAIT_BEFORE_END"); 
        case PPS_SITE_SIZE_TOO_LARGE          : return ("PPS_SITE_SIZE_TOO_LARGE"); 
        case PPS_NO_TM_MEM_AVAILABLE          : return ("PPS_NO_TM_MEM_AVAILABLE"); 
        case PPS_PIN_MAP_EXISTS_NOT           : return ("PPS_PIN_MAP_EXISTS_NOT"); 
        case PPS_NO_PIN_MAPS_EXIST            : return ("PPS_NO_PIN_MAPS_EXIST"); 
        case PPS_SEQ_CELL_OVERRUN             : return ("PPS_SEQ_CELL_OVERRUN"); 
        case PPS_NOT_PRESENT_ONLY_CPS         : return ("PPS_NOT_PRESENT_ONLY_CPS"); 
        case PPS_HIGH_VOLTAGE_DISABLED        : return ("PPS_HIGH_VOLTAGE_DISABLED"); 
        case PPS_CPS_COMBO_NOT_ALLOWED        : return ("PPS_CPS_COMBO_NOT_ALLOWED"); 
        case PPS_INVALID_PIN_MAP_LIST         : return ("PPS_INVALID_PIN_MAP_LIST"); 
        case PPS_PIN_MAP_PIN_INVALID          : return ("PPS_PIN_MAP_PIN_INVALID"); 
        case PPS_PIN_MAP_SIZE_OUT_OF_RANGE    : return ("PPS_PIN_MAP_SIZE_OUT_OF_RANGE"); 
        case PPS_SEQ_MEM_OVERFLOW             : return ("PPS_SEQ_MEM_OVERFLOW"); 
        case PPS_INVALID_SITE_SIZE            : return ("PPS_INVALID_SITE_SIZE"); 
        case PPS_CHAN_IN_ANOTHER_GROUP        : return ("PPS_CHAN_IN_ANOTHER_GROUP"); 
        case PPS_INVALID_CHANNEL_DATA         : return ("PPS_INVALID_CHANNEL_DATA"); 
        case PPS_UNIMPLEMENTED_INSTR          : return ("PPS_UNIMPLEMENTED_INSTR"); 
        case PPS_UNSUPPORTED_IN_CPS           : return ("PPS_UNSUPPORTED_IN_CPS"); 
        case PPS_F_HA_TEMP_SHUTDOWN           : return ("PPS_F_HA_TEMP_SHUTDOWN"); 
        case PPS_F_HA_HEAD_PWR_DOWN           : return ("PPS_F_HA_HEAD_PWR_DOWN"); 
        case PPS_F_HA_INTERLOCK_OPEN          : return ("PPS_F_HA_INTERLOCK_OPEN"); 
        case PPS_F_HA_CLAMP_FAULT             : return ("PPS_F_HA_CLAMP_FAULT"); 
        case PPS_F_HA_INVALID_SCM             : return ("PPS_F_HA_INVALID_SCM"); 
        case PPS_F_PMPC_CTRL_CABLE_OPEN       : return ("PPS_F_PMPC_CTRL_CABLE_OPEN"); 
        case PPS_F_PMPC_PMPC_CABLE_OPEN       : return ("PPS_F_PMPC_PMPC_CABLE_OPEN"); 
        case PPS_F_PMPC_HA_CABLE_OPEN         : return ("PPS_F_PMPC_HA_CABLE_OPEN"); 
        case PPS_F_PMPC_UNDER_VOLTAGE_FAULT   : return ("PPS_F_PMPC_UNDER_VOLTAGE_FAULT"); 
        case PPS_F_PMPC_OVER_VOLTAGE_FAULT    : return ("PPS_F_PMPC_OVER_VOLTAGE_FAULT"); 
        case PPS_F_PMPC_TEMP_SHUTDOWN         : return ("PPS_F_PMPC_TEMP_SHUTDOWN"); 
        case PPS_F_PMPC_OVER_GLOBAL_LIMIT     : return ("PPS_F_PMPC_OVER_GLOBAL_LIMIT"); 
        case PPS_REF_AND_GATED_OFF            : return ("PPS_REF_AND_GATED_OFF"); 
        case PPS_GENERIC_FAULT                : return ("PPS_GENERIC_FAULT"); 
        case PPS_GLOBAL_LIMIT_VAL_ERROR       : return ("PPS_GLOBAL_LIMIT_VAL_ERROR"); 
        case PPS_SEQ_CELL_MEAS_CMD_PLUS       : return ("PPS_SEQ_CELL_MEAS_CMD_PLUS"); 
        case PPS_CANNOT_SET_MEAS_V_MAX        : return ("PPS_CANNOT_SET_MEAS_V_MAX"); 
        case PPS_CANNOT_SET_MEAS_I_MAX        : return ("PPS_CANNOT_SET_MEAS_I_MAX"); 
        case PPS_SEQ_WAIT_TIME_TOO_SMALL      : return ("PPS_SEQ_WAIT_TIME_TOO_SMALL"); 
        case PPS_SEQ_WAIT_TIME_TOO_LARGE      : return ("PPS_SEQ_WAIT_TIME_TOO_LARGE"); 
        case PPS_SA_POWER_OFF                 : return ("PPS_SA_POWER_OFF"); 
        case PPS_CHAN_CONN_STATE_DIFF         : return ("PPS_CHAN_CONN_STATE_DIFF"); 
        case PPS_ERROR_DECODING_RNG_BITS      : return ("PPS_ERROR_DECODING_RNG_BITS"); 
        case PPS_SEQ_CELL_EXT_WAIT_PLUS       : return ("PPS_SEQ_CELL_EXT_WAIT_PLUS"); 
        case PPS_SEQ_WAIT_EMPTY_PM_SET        : return ("PPS_SEQ_WAIT_EMPTY_PM_SET"); 
        case PPS_SEQ_START_REQUIRES_PPS       : return ("PPS_SEQ_START_REQUIRES_PPS"); 
        case PPS_HW_FAULT_CHANS_01_04         : return ("PPS_HW_FAULT_CHANS_01_04"); 
        case PPS_HW_FAULT_CHANS_05_08         : return ("PPS_HW_FAULT_CHANS_05_08"); 
        case PPS_HW_FAULT_CHANS_09_12         : return ("PPS_HW_FAULT_CHANS_09_12"); 
        case PPS_HW_FAULT_CHANS_13_16         : return ("PPS_HW_FAULT_CHANS_13_16"); 
        case PPS_HW_FAULT_CHANS_17_20         : return ("PPS_HW_FAULT_CHANS_17_20"); 
        case PPS_HW_FAULT_CHANS_21_24         : return ("PPS_HW_FAULT_CHANS_21_24"); 
        case PPS_HW_FAULT_CHANS_25_28         : return ("PPS_HW_FAULT_CHANS_25_28"); 
        case PPS_HW_FAULT_CHANS_29_32         : return ("PPS_HW_FAULT_CHANS_29_32"); 
        case PPS_RAW_MEASURE_DISABLED         : return ("PPS_RAW_MEASURE_DISABLED"); 
        case PPS_INDEXED_FOR_REQUIRES_PPS     : return ("PPS_INDEXED_FOR_REQUIRES_PPS"); 
        case PPS_GATE_ON_REQUIRED_FOR_SEQ     : return ("PPS_GATE_ON_REQUIRED_FOR_SEQ"); 
        case PPS_REQUIRES_BASELINE_3          : return ("PPS_REQUIRES_BASELINE_3"); 
        case PPS_INVALID_STEP_SIZE            : return ("PPS_INVALID_STEP_SIZE"); 
        case PPS_INVALID_RAMP_SETUP           : return ("PPS_INVALID_RAMP_SETUP"); 
        case PPS_INVALID_ECPS_CHANNEL         : return ("PPS_INVALID_ECPS_CHANNEL"); 
        case PPS_ILLEGAL_TIMER_PERIOD         : return ("PPS_ILLEGAL_TIMER_PERIOD"); 
        case PPS_ILLEGAL_ALARM_STS_CODE       : return ("PPS_ILLEGAL_ALARM_STS_CODE"); 
        case PPS_PC_EEROM_CAL_LOAD_FAILED     : return ("PPS_PC_EEROM_CAL_LOAD_FAILED"); 
        case PPS_CHAN_ICLAMP_OUT_OF_RANGE     : return ("PPS_CHAN_ICLAMP_OUT_OF_RANGE"); 
        case PPS_CHAN_VCLAMP_OUT_OF_RANGE     : return ("PPS_CHAN_VCLAMP_OUT_OF_RANGE"); 
        case PPS_CHAN_FI_MAX_OUT_OF_RANGE     : return ("PPS_CHAN_FI_MAX_OUT_OF_RANGE"); 
        case PPS_CHAN_FV_MAX_OUT_OF_RANGE     : return ("PPS_CHAN_FV_MAX_OUT_OF_RANGE"); 
        case PPS_CHAN_MI_MAX_OUT_OF_RANGE     : return ("PPS_CHAN_MI_MAX_OUT_OF_RANGE"); 
        case PPS_CHAN_MS_MAX_OUT_OF_RANGE     : return ("PPS_CHAN_MS_MAX_OUT_OF_RANGE"); 
        case PPS_CHAN_MV_MAX_OUT_OF_RANGE     : return ("PPS_CHAN_MV_MAX_OUT_OF_RANGE"); 
        case PPS_FI_OVERRANGE                 : return ("PPS_FI_OVERRANGE"); 
        case PPS_FV_OVERRANGE                 : return ("PPS_FV_OVERRANGE"); 
        case PPS_MEAS_AVE_DLY_TOO_SMALL       : return ("PPS_MEAS_AVE_DLY_TOO_SMALL"); 
        case PPS_HA_EEROM_CAL_LOAD_FAILED     : return ("PPS_HA_EEROM_CAL_LOAD_FAILED"); 
        case PPS_NESTED_EVENTS                : return ("PPS_NESTED_EVENTS"); 
        case PPS_INTR_HANDLER_NOT_INIT        : return ("PPS_INTR_HANDLER_NOT_INIT"); 
        case PPS_WATCHDOG_TIMEOUT             : return ("PPS_WATCHDOG_TIMEOUT"); 
        case PPS_MANY_USE_STATES              : return ("PPS_MANY_USE_STATES"); 
        case PPS_LARGE_USE_MEM                : return ("PPS_LARGE_USE_MEM"); 
        case PPS_HA_I_CLAMP_ALARM             : return ("PPS_HA_I_CLAMP_ALARM"); 
        case PPS_HA_V_CLAMP_ALARM             : return ("PPS_HA_V_CLAMP_ALARM"); 
        case PPS_HA_HS_OPEN_KELVIN            : return ("PPS_HA_HS_OPEN_KELVIN"); 
        case PPS_HA_LS_OPEN_KELVIN            : return ("PPS_HA_LS_OPEN_KELVIN"); 
        case PPS_HA_TEMP_SHUTDOWN             : return ("PPS_HA_TEMP_SHUTDOWN"); 
        case PPS_HA_INTERLOCK_OPEN            : return ("PPS_HA_INTERLOCK_OPEN"); 
        case PPS_HA_INVALID_SCM               : return ("PPS_HA_INVALID_SCM"); 
        case PPS_PMPC_CTRL_CABLE_OPEN         : return ("PPS_PMPC_CTRL_CABLE_OPEN"); 
        case PPS_HA_TEMP_PWR_SHUTDOWN         : return ("PPS_HA_TEMP_PWR_SHUTDOWN"); 
        case PPS_PMPC_HA_CABLE_OPEN           : return ("PPS_PMPC_HA_CABLE_OPEN"); 
        case PPS_PMPC_ID_EEPROM_RD_ERR        : return ("PPS_PMPC_ID_EEPROM_RD_ERR"); 
        case PPS_PMPC_UNDER_VOLTAGE_FAULT     : return ("PPS_PMPC_UNDER_VOLTAGE_FAULT"); 
        case PPS_PMPC_OVER_VOLTAGE_FAULT      : return ("PPS_PMPC_OVER_VOLTAGE_FAULT"); 
        case PPS_PMPC_TEMP_SHUTDOWN           : return ("PPS_PMPC_TEMP_SHUTDOWN"); 
        case PPS_PMPC_OVER_GLOBAL_LIMIT       : return ("PPS_PMPC_OVER_GLOBAL_LIMIT"); 
        case PPS_PMPC_LOW_ENERGY_FAULT        : return ("PPS_PMPC_LOW_ENERGY_FAULT"); 
        case PPS_TH_POWER_OFF                 : return ("PPS_TH_POWER_OFF"); 
        case PPS_SEQ_MEAS_OVERANGE            : return ("PPS_SEQ_MEAS_OVERANGE"); 
        case PPS_SEQ_INDEXED_LVAR_EXCEEDED    : return ("PPS_SEQ_INDEXED_LVAR_EXCEEDED"); 
        case PPS_SEQ_FIFO_FULL                : return ("PPS_SEQ_FIFO_FULL"); 
        case PPS_HA_IXT_CLAMP_ALARM           : return ("PPS_HA_IXT_CLAMP_ALARM"); 
        case PPS_PC_EEROM_CAL_BOOT_FAILED     : return ("PPS_PC_EEROM_CAL_BOOT_FAILED"); 
        case PPS_HA_EEROM_CAL_BOOT_FAILED     : return ("PPS_HA_EEROM_CAL_BOOT_FAILED"); 
        case PPS_PC_EEROM_CAL_OBS_FAILED      : return ("PPS_PC_EEROM_CAL_OBS_FAILED"); 
        case PPS_HA_EEROM_CAL_OBS_FAILED      : return ("PPS_HA_EEROM_CAL_OBS_FAILED"); 
        case PPS_HW_ALARM                     : return ("PPS_HW_ALARM"); 
        case PPS_UNSUPPORTED_FILTER           : return ("PPS_UNSUPPORTED_FILTER"); 

        /* from include/sim_sts.h */
        case SIM_BAD_COMMAND             : return ("SIM_BAD_COMMAND"); 
        case SIM_BAD_OPCODE              : return ("SIM_BAD_OPCODE"); 
        case SIM_ACCESS_VIOL             : return ("SIM_ACCESS_VIOL"); 
        case SIM_DRVR_NAME_TOO_LONG      : return ("SIM_DRVR_NAME_TOO_LONG"); 
        case SIM_BAD_DRVR_NAME           : return ("SIM_BAD_DRVR_NAME"); 
        case SIM_NO_ALARMS_YET           : return ("SIM_NO_ALARMS_YET"); 

        /* from include/tc_sts.h */
        case TC_NO_STATUS            : return ("TC_NO_STATUS"); 
        case TC_OUT_OF_MEMORY        : return ("TC_OUT_OF_MEMORY"); 
        case TC_FFP_ERROR            : return ("TC_FFP_ERROR"); 
        case TC_TP_ERROR             : return ("TC_TP_ERROR"); 
        case TC_BAD_TP_NUM           : return ("TC_BAD_TP_NUM"); 
        case TC_TP_TOO_BIG           : return ("TC_TP_TOO_BIG"); 
        case TC_NO_ACT_TP            : return ("TC_NO_ACT_TP"); 
        case TC_BAD_TM_ID            : return ("TC_BAD_TM_ID"); 
        case TC_TM_NOT_READY         : return ("TC_TM_NOT_READY"); 
        case TC_BAD_AP_NUM           : return ("TC_BAD_AP_NUM"); 
        case TC_BAD_PROC_NUM         : return ("TC_BAD_PROC_NUM"); 
        case TC_BAD_DCLASS           : return ("TC_BAD_DCLASS"); 
        case TC_BAD_LOAD_ADDR        : return ("TC_BAD_LOAD_ADDR"); 
        case TC_LOAD_TOO_BIG         : return ("TC_LOAD_TOO_BIG"); 
        case TC_AT_TRAP              : return ("TC_AT_TRAP"); 
        case TC_BAD_TRAP_LEVEL       : return ("TC_BAD_TRAP_LEVEL"); 
        case TC_MVAR_NOT_FOUND       : return ("TC_MVAR_NOT_FOUND"); 
        case TC_BAD_DATA_SIZE        : return ("TC_BAD_DATA_SIZE"); 
        case TC_BAD_DEBUG_SWITCH     : return ("TC_BAD_DEBUG_SWITCH"); 
        case TC_VP_ERROR             : return ("TC_VP_ERROR"); 
        case TC_BAD_CRATE            : return ("TC_BAD_CRATE"); 
        case TC_ACCESS_VIOLATION     : return ("TC_ACCESS_VIOLATION"); 
        case TC_TM_NOT_PRESENT       : return ("TC_TM_NOT_PRESENT"); 
        case TC_JOIN_TIMEOUT         : return ("TC_JOIN_TIMEOUT"); 
        case TC_NOT_VTI_FILE         : return ("TC_NOT_VTI_FILE"); 
        case TC_BAD_VTI_VERSION      : return ("TC_BAD_VTI_VERSION"); 
        case TC_BAD_LINE_FREQ        : return ("TC_BAD_LINE_FREQ"); 
        case TC_OLD_COMPILER_VER     : return ("TC_OLD_COMPILER_VER"); 
        case TC_BAD_HEAD_CT          : return ("TC_BAD_HEAD_CT"); 
        case TC_BAD_HEAD_NUM         : return ("TC_BAD_HEAD_NUM"); 
        case TC_STUCK_NMI            : return ("TC_STUCK_NMI"); 
        case TC_LOCAL_COLLISION      : return ("TC_LOCAL_COLLISION"); 
        case TC_SCRATCH_COLLISION    : return ("TC_SCRATCH_COLLISION"); 
        case TC_CRATE_POWERUP        : return ("TC_CRATE_POWERUP"); 
        case TC_TM_NOT_TC_BASED      : return ("TC_TM_NOT_TC_BASED"); 
        case TC_BAD_HEAD_SET         : return ("TC_BAD_HEAD_SET"); 
        case TC_NO_ACT_HEAD          : return ("TC_NO_ACT_HEAD"); 
        case TC_ANOTHER_HEAD_ACT     : return ("TC_ANOTHER_HEAD_ACT"); 
        case TC_BAD_TM_HEAD_SET      : return ("TC_BAD_TM_HEAD_SET"); 
        case TC_ANOTHER_TP_ACTIVE    : return ("TC_ANOTHER_TP_ACTIVE"); 
        case TC_TOO_MANY_TP_LOADS    : return ("TC_TOO_MANY_TP_LOADS"); 
        case TC_PH_BUSY              : return ("TC_PH_BUSY"); 
        case TC_BAD_PM_BIDIR_CLK     : return ("TC_BAD_PM_BIDIR_CLK"); 
        case TC_MISSING_RESOURCE     : return ("TC_MISSING_RESOURCE"); 
        case TC_BAD_MENU_SIZE        : return ("TC_BAD_MENU_SIZE"); 
        case TC_HEAP_CORRUPTED       : return ("TC_HEAP_CORRUPTED"); 
        case TC_BAD_MC_LIST          : return ("TC_BAD_MC_LIST"); 
        case TC_SIM_BAD_TM_REG       : return ("TC_SIM_BAD_TM_REG"); 
        case TC_TM_NO_MULTI_LOAD     : return ("TC_TM_NO_MULTI_LOAD"); 
        case TC_UNIMPLEMENTED        : return ("TC_UNIMPLEMENTED"); 
        case TC_NESTED_WAIT_ERR      : return ("TC_NESTED_WAIT_ERR"); 
        case TC_NEG_WAIT             : return ("TC_NEG_WAIT"); 
        case TC_BAD_IL               : return ("TC_BAD_IL"); 
        case TC_BAD_XTRM_SIZE        : return ("TC_BAD_XTRM_SIZE"); 
        case TC_BAD_GPIB_TM_ID       : return ("TC_BAD_GPIB_TM_ID"); 
        case TC_BAD_PM_TM_ID         : return ("TC_BAD_PM_TM_ID"); 
        case TC_BAD_SYNC_TM_ID       : return ("TC_BAD_SYNC_TM_ID"); 
        case TC_BAD_CBITS_TM_ID      : return ("TC_BAD_CBITS_TM_ID"); 
        case TC_BAD_TH_TM_ID         : return ("TC_BAD_TH_TM_ID"); 
        case TC_BAD_LASER_TM_ID      : return ("TC_BAD_LASER_TM_ID"); 
        case TC_BAD_RS232_TM_ID      : return ("TC_BAD_RS232_TM_ID"); 
        case TC_BAD_TM_TM_ID         : return ("TC_BAD_TM_TM_ID"); 
        case TC_BAD_AP_TM_ID         : return ("TC_BAD_AP_TM_ID"); 
        case TC_BAD_DPS_TM_ID        : return ("TC_BAD_DPS_TM_ID"); 
        case TC_BAD_MS_TM_ID         : return ("TC_BAD_MS_TM_ID"); 
        case TC_BAD_TMU_TM_ID        : return ("TC_BAD_TMU_TM_ID"); 
        case TC_BAD_PH_TM_ID         : return ("TC_BAD_PH_TM_ID"); 
        case TC_BAD_UTM_TM_ID        : return ("TC_BAD_UTM_TM_ID"); 
        case TC_BAD_WBS_TM_ID        : return ("TC_BAD_WBS_TM_ID"); 
        case TC_BAD_RF01_TM_ID       : return ("TC_BAD_RF01_TM_ID"); 
        case TC_BAD_RF02_TM_ID       : return ("TC_BAD_RF02_TM_ID"); 
        case TC_BAD_PVI_TM_ID        : return ("TC_BAD_PVI_TM_ID"); 
        case TC_BAD_TVIF_TM_ID       : return ("TC_BAD_TVIF_TM_ID"); 
        case TC_BAD_DP_TM_ID         : return ("TC_BAD_DP_TM_ID"); 
        case TC_BAD_TMUX_TM_ID       : return ("TC_BAD_TMUX_TM_ID"); 
        case TC_BAD_SMS_TM_ID        : return ("TC_BAD_SMS_TM_ID"); 
        case TC_BAD_SMS_DIST_TM_ID   : return ("TC_BAD_SMS_DIST_TM_ID"); 
        case TC_BAD_PPS_TM_ID        : return ("TC_BAD_PPS_TM_ID"); 
        case TC_BAD_CPS_TM_ID        : return ("TC_BAD_CPS_TM_ID"); 
        case TC_TV_TV_TOO_SMALL      : return ("TC_TV_TV_TOO_SMALL"); 
        case TC_TV_LV_TOO_SMALL      : return ("TC_TV_LV_TOO_SMALL"); 
        case TC_TV_HV_TOO_SMALL      : return ("TC_TV_HV_TOO_SMALL"); 
        case TC_TV_AV_TOO_SMALL      : return ("TC_TV_AV_TOO_SMALL"); 
        case TC_TV_FV_TOO_SMALL      : return ("TC_TV_FV_TOO_SMALL"); 
        case TC_PINMAP_SYS_ERR       : return ("TC_PINMAP_SYS_ERR"); 
        case TC_PINMAP_BOUND_ERR     : return ("TC_PINMAP_BOUND_ERR"); 
        case TC_PM_NULL_ENTRY        : return ("TC_PM_NULL_ENTRY"); 
        case TC_CM_ARR_TOO_SMALL     : return ("TC_CM_ARR_TOO_SMALL"); 
        case TC_BLF_TOO_BIG         : return ("TC_BLF_TOO_BIG"); 
        case TC_BAD_BANK_VAL         : return ("TC_BAD_BANK_VAL"); 
        case TC_UNEXPECTED_CMD       : return ("TC_UNEXPECTED_CMD"); 
        case TC_INTERNAL_ERROR       : return ("TC_INTERNAL_ERROR"); 
        case TC_BAD_SITE             : return ("TC_BAD_SITE"); 
        case TC_BAD_MOD_ID           : return ("TC_BAD_MOD_ID"); 
        case TC_GPIB_BAD_OPEN        : return ("TC_GPIB_BAD_OPEN"); 
        case TC_TV_TID_TOO_SMALL     : return ("TC_TV_TID_TOO_SMALL"); 
        case TC_INPUT_STRING_TOO_LONG    : return ("TC_INPUT_STRING_TOO_LONG"); 
        case TC_BAD_TM_NAME_SPEC      : return ("TC_BAD_TM_NAME_SPEC"); 
        case TC_BASED_TM_UNSUPPORTED   : return ("TC_BASED_TM_UNSUPPORTED"); 
        case TC_SINGLE_TM_BANK_BAD     : return ("TC_SINGLE_TM_BANK_BAD"); 
        case TC_MULTI_TM_BANK_BAD      : return ("TC_MULTI_TM_BANK_BAD"); 
        case TC_NO_BASELINE_EXISTS      : return ("TC_NO_BASELINE_EXISTS"); 
        case TC_IS_NOT_ON_PROCEDURE             : return ("TC_IS_NOT_ON_PROCEDURE"); 
        case TC_NO_ACTIVE_PROGRAM               : return ("TC_NO_ACTIVE_PROGRAM"); 
        case TC_PROCEDURE_FAILS_SETUP           : return ("TC_PROCEDURE_FAILS_SETUP"); 
        case TC_PROCEDURE_FAILS_CONTEXT_SETUP   : return ("TC_PROCEDURE_FAILS_CONTEXT_SETUP"); 
        case TC_TV_TIN_TOO_SMALL     : return ("TC_TV_TIN_TOO_SMALL"); 
        case TC_TV_TUN_TOO_SMALL     : return ("TC_TV_TUN_TOO_SMALL"); 
        case TC_TV_TCO_TOO_SMALL     : return ("TC_TV_TCO_TOO_SMALL"); 
        case TC_TV_PINLIST_EMPTY     : return ("TC_TV_PINLIST_EMPTY"); 
        case TC_SA_PWR_SWITCH_OFF    : return ("TC_SA_PWR_SWITCH_OFF"); 
        case TC_SA_PWR_OFF           : return ("TC_SA_PWR_OFF"); 
        case TC_TMD_DATA_NULL        : return ("TC_TMD_DATA_NULL"); 
        case TC_NO_SSIDS_FOR_TM      : return ("TC_NO_SSIDS_FOR_TM"); 
        case TC_NO_SSID_AVAIL        : return ("TC_NO_SSID_AVAIL"); 
        case TC_NO_SYSTEM_SSID_AVAIL   : return ("TC_NO_SYSTEM_SSID_AVAIL"); 
        case TC_BAD_RFP_TM_ID        : return ("TC_BAD_RFP_TM_ID"); 
        case TC_BAD_RFMP_TM_ID        : return ("TC_BAD_RFMP_TM_ID"); 
        case TC_BAD_RFMP_QUAD_PORT_TM_ID    : return ("TC_BAD_RFMP_QUAD_PORT_TM_ID"); 
        case TC_HTML_STATUS_TOO_BIG        : return ("TC_HTML_STATUS_TOO_BIG"); 
        case TC_BAD_MEM_ADDR               : return ("TC_BAD_MEM_ADDR"); 
        case TC_BAD_EXTM_STATUS        : return ("TC_BAD_EXTM_STATUS"); 
        case TC_BAD_EXTM_DLOPEN        : return ("TC_BAD_EXTM_DLOPEN"); 
        case TC_BAD_EXTM_DLSYM       : return ("TC_BAD_EXTM_DLSYM"); 
        case TC_BAD_EXTM_WRAPPER_INIT        : return ("TC_BAD_EXTM_WRAPPER_INIT"); 
        case TC_HTML_BAD_STATUS         : return ("TC_HTML_BAD_STATUS"); 
        case TC_EXTM_WRAPPER_ERROR          : return ("TC_EXTM_WRAPPER_ERROR"); 
        case TC_EXTM_AP_NULL               : return ("TC_EXTM_AP_NULL"); 
        case TC_TV_TID_IS_ZERO          : return ("TC_TV_TID_IS_ZERO"); 
        case TC_TV_TV_REQ_MULTISITE     : return ("TC_TV_TV_REQ_MULTISITE"); 
        case TC_TV_PINS_NO_PINS         : return ("TC_TV_PINS_NO_PINS"); 
        case TC_PINS_TOO_SMALL          : return ("TC_PINS_TOO_SMALL"); 
        case TC_NOT_IMPL_HW             : return ("TC_NOT_IMPL_HW"); 
        case TC_BAD_SSID                : return ("TC_BAD_SSID"); 
        case TC_SSID_SYSERR             : return ("TC_SSID_SYSERR"); 
        case TC_TV_TV_TOO_SMALL_LIMS    : return ("TC_TV_TV_TOO_SMALL_LIMS"); 
        case TC_TV_TV_TOO_SMALL_PINS    : return ("TC_TV_TV_TOO_SMALL_PINS"); 
        case TC_BUSY                 : return ("TC_BUSY"); 
        case TC_DOWN                 : return ("TC_DOWN"); 
        case TC_FILE_NOT_OPEN        : return ("TC_FILE_NOT_OPEN"); 
        case TC_TP_LOADED            : return ("TC_TP_LOADED"); 
        case TC_TP_NOT_LOADED        : return ("TC_TP_NOT_LOADED"); 
        case TC_SESSION_IN_USE       : return ("TC_SESSION_IN_USE"); 
        case TC_NO_SESSION           : return ("TC_NO_SESSION"); 
        case TC_INVALID_ON_DBG       : return ("TC_INVALID_ON_DBG"); 
        case TC_OBJECT_MISMATCH      : return ("TC_OBJECT_MISMATCH"); 
        case TC_HEAD_MISMATCH        : return ("TC_HEAD_MISMATCH"); 
        case TC_REBOOTED             : return ("TC_REBOOTED"); 
        case TC_TIMED_OUT            : return ("TC_TIMED_OUT"); 
        case TC_RUNNING_TP           : return ("TC_RUNNING_TP"); 
        case TC_INVALID_FOR_SIM      : return ("TC_INVALID_FOR_SIM"); 
        case TC_LOCKED               : return ("TC_LOCKED"); 
        case TC_NOT_LOCKED           : return ("TC_NOT_LOCKED"); 
        case TC_CRASHED              : return ("TC_CRASHED"); 
        case TC_DBG_ATTACHED         : return ("TC_DBG_ATTACHED"); 
        case TC_BOOTING              : return ("TC_BOOTING"); 
        case TC_PATTERN_MISSING      : return ("TC_PATTERN_MISSING"); 
        case TC_PAT_LOAD_ERROR       : return ("TC_PAT_LOAD_ERROR"); 
        case TC_BAD_LIBRARY_HANDLE         : return ("TC_BAD_LIBRARY_HANDLE"); 
        case TC_MAX_C_LIBRARIES_OPEN         : return ("TC_MAX_C_LIBRARIES_OPEN"); 
        case TC_LIBRARY_ALLREADY_OPEN         : return ("TC_LIBRARY_ALLREADY_OPEN"); 
        case TC_CANNOT_OPEN_C_LIBRARY         : return ("TC_CANNOT_OPEN_C_LIBRARY"); 
        case TC_CANNOT_FIND_SYMBOL         : return ("TC_CANNOT_FIND_SYMBOL"); 
        case TC_2         : return ("TC_2"); 
        case TC_3         : return ("TC_3"); 
        case TC_C_FUNCTION_NAME_LENGTH         : return ("TC_C_FUNCTION_NAME_LENGTH"); 
        case TC_C_FUNCTION_SYMBOL         : return ("TC_C_FUNCTION_SYMBOL"); 
        case TC_NO_OPEN_C_LIB         : return ("TC_NO_OPEN_C_LIB"); 
        case TC_BAD_LIB_HANDLE         : return ("TC_BAD_LIB_HANDLE"); 
        case TC_OBJECT_DOWN          : return ("TC_OBJECT_DOWN"); 
        case TC_NO_NICIF_SOCK        : return ("TC_NO_NICIF_SOCK"); 
        case TC_CLASS_ENTRY_TOO_SMALL        : return ("TC_CLASS_ENTRY_TOO_SMALL"); 
        case TC_POWER_FAIL         : return ("TC_POWER_FAIL"); 
        case TC_BAD_INSTANCE            : return ("TC_BAD_INSTANCE"); 
        case TC_CANNOT_READ_TM_STS     : return ("TC_CANNOT_READ_TM_STS"); 
        case TC_TV_LS_TOO_SMALL     : return ("TC_TV_LS_TOO_SMALL"); 
        case TC_TV_HS_TOO_SMALL     : return ("TC_TV_HS_TOO_SMALL"); 
        case TC_EXTM_READ_DIM_NOT_MATCH_STS    : return ("TC_EXTM_READ_DIM_NOT_MATCH_STS"); 
        case TC_EXTM_READ_DIM_SIZE_NOT_MATCH_STS    : return ("TC_EXTM_READ_DIM_SIZE_NOT_MATCH_STS"); 
        case TC_PHASE_NOISE_RETURN_WHAT    : return ("TC_PHASE_NOISE_RETURN_WHAT"); 
        case TC_TV_ILLEGAL_MODE         : return ("TC_TV_ILLEGAL_MODE"); 
        case TC_TV_HAS_NO_PINS          : return ("TC_TV_HAS_NO_PINS"); 
        case TC_TV_HAS_PINS             : return ("TC_TV_HAS_PINS"); 
        case TC_BAD_LIBRARY_FUNCTION_HANDLE         : return ("TC_BAD_LIBRARY_FUNCTION_HANDLE"); 
        case TC_BGC_SITE_MISMATCH       : return ("TC_BGC_SITE_MISMATCH"); 
        case TC_FG_SITE_MISSING         : return ("TC_FG_SITE_MISSING"); 
        case TC_UP_SAMPLE_WHICH         : return ("TC_UP_SAMPLE_WHICH"); 
        case TC_NB_ARY_SIZE         : return ("TC_NB_ARY_SIZE"); 
        case TC_NB_RATIO_ERR         : return ("TC_NB_RATIO_ERR"); 
        case TC_NB_FFT_ERR         : return ("TC_NB_FFT_ERR"); 
        case TC_DIGRF_BAD_WIDTH         : return ("TC_DIGRF_BAD_WIDTH"); 
        case TC_DIGRF_BAD_PAYLOAD       : return ("TC_DIGRF_BAD_PAYLOAD"); 
        case TC_DIGRF_BAD_PAYLOAD12     : return ("TC_DIGRF_BAD_PAYLOAD12"); 
        case TC_DIGRF_BAD_IQ_SIZE       : return ("TC_DIGRF_BAD_IQ_SIZE"); 
        case TC_DIGRF_BAD_NUM_BITS      : return ("TC_DIGRF_BAD_NUM_BITS"); 
        case TC_DIGRF_BAD_ARRAY_SIZE    : return ("TC_DIGRF_BAD_ARRAY_SIZE"); 
        case TC_DIGRF_GEN_ERROR         : return ("TC_DIGRF_GEN_ERROR"); 
        case TC_DIGRF_BAD_CHAN          : return ("TC_DIGRF_BAD_CHAN"); 
        case TC_DIGRF_BAD_PAYLOAD16     : return ("TC_DIGRF_BAD_PAYLOAD16"); 
        case TC_ILLEGAL_PACKET_SPACING   : return ("TC_ILLEGAL_PACKET_SPACING"); 
        case TC_ILLEGAL_ARRAY_SIZE      : return ("TC_ILLEGAL_ARRAY_SIZE"); 
        case TC_AWT_NOT_AT_BREAK        : return ("TC_AWT_NOT_AT_BREAK"); 
        case TC_AWT_WRONG_SIZE          : return ("TC_AWT_WRONG_SIZE"); 
        case TC_AWT_INVALID_CMD         : return ("TC_AWT_INVALID_CMD"); 
        case TC_AWT_INVALID_WRITE       : return ("TC_AWT_INVALID_WRITE"); 
        case TC_AWT_NAME_NOT_FOUND      : return ("TC_AWT_NAME_NOT_FOUND"); 

        /* from include/tc_sts.h */
        case EVX_SEND_FAIL              : return ("EVX_SEND_FAIL"); 
        case EVX_RPC_FAIL               : return ("EVX_RPC_FAIL"); 
        case EVX_STACK_CONTENT_FAIL     : return ("EVX_STACK_CONTENT_FAIL"); 
        case EVX_ALL_TRAP               : return ("EVX_ALL_TRAP"); 
        case EVX_EMPTY_EXPRESSION       : return ("EVX_EMPTY_EXPRESSION"); 
        case EVX_EXPRESSION_TOO_LONG    : return ("EVX_EXPRESSION_TOO_LONG"); 
        case EVX_GET_EXPR_FAIL          : return ("EVX_GET_EXPR_FAIL"); 
        case EVX_SET_EXPR_FAIL          : return ("EVX_SET_EXPR_FAIL"); 
        case EVX_BAD_EXPR               : return ("EVX_BAD_EXPR"); 
        case EVX_BAD_OBJECT             : return ("EVX_BAD_OBJECT"); 
        case EVX_OBJECT_FAIL            : return ("EVX_OBJECT_FAIL"); 
        case EVX_STRING_TOO_LONG        : return ("EVX_STRING_TOO_LONG"); 
        case EVX_BAD_ETIC               : return ("EVX_BAD_ETIC"); 
        case EVX_BAD_ENTRY_POINT        : return ("EVX_BAD_ENTRY_POINT"); 
        case EVX_MULT_ACT_SITES         : return ("EVX_MULT_ACT_SITES"); 
        case EVX_READ_DPRO_FAIL         : return ("EVX_READ_DPRO_FAIL"); 
        case EVX_SET_DPRO_FAIL          : return ("EVX_SET_DPRO_FAIL"); 
        case EVX_EVAL_TYPE_NOT_SINGLE   : return ("EVX_EVAL_TYPE_NOT_SINGLE"); 
        case EVX_GET_EXPR_BAD_SLICE     : return ("EVX_GET_EXPR_BAD_SLICE"); 
        case EVX_GET_EXPR_ARRAY_TOO_BIG    : return ("EVX_GET_EXPR_ARRAY_TOO_BIG"); 
        case EVX_GET_EXPR_STRING_TOO_BIG   : return ("EVX_GET_EXPR_STRING_TOO_BIG"); 
        case EVX_INVALID_CALC      : return ("EVX_INVALID_CALC"); 
        case EVX_INVALID_PG        : return ("EVX_INVALID_PG"); 
        case EVX_INVALID_MOD       : return ("EVX_INVALID_MOD"); 
        case EVX_INVALID_CAP       : return ("EVX_INVALID_CAP"); 
        case EVX_WAIT_TIMEOUT      : return ("EVX_WAIT_TIMEOUT"); 
        case EVX_BAD_EXPR_NAME          : return ("EVX_BAD_EXPR_NAME"); 
        case EVX_BAD_EXPR_TYPE          : return ("EVX_BAD_EXPR_TYPE"); 
        case EVX_INVALID_LOT_TYPE          : return ("EVX_INVALID_LOT_TYPE"); 
        case EVX_INVALID_PARTIAL_OR_FINAL     : return ("EVX_INVALID_PARTIAL_OR_FINAL"); 

        /* from include/tm_sts.h */
        case TM_DEAD                 : return ("TM_DEAD"); 
        case TM_NO_DRVR              : return ("TM_NO_DRVR"); 
        case TM_BAD_ID               : return ("TM_BAD_ID"); 
        case TM_BAD_RD_FLAGS         : return ("TM_BAD_RD_FLAGS"); 
        case TM_BAD_XFER_FLAGS       : return ("TM_BAD_XFER_FLAGS"); 
        case TM_PROM_ERROR           : return ("TM_PROM_ERROR"); 
        case TM_DATA_ERROR           : return ("TM_DATA_ERROR"); 
        case TM_ADDR_ERROR           : return ("TM_ADDR_ERROR"); 
        case TM_PM_ERROR             : return ("TM_PM_ERROR"); 
        case TM_HALTED               : return ("TM_HALTED"); 
        case TM_BAD_LOAD_HS          : return ("TM_BAD_LOAD_HS"); 
        case TM_ILLEGAL_COMMAND      : return ("TM_ILLEGAL_COMMAND"); 
        case TM_ILLEGAL_COOKIE       : return ("TM_ILLEGAL_COOKIE"); 
        case TM_BAD_HANDSHAKE        : return ("TM_BAD_HANDSHAKE"); 
        case TM_UNIMPL_EXC           : return ("TM_UNIMPL_EXC"); 
        case TM_BAD_STORED_STATE     : return ("TM_BAD_STORED_STATE"); 
        case TM_BAD_TH_STATE_ID      : return ("TM_BAD_TH_STATE_ID"); 
        case TM_BAD_SYNC_STATE_ID    : return ("TM_BAD_SYNC_STATE_ID"); 
        case TM_BAD_PM_STATE_ID      : return ("TM_BAD_PM_STATE_ID"); 
        case TM_BAD_CBITS_STATE_ID   : return ("TM_BAD_CBITS_STATE_ID"); 
        case TM_BAD_USE_STATES       : return ("TM_BAD_USE_STATES"); 
        case TM_BAD_TH_STATES        : return ("TM_BAD_TH_STATES"); 
        case TM_BAD_SYNC_STATES      : return ("TM_BAD_SYNC_STATES"); 
        case TM_BAD_PM_STATES        : return ("TM_BAD_PM_STATES"); 
        case TM_BAD_CBITS_STATES     : return ("TM_BAD_CBITS_STATES"); 
        case TM_BAD_TMUX_STATE_ID     : return ("TM_BAD_TMUX_STATE_ID"); 
        case TM_BAD_TMUX_STATES       : return ("TM_BAD_TMUX_STATES"); 
        case TM_DIMENSION_TOO_LOW       : return ("TM_DIMENSION_TOO_LOW"); 
        case TM_NOT_ENOUGH_DIMENSIONS   : return ("TM_NOT_ENOUGH_DIMENSIONS"); 
        case TM_WRONG_DATA_TYPE         : return ("TM_WRONG_DATA_TYPE"); 
        case TM_BAD_READBACK            : return ("TM_BAD_READBACK"); 
        case TM_DIMS_NOT_CONSISTENT     : return ("TM_DIMS_NOT_CONSISTENT"); 
        case TM_DIMENSION_TOO_HIGH      : return ("TM_DIMENSION_TOO_HIGH"); 
        case TM_VAR_HAS_TOO_MANY_DIMS   : return ("TM_VAR_HAS_TOO_MANY_DIMS"); 
        case TM_VAR_HAS_TOO_FEW_DIMS    : return ("TM_VAR_HAS_TOO_FEW_DIMS"); 
        case TM_VAR_HAS_MAXED_DIMS      : return ("TM_VAR_HAS_MAXED_DIMS"); 
        case TM_BAD_MCLK_STATE_ID       : return ("TM_BAD_MCLK_STATE_ID"); 
        case TM_BAD_MCLK_STATES         : return ("TM_BAD_MCLK_STATES"); 
        case TM_VAR_NEEDS_MULTI_DIMS    : return ("TM_VAR_NEEDS_MULTI_DIMS"); 
        case TM_BAD_HSS_TAG_ID          : return ("TM_BAD_HSS_TAG_ID"); 

        /* from include/trp_sts.h */
        case TRP_END_OF_PGM          : return ("TRP_END_OF_PGM"); 
        case TRP_BAD_STMT            : return ("TRP_BAD_STMT"); 
        case TRP_STEP                : return ("TRP_STEP"); 
        case TRP_BREAKPOINT          : return ("TRP_BREAKPOINT"); 
        case TRP_BAD_JMP_ADDR        : return ("TRP_BAD_JMP_ADDR"); 
        case TRP_BAD_IFF             : return ("TRP_BAD_IFF"); 
        case TRP_BAD_LEVEL           : return ("TRP_BAD_LEVEL"); 
        case TRP_END_OF_LINE         : return ("TRP_END_OF_LINE"); 
        case TRP_MTP                 : return ("TRP_MTP"); 
        case TRP_STOP                : return ("TRP_STOP"); 
        case TRP_HALT                : return ("TRP_HALT"); 
        case TRP_PHANTOM             : return ("TRP_PHANTOM"); 
        case TRP_NO_RETURN           : return ("TRP_NO_RETURN"); 

        /* from include/vp_sts.h */
        case VP_Q_OVERFLOW           : return ("VP_Q_OVERFLOW"); 
        case VP_ILL_OPCODE           : return ("VP_ILL_OPCODE"); 
        case VP_DMA_TIMEOUT          : return ("VP_DMA_TIMEOUT"); 
        case VP_UNEXP_P_INTERRUPT    : return ("VP_UNEXP_P_INTERRUPT"); 
        case VP_UNEXP_INTERRUPT      : return ("VP_UNEXP_INTERRUPT"); 
        case VP_TRAP_01_FAIL         : return ("VP_TRAP_01_FAIL"); 
        case VP_TRAP_61_FAIL         : return ("VP_TRAP_61_FAIL"); 
        case VP_TRAP_09_FAIL         : return ("VP_TRAP_09_FAIL"); 
        case VP_ILL_ARGUMENT         : return ("VP_ILL_ARGUMENT"); 
        case VP_NO_IAS_OR_UCD        : return ("VP_NO_IAS_OR_UCD"); 
        case VP_BAD_BYTE_INC         : return ("VP_BAD_BYTE_INC"); 
        case VP_BAD_ARG_COUNT        : return ("VP_BAD_ARG_COUNT"); 
        case VP_FFT_TOO_SHORT        : return ("VP_FFT_TOO_SHORT"); 
        case VP_FFT_TOO_LONG         : return ("VP_FFT_TOO_LONG"); 
        case VP_ACC1_AS_ARG_2        : return ("VP_ACC1_AS_ARG_2"); 
        case VP_ILL_VP_NUMBER        : return ("VP_ILL_VP_NUMBER"); 
        case VP_FFT_COEFF_LOAD       : return ("VP_FFT_COEFF_LOAD"); 
        case VP_SMODE                : return ("VP_SMODE"); 
        case VP_DMODE                : return ("VP_DMODE"); 
        case VP_AMODE                : return ("VP_AMODE"); 
        case VP_VOPCNT_BITS          : return ("VP_VOPCNT_BITS"); 
        case VP_MULTI_INIT           : return ("VP_MULTI_INIT"); 
        case VP_NO_INIT              : return ("VP_NO_INIT"); 
        case VP_VWAIT_TIMEOUT        : return ("VP_VWAIT_TIMEOUT"); 
        case VP_ILL_TYPE             : return ("VP_ILL_TYPE"); 
        case VP_TRAP_31_FAIL         : return ("VP_TRAP_31_FAIL"); 
        case VP_BAD_TEMPLATE         : return ("VP_BAD_TEMPLATE"); 
        case VP_ILL_NUM_VPS          : return ("VP_ILL_NUM_VPS"); 
        case VP_ILL_PRECISION        : return ("VP_ILL_PRECISION"); 
        case VP_SCRATCH_OVERFLOW     : return ("VP_SCRATCH_OVERFLOW"); 
        case VP_ILL_ACCUM_USE        : return ("VP_ILL_ACCUM_USE"); 
        case VP_UNKNOWN_STATUS       : return ("VP_UNKNOWN_STATUS"); 
        case VP_CANT_CHAIN           : return ("VP_CANT_CHAIN"); 
        case VP_CHAIN_OVERFLOW       : return ("VP_CHAIN_OVERFLOW"); 
        case VP_ILL_CHAIN_ENTRY      : return ("VP_ILL_CHAIN_ENTRY"); 
        case VP_ACCUM_OVERFLOW       : return ("VP_ACCUM_OVERFLOW"); 
        case VP_ARGUMENT_LEN         : return ("VP_ARGUMENT_LEN"); 
        case VP_XTRM_TOO_LONG        : return ("VP_XTRM_TOO_LONG"); 
        case VP_BITMAP_LEN           : return ("VP_BITMAP_LEN"); 
        case VP_DEST_TOO_SMALL       : return ("VP_DEST_TOO_SMALL"); 
        case VP_SRC_TOO_SMALL        : return ("VP_SRC_TOO_SMALL"); 
        case VP_BAD_FFT_SIZE         : return ("VP_BAD_FFT_SIZE"); 
        case VP_BAD_FILTER_LENGTH    : return ("VP_BAD_FILTER_LENGTH"); 
        case VP_LOAD_ERROR           : return ("VP_LOAD_ERROR"); 
        case VP_TC_OUT_MEM           : return ("VP_TC_OUT_MEM"); 
        case VP_STATUS_ERROR         : return ("VP_STATUS_ERROR"); 
        case VP_ILL_INCREMENT        : return ("VP_ILL_INCREMENT"); 
        case VP_V1_SAME_V3           : return ("VP_V1_SAME_V3"); 
        case VP_V1_SAME_V2           : return ("VP_V1_SAME_V2"); 
        case VP_ENVELOPE_LEN         : return ("VP_ENVELOPE_LEN"); 
        case VP_LEN_ZERO             : return ("VP_LEN_ZERO"); 
        case VP_V1_ARGUMENT_LEN      : return ("VP_V1_ARGUMENT_LEN"); 
        case VP_V2_ARGUMENT_LEN      : return ("VP_V2_ARGUMENT_LEN"); 
        case VP_V3_ARGUMENT_LEN      : return ("VP_V3_ARGUMENT_LEN"); 
        case VP_V4_ARGUMENT_LEN      : return ("VP_V4_ARGUMENT_LEN"); 
        case VP_V1_ARGUMENT_MUL      : return ("VP_V1_ARGUMENT_MUL"); 
        case VP_V2_ARGUMENT_MUL      : return ("VP_V2_ARGUMENT_MUL"); 
        case VP_V3_ARGUMENT_MUL      : return ("VP_V3_ARGUMENT_MUL"); 
        case VP_V4_ARGUMENT_MUL      : return ("VP_V4_ARGUMENT_MUL"); 
        case VP_V1_ILL_ACC_USE       : return ("VP_V1_ILL_ACC_USE"); 
        case VP_V2_ILL_ACC_USE       : return ("VP_V2_ILL_ACC_USE"); 
        case VP_V3_ILL_ACC_USE       : return ("VP_V3_ILL_ACC_USE"); 
        case VP_V4_ILL_ACC_USE       : return ("VP_V4_ILL_ACC_USE"); 
        case VP_ILL_ACC_USE          : return ("VP_ILL_ACC_USE"); 
        case VP_PICK_START_PARM      : return ("VP_PICK_START_PARM"); 
        case VP_APICK_NO_SUPPORT     : return ("VP_APICK_NO_SUPPORT"); 
        case VP_INVALID_SHIFT        : return ("VP_INVALID_SHIFT"); 
        case VP_LINE_LENGTH_PARM     : return ("VP_LINE_LENGTH_PARM"); 
        case VP_POLY_IORDER_PARM     : return ("VP_POLY_IORDER_PARM"); 
        case VP_POLY_V3SIZE_PARM     : return ("VP_POLY_V3SIZE_PARM"); 
        case VP_POLY_V1SIZE_PARM     : return ("VP_POLY_V1SIZE_PARM"); 
        case VP_LENGTH_PARM          : return ("VP_LENGTH_PARM"); 
        case VP_MAX_MIN_PARM         : return ("VP_MAX_MIN_PARM"); 
        case VP_INDEX_BOUNDS         : return ("VP_INDEX_BOUNDS"); 
        case VP_V1_INC_PARM_1        : return ("VP_V1_INC_PARM_1"); 
        case VP_V3_INC_PARM_1        : return ("VP_V3_INC_PARM_1"); 
        case VP_LENGTH_POW2          : return ("VP_LENGTH_POW2"); 
        case VP_FFT_SIZE             : return ("VP_FFT_SIZE"); 
        case VP_MEM_ALLOC_BAD        : return ("VP_MEM_ALLOC_BAD"); 
        case VP_SUNTC_DISABLE        : return ("VP_SUNTC_DISABLE"); 
        case VP_BAD_BIF              : return ("VP_BAD_BIF"); 
        case VP_NOT_PRESENT          : return ("VP_NOT_PRESENT"); 
        case VP_SKYI_2K_TOUT         : return ("VP_SKYI_2K_TOUT"); 
        case VP_SKYI_8K_TOUT         : return ("VP_SKYI_8K_TOUT"); 
        case VP_SKYII_2KSP_TOUT      : return ("VP_SKYII_2KSP_TOUT"); 
        case VP_SKYII_8KSP_TOUT      : return ("VP_SKYII_8KSP_TOUT"); 
        case VP_SKYII_2KSPDP_TOUT    : return ("VP_SKYII_2KSPDP_TOUT"); 
        case VP_SKYII_8KSPDP_TOUT    : return ("VP_SKYII_8KSPDP_TOUT"); 
        case VP_SKY3_8KSPDP_TOUT     : return ("VP_SKY3_8KSPDP_TOUT"); 
        case VP_SKY_SIM_TOUT         : return ("VP_SKY_SIM_TOUT"); 
        case VP_SKYI_2K_FAIL         : return ("VP_SKYI_2K_FAIL"); 
        case VP_SKYI_8K_FAIL         : return ("VP_SKYI_8K_FAIL"); 
        case VP_SKYII_2KSP_FAIL      : return ("VP_SKYII_2KSP_FAIL"); 
        case VP_SKYII_8KSP_FAIL      : return ("VP_SKYII_8KSP_FAIL"); 
        case VP_SKYII_2KSPDP_FAIL    : return ("VP_SKYII_2KSPDP_FAIL"); 
        case VP_SKYII_8KSPDP_FAIL    : return ("VP_SKYII_8KSPDP_FAIL"); 
        case VP_SKY3_8KSPDP_FAIL     : return ("VP_SKY3_8KSPDP_FAIL"); 
        case VP_SKY_SIM_FAIL         : return ("VP_SKY_SIM_FAIL"); 
        case VP_SKY3_NPLACE          : return ("VP_SKY3_NPLACE"); 
        case VP_SKY3_ERR_A64         : return ("VP_SKY3_ERR_A64"); 
        case VP_SKY3_ERR_NOINIT      : return ("VP_SKY3_ERR_NOINIT"); 
        case VP_SKY3_ERR_CHAINOFF    : return ("VP_SKY3_ERR_CHAINOFF"); 
        case VP_SKY3_ERR_CHAINON     : return ("VP_SKY3_ERR_CHAINON"); 
        case VP_ILL_ERR_MSG_NUMBER   : return ("VP_ILL_ERR_MSG_NUMBER"); 

        /* from include/cbits_sts.blt.h */
        case CBITS_BAD_EVENT                  : return ("CBITS_BAD_EVENT"); 
        case CBITS_BAD_NORMAL_MODE            : return ("CBITS_BAD_NORMAL_MODE"); 
        case CBITS_BAD_COMMAND                : return ("CBITS_BAD_COMMAND"); 
        case CBITS_BAD_COOKIE                 : return ("CBITS_BAD_COOKIE"); 
        case CBITS_BAD_OPCODE_FOUND           : return ("CBITS_BAD_OPCODE_FOUND"); 
        case CBITS_BAD_HANDSHAKE              : return ("CBITS_BAD_HANDSHAKE"); 
        case CBITS_PANIC                      : return ("CBITS_PANIC"); 
        case CBITS_BAD_BANK                   : return ("CBITS_BAD_BANK"); 
        case CBITS_PM_EVENT_FAIL              : return ("CBITS_PM_EVENT_FAIL"); 
        case CBITS_BAD_LCL_VAR                : return ("CBITS_BAD_LCL_VAR"); 
        case CBITS_BAD_LCL_LST                : return ("CBITS_BAD_LCL_LST"); 
        case CBITS_BAD_STORED_STATE           : return ("CBITS_BAD_STORED_STATE"); 
        case CBITS_ALARMED_STATE              : return ("CBITS_ALARMED_STATE"); 
        case CBITS_BAD_ADDRESS                : return ("CBITS_BAD_ADDRESS"); 
        case CBITS_BAD_LIST2                  : return ("CBITS_BAD_LIST2"); 
        case CBITS_ILLEGAL_TIMER_READ         : return ("CBITS_ILLEGAL_TIMER_READ"); 
        case CBITS_OUT_OF_MEMORY              : return ("CBITS_OUT_OF_MEMORY"); 
        case CBITS_BUS_ERROR                  : return ("CBITS_BUS_ERROR"); 
        case CBITS_ADR_ERROR                  : return ("CBITS_ADR_ERROR"); 
        case CBITS_NO_ACTIVE_HEAD             : return ("CBITS_NO_ACTIVE_HEAD"); 
        case CBITS_BAD_USE_STATES             : return ("CBITS_BAD_USE_STATES"); 
        case CBITS_BAD_USE_DYN_MEM            : return ("CBITS_BAD_USE_DYN_MEM"); 
        case CBITS_MATH_OVERFLOW              : return ("CBITS_MATH_OVERFLOW"); 
        case CBITS_MATH_UNDERFLOW             : return ("CBITS_MATH_UNDERFLOW"); 
        case CBITS_LOGIC_ERR                  : return ("CBITS_LOGIC_ERR"); 
        case CBITS_FAST_FFT_NO_SINE_TABLES    : return ("CBITS_FAST_FFT_NO_SINE_TABLES"); 
        case CBITS_FFT_BAD_LENGTH             : return ("CBITS_FFT_BAD_LENGTH"); 
        case CBITS_BAD_HEAD_NUMBER            : return ("CBITS_BAD_HEAD_NUMBER"); 
        case CBITS_BAD_IU_NAME                : return ("CBITS_BAD_IU_NAME"); 
        case CBITS_STRING_TOO_LONG            : return ("CBITS_STRING_TOO_LONG"); 
        case CBITS_BASELINE_OVERFLOW          : return ("CBITS_BASELINE_OVERFLOW"); 
        case CBITS_BAD_DATA_FLAG              : return ("CBITS_BAD_DATA_FLAG"); 
        case CBITS_BAD_BIT_IN_LIST            : return ("CBITS_BAD_BIT_IN_LIST"); 
        case CBITS_ILLEGAL_TIMER_PERIOD       : return ("CBITS_ILLEGAL_TIMER_PERIOD"); 
        case CBITS_ILLEGAL_ALARM_STS_CODE     : return ("CBITS_ILLEGAL_ALARM_STS_CODE"); 
        case CBITS_NESTED_EVENTS              : return ("CBITS_NESTED_EVENTS"); 
        case CBITS_INTR_HANDLER_NOT_INIT      : return ("CBITS_INTR_HANDLER_NOT_INIT"); 
        case CBITS_WATCHDOG_TIMEOUT           : return ("CBITS_WATCHDOG_TIMEOUT"); 
        case CBITS_MANY_USE_STATES            : return ("CBITS_MANY_USE_STATES"); 
        case CBITS_LARGE_USE_MEM              : return ("CBITS_LARGE_USE_MEM"); 

        /* from include/sms_sts.blt.h */
        case SMS_BAD_EVENT                    : return ("SMS_BAD_EVENT"); 
        case SMS_BAD_NORMAL_MODE              : return ("SMS_BAD_NORMAL_MODE"); 
        case SMS_BAD_COMMAND                  : return ("SMS_BAD_COMMAND"); 
        case SMS_BAD_COOKIE                   : return ("SMS_BAD_COOKIE"); 
        case SMS_BAD_OPCODE_FOUND             : return ("SMS_BAD_OPCODE_FOUND"); 
        case SMS_BAD_HANDSHAKE                : return ("SMS_BAD_HANDSHAKE"); 
        case SMS_PANIC                        : return ("SMS_PANIC"); 
        case SMS_BAD_BANK                     : return ("SMS_BAD_BANK"); 
        case SMS_PM_EVENT_FAIL                : return ("SMS_PM_EVENT_FAIL"); 
        case SMS_BAD_LCL_VAR                  : return ("SMS_BAD_LCL_VAR"); 
        case SMS_BAD_LCL_LST                  : return ("SMS_BAD_LCL_LST"); 
        case SMS_BAD_STORED_STATE             : return ("SMS_BAD_STORED_STATE"); 
        case SMS_ALARMED_STATE                : return ("SMS_ALARMED_STATE"); 
        case SMS_BAD_ADDRESS                  : return ("SMS_BAD_ADDRESS"); 
        case SMS_BAD_LIST2                    : return ("SMS_BAD_LIST2"); 
        case SMS_ILLEGAL_TIMER_READ           : return ("SMS_ILLEGAL_TIMER_READ"); 
        case SMS_OUT_OF_MEMORY                : return ("SMS_OUT_OF_MEMORY"); 
        case SMS_BUS_ERROR                    : return ("SMS_BUS_ERROR"); 
        case SMS_ADR_ERROR                    : return ("SMS_ADR_ERROR"); 
        case SMS_NO_ACTIVE_HEAD               : return ("SMS_NO_ACTIVE_HEAD"); 
        case SMS_BAD_USE_STATES               : return ("SMS_BAD_USE_STATES"); 
        case SMS_BAD_USE_DYN_MEM              : return ("SMS_BAD_USE_DYN_MEM"); 
        case SMS_MATH_OVERFLOW                : return ("SMS_MATH_OVERFLOW"); 
        case SMS_MATH_UNDERFLOW               : return ("SMS_MATH_UNDERFLOW"); 
        case SMS_LOGIC_ERR                    : return ("SMS_LOGIC_ERR"); 
        case SMS_FAST_FFT_NO_SINE_TABLES      : return ("SMS_FAST_FFT_NO_SINE_TABLES"); 
        case SMS_FFT_BAD_LENGTH               : return ("SMS_FFT_BAD_LENGTH"); 
        case SMS_BAD_HEAD_NUMBER              : return ("SMS_BAD_HEAD_NUMBER"); 
        case SMS_BAD_IU_NAME                  : return ("SMS_BAD_IU_NAME"); 
        case SMS_STRING_TOO_LONG              : return ("SMS_STRING_TOO_LONG"); 
        case SMS_BASELINE_OVERFLOW            : return ("SMS_BASELINE_OVERFLOW"); 
        case SMS_UNKNOWN_CALC                 : return ("SMS_UNKNOWN_CALC"); 
        case SMS_INV_EXEC_FUNC                : return ("SMS_INV_EXEC_FUNC"); 
        case SMS_OUT_OF_MEM                   : return ("SMS_OUT_OF_MEM"); 
        case SMS_VAR_EXISTS                   : return ("SMS_VAR_EXISTS"); 
        case SMS_UNKNOWN_VAR                  : return ("SMS_UNKNOWN_VAR"); 
        case SMS_SMALL_ARRAY                  : return ("SMS_SMALL_ARRAY"); 
        case SMS_BAD_VAR_NAME                 : return ("SMS_BAD_VAR_NAME"); 
        case SMS_BAD_MOD_NAME                 : return ("SMS_BAD_MOD_NAME"); 
        case SMS_ALREADY_BEGAN                : return ("SMS_ALREADY_BEGAN"); 
        case SMS_BEGIN_REQD                   : return ("SMS_BEGIN_REQD"); 
        case SMS_UNKNOWN_PAT                  : return ("SMS_UNKNOWN_PAT"); 
        case SMS_BAD_APK                      : return ("SMS_BAD_APK"); 
        case SMS_NO_SELECT                    : return ("SMS_NO_SELECT"); 
        case SMS_UNKNOWN_REG                  : return ("SMS_UNKNOWN_REG"); 
        case SMS_COMPILER_ERR                 : return ("SMS_COMPILER_ERR"); 
        case SMS_COMP_API_ERR                 : return ("SMS_COMP_API_ERR"); 
        case SMS_SRC_CLK_OVERCONSTRAINT       : return ("SMS_SRC_CLK_OVERCONSTRAINT"); 
        case SMS_MSR_CLK_OVERCONSTRAINT       : return ("SMS_MSR_CLK_OVERCONSTRAINT"); 
        case SMS_BAD_SRC_CLK                  : return ("SMS_BAD_SRC_CLK"); 
        case SMS_BAD_MSR_CLK                  : return ("SMS_BAD_MSR_CLK"); 
        case SMS_MSR_UNPREPARED               : return ("SMS_MSR_UNPREPARED"); 
        case SMS_SRC_UNPREPARED               : return ("SMS_SRC_UNPREPARED"); 
        case SMS_DATA_UNAVAIL                 : return ("SMS_DATA_UNAVAIL"); 
        case SMS_INVALID_FORCED_V             : return ("SMS_INVALID_FORCED_V"); 
        case SMS_INVALID_SRC_CMODE            : return ("SMS_INVALID_SRC_CMODE"); 
        case SMS_INVALID_MSR_CMODE            : return ("SMS_INVALID_MSR_CMODE"); 
        case SMS_INVALID_ATTEN_VAL            : return ("SMS_INVALID_ATTEN_VAL"); 
        case SMS_FAILED_FLASH_ACCESS          : return ("SMS_FAILED_FLASH_ACCESS"); 
        case SMS_NOT_APPLICABLE_TO_HS         : return ("SMS_NOT_APPLICABLE_TO_HS"); 
        case SMS_NOT_APPLICABLE_TO_HR         : return ("SMS_NOT_APPLICABLE_TO_HR"); 
        case SMS_BAD_CHAN_LIST                : return ("SMS_BAD_CHAN_LIST"); 
        case SMS_ILLEGAL_PAT                  : return ("SMS_ILLEGAL_PAT"); 
        case SMS_UNKNOWN_LABEL                : return ("SMS_UNKNOWN_LABEL"); 
        case SMS_VAR_NAME_MISSING             : return ("SMS_VAR_NAME_MISSING"); 
        case SMS_MOD_NOT_FOUND                : return ("SMS_MOD_NOT_FOUND"); 
        case SMS_VAR_NOT_FOUND                : return ("SMS_VAR_NOT_FOUND"); 
        case SMS_INVALID_DATA_TYPE            : return ("SMS_INVALID_DATA_TYPE"); 
        case SMS_BAD_COMMAND_SYNTAX           : return ("SMS_BAD_COMMAND_SYNTAX"); 
        case SMS_BAD_FIRST_IDX                : return ("SMS_BAD_FIRST_IDX"); 
        case SMS_FIRST_IDX_OUT_BOUNDS         : return ("SMS_FIRST_IDX_OUT_BOUNDS"); 
        case SMS_BAD_SECOND_IDX               : return ("SMS_BAD_SECOND_IDX"); 
        case SMS_SECOND_IDX_OUT_BOUNDS        : return ("SMS_SECOND_IDX_OUT_BOUNDS"); 
        case SMS_R_BRACKET_EXPECTED           : return ("SMS_R_BRACKET_EXPECTED"); 
        case SMS_MATH_BAD_FP_OPER             : return ("SMS_MATH_BAD_FP_OPER"); 
        case SMS_MATH_DIV_BY_ZERO             : return ("SMS_MATH_DIV_BY_ZERO"); 
        case SMS_OTHER_PROG_EXCEPT            : return ("SMS_OTHER_PROG_EXCEPT"); 
        case SMS_ANY_OTHER_EXCEPT             : return ("SMS_ANY_OTHER_EXCEPT"); 
        case SMS_SIM_SIG_RCVD                 : return ("SMS_SIM_SIG_RCVD"); 
        case SMS_RUNTIME_SEQ_ERROR            : return ("SMS_RUNTIME_SEQ_ERROR"); 
        case SMS_HS_TH_INVALID_MSR            : return ("SMS_HS_TH_INVALID_MSR"); 
        case SMS_HS_TH_INVALID_SRC            : return ("SMS_HS_TH_INVALID_SRC"); 
        case SMS_INVALID_LABEL                : return ("SMS_INVALID_LABEL"); 
        case SMS_MS_NEEDS_PINS                : return ("SMS_MS_NEEDS_PINS"); 
        case SMS_INVALID_ACTION_LINE          : return ("SMS_INVALID_ACTION_LINE"); 
        case SMS_MISMATCHED_DATA_TYPE         : return ("SMS_MISMATCHED_DATA_TYPE"); 
        case SMS_ILLEGAL_TIMER_PERIOD         : return ("SMS_ILLEGAL_TIMER_PERIOD"); 
        case SMS_ILLEGAL_ALARM_STS_CODE       : return ("SMS_ILLEGAL_ALARM_STS_CODE"); 
        case SMS_VOLTAGE_OUT_OF_RANGE         : return ("SMS_VOLTAGE_OUT_OF_RANGE"); 
        case SMS_ATTEN_OUT_OF_RANGE           : return ("SMS_ATTEN_OUT_OF_RANGE"); 
        case SMS_SRC_CMODE_OUT_OF_RANGE       : return ("SMS_SRC_CMODE_OUT_OF_RANGE"); 
        case SMS_MEAS_CMODE_OUT_OF_RANGE      : return ("SMS_MEAS_CMODE_OUT_OF_RANGE"); 
        case SMS_NESTED_EVENTS                : return ("SMS_NESTED_EVENTS"); 
        case SMS_INTR_HANDLER_NOT_INIT        : return ("SMS_INTR_HANDLER_NOT_INIT"); 
        case SMS_WATCHDOG_TIMEOUT             : return ("SMS_WATCHDOG_TIMEOUT"); 
        case SMS_MANY_USE_STATES              : return ("SMS_MANY_USE_STATES"); 
        case SMS_LARGE_USE_MEM                : return ("SMS_LARGE_USE_MEM"); 

        /* from include/sms_dist_sts.blt.h */
        case SMS_DIST_BAD_EVENT               : return ("SMS_DIST_BAD_EVENT"); 
        case SMS_DIST_BAD_NORMAL_MODE         : return ("SMS_DIST_BAD_NORMAL_MODE"); 
        case SMS_DIST_BAD_COMMAND             : return ("SMS_DIST_BAD_COMMAND"); 
        case SMS_DIST_BAD_COOKIE              : return ("SMS_DIST_BAD_COOKIE"); 
        case SMS_DIST_BAD_OPCODE_FOUND        : return ("SMS_DIST_BAD_OPCODE_FOUND"); 
        case SMS_DIST_BAD_HANDSHAKE           : return ("SMS_DIST_BAD_HANDSHAKE"); 
        case SMS_DIST_PANIC                   : return ("SMS_DIST_PANIC"); 
        case SMS_DIST_BAD_BANK                : return ("SMS_DIST_BAD_BANK"); 
        case SMS_DIST_PM_EVENT_FAIL           : return ("SMS_DIST_PM_EVENT_FAIL"); 
        case SMS_DIST_BAD_LCL_VAR             : return ("SMS_DIST_BAD_LCL_VAR"); 
        case SMS_DIST_BAD_LCL_LST             : return ("SMS_DIST_BAD_LCL_LST"); 
        case SMS_DIST_BAD_STORED_STATE        : return ("SMS_DIST_BAD_STORED_STATE"); 
        case SMS_DIST_ALARMED_STATE           : return ("SMS_DIST_ALARMED_STATE"); 
        case SMS_DIST_BAD_ADDRESS             : return ("SMS_DIST_BAD_ADDRESS"); 
        case SMS_DIST_BAD_LIST2               : return ("SMS_DIST_BAD_LIST2"); 
        case SMS_DIST_ILLEGAL_TIMER_READ      : return ("SMS_DIST_ILLEGAL_TIMER_READ"); 
        case SMS_DIST_OUT_OF_MEMORY           : return ("SMS_DIST_OUT_OF_MEMORY"); 
        case SMS_DIST_BUS_ERROR               : return ("SMS_DIST_BUS_ERROR"); 
        case SMS_DIST_ADR_ERROR               : return ("SMS_DIST_ADR_ERROR"); 
        case SMS_DIST_NO_ACTIVE_HEAD          : return ("SMS_DIST_NO_ACTIVE_HEAD"); 
        case SMS_DIST_BAD_USE_STATES          : return ("SMS_DIST_BAD_USE_STATES"); 
        case SMS_DIST_BAD_USE_DYN_MEM         : return ("SMS_DIST_BAD_USE_DYN_MEM"); 
        case SMS_DIST_MATH_OVERFLOW           : return ("SMS_DIST_MATH_OVERFLOW"); 
        case SMS_DIST_MATH_UNDERFLOW          : return ("SMS_DIST_MATH_UNDERFLOW"); 
        case SMS_DIST_LOGIC_ERR               : return ("SMS_DIST_LOGIC_ERR"); 
        case SMS_DIST_FAST_FFT_NO_SINE_TABLES : return ("SMS_DIST_FAST_FFT_NO_SINE_TABLES"); 
        case SMS_DIST_FFT_BAD_LENGTH          : return ("SMS_DIST_FFT_BAD_LENGTH"); 
        case SMS_DIST_BAD_HEAD_NUMBER         : return ("SMS_DIST_BAD_HEAD_NUMBER"); 
        case SMS_DIST_BAD_IU_NAME             : return ("SMS_DIST_BAD_IU_NAME"); 
        case SMS_DIST_STRING_TOO_LONG         : return ("SMS_DIST_STRING_TOO_LONG"); 
        case SMS_DIST_BASELINE_OVERFLOW       : return ("SMS_DIST_BASELINE_OVERFLOW"); 
        case SMS_DIST_SMS_NOT_PRESENT         : return ("SMS_DIST_SMS_NOT_PRESENT"); 
        case SMS_DIST_BAD_PM_LINE             : return ("SMS_DIST_BAD_PM_LINE"); 
        case SMS_DIST_CLK_OVERCONSTRAINT      : return ("SMS_DIST_CLK_OVERCONSTRAINT"); 
        case SMS_DIST_BAD_FREQ                : return ("SMS_DIST_BAD_FREQ"); 
        case SMS_DIST_BAD_APK                 : return ("SMS_DIST_BAD_APK"); 
        case SMS_DIST_UNKNOWN_REG             : return ("SMS_DIST_UNKNOWN_REG"); 
        case SMS_DIST_TIMEOUT                 : return ("SMS_DIST_TIMEOUT"); 
        case SMS_DIST_INV_EXEC_FUNC           : return ("SMS_DIST_INV_EXEC_FUNC"); 
        case SMS_DIST_NO_MASTER_CLKDIST       : return ("SMS_DIST_NO_MASTER_CLKDIST"); 
        case SMS_DIST_BAD_SYNC_PORT           : return ("SMS_DIST_BAD_SYNC_PORT"); 
        case SMS_DIST_INVALID_ACTION          : return ("SMS_DIST_INVALID_ACTION"); 
        case SMS_DIST_ILLEGAL_TIMER_PERIOD    : return ("SMS_DIST_ILLEGAL_TIMER_PERIOD"); 
        case SMS_DIST_ILLEGAL_ALARM_STS_CODE  : return ("SMS_DIST_ILLEGAL_ALARM_STS_CODE"); 
        case SMS_DIST_NESTED_EVENTS           : return ("SMS_DIST_NESTED_EVENTS"); 
        case SMS_DIST_INTR_HANDLER_NOT_INIT   : return ("SMS_DIST_INTR_HANDLER_NOT_INIT"); 
        case SMS_DIST_WATCHDOG_TIMEOUT        : return ("SMS_DIST_WATCHDOG_TIMEOUT"); 
        case SMS_DIST_MANY_USE_STATES         : return ("SMS_DIST_MANY_USE_STATES"); 
        case SMS_DIST_LARGE_USE_MEM           : return ("SMS_DIST_LARGE_USE_MEM"); 

        /* from include/sync_sts.h */
        case SYNC_BAD_OPCODE         : return ("SYNC_BAD_OPCODE"); 
        case SYNC_BAD_PM_CLK         : return ("SYNC_BAD_PM_CLK"); 
        case SYNC_BAD_PM_EVT         : return ("SYNC_BAD_PM_EVT"); 
        case SYNC_BAD_TRIG           : return ("SYNC_BAD_TRIG"); 
        case SYNC_BAD_PORT           : return ("SYNC_BAD_PORT"); 
        case SYNC_NO_PH_CTRL         : return ("SYNC_NO_PH_CTRL"); 
        case SYNC_BAD_STORED_STATE   : return ("SYNC_BAD_STORED_STATE"); 
        case SYNC_BAD_USE_STATES     : return ("SYNC_BAD_USE_STATES"); 

        /* from include/thm_sts.h */
        case THM_BAD_OPCODE          : return ("THM_BAD_OPCODE"); 
        case THM_BAD_LINE            : return ("THM_BAD_LINE"); 
        case THM_BAD_BANK            : return ("THM_BAD_BANK"); 
        case THM_CARD_MISSING        : return ("THM_CARD_MISSING"); 
        case THM_BAD_ACCESS          : return ("THM_BAD_ACCESS"); 
        case THM_BAD_USE_STATES      : return ("THM_BAD_USE_STATES"); 
        case THM_BAD_STORED_STATE    : return ("THM_BAD_STORED_STATE"); 
        case THM_NO_SS_ALLOT         : return ("THM_NO_SS_ALLOT"); 
        case THM_SS_NOT_ALLOT        : return ("THM_SS_NOT_ALLOT"); 

        /* from include/cex_sts.h */
        case CEX_UNIMPL_CMD      : return ("CEX_UNIMPL_CMD"); 
        case CEX_ILLEGAL_CMD     : return ("CEX_ILLEGAL_CMD"); 
        case CEX_NO_MVNAME       : return ("CEX_NO_MVNAME"); 
        case CEX_NO_PGMNAME      : return ("CEX_NO_PGMNAME"); 
        case CEX_NEED_ONOFF_SWITCH  : return ("CEX_NEED_ONOFF_SWITCH"); 
        case CEX_NO_FILT_CNT     : return ("CEX_NO_FILT_CNT"); 
        case CEX_UNKNOWN_SW      : return ("CEX_UNKNOWN_SW"); 
        case CEX_NO_MV_VAL       : return ("CEX_NO_MV_VAL"); 
        case CEX_ILL_VAL         : return ("CEX_ILL_VAL"); 
        case CEX_NO_TEST_NAME    : return ("CEX_NO_TEST_NAME"); 
        case CEX_NO_SET_ARRAYS   : return ("CEX_NO_SET_ARRAYS"); 
        case CEX_CANT_OPEN_FILE  : return ("CEX_CANT_OPEN_FILE"); 
        case CEX_NO_PRINTERNAME  : return ("CEX_NO_PRINTERNAME"); 
        case CEX_INVALID_PRINTER     : return ("CEX_INVALID_PRINTER"); 
        case CEX_CANT_SET_PRINTER    : return ("CEX_CANT_SET_PRINTER"); 
        case CEX_TOO_MANY_ARGS       : return ("CEX_TOO_MANY_ARGS"); 
        case CEX_FILE_NAME_MISSING   : return ("CEX_FILE_NAME_MISSING"); 
        case CEX_MISSING_VAL         : return ("CEX_MISSING_VAL"); 
        case CEX_UNEXPECTED_REPLY    : return ("CEX_UNEXPECTED_REPLY"); 
        case CEX_LINE_TOO_LONG        : return ("CEX_LINE_TOO_LONG"); 
        case CEX_FORCE_NOT_ALLOWED   : return ("CEX_FORCE_NOT_ALLOWED"); 
        case CEX_NOWAIT_NOT_ALLOWED  : return ("CEX_NOWAIT_NOT_ALLOWED"); 
        case CEX_SWITCH_ERROR        : return ("CEX_SWITCH_ERROR"); 
        case CEX_MEMORY_ERROR        : return ("CEX_MEMORY_ERROR"); 
        case CEX_OPTION_ERROR        : return ("CEX_OPTION_ERROR"); 
        case CEX_UNKNOWN_OPT         : return ("CEX_UNKNOWN_OPT"); 
        case CEX_OBSOLETE_CMD        : return ("CEX_OBSOLETE_CMD"); 

        /* from include/ste_sts.h */
        case STE_NOT_ENTRY       : return ("STE_NOT_ENTRY"); 
        case STE_BAD_LEN         : return ("STE_BAD_LEN"); 
        case STE_BAD_BOUNDS      : return ("STE_BAD_BOUNDS"); 
        case STE_NO_PATTERN      : return ("STE_NO_PATTERN"); 
        case STE_BAD_PATTERN     : return ("STE_BAD_PATTERN"); 
        case STE_NOT_LOADED      : return ("STE_NOT_LOADED"); 
        case STE_NOT_LOOPING     : return ("STE_NOT_LOOPING"); 
        case STE_TM_TIMEOUT      : return ("STE_TM_TIMEOUT"); 

        /* from include/aws_sts.blt.h */
        case AWS_BAD_EVENT                    : return ("AWS_BAD_EVENT"); 
        case AWS_BAD_NORMAL_MODE              : return ("AWS_BAD_NORMAL_MODE"); 
        case AWS_BAD_COMMAND                  : return ("AWS_BAD_COMMAND"); 
        case AWS_BAD_COOKIE                   : return ("AWS_BAD_COOKIE"); 
        case AWS_BAD_OPCODE_FOUND             : return ("AWS_BAD_OPCODE_FOUND"); 
        case AWS_BAD_HANDSHAKE                : return ("AWS_BAD_HANDSHAKE"); 
        case AWS_PANIC                        : return ("AWS_PANIC"); 
        case AWS_BAD_BANK                     : return ("AWS_BAD_BANK"); 
        case AWS_PM_EVENT_FAIL                : return ("AWS_PM_EVENT_FAIL"); 
        case AWS_BAD_LCL_VAR                  : return ("AWS_BAD_LCL_VAR"); 
        case AWS_BAD_LCL_LST                  : return ("AWS_BAD_LCL_LST"); 
        case AWS_BAD_STORED_STATE             : return ("AWS_BAD_STORED_STATE"); 
        case AWS_ALARMED_STATE                : return ("AWS_ALARMED_STATE"); 
        case AWS_BAD_ADDRESS                  : return ("AWS_BAD_ADDRESS"); 
        case AWS_BAD_LIST2                    : return ("AWS_BAD_LIST2"); 
        case AWS_ILLEGAL_TIMER_READ           : return ("AWS_ILLEGAL_TIMER_READ"); 
        case AWS_OUT_OF_MEMORY                : return ("AWS_OUT_OF_MEMORY"); 
        case AWS_BUS_ERROR                    : return ("AWS_BUS_ERROR"); 
        case AWS_ADR_ERROR                    : return ("AWS_ADR_ERROR"); 
        case AWS_NO_ACTIVE_HEAD               : return ("AWS_NO_ACTIVE_HEAD"); 
        case AWS_BAD_USE_STATES               : return ("AWS_BAD_USE_STATES"); 
        case AWS_BAD_USE_DYN_MEM              : return ("AWS_BAD_USE_DYN_MEM"); 
        case AWS_MATH_OVERFLOW                : return ("AWS_MATH_OVERFLOW"); 
        case AWS_MATH_UNDERFLOW               : return ("AWS_MATH_UNDERFLOW"); 
        case AWS_LOGIC_ERR                    : return ("AWS_LOGIC_ERR"); 
        case AWS_FAST_FFT_NO_SINE_TABLES      : return ("AWS_FAST_FFT_NO_SINE_TABLES"); 
        case AWS_FFT_BAD_LENGTH               : return ("AWS_FFT_BAD_LENGTH"); 
        case AWS_BAD_HEAD_NUMBER              : return ("AWS_BAD_HEAD_NUMBER"); 
        case AWS_BAD_IU_NAME                  : return ("AWS_BAD_IU_NAME"); 
        case AWS_STRING_TOO_LONG              : return ("AWS_STRING_TOO_LONG"); 
        case AWS_BASELINE_OVERFLOW            : return ("AWS_BASELINE_OVERFLOW"); 
        case AWS_INTERNAL_ERROR               : return ("AWS_INTERNAL_ERROR"); 
        case AWS_GPIB_WRITE_TO                : return ("AWS_GPIB_WRITE_TO"); 
        case AWS_GPIB_READ_TO                 : return ("AWS_GPIB_READ_TO"); 
        case AWS_NOT_INITALIZED               : return ("AWS_NOT_INITALIZED"); 
        case AWS_UNAME_NOT_FOUND              : return ("AWS_UNAME_NOT_FOUND"); 
        case AWS_NAME_TABLE_FULL              : return ("AWS_NAME_TABLE_FULL"); 
        case AWS_BAD_HW                       : return ("AWS_BAD_HW"); 
        case AWS_BAD_OUTPUT                   : return ("AWS_BAD_OUTPUT"); 
        case AWS_BAD_W_MODE                   : return ("AWS_BAD_W_MODE"); 
        case AWS_800_B_BAD_AMP                : return ("AWS_800_B_BAD_AMP"); 
        case AWS_800_A_BAD_AMP                : return ("AWS_800_A_BAD_AMP"); 
        case AWS_1000_B_BAD_AMP               : return ("AWS_1000_B_BAD_AMP"); 
        case AWS_1000_A_BAD_AMP               : return ("AWS_1000_A_BAD_AMP"); 
        case AWS_800_B_BAD_OFF                : return ("AWS_800_B_BAD_OFF"); 
        case AWS_800_A_BAD_OFF                : return ("AWS_800_A_BAD_OFF"); 
        case AWS_1000_B_BAD_OFF               : return ("AWS_1000_B_BAD_OFF"); 
        case AWS_1000_A_BAD_OFF               : return ("AWS_1000_A_BAD_OFF"); 
        case AWS_STORE_SS_ERR                 : return ("AWS_STORE_SS_ERR"); 
        case AWS_LOAD_SS_ERR                  : return ("AWS_LOAD_SS_ERR"); 
        case AWS_ALLOT_SS_ERR                 : return ("AWS_ALLOT_SS_ERR"); 
        case AWS_SET_INT_CLK_IN_STD_MODE      : return ("AWS_SET_INT_CLK_IN_STD_MODE"); 
        case AWS_SET_FREQ_IN_POLY_MODE        : return ("AWS_SET_FREQ_IN_POLY_MODE"); 
        case AWS_1000_BAD_TRIG                : return ("AWS_1000_BAD_TRIG"); 
        case AWS_800_BAD_TRIG                 : return ("AWS_800_BAD_TRIG"); 
        case AWS_1000_BAD_CLOCK               : return ("AWS_1000_BAD_CLOCK"); 
        case AWS_800_BAD_CLOCK                : return ("AWS_800_BAD_CLOCK"); 
        case AWS_BAD_STD_WAVE                 : return ("AWS_BAD_STD_WAVE"); 
        case AWS_SDCL_ERROR                   : return ("AWS_SDCL_ERROR"); 
        case AWS_SPOLL_GPIB_ERROR             : return ("AWS_SPOLL_GPIB_ERROR"); 
        case AWS_UNKNOWN_GLOBAL_OP            : return ("AWS_UNKNOWN_GLOBAL_OP"); 
        case AWS_PRESCALE_ARRAY_BAD_DIM       : return ("AWS_PRESCALE_ARRAY_BAD_DIM"); 
        case AWS_BAD_WAVEFORM_NAME            : return ("AWS_BAD_WAVEFORM_NAME"); 
        case AWS_DUPLICATE_WAVEFORM_NAME      : return ("AWS_DUPLICATE_WAVEFORM_NAME"); 
        case AWS_2K_NOT_ENUF_PTS              : return ("AWS_2K_NOT_ENUF_PTS"); 
        case AWS_2K_MOD32_PTS                 : return ("AWS_2K_MOD32_PTS"); 
        case AWS_STS_2K_WARN                  : return ("AWS_STS_2K_WARN"); 
        case AWS_STS_2K_ERR                   : return ("AWS_STS_2K_ERR"); 
        case AWS_STS_2K_UNKN                  : return ("AWS_STS_2K_UNKN"); 
        case AWS_ILLEGAL_TIMER_PERIOD         : return ("AWS_ILLEGAL_TIMER_PERIOD"); 
        case AWS_ILLEGAL_ALARM_STS_CODE       : return ("AWS_ILLEGAL_ALARM_STS_CODE"); 
        case AWS_NESTED_EVENTS                : return ("AWS_NESTED_EVENTS"); 
        case AWS_INTR_HANDLER_NOT_INIT        : return ("AWS_INTR_HANDLER_NOT_INIT"); 
        case AWS_WATCHDOG_TIMEOUT             : return ("AWS_WATCHDOG_TIMEOUT"); 
        case AWS_MANY_USE_STATES              : return ("AWS_MANY_USE_STATES"); 
        case AWS_LARGE_USE_MEM                : return ("AWS_LARGE_USE_MEM"); 

        /* from include/inventory_sts.h */
        case INVENTORY_BAD_IU_NAME           : return ("INVENTORY_BAD_IU_NAME"); 
        case INVENTORY_IU_NAME_TOO_LONG      : return ("INVENTORY_IU_NAME_TOO_LONG"); 
        case INVENTORY_BAD_FILTER_NAME       : return ("INVENTORY_BAD_FILTER_NAME"); 
        case INVENTORY_FILTER_NAME_TOO_LONG      : return ("INVENTORY_FILTER_NAME_TOO_LONG"); 
        case INVENTORY_BAD_HEAD_NUMBER       : return ("INVENTORY_BAD_HEAD_NUMBER"); 
        case INVENTORY_BAD_BOARD_HANDLE      : return ("INVENTORY_BAD_BOARD_HANDLE"); 
        case INVENTORY_ALLOCATION_ERROR      : return ("INVENTORY_ALLOCATION_ERROR"); 
        case INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS   : return ("INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS"); 
        case INVENTORY_TC_MEMORY_ALLOC_FAILED    : return ("INVENTORY_TC_MEMORY_ALLOC_FAILED"); 
        case INVENTORY_BAD_LEVEL_NUMBER          : return ("INVENTORY_BAD_LEVEL_NUMBER"); 
        case INVENTORY_BAD_REBUILD     : return ("INVENTORY_BAD_REBUILD"); 
        case INVENTORY_BAD_FAULT_MODE    : return ("INVENTORY_BAD_FAULT_MODE"); 
        case INVENTORY_IU_NOT_PRESENT    : return ("INVENTORY_IU_NOT_PRESENT"); 
        case INVENTORY_NOT_A_UTH_BOARD   : return ("INVENTORY_NOT_A_UTH_BOARD"); 
        case INVENTORY_SCM_NOT_PRESENT    : return ("INVENTORY_SCM_NOT_PRESENT"); 
        case INVENTORY_SCM_FILE_NOT_PRESENT    : return ("INVENTORY_SCM_FILE_NOT_PRESENT"); 
        case INVENTORY_SCM_FILE_BAD    : return ("INVENTORY_SCM_FILE_BAD"); 

        /* from include/directed_cal_sts.h */
        case DIR_CAL_INTERNAL_ERROR           : return ("DIR_CAL_INTERNAL_ERROR"); 
        case DIR_CAL_ARRAY_TOO_SMALL          : return ("DIR_CAL_ARRAY_TOO_SMALL"); 
        case DIR_CAL_MEMORY_ALLOC_ERR         : return ("DIR_CAL_MEMORY_ALLOC_ERR"); 
        case DIR_CAL_CANT_FIND_PRODUCT_FILE   : return ("DIR_CAL_CANT_FIND_PRODUCT_FILE"); 
        case DIR_CAL_CANT_OPEN_PRODUCT_FILE   : return ("DIR_CAL_CANT_OPEN_PRODUCT_FILE"); 
        case DIR_CAL_PARSING_ERROR            : return ("DIR_CAL_PARSING_ERROR"); 
        case DIR_CAL_CANT_FIND_CALSPEC_FILE   : return ("DIR_CAL_CANT_FIND_CALSPEC_FILE"); 
        case DIR_CAL_CANT_OPEN_CALSPEC_FILE   : return ("DIR_CAL_CANT_OPEN_CALSPEC_FILE"); 
        case DIR_CAL_NEED_TESTHEAD_FOR_CF     : return ("DIR_CAL_NEED_TESTHEAD_FOR_CF"); 
        case DIR_CAL_NEED_SCM_FOR_THESE_CFS   : return ("DIR_CAL_NEED_SCM_FOR_THESE_CFS"); 
        case DIR_CAL_CANT_OPEN_CALFACTORS     : return ("DIR_CAL_CANT_OPEN_CALFACTORS"); 
        case DIR_CAL_UNSUPPORTED_DATA_TYPE    : return ("DIR_CAL_UNSUPPORTED_DATA_TYPE"); 
        case DIR_CAL_FUNCTION_UNSUPPORTED     : return ("DIR_CAL_FUNCTION_UNSUPPORTED"); 
        case DIR_CAL_NO_WHITESPACE_ERROR      : return ("DIR_CAL_NO_WHITESPACE_ERROR"); 
        case DIR_CAL_INVENTORY_BOARD_GONE     : return ("DIR_CAL_INVENTORY_BOARD_GONE"); 
        case DIR_CAL_INVENTORY_BOARD_WRONG    : return ("DIR_CAL_INVENTORY_BOARD_WRONG"); 
        case DIR_CAL_MISMATCHED_DATA_TYPES    : return ("DIR_CAL_MISMATCHED_DATA_TYPES"); 

        /* from include/rfp_sts.blt.h */
        case RFP_BAD_EVENT                    : return ("RFP_BAD_EVENT"); 
        case RFP_BAD_NORMAL_MODE              : return ("RFP_BAD_NORMAL_MODE"); 
        case RFP_BAD_COMMAND                  : return ("RFP_BAD_COMMAND"); 
        case RFP_BAD_COOKIE                   : return ("RFP_BAD_COOKIE"); 
        case RFP_BAD_OPCODE_FOUND             : return ("RFP_BAD_OPCODE_FOUND"); 
        case RFP_BAD_HANDSHAKE                : return ("RFP_BAD_HANDSHAKE"); 
        case RFP_PANIC                        : return ("RFP_PANIC"); 
        case RFP_BAD_BANK                     : return ("RFP_BAD_BANK"); 
        case RFP_PM_EVENT_FAIL                : return ("RFP_PM_EVENT_FAIL"); 
        case RFP_BAD_LCL_VAR                  : return ("RFP_BAD_LCL_VAR"); 
        case RFP_BAD_LCL_LST                  : return ("RFP_BAD_LCL_LST"); 
        case RFP_BAD_STORED_STATE             : return ("RFP_BAD_STORED_STATE"); 
        case RFP_ALARMED_STATE                : return ("RFP_ALARMED_STATE"); 
        case RFP_BAD_ADDRESS                  : return ("RFP_BAD_ADDRESS"); 
        case RFP_BAD_LIST2                    : return ("RFP_BAD_LIST2"); 
        case RFP_ILLEGAL_TIMER_READ           : return ("RFP_ILLEGAL_TIMER_READ"); 
        case RFP_OUT_OF_MEMORY                : return ("RFP_OUT_OF_MEMORY"); 
        case RFP_BUS_ERROR                    : return ("RFP_BUS_ERROR"); 
        case RFP_ADR_ERROR                    : return ("RFP_ADR_ERROR"); 
        case RFP_NO_ACTIVE_HEAD               : return ("RFP_NO_ACTIVE_HEAD"); 
        case RFP_BAD_USE_STATES               : return ("RFP_BAD_USE_STATES"); 
        case RFP_BAD_USE_DYN_MEM              : return ("RFP_BAD_USE_DYN_MEM"); 
        case RFP_MATH_OVERFLOW                : return ("RFP_MATH_OVERFLOW"); 
        case RFP_MATH_UNDERFLOW               : return ("RFP_MATH_UNDERFLOW"); 
        case RFP_LOGIC_ERR                    : return ("RFP_LOGIC_ERR"); 
        case RFP_FAST_FFT_NO_SINE_TABLES      : return ("RFP_FAST_FFT_NO_SINE_TABLES"); 
        case RFP_FFT_BAD_LENGTH               : return ("RFP_FFT_BAD_LENGTH"); 
        case RFP_BAD_HEAD_NUMBER              : return ("RFP_BAD_HEAD_NUMBER"); 
        case RFP_BAD_IU_NAME                  : return ("RFP_BAD_IU_NAME"); 
        case RFP_STRING_TOO_LONG              : return ("RFP_STRING_TOO_LONG"); 
        case RFP_BASELINE_OVERFLOW            : return ("RFP_BASELINE_OVERFLOW"); 
        case RFP_BAD_GB_DATA                  : return ("RFP_BAD_GB_DATA"); 
        case RFP_BAD_LCL_VAR_MAX              : return ("RFP_BAD_LCL_VAR_MAX"); 
        case RFP_INVALID_LCL_VAR              : return ("RFP_INVALID_LCL_VAR"); 
        case RFP_BAD_CAL_FACTOR_OFFSET        : return ("RFP_BAD_CAL_FACTOR_OFFSET"); 
        case RFP_MATH_BAD_FP_OPER             : return ("RFP_MATH_BAD_FP_OPER"); 
        case RFP_MATH_DIV_BY_ZERO             : return ("RFP_MATH_DIV_BY_ZERO"); 
        case RFP_MATH_BAD_LOG_RNG             : return ("RFP_MATH_BAD_LOG_RNG"); 
        case RFP_LCL_VAR_DEPTH_EXCEEDED       : return ("RFP_LCL_VAR_DEPTH_EXCEEDED"); 
        case RFP_UNEXPECTED_ERROR             : return ("RFP_UNEXPECTED_ERROR"); 
        case RFP_NUM_SRC_FREQ_DATA            : return ("RFP_NUM_SRC_FREQ_DATA"); 
        case RFP_NUM_SRC_LVL_DATA             : return ("RFP_NUM_SRC_LVL_DATA"); 
        case RFP_NUM_SRC_MAX_LVL_DATA         : return ("RFP_NUM_SRC_MAX_LVL_DATA"); 
        case RFP_BAD_FREQ_VALUE               : return ("RFP_BAD_FREQ_VALUE"); 
        case RFP_BAD_LVL_VALUE                : return ("RFP_BAD_LVL_VALUE"); 
        case RFP_BAD_MAX_LVL_VALUE            : return ("RFP_BAD_MAX_LVL_VALUE"); 
        case RFP_GPIB_WRITE_ERROR             : return ("RFP_GPIB_WRITE_ERROR"); 
        case RFP_GPIB_READ_ERROR              : return ("RFP_GPIB_READ_ERROR"); 
        case RFP_GPIB_INIT_ERROR              : return ("RFP_GPIB_INIT_ERROR"); 
        case RFP_BAD_RESBW_VALUE              : return ("RFP_BAD_RESBW_VALUE"); 
        case RFP_MEAS_TIMING_ERROR            : return ("RFP_MEAS_TIMING_ERROR"); 
        case RFP_INV_MEAS_RANGE               : return ("RFP_INV_MEAS_RANGE"); 
        case RFP_MEAS_CW_MISMATCH             : return ("RFP_MEAS_CW_MISMATCH"); 
        case RFP_MEAS_RMS_MISMATCH            : return ("RFP_MEAS_RMS_MISMATCH"); 
        case RFP_MEAS_FREQ_MISMATCH           : return ("RFP_MEAS_FREQ_MISMATCH"); 
        case RFP_MEAS_MAG_MISMATCH            : return ("RFP_MEAS_MAG_MISMATCH"); 
        case RFP_MEAS_COMPLEX_MISMATCH        : return ("RFP_MEAS_COMPLEX_MISMATCH"); 
        case RFP_MEAS_DOMAIN_MISMATCH         : return ("RFP_MEAS_DOMAIN_MISMATCH"); 
        case RFP_MEAS_RATIO_MISMATCH          : return ("RFP_MEAS_RATIO_MISMATCH"); 
        case RFP_MEAS_NOISE_MISMATCH          : return ("RFP_MEAS_NOISE_MISMATCH"); 
        case RFP_MEAS_FIFO_NOT_EMPTY          : return ("RFP_MEAS_FIFO_NOT_EMPTY"); 
        case RFP_MEAS_DATA_LOST               : return ("RFP_MEAS_DATA_LOST"); 
        case RFP_INV_SAVE_RAW_DATA            : return ("RFP_INV_SAVE_RAW_DATA"); 
        case RFP_INV_SAVE_CONV_DATA           : return ("RFP_INV_SAVE_CONV_DATA"); 
        case RFP_READ_SAVE_DEBUG_ONLY         : return ("RFP_READ_SAVE_DEBUG_ONLY"); 
        case RFP_BAD_REGISTER_NUMBER          : return ("RFP_BAD_REGISTER_NUMBER"); 
        case RFP_BAD_GENERATOR_NUMBER         : return ("RFP_BAD_GENERATOR_NUMBER"); 
        case RFP_SRC_PORT1_FREQ               : return ("RFP_SRC_PORT1_FREQ"); 
        case RFP_SRC_PORT1_LVL                : return ("RFP_SRC_PORT1_LVL"); 
        case RFP_SRC_PORT1_MAX_LVL            : return ("RFP_SRC_PORT1_MAX_LVL"); 
        case RFP_SRC_PORT1_TT_FREQ            : return ("RFP_SRC_PORT1_TT_FREQ"); 
        case RFP_SRC_PORT1_TT_LVL             : return ("RFP_SRC_PORT1_TT_LVL"); 
        case RFP_SRC_PORT1_TT_MAX_LVL         : return ("RFP_SRC_PORT1_TT_MAX_LVL"); 
        case RFP_SRC_PORT234_FREQ             : return ("RFP_SRC_PORT234_FREQ"); 
        case RFP_SRC_PORT234_LVL              : return ("RFP_SRC_PORT234_LVL"); 
        case RFP_SRC_PORT234_MAX_LVL          : return ("RFP_SRC_PORT234_MAX_LVL"); 
        case RFP_SRC_PORT234_TT_FREQ          : return ("RFP_SRC_PORT234_TT_FREQ"); 
        case RFP_SRC_PORT234_TT_LVL           : return ("RFP_SRC_PORT234_TT_LVL"); 
        case RFP_SRC_PORT234_TT_MAX_LVL       : return ("RFP_SRC_PORT234_TT_MAX_LVL"); 
        case RFP_AUX_SRC_PORT_FREQ            : return ("RFP_AUX_SRC_PORT_FREQ"); 
        case RFP_AUX_SRC_PORT_LVL             : return ("RFP_AUX_SRC_PORT_LVL"); 
        case RFP_AUX_SRC_PORT_MAX_LVL         : return ("RFP_AUX_SRC_PORT_MAX_LVL"); 
        case RFP_MEASURE_PORT_LO_FREQ         : return ("RFP_MEASURE_PORT_LO_FREQ"); 
        case RFP_MEASURE_PORT_LO_LVL          : return ("RFP_MEASURE_PORT_LO_LVL"); 
        case RFP_MEASURE_PORT_LO_MAX_LVL      : return ("RFP_MEASURE_PORT_LO_MAX_LVL"); 
        case RFP_MEASURE_PORT_HI_FREQ         : return ("RFP_MEASURE_PORT_HI_FREQ"); 
        case RFP_MEASURE_PORT_HI_LVL          : return ("RFP_MEASURE_PORT_HI_LVL"); 
        case RFP_MEASURE_PORT_HI_MAX_LVL      : return ("RFP_MEASURE_PORT_HI_MAX_LVL"); 
        case RFP_MEASURE_HI_ULTIMATE_LVL      : return ("RFP_MEASURE_HI_ULTIMATE_LVL"); 
        case RFP_FREQ_OUTSIDE_CAL_RANGE       : return ("RFP_FREQ_OUTSIDE_CAL_RANGE"); 
        case RFP_SW_FAULT                     : return ("RFP_SW_FAULT"); 
        case RFP_INVALID_PORT_DATA            : return ("RFP_INVALID_PORT_DATA"); 
        case RFP_GPIB_ERROR_BIT               : return ("RFP_GPIB_ERROR_BIT"); 
        case RFP_GPIB_TIMEOUT                 : return ("RFP_GPIB_TIMEOUT"); 
        case RFP_GPIB_RD_STATUS0_ERR          : return ("RFP_GPIB_RD_STATUS0_ERR"); 
        case RFP_GPIB_ILLEGAL_CHANNEL         : return ("RFP_GPIB_ILLEGAL_CHANNEL"); 
        case RFP_RF_GENERATOR_NOT_AVAIL       : return ("RFP_RF_GENERATOR_NOT_AVAIL"); 
        case RFP_RF_GENERATOR_BUSY            : return ("RFP_RF_GENERATOR_BUSY"); 
        case RFP_PORT_BUSY                    : return ("RFP_PORT_BUSY"); 
        case RFP_LO_IN_USE                    : return ("RFP_LO_IN_USE"); 
        case RFP_LO_IS_MEASURE                : return ("RFP_LO_IS_MEASURE"); 
        case RFP_LO_IS_SOURCE                 : return ("RFP_LO_IS_SOURCE"); 
        case RFP_CANT_FIND_VALID_ATTEN_PATH   : return ("RFP_CANT_FIND_VALID_ATTEN_PATH"); 
        case RFP_LEVEL_HIGHER_THAN_LIMIT      : return ("RFP_LEVEL_HIGHER_THAN_LIMIT"); 
        case RFP_FREQ_TOO_HIGH_FOR_PATH       : return ("RFP_FREQ_TOO_HIGH_FOR_PATH"); 
        case RFP_FREQ_TOO_LOW_FOR_PATH        : return ("RFP_FREQ_TOO_LOW_FOR_PATH"); 
        case RFP_FREQ_TOO_LOW_FOR_GEN         : return ("RFP_FREQ_TOO_LOW_FOR_GEN"); 
        case RFP_FREQ_TOO_HIGH_FOR_GEN        : return ("RFP_FREQ_TOO_HIGH_FOR_GEN"); 
        case RFP_LEVEL_TOO_LOW_FOR_GEN        : return ("RFP_LEVEL_TOO_LOW_FOR_GEN"); 
        case RFP_LEVEL_TOO_HIGH_FOR_GEN       : return ("RFP_LEVEL_TOO_HIGH_FOR_GEN"); 
        case RFP_MEAS_AND_MEAS_SETUP_DISAGREE : return ("RFP_MEAS_AND_MEAS_SETUP_DISAGREE"); 
        case RFP_MEAS_AND_MEAS_PORT_DISAGREE  : return ("RFP_MEAS_AND_MEAS_PORT_DISAGREE"); 
        case RFP_TOO_MANY_DATA_PTS_REQUESTED  : return ("RFP_TOO_MANY_DATA_PTS_REQUESTED"); 
        case RFP_INVALID_ATTEN_PATH_SPECIFIED : return ("RFP_INVALID_ATTEN_PATH_SPECIFIED"); 
        case RFP_FVM_ILLEGAL_FOR_THIS_RESBW   : return ("RFP_FVM_ILLEGAL_FOR_THIS_RESBW"); 
        case RFP_NOT_ENOUGH_ROOM_TO_WRITE_TAB : return ("RFP_NOT_ENOUGH_ROOM_TO_WRITE_TAB"); 
        case RFP_NOT_ENOUGH_ROOM_TO_READ_TAB  : return ("RFP_NOT_ENOUGH_ROOM_TO_READ_TAB"); 
        case RFP_NO_CALFACTORS_TO_SEARCH      : return ("RFP_NO_CALFACTORS_TO_SEARCH"); 
        case RFP_NO_GEN_CALFACTORS_TO_SEARCH  : return ("RFP_NO_GEN_CALFACTORS_TO_SEARCH"); 
        case RFP_DUPLICATE_CAL_FREQ           : return ("RFP_DUPLICATE_CAL_FREQ"); 
        case RFP_MEMORY_ERROR                 : return ("RFP_MEMORY_ERROR"); 
        case RFP_CAN_ONLY_DO_ONE_TAB          : return ("RFP_CAN_ONLY_DO_ONE_TAB"); 
        case RFP_INVALID_PIN_DATA             : return ("RFP_INVALID_PIN_DATA"); 
        case RFP_BAD_FLASH_CHECKSUM           : return ("RFP_BAD_FLASH_CHECKSUM"); 
        case RFP_MEAS_PATH_MISMATCH           : return ("RFP_MEAS_PATH_MISMATCH"); 
        case RFP_PORT_NOT_CONNECTED           : return ("RFP_PORT_NOT_CONNECTED"); 
        case RFP_SQA_SELF_TEST_FAILURE        : return ("RFP_SQA_SELF_TEST_FAILURE"); 
        case RFP_THIS_FREQ_NOT_CALIBRATED     : return ("RFP_THIS_FREQ_NOT_CALIBRATED"); 
        case RFP_BAD_ERROR_INDEX              : return ("RFP_BAD_ERROR_INDEX"); 
        case RFP_BAD_SRC_PATH_TYPE            : return ("RFP_BAD_SRC_PATH_TYPE"); 
        case RFP_BAD_REAL_IMAG_TYPE           : return ("RFP_BAD_REAL_IMAG_TYPE"); 
        case RFP_BAD_FAST_MODE_LEVEL_RANGE    : return ("RFP_BAD_FAST_MODE_LEVEL_RANGE"); 
        case RFP_BAD_FAST_MODE_LEVEL_VALUE    : return ("RFP_BAD_FAST_MODE_LEVEL_VALUE"); 
        case RFP_GENS_HAVE_DIFFERENT_MODES    : return ("RFP_GENS_HAVE_DIFFERENT_MODES"); 
        case RFP_MODULE_0_STILL_CONNECTED     : return ("RFP_MODULE_0_STILL_CONNECTED"); 
        case RFP_MODULE_1_STILL_CONNECTED     : return ("RFP_MODULE_1_STILL_CONNECTED"); 
        case RFP_MODULE_2_STILL_CONNECTED     : return ("RFP_MODULE_2_STILL_CONNECTED"); 
        case RFP_MODULE_3_STILL_CONNECTED     : return ("RFP_MODULE_3_STILL_CONNECTED"); 
        case RFP_GENERATOR_STATUS_ERROR       : return ("RFP_GENERATOR_STATUS_ERROR"); 
        case RFP_BASELINE_0_HW_REQD           : return ("RFP_BASELINE_0_HW_REQD"); 
        case RFP_BASELINE_1_HW_REQD           : return ("RFP_BASELINE_1_HW_REQD"); 
        case RFP_BASELINE_2_HW_REQD           : return ("RFP_BASELINE_2_HW_REQD"); 
        case RFP_BASELINE_3_HW_REQD           : return ("RFP_BASELINE_3_HW_REQD"); 
        case RFP_BASELINE_4_HW_REQD           : return ("RFP_BASELINE_4_HW_REQD"); 
        case RFP_BASELINE_5_HW_REQD           : return ("RFP_BASELINE_5_HW_REQD"); 
        case RFP_MOD_DEPTH_OUT_OF_RANGE       : return ("RFP_MOD_DEPTH_OUT_OF_RANGE"); 
        case RFP_MOD_FREQ_OUT_OF_RANGE        : return ("RFP_MOD_FREQ_OUT_OF_RANGE"); 
        case RFP_MOD_UNSUPPORTED_CONNECTION   : return ("RFP_MOD_UNSUPPORTED_CONNECTION"); 
        case RFP_TWOPORT_CALFACTOR_REQD       : return ("RFP_TWOPORT_CALFACTOR_REQD"); 
        case RFP_BAD_CALFACTOR_TYPE           : return ("RFP_BAD_CALFACTOR_TYPE"); 
        case RFP_BAD_IF_FREQ                  : return ("RFP_BAD_IF_FREQ"); 
        case RFP_BAD_DIVIDER                  : return ("RFP_BAD_DIVIDER"); 
        case RFP_BAD_SAMPLES                  : return ("RFP_BAD_SAMPLES"); 
        case RFP_OFF_MOD_IS_NOT_ADDABLE       : return ("RFP_OFF_MOD_IS_NOT_ADDABLE"); 
        case RFP_MOD_ALREADY_SET_ON_A_GEN     : return ("RFP_MOD_ALREADY_SET_ON_A_GEN"); 
        case RFP_AM_MOD_ALREADY_SET_ON_A_GEN  : return ("RFP_AM_MOD_ALREADY_SET_ON_A_GEN"); 
        case RFP_CANT_FIND_VALID_MOD_RULE     : return ("RFP_CANT_FIND_VALID_MOD_RULE"); 
        case RFP_PORT_IS_NOT_SOURCE           : return ("RFP_PORT_IS_NOT_SOURCE"); 
        case RFP_PORT_IS_NOT_AM_INTERNAL      : return ("RFP_PORT_IS_NOT_AM_INTERNAL"); 
        case RFP_PORT_IS_NOT_AM_EXTERNAL      : return ("RFP_PORT_IS_NOT_AM_EXTERNAL"); 
        case RFP_PORT_IS_NOT_TWOTONE          : return ("RFP_PORT_IS_NOT_TWOTONE"); 
        case RFP_PORT_IS_NOT_ONETONE          : return ("RFP_PORT_IS_NOT_ONETONE"); 
        case RFP_LOCAL_DATA_MISMATCH          : return ("RFP_LOCAL_DATA_MISMATCH"); 
        case RFP_INVALID_LCL_MEAS_VAR         : return ("RFP_INVALID_LCL_MEAS_VAR"); 
        case RFP_NOT_CONNECTED_TO_INCI        : return ("RFP_NOT_CONNECTED_TO_INCI"); 
        case RFP_NOT_CONNECTED_TO_REFL        : return ("RFP_NOT_CONNECTED_TO_REFL"); 
        case RFP_NOT_CONNECTED_TO_SCALAR      : return ("RFP_NOT_CONNECTED_TO_SCALAR"); 
        case RFP_TWOPORT_CALS_NEED_12_TERMS   : return ("RFP_TWOPORT_CALS_NEED_12_TERMS"); 
        case RFP_BAD_CALFACTOR_NAME           : return ("RFP_BAD_CALFACTOR_NAME"); 
        case RFP_BAD_NUM_CALFACTOR_PARAMS     : return ("RFP_BAD_NUM_CALFACTOR_PARAMS"); 
        case RFP_BAD_TYPE_CALFACTOR_PARAM     : return ("RFP_BAD_TYPE_CALFACTOR_PARAM"); 
        case RFP_TWOPORT_PORTS_ON_DIFF_MODS   : return ("RFP_TWOPORT_PORTS_ON_DIFF_MODS"); 
        case RFP_CANT_SRC_LO_WITHOUT_AUX      : return ("RFP_CANT_SRC_LO_WITHOUT_AUX"); 
        case RFP_RF_GEN_CANT_CONTROL_PHASE    : return ("RFP_RF_GEN_CANT_CONTROL_PHASE"); 
        case RFP_AUX_GEN_CANT_CONTROL_PHASE   : return ("RFP_AUX_GEN_CANT_CONTROL_PHASE"); 
        case RFP_GEN_IS_NOT_CONNECTED         : return ("RFP_GEN_IS_NOT_CONNECTED"); 
        case RFP_RF_GEN_IS_NOT_CONNECTED      : return ("RFP_RF_GEN_IS_NOT_CONNECTED"); 
        case RFP_AUX_GEN_IS_NOT_CONNECTED     : return ("RFP_AUX_GEN_IS_NOT_CONNECTED"); 
        case RFP_PA_UNSUPPORTED_MODE          : return ("RFP_PA_UNSUPPORTED_MODE"); 
        case RFP_ILLEGAL_TIMER_PERIOD         : return ("RFP_ILLEGAL_TIMER_PERIOD"); 
        case RFP_ILLEGAL_ALARM_STS_CODE       : return ("RFP_ILLEGAL_ALARM_STS_CODE"); 
        case RFP_BAD_TIMEOUT_VAL              : return ("RFP_BAD_TIMEOUT_VAL"); 
        case RFP_SINGLE_PORT_ONLY             : return ("RFP_SINGLE_PORT_ONLY"); 
        case RFP_TWOTONE_LEVELS               : return ("RFP_TWOTONE_LEVELS"); 
        case RFP_TWOTONE_FREQS                : return ("RFP_TWOTONE_FREQS"); 
        case RFP_TWOTONE_MAXLEVELS            : return ("RFP_TWOTONE_MAXLEVELS"); 
        case RFP_MAX_LEVEL_CANT_BE_USED       : return ("RFP_MAX_LEVEL_CANT_BE_USED"); 
        case RFP_GEN_LEVEL_TOO_LOW            : return ("RFP_GEN_LEVEL_TOO_LOW"); 
        case RFP_OUTPUT_NEAR_1DB_COMP         : return ("RFP_OUTPUT_NEAR_1DB_COMP"); 
        case RFP_NESTED_EVENTS                : return ("RFP_NESTED_EVENTS"); 
        case RFP_INTR_HANDLER_NOT_INIT        : return ("RFP_INTR_HANDLER_NOT_INIT"); 
        case RFP_WATCHDOG_TIMEOUT             : return ("RFP_WATCHDOG_TIMEOUT"); 
        case RFP_MANY_USE_STATES              : return ("RFP_MANY_USE_STATES"); 
        case RFP_LARGE_USE_MEM                : return ("RFP_LARGE_USE_MEM"); 
        case RFP_MEAS_INT_ALARM               : return ("RFP_MEAS_INT_ALARM"); 
        case RFP_BAD_MEAS_MODE                : return ("RFP_BAD_MEAS_MODE"); 
        case RFP_BAD_LCL_VAR_NUM              : return ("RFP_BAD_LCL_VAR_NUM"); 
        case RFP_EEROM_CAL_LOAD_FAILED        : return ("RFP_EEROM_CAL_LOAD_FAILED"); 
        case RFP_NO_MORE_STORED_STATES        : return ("RFP_NO_MORE_STORED_STATES"); 
        case RFP_NO_STATE_STORED              : return ("RFP_NO_STATE_STORED"); 
        case RFP_INTERNAL_GPIB_FAILURE        : return ("RFP_INTERNAL_GPIB_FAILURE"); 

        /* from include/rfmp_sts.blt.h */
        case RFMP_BAD_EVENT                   : return ("RFMP_BAD_EVENT"); 
        case RFMP_BAD_NORMAL_MODE             : return ("RFMP_BAD_NORMAL_MODE"); 
        case RFMP_BAD_COMMAND                 : return ("RFMP_BAD_COMMAND"); 
        case RFMP_BAD_COOKIE                  : return ("RFMP_BAD_COOKIE"); 
        case RFMP_BAD_OPCODE_FOUND            : return ("RFMP_BAD_OPCODE_FOUND"); 
        case RFMP_BAD_HANDSHAKE               : return ("RFMP_BAD_HANDSHAKE"); 
        case RFMP_PANIC                       : return ("RFMP_PANIC"); 
        case RFMP_BAD_BANK                    : return ("RFMP_BAD_BANK"); 
        case RFMP_PM_EVENT_FAIL               : return ("RFMP_PM_EVENT_FAIL"); 
        case RFMP_BAD_LCL_VAR                 : return ("RFMP_BAD_LCL_VAR"); 
        case RFMP_BAD_LCL_LST                 : return ("RFMP_BAD_LCL_LST"); 
        case RFMP_BAD_STORED_STATE            : return ("RFMP_BAD_STORED_STATE"); 
        case RFMP_ALARMED_STATE               : return ("RFMP_ALARMED_STATE"); 
        case RFMP_BAD_ADDRESS                 : return ("RFMP_BAD_ADDRESS"); 
        case RFMP_BAD_LIST2                   : return ("RFMP_BAD_LIST2"); 
        case RFMP_ILLEGAL_TIMER_READ          : return ("RFMP_ILLEGAL_TIMER_READ"); 
        case RFMP_OUT_OF_MEMORY               : return ("RFMP_OUT_OF_MEMORY"); 
        case RFMP_BUS_ERROR                   : return ("RFMP_BUS_ERROR"); 
        case RFMP_ADR_ERROR                   : return ("RFMP_ADR_ERROR"); 
        case RFMP_NO_ACTIVE_HEAD              : return ("RFMP_NO_ACTIVE_HEAD"); 
        case RFMP_BAD_USE_STATES              : return ("RFMP_BAD_USE_STATES"); 
        case RFMP_BAD_USE_DYN_MEM             : return ("RFMP_BAD_USE_DYN_MEM"); 
        case RFMP_MATH_OVERFLOW               : return ("RFMP_MATH_OVERFLOW"); 
        case RFMP_MATH_UNDERFLOW              : return ("RFMP_MATH_UNDERFLOW"); 
        case RFMP_LOGIC_ERR                   : return ("RFMP_LOGIC_ERR"); 
        case RFMP_FAST_FFT_NO_SINE_TABLES     : return ("RFMP_FAST_FFT_NO_SINE_TABLES"); 
        case RFMP_FFT_BAD_LENGTH              : return ("RFMP_FFT_BAD_LENGTH"); 
        case RFMP_BAD_HEAD_NUMBER             : return ("RFMP_BAD_HEAD_NUMBER"); 
        case RFMP_BAD_IU_NAME                 : return ("RFMP_BAD_IU_NAME"); 
        case RFMP_STRING_TOO_LONG             : return ("RFMP_STRING_TOO_LONG"); 
        case RFMP_BASELINE_OVERFLOW           : return ("RFMP_BASELINE_OVERFLOW"); 
        case RFMP_BAD_GB_DATA                 : return ("RFMP_BAD_GB_DATA"); 
        case RFMP_BAD_LCL_VAR_MAX             : return ("RFMP_BAD_LCL_VAR_MAX"); 
        case RFMP_INVALID_LCL_VAR             : return ("RFMP_INVALID_LCL_VAR"); 
        case RFMP_BAD_CAL_FACTOR_OFFSET       : return ("RFMP_BAD_CAL_FACTOR_OFFSET"); 
        case RFMP_MATH_BAD_FP_OPER            : return ("RFMP_MATH_BAD_FP_OPER"); 
        case RFMP_MATH_DIV_BY_ZERO            : return ("RFMP_MATH_DIV_BY_ZERO"); 
        case RFMP_MATH_BAD_LOG_RNG            : return ("RFMP_MATH_BAD_LOG_RNG"); 
        case RFMP_LCL_VAR_DEPTH_EXCEEDED      : return ("RFMP_LCL_VAR_DEPTH_EXCEEDED"); 
        case RFMP_UNEXPECTED_ERROR            : return ("RFMP_UNEXPECTED_ERROR"); 
        case RFMP_NUM_SRC_FREQ_DATA           : return ("RFMP_NUM_SRC_FREQ_DATA"); 
        case RFMP_NUM_SRC_LVL_DATA            : return ("RFMP_NUM_SRC_LVL_DATA"); 
        case RFMP_NUM_SRC_MAX_LVL_DATA        : return ("RFMP_NUM_SRC_MAX_LVL_DATA"); 
        case RFMP_BAD_FREQ_VALUE              : return ("RFMP_BAD_FREQ_VALUE"); 
        case RFMP_BAD_LVL_VALUE               : return ("RFMP_BAD_LVL_VALUE"); 
        case RFMP_BAD_MAX_LVL_VALUE           : return ("RFMP_BAD_MAX_LVL_VALUE"); 
        case RFMP_GPIB_WRITE_ERROR            : return ("RFMP_GPIB_WRITE_ERROR"); 
        case RFMP_GPIB_READ_ERROR             : return ("RFMP_GPIB_READ_ERROR"); 
        case RFMP_GPIB_INIT_ERROR             : return ("RFMP_GPIB_INIT_ERROR"); 
        case RFMP_BAD_RESBW_VALUE             : return ("RFMP_BAD_RESBW_VALUE"); 
        case RFMP_MEAS_TIMING_ERROR           : return ("RFMP_MEAS_TIMING_ERROR"); 
        case RFMP_INV_MEAS_RANGE              : return ("RFMP_INV_MEAS_RANGE"); 
        case RFMP_MEAS_CW_MISMATCH            : return ("RFMP_MEAS_CW_MISMATCH"); 
        case RFMP_MEAS_RMS_MISMATCH           : return ("RFMP_MEAS_RMS_MISMATCH"); 
        case RFMP_MEAS_FREQ_MISMATCH          : return ("RFMP_MEAS_FREQ_MISMATCH"); 
        case RFMP_MEAS_MAG_MISMATCH           : return ("RFMP_MEAS_MAG_MISMATCH"); 
        case RFMP_MEAS_COMPLEX_MISMATCH       : return ("RFMP_MEAS_COMPLEX_MISMATCH"); 
        case RFMP_MEAS_DOMAIN_MISMATCH        : return ("RFMP_MEAS_DOMAIN_MISMATCH"); 
        case RFMP_MEAS_RATIO_MISMATCH         : return ("RFMP_MEAS_RATIO_MISMATCH"); 
        case RFMP_MEAS_NOISE_MISMATCH         : return ("RFMP_MEAS_NOISE_MISMATCH"); 
        case RFMP_MEAS_FIFO_NOT_EMPTY         : return ("RFMP_MEAS_FIFO_NOT_EMPTY"); 
        case RFMP_MEAS_DATA_LOST              : return ("RFMP_MEAS_DATA_LOST"); 
        case RFMP_INV_SAVE_RAW_DATA           : return ("RFMP_INV_SAVE_RAW_DATA"); 
        case RFMP_INV_SAVE_CONV_DATA          : return ("RFMP_INV_SAVE_CONV_DATA"); 
        case RFMP_READ_SAVE_DEBUG_ONLY        : return ("RFMP_READ_SAVE_DEBUG_ONLY"); 
        case RFMP_BAD_REGISTER_NUMBER         : return ("RFMP_BAD_REGISTER_NUMBER"); 
        case RFMP_BAD_GENERATOR_NUMBER        : return ("RFMP_BAD_GENERATOR_NUMBER"); 
        case RFMP_SRC_PORT1_FREQ              : return ("RFMP_SRC_PORT1_FREQ"); 
        case RFMP_SRC_PORT1_LVL               : return ("RFMP_SRC_PORT1_LVL"); 
        case RFMP_SRC_PORT1_MAX_LVL           : return ("RFMP_SRC_PORT1_MAX_LVL"); 
        case RFMP_SRC_PORT1_TT_FREQ           : return ("RFMP_SRC_PORT1_TT_FREQ"); 
        case RFMP_SRC_PORT1_TT_LVL            : return ("RFMP_SRC_PORT1_TT_LVL"); 
        case RFMP_SRC_PORT1_TT_MAX_LVL        : return ("RFMP_SRC_PORT1_TT_MAX_LVL"); 
        case RFMP_SRC_PORT234_FREQ            : return ("RFMP_SRC_PORT234_FREQ"); 
        case RFMP_SRC_PORT234_LVL             : return ("RFMP_SRC_PORT234_LVL"); 
        case RFMP_SRC_PORT234_MAX_LVL         : return ("RFMP_SRC_PORT234_MAX_LVL"); 
        case RFMP_SRC_PORT234_TT_FREQ         : return ("RFMP_SRC_PORT234_TT_FREQ"); 
        case RFMP_SRC_PORT234_TT_LVL          : return ("RFMP_SRC_PORT234_TT_LVL"); 
        case RFMP_SRC_PORT234_TT_MAX_LVL      : return ("RFMP_SRC_PORT234_TT_MAX_LVL"); 
        case RFMP_AUX_SRC_PORT_FREQ           : return ("RFMP_AUX_SRC_PORT_FREQ"); 
        case RFMP_AUX_SRC_PORT_LVL            : return ("RFMP_AUX_SRC_PORT_LVL"); 
        case RFMP_AUX_SRC_PORT_MAX_LVL        : return ("RFMP_AUX_SRC_PORT_MAX_LVL"); 
        case RFMP_MEASURE_PORT_LO_FREQ        : return ("RFMP_MEASURE_PORT_LO_FREQ"); 
        case RFMP_MEASURE_PORT_LO_LVL         : return ("RFMP_MEASURE_PORT_LO_LVL"); 
        case RFMP_MEASURE_PORT_LO_MAX_LVL     : return ("RFMP_MEASURE_PORT_LO_MAX_LVL"); 
        case RFMP_MEASURE_PORT_HI_FREQ        : return ("RFMP_MEASURE_PORT_HI_FREQ"); 
        case RFMP_MEASURE_PORT_HI_LVL         : return ("RFMP_MEASURE_PORT_HI_LVL"); 
        case RFMP_MEASURE_PORT_HI_MAX_LVL     : return ("RFMP_MEASURE_PORT_HI_MAX_LVL"); 
        case RFMP_MEASURE_HI_ULTIMATE_LVL     : return ("RFMP_MEASURE_HI_ULTIMATE_LVL"); 
        case RFMP_FREQ_OUTSIDE_CAL_RANGE      : return ("RFMP_FREQ_OUTSIDE_CAL_RANGE"); 
        case RFMP_SW_FAULT                    : return ("RFMP_SW_FAULT"); 
        case RFMP_INVALID_PORT_DATA           : return ("RFMP_INVALID_PORT_DATA"); 
        case RFMP_GPIB_ERROR_BIT              : return ("RFMP_GPIB_ERROR_BIT"); 
        case RFMP_GPIB_TIMEOUT                : return ("RFMP_GPIB_TIMEOUT"); 
        case RFMP_GPIB_RD_STATUS0_ERR         : return ("RFMP_GPIB_RD_STATUS0_ERR"); 
        case RFMP_GPIB_ILLEGAL_CHANNEL        : return ("RFMP_GPIB_ILLEGAL_CHANNEL"); 
        case RFMP_RF_GENERATOR_NOT_AVAIL      : return ("RFMP_RF_GENERATOR_NOT_AVAIL"); 
        case RFMP_RF_GENERATOR_BUSY           : return ("RFMP_RF_GENERATOR_BUSY"); 
        case RFMP_PORT_BUSY                   : return ("RFMP_PORT_BUSY"); 
        case RFMP_LO_IN_USE                   : return ("RFMP_LO_IN_USE"); 
        case RFMP_LO_IS_MEASURE               : return ("RFMP_LO_IS_MEASURE"); 
        case RFMP_LO_IS_SOURCE                : return ("RFMP_LO_IS_SOURCE"); 
        case RFMP_CANT_FIND_VALID_ATTEN_PATH  : return ("RFMP_CANT_FIND_VALID_ATTEN_PATH"); 
        case RFMP_LEVEL_HIGHER_THAN_LIMIT     : return ("RFMP_LEVEL_HIGHER_THAN_LIMIT"); 
        case RFMP_FREQ_TOO_HIGH_FOR_PATH      : return ("RFMP_FREQ_TOO_HIGH_FOR_PATH"); 
        case RFMP_FREQ_TOO_LOW_FOR_PATH       : return ("RFMP_FREQ_TOO_LOW_FOR_PATH"); 
        case RFMP_FREQ_TOO_LOW_FOR_GEN        : return ("RFMP_FREQ_TOO_LOW_FOR_GEN"); 
        case RFMP_FREQ_TOO_HIGH_FOR_GEN       : return ("RFMP_FREQ_TOO_HIGH_FOR_GEN"); 
        case RFMP_LEVEL_TOO_LOW_FOR_GEN       : return ("RFMP_LEVEL_TOO_LOW_FOR_GEN"); 
        case RFMP_LEVEL_TOO_HIGH_FOR_GEN      : return ("RFMP_LEVEL_TOO_HIGH_FOR_GEN"); 
        case RFMP_MEAS_AND_MEAS_SETUP_DISAGREE : return ("RFMP_MEAS_AND_MEAS_SETUP_DISAGREE"); 
        case RFMP_MEAS_AND_MEAS_PORT_DISAGREE : return ("RFMP_MEAS_AND_MEAS_PORT_DISAGREE"); 
        case RFMP_TOO_MANY_DATA_PTS_REQUESTED : return ("RFMP_TOO_MANY_DATA_PTS_REQUESTED"); 
        case RFMP_INVALID_ATTEN_PATH_SPECIFIED : return ("RFMP_INVALID_ATTEN_PATH_SPECIFIED"); 
        case RFMP_FVM_ILLEGAL_FOR_THIS_RESBW  : return ("RFMP_FVM_ILLEGAL_FOR_THIS_RESBW"); 
        case RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB : return ("RFMP_NOT_ENOUGH_ROOM_TO_WRITE_TAB"); 
        case RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB : return ("RFMP_NOT_ENOUGH_ROOM_TO_READ_TAB"); 
        case RFMP_NO_CALFACTORS_TO_SEARCH     : return ("RFMP_NO_CALFACTORS_TO_SEARCH"); 
        case RFMP_NO_GEN_CALFACTORS_TO_SEARCH : return ("RFMP_NO_GEN_CALFACTORS_TO_SEARCH"); 
        case RFMP_DUPLICATE_CAL_FREQ          : return ("RFMP_DUPLICATE_CAL_FREQ"); 
        case RFMP_MEMORY_ERROR                : return ("RFMP_MEMORY_ERROR"); 
        case RFMP_CAN_ONLY_DO_ONE_TAB         : return ("RFMP_CAN_ONLY_DO_ONE_TAB"); 
        case RFMP_INVALID_PIN_DATA            : return ("RFMP_INVALID_PIN_DATA"); 
        case RFMP_BAD_FLASH_CHECKSUM          : return ("RFMP_BAD_FLASH_CHECKSUM"); 
        case RFMP_MEAS_PATH_MISMATCH          : return ("RFMP_MEAS_PATH_MISMATCH"); 
        case RFMP_PORT_NOT_CONNECTED          : return ("RFMP_PORT_NOT_CONNECTED"); 
        case RFMP_SQA_SELF_TEST_FAILURE       : return ("RFMP_SQA_SELF_TEST_FAILURE"); 
        case RFMP_THIS_FREQ_NOT_CALIBRATED    : return ("RFMP_THIS_FREQ_NOT_CALIBRATED"); 
        case RFMP_BAD_ERROR_INDEX             : return ("RFMP_BAD_ERROR_INDEX"); 
        case RFMP_BAD_SRC_PATH_TYPE           : return ("RFMP_BAD_SRC_PATH_TYPE"); 
        case RFMP_BAD_REAL_IMAG_TYPE          : return ("RFMP_BAD_REAL_IMAG_TYPE"); 
        case RFMP_BAD_FAST_MODE_LEVEL_RANGE   : return ("RFMP_BAD_FAST_MODE_LEVEL_RANGE"); 
        case RFMP_BAD_FAST_MODE_LEVEL_VALUE   : return ("RFMP_BAD_FAST_MODE_LEVEL_VALUE"); 
        case RFMP_GENS_HAVE_DIFFERENT_MODES   : return ("RFMP_GENS_HAVE_DIFFERENT_MODES"); 
        case RFMP_MODULE_0_STILL_CONNECTED    : return ("RFMP_MODULE_0_STILL_CONNECTED"); 
        case RFMP_MODULE_1_STILL_CONNECTED    : return ("RFMP_MODULE_1_STILL_CONNECTED"); 
        case RFMP_MODULE_2_STILL_CONNECTED    : return ("RFMP_MODULE_2_STILL_CONNECTED"); 
        case RFMP_MODULE_3_STILL_CONNECTED    : return ("RFMP_MODULE_3_STILL_CONNECTED"); 
        case RFMP_GENERATOR_STATUS_ERROR      : return ("RFMP_GENERATOR_STATUS_ERROR"); 
        case RFMP_BASELINE_0_HW_REQD          : return ("RFMP_BASELINE_0_HW_REQD"); 
        case RFMP_BASELINE_1_HW_REQD          : return ("RFMP_BASELINE_1_HW_REQD"); 
        case RFMP_BASELINE_2_HW_REQD          : return ("RFMP_BASELINE_2_HW_REQD"); 
        case RFMP_BASELINE_3_HW_REQD          : return ("RFMP_BASELINE_3_HW_REQD"); 
        case RFMP_BASELINE_4_HW_REQD          : return ("RFMP_BASELINE_4_HW_REQD"); 
        case RFMP_BASELINE_5_HW_REQD          : return ("RFMP_BASELINE_5_HW_REQD"); 
        case RFMP_MOD_DEPTH_OUT_OF_RANGE      : return ("RFMP_MOD_DEPTH_OUT_OF_RANGE"); 
        case RFMP_MOD_FREQ_OUT_OF_RANGE       : return ("RFMP_MOD_FREQ_OUT_OF_RANGE"); 
        case RFMP_MOD_UNSUPPORTED_CONNECTION  : return ("RFMP_MOD_UNSUPPORTED_CONNECTION"); 
        case RFMP_TWOPORT_CALFACTOR_REQD      : return ("RFMP_TWOPORT_CALFACTOR_REQD"); 
        case RFMP_BAD_CALFACTOR_TYPE          : return ("RFMP_BAD_CALFACTOR_TYPE"); 
        case RFMP_BAD_IF_FREQ                 : return ("RFMP_BAD_IF_FREQ"); 
        case RFMP_BAD_DIVIDER                 : return ("RFMP_BAD_DIVIDER"); 
        case RFMP_BAD_SAMPLES                 : return ("RFMP_BAD_SAMPLES"); 
        case RFMP_OFF_MOD_IS_NOT_ADDABLE      : return ("RFMP_OFF_MOD_IS_NOT_ADDABLE"); 
        case RFMP_MOD_ALREADY_SET_ON_A_GEN    : return ("RFMP_MOD_ALREADY_SET_ON_A_GEN"); 
        case RFMP_AM_MOD_ALREADY_SET_ON_A_GEN : return ("RFMP_AM_MOD_ALREADY_SET_ON_A_GEN"); 
        case RFMP_CANT_FIND_VALID_MOD_RULE    : return ("RFMP_CANT_FIND_VALID_MOD_RULE"); 
        case RFMP_PORT_IS_NOT_SOURCE          : return ("RFMP_PORT_IS_NOT_SOURCE"); 
        case RFMP_PORT_IS_NOT_AM_INTERNAL     : return ("RFMP_PORT_IS_NOT_AM_INTERNAL"); 
        case RFMP_PORT_IS_NOT_AM_EXTERNAL     : return ("RFMP_PORT_IS_NOT_AM_EXTERNAL"); 
        case RFMP_PORT_IS_NOT_TWOTONE         : return ("RFMP_PORT_IS_NOT_TWOTONE"); 
        case RFMP_PORT_IS_NOT_ONETONE         : return ("RFMP_PORT_IS_NOT_ONETONE"); 
        case RFMP_LOCAL_DATA_MISMATCH         : return ("RFMP_LOCAL_DATA_MISMATCH"); 
        case RFMP_INVALID_LCL_MEAS_VAR        : return ("RFMP_INVALID_LCL_MEAS_VAR"); 
        case RFMP_NOT_CONNECTED_TO_INCI       : return ("RFMP_NOT_CONNECTED_TO_INCI"); 
        case RFMP_NOT_CONNECTED_TO_REFL       : return ("RFMP_NOT_CONNECTED_TO_REFL"); 
        case RFMP_NOT_CONNECTED_TO_SCALAR     : return ("RFMP_NOT_CONNECTED_TO_SCALAR"); 
        case RFMP_TWOPORT_CALS_NEED_12_TERMS  : return ("RFMP_TWOPORT_CALS_NEED_12_TERMS"); 
        case RFMP_MISMATCHED_NUMBER_OF_PORTS  : return ("RFMP_MISMATCHED_NUMBER_OF_PORTS"); 
        case RFMP_CANT_USE_LOCAL_VAR_HERE     : return ("RFMP_CANT_USE_LOCAL_VAR_HERE"); 
        case RFMP_QUAD_SITE_ILLEGAL_VALUE     : return ("RFMP_QUAD_SITE_ILLEGAL_VALUE"); 
        case RFMP_FIFO_IS_EMPTY               : return ("RFMP_FIFO_IS_EMPTY"); 
        case RFMP_FIFO_MEASURE_NOT_COMPLETE   : return ("RFMP_FIFO_MEASURE_NOT_COMPLETE"); 
        case RFMP_BAD_CALFACTOR_NAME          : return ("RFMP_BAD_CALFACTOR_NAME"); 
        case RFMP_BAD_NUM_CALFACTOR_PARAMS    : return ("RFMP_BAD_NUM_CALFACTOR_PARAMS"); 
        case RFMP_BAD_TYPE_CALFACTOR_PARAM    : return ("RFMP_BAD_TYPE_CALFACTOR_PARAM"); 
        case RFMP_TWOPORT_PORTS_ON_DIFF_MODS  : return ("RFMP_TWOPORT_PORTS_ON_DIFF_MODS"); 
        case RFMP_RF_GEN_CANT_CONTROL_PHASE   : return ("RFMP_RF_GEN_CANT_CONTROL_PHASE"); 
        case RFMP_AUX_GEN_CANT_CONTROL_PHASE  : return ("RFMP_AUX_GEN_CANT_CONTROL_PHASE"); 
        case RFMP_GEN_IS_NOT_CONNECTED        : return ("RFMP_GEN_IS_NOT_CONNECTED"); 
        case RFMP_RF_GEN_IS_NOT_CONNECTED     : return ("RFMP_RF_GEN_IS_NOT_CONNECTED"); 
        case RFMP_AUX_GEN_IS_NOT_CONNECTED    : return ("RFMP_AUX_GEN_IS_NOT_CONNECTED"); 
        case RFMP_PA_UNSUPPORTED_MODE         : return ("RFMP_PA_UNSUPPORTED_MODE"); 
        case RFMP_ILLEGAL_TIMER_PERIOD        : return ("RFMP_ILLEGAL_TIMER_PERIOD"); 
        case RFMP_ILLEGAL_ALARM_STS_CODE      : return ("RFMP_ILLEGAL_ALARM_STS_CODE"); 
        case RFMP_BAD_TIMEOUT_VAL             : return ("RFMP_BAD_TIMEOUT_VAL"); 
        case RFMP_SINGLE_PORT_ONLY            : return ("RFMP_SINGLE_PORT_ONLY"); 
        case RFMP_TWOTONE_LEVELS              : return ("RFMP_TWOTONE_LEVELS"); 
        case RFMP_TWOTONE_FREQS               : return ("RFMP_TWOTONE_FREQS"); 
        case RFMP_TWOTONE_MAXLEVELS           : return ("RFMP_TWOTONE_MAXLEVELS"); 
        case RFMP_MAX_LEVEL_CANT_BE_USED      : return ("RFMP_MAX_LEVEL_CANT_BE_USED"); 
        case RFMP_GEN_LEVEL_TOO_LOW           : return ("RFMP_GEN_LEVEL_TOO_LOW"); 
        case RFMP_OUTPUT_NEAR_1DB_COMP        : return ("RFMP_OUTPUT_NEAR_1DB_COMP"); 
        case RFMP_NESTED_EVENTS               : return ("RFMP_NESTED_EVENTS"); 
        case RFMP_INTR_HANDLER_NOT_INIT       : return ("RFMP_INTR_HANDLER_NOT_INIT"); 
        case RFMP_WATCHDOG_TIMEOUT            : return ("RFMP_WATCHDOG_TIMEOUT"); 
        case RFMP_MANY_USE_STATES             : return ("RFMP_MANY_USE_STATES"); 
        case RFMP_LARGE_USE_MEM               : return ("RFMP_LARGE_USE_MEM"); 
        case RFMP_MEAS_INT_ALARM              : return ("RFMP_MEAS_INT_ALARM"); 
        case RFMP_BAD_MEAS_MODE               : return ("RFMP_BAD_MEAS_MODE"); 
        case RFMP_BAD_LCL_VAR_NUM             : return ("RFMP_BAD_LCL_VAR_NUM"); 
        case RFMP_EEROM_CAL_LOAD_FAILED       : return ("RFMP_EEROM_CAL_LOAD_FAILED"); 
        case RFMP_NO_MORE_STORED_STATES       : return ("RFMP_NO_MORE_STORED_STATES"); 
        case RFMP_NO_STATE_STORED             : return ("RFMP_NO_STATE_STORED"); 
        case RFMP_INTERNAL_GPIB_FAILURE       : return ("RFMP_INTERNAL_GPIB_FAILURE"); 

        /* from include/rfmp_quad_port_sts.blt.h */
        case RFMP_QUAD_PORT_BAD_EVENT         : return ("RFMP_QUAD_PORT_BAD_EVENT"); 
        case RFMP_QUAD_PORT_BAD_NORMAL_MODE   : return ("RFMP_QUAD_PORT_BAD_NORMAL_MODE"); 
        case RFMP_QUAD_PORT_BAD_COMMAND       : return ("RFMP_QUAD_PORT_BAD_COMMAND"); 
        case RFMP_QUAD_PORT_BAD_COOKIE        : return ("RFMP_QUAD_PORT_BAD_COOKIE"); 
        case RFMP_QUAD_PORT_BAD_OPCODE_FOUND  : return ("RFMP_QUAD_PORT_BAD_OPCODE_FOUND"); 
        case RFMP_QUAD_PORT_BAD_HANDSHAKE     : return ("RFMP_QUAD_PORT_BAD_HANDSHAKE"); 
        case RFMP_QUAD_PORT_PANIC             : return ("RFMP_QUAD_PORT_PANIC"); 
        case RFMP_QUAD_PORT_BAD_BANK          : return ("RFMP_QUAD_PORT_BAD_BANK"); 
        case RFMP_QUAD_PORT_PM_EVENT_FAIL     : return ("RFMP_QUAD_PORT_PM_EVENT_FAIL"); 
        case RFMP_QUAD_PORT_BAD_LCL_VAR       : return ("RFMP_QUAD_PORT_BAD_LCL_VAR"); 
        case RFMP_QUAD_PORT_BAD_LCL_LST       : return ("RFMP_QUAD_PORT_BAD_LCL_LST"); 
        case RFMP_QUAD_PORT_BAD_STORED_STATE  : return ("RFMP_QUAD_PORT_BAD_STORED_STATE"); 
        case RFMP_QUAD_PORT_ALARMED_STATE     : return ("RFMP_QUAD_PORT_ALARMED_STATE"); 
        case RFMP_QUAD_PORT_BAD_ADDRESS       : return ("RFMP_QUAD_PORT_BAD_ADDRESS"); 
        case RFMP_QUAD_PORT_BAD_LIST2         : return ("RFMP_QUAD_PORT_BAD_LIST2"); 
        case RFMP_QUAD_PORT_ILLEGAL_TIMER_READ : return ("RFMP_QUAD_PORT_ILLEGAL_TIMER_READ"); 
        case RFMP_QUAD_PORT_OUT_OF_MEMORY     : return ("RFMP_QUAD_PORT_OUT_OF_MEMORY"); 
        case RFMP_QUAD_PORT_BUS_ERROR         : return ("RFMP_QUAD_PORT_BUS_ERROR"); 
        case RFMP_QUAD_PORT_ADR_ERROR         : return ("RFMP_QUAD_PORT_ADR_ERROR"); 
        case RFMP_QUAD_PORT_NO_ACTIVE_HEAD    : return ("RFMP_QUAD_PORT_NO_ACTIVE_HEAD"); 
        case RFMP_QUAD_PORT_BAD_USE_STATES    : return ("RFMP_QUAD_PORT_BAD_USE_STATES"); 
        case RFMP_QUAD_PORT_BAD_USE_DYN_MEM   : return ("RFMP_QUAD_PORT_BAD_USE_DYN_MEM"); 
        case RFMP_QUAD_PORT_MATH_OVERFLOW     : return ("RFMP_QUAD_PORT_MATH_OVERFLOW"); 
        case RFMP_QUAD_PORT_MATH_UNDERFLOW    : return ("RFMP_QUAD_PORT_MATH_UNDERFLOW"); 
        case RFMP_QUAD_PORT_LOGIC_ERR         : return ("RFMP_QUAD_PORT_LOGIC_ERR"); 
        case RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES : return ("RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES"); 
        case RFMP_QUAD_PORT_FFT_BAD_LENGTH    : return ("RFMP_QUAD_PORT_FFT_BAD_LENGTH"); 
        case RFMP_QUAD_PORT_BAD_HEAD_NUMBER   : return ("RFMP_QUAD_PORT_BAD_HEAD_NUMBER"); 
        case RFMP_QUAD_PORT_BAD_IU_NAME       : return ("RFMP_QUAD_PORT_BAD_IU_NAME"); 
        case RFMP_QUAD_PORT_STRING_TOO_LONG   : return ("RFMP_QUAD_PORT_STRING_TOO_LONG"); 
        case RFMP_QUAD_PORT_BASELINE_OVERFLOW : return ("RFMP_QUAD_PORT_BASELINE_OVERFLOW"); 
        case RFMP_QUAD_PORT_RFMP_NOT_PRESENT  : return ("RFMP_QUAD_PORT_RFMP_NOT_PRESENT"); 
        case RFMP_QUAD_PORT_SW_INTERNAL_ERROR : return ("RFMP_QUAD_PORT_SW_INTERNAL_ERROR"); 
        case RFMP_QUAD_PORT_BAD_MODULE_VALUE  : return ("RFMP_QUAD_PORT_BAD_MODULE_VALUE"); 
        case RFMP_QUAD_PORT_BAD_SITE_VALUE    : return ("RFMP_QUAD_PORT_BAD_SITE_VALUE"); 
        case RFMP_QUAD_PORT_BAD_OFFSET_VALUE  : return ("RFMP_QUAD_PORT_BAD_OFFSET_VALUE"); 
        case RFMP_QUAD_PORT_BAD_CHAN_NUMBER   : return ("RFMP_QUAD_PORT_BAD_CHAN_NUMBER"); 
        case RFMP_QUAD_PORT_BAD_GAIN_VAL      : return ("RFMP_QUAD_PORT_BAD_GAIN_VAL"); 
        case RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL : return ("RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL"); 
        case RFMP_QUAD_PORT_ILLEGAL_TIMER_PERIOD : return ("RFMP_QUAD_PORT_ILLEGAL_TIMER_PERIOD"); 
        case RFMP_QUAD_PORT_ILLEGAL_ALARM_STS_CODE : return ("RFMP_QUAD_PORT_ILLEGAL_ALARM_STS_CODE"); 
        case RFMP_QUAD_PORT_NESTED_EVENTS     : return ("RFMP_QUAD_PORT_NESTED_EVENTS"); 
        case RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT : return ("RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT"); 
        case RFMP_QUAD_PORT_WATCHDOG_TIMEOUT  : return ("RFMP_QUAD_PORT_WATCHDOG_TIMEOUT"); 
        case RFMP_QUAD_PORT_MANY_USE_STATES   : return ("RFMP_QUAD_PORT_MANY_USE_STATES"); 
        case RFMP_QUAD_PORT_LARGE_USE_MEM     : return ("RFMP_QUAD_PORT_LARGE_USE_MEM"); 

        /* from include/ta_sts.h */
        case ARCHIVE_FILE_NOT_FOUND          : return ("ARCHIVE_FILE_NOT_FOUND"); 
        case ARCHIVE_CANT_CREATE_SPOOL       : return ("ARCHIVE_CANT_CREATE_SPOOL"); 
        case ARCHIVE_CANT_ACCESS_SPOOL       : return ("ARCHIVE_CANT_ACCESS_SPOOL"); 
        case ARCHIVE_CANT_COPY               : return ("ARCHIVE_CANT_COPY"); 
        case ARCHIVE_DISABLED                : return ("ARCHIVE_DISABLED"); 
        case ARCHIVE_PFX_DOESNT_MATCH        : return ("ARCHIVE_PFX_DOESNT_MATCH"); 
        case ARCHIVE_CANT_ADD_LOG_LINE       : return ("ARCHIVE_CANT_ADD_LOG_LINE"); 

        /* from include/mclk_sts.h */
        case MCLK_BAD_SRC             : return ("MCLK_BAD_SRC"); 
        case MCLK_BAD_READ            : return ("MCLK_BAD_READ"); 
        case MCLK_BAD_STATE_SIZE      : return ("MCLK_BAD_STATE_SIZE"); 
        case MCLK_BAD_OPCODE          : return ("MCLK_BAD_OPCODE"); 
        case MCLK_FREQ_OUT_OF_RANGE   : return ("MCLK_FREQ_OUT_OF_RANGE"); 
        case MCLK_ZERO_PERIOD         : return ("MCLK_ZERO_PERIOD"); 
        case MCLK_INVALID_PM_DIV      : return ("MCLK_INVALID_PM_DIV"); 
        case MCLK_INVALID_AWS_DIV     : return ("MCLK_INVALID_AWS_DIV"); 
        case MCLK_INVALID_SRC2_DIV    : return ("MCLK_INVALID_SRC2_DIV"); 
        case MCLK_BAD_REGISTER        : return ("MCLK_BAD_REGISTER"); 

        /* from include/awav_sts.h */
        case AWAV_VERSION                 : return ("AWAV_VERSION"); 
        case AWAV_AWAV                    : return ("AWAV_AWAV"); 
        case AWAV_VERSION_NUMBER          : return ("AWAV_VERSION_NUMBER"); 
        case AWAV_SEMICOLUMN              : return ("AWAV_SEMICOLUMN"); 
        case AWAV_DATE                    : return ("AWAV_DATE"); 
        case AWAV_DATE_FORMAT             : return ("AWAV_DATE_FORMAT"); 
        case AWAV_TIME                    : return ("AWAV_TIME"); 
        case AWAV_TIME_FORMAT             : return ("AWAV_TIME_FORMAT"); 
        case AWAV_NAME                    : return ("AWAV_NAME"); 
        case AWAV_EQUAL_SIGN              : return ("AWAV_EQUAL_SIGN"); 
        case AWAV_QUATE                   : return ("AWAV_QUATE"); 
        case AWAV_TYPE                    : return ("AWAV_TYPE"); 
        case AWAV_RRECT                   : return ("AWAV_RRECT"); 
        case AWAV_SIZE                    : return ("AWAV_SIZE"); 
        case AWAV_SIZE_VALUE              : return ("AWAV_SIZE_VALUE"); 
        case AWAV_SAMPLE_INTERVAL         : return ("AWAV_SAMPLE_INTERVAL"); 
        case AWAV_SAMPLE_RATE_VALUE       : return ("AWAV_SAMPLE_RATE_VALUE"); 
        case AWAV_OFFSET                  : return ("AWAV_OFFSET"); 
        case AWAV_OFFSET_VALUE            : return ("AWAV_OFFSET_VALUE"); 
        case AWAV_X_UNITS                 : return ("AWAV_X_UNITS"); 
        case AWAV_Y_UNITS                 : return ("AWAV_Y_UNITS"); 
        case AWAV_PATTERN                 : return ("AWAV_PATTERN"); 
        case AWAV_EXCL                    : return ("AWAV_EXCL"); 
        case AWAV_VALUE                   : return ("AWAV_VALUE"); 
        case AWAV_INVALID_DATA            : return ("AWAV_INVALID_DATA"); 
        case AWAV_ROW_NUMBER              : return ("AWAV_ROW_NUMBER"); 
        case AWAV_PATTERN_END             : return ("AWAV_PATTERN_END"); 

        default:
            sprintf (str, "0x%08x", status);
            return (str);
        }
    }


/*-h- LWORD dsp_status_val (str)
 *
 *      TEXT *str - dsp_msg.status to return value for
 *
 *      dsp_status_val returns the value corresponding to str.
 */

LWORD dsp_status_val(TEXT *str)
    {
    static TOK_DEF t_def = {"", " \t,[]", "\"", ""};

    LWORD       val = STS_OK;
    TOK_LINE    t_line;
    TOK_VAL     token;
    COUNT       typ = 0;
 
    if (*str == '[')        /* Status with a command */
        {
        val = CMD_STS;
        tok_set_line (str, &t_line);
/* 95q4 warning: added a pair of parenthese to the assignment statement */ 
        while ( (typ = tok_str (&t_line, &t_def, &token)) != TOK_EOL)
            { 
            if (streq_nc (token.str, "Q")) 
                val |= QUEUE_WHILE_RUNNING_B; 
            else if (streq_nc (token.str, "F")) 
                val |= FORCE_COMMAND_B; 
            else if (streq_nc (token.str, "L")) 
                val |= LONG_TIMEOUT_B; 
            else 
                return (STS_BAD_STS); 
            } 
        return (val);
        }

    /* from include/status.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "STS_OK"))              return (STS_OK); 
    if (streq_nc (str, "STS_BAD_STS"))             return (STS_BAD_STS); 
    if (streq_nc (str, "STS_BAD_HEAD"))            return (STS_BAD_HEAD); 
    if (streq_nc (str, "STS_EXCESS_DATA"))         return (STS_EXCESS_DATA); 
    if (streq_nc (str, "STS_INSUFFICIENT_DATA"))   return (STS_INSUFFICIENT_DATA); 
    if (streq_nc (str, "STS_BAD_REPLY"))           return (STS_BAD_REPLY); 
    if (streq_nc (str, "STS_NON_DATA_CONT"))       return (STS_NON_DATA_CONT); 
    if (streq_nc (str, "STS_BAD_DATA_FOUND"))      return (STS_BAD_DATA_FOUND); 
    if (streq_nc (str, "STS_SOCK_EOF"))            return (STS_SOCK_EOF); 
    }
    /* from include/tm_alarm.h */
    {
    if (NO);                /* Status with a reply */

    }
    /* from include/cmd_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "CMD_SEND_RUNNING_TP"))     return (CMD_SEND_RUNNING_TP); 
    if (streq_nc (str, "CMD_QUEUE_W_LT"))          return (CMD_QUEUE_W_LT); 
    if (streq_nc (str, "CMD_FORCE_W_LT"))          return (CMD_FORCE_W_LT); 
    if (streq_nc (str, "CMD_FORCE_N_Q_W_LT"))      return (CMD_FORCE_N_Q_W_LT); 
    }
    /* from include/admin_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "ADMIN_CANT_OPEN_FILE"))        return (ADMIN_CANT_OPEN_FILE); 
    if (streq_nc (str, "ADMIN_NO_SRC"))                return (ADMIN_NO_SRC); 
    if (streq_nc (str, "ADMIN_NO_NODE"))               return (ADMIN_NO_NODE); 
    }
    /* from include/ap_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "AP_BAD_EVENT"))                     return (AP_BAD_EVENT); 
    if (streq_nc (str, "AP_BAD_COOKIE"))                    return (AP_BAD_COOKIE); 
    if (streq_nc (str, "AP_BAD_OPCODE_FOUND"))              return (AP_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "AP_BAD_HANDSHAKE"))                 return (AP_BAD_HANDSHAKE); 
    if (streq_nc (str, "AP_PANIC"))                         return (AP_PANIC); 
    if (streq_nc (str, "AP_BAD_BANK"))                      return (AP_BAD_BANK); 
    if (streq_nc (str, "AP_BAD_LCL_VAR"))                   return (AP_BAD_LCL_VAR); 
    if (streq_nc (str, "AP_BAD_LCL_LST"))                   return (AP_BAD_LCL_LST); 
    if (streq_nc (str, "AP_BAD_STORED_STATE"))              return (AP_BAD_STORED_STATE); 
    if (streq_nc (str, "AP_BAD_ADDRESS"))                   return (AP_BAD_ADDRESS); 
    if (streq_nc (str, "AP_BAD_LIST2"))                     return (AP_BAD_LIST2); 
    if (streq_nc (str, "AP_BUS_ERROR"))                     return (AP_BUS_ERROR); 
    if (streq_nc (str, "AP_ADR_ERROR"))                     return (AP_ADR_ERROR); 
    if (streq_nc (str, "AP_NO_ACTIVE_HEAD"))                return (AP_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "AP_BAD_USE_STATES"))                return (AP_BAD_USE_STATES); 
    if (streq_nc (str, "AP_LOGIC_ERR"))                     return (AP_LOGIC_ERR); 
    if (streq_nc (str, "AP_FAST_FFT_NO_SINE_TABLES"))       return (AP_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "AP_FFT_BAD_LENGTH"))                return (AP_FFT_BAD_LENGTH); 
    if (streq_nc (str, "AP_STRING_TOO_LONG"))               return (AP_STRING_TOO_LONG); 
    if (streq_nc (str, "AP_BASELINE_OVERFLOW"))             return (AP_BASELINE_OVERFLOW); 
    if (streq_nc (str, "AP_BAD_GB_DATA"))                   return (AP_BAD_GB_DATA); 
    if (streq_nc (str, "AP_ONLY_CTRL1"))                    return (AP_ONLY_CTRL1); 
    if (streq_nc (str, "AP_BAD_AVERAGE"))                   return (AP_BAD_AVERAGE); 
    if (streq_nc (str, "AP_PINCARD_FAULT"))                 return (AP_PINCARD_FAULT); 
    if (streq_nc (str, "AP_BAD_DPAT_LEN"))                  return (AP_BAD_DPAT_LEN); 
    if (streq_nc (str, "AP_HA_ZERO_AVER"))                  return (AP_HA_ZERO_AVER); 
    if (streq_nc (str, "AP_HA_ZERO_SEC_PASSES"))            return (AP_HA_ZERO_SEC_PASSES); 
    if (streq_nc (str, "AP_BAD_F_ARRAY_SIZE"))              return (AP_BAD_F_ARRAY_SIZE); 
    if (streq_nc (str, "AP_BAD_RANGE_CH"))                  return (AP_BAD_RANGE_CH); 
    if (streq_nc (str, "AP_BAD_F_RANGE"))                   return (AP_BAD_F_RANGE); 
    if (streq_nc (str, "AP_VALUE_OVERRANGE"))               return (AP_VALUE_OVERRANGE); 
    if (streq_nc (str, "AP_BAD_RAIL_VHI"))                  return (AP_BAD_RAIL_VHI); 
    if (streq_nc (str, "AP_BAD_RAIL_VLO"))                  return (AP_BAD_RAIL_VLO); 
    if (streq_nc (str, "AP_BAD_SNS_RLY"))                   return (AP_BAD_SNS_RLY); 
    if (streq_nc (str, "AP_BAD_GRD_RLY"))                   return (AP_BAD_GRD_RLY); 
    if (streq_nc (str, "AP_NESTED_EVENTS"))                 return (AP_NESTED_EVENTS); 
    if (streq_nc (str, "AP_INTR_HANDLER_NOT_INIT"))         return (AP_INTR_HANDLER_NOT_INIT); 
    if (streq_nc (str, "AP_DUP_CHAN_ID"))                   return (AP_DUP_CHAN_ID); 
    if (streq_nc (str, "AP_HA_RANGE"))                      return (AP_HA_RANGE); 
    }
    /* from include/dlog_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "DLOG_ERROR"))              return (DLOG_ERROR); 
    if (streq_nc (str, "DLOG_ALREADY_EXISTS"))     return (DLOG_ALREADY_EXISTS); 
    if (streq_nc (str, "DLOG_BOF_ERROR"))          return (DLOG_BOF_ERROR); 
    if (streq_nc (str, "DLOG_DIR_NOT_FOUND"))      return (DLOG_DIR_NOT_FOUND); 
    if (streq_nc (str, "DLOG_END_OF_FILE"))        return (DLOG_END_OF_FILE); 
    if (streq_nc (str, "DLOG_NEVER_CLOSED"))       return (DLOG_NEVER_CLOSED); 
    if (streq_nc (str, "DLOG_NO_RIGHTS"))          return (DLOG_NO_RIGHTS); 
    if (streq_nc (str, "DLOG_NOT_OPEN"))           return (DLOG_NOT_OPEN); 
    if (streq_nc (str, "DLOG_OCS_NOT_READY"))      return (DLOG_OCS_NOT_READY); 
    if (streq_nc (str, "DLOG_INVALID_ACCESS"))     return (DLOG_INVALID_ACCESS); 
    if (streq_nc (str, "DLOG_STR_TOO_LONG"))       return (DLOG_STR_TOO_LONG); 
    if (streq_nc (str, "DLOG_INVALID_CHAR"))       return (DLOG_INVALID_CHAR); 
    if (streq_nc (str, "DLOG_ILLEGAL_OP"))         return (DLOG_ILLEGAL_OP); 
    if (streq_nc (str, "DLOG_IN_USE"))             return (DLOG_IN_USE); 
    if (streq_nc (str, "DLOG_ALREADY_REPORTING"))  return (DLOG_ALREADY_REPORTING); 
    if (streq_nc (str, "DLOG_NOT_REPORTING"))      return (DLOG_NOT_REPORTING); 
    if (streq_nc (str, "DLOG_RPT_STUCK_ON"))       return (DLOG_RPT_STUCK_ON); 
    if (streq_nc (str, "DLOG_BAD_SIGNATURE"))      return (DLOG_BAD_SIGNATURE); 
    if (streq_nc (str, "DLOG_OLD_VERSION"))        return (DLOG_OLD_VERSION); 
    if (streq_nc (str, "DLOG_NO_DEF_PR"))          return (DLOG_NO_DEF_PR); 
    if (streq_nc (str, "DLOG_BAD_DQF_DST"))        return (DLOG_BAD_DQF_DST); 
    if (streq_nc (str, "DLOG_KEY_NOT_PRESENT"))    return (DLOG_KEY_NOT_PRESENT); 
    if (streq_nc (str, "DLOG_ERROR_DURING_CLOSE"))      return (DLOG_ERROR_DURING_CLOSE); 
    if (streq_nc (str, "DLOG_ERROR_DURING_READ"))       return (DLOG_ERROR_DURING_READ); 
    if (streq_nc (str, "DLOG_ERROR_DURING_WRITE"))      return (DLOG_ERROR_DURING_WRITE); 
    if (streq_nc (str, "DLOG_NO_DATA_IN_FILE"))         return (DLOG_NO_DATA_IN_FILE); 
    if (streq_nc (str, "DLOG_FILT_PAT_ERR"))            return (DLOG_FILT_PAT_ERR); 
    if (streq_nc (str, "DLOG_SIGN_ERR"))                return (DLOG_SIGN_ERR); 
    if (streq_nc (str, "DLOG_RANGE_SEQ_ERR"))           return (DLOG_RANGE_SEQ_ERR); 
    if (streq_nc (str, "DLOG_RANGE_IN_ERR"))            return (DLOG_RANGE_IN_ERR); 
    if (streq_nc (str, "DLOG_DOT_ERR"))                 return (DLOG_DOT_ERR); 
    if (streq_nc (str, "DLOG_CHANNEL_OUT_OF_RNG"))      return (DLOG_CHANNEL_OUT_OF_RNG); 
    if (streq_nc (str, "DLOG_SITE_OUT_OF_RNG"))         return (DLOG_SITE_OUT_OF_RNG); 
    if (streq_nc (str, "DLOG_CHAN_NOT_IN_SITE1"))       return (DLOG_CHAN_NOT_IN_SITE1); 
    }
    /* from include/dps_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "DPS_BAD_EVENT"))                    return (DPS_BAD_EVENT); 
    if (streq_nc (str, "DPS_BAD_COOKIE"))                   return (DPS_BAD_COOKIE); 
    if (streq_nc (str, "DPS_BAD_OPCODE_FOUND"))             return (DPS_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "DPS_BAD_HANDSHAKE"))                return (DPS_BAD_HANDSHAKE); 
    if (streq_nc (str, "DPS_PANIC"))                        return (DPS_PANIC); 
    if (streq_nc (str, "DPS_BAD_BANK"))                     return (DPS_BAD_BANK); 
    if (streq_nc (str, "DPS_BAD_LCL_VAR"))                  return (DPS_BAD_LCL_VAR); 
    if (streq_nc (str, "DPS_BAD_LCL_LST"))                  return (DPS_BAD_LCL_LST); 
    if (streq_nc (str, "DPS_BAD_STORED_STATE"))             return (DPS_BAD_STORED_STATE); 
    if (streq_nc (str, "DPS_BAD_ADDRESS"))                  return (DPS_BAD_ADDRESS); 
    if (streq_nc (str, "DPS_BAD_LIST2"))                    return (DPS_BAD_LIST2); 
    if (streq_nc (str, "DPS_BUS_ERROR"))                    return (DPS_BUS_ERROR); 
    if (streq_nc (str, "DPS_ADR_ERROR"))                    return (DPS_ADR_ERROR); 
    if (streq_nc (str, "DPS_NO_ACTIVE_HEAD"))               return (DPS_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "DPS_BAD_USE_STATES"))               return (DPS_BAD_USE_STATES); 
    if (streq_nc (str, "DPS_LOGIC_ERR"))                    return (DPS_LOGIC_ERR); 
    if (streq_nc (str, "DPS_FAST_FFT_NO_SINE_TABLES"))      return (DPS_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "DPS_FFT_BAD_LENGTH"))               return (DPS_FFT_BAD_LENGTH); 
    if (streq_nc (str, "DPS_STRING_TOO_LONG"))              return (DPS_STRING_TOO_LONG); 
    if (streq_nc (str, "DPS_BASELINE_OVERFLOW"))            return (DPS_BASELINE_OVERFLOW); 
    if (streq_nc (str, "DPS_ONLY_CTRL1"))                   return (DPS_ONLY_CTRL1); 
    if (streq_nc (str, "DPS_DC100_BAD_CHAN"))               return (DPS_DC100_BAD_CHAN); 
    if (streq_nc (str, "DPS_BAD_AVERAGE"))                  return (DPS_BAD_AVERAGE); 
    if (streq_nc (str, "DPS_BAD_F_ARRAY_SIZE"))             return (DPS_BAD_F_ARRAY_SIZE); 
    if (streq_nc (str, "DPS_BAD_RANGE_CH"))                 return (DPS_BAD_RANGE_CH); 
    if (streq_nc (str, "DPS_BAD_F_RANGE"))                  return (DPS_BAD_F_RANGE); 
    if (streq_nc (str, "DPS_VALUE_OVERRANGE"))              return (DPS_VALUE_OVERRANGE); 
    if (streq_nc (str, "DPS_BAD_RAIL_VHI"))                 return (DPS_BAD_RAIL_VHI); 
    if (streq_nc (str, "DPS_BAD_RAIL_VLO"))                 return (DPS_BAD_RAIL_VLO); 
    if (streq_nc (str, "DPS_BAD_GAIN"))                     return (DPS_BAD_GAIN); 
    if (streq_nc (str, "DPS_DC100_BAD_CAL_RANGE"))          return (DPS_DC100_BAD_CAL_RANGE); 
    if (streq_nc (str, "DPS_DC100_BAD_CAL_VAL"))            return (DPS_DC100_BAD_CAL_VAL); 
    if (streq_nc (str, "DPS_NESTED_EVENTS"))                return (DPS_NESTED_EVENTS); 
    if (streq_nc (str, "DPS_INTR_HANDLER_NOT_INIT"))        return (DPS_INTR_HANDLER_NOT_INIT); 
    if (streq_nc (str, "DPS_DUP_CHAN_ID"))                  return (DPS_DUP_CHAN_ID); 
    if (streq_nc (str, "DPS_DC100_NO_NULL"))                return (DPS_DC100_NO_NULL); 
    if (streq_nc (str, "DPS_DC100_BAD_NULL"))               return (DPS_DC100_BAD_NULL); 
    }
    /* from include/dsp_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "DSP_OBJECT_DOWN"))         return (DSP_OBJECT_DOWN); 
    if (streq_nc (str, "DSP_BAD_OBJECT"))          return (DSP_BAD_OBJECT); 
    if (streq_nc (str, "DSP_BAD_OBJECT_ID"))       return (DSP_BAD_OBJECT_ID); 
    if (streq_nc (str, "DSP_NO_STDIN"))            return (DSP_NO_STDIN); 
    }
    /* from include/ee_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "EE_CRATE_NOT_PRESENT"))            return (EE_CRATE_NOT_PRESENT); 
    if (streq_nc (str, "EE_BOARD_NOT_PRESENT"))            return (EE_BOARD_NOT_PRESENT); 
    if (streq_nc (str, "EE_WRITE_FAILED"))                 return (EE_WRITE_FAILED); 
    if (streq_nc (str, "EE_BAD_TH_CALL"))                  return (EE_BAD_TH_CALL); 
    if (streq_nc (str, "EE_UNKNOWN_CRATE"))                return (EE_UNKNOWN_CRATE); 
    if (streq_nc (str, "EE_UNKNOWN_SLOT"))                 return (EE_UNKNOWN_SLOT); 
    if (streq_nc (str, "EE_LENGTH_NON_POSITIVE"))        return (EE_LENGTH_NON_POSITIVE); 
    if (streq_nc (str, "EE_START_ADDRESS_NEGATIVE"))       return (EE_START_ADDRESS_NEGATIVE); 
    if (streq_nc (str, "EE_OPTION_NEITHER_1_NOR_2"))       return (EE_OPTION_NEITHER_1_NOR_2); 
    if (streq_nc (str, "EE_BOARD_VERSION_GREATER_THAN_2"))   return (EE_BOARD_VERSION_GREATER_THAN_2); 
    if (streq_nc (str, "EE_BOARD_REVISION_GREATER_THAN_2"))   return (EE_BOARD_REVISION_GREATER_THAN_2); 
    if (streq_nc (str, "EE_SERIAL_ALPHA_GREATER_THAN_2"))   return (EE_SERIAL_ALPHA_GREATER_THAN_2); 
    if (streq_nc (str, "EE_LENGTH_GREATER_THAN_ARRAY_LENGTH"))     return (EE_LENGTH_GREATER_THAN_ARRAY_LENGTH); 
    if (streq_nc (str, "EE_START_ADDRESS_INVALID"))       return (EE_START_ADDRESS_INVALID); 
    }
    /* from include/exc_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "EXC_ILL_INT"))             return (EXC_ILL_INT); 
    if (streq_nc (str, "EXC_EBUS_CABLE_INT"))      return (EXC_EBUS_CABLE_INT); 
    if (streq_nc (str, "EXC_LBIF_GPIB_INT"))       return (EXC_LBIF_GPIB_INT); 
    if (streq_nc (str, "EXC_BUS_ARB_ERR"))         return (EXC_BUS_ARB_ERR); 
    if (streq_nc (str, "EXC_LASER_STOP"))          return (EXC_LASER_STOP); 
    if (streq_nc (str, "EXC_LASER_UNDEF_EVENT"))   return (EXC_LASER_UNDEF_EVENT); 
    if (streq_nc (str, "EXC_LASER_BUFF_LOCKED"))   return (EXC_LASER_BUFF_LOCKED); 
    }
    /* from include/glb_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "GLB_BAD_OPCODE"))      return (GLB_BAD_OPCODE); 
    if (streq_nc (str, "GLB_BAD_APK_SIZE"))    return (GLB_BAD_APK_SIZE); 
    }
    /* from include/ppc603_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "PPC603_BAD_EVENT"))                 return (PPC603_BAD_EVENT); 
    if (streq_nc (str, "PPC603_BAD_COOKIE"))                return (PPC603_BAD_COOKIE); 
    if (streq_nc (str, "PPC603_BAD_OPCODE_FOUND"))          return (PPC603_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "PPC603_BAD_HANDSHAKE"))             return (PPC603_BAD_HANDSHAKE); 
    if (streq_nc (str, "PPC603_PANIC"))                     return (PPC603_PANIC); 
    if (streq_nc (str, "PPC603_BAD_BANK"))                  return (PPC603_BAD_BANK); 
    if (streq_nc (str, "PPC603_BAD_LCL_VAR"))               return (PPC603_BAD_LCL_VAR); 
    if (streq_nc (str, "PPC603_BAD_LCL_LST"))               return (PPC603_BAD_LCL_LST); 
    if (streq_nc (str, "PPC603_BAD_STORED_STATE"))          return (PPC603_BAD_STORED_STATE); 
    if (streq_nc (str, "PPC603_BAD_ADDRESS"))               return (PPC603_BAD_ADDRESS); 
    if (streq_nc (str, "PPC603_BAD_LIST2"))                 return (PPC603_BAD_LIST2); 
    if (streq_nc (str, "PPC603_BUS_ERROR"))                 return (PPC603_BUS_ERROR); 
    if (streq_nc (str, "PPC603_ADR_ERROR"))                 return (PPC603_ADR_ERROR); 
    if (streq_nc (str, "PPC603_NO_ACTIVE_HEAD"))            return (PPC603_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "PPC603_BAD_USE_STATES"))            return (PPC603_BAD_USE_STATES); 
    if (streq_nc (str, "PPC603_LOGIC_ERR"))                 return (PPC603_LOGIC_ERR); 
    if (streq_nc (str, "PPC603_FAST_FFT_NO_SINE_TABLES"))   return (PPC603_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "PPC603_FFT_BAD_LENGTH"))            return (PPC603_FFT_BAD_LENGTH); 
    if (streq_nc (str, "PPC603_STRING_TOO_LONG"))           return (PPC603_STRING_TOO_LONG); 
    if (streq_nc (str, "PPC603_BASELINE_OVERFLOW"))         return (PPC603_BASELINE_OVERFLOW); 
    if (streq_nc (str, "PPC603_BAD_GB_DATA"))               return (PPC603_BAD_GB_DATA); 
    if (streq_nc (str, "PPC603_INVALID_LCL_VAR"))           return (PPC603_INVALID_LCL_VAR); 
    if (streq_nc (str, "PPC603_BAD_CAL_FACTOR_OFFSET"))     return (PPC603_BAD_CAL_FACTOR_OFFSET); 
    if (streq_nc (str, "PPC603_LCL_VAR_DEPTH_EXCEEDED"))    return (PPC603_LCL_VAR_DEPTH_EXCEEDED); 
    if (streq_nc (str, "PPC603_UNEXPECTED_ERROR"))          return (PPC603_UNEXPECTED_ERROR); 
    if (streq_nc (str, "PPC603_NESTED_EVENTS"))             return (PPC603_NESTED_EVENTS); 
    if (streq_nc (str, "PPC603_INTR_HANDLER_NOT_INIT"))     return (PPC603_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/gpib_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "GPIB_SYS_BAD_OPCODE"))         return (GPIB_SYS_BAD_OPCODE); 
    if (streq_nc (str, "GPIB_SYS_NO_DATA"))            return (GPIB_SYS_NO_DATA); 
    }
    /* from include/laser_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "LASER_VEL_ERROR"))         return (LASER_VEL_ERROR); 
    if (streq_nc (str, "LASER_BAD_OPCODE"))        return (LASER_BAD_OPCODE); 
    if (streq_nc (str, "LASER_VEL_TO_LARGE"))      return (LASER_VEL_TO_LARGE); 
    if (streq_nc (str, "LASER_OFFSET_ERROR"))      return (LASER_OFFSET_ERROR); 
    if (streq_nc (str, "LASER_TV_ERROR"))          return (LASER_TV_ERROR); 
    if (streq_nc (str, "LASER_TV_TOUT_ERROR"))     return (LASER_TV_TOUT_ERROR); 
    if (streq_nc (str, "LASER_POWER_ERROR"))       return (LASER_POWER_ERROR); 
    if (streq_nc (str, "LASER_PULSE_ERROR"))       return (LASER_PULSE_ERROR); 
    if (streq_nc (str, "LASER_CLEAR_ERROR"))       return (LASER_CLEAR_ERROR); 
    if (streq_nc (str, "LASER_HEAD_ERROR"))        return (LASER_HEAD_ERROR); 
    if (streq_nc (str, "LASER_SET_ADR_ERROR"))     return (LASER_SET_ADR_ERROR); 
    if (streq_nc (str, "LASER_GATE_ERROR"))        return (LASER_GATE_ERROR); 
    if (streq_nc (str, "LASER_START_ERROR"))       return (LASER_START_ERROR); 
    if (streq_nc (str, "LASER_STOP_ERROR"))        return (LASER_STOP_ERROR); 
    if (streq_nc (str, "LASER_BUTTON_ERROR"))      return (LASER_BUTTON_ERROR); 
    if (streq_nc (str, "LASER_ENB_XING_ERROR"))    return (LASER_ENB_XING_ERROR); 
    if (streq_nc (str, "LASER_ENERGY_ERROR"))      return (LASER_ENERGY_ERROR); 
    if (streq_nc (str, "LASER_TARGET_ERROR"))      return (LASER_TARGET_ERROR); 
    if (streq_nc (str, "LASER_PROBER_ERROR"))      return (LASER_PROBER_ERROR); 
    if (streq_nc (str, "LASER_ALIGN_ERROR"))       return (LASER_ALIGN_ERROR); 
    if (streq_nc (str, "LASER_FOCUS_ERROR"))       return (LASER_FOCUS_ERROR); 
    if (streq_nc (str, "LASER_WAFER_ST_ERROR"))    return (LASER_WAFER_ST_ERROR); 
    if (streq_nc (str, "LASER_DIE_STRT_ERROR"))    return (LASER_DIE_STRT_ERROR); 
    if (streq_nc (str, "LASER_VAL_ILL_ERROR"))     return (LASER_VAL_ILL_ERROR); 
    if (streq_nc (str, "LASER_VAL_OPT_ERROR"))     return (LASER_VAL_OPT_ERROR); 
    if (streq_nc (str, "LASER_UPDATE_ERROR"))      return (LASER_UPDATE_ERROR); 
    if (streq_nc (str, "LASER_LX100_TYP_ERROR"))   return (LASER_LX100_TYP_ERROR); 
    if (streq_nc (str, "LASER_UTILITY_ERROR"))     return (LASER_UTILITY_ERROR); 
    if (streq_nc (str, "LASER_PRB_ALGN_ERROR"))    return (LASER_PRB_ALGN_ERROR); 
    if (streq_nc (str, "LASER_PRB_PLATE_ERROR"))   return (LASER_PRB_PLATE_ERROR); 
    if (streq_nc (str, "LASER_Z_STAGE_ERROR"))     return (LASER_Z_STAGE_ERROR); 
    }
    /* from include/intp_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "INTP_ABORT"))              return (INTP_ABORT); 
    if (streq_nc (str, "INTP_HALT"))               return (INTP_HALT); 
    if (streq_nc (str, "INTP_ILLEGAL_OP"))         return (INTP_ILLEGAL_OP); 
    if (streq_nc (str, "INTP_BAD_BIF"))            return (INTP_BAD_BIF); 
    if (streq_nc (str, "INTP_BAD_APK_SIZE"))       return (INTP_BAD_APK_SIZE); 
    if (streq_nc (str, "INTP_BAD_RD_TYPE"))        return (INTP_BAD_RD_TYPE); 
    if (streq_nc (str, "INTP_BAD_SAP_DATA"))       return (INTP_BAD_SAP_DATA); 
    if (streq_nc (str, "INTP_BAD_INDEX"))          return (INTP_BAD_INDEX); 
    if (streq_nc (str, "INTP_ILL_BLOCK_XFER"))     return (INTP_ILL_BLOCK_XFER); 
    if (streq_nc (str, "INTP_BAD_FOR_STEP"))       return (INTP_BAD_FOR_STEP); 
    if (streq_nc (str, "INTP_BAD_ARR_SIZE"))       return (INTP_BAD_ARR_SIZE); 
    if (streq_nc (str, "INTP_BAD_SIZE"))           return (INTP_BAD_SIZE); 
    if (streq_nc (str, "INTP_ABORT_IDLE"))         return (INTP_ABORT_IDLE); 
    if (streq_nc (str, "INTP_SUN_TC_ONLY"))        return (INTP_SUN_TC_ONLY); 
    if (streq_nc (str, "INTP_INLINE_BIF"))         return (INTP_INLINE_BIF); 
    if (streq_nc (str, "INTP_STACK_UNALIGNED"))    return (INTP_STACK_UNALIGNED); 
    if (streq_nc (str, "INTP_BAD_LIST_INDEX"))     return (INTP_BAD_LIST_INDEX); 
    if (streq_nc (str, "INTP_BAD_STRING_INDEX"))   return (INTP_BAD_STRING_INDEX); 
    if (streq_nc (str, "INTP_BAD_INPUT_ARG"))      return (INTP_BAD_INPUT_ARG); 
    if (streq_nc (str, "INTP_ILL_PROG_CNTR"))      return (INTP_ILL_PROG_CNTR); 
    if (streq_nc (str, "INTP_SA_POWER_TOGGLED"))   return (INTP_SA_POWER_TOGGLED); 
    if (streq_nc (str, "INTP_STACK_EXCEEDED"))     return (INTP_STACK_EXCEEDED); 
    }
    /* from include/io_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "IO_ERROR"))                return (IO_ERROR); 
    if (streq_nc (str, "IO_ALREADY_EXISTS"))       return (IO_ALREADY_EXISTS); 
    if (streq_nc (str, "IO_BOF_ERROR"))            return (IO_BOF_ERROR); 
    if (streq_nc (str, "IO_DIR_NOT_FOUND"))        return (IO_DIR_NOT_FOUND); 
    if (streq_nc (str, "IO_END_OF_FILE"))          return (IO_END_OF_FILE); 
    if (streq_nc (str, "IO_NEVER_CLOSED"))         return (IO_NEVER_CLOSED); 
    if (streq_nc (str, "IO_NO_RIGHTS"))            return (IO_NO_RIGHTS); 
    if (streq_nc (str, "IO_NOT_OPEN"))             return (IO_NOT_OPEN); 
    if (streq_nc (str, "IO_OCS_NOT_READY"))        return (IO_OCS_NOT_READY); 
    if (streq_nc (str, "IO_INVALID_ACCESS"))       return (IO_INVALID_ACCESS); 
    if (streq_nc (str, "IO_INVALID_IOVAR"))        return (IO_INVALID_IOVAR); 
    if (streq_nc (str, "IO_STR_TOO_LONG"))         return (IO_STR_TOO_LONG); 
    if (streq_nc (str, "IO_INVALID_CHAR"))         return (IO_INVALID_CHAR); 
    if (streq_nc (str, "IO_ILLEGAL_OP"))           return (IO_ILLEGAL_OP); 
    if (streq_nc (str, "IO_DLOG_IN_USE"))          return (IO_DLOG_IN_USE); 
    if (streq_nc (str, "IO_THSIO1_NOT_OPEN"))      return (IO_THSIO1_NOT_OPEN); 
    if (streq_nc (str, "IO_THSIO1_NOT_READY"))     return (IO_THSIO1_NOT_READY); 
    if (streq_nc (str, "IO_BUF_TRUNC"))            return (IO_BUF_TRUNC); 
    if (streq_nc (str, "IO_OBJECT_IN_USE"))        return (IO_OBJECT_IN_USE); 
    if (streq_nc (str, "IO_BAD_SEEK_POS"))         return (IO_BAD_SEEK_POS); 
    if (streq_nc (str, "IO_OBJECT_DELETED"))       return (IO_OBJECT_DELETED); 
    if (streq_nc (str, "IO_NOT_THRU_LINK"))        return (IO_NOT_THRU_LINK); 
    if (streq_nc (str, "IO_INVALID_CALL"))          return (IO_INVALID_CALL); 
    if (streq_nc (str, "IO_UNIX_ENOENT"))           return (IO_UNIX_ENOENT); 
    if (streq_nc (str, "IO_UNIX_ESRCH"))            return (IO_UNIX_ESRCH); 
    if (streq_nc (str, "IO_UNIX_EINTR"))            return (IO_UNIX_EINTR); 
    if (streq_nc (str, "IO_UNIX_EIO"))              return (IO_UNIX_EIO); 
    if (streq_nc (str, "IO_UNIX_ENXIO"))            return (IO_UNIX_ENXIO); 
    if (streq_nc (str, "IO_UNIX_E2BIG"))            return (IO_UNIX_E2BIG); 
    if (streq_nc (str, "IO_UNIX_ENOEXEC"))          return (IO_UNIX_ENOEXEC); 
    if (streq_nc (str, "IO_UNIX_EBADF"))            return (IO_UNIX_EBADF); 
    if (streq_nc (str, "IO_UNIX_ECHILD"))           return (IO_UNIX_ECHILD); 
    if (streq_nc (str, "IO_UNIX_EAGAIN"))           return (IO_UNIX_EAGAIN); 
    if (streq_nc (str, "IO_UNIX_EACCES"))           return (IO_UNIX_EACCES); 
    if (streq_nc (str, "IO_UNIX_EFAULT"))           return (IO_UNIX_EFAULT); 
    if (streq_nc (str, "IO_UNIX_ENOTBLK"))          return (IO_UNIX_ENOTBLK); 
    if (streq_nc (str, "IO_UNIX_EBUSY"))            return (IO_UNIX_EBUSY); 
    if (streq_nc (str, "IO_UNIX_EEXIST"))           return (IO_UNIX_EEXIST); 
    if (streq_nc (str, "IO_UNIX_EXDEV"))            return (IO_UNIX_EXDEV); 
    if (streq_nc (str, "IO_UNIX_ENODEV"))           return (IO_UNIX_ENODEV); 
    if (streq_nc (str, "IO_UNIX_ENOTDIR"))          return (IO_UNIX_ENOTDIR); 
    if (streq_nc (str, "IO_UNIX_EISDIR"))           return (IO_UNIX_EISDIR); 
    if (streq_nc (str, "IO_UNIX_EINVAL"))           return (IO_UNIX_EINVAL); 
    if (streq_nc (str, "IO_UNIX_ENFILE"))           return (IO_UNIX_ENFILE); 
    if (streq_nc (str, "IO_UNIX_ENOTTY"))           return (IO_UNIX_ENOTTY); 
    if (streq_nc (str, "IO_UNIX_ETXTBSY"))          return (IO_UNIX_ETXTBSY); 
    if (streq_nc (str, "IO_UNIX_EFBIG"))            return (IO_UNIX_EFBIG); 
    if (streq_nc (str, "IO_UNIX_ENOSPC"))           return (IO_UNIX_ENOSPC); 
    if (streq_nc (str, "IO_UNIX_ESPIPE"))           return (IO_UNIX_ESPIPE); 
    if (streq_nc (str, "IO_UNIX_EROFS"))            return (IO_UNIX_EROFS); 
    if (streq_nc (str, "IO_UNIX_EPIPE"))            return (IO_UNIX_EPIPE); 
    if (streq_nc (str, "IO_UNIX_UNSPECIFIED"))      return (IO_UNIX_UNSPECIFIED); 
    if (streq_nc (str, "IO_UNIX_ELOOP"))             return (IO_UNIX_ELOOP); 
    if (streq_nc (str, "IO_UNIX_EOVERFLOW"))         return (IO_UNIX_EOVERFLOW); 
    }
    /* from include/math_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "MATH_OVERFLOW"))           return (MATH_OVERFLOW); 
    if (streq_nc (str, "MATH_UNDERFLOW"))          return (MATH_UNDERFLOW); 
    if (streq_nc (str, "MATH_DIV_ZERO"))           return (MATH_DIV_ZERO); 
    if (streq_nc (str, "MATH_BAD_INDEX"))          return (MATH_BAD_INDEX); 
    if (streq_nc (str, "MATH_BAD_SQRT_RNG"))       return (MATH_BAD_SQRT_RNG); 
    if (streq_nc (str, "MATH_BAD_TRIG_RNG"))       return (MATH_BAD_TRIG_RNG); 
    if (streq_nc (str, "MATH_BAD_LOG_RNG"))        return (MATH_BAD_LOG_RNG); 
    if (streq_nc (str, "MATH_BAD_POW_RNG"))        return (MATH_BAD_POW_RNG); 
    if (streq_nc (str, "MATH_BAD_SET_RNG"))        return (MATH_BAD_SET_RNG); 
    if (streq_nc (str, "MATH_BAD_FFT_LEN"))        return (MATH_BAD_FFT_LEN); 
    if (streq_nc (str, "MATH_BAD_CHAR"))           return (MATH_BAD_CHAR); 
    if (streq_nc (str, "MATH_BAD_FP_OPER"))        return (MATH_BAD_FP_OPER); 
    if (streq_nc (str, "MATH_BAD_VEC_LEN"))        return (MATH_BAD_VEC_LEN); 
    if (streq_nc (str, "MATH_UNDEFINED_ERROR"))    return (MATH_UNDEFINED_ERROR); 
    if (streq_nc (str, "MATH_FRAC_BAD_NR_BITS"))   return (MATH_FRAC_BAD_NR_BITS); 
    if (streq_nc (str, "MATH_FRAC_INVALID_DATA"))  return (MATH_FRAC_INVALID_DATA); 
    if (streq_nc (str, "MATH_FRAC_INTERNAL_ERR"))  return (MATH_FRAC_INTERNAL_ERR); 
    if (streq_nc (str, "MATH_LIST_BAD_INDEX"))     return (MATH_LIST_BAD_INDEX); 
    if (streq_nc (str, "MATH_FLIP_BIT_ILL_LSB"))   return (MATH_FLIP_BIT_ILL_LSB); 
    if (streq_nc (str, "MATH_FFT_INTERNAL_ERROR"))      return (MATH_FFT_INTERNAL_ERROR); 
    if (streq_nc (str, "MATH_NEG_VALUE_ERROR"))      return (MATH_NEG_VALUE_ERROR); 
    if (streq_nc (str, "MATH_SETTLING_WHICH_CALC"))  return (MATH_SETTLING_WHICH_CALC); 
    if (streq_nc (str, "MATH_SETTLING_SETTLED_PCT"))  return (MATH_SETTLING_SETTLED_PCT); 
    if (streq_nc (str, "MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR"))      return (MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR); 
    if (streq_nc (str, "MATH_ARRAY_LENGTH_ODD_ERROR"))      return (MATH_ARRAY_LENGTH_ODD_ERROR); 
    }
    /* from include/ph_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "PH_ADDRESS_ERROR"))          return (PH_ADDRESS_ERROR); 
    if (streq_nc (str, "PH_SPUR_INT"))               return (PH_SPUR_INT); 
    if (streq_nc (str, "PH_BUS_ERROR"))              return (PH_BUS_ERROR); 
    if (streq_nc (str, "PH_BAD_OPCODE"))             return (PH_BAD_OPCODE); 
    if (streq_nc (str, "PH_DATA_NOT_ACCEPTED"))      return (PH_DATA_NOT_ACCEPTED); 
    if (streq_nc (str, "PH_NO_OCS_INPUT"))           return (PH_NO_OCS_INPUT); 
    if (streq_nc (str, "PH_UNACK_ABORT"))            return (PH_UNACK_ABORT); 
    if (streq_nc (str, "PH_BAD_COOKIE"))             return (PH_BAD_COOKIE); 
    if (streq_nc (str, "PH_HALT"))                   return (PH_HALT); 
    if (streq_nc (str, "PH_FLT_NOT_CLEARED"))        return (PH_FLT_NOT_CLEARED); 
    if (streq_nc (str, "PH_BAD_RS232_BPC"))          return (PH_BAD_RS232_BPC); 
    if (streq_nc (str, "PH_BAD_RS232_STOP_BITS"))    return (PH_BAD_RS232_STOP_BITS); 
    if (streq_nc (str, "PH_BAD_RS232_BAUD_RATE"))    return (PH_BAD_RS232_BAUD_RATE); 
    if (streq_nc (str, "PH_FAULTY_TH_SWITCH"))       return (PH_FAULTY_TH_SWITCH); 
    if (streq_nc (str, "PH_UNKNOWN_PORT_INT"))       return (PH_UNKNOWN_PORT_INT); 
    if (streq_nc (str, "PH_RS232_T_TOUT"))           return (PH_RS232_T_TOUT); 
    if (streq_nc (str, "PH_RS232_R_TOUT"))           return (PH_RS232_R_TOUT); 
    if (streq_nc (str, "PH_UNSUPP_PR_IF"))           return (PH_UNSUPP_PR_IF); 
    if (streq_nc (str, "PH_PROBER_DEAD"))            return (PH_PROBER_DEAD); 
    if (streq_nc (str, "PH_BAD_PRB_RESPONSE"))       return (PH_BAD_PRB_RESPONSE); 
    if (streq_nc (str, "PH_PRB_ERROR"))              return (PH_PRB_ERROR); 
    if (streq_nc (str, "PH_CONTROL_NOT_READY"))      return (PH_CONTROL_NOT_READY); 
    if (streq_nc (str, "PH_GETPOS_NOT_ENABLED"))     return (PH_GETPOS_NOT_ENABLED); 
    if (streq_nc (str, "PH_RS232_BAD_DPLX"))         return (PH_RS232_BAD_DPLX); 
    if (streq_nc (str, "PH_RS232_SIO_IN_USE"))       return (PH_RS232_SIO_IN_USE); 
    if (streq_nc (str, "PH_PROBER_DIED"))            return (PH_PROBER_DIED); 
    if (streq_nc (str, "PH_STATUS_SA_POWER_OFF"))    return (PH_STATUS_SA_POWER_OFF); 
    }
    /* from include/pif_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "PIF_PROBER_BUSY"))                return (PIF_PROBER_BUSY); 
    if (streq_nc (str, "PIF_GETPOS_NOT_ENABLED"))         return (PIF_GETPOS_NOT_ENABLED); 
    if (streq_nc (str, "PIF_UNKNOWN_PROTOCOL"))           return (PIF_UNKNOWN_PROTOCOL); 
    if (streq_nc (str, "PIF_UNEXPECTED_PROBER_RSP"))      return (PIF_UNEXPECTED_PROBER_RSP); 
    if (streq_nc (str, "PIF_ZERO_BIN_SITES_FOUND"))       return (PIF_ZERO_BIN_SITES_FOUND); 
    if (streq_nc (str, "PIF_NOT_LOADED"))                 return (PIF_NOT_LOADED); 
    }
    /* from include/pm_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "PM_BAD_ARG"))              return (PM_BAD_ARG); 
    if (streq_nc (str, "PM_BAD_OPCODE"))           return (PM_BAD_OPCODE); 
    if (streq_nc (str, "PM_RUNNING"))              return (PM_RUNNING); 
    if (streq_nc (str, "PM_GATING_BAD"))           return (PM_GATING_BAD); 
    if (streq_nc (str, "PM_SEQ_ILL_CLK"))          return (PM_SEQ_ILL_CLK); 
    if (streq_nc (str, "PM_SEQ_BAD_ARG"))          return (PM_SEQ_BAD_ARG); 
    if (streq_nc (str, "PM_SEQ_BAD_ID"))           return (PM_SEQ_BAD_ID); 
    if (streq_nc (str, "PM_EVENT_INT"))            return (PM_EVENT_INT); 
    if (streq_nc (str, "PM_STOP_INT"))             return (PM_STOP_INT); 
    if (streq_nc (str, "PM_BAD_INT"))               return (PM_BAD_INT); 
    if (streq_nc (str, "PM_ILL_DRIVE_REQ"))         return (PM_ILL_DRIVE_REQ); 
    if (streq_nc (str, "PM_ILL_NESTING_CNT"))       return (PM_ILL_NESTING_CNT); 
    if (streq_nc (str, "PM_ILL_LOOP_END"))          return (PM_ILL_LOOP_END); 
    if (streq_nc (str, "PM_ILL_LOOP_CNT"))          return (PM_ILL_LOOP_CNT); 
    if (streq_nc (str, "PM_ILL_CON_LOOP_END"))      return (PM_ILL_CON_LOOP_END); 
    if (streq_nc (str, "PM_ILL_CON_LOOP"))          return (PM_ILL_CON_LOOP); 
    if (streq_nc (str, "PM_CL_G_ILL_REF"))          return (PM_CL_G_ILL_REF); 
    if (streq_nc (str, "PM_DDS_ILL_REF"))          return (PM_DDS_ILL_REF); 
    if (streq_nc (str, "PM_PLL_ILL_REF"))          return (PM_PLL_ILL_REF); 
    if (streq_nc (str, "PM_PLL_BAD_LINE_NO"))      return (PM_PLL_BAD_LINE_NO); 
    if (streq_nc (str, "PM_BAD_PLL_RATIO"))        return (PM_BAD_PLL_RATIO); 
    if (streq_nc (str, "PM_BAD_START_STOP_DEV"))   return (PM_BAD_START_STOP_DEV); 
    if (streq_nc (str, "PM_BAD_EN_DIS_DEV"))       return (PM_BAD_EN_DIS_DEV); 
    if (streq_nc (str, "PM_CLK_GEN_BAD_TYPE"))     return (PM_CLK_GEN_BAD_TYPE); 
    if (streq_nc (str, "PM_PLL_CNTR_NO_STRT"))     return (PM_PLL_CNTR_NO_STRT); 
    if (streq_nc (str, "PM_BAD_DDS_FREQ_RANGE"))   return (PM_BAD_DDS_FREQ_RANGE); 
    if (streq_nc (str, "PM_BAD_DDS_NO"))           return (PM_BAD_DDS_NO); 
    if (streq_nc (str, "PM_BAD_LABEL_NO"))         return (PM_BAD_LABEL_NO); 
    if (streq_nc (str, "PM_REQ_RES_IN_USE"))       return (PM_REQ_RES_IN_USE); 
    if (streq_nc (str, "PM_BAD_APK"))              return (PM_BAD_APK); 
    if (streq_nc (str, "PM_NON_ALLOT_RES"))        return (PM_NON_ALLOT_RES); 
    if (streq_nc (str, "PM_INTERNAL_ERROR"))       return (PM_INTERNAL_ERROR); 
    if (streq_nc (str, "PM_BIDIR_OVERFLOW"))       return (PM_BIDIR_OVERFLOW); 
    if (streq_nc (str, "PM_BAD_USE_STATES"))       return (PM_BAD_USE_STATES); 
    if (streq_nc (str, "PM_INACTIVE_STATE"))       return (PM_INACTIVE_STATE); 
    if (streq_nc (str, "PM_DIRECT_DUT_ONLY"))      return (PM_DIRECT_DUT_ONLY); 
    if (streq_nc (str, "PM_BAD_REGISTER"))         return (PM_BAD_REGISTER); 
    }
    /* from include/pps_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "PPS_BAD_EVENT"))                    return (PPS_BAD_EVENT); 
    if (streq_nc (str, "PPS_BAD_COOKIE"))                   return (PPS_BAD_COOKIE); 
    if (streq_nc (str, "PPS_BAD_OPCODE_FOUND"))             return (PPS_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "PPS_BAD_HANDSHAKE"))                return (PPS_BAD_HANDSHAKE); 
    if (streq_nc (str, "PPS_PANIC"))                        return (PPS_PANIC); 
    if (streq_nc (str, "PPS_BAD_BANK"))                     return (PPS_BAD_BANK); 
    if (streq_nc (str, "PPS_BAD_LCL_VAR"))                  return (PPS_BAD_LCL_VAR); 
    if (streq_nc (str, "PPS_BAD_LCL_LST"))                  return (PPS_BAD_LCL_LST); 
    if (streq_nc (str, "PPS_BAD_STORED_STATE"))             return (PPS_BAD_STORED_STATE); 
    if (streq_nc (str, "PPS_BAD_ADDRESS"))                  return (PPS_BAD_ADDRESS); 
    if (streq_nc (str, "PPS_BAD_LIST2"))                    return (PPS_BAD_LIST2); 
    if (streq_nc (str, "PPS_BUS_ERROR"))                    return (PPS_BUS_ERROR); 
    if (streq_nc (str, "PPS_ADR_ERROR"))                    return (PPS_ADR_ERROR); 
    if (streq_nc (str, "PPS_NO_ACTIVE_HEAD"))               return (PPS_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "PPS_BAD_USE_STATES"))               return (PPS_BAD_USE_STATES); 
    if (streq_nc (str, "PPS_LOGIC_ERR"))                    return (PPS_LOGIC_ERR); 
    if (streq_nc (str, "PPS_FAST_FFT_NO_SINE_TABLES"))      return (PPS_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "PPS_FFT_BAD_LENGTH"))               return (PPS_FFT_BAD_LENGTH); 
    if (streq_nc (str, "PPS_STRING_TOO_LONG"))              return (PPS_STRING_TOO_LONG); 
    if (streq_nc (str, "PPS_BASELINE_OVERFLOW"))            return (PPS_BASELINE_OVERFLOW); 
    if (streq_nc (str, "PPS_SEQ_FI_RANGE_CHANGE"))          return (PPS_SEQ_FI_RANGE_CHANGE); 
    if (streq_nc (str, "PPS_SEQ_FV_RANGE_CHANGE"))          return (PPS_SEQ_FV_RANGE_CHANGE); 
    if (streq_nc (str, "PPS_SEQ_REUSED_LCL_VAR"))           return (PPS_SEQ_REUSED_LCL_VAR); 
    if (streq_nc (str, "PPS_NO_AVERAGE_CHANGE_IN_CELL"))    return (PPS_NO_AVERAGE_CHANGE_IN_CELL); 
    if (streq_nc (str, "PPS_NO_AVERAGE_CHANGE_IN_SEQ"))     return (PPS_NO_AVERAGE_CHANGE_IN_SEQ); 
    if (streq_nc (str, "PPS_NEED_SEQ_DEF_CONTEXT"))         return (PPS_NEED_SEQ_DEF_CONTEXT); 
    if (streq_nc (str, "PPS_NEED_SEQ_RUN_CONTEXT"))         return (PPS_NEED_SEQ_RUN_CONTEXT); 
    if (streq_nc (str, "PPS_INVALID_SITE_GROUP"))           return (PPS_INVALID_SITE_GROUP); 
    if (streq_nc (str, "PPS_BAD_AVERAGE_VALUE"))            return (PPS_BAD_AVERAGE_VALUE); 
    if (streq_nc (str, "PPS_INVALID_SEQUENCE"))             return (PPS_INVALID_SEQUENCE); 
    if (streq_nc (str, "PPS_INVALID_LCL_VAR"))              return (PPS_INVALID_LCL_VAR); 
    if (streq_nc (str, "PPS_SEQ_NO_WAIT_BEFORE_END"))       return (PPS_SEQ_NO_WAIT_BEFORE_END); 
    if (streq_nc (str, "PPS_SITE_SIZE_TOO_LARGE"))          return (PPS_SITE_SIZE_TOO_LARGE); 
    if (streq_nc (str, "PPS_SEQ_CELL_OVERRUN"))             return (PPS_SEQ_CELL_OVERRUN); 
    if (streq_nc (str, "PPS_NOT_PRESENT_ONLY_CPS"))         return (PPS_NOT_PRESENT_ONLY_CPS); 
    if (streq_nc (str, "PPS_HIGH_VOLTAGE_DISABLED"))        return (PPS_HIGH_VOLTAGE_DISABLED); 
    if (streq_nc (str, "PPS_INVALID_SITE_SIZE"))            return (PPS_INVALID_SITE_SIZE); 
    if (streq_nc (str, "PPS_CHAN_IN_ANOTHER_GROUP"))        return (PPS_CHAN_IN_ANOTHER_GROUP); 
    if (streq_nc (str, "PPS_INVALID_CHANNEL_DATA"))         return (PPS_INVALID_CHANNEL_DATA); 
    if (streq_nc (str, "PPS_UNSUPPORTED_IN_CPS"))           return (PPS_UNSUPPORTED_IN_CPS); 
    if (streq_nc (str, "PPS_F_HA_HEAD_PWR_DOWN"))           return (PPS_F_HA_HEAD_PWR_DOWN); 
    if (streq_nc (str, "PPS_F_HA_INTERLOCK_OPEN"))          return (PPS_F_HA_INTERLOCK_OPEN); 
    if (streq_nc (str, "PPS_REF_AND_GATED_OFF"))            return (PPS_REF_AND_GATED_OFF); 
    if (streq_nc (str, "PPS_GENERIC_FAULT"))                return (PPS_GENERIC_FAULT); 
    if (streq_nc (str, "PPS_SA_POWER_OFF"))                 return (PPS_SA_POWER_OFF); 
    if (streq_nc (str, "PPS_CHAN_CONN_STATE_DIFF"))         return (PPS_CHAN_CONN_STATE_DIFF); 
    if (streq_nc (str, "PPS_ERROR_DECODING_RNG_BITS"))      return (PPS_ERROR_DECODING_RNG_BITS); 
    if (streq_nc (str, "PPS_SEQ_CELL_EXT_WAIT_PLUS"))       return (PPS_SEQ_CELL_EXT_WAIT_PLUS); 
    if (streq_nc (str, "PPS_SEQ_START_REQUIRES_PPS"))       return (PPS_SEQ_START_REQUIRES_PPS); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_01_04"))         return (PPS_HW_FAULT_CHANS_01_04); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_05_08"))         return (PPS_HW_FAULT_CHANS_05_08); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_09_12"))         return (PPS_HW_FAULT_CHANS_09_12); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_13_16"))         return (PPS_HW_FAULT_CHANS_13_16); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_17_20"))         return (PPS_HW_FAULT_CHANS_17_20); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_21_24"))         return (PPS_HW_FAULT_CHANS_21_24); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_25_28"))         return (PPS_HW_FAULT_CHANS_25_28); 
    if (streq_nc (str, "PPS_HW_FAULT_CHANS_29_32"))         return (PPS_HW_FAULT_CHANS_29_32); 
    if (streq_nc (str, "PPS_INDEXED_FOR_REQUIRES_PPS"))     return (PPS_INDEXED_FOR_REQUIRES_PPS); 
    if (streq_nc (str, "PPS_GATE_ON_REQUIRED_FOR_SEQ"))     return (PPS_GATE_ON_REQUIRED_FOR_SEQ); 
    if (streq_nc (str, "PPS_REQUIRES_BASELINE_3"))          return (PPS_REQUIRES_BASELINE_3); 
    if (streq_nc (str, "PPS_INVALID_STEP_SIZE"))            return (PPS_INVALID_STEP_SIZE); 
    if (streq_nc (str, "PPS_INVALID_ECPS_CHANNEL"))         return (PPS_INVALID_ECPS_CHANNEL); 
    if (streq_nc (str, "PPS_FI_OVERRANGE"))                 return (PPS_FI_OVERRANGE); 
    if (streq_nc (str, "PPS_FV_OVERRANGE"))                 return (PPS_FV_OVERRANGE); 
    if (streq_nc (str, "PPS_NESTED_EVENTS"))                return (PPS_NESTED_EVENTS); 
    if (streq_nc (str, "PPS_INTR_HANDLER_NOT_INIT"))        return (PPS_INTR_HANDLER_NOT_INIT); 
    if (streq_nc (str, "PPS_HA_HS_OPEN_KELVIN"))            return (PPS_HA_HS_OPEN_KELVIN); 
    if (streq_nc (str, "PPS_HA_LS_OPEN_KELVIN"))            return (PPS_HA_LS_OPEN_KELVIN); 
    if (streq_nc (str, "PPS_HA_INTERLOCK_OPEN"))            return (PPS_HA_INTERLOCK_OPEN); 
    if (streq_nc (str, "PPS_TH_POWER_OFF"))                 return (PPS_TH_POWER_OFF); 
    if (streq_nc (str, "PPS_SEQ_INDEXED_LVAR_EXCEEDED"))    return (PPS_SEQ_INDEXED_LVAR_EXCEEDED); 
    if (streq_nc (str, "PPS_SEQ_FIFO_FULL"))                return (PPS_SEQ_FIFO_FULL); 
    if (streq_nc (str, "PPS_UNSUPPORTED_FILTER"))           return (PPS_UNSUPPORTED_FILTER); 
    }
    /* from include/sim_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "SIM_BAD_OPCODE"))              return (SIM_BAD_OPCODE); 
    if (streq_nc (str, "SIM_ACCESS_VIOL"))             return (SIM_ACCESS_VIOL); 
    }
    /* from include/tc_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "TC_NO_STATUS"))            return (TC_NO_STATUS); 
    if (streq_nc (str, "TC_FFP_ERROR"))            return (TC_FFP_ERROR); 
    if (streq_nc (str, "TC_TP_ERROR"))             return (TC_TP_ERROR); 
    if (streq_nc (str, "TC_TP_TOO_BIG"))           return (TC_TP_TOO_BIG); 
    if (streq_nc (str, "TC_NO_ACT_TP"))            return (TC_NO_ACT_TP); 
    if (streq_nc (str, "TC_BAD_DCLASS"))           return (TC_BAD_DCLASS); 
    if (streq_nc (str, "TC_BAD_LOAD_ADDR"))        return (TC_BAD_LOAD_ADDR); 
    if (streq_nc (str, "TC_LOAD_TOO_BIG"))         return (TC_LOAD_TOO_BIG); 
    if (streq_nc (str, "TC_AT_TRAP"))              return (TC_AT_TRAP); 
    if (streq_nc (str, "TC_BAD_TRAP_LEVEL"))       return (TC_BAD_TRAP_LEVEL); 
    if (streq_nc (str, "TC_BAD_DATA_SIZE"))        return (TC_BAD_DATA_SIZE); 
    if (streq_nc (str, "TC_BAD_DEBUG_SWITCH"))     return (TC_BAD_DEBUG_SWITCH); 
    if (streq_nc (str, "TC_VP_ERROR"))             return (TC_VP_ERROR); 
    if (streq_nc (str, "TC_BAD_CRATE"))            return (TC_BAD_CRATE); 
    if (streq_nc (str, "TC_ACCESS_VIOLATION"))     return (TC_ACCESS_VIOLATION); 
    if (streq_nc (str, "TC_NOT_VTI_FILE"))         return (TC_NOT_VTI_FILE); 
    if (streq_nc (str, "TC_BAD_VTI_VERSION"))      return (TC_BAD_VTI_VERSION); 
    if (streq_nc (str, "TC_BAD_LINE_FREQ"))        return (TC_BAD_LINE_FREQ); 
    if (streq_nc (str, "TC_BAD_HEAD_CT"))          return (TC_BAD_HEAD_CT); 
    if (streq_nc (str, "TC_LOCAL_COLLISION"))      return (TC_LOCAL_COLLISION); 
    if (streq_nc (str, "TC_SCRATCH_COLLISION"))    return (TC_SCRATCH_COLLISION); 
    if (streq_nc (str, "TC_CRATE_POWERUP"))        return (TC_CRATE_POWERUP); 
    if (streq_nc (str, "TC_BAD_HEAD_SET"))         return (TC_BAD_HEAD_SET); 
    if (streq_nc (str, "TC_NO_ACT_HEAD"))          return (TC_NO_ACT_HEAD); 
    if (streq_nc (str, "TC_ANOTHER_HEAD_ACT"))     return (TC_ANOTHER_HEAD_ACT); 
    if (streq_nc (str, "TC_ANOTHER_TP_ACTIVE"))    return (TC_ANOTHER_TP_ACTIVE); 
    if (streq_nc (str, "TC_PH_BUSY"))              return (TC_PH_BUSY); 
    if (streq_nc (str, "TC_HEAP_CORRUPTED"))       return (TC_HEAP_CORRUPTED); 
    if (streq_nc (str, "TC_NESTED_WAIT_ERR"))      return (TC_NESTED_WAIT_ERR); 
    if (streq_nc (str, "TC_NEG_WAIT"))             return (TC_NEG_WAIT); 
    if (streq_nc (str, "TC_BAD_IL"))               return (TC_BAD_IL); 
    if (streq_nc (str, "TC_BLF_TOO_BIG"))         return (TC_BLF_TOO_BIG); 
    if (streq_nc (str, "TC_BAD_BANK_VAL"))         return (TC_BAD_BANK_VAL); 
    if (streq_nc (str, "TC_INTERNAL_ERROR"))       return (TC_INTERNAL_ERROR); 
    if (streq_nc (str, "TC_BAD_SITE"))             return (TC_BAD_SITE); 
    if (streq_nc (str, "TC_GPIB_BAD_OPEN"))        return (TC_GPIB_BAD_OPEN); 
    if (streq_nc (str, "TC_INPUT_STRING_TOO_LONG"))    return (TC_INPUT_STRING_TOO_LONG); 
    if (streq_nc (str, "TC_NO_BASELINE_EXISTS"))      return (TC_NO_BASELINE_EXISTS); 
    if (streq_nc (str, "TC_IS_NOT_ON_PROCEDURE"))             return (TC_IS_NOT_ON_PROCEDURE); 
    if (streq_nc (str, "TC_PROCEDURE_FAILS_SETUP"))           return (TC_PROCEDURE_FAILS_SETUP); 
    if (streq_nc (str, "TC_PROCEDURE_FAILS_CONTEXT_SETUP"))   return (TC_PROCEDURE_FAILS_CONTEXT_SETUP); 
    if (streq_nc (str, "TC_SA_PWR_SWITCH_OFF"))    return (TC_SA_PWR_SWITCH_OFF); 
    if (streq_nc (str, "TC_SA_PWR_OFF"))           return (TC_SA_PWR_OFF); 
    if (streq_nc (str, "TC_NO_SSID_AVAIL"))        return (TC_NO_SSID_AVAIL); 
    if (streq_nc (str, "TC_TV_TID_IS_ZERO"))          return (TC_TV_TID_IS_ZERO); 
    if (streq_nc (str, "TC_TV_PINS_NO_PINS"))         return (TC_TV_PINS_NO_PINS); 
    if (streq_nc (str, "TC_BAD_SSID"))                return (TC_BAD_SSID); 
    if (streq_nc (str, "TC_SSID_SYSERR"))             return (TC_SSID_SYSERR); 
    if (streq_nc (str, "TC_BUSY"))                 return (TC_BUSY); 
    if (streq_nc (str, "TC_DOWN"))                 return (TC_DOWN); 
    if (streq_nc (str, "TC_FILE_NOT_OPEN"))        return (TC_FILE_NOT_OPEN); 
    if (streq_nc (str, "TC_TP_LOADED"))            return (TC_TP_LOADED); 
    if (streq_nc (str, "TC_TP_NOT_LOADED"))        return (TC_TP_NOT_LOADED); 
    if (streq_nc (str, "TC_SESSION_IN_USE"))       return (TC_SESSION_IN_USE); 
    if (streq_nc (str, "TC_NO_SESSION"))           return (TC_NO_SESSION); 
    if (streq_nc (str, "TC_INVALID_ON_DBG"))       return (TC_INVALID_ON_DBG); 
    if (streq_nc (str, "TC_REBOOTED"))             return (TC_REBOOTED); 
    if (streq_nc (str, "TC_RUNNING_TP"))           return (TC_RUNNING_TP); 
    if (streq_nc (str, "TC_LOCKED"))               return (TC_LOCKED); 
    if (streq_nc (str, "TC_NOT_LOCKED"))           return (TC_NOT_LOCKED); 
    if (streq_nc (str, "TC_CRASHED"))              return (TC_CRASHED); 
    if (streq_nc (str, "TC_DBG_ATTACHED"))         return (TC_DBG_ATTACHED); 
    if (streq_nc (str, "TC_BOOTING"))              return (TC_BOOTING); 
    if (streq_nc (str, "TC_PAT_LOAD_ERROR"))       return (TC_PAT_LOAD_ERROR); 
    if (streq_nc (str, "TC_BAD_LIBRARY_HANDLE"))         return (TC_BAD_LIBRARY_HANDLE); 
    if (streq_nc (str, "TC_LIBRARY_ALLREADY_OPEN"))         return (TC_LIBRARY_ALLREADY_OPEN); 
    if (streq_nc (str, "TC_CANNOT_OPEN_C_LIBRARY"))         return (TC_CANNOT_OPEN_C_LIBRARY); 
    if (streq_nc (str, "TC_2"))         return (TC_2); 
    if (streq_nc (str, "TC_3"))         return (TC_3); 
    if (streq_nc (str, "TC_NO_OPEN_C_LIB"))         return (TC_NO_OPEN_C_LIB); 
    if (streq_nc (str, "TC_BAD_LIB_HANDLE"))         return (TC_BAD_LIB_HANDLE); 
    if (streq_nc (str, "TC_OBJECT_DOWN"))          return (TC_OBJECT_DOWN); 
    if (streq_nc (str, "TC_NO_NICIF_SOCK"))        return (TC_NO_NICIF_SOCK); 
    if (streq_nc (str, "TC_POWER_FAIL"))         return (TC_POWER_FAIL); 
    if (streq_nc (str, "TC_BAD_INSTANCE"))            return (TC_BAD_INSTANCE); 
    if (streq_nc (str, "TC_PHASE_NOISE_RETURN_WHAT"))    return (TC_PHASE_NOISE_RETURN_WHAT); 
    if (streq_nc (str, "TC_TV_HAS_NO_PINS"))          return (TC_TV_HAS_NO_PINS); 
    if (streq_nc (str, "TC_TV_HAS_PINS"))             return (TC_TV_HAS_PINS); 
    if (streq_nc (str, "TC_BAD_LIBRARY_FUNCTION_HANDLE"))         return (TC_BAD_LIBRARY_FUNCTION_HANDLE); 
    if (streq_nc (str, "TC_NB_ARY_SIZE"))         return (TC_NB_ARY_SIZE); 
    if (streq_nc (str, "TC_NB_RATIO_ERR"))         return (TC_NB_RATIO_ERR); 
    if (streq_nc (str, "TC_NB_FFT_ERR"))         return (TC_NB_FFT_ERR); 
    if (streq_nc (str, "TC_DIGRF_BAD_WIDTH"))         return (TC_DIGRF_BAD_WIDTH); 
    if (streq_nc (str, "TC_DIGRF_BAD_PAYLOAD"))       return (TC_DIGRF_BAD_PAYLOAD); 
    if (streq_nc (str, "TC_DIGRF_BAD_PAYLOAD12"))     return (TC_DIGRF_BAD_PAYLOAD12); 
    if (streq_nc (str, "TC_DIGRF_BAD_IQ_SIZE"))       return (TC_DIGRF_BAD_IQ_SIZE); 
    if (streq_nc (str, "TC_DIGRF_BAD_ARRAY_SIZE"))    return (TC_DIGRF_BAD_ARRAY_SIZE); 
    if (streq_nc (str, "TC_DIGRF_GEN_ERROR"))         return (TC_DIGRF_GEN_ERROR); 
    if (streq_nc (str, "TC_DIGRF_BAD_CHAN"))          return (TC_DIGRF_BAD_CHAN); 
    if (streq_nc (str, "TC_DIGRF_BAD_PAYLOAD16"))     return (TC_DIGRF_BAD_PAYLOAD16); 
    if (streq_nc (str, "TC_ILLEGAL_PACKET_SPACING"))   return (TC_ILLEGAL_PACKET_SPACING); 
    if (streq_nc (str, "TC_ILLEGAL_ARRAY_SIZE"))      return (TC_ILLEGAL_ARRAY_SIZE); 
    if (streq_nc (str, "TC_AWT_NOT_AT_BREAK"))        return (TC_AWT_NOT_AT_BREAK); 
    if (streq_nc (str, "TC_AWT_WRONG_SIZE"))          return (TC_AWT_WRONG_SIZE); 
    if (streq_nc (str, "TC_AWT_INVALID_WRITE"))       return (TC_AWT_INVALID_WRITE); 
    }
    /* from include/tc_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "EVX_SEND_FAIL"))              return (EVX_SEND_FAIL); 
    if (streq_nc (str, "EVX_RPC_FAIL"))               return (EVX_RPC_FAIL); 
    if (streq_nc (str, "EVX_STACK_CONTENT_FAIL"))     return (EVX_STACK_CONTENT_FAIL); 
    if (streq_nc (str, "EVX_ALL_TRAP"))               return (EVX_ALL_TRAP); 
    if (streq_nc (str, "EVX_EXPRESSION_TOO_LONG"))    return (EVX_EXPRESSION_TOO_LONG); 
    if (streq_nc (str, "EVX_GET_EXPR_FAIL"))          return (EVX_GET_EXPR_FAIL); 
    if (streq_nc (str, "EVX_SET_EXPR_FAIL"))          return (EVX_SET_EXPR_FAIL); 
    if (streq_nc (str, "EVX_BAD_EXPR"))               return (EVX_BAD_EXPR); 
    if (streq_nc (str, "EVX_BAD_OBJECT"))             return (EVX_BAD_OBJECT); 
    if (streq_nc (str, "EVX_OBJECT_FAIL"))            return (EVX_OBJECT_FAIL); 
    if (streq_nc (str, "EVX_STRING_TOO_LONG"))        return (EVX_STRING_TOO_LONG); 
    if (streq_nc (str, "EVX_BAD_ETIC"))               return (EVX_BAD_ETIC); 
    if (streq_nc (str, "EVX_BAD_ENTRY_POINT"))        return (EVX_BAD_ENTRY_POINT); 
    if (streq_nc (str, "EVX_READ_DPRO_FAIL"))         return (EVX_READ_DPRO_FAIL); 
    if (streq_nc (str, "EVX_SET_DPRO_FAIL"))          return (EVX_SET_DPRO_FAIL); 
    if (streq_nc (str, "EVX_EVAL_TYPE_NOT_SINGLE"))   return (EVX_EVAL_TYPE_NOT_SINGLE); 
    if (streq_nc (str, "EVX_GET_EXPR_BAD_SLICE"))     return (EVX_GET_EXPR_BAD_SLICE); 
    if (streq_nc (str, "EVX_GET_EXPR_ARRAY_TOO_BIG"))    return (EVX_GET_EXPR_ARRAY_TOO_BIG); 
    if (streq_nc (str, "EVX_GET_EXPR_STRING_TOO_BIG"))   return (EVX_GET_EXPR_STRING_TOO_BIG); 
    if (streq_nc (str, "EVX_INVALID_CALC"))      return (EVX_INVALID_CALC); 
    if (streq_nc (str, "EVX_INVALID_PG"))        return (EVX_INVALID_PG); 
    if (streq_nc (str, "EVX_INVALID_CAP"))       return (EVX_INVALID_CAP); 
    if (streq_nc (str, "EVX_BAD_EXPR_TYPE"))          return (EVX_BAD_EXPR_TYPE); 
    if (streq_nc (str, "EVX_INVALID_LOT_TYPE"))          return (EVX_INVALID_LOT_TYPE); 
    if (streq_nc (str, "EVX_INVALID_PARTIAL_OR_FINAL"))     return (EVX_INVALID_PARTIAL_OR_FINAL); 
    }
    /* from include/tm_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "TM_DEAD"))                 return (TM_DEAD); 
    if (streq_nc (str, "TM_NO_DRVR"))              return (TM_NO_DRVR); 
    if (streq_nc (str, "TM_BAD_ID"))               return (TM_BAD_ID); 
    if (streq_nc (str, "TM_BAD_RD_FLAGS"))         return (TM_BAD_RD_FLAGS); 
    if (streq_nc (str, "TM_BAD_XFER_FLAGS"))       return (TM_BAD_XFER_FLAGS); 
    if (streq_nc (str, "TM_DATA_ERROR"))           return (TM_DATA_ERROR); 
    if (streq_nc (str, "TM_ADDR_ERROR"))           return (TM_ADDR_ERROR); 
    if (streq_nc (str, "TM_HALTED"))               return (TM_HALTED); 
    if (streq_nc (str, "TM_BAD_LOAD_HS"))          return (TM_BAD_LOAD_HS); 
    if (streq_nc (str, "TM_ILLEGAL_COOKIE"))       return (TM_ILLEGAL_COOKIE); 
    if (streq_nc (str, "TM_BAD_HANDSHAKE"))        return (TM_BAD_HANDSHAKE); 
    if (streq_nc (str, "TM_BAD_STORED_STATE"))     return (TM_BAD_STORED_STATE); 
    if (streq_nc (str, "TM_BAD_TH_STATE_ID"))      return (TM_BAD_TH_STATE_ID); 
    if (streq_nc (str, "TM_BAD_SYNC_STATE_ID"))    return (TM_BAD_SYNC_STATE_ID); 
    if (streq_nc (str, "TM_BAD_CBITS_STATE_ID"))   return (TM_BAD_CBITS_STATE_ID); 
    if (streq_nc (str, "TM_BAD_USE_STATES"))       return (TM_BAD_USE_STATES); 
    if (streq_nc (str, "TM_BAD_TH_STATES"))        return (TM_BAD_TH_STATES); 
    if (streq_nc (str, "TM_BAD_SYNC_STATES"))      return (TM_BAD_SYNC_STATES); 
    if (streq_nc (str, "TM_BAD_CBITS_STATES"))     return (TM_BAD_CBITS_STATES); 
    if (streq_nc (str, "TM_WRONG_DATA_TYPE"))         return (TM_WRONG_DATA_TYPE); 
    if (streq_nc (str, "TM_BAD_READBACK"))            return (TM_BAD_READBACK); 
    if (streq_nc (str, "TM_BAD_HSS_TAG_ID"))          return (TM_BAD_HSS_TAG_ID); 
    }
    /* from include/trp_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "TRP_STEP"))                return (TRP_STEP); 
    if (streq_nc (str, "TRP_BREAKPOINT"))          return (TRP_BREAKPOINT); 
    if (streq_nc (str, "TRP_BAD_IFF"))             return (TRP_BAD_IFF); 
    if (streq_nc (str, "TRP_BAD_LEVEL"))           return (TRP_BAD_LEVEL); 
    if (streq_nc (str, "TRP_END_OF_LINE"))         return (TRP_END_OF_LINE); 
    if (streq_nc (str, "TRP_STOP"))                return (TRP_STOP); 
    if (streq_nc (str, "TRP_HALT"))                return (TRP_HALT); 
    if (streq_nc (str, "TRP_NO_RETURN"))           return (TRP_NO_RETURN); 
    }
    /* from include/vp_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "VP_Q_OVERFLOW"))           return (VP_Q_OVERFLOW); 
    if (streq_nc (str, "VP_ILL_OPCODE"))           return (VP_ILL_OPCODE); 
    if (streq_nc (str, "VP_UNEXP_P_INTERRUPT"))    return (VP_UNEXP_P_INTERRUPT); 
    if (streq_nc (str, "VP_UNEXP_INTERRUPT"))      return (VP_UNEXP_INTERRUPT); 
    if (streq_nc (str, "VP_TRAP_01_FAIL"))         return (VP_TRAP_01_FAIL); 
    if (streq_nc (str, "VP_TRAP_61_FAIL"))         return (VP_TRAP_61_FAIL); 
    if (streq_nc (str, "VP_TRAP_09_FAIL"))         return (VP_TRAP_09_FAIL); 
    if (streq_nc (str, "VP_NO_IAS_OR_UCD"))        return (VP_NO_IAS_OR_UCD); 
    if (streq_nc (str, "VP_BAD_BYTE_INC"))         return (VP_BAD_BYTE_INC); 
    if (streq_nc (str, "VP_BAD_ARG_COUNT"))        return (VP_BAD_ARG_COUNT); 
    if (streq_nc (str, "VP_FFT_TOO_SHORT"))        return (VP_FFT_TOO_SHORT); 
    if (streq_nc (str, "VP_FFT_TOO_LONG"))         return (VP_FFT_TOO_LONG); 
    if (streq_nc (str, "VP_ACC1_AS_ARG_2"))        return (VP_ACC1_AS_ARG_2); 
    if (streq_nc (str, "VP_FFT_COEFF_LOAD"))       return (VP_FFT_COEFF_LOAD); 
    if (streq_nc (str, "VP_VOPCNT_BITS"))          return (VP_VOPCNT_BITS); 
    if (streq_nc (str, "VP_NO_INIT"))              return (VP_NO_INIT); 
    if (streq_nc (str, "VP_ILL_TYPE"))             return (VP_ILL_TYPE); 
    if (streq_nc (str, "VP_TRAP_31_FAIL"))         return (VP_TRAP_31_FAIL); 
    if (streq_nc (str, "VP_ILL_PRECISION"))        return (VP_ILL_PRECISION); 
    if (streq_nc (str, "VP_SCRATCH_OVERFLOW"))     return (VP_SCRATCH_OVERFLOW); 
    if (streq_nc (str, "VP_UNKNOWN_STATUS"))       return (VP_UNKNOWN_STATUS); 
    if (streq_nc (str, "VP_CANT_CHAIN"))           return (VP_CANT_CHAIN); 
    if (streq_nc (str, "VP_CHAIN_OVERFLOW"))       return (VP_CHAIN_OVERFLOW); 
    if (streq_nc (str, "VP_ILL_CHAIN_ENTRY"))      return (VP_ILL_CHAIN_ENTRY); 
    if (streq_nc (str, "VP_BAD_FFT_SIZE"))         return (VP_BAD_FFT_SIZE); 
    if (streq_nc (str, "VP_BAD_FILTER_LENGTH"))    return (VP_BAD_FILTER_LENGTH); 
    if (streq_nc (str, "VP_LOAD_ERROR"))           return (VP_LOAD_ERROR); 
    if (streq_nc (str, "VP_STATUS_ERROR"))         return (VP_STATUS_ERROR); 
    if (streq_nc (str, "VP_ENVELOPE_LEN"))         return (VP_ENVELOPE_LEN); 
    if (streq_nc (str, "VP_LEN_ZERO"))             return (VP_LEN_ZERO); 
    if (streq_nc (str, "VP_V1_ILL_ACC_USE"))       return (VP_V1_ILL_ACC_USE); 
    if (streq_nc (str, "VP_V2_ILL_ACC_USE"))       return (VP_V2_ILL_ACC_USE); 
    if (streq_nc (str, "VP_V3_ILL_ACC_USE"))       return (VP_V3_ILL_ACC_USE); 
    if (streq_nc (str, "VP_V4_ILL_ACC_USE"))       return (VP_V4_ILL_ACC_USE); 
    if (streq_nc (str, "VP_ILL_ACC_USE"))          return (VP_ILL_ACC_USE); 
    if (streq_nc (str, "VP_APICK_NO_SUPPORT"))     return (VP_APICK_NO_SUPPORT); 
    if (streq_nc (str, "VP_INVALID_SHIFT"))        return (VP_INVALID_SHIFT); 
    if (streq_nc (str, "VP_INDEX_BOUNDS"))         return (VP_INDEX_BOUNDS); 
    if (streq_nc (str, "VP_LENGTH_POW2"))          return (VP_LENGTH_POW2); 
    if (streq_nc (str, "VP_FFT_SIZE"))             return (VP_FFT_SIZE); 
    if (streq_nc (str, "VP_SUNTC_DISABLE"))        return (VP_SUNTC_DISABLE); 
    if (streq_nc (str, "VP_BAD_BIF"))              return (VP_BAD_BIF); 
    if (streq_nc (str, "VP_NOT_PRESENT"))          return (VP_NOT_PRESENT); 
    if (streq_nc (str, "VP_SKYI_2K_TOUT"))         return (VP_SKYI_2K_TOUT); 
    if (streq_nc (str, "VP_SKYI_8K_TOUT"))         return (VP_SKYI_8K_TOUT); 
    if (streq_nc (str, "VP_SKYII_2KSP_TOUT"))      return (VP_SKYII_2KSP_TOUT); 
    if (streq_nc (str, "VP_SKYII_8KSP_TOUT"))      return (VP_SKYII_8KSP_TOUT); 
    if (streq_nc (str, "VP_SKYII_2KSPDP_TOUT"))    return (VP_SKYII_2KSPDP_TOUT); 
    if (streq_nc (str, "VP_SKYII_8KSPDP_TOUT"))    return (VP_SKYII_8KSPDP_TOUT); 
    if (streq_nc (str, "VP_SKY3_8KSPDP_TOUT"))     return (VP_SKY3_8KSPDP_TOUT); 
    if (streq_nc (str, "VP_SKYI_2K_FAIL"))         return (VP_SKYI_2K_FAIL); 
    if (streq_nc (str, "VP_SKYI_8K_FAIL"))         return (VP_SKYI_8K_FAIL); 
    if (streq_nc (str, "VP_SKYII_2KSP_FAIL"))      return (VP_SKYII_2KSP_FAIL); 
    if (streq_nc (str, "VP_SKYII_8KSP_FAIL"))      return (VP_SKYII_8KSP_FAIL); 
    if (streq_nc (str, "VP_SKYII_2KSPDP_FAIL"))    return (VP_SKYII_2KSPDP_FAIL); 
    if (streq_nc (str, "VP_SKYII_8KSPDP_FAIL"))    return (VP_SKYII_8KSPDP_FAIL); 
    if (streq_nc (str, "VP_SKY3_8KSPDP_FAIL"))     return (VP_SKY3_8KSPDP_FAIL); 
    if (streq_nc (str, "VP_SKY3_NPLACE"))          return (VP_SKY3_NPLACE); 
    if (streq_nc (str, "VP_SKY3_ERR_A64"))         return (VP_SKY3_ERR_A64); 
    if (streq_nc (str, "VP_SKY3_ERR_NOINIT"))      return (VP_SKY3_ERR_NOINIT); 
    if (streq_nc (str, "VP_SKY3_ERR_CHAINOFF"))    return (VP_SKY3_ERR_CHAINOFF); 
    if (streq_nc (str, "VP_SKY3_ERR_CHAINON"))     return (VP_SKY3_ERR_CHAINON); 
    }
    /* from include/cbits_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "CBITS_BAD_EVENT"))                  return (CBITS_BAD_EVENT); 
    if (streq_nc (str, "CBITS_BAD_COOKIE"))                 return (CBITS_BAD_COOKIE); 
    if (streq_nc (str, "CBITS_BAD_OPCODE_FOUND"))           return (CBITS_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "CBITS_BAD_HANDSHAKE"))              return (CBITS_BAD_HANDSHAKE); 
    if (streq_nc (str, "CBITS_PANIC"))                      return (CBITS_PANIC); 
    if (streq_nc (str, "CBITS_BAD_BANK"))                   return (CBITS_BAD_BANK); 
    if (streq_nc (str, "CBITS_BAD_LCL_VAR"))                return (CBITS_BAD_LCL_VAR); 
    if (streq_nc (str, "CBITS_BAD_LCL_LST"))                return (CBITS_BAD_LCL_LST); 
    if (streq_nc (str, "CBITS_BAD_STORED_STATE"))           return (CBITS_BAD_STORED_STATE); 
    if (streq_nc (str, "CBITS_BAD_ADDRESS"))                return (CBITS_BAD_ADDRESS); 
    if (streq_nc (str, "CBITS_BAD_LIST2"))                  return (CBITS_BAD_LIST2); 
    if (streq_nc (str, "CBITS_BUS_ERROR"))                  return (CBITS_BUS_ERROR); 
    if (streq_nc (str, "CBITS_ADR_ERROR"))                  return (CBITS_ADR_ERROR); 
    if (streq_nc (str, "CBITS_NO_ACTIVE_HEAD"))             return (CBITS_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "CBITS_BAD_USE_STATES"))             return (CBITS_BAD_USE_STATES); 
    if (streq_nc (str, "CBITS_LOGIC_ERR"))                  return (CBITS_LOGIC_ERR); 
    if (streq_nc (str, "CBITS_FAST_FFT_NO_SINE_TABLES"))    return (CBITS_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "CBITS_FFT_BAD_LENGTH"))             return (CBITS_FFT_BAD_LENGTH); 
    if (streq_nc (str, "CBITS_STRING_TOO_LONG"))            return (CBITS_STRING_TOO_LONG); 
    if (streq_nc (str, "CBITS_BASELINE_OVERFLOW"))          return (CBITS_BASELINE_OVERFLOW); 
    if (streq_nc (str, "CBITS_BAD_DATA_FLAG"))              return (CBITS_BAD_DATA_FLAG); 
    if (streq_nc (str, "CBITS_BAD_BIT_IN_LIST"))            return (CBITS_BAD_BIT_IN_LIST); 
    if (streq_nc (str, "CBITS_NESTED_EVENTS"))              return (CBITS_NESTED_EVENTS); 
    if (streq_nc (str, "CBITS_INTR_HANDLER_NOT_INIT"))      return (CBITS_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/sms_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "SMS_BAD_EVENT"))                    return (SMS_BAD_EVENT); 
    if (streq_nc (str, "SMS_BAD_COOKIE"))                   return (SMS_BAD_COOKIE); 
    if (streq_nc (str, "SMS_BAD_OPCODE_FOUND"))             return (SMS_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "SMS_BAD_HANDSHAKE"))                return (SMS_BAD_HANDSHAKE); 
    if (streq_nc (str, "SMS_PANIC"))                        return (SMS_PANIC); 
    if (streq_nc (str, "SMS_BAD_BANK"))                     return (SMS_BAD_BANK); 
    if (streq_nc (str, "SMS_BAD_LCL_VAR"))                  return (SMS_BAD_LCL_VAR); 
    if (streq_nc (str, "SMS_BAD_LCL_LST"))                  return (SMS_BAD_LCL_LST); 
    if (streq_nc (str, "SMS_BAD_STORED_STATE"))             return (SMS_BAD_STORED_STATE); 
    if (streq_nc (str, "SMS_BAD_ADDRESS"))                  return (SMS_BAD_ADDRESS); 
    if (streq_nc (str, "SMS_BAD_LIST2"))                    return (SMS_BAD_LIST2); 
    if (streq_nc (str, "SMS_BUS_ERROR"))                    return (SMS_BUS_ERROR); 
    if (streq_nc (str, "SMS_ADR_ERROR"))                    return (SMS_ADR_ERROR); 
    if (streq_nc (str, "SMS_NO_ACTIVE_HEAD"))               return (SMS_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "SMS_BAD_USE_STATES"))               return (SMS_BAD_USE_STATES); 
    if (streq_nc (str, "SMS_LOGIC_ERR"))                    return (SMS_LOGIC_ERR); 
    if (streq_nc (str, "SMS_FAST_FFT_NO_SINE_TABLES"))      return (SMS_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "SMS_FFT_BAD_LENGTH"))               return (SMS_FFT_BAD_LENGTH); 
    if (streq_nc (str, "SMS_STRING_TOO_LONG"))              return (SMS_STRING_TOO_LONG); 
    if (streq_nc (str, "SMS_BASELINE_OVERFLOW"))            return (SMS_BASELINE_OVERFLOW); 
    if (streq_nc (str, "SMS_UNKNOWN_CALC"))                 return (SMS_UNKNOWN_CALC); 
    if (streq_nc (str, "SMS_INV_EXEC_FUNC"))                return (SMS_INV_EXEC_FUNC); 
    if (streq_nc (str, "SMS_VAR_EXISTS"))                   return (SMS_VAR_EXISTS); 
    if (streq_nc (str, "SMS_UNKNOWN_VAR"))                  return (SMS_UNKNOWN_VAR); 
    if (streq_nc (str, "SMS_ALREADY_BEGAN"))                return (SMS_ALREADY_BEGAN); 
    if (streq_nc (str, "SMS_BEGIN_REQD"))                   return (SMS_BEGIN_REQD); 
    if (streq_nc (str, "SMS_UNKNOWN_PAT"))                  return (SMS_UNKNOWN_PAT); 
    if (streq_nc (str, "SMS_BAD_APK"))                      return (SMS_BAD_APK); 
    if (streq_nc (str, "SMS_NO_SELECT"))                    return (SMS_NO_SELECT); 
    if (streq_nc (str, "SMS_UNKNOWN_REG"))                  return (SMS_UNKNOWN_REG); 
    if (streq_nc (str, "SMS_SRC_CLK_OVERCONSTRAINT"))       return (SMS_SRC_CLK_OVERCONSTRAINT); 
    if (streq_nc (str, "SMS_BAD_SRC_CLK"))                  return (SMS_BAD_SRC_CLK); 
    if (streq_nc (str, "SMS_SRC_UNPREPARED"))               return (SMS_SRC_UNPREPARED); 
    if (streq_nc (str, "SMS_DATA_UNAVAIL"))                 return (SMS_DATA_UNAVAIL); 
    if (streq_nc (str, "SMS_INVALID_FORCED_V"))             return (SMS_INVALID_FORCED_V); 
    if (streq_nc (str, "SMS_INVALID_ATTEN_VAL"))            return (SMS_INVALID_ATTEN_VAL); 
    if (streq_nc (str, "SMS_FAILED_FLASH_ACCESS"))          return (SMS_FAILED_FLASH_ACCESS); 
    if (streq_nc (str, "SMS_NOT_APPLICABLE_TO_HS"))         return (SMS_NOT_APPLICABLE_TO_HS); 
    if (streq_nc (str, "SMS_NOT_APPLICABLE_TO_HR"))         return (SMS_NOT_APPLICABLE_TO_HR); 
    if (streq_nc (str, "SMS_BAD_CHAN_LIST"))                return (SMS_BAD_CHAN_LIST); 
    if (streq_nc (str, "SMS_ILLEGAL_PAT"))                  return (SMS_ILLEGAL_PAT); 
    if (streq_nc (str, "SMS_UNKNOWN_LABEL"))                return (SMS_UNKNOWN_LABEL); 
    if (streq_nc (str, "SMS_VAR_NOT_FOUND"))                return (SMS_VAR_NOT_FOUND); 
    if (streq_nc (str, "SMS_INVALID_DATA_TYPE"))            return (SMS_INVALID_DATA_TYPE); 
    if (streq_nc (str, "SMS_BAD_FIRST_IDX"))                return (SMS_BAD_FIRST_IDX); 
    if (streq_nc (str, "SMS_FIRST_IDX_OUT_BOUNDS"))         return (SMS_FIRST_IDX_OUT_BOUNDS); 
    if (streq_nc (str, "SMS_BAD_SECOND_IDX"))               return (SMS_BAD_SECOND_IDX); 
    if (streq_nc (str, "SMS_SECOND_IDX_OUT_BOUNDS"))        return (SMS_SECOND_IDX_OUT_BOUNDS); 
    if (streq_nc (str, "SMS_R_BRACKET_EXPECTED"))           return (SMS_R_BRACKET_EXPECTED); 
    if (streq_nc (str, "SMS_OTHER_PROG_EXCEPT"))            return (SMS_OTHER_PROG_EXCEPT); 
    if (streq_nc (str, "SMS_ANY_OTHER_EXCEPT"))             return (SMS_ANY_OTHER_EXCEPT); 
    if (streq_nc (str, "SMS_HS_TH_INVALID_SRC"))            return (SMS_HS_TH_INVALID_SRC); 
    if (streq_nc (str, "SMS_INVALID_LABEL"))                return (SMS_INVALID_LABEL); 
    if (streq_nc (str, "SMS_INVALID_ACTION_LINE"))          return (SMS_INVALID_ACTION_LINE); 
    if (streq_nc (str, "SMS_VOLTAGE_OUT_OF_RANGE"))         return (SMS_VOLTAGE_OUT_OF_RANGE); 
    if (streq_nc (str, "SMS_ATTEN_OUT_OF_RANGE"))           return (SMS_ATTEN_OUT_OF_RANGE); 
    if (streq_nc (str, "SMS_NESTED_EVENTS"))                return (SMS_NESTED_EVENTS); 
    if (streq_nc (str, "SMS_INTR_HANDLER_NOT_INIT"))        return (SMS_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/sms_dist_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "SMS_DIST_BAD_EVENT"))               return (SMS_DIST_BAD_EVENT); 
    if (streq_nc (str, "SMS_DIST_BAD_COOKIE"))              return (SMS_DIST_BAD_COOKIE); 
    if (streq_nc (str, "SMS_DIST_BAD_OPCODE_FOUND"))        return (SMS_DIST_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "SMS_DIST_BAD_HANDSHAKE"))           return (SMS_DIST_BAD_HANDSHAKE); 
    if (streq_nc (str, "SMS_DIST_PANIC"))                   return (SMS_DIST_PANIC); 
    if (streq_nc (str, "SMS_DIST_BAD_BANK"))                return (SMS_DIST_BAD_BANK); 
    if (streq_nc (str, "SMS_DIST_BAD_LCL_VAR"))             return (SMS_DIST_BAD_LCL_VAR); 
    if (streq_nc (str, "SMS_DIST_BAD_LCL_LST"))             return (SMS_DIST_BAD_LCL_LST); 
    if (streq_nc (str, "SMS_DIST_BAD_STORED_STATE"))        return (SMS_DIST_BAD_STORED_STATE); 
    if (streq_nc (str, "SMS_DIST_BAD_ADDRESS"))             return (SMS_DIST_BAD_ADDRESS); 
    if (streq_nc (str, "SMS_DIST_BAD_LIST2"))               return (SMS_DIST_BAD_LIST2); 
    if (streq_nc (str, "SMS_DIST_BUS_ERROR"))               return (SMS_DIST_BUS_ERROR); 
    if (streq_nc (str, "SMS_DIST_ADR_ERROR"))               return (SMS_DIST_ADR_ERROR); 
    if (streq_nc (str, "SMS_DIST_NO_ACTIVE_HEAD"))          return (SMS_DIST_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "SMS_DIST_BAD_USE_STATES"))          return (SMS_DIST_BAD_USE_STATES); 
    if (streq_nc (str, "SMS_DIST_LOGIC_ERR"))               return (SMS_DIST_LOGIC_ERR); 
    if (streq_nc (str, "SMS_DIST_FAST_FFT_NO_SINE_TABLES")) return (SMS_DIST_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "SMS_DIST_FFT_BAD_LENGTH"))          return (SMS_DIST_FFT_BAD_LENGTH); 
    if (streq_nc (str, "SMS_DIST_STRING_TOO_LONG"))         return (SMS_DIST_STRING_TOO_LONG); 
    if (streq_nc (str, "SMS_DIST_BASELINE_OVERFLOW"))       return (SMS_DIST_BASELINE_OVERFLOW); 
    if (streq_nc (str, "SMS_DIST_CLK_OVERCONSTRAINT"))      return (SMS_DIST_CLK_OVERCONSTRAINT); 
    if (streq_nc (str, "SMS_DIST_BAD_FREQ"))                return (SMS_DIST_BAD_FREQ); 
    if (streq_nc (str, "SMS_DIST_BAD_APK"))                 return (SMS_DIST_BAD_APK); 
    if (streq_nc (str, "SMS_DIST_UNKNOWN_REG"))             return (SMS_DIST_UNKNOWN_REG); 
    if (streq_nc (str, "SMS_DIST_INV_EXEC_FUNC"))           return (SMS_DIST_INV_EXEC_FUNC); 
    if (streq_nc (str, "SMS_DIST_BAD_SYNC_PORT"))           return (SMS_DIST_BAD_SYNC_PORT); 
    if (streq_nc (str, "SMS_DIST_INVALID_ACTION"))          return (SMS_DIST_INVALID_ACTION); 
    if (streq_nc (str, "SMS_DIST_NESTED_EVENTS"))           return (SMS_DIST_NESTED_EVENTS); 
    if (streq_nc (str, "SMS_DIST_INTR_HANDLER_NOT_INIT"))   return (SMS_DIST_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/sync_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "SYNC_BAD_OPCODE"))         return (SYNC_BAD_OPCODE); 
    if (streq_nc (str, "SYNC_BAD_TRIG"))           return (SYNC_BAD_TRIG); 
    if (streq_nc (str, "SYNC_BAD_PORT"))           return (SYNC_BAD_PORT); 
    if (streq_nc (str, "SYNC_NO_PH_CTRL"))         return (SYNC_NO_PH_CTRL); 
    if (streq_nc (str, "SYNC_BAD_STORED_STATE"))   return (SYNC_BAD_STORED_STATE); 
    if (streq_nc (str, "SYNC_BAD_USE_STATES"))     return (SYNC_BAD_USE_STATES); 
    }
    /* from include/thm_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "THM_BAD_OPCODE"))          return (THM_BAD_OPCODE); 
    if (streq_nc (str, "THM_BAD_LINE"))            return (THM_BAD_LINE); 
    if (streq_nc (str, "THM_BAD_BANK"))            return (THM_BAD_BANK); 
    if (streq_nc (str, "THM_BAD_ACCESS"))          return (THM_BAD_ACCESS); 
    if (streq_nc (str, "THM_BAD_USE_STATES"))      return (THM_BAD_USE_STATES); 
    if (streq_nc (str, "THM_BAD_STORED_STATE"))    return (THM_BAD_STORED_STATE); 
    if (streq_nc (str, "THM_NO_SS_ALLOT"))         return (THM_NO_SS_ALLOT); 
    if (streq_nc (str, "THM_SS_NOT_ALLOT"))        return (THM_SS_NOT_ALLOT); 
    }
    /* from include/cex_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "CEX_NEED_ONOFF_SWITCH"))  return (CEX_NEED_ONOFF_SWITCH); 
    if (streq_nc (str, "CEX_NO_FILT_CNT"))     return (CEX_NO_FILT_CNT); 
    if (streq_nc (str, "CEX_UNKNOWN_SW"))      return (CEX_UNKNOWN_SW); 
    if (streq_nc (str, "CEX_ILL_VAL"))         return (CEX_ILL_VAL); 
    if (streq_nc (str, "CEX_NO_SET_ARRAYS"))   return (CEX_NO_SET_ARRAYS); 
    if (streq_nc (str, "CEX_CANT_OPEN_FILE"))  return (CEX_CANT_OPEN_FILE); 
    if (streq_nc (str, "CEX_INVALID_PRINTER"))     return (CEX_INVALID_PRINTER); 
    if (streq_nc (str, "CEX_CANT_SET_PRINTER"))    return (CEX_CANT_SET_PRINTER); 
    if (streq_nc (str, "CEX_UNEXPECTED_REPLY"))    return (CEX_UNEXPECTED_REPLY); 
    if (streq_nc (str, "CEX_LINE_TOO_LONG"))        return (CEX_LINE_TOO_LONG); 
    if (streq_nc (str, "CEX_FORCE_NOT_ALLOWED"))   return (CEX_FORCE_NOT_ALLOWED); 
    if (streq_nc (str, "CEX_NOWAIT_NOT_ALLOWED"))  return (CEX_NOWAIT_NOT_ALLOWED); 
    if (streq_nc (str, "CEX_SWITCH_ERROR"))        return (CEX_SWITCH_ERROR); 
    if (streq_nc (str, "CEX_OPTION_ERROR"))        return (CEX_OPTION_ERROR); 
    if (streq_nc (str, "CEX_UNKNOWN_OPT"))         return (CEX_UNKNOWN_OPT); 
    }
    /* from include/ste_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "STE_NOT_ENTRY"))       return (STE_NOT_ENTRY); 
    if (streq_nc (str, "STE_BAD_LEN"))         return (STE_BAD_LEN); 
    if (streq_nc (str, "STE_BAD_BOUNDS"))      return (STE_BAD_BOUNDS); 
    if (streq_nc (str, "STE_NO_PATTERN"))      return (STE_NO_PATTERN); 
    if (streq_nc (str, "STE_BAD_PATTERN"))     return (STE_BAD_PATTERN); 
    if (streq_nc (str, "STE_NOT_LOADED"))      return (STE_NOT_LOADED); 
    if (streq_nc (str, "STE_NOT_LOOPING"))     return (STE_NOT_LOOPING); 
    }
    /* from include/aws_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "AWS_BAD_EVENT"))                    return (AWS_BAD_EVENT); 
    if (streq_nc (str, "AWS_BAD_COOKIE"))                   return (AWS_BAD_COOKIE); 
    if (streq_nc (str, "AWS_BAD_OPCODE_FOUND"))             return (AWS_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "AWS_BAD_HANDSHAKE"))                return (AWS_BAD_HANDSHAKE); 
    if (streq_nc (str, "AWS_PANIC"))                        return (AWS_PANIC); 
    if (streq_nc (str, "AWS_BAD_BANK"))                     return (AWS_BAD_BANK); 
    if (streq_nc (str, "AWS_BAD_LCL_VAR"))                  return (AWS_BAD_LCL_VAR); 
    if (streq_nc (str, "AWS_BAD_LCL_LST"))                  return (AWS_BAD_LCL_LST); 
    if (streq_nc (str, "AWS_BAD_STORED_STATE"))             return (AWS_BAD_STORED_STATE); 
    if (streq_nc (str, "AWS_BAD_ADDRESS"))                  return (AWS_BAD_ADDRESS); 
    if (streq_nc (str, "AWS_BAD_LIST2"))                    return (AWS_BAD_LIST2); 
    if (streq_nc (str, "AWS_BUS_ERROR"))                    return (AWS_BUS_ERROR); 
    if (streq_nc (str, "AWS_ADR_ERROR"))                    return (AWS_ADR_ERROR); 
    if (streq_nc (str, "AWS_NO_ACTIVE_HEAD"))               return (AWS_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "AWS_BAD_USE_STATES"))               return (AWS_BAD_USE_STATES); 
    if (streq_nc (str, "AWS_LOGIC_ERR"))                    return (AWS_LOGIC_ERR); 
    if (streq_nc (str, "AWS_FAST_FFT_NO_SINE_TABLES"))      return (AWS_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "AWS_FFT_BAD_LENGTH"))               return (AWS_FFT_BAD_LENGTH); 
    if (streq_nc (str, "AWS_STRING_TOO_LONG"))              return (AWS_STRING_TOO_LONG); 
    if (streq_nc (str, "AWS_BASELINE_OVERFLOW"))            return (AWS_BASELINE_OVERFLOW); 
    if (streq_nc (str, "AWS_INTERNAL_ERROR"))               return (AWS_INTERNAL_ERROR); 
    if (streq_nc (str, "AWS_GPIB_WRITE_TO"))                return (AWS_GPIB_WRITE_TO); 
    if (streq_nc (str, "AWS_GPIB_READ_TO"))                 return (AWS_GPIB_READ_TO); 
    if (streq_nc (str, "AWS_NOT_INITALIZED"))               return (AWS_NOT_INITALIZED); 
    if (streq_nc (str, "AWS_BAD_HW"))                       return (AWS_BAD_HW); 
    if (streq_nc (str, "AWS_BAD_OUTPUT"))                   return (AWS_BAD_OUTPUT); 
    if (streq_nc (str, "AWS_800_B_BAD_OFF"))                return (AWS_800_B_BAD_OFF); 
    if (streq_nc (str, "AWS_800_A_BAD_OFF"))                return (AWS_800_A_BAD_OFF); 
    if (streq_nc (str, "AWS_1000_B_BAD_OFF"))               return (AWS_1000_B_BAD_OFF); 
    if (streq_nc (str, "AWS_1000_A_BAD_OFF"))               return (AWS_1000_A_BAD_OFF); 
    if (streq_nc (str, "AWS_STORE_SS_ERR"))                 return (AWS_STORE_SS_ERR); 
    if (streq_nc (str, "AWS_LOAD_SS_ERR"))                  return (AWS_LOAD_SS_ERR); 
    if (streq_nc (str, "AWS_ALLOT_SS_ERR"))                 return (AWS_ALLOT_SS_ERR); 
    if (streq_nc (str, "AWS_1000_BAD_TRIG"))                return (AWS_1000_BAD_TRIG); 
    if (streq_nc (str, "AWS_800_BAD_TRIG"))                 return (AWS_800_BAD_TRIG); 
    if (streq_nc (str, "AWS_1000_BAD_CLOCK"))               return (AWS_1000_BAD_CLOCK); 
    if (streq_nc (str, "AWS_800_BAD_CLOCK"))                return (AWS_800_BAD_CLOCK); 
    if (streq_nc (str, "AWS_BAD_STD_WAVE"))                 return (AWS_BAD_STD_WAVE); 
    if (streq_nc (str, "AWS_SDCL_ERROR"))                   return (AWS_SDCL_ERROR); 
    if (streq_nc (str, "AWS_SPOLL_GPIB_ERROR"))             return (AWS_SPOLL_GPIB_ERROR); 
    if (streq_nc (str, "AWS_UNKNOWN_GLOBAL_OP"))            return (AWS_UNKNOWN_GLOBAL_OP); 
    if (streq_nc (str, "AWS_2K_NOT_ENUF_PTS"))              return (AWS_2K_NOT_ENUF_PTS); 
    if (streq_nc (str, "AWS_STS_2K_WARN"))                  return (AWS_STS_2K_WARN); 
    if (streq_nc (str, "AWS_STS_2K_ERR"))                   return (AWS_STS_2K_ERR); 
    if (streq_nc (str, "AWS_STS_2K_UNKN"))                  return (AWS_STS_2K_UNKN); 
    if (streq_nc (str, "AWS_NESTED_EVENTS"))                return (AWS_NESTED_EVENTS); 
    if (streq_nc (str, "AWS_INTR_HANDLER_NOT_INIT"))        return (AWS_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/inventory_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "INVENTORY_BAD_BOARD_HANDLE"))      return (INVENTORY_BAD_BOARD_HANDLE); 
    if (streq_nc (str, "INVENTORY_ALLOCATION_ERROR"))      return (INVENTORY_ALLOCATION_ERROR); 
    if (streq_nc (str, "INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS"))   return (INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS); 
    if (streq_nc (str, "INVENTORY_BAD_REBUILD"))     return (INVENTORY_BAD_REBUILD); 
    if (streq_nc (str, "INVENTORY_IU_NOT_PRESENT"))    return (INVENTORY_IU_NOT_PRESENT); 
    if (streq_nc (str, "INVENTORY_NOT_A_UTH_BOARD"))   return (INVENTORY_NOT_A_UTH_BOARD); 
    }
    /* from include/directed_cal_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "DIR_CAL_INTERNAL_ERROR"))           return (DIR_CAL_INTERNAL_ERROR); 
    if (streq_nc (str, "DIR_CAL_CANT_FIND_PRODUCT_FILE"))   return (DIR_CAL_CANT_FIND_PRODUCT_FILE); 
    if (streq_nc (str, "DIR_CAL_CANT_OPEN_PRODUCT_FILE"))   return (DIR_CAL_CANT_OPEN_PRODUCT_FILE); 
    if (streq_nc (str, "DIR_CAL_PARSING_ERROR"))            return (DIR_CAL_PARSING_ERROR); 
    if (streq_nc (str, "DIR_CAL_CANT_FIND_CALSPEC_FILE"))   return (DIR_CAL_CANT_FIND_CALSPEC_FILE); 
    if (streq_nc (str, "DIR_CAL_CANT_OPEN_CALSPEC_FILE"))   return (DIR_CAL_CANT_OPEN_CALSPEC_FILE); 
    if (streq_nc (str, "DIR_CAL_NEED_TESTHEAD_FOR_CF"))     return (DIR_CAL_NEED_TESTHEAD_FOR_CF); 
    if (streq_nc (str, "DIR_CAL_CANT_OPEN_CALFACTORS"))     return (DIR_CAL_CANT_OPEN_CALFACTORS); 
    if (streq_nc (str, "DIR_CAL_UNSUPPORTED_DATA_TYPE"))    return (DIR_CAL_UNSUPPORTED_DATA_TYPE); 
    if (streq_nc (str, "DIR_CAL_FUNCTION_UNSUPPORTED"))     return (DIR_CAL_FUNCTION_UNSUPPORTED); 
    if (streq_nc (str, "DIR_CAL_NO_WHITESPACE_ERROR"))      return (DIR_CAL_NO_WHITESPACE_ERROR); 
    if (streq_nc (str, "DIR_CAL_INVENTORY_BOARD_GONE"))     return (DIR_CAL_INVENTORY_BOARD_GONE); 
    if (streq_nc (str, "DIR_CAL_INVENTORY_BOARD_WRONG"))    return (DIR_CAL_INVENTORY_BOARD_WRONG); 
    }
    /* from include/rfp_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "RFP_BAD_EVENT"))                    return (RFP_BAD_EVENT); 
    if (streq_nc (str, "RFP_BAD_COOKIE"))                   return (RFP_BAD_COOKIE); 
    if (streq_nc (str, "RFP_BAD_OPCODE_FOUND"))             return (RFP_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "RFP_BAD_HANDSHAKE"))                return (RFP_BAD_HANDSHAKE); 
    if (streq_nc (str, "RFP_PANIC"))                        return (RFP_PANIC); 
    if (streq_nc (str, "RFP_BAD_BANK"))                     return (RFP_BAD_BANK); 
    if (streq_nc (str, "RFP_BAD_LCL_VAR"))                  return (RFP_BAD_LCL_VAR); 
    if (streq_nc (str, "RFP_BAD_LCL_LST"))                  return (RFP_BAD_LCL_LST); 
    if (streq_nc (str, "RFP_BAD_STORED_STATE"))             return (RFP_BAD_STORED_STATE); 
    if (streq_nc (str, "RFP_BAD_ADDRESS"))                  return (RFP_BAD_ADDRESS); 
    if (streq_nc (str, "RFP_BAD_LIST2"))                    return (RFP_BAD_LIST2); 
    if (streq_nc (str, "RFP_BUS_ERROR"))                    return (RFP_BUS_ERROR); 
    if (streq_nc (str, "RFP_ADR_ERROR"))                    return (RFP_ADR_ERROR); 
    if (streq_nc (str, "RFP_NO_ACTIVE_HEAD"))               return (RFP_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "RFP_BAD_USE_STATES"))               return (RFP_BAD_USE_STATES); 
    if (streq_nc (str, "RFP_LOGIC_ERR"))                    return (RFP_LOGIC_ERR); 
    if (streq_nc (str, "RFP_FAST_FFT_NO_SINE_TABLES"))      return (RFP_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "RFP_FFT_BAD_LENGTH"))               return (RFP_FFT_BAD_LENGTH); 
    if (streq_nc (str, "RFP_STRING_TOO_LONG"))              return (RFP_STRING_TOO_LONG); 
    if (streq_nc (str, "RFP_BASELINE_OVERFLOW"))            return (RFP_BASELINE_OVERFLOW); 
    if (streq_nc (str, "RFP_BAD_GB_DATA"))                  return (RFP_BAD_GB_DATA); 
    if (streq_nc (str, "RFP_INVALID_LCL_VAR"))              return (RFP_INVALID_LCL_VAR); 
    if (streq_nc (str, "RFP_BAD_CAL_FACTOR_OFFSET"))        return (RFP_BAD_CAL_FACTOR_OFFSET); 
    if (streq_nc (str, "RFP_LCL_VAR_DEPTH_EXCEEDED"))       return (RFP_LCL_VAR_DEPTH_EXCEEDED); 
    if (streq_nc (str, "RFP_UNEXPECTED_ERROR"))             return (RFP_UNEXPECTED_ERROR); 
    if (streq_nc (str, "RFP_BAD_FREQ_VALUE"))               return (RFP_BAD_FREQ_VALUE); 
    if (streq_nc (str, "RFP_BAD_LVL_VALUE"))                return (RFP_BAD_LVL_VALUE); 
    if (streq_nc (str, "RFP_GPIB_WRITE_ERROR"))             return (RFP_GPIB_WRITE_ERROR); 
    if (streq_nc (str, "RFP_GPIB_READ_ERROR"))              return (RFP_GPIB_READ_ERROR); 
    if (streq_nc (str, "RFP_GPIB_INIT_ERROR"))              return (RFP_GPIB_INIT_ERROR); 
    if (streq_nc (str, "RFP_BAD_RESBW_VALUE"))              return (RFP_BAD_RESBW_VALUE); 
    if (streq_nc (str, "RFP_INV_SAVE_RAW_DATA"))            return (RFP_INV_SAVE_RAW_DATA); 
    if (streq_nc (str, "RFP_INV_SAVE_CONV_DATA"))           return (RFP_INV_SAVE_CONV_DATA); 
    if (streq_nc (str, "RFP_READ_SAVE_DEBUG_ONLY"))         return (RFP_READ_SAVE_DEBUG_ONLY); 
    if (streq_nc (str, "RFP_SRC_PORT1_FREQ"))               return (RFP_SRC_PORT1_FREQ); 
    if (streq_nc (str, "RFP_SRC_PORT1_LVL"))                return (RFP_SRC_PORT1_LVL); 
    if (streq_nc (str, "RFP_SRC_PORT1_TT_FREQ"))            return (RFP_SRC_PORT1_TT_FREQ); 
    if (streq_nc (str, "RFP_SRC_PORT1_TT_LVL"))             return (RFP_SRC_PORT1_TT_LVL); 
    if (streq_nc (str, "RFP_SRC_PORT234_FREQ"))             return (RFP_SRC_PORT234_FREQ); 
    if (streq_nc (str, "RFP_SRC_PORT234_LVL"))              return (RFP_SRC_PORT234_LVL); 
    if (streq_nc (str, "RFP_SRC_PORT234_TT_FREQ"))          return (RFP_SRC_PORT234_TT_FREQ); 
    if (streq_nc (str, "RFP_SRC_PORT234_TT_LVL"))           return (RFP_SRC_PORT234_TT_LVL); 
    if (streq_nc (str, "RFP_AUX_SRC_PORT_FREQ"))            return (RFP_AUX_SRC_PORT_FREQ); 
    if (streq_nc (str, "RFP_AUX_SRC_PORT_LVL"))             return (RFP_AUX_SRC_PORT_LVL); 
    if (streq_nc (str, "RFP_FREQ_OUTSIDE_CAL_RANGE"))       return (RFP_FREQ_OUTSIDE_CAL_RANGE); 
    if (streq_nc (str, "RFP_SW_FAULT"))                     return (RFP_SW_FAULT); 
    if (streq_nc (str, "RFP_INVALID_PORT_DATA"))            return (RFP_INVALID_PORT_DATA); 
    if (streq_nc (str, "RFP_GPIB_ERROR_BIT"))               return (RFP_GPIB_ERROR_BIT); 
    if (streq_nc (str, "RFP_GPIB_RD_STATUS0_ERR"))          return (RFP_GPIB_RD_STATUS0_ERR); 
    if (streq_nc (str, "RFP_GPIB_ILLEGAL_CHANNEL"))         return (RFP_GPIB_ILLEGAL_CHANNEL); 
    if (streq_nc (str, "RFP_RF_GENERATOR_NOT_AVAIL"))       return (RFP_RF_GENERATOR_NOT_AVAIL); 
    if (streq_nc (str, "RFP_RF_GENERATOR_BUSY"))            return (RFP_RF_GENERATOR_BUSY); 
    if (streq_nc (str, "RFP_PORT_BUSY"))                    return (RFP_PORT_BUSY); 
    if (streq_nc (str, "RFP_LO_IN_USE"))                    return (RFP_LO_IN_USE); 
    if (streq_nc (str, "RFP_LO_IS_SOURCE"))                 return (RFP_LO_IS_SOURCE); 
    if (streq_nc (str, "RFP_CANT_FIND_VALID_ATTEN_PATH"))   return (RFP_CANT_FIND_VALID_ATTEN_PATH); 
    if (streq_nc (str, "RFP_FREQ_TOO_HIGH_FOR_PATH"))       return (RFP_FREQ_TOO_HIGH_FOR_PATH); 
    if (streq_nc (str, "RFP_FREQ_TOO_LOW_FOR_PATH"))        return (RFP_FREQ_TOO_LOW_FOR_PATH); 
    if (streq_nc (str, "RFP_FREQ_TOO_LOW_FOR_GEN"))         return (RFP_FREQ_TOO_LOW_FOR_GEN); 
    if (streq_nc (str, "RFP_FREQ_TOO_HIGH_FOR_GEN"))        return (RFP_FREQ_TOO_HIGH_FOR_GEN); 
    if (streq_nc (str, "RFP_LEVEL_TOO_LOW_FOR_GEN"))        return (RFP_LEVEL_TOO_LOW_FOR_GEN); 
    if (streq_nc (str, "RFP_LEVEL_TOO_HIGH_FOR_GEN"))       return (RFP_LEVEL_TOO_HIGH_FOR_GEN); 
    if (streq_nc (str, "RFP_INVALID_ATTEN_PATH_SPECIFIED")) return (RFP_INVALID_ATTEN_PATH_SPECIFIED); 
    if (streq_nc (str, "RFP_NO_CALFACTORS_TO_SEARCH"))      return (RFP_NO_CALFACTORS_TO_SEARCH); 
    if (streq_nc (str, "RFP_NO_GEN_CALFACTORS_TO_SEARCH"))  return (RFP_NO_GEN_CALFACTORS_TO_SEARCH); 
    if (streq_nc (str, "RFP_DUPLICATE_CAL_FREQ"))           return (RFP_DUPLICATE_CAL_FREQ); 
    if (streq_nc (str, "RFP_CAN_ONLY_DO_ONE_TAB"))          return (RFP_CAN_ONLY_DO_ONE_TAB); 
    if (streq_nc (str, "RFP_INVALID_PIN_DATA"))             return (RFP_INVALID_PIN_DATA); 
    if (streq_nc (str, "RFP_PORT_NOT_CONNECTED"))           return (RFP_PORT_NOT_CONNECTED); 
    if (streq_nc (str, "RFP_SQA_SELF_TEST_FAILURE"))        return (RFP_SQA_SELF_TEST_FAILURE); 
    if (streq_nc (str, "RFP_THIS_FREQ_NOT_CALIBRATED"))     return (RFP_THIS_FREQ_NOT_CALIBRATED); 
    if (streq_nc (str, "RFP_BAD_ERROR_INDEX"))              return (RFP_BAD_ERROR_INDEX); 
    if (streq_nc (str, "RFP_BAD_SRC_PATH_TYPE"))            return (RFP_BAD_SRC_PATH_TYPE); 
    if (streq_nc (str, "RFP_GENERATOR_STATUS_ERROR"))       return (RFP_GENERATOR_STATUS_ERROR); 
    if (streq_nc (str, "RFP_BASELINE_0_HW_REQD"))           return (RFP_BASELINE_0_HW_REQD); 
    if (streq_nc (str, "RFP_BASELINE_1_HW_REQD"))           return (RFP_BASELINE_1_HW_REQD); 
    if (streq_nc (str, "RFP_BASELINE_2_HW_REQD"))           return (RFP_BASELINE_2_HW_REQD); 
    if (streq_nc (str, "RFP_BASELINE_3_HW_REQD"))           return (RFP_BASELINE_3_HW_REQD); 
    if (streq_nc (str, "RFP_BASELINE_4_HW_REQD"))           return (RFP_BASELINE_4_HW_REQD); 
    if (streq_nc (str, "RFP_BASELINE_5_HW_REQD"))           return (RFP_BASELINE_5_HW_REQD); 
    if (streq_nc (str, "RFP_TWOPORT_CALFACTOR_REQD"))       return (RFP_TWOPORT_CALFACTOR_REQD); 
    if (streq_nc (str, "RFP_BAD_CALFACTOR_TYPE"))           return (RFP_BAD_CALFACTOR_TYPE); 
    if (streq_nc (str, "RFP_BAD_IF_FREQ"))                  return (RFP_BAD_IF_FREQ); 
    if (streq_nc (str, "RFP_BAD_DIVIDER"))                  return (RFP_BAD_DIVIDER); 
    if (streq_nc (str, "RFP_PORT_IS_NOT_SOURCE"))           return (RFP_PORT_IS_NOT_SOURCE); 
    if (streq_nc (str, "RFP_PORT_IS_NOT_TWOTONE"))          return (RFP_PORT_IS_NOT_TWOTONE); 
    if (streq_nc (str, "RFP_PORT_IS_NOT_ONETONE"))          return (RFP_PORT_IS_NOT_ONETONE); 
    if (streq_nc (str, "RFP_NOT_CONNECTED_TO_INCI"))        return (RFP_NOT_CONNECTED_TO_INCI); 
    if (streq_nc (str, "RFP_NOT_CONNECTED_TO_REFL"))        return (RFP_NOT_CONNECTED_TO_REFL); 
    if (streq_nc (str, "RFP_NOT_CONNECTED_TO_SCALAR"))      return (RFP_NOT_CONNECTED_TO_SCALAR); 
    if (streq_nc (str, "RFP_CANT_SRC_LO_WITHOUT_AUX"))      return (RFP_CANT_SRC_LO_WITHOUT_AUX); 
    if (streq_nc (str, "RFP_RF_GEN_CANT_CONTROL_PHASE"))    return (RFP_RF_GEN_CANT_CONTROL_PHASE); 
    if (streq_nc (str, "RFP_AUX_GEN_CANT_CONTROL_PHASE"))   return (RFP_AUX_GEN_CANT_CONTROL_PHASE); 
    if (streq_nc (str, "RFP_GEN_IS_NOT_CONNECTED"))         return (RFP_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFP_RF_GEN_IS_NOT_CONNECTED"))      return (RFP_RF_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFP_AUX_GEN_IS_NOT_CONNECTED"))     return (RFP_AUX_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFP_SINGLE_PORT_ONLY"))             return (RFP_SINGLE_PORT_ONLY); 
    if (streq_nc (str, "RFP_TWOTONE_LEVELS"))               return (RFP_TWOTONE_LEVELS); 
    if (streq_nc (str, "RFP_TWOTONE_FREQS"))                return (RFP_TWOTONE_FREQS); 
    if (streq_nc (str, "RFP_GEN_LEVEL_TOO_LOW"))            return (RFP_GEN_LEVEL_TOO_LOW); 
    if (streq_nc (str, "RFP_NESTED_EVENTS"))                return (RFP_NESTED_EVENTS); 
    if (streq_nc (str, "RFP_INTR_HANDLER_NOT_INIT"))        return (RFP_INTR_HANDLER_NOT_INIT); 
    if (streq_nc (str, "RFP_NO_STATE_STORED"))              return (RFP_NO_STATE_STORED); 
    if (streq_nc (str, "RFP_INTERNAL_GPIB_FAILURE"))        return (RFP_INTERNAL_GPIB_FAILURE); 
    }
    /* from include/rfmp_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "RFMP_BAD_EVENT"))                   return (RFMP_BAD_EVENT); 
    if (streq_nc (str, "RFMP_BAD_COOKIE"))                  return (RFMP_BAD_COOKIE); 
    if (streq_nc (str, "RFMP_BAD_OPCODE_FOUND"))            return (RFMP_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "RFMP_BAD_HANDSHAKE"))               return (RFMP_BAD_HANDSHAKE); 
    if (streq_nc (str, "RFMP_PANIC"))                       return (RFMP_PANIC); 
    if (streq_nc (str, "RFMP_BAD_BANK"))                    return (RFMP_BAD_BANK); 
    if (streq_nc (str, "RFMP_BAD_LCL_VAR"))                 return (RFMP_BAD_LCL_VAR); 
    if (streq_nc (str, "RFMP_BAD_LCL_LST"))                 return (RFMP_BAD_LCL_LST); 
    if (streq_nc (str, "RFMP_BAD_STORED_STATE"))            return (RFMP_BAD_STORED_STATE); 
    if (streq_nc (str, "RFMP_BAD_ADDRESS"))                 return (RFMP_BAD_ADDRESS); 
    if (streq_nc (str, "RFMP_BAD_LIST2"))                   return (RFMP_BAD_LIST2); 
    if (streq_nc (str, "RFMP_BUS_ERROR"))                   return (RFMP_BUS_ERROR); 
    if (streq_nc (str, "RFMP_ADR_ERROR"))                   return (RFMP_ADR_ERROR); 
    if (streq_nc (str, "RFMP_NO_ACTIVE_HEAD"))              return (RFMP_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "RFMP_BAD_USE_STATES"))              return (RFMP_BAD_USE_STATES); 
    if (streq_nc (str, "RFMP_LOGIC_ERR"))                   return (RFMP_LOGIC_ERR); 
    if (streq_nc (str, "RFMP_FAST_FFT_NO_SINE_TABLES"))     return (RFMP_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "RFMP_FFT_BAD_LENGTH"))              return (RFMP_FFT_BAD_LENGTH); 
    if (streq_nc (str, "RFMP_STRING_TOO_LONG"))             return (RFMP_STRING_TOO_LONG); 
    if (streq_nc (str, "RFMP_BASELINE_OVERFLOW"))           return (RFMP_BASELINE_OVERFLOW); 
    if (streq_nc (str, "RFMP_BAD_GB_DATA"))                 return (RFMP_BAD_GB_DATA); 
    if (streq_nc (str, "RFMP_INVALID_LCL_VAR"))             return (RFMP_INVALID_LCL_VAR); 
    if (streq_nc (str, "RFMP_BAD_CAL_FACTOR_OFFSET"))       return (RFMP_BAD_CAL_FACTOR_OFFSET); 
    if (streq_nc (str, "RFMP_LCL_VAR_DEPTH_EXCEEDED"))      return (RFMP_LCL_VAR_DEPTH_EXCEEDED); 
    if (streq_nc (str, "RFMP_UNEXPECTED_ERROR"))            return (RFMP_UNEXPECTED_ERROR); 
    if (streq_nc (str, "RFMP_BAD_FREQ_VALUE"))              return (RFMP_BAD_FREQ_VALUE); 
    if (streq_nc (str, "RFMP_BAD_LVL_VALUE"))               return (RFMP_BAD_LVL_VALUE); 
    if (streq_nc (str, "RFMP_GPIB_WRITE_ERROR"))            return (RFMP_GPIB_WRITE_ERROR); 
    if (streq_nc (str, "RFMP_GPIB_READ_ERROR"))             return (RFMP_GPIB_READ_ERROR); 
    if (streq_nc (str, "RFMP_GPIB_INIT_ERROR"))             return (RFMP_GPIB_INIT_ERROR); 
    if (streq_nc (str, "RFMP_BAD_RESBW_VALUE"))             return (RFMP_BAD_RESBW_VALUE); 
    if (streq_nc (str, "RFMP_INV_SAVE_RAW_DATA"))           return (RFMP_INV_SAVE_RAW_DATA); 
    if (streq_nc (str, "RFMP_INV_SAVE_CONV_DATA"))          return (RFMP_INV_SAVE_CONV_DATA); 
    if (streq_nc (str, "RFMP_READ_SAVE_DEBUG_ONLY"))        return (RFMP_READ_SAVE_DEBUG_ONLY); 
    if (streq_nc (str, "RFMP_SRC_PORT1_FREQ"))              return (RFMP_SRC_PORT1_FREQ); 
    if (streq_nc (str, "RFMP_SRC_PORT1_LVL"))               return (RFMP_SRC_PORT1_LVL); 
    if (streq_nc (str, "RFMP_SRC_PORT1_TT_FREQ"))           return (RFMP_SRC_PORT1_TT_FREQ); 
    if (streq_nc (str, "RFMP_SRC_PORT1_TT_LVL"))            return (RFMP_SRC_PORT1_TT_LVL); 
    if (streq_nc (str, "RFMP_SRC_PORT234_FREQ"))            return (RFMP_SRC_PORT234_FREQ); 
    if (streq_nc (str, "RFMP_SRC_PORT234_LVL"))             return (RFMP_SRC_PORT234_LVL); 
    if (streq_nc (str, "RFMP_SRC_PORT234_TT_FREQ"))         return (RFMP_SRC_PORT234_TT_FREQ); 
    if (streq_nc (str, "RFMP_SRC_PORT234_TT_LVL"))          return (RFMP_SRC_PORT234_TT_LVL); 
    if (streq_nc (str, "RFMP_AUX_SRC_PORT_FREQ"))           return (RFMP_AUX_SRC_PORT_FREQ); 
    if (streq_nc (str, "RFMP_AUX_SRC_PORT_LVL"))            return (RFMP_AUX_SRC_PORT_LVL); 
    if (streq_nc (str, "RFMP_FREQ_OUTSIDE_CAL_RANGE"))      return (RFMP_FREQ_OUTSIDE_CAL_RANGE); 
    if (streq_nc (str, "RFMP_SW_FAULT"))                    return (RFMP_SW_FAULT); 
    if (streq_nc (str, "RFMP_INVALID_PORT_DATA"))           return (RFMP_INVALID_PORT_DATA); 
    if (streq_nc (str, "RFMP_GPIB_ERROR_BIT"))              return (RFMP_GPIB_ERROR_BIT); 
    if (streq_nc (str, "RFMP_GPIB_RD_STATUS0_ERR"))         return (RFMP_GPIB_RD_STATUS0_ERR); 
    if (streq_nc (str, "RFMP_GPIB_ILLEGAL_CHANNEL"))        return (RFMP_GPIB_ILLEGAL_CHANNEL); 
    if (streq_nc (str, "RFMP_RF_GENERATOR_NOT_AVAIL"))      return (RFMP_RF_GENERATOR_NOT_AVAIL); 
    if (streq_nc (str, "RFMP_RF_GENERATOR_BUSY"))           return (RFMP_RF_GENERATOR_BUSY); 
    if (streq_nc (str, "RFMP_PORT_BUSY"))                   return (RFMP_PORT_BUSY); 
    if (streq_nc (str, "RFMP_LO_IN_USE"))                   return (RFMP_LO_IN_USE); 
    if (streq_nc (str, "RFMP_LO_IS_SOURCE"))                return (RFMP_LO_IS_SOURCE); 
    if (streq_nc (str, "RFMP_CANT_FIND_VALID_ATTEN_PATH"))  return (RFMP_CANT_FIND_VALID_ATTEN_PATH); 
    if (streq_nc (str, "RFMP_FREQ_TOO_HIGH_FOR_PATH"))      return (RFMP_FREQ_TOO_HIGH_FOR_PATH); 
    if (streq_nc (str, "RFMP_FREQ_TOO_LOW_FOR_PATH"))       return (RFMP_FREQ_TOO_LOW_FOR_PATH); 
    if (streq_nc (str, "RFMP_FREQ_TOO_LOW_FOR_GEN"))        return (RFMP_FREQ_TOO_LOW_FOR_GEN); 
    if (streq_nc (str, "RFMP_FREQ_TOO_HIGH_FOR_GEN"))       return (RFMP_FREQ_TOO_HIGH_FOR_GEN); 
    if (streq_nc (str, "RFMP_LEVEL_TOO_LOW_FOR_GEN"))       return (RFMP_LEVEL_TOO_LOW_FOR_GEN); 
    if (streq_nc (str, "RFMP_LEVEL_TOO_HIGH_FOR_GEN"))      return (RFMP_LEVEL_TOO_HIGH_FOR_GEN); 
    if (streq_nc (str, "RFMP_INVALID_ATTEN_PATH_SPECIFIED")) return (RFMP_INVALID_ATTEN_PATH_SPECIFIED); 
    if (streq_nc (str, "RFMP_NO_CALFACTORS_TO_SEARCH"))     return (RFMP_NO_CALFACTORS_TO_SEARCH); 
    if (streq_nc (str, "RFMP_NO_GEN_CALFACTORS_TO_SEARCH")) return (RFMP_NO_GEN_CALFACTORS_TO_SEARCH); 
    if (streq_nc (str, "RFMP_DUPLICATE_CAL_FREQ"))          return (RFMP_DUPLICATE_CAL_FREQ); 
    if (streq_nc (str, "RFMP_CAN_ONLY_DO_ONE_TAB"))         return (RFMP_CAN_ONLY_DO_ONE_TAB); 
    if (streq_nc (str, "RFMP_INVALID_PIN_DATA"))            return (RFMP_INVALID_PIN_DATA); 
    if (streq_nc (str, "RFMP_PORT_NOT_CONNECTED"))          return (RFMP_PORT_NOT_CONNECTED); 
    if (streq_nc (str, "RFMP_SQA_SELF_TEST_FAILURE"))       return (RFMP_SQA_SELF_TEST_FAILURE); 
    if (streq_nc (str, "RFMP_THIS_FREQ_NOT_CALIBRATED"))    return (RFMP_THIS_FREQ_NOT_CALIBRATED); 
    if (streq_nc (str, "RFMP_BAD_ERROR_INDEX"))             return (RFMP_BAD_ERROR_INDEX); 
    if (streq_nc (str, "RFMP_BAD_SRC_PATH_TYPE"))           return (RFMP_BAD_SRC_PATH_TYPE); 
    if (streq_nc (str, "RFMP_GENERATOR_STATUS_ERROR"))      return (RFMP_GENERATOR_STATUS_ERROR); 
    if (streq_nc (str, "RFMP_BASELINE_0_HW_REQD"))          return (RFMP_BASELINE_0_HW_REQD); 
    if (streq_nc (str, "RFMP_BASELINE_1_HW_REQD"))          return (RFMP_BASELINE_1_HW_REQD); 
    if (streq_nc (str, "RFMP_BASELINE_2_HW_REQD"))          return (RFMP_BASELINE_2_HW_REQD); 
    if (streq_nc (str, "RFMP_BASELINE_3_HW_REQD"))          return (RFMP_BASELINE_3_HW_REQD); 
    if (streq_nc (str, "RFMP_BASELINE_4_HW_REQD"))          return (RFMP_BASELINE_4_HW_REQD); 
    if (streq_nc (str, "RFMP_BASELINE_5_HW_REQD"))          return (RFMP_BASELINE_5_HW_REQD); 
    if (streq_nc (str, "RFMP_TWOPORT_CALFACTOR_REQD"))      return (RFMP_TWOPORT_CALFACTOR_REQD); 
    if (streq_nc (str, "RFMP_BAD_CALFACTOR_TYPE"))          return (RFMP_BAD_CALFACTOR_TYPE); 
    if (streq_nc (str, "RFMP_BAD_IF_FREQ"))                 return (RFMP_BAD_IF_FREQ); 
    if (streq_nc (str, "RFMP_BAD_DIVIDER"))                 return (RFMP_BAD_DIVIDER); 
    if (streq_nc (str, "RFMP_PORT_IS_NOT_SOURCE"))          return (RFMP_PORT_IS_NOT_SOURCE); 
    if (streq_nc (str, "RFMP_PORT_IS_NOT_TWOTONE"))         return (RFMP_PORT_IS_NOT_TWOTONE); 
    if (streq_nc (str, "RFMP_PORT_IS_NOT_ONETONE"))         return (RFMP_PORT_IS_NOT_ONETONE); 
    if (streq_nc (str, "RFMP_NOT_CONNECTED_TO_INCI"))       return (RFMP_NOT_CONNECTED_TO_INCI); 
    if (streq_nc (str, "RFMP_NOT_CONNECTED_TO_REFL"))       return (RFMP_NOT_CONNECTED_TO_REFL); 
    if (streq_nc (str, "RFMP_NOT_CONNECTED_TO_SCALAR"))     return (RFMP_NOT_CONNECTED_TO_SCALAR); 
    if (streq_nc (str, "RFMP_CANT_USE_LOCAL_VAR_HERE"))     return (RFMP_CANT_USE_LOCAL_VAR_HERE); 
    if (streq_nc (str, "RFMP_QUAD_SITE_ILLEGAL_VALUE"))     return (RFMP_QUAD_SITE_ILLEGAL_VALUE); 
    if (streq_nc (str, "RFMP_RF_GEN_CANT_CONTROL_PHASE"))   return (RFMP_RF_GEN_CANT_CONTROL_PHASE); 
    if (streq_nc (str, "RFMP_AUX_GEN_CANT_CONTROL_PHASE"))  return (RFMP_AUX_GEN_CANT_CONTROL_PHASE); 
    if (streq_nc (str, "RFMP_GEN_IS_NOT_CONNECTED"))        return (RFMP_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFMP_RF_GEN_IS_NOT_CONNECTED"))     return (RFMP_RF_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFMP_AUX_GEN_IS_NOT_CONNECTED"))    return (RFMP_AUX_GEN_IS_NOT_CONNECTED); 
    if (streq_nc (str, "RFMP_SINGLE_PORT_ONLY"))            return (RFMP_SINGLE_PORT_ONLY); 
    if (streq_nc (str, "RFMP_TWOTONE_LEVELS"))              return (RFMP_TWOTONE_LEVELS); 
    if (streq_nc (str, "RFMP_TWOTONE_FREQS"))               return (RFMP_TWOTONE_FREQS); 
    if (streq_nc (str, "RFMP_GEN_LEVEL_TOO_LOW"))           return (RFMP_GEN_LEVEL_TOO_LOW); 
    if (streq_nc (str, "RFMP_NESTED_EVENTS"))               return (RFMP_NESTED_EVENTS); 
    if (streq_nc (str, "RFMP_INTR_HANDLER_NOT_INIT"))       return (RFMP_INTR_HANDLER_NOT_INIT); 
    if (streq_nc (str, "RFMP_NO_STATE_STORED"))             return (RFMP_NO_STATE_STORED); 
    if (streq_nc (str, "RFMP_INTERNAL_GPIB_FAILURE"))       return (RFMP_INTERNAL_GPIB_FAILURE); 
    }
    /* from include/rfmp_quad_port_sts.blt.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_EVENT"))         return (RFMP_QUAD_PORT_BAD_EVENT); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_COOKIE"))        return (RFMP_QUAD_PORT_BAD_COOKIE); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_OPCODE_FOUND"))  return (RFMP_QUAD_PORT_BAD_OPCODE_FOUND); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_HANDSHAKE"))     return (RFMP_QUAD_PORT_BAD_HANDSHAKE); 
    if (streq_nc (str, "RFMP_QUAD_PORT_PANIC"))             return (RFMP_QUAD_PORT_PANIC); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_BANK"))          return (RFMP_QUAD_PORT_BAD_BANK); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_LCL_VAR"))       return (RFMP_QUAD_PORT_BAD_LCL_VAR); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_LCL_LST"))       return (RFMP_QUAD_PORT_BAD_LCL_LST); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_STORED_STATE"))  return (RFMP_QUAD_PORT_BAD_STORED_STATE); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_ADDRESS"))       return (RFMP_QUAD_PORT_BAD_ADDRESS); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_LIST2"))         return (RFMP_QUAD_PORT_BAD_LIST2); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BUS_ERROR"))         return (RFMP_QUAD_PORT_BUS_ERROR); 
    if (streq_nc (str, "RFMP_QUAD_PORT_ADR_ERROR"))         return (RFMP_QUAD_PORT_ADR_ERROR); 
    if (streq_nc (str, "RFMP_QUAD_PORT_NO_ACTIVE_HEAD"))    return (RFMP_QUAD_PORT_NO_ACTIVE_HEAD); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_USE_STATES"))    return (RFMP_QUAD_PORT_BAD_USE_STATES); 
    if (streq_nc (str, "RFMP_QUAD_PORT_LOGIC_ERR"))         return (RFMP_QUAD_PORT_LOGIC_ERR); 
    if (streq_nc (str, "RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES")) return (RFMP_QUAD_PORT_FAST_FFT_NO_SINE_TABLES); 
    if (streq_nc (str, "RFMP_QUAD_PORT_FFT_BAD_LENGTH"))    return (RFMP_QUAD_PORT_FFT_BAD_LENGTH); 
    if (streq_nc (str, "RFMP_QUAD_PORT_STRING_TOO_LONG"))   return (RFMP_QUAD_PORT_STRING_TOO_LONG); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BASELINE_OVERFLOW")) return (RFMP_QUAD_PORT_BASELINE_OVERFLOW); 
    if (streq_nc (str, "RFMP_QUAD_PORT_SW_INTERNAL_ERROR")) return (RFMP_QUAD_PORT_SW_INTERNAL_ERROR); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_SITE_VALUE"))    return (RFMP_QUAD_PORT_BAD_SITE_VALUE); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_OFFSET_VALUE"))  return (RFMP_QUAD_PORT_BAD_OFFSET_VALUE); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_GAIN_VAL"))      return (RFMP_QUAD_PORT_BAD_GAIN_VAL); 
    if (streq_nc (str, "RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL")) return (RFMP_QUAD_PORT_BAD_FREQ_GAIN_VAL); 
    if (streq_nc (str, "RFMP_QUAD_PORT_NESTED_EVENTS"))     return (RFMP_QUAD_PORT_NESTED_EVENTS); 
    if (streq_nc (str, "RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT")) return (RFMP_QUAD_PORT_INTR_HANDLER_NOT_INIT); 
    }
    /* from include/ta_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "ARCHIVE_FILE_NOT_FOUND"))          return (ARCHIVE_FILE_NOT_FOUND); 
    if (streq_nc (str, "ARCHIVE_CANT_CREATE_SPOOL"))       return (ARCHIVE_CANT_CREATE_SPOOL); 
    if (streq_nc (str, "ARCHIVE_CANT_ACCESS_SPOOL"))       return (ARCHIVE_CANT_ACCESS_SPOOL); 
    if (streq_nc (str, "ARCHIVE_CANT_COPY"))               return (ARCHIVE_CANT_COPY); 
    if (streq_nc (str, "ARCHIVE_DISABLED"))                return (ARCHIVE_DISABLED); 
    if (streq_nc (str, "ARCHIVE_CANT_ADD_LOG_LINE"))       return (ARCHIVE_CANT_ADD_LOG_LINE); 
    }
    /* from include/mclk_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "MCLK_BAD_SRC"))             return (MCLK_BAD_SRC); 
    if (streq_nc (str, "MCLK_BAD_READ"))            return (MCLK_BAD_READ); 
    if (streq_nc (str, "MCLK_BAD_STATE_SIZE"))      return (MCLK_BAD_STATE_SIZE); 
    if (streq_nc (str, "MCLK_BAD_OPCODE"))          return (MCLK_BAD_OPCODE); 
    if (streq_nc (str, "MCLK_FREQ_OUT_OF_RANGE"))   return (MCLK_FREQ_OUT_OF_RANGE); 
    if (streq_nc (str, "MCLK_ZERO_PERIOD"))         return (MCLK_ZERO_PERIOD); 
    if (streq_nc (str, "MCLK_INVALID_AWS_DIV"))     return (MCLK_INVALID_AWS_DIV); 
    if (streq_nc (str, "MCLK_INVALID_SRC2_DIV"))    return (MCLK_INVALID_SRC2_DIV); 
    if (streq_nc (str, "MCLK_BAD_REGISTER"))        return (MCLK_BAD_REGISTER); 
    }
    /* from include/awav_sts.h */
    {
    if (NO);                /* Status with a reply */

    if (streq_nc (str, "AWAV_VERSION"))                 return (AWAV_VERSION); 
    if (streq_nc (str, "AWAV_AWAV"))                    return (AWAV_AWAV); 
    if (streq_nc (str, "AWAV_DATE"))                    return (AWAV_DATE); 
    if (streq_nc (str, "AWAV_EQUAL_SIGN"))              return (AWAV_EQUAL_SIGN); 
    if (streq_nc (str, "AWAV_QUATE"))                   return (AWAV_QUATE); 
    if (streq_nc (str, "AWAV_TYPE"))                    return (AWAV_TYPE); 
    if (streq_nc (str, "AWAV_RRECT"))                   return (AWAV_RRECT); 
    if (streq_nc (str, "AWAV_SIZE"))                    return (AWAV_SIZE); 
    if (streq_nc (str, "AWAV_SIZE_VALUE"))              return (AWAV_SIZE_VALUE); 
    if (streq_nc (str, "AWAV_OFFSET"))                  return (AWAV_OFFSET); 
    if (streq_nc (str, "AWAV_OFFSET_VALUE"))            return (AWAV_OFFSET_VALUE); 
    if (streq_nc (str, "AWAV_X_UNITS"))                 return (AWAV_X_UNITS); 
    if (streq_nc (str, "AWAV_Y_UNITS"))                 return (AWAV_Y_UNITS); 
    if (streq_nc (str, "AWAV_PATTERN"))                 return (AWAV_PATTERN); 
    if (streq_nc (str, "AWAV_EXCL"))                    return (AWAV_EXCL); 
    if (streq_nc (str, "AWAV_VALUE"))                   return (AWAV_VALUE); 
    if (streq_nc (str, "AWAV_INVALID_DATA"))            return (AWAV_INVALID_DATA); 
    if (streq_nc (str, "AWAV_PATTERN_END"))             return (AWAV_PATTERN_END); 
    }
    return (STS_BAD_STS);
    }

