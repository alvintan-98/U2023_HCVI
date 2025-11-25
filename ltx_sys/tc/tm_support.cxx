//////////////////////////////////////////////////////////////////////
//             Copyright 2004, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// tm_support.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>


#include "tm_support.hxx"
#include "include/tc_sts.h"
#include "include/tm_types.h"
#include "include/tc_pr.h"
#include <sys/types.h>
#include "include/tc_runtimes.ph"

extern BOOL using_sim;


/* The following is a quick lookup array.  If there is more than one
 * channel per bank, just add more columns, one for every channel on the bank.
 */
WORD sms_list [MAX_SMS_COUNT] =
    {                                   
    TM_SMS_1 ,   /* bank 1 , chan 1   */
    TM_SMS_2 ,   /* bank 2 , chan 2   */
    TM_SMS_3 ,   /* bank 3 , chan 3   */
    TM_SMS_4 ,   /* bank 4 , chan 4   */
    TM_SMS_5 ,   /* bank 5 , chan 5   */
    TM_SMS_6 ,   /* bank 6 , chan 6   */
    TM_SMS_7 ,   /* bank 7 , chan 7   */
    TM_SMS_8 ,   /* bank 8 , chan 8   */
    TM_SMS_9 ,   /* bank 9 , chan 9   */
    TM_SMS_10,   /* bank 10, chan 10  */
    TM_SMS_11,   /* bank 11, chan 11  */
    TM_SMS_12,   /* bank 12, chan 12  */
    TM_SMS_13,   /* bank 13, chan 13  */
    TM_SMS_14,   /* bank 14, chan 14  */
    TM_SMS_15,   /* bank 15, chan 15  */
    TM_SMS_16,   /* bank 16, chan 16  */
    };                 


