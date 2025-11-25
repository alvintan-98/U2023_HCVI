/**********************************************************************
 *  Module:     rt_pg_ctrl.c
 *  Purpose:    This file contains the run time library for Kalos2 
 *              PG Static Control.
 *  Document:   $/Kalos2/Doc/rt_pg.fm
 *
 *  Error Handling:
 *
 *    1. Check UINT values to be within range;
 *    2. Check pointers to be not null;
 *
 **********************************************************************/

#include <stdio.h>
#include "rt_pg.h"
#include "system/src/rtlib/rt_pg_internal.h"
#include "rt_system.h"
//#include "hwconf.h"
#include "rt_i960.h"
#include <iomanip>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>

#define DUMMY_READ  5 


STATUS rt_pg_precondition_for_pat_burst(UINT omni, UINT uram_addr, UINT reset)
{
	BOOL busy;
	UINT pc, i;

	/* check pg status */
	rt_pg_get_busy(&busy);

	if (busy) {
		printf("rt_pg_start: PG busy\n");
		return ERROR;
	}

        /* check for illegal omni value */
        if (!rt_is_valid_omni(TRUE, omni, "rt_pg_start"))
                return ERROR;

	/*check for illegal uram address value*/
	if (uram_addr != 0xffffffff)
		if (!rt_is_valid_value(uram_addr, S_PG_URAM0 - 1, "uram_addr", "rt_pg_start"))
			return ERROR;	

	/*check for illegal reset value*/
	if (!rt_is_valid_value(reset, (RT_RST_PG | RT_RST_FP), "reset", "rt_pg_start"))
		return ERROR;	

	/*determine the uram address*/
	if (uram_addr == 0xffffffff) /*if uram==0xffffffff, continue where it left off*/
		//pc=K2read(OMNI0, R_PG_URAM_ADD) + 1;
		pc=K2read(omni, R_PG_URAM_ADD) + 1;
	else
		pc=uram_addr;

	/*put the uram in read mode. Must be done prior to reset*/
	K2readOffset(omni, R_PG_URAM0, pc); 
	K2readOffset(omni, R_PG_URAM1, pc);
	K2readOffset(omni, R_PG_URAM2, pc);
	K2readOffset(omni, R_PG_URAM3, pc);
	K2readOffset(omni, R_PG_URAM4, pc);
	K2readOffset(omni, R_PG_URAM5, pc);
	K2readOffset(omni, R_PG_URAM6, pc);
	K2readOffset(omni, R_PG_URAM7, pc);
	K2readOffset(omni, R_PG_URAM8, pc);
	K2readOffset(omni, R_PG_URAM9, pc);
	K2readOffset(omni, R_PG_URAM10, pc);
	K2readOffset(omni, R_PG_URAM11, pc);
	K2readOffset(omni, R_PG_URAM12, pc);
	K2readOffset(omni, R_PG_URAM13, pc);

	/*check reset flags*/
	if (reset & RT_RST_PG) {
	   K2write(ASICS, R_SYS_RESET, 0x4); /*reset OM_RST_PG and IC_RST_PG*/          
	   K2write(ASICS, R_SYS_RESET, 0); /*deassert reset*/ 
           K2write(omni, R_SYS_DUMMY, 0);
        }
	
	if (reset & RT_RST_FP) {
	   K2write(omni, R_SYS_RESET, 0x2); /*reset*/
	   K2write(omni, R_SYS_RESET, 0); /*deassert reset*/
           K2write(omni, R_SYS_DUMMY, 0);
        }

	K2write(omni, R_PG_URAM_ADD, pc); /*set uram addr*/

	/*wait for everything to settle down */
	//rt_timer_wait_smart_timer();

	return OK;
}

STATUS rt_pg_start(UINT omni, UINT uram_addr, UINT reset, REAL timeout)
{
    if ( rt_pg_precondition_for_pat_burst(omni, uram_addr, reset) != OK ) 
	{
	    return ERROR;
	}
    
    /* start pg burst*/
    K2write(omni, R_SYS_PG_START, 1);

    /* wait for end of burst (optional) */
    if (rt_pg_wait(timeout,TRUE)!=OK)
	{
	    printf("rt_pg_start: timer timeout. PG Abort!\n");
	    return ERROR;
	}
	return OK;
}


