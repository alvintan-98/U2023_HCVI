/*******************************************************************************
**  tmu_plus_stmts.c - Parser for LTX2 TMU test statements. 
**
**      Copyright 1988-1995, LTX Corporation, Westwood, MA  
**
** REVISION HISTORY:
**
**  00-04-03    aday    Changes so that CTMUX shares some syntax
**  97-09-01    ctucker Changed the 'set tmu plus start level <f>,
**              stop level <f>' to accept just a a start ot stop level
**              instead of requiring both.
**  97-05-16    ctucker Added 'read tmu plus internal/external cal ...'
**  97-01-24    jtao    Added tmu plus instuctions.                       
**  96-12-16    ken     Added tmu plus gpib instructions.
*/
#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/tmu_fcttab.h"
#include "include/tmuplus_opcodes.h"
#include "include/tmux_ops.h"
#include "include/pm_opcodes.h" 
#include "include/pm_defs.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/heap.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/dp_subs.h"
#include "include/t_stmts_util.h"
#include "include/statement.h"
#include "include/gpib_cmds.h"
#include "include/tmu_plus_stmts.h"


/*-h-   VOID tmu_p_conn_stmts (s) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "connect..." test statement and returns it                    :
**                                                                             :
**.............................................................................:
*/

#define MUXED_CHAN1 "chan1"
#define MUXED_CHAN2 "chan2"
#define MUXED_CHAN3 "chan3"
#define MISSING_CHAN "'chan1', 'chan2' or 'chan3'"

#define INPUT1 "input1"
#define INPUT2 "input2"
#define MISSING_INPUT "'input1' or 'input2'"

VOID tmu_p_conn_stmts (STMT    *s)
{
    FP_LIST *fp_connection = NULL;
    WORD connection;

  
  
    /*parse arm connection*/
    if (found_id ("arm1"))
	{
	need (K_TO);
	if (found_id ("gnd"))
	    connection = TMUPLUS_ARM1_2_GND;
	else
	    {
	    need_id ("muxed");
	    if (found_id (MUXED_CHAN1))
		connection = TMUPLUS_ARM1_2_MUXED1;
	    else if (found_id (MUXED_CHAN2))
		connection = TMUPLUS_ARM1_2_MUXED2;
	    else if (found_id (MUXED_CHAN3))
		connection = TMUPLUS_ARM1_2_MUXED3;
	    else  /* HAS to be chan1, chan2 or chan3, so exit with error */
		{
		p_error(MISSING_TOK, cur_lex_txt(get_tok()),MISSING_CHAN);
		return;
		}
	    }
	}    
    else if (found_id ("arm2"))
	{
	need (K_TO);
	if (found_id ("gnd"))
	    connection = TMUPLUS_ARM2_2_GND;
	else
	    {	
	    need_id ("muxed");
	    if (found_id (MUXED_CHAN1))
		connection = TMUPLUS_ARM2_2_MUXED1;
	    else if (found_id (MUXED_CHAN2))
		connection = TMUPLUS_ARM2_2_MUXED2;
	    else if (found_id (MUXED_CHAN3))
		connection = TMUPLUS_ARM2_2_MUXED3;
	    else  /* HAS to be chan1, chan2 or chan3, so exit with error */
		{
		p_error(MISSING_TOK, cur_lex_txt(get_tok()), MISSING_CHAN);
		return;
		}
	    }
	}
    /*parse input connection */
    else if (found_id (INPUT1))
	{
	need (K_TO);

	if (found_id ("muxed"))
	    {
	    need_id ("chan");    
	    connection = TMUPLUS_CH1_2_MUXED1;
	    }
	else if (found_id ("wideband"))
	    {
            need_id ("chan");  
	    connection = TMUPLUS_CH1_2_DIRECT1;
	    }
	else if (found_id ("cal"))
	    {
	    connection = TMUPLUS_CH1_2_CAL;
	    }
	else if (found_id ("gnd"))
	    {
	    connection = TMUPLUS_CH1_2_GND;
	    }	
	else 
	    {
	    p_error(MISSING_TOK, cur_lex_txt(get_tok()), 
		    "'muxed' or 'wideband'");
	    return;
	    }
	}
    else if (found_id (INPUT2))
	{
	need (K_TO);

	if (found_id ("muxed"))
	    {
	    if(found_id("chan"))
		connection = TMUPLUS_CH2_2_MUXED2;
	    else
		{
		need_id(MUXED_CHAN3);
		connection = TMUPLUS_CH2_2_MUXED3;
		}
	    }
	else if (found_id ("wideband"))
	    {
	    need_id ("chan");  
	    connection= TMUPLUS_CH2_2_DIRECT2;
	    }
	else if (found_id ("cal"))
	    {
	    connection = TMUPLUS_CH2_2_CAL;
	    }
	else if (found_id ("gnd"))
	    {
	    connection = TMUPLUS_CH2_2_GND;
	    }	
	else 
	    {
	    p_error(MISSING_TOK, cur_lex_txt(get_tok()), 
		    "'muxed' or 'wideband'");
	    return;
	    }
	}
    else
	{
	p_error(MISSING_TOK, cur_lex_txt(get_tok()), 
		"'input1', 'input2', 'arm1' or 'arm2'");    
	return;
	}

    fp_connection = fill_wd_fp(TMU_PLUS_CONNECT,connection);        


	fill_ap_wrt (s, 3, fp_dev, fp_connection, fp_end);
}



