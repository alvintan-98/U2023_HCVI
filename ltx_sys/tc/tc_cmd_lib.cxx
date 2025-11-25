/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988, LTX Corporation, Westwood, MA.
**
**
**
**  tc_cmd_lib.c  --   Library of routines to process network commands.
**
**  Revision History:
**
**  02-12-04    son     ALIGNMENT: removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  02-04-25    ming    ALIGNMENT: Removed OCS related stuff.
**  01-02-01    yam     LTXun15068: move ppu_power_off_crate to tc_cmd_lib.c
**  00-12-06    bkd     Removed C++ code, removed push_immed_word_list() from
**                          get_sms_ch_list().
**  00-11-13    yam     Added get_sms_ch_list() and assorted supporting routines for it.
**  00-08-09    bkd     Added get_sms_module_list() and get_sms_var_list()
**  96-07-15    pk      SPR #8571 - add is_tc_simulated()
**  96-06-24    jec     spr 6903, Added dp_mcc_cal()
**  09-07-93    sherryl Fixed cmd_abort to set status to STS_OK if the status is ok.
**  08-30-93    bkd     Added ld_ms_cals routine to pass ms DVM cal file from
**                      the TCIF to the MS.
**  11-19-91    FLB     Moved routines sys_head_count, set_head_number, switch_heads
**                          cmd_clr_cur_hd, ld_tm_seq and memory_inquiry to here
**                          from tc_lib.c where they didn't belong.
**  09-23-91    FLB     Converted code to be ANSI compliant.
**  04-18-91    AMM     Made the cmd_abort() a real command again!
**  04-18-91    AMM     Made the cmd_abort() temporarily build.
**  04-10-91    AMM     Added include/intp_sts.h since it is needed by cmd_abort
**  04-08-91    AMM     Added cmd_abort to handle special case aborts.
**  03-28-91    AMM     Added debug code.
**  03-18-91    FLB     Unstubbed routines cmd_ocs_connect and cmd_ocs_disconnect
**                          such that they are now fully functional.
**  02-26-91    AMM     Changed cmd_pause_auto and cmd_resume_auto
**                          from stubs to commands.
**  02-07-91    AMM     Changed cmd_set_auto and cmd_clr_auto
**                          from stubs to commands.
**                      Added includes of ph_ops.h, global_opcodes.h,
**                          tp_state.h, dlogfct.h, io.h, fiofct.h,
**                          and tc_modes.h since now needed
**                      Added IMPORT of next_head and tp_state[]
**  01-16-91    AMM     Created file to help support CEX project.
*/

#include "include/tc_dbg_macros.h"
#include "include/tc_runtimes.ph"



#include "iu_utils.hxx"
#include <sys/types.h>

#define TC_EVEN(x) (((x)&1)?((x)+1):(x))


extern BOOL using_sim;

#ifdef UNUSED_CADENCE
/*-h- VOID ld_tm_seq (DSP_HDR *command)
 *
 *  DSP_HDR* command;
 *
 *  This routine loads a TM driver's sequencer code.
 */
