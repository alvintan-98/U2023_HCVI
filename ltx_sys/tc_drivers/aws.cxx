/*
*
*  This source file is the property of LTX Corporation.
*
*           Copyright 1985, LTX Corporation
*
*
*  aws.c
*
*
*  Revision History:
*
*  02-12-04    son      Alignment project: removed TCOS-related codes
*  02-04-10    phud     Replaced #if SUN_TCOS with a conditional check when
*                       handling misunaligned data.
*  02-04-04    phud     Added CAST_OK to several pointer conversions.
*  01-09-15    son      Modified xprescale - LTXun18132
*  00-12-06    ll       SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
*                       state size was set to 0.
*  00-10-05    jjl      changed init_2k_clk_ref to aws_set_clk_ref so user can set clk ref to int/ext
*                       LTXun12608
*  00-01-20    dlr      Added diff and trigger level for AWS2000 status display.
*  99-10-26     yam     Add TM_CONFIGURATION branch in aws_global_ops(DEV_ENT *dev)
*                       (Caller is finalize_rrt() tc/tc_fixrrt.c) to make aws IU compliance.
*  99-09-22    jrm (dlr)	Added support for AWS2000
*  99-05-19    aday	Cadence / Envision speedup project
*  97-02-20    fixed bug in CK_INITIALIZE if the user never initalizes aws
*              then don't set init=FALSE.
*  97-02-11    fixed bug in global_ops CK_INITIALIZE head = 3 caused write
*              to 0x00 and a segmetation fault in sim.
*  96-10-01    ctucker created
*/

#include <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_sts.h"
#include "include/rrt.h" 
#include "include/global_opcodes.h"
#include "include/intp.h"          /*DATA_PTR*/
#include "include/apdisp.ph"       /*tctm_ckdisp()*/
#include "include/tc_runtimes.ph"  /*gen_fault()*/
#include "include/tc_tm_ss.h"
#include "include/tc_tm_ss.ph"
#include "include/aws_ops.h"
#include "include/aws.h"
#include "include/tc_timer_lib.ph"
#include "include/tm_alarm.h"
#include "include/status.h"
#include "include/aws_sts.blt.h"
#include "include/aws_limits.h"
#include "include/tc_mm.h"

#include "include/gpib.h"
#include "include/gpib_lib.ph"
#include "include/tc_pr.h"

//#ifdef SUN_TCOS
#include "fusion_gpib.hxx"
//#endif /** SUN_TCOS **/

#include <string.h>
#include "include/align.hxx"

#include "aws_2k.ph"
#include "aws_common.ph"

extern BOOL using_sim;

typedef  LWORD (*AWS_FPTR)(DEV_ENT *);

static VOID  aws_remote_enable(VOID); 
static LWORD aws_spoll_gpib(WORD, TEXT *); 
static VOID  aws_setup_gpib(WORD);

/*string functions*/
static VOID ltx2c_string(STRING *p, TEXT *dst);
/* sundries */
static LWORD aws_get_error(DEV_ENT *dev);
static LWORD get_error(WORD addr);
static LWORD aws_read_hw_type(DEV_ENT *dev);

/*temp*/
static LWORD aws_spoll(DEV_ENT *dev);

/*init functions*/
static LWORD init_aws_data(DEV_ENT *dev);
static LWORD init_aws_hw (DEV_ENT *dev);
static LWORD get_aws_config(WORD address, WORD *hw);
static LWORD initialize_aws(DEV_ENT *dev);

/* wave name functions*/
static LWORD del_all_sw(STORED_WAVE *sw, WORD max_waves);

/* set functions */
/*display*/
static LWORD echo(WORD address, WORD on);
static LWORD aws_set_display(DEV_ENT *dev);
static LWORD set_display(AWS_STATE *acs, WORD on);
/*mode switch*/
static LWORD modify(WORD address);
static LWORD poly(WORD address);
static LWORD fastio(WORD address);
static LWORD restore(WORD address);
static LWORD remote(WORD address);
static LWORD purge(WORD address);
static LWORD config(WORD address);
static LWORD ssin(WORD address);
static LWORD ssqr(WORD address);
static LWORD stri(WORD address);
/*offset*/
static LWORD aws_set_offset(DEV_ENT *dev);
static LWORD offst(WORD address,FLOAT offset);
static LWORD set_offset(AWS_STATE *acs, FLOAT offset);
       /* FLOAT correct_offset(FLOAT offset);*/
/*set std waveform*/
static LWORD aws_set_std_waveform(DEV_ENT *dev);
static LWORD set_std_waveform(AWS_STATE *acs, WORD waveform);
static LWORD std_waveform_valid(WORD hardware, WORD waveform);
/*trigger*/
static LWORD aws_set_trigger(DEV_ENT *dev);
static LWORD trigger_valid(WORD hardware, WORD output, WORD trigger);
static LWORD trigm(WORD address, WORD trigger);
static LWORD trigmode(WORD address, WORD trigger);
static LWORD set_trigger(AWS_STATE *acs, WORD trigger);
static LWORD aws_set_trig_lvl(DEV_ENT *dev);
/*amplitude*/
static LWORD aws_set_amplitude(DEV_ENT *dev);
static LWORD set_amp(AWS_STATE *acs, FLOAT amplitude);
static LWORD amp(WORD address, FLOAT amplitude);
static LWORD sn(WORD address, FLOAT amplitude);
        /* FLOAT correct_amp(FLOAT amp);*/
/*filter*/
static LWORD aws_set_filter(DEV_ENT *dev);
static LWORD filter_valid(WORD hardware, WORD output, FLOAT filter);
static LWORD filt(WORD address, FLOAT filter);
static LWORD set_filter(AWS_STATE *acs, FLOAT filter);
/*clock source*/
static LWORD aws_set_clock_source(DEV_ENT *dev);
static LWORD clock_source_valid(WORD hardware, WORD output, WORD clock_source);
static LWORD clksrc(WORD address, WORD clock_source);
static LWORD set_clock_source(AWS_STATE *aws, WORD clk_src);
/* clock ref */
static LWORD aws_set_clock_ref(DEV_ENT *dev);
/*output*/
static LWORD aws_set_output(DEV_ENT *dev);
static LWORD output_valid(WORD hardware, WORD output, WORD output_mode);
static LWORD outsel(WORD address, WORD output);
static LWORD set_output(AWS_STATE *acs, WORD output);
/*set user waveform*/
static LWORD aws_set_user_waveform(DEV_ENT *dev);
static LWORD rcl(WORD address, TEXT *name);
static LWORD set_user_waveform(AWS_STATE *acs, TEXT *uname);
/*unload*/
static LWORD aws_unload_user_waveform(DEV_ENT *dev);
static LWORD del(WORD address, TEXT *name);
static LWORD aws_unload_all(DEV_ENT *dev);
/*start aws*/
static LWORD aws_start_aws(DEV_ENT *dev);
static LWORD run(WORD address);
/*stop aws*/
static LWORD aws_stop_aws(DEV_ENT *dev);
static LWORD stop(WORD address);
/*frequency*/
static LWORD aws_set_freq(DEV_ENT *dev);
static LWORD set_freq(AWS_STATE *acs, FLOAT freq);
static LWORD freq(WORD address,FLOAT freq);
static LWORD frequency_valid(WORD hardware, WORD output, FLOAT freq);
/*internal clock peiod*/
static LWORD aws_set_int_clock_period(DEV_ENT *dev);
static LWORD int_clock_period_valid(WORD hardware, WORD output, FLOAT period);
static LWORD set_clock_period(AWS_STATE *acs, FLOAT period);
static LWORD clk(WORD address, FLOAT period);
/*status display*/
static LWORD aws_get_sd(DEV_ENT *dev);
/* ss functions */
static LWORD restore_user_wave(AWS_STATE *acs, AWS_STATE *ss);
static LWORD restore_std_wave(AWS_STATE *acs, AWS_STATE *ss);
static LWORD aws_load_ss(DEV_ENT *dev);
static LWORD aws_store_ss(DEV_ENT *dev);
static LWORD aws_allot_ss(DEV_ENT *dev);
static LWORD aws_restore_ss(DEV_ENT *dev, AWS_STATE *ss);
/* calculations */

static LWORD  aws_load_waveform_with(DEV_ENT *dev);
static LWORD  aws_load_prescale(DEV_ENT *dev);

static LWORD aws_prescale_with(DEV_ENT *dev);
VOID  aws_apdisp (WORD *ap, DEV_ENT *dev);
LWORD *aws_send_data (DEV_ENT *dev);
static LWORD aws_global_ops(DEV_ENT *dev);
static VOID  ap_pop_fast_addr_str(WORD **ap, TEXT *buf);
static WORD  ap_pop_word(WORD **ap);
static LWORD ap_pop_lword(WORD **ap);
static FLOAT ap_pop_float(WORD **ap);
static VOID  ap_pop_string(WORD **ap, TEXT *buf);
static LWORD send_mh(WORD addr, FLOAT amp, FLOAT offset, WORD trigger, FLOAT filter, FLOAT clock_period);
static LWORD send_dh(WORD addr, WORD type, LWORD samples);
static LWORD xload(AWS_STATE *acs, TEXT *uname, FLOAT *in, LWORD samples,FLOAT *uamp,
                    FLOAT *uoffset, WORD utrigger, FLOAT ufilter, FLOAT uclock_period, WORD noscale);
static LWORD load_prescaled(AWS_STATE *acs, TEXT *uname, WORD *swave,LWORD samples,
                             FLOAT amp, FLOAT offset,WORD trigger, FLOAT filter, FLOAT clock_period);


/*-h- INT aws_func[]
 *
 *  Function table for aws.
 */
static AWS_FPTR aws_funcs [] =
{
  (AWS_FPTR)NULL,               /* 0*/
  aws_set_offset,               /* 1*/    
  aws_set_std_waveform,         /* 2*/
  aws_get_error,                /* 3*/
  aws_set_trigger,              /* 4*/
  aws_set_amplitude,            /* 5*/
  aws_set_filter,               /* 6*/
  aws_set_clock_source,         /* 7*/
  aws_set_output,               /* 8*/
  aws_set_int_clock_period,     /* 9*/
  aws_get_sd,                   /*10*/
  aws_set_user_waveform,        /*11*/
  aws_unload_user_waveform,     /*12*/
  aws_start_aws,                /*13*/
  aws_stop_aws,                 /*14*/
  aws_set_freq,                 /*15*/
  aws_unload_all,               /*16*/  
  aws_store_ss ,                /*17*/
  aws_load_ss,                  /*18*/
  aws_set_display,              /*19*/
  (AWS_FPTR)NULL,               /*20*/
  initialize_aws,               /*21*/
  aws_spoll,                    /*22*/
  aws_load_waveform_with,       /*23*/
  aws_load_prescale,            /*24*/
  aws_load_waveform_with,       /*25*/
  aws_load_waveform_with,       /*26*/
  aws_prescale_with,            /*27*/
  aws_prescale_with,            /*28*/
  aws_prescale_with,            /*29*/
  aws_read_hw_type,             /*30*/
  aws_allot_ss,                 /*31*/
  aws_set_trig_lvl,             /*32*/
  aws_set_clock_ref             /*33*/
};


