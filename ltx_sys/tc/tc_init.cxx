/*
**  This source file is the property of LTX Corporation.
**             Copyright 1984-1994, LTX Corporation
**
**  tc_init.c -- TC Initialization Routines
**
** Revision History:
**
**  02-04-18    yux     Removed all hardware TC related code and use variable using_sim
**                      to tell if it's for tester(suntc) or simulator(tc)
**  98-09-26    ll      Fix to the problem of panic messages on the TCIF (LTXun00909)
**  98-06-04    ll      glbif_config() call compiled unconditionally in the tc_init()
**  08-11-94    bkd     Modified tc_init() to use sim_tester_name to set tester_dir
**                          in sim, if sim_tester_name has been set.
**  04-12-90    FLB     Added call to cal_tc_delays() so that the delay routines
**                          would be properly calibrated for use in the TC.
**  07-13-89    FLB     Added call of init_crate_data to routine tc_init
**                          so that the crate_data table would also be initialized 
**                          correctly.
**  08/01/88    Sumi    Added call to init_resources () in tc_init () to
**                      allocate and initialize resource tables at runtime.
*/   

#include <signal.h>
#include <stdio.h>
#include <time.h>
#ifdef LINUX_TARGET
#include <sys/ioctl.h>
#include <fenv.h>
#else
#include <ieeefp.h>
#include <floatingpoint.h>
#include <siginfo.h>
#endif
#include <ucontext.h>
#include <string.h>
#include <string>
#include <list>
#include <stdlib.h>
#include <stdarg.h>

#include "include/build_version.h"
#include "include/io_cmds.h"
#include "include/pr_libs.hxx"
#include "include/tc_main.ph"
#include "include/strlib.h"
#include "include/tc_init.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_interrupts.ph"
#include "include/tc_delay.ph"
#include "include/tc_fixrrt.ph"
#include "include/proc_pwrup_init.hxx"
#include "include/status_msg.h"
#include "include/ph_comm_lib.ph"
#include "include/tc_resources.ph"
#include "include/sim_comm.h"
#include "include/tm_setup.ph"
#include "include/tester_board_database.hxx"
#include "rt/SubflowSyncPublisherImpl.h"
#include "shmem_struct.h"

#include "mtplib/generate_notification.hxx"
#include "mtplib/mtp_client.hxx"
#include "mtplib/tc_wrappers.hxx"
#include <sys/types.h>

#include "include/proc_args.hxx"

#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "comm_utils/TraceLog.h"


extern	void	read_inventory_files			 ( void **err_queue );
extern	BOOL	powerup							 ( TEXT *fname, void **err_queue );
extern	BOOL	read_user_config				 (const char *fname, void **err_queue );
extern	void	inv_synchro_pseudo_crates		 ( void **err_queue );
extern	void	inv_extm_crates				 	 ( void **err_queue );
extern	void	add_board_names_to_board_database( void **err_queue );
extern	void	process_board_table				 ( void **err_queue, BOOL dump_db = TRUE );
extern	int  ev_i_am_utlrt;

extern bool LtxSoftwareUnitTest;

/*
**  A switch for the level 4 interrupt routine to help find stuck NMI's
*/
BOOL  in_powerup   = NO ;
TEXT  tester_dir[MAX_PNAME];

/* 
**  Globals for math control
*/
BOOL    math_control = 0 ;    /* default halt on zero divide */
LWORD   math_status  = 0 ;    /* fault code stored here.     */

extern TEXT ltx_path[MAX_PNAME];
extern BOOL using_sim;

//turn on this switch to see tc init debug messages
//#define DEBUG_INIT


/*-h- VOID sig_thread_block (BOOL block)
**
**  Need to Block SIGPOLL to threads (HSS) SPR 84340 
**
*/
VOID sig_thread_block ( BOOL block)
    {    
     /*
    ** Block  SIGPOLL from HSS threads (SPR 84340) driver 
    */ 
    sigset_t sigBlockSet;
    sigemptyset(&sigBlockSet);
    sigaddset(&sigBlockSet, SIGPOLL); 
    if (block) 
        pthread_sigmask(SIG_BLOCK, &sigBlockSet, NULL);
    else
        pthread_sigmask(SIG_UNBLOCK, &sigBlockSet, NULL);
    }


