/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 *                 
 *
 *  tm_setup_cmds.c  --  Routines to handle TM loading and initial setup.
 *
 *  Revision History:
 *
 *  03-03-10    jvf     SPR LTXun25430 - changed 'tm_load_single' and 'tm_load_multiple' to check for MEM_RDY
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  02-04-18    phu     Added CAST_OK to several LWORD* pointer conversions.
 *  01-01-28    pssm    SPR LTXun15188 - changed routine 'ld_drvr' to allow a piecewise load (different
 *                                       drivers for each component tm)
 *  00-03-22    cheil   Modified tm_load_multiple to always print the unsucessful
 *                      attempts to load a driver. It will indicate the crate and tm enable number
 *                      which can help identify the bad controller of a multiple controller tm.
 *  99-04-23    aday    Cadence / Envision speedup project - sun based TC
 *  95-10-24    bnk     Added code to ld_drvr to check for the presence of
 *                      Socket Adapter Power during the PVI driver load.
 *  95-07-26    RTP     SPR 7106/7111 read SBD crate switch for tm's 0 and 15
 *  94-Dec-09   RTP     in init_tm, changed TC_R_LOAD_TM to TC_R_INIT_TM
 *                      (a cut and paste error)
 *  03-01-93    JEC     Added get_crate_sw().
 *  08/04/92    pk      *cmd must be VOLATILE in tm_load_single()
 *  11-19-91    FLB     Created file by moving routines tm_set_sleep_reg, ld_drvr, 
 *                          tm_set_head, tm_unload_pgm, init_tm and all static routines
 *                          (tm_load_single, tm_load_multiple, tm_assign_banks,
 *                          tm_set_line_freq, tm_assign_hd_set, tm_init_routine,
 *                          setup_sgl_tm_dev and setup_mult_tm_dev) from tm_setup.c
 *                          to here so that DEV_ENT knowledge can be hidden from
 *                          the callers.
 */
#include <stdio.h>

#include "include/debug.hxx" //for TRACE

#include "include/tc_main.ph"

#include "include/rrt_conv.h"

#include "include/tc_crate_data.h"
#include "include/global_opcodes.h"

#include "include/tc_sts.h"  


#include "include/tc_rdd.ph"
#include "include/tm_setup_cmds.ph"
#include "include/tm_setup.ph"
#include "include/apdisp.ph"
#include "include/tc_setdbg.ph"




#include "include/pr_libs.hxx"

extern BOOL using_sim; //global flag

#include <sys/types.h>

    /* The following definitions are needed for loading drivers */

#define MAX_TM_WAIT     0.125   /* seconds to wait while trying to load drivers */

#define MC_CMD          ((WORD *)(lbif_regs[MULTICAST_BASE] + COMMAND_REG))
#define MC_DATA         ((WORD *)(lbif_regs[MULTICAST_BASE] + PROC_MEM_DATA))

#define MAX_MC_TM_LIST_SIZE 2 //1 head plus null terminate
#define MAX_MC_LIST_SIZE    (2 + MAX_MTM_MEM_CT)

#define FREQ_MSEC   1000000.0   /* microsecond factor */
#define FREQ_60HZ   16667       /* period in microseconds for 60Hz */
#define FREQ_50HZ   20000       /* period in microseconds for 50Hz */


LWORD line_freq = {FREQ_60HZ} ;


    /*** static prototypes ***/

static BOOL tm_assign_banks 
    (
    FAST DEV_ENT *tm
    );
static BOOL tm_set_line_freq 
    (
    DEV_ENT *tm
    );
#ifdef IMPLEMENT_TM_GET_ARCHITECTURE

static BOOL tmGetArchVal 
    (
    DEV_ENT         *tm
    );

#endif	/* IMPLEMENT_TM_GET_ARCHITECTURE */
static BOOL tm_assign_hd_set 
    (
    DEV_ENT         *tm
    );
VOID tm_init_routine 
    (
    DEV_ENT        *tm
    );
static VOID setup_sgl_tm_dev 
    (
    DEV_ENT *dev
    );
static VOID setup_mult_tm_dev 
    (
    DEV_ENT *dev
    );


