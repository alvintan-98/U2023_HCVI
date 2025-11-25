/* rfmp_main.c       - executive for RFMP driver
 *
 * 
 *          Copyright 1991, LTX Corporation
 *
 *
 *  
 *  This file contains the routines necessary to start up, 
 *  and direct the initialization of the RFMP driver. It
 *  declares all the global variables used in the driver source code.
 *
 * Revision History:  
 *
 *      01-03-11    pssm  SPR LTXun14139 - replaced reference to 'cbusLoad.h' by 'cbusInterface.h'
 *                                       - included file 'sysLib.h'
 *	00-08-07    dlr Created from rfp_main.cxx
 *
 */
#ifndef SIM
#include <vxWorks.h>
#include <sysLib.h>
#include <excLib.h>
#include <vxLib.h>
/* ----------------------------------- */
#endif /** SIM **/

#include "rfmp_std_lib_includes.h"

#include "include/ltx_std.h"
#include "include/ltx_names.h"

#ifdef SIM
#include "include/build_version.h"
#include "include/tmid.h"
#else
// Gotta do this to ensure C linkage on these functions
extern "C" {
#include "include/build_version.h"
}
#endif

#include "include/head_util.h"
#include "include/tm_head_util.h"
#include "include/tm_util.h"
#include "include/tm_rom.h"
#include "include/tm_addr.h"
#include "include/tm_macros.h"
#include "include/tm_types.h"
#include "include/status.h"
#ifdef VXWORKS
#include "include/cbusInterface.h"
#endif	/* VXWORKS */
#include "include/global_opcodes.h"
#include "include/tm_alarm.h" 
#include "include/rfmp.h"
#include "include/rfmp_fcttab.h"

#include "rfmp_local.hxx"
#include "rfmp_tm_object.hxx"
#include "rfmp_gpib_class.hxx"
#include "rfmp_resbw_mode_tab.hxx"

// Globals
EXPORT FILE *global_ostream = stdout;
EXPORT RFMP_TM_OBJECT *rfmp_tm = NULL;
EXPORT RFMP_GPIB_MANAGER * gpib;
EXPORT GPIB_BUS * gpib0, * gpib1;
EXPORT RESBW_MODE_TAB global_resbw_tab;


/* handle VxWork's lack of a need for a routine called main() */

#if defined(LINUX_TARGET)
#define rfmp_main   main
#endif

/* this file's prototype header */
#include "include/rfmp_main.ph"

/* other RFMP driver prototype headers */
#include "include/rfmp_init.ph"
#include "rfmp_wrappers.h"
#include "include/rfmp_mux.ph"

/* external (to the driver) prototype headers */
#include "include/tm_alarm_lib.ph"
#include "include/tm_global_lib.ph"
#include "include/tm_tbox_lib.ph"

#ifdef SIM
#include "include/strlib.h" /* for leafname() function prototype */
#include "include/tm_sim_lib.ph"
#endif
                   
#ifdef DEBUG
#include "include/tm_dbx_lib.ph"
#endif

/* PRIVATE routine prototype */
#ifdef SIM
PRIVATE VOID print_usage(void);

PRIVATE BOOL rfmp_get_args(INT argc, TEXT **argv);
#endif



EXPORT RFMP_CMD_ARGS cmd_args = 
    { 
    NULL,                             /*    TEXT *program_name;       */
#ifdef SIM
    0,                                /*    WORD dbg_flag;  (SIM)     */
#else
#ifdef DEBUG    
    0x8814,                           /*    WORD dbg_flag;  (DRIVER)  */
#else    
    0x0810,                           /*    WORD dbg_flag;  (DRIVER)  */
#endif /* DEBUG */    
#endif /* #else (!SIM) */
    0x20000,                          /*    LWORD code_size;          */
    RFMP_PROC_MEM_16MEG,              /*    LWORD cpu_mem_size;       */
    NO,                               /*    BOOL create_cadence_file; */
    NULL,                             /*    TEXT *cadence_file_name;  */
    DO_NOT_FIND_SWITCH_PTS            /*    WORD find_switch_pts      */
    };                                
                                                                   
EXPORT  BOOL    show_pad = NO;


