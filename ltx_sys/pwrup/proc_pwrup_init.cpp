//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// proc_pwrup_init.cxx  --  
//
// This file defines functions that is the entry point of power up
// process. The main program module should call this function first
//////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <setjmp.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string>

#ifndef LINUX_TARGET
#include <sys/sunddi.h>
#endif

#include <strings.h>
#include <dlfcn.h>

#include "include/strlib.h"

#include "include/names.h"

#include "include/proc_args.hxx" //where the globalv vars are defined
#include "include/pr_libs.hxx"
#include "include/proc_cmdf.hxx"
#include "include/proc_pwrup_init.hxx"
#include "include/proc_env_lib.hxx"


#include "include/inv_extm_crates.hxx"
#include "include/inv_top_manager.h" //for read_inventory_files
#include "include/inv_name_filter.hxx"
#include "inventory/inv_baseline_rtns.h"
#include "inventory/inv_directed_cal.h"

#include "proc_ta_rtns.h"
#include "include/tcif_history.h"
#include "mtplib/mtp_client.hxx"
#include "mtplib/mtbf_log.hxx"


#include "include/files.h"  //for find_file

static WORD unique_serial_number(char *serial_number);

//define this to use a separate thread to wait for TM simulators connection
//note: use a separate thread is a good idea, if demonstrate using thread to
//achieve concurrency, because while the init thread is starting TM sims, the
//separately created thread can wait for the TM to connect, so by the time
//all sims are started, immediately after all sims should be conncted.
//But the problem is that the init thread will also use the same sockets to
//talk to the sims (proc_send_cmd), the two thread will be competing for the
//same sockets and one will fail

#define USE_A_THREAD

#define PPS_CPS_CRATE(crt)  (crt == 1)

#ifndef USE_A_THREAD
extern int wait_for_all_tm_sims_ebus_connect();
#endif

extern WORD driver_reloaded_tm[TM_TABLE_SIZE];
extern WORD driver_reloaded_cnt;
//set power up error jump buffer
jmp_buf pwrup_err_jmp_buf;

//sio line, does not exist
FILE    *sio_fp      = NULL; 
BOOL     using_sio = FALSE;

/*
 * Pop up an error message window using xmsg command.
 * This is simular to pr_queue_dump.
 *
 * This function is copied from tcif_cmdf.c
 */
extern int pr_queue_msg_window(VOID *hd, BOOL fatal);

//this global record the pid of the xmsg to show pwrup error
int pwrup_xmsg_pid = 0;

bool is_dir_empty(const char* pwrup_dir)
{
    if (pwrup_dir == NULL) return false;
    
    DIR *dir = opendir(pwrup_dir);
    if (NULL == dir) return false;

    struct dirent *dent = NULL;
    errno = 0;
    for (dent = readdir(dir); errno == EINTR || dent != NULL; dent = readdir(dir))
    {
	if (errno == EINTR) 
	{
	    //		printf ("########## readdir aborted, retrying \n");
	    errno = 0;
	    continue;
	}
        else if (errno != 0)
            break;
	if (dent->d_name != NULL)
	{
	    if ((strncmp(dent->d_name, ".", 1) != 0)) // ignore dot files
	    {
		closedir(dir);
		return false;  // found something in the directory 
	    }
	}
    }
    closedir(dir);
    return true;
}


// check_and_copy_default_pwrup() returns true if pwrup directory is originally empty
// and files from the default simulator (EX_FX1) pwrup are copied into the pwrup directory.
bool copy_default_pwrup(const char* pwrup_dir)
{
    if (pwrup_dir == NULL)
	return false;

    TEXT default_pwrup_dir[MAX_PNAME+1] = "";
    sprintf(default_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], NAMES_APWRUP_DIR_TEXT);
    

    DIR *dir = opendir(default_pwrup_dir);
    if (NULL == dir) return false;

    struct dirent *dent = NULL;
    errno = 0;
    for (dent = readdir(dir); errno == EINTR || dent != NULL; dent = readdir(dir))
    {
	if (errno == EINTR) 
	{
	    errno = 0;
	    continue;
	}
	if (dent->d_name != NULL)
	{
	    if ((strcmp(dent->d_name, ".") != 0) && (strcmp(dent->d_name, "..") != 0))
	    {
		std::string newfile(default_pwrup_dir);
		newfile += "/";
		newfile += dent->d_name;
		DIR *isDir = opendir(newfile.c_str());
		if (isDir != NULL) {  // directory so skip
		    closedir(isDir);
		}
		else {  // file so copy
		    std::string cp_cmd("/bin/cp ");
		    cp_cmd += newfile;
		    cp_cmd += " ";
		    cp_cmd += pwrup_dir;

		    int sys_result = system(cp_cmd.c_str()) ;
		    if (sys_result == -1) { //fail
            char szError[1024];
			pr (P_BTUP, "Error: can't copy %s into %s: %s\n", newfile.c_str(), pwrup_dir, strerror_r(errno, szError, 1024));
		    }
		    std::string pwrupfile(pwrup_dir);
		    pwrupfile += "/";
		    pwrupfile += dent->d_name;
		    chmod(pwrupfile.c_str(), S_IRUSR | S_IWUSR | S_IRGRP |  S_IROTH | S_IWOTH);			
		}
	    }
	}
    }
    closedir(dir);
    return true;
}

