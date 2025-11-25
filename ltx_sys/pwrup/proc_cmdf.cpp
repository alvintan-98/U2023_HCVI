//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_cmdf.cxx  --  
//
//
// This file contains functions that deal with reading the pwrup
// files found under /ltx/<tester>/pwrup directory, they are
//
// - sys_pwr_up : system power up file
// - user_config: user configuration of the tester(not here)
// - user_pwr_up: user power up file
//
// Most of the code is copied from the old TCIF tcif_cmdf.c
//
// The new file name stands for "process cmd file"
//////////////////////////////////////////////////////////////////////

//standard inclusion
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <unistd.h>
#include <setjmp.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>

//ltx library inclusion
#include "include/tkn.h"
#include "include/status_msg.h"
#include "include/status_text.h"
#include "include/files.h"  //for find_file
#include "include/strlib.h" //for cpy_str
#include "include/readln.h"
#include "include/tmid.h" //tmname_to_tmid
#include "util/ltx_trans_path.h"
#include "include/names.h"
#include "include/debug.hxx" //for DEBUG, TRACE

#include "include/cmd_text.h"

#include "include/tc_setdbg.ph" //for TC_SETDBG support
#include "include/tc_cmds.h"
#include "include/tm_setup_cmds.ph"
#include "include/tc_sts.h"

#include "include/sim_comm.h" //for Is_sim_already_running
//program local include
//this header file declares the function prototypes defined here
#include "include/proc_cmdf.hxx"
#include "include/pr_libs.hxx" //for pr_xxx functions
#include "include/proc_args.hxx"
#include "include/tm_load_config.hxx"
#include "include/proc_pwrup_init.hxx"
#include "include/proc_env_lib.hxx"
#include "include/tester_board_database.hxx"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"
#include <sys/types.h>
#include "mtplib/mtp_client.hxx"

//define or comment out this definition to decide if use a separate thread to wait for
//all tm simulators connection, need to be consistent with proc_pwrup_init.cxx file
#define USE_A_THREAD

/* command file commands - token val*/                            
#define CMDF_DEL_TP         20
#define CMDF_ECHO           21
#define CMDF_LOAD_FFP       22
#define CMDF_LOAD_OP        23
#define CMDF_LOAD_TM        24
#define CMDF_LOAD_TP        25
#define CMDF_RUN_TP         26 
#define CMDF_GET            27
#define CMDF_SEND           28 
#define CMDF_POWERUP        29 
#define CMDF_POWERUP_TH     30
#define CMDF_LOAD_VP        31
#define CMDF_CMDF           32
#define CMDF_LOAD_CHK       33
#define CMDF_LOAD_TM_SEQ    34
#define CMDF_INSTALL_TC_TM  35
#define CMDF_VIRTUAL_PWRUP  36
#define CMDF_LOAD_PIF       37
#define CMDF_VIRT_GPIB_READ 38
#define CMDF_INSTALL_TC_EXTM 39

extern MTM_CONFIG mtm_table[MTM_TBL_SIZE];
extern WORD driver_reloaded_tm[TM_TABLE_SIZE];
extern WORD driver_reloaded_cnt;
//Use TKN_TAB for fast binary search 
static TKN_TAB cmdf_tbl[] =
/*     command,              val */
    { 
    {"\02gc",                CMDF_GET},
    {"\02sc",                CMDF_SEND},
    {"\04cmdf",              CMDF_CMDF},
    {"\04echo",              CMDF_ECHO},
    {"\06run_tp",            CMDF_RUN_TP}, 
    {"\07load_tm",           CMDF_LOAD_TM},
    {"\07load_tp",           CMDF_LOAD_TP}, 
    {"\07load_vp",           CMDF_LOAD_VP}, 
    {"\10load_ffp",          CMDF_LOAD_FFP}, 
    {"\10load_pif",          CMDF_LOAD_PIF},
    {"\10power_th",          CMDF_POWERUP_TH},
    {"\10power_up",          CMDF_POWERUP},
    {"\11delete_tp",         CMDF_DEL_TP}, 
    {"\11load_main",         CMDF_LOAD_OP},
    {"\13load_tm_seq",       CMDF_LOAD_TM_SEQ},
    {"\14load_checker",      CMDF_LOAD_CHK},
    {"\15install_tc_tm",     CMDF_INSTALL_TC_TM},
    {"\17install_tc_extm",   CMDF_INSTALL_TC_EXTM},
    {"\20virtual_power_up",  CMDF_VIRTUAL_PWRUP},
    {"\21virtual_gpib_read", CMDF_VIRT_GPIB_READ}
    };

//number of tokens in command table
#define CMDF_LEN (sizeof (cmdf_tbl) / sizeof (TKN_TAB))  

//define tokens for 'sc' command - send command to TC
#define SC_DONE         51 
#define SC_HEX          52
#define SC_COUNT        53
#define SC_WORD         54
#define SC_LWORD        55
#define SC_LCOUNT       56
#define SC_FLOAT        57
#define SC_DOUBLE       58
#define SC_STRING       59
#define SC_FILE         60
#define SC_TM           61
#define SC_CMD          62

//'sc' command token table
static TKN_TAB sc_tbl[] =
/*     command,         val */
    {
    {"\02tm",           SC_TM},
    {"\03cmd",          SC_CMD},
    {"\03hex",          SC_HEX},
    {"\04done",         SC_DONE},
    {"\04file",         SC_FILE}, 
    {"\04word",         SC_WORD},
    {"\05count",        SC_COUNT},
    {"\05float",        SC_FLOAT},
    {"\05lword",        SC_LWORD},
    {"\06double",       SC_DOUBLE},
    {"\06lcount",       SC_LCOUNT},
    {"\06string",       SC_STRING}
    };

//number of 'sc' tokens
#define SC_LEN (sizeof (sc_tbl) / sizeof (TKN_TAB))


//static variables that are only used in this file
static COUNT line_no = 0; //current line number read
static FILE  *fl = NULL;  //cmd file pointer

/* static prototypes */
static VOID cmdf_error   (VOID **err_queue, const TEXT *format, ...);
static TEXT *cmdf_readln  (TEXT *buffer, COUNT size);
//used in load_tm to start TM simulator
static BOOL start_one_tm_sim (WORD pid_index, WORD sub_index, WORD tmid, TEXT *temp_name, VOID **err_queue);

static const char         *head_set_txt[] = {  "",
                                                "", /* "hd [1]", */
                                                "hd [2]",
                                                "hd [1,2]"
                                             };

//global process pid array for DPRO simulator(hard coded at most 8 sims)
INT dpro_pids[8] = {-1};

BOOL vx_digital_driver_installed;

//this is declared as private to this file and only cmd_file 
//uses it to tell if we need to load dpro tm if user does not
//specify in the user_pwr_up file
static BOOL dpro_tm_loaded = NO;


//external functions
// 1. tkn related - util
// 2. pr_xxx functions - main program module
// 3. 

/*-h- VOID cmd_file (VOID ** err_queue, TEXT *fname)
 *
 *      TEXT    *fname          - name of command file
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Cmd_file reads commands from fname and executes them.
 *
 *      Note:
 *          1) if fname is a pathname, it is used as is
 *          2) if fname is a leaf, it is used from (in order):
 *                  1) tester_dir/pwrup/fname
 *                  2) /ltx/default_sims/<hf_xxx_sim>/pwrup/fname
 *          3) if show_warnings is YES, compares the file 
 *             with default_pname and prints a warning if the two are
 *             different
 */