AWS_STATE aws_init_state;

						   
/*-h- VOID aws_init ( dev )
 *
 *  Called at tc power up by "install_tc_tm" in sys_pwr_up.
*/
VOID aws_init (DEV_ENT *dev)
    {

	AWS_DATA_SPACE *ads;
	AWS_DATA *ad;
	AWS_STATE *acs;
	
    /*
     * Allocate aws global data space 
     */

    if(!dev->data_space)  
        {
        dev->data_space = (BYTE *)MALLOC(sizeof(AWS_DATA_SPACE));
        
        if (!dev->data_space)
			{
             return;
            }

        ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
        ads->hw_config  = TM_AWS ;
        ads->crrnt_head = NO_HEAD ;
        }
                    
    dev->ckdisp =  tctm_ckdisp;
    dev->apdisp = aws_apdisp;
    dev->get_data = aws_send_data;
    
	/*
	 * Init aws vars
	 */
    
    ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
    ads->tc_buf = NULL;	

    ad = &ads->aws_data[1];
    ad->default_addr[0] = AWS_DFLT_GPIB_A;
    ad->act_aws = 0;
    ad->acs[0] = NULL;

    ad = &ads->aws_data[2];
    ad->default_addr[0] = AWS_DFLT_GPIB_B;
    ad->acs[0] = NULL;
    ad->act_aws = 0;

    
    if ( ads->hw_config == TM_AWS_2K )
        {
        ad = &ads->aws_data[ ads->crrnt_head ] ;
        aws_setup_gpib(1);/* gpib won't work otherwise */
        /* reset the aws_2k to pwrup state */
        reset_aws_2k_hw(ad->default_addr[0],AWS2K_RST);
        }
    
    }





static LWORD initialize_aws(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs;
	LWORD sts = STS_OK;
	FLOAT period,trig_lvl;
	
	period=STD_EXT_REF_PERIOD;
	trig_lvl=STD_TRIGGER_LEVEL;
	
	if(ad->acs[ad->act_aws]==NULL)
		{
		ad->acs[ad->act_aws] = (AWS_STATE *)MALLOC(sizeof(AWS_STATE));
		}
	acs = ad->acs[ad->act_aws];	
	if(acs != NULL)
            {
            //the original code is acs->sw, which is 100 bytes into acs, the memset
            //caused write beyond address space and can cause crash (may happen at random
            //places and behave differently) - fix ABW problem - yux 01/28/2004
            memset(acs, 0, sizeof(AWS_STATE));
            //ad->acs[ad->act_aws] = acs; //this is not necessary since acs is assigned as ad->acs[ad->act_aws] before
            acs->addr = ad->default_addr[ad->act_aws];
            
            if (ads->hw_config != TM_AWS_2K)
                {

                sts = init_aws_hw(dev);
                if(sts==STS_OK)
                    init_aws_data(dev);
                }
            
            else
                {

				sts = reset_aws_2k_hw(ad->default_addr[0],AWS2K_RST);/*Reset the aws2000 to factory defaults*/
                sts = init_aws_2k_hw(acs); /* Initilaze the aws2000 */
		sts = aws_set_2k_clk_ref(acs, AWS2K_CLK_REF_EXT ); /* set default to ext ref */
		sts = init_aws_2k_ext_ref_per(acs,period);/* Set default ext ref period to 10mhz (in usec) */
				sts = set_2k_trig_lvl(acs, trig_lvl); /* Set default trigger level to 1v */
				if(sts==STS_OK)
					
                    /*init_aws_2k_data(acs)*/;
                }
            }
	else
            sts = AWS_OUT_OF_MEMORY;

	return(sts);
	}





/*-h-  VOID aws_apdisp (WORD *ap, DEV_ENT *dev)
 *
 *  The tc's entry point to the aws driver.
 */
VOID aws_apdisp (WORD *ap, DEV_ENT *dev)
    {
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
    WORD op;
    WORD len;
	LWORD sts;

    dev->flt_code = STS_OK ;   /* clear any previous fault */


	if(ads->act_head)
		{
		aws_setup_gpib(ads->act_head);
		}
	
	ads->ap = ap;
    len = *ads->ap++;
    op = *ads->ap;

		
	while (dev->flt_code == STS_OK)
        {
        if (op == TM_EOAP) /* Check for EOAP */
            {
            break; /* break out of while */
			}
        else if (op <= TM_MAX_GLOBAL_OP)
            {
			/* handle global opcodes here */
			sts = aws_global_ops(dev);
		    if(sts == AWS_UNKNOWN_GLOBAL_OP)
				break;
            }
        else if (op <= AWS_MAX_OPCODE) 
            {
			/* handle AWS opcodes here*/
			if(op == AWS_INIT_AWS || op==AWS_GET_SD || acs != NULL)
				{
				ads->ap++;
				sts = (*aws_funcs[op - TM_MAX_GLOBAL_OP])(dev);
				}
			else				{
				sts = AWS_NOT_INITALIZED;
				}
            }
        else
            {
             /* handle unknown opcode here */
		    sts = AWS_BAD_OPCODE_FOUND;
            }
        /* Get next opcode */
		if(sts!=STS_OK)
			{
			dev->flt_code = sts;
			gen_fault(sts, NO);
			}
        op = *ads->ap++;
        }
    }

/*-h- LOWRD *aws_send_data(DEV_ENT *dev)
 * function for tc to get info from tm
 */
LWORD *aws_send_data (DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)dev->data_space;
	return((CAST_OK LWORD*)ads->tc_buf);
	}

/*-h-  BOOL aws_global_ops(DEV_ENT *dev)
**
**      DEV_ENT    *dev     device to be used for execution
**
** Global opcode dispatcher
**
*/
static LWORD aws_global_ops(DEV_ENT *dev)
    {
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts = STS_OK;
	INT head;
        
	switch (*ads->ap++)
	      {
	      case TM_SET_ACTIVE_HEAD:

              head = *ads->ap++;
              if((head == 1) || (head ==2))
                  ads->act_head = head;
              else 
                  ads->act_head = 1;
              break;

	      case TM_ASSIGN_HEAD:

              break;

          case TM_EXEC_COOKIE:

              switch (*ads->ap++)
                  {

                  case CK_REINITIALIZE:
                      /*if acs is NULL then the user has never done an initialize aws*/
                      /*so don't write to acs*/
                      if(acs!=NULL)
                          {
                          acs->init = FALSE;
                          if ( ads->hw_config == TM_AWS_2K)
                              reset_aws_2k_hw(acs->addr,AWS2K_RST);
                          }

                      break;

                  default:
                      break;

                  }

              break;

	      case TM_ALLOT_SS:

              /* 			sts = aws_allot_ss(dev); */
              sts = AWS_UNKNOWN_GLOBAL_OP;
              break;

	      case TM_SET_DEBUG_FLAG:

              break ;

	      case TM_STORE_STATE:

              /*  sts = aws_store_ss(dev); */
              /* skip past unused word in apk */	
              /*ads->ap++; */  
              sts = AWS_UNKNOWN_GLOBAL_OP;
              break;

	      case TM_RESTORE_STATE:
		

              /* 			aws_load_ss(dev); */

              /*             ads->ap++;   skip past unused word in apk */	

              sts = AWS_UNKNOWN_GLOBAL_OP;

              break;

          case TM_CONFIGURATION:

              ads->hw_config  = *ads->ap++ ;
              ads->crrnt_head = *ads->ap++ ;

              aws_init(dev) ;

              break;

          default:
              sts = AWS_UNKNOWN_GLOBAL_OP;
	      }
    
    return (sts);
    }



/*set functions*/
/*-h-  LWORD aws_set_offset(DEV_ENT *dev)
 *
 *  AWS_STATE *acs - pointer to aws current state struc
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  [ WORD len     ]
 *  [ WORD op      ]
 *  [ FLOAT offset ]<-ap
 *  [ WORD EOAP    ]
 *  The function assumes acs->ap points to 
 *  the float in the above action packet.  The function 
 *  copies the float and increments acs->ap 
 *  to point to the EOAP.  The function checks the range
 *  of float with offset_valid().  The function then checks
 *  the current mode of the AWS.  If the AWS is in std mode
 *  or modify mode, then  the function calls set_offset()
 *  to set offset on the AWS.  If the the AWS is in poly
 *  mode, then the function calls modify() to
 *  put the aws into modify mode and then calls set_offset().
 *  
 *  NOTE: if the box is in modify mode the amp is set first
 *  this is to fix a bug in the box that causes the signal amp to
 *  go to zero if set offset is the done just after a recall.
 */ 
static LWORD aws_set_offset(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT offset;
	LWORD sts; 

	/* get data from action packet */
	offset = ap_pop_float(&ads->ap);
        if (acs->hw != AWS2000)
            sts = set_offset(acs, offset);
        else
            sts = set_2k_offset(acs, offset);
        
	if (!sts)
		acs->offset = offset;
	acs->sts = sts;		
	return(sts);
	}
static LWORD set_offset(AWS_STATE *acs, FLOAT offset)
	{
	LWORD sts;
	sts = offset_valid(acs->hw,acs->output, offset);
	if(sts == AWS_OK)
		{
		switch (acs->w_mode)
			{
			case AWS_SSIN:
			case AWS_STRI:
			case AWS_SSQR:
				sts = offst(acs->addr, offset);
				break;
			case AWS_MODIFY_MODE:
				sts = sn(acs->addr, acs->amplitude);
				sts = offst(acs->addr, offset);
				break;
			case AWS_POLY_MODE:
				sts = modify(acs->addr);
				if(sts == STS_OK)
					{
					acs->w_mode = AWS_MODIFY_MODE;
					sts = sn(acs->addr, acs->amplitude);
					sts = offst(acs->addr, offset);
					}
				break;
			default:
				break;
			}
		}
	return(sts);
	}

static LWORD offst(WORD address,FLOAT offset)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"OFST = %.3E",offset);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

/* -h- LWORD offset_valid(WORD hardware, WORD output, FLOAT offset)
 * WORD hardware - type of aws hw AWS800, AWS1000, ...
 * WORD output   - active output high(OUT_A) or low(OUT_B) level output
 * FLOAT offset  - the value to test
 *
 * RETURNS: LWORD sts - an aws status code (aws_sts.blt.h)
 * This function tests the offset against hw limtis defined in aws_limits.h
 * The function returns STS_OK(0) if the offset is valid, else it returns
 * a error code.
 */