/*-h-   VOID tmu_p_init_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "Init..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_init_stmts (STMT    *s)
{ 
    fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_GP_INIT, (E_LIST *)NULL), fp_end);
    return;
}


/*-h-   VOID tmu_p_lstn_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "listen..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_lstn_stmts (STMT    *s)
{ 
    LVAL        lval;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;

    need_id ("adr");

    el  = get_elist (word_typ);
    fp  = fill_fp (TMU_GP_LISTEN, el);
    fp1 = fill_fp (DEFAULT, (E_LIST *)NULL);

    if (found_id ("until"))
        {
        if (found (K_END))
            fp1 = fill_fp (EOI_FLAG, (E_LIST *)NULL);

        else    
            {
            need_id ("char");
            fp1 = fill_fp (EOS_CHARACTER, get_elist (word_typ));
            }
        }   

    else if (found (K_FOR))   
        {
        ell = get_elist (word_typ);
        if ((found_id ("bytes")) || (found_id ("byte")))
            fp1 = fill_fp (COUNT_BYTES, ell);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }

    else
        fp1 = fill_fp (DEFAULT, (E_LIST *)NULL);

    need_id ("into");
    get_lval (&string_typ, &lval, DEFAULT_TC);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_STRING, 4, &lval);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
}

#define UPPER "upper"
#define LOWER "lower"
#define PEAK "peak"
#define FLAT "flat"

/*-h-   VOID tmu_p_read_stmts (s,t) ..........................................
**                                                                           :
**      STMT        *s          - the statement that is parsed               :
**                                                                           :
**      Parses a "READ..." test statement and returns it                     :
**                                                                           :
**...........................................................................:
*/
VOID tmu_p_read_stmts (STMT    *s, LEX_VAL, BOOL ctmux )
{ 
    LVAL     lval;
    LVAL     lval1;
    FP_LIST  *fp = NULL;
    WORD opcode = 0;
    
    if( ! ctmux && found(K_GPIB) )
	{
		fp = fill_fp (TMU_GP_RD_SRQ, (E_LIST *)NULL);
		need (K_GPIB);
		need_id ("srq");
		need_id ("status");
		need_id ("into");
		get_lval (&word_typ, &lval, DEFAULT_TC);
		s->cont = new_stmt();

		fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
		fill_ap_wrt (s, 3, fp_dev, fp, fp_end);

		return;
	}
/* 	read tmu plus | input1 | | upper | | peak | into <float>  */
/*                | input2 | | lower | | flat | */
	else if(found_id(INPUT1))
		{
		if(found_id(UPPER))
			{
			if(found_id(PEAK))
				{
				opcode = TMU_PLUS_INPUT1_HIGH_PEAK;
				}
			else if(found_id(FLAT))
				{
				opcode = TMU_PLUS_INPUT1_HIGH_FLAT;
				}
			}
		else if(found_id(LOWER))
			{
			if(found_id(PEAK))
				{
				opcode = TMU_PLUS_INPUT1_LOW_PEAK;
				}
			else if(found_id(FLAT))
				{
				opcode = TMU_PLUS_INPUT1_LOW_FLAT;
				}
			}
		}
	else if(found_id(INPUT2))
		{
		if(found_id(UPPER))
			{
			if(found_id(PEAK))
				{
				opcode = TMU_PLUS_INPUT2_HIGH_PEAK;
				}
			else if(found_id(FLAT))
				{
				opcode = TMU_PLUS_INPUT2_HIGH_FLAT;
				}
			}
		else if(found_id(LOWER))
			{
			if(found_id(PEAK))
				{
				opcode = TMU_PLUS_INPUT2_LOW_PEAK;
				}
			else if(found_id(FLAT))
				{
				opcode = TMU_PLUS_INPUT2_LOW_FLAT;
				}
			}
		}
	
	else if(found_id("time"))
		{
		if(found_id("maximum"))
			{
			opcode = TMU_PLUS_GET_TIME_MAX; 
			}
		else if(found_id("minimum"))
			{
			opcode = TMU_PLUS_GET_TIME_MIN; 
			}
		else if(found_id("range"))
			{
			opcode = TMU_PLUS_GET_TIME_RANGE; 
			}
		else if(found_id("average"))
			{
			opcode = TMU_PLUS_GET_TIME_AVE; 
			}
		else if(found_id("std"))
			{
			need_id("dev");
			opcode = TMU_PLUS_GET_TIME_STD_DEV; 
			}
        else if (found_id("data"))
			{
			need_id("into");
			get_lval (&flt_array_typ, &lval, SCALAR);
			s->cont = new_stmt();
			fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (FLOAT), &lval);
			fp = fill_fp(TMU_PLUS_GET_TIME_DATA, (E_LIST *)NULL);
			fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
			return;
			}
		else
			{
			p_error (MISSING_TOK, cur_lex_txt(get_tok()),
		     "'minimum','maximum','std','range','average', or 'data'");
			}
		}

    else if(found_id("strobed"))
		{
		need_id("voltage");
		if(found_id("maximum"))
			{
			opcode = TMU_PLUS_GET_VOLTAGE_MAX; 
			}
		else if(found_id("minimum"))
			{
			opcode = TMU_PLUS_GET_VOLTAGE_MIN; 
			}
		else if(found_id("average"))
			{
			opcode = TMU_PLUS_GET_VOLTAGE_AVE; 
			}
		else if(found_id("std"))
			{
			need_id("dev");
			opcode = TMU_PLUS_GET_VOLTAGE_STD_DEV; 
			}
		else if(found_id("data"))
			{
			need_id("into");
			get_lval (&flt_array_typ, &lval, SCALAR);
			s->cont = new_stmt();
			fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (FLOAT), &lval);
			fp = fill_fp(TMU_PLUS_GET_VOLTAGE_DATA, (E_LIST *)NULL);
			fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
			return;
			}
		else
			{
			p_error (MISSING_TOK, cur_lex_txt(get_tok()),
					 "'minimum', 'maximum','std','average', or 'data'");
			}
	  
		}
    else if(found_id("sample"))
		{
		need_id("count");
	need_id("into");
	get_lval (&long_typ, &lval, DEFAULT_TC);
	s->cont = new_stmt();
	fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(long), &lval);
	fp = fill_fp(TMU_PLUS_GET_SAMPLE_COUNT, (E_LIST *)NULL);
	fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
	return;
	}

    else if (found_id("uncalibrated"))
		{
		need_id("time");
		need_id("data");
		need_id("into");
		get_lval (&flt_array_typ, &lval, SCALAR);
		s->cont = new_stmt();
		fill_ap_rd (s->cont, RD_PACKED_ARRAY, sizeof (FLOAT), &lval);
		fp = fill_fp(TMU_PLUS_GET_UNCAL_TIME_DATA, (E_LIST *)NULL);
		if(found_id("calibration"))
			{
			need_id("offset");
			need_id("into");
			get_lval (&float_typ, &lval1, SCALAR);
			s->cont = new_stmt();
			fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(FLOAT), &lval1);
			}
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		return;
		}
	else if(found_id("internal"))
		{
		need_id("cal");
		need_id("status");
			need_id("into");
		get_lval (&int_typ, &lval, DEFAULT_TC);
		s->cont = new_stmt();
		fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(INT), &lval);
		fp = fill_fp(TMU_PLUS_GET_INT_CAL_STS, (E_LIST *)NULL);
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		return;
		}
	else if(found_id("external"))
		{
		need_id("cal");
		need_id("status");
		need_id("into");
		get_lval (&int_typ, &lval, DEFAULT_TC);
		s->cont = new_stmt();
		fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(INT), &lval);
		fp = fill_fp(TMU_PLUS_GET_EXT_CAL_STS, (E_LIST *)NULL);
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		return;
		}
    else
		{
		p_error (MISSING_TOK, cur_lex_txt(get_tok()),
				 "'strobed', ' sample', 'time' or 'uncalibrated'");
		}
    need_id("into");
    get_lval (&float_typ, &lval, DEFAULT_TC);
    s->cont = new_stmt();
    fill_ap_rd (s->cont, RD_SINGLE_VAL, sizeof(FLOAT), &lval);
    fp = fill_fp(opcode, (E_LIST *)NULL);
    fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
    return;
}


