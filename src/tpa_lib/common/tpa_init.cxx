/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa_init.c - initialize the TPA (from both the TC &
		the TPA sides).

	Created: Futien Chen (submitted by Don Organ - June 27, 1989)

	History:
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
         07-29-97  MWS  Removed M_TPA code.
         03-01-00  jhj  LTXun07690: Changed to derive keys from tcids.

 ***************************************************************************/

#include <stdio.h>

#if defined(__cplusplus)
/* this is ok becuase tpa_init.c should only be compiled as C++ */
#include "hw_driver.hxx"	
#endif

#include <tpa_stage3.h>
#include <ev_TM_cbit.hxx>
#include <mtplib/tcid.hxx>

#include <unistd.h>

#if defined (ENVISION_TC)
#include <RunTimeData.hxx>
#endif

/************************************************************************************/

#if defined(PHASE_TPA) || defined(ENVISION_TC) 
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include <stdlib.h>
 
extern int evIsSparcTPA;



#endif


#if defined(ENVISION_TC)		// set for EV_LIB and EXEC_LIB -not TPA or TPA_SIM

#ifdef PRIVATE
#undef PRIVATE
#endif
#include <sys/mman.h>
#include <sys/file.h>
#include <sys/ioctl.h>


int boot_prom_is_alive(int tpa_num);
#if defined(PHASE_EXEC_LIB)
void ghost_tc_init (int shm_key);
#endif
int evFindSparcTPA();
extern int evIsSparcTPA;

/*---------------------------------------------------
	ev_attach_hw_tpa()
  --------------------------------------------------- */
int ev_attach_hw_tpa (int device_number,  struct tpa_struct *ptr, int)
{
    TR_DEBUG2 (TPA_INIT, BIT_4, 0, "ev_attach_hw_tpa(device=%d tpa struct=%08x )",
	       device_number, ptr );

    tr_assert (device_number >= 0 && device_number < PHYSICAL_MAX_TPA);
    tr_assert (ptr != NULL);

    return ev_attach_sim_tpa(device_number, ptr, 0);

}				       /* ev_attach_hw_tpa() */

/*---------------------------------------------------
	tr_init_tpa()
	return 0 if suceeded, -1 if failed
  --------------------------------------------------- */
/* TPA initializations from the TC. */
#ifdef PHASE_EXEC_LIB
int
tr_init_tpa (int32 tpa_bits,
	int tcid,
	fifo_ptr* local_tc_to_tpa_fifo,
	fifo_ptr* local_micro_fifo,
	struct tpa_struct tpa_array[],
	int FOR_DEBUG( time_out ) )
#else
int
tr_init_tpa (int32 tpa_bits,
	int FOR_DEBUG( tcid ),
	fifo_ptr* local_tc_to_tpa_fifo,
	fifo_ptr* local_micro_fifo,
	struct tpa_struct tpa_array[],
	int FOR_DEBUG( time_out ) )
