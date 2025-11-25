/*
 * aws_stmts.c - Parser for LTX2 aws test statements. 
 *  
 *      Copyright 1995, LTX Corporation, Westwood, MA  
 *
 *
 *  REVISION HISTORY:
 *
 *	99-09-22  jrm(dlr)Added support for AWS2000 (Trigger level,differential,single ended)
 *  96-11-01  ctucker created file
 *  97-05-01  ctucker fixed missing perror in "load aws ..." if
 *                    user just typed "load aws" with nothing else
 *                    on the line the compiler would fall into off 
 *                    the face of the earth. 
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include "include/ltx_std.h"
#include "include/global_opcodes.h"
#include "include/cedsubs.h"
#include "include/subs.h" 
#include "include/t_stmts_util.h"
#include "include/ltx2.h"
#include "include/globals.h"
#include "include/ltx2_error.h"
#include "include/statement.h"
#include "include/aws_ops.h"
#include "include/tsc_subs.h"
#include "include/saps.h"
#include "include/aws_stmts.h"

/* aws set related functions */
PRIVATE E_LIST *get_clock_source(VOID);
PRIVATE E_LIST *get_trigger_mode(VOID);
PRIVATE E_LIST *get_waveform(VOID);
PRIVATE E_LIST *get_clock_ref(VOID);
E_LIST *get_load_param(VOID);
PRIVATE VOID set_aws_offset(STMT *s);
PRIVATE VOID set_aws_amplitude(STMT *s);
PRIVATE VOID set_aws_filter(STMT *s);
PRIVATE VOID set_aws_display(STMT *s);
PRIVATE VOID set_aws_clock_source(STMT *s);
PRIVATE VOID set_aws_int_clk_period(STMT *s);
PRIVATE VOID set_aws_trigger(STMT *s);
PRIVATE VOID set_aws_waveform(STMT *s);
PRIVATE E_LIST *get_aws_filter(VOID);
PRIVATE VOID set_aws_std_waveform_freq(STMT *s);
PRIVATE VOID set_aws_active_output(STMT *s);
PRIVATE VOID aws_set_ss_size (STMT *s);
PRIVATE VOID set_aws2k_clock_ref(STMT *s);
/* aws load functions */
PRIVATE VOID load_aws_waveform(STMT *s);
PRIVATE VOID aws_load_state (STMT *s);


/* fp_dev and fp_end are globals */

/* -h- VOID aws_set_statements(STMT *s)
 *
 *  This function parses aws set statements.
 */
EXPORT VOID aws_set_stmts(STMT *s)
{

  if (found_id("amplitude")||found_id("amp")) 
    {
      /* set aws amplitude to <float> */
      set_aws_amplitude(s);
    }      
  else if (found_id("offset"))
    {
      /* set aws offset to <float> */
      set_aws_offset(s);
    }      
  else if (found_id("trigger")||found_id("trig")) 
    {
      /* set aws trigger mode to ... */
      set_aws_trigger(s);
    }      
  else if (found_id("waveform"))
    {
      /* set aws waveform to ... */
      set_aws_waveform(s);
    }      
  else if (found_id("filter"))
    {
      /* set aws filter to ... */
      set_aws_filter(s);
    }
   else if (found(K_CLOCK))
    {
      if (found_id("ref") || found_id("reference"))
	{
	  set_aws2k_clock_ref(s);
	}
      else
	{
          /* set aws clock source to ... */
          set_aws_clock_source(s);
	}
    }
  else if (found_id("internal"))
    { 
      /* set aws internal clock rate to <float> */
      set_aws_int_clk_period(s);
    }
  else if (found_id("display")) 
    {
      /* set aws display ...*/
      set_aws_display(s);
    }
  else if (found_id("standard")||found_id("std")) 
    {
    /*set aws standard waveform frequency to ... */
	set_aws_std_waveform_freq(s);
    }
  else if (found_id("active"))
	  {
	  /* set aws active output to ... */
	  set_aws_active_output(s);
	  }
  else if (found_id("stored"))
	  {
	  /* set aws stored state size to ...*/
	  aws_set_ss_size(s);
	  }
  else
    {
      p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set aws...");
    }
return;
}
        