VOID ld_tm_seq(DSP_HDR *command)
    {
    STS sts;
    HEAD_ID_TYPE   head_set = command->head;
    if (head_set != 1)
        {
        tc_msg.gobble_data(sts);
        tc_msg.reply_nodata_msg (TC_BAD_HEAD_NUM, command, TC_R_LD_SEQ);
        return;
        }
    
    TC_LD_SEQ_T    lcmd;
    LWORD          status; 
    DEV_ENT        *tm;
    DSP_HDR        dsp_buf; 
    WORD           tm_id;
    WORD           cmd;

/* Read in the command and check that the tmid is valid.
 */
    tc_msg.read_data (&lcmd, sizeof(TC_LD_SEQ_T), sts);
    
    tm_id = lcmd.tmid;

    DEBUG_CODE( if (debug_msg) )
        {
        DEBUG_CODE( pr (P_LOG,"> Load %s Sequencer (tmid = %d):\n", tmid_to_tmname (lcmd.tmid), lcmd.tmid) ; )
        DEBUG_CODE( pr (P_LOG,"\tFrom file %s\n", lcmd.fname);   )
        DEBUG_CODE( pr (P_LOG,"\thead     : %d\n", 1); )
        }

    if ((tm_id > MAX_TM) || (tm_id < MAX_TC_TM))
        {
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_msg(TC_BAD_TM_ID, command, TC_R_LD_SEQ);
        return ;
        }

/* Find the entry in the resource table and check that the tm is present.
 */
    tm = &resources.restab [tm_id] ;
    if (!tm->here)
        {
        tc_msg.gobble_data (sts) ;
        if (!using_sim)
            tc_msg.reply_nodata_msg (TC_TM_NOT_PRESENT, command, TC_R_LD_SEQ);
        else
            {
            tc_msg.reply_nodata_msg (STS_OK, command, TC_R_LD_SEQ);
        
            tc_msg.get_msg_hdr (&dsp_buf);
            while ((cmd = dsp_buf.cmd) != TC_DP_LOAD_END)
                { 
                tc_msg.gobble_data(sts);
                tc_msg.reply_nodata_msg (STS_OK, command, cmd + 1);
            
                tc_msg.get_msg_hdr (&dsp_buf);
                }
            tc_msg.reply_nodata_msg (STS_OK, command, cmd + 1);
            }
        return ;
        }
 
    tc_msg.reply_nodata_msg (STS_OK, command, TC_R_LD_SEQ);

    tc_msg.get_msg_hdr (&dsp_buf);
    status = STS_OK ;

    while ((cmd = dsp_buf.cmd) != TC_DP_LOAD_END)
        { 
        DEBUG_CODE( if (debug_drvr) )
            DEBUG_CODE( pr (P_LOG,"\t  cmd 0x%x, status 0x%lx\n", cmd, status) ; )
        if (!status) 
           {
           if ((cmd < TC_DP_LOAD_END) || (cmd > TC_DP_SMART_TBL_LD))
               status = STS_UNKNOWN_CMD;
           else
               {
               status = load_tm_data( &dsp_buf, cmd, tm);
                }
            }
        else
            tc_msg.gobble_data(sts);

        tc_msg.reply_nodata_msg (STS_OK, command, cmd + 1);
        tc_msg.get_msg_hdr (&dsp_buf);
        } 

/* If there was a problem report it now
 */
    tc_msg.reply_nodata_msg (status, command, cmd + 1);
    
    return;
    }               


/*-h- VOID get_sms_module_list(DSP_HDR *command)
**
*/
VOID get_sms_module_list(DSP_HDR *command)
    {
    DEV_ENT *sms_dev;
    WORD     sms_apk[10] = {0};
    WORD     apkind = 1;
    WORD     sms_chan;
    WORD     tmid;
    WORD     data_size = 0;  /* byte size of data gotten from TM */
    TC_MOD_NAME_LIST *modlist = NULL;
#ifdef DEBUG
    WORD     i;
#endif
    STS      sts;

    if (command->head != 1)
        {
        tc_msg.gobble_data(sts);
        tc_msg.reply_nodata_msg (TC_BAD_HEAD_NUM, command, TC_R_GET_SMS_VARL);
        return;
        }
    
    DEBUG_CODE(pr (P_LOG,"Entering get_sms_module_list()\n"));
    /* read the command data from the TCIF */
    tc_msg.read_data (&sms_chan, sizeof(WORD), sts);
    if ((sms_chan > MAX_SMS_COUNT) || (sms_chan < 1))
        {
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_MODL);
        return;
        }

    DEBUG_CODE(pr (P_LOG,"sms chan: %d\n", sms_chan));

    sms_apk[apkind++] = SMS_CH_WORD_RB;
    sms_apk[apkind++] = sms_chan;
    sms_apk[apkind++] = SMS_GET_MOD_LIST;
    sms_apk[apkind++] = TM_EOAP; 
    sms_apk[0] = apkind;

    tmid = TM_SMS + sms_chan;  /* get tmid of bank corresp. to sms_chan */
    sms_dev = &(resources.restab[tmid]);

#if 0
    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD ii=0; ii<apkind; ii++)
            sms_apk[ii] = SWAPS(sms_apk[ii]);
        }
#endif


    if (!sms_dev)
        {
        pr (P_LOG,"ERROR in get_sms_module_list:    SMS is not present!!!???\n");
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_MODL);
        
        return;
        }

    /* Verify that TM_SMS is present. */
    if (!sms_dev->loaded)
        {
        pr (P_LOG,"ERROR in get_sms_module_list:    SMS is not loaded!!!???\n");
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_MODL);
        
        return;
        }

    modlist = (TC_MOD_NAME_LIST *)tcalloc(sizeof(TC_MOD_NAME_LIST), 1); 
    /* send request for variable data to the specific sms we need it from */
    /* check if the current active head matches the command head, if not, don't bother to ask SMS*/
        (*(sms_dev->apdisp))(sms_apk, sms_dev);

        if (modlist == NULL)
            {
            pr (P_LOG,"ERROR in get_sms_module_list: Out of memory\n");
            gen_fault(TC_OUT_OF_MEMORY, 0);
            tc_msg.reply_nodata_msg (TC_OUT_OF_MEMORY, command, TC_R_GET_SMS_MODL);
            return;
            }

        /* read module name list back from SMS chan */
        data_size = read_data(sms_dev, modlist, sizeof(TC_MOD_NAME_LIST), RD_PACKED_ARRAY);
    
    if (data_size == 0)
        {
        /* we need to send back the num_mod_names count to SD even if no data from SMS */
        pr (P_LOG,"Received no data from SMS - setting num_mod_names to 0\n");
        modlist->num_mod_names = 0;
        data_size = sizeof(WORD);  /* need to send back the num_mod_names count to SD */
        }

    for ( WORD i=0; i < modlist->num_mod_names; i++)
    {
		if ( need_swap2( tmid ) )		//	SPR 116687
		{
			AP_ISWAPSTRA( modlist->modnames[i], TAG_SIZE + 1 ); 
		}
    }