#endif
{
    int tpa_num;
    int tpa_mask = 1;
    
    int found_tpa = 0;
    
    TR_DEBUG6 (TPA_INIT, BIT_2, 0, "tr_init_tpa(tpa_bits=%02x, tcid=%d),&global_fifo=%08x, micro_fifo=%08, tpa array=%08x, time out=%d)",
	       tpa_bits, tcid,  local_tc_to_tpa_fifo, local_micro_fifo, tpa_array, time_out);
    
    START_FIFO_AREA = MAX_PROGRAM_ADDRESS;
    for(tpa_num = 0; tpa_num < PHYSICAL_MAX_TPA; tpa_num++) 
        {
            if (tpa_bits & tpa_mask) 
                if (ev_attach_hw_tpa (tpa_num, &tpa_array[tpa_num], tcid) != -1) 
                    {
                        local_tc_to_tpa_fifo[tpa_num] = (fifo_ptr) (tpa_array[tpa_num].base_ptr + GLOBAL_FIFO_TO_TPA);
			orig_global_tc_to_tpa_fifo = local_tc_to_tpa_fifo[tpa_num];
                        local_micro_fifo[tpa_num] = (fifo_ptr) (tpa_array[tpa_num].base_ptr + MICRO_FIFO);
			alternate_global_tc_to_tpa_fifo = (fifo_ptr) (tpa_array[tpa_num].base_ptr + ALT_GLOBAL_FIFO_TO_TPA);
                        tr_strobe_array = tpa_array[tpa_num].tpa_dpr -> tr_strobe_array;
                        TR_DEBUG2(TPA_INIT, BIT_0, 0, "tpa_array[%d].tpa_dpr->SunDVMA is %08x", tpa_num, tpa_array[tpa_num].tpa_dpr->SunDVMA);
                        TR_DEBUG1(TPA_INIT, BIT_0, 0, 
                                  "&tr_tpa[tpa_num].tpa_dpr->shmem_struct_area.change_keys[EVg_SIM_ONLINE] = %08x", 
                                  (unsigned long) &(tr_tpa[tpa_num].tpa_dpr->shmem_struct_area.change_keys[EVg_SIM_ONLINE]));
                        if (tpa_array[tpa_num].tpa_dpr->SunDVMA == NULL) 
                            { /* if tpa do not know about errors yet */
                                /* clear the local error location */
                                SetTpaErrorFlag(tpa_array[tpa_num].SunDVMA, 0);
                            }
/*
                        tpa_array[tpa_num].tpa_dpr->SunDVMA = GetSunDVMA_Address(tpa_num);
*/
                    } 
                else
                    found_tpa |= tpa_mask;
            TR_DEBUG1 (TPA_INIT, BIT_3, 0, "tr_init_tpa(): Enabled TPA#: %d : \n", tpa_num);
            tpa_mask = tpa_mask << 1;
        }
    
#if defined(PHASE_EXEC_LIB)
    ghost_tc_init (SHMEM_BASE(tcid) + TPA_TO_TC_KEY_OFFSET);
    ev_SCM_init ();
#endif

    if ( ! found_tpa) 
        {
            TR_DEBUG3 (TPA_INIT, BIT_3, 0, "tr_init_tpa(): global_fifo=%08x, micro_fifo=%08 , tr_strobe_array=%08x",
                       *local_tc_to_tpa_fifo, *local_micro_fifo, tr_strobe_array);
            return 0;
        } 
    else 
        {
            return -1;
        }
    
}				       /* tr_init_tpa() */




/*---------------------------------------------------
	ev_attach_sim_tpa()
  --------------------------------------------------- */