/*-h-   VOID tmu_p_send_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "Send..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_send_stmts (STMT    *s)
{ 
    LEX_VAL     t;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;

    need (K_GPIB);
    
    if (found_id ("untalk"))
        {
        need_id ("unlisten");
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_GP_UNT_UNL, (E_LIST *)NULL), fp_end);
        }
       
    else if (found_id ("trigger"))      
        {
        need (K_TO);
        need_id ("adr");
        ell = el = get_elist (word_typ);

        while ((t = get_tok ()) == O_COMMA)
            ell = (ell->next = get_elist (word_typ));

        ell->next = 0;
        back_tok (t);   

        fp  = fill_fp (TMU_GP_TRIGGER, el);
        fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
        fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
        }

    else if (found_id ("device"))      
        {
        need (K_CLEAR);
        if (found (K_TO))
            {
            need_id ("adr");
            ell = el = get_elist (word_typ);

            while ((t = get_tok ()) == O_COMMA)
                ell = (ell->next = get_elist (word_typ));

            ell->next = 0;
            back_tok (t);   

            fp  = fill_fp (TMU_GP_SDCL, el);
            fp1 = fill_fp (GP_EOL, (E_LIST *)NULL);
            fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);
            }

        else   
            fill_ap_wrt (s, 3, fp_dev, fill_fp (TMU_GP_DCL, (E_LIST *)NULL),  fp_end);
        }

    return;
}


/*-h-   VOID time_measure()
 *
 *  This function is called only in tmu_p_set_stmts().
 *
 */