VOID cmd_file (VOID ** err_queue, TEXT *fname)
    {                                        
    TEXT    buf[256] = ""; 
    COUNT   cmd = 0;
    TEXT    new_file[MAX_PNAME] = "";
    TEXT    *pname = 0; 
    TEXT    upwrup_dir[MAX_PNAME + 1] = "";
    TEXT    pwrup_dir[MAX_PNAME + 1] = "";
    TEXT    udefault_pwrup_dir[MAX_PNAME+1] = "";
    TEXT    default_pwrup_dir[MAX_PNAME+1] = "";
                     
    /****************************************************************************/
    /*  Find the file specified in fname.  If it does not exist, print an error */
    /*  message and return.  If it does exist but can not be opened, print and   */
    /*  error message and return.                                               */
    /****************************************************************************/

    //get the tester power up dir
    sprintf(upwrup_dir, "%s/%s", (char *)tester_dir, NAMES_PWRUP_DIR_TEXT);
    sprintf(pwrup_dir, "%s/%s", (char *)tester_dir, NAMES_APWRUP_DIR_TEXT);
    sprintf(udefault_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], NAMES_PWRUP_DIR_TEXT);
    sprintf(default_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], NAMES_APWRUP_DIR_TEXT);
    pname = find_file (new_file, MAX_PNAME, fname, upwrup_dir, pwrup_dir, udefault_pwrup_dir, default_pwrup_dir, NULL);

    if (pname)   
        {
        fl = fopen (pname, "r"); 
        if (!fl) 
            {
            pr_queue_add (err_queue, P_BTUP, "Couldn't open cmd file: %s\n", pname); 
            pr (P_LTX_ALL | P_BOOT, "Couldn't open cmd file: %s\n", pname); 
            return;
            }
        }
    else
        {
        pr_queue_add (err_queue, P_BTUP, "Couldn't find cmd file: %s\n", fname); 
        pr (P_LTX_ALL | P_BOOT, "Couldn't find cmd file: %s\n", fname); 
        return;
        }

    /****************************************************************************/
    /*  If warning messages are enabled and the specified file and path are     */
    /*  different than the default, then print a warning message to indicate    */
    /*  the discrepancy. Otherwise, print a message indicating the progress     */
    /*  with the system powerup sequence.                                       */
    /****************************************************************************/
	if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
		if(!partial_powerup)
			pr (P_BTUP, "\nProcessing cmd file: %s\n", pname);
    
	if (strncmp (pname, pwrup_dir, strlen(pwrup_dir)) != 0) //not using the tester specific powerup file  
        {
        if (show_warnings)
            {
            pr (P_BTUP, "Warning - using: %s\n", pname);
            pr (P_BTUP, "     instead of: %s/%s\n", pwrup_dir, fname); 
            }
        //copy the file
        char *cp_cmd = new char[9 + strlen(pname) + strlen(pwrup_dir)];
        sprintf(cp_cmd, "/bin/cp %s %s", pname, pwrup_dir);

        int sys_result = system(cp_cmd) ;


        if (sys_result == -1) //fail
            {
            char szError[1024];
            pr (P_BTUP, "Error: can't copy %s into %s: %s\n", pname, pwrup_dir, strerror_r(errno, szError, 1024));
            }
        delete [] cp_cmd;
        }
        
    /****************************************************************************/
    /*  Set up the token parameters for white spaces, quotes, comments, and     */
    /*  delimiters.  Also, specify the command token table and the size of the  */
    /*  command token table.  NULL parameters indicate that the defaults will   */
    /*  used.                                                                   */
    /****************************************************************************/

    tkn_set_all (buf, NULL, NULL, " \t", "\"", "--", cmdf_tbl, CMDF_LEN, NULL);   

    /****************************************************************************/
    /*  For each line read in the specified file, get the command which should  */
    /*  be the first token on the line.  Call the corresponding routine to      */
    /*  implement the command and to parse the rest of the line for any         */
    /*  additional arguments.  When there are no more lines to read in the      */
    /*  file, break from the loop, close the file, and return.  Note,  the      */
    /*  maximum number of characters to read from the line is 256.              */
    /****************************************************************************/

    for (line_no = 0; cmdf_readln (buf, 256); )
        {
        tkn_set_line (buf);
              
        cmd = tkn_get ();
        if (*tkn_cur_tok.str != '#')
            {
            /* if the command is not load_tm and there are tm simulators started, wait
               until the sims are connected before proceeding since the command may require
               communication with the a tm simulator - yux 11/04/2002
            */
            if (using_sim && (cmd != CMDF_LOAD_TM && cmd != TKN_EOL) && (tm_sims_started_count > tm_sims_connected_count))
                {
#ifdef USE_A_THREAD
                extern void finish_wait_for_all_tm_sims_connect();
                //wait for the thread to finish (actually cancel it since the thread won't know
                //how many tm sims to wait for - wait for all started tm sims
                finish_wait_for_all_tm_sims_connect();
#else
                extern int wait_for_all_tm_sims_ebus_connect();
                (void)wait_for_all_tm_sims_ebus_connect();
#endif
                }
            
            // currently partial powerup a crate only uses cmd_file routine to load TM drivers. Ignore other
            // cases

            if(PPU_A_CRATE && (cmd != CMDF_LOAD_TM))
            {
                if(cx_tester_flag)
                {
                    if((cmd != CMDF_INSTALL_TC_TM) && (cmd != CMDF_INSTALL_TC_EXTM))
                        continue;
                }
                else
                    continue;
            }

            switch (cmd)
                {  
                case CMDF_VIRT_GPIB_READ:
                    //virtual_gpib_read = TRUE; //we don't care for this anymore?
                    break;

                case CMDF_DEL_TP:
                    //cmdf_del_tp ( err_queue ); //we don't support this anymore
                    break;

                case CMDF_ECHO:
                    cmdf_echo ( err_queue ); //not very useful now
                    break;

                case CMDF_GET:  //not supported anymore
                    //cmdf_get_cmd ( err_queue );
                    break;

                case CMDF_LOAD_OP:
                    //if ( ! using_suntc )
                    //  cmdf_load_op ( err_queue );
                    //else
                    //tc_alive = YES; 
                    break;
        
                case CMDF_LOAD_FFP:
                    //cmdf_load_ffp ( err_queue ); //this is not needed anymore
                    break;

                case CMDF_LOAD_PIF:   //not supported?
                    //cmdf_load_pif ( err_queue ); //this is not needed anymore
                    break;

                case CMDF_LOAD_TM:
                    cmdf_load_tm ( err_queue );
                    break;

                case CMDF_LOAD_TM_SEQ:
                    //cmdf_load_tm_seq ( err_queue ); //- support for old synchro dp
                    break;
        
                case CMDF_LOAD_TP:
                    //cmdf_load_tp ( err_queue ); //can't load tp directly now
                    break;
        
                case CMDF_LOAD_VP: //not supported, software VP
                    //cmdf_load_vp ( err_queue );
                    break;
        
                case CMDF_POWERUP:
                    cmdf_power_up ( err_queue ); //power up
                    break ;
		    
                case CMDF_POWERUP_TH:
                    //if not doing partial power up or unless it needs to power up head
                    //if seen this command, just execute it -- son 12/22/03
                    //if (!partial_powerup || PPU_TESTHEAD) 
                    cmdf_powerup_th ( err_queue );
                    break ;

                case CMDF_VIRTUAL_PWRUP:
                    //cmdf_virtual_power_up ( err_queue ) ; //we don't support virtual inventory anymore
                    break ;

                case CMDF_RUN_TP:
                    //cmdf_run_tp ( err_queue ); //can not run tp directly
                    break;
        
                case CMDF_SEND:
                    cmdf_send_cmd ( err_queue ); //command format has to change
                    break;

                case CMDF_CMDF:
                    break;  //what's this?

                case CMDF_LOAD_CHK: //- not supported on SunTC
                    //cmdf_load_chk ( err_queue ) ;
                    break;

                case CMDF_INSTALL_TC_TM:
		    if (MTP_Client::GetSessionType() != EVX_UNISON_SESSION_TYPE)
	                    cmdf_install_tc_tm ( err_queue ) ;
                    break;
                
                case CMDF_INSTALL_TC_EXTM:
		    if (MTP_Client::GetSessionType() != EVX_UNISON_SESSION_TYPE)
	                    cmdf_install_tc_extm ( err_queue ) ;
                    break;

                case TKN_EOL:
                    break;

                default:  
                    cmdf_error (err_queue, "unknown cmd: %s", tkn_cur_tok.str);
                }
            }
        }    
    fclose (fl);
    }



/*-h- VOID cmdf_error (VOID **err_queue, const TEXT *format, ...)
 *
 *      TEXT    *format     - print format string
 *      ...                 - variable argument list
 *
 *      Cmdf_error passes its args to pr, formatting a cmdf error string.
 */
static VOID cmdf_error (VOID **err_queue, const TEXT *format, ...)
    {
    va_list     fap;

    va_start (fap, format);

    TEXT    buf[1024] = "";
            
    vsprintf (buf, format, fap);
    va_end(fap);
    
    pr_queue_add (err_queue, P_BTUP, "Cmd file error, line %d - %s\n", 
                  line_no, buf);
    pr (P_BTUP, "Cmd file error, line %d - %s\n", line_no, buf);
    }   
               

/*-h- TEXT *cmdf_readln (TEXT *buffer, COUNT size)
 *
 *      TEXT    *buffer - where to put the input line
 *      COUNT   size    - size of the buffer
 *
 *      Cmdf_readln reads a line from the currently executing command file
 *      and returns a pointer to the new line.  Returns NULL if EOF is 
 *      reached.  Also increments the line_no;
 */