int ev_attach_sim_tpa (int device_number, struct tpa_struct* ptr, int)
{
    boolean new_flag;	/* flag to indicate whether the shared memory is initiallized */

    TR_DEBUG2 (TPA_INIT, BIT_8, 0, "ev_attach_sim_tpa(tpa_num=%d, tpa_struct ptr=%08x)",device_number, ptr);

    tr_assert (device_number >= 0 && device_number < PHYSICAL_MAX_TPA);
    tr_assert (ptr != NULL);
    tr_assert (tr_sp != NULL);

    int tcid = tr_sp->tcid;

    ptr -> shmem_dpr = (struct tpa_dpr_struct *) tr_get_shmem_ptr (SHMEM_BASE(tcid)+TPA0_KEY_OFFSET, EV_HW_TPA_SHARED_MEM_SIZE, &new_flag);

    tr_assert(ptr -> shmem_dpr != NULL);

    ptr -> tpa_dpr = ptr -> shmem_dpr;

    TR_DEBUG3 (TPA_INIT, BIT_8, 0, "ev_attach_sim_tpa(sim_tcid = %d new = %d tpa's tcid = %d",
		tr_sp->sim_tcid, new_flag, ptr->tpa_dpr->shmem_struct_area.tcid);

    ptr->tc_to_tpa_fifo	= &(ptr->tpa_dpr->tc_to_tpa_fifo_data[0]);

    orig_break_pt_fifo = ptr->tc_to_tpa_fifo;

    ptr->tpa_to_tc_fifo	= &(ptr->tpa_dpr->tpa_to_tc_fifo_data[0]);
    ptr->tpa_error_fifo = &(ptr->tpa_dpr->tpa_error_fifo_data[0]);
    ptr->tpa_inter_fifo = &(ptr->tpa_dpr->tpa_inter_fifo_data[0]);
    ptr->boot_io_area = (ev_boot_io_struct *) &(ptr->tpa_dpr->ev_boot_io_area);
    ptr->SunDVMA = &(ptr->tpa_dpr->SimSunDVMA[device_number]);
    ptr->StatementIdArea = &ptr->tpa_dpr->StatementIdArea;
    ptr->TPA_Dirty[device_number] = &(ptr->tpa_dpr->TPA_Dirty);
    tr_sp->tpa_process_id[device_number] = ptr->tpa_dpr->shmem_struct_area.tpa_process_id[device_number];
    tr_sp->tpa_group_id = ptr->tpa_dpr->shmem_struct_area.tpa_group_id;
    ev_dpr_sid_ptr = tr_tpa[0].StatementIdArea;

    TR_DEBUG2(TPA_INIT, BIT_9, 0 ,"ev_attach_sim_tpa(): tpa_dpr > tcid = %d process id = %d",
        ptr->tpa_dpr->shmem_struct_area.tcid, ptr->tpa_dpr->shmem_struct_area.tpa_process_id[device_number]);


    TR_DEBUG3 (TPA_INIT, BIT_9, 0, "ev_attach_sim_tpa(): tpa_dpr=%08x tc_to_tpa_fifo=%08x tpa_to_tc_fifo=%08x", ptr -> tpa_dpr, ptr->tc_to_tpa_fifo, ptr->tpa_to_tc_fifo);
    return(0); /* sucessful */
}				       /* ev_attach_sim_tpa() */

/*---------------------------------------------------
	tr_shmem_tpa_init()
	Initialize shared memory for emulated TPAs.
  --------------------------------------------------- */
 /* TPA initializations from the TC. */
void
tr_shmem_tpa_init (int32 tpa_bits, int tcid, fifo_ptr* local_tc_to_tpa_fifo, fifo_ptr* local_micro_fifo, struct tpa_struct tpa_array[])

{
    SharedMemory::lock shmLock;
    boolean found_tpa = (boolean)0;
    int tpa_num;
    int tpa_mask = 1 ;

    TR_DEBUG5 (TPA_INIT, BIT_6, 0, "tr_shmem_tpa_init(tpa_bits=%d, tcid=%d, &global_fifo=%08x, &micro_fifo=%08x, tpa_array=%08x)",
	       tpa_bits, tcid, local_tc_to_tpa_fifo, local_micro_fifo, tpa_array);

    tr_assert (local_tc_to_tpa_fifo != NULL);
    tr_assert (local_micro_fifo != NULL);
    tr_assert (tpa_array != 0);


    for(tpa_num = 0; tpa_num < PHYSICAL_MAX_TPA; tpa_num++) 
        {
            if (tpa_bits & tpa_mask) 
                {
                    if (ev_attach_sim_tpa (tpa_num, &tpa_array[tpa_num], tcid) != -1) 
                        {
                            if ( !found_tpa ) 
                                {
                                    int TpaKeyOffset = TPA_GLOBAL_KEY_OFFSET;
                                    
                                    *local_tc_to_tpa_fifo = (fifo_ptr) tr_get_shmem_ptr (SHMEM_BASE(tcid)+ TpaKeyOffset, 
                                                                                          GLOBAL_FIFO_SIZE, NULL);
				    orig_global_tc_to_tpa_fifo = *local_tc_to_tpa_fifo;

                                    TpaKeyOffset = TPA_MICRO_KEY_OFFSET;
                                    *local_micro_fifo = (fifo_ptr) tr_get_shmem_ptr (SHMEM_BASE(tcid) + TpaKeyOffset, 
                                                                               MICRO_FIFO_SIZE, NULL);
                                    tr_assert(local_micro_fifo != NULL);
                                    tr_assert(local_tc_to_tpa_fifo != NULL);

				    // get the alternate_global_tc_to_tpa_fifo
				    TpaKeyOffset = TPA7_KEY_OFFSET;
                                    alternate_global_tc_to_tpa_fifo = (fifo_ptr) tr_get_shmem_ptr (SHMEM_BASE(tcid)+ TpaKeyOffset, 
                                                                                          ALT_GLOBAL_FIFO_SIZE, NULL);
                                    found_tpa = (boolean)(!found_tpa);
                                }
                            TR_DEBUG1 (TPA_INIT, BIT_7, 0, "tr_shmem_tpa_init(): enabled tpa#:%d:",tpa_num);
                        }
                }
            tpa_mask = tpa_mask << 1;
        }

    if (!found_tpa) {
        tr_error_handler ( ERR_FATAL, TPA_INIT, ERR_TR, "EVTPADIED", 0, __FILE__, __LINE__,
                "Cannot find specified tpa_server" );
    }
#if defined(PHASE_EXEC_LIB)
    ghost_tc_init (SHMEM_BASE(tcid) + TPA_TO_TC_KEY_OFFSET);
    ev_SCM_init ();
#endif

	
    TR_DEBUG1 (TPA_INIT, BIT_7, 0, "tr_shmem_tpa_init(): global_fifo=%08x", *local_tc_to_tpa_fifo);
    TR_DEBUG1 (TPA_INIT, BIT_7, 0, "tr_shmem_tpa_init(): micro_fifo=%08x", *local_micro_fifo);

}				       /* tr_shmem_tpa_init */