LWORD offset_valid(WORD hardware, WORD output, FLOAT offset)
	{
	LWORD sts=STS_OK;
	switch(hardware)
		{
		case AWS800:
			switch(output)
				{
				case OUT_A:
					if(offset>AWS800_A_OFFSET_MAX ||
					   offset<AWS800_A_OFFSET_MIN)
						sts = AWS_800_A_BAD_OFF;
					break;
				case OUT_B:
					if(offset>AWS800_B_OFFSET_MAX ||
					   offset<AWS800_B_OFFSET_MIN)
						sts = AWS_800_B_BAD_OFF;
					break;
				default:
					sts = AWS_BAD_OUTPUT;
				}
			break;
		case AWS1000:
                case AWS2000:
			switch(output)
				{
				case OUT_A:
					if(offset>AWS1000_A_OFFSET_MAX ||
					   offset<AWS1000_A_OFFSET_MIN)
						sts = AWS_1000_A_BAD_OFF;
					break;
				case OUT_B:
					if(offset<=AWS1000_B_OFFSET_MAX &&
					   offset>=AWS1000_B_OFFSET_MIN)
						sts = AWS_1000_B_BAD_OFF;
					break;
				default:
					sts = AWS_BAD_OUTPUT;
				}
			break;
		default:
			sts = AWS_BAD_HW;
		}
	return(sts);
	}


static LWORD aws_set_std_waveform(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts;
	WORD waveform;
    WORD *ap;

	/* get data from action packet */
	waveform = ap_pop_word(&ads->ap);
        if (acs->hw != AWS2000)
            sts = set_std_waveform(acs, waveform);
        else
            sts = set_2k_std_wave(acs, waveform);

        if (!sts)
            acs->w_mode = waveform;
        
	return(sts);
	}
static LWORD set_std_waveform(AWS_STATE *acs, WORD waveform)
	{
	LWORD sts;
	sts = std_waveform_valid(acs->hw, waveform);
	if(sts!=STS_OK)
		return(sts);
	if (acs->w_mode!=waveform)
		{
		if(acs->w_mode==AWS_MODIFY_MODE)
			restore(acs->addr);
		switch (waveform)
			{
			case AWS_STRI:
				sts = stri(acs->addr);
				break;
			case AWS_SSQR:
				sts = ssqr(acs->addr);
				break;
			case AWS_SSIN:
				sts = ssin(acs->addr);
				break;
			}
		}
	if (sts == AWS_OK)
		{
		/*acs->w_mode = waveform;* / done in calling function*/
		acs->trigger_mode = STD_WAVE_DEFAULT_TRIG;
		acs->frequency = STD_WAVE_DEFAULT_FREQ;
		acs->clock_source = STD_WAVE_DEFAULT_CLOCK;
		acs->filter = STD_WAVE_DEFAULT_FILTER;
		acs->amplitude = STD_WAVE_DEFAULT_AMP;
		acs->offset = STD_WAVE_DEFAULT_OFFSET;
		}
	return(sts);
	}

static LWORD std_waveform_valid(WORD hardware, WORD waveform)
	{
    LWORD sts = AWS_OK;
	return(sts);
	}
/* -h-
**  
*/

static LWORD init_aws_hw(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	TEXT spb = 0;
	LWORD sts = FALSE;
	WORD hw = NO_AWS;

	acs->hw = hw;
	aws_remote_enable();


	sts = aws_send_device_clear(acs->addr);
	if(sts!=STS_OK)
		return(sts);
        //#if defined( SUN_TCOS )
        if( !using_sim )
		sec_w(5);
        //#endif	
		sts = remote(acs->addr);
        //#if defined( SUN_TCOS )
        if( !using_sim )
		sec_w(10);
        //#endif	
	sts = fastio(acs->addr);
	if(sts==STS_OK)
	    sts = get_aws_config(acs->addr, &hw);
	if(sts==STS_OK)
		acs->hw = hw;
	if(sts==STS_OK)
		sts = ssin(acs->addr);
	return(sts);
	}

static LWORD init_aws_data(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	INT i;
	LWORD sts = STS_OK;
	STORED_WAVE *sw;
	
	acs->sts = AWS_OK;
	acs->output = OUT_A;
	acs->w_mode = AWS_SSIN;
	acs->w_number = 0;
	acs->int_clock_period = STD_WAVE_INT_CLK_PER;
	acs->trigger_mode = STD_WAVE_DEFAULT_TRIG;
	acs->frequency = STD_WAVE_DEFAULT_FREQ;
	acs->clock_source = STD_WAVE_DEFAULT_CLOCK;
	acs->filter = STD_WAVE_DEFAULT_FILTER;
	acs->amplitude = STD_WAVE_DEFAULT_AMP;
	acs->offset = STD_WAVE_DEFAULT_OFFSET;
        acs->direct = 0;/* AWS2K_OFF */

	if(acs->hw == AWS800)
		acs->max_waves = 15;
	else
		acs->max_waves = 63;
	sw = acs->sw;
	for(i=0; i<acs->max_waves; i++, sw++)
		sprintf(sw->dname,"u%0d",i);

	return(sts);
	}