/* -h- E_LIST *get_clock_source(VOID)
 */
PRIVATE E_LIST *get_clock_source(VOID)
{
  E_LIST *el = NULL;
  if (found_id("internal"))
    {
      el = fill_int_elist(ST_WORD, CLOCK_SOURCE_INTERNAL);
    }
  else if (found_id("dp"))
    {
      if(need_id("master"))
        {
          if (need(K_CLOCK))
            {
              if (need_id("source2"))     
                {
                  el = fill_int_elist(ST_WORD, CLOCK_SOURCE_DP_SOURCE2);
                }
            }
        }
    }   
  else if (found_id("external"))
    {
      if(found_id("low"))
        {
          el = fill_int_elist(ST_WORD, CLOCK_SOURCE_EXT_LOW);
        }
      else if (found_id("high"))
        {
          el = fill_int_elist(ST_WORD, CLOCK_SOURCE_EXT_HIGH);
        }        
      else 
        {
          /*error expected high or low*/
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'high' or 'low'");
        }
    }
  else
    {
      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'internal', or 'dp master clock source2'");
    }
  return (el);
}


/* -h- E_LIST *get_trigger_mode(VIOD)
 *
 * This function parses the trigger mode statement and returns 
 * the corresponding trigger mode.  The function 
 * returns *el if trigger mode was one of the following,
 * otherwise it returns NULL.
 * Valid Trigger Modes:
 *  free run
 *  start low
 *  start high
 *  gated low
 *  gated high
 *  stop low
 *  stop high
 *  low to low
 *  high to high
 */
PRIVATE E_LIST *get_trigger_mode(VOID)
{
  E_LIST *el = NULL;

  if (found_id("free"))
	  {
	  need_id("run");
	  el = fill_int_elist(ST_WORD, TRIG_FREE_RUN);
	  }
  else if (found(K_START))
	  {
      if(found_id("low"))
		  {
          el = fill_int_elist(ST_WORD, TRIG_START_LOW);
		  }
      else if (found_id("high"))
		  {
          el = fill_int_elist(ST_WORD, TRIG_START_HIGH);
		  }        
      else 
		  {
          /*error expected high or low*/
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'high' or 'low'");
		  }
    }
  else if (found_id("gated"))
    {
      if(found_id("low"))
        {
          el = fill_int_elist(ST_WORD, TRIG_GATED_LOW);
        }
      else if (found_id("high"))
        {
          el = fill_int_elist(ST_WORD, TRIG_GATED_HIGH);
        }        
      else 
        {
          /*error expected high or low*/
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'high' or 'low'");
        }
    }
  else if (found(K_STOP))
    {
      if(found_id("low"))
        {
          el = fill_int_elist(ST_WORD, TRIG_STOP_LOW);
        }
      else if (found_id("high"))
        {
          el = fill_int_elist(ST_WORD, TRIG_STOP_HIGH);
        }        
      else 
        {
          /*error expected high or low*/
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'high' or 'low'");
        }
    }
  else if (found_id("high"))
    {
      need(K_TO);
      if(need_id("high"))
        {
          el = fill_int_elist(ST_WORD, TRIG_HIGH_TO_HIGH);
        }
    }
  else if (found_id("low"))
    {
      need(K_TO);
      if(need_id("low"))
        {
          el = fill_int_elist(ST_WORD, TRIG_LOW_TO_LOW);
        }
    }
  else
    {
      /*error expected a valid trigger*/
      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'free run', ...");
    }

  return(el);
}


/* -h- E_LIST *get_clock_ref(VOID)
 */
PRIVATE E_LIST *get_clock_ref(VOID)
{
  E_LIST *el = NULL;
  if (found_id("internal"))
    {
      el = fill_int_elist(ST_WORD, CLOCK_REF_INTERNAL);
    }

  else if (found_id("external"))
    {
      el = fill_int_elist(ST_WORD, CLOCK_REF_EXTERNAL);
    }
  else
    {
      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'internal', or 'external'");
    }
  return (el);
}