STATUS rt_pg_wait(REAL timeout, BOOL bStopOnTimeout)
{
	BOOL busy=TRUE;

	/* non-blocking */
	if (timeout < 0.0)
		return OK;

	/* Start of PG BUSY loop */
	//printf("#PGBURST Begin\n");

	/* blocking + no timeout */
	if (timeout == 0.0)
	{
loop1:
		while (busy)
			rt_pg_get_busy(&busy);
#if RECHECK_WAIT
		{
			int i;
			for (i=0; i<RECHECK_WAIT; i++)
			{
				rt_pg_get_busy(&busy);
				if (busy)
				{
					RtBusyError("rt_pg_wait: Intermittent Busy");
					goto loop1;
				}
			}
		}
#endif
	}

	/* blocking + timeout */
	else
	{
		rt_timer_set_smart_timer(timeout);
loop2:
		while (busy)
		{
			rt_timer_get_smart_timer(&timeout);
			if (timeout == 0.0)
			{
#if RECHECK_WAIT
				{
					int i;
					for (i=0; i<RECHECK_WAIT; i++)
					{
						rt_timer_get_smart_timer(&timeout);
						if (timeout != 0.0)
						{
							RtBusyError("rt_pg_wait: Intermittent Timeout");
							goto loop2;
						}
					}
				}
#endif
			//	printf("#PGBURST End\n");
				if (bStopOnTimeout)
					rt_pg_stop();
				return ERROR;
			}
			rt_pg_get_busy(&busy);
		}
#if RECHECK_WAIT
		{
			int i;
			for (i=0; i<RECHECK_WAIT; i++)
			{
				rt_pg_get_busy(&busy);
				if (busy)
				{
					RtBusyError("rt_pg_wait: Intermittent Busy");
					goto loop2;
				}
			}
		}
#endif
		/* check remaining omnis */
		rt_timer_clear_smart_timer();

	}

	/* End of PG BUSY loop */
	//printf("#PGBURST End\n");

	/* Check that the other omnis are also stopped */
//      if (g_tester_mapped || CfgGetSysInfo(CFG_KSIMACTIVE))
	{
		int i;
		for (i=1; i<n_omni; i++)
		{
			if (K2read(OMNI0+i,R_PG_BUSY))
			{
				printf("rt_pg_wait: OMNI%d still busy\n",i);
				return ERROR;
			}
		}
	}
	return OK;
}

STATUS rt_pg_stop(void)
{
	K2write(OMNI, R_SYS_PG_STOP, 1); /* stop patgen   */

	/* Wait for it to finish */
	if (rt_pg_wait(USEC(500),FALSE)!=OK)
	{
		printf("rt_pg_stop: timer timeout\n");
		return ERROR;
	}
	return OK;
}


STATUS rt_pg_get_busy(BOOL *busy)
{
   UINT i;

	if (rt_is_null_pointer((UINT *) busy, "busy", "rt_pg_get_busy")) 
		return ERROR;

	*busy = FALSE;
//	if ( g_tester_mapped || CfgGetSysInfo(CFG_KSIMACTIVE)  )
        for (i=0; i<n_omni; i++)
		*busy |= K2read(OMNI0+i, R_PG_BUSY); 

	return OK;
}


STATUS rt_pg_set_stop_on_fail(UINT omni, BOOL sof)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_stop_on_fail"))
		return ERROR;

	K2write(omni, R_PG_STOP_SF, sof ? 1 : 0);

	return OK;
}

STATUS rt_pg_set_tot_sf(UINT omni, BOOL sf_one)
{
	if (!rt_is_valid_omni(TRUE, omni, "rt_pg_set_tot_sf"))
		return ERROR;

	K2write(omni, R_PG_TOT_SF_SEL, (sf_one ? 1 : 0));

	return OK;
}