/*-h-	EXPORT VOID rfmp_main(INT argc, TEXT **argv)
 *
 *    main() - ENTRY POINT for RFMP Driver.
 *
 *                      RFMP Memory Map
 *  0x0000  --------------------------------------
 *          |      * 68030 SYSTEM RELATED *      |
 *  0x1000  --------------------------------------
 *          |                                    |
 *          |            RFMP DRIVER              |
 *          |               CODE                 |
 *          |                                    |
 *          --------------------------------------
 *          |            FAULT TABLE             |
 *          --------------------------------------
 *          |      HEAD A PERM ALARM TABLE       |
 *          --------------------------------------
 *          |      HEAD B PERM ALARM TABLE       |
 *          --------------------------------------
 *          |      HEAD A TRAN ALARM TABLE       |
 *          --------------------------------------
 *          |      HEAD B TRAN ALARM TABLE       |
 *          --------------------------------------
 *          |       HEAD A CURRENT STATE         |
 *          --------------------------------------
 *          |       HEAD B CURRENT STATE         |
 *          --------------------------------------
 *          |             HUGE                   |
 *          |            ANSWER                  |
 *          |             AREA                   |
 *          --------------------------------------
 *          |       HEAD A STORED STATES         |
 *          --------------------------------------
 *          |       HEAD B STORED STATES         |
 *          --------------------------------------
 *          |         ACTION PACKET              |
 *          |             AREA                   |
 *          | - - - - - - - - - - - - - - - - - -|
 *          |       DEFAULT ANSWER AREA          |
 *          |        (2048 BYTES TOTAL)          |
 *          --------------------------------------
 *          |                                    |
 *          |       HEAD A DYNAMIC MEMORY        |
 *          |                                    |
 *          --------------------------------------
 *          |                                    |
 *          |      HEAD B DYNAMIC MEMORY         |
 *          |                                    |
 *          --------------------------------------
 *          |            STACK                   |
 *          |          (500 BYTES)               |
 *          --------------------------------------
 */
#ifdef SIM
EXPORT INT rfmp_main(INT argc, TEXT **argv)
#else
// This function gets linked in with the VxWorks library and must
// have C-style linkage.
extern "C" {
EXPORT VOID drvrMain(void);
    }
EXPORT VOID drvrMain(void)
#endif
	{

#ifdef SIM
    WORD dummy, i;
    COUNT sim_tmid;
    TEXT tmid_name[256];
#endif
#ifdef DEBUG
    TEXT *bldInfo;                       
#ifdef SIM
    pr("\n\n\n       RFMP SIMULATOR:\n");
#else
    pr("\n\n\n       RFMP DRIVER:\n");
#endif          
    bldInfo = buildInfo();        
    pr("%p\n", bldInfo);
#endif /* DEBUG */

    // This is done because we found the constructors were not running otherwise
    sts_subsys_code            = RFMP_STS;
    ptrs_routine               = rfmp_set_ptrs;
    init_routine               = rfmp_reinit;
    reinit_all_alarm_faults    = rfmp_init_alarms_faults;
    fc_ls_sz                   = LAST_RFMP_OPCODE;
    ck_ls_sz                   = 31;  

    tmSetArch(TYPE_TM_PROC_PPC603, (TM_HAS_FPU | TM_BIG_ENDIAN), TYPE_TM_OS_VXWORKS);
    
#ifndef SIM
    /* Disabling floating-point exception processing */
    vxMsrSet (vxMsrGet() & ~( _PPC_MSR_FE1 | _PPC_MSR_FE0));
    vxFpscrSet (0);
#endif

#ifdef SIM
    if (rfmp_get_args(argc, argv) == NO)
        exit(1);
    else if (cmd_args.create_cadence_file == YES)
        {
        printf("Running %s to create Cadence Constants File %s\n",
            cmd_args.program_name, cmd_args.cadence_file_name);
            exit(0);
        }
    else
        {
        DEBUG_NF(printf("Running %s with configuration of:\n", cmd_args.program_name);)
        DEBUG_NF(printf("\tRFMP CPU memory Size to %ld KBytes\n",
            cmd_args.cpu_mem_size);)
#ifdef DEBUG
        printf("\tRFMP debug flag to 0x%x\n", cmd_args.dbg_flag);
#endif
        }

    /* Get the sim name up to the '.' and tmid from that */
    for (i = 0; i < strlen(cmd_args.program_name); i++)
        {
        if (cmd_args.program_name[i] == '.')  break;
        tmid_name[i] = cmd_args.program_name[i];
        }
    tmid_name[i] = '\0';
    sim_tmid = tmname_to_tmid( tmid_name );
    
    /* Set the default tmid for starting TM by hand */
    if (NO == sim_tmid)
        {
        printf("Bad TM specified %s\n", tmid_name);
        }
    else
        {
        printf ("TM is %d ( %s )\n", sim_tmid, tmid_name);
        if (!init_ebus (sim_tmid))   exit(1);
        }
                
    global_init (cmd_args.cpu_mem_size, cmd_args.code_size); 
      
#endif   /* ifdef SIM */

#ifdef DEBUG
    debug_flag  = cmd_args.dbg_flag;
    // debug_flag = 0x8071;
    debug_flag =0x51; 
#endif  /* DEBUG */

#ifdef VXWORKS
    cbusInit();
    gb = cbusGetGbPtr();
#endif	/* VXWORKS */

    // The global inventory has not been run yet
    global_inventory_run = NO;

    // This must be run before any tm objects are operated upon
    DEBUG_NF(printf ( "Before tm construction\n" );)
    rfmp_tm    = new ( RFMP_TM_OBJECT );
    DEBUG_NF(printf ( "AFTER tm construction\n" );)
    init_gen_tables();
    init_global_gain_tables();
    rfmp_boot_init();
    global_resbw_tab.init(RFMP_MAX_STATES_PER_HD);  
#ifdef SIM /* VXWORKS moved to rfmp_init_driver */
    rfmp_tm->init("rfmp_tm" ,RFMP_MAX_STATES_PER_HD);
    DEBUG_NF(printf ( "RFMP done powering up\n" );)
#endif

    /* - call dispatcher -*/
    dispatcher();
#ifdef SIM
    close_ebus();
#endif
	}
                    