#define EBUFLEN 100
static LWORD error(WORD address)
	{
	TEXT cmd[] = "ERROR";	
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD get_aws_config(WORD address, WORD *hw)
	{
	TEXT buf[EBUFLEN];
	TEXT rev[EBUFLEN];
	LWORD sts = STS_OK; 
        //#if defined( SUN_TCOS )
        if( !using_sim )
            {
	sts = config(address);

	if(sts == STS_OK)
		{
		sts = aws_read_gpib(address,rev,EBUFLEN,TRUE,TIMEOUT);
		*xstrstr(rev,"\n") = (char)0; /*replace the LF with a /0 */
		printf("AWS:  %s\n",rev);
		while(sts == STS_OK)
			{
			sts = aws_read_gpib(address,buf,EBUFLEN,TRUE,TIMEOUT);
			*xstrstr(buf,"\n") = (char)0; /*replace the LF with a /0 */
			pr (P_LOG,"AWS:  %s\n",buf);
			}
		}
	
	sts = STS_OK;

	if(xstrstr(rev,"1.06") != NULL)
		*hw = AWS1000;
	else if(xstrstr(rev,"1.05") != NULL)
		*hw = AWS800;
	else
		sts = AWS_BAD_HW;

	return (sts);
            }
        //#else	
	*hw = AWS1000;
	return(STS_OK);
        //#endif
	}

static LWORD modify(WORD address)
	{
	TEXT cmd[]="MOD";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD poly(WORD address)
	{
	TEXT cmd[] = "POLY";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD config(WORD address)
	{
	TEXT cmd[] = "CONFIG";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD ssin(WORD address)
	{
	TEXT cmd[] = "SSIN";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD ssqr(WORD address)
	{
	TEXT cmd[] = "SSQR";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD stri(WORD address)
	{
	TEXT cmd[] = "STRI";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD purge(WORD address)
	{
	TEXT cmd[] = "PURGE";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD remote(WORD address)
	{
	TEXT cmd[] = "REM";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD restore(WORD address)
	{
	TEXT cmd[]="RES";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

static LWORD fastio(WORD address)
	{
	TEXT cmd[]="FASTIO = 1";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

/*-h-  LWORD aws_set_ampliude(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ FLOAT  amp   ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets amplitude of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  amp in the action packet. The function pops the amp
 *  off the ap and calls set_trigger().
 */ 
static LWORD aws_set_display(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
        WORD on;
	LWORD sts; 

	/* get data from action packet */
	on = ap_pop_word(&ads->ap);
	sts = set_display(acs,on);
	return(sts);
	}

static LWORD set_display(AWS_STATE *acs, WORD on)
	{
	LWORD sts = STS_OK;
	sts = echo(acs->addr, on);
	return(sts);
	}

static LWORD echo(WORD address, WORD on)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"ECHO = %d", on);
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        
	}

STORED_WAVE *get_sw(STORED_WAVE *sw,WORD max_waves)
	{
	INT i;
	for(i=0; i<max_waves;i++, sw++)
		{
		if(sw->sts==EMPTY)
			return(sw);
		}
	return(NULL);
	}

LWORD add_sw(STORED_WAVE *sw, WORD max_waves, TEXT *uname, LWORD samples, 
			 FLOAT amp, FLOAT offset, WORD trigger, FLOAT filter, FLOAT clock_period, WORD clock_source)
	{
	if(strlen(uname)==0)
		return(AWS_BAD_WAVEFORM_NAME);
        /*if(find_sw(sw, max_waves,uname)!=NULL)
         *	return(AWS_DUPLICATE_WAVEFORM_NAME);*/
	sw->amp = amp;
	sw->offset = offset;
	sw->trigger = trigger;
	sw->clock_period = clock_period;
	sw->filter = filter;
	sw->samples = samples;
        sw->clock_source = clock_source;
	sw->sts = LOADED;
	strcpy(sw->uname, uname);
	return(STS_OK);
	}

LWORD del_sw(STORED_WAVE *sw)/*, WORD max_waves, TEXT *uname)*/
	{
	/*STORED_WAVE *swave;
         *if(strlen(uname)==0)
         *	return(AWS_BAD_WAVEFORM_NAME);
         *swave = find_sw(sw, max_waves, uname);
         *if(swave==NULL)
         *	return(AWS_UNAME_NOT_FOUND);
         *else
         */
        sw->sts = EMPTY;
	return(STS_OK);
	}

STORED_WAVE *find_sw(STORED_WAVE *sw, WORD max_waves, TEXT *uname)
	{
	INT i;
	for(i=0; i<max_waves; i++, sw++)
		{
		if(sw->sts==LOADED)
			{
			if (!strcmp(uname, sw->uname))
				return(sw);
			}
		}
	return(NULL);
	}

static LWORD del_all_sw(STORED_WAVE *sw, WORD max_waves)
	{
	INT i;
	LWORD sts = STS_OK;
	for(i=0; i< max_waves; i++, sw++)
		{
		sw->sts = EMPTY;
		}
	return(sts);
	}





VOID max_min(FLOAT *data, LWORD samples, FLOAT *max, FLOAT *min)
	{
            FLOAT tmax, tmin, temp;
            
            /* Check on the alignment of data */
            if ((uintptr_t)data & 0x3)   /* not aligned on 4-byte boundary */
            {
                tmax = tmin = alignGetFloat(data);
                for(;samples;samples--,data++)
                {
                    temp = alignGetFloat(data); 
                    if(temp > tmax)
                        tmax = temp;
                    if(temp < tmin)
                        tmin = temp;
                }
            }
            else
            {
                tmax = tmin = *data;
                for(;samples;samples--,data++)
                {
                    if(*data > tmax)
                        tmax = *data;
                    if(*data < tmin)
                        tmin = *data;
                }
            }
            
            *max = tmax;
            *min = tmin;
	}







/*-h-  LWORD aws_set_ampliude(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ FLOAT  amp   ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets amplitude of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  amp in the action packet. The function pops the amp
 *  off the ap and calls set_trigger().
 */ 
static LWORD aws_set_amplitude(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT amplitude;
	LWORD sts; 

	/* get data from action packet */
	amplitude = ap_pop_float(&ads->ap);
        if (acs->hw != AWS2000)        
            sts = set_amp(acs, amplitude);
        else
            sts = set_2k_attenuation(acs, amplitude);
        

        if (!sts)
            acs->amplitude = amplitude;
	acs->sts = sts;            
	return(sts);
	}
	
static LWORD set_amp(AWS_STATE *acs, FLOAT amplitude)
	{
	LWORD sts;	

	sts = amplitude_valid(acs->hw, acs->output, amplitude);

	if(sts != STS_OK)
		return(sts);

	switch (acs->w_mode)
		{
		case AWS_SSIN:
		case AWS_STRI:
		case AWS_SSQR:
			sts = amp(acs->addr, amplitude);
			break;
		case AWS_MODIFY_MODE:
			sts = sn(acs->addr, amplitude);
			break;
		case AWS_POLY_MODE:
			sts = modify(acs->addr);
			if(sts == STS_OK)
				{
				acs->w_mode = AWS_MODIFY_MODE;
				sts = sn(acs->addr, amplitude);
				}
			break;
		default:
			break;
		}

	if (sts!=STS_OK)
		return(sts);
	
	acs->amplitude = amplitude;
	return(sts);
	}

static LWORD amp(WORD address, FLOAT amplitude)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"AMP = %.3E", amplitude);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}
static LWORD sn(WORD address, FLOAT amplitude)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"SN = %.3E", (2*amplitude));/*AWG usespeak to peak for user waves*/
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}

/* -h- LWORD amplitude_valid(WORD hardware, WORD output, FLOAT offset)
 *   WORD hardware - type of aws hw AWS800, AWS1000, ...
 *   WORD output   - active output high(OUT_A) or low(OUT_B) level output
 *   FLOAT amp  - the value to test
 *
 *   RETURNS: LWORD sts - an aws status code (aws_sts.blt.h)
 *
 * This function tests the amp against hw limtis defined in aws_limits.h
 * The function returns STS_OK(0) if the amp is valid, else it returns
 * an error code.
 */
LWORD amplitude_valid(WORD hardware, WORD output, FLOAT amp)
	{
	LWORD sts=STS_OK;
	switch(hardware)
		{
		case AWS800:
			switch(output)
				{
				case OUT_A:
					if(amp>AWS800_A_AMPLITUDE_MAX ||
					   amp<AWS800_A_AMPLITUDE_MIN)
						sts = AWS_800_A_BAD_AMP;
					break;
				case OUT_B:
					if(amp>AWS800_B_AMPLITUDE_MAX ||
					   amp<AWS800_B_AMPLITUDE_MIN)
						sts = AWS_800_B_BAD_AMP;
					break;
				default:
					sts = AWS_BAD_OUTPUT;
				}
			break;
		case AWS1000:
                case AWS2000:
			switch(output)
				{
				case OUT_A:
					if(amp>AWS1000_A_AMPLITUDE_MAX ||
					   amp<AWS1000_A_AMPLITUDE_MIN)
						sts = AWS_1000_A_BAD_AMP;
					break;
				case OUT_B:
					if(amp>=AWS1000_B_AMPLITUDE_MAX &&
					   amp<=AWS1000_B_AMPLITUDE_MIN)
						sts = AWS_1000_B_BAD_AMP;
					break;
				default:
					sts = AWS_BAD_OUTPUT;
				}
			break;
		default:
			sts = AWS_BAD_HW;
		}
	return(sts);
	}


static LWORD aws_set_trig_lvl(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT trig_lvl;
	LWORD sts = STS_OK; 
    
	/* get data from action packet */
	trig_lvl = ap_pop_float(&ads->ap);
        if (acs->hw == AWS2000)
	    sts = set_2k_trig_lvl(acs, trig_lvl);

        if (!sts)
            acs->trigger_level = trig_lvl;
	acs->sts = sts;    
	/* no corresponding AWS800/1000 function */

	return(sts);
	}

/*-h- LWORD aws_set_trigger(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ WORD trigger ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets the trigger mode of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  trigger in the action packet. The function 
 *  pops the trigger off the ap and calls set_trigger().
 */ 
static LWORD aws_set_trigger(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD trigger;
	LWORD sts; 
    
	/* get data from action packet */
	trigger = ap_pop_word(&ads->ap);
        if (acs->hw != AWS2000)
	    sts = set_trigger(acs, trigger);
        else
            sts = set_2k_trig_mode(acs, trigger);
	
	if (!sts)/*==AWS_OK)*/
            acs->trigger_mode = trigger;

	return(sts);
	}

static LWORD set_trigger(AWS_STATE *acs, WORD trigger)
	{
	LWORD sts;
	sts = trigger_valid(acs->hw, acs->output, trigger);

	if(sts == AWS_OK)
		{
		switch (acs->w_mode)
			{
			case AWS_SSIN:
			case AWS_STRI:
			case AWS_SSQR:
				sts = trigmode(acs->addr, trigger);
				break;
			case AWS_MODIFY_MODE:
				sts = trigm(acs->addr, trigger);
				break;
			case AWS_POLY_MODE:
				sts = modify(acs->addr);
				if(sts == STS_OK)
					{
					acs->w_mode = AWS_MODIFY_MODE;
					sts = trigm(acs->addr, trigger);
					}
				break;
			default:
				break;
			}
		}
	acs->sts = sts;
	return(sts);
	}
static LWORD trigmode(WORD address, WORD trigger)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"TRIGMODE = %d", trigger);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}
static LWORD trigm(WORD address, WORD trigger)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"TRIGM = %d", trigger);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}

static LWORD trigger_valid(WORD hardware, WORD output, WORD trigger)
	{
	LWORD sts = AWS_OK;
	return(sts);
	}

/*-h-  LWORD aws_set_filter(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ WORD filter  ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets the filter mode of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  filter in the above action packet.  The function 
 *  pops the filter off the ap and calls set_filter().
 */ 
static LWORD aws_set_filter(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT filter;
	LWORD sts; 
    
	/* get data from action packet */
	filter = ap_pop_float(&ads->ap);
        if (acs->hw != AWS2000)
	    sts = set_filter(acs, filter);
        else
            sts = set_2k_filter(acs, filter);

        if (!sts)
            acs->filter = filter;
        
	return(sts);
	}
static LWORD set_filter(AWS_STATE *acs, FLOAT filter)
	{
	LWORD sts;
	sts = filter_valid(acs->hw, acs->output, filter);
	if(sts == AWS_OK)
            {
            switch (acs->w_mode)
		{
		case AWS_SSIN:
		case AWS_STRI:
		case AWS_SSQR:
		case AWS_MODIFY_MODE:
			sts = filt(acs->addr, filter);
			break;
		case AWS_POLY_MODE:
			sts = modify(acs->addr);
			if(sts == STS_OK)
				{
				acs->w_mode = AWS_MODIFY_MODE;
				sts = filt(acs->addr, filter);
				}
			break;
		default:
			break;
		}    
            }        
	acs->sts = sts;

	return(sts);
	}

static LWORD filt(WORD address, FLOAT filter)
	{
	TEXT cmd[MAX_CMD_LEN];
	LWORD sts;
/* 	sprintf(cmd,"FILT = %f",filter); */
    if(filter==AWS_FILTER_20MHZ)
		sprintf(cmd,"FILT = 20M");
	else if(filter==AWS_FILTER_2MHZ)
		sprintf(cmd,"FILT = 2M");
	else 
		sprintf(cmd,"FILT = 50M");
	
	sts = aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT);
	return (sts);        
	}

static LWORD filter_valid(WORD hardware, WORD output, FLOAT filter)
	{
	LWORD sts = AWS_OK;
        if ((hardware != AWS2000) && (filter >  AWS_FILTER_NONE))
            sts = AWS2K_FILTER_200MHZ;
	return(sts);
	}

/*-h-  LWORD aws_set_clock_source(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ WORD clk_src ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets the clock sorce of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  clk_src in the above action packet.  The function 
 *  pops the WORD off the ap and calls set_clk_src().
 */ 
static LWORD aws_set_clock_source(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD clk_src;
	LWORD sts;
    
	/* get data from action packet */
	clk_src = ap_pop_word(&ads->ap);
        if (acs->hw != AWS2000)
            sts = set_clock_source(acs, clk_src);
        else
            sts = set_2k_clk_src(acs, clk_src);

        if (!sts)
            acs->clock_source = clk_src;
        
	return(sts);
	}
static LWORD set_clock_source(AWS_STATE *acs, WORD clk_src)
	{
	LWORD sts;
	sts = clock_source_valid(acs->hw, acs->output,
							 clk_src);
	if(sts != AWS_OK)
		return(sts);

	switch (acs->w_mode)
		{
		case AWS_SSIN:
		case AWS_STRI:
		case AWS_SSQR:
		case AWS_MODIFY_MODE:
		case AWS_POLY_MODE:
			sts = clksrc(acs->addr, clk_src);
			break;
		default:
			sts = AWS_BAD_W_MODE;
			break;
		}
	
	acs->sts = sts;

	return(sts);
	}

static LWORD clksrc(WORD address, WORD clock_source)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"CLKSRC = %d", clock_source);         
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}

static LWORD clock_source_valid(WORD hardware, WORD output, WORD clock_source)
	{
	LWORD sts = AWS_OK;
	return(sts);
	}

/*-h-  LWORD LWORD aws_set_output(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ WORD output  ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets the active output.
 *  The function assumes dev->data_space->ap points to 
 *  output in the above action packet.  The function 
 *  pops the WORD off the ap and calls set_output().
 */ 
static LWORD aws_set_output(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD output, mode;
	LWORD sts = STS_OK;
    
	/* get data from action packet */
	output = ap_pop_word(&ads->ap);
        mode   = ap_pop_word(&ads->ap);
        if (acs->hw != AWS2000)
            sts = set_output(acs, output);
        else
            sts = config_2k_output(acs,output,mode);

        if (!sts)
            acs->output = output;
        
	return(sts);
	}
	