#endif				       /* ENVISION_TC */


void evIntializeAttRelay()
{
    for (int ii =0; ii < MAX_TESTER_PINS; ii++) {
#if defined (PHASE_EXEC_LIB) || defined (PHASE_EV_LIB)
      tr_tpa[0].tpa_dpr ->HVAttenuatorFlag[ii] = 1;

#elif defined (PHASE_TPA) || defined (PHASE_TPA_SIM)
      tpa_dpr ->HVAttenuatorFlag[ii] = 1;
#endif

  }
}


void evSetAttRelayFlag(int chan, boolean flag)
{
    if ( (chan >= 0) && (chan < MAX_TESTER_PINS) ) {
#if defined (PHASE_EXEC_LIB) || defined (PHASE_EV_LIB)
        tr_tpa[0].tpa_dpr ->HVAttenuatorFlag[chan] = flag;

#elif defined (PHASE_TPA) || defined (PHASE_TPA_SIM)
	tpa_dpr ->HVAttenuatorFlag[chan] = flag;
#endif
    }
}

/* ***************************************************************************** */

int32 tpa_dpr_struct::
GetCachedTermMode (int32 tch) const
{
    int32 cached_value = 0;
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	cached_value = CachedTermMode [tch];
    }
    return (cached_value);
}

/* ***************************************************************************** */
#if defined (PHASE_TPA) || defined (PHASE_TPA_SIM)

#include <ev_stored_state.h>
#include <hwp.h>

void tpa_dpr_struct::
SetCachedCmpDiffMode (int32 tch, int32 value)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	CachedCmpDiffMode [tch] = value;
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    // 32_to_64_porting
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&CachedCmpDiffMode [tch]), value);
	}
    }
}

/* ***************************************************************************** */

void tpa_dpr_struct::
ResetCachedCmpDiffMode ()
{
    memset (CachedCmpDiffMode, char(0), sizeof(CachedCmpDiffMode));
}

/* ***************************************************************************** */

void tpa_dpr_struct::
SetCachedTermMode (int32 tch, int32 value)
{
    if ((tch >= 0) && (tch < MAX_TESTER_PINS)) {
	CachedTermMode [tch] = value;
	if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
	    // 32_to_64_porting
	    Current_SS_Open -> Write (ev_sb_blk::CatchUpdate, reinterpret_cast<uintptr_t>(&CachedTermMode [tch]), value);
	}
    }
}

/* ***************************************************************************** */

void tpa_dpr_struct::
ResetCachedTermMode ()
{
    memset (CachedTermMode, char(0), sizeof(CachedTermMode));
}

/* ***************************************************************************** */
#endif