void time_measure (STMT *s, FP_LIST *fp_arr[], WORD fp_no )
{
	WORD filter = FALSE;

    if (found_id("sample"))
		{
		need_id ("size");
		fp_arr[fp_no++] = fill_fp (TMU_PLUS_SAMPLE_SIZE, get_elist (long_typ));
		if(found_id("ignore"))
			{
			need_id("above");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_FILTER_MAX, get_elist (float_typ));
			need_id("below");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_FILTER_MIN, get_elist (float_typ));
			filter = TRUE;
			}
		if(found (K_START))
			{
			need_id("count");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_START_COUNT, get_elist (word_typ));
			need (K_STOP);
			need_id("count");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_STOP_COUNT, get_elist (word_typ));
			}
		fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_FILTER,filter);
		fp_arr[fp_no++] = fp_end;
		filla_ap_wrt (s, fp_no, fp_arr);
		return;
		}
    else if(found_id("ignore"))
		{
		need_id("above");
		fp_arr[fp_no++] = fill_fp (TMU_PLUS_FILTER_MAX, get_elist (float_typ));
		need_id("below");
		fp_arr[fp_no++] = fill_fp (TMU_PLUS_FILTER_MIN, get_elist (float_typ));
		filter = TRUE;
		if(found (K_START))
	    {
			need_id("count");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_START_COUNT, get_elist (word_typ));
			need (K_STOP);
			need_id("count");
			fp_arr[fp_no++] = fill_fp (TMU_PLUS_STOP_COUNT, get_elist (word_typ));
	    }
		fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_FILTER,filter);
		fp_arr[fp_no++] = fp_end;
		filla_ap_wrt (s, fp_no, fp_arr);
		return;
	}
    else if(found (K_START))
	{
		need_id("count");
		fp_arr[fp_no++] = fill_fp (TMU_PLUS_START_COUNT, get_elist (word_typ));
		need (K_STOP);
		need_id("count");
		fp_arr[fp_no++] = fill_fp (TMU_PLUS_STOP_COUNT, get_elist (word_typ));
		fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_FILTER,filter);
		fp_arr[fp_no++] = fp_end;
		filla_ap_wrt (s, fp_no, fp_arr);
		return;	
	}
    else
	{
		fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_FILTER,filter);
		fp_arr[fp_no++] = fp_end;
		filla_ap_wrt (s, fp_no, fp_arr);
		return;
	}
}