static LWORD set_output(AWS_STATE *acs, WORD output)
	{
	LWORD sts;
	sts = output_valid(acs->hw, acs->output,
					   output);
	if(sts == AWS_OK)
		{
		switch (acs->w_mode)
			{
			case AWS_SSIN:
			case AWS_STRI:
			case AWS_SSQR:
			case AWS_POLY_MODE:
				sts = outsel(acs->addr, output);
				break;
			case AWS_MODIFY_MODE:
				sts = outsel(acs->addr, output);
				break;
			default:
				sts = AWS_BAD_STD_WAVE;
				break;
			}
		}
	acs->sts = sts;
	
	return(sts);
	}

static LWORD outsel(WORD address, WORD output)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"OUTSEL = %d", output);         
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}

static LWORD output_valid(WORD hardware, WORD output, WORD output_mode)
	{
	LWORD sts = AWS_OK;
	return(sts);
	}

/*-h-  LWORD aws_set_user_waveform(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ STRING uname ]<-ap
 *  [ WORD EOAP    ]
 *  *uname may be passed by ref or value
 *
 *  This function recalls a stored user waveform.
 *  The function assumes dev->data_space->ap points to 
 *  uname in the above action packet.  The function 
 *  pops the string off the ap and calls set_user_waveform().
 */ 
static LWORD aws_set_user_waveform(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
        LWORD sts = STS_OK;
	TEXT uname[MAX_UNAME];

	/* get data from action packet */
	ap_pop_string(&ads->ap, uname);
        if (acs->hw != AWS2000)
            sts = set_user_waveform(acs, uname);
        else
            sts = set_2k_uwave(acs, uname);
        
	return(sts);
	}
static LWORD set_user_waveform(AWS_STATE *acs, TEXT *uname)
	{
	LWORD sts=STS_OK;
	STORED_WAVE *wave;

	wave = find_sw(acs->sw, acs->max_waves, uname);
	if(wave==NULL)
		return(AWS_UNAME_NOT_FOUND);
	if(acs->w_mode==AWS_MODIFY_MODE)
		sts = restore(acs->addr);
	if(sts!=STS_OK)
		return(sts);
	sts = rcl(acs->addr, wave->dname);
	if(sts!=STS_OK)
		return(sts);
	
	acs->sts = sts;

	if(sts==STS_OK)
		{
		strcpy(acs->w_name, uname);
		acs->w_number++;
		acs->offset = wave->offset;
		acs->trigger_mode = wave->trigger;
		acs->amplitude = wave->amp;
		acs->filter = wave->filter;
		acs->clock_source = wave->clock_source;
		}

	acs->w_mode = AWS_POLY_MODE;
	return(sts);
	}

/* -h-
**  
*/
static LWORD rcl(WORD address, TEXT *name)
    {
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"RCL %s.",name);
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	
	}
static LWORD data(WORD address, TEXT *name)
    {
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"DATA %s",name);
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));
	}
static LWORD aws_unload_user_waveform(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts;
	TEXT uname[MAX_UNAME];
	TEXT dname[MAX_DNAME];
	/* get data from action packet */
        ap_pop_string(&ads->ap, uname);
	sts = unload_user_waveform(acs, uname);
	return(sts);
	}
LWORD unload_user_waveform(AWS_STATE *acs, TEXT *uname)
    {
    LWORD sts = STS_OK;
    STORED_WAVE *sw = NULL;
	
    if (!(strlen(uname)))
        return(AWS_BAD_WAVEFORM_NAME);
    /* does it exist? */
    if ((sw = find_sw(acs->sw, acs->max_waves, uname)))
        {
        if (acs->hw != AWS2000)
            sts = del(acs->addr, sw->dname);
        else
            {
            if (acs->sid == sw->sid)
                acs->sid = 0;
            sts = unload_2k_wvfrm(acs,sw->wid);
            }

	del_sw(sw);
        if (!sts)
            acs->w_number--;
        }
    return(sts);
    }
/* -h-
**  
*/
static LWORD del(WORD address, TEXT *name)
    {
	TEXT cmd[MAX_CMD_LEN];
	
	sprintf(cmd,"DEL %s.",name);
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}
static LWORD aws_unload_all(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD  sts;

        if (acs->hw != AWS2000)
            sts = purge(acs->addr);
        else
            {
            sts = unload_2k_wvfrm(acs,0);
            acs->sid = 0;
            }
	
	if (sts == AWS_OK)
		{
		sts = del_all_sw(acs->sw, acs->max_waves);
		acs->w_number = 0;
		}
	acs->sts = sts;
	return(sts);
	}

/* -h-
**  
*/
static LWORD aws_start_aws(DEV_ENT *dev)
{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD  sts;
        LWORD *data;

        if (acs->hw != AWS2000)
            sts = run(acs->addr);
        else
            sts = start_2k(acs,acs->sid);
        /*sts = set_2k_sequence(acs,acs->sid);*/
	
	if (sts == AWS_OK)
		{
		acs->run = TRUE;
		}
	acs->sts = sts;
	return(sts);
	}

/* -h-
**  
*/
static LWORD run(WORD address)
	{
	TEXT cmd[]="RUN";
	return (aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        	
	}
	
static LWORD aws_stop_aws(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD  sts;

        if (acs->hw != AWS2000)
            sts = stop(acs->addr);
        else
            sts = stop_2k_sequencer(acs);
	
	if (sts == AWS_OK)
		acs->run = FALSE;

	acs->sts = sts;
	return(sts);
	}

/* -h-
**  
*/
static LWORD stop(WORD address)
	{
	TEXT cmd[]="STOP";
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE,TIMEOUT));        
	}

/*-h-  LWORD aws_read_hw_type(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op    ]
 *  [ WORD EOAP  ] <-ap
 *
 */ 
static LWORD aws_read_hw_type(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD *hw = NULL;
	LWORD sts = STS_OK;
	LWORD *size = 0;
	if(ads->tc_buf!=NULL)
		FREE(ads->tc_buf);

/* Return buffer format:
 * [ LWORD size }
 * [ WORD hw    ]
 */
    ads->tc_buf = (WORD*)MALLOC(sizeof(WORD)+sizeof(LWORD));
	if ( NULL == ads->tc_buf )
	{
        sts = AWS_OUT_OF_MEMORY;
	}
	else
	{
	    size = (CAST_OK LWORD*)ads->tc_buf;
	    *size++ = sizeof(WORD);
	    hw = (WORD*)size;
	    if(hw!=NULL)
		    *hw = acs->hw;
	    else
		    sts = AWS_OUT_OF_MEMORY;
	}
	return(sts);
	}



/*-h-  LWORD aws_set_freq(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op    ]
 *  [ FLOAT freq ]<-ap
 *  [ WORD EOAP  ]
 *
 *  The function assumes dev->data_space->ap points to 
 *  the float in the above action packet.  The function 
 *  copies the float and increments dev->data_space->ap 
 *  to point to the eoap. Calls set_frequency() to set the 
 *  frequency of std wave.
 */ 
static LWORD aws_set_freq(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT freq;
	LWORD sts = STS_OK;

	freq = ap_pop_float(&ads->ap);
	/* get data from action packet */
        if (acs->hw != AWS2000)
            sts = set_freq(acs,freq);
        else
	  sts =set_2k_internal_clk_T(acs,calc_2k_std_wave_clk_period(freq));

	return(sts);
	}
/*-h-  LWORD set_freq(AWS_STATE *acs, FLOAT frequency)
 *
 *  AWS_STATE *acs  - pointer to aws current state
 *  FLOAT frequency - freq in Hz.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function sets the frequncy of a std waveform.
 */ 
static LWORD set_freq(AWS_STATE *acs, FLOAT frequency)
	{
	LWORD sts;
	sts = frequency_valid(acs->hw, acs->output, frequency);
	if(sts!=AWS_OK)
	   return(sts);

	switch (acs->w_mode)
		{
		case AWS_SSIN:
		case AWS_STRI:
		case AWS_SSQR:
			sts = freq(acs->addr, frequency);
			break;
		case AWS_MODIFY_MODE:
		case AWS_POLY_MODE:
			sts = AWS_SET_FREQ_IN_POLY_MODE;
			break;
		default:
			break;
		}

	if (sts == AWS_OK)
		{
		acs->frequency = frequency;
		}
	
	acs->sts = sts;		
	return(sts);
	}

/*-h-  LWORD freq(WORD address,FLOAT freq)
 *
 *  WORD address - gpib addr of aws
 *  FLOAT freq   - freq to set aws to.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  Send the command "FREQ = 1000.000" to the aws.
 */ 
static LWORD freq(WORD address,FLOAT freq)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"FREQ = %.3E",freq);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        
	}

/*-h- LWORD frequency_valid(WORD hardware, WORD output, FLOAT freq)
 *    
 *  WORD hardware  - type of aws AWS1000, VMS320, ...
 *  WORD output    - active output of aws A or B
 *  FLOAT freq     - freq to test
 * 
 *  Returns:  LWORD aws status code.
 *
 *  Check the value of freq aginst the limits in aws_limits.h
 */
static LWORD frequency_valid(WORD hardware, WORD output, FLOAT freq)
	{
	LWORD sts = AWS_OK;
	return(sts);
	}


/*-h-  LWORD aws_set_int_clock_period(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ FLOAT period ]<-ap
 *  [ WORD EOAP    ]
 *
 *  The function assumes dev->data_space->ap points to 
 *  the period in the above action packet.  The function 
 *  copies the float and increments dev->data_space->ap 
 *  to point to the eoap. Calls set_clock_period() to set
 *  the clock period of the aws.
 */ 
static LWORD aws_set_int_clock_period(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	FLOAT period;
	LWORD sts; 
	/* get data from action packet */
	period = ap_pop_float(&ads->ap);
        if (acs->hw != AWS2000)
            sts = set_clock_period(acs, period);
        else
            sts = set_2k_internal_clk_T(acs, period);        

	return(sts);
	}


/*-h-  LWORD set_clock_period(AWS_STATE *acs, FLOAT period)
 *
 *  AWS_STATE *acs  - pointer to aws current state
 *  FLOAT period    - internal clock period in s.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function sets the internal clock period of the aws.
 *  Returns an error if you try to set the clock period while
 *  running a built in waveform.
 */ 
static LWORD set_clock_period(AWS_STATE *acs, FLOAT period)
	{
	LWORD sts;
	sts = int_clock_period_valid(acs->hw, acs->output, period);
	if(sts!=STS_OK)
		return(sts);
	
	switch (acs->w_mode)
		{
		case AWS_SSIN:
		case AWS_STRI:
		case AWS_SSQR:
			sts = AWS_SET_INT_CLK_IN_STD_MODE;
			break;
			case AWS_MODIFY_MODE:
				sts = clk(acs->addr, period);
				break;
		case AWS_POLY_MODE:
			sts = modify(acs->addr);
			if(sts == AWS_OK)
				{
				acs->w_mode = AWS_MODIFY_MODE;
				sts = clk(acs->addr, period);
				}
			break;
		default:
			break;
		}
		
	if (sts == AWS_OK)
		acs->int_clock_period = period;

	acs->sts = sts;		
	return(sts);
	}

