/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.
	Module: tpa_globals.c - Global variables used in the TPA server.

	Created: Don Organ - October 10, 1989

	History:
	  3-15-90 .MED.	Added catch memory initialization call.
	  4-19-90 .MED. Added a couple of sw_test flags for Don.
	  6-24-93  vas  Revised #ifdef DS/MM for multiple TPAs
	  2-17-94  vas  Added check and global flag for second TPAT on D50
	  6-30-95  vas  Deleted references to ev_ts
	 12-18-96  vas  Updated for Delta NT (SPR LTXtr08407)
	 04-07-97  vas  Updated for Delta NT w/wo TPATNT (SPR LTXtr08407)
	 06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
	 06-24-97  vas  Updated for improved register R/W handling (SPR LTXtr11584)
	 07-29-97  MWS  Removed M_TPA code.
	 07-23-98  vas  Revised to expand to 1024 pins for Fusion HF (SPR LTXsj22201)
         03-01-00  jhj  LTXun07690: Added shared memory between TC and TPA.
         03-16-00  jhj  LTXun09947: Added comments for known problems.

 ***************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <sys/time.h>
#include <time.h>
#include <tpa_stage3.h>
#include <car.h>
#include <tpa_context.h>
#include <ev_stored_state.h>
#include <force_trap.h>
#include <stdarg.h>
#include <mtplib/tcid.hxx>
#include <simreg.hxx>
#include <cstdint>

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

/* GCC uses std iostreams */
#include <new>
using namespace std;
extern void ev_PT_reset();
extern void ev_init_tpa_config();


int32 ev_bft_array::LastCalTabID = 0;
int physical_tpa_number = 0;
int tester_tcid = EVX_TESTER_TCID;


static double clock1_timeval = 0;

int boot_routine(signed int routine_id, void *arg, void *ret)
{

        int returnval = 0;
        switch(routine_id) {
                case SRAM_READ:
                case SRAM_WRITE:
                case TPA_CONFIG:
                case CACHE_ENABLE:
                case CACHE_DISABLE:
                case VME_INTER:
                case SET_PAT: 
                        break; 
                case VSB_PEEK:
                                *((int *) ret) = 1;
                                returnval = 1;
                        break;
                case CLKD_READ:
                {
                        double val = 0.0;
                        struct timeval tval;
                        gettimeofday(&tval, NULL);
                        val = (double) tval.tv_usec;
                        val += (double) tval.tv_sec * 1e6;
                        *((double *) ret) = val;
                        returnval = 1;
                }
                        break;
                case READ_CLOCK:
                {
                        double val = 0.0;
                        struct timeval tval;
                        gettimeofday(&tval, NULL);
                        val = (float) tval.tv_usec;
                        val += (float) tval.tv_sec * 1e6;
                        *((float *) ret) = val;
                        returnval = 1;
                }
                        break;
                case CLK1_SET:
                {
                        float val = 0.0;
                        struct timeval tval;
                        gettimeofday(&tval, NULL);
                        val = (double) tval.tv_usec;
                        val += (double) tval.tv_sec * 1e6;
                        clock1_timeval = val + *((double *) ret);
                        returnval = 1;
                }
                        break;
                case CLK1_STOP:
                {
                        clock1_timeval = 0.0;
                        returnval = 1;
                }
                        break;
                case CLK1_READ:
                {
                        float val = 0.0;
                        struct timeval tval;
                        gettimeofday(&tval, NULL);
                        val = (double) tval.tv_usec;
                        val += (double) tval.tv_sec * 1e6;
                        *((double *) ret) = (clock1_timeval-val < 0.0 ? 0.0 :  clock1_timeval-val);
                        returnval = 1;
                }
                        break;
                case CKSUM_BLK:
                {
                        /* This code doesn't do anything anyways...
                        
                        int cnt = *((int *) ret);
                        unsigned int *ptr = (unsigned int *) arg;
                        volatile unsigned int Sum;
                        Sum = 0;
                        for(; cnt > 0 && ptr != (unsigned int *) 0; cnt-- ) {
                                Sum = Sum + *(ptr++);
                        }
                        Sum = ~Sum;
                        if (!Sum) {
                                Sum = (unsigned int) &ptr;
                        }
                        */
                        returnval = 1;
                }
                        break;
                case READ_CHAR:
                                *((char *) ret) = getchar();
                                returnval = 1;
                        break;
                case WRITE_CHAR:
                                putchar(*((char *)arg));
                                returnval = 1;
                        break;
        }

        return returnval;

}
int (*ev_boot_routine)(...) = (int (*)(...)) boot_routine;

/*********************************************************************************/
/*********************************************************************************
	Global variables used throughout the TPA server
 *********************************************************************************/
/*********************************************************************************/

/*** Keep track of the number of times tpa_server has respawned ***/
int __DumpedPacket = 0;