#ifdef LINUX_TARGET

#define DEFAULT_CPU_SPEED 1694.891

double cpuSpeed = 0.0;
void  setcpuspeed (void)
{
    FILE *cpu_info_file;
    char temp_string[64], cpu_string[256];
                        
    if ( ( cpu_info_file=fopen("/proc/cpuinfo", "r") ) != NULL )
        {
        while ( fscanf(cpu_info_file, "%63s", temp_string) != EOF )
            {
            if ( !strcmp(temp_string, "cpu") )
                {
                fscanf(cpu_info_file, "%63s :", temp_string);
                if( !strcmp(temp_string, "MHz") )
                    {
                    fscanf(cpu_info_file, "%255s", cpu_string);
                    cpuSpeed = atof(cpu_string);
		    pr (P_LOG, "Setting cpu_speed = %lf\n", cpuSpeed);   
                    }
                }
            }
        fclose(cpu_info_file);
        }
    if  (cpuSpeed == 0.0)
        {   
        cpuSpeed = DEFAULT_CPU_SPEED;
        pr (P_LTX_ALL, "cpuSpeed could not be obtained setting to default = %lf\n", cpuSpeed);
        }
}
#endif

static LWORD setup_testhead  ( )
    {
    WORD head_num = 1; //hard codede

    if (!tm_set_head (head_num, sys_all))
        {
        return (tc_glb_err) ;
        }
    
    return (STS_OK) ;
    }


/*-h- BOOL tc_init (fe_threads, be_threads)
**
**    Tc_init sets up variables for the TC.
*/