/********************* internal private routines ******************************/

/*-h- static BOOL tm_assign_banks (tm)
 *
 *      DEV_ENT *tm ;       - TM entry in resource table
 *
 *  This routine assigns each constituent TM in a multiple TM its bank number.
 *  The bank numbers start at 0 and are assigned in the order that the TMs
 *  appear in the multicast list.
 *  NOTE:   10-17-89 JFS altered banks by decrementing them by one.
 */

static BOOL tm_assign_banks 
    (
    FAST DEV_ENT *tm
    )
    {
    static WORD ap [] = {4, TM_SET_CTRL_NO, 0, TM_EOAP} ;

    if (tm->multiple)
        {
        for (tm = tm->next ; (tm != NULL) && (tc_glb_err == STS_OK) ; tm = tm->next)
            {
            ap [2] = tm->bank - 1 ;             /**** JFS 10-17-89 ****/
            (*tm->apdisp)(ap, tm) ;
            }
        }
    else if (tm->bank > 0)
        {
        ap [2] = tm->bank - 1 ;             /**** JFS 10-17-89 ****/
        (*tm->apdisp)(ap, tm) ;
        }
    return ((tc_glb_err == STS_OK) ? YES : NO) ;
    }


/*-h- static BOOL tm_set_line_freq (tm)
 *
 *      DEV_ENT *tm ;           - TM entry in resource table
 *
 *  This routine sends an action packet to the specified TM containing the
 *  current system line frequency.  The action packet contains a global
 *  opcode.  Returns NO if 'tc_glb_err' was set during the action packet
 *  dispatch.
 */

static BOOL tm_set_line_freq 
    (
    DEV_ENT *tm
    )
    {
    static WORD ap [] = {5, TM_SET_LINE_FREQ, 0, 0, TM_EOAP} ;

    ap[2] = HI_WORD( line_freq );
    ap[3] = LO_WORD( line_freq );

    (*tm->apdisp)(ap, tm) ;

    return (tc_glb_err ? NO : YES) ;
    }

#ifdef IMPLEMENT_TM_GET_ARCHITECTURE
/*-h- static BOOL tmGetArchVal(DEV_ENT *tm)
 *
 *	Ask the TM for its architecture value; this can be used throughout the
 *		TC code when communicating with the TM
 *
 */
static BOOL tmGetArchVal(DEV_ENT *tm)
    {
    static WORD ap[] = {3, TM_GET_ARCHITECTURE, TM_EOAP};
    WORD length;
    TM_ARCH_DATA archData;
    
    (*tm->apdisp)(ap, tm);

    length = read_data(tm, &archVal, sizeof(archVal), RD_SINGLE_VAL);

    if (length == sizeof(archVal))
	{
	tm->archData.type = archdata.type;
	tm->archData.options = archdata.options;
	tm->archData.os = archdata.os;
	return(YES);
	}
    else
	{
	tm->archData.type = 0x0002;	/* default: 68010 */
	tm->archData.options = 0;	/* default: no FPU, BIG ENDIAN */
	tm->archdata->os = 1;		/* default: LTX OS */

	return(NO);
	}
    }
#endif /* IMPLEMENT_TM_GET_ARCHITECTURE */

/*-h- static BOOL tm_assign_hd_set (tm)
 *
 *      DEV_ENT         *tm ;           - tm entry in resource table
 *
 *  This routine sends an action packet, containing global opcode TM_ASSIGN_HEAD, 
 *  to the TM to assign its set of heads.  The individual members of a multiple
 *  TM must be processed separately since it is possible for them to not all
 *  be assigned the same head set.  This is most likely to occur when some UTMs
 *  are to be muxed and some are not.
 *  
 *  Returns NO if 'tc_glb_err' was set during the action packet dispatch.
 */

