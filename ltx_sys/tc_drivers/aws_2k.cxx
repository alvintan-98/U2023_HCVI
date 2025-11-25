
/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * aws_2000.c  
 * 
 * Revision History:
 *
 * 02-12-04 son      Alignment project: removed TCOS-related codes
 * 02-04-10 phud     Replaced #ifdef SUN_TCOS with a condition check
 *                   for data alignment.
 * 00-05-22 jlogan   added get_actual_freq() SPR LTXun08609
 * 00-01-20 dlr Added AWS200 Status display stuff.
 * 00-03-03 jlogan   added calc_2k_std_wave_clk_period
 * 99-09-22 dlr      Fixed various bugs and released.
 * 99-09-01	     jrm Created.
 *******************************************************************************
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/strlib.h"/*for strscan_b()*/
#include "include/status.h"
/*#include "include/tc_sts.h"*/
#include "include/tc_mm.h"        /*tcalloc()*/
#include "include/tc_runtimes.ph"  /*gen_fault()*/
#include "include/tm_alarm.h"
#include "include/aws_sts.blt.h"
#include "include/aws_limits.h"
#include "include/aws_ops.h"
/*#include "include/aws.h"*/
/*#include "aws.ph"*/
#include "aws_2k.ph"
#include "aws_common.ph"
#include "include/tc_pr.h"


#define AWS2K_OFF  0
#define AWS2K_ON   1
extern BOOL using_sim;

/* dlr changed the following error codes to sytem recognizable redefined in aws_faults.h   AWS_..... 
#define STS_2K_WARN   0x1
#define STS_2K_ERR    0x2
#define STS_2K_UNKN   0xfffffffc */ 

#define AWS2K_HI_T_BOUND 1000e-6         /* upper bound of allowable internal clk period */
#define AWS2K_LO_T_BOUND 0.0004167e-6    /* lower bound of allowable internal clk period */

#define POS_VAL(x) ((x) < 0.0 ? -(x) : (x))

/*--------------------------------------------------------------------------*/
/* defined structs                                                          */
/*--------------------------------------------------------------------------*/
typedef struct
{
    LWORD waveId; /* its wave id */
    LWORD points; /* number of points */
    WORD  waveTyp;/* type of wave */
}AWS_2K_WAVE;

typedef struct
{
    LWORD parmId;/* its parameter id */
    FLOAT atten_1;
    FLOAT atten_2;
    FLOAT offset_1;
    FLOAT offset_2;
}AWS_2K_RUN_PARM;

typedef struct
{
    LWORD waveId;/* its wave id */
    LWORD parmId;/* its parameter id */
    LWORD segmId;/* its segment id */
    WORD  loops;
}AWS_2K_SEGMENT;

typedef struct
{
    LWORD segmId;/* its segment id */
    LWORD seqcId;
    WORD  loopMode;
    /* WORD numSegs; / * for now only 1 segment per sequence * /
     * LWORD segmId[2K_MAX_SEGS];/ * an array of segment Id's * /
     */
}AWS_2K_SEQUENCE;




/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* local prototypes                                                         */
/*--------------------------------------------------------------------------*/
/* defs */
static LWORD def_2k_wvfrm(AWS_STATE *acs, AWS_2K_WAVE* wave, BYTE *data);/*WORD *data);*/
static LWORD def_2k_parms(AWS_STATE *acs, AWS_2K_RUN_PARM *parms);
static LWORD def_2k_segm (AWS_STATE *acs, AWS_2K_SEGMENT *segm);
static LWORD def_2k_seqc (AWS_STATE *acs, AWS_2K_SEQUENCE *seqc);
/* convert to string functions */
static INT   word2str( WORD  wordNum,TEXT *textPtr);
static INT  lword2str(LWORD lwordNum,TEXT *textPtr);
static INT  float2str(FLOAT floatNum,TEXT *textPtr);
static FLOAT parse_freq_reply(TEXT *textPtr);
static VOID add_2k_mode_bit(TEXT *textPtr);
/* check and strip reply funcs */
static LWORD chk_2k_rpl(TEXT *rpl);
static VOID  strip_2k_rpl(TEXT *rpl);
static VOID  error_2k(TEXT *rpl);
/* cross reference funcs */
static WORD  xref_aws_2k_std_wave(WORD wave);
static VOID  xref_aws_2k_trigger(WORD trigger, WORD *trigSrc, WORD *polarity, WORD *trigMode);
static WORD  xref_aws_2k_filter(FLOAT filter);
/* misc funcs */
static LWORD unload_2k_seqc(AWS_STATE *acs, LWORD seqcId);
/*static LWORD unload_2k_wvfrm(AWS_STATE *acs,STORED_WAVE *sw);*/
static LWORD setup_2k(AWS_STATE *acs, STORED_WAVE *sw);
static LWORD set_2k_direct_mode(AWS_STATE *acs, WORD on_off);
static LWORD reset_2k_direct_mode(AWS_STATE *acs);
static WORD  get_2k_load(AWS_STATE *acs);
static WORD  get_2k_mode(AWS_STATE *acs);
static FLOAT calc_2k_atten(AWS_STATE *acs, FLOAT amp);
static LWORD calc_2k_parms(AWS_STATE *acs, AWS_2K_RUN_PARM *runParm, FLOAT ampl, FLOAT oset);
static WORD get_actual_clk_freq(AWS_STATE *acs, WORD clk_src);