/*-h-  LWORD clk(WORD address, FLOAT period)
 *
 *  WORD address - gpib addr of aws
 *  FLOAT period   - clock period in Hz.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  Send the command "CLK = 1000.000" to address
 *  on gpib bus..
 */ 
static LWORD clk(WORD address, FLOAT period)
	{
	TEXT cmd[MAX_CMD_LEN];
	sprintf(cmd,"CLK = %.3E",period);         
	return(aws_write_gpib(address, cmd, strlen(cmd), TRUE, TIMEOUT));        
	}
/*-h- LWORD frequency_valid(WORD hardware, WORD output, FLOAT freq)
 *    
 *  WORD hardware  - type of aws AWS1000, VMS320, ...
 *  WORD output    - active output of aws A or B
 *  FLOAT freq     - freq to test
 * 
 *  Returns:  LWORD aws status code.
 *
 *  Check the value of freq aginst the limits in aws_limits.h
 */
static LWORD int_clock_period_valid(WORD hardware, WORD output, FLOAT period)
	{
	LWORD sts = STS_OK;
	return(sts);
	}
/*
 * buf:
 * | LWORD size      |
 * | AWS_SD_DATA     |
 * | AWS_SD_WAVE[64] |
 */
static LWORD aws_get_sd(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD *buf = NULL;
	AWS_STATE *asd;
	LWORD sts = STS_OK;
	INT i;
	if(ads->tc_buf != NULL)
		{
		FREE(ads->tc_buf);
		ads->tc_buf = NULL;
		}
	buf = (LWORD *)MALLOC(sizeof(AWS_STATE) + sizeof(LWORD));
	ads->tc_buf = (WORD *)buf;	
	if(buf==NULL)
		{
		sts = AWS_OUT_OF_MEMORY;
		}
	else
		{
		/*put size of mesage in buf*/
		*buf++ = sizeof(AWS_STATE);
		/*point sd_block to byte after size*/
		asd  = (CAST_OK AWS_STATE *)buf;

		if(acs==NULL)
			{
			asd->init = FALSE;
			}
		else
			{
			acs->init = TRUE;
			memcpy(asd,acs,sizeof(AWS_STATE));
			}
		}
   
	return(sts);
	}

/*string functions*/
char *xstrstr(char *s, const char *find)
{
        register char c, sc;
        register size_t len;

        if ((c = *find++) != 0) {
                len = strlen(find);
                do {
                        do {
                                if ((sc = *s++) == 0)
                                        return (NULL);
                        } while (sc != c);
                } while (strncmp(s, find, len) != 0);
                s--;
        }
        return ((char *)s);
}

/* ss functions */
static LWORD aws_allot_ss(DEV_ENT *dev)
    {
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD state_count = *ads->ap++;
	LWORD sts = STS_OK;
	if (state_count > AWS_MAX_STATES)
		{
		sts  = AWS_ALLOT_SS_ERR;
		}
	else
		{
		if (ad->ss_table != NULL)
			{
			FREE(ad->ss_table) ;
			ad->ss_table = NULL;
			}

		if( state_count > 0 )
		    {
		    ad->ss_table = (WORD *)allot_tc_tm_ss_tbl(sizeof(AWS_STATE), state_count);
		    if (ad->ss_table == NULL)
			{
			/* error occurred allocating table */
			sts = AWS_OUT_OF_MEMORY ;
			}
		    else
			{
			init_tc_tm_ss_table((CAST_OK TC_TM_SS_T *)ad->ss_table, &aws_init_state);
			}
		    }
		}
	return(sts);
    }

static LWORD aws_store_ss(DEV_ENT *dev)
    {
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
    AWS_STATE *ss;
	WORD state;
	LWORD sts = STS_OK;
	
	state = *ads->ap++;

	if(acs!=NULL)
		{
		ss = (CAST_OK AWS_STATE *)tc_tm_state((CAST_OK TC_TM_SS_T *)ad->ss_table, state, TM_AWS);
		if (ss)
			{
			*ss = *acs;
			}
		else
			{
			sts = AWS_STORE_SS_ERR;
			}
		}
	return(sts);
    }

static LWORD aws_load_ss(DEV_ENT *dev)
    {
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
    AWS_STATE *ss;
	WORD state;
	LWORD sts = AWS_OK;

    /* get which state to load */
    state = *ads->ap++;
	if(acs!=NULL)
		{
		ss = (CAST_OK AWS_STATE *)tc_tm_state((CAST_OK TC_TM_SS_T *)ad->ss_table, state, TM_AWS);

		if (ss)
			{
			sts = aws_restore_ss(dev, ss);
			}
		else
			{
			dev->flt_code = AWS_LOAD_SS_ERR;
			sts = AWS_LOAD_SS_ERR;
			}
		if(sts == AWS_OK)
			{
/*			*acs = *ss;*/
			}
		}
	return(sts);
    }


static LWORD aws_restore_ss(DEV_ENT *dev, AWS_STATE *ss)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts;
	
	switch(ss->w_mode)
		{
		case AWS_SSIN:
		case AWS_SSQR:
		case AWS_STRI:
			sts = restore_std_wave(acs, ss);
			break;
		case AWS_MODIFY_MODE:		
		case AWS_POLY_MODE:
			sts = restore_user_wave(acs, ss);
			break;
		default:
			sts = AWS_BAD_W_MODE;
		}
	return(sts);
	}
	

static LWORD restore_user_wave(AWS_STATE *acs,
							 AWS_STATE *ss)
    {
	LWORD sts;
	/*set aws to poly mode*/
	sts = restore(acs->addr);
	/*recall user waveform*/
	
	sts = set_user_waveform(acs, ss->w_name);
	if (sts != AWS_OK)
		return(sts);
	acs->w_mode = AWS_POLY_MODE;
	/*put the aws into modify mode so param can be changed*/
	sts = modify(acs->addr);
	if (sts != AWS_OK)
		return(sts);
	acs->w_mode = AWS_MODIFY_MODE;
	/*select output*/
	if(acs->output != ss->output)
		{
		sts = set_output(acs,ss->output);
		if (sts != AWS_OK)
			return(sts);
		}
		/*set the amplitude*/	
	if(acs->amplitude != ss->amplitude)
		{
		sts = set_amp(acs, ss->amplitude);
		if(sts != AWS_OK)
			return(sts);
		}
	
	if(acs->clock_source != ss->clock_source)
		{
		sts = set_clock_source(acs, ss->clock_source);
		if (sts != AWS_OK)
			return(sts);
		}
	
	if(acs->filter != ss->filter)
		{
		sts = set_filter(acs, ss->filter);
		if (sts != AWS_OK)
			return(sts);
		}
	
	if(acs->trigger_mode != ss->trigger_mode)
		{
		sts = set_trigger(acs, ss->trigger_mode);
		if (sts != AWS_OK)
			return(sts);
		}
	
	if(acs->offset != ss->offset)
		{
		sts = set_offset(acs, ss->offset); 
		if (sts != AWS_OK)
			return(sts);
		}
	return(sts);
	}

static LWORD restore_std_wave(AWS_STATE *acs,
							 AWS_STATE *ss)
    {
	LWORD sts;
	sts = restore(acs->addr);
	sts = set_std_waveform(acs, ss->w_mode);
	if (sts != AWS_OK)
		return(sts);
	if(acs->output != ss->output)
		{
		sts = set_output(acs,ss->output);
		if (sts != AWS_OK)
			return(sts);	
		}
	if(acs->amplitude != ss->amplitude)
		{
		sts = set_amp(acs, ss->amplitude);
		if(sts != AWS_OK)
			return(sts);	
		}
	if(acs->clock_source != ss->clock_source)
		{
		sts = set_clock_source(acs, ss->clock_source);
		if (sts != AWS_OK)
			return(sts);			  
		}
	if(acs->filter != ss->filter)
		{
		sts = set_filter(acs, ss->filter);
		if (sts != AWS_OK)
			return(sts);			
		}
	if(acs->trigger_mode != ss->trigger_mode)
		{
		sts = set_trigger(acs, ss->trigger_mode);
		if (sts != AWS_OK)
			return(sts);		
		}
	if(acs->offset != ss->offset)
		{
		sts = set_offset(acs, ss->offset); 
		if (sts != AWS_OK)
			return(sts);		
		}
	return(sts);
	}


/*-h- ltx2c_string
 * copys an ltx style string to a null teminated C string
 */
static VOID ltx2c_string(STRING *ltxstr, TEXT *dst)
	{
	INT cc = ltxstr->len;

	TEXT *src = ltxstr->txt;
	if(cc > 31)
		cc=31;

	for(;cc;cc--,dst++,src++)
		{
		*dst = *src;
		}
	*dst = 0;
	}



static LWORD aws_spoll(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	TEXT spb;
	LWORD sts = STS_OK;
    sts = aws_spoll_gpib(acs->addr, &spb);
	return(sts);
	}
static LWORD aws_get_error(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts = STS_OK;
    get_error(acs->addr);
	return(sts);
	}


#define EOI END_OF_STRING
/*gpib functions*/
#undef BUG
static VOID aws_setup_gpib(WORD head)
	{
        //#if defined( SUN_TCOS )
        if( !using_sim )
            {
          set_gpib_reg(head);
        //#endif

        //#if defined (SUN_TCOS)
          gpib_bus.initialize();
            }
        //#endif

	}
static VOID aws_remote_enable(VOID)
	{
	gp_command(REN);
	}

LWORD aws_send_device_clear(WORD addr)
	{
	LWORD sts = STS_OK;

        //#if defined (SUN_TCOS)
        if( !using_sim )
            sts = gpib_bus.device_clear(addr);
        //#endif /** SUN_TCOS **/

        sts = ( STS_OK == sts ) ? sts : AWS_SDCL_ERROR;
	return(sts);
	}

extern LWORD GPIBwrite(BYTE*, WORD);

static LWORD get_error(WORD addr)
	{
	LWORD sts = STS_OK;
	TEXT buf[256];

			error(addr);
			sec_w(.05);
			aws_read_gpib(addr,buf,256,TRUE,TIMEOUT);
			pr (P_LOG,"%s\n",buf);

	return(sts);
	}
LWORD aws_write_gpib(WORD address,TEXT *buf, LWORD cc,
                            INT eoi, FLOAT tout)
{
  int status = STS_OK;
  
  //#if defined (SUN_TCOS)
  if( !using_sim )
      {
  gpib_bus.set_timeout( (float)(tout*1000.0) );  // time out in msec
  status = gpib_bus.talk(address, buf, cc, eoi);
      }
  //#endif
  status = ( STS_OK == status ) ? status : AWS_GPIB_WRITE_TO;
  return (status);
}

