/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1998. All rights reserved.

	envif_children.cxx

	envif - enVision interface to/from the tester processes for
	enVision++.  This program spawns the other enVision processes and
	tools.

	Created: Jim Panopulos  March 19, 1998

	Purpose: This file has the routines used to spawn session processes and
	tools.  

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

   05/03/02 yux New process model: dpro sim now started by EvTC
   03/23/00 jhj LTXun09821: Guaranteed blank.tp is a unique filename.
   02/29/00 jhj LTXun07690: Made derivation of IPC keys consistent.
// 03/18/99  JT Add argument to propagate to led

 ***************************************************************************/


#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
#include <errno.h>
#include <TestProg.hxx>
#include <evxa/ProgramControl.hxx>
#include <Profiler/Region_Timer.hxx>
#include <include/util.h>
#include <include/evxio.hxx>
#include <mtplib/enVaccessLib_Client.hxx>

/********************************************************************
********************************************************************/
extern char *tr_program_name;
extern int led_process_id;
extern EVX_OPERATION_MODE led_op_mode;  // from envif_init.cxx

/********************************************************************
*********************************************************************/
extern void addEnvifChildPid(int pid);

//this function is similar to the above one, but instead of starting the ghost process, it
//send message to evtc main to start the evtc execution thread, which is exactly equivalent
//to the old Ev_exec process
boolean
envif_start_evtc_exec()
{
    Region_Timer rt( "envif_start_evtc_exec", __FILE__, __LINE__, 0 );

    {
        SharedMemory::lock shmLock;
            
        tr_sp->change_keys[EVg_GHOST_ONLINE] = FALSE;
        tr_sp->change_keys[EVg_BUILDID_MATCH] = TRUE;
        
        //fill in the user environment variables for this session (everything)
    }

    //send the message  ## Nopt, don't send it, the evrt will start the threads automatically.
    //EV_MsgToEvTCMain (EXEC_START_PROGRAM_LOAD);

    //start a local server loop, wait for evtc to send the CMD_ENVIF_GET_USER_ENV command,
    //after that is done, continue

    SharedMemory::lock shmLock;
    return tr_sp->change_keys[ EVg_BUILDID_MATCH ];
}


/***************************************************************************
spawnGUITool uses EAL services to spawn tools with an EV_Comm object
******************************************************************************/
//??pid_t EAL_spawn_tool ( EVX_Tool, long int,const char *,const char *,const char * );

// void spawnGUITool(char *toolName, int iconFlag )  //88214 9-23-04 VG
void spawnGUITool( EVX_Tool xtool, int )  //88214 9-23-04 VG
{
  Region_Timer rt( "spawnGUITool", __FILE__, __LINE__, 0 );
  TEXT string[20] = "";
  time_str(string);
  
  EAL_spawn_tool ( xtool, 0, NULL, "", NULL );
}