/*-h-   VOID tmu_p_set_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "set..." test statement and returns it                        :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_set_stmts (STMT    *s, BOOL ctmux )
{ 
    E_LIST  *el = NULL;
    FP_LIST *fp_chan;
    FP_LIST *fp_start = NULL;
    FP_LIST *fp_stop = NULL;
    FP_LIST *fp_step = NULL;
    FP_LIST *fp = NULL;
    FP_LIST *fp_arr[10];
	FP_LIST *fp_pulse = NULL;
	FP_LIST *fp_start_level = NULL;
    FP_LIST *fp_stop_level = NULL;
    FP_LIST	*fp_default_levels = NULL;
    WORD    fp_no = 0;
    WORD    seq = 0;
    WORD    chan_id = 0;
    FLOAT   maximum_timeout = 0.0;
    WORD    measure = 0;
    WORD    osc = 0;
	E_LIST      *el_level;

    fp_arr[fp_no++] = fp_dev;
    
    /*parse set level*/
    if(found_id("level")||found_id("levels"))
	{
		need (K_TO);
		need_id("muxed");
		need_id("chan");
		need_id("default");
		fp_default_levels = fill_fp (TMU_PLUS_SET_DEFAULT_LEVELS, NULL);
		fill_ap_wrt (s, 3, fp_dev, fp_default_levels, fp_end);
		return;
	}
    if(found(K_START))
	{
		need_id ("level");
		need (K_TO);
		el_level = get_elist (float_typ);
		fp_start_level = fill_fp (TMU_PLUS_START_LEVEL, el_level);
		if(found(O_COMMA))
			{
			need (K_STOP);
			need_id ("level");
			need (K_TO);
			el_level = get_elist (float_typ);
			fp_stop_level = fill_fp (TMU_PLUS_STOP_LEVEL, el_level);
			fill_ap_wrt (s, 4, fp_dev,fp_start_level,fp_stop_level,fp_end);
			return;
			}
		else
			{
			fill_ap_wrt (s, 3, fp_dev,fp_start_level,fp_end);
			return;
			}
	}
    if(found(K_STOP))
	{
		need_id ("level");
		need (K_TO);
		el_level = get_elist (float_typ);
		fp_stop_level = fill_fp (TMU_PLUS_STOP_LEVEL, el_level);
		if(found(O_COMMA))
			{
			need (K_START);
			need_id ("level");
			need (K_TO);
			el_level = get_elist (float_typ);
			fp_start_level = fill_fp (TMU_PLUS_START_LEVEL, el_level);
			fill_ap_wrt (s, 4, fp_dev,fp_start_level,fp_stop_level,fp_end);
			return;
			}
		else
			{
			fill_ap_wrt (s, 3, fp_dev,fp_stop_level,fp_end);
			return;
			}
	}	
	if (found_id ("timeout"))
        {
		need (K_TO);
		fp = fill_fp (TMU_PLUS_SET_TIMEOUT, get_elist (float_typ));
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        return;
        }
    if ( ! ctmux && found_id ("muxed"))  /*set tmu plus muxed*/
	{
        if (found_id (MUXED_CHAN1))
			chan_id = TMUPLUS_MUXED1;
		else if (found_id (MUXED_CHAN2))
			chan_id = TMUPLUS_MUXED2;
		else if (found_id (MUXED_CHAN3))
			chan_id = TMUPLUS_MUXED3;
		else if (found_id ("chan"))
			{
			if (found_id ("osc"))
				{
				if(found_id("on"))
					osc = TMUPLUS_OSC_ON;
				else if(found_id("off"))
					osc = TMUPLUS_OSC_OFF;
				else
					p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'on' or'off'");	
				fp = fill_fp (TMU_PLUS_SET_OSC, fill_int_elist(ST_WORD, osc));
				}
			}
		else  
	    {
			p_error(MISSING_TOK, cur_lex_txt(get_tok()), MISSING_CHAN);
			return;
	    }
		E_LIST *el_chan = NULL;
		el_chan = fill_int_elist(ST_WORD,chan_id);

		if(found_id("delay"))
	    {
			if(found_id("reg"))
			{
				need (K_TO);
				el_chan->next = get_elist (word_typ);
				fp = fill_fp (TMU_PLUS_SET_DELAY_REG, el_chan);
			}
			else
			{
				need (K_TO);
				el_chan->next = get_elist (float_typ);
				fp = fill_fp (TMU_PLUS_SET_MUXED_CHAN_DELAY, el_chan);
			}
	    }
	fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
	return;
	}

    need (K_TO);

	if(found_id("find"))
		{
		need(K_PULSE);
		if(found_id("peak"))
			fp_pulse = fill_wd_fp(TMU_PLUS_PULSE_TYPE, PULSE_FIND_PEAK);
		else if (found_id("flat"))
			fp_pulse = fill_wd_fp(TMU_PLUS_PULSE_TYPE, PULSE_FIND_FLAT);
		else
		p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'peak' or 'flat'");

				
		need_id("on");
		
		if(found_id(INPUT1))
			fp_chan = fill_wd_fp(TMU_PLUS_CHAN_ID,TMUPLUS_CHAN1);
		else if (found_id(INPUT2))
			fp_chan = fill_wd_fp(TMU_PLUS_CHAN_ID,TMUPLUS_CHAN2);
		else
			p_error(MISSING_TOK, cur_lex_txt(get_tok()),MISSING_INPUT);

		fill_ap_wrt(s, 5, fp_dev,fill_fp( TMU_PLUS_FIND_PULSE, NULL),
					fp_chan,fp_pulse,fp_end);
	    return;
		}
		
	
    if (found_id("maximum")) /* maximum timeout */
	{
		need_id("timeout");
		fp = fill_flt_fp (TMU_PLUS_SET_TIMEOUT, maximum_timeout);
        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        return;
	}
	
    /* Arming Mode */
    else if(found_id("auto"))
	{
		need_id("arm");
		fp = fill_wd_fp(TMU_PLUS_ARM_MODE, TMUPLUS_ARM_AUTO);
		if(found_id("on"))
	    {
			if(found(K_START))
			{
				seq = TMUPLUS_ARM_ON_START;
				if(found_id("first"))
					seq = TMUPLUS_ARM_START_FIRST;
				fill_ap_wrt(s, 4, fp_dev,fp, fill_wd_fp(TMU_PLUS_ARM_SEQ, seq), fp_end);
				return;
			}
			else if(found(K_STOP))
			{
				seq = TMUPLUS_ARM_ON_STOP;
				if(found_id("first"))
				   seq = TMUPLUS_ARM_STOP_FIRST;
				fill_ap_wrt(s, 4, fp_dev,fp, fill_wd_fp(TMU_PLUS_ARM_SEQ, seq), fp_end);
				return;
			}
			else
				p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'start', 'stop'");
		}
	
		fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
		return;
	}

    else if((found_id("ext"))||(found_id("external")))
	{ /*ext*/
		need_id("arm");
		fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM_MODE, TMUPLUS_ARM_EXTERNAL);
		need_id("using");
		if(found_id("arm1"))
	    {
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM_START_CHAN, TMUPLUS_ARM1);
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM_STOP_CHAN, TMUPLUS_ARM1);
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_CHAN, TMUPLUS_ARM1);
			if(found_id("pos"))
			{
				fp_arr[fp_no++]= fill_wd_fp(TMU_PLUS_ARM1_EDGE, TMUPLUS_POS);
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_EDGE, TMUPLUS_POS);
			}
			else if(found_id("neg"))
			{
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM1_EDGE, TMUPLUS_NEG);
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_EDGE, TMUPLUS_NEG);
			}
			else
				p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'pos', 'neg'");
	    }
		else if(found_id("arm2"))
	    {
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM_START_CHAN, TMUPLUS_ARM2);
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM_STOP_CHAN, TMUPLUS_ARM2);
			fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_CHAN, TMUPLUS_ARM2);
			if(found_id("pos"))
			{
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_ARM2_EDGE, TMUPLUS_POS);
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_EDGE, TMUPLUS_POS);
			}
			else if(found_id("neg"))
			{
				fp_arr[fp_no++]= fill_wd_fp(TMU_PLUS_ARM2_EDGE, TMUPLUS_NEG);
				fp_arr[fp_no++] = fill_wd_fp(TMU_PLUS_STROBE_V_ARM_EDGE, TMUPLUS_NEG);
			}
			else
				p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'pos', 'neg'");
	    }
		else
			p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'arm1', 'arm2'");
	
		if(found_id("slope"));
		if(found_id("on"))
	    {
			if(found(K_START))
			{
				seq = TMUPLUS_ARM_ON_START;
				if(found_id("first"))
					seq = TMUPLUS_ARM_START_FIRST;
			}
			else if(found(K_STOP))
			{
				seq = TMUPLUS_ARM_ON_STOP;
				if(found_id("first"))
				   seq = TMUPLUS_ARM_STOP_FIRST;
			}
			else
				p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'start', 'stop'");
	    
			fp_arr[fp_no++]= fill_wd_fp(TMU_PLUS_ARM_SEQ, seq);
			fp_arr[fp_no++]= fp_end;
			filla_ap_wrt(s, fp_no, fp_arr);
			return;
	    }
	fp_arr[fp_no++]= fp_end;
	filla_ap_wrt(s, fp_no, fp_arr);	
	return;
	}
 
    else if(found(K_MEASURE)) /*measure statement*/
	{

	/* Check for the voltage measure types.  */

		if (found_id ("voltage")|| found_id("voltages"))
	    {
			need_id("on");
			if (found_id (INPUT1))
				chan_id = 1;
			else if (found_id (INPUT2))
				chan_id = 2;
			else  /* HAS to be input1 or input2, so exit with error */
			{
				p_error(MISSING_TOK, cur_lex_txt(get_tok()),MISSING_INPUT);
				return;
			}
			fp_chan = fill_wd_fp(TMU_PLUS_CHAN_ID, chan_id);
			if(found_id("from"))
			{
				fp_start = fill_fp (TMU_PLUS_STROBE_V_START, get_elist (float_typ));
				need (K_TO);
				fp_stop = fill_fp (TMU_PLUS_STROBE_V_STOP, get_elist (float_typ));
				need  (K_BY);
				fp_step = fill_fp (TMU_PLUS_STROBE_V_STEP, get_elist (float_typ));
			}
			else if(found (K_AT))
			{
				el = get_elist(float_typ);
				fp_start = fill_fp(TMU_PLUS_STROBE_V_START,el);
				fp_stop = fill_fp(TMU_PLUS_STROBE_V_STOP,el);
				fp_stop = fill_fp(TMU_PLUS_STROBE_V_STEP,fill_flt_elist(ST_FLOAT,0.0));
			}
			fill_ap_wrt(s, 7, fp_dev,fill_fp( TMU_PLUS_MEAS_STROBE_V, NULL),
					fp_chan,fp_start,fp_stop,fp_step, fp_end);
			return;
	    }

		/* Check for the time measure types.  */
		else if (found_id ("time"))
	    {
			need_id("from");
			need_id(INPUT1);
			if(found_id("pos"))
			{
				if(found_id("slope"));
				need (K_TO);
				need_id(INPUT2);
				if(found_id("pos"))
				{
					if(found_id("slope"));
					measure = TPDHH; /* pos to pos */
				}
				else if(found_id("neg"))
				{
					if(found_id("slope"));
					measure = TPDHL;/* pos to neg */
				}
				else
				{
					p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pos' or 'neg'");
					return;
				}	    
			}
			else if(found_id("neg"))
			{
				if(found_id("slope"));
				need (K_TO);
				need_id(INPUT2);
				if(found_id("pos"))
				{
					if(found_id("slope"));
					measure = TPDLH; /* neg to pos */
				}
				else if(found_id("neg"))
				{
					if(found_id("slope"));
					measure = TPDLL;/* neg to neg */
				}
				else
				{
					p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pos' or 'neg'");
					return;
				}
			}
			else
			{
				p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pos' or 'neg'");
				return;
			}
	
			if(found_id("slope"));
			fp_arr[fp_no++] = fill_wd_fp (TMU_PLUS_MEAS_TIME, measure);
			time_measure(s, fp_arr, fp_no);
			return;
	    }

		else if (found_id ("period"))
			measure = PER;

		else if (found_id ("frequency"))
			measure = FREQ;

		else if (found_id("pos"))
	    {
			if (found (K_PULSE))
			{
				need_id ("width");
				measure = PWH;
			}
			else if (found_id ("transition"))
			{
				measure = TTH;
			}
			else
				p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pulse' or 'transition'");
		}
		else if (found_id("neg"))
	    {
			if (found (K_PULSE))
			{
				need_id ("width");
				measure = PWL;
			}
			else if (found_id ("transition"))
			{
				measure = TTL;
			}
			else
			p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pulse' or 'transition'");
	    }
		else
	    {
			p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'pos', 'neg','period','frequency', 'time' or 'voltage[s]'");
			return;
	    }    
		fp_arr[fp_no++] = fill_wd_fp (TMU_PLUS_MEAS_TIME, measure);
		need_id("on");
		if(found_id(INPUT1))
	    {
			chan_id = 1;
			fp_arr[fp_no++] = fill_wd_fp (TMU_PLUS_CHAN_ID, chan_id);
	    }
		else if(found_id(INPUT2))
	    {
			chan_id = 2;
			fp_arr[fp_no++] = fill_wd_fp (TMU_PLUS_CHAN_ID, chan_id);
	    }
		else
	    {
			p_error(MISSING_TOK, cur_lex_txt(get_tok()), MISSING_INPUT);
			return;
	    }
    	    
		time_measure(s, fp_arr, fp_no);
		return;
	}
    else
	{
	p_error(MISSING_TOK, cur_lex_txt(get_tok()), "'measure', 'ext', 'external', 'auto', 'gated' or 'maximum'");
	return;
	}
	
}