#ifdef SIM	/****************************** print_usage(), get_args() used only in SIMulator */
/*-h-	PRIVATE VOID print_usage()                        
 *
 *  Print Out the possible command line option values 
 *
 */
PRIVATE VOID print_usage(void)
    { 
#ifdef SIM 
    PRIVATE TEXT *usage[] =
        {
#ifdef DEBUG 
        (TEXT *) "Usage: rfmp.dbg.sim [options]",
#else
        (TEXT *) "Usage: rfmp.sim [options]",
#endif
        (TEXT *) "Options:",
#ifdef DEBUG
        (TEXT *) "    -d <wexpr>   Set Driver Debug Flag to <wexpr> (Default: 0)",
        (TEXT *) "                   Values Are:",
        (TEXT *) "                    General Trace                 0x0001",
        (TEXT *) "                    Stack Pointer Trace           0x0002",
        (TEXT *) "                    Event Trace                   0x0004 (very verbose!!)",
        (TEXT *) "                    Alarm Trace                   0x0008 (very verbose!!)",
        (TEXT *) "                    Action Packet Trace           0x0010",
        (TEXT *) "                    Timing Trace                  0x0020",
        (TEXT *) "                    Program Flow Trace            0x0040",
        (TEXT *) "                    RFMP Cal Factor Trace          0x0080",
        (TEXT *) "                    RFMP Sequencer Trace           0x0100",
        (TEXT *) "                    RFMP Status Display            0x0200 (very verbose!!)",
        (TEXT *) "                    RFMP Shadow Reg. Write Trace   0x0400 (very verbose!!)",
        (TEXT *) "                    RFMP Register Debug Printouts   0x1000",
        (TEXT *) "                    Toolbox Code Trace            0x8000",
        (TEXT *) "                    Currently Undefined           0x0800 through 0x4000\n",
#endif
        (TEXT *) "    -t <tester>  Supply optional tester name for sim (Default: sim)\n",
        // (TEXT *) "    -g <file>    Generate Cadence Cal Factor Table in <file>\n",
        (TEXT *) "    -h           Print This Table\n",
        (TEXT *) "    -m <wexpr>   Set CPU Memory Size in Kilobytes",
        (TEXT *) "                   Optional values are: 1024, 1536, 2048 (Default: 1024)\n",
        (TEXT *) "    -s <wexpr>   Set Sequencer Memory Size in Kilobytes",
        (TEXT *) "                   Optional values are: 512, 1024 (Default: 512)\n",
        (TEXT *) "    -l <wexpr>   Find switching limits in dBm at port output",
        (TEXT *) "                   Optional args are:  0 - Do not find switch pts (default)",
        (TEXT *) "                                       1 - Find hardware-limited switch pts",
        (TEXT *) "                                       2 - Find spec-limited switch pts",
        (TEXT *) "\n",
        (TEXT *)NULL
        };          

    TEXT **p = &usage[0];

    while (*p != NULL)
        {
        printf("%s\n", *p); 
        ++p;
        }
#endif
    }


/*-h-	PRIVATE BOOL rfmp_get_args(INT argc, TEXT **argv)                        
 *
 *  Process command line arguments for the RFMP SIMulator
 *
 */
PRIVATE BOOL rfmp_get_args(INT argc, TEXT **argv)
    { 
    BOOL ret_val = YES;
#ifdef SIM 
    INT arg_count = 0;
#ifdef DEBUG
    LWORD debug_flag;
#endif
    LWORD mem_size;
    WORD switch_pts;

    strcpy(sim_tester_name, SIMULATOR);  /* set default sim tester name */

    for (arg_count = 0; arg_count < argc; ++arg_count, ++argv)
        {
        if (arg_count == 0)
            {
            cmd_args.program_name = *argv;
            }
        else
            {
            if (strcmp(*argv, "-h") == 0)
                {     
                print_usage();
                ret_val = NO;
                break;
                }
#ifdef DEBUG
            else if (strcmp(*argv, "-d") == 0)
                {     
                ++argv;
                sscanf(*argv, "%lx", &debug_flag);
                cmd_args.dbg_flag = (WORD)debug_flag;
                ++arg_count;
                }
#endif
            else if (strcmp(*argv, "-g") == 0)
                { 
                ++arg_count;
                cmd_args.create_cadence_file = YES;
                cmd_args.cadence_file_name = (*++argv);
                break;
                }
            else if (strcmp(*argv, "-l") == 0)
                {
                ++argv;
                sscanf(*argv, "%hu", &switch_pts);
                ++arg_count;
                if (switch_pts >= NUM_SWITCH_PTS)
                    {
                    printf("Invalid switch point number set: %u\n", switch_pts);
                    print_usage();
                    ret_val = NO;
                    }
                else cmd_args.find_switch_pts = switch_pts;
                }
            else if (strcmp(*argv, "-m") == 0)
                {
                ++argv;
                sscanf(*argv, "%ld", &mem_size);
                ++arg_count;
                if (mem_size != 512 && mem_size != 1024 && mem_size != 1536 && mem_size != 2048)
                    {
                    printf("Invalid CPU memory size (%lu) Specified\n", mem_size);
                    print_usage();
                    ret_val = NO;
                    break;
                    }
                else
                    {
                    cmd_args.cpu_mem_size = mem_size * RFMP_BYTES_PER_KBYTE;
                    }
                }
            else if ((strlen(*argv) > 1) && (!strncmp(*argv, "-tester", strlen(*argv)))) 
                {
                if ((arg_count+1) < argc) /* make sure there is a next argument to read */
                    {
                    strcpy(sim_tester_name, *(++argv));
                    /* strip off any possible path name included in tester name arg */
                    strcpy(sim_tester_name, leafname(sim_tester_name));
                    arg_count++; /* increment now that we're sure read the next argument */
                    DEBUG_NF(printf("Simulator name is: %s\n", sim_tester_name);)
                    }
                else
                    {
                    printf("\nERROR: -t flag found, but no tester name supplied.\n");
                    print_usage();
                    ret_val = NO;
                    break;
                    }
                }     
            else if ((strlen(*argv) > 1) && (!strncmp(*argv, "-pads", strlen(*argv))))
                show_pad = YES;
            else if (!strncmp(*argv, "-", 1)) 
                {
                printf("Invalid Command Line switch (%s) supplied to %s\n",
                    *argv, cmd_args.program_name);
                print_usage();
                ret_val = NO;
                break;
                }                
            else
                printf("Ignored Command Line argument (%s) supplied to %s\n",
                    *argv, cmd_args.program_name);
            }   /* end of else if (arg_count == 0) */
        }   /* end of for (arg_count < argc) */
#endif
    return(ret_val);
    }       
#endif	/* SIM */