static BOOL tm_assign_hd_set 
    (
    DEV_ENT         *tm
    )
    {
    //fixed the ap size (should be 5, not 4)
    static WORD ap [] = {5, TM_ASSIGN_HEAD, 0, 0, TM_EOAP} ;

    if (tm->multiple)
        {
        for (tm = tm->next ; ((tm != NULL) && (tc_glb_err == STS_OK)) ; tm = tm->next)
            {
            ap [2] = 1; //hard coded head 1
            ap [3] = 0 ; //no split mem
            (*tm->apdisp)(ap, tm) ;
            }
        }
    else    /* single TM */
        {
        ap [2] = 1; //hard coded head 1
        ap [3] = 0; //no split mem
        (*tm->apdisp)(ap, tm) ;
        }
    return (tc_glb_err == STS_OK) ;
    }

/*-h- VOID tm_init_routine(tm)
 *  DEV_ENT     *tm
 *
 *  this routine sends line frequencey, bank, and assign head set to the tms
 */

VOID tm_init_routine 
    (
    DEV_ENT        *tm
    )
    {
    WORD            status;

    if (!(status = tm_set_line_freq (tm)))
        {
        pr(P_BTUP, "error in tm_set_line_freq, tm: %d, status: %d\n",
           tm->tmid, status);
        tm->flt_code = TC_TM_NOT_READY;
        }
    else if (!(status = tm_assign_banks (tm)))
        {
        pr(P_BTUP, "error in tm_assign_banks, tm: %d, status: %d\n",
           tm->tmid, status);
        tm->flt_code = TC_TM_NOT_READY;
        }
    else if (!(status = tm_assign_hd_set (tm)))
        {
        pr(P_BTUP, "error in tm_assign_banks, tm: %d, status: %d\n",
           tm->tmid, status);
        tm->flt_code = TC_TM_NOT_READY;
        }
#ifdef IMPLEMENT_TM_GET_ARCHITECTURE
    
    else if (!(status = tmGetArchVal(tm)))
        {
        pr(P_BTUP, "error in tm_assign_banks, tm: %d, status: %d\n",
           tm->tmid, status);
        tm->flt_code = TC_TM_NOT_READY;
        }
#endif /* IMPLEMENT_TM_GET_ARCHITECTURE */
    }

/*-h- static VOID setup_sgl_tm_dev (dev)
 *
 *      DEV_ENT *dev ; -- device to setup
 *
 *  This routine is used to initialize the routine pointers to be used for a
 *  single TM device.  It is expected that all damage done to the DEV_ENT by
 *  the invalidate_tm routine will be undone by this routine with the exception
 *  of the loaded flag.
 */

static VOID setup_sgl_tm_dev 
    (
    DEV_ENT *dev
    )
    {
    dev->init       = tm_init_routine ;
    dev->apdisp     = apdisp ;
    dev->ckdisp     = ckdisp ;
    dev->get_data   = ill_rd ;
    dev->rd_alarms  = ill_rd ;
    dev->flt_code   = STS_OK ;
    }

/*-h- static VOID setup_mult_tm_dev (dev)
 *
 *      DEV_ENT *dev ; -- device to setup
 *
 *  This routine is used to initialize the routine pointers to be used for a
 *  multiple TM device.  It is expected that all damage done to the DEV_ENT by
 *  the invalidate_tm routine will be undone by this routine with the exception
 *  of the loaded flag.
 */

static VOID setup_mult_tm_dev 
    (
    DEV_ENT *dev
    )
    {
    FAST DEV_ENT    *tm ;

    dev->init       = tm_init_routine ;
    dev->apdisp     = mapdisp ;
    dev->ckdisp     = mckdisp ;
    dev->get_data   = ill_rd ;
    dev->rd_alarms  = ill_rd ;
    dev->flt_code   = STS_OK ;

    for (tm = dev->next ; tm ; tm = tm->next)
        {
        setup_sgl_tm_dev (tm) ;
        }
    }
/********************* exported system  routines ******************************/


////////////////////////////////////////////////////////////////////////////////
// this function just like the ld_drvr function, the difference is that it does
//the load directly given the data; where ld_drvr does load using a dsp_msg to
//receive data from another process
//
//This code is also ok for both SUNTC and TC simulator
////////////////////////////////////////////////////////////////////////////////
BOOL proc_ld_tm_drvr(WORD tmid, LCOUNT code_size, LWORD load_addr, BYTE *data_ptr, LWORD *sts)
    {
    FAST DEV_ENT       *tm = 0;
    FAST COUNT          cnt = 0;
    HEAD_ID_TYPE  head_set = 1; //hard coded
    LWORD          status  = STS_OK; 
    DEV_ENT        dummy_tm ;
    DEV_ENT       *tm_list[MAX_MC_TM_LIST_SIZE] = {0};
    MC_LIST_MEMBER mc_list[MAX_MC_LIST_SIZE] ;
    WORD           sa_power_status = 0;
    COUNT          bytes_read = 0;

#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        printf ("> Load %s Driver (tmid = %d):\n", tmid_to_tmname (tmid), tmid) ;
        printf ("\tcode size:   %d\n", code_size) ;
        printf ("\tload addr: 0x%x\n", load_addr) ;
        }
#endif
    if (((tmid > MAX_TM) || (tmid < MAX_TC_TM)) && ( tmid != TM_LASER ))
        {
        if (sts)
            *sts = TC_BAD_TM_ID;
        return NO;
        }

    /* get list of TMs to be loaded */
    cnt = get_tm_list (tmid, tm_list);

    if (cnt == 0)
        {               /* All heads had TM marked not present */
        if (sts)
            *sts = TC_TM_NOT_PRESENT;
        return NO;
        }

    if (!using_sim)/* If the tm is PH_CONTROL set system flag. */
        {
        //if ( tmid == TM_PH_CONTROL ) //this should not happen anymore?
        //    tc_ph_control_flag = PH_CONTROL_YES ;
        }
    
    /* Wake the tm(s) and load the code. */

    if ( tmid == TM_LASER )
        {
        /* No longer support laser instrument */
        /*
        if (cnt > 1)
            {
            status = TC_TM_NO_MULTI_LOAD ; //can not load multiple LASER tm?
            }
        else
            {
            tm     = tm_list[0] ;
            status = proc_load_laser_drvr ( tm, code_size, load_addr, data_ptr);
            }
        */
        status = TC_BAD_TM_ID ; // can not load LASER tm - no longer supported.
        }
    else //for all other tms
        {
        if (cnt == 1) //single TM
            {
            tm     = tm_list[0] ;
            }
        else    /* setup dummy multiple TM to allow simultaneous loading */
            /* note that the order and next lists cannot be setup    */
            {
            tm           = &dummy_tm ;
            tm->here     = YES ;
            tm->loaded   = NO ;
            tm->tc_based = NO ;
            tm->multiple = YES ;
            tm->next     = NULL ;
            tm->first    = NULL ;
            tm->order    = NULL ;
            tm->base.mlst = (&mc_list[0]) ;
    
            setup_mult_tm_dev (tm) ;
    
            for (cnt = 0; tm_list[cnt] != NULL; cnt++)
                {
                }
            }

        status = STS_OK;
        }
    if (status != STS_OK)
        {
        if (sts)
            *sts = status;
        return NO;
        }
    else
        {
        for (cnt = 0; tm_list[cnt] != NULL; cnt++)
            {
            DEV_ENT *pDEV = tm_list[cnt];

            if (pDEV->tmid != TM_LASER)
                {
                if (pDEV->multiple)
                    {
                    setup_mult_tm_dev (pDEV);
                    pDEV->loaded = YES; /* needed in SIM, no TCOS harm */
                    }
                else
                    {
                    DEV_ENT *pTM = NULL;
                      
                    pTM = pDEV->first;
                      
                    if (NULL != pTM) /* if belongs to a chain (multiple TM), do */
                        {
                        pDEV->loaded = YES;
                        pTM = pTM->next;

                        while (NULL != pTM)
                            {
                            if (!pTM->loaded)
                                {
                                break;
                                }

                            pTM = pTM->next;
                            }

                        if (pTM == NULL) /* all drivers loaded? */
                            {
                            pDEV = pDEV->first; /* ok, setup chain */
                            setup_mult_tm_dev (pDEV);
                            }
                        else
                            {
                            setup_sgl_tm_dev (pDEV);
                            }
                        }
                    else
                        {
                        setup_sgl_tm_dev (pDEV);
                        }
                    }
                
                /**********************************************************/
                /* Note: pDEV may have changed its value to pDEV->first ! */
                /**********************************************************/

                if (!using_sim)
                    {
                    /* in the SIM the mark loaded is done by the by the comm connect logic - when the tm
                     * simulator starts up it will connect the ebus socket and does config_tm */
                    tm_mark_loaded (pDEV, YES);
                    }
                else
                    {
                    /* there is no ph.sim so we have to mark it loaded here */
                    if (pDEV->tmid == TM_PH_CONTROL) //hard code ph as loaded
                        {
                        tm_mark_loaded (pDEV, YES);
                        }
                    }
                }
            }/* end for */
        }

    /*  Ask the PH to get the Socket Adapter Power Status (on or off). */
    /*  Get the Socket Adapter Power Status from the PH.               */
    /*  If the Socket Adapter Power is off during this driver load,    */
    /*  then set the status to indicate this  the operator.  SA Power  */
    /*  off during the driver  */
    /*  load is an invalid condition for the PVI since the Head Amps   */
    /*  will not be visible for inventory and therefore cause all      */
    /*  channels to be disabled.                                       */
    
    if (sts)
        *sts = status;
    return (status == STS_OK);
    }



#ifdef UNUSED_CADENCE
/*-h- VOID init_tm (command)
 *
 *  DSP_HDR *command
 *
 *  TC_INIT_TM Command.
 *  this routine sends line frequencey, bank, and assign head set to the tms
 */

VOID init_tm 
    (
    DSP_HDR *command
    )
    {
    HEAD_ID_TYPE   head_set = command->head;
    TC_INIT_TM_T    cmd ;
    LWORD           status ; 
    DEV_ENT        *tm ;
    DEV_ENT        *ptm ;
    DEV_ENT        *tm_list[MAX_MC_TM_LIST_SIZE] ;
    COUNT           cnt;
    COUNT           i;
    STS             sts;

/* Read in the command and check that the tmid and the head number are valid.
 */
    tc_msg.read_data (&cmd, sizeof(TC_INIT_TM_T), sts) ;

#ifdef DEBUG_ON
    if (debug_msg)
        {
        pr (P_LOG,"> Init %s Driver (tmid = %d):\n", tmid_to_tmname (cmd.tmid), cmd.tmid) ;
        pr (P_LOG,"\thead_set : 0x%x\n", head_set) ;
        }
#endif
    if (!( cmd.tmid == TM_LASER ))
        if ((cmd.tmid > MAX_TM) || (cmd.tmid < MAX_TC_TM))
            {
            tc_msg.gobble_data (sts) ;
            tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_INIT_TM);
            return ;
            }

    if (head_set != 1)
        {
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_msg (TC_BAD_HEAD_NUM, command, TC_R_INIT_TM);
        return ;
        }
    if (tc_glb_tip)
        {
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_msg (TC_RUNNING_TP, command, TC_R_INIT_TM);
        
        return ;
        }
    tc_glb_err = STS_OK ;     /* so that apdisp will do its job */
    status   = STS_OK ;

        /* get list of TMs to be loaded */
    cnt = get_tm_list (cmd.tmid, tm_list);

    if (cnt == 0)
        {               /* All heads had TM marked not present */
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_msg (TC_TM_NOT_PRESENT, command, TC_R_INIT_TM);
        return ;
        }
    else
        {
            /* bank and head_set assignments need the next list so init each */
        tm = NULL;
        for (i = 0; tm_list[i] != NULL; i++)
            {
            ptm = tm;
            tm  = tm_list[i];
            if (tm->init == (DEV_INIT_FCT_PTR)NULL)
                {
                tc_msg.gobble_data (sts) ;
                tc_msg.reply_nodata_msg (TC_TM_NOT_PRESENT, command, TC_R_INIT_TM);
                
                return;
                }

                /* call init routine for this TM */
            if (ptm != NULL)
                {
                if (!same_tm(ptm, tm)) /* don't do same TM again */
                    {
                    (*tm->init)(tm);
                    }
                else    /* ensure the same flt_code is looked at */
                    {
                    tm->flt_code = ptm->flt_code;
                    }
                }
            else /* first in list must always be done */
                {
                (*tm->init)(tm);
                }

            if (tm->flt_code != STS_OK)
                {
                status = tm->flt_code;
                }
                    /* Mark the TMs as loaded ok or not. */
            tm_mark_loaded (tm, (tm->flt_code == STS_OK)) ;
            }
        }
    tc_msg.reply_nodata_msg (status, command, TC_R_INIT_TM);
    if (!in_powerup)
        gen_mc_resources ();    /* be sure this TM is included */
    }