static TEXT *cmdf_readln (TEXT *buffer, COUNT size)
    {
    line_no++;
    return (readln (buffer, size, fl));
    }

/*-h- WORD get_head_set ()
 *
 * Returns the head set identified for the current command.
 *
 * No error reporting is done since the calling routines may wish to be more specific.
 *
 * Note: this function is modified to only take head 1
 */
WORD get_head_set ()
    {
    WORD   hd_set = 1;

    if (tkn_found_id ("both"))
        {
        //default head 1 (ignore head 2)
        }
    else if (tkn_found_id ("all"))
        {
        //default head 1
        }
    else if (tkn_found(TKN_INT))
        {
        //with the process model change, now we only need to support 1 head
        //tester, so it's not necessary to specify head
        //tkn_need ( TKN_INT ) ;
        hd_set = tkn_cur_tok.vals.intval ; //just return the head num
        }
    //in all other cases, no head is specified, default head 1

    //if a crate/slot is specified for head 2, should ignore it
    return (hd_set) ;
}


/*-h- VOID cmdf_echo ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 *
 *      Cmdf_echo parses the input line and write out the first argument
 *      to the following places:
 *
 *          1. stdout if (debug), otherwise log file
 *          2. sio_fv if (open_sio)
 *
 *      Command format:
 *
 *          echo <quoted string>
 */
VOID cmdf_echo ( VOID **err_queue )
    {                                      
    jmp_buf err_jmp;
    TEXT    *str;
       
    if (!setjmp (err_jmp))
        tkn_set_longjmp (err_jmp); 
    else 
        {
        cmdf_error (err_queue, tkn_err_msg);
        return;
        }
    
    tkn_need (TKN_QSTRING);

    str = remove_quotes (tkn_cur_tok.str, '\"');

    pr (P_LTX_ALL, "%s\n", str);
    }


/*-h- VOID cmdf_load_tm ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Cmdf_load_tm parses the input line and calls load_tm to load tm
 *      code.
 *
 *      Command format:
 *
 *          load_tm <tm name> <head> <driver file>
 */