BOOL tc_init (int fe_threads, int be_threads)
    {
	if ( ! LtxSoftwareUnitTest )
	{
		sprintf(tester_dir, "%s/testers/%s", ltx_path, sim_tester_name);
	}
	else
	{
		strcpy( tester_dir, "." );
	}
    STS sts;	
    GenerateStateNotification state_notify(leafname(tester_dir), 1, sts);

    /* Setup state notification objects */
    // Serialize hardware initialization in instancing mode
    class RAII {
        public:
        RAII(GenerateStateNotification& state_notify) 
            : state_notify(state_notify)
            , paraLoadState(LTXC::Cosmos::EnvAccess::getInt("MIUSERVER_PARALLEL_LOAD",2))
            , resources({ 100 }) { // todo, add a new resource in UTL_ModelInterface.h
            if (ev_i_am_utlrt && (paraLoadState < 2))
            {
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " at tc_init sync point for instance: " << tr_sp->getInstanceIndex() << std::endl;
                try
                {
                    // Make sure the timeout is long enough for all the instances to get through tc_init
                    // Note: this gets reset to default just before the OnLoad flow
                    stgcore::SubflowSync::setTimeout(600000);
                    stgcore::SubflowSync::GetOwnershipContext(resources, "Initializing hardware drivers"); 
                    stgcore::SubflowSync::WaitForOwnershipContext();
                }
                catch (std::exception& e)
                { // will send an error to the user anyway, and we can't do much about it
                }
                STS sts;	
                state_notify.programChange(EVX_PROGRAM_LOAD_CONT, "1; Execute tc_init", sts);
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " executing tc_init for instance: " << tr_sp->getInstanceIndex() << std::endl;
            }
        }
        ~RAII() 
        {
            if (ev_i_am_utlrt && (paraLoadState < 2))
            {
                STS sts;	
                state_notify.programChange(EVX_PROGRAM_LOAD_CONT, "34; Finish tc_init", sts);
                stgcore::CommUtils::TraceLog::info(__FUNCTION__) << " finish serialize tc_init for instance: " << tr_sp->getInstanceIndex() << std::endl;
                try
                {
                    stgcore::SubflowSync::ReleaseOwnershipContext(resources);
                }
                catch (std::exception& e)
                {
                }
            }
        }
        int paraLoadState; // ParaLoadState == 2, Let UTLDriverManager manage the parallel load sequence.
        std::vector<int32_t> resources;
        GenerateStateNotification& state_notify;
    } tc_initSerializationRAII(state_notify);

    TEXT *build_info;
#ifdef LINUX_TARGET
    setcpuspeed(); /* For timer utilities */
#endif
    

    /*  Print out the build description message.  */
    build_info = buildInfo();
	if ( ! LtxSoftwareUnitTest )
	{
		pr (P_PRT, "%s\n", build_info);
	}

    in_powerup = YES ;

    //do this only for real testers
    if ( ! using_sim && !LtxSoftwareUnitTest )
        {
        /*  for now at least, only do Programmed I/O */
        debug_no_dma = YES;

        }        


    /* Calibrate the TC delay routines. */
    cal_tc_delays();

    init_tc_resources () ;

    /* Now that tc has done all necessary initialization to do power up, let's do it*/

	if ( ! LtxSoftwareUnitTest )
	{
		pr (P_LOG, "Generating TC_BOOTING state notification\n");
	}
   
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
	{
	    state_notify.tcBooting(sts);		
		std::list< std::string > driverLoadMessages;
		std::list< std::string >::iterator msgIter;

		LoadInventoryToSharedMem();

		//	always load the generic apps drivers for initial start up (evtc) and inventory
		//
		SetupDriverManager( driverLoadMessages );
        
		ExchangeUTLDriverInventory( driverLoadMessages );
        std::string procName(LTXC::Cosmos::ProcessInfo::getProcessName());
        LTXC::Cosmos::ThreadTagger()<<0<<" tc_init() Checking pwr needs:"<<procName<<std::endl;
        if (procName!="utlmon") {
            if (!pwrup_init()) // TesterBus config handles all pwrup in cmiServer process.
                return NO; //error
        }
        
        //done power up, call the necessary routines, mostly copied
        //from tc_on_powerup() function which is for power up done
        if (!tc_powerup_done())
            return NO;

        LoadInventoryToSharedMem();

        RemoveDriverManager();

	}
	else
	{
		std::list< std::string > driverLoadMessages;
		std::list< std::string >::iterator msgIter;

		if ( LtxSoftwareUnitTest )
		{
			const char	*customerDir = getenv( "CUSTOMER_DIR" );
			void		*err_queue= NULL;

			sprintf( sim_tester_name, "LtxSoftwareUnitTest_%04d", getpid() );

			strcpy( name_filter_binary, customerDir );
			strcat( name_filter_binary, "/sys/" );
			strcat( name_filter_binary, DEFAULT_NAME_FILTER );

			strcpy( inventory_rules, customerDir );
			strcat( inventory_rules, "/sys/" );
			strcat( inventory_rules, DEFAULT_INV_RULES );

			strcpy( ltx_uth_file, customerDir );
			strcat( ltx_uth_file, "/sys/" );
			strcat( ltx_uth_file, DEFAULT_LTX_UTH );

			read_inventory_files	 ( &err_queue );
			read_user_config		 ( USER_CONFIG_FILE, &err_queue );
			inv_synchro_pseudo_crates( &err_queue );
			inv_extm_crates			 ( &err_queue );
			add_board_names_to_board_database( &err_queue );
			process_board_table 	 ( &err_queue );

			LoadInventoryToSharedMem();
			driverLoadMessages.clear();
			ExchangeUTLDriverInventory( driverLoadMessages );

			//	
			//	one more time to pick up the new boards found during the exchange
			//	but only if not using a sim; in a sim, all boards come from the user_config
			//
			if ( ! using_sim )
			{
				inv_extm_crates			 ( &err_queue );
				add_board_names_to_board_database( &err_queue );
				process_board_table 	 ( &err_queue );
			}
			pr_queue_free(&err_queue);

			return YES; //good, done power up
		}
		else
		{
			if ( IsUDSProgram() )
			{
				pr (P_BTUP, "\nInitiating Unison diag sequence\n\n");   
			}
			else
			{
				pr (P_BTUP, "\nInitiating Unison sequence\n\n");   
			}

			//	set to true for loading generic diag drivers instead of generic apps drivers
			//
            state_notify.programChange(EVX_PROGRAM_LOAD_CONT, "5; Loading hardware drivers", sts);
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "SetupDriverManager" << std::endl;
			SetupDriverManager( driverLoadMessages, IsUDSProgram() );

			driverLoadMessages.clear();
			ExchangeUTLDriverInventory( driverLoadMessages );


			//	partial_powerup = TRUE;
            state_notify.programChange(EVX_PROGRAM_LOAD_CONT, "30; Powering up hardware", sts);
            stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "pwrup_init" << std::endl;
			if (!pwrup_init())
			{
				return NO; //error
			}

			//done power up, call the necessary routines, mostly copied
			//from tc_on_powerup() function which is for power up done
			if (!tc_powerup_done())
			{
				return NO;
			}
		}
	}     
	    if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE ) {		
	    pr (P_LOG,"\nGenerating TESTER_READY state notification.\n");		
	    state_notify.testerReady(sts);		
	    }

    return YES; //good, done power up
    }   