LWORD aws_read_gpib(WORD address,TEXT *buf,
				  LWORD cc, WORD eoi, FLOAT tout)
{
  int status = STS_OK;

  //#if defined (SUN_TCOS)
  if( !using_sim )
      {
  int  end;
  ListenFlag lf;
  unsigned int bytes_read;
  
  lf = (eoi) ? ListenFlagEOI : ListenFlagFixedSize;
  
  if(eoi); /*Shut compiler up */
  
  gpib_bus.set_timeout( (float)(tout*1000.0) );  // time out in msec
  status = gpib_bus.listen_complete ( address, buf, cc, &end, lf, &bytes_read, '\0');
      }
  //#endif
  status = ( STS_OK == status ) ? STS_OK : AWS_GPIB_READ_TO;
  return (status);
}

static LWORD aws_spoll_gpib(WORD addr, TEXT *spb)
	{
	LWORD sts = STS_OK;

    /* RJN Function not supported in AWS editor
     * so I'm not doing anything with it here
     */
	return(sts);
	}

static LWORD  aws_load_waveform_with(DEV_ENT *dev)
 	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	TEXT uname[MAX_UNAME];
	FLOAT uamp, uoffset;
	WORD trigger = USR_WAVE_DEFAULT_TRIG;
	FLOAT filter = USR_WAVE_DEFAULT_FILTER;
	FLOAT clock_period = USR_WAVE_INT_CLK_PER;
	FLOAT *amp = NULL, *offset = NULL;
	LWORD samples;
	WORD noscale = FALSE;
	FLOAT *uw;
	LWORD sts;
	
	ap_pop_fast_addr_str(&ads->ap, uname);
	samples = ap_pop_lword(&ads->ap);
	samples = samples/sizeof(FLOAT);
	uw = (CAST_OK FLOAT*)ap_pop_ptr(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		{
		uamp = ap_pop_float(&ads->ap);
		amp = &uamp;
		}
	else
		{
		ap_pop_float(&ads->ap);
		}
	if(ap_pop_word(&ads->ap)==TRUE)
		{
		uoffset = ap_pop_float(&ads->ap);
		offset = &uoffset;
		}
	else
		{
		ap_pop_float(&ads->ap);
		}
	if(ap_pop_word(&ads->ap)==TRUE)
		trigger = ap_pop_word(&ads->ap);
	else
		ap_pop_word(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		filter = ap_pop_float(&ads->ap);
	else
		ap_pop_float(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		clock_period = ap_pop_float(&ads->ap);
	else
		ap_pop_float(&ads->ap);


	noscale = ap_pop_word(&ads->ap);
	
        if (acs->hw != AWS2000)
                sts =  xload(acs, uname, uw, samples, amp, offset,
		             trigger, filter, clock_period, noscale);
        else
                sts = load_2k_uwave(acs, uname, uw, samples, amp, offset,
		                    trigger, filter, clock_period, noscale);
	
	return(sts);
	}

static LWORD  aws_load_prescale(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD *waveform;
	LWORD sts = STS_OK;
	LWORD samples;
	TEXT uname[MAX_UNAME];
	AWS_PRESCALE_HEADER *aph = NULL;

	/* get data from action packet */	
	ap_pop_fast_addr_str(&ads->ap, uname);
	samples = ap_pop_lword(&ads->ap);
	samples = samples/sizeof(FLOAT);
	waveform = (WORD*)ap_pop_ptr(&ads->ap);

	aph = (CAST_OK AWS_PRESCALE_HEADER *)waveform;
	waveform += sizeof(AWS_PRESCALE_HEADER)/sizeof(WORD);
	
        if (acs->hw != AWS2000)
            sts = load_prescaled(acs, uname, waveform,
                                 aph->samples,
                                 aph->amp,
                                 aph->offset,
                                 aph->trigger,
                                 aph->filter,
                                 aph->int_clock_period);
        else
            load_2k_prescaled(acs, uname, waveform,
                              aph->samples,
                              aph->amp,
                              aph->offset,
                              aph->trigger,
                              aph->filter,
                              aph->int_clock_period);

   	return(sts);
	}

static LWORD load_prescaled(AWS_STATE *acs, TEXT *uname, WORD *swave,
								LWORD samples,FLOAT	amp, FLOAT offset,
								WORD trigger, FLOAT filter, FLOAT clock_period)
	{
	AWS_DATA_HEADER ch = {3,0,0}; /*closing data header*/
	STORED_WAVE *sw;
	LWORD sts = STS_OK;
	TEXT buf[15];


	if(acs->w_mode==AWS_MODIFY_MODE)
		restore(acs->addr);
	poly(acs->addr);
	sw = find_sw(acs->sw,acs->max_waves,  uname);
	if(sw!=NULL)
		unload_user_waveform(acs, sw->uname);
	
	sw = get_sw(acs->sw,acs->max_waves);
	if(sw==NULL)
		return(AWS_NAME_TABLE_FULL);

	data(acs->addr,sw->dname);
	sts = send_mh(acs->addr, amp, offset, trigger,
				  filter, clock_period);

	send_dh(acs->addr, 1, samples);
	aws_write_gpib(acs->addr,(TEXT *)swave, samples*sizeof(WORD), FALSE, TIMEOUT);
	sts = send_dh(acs->addr, 3, 0); /*send closing header*/

	add_sw(sw,acs->max_waves, uname,samples,amp,offset,trigger,filter,clock_period,acs->clock_source);

	acs->w_mode = AWS_POLY_MODE;
		strcpy(acs->w_name, uname);
		acs->w_number++;
		acs->offset = sw->offset;
		acs->trigger_mode = sw->trigger;
		acs->amplitude = sw->amp;
		acs->filter = sw->filter;

	return(sts);
	}


FLOAT correct_offset(FLOAT offset)
	{
	FLOAT coffset = offset;
	if(offset > AWS800_A_OFFSET_MAX)
		coffset = AWS800_A_OFFSET_MAX;
	else if(offset < AWS800_A_OFFSET_MIN)
		coffset = AWS800_A_OFFSET_MIN;
    return(coffset);
	}

FLOAT correct_amp(FLOAT amp)
	{
	FLOAT camp = amp;
	if(amp > AWS800_A_AMPLITUDE_MAX)
		camp = AWS800_A_AMPLITUDE_MAX;
	else if (amp < AWS800_A_AMPLITUDE_MIN)
		camp = AWS800_A_AMPLITUDE_MIN;
	return(camp);
	}

#define MAX_BLOCK 1024
static LWORD xload(AWS_STATE *acs, TEXT *uname, FLOAT *in,
                    LWORD usamples, FLOAT *uamp, FLOAT *uoffset,
                    WORD utrigger, FLOAT ufilter, FLOAT uclock_period, WORD noscale)
{
	FLOAT 		amp; 
	FLOAT 		offset; 
	FLOAT 		swave  [ MAX_BLOCK ];
	WORD 		waveOut[ MAX_BLOCK ];
	LWORD 		sts = STS_OK;
	LWORD 		block;
	STORED_WAVE *sw = NULL;
	LWORD 		samples = usamples;
	LWORD		idx = 0;

	
    get_uwave_stats(in,usamples,&amp,uamp,&offset,uoffset,noscale);

	sw = find_sw(acs->sw,acs->max_waves,  uname);
	if( acs->w_mode == AWS_MODIFY_MODE )
		restore(acs->addr);
	poly(acs->addr);
	acs->w_mode = AWS_POLY_MODE;

	if( sw != NULL )
		unload_user_waveform(acs, sw->uname);
	
	sw = get_sw(acs->sw,acs->max_waves);
	if( sw == NULL )
		return(AWS_NAME_TABLE_FULL);

	sts = data(acs->addr,sw->dname);
	sts = send_mh(acs->addr, amp, offset, utrigger,
				  ufilter, uclock_period);

	if( sts == STS_OK )
		{	
		if ( amp < 1e-4 )
		{
			amp = 1;
		}
		while( samples )
			{
			if(samples<MAX_BLOCK)
				{
				block = samples;
				samples = 0;
				}
			else
				{
				block = MAX_BLOCK;
				samples -= MAX_BLOCK;
				}
			memcpy( swave, in, block * sizeof( FLOAT ) );
                        for ( idx = 0; idx < block; idx++ )
                            {
				swave[ idx ] -= offset;     /* adjust to range */
				swave[ idx ] /= amp;
				if ( swave[ idx ] > 1.0 )
				{
					swave[ idx ] = 1.0;
				}
				if ( swave[ idx ] < -1.0 )
				{
					swave[ idx ] = -1.0;
				}
				waveOut[ idx ] = (WORD)( swave[ idx ] * 0x7F00 + 0x8000 );
                            }
			send_dh(acs->addr, 1, block);
			aws_write_gpib(acs->addr, (TEXT *)waveOut, block * sizeof(WORD), FALSE, TIMEOUT);
			in += block;
			}
		send_dh(acs->addr, 3, 0); /*send closing header*/
		}

	add_sw(sw,acs->max_waves, uname, usamples, amp, offset, 
			utrigger, ufilter, uclock_period, acs->clock_source);

	strcpy(acs->w_name, uname);
	acs->w_number++;
	acs->offset       = sw->offset;
	acs->trigger_mode = sw->trigger;
	acs->amplitude    = sw->amp;
	acs->filter       = sw->filter;
	
	return(sts);
}

static LWORD xprescale( FLOAT *in, WORD *out, LWORD usamples, FLOAT *uamp, FLOAT *uoffset, WORD utrigger, FLOAT ufilter, FLOAT uclock_period, WORD noscale)
{
	FLOAT 		amp; 	
	FLOAT 		offset;
	FLOAT 		swave [ MAX_BLOCK ];
	LWORD 		sts       = STS_OK;
	LWORD 		block;
	LWORD 		samples   = usamples;
	STORED_WAVE *sw = NULL;
	AWS_PRESCALE_HEADER *aph;
	LWORD		idx = 0;
        LWORD           block_ct = 0;
	
	aph  = (CAST_OK AWS_PRESCALE_HEADER *)out;
        out += sizeof(AWS_PRESCALE_HEADER)/sizeof(WORD);
	
        get_uwave_stats(in,usamples,&amp,uamp,&offset,uoffset,noscale);
	
	if ( sts == STS_OK )
	{
		if ( amp < 1e-4 )
		{
			amp = 1;
		}
		while( samples )
			{
			if(samples<MAX_BLOCK)
				{
				block = samples;
				samples = 0;
				}
			else
				{
				block = MAX_BLOCK;
				samples -= MAX_BLOCK;
				}
			memcpy( swave, in, block * sizeof( FLOAT ) );
			for ( idx = 0; idx < block; idx++ )
                            {
				swave[ idx ] -= offset;		/* adjust to range */
				swave[ idx ] /= amp;
				if ( swave[ idx ] > 1.0 )
				{
					swave[ idx ] = 1.0;
				}
				if ( swave[ idx ] < -1.0 )
				{
					swave[ idx ] = -1.0;
				}
				out [(MAX_BLOCK * block_ct) + idx ] = (WORD)( swave[ idx ] * 0x7F00 + 0x8000 );
			    }
                        in += block;
                        block_ct++;
			}
	}

	aph->version = AWS_DATA_FORMAT;
	aph->amp 	 = amp;
	aph->offset  = offset;
	aph->samples = usamples;
	aph->filter  = ufilter;
	aph->int_clock_period = uclock_period;
	aph->trigger = utrigger;

	return(sts);

}

static LWORD send_mh(WORD addr, FLOAT amp, FLOAT offset,
					  WORD trigger, FLOAT filter, FLOAT clock_period)
	{
	AWS_MAIN_HEADER mh = {0.0,0.0,0.0,0.0,0.0,0.0,0,0,0};
	LWORD sts;
	mh.offset = offset;
	mh.signal_amp = 2*amp; /*pk to pk amp, driver deals in pk*/
	mh.trigger_mode = trigger;
	mh.filter = filter;/*filter_to_float(filter);*/
	mh.int_clock_period = clock_period;
	
	sts = aws_write_gpib(addr, (TEXT *)&mh, sizeof(AWS_MAIN_HEADER),
						 FALSE, TIMEOUT);
	return(sts);
	}

static LWORD send_dh(WORD addr, WORD type, LWORD samples)
	{
	AWS_DATA_HEADER dh = {1,0,0}; /*opening data header*/
	LWORD sts;
	dh.segment_type = type;
	dh.segment_length = samples;
	sts = aws_write_gpib(addr, (TEXT *)&dh, sizeof(AWS_DATA_HEADER),
						 FALSE, TIMEOUT);
	return(sts);
	}





static LWORD aws_prescale_with(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	LWORD sts = STS_OK;
	FLOAT *in = NULL;
	WORD *out = NULL;
    LWORD samples_in, samples_out;
	FLOAT uamp, uoffset;
	WORD trigger = USR_WAVE_DEFAULT_TRIG;
	FLOAT filter = USR_WAVE_DEFAULT_FILTER;
	FLOAT clock_period = USR_WAVE_INT_CLK_PER;
	FLOAT *amp = NULL, *offset = NULL;
	AWS_PRESCALE_HEADER *aph = NULL;
	WORD noscale;

	/* get data from action packet */
	samples_in = ap_pop_lword(&ads->ap);
	samples_in = samples_in/sizeof(FLOAT);
	in = (CAST_OK FLOAT*)ap_pop_ptr(&ads->ap);
	samples_out = ap_pop_lword(&ads->ap);
	samples_out = samples_out/sizeof(WORD);
	out = (WORD*)ap_pop_ptr(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		{
		uamp = ap_pop_float(&ads->ap);
		amp = &uamp;
		}
	else
		{
		ap_pop_float(&ads->ap);
		}
	if(ap_pop_word(&ads->ap)==TRUE)
		{
		uoffset = ap_pop_float(&ads->ap);
		offset = &uoffset;
		}
	else
		{
		ap_pop_float(&ads->ap);
		}
		
	if(ap_pop_word(&ads->ap)==TRUE)
		trigger = ap_pop_word(&ads->ap);
	else
		ap_pop_word(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		filter = ap_pop_float(&ads->ap);
	else
		ap_pop_float(&ads->ap);
	if(ap_pop_word(&ads->ap)==TRUE)
		clock_period = ap_pop_float(&ads->ap);
	else
		ap_pop_float(&ads->ap);
	
	noscale = ap_pop_word(&ads->ap);
	if(samples_out < samples_in + sizeof(AWS_PRESCALE_HEADER)/sizeof(WORD))
		return(AWS_PRESCALE_ARRAY_BAD_DIM);

        if (acs->hw == AWS2000)
            {
            if ( samples_in < AWS2K_DFLT_MIN_WAV_PTS )
                return(AWS_2K_NOT_ENUF_PTS);
            else if( samples_in % 32 )
                return(AWS_2K_MOD32_PTS);
            }
        
	sts = xprescale(in, out, samples_in, amp, offset,
				trigger, filter, clock_period, noscale);
		
	return(sts);
	}




static WORD ap_pop_word(WORD **ap)
	{
	WORD *ptr = (WORD*)*ap;
        WORD i;
        /* I believe that data in action packet are currently aligned on 2 bytes
           (WORD) boundary.  So it is safe to directly dereference the ap
           pointer. If not, we might need to call alignGetWord(). -phud */
	i = *ptr++;
	*ap =(WORD*)ptr;
	return(i);
	}


static LWORD ap_pop_lword(WORD **ap)
  {
  LWORD *ptr = (CAST_OK LWORD*)*ap;
        LWORD i;
        /* conditional check on the alignment of ap */
        if ((uintptr_t)ptr & 0x3)   /* if not lword aligned */
            i = alignGetLong(ptr++);
        else   /* lword aligned */
            i = *ptr++;

  *ap =(WORD*)ptr;
  return(i);
  }

PRIVATE void* ap_pop_ptr(WORD **ap)
  {
  void* *ptr = (CAST_OK void**)*ap;
        void* i;
        /* conditional check on the alignment of ap */
        if ((uintptr_t)ptr & 0x3)   /* if not lword aligned */
            i = alignGetPtr(ptr++);
        else   /* lword aligned */
            i = *ptr++;

  *ap =(WORD*)ptr;
  return(i);
  }


static FLOAT ap_pop_float(WORD **ap)
	{
	FLOAT *ptr = (CAST_OK FLOAT*)*ap;
        FLOAT i;

        /* conditional check on the alignment of ap */
        if ((uintptr_t)ptr & 0x3)   /* if not lword aligned */
            i = alignGetFloat(ptr++);
        else  /* lword aligned */
            i = *ptr++;

	*ap =(WORD*)ptr;
	return(i);
	}


static VOID ap_pop_string(WORD **ap, TEXT *buf)
	{
	WORD *vd_data = (WORD*)*ap;
	void* *lptr;
	BYTE *bptr;
	STRING *sptr;

	if(*vd_data++)/*ap holds string addr*/
		{
                lptr = (CAST_OK void* *)vd_data;
                    
                if ((uintptr_t)lptr & 0x3)   /* if not lword aligned */
                    ltx2c_string((STRING*)alignGetPtr(lptr),buf);
                else                     /* lword aligned */
                    ltx2c_string((STRING*)*lptr,buf);
                
		lptr++;
		*ap =(WORD*)lptr;
		}
	else /*ap holds string*/
		{
		bptr = (BYTE *)vd_data;
		sptr = (STRING *)vd_data;
		ltx2c_string(sptr,buf);
		/*increment data to end of str: 2 size bytes plus the */
		/*number of bytes in the str rounded up to an even number */
		bptr += 2 +((sptr->len & 1) ? sptr->len + 1: sptr->len);
		*ap =(WORD*)bptr;
		}
	}


static VOID ap_pop_fast_addr_str(WORD **ap, TEXT *buf)
	{
	WORD *vd_data = (WORD*)*ap;
	void* *lptr;
	BYTE *bptr;
	STRING *sptr;

	if(*vd_data++)/*ap holds string addr*/
		{
		lptr = (CAST_OK void* *)vd_data;

                if ((uintptr_t)lptr & 0x3)   /* if not lword aligned */
                    ltx2c_string((STRING*)alignGetPtr(lptr),buf);
                else                     /* lword aligned */
                    ltx2c_string((STRING*)*lptr,buf);

		lptr++;
		lptr++; /*skip passed dummy zeros*/
		*ap =(WORD*)lptr;
		}
	else /*ap holds string*/
		{
		bptr = (BYTE *)vd_data;
		sptr = (STRING *)vd_data;
		ltx2c_string(sptr,buf);
		/*increment data to end of str: 2 size bytes plus the */
		/*number of bytes in the str rounded up to an even number */
		bptr += 2 +((sptr->len & 1) ? sptr->len + 1: sptr->len);
		*ap =(WORD*)bptr;
		}
	}

VOID get_uwave_stats(FLOAT *in, LWORD usamples,
                            FLOAT *amp, FLOAT *uamp,
                            FLOAT *offset, FLOAT *uoffset,
                            WORD nscl)
    {
    FLOAT max, min;
    FLOAT samp,soffset;

    if (!uoffset || !uamp)
        {
	max_min(in, usamples, &max, &min);

        if (!nscl)
            {
            samp    = ( max - min ) / 2;
      
            if ( samp < 0.0 )
                samp = - samp;
            if ( samp < 1e-4 )
                samp = 1.0;
    
            soffset = ( max + min ) / 2;	 
            }
        else
            {
            samp    = 1.0;
            soffset = 0.0;
            }
        }
    
    if( uamp )
        *amp = correct_amp( *uamp );
    else
        *amp = correct_amp( samp );
        

    if( uoffset )
        *offset  = correct_offset( *uoffset );
    else
        *offset  = correct_offset( soffset );
    }




/*-h-  LWORD aws_set_clock_ref(DEV_ENT *dev)
 *
 *  DEV_ENT *dev - pointer to aws device entry which
 *                 holds a pointer the aws data_space.
 * 
 *  Returns:  LWORD aws status code.
 *
 *  This function process an action packet of the form:
 *  
 *  [ WORD op      ]
 *  [ WORD clk_ref ]<-ap
 *  [ WORD EOAP    ]
 *
 *  This function sets the clock reference of the aws.
 *  The function assumes dev->data_space->ap points to 
 *  clk_ref in the above action packet.  The function 
 *  pops the WORD off the ap and calls set_clk_src().
 */ 
static LWORD aws_set_clock_ref(DEV_ENT *dev)
	{
	AWS_DATA_SPACE *ads = (CAST_OK AWS_DATA_SPACE *)(dev->data_space); 
	AWS_DATA *ad = &ads->aws_data[ads->act_head];
	AWS_STATE *acs = ad->acs[ad->act_aws];
	WORD clk_ref;
	LWORD sts;
    
	/* get data from action packet */
	clk_ref = ap_pop_word(&ads->ap);
	
        if (acs->hw != AWS2000)
            sts = STS_OK; /* leave it be on an AWS1000 */
        else
            sts = aws_set_2k_clk_ref(acs, clk_ref);

	return(sts);
	}
