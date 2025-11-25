/*
** mclk_drvr.c    -- Master Clock driver
**
**
**   This source file is the property of LTX Corporation.
**             Copyright 1998, LTX Corporation
**
** Revision History:
**
**  02-12-04    son     Alignment project: removed TCOS-related codes
**  02-04-18    phu     Added CAST_OK to a LWORD pointer conversion
**  00-12-06    ll      SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
**                      state size was set to 0.
**  99-11-11    cheil   Setting mclk_sys_state to TRUE if a
**                      system stored state request is received.
**  99-05-19	aday	Cadence / Envision speedup project
**  98-05-04    cheil   Created.
**
*/

#include <stdio.h>
#include <stdlib.h>
#include "include/rrt.h"
#include "include/status.h"
#include "include/mclk_drvr.ph"
#include "include/apdisp.ph"
#include "include/global_opcodes.h"
#include "include/mclk_disp_tab.ph"
#include "include/mclk_ops.ph"
#include "include/mclk_opcodes.h"
#include "include/mclk_defs.h"
#include "include/mclk_globals.ph"
#include "include/mclk_sts.h"
#include "include/tc_mm.h"
#include "include/tc_sts.h"
#include "include/tc_runtimes.ph"
#include "include/head_util.h"
#include "include/ltx_lib.h"
#include "include/tc_pr.h"

extern BOOL using_sim;

/************************************************************************************
 *
 *  Driver Entry Points
 *
 ************************************************************************************
 */

/*-h- VOID mclk_init(DEV_ENT *dev)
 *      
 *      dev -  Pointer to the MCLK entry in the resource table to be used/
 *
 *  This routine is executed during powerup time to initialize all data
 *  structures used by the master clock tm.
 *
 */