tp_rec_t 	*cxt 			= NULL;
ev_StoredState 	*Current_SS_Open 	= (ev_StoredState *) NULL;
bool ev_DISABLE_ABORTPAT_FIX = false;
// NO MORE 68K TPA
uintptr_t ev_TPAT_Register_Pointer = 0;
uintptr_t ev_TLBD_Pointer = 0;
uintptr_t ev_TPAT_Memory_Pointer = 0;
uintptr_t ev_LBUS_Pointer = 0;
uintptr_t ev_TC_Pointer = 0;
uintptr_t ev_GPCI_digital_cntrl_Pointer = 0;
uintptr_t ev_GPCI_testhead_cntrl_Pointer = 0;
int ev_GPCI_System = 0;

unsigned32 START_FIFO_AREA = MAX_PROGRAM_ADDRESS;

// This needs to be before gloabal variable context_list declaration
// due to its dependancy on GpidPtrArray during the static destrution
// This is a temp. solution (Make correct fix by Dynamically allocating
// and deallocating from the context_list contructor/destructor)
int32 CpmOverlayMemoryMap[EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE][MAX_CPM_BOARDS];
VIntArray OverlayDataBlock::PostProcessOverlayIds (BASE_SHMINFO, -1, 32, 32);
int32 OverlayDataBlock::VectorStorageLookup[4][EV_MAX_CPM_SIZE >> 2];
VInt2dArray ev_MSD_SSId::MSD_SSId_Array (BASE_SHMINFO, 0, 16, 0, ev_MaxSite, 0);

ev_StoredStateArray *Global_SS_Array;
ev_PinGrpArray working_grps;

tp_rec_t_list &context_list()
{
    static tp_rec_t_list *instance = new tp_rec_t_list;
    return *instance;
}

/* Use double for storage allocator, to ensure if any member in ev_RegHandler is double, it is correctly alligned */
static double evReg_storage[(sizeof(ev_RegHandler)/sizeof(double)) + 1];
ev_RegHandler &evReg = *((ev_RegHandler *)evReg_storage);  /* register R/W handler */

/* global tpa dynamic config structure */
/* Use double for storage allocator, to ensure if any member in EV_TpaDConfig is double, it is correctly alligned */
static double ev_conf_storage[(sizeof(EV_TpaDConfig)/sizeof(double)) + 1];
EV_TpaDConfig &ev_conf = *((EV_TpaDConfig *) ev_conf_storage);

ev_TC_Globals *ev_TC_dpr;
struct tpa_dpr_struct *tpa_dpr;
struct tpa_dpr_struct *evTPA_dpr[4] = { NULL, NULL, NULL, NULL};	/* points all the tpa_dpr memories */
int MAX_TESTER_PINS = 1024;
boolean evC_VX5_TESTER = FALSE;

ev_boot_io_struct *ev_boot_io_area;
int32 sim_id = 0;		       /* VERILOGPORT + sim_id = real verilog port */
const char *verilog_host = "enterprise";
int32 sk_tpa_number;		       /* = physical_tpa_number << 24 */
union MSG msg;

simreg_class registerbuf;
/* The FIFOs used in TC <-> TPA communication. */
fifo_ptr global_tc_to_tpa_fifo;
fifo_ptr evTPA_tpa_inter_fifo[PHYSICAL_MAX_TPA];
fifo_ptr micro_fifo;
fifo_ptr orig_global_tc_to_tpa_fifo;
fifo_ptr orig_break_pt_fifo;
fifo_ptr alternate_global_tc_to_tpa_fifo;

int tr_sw_test_trace		= 0;	/* see globals.cxx in rtm */
boolean tr_suppress_errors 	= FALSE;
int tr_error_count 		= 0;

boolean second_tpat		= FALSE;            /* TRUE if a second TPAT is installed for a TPA */
int PinsPerTPA			= PINS_PER_TPA;	    /* Defines the number of pins per TPA based on the dynamic configuration */
boolean tpatnt    		= FALSE;            /* TRUE if TPATNT is installed for a TPA */

HFMLookupManagement hfm_lookup_management;

evP_DpmosPidArray Global_DpmosArray;

/************************************************************
 *       Local static variable to keep track of stuff here  *
 ************************************************************/

static signed int sizeof_dpr = 0;		/* sizes that we can look at and analyze */
static signed int sizeof_context = 0;		
static signed int sizeof_tpa_dpr = 0;
static signed int sizeof_shmem = 0;


/*-------------------------------------------
	create_tpa_global_objects ()
  -------------------------------------------*/
void
create_tpa_global_objects (void)
{
    // Create ev_conf and evReg global data objects
    // As these global objects are to be created on pre-allocated memory,
    // use the "placement new" operator instead of standard "new" operator.
    // This will ensure, their constructors are called without memory allocation.
    // Create ev_RegHandler evReg on evReg_storage
    new ((void *)evReg_storage) ev_RegHandler;
    // Create EV_TpaDConfig ev_conf on ev_conf_storage
    new ((void *)ev_conf_storage) EV_TpaDConfig;
}

/*-------------------------------------------
	init_tpa_globals()
  -------------------------------------------*/