/*-h-   VOID tmu_p_talk_stmts (s) ................................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             :
**      Parses a "talk..." test statement and returns it                       :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_talk_stmts (STMT    *s)
{ 
    LEX_VAL     t;
    FP_LIST     *fp;
    FP_LIST     *fp1;
    E_LIST      *el;
    E_LIST      *ell;
    E_LIST      *elll;
    E_LIST      *elstr;


    need_id ("adr");
    ell = el = get_elist (word_typ);

    while ((t = get_tok ()) == O_COMMA)
        ell = (ell->next = get_elist (word_typ));

    ell->next = 0;
    back_tok (t);   
    need_id ("with");
    elstr = get_elist (string_typ);    

    if (elstr->expr->e_type != L_SCON)
        {
        ell             = fill_int_elist (ST_WORD, YES); 
        elstr->flags    = VD_DATA;
        }

    else   
        ell = fill_int_elist (ST_WORD, NO); 

    ell->next   = elstr;
    fp          = fill_fp (TMU_GP_TALK, el);

    if (found (K_END))
        elll = fill_int_elist (ST_WORD, GP_END);

    else
        elll = fill_int_elist (ST_WORD, GP_NO_END);

    elstr->next = elll;

    fp1         = fill_fp (GP_EOL, ell);
    fill_ap_wrt (s, 4, fp_dev, fp, fp1, fp_end);

    return;
}

/*-h-   VOID tmu_p_start_stmts (s) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             : 
**      Parses a "start tmu plus" test statement and returns it                :
**                                                                             :
**.............................................................................:
*/
void tmu_p_start_stmts(STMT *s)
{
	if(found_id("internal"))
		{
		need_id("cal");
		fill_ap_wrt(s, 3, fp_dev, fill_fp(TMU_PLUS_START_INT_CAL, (E_LIST *)NULL), fp_end);
		}
	else if (found_id("external"))
		{
		need_id("cal");
		fill_ap_wrt(s, 3, fp_dev, fill_fp(TMU_PLUS_START_EXT_CAL, (E_LIST *)NULL), fp_end);
		}
	else
		fill_ap_wrt(s, 3, fp_dev, fill_fp(TMU_PLUS_START, (E_LIST *)NULL), fp_end);

}

