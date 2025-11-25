
   /***************************************************************************** 
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HardwareControl.cxx

    Created:  Mark Deome,  Date 9/12/90

    Purpose: Control routines

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    08-20-99  RST  change exec_fp[xx] to get_execfp( xx ) because of possible
                   NULL pointer.

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "rtls_stubs.h"
#include "HWT_Primitives.hxx"
#include "memory.h"
#include "HardwarePattern.hxx"
#include <pthread.h>
/* ***************************************************************************** */
void init()
{
    static pthread_t tid_hard = pthread_self();
    extern int ev_i_am_evtc;
    if (!pthread_equal(tid_hard, pthread_self()) && ev_i_am_evtc)
    {
	EvH_Pattern::TSINT_NUM = 0;
	EvH_Pattern::DOMAIN_NUM = -1;
	tid_hard = pthread_self();
    }
}
void evH_apg_display_help()
{
  fprintf(evH_file, "Name          Description\n");
  fprintf(evH_file, "----          ----------------------------------\n");
  fprintf(evH_file, "FG            NOP Instruction\n");
  fprintf(evH_file, "BG            Background Instruction\n");
  fprintf(evH_file, "IN            Invert Instruction\n");
  fprintf(evH_file, "B=            Put Instruction\n");
  fprintf(evH_file, "=0            Load (Reset) Instruction\n");
  fprintf(evH_file, "++            Increment Instruction\n");
  fprintf(evH_file, "--            Decrement Instruction\n");
  fprintf(evH_file, "<1            Left Shift Fill 1 Instruction\n");
  fprintf(evH_file, "<0            Left Shift Fill 0 Instruction\n");
  fprintf(evH_file, "==            Swap Instruction\n");

  fprintf(evH_file, "FL            FLOG Instruction\n");
  fprintf(evH_file, "LD            Load VREG int Foreground Instruction\n");
  fprintf(evH_file, "LV            Put IGDAT into VREG Instruction\n");
  fprintf(evH_file, "<<            Left Shift Rotate Instruction\n");
  fprintf(evH_file, "\n");
}

/* ***************************************************************************** */

void evH_mode_display_help()
{
  fprintf(evH_file, "DISPLAY_NORMAL		Normal DPM display (default)\n");
  fprintf(evH_file, "DISPLAY_HFM		HFM DPM display.\n");

}


/* ***************************************************************************** */

void evH_print_help()
{
  if (strncmp(evH_db_com.tokens[1], "fl", 2) == 0) {
	fprintf(evH_file," continue                                  - Continue from breakpoint.\n");
	fprintf(evH_file," quit                                      - Quit debugger but stay at breakpoint.\n");
	fprintf(evH_file," breakpoint                                - Enter new breakpoint.\n");
        fprintf(evH_file," record [file_name]                        - Capture commands to file_name.\n");
        fprintf(evH_file," close                                     - Close recording file.\n");
        fprintf(evH_file," playback [file_name]                      - Playback commands from file_name.\n");
	fprintf(evH_file," loop_pat [all]                            - loop presently setup pattern.\n");
	fprintf(evH_file," stop_pat                                  - stop pattern loop or run setup once.\n");
	fprintf(evH_file," .                                         - repeat last command.\n");
	return;
   }

  if (strncmp(evH_db_com.tokens[1], "rt", 2) == 0) {
        if (evH_db_com.size > 2)
		evH_rtls_template(evH_db_com.tokens[2]);
	else
		evH_rtls_listing();
  }

  if (strncmp(evH_db_com.tokens[1], "re", 2) == 0) {
	fprintf(evH_file," w reg_name.pin# value                     - write a register.\n");
	fprintf(evH_file," r reg_name.pin#                           - read a register.\n");
        fprintf(evH_file,"                                           - reg_name is register name.\n");
        fprintf(evH_file,"                                           - pin# is pin number, name, or expression.\n");
        fprintf(evH_file,"                                           - value is ddd (decimal), 0xhhh (hexidecimal), or FFF (float).\n");
	return;
  }

  if (strncmp(evH_db_com.tokens[1], "di", 2) == 0) {
        fprintf(evH_file," markers pin_expr start_timeset_expr stop_timeset_expr - Display timing values on pins.\n");
        fprintf(evH_file," pattern pin_expr start_expr stop_expr     - Display pattern vector data on pins.\n");
        fprintf(evH_file," patt_log pin_expr start_cnt stop_cnt      - Display executed pattern data on pins.\n");
        fprintf(evH_file," pin_setup pin_expr {PMU | PS | levels | pin_state } - Display the PEC relays, state and pin_mode on pins.\n");
        fprintf(evH_file," response_log pin_expr start_cnt stop_cnt  - Display response log data on pins.\n");
        fprintf(evH_file," measured_values [INT | FLOAT] } - Display result variables.\n");
        fprintf(evH_file," toggle tester_chan patt_name              - Set a toggle waveform to testhead.\n");
        fprintf(evH_file," trigger tester_chan patt_name addr_offset - Set a trigger pulse to testhead.\n");
        fprintf(evH_file,"\n start_expr can be\n");
        fprintf(evH_file,"         pattern label expression          - super_pat.sub_pat.label\n");
        fprintf(evH_file,"         pattern vector                    - super_pat.sub_pat.vector#\n");
        fprintf(evH_file," stop_expr can be\n");
        fprintf(evH_file,"         pattern label expression          - super_pat.sub_pat.label\n");
        fprintf(evH_file,"         pattern vector                    - super_pat.sub_pat.vector#\n");
        fprintf(evH_file,"         number of vectors from start      - vector#\n");
        fprintf(evH_file," start_timeset_expr/stop_timeset_expr can be\n");
        fprintf(evH_file,"         start_expr                        - see start_expr above\n");
        fprintf(evH_file,"         timeset number                    - timeset#\n");

        fprintf(evH_file,"\n The following tokens are used by the response log display:\n");
        evH_response_log_help();

	fprintf(evH_file, "\n The following tokens are used by the APG display:\n");
	evH_apg_display_help();
  }

  if (strncmp(evH_db_com.tokens[1], "tsint", 5) == 0) {

	fprintf(evH_file," tsint <number>                         - Sets TSINT to number 0 through 63 (default = 0).\n");
	fprintf(evH_file," tsint <number>			  - Set TSINT number to -1 to display all.\n");
	fprintf(evH_file," tsint?                                 - returns current TSINT setting.\n");
  }
  if (strncmp(evH_db_com.tokens[1], "domain",6) == 0){
        fprintf(evH_file," domain <number>			  - Sets DOMAIN to number 0 through 5 (default = 0).\n");
	fprintf(evH_file," domain?				  - returns current DOMAIN setting. \n");
  }

  if (strncmp(evH_db_com.tokens[1], "mode",4) == 0) {
        fprintf(evH_file, "\nThe following arguments can be used with the mode command:\n");
	evH_mode_display_help();
	fprintf(evH_file, "\nmode? returns which modes are selected\n");
  }

  //if (strncmp(evH_db_com.tokens[1], "pi", 2) == 0) {
//}

}