/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* initialization routines for aws2000                                      */
/*--------------------------------------------------------------------------*/
LWORD reset_aws_2k_hw (WORD gpib_addr, WORD lvl)
    {
    TEXT  cmd[EBUFLEN] = "10";/* ,3,1"; */   
    TEXT cmdrpl[EBUFLEN];
    TEXT *cmdptr = cmd + strlen(cmd);
    LWORD sts = STS_OK;

    cmdptr += word2str(lvl,cmdptr);
    /* cmdptr = cmd + strlen(cmd);*/
    add_2k_mode_bit(cmdptr);
    
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    
    if (!(sts = aws_write_gpib(gpib_addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        sts = aws_read_gpib(gpib_addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT);

    return(sts);
    }

LWORD init_aws_2k_hw (AWS_STATE *acs)
    {
#ifdef DEBUG_ON
    TEXT  cmd[EBUFLEN] = "1;50;42;52;44";
    /* "init; cmd_log_on; err_log_on; cmd2file_on; err2file_on" */
#else
    TEXT  cmd[EBUFLEN] = "1";
#endif
    TEXT cmdrpl[EBUFLEN];    
    LWORD sts = STS_OK;

    acs->hw = AWS2000;
    acs->load_50_ohm = YES;
    
    sts = aws_send_device_clear(acs->addr);
    if(sts!=STS_OK)
        return(sts);

    acs->sts = sts;
    acs->output = OUT_A;
    acs->trigger_level = STD_TRIGGER_LEVEL;
    acs->differential = AWS2K_SNGL_DIF_A;
    acs->w_mode = AWS_SSIN;
    acs->w_number = 0;
    acs->int_clock_period = STD_WAVE_INT_CLK_PER;
    acs->trigger_mode = STD_WAVE_DEFAULT_TRIG;
    acs->frequency = STD_WAVE_DEFAULT_FREQ;
    acs->clock_source = STD_WAVE_DEFAULT_CLOCK;
    acs->filter = STD_WAVE_DEFAULT_FILTER;
    acs->amplitude = STD_WAVE_DEFAULT_AMP;
    acs->offset = STD_WAVE_DEFAULT_OFFSET;
    acs->max_waves = AWS1000_MAX_WAVEFORMS;
    acs->direct = AWS2K_OFF;
    acs->req_freq_invalid = NO;

    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);

    return(sts);
   }

	
/* Add the set external ref in init aws */
LWORD aws_set_2k_clk_ref (AWS_STATE *acs, WORD clk_ref)
{
    TEXT  cmd[EBUFLEN] = "66";  
    TEXT cmdrpl[EBUFLEN];
    TEXT *cmdptr = cmd + strlen(cmd);
    LWORD sts = STS_OK;

   /*  add_2k_mode_bit(cmdptr);  jjl: removed so user can set int/ext clk ref */

    cmdptr += word2str(clk_ref,cmdptr);

    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT);

    if (!sts)
      acs->clock_ref = clk_ref;
    
    return(sts);
    }

LWORD init_aws_2k_ext_ref_per (AWS_STATE *acs, FLOAT period)
{
    TEXT  cmd[EBUFLEN] = "67";  
    TEXT cmdrpl[EBUFLEN];
    TEXT *cmdptr = cmd + strlen(cmd);
    LWORD sts = STS_OK;
 
 	cmdptr += float2str(period,cmdptr);
    /*cmdptr += word2str(lvl,cmdptr);*/
    /* cmdptr = cmd + strlen(cmd);*/
    /*add_2k_mode_bit(cmdptr);*/
    
        //#if ! defined( SUN_TCOS )
    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT);

    return(sts);
    }
/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* high level driver functions:
 */
LWORD set_2k_uwave(AWS_STATE *acs, TEXT *uname)
    {
    LWORD sts = STS_OK;
    STORED_WAVE *wave;

    if ((wave = find_sw(acs->sw, acs->max_waves, uname)))
        sts = setup_2k(acs,wave);
        /*if (!(sts = setup_2k(acs,wave)))
         *     sts = set_2k_sequence(acs,wave->sid);
         */
    else
        return(AWS_UNAME_NOT_FOUND);
    
    acs->sid = wave->sid;
    acs->sts = sts;
    return(sts);
    }

LWORD start_2k(AWS_STATE *acs, LWORD seqcNum)
    {
    LWORD sts = STS_OK;
    STORED_WAVE *wave;

/*     if ((wave = find_sw_by_id(acs->sw, acs->max_waves, seqcNum)))*/
    if (!(sts = set_2k_trig_mode(acs, acs->trigger_mode)))
        /*         *setup_2k(acs,wave)))
*/
            sts = set_2k_sequence(acs,seqcNum);
/*    else
//        return(AWS_UNAME_NOT_FOUND);
*/    
    acs->sts = sts;
    return(sts);
    }

static LWORD setup_2k(AWS_STATE *acs, STORED_WAVE *sw)
    {
    LWORD sts = STS_OK;

    if (!(sts = set_2k_clk_src(acs, sw->clock_source)))
        {
        acs->clock_source = sw->clock_source;
        if (sw->clock_source == CLOCK_SOURCE_INTERNAL)
            {
            if (!(sts = set_2k_internal_clk_T(acs, sw->clock_period)))
                acs->int_clock_period = sw->clock_period;
            else if (sts) return(sts);
            }
        }
    else if (sts) return(sts);
    if (!(sts = set_2k_trig_mode(acs, sw->trigger)))
        acs->trigger_mode = sw->trigger;
    else if (sts) return(sts);
    if (!(sts = set_2k_filter(acs, sw->filter)))/*, AWS_CHAN_BOTH)))/ * both channels 1 & 2 */
        acs->filter = sw->filter;
    else if (sts) return(sts);

    strcpy(acs->w_name, sw->uname);
    acs->amplitude = sw->amp;
    acs->offset = sw->offset;

    return(sts);
    }