/* -h-  VOID set_aws_amplitude(STMT *s)
**
*/
PRIVATE VOID set_aws_amplitude(STMT *s)
{
  E_LIST *el;
  FP_LIST *fp;
  need(K_TO);
  el = get_elist (float_typ);
  fp = fill_fp( AWS_SET_AMPLITUDE, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}
	
PRIVATE VOID aws_set_ss_size (STMT *s)
	{
		E_LIST *el = NULL;
		FP_LIST *fp = NULL;
		need_id("state");
		need_id("size");
		need(K_TO);
        el  = get_elist(word_typ);
        fp  = fill_fp (AWS_ALLOT_SS, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }


PRIVATE VOID set_aws_active_output(STMT *s)
{
  E_LIST  *el  = NULL;
  E_LIST  *ell = NULL;
  FP_LIST *fp  = NULL;
  WORD     opt = AWS2K_SNGL_SE_X4 + 1;

  need_id("output");
  need(K_TO);
  if (found_id("a"))
	  {
	  el = fill_int_elist(ST_WORD, OUT_A);
	  }
  else if (found_id("b"))
	  {
	  el = fill_int_elist(ST_WORD, OUT_B);
	  }  
  else
	  {
	  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', or 'b'");
	  return;
	  }
  
  if (found_id("single"))
      {
      need_id("ended");
      if (found_id("X1"))
          opt = AWS2K_SNGL_SE_X1;
      else if (found_id("X4"))
          opt = AWS2K_SNGL_SE_X4;
      else
          {
          p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'X1', or 'X4'");
	  return;
          }
      }
  else if (found_id("differential"))
      {
      if (found_id("a"))
	  opt = AWS2K_SNGL_DIF_A;
      else if (found_id("b"))
	  opt = AWS2K_SNGL_DIF_B;
      else
          {
	  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'a', or 'b'");
	  return;
	  }
      }
  
  el->next = (ell = fill_int_elist(ST_WORD, opt));
  
  fp = fill_fp( AWS_SET_OUTPUT, el);
  
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
  return;
}


/* -h-  VOID set_aws_std_waveform_freq(STMT *s)
**
*/
PRIVATE VOID set_aws_std_waveform_freq(STMT *s)
	{
	E_LIST *el;
	FP_LIST *fp;
	need_id("waveform");
	if (found_id("freq")||found_id("frequency"))
		{
		need(K_TO);
		el = get_elist (float_typ);
		fp = fill_fp(AWS_SET_FREQUENCY, el);
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		}
	else
		{
		p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'freq', or 'frequency'");
		}
	}

/* -h-  VOID set_aws_offset(STMT *s)
**
*/
PRIVATE VOID set_aws_offset(STMT *s)
{  
  E_LIST *el;
  FP_LIST *fp;
  need(K_TO);
  el = get_elist (float_typ);
  fp = fill_fp( AWS_SET_OFFSET, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}

/* -h- E_LIST *get_aws_filter(VOID)
**
*/
PRIVATE E_LIST *get_aws_filter(VOID)
  {
  E_LIST *el;
  if (found_id("lp20m") | found_id("20Mhz"))
    {
	el = fill_flt_elist (ST_FLOAT,AWS_FILTER_20MHZ);
    }
  else if (found_id("lp2m") | found_id("2Mhz"))
    {
	el = fill_flt_elist (ST_FLOAT,AWS_FILTER_2MHZ);
    }
  else if (found_id("off"))
    {
	el = fill_flt_elist (ST_FLOAT,AWS_FILTER_NONE);
    }
  else if (found_id("lp200m"))
    {
	el = fill_flt_elist (ST_FLOAT,AWS_2K_FILTER_200MHZ);
    }
  else
    {
      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off', 'lp20m', or 'lp2m'");
    }      
  return(el);
  }

/* -h-  VOID set_aws_filter(STMT *s)
**
*/
PRIVATE VOID set_aws_filter(STMT *s)
{  
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;

  need(K_TO);
  el = get_aws_filter();
  fp = fill_fp( AWS_SET_FILTER, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
  
}

/* -h-  VOID set_aws_trigger(STMT *s)
**
*/
PRIVATE VOID set_aws_trigger(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
  WORD opcode;

  if (found_id ("level"))
      {
      need(K_TO);
      el = get_elist (float_typ);
      opcode = AWS_SET_TRIG_LVL;
      }
  else
      {
      need(K_MODE);
      need(K_TO);
      el = get_trigger_mode();
      opcode = AWS_SET_TRIGGER;
      }
  
  if(el)
    {
      fp = fill_fp(opcode, el);
      fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
    }
}

PRIVATE E_LIST *get_standard_waveform (VOID)
	{
	E_LIST *el= NULL;
  if (found_id("sine"))
    {
      el = fill_int_elist(ST_WORD, AWS_SSIN);
    }
  else if (found_id("triangle"))
    {
      el = fill_int_elist(ST_WORD, AWS_STRI);
    }
  else if (found_id("square"))
    {
      el = fill_int_elist(ST_WORD, AWS_SSQR);
    }
  return (el);
}

/* -h-  VOID set_aws_waveform(STMT *s)
**
*/
PRIVATE VOID set_aws_waveform(STMT *s)
	{
	E_LIST *el = NULL;
	E_LIST *el_vd_data= NULL;
	FP_LIST *fp = NULL;
	
	need(K_TO);
	if (found_id("user"))
		{
		if (need_id("waveform"))
			{
			el = get_elist(string_typ);
			if(el->expr->e_type == L_SCON)
				{
				el_vd_data = fill_int_elist(ST_WORD, FALSE);
				}
			else
				{
				el_vd_data = fill_int_elist(ST_WORD, TRUE);
				el->flags = VD_DATA;
				}
			el_vd_data->next = el;

			fp = fill_fp( AWS_SET_USER_WAVEFORM, el_vd_data);
			fill_ap_wrt(s, 3, fp_dev, fp, fp_end);    
			}
		}
	else 
		{
		el = get_standard_waveform();
		if (el)
			{ 
			fp = fill_fp( AWS_SET_STD_WAVEFORM, el);
			fill_ap_wrt(s, 3, fp_dev, fp, fp_end);   
			}
		else
			{
			p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'sine', 'square', 'triangle', or 'user waveform'");
			}
		}
	}



/* -h-  VOID set_aws_clock_source(STMT *s)
**
*/
PRIVATE VOID set_aws_clock_source(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
 
  need_id("source");
    
  need(K_TO);
  el = get_clock_source();
  if (el != NULL)
	  {
	  fp = fill_fp( AWS_SET_CLOCK_SOURCE, el);
	  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	  }
  
}


/* -h-  VOID set_aws_int_clk_period(STMT *s)
**
*/
PRIVATE VOID set_aws_int_clk_period(STMT *s)
	{
	E_LIST *el;
	FP_LIST *fp;
	
	need(K_CLOCK);
	need_id("period");
	
	need(K_TO);
	el = get_elist (float_typ);
	fp = fill_fp( AWS_SET_INT_CLK_PER, el);
	fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	}


/* -h-  VOID set_aws_display(STMT *s)
**
*/
PRIVATE VOID set_aws_display(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
  need(K_TO);
  if(found_id("on"))
	  {
      el = fill_int_elist(ST_WORD, TRUE);  /*an exprestion list with just a TRUE*/
      fp = fill_fp( AWS_SET_DISPLAY, el);
      fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	  }
  else if(found_id("off"))
	  {
      el = fill_int_elist(ST_WORD, FALSE); 
      fp = fill_fp( AWS_SET_DISPLAY, el);
      fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	  }
  else
	  {
      /*error need on or off*/
      p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'off'");
	  }
}

EXPORT VOID aws_load_stmts(STMT *s)
	{
	if(found_id ("state"))
		{
		aws_load_state (s);
		}
	else if (found_id("waveform"))
		{
		load_aws_waveform(s);
		}
	else
		{
		/*error need on or off*/
		p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'state' or 'waveform'");
		}
	}

PRIVATE VOID load_aws_waveform(STMT *s)
	{
	E_LIST *el_name = NULL;
	E_LIST *el_vd_data = NULL;
	E_LIST *el_data = NULL;
	E_LIST *el_param = NULL;	
	FP_LIST *fp = NULL;
	WORD op;
	
	/*get the name of the waveform*/
	el_name = get_elist(string_typ);
	if(el_name->expr->e_type == L_SCON)
		{
		el_vd_data = fill_int_elist(ST_WORD, FALSE);
		}
	else
		{
		el_vd_data = fill_int_elist(ST_WORD, TRUE);
		el_name->flags = FAST_ADDR_RB;
		}
	need_id("with");
	/*float array or prescaled data*/
	if(found_id("prescaled"))
		{
		need_id("data");
		el_data = get_elist(int_wrd_array_typ);
		op = AWS_LOAD_PRESCALED;
		}
	else
		{
		el_data = get_elist(flt_array_typ);
		op = AWS_LOAD_WITH_AMP_OFF;
		el_param = get_load_param();
		el_data->next = el_param;
		}
				
	
	/*force VD_DATA (indicates variable length data) for SAP*/
	el_data->flags = FAST_ADDR_RB;
	el_vd_data->next = el_name;
	el_name->next = el_data;

	fp = fill_fp(op, el_vd_data);
	tsc_build_write_ap(s,NULL,fp_dev,fp,fp_end);
	}


PRIVATE VOID aws_load_state (STMT *s)
		{
		E_LIST *el = NULL;
		FP_LIST *fp = NULL;
        el  = get_elist(word_typ);
        fp  = fill_fp (AWS_LOAD_SS, el);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }



EXPORT VOID aws_unload_stmts(STMT *s)
	{
	E_LIST *el = NULL;
	FP_LIST *fp = NULL;
	E_LIST *el_vd_data= NULL;
	need_id("waveform");
	if(found_id("all"))
		{
		need_id("waveforms");
		fp = fill_fp(AWS_UNLOAD_ALL_WAVEFORMS,el);
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		}
	else
		{
		/*get the name of the waveform*/
		el = get_elist(string_typ);
		
		if(el->expr->e_type == L_SCON)
			{
			el_vd_data = fill_int_elist(ST_WORD, FALSE);
			}
		else
			{
			el_vd_data = fill_int_elist(ST_WORD, TRUE);
			el->flags = VD_DATA;
			}
		el_vd_data->next = el;
		fp = fill_fp(AWS_UNLOAD_WAVEFORM, el_vd_data);
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		}
	}
/* -h-  VOID aws_init_stmts(STMT *s)
**
*/
EXPORT VOID aws_init_stmts(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
  fp = fill_fp( AWS_INIT_AWS, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}
/* -h-  VOID aws_start_stmts(STMT *s)
**
*/
EXPORT VOID aws_start_stmts(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
  fp = fill_fp( AWS_START_AWS, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}
/* -h-  VOID aws_stop_stmts(STMT *s)
**
*/
EXPORT VOID aws_stop_stmts(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
  fp = fill_fp( AWS_STOP_AWS, el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}

VOID aws_store_stmts (STMT *s)
    { 
    E_LIST  *el = NULL;
    FP_LIST *fp = NULL;

    need_id ("state");
    el  = get_elist (word_typ);
	fp  = fill_fp (AWS_STORE_SS, el);
	fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
    }




VOID aws_prescale_stmts(STMT *s)
	{
	E_LIST *el_data_in = NULL;
	E_LIST *el_data_out = NULL;
	E_LIST *el_param = NULL;
	FP_LIST *fp = NULL;
	WORD op = AWS_PRESCALE_WAVE_SCALE;
	need_id("waveform");
	/*get the data of waveform*/
	el_data_in = get_elist(flt_array_typ);

    need_id("into");

	el_data_out = get_elist(int_wrd_array_typ);
	
	el_param = get_load_param();
	el_data_out->next = el_param;
	op = AWS_PRESCALE_WAVE_USER_SCALE;
	
	/*force VD_DATA (indicates variable length data) for SAP*/
	el_data_in->flags =  FAST_ADDR_RB;
	el_data_out->flags = FAST_ADDR_RB;
	
	el_data_in->next = el_data_out;

	
	fp = fill_fp(op, el_data_in);
	fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	
	}
E_LIST *get_load_param(VOID)
	{
	E_LIST *amp_set = NULL;
	E_LIST *amp = NULL;
	E_LIST *offset_set = NULL;
	E_LIST *offset = NULL;
	E_LIST *trigger_set = NULL;
	E_LIST *trigger = NULL;
	E_LIST *filter_set = NULL;
	E_LIST *filter = NULL;
	E_LIST *clock_period_set = NULL;
	E_LIST *clock_period = NULL;
	E_LIST *no_scale = NULL;

	if(found_id("with"))
	   {
	   do
		   {
		   if(found_id("amp"))
			   {
			   if(amp_set==NULL)
				   {
				   amp_set = fill_int_elist(ST_WORD, TRUE);
				   amp = get_elist(float_typ);
				   
				   }
			   }
		   else if(found_id("offset"))
			   {
			   if(offset_set==NULL)
				   {
				   offset_set = fill_int_elist(ST_WORD, TRUE);
				   offset = get_elist(float_typ);
				   
				   }
			   }
		   else if(found_id("trigger"))
			   {
			   if(trigger_set==NULL)
				   {
				   trigger_set = fill_int_elist(ST_WORD, TRUE);
				   trigger = get_trigger_mode();
				   
				   }
			   }
		   else if(found_id("filter"))
			   {
			   if(filter_set == NULL)
				   {
				   filter_set = fill_int_elist(ST_WORD, TRUE);
				   filter = get_aws_filter();
				   
				   }
			   }
		   else if(found(K_CLOCK))
			   {
			   need_id("period");
			   if(clock_period_set == NULL)
				   {
				   clock_period_set = fill_int_elist(ST_WORD, TRUE);
				   clock_period = get_elist(float_typ);
				   
				   }
			   }
		   else if(found_id("no"))
			   {
			   need_id("scale");
			   if(no_scale == NULL)
				   {
				   no_scale = fill_int_elist(ST_WORD, TRUE);
				   }
			   }
		   
		   else
			   {
			   p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'amp', 'offset', 'trigger', 'filter', 'no scale' or 'clock period'");
			   }
		   }
	   while(found(O_COMMA));
	   }
	   

	   if(amp_set==NULL)
	   {
	   amp_set = fill_int_elist(ST_WORD, FALSE);
	   amp = fill_flt_elist (ST_FLOAT, 0.0);
	   }
	   if(offset_set==NULL)
	   {
		offset_set = fill_int_elist(ST_WORD, FALSE);
		offset = fill_flt_elist (ST_FLOAT, 0.0);
		}
    if(trigger_set==NULL)
		{
		trigger_set = fill_int_elist(ST_WORD, FALSE);	   
		trigger = fill_int_elist(ST_WORD, 0);
		}
	if(filter_set==NULL)
		{
		filter_set = fill_int_elist(ST_WORD, FALSE);
		filter = fill_flt_elist (ST_FLOAT, 0.0);
		}
	if(clock_period_set==NULL)
		{
		clock_period_set = fill_int_elist(ST_WORD, FALSE);
		clock_period = fill_flt_elist (ST_FLOAT, 0.0);
		}
	if(no_scale==NULL)
		{
		no_scale = fill_int_elist(ST_WORD, FALSE);
		}
	amp_set->next=amp;
	amp->next = offset_set;
	offset_set->next = offset;
	offset->next = trigger_set;
	trigger_set->next = trigger;
	trigger->next = filter_set;
	filter_set->next = filter;
	filter->next = clock_period_set;
	clock_period_set->next = clock_period;
	clock_period->next = no_scale;

	return(amp_set);

	}

/* -h-  VOID aws_stop_stmts(STMT *s)
**
*/
EXPORT VOID aws_read_stmts(STMT *s)
{
  LVAL lval;
  FP_LIST *fp = NULL;
  
  need_id("type");
  need_id("into");
  get_lval (&wd_array_typ, &lval, SCALAR);
  s->cont = new_stmt();
  fill_ap_rd (s->cont, RD_PACKED_ARRAY, 
			  sizeof(WORD), &lval);
  fp = fill_fp(AWS_TYPE, NULL);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
}


/* -h-  VOID set_aws2k_clock_ref(STMT *s)
**
*/
PRIVATE VOID set_aws2k_clock_ref(STMT *s)
{
  E_LIST *el = NULL;
  FP_LIST *fp = NULL;
 
  need(K_TO);
  
  el = get_clock_ref();

  fp = fill_fp( AWS_SET_CLOCK_REF , el);
  fill_ap_wrt(s, 3, fp_dev, fp, fp_end);

  
}
