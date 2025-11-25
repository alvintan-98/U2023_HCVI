/*  tc_cmd_disp.c   --  Dispatcher for commands from other processes
 *  This source file is the property of LTX Corporation.
 *  Copyright 1986, LTX Corporation, Westwood, MA.
 *
 *  Revision History:  
 *
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  00-11-14    yam     LTXun11457: Added TC_GET_SMS_VARL entry for tmlocal
 *  00-10-10    jjl     Added partial powerup support
 *  00-01-27    jhj     LTXun07690: Added no-op command, which could come as a
 *                      result of reading from a closed socket.
 *  98-12-02    ll      LTXun01458 - added TC_GET_SOCKET_ADAPTER case
 *  96-09-11    gjr     Added idee_wrapper
 *  93-03-01    JEC     Added TC_GET_CRATE_SW to support dig channel configuration.
 */

#include <stdio.h>
#include <string.h>
#include <sys/time.h>

#include "unistd.h"
#include "stdlib.h"
#include "pthread.h"
#include "include/tc_cmd_disp.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_cmd_lib.ph"
#include "include/tc_main.ph"
#include "include/pr_libs.hxx"

/* In PMOS, extm RPC is not needed. */


extern BOOL using_sim;

#ifdef LINUX_TARGET
typedef unsigned int hrtime_t; //FIXME
hrtime_t gethrtime();  //FIXME
#endif
static hrtime_t start_time=0;
static hrtime_t stop_time=0;
static INT total_time=0;


/*-h- VOID dbus_disp (DSP_MSG *command)
 *
 *      DSP_HDR *command  -  message containing command
 *
 *  Dispatches to appropriate routine for given command.
 */

BOOL dbus_disp (DSP_MSG *command)
    {
    BOOL rtn = true;
    STS  sts;
    
    // FULL msg for inventory stuff (dsp_transport related).
    // Should be removed once Yufeng merges his inventory work. -- ming
    DSP_MSG inv_msg;
    memset (&inv_msg, 0, sizeof(DSP_MSG));
    
    if (debug_msg)
        {
        pr (P_LOG,"> Command (dsp): %s (0x%04x) for heads 0x%x\n",
                dsp_cmd_text (command->cmd), command->cmd, command->head);
        }

    /* Dispatch to appropriate routine */
    switch (command->cmd)
        {
#ifdef UNUSED_CADENCE
        case TC_SETDBG:
            setdbg ();
            break;

        case TC_LD_SEQ:
            ld_tm_seq (command);
            break;

        case TC_GET_SMS_MODL:
            get_sms_module_list(command);
            break;

        case TC_GET_SMS_VARL:
            get_sms_var_list(command);
            break;

        case TC_READ_SMS_VAR:
            cmd_read_sms_var(command);
            break;

        case TC_LOAD_TM:
            ld_drvr (command);
            break;

        case TC_RST_TM:
            tm_reset (command);
            break;

        case TC_SET_TM_ADDR:
            set_tm_adr (command->head);
            break;

        case TC_LOAD_AND_GO:
            ld_n_go ();
            break;

        case TC_SEND_APK:
            send_apk (command->head);
            break;

        case TC_RCV_DATA:
            get_data (command->head);
            break;

        case TC_SEND_EXTM_SW:
            send_extm_switches ();
            break;

        case TC_INQ_TM_STS:
            send_tm_sts ();
            break;

        case TC_INIT_TM:
            init_tm (command);
            break;

        case TC_GET_SOCKET_ADAPTER:
            call_get_socket_adapter(command);
            break;

        case TC_GET_EEPROM_BY_CRATE_SLOT:
            get_eeprom_by_crate_slot(command);
            break;
            
        case TC_SET_JOIN_CHK:
            join_tm_chk_flag = TRUE;
            break;

        case TC_CLR_JOIN_CHK:
            join_tm_chk_flag = FALSE;
            break;

        case TC_GET_SELECTED_SITE_LIST:
            get_selected_site_list(command);
            break;

        case TC_GET_ACTIVE_SITE_LIST:
            get_active_site_list(command);
            break;
#endif // UNUSED_CADENCE

        case EVX_OVERRIDE_FAILS_ON:
            override_fails = YES;
            break;

        case EVX_OVERRIDE_FAILS_OFF:
            override_fails = NO;
            break;
        
        case TC_SCM_EVXA: 
           evxa_scm_check (command );
           break;	  

#ifdef UNUSED_CADENCE
        case TC_READ_EEPROM:
            if (!using_sim)
                idee_wrapper ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
              }
            break;

        case TC_CRATE_DATA:
            if (!using_sim)
                get_crate_data ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
           break;

        case TC_INVENTORY_CRATE:
            if (!using_sim)
                inventory_crate ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }            
            break;

	case TC_READ_PSC_STATUS:
            if (!using_sim)
                ps_read_psc_status ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

#if defined(SUN_TCOS)
        case TC_READ_VX4_JMP_STATUS:
            ps_read_vx4_jmp_status ();
            break;
#endif

	case TC_IS_SYS_COOLING_OK:
            if (using_sim)
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

        case TC_TURN_ON_HEAD_COOLING:
            break;

	case TC_HEAD_COOLING_OK:
            break;

        case TC_CRATE_ON:
            if (!using_sim)
                power_on_crate ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

        case TC_CRATE_OFF:
            if (!using_sim)
                power_off_crate ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

        case TC_POWER_CHECK:
            if (!using_sim)
                power_check ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

        case TC_EEPROM_INIT:
            if (!using_sim)
                initialize_eeprom ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;

        case TC_INQ_ALARM_STS:
            if (!using_sim)
                send_alarm_sts ();
            else
                {
                tc_msg.gobble_data (sts);
                tc_msg.reply_nodata_cmd ((command->cmd + 1), STS_OK);
                }
            break;
#endif // UNUSED_CADENCE

        case CMD_NO_OP:
            tc_msg.gobble_data(sts);
            break;

#ifdef UNUSED_CADENCE
        case TC_RUN_EBUS_CK:
            if (!using_sim)
                {
                sleep (5);       /* Give dataviewer time to see messages */

                if (glbif_flag != GLBIF_YES)
                    tc_msg.reply_nodata_cmd (TC_R_RUN_EBUS_CK, STS_BAD_STS);

                tc_msg.reply_nodata_cmd (TC_R_RUN_EBUS_CK, STS_OK);
                break;
                }
#endif // UNUSED_CADENCE

        // Sim fall through to default - don't break
        default:
            tc_msg.gobble_data (sts);
            tc_msg.bad_command (command);
	    rtn = false;
        } 

    return rtn;
    } 