LWORD load_2k_prescaled(AWS_STATE *acs, TEXT *seqName,
                               WORD *inWave, LWORD points,
                               FLOAT amp, FLOAT off, WORD trig,
                               FLOAT fltr, FLOAT clk_T)
    {
    LWORD  sts;
    LWORD  idx, pts = points;
    BYTE  *bwave;
    BYTE  *bwaveptr;
    WORD  *wwaveptr;
    AWS_2K_WAVE     wvfrm;
    AWS_2K_RUN_PARM parms;
    AWS_2K_SEGMENT  segm;
    AWS_2K_SEQUENCE seqc;
    STORED_WAVE    *sw;
    
    /* manage stored wave memory */
    acs->w_mode = AWS2K_USR_DEF;/*AWS_POLY_MODE;*/
    /* if a waveform exists by that name then unload it
     * and reuse the pointer to this record,
     * else return the first open record or NULL
     * check if table full
     */
    if((sts = unload_user_waveform(acs,seqName)))
        return(sts);
    else if (!(sw = get_sw(acs->sw,acs->max_waves)))
        return(AWS_NAME_TABLE_FULL);
    
    /* setup */
    if (!(sts = set_2k_internal_clk_T(acs, clk_T)))
        acs->int_clock_period = clk_T;
    else if (sts) return(sts);
    if (!(sts = set_2k_trig_mode(acs, trig)))
        acs->trigger_mode = trig;
    else if (sts) return(sts);
    if (!(sts = set_2k_filter(acs, fltr)))/*, AWS_CHAN_BOTH)))/ * both channels 1 & 2 */
        acs->filter = fltr;
    else if (sts) return(sts);

    /* get some storage */
    bwave = (BYTE *)MALLOC(points);/*(points*sizeof(BYTE)));*/
    if (!bwave)
        return(AWS_OUT_OF_MEMORY);

    /* set up pointers */
    bwaveptr = bwave;
    wwaveptr = inWave;
    
    for (idx=0; idx<pts; bwaveptr++,wwaveptr++,idx++)
        *bwaveptr = *((BYTE *)wwaveptr);
    
    /* load the waveform */
    wvfrm.points = points;
    if (!(sts = def_2k_wvfrm(acs,&wvfrm,bwave)))
        segm.waveId = wvfrm.waveId;
    else
        {
        FREE(bwave);
        return(sts);
        }
    /* free up the dyn-alloc-mem */
    FREE(bwave);
    
    /* define run parameters */
    if (!(sts = calc_2k_parms(acs, &parms, amp, off)))
        {
        if (!(sts = def_2k_parms(acs, &parms)))
            segm.parmId = parms.parmId;
        else
            return(sts);
        }
    else
        return(sts);
    
    /* define the segment */
    segm.loops = AWS2K_DFLT_SEGM_LOOPS;
    if (!(sts = def_2k_segm(acs,&segm)))
        seqc.segmId = segm.segmId;
    else
        return(sts);
    
    /* define the sequence */
    seqc.loopMode = AWS2K_DFLT_SEQC_LP_MODE;
    if (!(sts = def_2k_seqc(acs,&seqc)))
        {
        sw->wid = wvfrm.waveId;
        sw->sid = seqc.seqcId;
        /*sts =*/
        add_sw(sw,acs->max_waves,seqName,points,amp,off,trig,fltr,clk_T,acs->clock_source);
        }
    else
        return(sts);

    /* unload current sequence("waveform") */
    if (acs->sid)
        sts = unload_2k_seqc(acs,acs->sid);
            
    strcpy(acs->w_name, seqName);
    acs->w_number++;
    acs->sid          = sw->sid;
    acs->offset       = sw->offset;
    acs->amplitude    = sw->amp;

    return(sts);
    }