void
init_tpa_globals ( int _physical_tpa_number , int tcid)
{
    int32 *ptr, cnt;
    

    /************************************************************************************************************/
    /********************* Attach to the shared memory area (must do before any TR_DEBUGx) **********************/
    /******** NOTE: Can't put any TR_DEBUG (or other references to tr_sp) before the following line! ************/
    /************************************************************************************************************/

    int inshmem = 1;

    sizeof_dpr 		= sizeof (struct tpa_dpr_struct);
    tpa_dpr = (struct tpa_dpr_struct *) tr_get_shmem_ptr (
					SHMEM_BASE(tcid)+HW_TPA_KEY_OFFSET,
					EV_HW_TPA_SHARED_MEM_SIZE,				
					NULL);

    if (tpa_dpr == (struct tpa_dpr_struct *) NULL) { /* No shared memory */
	fprintf(stderr,"%s(%d): cannot get a 8 Mbyte shared memory [key=%08x size=%08x (%x)]\n", 
		EV_NS(__FILE__), __LINE__,
		SHMEM_BASE(tcid)+HW_TPA_KEY_OFFSET,
		EV_HW_TPA_SHARED_MEM_SIZE,
		sizeof_dpr+0x30000 
		);
	tr_assert(0);
    }
    tr_tpa[0].tpa_dpr = tpa_dpr;
    START_FIFO_AREA = MAX_PROGRAM_ADDRESS; // ((unsigned int) tpa_dpr + EV_HW_TPA_FIFO_START);
    tpa_dpr->TPA_Dirty.Init();	/* clear all the Dirty flags to 0 */
    tpa_dpr->SunDVMA = 0; // &(((ev_boot_io_struct *) ((unsigned int) tpa_dpr + sizeof(struct tpa_dpr_struct)))->SunDVMA);
    ev_TPA_pause_flag = ((int * volatile ) &(tr_sp -> reset_flag));

    registerbuf.simreg_init( );

    /************************************************************************************************************/
    /** tpa global objects (evReg, ev_conf) should be initialized, before any call to evReg or ev_SCM_init () ***/
    /************************************************************************************************************/
    create_tpa_global_objects ();		/* create the tpa global objects (ev_conf, evReg) before first use */

    /************************************************************************************************************/
    /************************  tr_sp initiallized after this point **********************************************/
    /************************************************************************************************************/
    TR_DEBUG2(TPA_MAIN, BIT_0, 0, "Init_tpa_globals: physical_tpa_num =%d tcid=%d",_physical_tpa_number,tr_sp->tcid);

    Global_SS_Array = new ev_StoredStateArray();
    sizeof_tpa_dpr 	= sizeof(struct tpa_dpr_struct);
    sizeof_context	= sizeof(tp_rec_t);
    sizeof_shmem	= sizeof(shmem_struct);

    {
	for(int _cnt = 0; _cnt < EVg_CHANGE_MAX; _cnt++) {
		tr_sp->change_keys[_cnt] = FALSE;
	}
    }
	
    ev_SCM_init ();		// Should be after create_tpa_global_objects (), which does the drivers binding
	

    TR_DEBUG4 (TPA_INIT, BIT_0, 0, "Tpa_init: tr_sp=%08x sizeof_tpa_dpr=%08x sizeof_context=%08x sizeof_shmem=%08x",
		tr_sp, sizeof_tpa_dpr, sizeof_context, sizeof_shmem);


    tpa_dpr->InBreakPoint = (boolean)0;
    tpa_dpr->TpaToTc = 0;
    tpa_dpr->TpaPatPid = 0;
    tpa_dpr->TpaPatChan = EV_DCMPSTS_NO_CHAN;
    tpa_dpr->TpaPauseComplete = FALSE;
    ev_boot_io_area 		= 0; // (ev_boot_io_struct *) ((unsigned int) tpa_dpr + EV_BOOT_IO_START);

    /* initiallize current context. The context list is a global class */
    cxt = NULL;

    evMultiPinMap::ResetStaticMembers();

    int ret_val = catch_mem_init();	/* initialize catch memory */
    EV_ASSERT0(ret_val,"catch_mem_init() failed!");

    evR_car_init();			/* initialize CAR lookup table */

    orig_global_tc_to_tpa_fifo = global_tc_to_tpa_fifo;
    orig_break_pt_fifo = tpa_dpr->tc_to_tpa_fifo;

    evReg.Reset();      /* initialize register R/W function pointer tables */

    ev_init_tpa_config();		/* initialize dynamic config variables */

    evIntializeAttRelay();

if( getenv("ev_DISABLE_ABORTPAT_FIX") != NULL) {
      ev_DISABLE_ABORTPAT_FIX = true;
    }

}				       /* init_tpa_globals */

// ---------------------------------------------------------------------------


/***************************************** Static Member functions of classes that are defined in globals.cxx *******/

const EV_Pgid EV_Pgid::NIL(-1);


const ev_ShmDebugInfo ev_ShmDebugInfo::NIL;