VOID cmdf_load_tm ( VOID **err_queue )
    {                             
    BOOL            found = FALSE;
    BOOL            debug_sim = FALSE;
    BOOL            start_this_sim = FALSE;
    jmp_buf         err_jmp;
    BOOL            fast_loaded  = NO;
    TEXT            filename[1024] = "";
    TEXT            temp_name[1024] = "";
    TEXT            dpro_plus_file[1024] = ""; //added for dpro-plus simulator
    WORD            head_set = 1;
    WORD            i = 0;
    BOOL            load_accepted = NO;
    BOOL            no_warn = NO;
    COUNT           pid_index = 0;
    COUNT           sub_index = 0;
    COUNT           t = 0;
    COUNT           tmid = TM_ILLEGAL;
    LWORD           status = STS_OK;
    CRATE_DATA      *crate = 0;
    SLOT_DATA       *board = 0;
    COUNT            n = 0;
    BOOL             load = TRUE;

    TRACE trace("cmdf_load_tm");

    if (!setjmp (err_jmp))
        {
        tkn_set_longjmp (err_jmp); 
        }
    else 
        {
        cmdf_error (err_queue, tkn_err_msg);
        return;
        }


    /* Get tmid */            
    tmid = get_tmid () ;
    if(PPU_A_CRATE)
    {
        load = FALSE;
        if( (crate = get_crate(ppu_hdwr.crate_num)) )
        {
            for ( n = crate->board_ct, board = crate->board_data ; n ; n--, board++ )
                if (board->tm_config)
                    if (( board->tm_config->mtm_ctrl_id == tmid) || ( board->tm_config->tmid == tmid) )
                    {
                        load = TRUE;
                        break;
                    }
        }
    }

    if(!load)
        return;
    if (tmid == TM_ILLEGAL) 
        {
        cmdf_error (err_queue, "\"%s\" found where \"tmid\" expected\n", tkn_cur_tok.str);
        return;
        }

    /* Get head(s) to associate the load with */
    head_set = get_head_set ();

    if ( head_set != 1 )
        {
        if (head_set == 2) //head 2 - silent error
            {
            //silent the error on head - to support 2 head tester
            pr (P_BTUP, "Warning: head %d is ignored - only head 1 is supported!\n", 2);
            return;
            }
        else
            cmdf_error (err_queue, "illegal head(s) specified!\n");
        }
    
    /* Get the file name to be loaded. */
    tkn_need (TKN_ID);
                      
    if (tmid_found (tmid))
        {
        if ( using_sim )
            {
            debug_sim = NO;
            start_this_sim = YES;
            strcpy ( filename, tkn_cur_tok.str );
            }
        //load the TM, this is useful only for real tester
        load_accepted = load_tm (tkn_cur_tok.str, tmid, &status, err_queue);

        //if dpro driver is specified, mark it as done (doesn't matter if it is really loaded or not)
        if (tmid == TM_DPRO)
            dpro_tm_loaded = YES;

        //if dpro, check if the driver name for dpro-plus is specified 
        if (load_accepted && (status == STS_OK) && tmid == TM_DPRO)
            {
            COUNT next_token = tkn_get();
            if ((next_token == TKN_ID) && *tkn_cur_tok.str && (*tkn_cur_tok.str != '-') ) //not option
                {
                strcpy(dpro_plus_file, tkn_cur_tok.str);

                //take care of real file name
                if (*dpro_plus_file == '/' || *dpro_plus_file == '~')
                    {
                    //full path, no change
                    }
                else if (*ltx_path)//use default driver simulator
                    {
                    strcpy (temp_name, ltx_path);
                    strcat (temp_name, "/sys/");
                    strcat (temp_name, dpro_plus_file);
                    strcpy (dpro_plus_file, temp_name); //copy back 
                    }
                else
                    {//in case ltx_path is not set, should not happen
                    char *temp = (char *)ltx_transform_path("/ltx/sys/");
                    strcpy( temp_name, temp );
                    delete [] temp;
                    strcat( temp_name, dpro_plus_file );
                    strcpy (dpro_plus_file, temp_name); //copy back 
                    }

                //get simulator name
                if (strcmp( &dpro_plus_file[strlen(dpro_plus_file) - 4], ".blf" ) == 0)
                    {
                    strcpy( &dpro_plus_file[strlen(dpro_plus_file) - 4], ".sim") ;
                    }
                }
            else
                tkn_back(); //push the token back
            } 
                        
        while (load_accepted && (status == STS_OK) && ((t = tkn_get()) != TKN_EOL))
            {
            if (strcasecmp(tkn_cur_tok.str, "-nw") == 0) //no warning
                {
                no_warn = YES;
                }
            else if (strcasecmp(tkn_cur_tok.str, "-no_warning") == 0)
                {
                no_warn = YES;
                }
            else if ((strlen(tkn_cur_tok.str) > 3)&&(!strncmp(tkn_cur_tok.str, "-nstart_tm_sims", strlen(tkn_cur_tok.str))))
                {
                start_this_sim = NO; //don't start this simulator
                }
            else if ((strlen(tkn_cur_tok.str) > 3)&&(!strncmp(tkn_cur_tok.str, "-nstart_sims", strlen(tkn_cur_tok.str))))
                {
                start_this_sim = NO;
                }
            else 
                {
                cmdf_error (err_queue, 
                    "found '%s' while expecting '-nstart-sims', '-nstart_tm_sims', '-nw', or '-no_warning'",
                     tkn_cur_tok.str);
                }
            }   /*  end of while */

        //what's this part about - for start simulators?
        if (load_accepted && (status == STS_OK))
            {
            if ( using_sim && start_tm_sims && tmid ) //for simulator, start TM simulator 
                {
                for ( pid_index = -1, i = 0; i < TM_LAST_INDEX ; i++ )
                    {
                    if (( tmid ) && ( tmid == tm_id_nums[ i ] ))
                        {
                        pid_index = i;
                        break;
                        }
                    }

                if ( pid_index >= 0 )
                    {
                    found = ld_tm_count [ pid_index ]; //see if the TM is configured
		    //dpro is special in that we have dpro-plus shares one TMID with dpro-lite
		    if (!found && tmid == TM_DPRO)
		      found = ld_tm_count [ pid_index + 1 ];

                    if (!found )
                        {
                        pr ( P_BTUP, 
                            "       ... not starting %s simulator, no %s's in user_config.\n", tmid_to_tmname(tmid), tmid_to_tmname(tmid) );
                        pr_queue_add (err_queue, P_BTUP, 
                            "%s simulator not started, no %s's in user_config.\n", tmid_to_tmname(tmid), tmid_to_tmname(tmid) );
                        return; //don't do anything
                        }
                    else if (!start_this_sim )
                        {
                        pr (P_BTUP, "NOTE:  ... '-nstart_tm_sim' in user_pwr_up prevents starting %s simulator\n", tmid_to_tmname(tmid) );
                        }
                    else
                        {
                        //found it, now found is for a different flag
                        found = NO;						

                        if (*filename == '/' || *filename == '~') //full path
                            found = YES; //the old code use strchr(filename, '/')

                        if ( found )
                            {
                            strcpy( temp_name, filename );
                            }
                        else if (*ltx_path)//use default driver simulator
                            {
                            strcpy( temp_name, ltx_path );
                            strncat( temp_name, "/sys/", 6 );
                            strncat( temp_name, filename, 1000 );
                            }
                        else
                            {//in case ltx_path is not set, should not happen
                            char *temp = (char *)ltx_transform_path("/ltx/sys/");
                            strcpy( temp_name, temp );
                            delete [] temp;
                            strcat( temp_name, filename );
                            }

                        //change the real driver name to be simulator program name
                        if (strcmp( &temp_name[strlen(temp_name) - 4], ".blf" ) == 0)
                            {
                            strcpy( &temp_name[strlen(temp_name) - 4], ".sim") ;
                            if (tmid == TM_DPRO)
                                {
				if (!*dpro_plus_file)
                                    {
                                    //if dpro plus driver name not specified, use default
                                    if (*ltx_path)//use default driver simulator
                                        {
                                        strncpy (dpro_plus_file, ltx_path, 1000);
                                        strncat (dpro_plus_file, "/sys/", 5);
                                        strncat (dpro_plus_file, "dsp_rcv_plus.sim", 16);
                                        }
                                    else
                                        {//in case ltx_path is not set, should not happen
                                        char *temp = (char *)ltx_transform_path("/ltx/sys/");
                                        strcpy( dpro_plus_file, temp );
                                        delete [] temp;
                                        strcat( dpro_plus_file,  "dsp_rcv_plus.sim"); //use default driver simulator
                                        }
                                    }
                                //dpro simulator has different flavor depends on digital type
                                if (digitalCrateType == EVX_VX500)
				    {
                                    strcat(temp_name, ".VX500");
				    strcat(dpro_plus_file, ".VX500");
				    }
                                else if (digitalCrateType == EVX_VX250)
				    {
                                    strcat(temp_name, ".DNT");
				    strcat(dpro_plus_file, ".DNT");
				    }
				else
				    {
				    pr (P_BTUP, "    ... Error: dpro is not a valid TM on this type of tester!\n");
				    pr_queue_add (err_queue, P_BTUP, "    ... Error: dpro is not a valid TM on this type of tester!\n");
				    return;
				    }

                                }
                            if ( debug_sims && tmid != TM_DPRO)                                
                                {
                                //note: currently dpro does not have the DBG verion simulator
                                if ( strlen(temp_name) < 9 ) //the program is not debug version
                                    { 
                                    strcpy( &temp_name[strlen(temp_name) - 4], ".dbg.sim") ; //use debug version
                                    }
                                else if (strcmp( &temp_name[strlen(temp_name) - 8], ".dbg.sim" ) != 0)
                                    {
                                    strcpy( &temp_name[strlen(temp_name) - 4], ".dbg.sim") ;
                                    }
                                }
                            }
                        
                        if (ltx_access( temp_name, X_OK ) != 0)
                            {
                            pr_queue_add (err_queue, P_BTUP, 
                                "%s simulator executable file: %s not found.\n", tmid_to_tmname(tmid), temp_name );
                            pr (P_BTUP, 
                                "  ... %s simulator executable file: %s not found.\n", tmid_to_tmname(tmid), temp_name );
                            status = TC_FILE_NOT_OPEN;
                            }
			else if (ld_tm_count[TM_DPROPL_INDEX] > 0 && tmid == TM_DPRO && ltx_access( dpro_plus_file, X_OK ) != 0)
			    {
			    pr_queue_add (err_queue, P_BTUP, 
					  "%s simulator executable file: %s not found.\n", "dpro-plus",  dpro_plus_file);
			    pr (P_BTUP, 
				"  ... %s simulator executable file: %s not found.\n", "dpro-plus", dpro_plus_file );
			    status = TC_FILE_NOT_OPEN;
			    }
                        else
                            {
                            if (debug_pwrup)
                                pr (P_BTUP, "    ... %s simulator executable file: %s\n", tmid_to_tmname(tmid), temp_name );

                            switch (tmid)
                                {
                                case TM_ANALOG_PIN:
                                    {
                                    for ( sub_index = 0 ; sub_index < TM_MAX_AP_SIMS ; sub_index++ )
                                        {
                                        if ( ( 1 << sub_index ) & ld_tm_count[ pid_index] )
                                            {
                                            start_one_tm_sim( pid_index, sub_index+1, tmid, temp_name, err_queue );
                                            }
                                        }
                                    }
                                    break;
                                case TM_DPS:
                                    {
                                    for ( sub_index = 0 ; sub_index < TM_MAX_DPS_SIMS ; sub_index++ )
                                        {
                                        if ( ( 1 << sub_index ) & ld_tm_count[ pid_index ] )
                                            {
                                            start_one_tm_sim( pid_index, sub_index+1, tmid, temp_name, err_queue );
                                            }
                                        }
                                    }
                                    break;
                                case TM_SMS:
                                    {
                                    for ( sub_index = 0 ; sub_index < TM_MAX_SMS_SIMS ; sub_index++ )
                                        {
                                        if ( ( 1 << sub_index ) & ld_tm_count[ pid_index ] )
                                            {
                                            start_one_tm_sim( pid_index, sub_index+1, tmid, temp_name, err_queue );
                                            }
                                        }
                                    }
                                    break;
                                case TM_DPRO: //add for dpro simulator
                                    {
                                    for ( sub_index = 0 ; sub_index < TM_MAX_DPRO_SIMS ; sub_index++ )
                                        {
                                        if ( ( 1 << sub_index ) & ld_tm_count[ pid_index ] )
                                            {
                                            start_one_tm_sim( pid_index, sub_index+1, tmid, temp_name, err_queue );
                                            }
                                        }
				    //take care of dpro-plus driver
				    for ( sub_index = 0 ; sub_index < TM_MAX_DPRO_SIMS ; sub_index++ )
                                        {
					  if ( ( 1 << sub_index ) & ld_tm_count[ TM_DPROPL_INDEX ] ) //should be pid_index+1
                                            {
                                            start_one_tm_sim( pid_index + 1, sub_index+1, tmid, dpro_plus_file, err_queue );
                                            }
                                        }
                                    }
                                    break;
                                default:
                                    {
                                    start_one_tm_sim( pid_index, 0, tmid, temp_name, err_queue );
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            if (!using_sim || tmid == TM_DPRO) //config dpro for both hardware and simulator
                {
                load_accepted = config_tm(tmid, &status);
                }
            }
        if (!load_accepted)
            {
            pr_queue_add (err_queue, P_BTUP, 
                          "can't load %s driver: %s.\n", tmid_to_tmname (tmid),
                          dsp_status_msg(status));
            pr (P_BTUP, 
                "can't load %s driver: %s.\n", tmid_to_tmname (tmid),
                dsp_status_msg(status));
            }  
        } /* end of "if (tmid_found(tmid)) */
    else
        {/* since tmid not found, gobble up the rest of the line */
        //while ((t = tkn_get()) != TKN_EOL);
        if (debug_pwrup || ( ! no_warn ) )
            {
            pr_queue_add (err_queue, P_BTUP, 
                "%s not found, skipping driver load\n", tmid_to_tmname (tmid));
            pr (P_BTUP, 
                "%s not found, skipping driver load\n", tmid_to_tmname (tmid));
            }
        }

    //driver loaded ok
    if(PPU_A_CRATE)
    {
        driver_reloaded_tm[driver_reloaded_cnt] = tmid;
        driver_reloaded_cnt += 1;
    }

}
/*-h- VOID cmdf_install_tc_tm ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Cmdf_install_tc_tm parses the input line and calls install_tc_tm to install 
 *      the TC-based tm and its driver.  If no 'driver tmid' is specified, it is assumed
 *      to be the same as the tm.  This option allows installing a TC-based driver under
 *      another TMID without having to modify the TC.
 *
 *      Command format:
 *
 *          install_tc_tm <tm name> <head> <base address> [-d <driver tm name>]
 *
 *      Note: with the new process model, we don't need 'head'; to maintain backward
 *      compatibility, we leave it there
 */
VOID cmdf_install_tc_tm ( VOID **err_queue )
    {                             
    jmp_buf         err_jmp;
    WORD            head_set = 1;
    COUNT           tmid = TM_ILLEGAL;
    COUNT           driver_id = 0;
    COUNT           ba_tok_typ = 0;
    LWORD           base_address = 0;
    const char      *ba = 0, *fmt = 0, c = 0;
    INT             nf = 0;

    TRACE trace("cmdf_install_tc_tm");

    if (!setjmp (err_jmp))
        {
        tkn_set_longjmp (err_jmp); 
        }
    else 
        {
        cmdf_error (err_queue, tkn_err_msg);
        return;
        }
    
    /* Get tmid*/
    tmid = get_tmid () ;

    if (tmid == TM_ILLEGAL) 
        {
        cmdf_error (err_queue, "\"%s\" found where \"tmid\" expected\n", tkn_cur_tok.str);
        return;
        }

	if (tmid != TM_EXTM_01)   // Only let the OVI through   SPR 150054
	    return;
    
    /* Get head(s) to associate the load with */
    head_set = get_head_set ();

    if (head_set != 1 )
        {
        if (head_set == 2) //head 2 - silent error
            {
            //silent the error on head - to support 2 head tester
            pr (P_BTUP, "Warning: head %d is ignored - only head 1 is supported!\n", 2);
            }
        else
            cmdf_error (err_queue, "illegal head(s) specified!\n");
        return;
        }
    
    /* Get the base address of the TM to be installed.*/
    ba_tok_typ = tkn_get ();
    if ( (ba_tok_typ != TKN_ID ) && (ba_tok_typ != TKN_INT ) )
        {
        cmdf_error (err_queue, "missing base address for tc_tm '%s'\n", tmid_to_tmname (tmid));
        return;
        }
    else
        {
        /*  Check out the format and make sure that the number is correctly formatted as
         *  decimal or 0xnnnnnnnn. Report any conversion errors.
         */
        ba = tkn_cur_tok.str;
        if (!strncmp (ba, "0x", 2))
            {
            fmt = "0x%lx%1s";
            }
        else if (!strncmp (ba, "0X", 2))
            {
            fmt = "0X%lx%1s";
            }
        else
            {
            fmt = "%ld%1s";
            }
        nf = sscanf (ba, fmt, &base_address, &c);
        if (nf != 1)
            {
            cmdf_error (err_queue, "Unrecognizable base address <%s> for tc_tm '%s'\n", ba,
                         tmid_to_tmname (tmid));
            return;
            }
        }
                      
    if (tkn_found_id ("-d"))
        {
        driver_id = get_tmid () ;
        }
    else
        {
        driver_id = tmid ; //driver id is the same as tmid
        }

    if (driver_id == TM_ILLEGAL)
        {
        cmdf_error (err_queue, 
                    "'%s' is not a legal driver TM identification\n", tkn_cur_tok.str) ;
        return ;
        }
    if (debug_pwrup)
        {
        pr (P_BTUP, "Installing TM %s (%d):\n", tmid_to_tmname (tmid), tmid) ;
        pr (P_BTUP, "\tbase address is 0x%x\n", base_address) ;
        pr (P_BTUP, "\tdriver TM is %s (%d):\n", tmid_to_tmname (driver_id), driver_id) ;
        }
    }


/*-h- VOID cmdf_install_tc_extm ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Cmdf_install_tc_extm parses the input line and calls install_tc_tm to install 
 *      the TC-based extm and its driver.  If no 'driver tmid' is specified, it is assumed
 *      to be the same as the tm.  This option allows installing a TC-based driver under
 *      another TMID without having to modify the TC.
 *
 *      Command format:
 *
 *          install_tc_extm <tm name> <base address> [-d <driver tm name>]
 *
 *      Note: we don't need 'head' anymore in the new process model
 */
VOID cmdf_install_tc_extm ( VOID **err_queue )
    {                             
    jmp_buf         err_jmp;
    WORD            head_set = 1;
    COUNT           tmid = TM_ILLEGAL;
    COUNT           driver_id = 0;
    COUNT           ba_tok_typ = 0;
    LWORD           base_address = 0x0;

    TRACE trace("cmdf_install_tc_extm");

    if (!setjmp (err_jmp))
        {
        tkn_set_longjmp (err_jmp); 
        }
    else 
        {
        cmdf_error (err_queue, tkn_err_msg);
        return;
        }
    
    /* Get tmid*/
    tmid = get_tmid () ;

    if (tmid == TM_ILLEGAL) 
        {
        cmdf_error (err_queue, "\"%s\" found where \"tmid\" expected\n", tkn_cur_tok.str);
        return;
        }
    
	if (tmid != TM_EXTM_01)   // Only let the OVI through   SPR 150054
	    return;
    
    if (tkn_found_id ("-d"))
        {
        driver_id = get_tmid () ;
        }
    else
        {
        driver_id = tmid ;
        }

    if ( (driver_id < EXTM_FIRST_TM ) || (driver_id > EXTM_LAST_TM ) )
        {
        cmdf_error (err_queue, "\"%s\" found where \"a valid extm id\" expected\n", tkn_cur_tok.str);
        return ;
        }
   
    if (debug_pwrup)
        {
        pr (P_BTUP, "Installing EXTM %s (%d):\n", tmid_to_tmname (tmid), tmid) ;
        pr (P_BTUP, "\tdriver TM is %s (%d):\n", tmid_to_tmname (driver_id), driver_id) ;
        }
    }


/*-h- VOID cmdf_power_up ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Command format:
 *
 *          power_up <user config file>
 */
VOID cmdf_power_up ( VOID **err_queue )
    {                             
    jmp_buf err_jmp;
    
    if (debug_pwrup)
        pr (P_BTUP, "Processing power_up command\n"); 

    if (!setjmp (err_jmp))
        {
        tkn_set_longjmp (err_jmp); 
        }
    else 
        {
        //tkn long jump error
        cmdf_error (err_queue, tkn_err_msg);
        return;
        }
            
    tkn_need (TKN_ID);

    if(!powerup (tkn_cur_tok.str, err_queue))
        longjmp (pwrup_err_jmp_buf, JMP_PWRUP_UCONFIG_ERROR);
    }
       

/*-h- VOID cmdf_powerup_th ( VOID **err_queue )
 *
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *  Command format:
 *
 *          power_th [<head_no>]
 *
 */
VOID cmdf_powerup_th ( VOID **err_queue )
    {
    WORD   head_set = 1;

    if ( debug_pwrup )
        pr (P_BTUP,  "Processing test head powerup command\n" ) ;
 

    if ( tkn_found ( TKN_EOL ))
        {
        //default head 1
        }
    else
        {
        head_set = get_head_set ();
    
        if ( head_set != 1 )
            {
            if (head_set == 2) //head 2 - silent error
                {
                //silent the error on head - to support 2 head tester
                pr (P_BTUP, "Warning: head 2 is ignored - only head 1 is supported!\n");
                }
            else
                cmdf_error (err_queue, 
                            "illegal head(s): 0x%x for system with 1 head support", head_set);
            return;
            }
        }
    
    if ( !powerup_th (err_queue) )
        {
        longjmp ( pwrup_err_jmp_buf, JMP_PWRUP_HEAD_ERROR ) ;
        }
    }

/*-h- VOID cmdf_send_cmd ( VOID **err_queue )
 * 
 *      VOID    **err_queue     - pointer to the address of the error queue
 * 
 *      Cmdf_send_cmd parses the input line then sends a command to the
 *      tc.
 *
 *      Command format:
 *
 *          sc <cmd> <head> <status> [-d] 
 *
 *              [-d] - send data
 *
 *          data types (on following lines):
 *
 *              count   - COUNTs
 *              done    - finished entering data
 *              double  - DOUBLEs
 *              file    - raw data from a file
 *              float   - FLOATs
 *              hex     - bytes of hex data
 *              lcount  - LCOUNTs 
 *              lword   - same as lcount
 *              string  - strings or quoted strings 
 *              word    - same as count
 *
 *      Note: Any parsing errors cause a long jump back to main because
 *            errors sending a partial cmd cause undeterminable results.
 */
//these are the only two commands we support now
static TKN_TAB send_cmds[] =
{
    {"\11TC_SETDBG", TC_SETDBG},
    {"\13TC_SEND_APK", TC_SEND_APK}
};
#define SEND_CMDS_NUM (sizeof(send_cmds) / sizeof(TKN_TAB))
     
VOID cmdf_send_cmd ( VOID **err_queue )
    {                                      
    TEXT            buf[256] = "";
    BYTE            byte_data = 0;
    WORD            word_data = 0;
    WORD            cmd = 0;
    LCOUNT          data = 0;   
    FILE            *data_fl = NULL; 
    DOUBLE          double_data = 0.0;
    jmp_buf         err_jmp;
    FLOAT           float_data = 0.0;
    WORD            head_set = 1;
    LCOUNT          len = 0;
    LCOUNT          matched = 0;
    TEXT            *send_str = NULL; 
    BOOL            sent = FALSE;
    LWORD           status = STS_OK; 
    COUNT           typ = 0;
    BOOL            with_data = FALSE;
    COUNT           tmid = TM_ILLEGAL;
    WORD            *apk = NULL; //for send apk
    WORD             apkno = 0; //the index of apk

    if (!setjmp (err_jmp))
        {
        tkn_set_longjmp (err_jmp); 
        }
    else 
        {
        cmdf_error (err_queue, tkn_err_msg);
        longjmp (pwrup_err_jmp_buf, JMP_PWRUP_UCONFIG_ERROR);        
        }

    tkn_set_errors ( pwrup_tkn_error_message ) ; //setup error message
    
    if (tkn_found (TKN_INT))  
        {
        cmd = (WORD )tkn_cur_tok.vals.intval; //get command(number)
        if (!tkn_search(send_cmds, SEND_CMDS_NUM, dsp_cmd_text(cmd)))
            {
            pr (P_BTUP, "Error: command %s is not supported in this OS release! - ignore remaining data.\n",
                dsp_cmd_text(cmd));
            cmd = CMD_NO_OP;
            }
        }
    else
        {
        tkn_need (TKN_ID);
        cmd = tkn_search(send_cmds, SEND_CMDS_NUM, tkn_cur_tok.str);
        //cmd = dsp_cmd_val (tkn_cur_tok.str); //convert text to command id - this is time consuming
        if (!cmd)
            {
            //tkn_error(TKN_BAD_SEND_CMD, tkn_cur_tok.str);
            //invalid command, set to CMD_NO_OP
            pr (P_BTUP, "Error: command %s is not supported in this OS release! - ignore remaining data.\n",
                tkn_cur_tok.str);
            cmd = CMD_NO_OP;
            }
        }              
    
    head_set = get_head_set ();

    if ( head_set != 1)
        {
        //record it as a bad command but not to return yet, keep reading everything out
        cmd = CMD_NO_OP; //0 - not a valid command
        }

    //question: what is this 'status' field for?
    if (tkn_found (TKN_INT))  
        {
        status = tkn_cur_tok.vals.intval;  //get status?
        }
    else
        {
        tkn_need (TKN_ID);
        status = dsp_status_val (tkn_cur_tok.str); //get the status value, this is time consuming
        if (status == STS_BAD_STS)
            {
            tkn_error (TKN_BAD_SEND_STS, tkn_cur_tok.str);
            }
        }              
               
    with_data = NO;

    while (tkn_get () != TKN_EOL)
        {
        tkn_back ();  

        if (tkn_found_id ("-d"))
            {
            with_data  = YES; 
            }
        else 
            {
            tkn_error (TKN_BAD_SEND_OPT, tkn_cur_tok.str);
            }
        } 

    if (!with_data)
        return;  //all supported commands now requires data
    
    //to fully support this cmdf_send_cmd function, it requires the old process model,
    //where tc is sitting in a loop waiting for command/data coming from another process,
    //with the process model change, we can not fully support this, rather we'll selectively
    //support some of the commands:
    // - TC_SETDBG
    // - TC_OCS_CONNECT
    // - TC_SEND_APK
           
    /* there is data.  read in lines and act accordingly */                    
    while (with_data && cmdf_readln (buf, 256))
        {
        tkn_set_line (buf);

        if (tkn_get () == TKN_EOL)      /* use tkn_need_keyword */
            {
            continue;
            }

        //if no command to run, also continue until get "done!"
        if (cmd == CMD_NO_OP)
            continue;

        switch (tkn_search (sc_tbl, SC_LEN, tkn_cur_tok.str))
            { 
            case SC_DONE:
                with_data = NO;
                break;

            case SC_HEX:  //not supported now
                /*while (tkn_get () != TKN_EOL)
                    { 
                    matched = sscanf (tkn_cur_tok.str, "%2lx", &data); 
                    if (matched != 1)
                        {
                        tkn_error(TKN_BAD_SEND_HEX, tkn_cur_tok.str);
                        }
                    else
                        {
                        byte_data = (BYTE)data;
                        if (!write_tc_buf (&byte_data, sizeof (BYTE)))
                            {
                            }
                        }
                    }*/
                break;
                                           
            case SC_COUNT:
            case SC_WORD:
                { //this case defined local data, use a pair of {} to enclose it
                int word_id = 0; //index of the data
                WORD data_1 = 0; //first data value
                while (tkn_get () != TKN_EOL)
                    { 
                    matched = sscanf (tkn_cur_tok.str, "%hu", &word_data); //short int   //SPR 161389
                    if (matched != 1)
                        {
                        tkn_error(TKN_BAD_SEND_WORD, tkn_cur_tok.str);
                        }
                    else
                        {
                        word_id++;
                        if (word_id == 1)
                            data_1 = word_data;
                        //for action packet, this specifies the packet data word
                        switch (cmd)
                            {
                            case TC_SEND_APK:
                                //this value can be three cases:
                                //1. the length of the action packet - should be the first WORD
                                //2. the contents of the action packets - follow the length
                                //3. the end of the action packet - TM_EOAP
                                // ENDIAN_ISSUE: Need to form ap in correct endian format based on the tmid
                                if (need_swap(tmid)) // no need to validate the tmid. We will check this later before sending ap data!
                                    apk[apkno++] = SWAPS(word_data); // swap data to big endian for processed based tms
                                else
                                    apk[apkno++] = word_data;
                                break;
                            case TC_SETDBG:
                                if (word_id == 2) //even number
                                    {
                                    set_debug_switch(data_1, word_data); //data_1 is switch num and word_data is the value
                                    word_id = 0; //rewind index
                                    }
                                break;
                            default: //do nothing
                                break;
                            }
                                    
                        //for setdbg, the first word is the flag, the second word
                        //is the value
                        
                        }
                    }
                break;
                }
                                             
            case SC_LCOUNT:
            case SC_LWORD:
                while (tkn_get () != TKN_EOL)
                    { 
                    matched = sscanf (tkn_cur_tok.str, "%ld", &data); 
                    if (matched != 1)
                        {
                        tkn_error (TKN_BAD_SEND_LWORD, tkn_cur_tok.str);
                        }
                    else
                        {
                        //for send action packet, this should be the value
                        //that indicate the packet length (in BYTEs)
                        //not used for any other commands
                        switch (cmd)
                            {
                            case TC_SEND_APK:
                                //we know all action packets are in WORDs, 'data' is the number
                                //of bytes
                                apk = (WORD *)calloc(data / sizeof(WORD), sizeof(WORD));
                                break;
                            default:
                                break;
                            }
                        }
                    }
                break;

            case SC_FLOAT:  //not supported now
                /*while (tkn_get () != TKN_EOL)
                    { 
                    matched = sscanf (tkn_cur_tok.str, "%f", &float_data); 
                    if (matched != 1)
                        {
                        tkn_error (TKN_BAD_SEND_FLT, tkn_cur_tok.str);
                        }
                    else
                        {  
                        if (!write_tc_buf (&float_data, sizeof (FLOAT)))
                            {
                            }
                        }
                    }*/
                break;

            case SC_DOUBLE: //not supported now
                /*while (tkn_get () != TKN_EOL)
                    { 
                    matched = sscanf (tkn_cur_tok.str, "%lf", &double_data); 
                    if (matched != 1)
                        {
                        tkn_error(TKN_BAD_SEND_DBL,  tkn_cur_tok.str);
                        }
                    else
                        {  
                        if (!write_tc_buf (&double_data, sizeof (DOUBLE)))
                            {
                            }
                        }
                    }*/
                break;

            case SC_STRING: //not supported now
                /*while ((typ = tkn_get ()) != TKN_EOL)
                    { 
                    if (typ == TKN_QSTRING)
                        {
                        send_str = remove_quotes (tkn_cur_tok.str, '\"');
                        }
                    else
                        {
                        send_str = tkn_cur_tok.str; 
                        }

                     if (!write_tc_buf (send_str, walign (strlen (tkn_cur_tok.str) + 1)))
                        {
                        }
                    }*/
                break;

            case SC_FILE: //not supported now
                /*while (tkn_get () != TKN_EOL)
                    { 
                    if (!(data_fl = file_open (tkn_cur_tok.str, "r")))
                        {
                        tkn_error(TKN_BAD_SEND_FILE, tkn_cur_tok.str);
                        }
                    else
                        {
                        fseek (data_fl, 0, SEEK_END);
                        len = ftell (data_fl);  
                        fseek (data_fl, 0, SEEK_SET);
                        sent = write_tc_buf_fl (data_fl, len); //send length first
                        file_close (data_fl);
                        if (!sent)
                            {
                            }
                        } 
                    } */
                break; 
            
            case SC_TM:
                while (tkn_get () != TKN_EOL)
                    { 
                    tmid = tmname_to_tmid (tkn_cur_tok.str);
            
                    if (!tmid) 
                        {
                        tkn_error (TKN_BAD_SEND_TM, tkn_cur_tok.str);
                        }
                    else
                        {
                        //for send action packet, this will be the first member - tmid
                        }
                    }
                break;
            
            case SC_CMD: //not supported now
                /*while (tkn_get () != TKN_EOL)
                    { 
                    word_data = dsp_cmd_val (tkn_cur_tok.str);
            
                    if (!word_data) 
                        {
                        tkn_error(TKN_BAD_SEND_CMD, tkn_cur_tok.str);
                        }
                    else
                        {
                        count_data = (COUNT)data;
                        if (!write_tc_buf (&word_data, sizeof (WORD)))
                            {
                            }
                        }
                    } */
                break;
                                             
            default:
                tkn_error(TKN_BAD_SEND_DATA, tkn_cur_tok.str);
                break;
            }
        }

    //now we got all the data
    switch (cmd)
        {
        case TC_SEND_APK:
            {
            if (tmid != TM_ILLEGAL)
                {
                if (!proc_tm_apk(tmid, apk, &status))
                    {
                    pr(P_BTUP, "Error: can not send action packet to TM %s\n", tmid_to_tmname(tmid));
                    if (apk)
                        free(apk);
                    tkn_error(TKN_SEND_CMD_ERR, "TC_SEND_APK"); //this cause long jump
                    }
                if (apk)
                    free(apk); //free memory
                }
            else
                {
                pr(P_BTUP, "Error: no TM specified, can't send action packet!\n");
                }
            }
            break;
        default:  //no other command here
            break;
        }
             
    }


/*-h- COUNT get_tmid ()
 *
 *  Attempts to convert the next token into a tmid.  If it is out of range or otherwise
 *  not convertable, then TM_ILLEGAL is returned.
 *
 *  It is the responsibility of the caller to report any errors.
 */
COUNT get_tmid ()
    {
    COUNT   tmid = TM_ILLEGAL;
            
    if (tkn_found (TKN_ID)) 
        {
        tmid = tmname_to_tmid (tkn_cur_tok.str);    /* use tkn_need_keyword */

        if (!tmid) 
            {
            tmid = TM_ILLEGAL ;
            }
        } 
    else /* assume its the integer tm id */ 
        { 
        tkn_need (TKN_INT); 
        tmid = (COUNT)tkn_cur_tok.vals.intval;

        if ((tmid < 1) || (tmid > TM_MAX_DEVICE_CODE) )
            {
            if (debug_pwrup)
                {
                pr (P_BTUP, 
                    "%d is not in the range of legal TMIDs\n", tmid);
                }
            tmid = TM_ILLEGAL ;
            }
        }
    return (tmid) ;
    }

/* -h- start_one_tm_sim
 *
 *  WORD pid_index, WORD sub_index, WORD tmid, HEAD_SET_TYPE head_set, TEXT *temp_name)
 *
 */

static BOOL start_one_tm_sim (WORD pid_index, WORD sub_index, WORD tmid, TEXT *temp_name, VOID **err_queue)
    {
    TEXT                tm_chan_set[48] = "";
    WORD                execv_argc = 0;
    const char         *execv_args[40] = {0};
    const char         *name = 0; //exec name
    INT                 pid = -1;
    TEXT                sim_title[MAX_PNAME] = "";
    TEXT                tm_sim_name[40] = "";
    TEXT                *tm_sim_start_cmd = temp_name;

    TRACE trace("start_one_tm_sim");
    
    strcpy( tm_sim_name, tm_sim_names[ pid_index ] );

    //for multiple TMs (e.g. ap, sms, dps)
    if ( sub_index )
        {
        sprintf ( tm_chan_set, "%d", sub_index );
        strcat( tm_sim_name, tm_chan_set );
        if ( tmid == TM_ANALOG_PIN )
            {
            sprintf ( tm_chan_set, " channels [%d..%d] %s", (sub_index-1)*24+1, sub_index*24, head_set_txt[1] );
            }
        else if( tmid == TM_SMS )
            {
            sprintf( tm_chan_set, " channel [%d]", sub_index );
            }
        else if (tmid == TM_DPRO)
            {
            //digital pin channel
            sprintf ( tm_chan_set, " channel [%d..%d]", (sub_index-1)*128, sub_index*128-1);
            }
        else if ( sub_index == 2 )
            {
            sprintf ( tm_chan_set, " channels [5..12]");
            }
        else
            {
            sprintf ( tm_chan_set, " channels [1..4]");
            }
        }
    else
        {
        strcpy( tm_chan_set, "" );
        }

    /*  find the last slash */
    char *last_slash = strrchr(tm_sim_start_cmd, '/');
    char *file_suffix = 0;
    if (last_slash)
        file_suffix = strchr(last_slash, '.');
    else
        file_suffix = strchr(tm_sim_start_cmd, '.');

    sprintf( sim_title, "%s%s", tm_sim_name, file_suffix ? file_suffix : "");

    execv_argc = 0;

    //for dpro if started from xterm
    char pinarg[5] = "";

    if ( show_sim_pads ) //show pad
        {
        name = "/usr/openwin/bin/xterm"; //xterm name
        execv_args[execv_argc++] = sim_title;
        execv_args[execv_argc++] = "-title";
        execv_args[execv_argc++] = sim_title;
        if ( *display_name )
            {
            execv_args[execv_argc++] = "-display";
            execv_args[execv_argc++] = display_name;
            }

        execv_args[execv_argc++] = "-sl"; //scroll line number
        execv_args[execv_argc++] = "1024";
        execv_args[execv_argc++] = "-e"; //the program to be run inside the xterm
        execv_args[execv_argc++] = tm_sim_start_cmd;
        //note: here it's a problem to dpro, because we change argv[0] so it knows which bank it is; when
        //it's started by xterm, the actual program is invoked and the bank number information is missing;
        //it's not a problem for other TM simulators because it's used only for 'ps' display purpose, not
        //really useful, the actual bank number is sent using action packet from evtc (so whoever connects
        //first is assigned the first bank, sms1 simulator is not necessarily the first bank!) - yux 04/07/2003
        if (tmid == TM_DPRO)
            {
            execv_args[execv_argc++] = "-pin"; //pass -pin so it knows which bank it is, full it to ignore the argv[0]
            sprintf(pinarg, "%d", (sub_index-1)*128); //start pin number    
            execv_args[execv_argc++] = pinarg;
            }
        }
    else /* show_sim_pads */
        {
        name = tm_sim_start_cmd; //the program to be run
        execv_args[execv_argc++] = sim_title; //the args as passed in
        }

    execv_args[execv_argc++] = "-t";
    /*if (tmid == TM_DPRO) //start dpro simulator in exactly the same way as other TM sims
        {
        execv_args[execv_argc++] = (char *)sim_tester_name; //take tester name
        execv_args[execv_argc++] = "-h"; //specify head 1
        execv_args[execv_argc++] = "1";
        execv_args[execv_argc++] = "-p"; //pass -pin so it knows which bank it is, full it to ignore the argv[0]
        execv_args[execv_argc++] = (sub_index-1)*128; //start pin number        
        }
    else*/
    execv_args[execv_argc++] = (char *)leafname(tester_dir); //only use the tester name, not the full dir
    
    execv_args[execv_argc++] = (char *)0; //end


    /* Added this part for the problem concerning to the partial_powerup.
     * The problem we had was that if we had a simulator already running
     * (most of the occasion 'cex> partial_powerup' got executed is the case),
     * it forks and exec the simulator regardless of the existance of
     * that process.
     */
    //note we need to check this only for partial powerup
    if (Is_sim_already_running( sim_title, (char *)leafname(tester_dir)) )
        {
        printf("cmd_start_tm_simulator: %s is already running\n", sim_title );
        printf("    Skip creating new one\n") ;
        return YES;
        }
    /*
    if(PPU_A_CRATE || PPU_ALL_CRATE)
        if(pid = Is_sim_already_running( sim_title, (char *)leafname(tester_dir)))
             kill(pid,SIGTERM);
    */
    /* end of insertion */    
    /*else*/

	//	skip creating simulators for evtc
	//
	if ( MTP_Client::GetSessionType() != EVX_NO_SESSION_TYPE )
        {
        switch ( pid = fork ())   /** Returns child pid, used to kill later. **/
            {
            case -1:
                {
                // Error
                char szError[1024];
                int saved_errno = errno; //somehow after the pr call it's changed to 0, so save it, don't change this - yux 07/09/2003
                pr (P_BTUP, "Error: can't fork new process for %s simulator %d : %s\n",
                    tm_sim_names[ pid_index ], sub_index, strerror_r(saved_errno, szError, 1024));
                pr_queue_add(err_queue, P_BTUP, "Error: can't fork new process for %s simulator %d : %s\n",
                    tm_sim_names[ pid_index ], sub_index, strerror_r(saved_errno, szError, 1024));
                return (NO); //returned, so no need for break
                }

            case 0:
                {
                // Child
                int exec_flag = execv(name, const_cast<char *const *>(execv_args));

                if ( exec_flag )
                    {
                    char szError[1024];
                    int saved_errno = errno; //somehow after the pr call it's changed to 0, so save it, don't change this - yux 07/09/2003
                    pr (P_BTUP, "Can't exec %s simulator %d : %s!\n", tm_sim_names[ pid_index ], sub_index, strerror_r(saved_errno, szError, 1024));
                    pr_queue_add(err_queue, P_BTUP, "Can't exec %s simulator %d : %s!\n", tm_sim_names[ pid_index ], sub_index, strerror_r(saved_errno, szError, 1024));
                    return (NO);
                    }

                //exit(1);  //child finishes
                break;  /*  end of case child */
                }

            default: //parent fork ok
                //record dpro TM pid because it does not communicate through EBUS socket
                //we don't need to save the other TM simulators' pids because they will
                //connect to TC and tell TC their pids
                if (tmid == TM_DPRO)
                    dpro_pids[sub_index-1] = pid;
                else
                    {
                    tm_sims_started_count++; //increase this number so TC knows how many TM simulators to expect
#ifdef USE_A_THREAD
                    //start the wait_for_tm_sims thread to wait for tm sims connection
                    extern pthread_t wait_tm_sims_tid;
                    if (pthread_equal(wait_tm_sims_tid, (pthread_t)0) || pthread_kill(wait_tm_sims_tid, 0) != 0)
                        {
                        extern void start_wait_for_all_tm_sims_connect();
                        //create a thread to do the wait tm sim connection job
                        start_wait_for_all_tm_sims_connect();
                        }
#endif
    
                    }
                break;
            }
        }
    
    if (debug_sims)
        {
        printf( "\nstart_tm_sims, pid %x ...\n", pid );
        printf   (" tm_sim_name      : %s\n", tm_sim_name );
        printf   ("  tm_id            : 0x%x\n", tmid );
        printf   ("   show_pad         : 0x%x\n", show_sim_pads );
        printf   ("    debug_sim        : 0x%x\n", debug_sims );
        printf   ("     tm_sim_start_cmd : %s\n", tm_sim_start_cmd );
        printf   ("      tm_chan_set      : %s\n", tm_chan_set );
        printf   ("       sim_path         : %s\n", ltx_path );
        printf   ("        display_name     : %s\n", display_name );
        }

    //if (debug_pwrup)
	if ( pid > 0 )
		{
		pr (P_BTUP, "       ... %s simulator %d is running ...\n", tm_sim_names[ pid_index ], sub_index );
		}

    return (YES);
    }



/*-h- TEXT *error_message (COUNT  errnum )
 *
 *  Returns the error message associated with the error number.
 *  Returns NULL if error number undefined.
 *.....................................................................
 */
const char *pwrup_tkn_error_message (COUNT errnum)
    {             
    //TRACE trace("error_message");
    switch ( errnum )
        {
        case TKN_INVALID_LINE:        return ( "Unknown identifier: %s" ) ;
        case TKN_UNKNOWN_CRATE:       return ( "Crate not yet specified" ) ;
        case TKN_UNKNOWN_SLOT:        return ( "Invalid slot number: %d" ) ;
        case TKN_BAD_CRATE_NUMBER:    return ( "Invalid crate number: %d" ) ;
        case TKN_BAD_HEAD_NUMBER:     return ( "Invalid head number: %d" ) ;
        case TKN_BAD_CRATE_TYPE:      return ( "Unknown crate type: %s" ) ;
        case TKN_BAD_SLOT_TYPE:       return ( "Unknown slot identifier: %s" ) ;
        case TKN_BAD_DEV_TYPE:        return ( "Unknown board name: %s" ) ;
        case TKN_BAD_BOARD_ID:        return ( "Invalid board id: %s" ) ;
        case TKN_BAD_BOARD_VAR:       return ( "Invalid board variation: %s" ) ;
        case TKN_BAD_BOARD_REV:       return ( "Invalid board rev level: %s" ) ;
        case TKN_BAD_BOARD_SNUM:      return ( "Invalid board serial number: %s" ) ;
        case TKN_BAD_CTRL_NUM:        return ( "Invalid controller number: %d" ) ;
        case TKN_BAD_OPTION:          return ( "Unknown option: %s" ) ;
        case TKN_MULTDEF_CTRL_NUM:    return ( "Mult. defined controller for head %d" ) ;
        case TKN_MULTDEF_SLOT:        return ( "Slot # %d in crate %d(%s) multiply defined" ) ;
        case TKN_MULTDEF_CRATE:       return ( "Crate # %d multiply defined" ) ;
        case TKN_BAD_HEAD_ASSIGNMENT: return ( "Illegal head assignment: 0x%x" ) ;
        case TKN_BAD_HEAD_COUNT:      return ( "Illegal head count: 0x%x" ) ;
        case TKN_UNKNOWN_DEVICE_TAG:  return ( "Unknown device tag: %s" );
        case TKN_UNKNOWN_DEVICE:      return ( "Unknown device name: %s" );
        case TKN_BAD_PN_PFX:          return ( "Invalid board part number prefix: %s" );
        case TKN_MULTDEF_TAG:         return ( "Multiple definition of device tag: %s");
        case TKN_BAD_BASELINE_NAME:   return ( "The baseline name is incorrect: %s");
        case TKN_BAD_HVDP_FARM:       return ( "Illegal HVDP FARM assignment: %d" ) ;
        case TKN_BAD_SEND_CMD:        return ( "The command is illegal: %s" );
        case TKN_BAD_SEND_STS:        return ( "Bad send command status: %s" );
        case TKN_BAD_SEND_OPT:        return ( "\"%s\" found where \"-d\" expected" );
        case TKN_BAD_SEND_HEX:        return ( "Bad hex value: %s");
        case TKN_BAD_SEND_WORD:       return ( "Bad word value: %s");
        case TKN_BAD_SEND_LWORD:      return ( "Bad lword value: %s");
        case TKN_BAD_SEND_FLT:        return ( "Bad float value: %s");
        case TKN_BAD_SEND_DBL:        return ( "Bad double value: %s");
        case TKN_BAD_SEND_FILE:       return ( "Can not open file: %s");
        case TKN_BAD_SEND_TM:         return ( "Unknown TM name: %s");
        case TKN_BAD_SEND_DATA:       return ( "Bad data format in send cmd: %s");
        case TKN_SEND_CMD_ERR:        return ( "Error sending command: %s");
        case TKN_HEAD_2_NO_SUPPORT:   return ( "Head 2 is not supported in this release, ignored!");
        case TKN_MULT_DEF_DRVR:       return ( "More than 1 '-tm' defined : %s : %s" );
        case TKN_MULT_DEF_FIRSTCHAN:  return ( "More than 1 '-firstchan' defined : %d : %d" );
        case TKN_MULT_DEF_HSSBOX:     return ( "More than 1 '-hssbox' defined : %d : %d" );
        default:                      return ( NULL ) ;
        }
    }



//
// Local Variables:
// c-file-style: "ltx"
// End:
//