//this function is called when TC (EvTC) is about to terminate, either a
//normal exit or called within a signal handler before exit. It does cleanup
//jobs
extern VOID sim_tm_suicide (VOID);
extern void ev_term_comm();
extern void destroy_extm_shm();
extern void destroy_cx_shm();


/*-h- VOID tc_powerup_done ()
**
**  This function takes care of operations after powerup
**  called once pwrup_init returns TRUE
*/
BOOL tc_powerup_done ( VOID )
    {
    /*
    ** Turn off our switch so that future level 4 interrupts
    **  are not counted.
    */
    in_powerup = NO ;
    
    if( stuck_nmi)
        {
        /*
        ** If our interrupt routine counted too many level 4 interrupts
        ** during our powerup it is probable that the level 4 line
        ** may be stuck.  Send this info back to the dsp.
        */
        printf("> NMI line may be stuck.\n");
        }

    /* Reset the test head bus on all heads. */
    if (!using_sim && !cx_tester_flag) //cx tester can not reset head bus (no VME)
        th_bus_reset () ;

    //call the following function to setup head 1 as the active head - we only
    //support one test head in the new process model
    LWORD sts = setup_testhead();
    
    if (sts != STS_OK)
        {
        printf("\nSetup test head error: %s\n", dsp_status_msg(sts));
        pr(P_BTUP, "\nSetup test head error: %s\n", dsp_status_msg(sts));
        }        
    
    pr (P_LOG,"> Powerup Complete.\n") ;


    return (sts == STS_OK); //return error status
    }


/*-h- BOOL dataview_out (fmt, ...)
*
* arguments: TEXT    *fmt            - standard C format string
*            TYPEOF  ...             - list of arguments to the function
*
* Sends character to DATAVIEWER
*
*
*/
VOID dataview_out(const char * fmt, ...)
    {
    va_list args;
    DSP_MSG outcmd;
    IO_WRITE_T  *p;

    va_start (args, fmt);
                   
    outcmd.source   = DEV_TC;
    outcmd.dest     = DEV_STDOUT;
    outcmd.status   = STS_OK;
    outcmd.cmd      = IO_WRITE;
    outcmd.head     = 1; //hard coded
    outcmd.eoc      = YES;

    p       = (IO_WRITE_T *) outcmd.data;
    p->seek = 0;

    vsprintf ((TEXT *)p->data, fmt, args);
    
    va_end (args);

    outcmd.len = sizeof (IO_WRITE_HDR) + strlen ((TEXT *)p->data);
    
    send_msg (&outcmd);
    }