#endif // UNUSED_CADENCE

//this function init a TM, the difference from the above function is that this
//one use direct call instead of RPC
BOOL proc_init_tm (WORD tmid, LWORD *status)
    {
    DEV_ENT        *tm = 0;
    DEV_ENT        *ptm = 0;
    DEV_ENT        *tm_list[MAX_MC_TM_LIST_SIZE] = {0};
    COUNT           cnt = 0;
    COUNT           i = 0;

    TRACE trace("init_tm");

    if (debug_pwrup)
        pr (P_BTUP | P_OCS, "Init %s Driver (tmid = %d):\n", tmid_to_tmname (tmid), tmid) ;

    if ((tmid == TM_LASER ) ||
        (tmid > MAX_TM) ||
        (tmid < MAX_TC_TM))
        {
        if (status)
            *status = TC_BAD_TM_ID;
        if (debug_pwrup)
            printf("Can't init %s driver (tmid = %d) - illegal TM\n", tmid_to_tmname (tmid), tmid) ;
        return FALSE;
        }

    /* get list of TMs to be loaded, get_tm_list is defined in tc/tm_setup.c */
    cnt = get_tm_list (tmid, tm_list);

    if (cnt == 0)
        {               /* had TM marked not present */
        if (debug_pwrup)
            printf("Can't init %s driver, TM not found!\n", tmid_to_tmname (tmid));
        return FALSE;
        }
    else
        {
        tm = NULL;
        for (i = 0; tm_list[i] != NULL; i++)
            {
            ptm = tm; //save prev
            tm  = tm_list[i];
            if (tm->init == (DEV_INIT_FCT_PTR)NULL)
                {//no init routine
                return TRUE; //should be ok
                }

            /* call init routine for this TM */
            if (ptm != NULL)
                {//same_tm is defined in tc/tc_resources.c
                if (!same_tm(ptm, tm)) /* don't do same TM again */
                    {
                    (*tm->init)(tm);
                    }
                else    /* ensure the same flt_code is looked at */
                    {
                    tm->flt_code = ptm->flt_code; //fault code
                    }
                }
            else /* first in list must always be done */
                {
                (*tm->init)(tm);
                }

            if (tm->flt_code != STS_OK)
                {
                if (status)
                    *status = tm->flt_code; //save status
                }
            /* Mark the TMs as loaded ok or not.  see tc/tm_setup.c*/
            tm_mark_loaded (tm, (tm->flt_code == STS_OK)) ;
            }
        }

    //if (!in_powerup) //we are in power up
    //  gen_mc_resources ();    /* be sure this TM is included */
    return (tm->flt_code == STS_OK);
    }

//this function process sending an action packet to a TM,
//the first WORD of apk(apk[0]) should be the length of the
//whole action packet(in WORD, include itself and the tailing EOAP)
//Note: functionally, this function is the same as tc_send_apk()
BOOL proc_tm_apk(WORD tmid, WORD *apk, LWORD *status)
    {
    DEV_ENT  *tm_dev = 0; //the device entry

    //bound test tmid
    if ( tmid > TM_MAX_DEVICE_CODE) //255
        return FALSE;

    //if no apk, it's ok
    if (!apk)
        return TRUE;

    //get device from the global resource table
    tm_dev =  &(resources.restab[tmid]) ; //now the head is hard coded 1

    //verify that it's there
    if (!tm_dev || !tm_dev->loaded)
        {
        if (!using_sim)
            {
            if (status)
                *status = TC_TM_NOT_PRESENT;
            return FALSE;
            }
        else  //for simulator, just return
            return TRUE;
        }

    //ok, just send out action packet using the TM's action packet dispatch routine
    (*(tm_dev->apdisp))(apk, tm_dev);

    return TRUE;
    }