LWORD load_2k_uwave(AWS_STATE *acs, TEXT *seqName,
                           FLOAT *inWave, LWORD points,
                           FLOAT *Uamp, FLOAT *Uoff, WORD trig,
                           FLOAT fltr, FLOAT clk_T, WORD noscale)
    {
    LWORD  sts;
    LWORD  idx, pts = points;
    FLOAT  wave_amp, wave_off;
    FLOAT *fwave;
    FLOAT *fwaveptr = inWave;
    BYTE  *wwave;
    BYTE  *wwaveptr;
    
    AWS_2K_WAVE     wvfrm;
    AWS_2K_RUN_PARM parms;
    AWS_2K_SEGMENT  segm;
    AWS_2K_SEQUENCE seqc;
    STORED_WAVE    *sw;
    
    WORD   dummy;
    WORD  *dummy_ptr;
    FLOAT  dummy_flt;


    if ( pts < 512 )
        return(AWS_2K_NOT_ENUF_PTS);
    else if( pts % 32 )
        return(AWS_2K_MOD32_PTS);
    
    /* manage stored wave memory */
    acs->w_mode = AWS2K_USR_DEF;/*AWS_POLY_MODE;*/
    /* if a waveform exists by that name then unload it
     * and reuse the pointer to this record,
     * else return the first open record or NULL
     * check if table full
     */
    if((sts = unload_user_waveform(acs,seqName)))
        return(sts);
    else if (!(sw = get_sw(acs->sw,acs->max_waves)))
        return(AWS_NAME_TABLE_FULL);
    
    /* setup */
    if (!(sts = set_2k_internal_clk_T(acs, clk_T)))
        acs->int_clock_period = clk_T;
    else if (sts) return(sts);
    if (!(sts = set_2k_trig_mode(acs, trig)))
        acs->trigger_mode = trig;
    else if (sts) return(sts);
    if (!(sts = set_2k_filter(acs, fltr)))/*, AWS_CHAN_BOTH)))/ * both channels 1 & 2 */
        acs->filter = fltr;
    else if (sts) return(sts);
    
    /* get waveform attributes to correctly scale the waveform,                 */
    /*  without considering user parameters (these will be taken care of later) */
    get_uwave_stats(inWave,points,&wave_amp,NULL,&wave_off,NULL,noscale);

    /* get some storage */
    wwave = (BYTE *)MALLOC(points);/*(points*sizeof(BYTE)));*/
    if (!wwave)
        return(AWS_OUT_OF_MEMORY);

    /* set up pointers */

    wwaveptr = wwave;

    dummy_ptr = &dummy;
    /* scale the wave */
    for (idx=0; idx<pts; fwaveptr++,wwaveptr++,idx++)
        {
        /* conditional check on the alignment of fwaveptr */
        if ((LWORD)fwaveptr & 0x3)   /* if not aligned on 4-byte boundary */
            memcpy(&dummy_flt, fwaveptr, sizeof(FLOAT));
        else   /* aligned on 4-byte boundary */
            dummy_flt = *fwaveptr;
        
        dummy_flt -= wave_off;
        dummy_flt /= wave_amp;
        if (dummy_flt > 1.0)
            dummy_flt = 1.0;
        else if (dummy_flt < -1.0)
            dummy_flt = -1.0;
        dummy = (WORD)(dummy_flt * 0x7f00 + 0x8000);
        //#if ! defined( SUN_TCOS )
        if( using_sim )
            pr(P_LOG,"0x%4x\n",dummy);
        //#endif
        /* *wwaveptr = *((BYTE *)&dummy);*/        
        *wwaveptr = *((BYTE *)dummy_ptr);
        }

    /* load the waveform */
    wvfrm.points = points;
    if (!(sts = def_2k_wvfrm(acs,&wvfrm,wwave)))
        segm.waveId = wvfrm.waveId;
    else
        {
        FREE(wwave);
        return(sts);
        }
    /* free up the dyn-alloc-mem */
    FREE(wwave);

    /* set back to user defined parms */
	
	/* Override wave form amplitude and offset, if user specified own parameters */
    if (Uamp)
        wave_amp = *Uamp;
	
    if (Uoff)
        wave_off = *Uoff; 
	
	
    /* define run parameters */
    if (!(sts = calc_2k_parms(acs, &parms, correct_amp(wave_amp), correct_offset(wave_off))))
        {
        if (!(sts = def_2k_parms(acs, &parms)))
            segm.parmId = parms.parmId;
        else
            return(sts);
        }
    else
        return(sts);
    
    /* define the segment */
    segm.loops = AWS2K_DFLT_SEGM_LOOPS;
    if (!(sts = def_2k_segm(acs,&segm)))
        seqc.segmId = segm.segmId;
    else
        return(sts);
    
    /* define the sequence */
    seqc.loopMode = AWS2K_DFLT_SEQC_LP_MODE;
    if (!(sts = def_2k_seqc(acs,&seqc)))
        {
        sw->wid = wvfrm.waveId;
        sw->sid = seqc.seqcId;
        /*sts =*/
		
        /*add_sw(sw,acs->max_waves,seqName,points,*Uamp,*Uoff,trig,fltr,clk_T,acs->clock_source);*/
    	add_sw(sw,acs->max_waves,seqName,points,wave_amp,wave_off,trig,fltr,clk_T,acs->clock_source);
	    }
    else
        return(sts);

    /* unload current sequence("waveform") */
    if (acs->sid)
        sts = unload_2k_seqc(acs,acs->sid);
            
    strcpy(acs->w_name, seqName);
    acs->w_number++;
    acs->sid          = sw->sid;
    acs->offset       = sw->offset;
    acs->amplitude    = sw->amp;
 
    return(sts);
    }