#ifdef UNUSED_CADENCE
/*-h- void cmd_read_sms_var(DSP_HDR *command)
**
*/
void cmd_read_sms_var(DSP_HDR *command)
    {
    WORD                  sms_apk[8+(MAX_STR_LEN+1)/2] = {0};
    WORD                  apkind = 1;
    TC_SMS_SD_VARQ_STRUCT varcmd;
    WORD                  name_len, len_field;
    WORD                  tmid;
    LWORD                 retdata_size;
    DEV_ENT               *sms_dev;
    WORD                  buf [MAX_SMS_COUNT];
    WORD                  buf2[MAX_SMS_COUNT];
    WORD                  num_res_dims;
    LCOUNT                single_dim;
    TC_STACK_LIST         itmid_list = { 0, NULL }; /* tmid list */
    TC_STACK_LIST         chan_list = { 0, NULL }; /* channel list */
    TC_STACK_LCOUNT_LIST  dim_list  = { 0, NULL }; /* dim_list     */
    void                  *base_addr;              /* base of where to write the array */
    LWORD                 status = STS_OK;
    BOOL                  is_scalar_chan = TRUE;  /* Always a scalar chan here */
    BOOL                  duplicate_tmids = NO;
    BOOL                  gobble_data = FALSE;     /* error - just gobble data */
    LWORD                 dataType;
    LWORD                 dataSize;
	BYTE            	  *bptr;

    STS sts;

    BOOL endian_swap = FALSE;
    if(need_swap2(TM_SMS_1)) /* should be the same for all SMSs */
	{
        endian_swap = TRUE;
	}
	
    DEBUG_CODE(TEXT *commastr);
    DEBUG_CODE(INT i);
    DEBUG_CODE(TEXT char_buf[256]);
    DEBUG_CODE(pr (P_LOG,"Entering cmd_read_sms_var()\n"));

    /* read the command data from the TCIF */
    /*    read_buf(&varcmd, sizeof(TC_SMS_SD_VARQ_STRUCT));
     */
    tc_msg.read_data (&varcmd, sizeof(TC_SMS_SD_VARQ_STRUCT), sts);
    if ((varcmd.sms_chan > MAX_SMS_COUNT) || (varcmd.sms_chan < 1))
        {
        /*        s_reply_dsp_cmd(TC_R_READ_SMS_VAR, command, TC_BAD_TM_ID);
         */
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_READ_SMS_VAR);
        return;
        }

    DEBUG_CODE(pr (P_LOG,"sms chan: %d\n", varcmd.sms_chan));
    DEBUG_CODE(pr (P_LOG,"data type: %d\n", varcmd.data_type));
    DEBUG_CODE(pr (P_LOG,"array len: %ld\n", varcmd.array_len));
    DEBUG_CODE(pr (P_LOG,"sms var name: %s\n", varcmd.varname));

    name_len = strlen(varcmd.varname);  /* lower byte is current str len */
    len_field = name_len | (name_len << 8);  /* upper byte is max str len, but here must be same */
    tmid = sms_list[(varcmd.sms_chan - 1)];

    sms_apk[apkind++] = SMS_CH_WORD_RB;
    sms_apk[apkind++] = varcmd.sms_chan;
    sms_apk[apkind++] = SMS_READ_VAR;
    sms_apk[apkind++] = NOT_VD_DATA;
    sms_apk[apkind++] = len_field;
	
	bptr = (BYTE *)&(sms_apk[apkind]);
    strncpy((TEXT *)&sms_apk[apkind], varcmd.varname, name_len);
	bptr += name_len;
	if ( name_len % sizeof( WORD ) ) 	//	check for odd size
	{
		*bptr = '\0';
	}

	if ( endian_swap )
	{
		AP_ISWAPSTRA( sms_apk[ apkind ], (name_len + 2 ) & ~0x1 );
	}

    apkind += TC_EVEN(name_len)/2;
	sms_apk[apkind++] = TM_EOAP; 
	sms_apk[0] = apkind;

    sms_dev = &(resources.restab[tmid]);
    if (!sms_dev)
        {
        pr (P_LOG,"ERROR in cmd_read_sms_var:    SMS is not present!!!???\n");
        /*        s_reply_dsp_cmd(TC_R_READ_SMS_VAR, command, TC_BAD_TM_ID);
         */
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_READ_SMS_VAR);
        return;
        }

    /* Verify that TM_SMS is present. */
    if (!sms_dev->loaded)
        {
        pr (P_LOG,"ERROR in cmd_read_sms_var:    SMS is not loaded!!!???\n");
        /*        s_reply_dsp_cmd(TC_R_READ_SMS_VAR, command, TC_BAD_TM_ID);
         */
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_READ_SMS_VAR);
        return;
        }

    /* send request for variable data to the specific sms we need it from */
    (*(sms_dev->apdisp))(sms_apk, sms_dev);

    chan_list.list_data = buf;
    chan_list.list_size = 1;  /* we only deal with a single chan in this routine */
    *chan_list.list_data = varcmd.sms_chan;

    /* Set up the tmid list */
    itmid_list.list_data = buf2;
    itmid_list.list_size = chan_list.list_size;
    *itmid_list.list_data = tmid;

    /* retrieve data type */
    dataType = varcmd.data_type;

    /* compute data size */
    switch (dataType)
        {
        case TM_WORD:
            dataSize = sizeof (WORD);
            break;

        case TM_LWORD:
            dataSize = sizeof (LWORD);
            break;

        case TM_FLOAT:
            dataSize = sizeof (FLOAT);
            break;

        case TM_DOUBLE:
            dataSize = sizeof (DOUBLE);
            break;
        }

    if (varcmd.array_len == 0)
        {
        num_res_dims = 0;  /* the variable we're reading is a scalar (result array is 0 dim) */
        single_dim = 1;   /* 1 point for a scalar */
        }
    else
        {
        num_res_dims = 1; /* we only support single dim arrays for status disp purposes*/
        single_dim = varcmd.array_len;  /* array_len points for an array */
        }
        
    dim_list.list_size = num_res_dims;  /* this is 1 or 0, dep if is scallar or 1-d array */
    dim_list.list_data = &single_dim;  

    /* calculate the size of the data to be returned to us */
    retdata_size = (*dim_list.list_data) * dataSize;
    base_addr = (void *)tcalloc(retdata_size, 1);   /* alloc mem for var data */
    if (base_addr == NULL)
        {
        pr (P_LOG,"ERROR in cmd_read_sms_var: Out of memory\n");
        tc_msg.reply_nodata_msg (TC_OUT_OF_MEMORY, command, TC_R_READ_SMS_VAR);
        return;
        }