//this is the single entry point for power up process
BOOL pwrup_init()
    {
    //the error queue used in power and inventory
    VOID *err_queue = NULL;

    TEXT  prev_crate_name[UC_NAME_LENGTH + 1]={0};
    TEXT  cur_crate_name[UC_NAME_LENGTH + 1]={0};
    TEXT  crate_info[LOG_PATH_MAX_SIZE]={0};
    TEXT  prev_tester_sn[UCSN_LENGTH + 1]={0};
    TEXT  cur_tester_sn[UCSN_LENGTH + 1]={0}; 
    const char *cur_tester_sn_ptr = cur_tester_sn;
    WORD  first_read_sts;
    WORD  second_read_sts;
    STS   log_sts;

    //get the pwrup error message file
    TEXT pwrup_err_file[MAX_PNAME];
    sprintf(pwrup_err_file, "%s/%s", tester_dir, PWRUP_ERR_FILE);
    int num_err = 0;
    //set error jump buffer
    int pwrup_err = setjmp(pwrup_err_jmp_buf);
    switch (pwrup_err)
        {
          case JMP_NONE: //ok set jump
            {
            if(partial_powerup)
            {
                return YES;
            }
           
            /* Read the inventory database data files into memory */
            /* we need to do this even for partial power up because something may be changed */

			read_inventory_files ( &err_queue ); //this needs to be done before power up
            
            // TesterBus config takes care of databus management for all system types.

            //power up using the two cmd files under <tester>/pwrup directory, if we can not
            //find these files, the default ones from /ltx/default_sims/<hf_xxx_sim>/pwrup
            //will be used, we'll get the digital type before this call
            vx_digital_driver_installed = NO;
#ifdef LINUX_TARGET
            sleep(1);	
#endif
	    
	    TEXT    *pname = 0; 
	    TEXT    new_file[MAX_PNAME] = "";
	    TEXT    pwrup_dir[MAX_PNAME + 1] = "";
	    // TEXT    default_pwrup_dir[MAX_PNAME+1] = "";
	    
	    //get the tester power up dir
	    
	    sprintf(pwrup_dir, "%s/%s", (char *)tester_dir, NAMES_APWRUP_DIR_TEXT);
	    // sprintf(default_pwrup_dir, "%s/default_sims/%s/%s", ltx_path, hf_sim_names[digitalCrateType], NAMES_APWRUP_DIR_TEXT);
	    // pname = find_file (new_file, MAX_PNAME, sys_pwr_up, pwrup_dir, default_pwrup_dir, NULL);
	    pname = find_file (new_file, MAX_PNAME, sys_pwr_up, pwrup_dir, NULL);
	    
            // check if pwrup is empty for the tester being used.
	    // it should only be empty if this is the user's default sim and it is being
	    // used for the 1st time.
	    // If it is empty then copy files from the default simulator into the user's sim.
	    if(is_dir_empty(pwrup_dir) == true)
	    {
		copy_default_pwrup(pwrup_dir);
	    }
	    else
	    {
		if(!pname) 
		{
		    
		    if(!powerup ("user_config", &err_queue))
			longjmp (pwrup_err_jmp_buf, JMP_PWRUP_UCONFIG_ERROR);
		}
		else
		{
		    
		    cmd_file (&err_queue, sys_pwr_up);
		}
	    }

            //inventory stuff goes here
            //
            //NOTE: there's an interesting problem here.
            //Ideally, we'll do the pwrup & inventory before putting TC in the tc_idle waiting
            //loop for messages from outside.
            //However, to do inventory on the TMs, we need to know if the TMs are loaded and
            //are working. And the TMs notify TC that they are working by sending action packets,
            //which is handled by TC within tc_idle (cond_get) loop.
            //So here we got a contradiction here, the solution is to wait for all TM simulators
            //ebus connection - wait for the thread to finish
            if (using_sim)
                {
#ifdef USE_A_THREAD
                extern void finish_wait_for_all_tm_sims_connect();
                //wait for the thread to finish (actually cancel it since the thread won't know
                //how many tm sims to wait for
                finish_wait_for_all_tm_sims_connect();
#else

                //use the following for single thread instead of a separate thread
                (void)wait_for_all_tm_sims_ebus_connect();
#endif
                }

            //put dpro communication code here - do it for both hardware and simulator
            if (ld_tm_count[TM_DPROL_INDEX] > 0)
                {
                //can not do dpro config until envision is initialized.    
                //extern void config_DPRO(int pass);
                //config_DPRO(2); //pass 2, give it 2 seconds to connect
                }


			if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
				pr (P_BTUP, "\nInventory all tester hardware ...\n");
            //1. when we reached here, we've done inventory of the tester mainframe crates
            //2. process synchro pseudo crates
            inv_synchro_pseudo_crates(&err_queue);
            //3. process extm crates
#ifdef LINUX_TARGET
            sleep(1);
#endif
            inv_extm_crates(&err_queue);

            /* The name-filter db is already read in.  Now add pointers from
             * it to the board database.
             * This needs to be done even for partial power up, but it does not need to be done
             * if it's just TC detected some crate power done
             */
            add_board_names_to_board_database ( &err_queue );
            
            /* get the tester S/N from tester_dir/user_data/.tester_unique_sn */    
            first_read_sts = mtp_get_tester_sn(prev_tester_sn, prev_crate_name, tester_dir);    

            //Now the board database is complete, run the configurator to generate IU data
            process_board_table(&err_queue);

            //post inventory stuff
        
			second_read_sts = unique_serial_number(cur_tester_sn);

			if(first_read_sts == STS_OK) 
              {        
                /* if there is a mismatch in tester S/N of the first read (i.e. before the inventory)
                 * and the second read (after the inventory), a set of pre-defined files will be deleted.
                 */
                if((second_read_sts == UCSN_SN_ALL_ZEROS) && using_sim)
                  {
                    cur_tester_sn_ptr = leafname(tester_dir);
                    second_read_sts   = UCSN_OK;
                  }
                
                if((second_read_sts == UCSN_OK) || (second_read_sts == UCSN_TRUNCATED))
                  if(strcmp(prev_tester_sn, cur_tester_sn_ptr)  != 0)
                    {
                      pr(P_LOG,"Warning: tester mismatch, deleting tester archive files...\n");
                      mtp_delete_tester_archive_files(tester_dir);
                      if(strcmp(prev_crate_name, cur_crate_name) != 0)
                        {
                          sprintf(crate_info, "Previous serial number: %s(%s), New serial number: %s", prev_tester_sn, prev_crate_name, cur_tester_sn_ptr);
                        }
                      else
                        {
                          sprintf(crate_info, "Previous serial number: %s, New serial number: %s", prev_tester_sn, cur_tester_sn_ptr);
                        }
                      log_event(leafname(tester_dir), "node", "move", cur_crate_name, crate_info, &log_sts);
                      if (!log_sts.ok())
                        pr(P_LOG, "%s\n",log_sts.msg());
                      log_sts.clear();
                      
                      mtp_write_tester_sn(cur_tester_sn_ptr, cur_crate_name, tester_dir);
                      
                    }
              }
            else
              {
                /* write them to tester_dir/user_data/.tester_unique_sn */
                if(using_sim)
                  mtp_write_tester_sn(leafname(tester_dir), cur_crate_name, tester_dir);
                else if((second_read_sts == UCSN_OK) || (second_read_sts == UCSN_TRUNCATED))
                  mtp_write_tester_sn(cur_tester_sn, cur_crate_name, tester_dir);
              }
            
            /* Do any post inventory driver configs*/
			if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
				pr (P_BTUP, "Executing post inventory driver configs...\n");
            check_rf3g_crystal ();
            
            //Tester Archive goes here - initialize tester archive
            proc_init_ta();

            WORD hd_set = get_post_inventory_head_set( &err_queue );
            //baseline stuff goes here
            /* Figure and send baseline info to TMs */
            if (hd_set == 1)
                send_baseline_info_to_tms ( &err_queue, P_BTUP);

            //check for mandatory stuff goes here
            check_for_mandatory_devices( &err_queue );
            
            //directed cal stuff goes here
            if (hd_set == 1)
                do_dir_cal_load_calfactors( YES, &err_queue );

            
            //build tester configuration history file
            build_tester_history();
            
            //send crate data table to TC runtime format
            send_crate_data();
            //done, notify tester ready and mark in_powerup as NO when this returns YES
            //TC should call tc_pwrup_done() after this function returns YES; //
            if (err_queue)
                {
                pr (P_BTUP, "\n");
                pr (P_BTUP, "**************************************************\n");
                pr (P_BTUP, "* Powerup Error Summary                           \n");
                pr (P_BTUP, "**************************************************\n");
                // write the error to file
                pr_queue_dump(err_queue, pwrup_err_file);
                num_err = pr_queue_dump(err_queue, (WORD)P_NO_OVERRIDE);

                //show the dialog box only if user does not specify not to
                //if the envirionment is not set (by nicmond from the ltx_tester_environment file)
                //or not set to FALSE, show the dialog
                char *show_pwrup_err = getenv("POWERUP_WARNING_DIALOG");
                if (!show_pwrup_err || strcasecmp(show_pwrup_err, "FALSE") != 0) //case insensitive
                    pwrup_xmsg_pid = pr_queue_msg_window(err_queue, FALSE);
                pr_queue_free(&err_queue);
                err_queue = NULL;
                pr (P_BTUP, "**************************************************\n");
                pr (P_BTUP, "\n**** Powerup sequence complete: %d Errors ****\n",
                    num_err );
                }
            else
                {
                //everything is OK, remove the error file
                unlink (pwrup_err_file); //no need to check error
				if ( MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE )
					pr (P_BTUP, "**** Powerup sequence complete ****\n"); //some people may want this message
                }
            }
            return YES;
        case JMP_PWRUP_UCONFIG_ERROR:
            //user config error
            pr (P_LTX_ALL | P_BOOT, "Error during power up tester, abort power up!\n");
            pr_queue_add(&err_queue, P_BTUP, "Error during power up tester, abort power up!\n");
            break;
        case JMP_PWRUP_HEAD_ERROR:
            pr (P_LTX_ALL | P_BOOT, "Error during power up test head, abort power up!\n");
            pr_queue_add(&err_queue, P_BTUP, "Error during power up test head, abort power up!\n");
            break;
        default: //there shouldn't be any inventory error
            pr (P_LTX_ALL | P_BOOT, "Unknown error, abort power up!\n");
            pr_queue_add(&err_queue, P_BTUP, "Unknown error, abort power up!\n");
            break;
        }
    //if we get here, something is wrong, won't power up
    if (err_queue)
        {
        pr (P_BTUP, "\n");
        pr (P_BTUP, "**************************************************\n");
        pr (P_BTUP, "* Powerup Error Summary                           \n");
        pr (P_BTUP, "**************************************************\n");
        num_err = pr_queue_dump(err_queue, (WORD)P_NO_OVERRIDE);
        //dump it to a file too
        pr_queue_dump(err_queue, pwrup_err_file);
        //for fatal errors, always show the dialog
        pwrup_xmsg_pid = pr_queue_msg_window(err_queue, TRUE);
        pr_queue_free(&err_queue);
        err_queue = NULL;
        pr (P_BTUP, "**************************************************\n");
        pr (P_BTUP, "\n**** Powerup sequence complete: %d Errors ****\n",
            num_err );
        }

    return NO;
    }





#if defined(None)
#undef None
#endif
#include "testerbus/manager/TesterBusIf.h"

/* read the unique S/N after the bootTP from the TesterBus 
*/
static WORD unique_serial_number(char *serial_number)
{
	strncpy(serial_number, LTXC::Core::TesterBusIf().getSystemId().c_str(), UCSN_LENGTH);
	serial_number[UCSN_LENGTH] = '\0';
	return strpbrk(serial_number, "123456789") ? UCSN_OK : UCSN_SN_ALL_ZEROS; 
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