VOID mclk_init(DEV_ENT *dev)
    {

    WORD          sources_to_init = 0x0000;
    LWORD         status;

    /* Assume everything will be ok */
    status = STS_OK;

    if (!mclk_registers)
        {
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            {
            if (dev->base.bptr)
                {
#ifdef DEBUG_MCLK
            pr (P_LOG,"MCLK registers base address : %x\n", dev->base.bptr);
#endif
                mclk_registers = (CAST_OK MCLK_REGISTERS *) dev->base.bptr;
                }
            }
        /* else */
        /* #endif */
        if( using_sim || (!using_sim && !dev->base.bptr) )
            {
             mclk_registers = (MCLK_REGISTERS *) tcalloc(sizeof(MCLK_REGISTERS), 1);
#ifdef DEBUG_MCLK
             pr (P_LOG,"MCLK register area allocated at : %lx\n", (LWORD)mclk_registers);
#endif        
             if (!mclk_registers)
                 {
                 status = TC_OUT_OF_MEMORY;
                 }
            }
        }

    /* Check if we already allocated memory for the TM's data space */
    if (!dev->data_space && status == STS_OK)
        {
        /* Data space not allocated yet         */
        /* Let's try to get some memory for it */
        dev->data_space = (BYTE *) tcalloc (sizeof(MCLK_DATA_SPACE), 1);
        
        if (dev->data_space)            
            {
            /* Memory allocated, so save pointer to memory area to be used */
            /* as the TM's data space                                      */
            mclk_data_space = (CAST_OK MCLK_DATA_SPACE *) dev->data_space;

            /* Now allocate memory for the individual sources data space */
            mclk_data_space->src1 = (SRC_DATA_SPACE *) tcalloc(sizeof(SRC_DATA_SPACE), 1);
            mclk_data_space->src2 = (SRC_DATA_SPACE *) tcalloc(sizeof(SRC_DATA_SPACE), 1);

            /* Check if we were able to get memory for both sources */
            if (mclk_data_space->src1 && mclk_data_space->src2)
                {
                /* Initialize generic routines required by the TC with */
                /* appropriate routines                                */
                dev->get_data = mclk_read_data;    /* obtain data from tm */
                dev->ckdisp   = tctm_ckdisp;       /* cookie dispatcher   */
                dev->apdisp   = mclk_disp;         /* action packet disp. */
                }
            else
                {
                /* No memory left for our source's data space */
                status = TC_OUT_OF_MEMORY;
                }
            }
        else
            {
            /* Oops. No memory left. Buy more memory! */
            /* (Or fix some memory leak!)             */
            status = TC_OUT_OF_MEMORY;
            }
        }

    /* If all ok so far, then is time to initialize the clock sources */
    if (status == STS_OK)
        {
            {
             mclk_data_space->previous_state.src1_user_frequency   =
                 MCLK_DEFAULT_FREQ;        
             mclk_data_space->previous_state.src1_actual_frequency =
                 MCLK_DEFAULT_FREQ;        
             mclk_data_space->previous_state.src1_pm_divider       =
                 MCLK_DEFAULT_PM_DIV;        
             mclk_data_space->previous_state.src2_user_frequency   =
                 MCLK_DEFAULT_FREQ;        
             mclk_data_space->previous_state.src2_actual_frequency =
                 MCLK_DEFAULT_FREQ;;        
             mclk_data_space->previous_state.src2_pm_divider       =
                 MCLK_DEFAULT_PM_DIV;        
             mclk_data_space->previous_state.aws_divider           =
                 MCLK_DEFAULT_AWS_DIV;        
             mclk_data_space->previous_state.src2_divider          =
                 MCLK_DEFAULT_SRC2_DIV;            
            }
        mclk_data_space->cur_head = 1;

        /* Initialize clock distribution board to its standard setup */
        mclk_registers->wbs_src        = 0;
        mclk_registers->sms_src        = 0;
        mclk_registers->pm_src         = 0;
        mclk_registers->spare_src      = 0;
        mclk_registers->src1_disable    = FALSE;
        mclk_registers->src2_disable    = FALSE;
        mclk_registers->ext_src_disable = 3;
        if( using_sim )
            {
        mclk_dump_reg(&mclk_registers->wbs_src,          
                      sizeof(mclk_registers->wbs_src));
        mclk_dump_reg(&mclk_registers->sms_src,          
                      sizeof(mclk_registers->sms_src));
        mclk_dump_reg(&mclk_registers->pm_src,          
                      sizeof(mclk_registers->pm_src));
        mclk_dump_reg(&mclk_registers->spare_src,          
                      sizeof(mclk_registers->spare_src));
        mclk_dump_reg(&mclk_registers->src1_disable,        
                      sizeof(mclk_registers->src1_disable));
        mclk_dump_reg(&mclk_registers->src2_disable,          
                      sizeof(mclk_registers->src2_disable));
        mclk_dump_reg(&mclk_registers->ext_src_disable,     
                      sizeof(mclk_registers->ext_src_disable));
            }
        
        /* Let's initialize (reset) all existing sources */
	sources_to_init = MCLK_ALL_SRCS;

        /* Call the reset routine (the same used when a RESET MCLK is executed */
        status = mclk_reset(&sources_to_init, dev);

        mclk_data_space->cur_head = NO_HEAD;

        }

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- mclk driver initialization finished\n");
    /* #endif */

    dev->flt_code = status;

    /* Generate a fault if something went wrong */
    if (status != STS_OK)
        {
        gen_fault(status, NO);
        }
   
    /* All done. */
    return;
    
    }

/*-h- VOID mclk_disp(WORD *ap, DEV_ENT *dev)
 *
 *      ap  -   action packet
 *      dev -   device to be used for execution
 *
 *  This is the dispatcher routine for the master clock tm. All action packets
 *  directed to this tm pass thorugh here. We only deal with the ones that
 *  interest us.
 *
 */