/*-h-   VOID tmu_p_load_stmts (s) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             : 
**      Parses a "load ..." test statement and returns it                      :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_load_stmts (STMT *s)
{
    FP_LIST *fp_state;
    
    need_id("state");
    fp_state = fill_fp(TMU_PLUS_LOAD_STATE, get_elist(word_typ));
    fill_ap_wrt(s, 3, fp_dev, fp_state, fp_end);
}
    

/*-h-   VOID tmu_p_store_stmts (s) .............................................
**                                                                             :
**      STMT        *s          - the statement that is parsed                 :
**                                                                             : 
**      Parses a "store..." test statement and returns it                      :
**                                                                             :
**.............................................................................:
*/
VOID tmu_p_store_stmts (STMT *s)
{
    FP_LIST *fp_state;
    
    need_id("state");
    fp_state = fill_fp(TMU_PLUS_STORE_STATE, get_elist(word_typ));
    fill_ap_wrt(s, 3, fp_dev, fp_state, fp_end);
}
    
VOID tmu_p_enable_stmts (STMT *s)
{
    FP_LIST *fp_gate = NULL;
	
	need(K_GATE);
	need_id("using");
	need_id("arm2");

	if((found_id("high"))||(found_id("hi")))
	    {
	    fp_gate = fill_wd_fp(TMU_PLUS_ARM_GATING,TMUPLUS_ARM_GATING_HI);
	    }
	else if((found_id("low"))||(found_id("lo")))
	    {
	    fp_gate = fill_wd_fp(TMU_PLUS_ARM_GATING, TMUPLUS_ARM_GATING_LO );
	    }
	else
	    {
	    p_error (MISSING_TOK, cur_lex_txt(get_tok()), "'high' or 'low'");
	    }
	fill_ap_wrt(s, 3, fp_dev, fp_gate, fp_end);
}



VOID tmu_p_disable_stmts (STMT *s)
{
    FP_LIST *fp_gate = NULL;

	need(K_GATE);
	fp_gate = fill_wd_fp(TMU_PLUS_ARM_GATING, TMUPLUS_ARM_GATING_OFF );
	fill_ap_wrt(s, 3, fp_dev, fp_gate, fp_end);
}