/* ***************************************************************************** */

boolean evH_help()
{
   if (evH_db_com.size > 1)
     evH_print_help();
   else {
     fprintf(evH_file," man flow                                  - Entry and exit commands.\n");
     fprintf(evH_file," man rtls                                  - Supported RTLS commands.\n");
     fprintf(evH_file," man rtls [name]                           - Prototype for name RTLS.\n");
     fprintf(evH_file," man registers                             - Register I/O commands.\n");
     fprintf(evH_file," man displays                              - Tester displays.\n");
     fprintf(evH_file," man tsint                                 - Set and display current TSINT. \n");
     fprintf(evH_file," man domain                                - Set and display current domain. \n");
     fprintf(evH_file," man mode				  - Set display modes for special features. \n");
    // fprintf(evH_file," man pins                                  - Pin / instance information.\n");
  }
  return FALSE;
}

/* ***************************************************************************** */

boolean evH_return_from_debug()
{
  int ii = 0;

  TR_DEBUG1(HARDWARE_SUPPORT, BIT_1, FALSE, "Enter evH_return_from_debug, token [0] %s", evH_db_com.tokens[0]);
  for (ii = 0; ii < evH_user_comm_size; ii++) {
    TR_DEBUG2(HARDWARE_SUPPORT, BIT_1, FALSE, "ii = %d, global token [ii] %s", ii, evH_user_comms[ii].token);
    if (strncmp(evH_db_com.tokens[0], evH_user_comms[ii].token, evH_user_comms[ii].max_needed) == 0)
      break;

    }
  if (ii >= evH_user_comm_size) {
    evH_display_error(evH_db_com.tokens[0], "Unknown command - use man if needed.");
    return(FALSE);
  }

  TR_DEBUG0(HARDWARE_SUPPORT, BIT_1, FALSE, "invoking func ");

  return(evH_user_comms[ii].func());
}

/* ***************************************************************************** */

boolean evH_breakpoint()
{
   EV_BreakPoint("Hardware Tool Executive");
   return(FALSE);
}

/* ***************************************************************************** */

boolean evH_continue()
{
   evH_globs.exit_state = FALSE;
   return(TRUE);
}

/* ***************************************************************************** */

boolean evH_return()
{
   evH_globs.exit_state = TRUE;
   return(TRUE);
}

/* ***************************************************************************** */

boolean evH_capture()
{
   if (evH_globs.record_state)
     return FALSE;

   if (strlen(evH_db_com.tokens[1]) < 1) {		/* unspecified file name */
     int ii = 0;
     char f_buff[20];
     boolean old_file = TRUE;
     while (old_file) {
       sprintf(f_buff, "evHW%d.rec", ii);
       FILE *d_file = fopen(f_buff, "r");
       if (d_file == NULL)
         old_file = FALSE;
       else fclose(d_file);
       if (ii++ > 100)
         return FALSE;
     }
     evH_globs.r_file = fopen(f_buff, "w");
     if (evH_globs.r_file == NULL) {
       evH_display_error(f_buff, "Unable to open record file");
       return FALSE; 
     }
     fprintf(evH_file, "Commands being stored to %s.\n", EV_NS(f_buff));
   } else {
     evH_globs.r_file = fopen(evH_db_com.tokens[1], "w");
     if (evH_globs.r_file == NULL) {
       evH_display_error(evH_db_com.tokens[1], "Unable to open record file");
       return FALSE; 
     }
     fprintf(evH_file, "Commands being stored to %s.\n", EV_NS(evH_db_com.tokens[1]));
   }
     
   evH_globs.record_state = TRUE;
   return FALSE;
}

/* ***************************************************************************** */

boolean evH_close()
{
  if (evH_globs.record_state) {
    if(evH_globs.r_file) fclose(evH_globs.r_file);
    evH_globs.record_state = FALSE;
  }
  return FALSE;
}

/* ***************************************************************************** */

boolean evH_process_command()
{
  SharedMemory::lock shmLock;
  int comm_step = 1;
  int size = strlen(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF]) - 1;
  init();
 
  TR_DEBUG1(PCBB, BIT_2, FALSE, "buffer size = %d", size);

  if (size < 1)
    return FALSE;

  if (evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF][0] == '.') {
    comm_step = size;
    evH_globs.com_ptr -= comm_step;
  }
  fprintf (evH_file, "Command:    %s\n", EV_NS(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF]));
  evH_db_com.size = evH_parse_command(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF]);
  if (evH_globs.record_state)
    fprintf(evH_globs.r_file, "%s\n", EV_NS(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF]));
  if (evH_not_valid_rtls())
    if (evH_return_from_debug())
      return TRUE;
  evH_globs.com_ptr += comm_step;

  return FALSE;
}

/* ***************************************************************************** */

boolean evH_playback()
{
  if (strlen(evH_db_com.tokens[1]) < 1) {
     int ii = 0;
     char f_buff[20];
     boolean old_file = TRUE;
     while (old_file) {
       sprintf(f_buff, "evHW%d.rec", ii);
       FILE *d_file = fopen(f_buff, "r");
       if (d_file == NULL)
         old_file = FALSE;
       else fclose(d_file);
       if (ii++ > 100)
         return FALSE;
     }
     if (evH_globs.record_state)
       sprintf(f_buff, "evHW%d.rec", ii - 3);
     else
       sprintf(f_buff, "evHW%d.rec", ii - 2);
     evH_globs.r_file = fopen(f_buff, "r");
     if (evH_globs.r_file == NULL) {
       evH_display_error(f_buff, "Unable to open file for playback.");
       return FALSE; 
     }
  } else {
    evH_globs.p_file = fopen(evH_db_com.tokens[1], "r");
    if (evH_globs.p_file == NULL) {
      evH_display_error(evH_db_com.tokens[1], "Unable to open file for playback.");
      return FALSE;
    }
    while (fgets(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF], EVh_MAX_TOKEN_LENGTH, evH_globs.p_file) != NULL)
      if (evH_process_command()) {
        if(evH_globs.p_file) fclose(evH_globs.p_file);
        return TRUE;
      }
    if(evH_globs.p_file) fclose(evH_globs.p_file);
  }
  return FALSE;
}

/* ***************************************************************************** */

void evH_dispatch_command(char *comm, FILE *out_file)
{
  if (comm != NULL) {
      SharedMemory::lock shmLock;
      evH_file = out_file;
      int32 pc_mode = 0;
      pc_mode = EV_CURTP->GetParamCheck();
      EV_CURTP->SetParamCheck(PARAM_FORCE_ON);
      strcpy(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF], comm);
      evH_process_command();
      EV_CURTP->SetParamCheck(pc_mode);
  }
}


/* ***************************************************************************** */

boolean reg_debug()
{
  int32 pc_mode = 0;
  evH_file = get_execfp( IO_HWT );
  {
    SharedMemory::lock shmLock;
    pc_mode = EV_CURTP->GetParamCheck();
    EV_CURTP->SetParamCheck(PARAM_FORCE_ON);
  }
  evH_init_comms();
  while(TRUE) {
    fprintf(evH_file, "evHW> ");
    fgets(evH_globs.com_str[evH_globs.com_ptr%EVh_MAX_BUFF], EVh_MAX_TOKEN_LENGTH, stdin);
    if (tr_sp->reset_flag != EVs_RUN_MODE) return(evH_globs.exit_state);
    if (evH_process_command()) {
      SharedMemory::lock shmLock;
      EV_CURTP->SetParamCheck(pc_mode);
      return(evH_globs.exit_state);
    }
  }
}