VOID mclk_disp(WORD *ap, DEV_ENT *dev)
    {
    WORD    len;      /* Length of the action packet         */
    WORD    opcode;   /* Operation code in the action packet */
    WORD    cky;
    LWORD   status;

   len = *ap++;

   opcode = *ap++;

   /* Assume everything will be ok */
   status = STS_OK;

   if (opcode <= TM_MAX_GLOBAL_OP)       
       {
#ifdef DEBUG_MCLK
       pr (P_LOG,"MCLK : Received Global Opcode : %d\n", opcode);
#endif
       /* If this is a "global" opcode then process only the ones we are */
       /* interested into                                                */
       switch (opcode)
           {
           case TM_ALLOT_SS:
               {
               /* We've been asked to set up the stored states table */
               status = mclk_state_size(ap, dev);
               break;
               }
           case TM_RESTORE_STATE:
               {
               /* Someone needs a system stored  state to be restored */
               mclk_sys_state = TRUE;
               status = mclk_load_state(ap, dev);
               mclk_sys_state = FALSE;
               break;
               }
           case TM_STORE_STATE:
               {
               /* Time to save the current TM state */
               mclk_sys_state = TRUE;
               status = mclk_store_state(ap, dev);
               mclk_sys_state = FALSE;
               break;
               }
           case TM_SET_ACTIVE_HEAD:
               {
               /* We are changing heads */
               status = mclk_set_head(ap, dev);
               break;
               }
           case TM_EXEC_COOKIE: 
               {
               cky = *ap++;
               if( cky == CK_REINITIALIZE )
                   {
                   /* release stored state memory */
                   if (mclk_data_space->state_table)
                       {
                       tcfree(mclk_data_space->state_table);
                       mclk_data_space->state_table = NULL;
                       }
                   }
               }
               break;

         }
       }
   else if (opcode <= MCLK_MAX_OPCODE)
       {
       /* This must be a MCLK opcode.                  */
#ifdef DEBUG_MCLK
       pr (P_LOG,"MCLK : Received mclk opcode : %d\n", opcode-TM_MAX_GLOBAL_OP);
#endif
       /* Call the appropriate routine to deal with it */
        status = (*mclk_disp_tab[opcode - TM_MAX_GLOBAL_OP-1].fn)(ap, dev);
       }
   else
       {
#ifdef DEBUG_MCLK
       pr (P_LOG,"MCLK : Received bad opcode : %d\n", opcode);
#endif
       /* We received something we are not ready to deal with */
       status = MCLK_BAD_OPCODE;
       }

   
   dev->flt_code = status;

   /* Generate a fault if something went wrong */
   if (status != STS_OK)
       {
       gen_fault(status, NO);
       }

   return;
   }
   
/*-h- VOID mclk_read_data(DEV_ENT *dev)
 *
 *      dev -   device to be used for execution
 *
 *  This routine is executed at the end "read action packet" processing. 
 *  This routine only returns a pointer to the area where the requested   
 *  is available. The driver must be sure the correct data is there before
 *  finishing processing of the read action packet.
 *
 */
LWORD *mclk_read_data(DEV_ENT *dev)
    {
    return((CAST_OK LWORD *) &mclk_data_space->readback_data);
    }


VOID mclk_convert_into_bcd(DOUBLE frequency, PTS_FREQ *bcd)
    {

    TEXT str[14];
    BYTE i;
    
    sprintf(str, "%14.3f", frequency);

    

    for (i = 0; i < sizeof(str); i++)
        {
        if (str[i] == ' ')
            str[i] = 0;
        else
            str[i] -= '0';
        }
 
    /* GHz */
    bcd->GHz = str[0];

    /* MHz */
    bcd->MHz = (str[1] << 8) | (str[2] << 4) | str[3];

    /* KHz */
    bcd->KHz = (str[4] << 8) | (str[5] << 4) | str[6];

    /* Hz */
    bcd->Hz = (str[7] << 8) | (str[8] << 4) | str[9];
        
    /* mHz */
    bcd->mHz = (str[11] << 8) | (str[12] << 4) | str[13];

    }
        
/* #if ! defined( SUN_TCOS ) */

VOID mclk_dump_reg(VOLATILE VOID *ptr, WORD size)
    {
    if( !using_sim )
        return;
    WORD i;

    WORD *reg_addr;

    if (mclk_sqa_mode_enabled)
        {
        reg_addr = (WORD *) ptr;
        
        for (i = 0; i < size/sizeof(WORD); i++)
            {
            fprintf(mclk_reg_log, "Base: %8.8lx   Offset: %3.3x   Contents: %4.4x\n",
                                   (LWORD)(reg_addr + i),
                                   (reg_addr + i - (WORD *) mclk_registers)*sizeof(WORD),
                                  *(reg_addr + i) );
            }
    
        fflush(mclk_reg_log);
        }
    }
/* #endif */


/* this function free the memory allocated for TM_MCLK data space*/
VOID free_mclk_data_space(DEV_ENT *tm)
    {
    if (tm && tm->data_space)
        {
        if (((MCLK_DATA_SPACE *)tm->data_space)->src1)
            tcfree(((MCLK_DATA_SPACE *)tm->data_space)->src1);
        if (((MCLK_DATA_SPACE *)tm->data_space)->src2)
            tcfree(((MCLK_DATA_SPACE *)tm->data_space)->src2);
        tcfree (tm->data_space);
        }
    }