#ifdef DEBUG
    pr (P_LOG,"modlist->num_mod_names: %d\n", modlist->num_mod_names);
    for (i=0; i < modlist->num_mod_names; i++)
        {
        pr (P_LOG,"modlist->modnames[%d]: %s\n", i, modlist->modnames[i]);
        }
#endif

    /* ship the list of module names back up to the Status Display */
    tc_msg.write_data_close (command->source, TC_R_GET_SMS_MODL, command->head,
                             modlist, data_size, STS_OK);
    
    tcfree(modlist);
    DEBUG_CODE(pr (P_LOG,"Exiting get_sms_module_list()\n"));
    }


/*-h- VOID get_sms_var_list(DSP_HDR *command)
**
*/
VOID get_sms_var_list(DSP_HDR *command)
    {
    DEV_ENT *sms_dev;
    WORD     sms_apk[8+(MAX_STR_LEN+1)/2] = {0};
    WORD     apkind = 1;
    WORD     sms_chan;
    WORD     name_len, len_field;
    WORD     tmid;
    WORD     data_size;  /* byte size of data gotten from TM */
    TC_VAR_INFO_LIST *varlist;
    TC_SMS_SD_MODVARL_STRUCT cmdstruct;
#ifdef DEBUG
    BYTE    *bp;
    WORD     i,j;
#endif
    STS      sts;

    if (command->head != 1)
        {
        tc_msg.gobble_data(sts);
        tc_msg.reply_nodata_msg (TC_BAD_HEAD_NUM, command, TC_R_GET_SMS_VARL);
        return;
        }
    
    DEBUG_CODE(pr (P_LOG,"Entering get_sms_var_list()\n"));
    /* read the command data from the TCIF */
    tc_msg.read_data (&cmdstruct, sizeof(TC_SMS_SD_MODVARL_STRUCT), sts);
    if ((cmdstruct.sms_chan > MAX_SMS_COUNT) || (cmdstruct.sms_chan < 1))
        {
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_VARL);
        return;
        }

    sms_chan = cmdstruct.sms_chan;
    tmid = TM_SMS + sms_chan;  /* get tmid of bank corresp. to sms_chan */

    DEBUG_CODE(pr (P_LOG,"sms chan: %d\n", sms_chan));
    DEBUG_CODE(pr (P_LOG,"tmid: %d\n", tmid));
    DEBUG_CODE(pr (P_LOG,"modname: '%s'\n", cmdstruct.modname));

    /* compute length field for sending string to SMS */
    name_len = strlen(cmdstruct.modname);  /* lower byte is current str len */
    len_field = name_len | (name_len << 8);  /* upper byte is max str len, but here must be same */

#if 0
    if (need_swap(tmid))
        {
        sms_apk[apkind++] = SWAPS(SMS_CH_WORD_RB);
        sms_apk[apkind++] = SWAPS(sms_chan);
        sms_apk[apkind++] = SWAPS(SMS_GET_VAR_LIST);
        sms_apk[apkind++] = SWAPS(NOT_VD_DATA);
        sms_apk[apkind++] = len_field;
        /* ENDIAN_ISSUE: strings need not be swapped ? */
        strncpy((TEXT *)&sms_apk[apkind], cmdstruct.modname, name_len);
        apkind += TC_EVEN(name_len)/2;
        sms_apk[apkind++] = SWAPS(TM_EOAP); 
        sms_apk[0] = SWAPS(apkind); 
       }
    else
#endif
        {
        sms_apk[apkind++] = SMS_CH_WORD_RB;
        sms_apk[apkind++] = sms_chan;
        sms_apk[apkind++] = SMS_GET_VAR_LIST;
        sms_apk[apkind++] = NOT_VD_DATA;
        sms_apk[apkind++] = len_field;
        strncpy((TEXT *)&sms_apk[apkind], cmdstruct.modname, name_len);
        apkind += TC_EVEN(name_len)/2;
        sms_apk[apkind++] = TM_EOAP; 
        sms_apk[0] = apkind;
        }

    sms_dev = &(resources.restab[tmid]);
    if (!sms_dev)
        {
        pr (P_LOG,"ERROR in get_sms_var_list:    SMS is not present!!!???\n");
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_VARL);
        return;
        }

    /* Verify that TM_SMS is present. */
    if (!sms_dev->loaded)
        {
        pr (P_LOG,"ERROR in get_sms_var_list:    SMS is not loaded!!!???\n");
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_GET_SMS_VARL);
        return;
        }

    /* check if the current active head matches the command head, if not, don't bother to ask SMS*/
    varlist = (TC_VAR_INFO_LIST *)tcalloc(sizeof(TC_VAR_INFO_LIST), 1); 

        /* send request for module name list to the specific sms we need it from */
        (*(sms_dev->apdisp))(sms_apk, sms_dev);

        if (varlist == NULL)
            {
            pr (P_LOG,"ERROR in get_sms_var_list: Out of memory\n");
            gen_fault(TC_OUT_OF_MEMORY, 0);
            tc_msg.reply_nodata_msg (TC_OUT_OF_MEMORY, command, TC_R_GET_SMS_VARL);

            return;
            }

        /* read var info data back from SMS chan */
        data_size = read_data(sms_dev, varlist, sizeof(TC_VAR_INFO_LIST), RD_PACKED_ARRAY);
    
    if (data_size == 0)
        {
        /* we need to send back the num_vars count to SD even if no data from SMS */
        pr (P_LOG,"Received no data from SMS - setting num_vars to 0");
        varlist->num_vars = 0;
        data_size = sizeof(LWORD); /*the size member of TC_VAR_INFO_LIST is of LWORD type*/
        }

	if ( need_swap2( tmid ) )		//	SPR 116687
	{
		AP_ISWAPL( varlist->num_vars );
		for ( int idx =0; idx  < varlist->num_vars; idx ++)
		{
			AP_ISWAPL( varlist->varinf[ idx  ].array_len );
			AP_ISWAPL( varlist->varinf[ idx  ].obj_type );
			AP_ISWAPSTRA( varlist->varinf[ idx  ].varname, TAG_SIZE + 1 ); 
		}
    }

#ifdef DEBUG
    pr (P_LOG,"data_size = %d\n", data_size);
    pr (P_LOG,"hex dump of ret data:\n");
    for (bp=(BYTE *)varlist,j=1,i=0; i<=data_size; bp++,j++,i++)
        {
        pr (P_LOG,"%02x ", *bp);
        if (!(j%20)) pr (P_LOG,"\n");
        }
    pr (P_LOG,"\n");
    pr (P_LOG,"varlist->num_vars: %ld\n", varlist->num_vars);
    for (i=0; i < varlist->num_vars; i++)
        {
        pr (P_LOG,"varinf[%d]->   array_len: %ld   obj_type: %ld   data_type: 0x%x   varname: %s\n",
               i, varlist->varinf[i].array_len, varlist->varinf[i].obj_type, varlist->varinf[i].data_type,
               varlist->varinf[i].varname);
        }
#endif

    /* ship the list of var info back up to the Status Display */
    /*    s_data_dsp_cmd(TC_R_GET_SMS_VARL, STS_OK, varlist, data_size, command);
     */
    tc_msg.write_data_close (command->source, TC_R_GET_SMS_VARL, command->head,
                             varlist, data_size, STS_OK);
    
    tcfree(varlist);
    DEBUG_CODE(pr (P_LOG,"Exiting get_sms_var_list()\n"));
    }
#endif // UNUSED_CADENCE

/*-h- VOID evxa_scm_check ( DSP_HDR *command )
**
**  evxa_scm_check() is called when a isScmSupported call from Optool
**  is requested. It returns TRUE if ths current SCX supports any
**  channel of the speicifed IU
**
*/

VOID evxa_scm_check ( DSP_HDR *command )
    {

    TC_EVXA_IU_NAME_T lcmd;
    BOOL chans_ok = FALSE;
    STS  sts;
       
    tc_msg.read_data(&lcmd, sizeof(TC_EVXA_IU_NAME_T), sts);

    DEBUG_CODE( if (debug_msg) )
        DEBUG_CODE( pr (P_LOG,"IU name from optool %s\n", lcmd.iu_name); )  

    if (command->head == 1)    
        chans_ok = evxa_does_scm_support_iu (lcmd.iu_name);

    tc_msg.write_data_close(command->source, TC_R_SCM_EVXA, command->head,
                            &chans_ok, sizeof(BOOL), STS_OK);

    return;    
    }
   