LWORD set_2k_std_wave(AWS_STATE *acs, WORD wave)
    {
    LWORD sts = STS_OK;
    TEXT cmd[EBUFLEN] = "41";
    TEXT cmdrpl[EBUFLEN];
    TEXT *cmdptr = cmd + strlen(cmd);
    LWORD points = AWS2K_DFLT_STD_WAV_PTS;
    FLOAT ampl= AWS2K_DFLT_STD_WAV_AMP;
    FLOAT phase = AWS2K_DFLT_STD_WAV_PHZ;
    AWS_2K_RUN_PARM parms;
    AWS_2K_SEGMENT  segm;
    AWS_2K_SEQUENCE seqc;
    
    if (TRUE)
        {
        /* make the command string */
        cmdptr += lword2str(points,cmdptr);
        cmdptr += float2str(ampl,cmdptr);
        cmdptr += float2str(phase,cmdptr);
        cmdptr += word2str(xref_aws_2k_std_wave(wave),cmdptr);
        add_2k_mode_bit(cmdptr);
        //#if ! defined( SUN_TCOS )    
        /* what is this command */
        if( using_sim )
            {
        pr (P_LOG,"%s\n",cmd);
        strcpy(cmdrpl,"OK: 1>");
            }
        //#endif
        /* define the waveform */
        if ((sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
            return(sts);
        else if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            return(sts);
        else if (!(sts = chk_2k_rpl(cmdrpl)))
            {
            strip_2k_rpl(cmdrpl);
            /* segm.waveId = (LWORD)atoi(cmdrpl);*/
            segm.waveId = strtol(cmdrpl, (char **)NULL, 10);
            }
        else
            {
            error_2k(cmdrpl);
            return(sts);
            }

        /* now that we have the waveId,
         * we need parmId and segmId
         */
        /*if (!(sts = calc_2k_parms(acs, &parms, acs->amplitude, acs->offset)))
         *   {
         */
        parms.atten_1 = parms.atten_2 = 0.0;
        parms.offset_1 = parms.offset_2 = 0.0;
        
            if (!(sts = def_2k_parms(acs, &parms)))
                {
                segm.parmId = parms.parmId;
                segm.loops = AWS2K_DFLT_SEGM_LOOPS;
                if (!(sts = def_2k_segm(acs,&segm)))
                    {
                    seqc.loopMode = AWS2K_DFLT_SEQC_LP_MODE;
                    seqc.segmId = segm.segmId;
                    sts = def_2k_seqc(acs,&seqc);
                    }
                }
            /*}*/
        if (sts)
            return(sts);
        
        /* unload current sequence("waveform") */
        if (acs->sid)
            sts = unload_2k_seqc(acs,acs->sid);

        acs->sid = seqc.seqcId;
        }
    /* more to be done here */
    return(sts);
    }

LWORD unload_2k_wvfrm(AWS_STATE *acs, LWORD wid)
    {
    /* this causes all related Id's to be undefined */
    TEXT cmd[EBUFLEN] = "6";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    cmdptr += lword2str(wid,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            if (!(sts = chk_2k_rpl(cmdrpl)))
                {
                if (acs->direct)
                    reset_2k_direct_mode(acs);/* RESET DIRECT MODE TO OFF */
                }
    
    return(sts);
    }

static LWORD unload_2k_seqc(AWS_STATE *acs, LWORD seqcId)
    {
    TEXT cmd[EBUFLEN] = "25";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    cmdptr += lword2str(seqcId,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            if (!(sts = chk_2k_rpl(cmdrpl)))
                {
                if (acs->direct)
                    reset_2k_direct_mode(acs);/* RESET DIRECT MODE TO OFF */
                }
    
    return(sts);
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */  
    }

LWORD set_2k_sequence(AWS_STATE *acs, LWORD seqcNum)
    {
    LWORD sts = STS_OK;
    TEXT cmdrpl[EBUFLEN];
    TEXT cmd[EBUFLEN] = "18";
    TEXT *cmdptr = cmd + strlen(cmd);

    cmdptr += lword2str(seqcNum,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    return(sts);
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    }

LWORD stop_2k_sequencer(AWS_STATE *acs)
    {
    TEXT cmd[EBUFLEN] = "28";
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
    
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    return(sts);
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    }

static LWORD def_2k_wvfrm(AWS_STATE *acs,AWS_2K_WAVE* wave,BYTE *data)/*WORD *data)*/
    {
    LWORD sts = STS_OK;
    TEXT cmdrpl[(2*EBUFLEN)];
    TEXT cmd[EBUFLEN] = "9";
    TEXT *cmdptr = cmd + strlen(cmd);
    LWORD pts = wave->points;
    
    cmdptr += lword2str(pts,cmdptr);
    
    add_2k_mode_bit(cmdptr);

    /*aws_send_device_clear(acs->addr);*/
    
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        {
    pr (P_LOG,"%s\n",cmd);
    strcpy(cmdrpl,"OK: 2>");
        }
    //#endif

    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd)+1, FALSE, TIMEOUT)))
        /* strlen+1 because the aws2000 needs the null terminator('\0') here */
        {
        if (!(sts = aws_write_gpib(acs->addr, (TEXT *)data, pts, TRUE, EXTD_TIMEOUT)))
            {
            if ((sts = aws_read_gpib(acs->addr, cmdrpl, (2*EBUFLEN), TRUE, TIMEOUT)))
                return(sts);
            }
        else 
            return(sts);
        }
    else
        return(sts);
    
    if (!(sts = chk_2k_rpl(cmdrpl)))
        {
        strip_2k_rpl(cmdrpl);
        wave->waveId = strtol(cmdrpl, (char **)NULL, 10);
        }
    else
        error_2k(cmdrpl);
    
    return(sts);
    }

static LWORD def_2k_parms(AWS_STATE *acs, AWS_2K_RUN_PARM *parms)
    {
    LWORD sts = STS_OK;
    TEXT cmdrpl[EBUFLEN];
    TEXT cmd[EBUFLEN] = "11";
    TEXT *cmdptr = cmd + strlen(cmd);

    cmdptr += float2str(parms->atten_1,cmdptr);
    cmdptr += float2str(parms->atten_2,cmdptr);
    cmdptr += float2str(parms->offset_1,cmdptr);
    cmdptr += float2str(parms->offset_2,cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        {
    pr (P_LOG,"%s\n",cmd);
    strcpy(cmdrpl,"OK: 3>");
        }
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        {
        if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            return(sts);
        }
    else
        return(sts);

    if (!(sts = chk_2k_rpl(cmdrpl)))
        {
        strip_2k_rpl(cmdrpl);
        /* parms->parmId = (LWORD)atoi(cmdrpl);*/
        parms->parmId = strtol(cmdrpl, (char **)NULL, 10);
        }
    else
        error_2k(cmdrpl);
        
    return(sts);
    }

static LWORD def_2k_segm(AWS_STATE *acs, AWS_2K_SEGMENT *segm)
    {
    LWORD sts = STS_OK;
    TEXT cmdrpl[EBUFLEN];
    TEXT cmd[EBUFLEN] = "12";
    TEXT *cmdptr = cmd + strlen(cmd);

    cmdptr += lword2str(segm->waveId,cmdptr);
    cmdptr += lword2str(segm->parmId,cmdptr);
    cmdptr +=  word2str(segm->loops,cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        {
    pr (P_LOG,"%s\n",cmd);
    strcpy(cmdrpl,"OK: 4>");
        }
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        {
        if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            return(sts);
        }
    else
        return(sts);

    if (!(sts = chk_2k_rpl(cmdrpl)))
        {
        strip_2k_rpl(cmdrpl);
        /* segm->segmId = (LWORD)atoi(cmdrpl);*/
        segm->segmId = strtol(cmdrpl, (char **)NULL, 10);
        }
    else
        error_2k(cmdrpl);
        
    return(sts);
    }

static LWORD def_2k_seqc(AWS_STATE *acs, AWS_2K_SEQUENCE *seqc)
    {
    LWORD sts = STS_OK;
    LWORD segnum;
    BYTE  barray[sizeof(LWORD)];/* 4] */
    BYTE *bptr;
    BYTE *lwdptr;
    WORD ctr = sizeof(LWORD);
    TEXT cmdrpl[EBUFLEN];
    TEXT cmd[EBUFLEN] = "13,1";/* a one segment sequence */
    TEXT *cmdptr = cmd + strlen(cmd);

    segnum = seqc->segmId;
    lwdptr = (BYTE *)&segnum;
    for (;ctr--;lwdptr++)
        barray[ctr] = *lwdptr;
    bptr = barray;
    /*segnum = *(LWORD *)bptr;*/
        
    cmdptr +=  word2str(seqc->loopMode,cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        {
    pr (P_LOG,"%s\n",cmd);
    strcpy(cmdrpl,"OK: 5>");
        }
    //#endif
    if (!(sts = aws_write_gpib(acs->addr, cmd, (strlen(cmd)+1), FALSE, TIMEOUT)))
        /* strlen+1 because the aws2000 needs the null terminator('\0') here */
        {
        if (!(sts = aws_write_gpib(acs->addr, (TEXT *)bptr, sizeof(LWORD), TRUE, TIMEOUT)))
            {
            if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
                return(sts);
            }
        else
            return(sts);
        }
    else
        return(sts);

    if (!(sts = chk_2k_rpl(cmdrpl)))
        {
        strip_2k_rpl(cmdrpl);
        /* seqc->seqcId = (LWORD)atoi(cmdrpl);*/
        seqc->seqcId = strtol(cmdrpl, (char **)NULL, 10);
        }
    else
        error_2k(cmdrpl);
        
    return(sts);
    }

LWORD config_2k_output(AWS_STATE *acs, WORD output, WORD mode)
    {
    WORD load;
    WORD my_mode;
    TEXT cmd[EBUFLEN] = "72";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
    /* the aws is currently a single channel instrument */

    load = get_2k_load(acs);
    if (mode > AWS2K_SNGL_SE_X4)
        my_mode = get_2k_mode(acs);
    else
        my_mode = mode;

    acs->connection = mode; /* single ended X1/X4 */
			       
    acs->differential=mode;
    
    cmdptr += word2str(output,cmdptr);
    cmdptr += word2str(load,cmdptr);
    cmdptr += word2str(my_mode,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */  
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    return(sts);
    }

LWORD set_2k_internal_clk_T(AWS_STATE *acs, FLOAT clk_T)
    {
    TEXT cmd[EBUFLEN] = "4";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
   
    clk_T *= 1e6;

    cmdptr += float2str(clk_T,cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);

    //#if SUN_TCOS
    if( !using_sim )
        {
    if (!sts){
      acs->int_clock_period = clk_T / 1e6;
      acs->frequency = 1e6 / ( AWS2K_DFLT_STD_WAV_PTS * clk_T); /* record the freq we want */      
      sts = get_actual_clk_freq(acs,acs->clock_source); /* make sure we get the freq we ask for LTXun08609 */
    }
        }
    //#endif

    return(sts);
    }

LWORD set_2k_trig_mode(AWS_STATE *acs, WORD trig)
    {
    TEXT cmd[EBUFLEN] = "7";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
    WORD trigSrc, polarity, trigMode;

    xref_aws_2k_trigger(trig, &trigSrc, &polarity, &trigMode);

    cmdptr += word2str(trigSrc,cmdptr);
    cmdptr += word2str(polarity,cmdptr);
    cmdptr += word2str(trigMode,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);


    return(sts);
    }

LWORD set_2k_trig_lvl(AWS_STATE *acs, FLOAT trig_lvl)
    {
    TEXT cmd[EBUFLEN] = "68";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    cmdptr += float2str(trig_lvl,cmdptr);
    add_2k_mode_bit(cmdptr);

    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    
    acs->trigger_level = trig_lvl;

    return(sts);
    }

LWORD set_2k_filter(AWS_STATE *acs, FLOAT fltr)/*, WORD chan)*/
    {
    TEXT cmd[EBUFLEN] = "3";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
    WORD filter = xref_aws_2k_filter(fltr);

    /*cmdptr += word2str(chan,cmdptr);*/
    cmdptr += word2str(AWS_CHAN_BOTH,cmdptr);
    cmdptr += word2str(filter,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    return(sts);
    }

LWORD set_2k_clk_src(AWS_STATE *acs, WORD clk_src)
    {
    TEXT cmd[EBUFLEN] = "8";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;
    WORD csrc;

    csrc = (clk_src == CLOCK_SOURCE_INTERNAL ? AWS2K_CLK_SRC_INT : AWS2K_CLK_SRC_EXT);

    cmdptr += word2str(csrc,cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */  
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            sts = chk_2k_rpl(cmdrpl);
    return(sts);
    }

LWORD set_2k_offset(AWS_STATE *acs, FLOAT oset)
    {
    TEXT cmd[EBUFLEN] = "21";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    /* to "tweek" the offset of a loaded (sequence) waveform
     *
     * a) check for valid offset
     * b) turn ON 2k_direct_mode 
     * c) set value              
     */
    if ((sts = offset_valid(acs->hw,acs->output, oset)))
        return(sts);
    else if (!acs->direct)
        {
        if ((sts = set_2k_direct_mode(acs,AWS2K_ON)))
            return(sts);
        }
    /* WHY DO I NEED TO HALF THIS VALUE? Because P to P verse 0 to peak*/
   oset /= 2.0;
    cmdptr += float2str(oset,cmdptr);
        /* the aws is currently a single channel instrument
         * so we'll use the default chan: 1
* ??? do we want to use dual channels and output the same waveform on both chans ???
         */        
    cmdptr += word2str(AWS_CHAN_1,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    
    if ((sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        return(sts);            
    else if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
        return(sts);
    /*else
     *   sts = set_2k_direct_mode(acs,AWS2k_OFF);
     *
     *   TURNING OFF DIRECT MODE REVERTS WAVEFORM TO RUN TIME VALUES
     */
    return(sts);
    }

LWORD set_2k_attenuation(AWS_STATE *acs, FLOAT ampl)
    {
    FLOAT atten;
    TEXT cmd[EBUFLEN] = "20";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    atten = calc_2k_atten(acs,ampl);
    
    /* to "tweek" the attenuation of a loaded (sequence) waveform
     *
     * a) turn ON 2k_direct_mode 
     * b) set value              
     * c) turn OFF 2k_direct_mode
* ??? should 2k_direct_mode be turned on at initialization ???
     */

    if (!acs->direct)
        {
        if ((sts = set_2k_direct_mode(acs,AWS2K_ON)))
            return(sts);
        }

    cmdptr += float2str(atten,cmdptr);
        /* the aws is currently a single channel instrument
         * so we'll use the default chan: 1
* ??? do we want to use dual channels and output the same waveform on both chans ???
         */        
    cmdptr += word2str(AWS_CHAN_1,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    
    if ((sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        return(sts);            
    else if ((sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
        return(sts);
    /*else
     *   sts = set_2k_direct_mode(acs,AWS2k_OFF);
     *
     *   TURNING OFF DIRECT MODE REVERTS WAVEFORM TO RUN TIME VALUES
     */    
    return(sts);
    }

static LWORD set_2k_direct_mode(AWS_STATE *acs, WORD on_off)
    {
    TEXT cmd[EBUFLEN] = "19";
    TEXT *cmdptr = cmd + strlen(cmd);
    TEXT cmdrpl[EBUFLEN];
    LWORD sts = STS_OK;

    cmdptr += word2str(on_off,cmdptr);
    add_2k_mode_bit(cmdptr);
    //#if ! defined( SUN_TCOS )    
    /* what is this command */
    if( using_sim )
        pr(P_LOG,"%s\n",cmd);
    //#endif
    /* return(aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)); */  
    if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
        if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
            if (!(sts = chk_2k_rpl(cmdrpl)))
                acs->direct = on_off;
    return(sts);
    }

static LWORD reset_2k_direct_mode(AWS_STATE *acs)
    {
    FLOAT tmp = 0.0;
    LWORD sts = STS_OK;
    
    if ((sts = set_2k_offset(acs,tmp)));/*do nothing*/
    else if ((sts = set_2k_attenuation(acs,tmp)));/*do nothing*/
    else
        sts = set_2k_direct_mode(acs,AWS2K_OFF);

    return(sts);
    }

static LWORD calc_2k_parms(AWS_STATE *acs, AWS_2K_RUN_PARM *runParm, FLOAT ampl, FLOAT oset)
    {
    LWORD sts = STS_OK;

    if (!(sts = amplitude_valid(acs->hw, acs->output, ampl)))
        {
        runParm->atten_1 = runParm->atten_2 = calc_2k_atten(acs,ampl);
        if (!(sts = offset_valid(acs->hw, acs->output, oset)))
            runParm->offset_1 = runParm->offset_2 = oset;
        else
            runParm->offset_1 = runParm->offset_2 = 0.0;/* zero offset on error */
        }
    else
        {
        runParm->atten_1 = runParm->atten_2 = AWS2K_DFLT_STD_WAV_ATN;/* -3(db) */
        runParm->offset_1 = runParm->offset_2 = 0.0;/* zero offset on error */
        }
    
    return(sts);
    }

static FLOAT calc_2k_atten(AWS_STATE *acs, FLOAT amp)
    {
    FLOAT atten;
    FLOAT Vmax;

    if (!acs->output)
        Vmax = AWS2000_RNGD_MAX_AMP;
    else
        Vmax = AWS2000_HI_BW_MAX_AMP;
		
  	if (amp == 0.0) /* Set 0 amp to -60db atten*/
		atten =-60;
		
	else if ((atten = 2*amp/Vmax) > 1.0) /* If amp at max set to 0db atten*/
        atten = 0.0;
		
    else
        atten = (20*log10(atten)); /*Else calculate atteneuation level. */

    return(atten);
    }

FLOAT calc_2k_std_wave_clk_period(FLOAT w_freq)
{
  FLOAT s_clk_T;
  
  s_clk_T = 1 / ( AWS2K_DFLT_STD_WAV_PTS * w_freq ); 

  if ( (s_clk_T > AWS2K_HI_T_BOUND) || ( s_clk_T < AWS2K_LO_T_BOUND) )
    {
      gen_fault(AWS_BAD_STD_WAVE, NO); /* can't represent this waveform */
      return (0);
    }

  return (s_clk_T);
}

static WORD get_2k_load(AWS_STATE *acs)
    {
    WORD load;

    load = (acs->load_50_ohm ? AWS2K_SNGL_50_OHM_LOAD : AWS2K_SNGL_NO_LOAD);
    
    return(load);
    }

static WORD get_2k_mode(AWS_STATE *acs)
    {
    WORD mode;

    mode = (acs->amplitude > AWS2000_HI_BW_MAX_AMP ? AWS2K_SNGL_SE_X4 : AWS2K_SNGL_SE_X1);
    acs->differential = mode;
    return(mode);
    }


/*
 * get_actual_clk_freq() requests the frequency the the AWS2000
 * clock has been set to. See SPR LTXun08609
 *  
 */

static WORD get_actual_clk_freq(AWS_STATE *acs, WORD clk_src)
{  
  TEXT cmd[EBUFLEN] = "76";
  TEXT *cmdptr = cmd + strlen(cmd);
  TEXT cmdrpl[EBUFLEN];
  LWORD sts = STS_OK;
  WORD csrc;
  FLOAT clk_freq;
  csrc = (clk_src == CLOCK_SOURCE_INTERNAL ? AWS2K_CLK_SRC_INT : AWS2K_CLK_SRC_EXT);
  cmdptr += word2str(csrc,cmdptr);

  //#if ! defined( SUN_TCOS )    
  /* what is this command */
  if( using_sim )
      pr(P_LOG,"%s\n",cmd);
  //#endif

  /*  we need to look at the internal clock period for the AWS 2000
   *  only by setting the internal clock period can you set the box
   *  frequency
   */

  if (!(sts = aws_write_gpib(acs->addr, cmd, strlen(cmd), TRUE, TIMEOUT)))
    {
      if (!(sts = aws_read_gpib(acs->addr, cmdrpl, EBUFLEN, TRUE, TIMEOUT)))
        {
          /* get the response */
          clk_freq = parse_freq_reply(cmdrpl);

          if ( clk_freq < 0 )
            {
              sts = !STS_OK;
              return(sts);
            }
          else
            {
	      clk_freq /= AWS2K_DFLT_STD_WAV_PTS;
 
	      /* allow a 10% tolerance */
              if ((acs->frequency > (clk_freq + (clk_freq * 0.10)) || (acs->frequency < (clk_freq - (clk_freq * 0.10) ))))
                {
		  acs->frequency = acs->frequency;  
		  acs->req_freq_invalid = YES;  /*warn the user the freq was adjusted (for sts page) */
		  gen_fault(AWS_BAD_STD_WAVE , NO);/*   frequency is outside tolerances */
                  sts = !STS_OK;                  
                }
              else
                {
		  acs->frequency = clk_freq;  	/* set the freq field to the response from the AWS */	  
                  acs->req_freq_invalid = NO; /* requested freq within tolerance */
                }
            }
        }
    }
  return(sts);     
}


/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* miscellaneous functions:
 * transform numbers to their ascii equivalents
 * in order to fill up the command string to write to the gpib.
 */
static INT word2str(WORD wordNum,TEXT *textPtr)
    {
    sprintf(textPtr,",%u",wordNum);/* there is a comma there */
    return(strlen(textPtr));
    }
static INT lword2str(LWORD lwordNum,TEXT *textPtr)
    {
    sprintf(textPtr,",%lu",lwordNum);/* there is a comma there */    
    return(strlen(textPtr));
    }
static INT float2str(FLOAT floatNum,TEXT *textPtr)
    {
	sprintf(textPtr,",%f",floatNum);
    /*sprintf(textPtr,",%13.8f",floatNum); there is a comma there Changed to get better accuracy for AWS period*/    
    return(strlen(textPtr));
    }
/*
 * parse_freq_reply() is used to parse the response string from the AWS.
 * this routine is used when verifiying that a requested frequency 
 * is allowable. ex: 512 Mhz is not allowed on the AWS200, the box
 * changes it to 512.5 Mhz. This routine parese the reply string and returns
 * the box frequency
 *
 */

static FLOAT parse_freq_reply(TEXT *textPtr)
    {
      WORD status = 1;      
      FLOAT clk_freq;
      char ok[32]; /* string comes backs looking like "ok: 1e4" */
      
      status = sscanf(textPtr, "%31s %f",ok, &clk_freq);

      if (!status)
        return(-1.0); /* error scanning reply */
       
      return(clk_freq);
    }


/* this could be used to prevent stopping the aws sequencer and loading new
 * waveforms on certain conditions, of course an additional function would need
 * to be created to check conditions and return the correct mode bit.
 */
static VOID add_2k_mode_bit(TEXT *textp)
    {
    word2str(AWS2K_MODE_STOP_N_LOAD,textp);
    }

static LWORD chk_2k_rpl(TEXT *rpl)
    {
    TEXT *dummy1 = rpl;
    TEXT *dummy2 = rpl;
    TEXT *dummy3 = rpl;

    //#if defined( SUN_TCOS )
    if( !using_sim )
        {
    if (xstrstr(dummy1,AWS2K_OK_STR))
        return(STS_OK);
    else if (xstrstr(dummy2,AWS2K_WARN_STR))
        return(AWS_STS_2K_WARN);
    else if (xstrstr(dummy3,AWS2K_ERROR_STR))
        return(AWS_STS_2K_ERR);
    else
        return(AWS_STS_2K_UNKN);
        }
    //#else
    return (STS_OK);
    //#endif        
    }

static VOID strip_2k_rpl(TEXT *rpl)
    {
    TEXT *s1 = rpl;
    TEXT *s2;
    
    s2 = xstrstr(s1,":");
    s1 = ++s2;
    *((s2 = xstrstr(s2,">"))) = (char)0; /*replace the '>' with a \0 */
    strcpy(rpl,s1);
    }

static VOID error_2k(TEXT *rpl)
    {
    /* Print out the response from the aws2000
     * so we can see what the error was.
     * The aws2000 returns errors in the following form:
     *    "Error:[hex_code]>"
     * or
     *    "Warning:[hex_code]{response_data}>"
     *
     * Maybe some day this routine will do more than pr (P_LOG,),
     * like translate the hex error code to a string.
     */
    //#if ! defined( SUN_TCOS )    
    /* what is this warning/error */
    if( using_sim )
        pr(P_LOG,"%s\n",rpl);
    //#endif
    }

/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* aws to aws2000 data cross reference functions:
 * for some reason analogic decided to change previously defined data
 */
static WORD xref_aws_2k_std_wave(WORD wave)
    {
    switch (wave)
        {
        case AWS_STRI:
            return(AWS2K_TRI);
        case AWS_SSQR:
            return(AWS2K_SQR);
        case AWS_SSIN:
            return(AWS2K_SINE);
        default:
            return(AWS2K_NOIZ);
        }
    }

static VOID xref_aws_2k_trigger(WORD trigger, WORD *trigSrc, WORD *polarity, WORD *trigMode)
    {
    *trigSrc = AWS2K_DFLT_TRIG_SRC;
    *polarity = ((trigger & 0x1) ? AWS2K_TRIG_RISING : AWS2K_TRIG_FALLING);

    *trigMode = (trigger < TRIG_START_HIGH   ? trigger:
                 trigger < TRIG_GATED_HIGH   ? AWS2K_TRIG_START :
                 trigger < TRIG_STOP_HIGH    ? AWS2K_TRIG_GATED :
                 trigger < TRIG_HIGH_TO_HIGH ? AWS2K_TRIG_STOP  :
                                               AWS2K_TRIG_SS    );
    }

static WORD  xref_aws_2k_filter(FLOAT filter)
    {
    WORD fltr;

    fltr = (filter == AWS_FILTER_2MHZ      ? AWS2K_FILTER_2MHZ   :
            filter == AWS_FILTER_20MHZ     ? AWS2K_FILTER_20MHZ  :
            filter == AWS_2K_FILTER_200MHZ ? AWS2K_FILTER_200MHZ :
                                             AWS2K_FILTER_NONE   );
    return(fltr);
    }

/*--------------------------------------------------------------------------*/

/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */

