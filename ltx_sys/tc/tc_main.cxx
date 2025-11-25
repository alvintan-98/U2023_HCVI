/*
**      This source file is the property of LTX Corporation.
**             Copyright 1986-1994, LTX Corporation, Westwood, MA
**
**  tc_main.c   --  Main entry point for the TC Operating System.
**
** Revision History:
**
**  06-03-04    dlr     Obsoleted init_sti_bus() SPR 87589
**  02-12-04    son     ALIGNMENT: Removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  02-04-25    ming    ALIGNMENT: Removed MODEV related stuff.
**  02-03-18    phud    Fixed DSP_MSG initializaiton.
**  00-01-10    jhj     LTXun07690: Added new EV_EXEC sockets.
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  08-11-94    bkd     Added get_args() routine and code to main() to now handle
**                          command-line parameters for the TC (sim).
**  08-17-89    FLB     Changed tc_state to tp_state since a tc_state.h already exists 
**                          in INTEG.
**  02-09-89    FLB     Added debug_msg support.
*/

#include <stdio.h>
#include <string.h>   /* for strncmp() in get_args() */
#include <stdlib.h>   /* for exit() in get_args() */

#include "include/ltx_names.h"  /* for SIMULATOR macro definition */
#include "include/strlib.h" /* for leafname() function prototype */
#include "include/files.h"
#include "include/pr_libs.hxx"
#include "include/tc_main.ph"
#include "include/tc_businit.ph"
#include "include/tc_sockets.ph" 
#include "mtplib/mtbf_log.hxx"

#include "include/proc_args.hxx"

TC_MSG tc_msg(DEV_TC);

/*  
** Globally available DBUS command buffers, one for input, one for 
** output
*/

DSP_MSG ibuf;
DSP_MSG obuf;

/* 
**  Private stuff used for tc_idle 
*/
static BOOL  nw_lock = {NO};

/*
**  Name of sim tester, passed in through command-line arg: -t <tester name>
*/
TEXT sim_tester_name[MAX_PNAME-13];  /* max path len - (sizeof("/ltx/testers/")) */
BOOL using_sim = NO;
TEXT ltx_path[MAX_PNAME];

/* TC log file information */
FILE *log_fp;                  /* file pointer to tc log file */
char log_file_name[MAX_PNAME]; /* full path name to tc log file. */

//this one serves as recording global tc error (replace the old global intp_err)
 BOOL    tc_glb_tip = NO;
 LWORD   tc_glb_err = STS_OK;
 VOLATILE LWORD cntrl_q_sts_val = 0;
 VOLATILE LWORD extm_global_abort_flag = 0;
BOOL accepting_destructs = NO;
LWORD tp_err_state = 0; //record current tp error state
SITE_SET set_of_active_sites = 0;
BOOL alarm_act = NO;
BOOL led_brkpt_active = NO;

int tcid_arg;
int progno_arg;

BOOL override_fails = NO;
BOOL debug_active = NO;
#ifdef UNUSED_CADENCE
BOOL join_tm_chk_flag = NO;
#endif // UNUSED_CADENCE


    //these two variables are used for deal with breakpoint purpose
    //An array of breakpoint used to implement 'go until' functionality for debugging
TC_BRKPT bpoints[MAX_BREAKPOINTS];
BOOL lst_cmd_gu; //is last command go_util (step)?
COUNT brkpt_ct; //breakpoint count


/*-h- static VOID get_args (int argc, char *argv[])
**   
**  Parses command line arguments to TC sim.
**  Currently, the only accepted parameter is
**  the -t <tester-name> argument.
*/
void tc_get_args (int argc, char *argv[])
    {
    char displayvar[256] = "";
    char tempTesterName[MAX_SIM_NAME] = "";
    
    /* Set up inventory file defaults */
    cpy_str (inventory_rules, MAX_PNAME, LTX_SYS, "/",    DEFAULT_INV_RULES  , NULL);
    cpy_str (name_filter_binary, MAX_PNAME, LTX_SYS, "/", DEFAULT_NAME_FILTER, NULL);
    cpy_str (ltx_uth_file, MAX_PNAME, LTX_SYS, "/",       DEFAULT_LTX_UTH    , NULL);
    cpy_str (user_uth_file, MAX_PNAME, LTX_SITE, "/",     DEFAULT_USER_UTH   , NULL);
    
    /* must first bump argc, argv to get past program invocation name */
    for (argc--, argv++; argc; argc--, argv++)
        {
        if (!strncmp(*argv, "-tester", strlen(*argv))) 
            {  
            /*
            ** We've read in the -t arg, now decrement argc and
            ** make sure there is a next argument to read 
            */
            if (--argc)
                {
                strcpy(sim_tester_name, *(++argv));                                        
/* 
** NEXT LINE IS JUST A WORKAROUND UNTIL TCIF IS FIXED NOT TO SEND FULL SIM PATHAME 
*/
                strcpy(tempTesterName, leafname(sim_tester_name));             
                strcpy(sim_tester_name, tempTesterName);
                if (strstr(sim_tester_name, "_sim"))
                    using_sim = YES;
                }
            else
                {
                pr (P_LOG,"Error: -t flag found, but no tester name supplied.\n");
                pr (P_LOG,"Correct usage is: evtc -t <tester name>\n");
                exit (1);
                }
            }

        /*========================== Unison Change ===================================*/
        // Skip -Cadence -Powerup or -Unison if seen
        else if (!strcmp (*argv, "-Cadence")) 
            ;
        else if (!strcmp (*argv, "-Unison")) 
            ;
        else if (!strcmp (*argv, "-Powerup")) 
            ;
        /*=================== End of Unison Change ===================================*/


        else if (strcmp(*argv, "-ltx_path") == 0)
            {
            if (--argc)
                strcpy(ltx_path, *(++argv));
            else
                {
                printf("Error: -ltx_path flag found, but no path name supplied.\n");
                exit (1);
                }
            }
        //process DISPLAY
        else if (strcmp(*argv, "-setdisplay") == 0)
            {
            if (--argc)
                strcpy (displayvar, *(++argv));
            else
                {
                printf("Error: -setdisplay flag found, but no display name supplied.\n");
                exit (1);
                }
            }
        else if (strcmp(*argv, "-display_name") == 0)
            { 
            argv++; 
            argc--;
            strcpy (display_name, *argv); 
            }
        else if (strcmp(*argv, "-tcid") == 0)
            { 
            argv++; 
            argc--;
            tcid_arg = atoi(*argv); 
            }
        else if (strcmp(*argv, "-progno") == 0)
            { 
            argv++; 
            argc--;
            progno_arg = atoi(*argv); 
            }
        else if (strcmp(*argv, "-dev") == 0)
            ev_debug = YES;
        else if (strcmp(*argv, "-ndev") == 0)
            ev_debug = NO;
        else if (strcmp(*argv, "-dmsg") == 0)
            debug_msg = YES;
        else if (strcmp(*argv, "-dnmsg") == 0)
            debug_msg = NO;
        //other debug flags
        else if (!strcmp (*argv, "-di"  )) debug_inventory = YES;
        else if (!strcmp (*argv, "-dthreads" )) debug_threads = YES;
        else if (!strcmp (*argv, "-de"  )) debug_extm_inventory = YES;
        else if (!strcmp (*argv, "-ndi" )) debug_inventory = NO;
        else if (!strcmp (*argv, "-dm"  )) debug_msg       = YES;
        else if (!strcmp (*argv, "-ndm" )) debug_msg       = NO;
        else if (!strcmp (*argv, "-dstd" )) divert_to_std  = YES;
        else if (!strcmp (*argv, "-dtime" )) debug_time    = YES;
        else if (!strcmp (*argv, "-dp"  )) debug_pwrup     = YES;
        else if (!strcmp (*argv, "-ndp" )) debug_pwrup     = NO;
        else if (!strcmp (*argv, "-i"   )) skip_inventory  = NO;
        else if (!strcmp (*argv, "-ni"  )) skip_inventory  = YES;
        else if (!strcmp (*argv, "-ddc" )) debug_dir_cal   = YES;
        else if (!strcmp (*argv, "-nddc")) debug_dir_cal   = NO;
        else if (!strcmp (*argv, "-db"  )) debug_baselines = YES;
        else if (!strcmp (*argv, "-ndb" )) debug_baselines = NO;
        else if (!strcmp (*argv, "-b"   )) do_baselines    = YES;
        else if (!strcmp (*argv, "-nb"  )) do_baselines    = NO;
        else if (!strcmp (*argv, "-w"   )) show_warnings   = YES;
        else if (!strcmp (*argv, "-nw"  )) show_warnings   = NO;
        else if (!strcmp (*argv, "-ddb" )) debug_db        = YES;
        else if (!strcmp (*argv, "-nddb")) debug_db        = NO;
        else if (!strcmp (*argv, "-trace"))  trace_flow    = YES;
        else if (!strcmp (*argv, "-ntrace")) trace_flow    = NO;
        else if (!strcmp (*argv, "-e"   )) en_timeouts     = YES;
        else if (!strcmp (*argv, "-ne"  )) en_timeouts     = NO;
        else if (!strcmp (*argv, "-tmt")) 
            { 
            argv++; 
            argc--;
            tm_tout = atoi (*argv); 
            }
        else if (strcmp(*argv, "-cx") == 0)
            cx_tester_flag =TRUE;
        //most part of this is copied from tcif_args.c
        else if (!strcmp (*argv, "-sys_p")) 
            { 
            argv++;
            argc--;
            strcpy (sys_pwr_up, *argv); 
            }
        else if (!strcmp (*argv, "-user_p")) 
            { 
            argv++;
            argc--;
            strcpy (user_pwr_up, *argv); 
            }
        else if (!strcmp (*argv, "-inv_rules")) 
            {  
            argv++; 
            argc--;
            if (is_pathname (*argv))  strcpy (inventory_rules, *argv);
            else  cpy_str (inventory_rules, MAX_PNAME, LTX_SYS, "/", *argv, NULL);
            }
        else if (!strcmp (*argv, "-inv_boards")) 
            {  
            argv++; 
            argc--;
            if (is_pathname (*argv))  strcpy (name_filter_binary, *argv);
            else  cpy_str (name_filter_binary, MAX_PNAME, LTX_SYS, "/", *argv, NULL);
            }
        else if (!strcmp (*argv, "-ltx_uth")) 
            {  
            argv++; 
            argc--;
            if (is_pathname (*argv))  strcpy (ltx_uth_file, *argv);
            else  cpy_str (ltx_uth_file, MAX_PNAME, LTX_SYS, "/", *argv, NULL);
            }
        else if (!strcmp (*argv, "-user_uth")) 
            {  
            argv++; 
            argc--;
            if (is_pathname (*argv))  strcpy (user_uth_file, *argv);
            else  cpy_str (user_uth_file, MAX_PNAME, LTX_SITE, "/", *argv, NULL);
            }
        else if (!strcmp(*argv, "-vue_pads")) show_sim_pads = YES;
        else if (!strcmp(*argv, "-openwin_pads")) show_sim_pads = YES;
        else if (!strcmp(*argv, "-pads")) show_sim_pads   = YES;
        else if (!strcmp(*argv, "-npads")) show_sim_pads  = NO;
        else if (!strcmp(*argv, "-dbsims")) debug_sims = YES;
        else if (!strcmp(*argv, "-ndbsims")) debug_sims = NO;
        else if (!strcmp(*argv, "-start_tm_sims")) start_tm_sims = YES;
        else if (!strcmp(*argv, "-nstart_tm_sims")) start_tm_sims = NO;
        else if (strcmp(*argv, "-run_ebus") == 0)
            {
            run_ebus_tc_flag =TRUE;
            }
        else
            pr (P_LOG,"Unknown Argument: %s\n", *argv);
        }
    
	if ( strlen( sim_tester_name ) < 1 )
	{
		pr (P_LOG,"No tester name was given. Quitting.\n" );
		exit (1);
	}

        if (using_sim && run_ebus_tc_flag)
            {
            printf("Can not run EBUS check for simulator, ignore ...\n");
            run_ebus_tc_flag = FALSE;
            }
        
        //start trace
        /*if (trace_flow)
            debug.set_debug_flags ("trace");*/
        //setup ltx path
        if (!*ltx_path)
            {
            char *tpath = (char *)ltx_transform_path("/opt/ltx/ltx_os");
            if (!tpath)
                {
                printf("Error: can't get ltx_path!\n");
                exit (1);
                }
            //added check for full path link, we don't care for relative path link (i.e. link to a
            //file under the same directory, e.g. VX500->DNT under /opt/ltx/ltx_os)
            int ct = 0;
            if (((ct = readlink(tpath, ltx_path, MAX_PNAME)) <= 0) || (*ltx_path != '/')) //if can't read link
                strcpy(ltx_path, tpath);
	    else
	        ltx_path[ct] = '\0'; //null terminate it since readlink is not POSIX standard (may not be portable)
            delete [] tpath;
            }

        //set DISPLAY env variable
        if (*displayvar)
            {
            static char displayenv[256] = "";
            sprintf(displayenv, "DISPLAY=%s", displayvar);
            putenv(displayenv); //set env variable
            }

        //tell if we are CX tester, restart_tester does not accept -cx and it does not check the tc_config file
        //anymore
        user_config_struct *t_config = NULL;
        STS sts;
        read_user_config(sim_tester_name, t_config, &sts);
        if (t_config != NULL)
            {
            //get digital crate type
            digitalCrateType = t_config->digital_crate;
            if (digitalCrateType == EVX_CX || digitalCrateType == EVX_FX1)
                cx_tester_flag = TRUE;
            }
        else
            fprintf(stderr, "Error read user_config file: %s\n", sts.msg());
    /* open log file. */ 
    snprintf(log_file_name, MAX_PNAME, "%s/%s/log/utlrt.log", LTX_TESTERS, sim_tester_name);
    log_fp = openLog(log_file_name);
    }