#if (DEBUG_ON == 1)
    if (dim_list.list_size == 0)
        {
        pr (P_LOG,"result array is a scalar (dim_list.list_size == 0)\n");
        }
    else
        {
        commastr = "";
        pr (P_LOG,"result array dim_list = <:");
        for (i=0; i < dim_list.list_size; i++)
            {
            pr (P_LOG,"%s%ld", commastr, dim_list.list_data[i]);
            commastr = ",";
            }
        pr (P_LOG,":>\n");
        }
#endif /* DEBUG */


    DEBUG_CODE(pr (P_LOG,"chan_list = %s\n", ltx_listtoa(char_buf, 255, chan_list)));
    DEBUG_CODE(pr (P_LOG,"tmid_list = %s\n", ltx_listtoa(char_buf, 255, itmid_list)));

    /* Get the data back from the SMS and write to our alloc'd mem */
    status = get_tm_read_data(is_scalar_chan, gobble_data, duplicate_tmids,
                              itmid_list, dim_list, base_addr, dataSize);

    if (status != STS_OK)
        {
        tc_msg.reply_nodata_msg (status, command, TC_R_READ_SMS_VAR);
        tcfree(base_addr);
        return;
        }

#if (DEBUG_ON == 1)
        {
        /* dump data returned from SMS */
        DOUBLE *dptr = (DOUBLE *)base_addr;
        FLOAT *fptr = (FLOAT *)base_addr;
        LWORD *lptr = (LWORD *)base_addr;
        WORD *wptr = (WORD *)base_addr;

        for (i = 0; i < single_dim; i++)
            {
            switch (dataType)
                {
                case TM_WORD:
                    pr (P_LOG,"wptr[%d]:  %d\n", i, wptr[i]);
                    break;

                case TM_LWORD:
                    pr (P_LOG,"lptr[%d]:  %ld\n", i, lptr[i]);
                    break;

                case TM_FLOAT:
                    pr (P_LOG,"fptr[%d]:  %f\n", i, fptr[i]);
                    break;

                case TM_DOUBLE:
                    pr (P_LOG,"dptr[%d]:  %f\n", i, dptr[i]);
                    break;
                }
            }
        }
#endif
    /* ship the data back up to the Status Display */
    /*    s_data_dsp_cmd(TC_R_READ_SMS_VAR, STS_OK, base_addr, retdata_size, command);
     */
    tc_msg.write_data_close (command->source, TC_R_READ_SMS_VAR, command->head,
                             base_addr, retdata_size, STS_OK);
    
    tcfree(base_addr);
    }
#endif // UNUSED_CADENCE


/*-h- BOOL need_swap(WORD tmid)
 *
 * WORD tmid ;
 *
 * This routines checkes if byte swapping is required on data for the specified tmid
 *
 */

BOOL  need_swap2 (WORD tmid)
    {
    /* Intel platform */

    /* no need to swap bytes for simulators since they share the same endianess */
    if (using_sim)
	return (NO);

    /* actual tester / hardware TMs */
    if (tmid == 0 || tmid > TM_ALL_HW)
    {
	gen_fault (TC_BAD_TM_ID, NO) ;
	return (NO);
    }
    else if (tmid > MAX_TC_TM || tmid == TM_SMS_DIST ) /* all processor based TMs */
	return (YES);
    else
	return (NO);    
    }

#undef need_swap
//
// Local Variables:
// c-file-style: "envision"
// End:
//

