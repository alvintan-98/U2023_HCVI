//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// eal_client.cxx 
//
//      This class provides the client side of the RPC for the
//	Envision Access Library. 
//
//      Client Applications (EVXA) must include mtplib/eal_client.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/eal_client.o
//		/vobs/ltx_mtp/mtplib/envision/eal_client.o
//
//	Revision History:
//
//      01-10-11  phu   LTXun18697: clear sts's status before writing a message
//                                  in all functions.
//      00-12-18  stp   Added SampleFrequency set/get functions for a stream. 
//                      Added FileFrequency set/get functions for a stream. 
//                      Added TestId set/get functions for a stream. 
//      00-06-27  yux   Rewrote EAL_reset, don't expect reset result
//      99-12-20  yux   Moved evx_digital_system_reset from evx_system_reset.cxx
//                      to this class
//	99-08-24  alam  Added wait_for_reply() to handle timeouts
//////////////////////////////////////////////////////////////////////

#include <errno.h>
#include "include/cmds.h"
#include "mtplib/eal_client.hxx"
#include "sync_sem.hxx"
#include <cstdlib>
#include "LockFd.h"

//-h-  EAL_CLIENT::EAL_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts)
//
// Constructor
//
EAL_CLIENT::EAL_CLIENT(SOCK_IPC *sock_ipc, int head, STS &)
    {
    sipc = sock_ipc;
    hd = head;
    if (hd == 1)
	dest = DEV_ENVIF_1;
    else
	dest = DEV_ENVIF_2;
    timeout_occurred = FALSE;
    is32Bit = false;
    }

//-h-  EAL_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
//
//     Waits for the correct command and checks for timeouts
//
void EAL_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
   {
   while (1)
	{
	sts.clear();
	msg.read_reply(expected_reply_cmd, sts);
	//command mismatch
	if (sts.code() == STS_BAD_REPLY)
	    {
	    fprintf(stderr, "Warning: Reply command mismatch due to previous timeout, gobbling data: %s\n",sts.msg());
            }
	//timeouts and other errors
	else if ((sts.code() == UNIX_STS) && (strstr(sts.msg(),"timeout")))
	    {
	    timeout_occurred = TRUE;
	    return;
	    }
	else if (!sts.ok())
	    return;
	else
	    {
	    timeout_occurred = FALSE;
	    break;
	    }
	} 

    }


// =================================================================================
// =                                                                               =
// =                            File Menu Operations                               =
// =                                                                               =
// =================================================================================


//-h-  EAL_CLIENT::EAL_save_filename(char *filename, int default_to_backup, STS &sts)
//
// Sends the save command to the RPC server
//
void EAL_CLIENT::EAL_save_filename(char *filename, int default_to_backup, STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu         
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SAVE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the program name
    sts.clear();
    msg.write_lstr(filename,sts);
    if (!sts.ok())
	return;

     //write the back up argument
     sts.clear();
     msg.write(default_to_backup,sts);
     if (!sts.ok())
	 return;
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SAVE, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_save_filename, SAVE unsuccessful\n");

    }



//-h-  EAL_CLIENT::EAL_overlay_filename(char *filename, int autocompile, int auto_bins, STS &sts)
//
// Sends the overlay command to the RPC server
//
void EAL_CLIENT::EAL_overlay_filename(char *filename, int autocompile, int auto_bins, int extref, STS &sts)
    {
    LockFd lock(sipc);
    
    sts.clear();  //LTXun18697 -phu         
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_OVERLAY,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   
    
    //write the program name
    sts.clear();
    msg.write_lstr(filename,sts);
    if (!sts.ok())
	return;
     
    // write autocompile
    sts.clear();
    msg.write( autocompile, sts );
    if( !sts.ok() ) return;

    // write auto_bins
    sts.clear();
    msg.write( auto_bins, sts );
    if( !sts.ok() ) return;

    // write auto_bins
    sts.clear();
    msg.write( extref, sts );
    if( !sts.ok() ) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_OVERLAY, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_overlay_filename, OVERLAY unsuccessful\n");

    }


//-h-  EAL_CLIENT::EAL_release_resources(BOOL prompt_if_modified, STS &sts)
//
// Sends the release resources command to the RPC server
//
void EAL_CLIENT::EAL_release_resources(BOOL prompt_if_modified, STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu         
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_RELEASE_RESOURCES,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the flag
    sts.clear();
    msg.write(prompt_if_modified,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);
       
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_RELEASE_RESOURCES, sts);
     if (!sts.ok())
	 return;

     
     //read the status of the command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_realease_resouces, RELEASE RESOURCES unsuccessful\n");

    }





// =================================================================================
// =                                                                               =
// =                            Command Operations                                 =
// =                                                                               =
// =================================================================================

static bool CheckMasterSync()
{
    static bool once = true;
    static bool val = false;
    if (once == true) {
	once = false;
	if(getenv("LTX_MASTER_SYNC") != NULL)
	    val = true;
    }
    return val;
}
//-h-  EAL_CLIENT::EAL_test(STS &sts)
//
// Sends the test/start command to the RPC server
//
void EAL_CLIENT::EAL_test(STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    // wait till all processes indicate that they are ready for a test start
    if ((CheckMasterSync()) && (master_sync.wait() < 0))
    {   sts.error(UNIX_STS, "EAL_CLIENT::EAL_test: master_sync wait failed\n");
        if (errno != EAGAIN) { return; }
        // if EAGAIN we timed out waiting and reset the sem, so try the start; otherwise quit
        sts.clear(); // error was logged above; now clear it and try the start
    }

    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_TEST,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
    wait_for_reply(CMD_R_ENVIF_TEST, sts);
    if (!sts.ok())
	return;
     
    //read the status of test command
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);

    if (bool_val)
	sts.error(STS_ERROR, "EAL_CLIENT::EAL_test, TEST unsuccessful\n");
    
    }


//-h-  EAL_CLIENT::EAL_retest(STS &sts)
//
// Sends the retest/restart command to the RPC server
//
void EAL_CLIENT::EAL_retest(STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    // wait till all processes indicate that they are ready for a test start
    if ((CheckMasterSync()) && (master_sync.wait() < 0))
    {   sts.error(UNIX_STS, "EAL_CLIENT::EAL_retest: master_sync wait failed\n");
        if (errno != EAGAIN) { return; }
        // if EAGAIN we timed out waiting and reset the sem, so try the start; otherwise quit
        sts.clear(); // error was logged above; now clear it and try the start
    }

    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_RETEST,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_RETEST, sts);
     if (!sts.ok())
	 return;

     
     //read the status of retest command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error(STS_ERROR, "EAL_CLIENT::EAL_retest, RETEST unsuccessful\n");
    
    }


//-h-  EAL_CLIENT::EAL_pause(STS &sts)
//
// Sends the PAUSE command to the RPC server
//
void EAL_CLIENT::EAL_pause(STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_EXEC_PAUSE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_EXEC_PAUSE, sts);
     if (!sts.ok())
	 return;
     
     //read the status of retest command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_pause, PAUSE unsuccessful\n");

    }


//-h-  EAL_CLIENT::EAL_resume(STS &sts)
//
// Sends the RESUME command to the RPC server
//
void EAL_CLIENT::EAL_resume(STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_EXEC_RESUME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_EXEC_RESUME, sts);
     if (!sts.ok())
	 return;
     
     //read the status of retest command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_resume, RESUME unsuccessful\n");

    }


//-h-  EAL_CLIENT::EAL_isTesterPaused(STS &sts)
//
// Sends the IS_EXEC_PAUSED command to the RPC server
// Possible return values: 
//        -1 = error
//         0 = FALSE
//         1 = TRUE
int EAL_CLIENT::EAL_isTesterPaused(STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    

    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_IS_EXEC_PAUSED,hd,DSP_OK,sts);
    if (!sts.ok())
	return -1;

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_IS_EXEC_PAUSED, sts);
    if (!sts.ok())
	return -1;
     
    //read the status of the command
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok())
	return -1;

    msg.close_read(sts);

    if (bool_val)
	return 1;
    else 
	return 0;
    }



//-h-  EAL_CLIENT::EAL_check_reset(BOOL &resetOccured, STS &sts)
//
// checks if a reset occured in enVision
//
void EAL_CLIENT::EAL_check_reset(BOOL &resetOccured, STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_CHECK_RESET,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     msg.read_reply(CMD_R_ENVIF_CHECK_RESET, sts);
     if (!sts.ok())
	 return;

     
     //read the status of reset command
     sts.clear();
     msg.read(resetOccured,sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.close_read(sts);

     }


//-h- void EAL_CLIENT::EAL_set_break ( EVX_Filter, STS &sts );
//
// Sends the set break command to the RPC server
//
void EAL_CLIENT::EAL_set_break ( EVX_Filter value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_BREAK,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the incoming value
    sts.clear();
    msg.write(value,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_BREAK, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_set_break() unsuccessful\n");
}



//-h- void EAL_CLIENT::EAL_set_trace ( EVX_Filter, STS &sts );
//
// Sends the set trace command to the RPC server
//
void EAL_CLIENT::EAL_set_trace ( EVX_Filter value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TRACE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the incoming value
    sts.clear();
    msg.write(value,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_TRACE, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_set_trace() unsuccessful\n");
}



//-h- void EAL_CLIENT::EAL_set_datalog ( EVX_Filter, STS &sts );
//
// Sends the set datalog command to the RPC server
//
void EAL_CLIENT::EAL_set_datalog ( EVX_Filter value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_DATALOG,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the incoming value
    sts.clear();
    msg.write(value,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_DATALOG, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_set_datalog() unsuccessful\n");
}


//-h- void EAL_CLIENT::EAL_set_override ( EVX_Filter, STS &sts );
//
// Sends the set override command to the RPC server
// and then notifies the TC of the override.
//
void EAL_CLIENT::EAL_set_override ( EVX_Filter value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command to the TC.  Asynchronous
    // Only the Filter value of EVX_FilterOn results in EVX_OVERRIDE_FAILS_ON

    if (value == EVX_FilterOn)
        msg.write_cmd(sipc, DEV_TC, EVX_OVERRIDE_FAILS_ON, hd, STS_OK, sts);
    else
        msg.write_cmd(sipc, DEV_TC, EVX_OVERRIDE_FAILS_OFF, hd, STS_OK, sts);

    if (!sts.ok())
        return;

    msg.close_write(sts);
    if (!sts.ok())
        return;
 
    // Now send the message to the RPC Server
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_OVERRIDE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the incoming value
    sts.clear();
    msg.write(value,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_OVERRIDE, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_set_override() unsuccessful\n");
}


//-h- void EAL_CLIENT::EAL_get_break ( EVX_Filter, STS &sts );
//
// Sends the get break command to the RPC server
//
void EAL_CLIENT::EAL_get_break(EVX_Filter &filter, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_BREAK,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_BREAK, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&filter,sizeof(filter),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

}



//-h- void EAL_CLIENT::EAL_get_trace ( EVX_Filter, STS &sts );
//
// Sends the get trace command to the RPC server
//
void EAL_CLIENT::EAL_get_trace(EVX_Filter &filter, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TRACE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_TRACE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&filter,sizeof(filter),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

}



//-h- void EAL_CLIENT::EAL_get_datalog ( EVX_Filter, STS &sts );
//
// Sends the get datalog command to the RPC server
//
void EAL_CLIENT::EAL_get_datalog(EVX_Filter &filter, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DATALOG,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_DATALOG, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&filter,sizeof(filter),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

}



//-h- void EAL_CLIENT::EAL_get_override ( EVX_Filter, STS &sts );
//
// Sends the get override command to the RPC server
//
void EAL_CLIENT::EAL_get_override(EVX_Filter &filter, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_OVERRIDE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_OVERRIDE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&filter,sizeof(filter),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

}

void EAL_CLIENT::EAL_getBreakpointList( EVX_BREAKPOINT_LIST &list, STS& sts )
{
    LockFd lock(sipc);

    msg.write_msg( sipc, dest, CMD_ENVIF_GET_BREAKPOINT_LIST, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    msg.close_write( sts );
    sts.clear();

    wait_for_reply( CMD_R_ENVIF_GET_BREAKPOINT_LIST, sts );
    if( !sts.ok() ) return;

    int num = 0;
    sts.clear();
    msg.read( num, sts );
    if( !sts.ok() ) return;

    EVX_BREAKPOINT brk;

    // Read in the structure
    while( num-- > 0 ) {
        char *name = NULL;

        sts.clear();
        msg.read_lstr( (TEXT*&) name, sts );
        if( !sts.ok() ) return;
        brk.name = name;

        sts.clear();
        msg.read( brk.selected, sts );
        if( !sts.ok() ) return;

        list.push_back( brk );

        delete [] name;
    }

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_getBreakpointStatus( const char *name, BOOL &selected, STS& sts ) {
    LockFd lock(sipc);

    msg.write_msg( sipc, dest, CMD_ENVIF_GET_BREAKPOINT_STATUS, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_lstr( (char *) name, sts );
    if (!sts.ok()) return;

    msg.close_write( sts );
    sts.clear();

    wait_for_reply( CMD_R_ENVIF_GET_BREAKPOINT_STATUS, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.read_data( &selected, sizeof(selected), sts); // 125788  
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setBreakpointStatus( const char *name, BOOL selected, STS& sts ) {
    LockFd lock(sipc);

    msg.write_msg( sipc, dest, CMD_ENVIF_SET_BREAKPOINT_STATUS, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_lstr( (char *) name, sts );
    if (!sts.ok()) return;

    sts.clear();
    msg.write( selected, sts );
    if( !sts.ok() ) return;

    msg.close_write( sts );
    sts.clear();

    wait_for_reply( CMD_R_ENVIF_SET_BREAKPOINT_STATUS, sts );
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_getBreakpointState(std::string &state, STS &sts)
{
    LockFd lock(sipc);

    msg.write_msg(sipc, dest, CMD_ENVIF_GET_BREAKPOINT_STATE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);
    sts.clear();

    wait_for_reply(CMD_R_ENVIF_GET_BREAKPOINT_STATE, sts);
    if (!sts.ok()) return;

    char *str = NULL;
    sts.clear();
    msg.read_lstr((TEXT*&)str, sts);
    if (!sts.ok()) return;
    state = str;
    delete [] str;

    msg.close_read( sts );
}

// =================================================================================
// =                                                                               =
// =                            Edit Menu Operations                               =
// =                                                                               =
// =================================================================================

// Expressions - These replace the Lot information, Comments, and Performace APIs
void EAL_CLIENT::EAL_set_expression( boolean &status, const char *expr_name, const char *expr_value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_EXPRESSION,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

//     fprintf(stderr, "In EAL_CLIENT::EAL_set_expression().\n" );
//     fprintf(stderr, "The expression to set is: %s\n", expr_name );
//     fprintf(stderr, "The expression value is: %s\n", expr_value );

    sts.clear();
    msg.write_lstr((char *)expr_name,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write_lstr((char *)expr_value,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_EXPRESSION, sts);
    if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&status,sizeof(status),sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
    if( !status ) sts.error( STS_ERROR, "EAL_CLIENT::EAL_set_expression, set unsuccessful\n" );
}

void EAL_CLIENT::EAL_get_expression( boolean &status, const char *expr_name, ev_ExprDisplayMode display_mode, char *&expr_value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EXPRESSION,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

//     fprintf(stderr, "In EAL_CLIENT::EAL_get_expression().\n" );
//     fprintf(stderr, "The expression to get is: %s\n", expr_name );

    sts.clear();
    msg.write_lstr((char *)expr_name,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(display_mode,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EXPRESSION, sts);
    if (!sts.ok())
        return;

     sts.clear();
     msg.read_lstr((TEXT *&)expr_value,sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&status,sizeof(status),sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
}

// Edit Menu: Comments
void EAL_CLIENT::EAL_set_comments ( EVX_COMMENT_TYPE comment, const char *comment_string, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_COMMENTS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_set_comments().  The value of comment is: %d\n",comment);
    sts.clear();
    msg.write(comment,sts);
    if (!sts.ok())
	return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_comments().  The value of comment_string is: %s\n",comment_string);
    sts.clear();
    msg.write_lstr((char *)comment_string,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_COMMENTS, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);

}

void EAL_CLIENT::EAL_get_comments ( char *&comment_string, EVX_COMMENT_TYPE comment, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_COMMENTS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_get_comments().  The value of comment is: %d\n",comment);
    sts.clear();
    msg.write(comment,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_COMMENTS, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)comment_string,sts);
     if (!sts.ok())
        return;

    //read the status of load command
//     BOOL bool_val;
//     sts.clear();
//     msg.read(bool_val,sts);
//     if (!sts.ok())
//        return;
    msg.close_read(sts);

//     if (bool_val)
//         sts.error (STS_ERROR, "EAL_CLIENT::EAL_get_comments() unsuccessful\n");
}

// Edit Menu: Counters
void EAL_CLIENT::EAL_get_number_counters( int &number_counters, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUMBER_COUNTERS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUMBER_COUNTERS, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&number_counters,sizeof(number_counters),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_counter_value ( int &counter_value, int counter_number, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_COUNTER_VALUE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_get_counter_value().\n");
    sts.clear();
    msg.write(counter_number,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_COUNTER_VALUE, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_data(&counter_value,sizeof(counter_value),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_counter_value ( int counter_number, int counter_value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_COUNTER_VALUE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_counter_value().\n");
    sts.clear();
    msg.write(counter_number,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(counter_value,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_COUNTER_VALUE, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_reset_all_counters( STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_RESET_COUNTERS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_RESET_COUNTERS, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

// Edit Menu: Lot Information
void EAL_CLIENT::EAL_get_lot_information ( char *&the_lot_info, EVX_LOTINFO_TYPE get_lot_info, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_LOT_INFO,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_lot_information().  The Lot Type is: %d\n",get_lot_info);
    sts.clear();
    msg.write(get_lot_info,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_LOT_INFO, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)the_lot_info,sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_lot_information ( EVX_LOTINFO_TYPE set_lot_info, const char *the_lot_info, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_LOT_INFO,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_set_lot_information().  The value of set_lot_info is: %d\n",set_lot_info);
    sts.clear();
    msg.write(set_lot_info,sts);
    if (!sts.ok())
	return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_lot_information().  The value of the_lot_info is: %s\n",the_lot_info);
    sts.clear();
    msg.write_lstr((char *)the_lot_info,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_LOT_INFO, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_reset_all_lot_information( STS & )
{
  //Not implemented at this time...
}

void EAL_CLIENT::EAL_SetLotRetest(bool is_retest_lot, const std::vector<int> &retest_hwbins, STS &sts)
{
    LockFd lock(sipc);

  //write the command
  sts.clear();  
  msg.write_msg(sipc,dest,CMD_ENVIF_SET_LOT_RETEST,hd,DSP_OK,sts);
  if (!sts.ok())
    return;

  // send array type
  int arr_type = 0;
  sts.clear();
  msg.write(arr_type,sts);
  if (!sts.ok())
      return;

  // send is_retest_lot flag
  sts.clear();
  msg.write(is_retest_lot ? TRUE : FALSE,sts);
  if (!sts.ok())
      return;

  // send number of bins
  int num_bins = retest_hwbins.size();
  sts.clear();
  msg.write(num_bins,sts);
  if (!sts.ok())
      return;

  // send the bins
  for (int ii=0; ii<num_bins; ii++) {
      sts.clear();
      msg.write(retest_hwbins[ii],sts);
      if (!sts.ok())
	  return;
  }

  msg.close_write(sts);

  //now read the reply for the socket connection
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_LOT_RETEST, sts);
  if (!sts.ok())
    return;

  //read a value to sync
  int result = 0;     
  sts.clear();
  msg.read(result,sts);
  if (!sts.ok())
      return;

  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetLotRetest(bool &is_retest_lot, std::vector<int> &retest_hwbins, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_LOT_RETEST,hd,DSP_OK,sts);
    if(!sts.ok())
	return;

    // send array type
    int arr_type = 0;
    sts.clear();
    msg.write(arr_type,sts);
    if (!sts.ok())
        return;

    //close write
    msg.close_write(sts);
  
    //get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_LOT_RETEST,sts);
    if(!sts.ok())
	return;
  
    // clear the vector
    if (retest_hwbins.size() > 0) {
	retest_hwbins.erase(retest_hwbins.begin(), retest_hwbins.end());
    }

    // Get the retest enable
    sts.clear();
    bool is_retest = false;
    msg.read(is_retest,sts);
    if (!sts.ok())
	return;
    is_retest_lot = is_retest;
  
    // Get the number of bins to stuff
    sts.clear();
    int num_bins = 0;
    msg.read(num_bins,sts);
    if (!sts.ok())
	return;

    // stuff the bins
    int binNum = 0;
    for(int ii=0; ii<num_bins; ii++) {
	sts.clear();
        msg.read_data(&binNum, sizeof(binNum), sts);
	if(!sts.ok())
	    return;
	retest_hwbins.push_back(binNum);
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_SetLotRetest(bool is_retest_lot, const std::vector<std::string> &retest_binnames, STS &sts)
{
    LockFd lock(sipc);

  //write the command
  sts.clear();  
  msg.write_msg(sipc,dest,CMD_ENVIF_SET_LOT_RETEST,hd,DSP_OK,sts);
  if (!sts.ok())
    return;

  // send array tye
  int arr_type = 1;
  sts.clear();
  msg.write(arr_type,sts);
  if (!sts.ok())
      return;

  // send is_retest_lot flag
  sts.clear();
  msg.write(is_retest_lot ? TRUE : FALSE,sts);
  if (!sts.ok())
      return;

  // send number of bins
  int num_bins = retest_binnames.size();
  sts.clear();
  msg.write(num_bins,sts);
  if (!sts.ok())
      return;

  // send the bins
  for (int ii=0; ii<num_bins; ii++) {
      sts.clear();
      msg.write_lstr((TEXT *)retest_binnames[ii].c_str(),sts);
      if (!sts.ok())
	  return;
  }

  msg.close_write(sts);

  //now read the reply for the socket connection
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_LOT_RETEST, sts);
  if (!sts.ok())
    return;

  //read a value to sync
  int result = 0;     
  sts.clear();
  msg.read(result,sts);
  if (!sts.ok())
      return;

  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetLotRetest(bool &is_retest_lot, std::vector<std::string> &retest_binnames, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_LOT_RETEST,hd,DSP_OK,sts);
    if(!sts.ok())
	return;

    // send array type
    int arr_type = 1;
    sts.clear();
    msg.write(arr_type,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);
  
    //get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_LOT_RETEST,sts);
    if(!sts.ok())
	return;
  
    // clear the vector
    if (retest_binnames.size() > 0) {
	retest_binnames.erase(retest_binnames.begin(), retest_binnames.end());
    }

    // Get the retest enable
    sts.clear();
    bool is_retest = false;
    msg.read(is_retest,sts);
    if (!sts.ok())
	return;
    is_retest_lot = is_retest;
  
    // Get the number of bins to stuff
    sts.clear();
    int num_bins = 0;
    msg.read(num_bins,sts);
    if (!sts.ok())
	return;
  
    // stuff the bins
    char *name = NULL; 
    for(int ii=0; ii<num_bins; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	retest_binnames.push_back(name);
	delete []name;
	if(!sts.ok()) {
	    fprintf(stderr, "Error in CMD_R_ENVIF_GET_LOT_RETEST reading bins[%d]: %s\n", ii,sts.msg());
	    return;
	}
    }

    sts.clear();
    msg.close_read(sts);
}

// Edit Menu: Performance
void EAL_CLIENT::EAL_set_performance_state ( EVX_PERFORMANCE_STATE performance_type, int state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PERF_STATE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_set_performance_state().\n");
    //fprintf(stderr, "The Performance Type is: %d.  The state to set is: %d.\n", performance_type, state);
    sts.clear();
    msg.write(performance_type,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(state,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PERF_STATE, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_performance_state ( int &performance_state, EVX_PERFORMANCE_STATE performance_type, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PERF_STATE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_performance_state().  The Performance Type is: %d\n",performance_type);
    sts.clear();
    msg.write(performance_type,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PERF_STATE, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_data(&performance_state,sizeof(performance_state),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_performance_string ( char *&performance_string, EVX_PERFORMANCE_TYPE which_type, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PERF_STRING,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_performance_string().  The Performance Type is: %d\n",which_type);
    sts.clear();
    msg.write(which_type,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PERF_STRING, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)performance_string,sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_update_performance( STS & )
{
  //Not implemented at this time...
}

void EAL_CLIENT::EAL_profiler_start( int do_tpa, int do_tc, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_PROFILER_START,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_profiler_start().\n");
    sts.clear();
    msg.write(do_tpa,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(do_tc,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_PROFILER_START, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_profiler_stop( STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_PROFILER_STOP,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_PROFILER_STOP, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_profiler_transfer ( char *profile_name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_PROFILER_TRANSFER,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the program name
    sts.clear();
    msg.write_lstr(profile_name,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_PROFILER_TRANSFER, sts);
     if (!sts.ok())
	 return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_profiler_reset( STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_PROFILER_RESET,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_PROFILER_RESET, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_TPA_state( int &tpa_state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_TPA_STATE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_TPA_STATE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&tpa_state,sizeof(tpa_state),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_TC_state( int &tc_state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_TC_STATE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_TC_STATE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&tc_state,sizeof(tc_state),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_mode( EVX_PROFILER_MODE &profiler_mode, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_MODE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&profiler_mode,sizeof(profiler_mode),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_name( char *&profiler_name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_NAME, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_lstr((TEXT *&)profiler_name,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_path( char *&profiler_path, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_PATH,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_PATH, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_lstr(profiler_path,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_TPA_TC( int tpa, int tc, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TPA_TC,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(tpa,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(tc,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_TPA_TC, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_name( const char *profiler_name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr((char *)profiler_name,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_NAME, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_path( const char *profiler_path, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_PATH,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr((char *)profiler_path,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_PATH, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_mode( EVX_PROFILER_MODE profiler_mode, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(profiler_mode,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_PROFILER_MODE, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_level( boolean the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_LEVEL,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_LEVEL, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_makecsv( boolean the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_MAKECSV,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_MAKECSV, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_wfc( boolean the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_WFC,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_WFC, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_html( boolean the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_HTML,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_HTML, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_presentation( unsigned int the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_PRESENTATION,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write((LWORD)the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_PRESENTATION, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_level( boolean& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_LEVEL,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_LEVEL, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_makecsv( boolean& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_MAKECSV,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_MAKECSV, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_wfc( boolean& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_WFC,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_WFC, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_html( boolean& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_HTML,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_HTML, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_presentation( unsigned int& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_PRESENTATION,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_PRESENTATION, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_enable_stats( bool& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_ENABLE_STATS,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_ENABLE_STATS, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_enable_stats( bool the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_ENABLE_STATS,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write( the_value ? TRUE : FALSE ,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_ENABLE_STATS, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_profiler_sample_size( int &the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_PROFILER_SAMPLE_SIZE,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_PROFILER_SAMPLE_SIZE, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read(the_value,sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_profiler_sample_size( int the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_PROFILER_SAMPLE_SIZE,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write( the_value,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_PROFILER_SAMPLE_SIZE, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_ShowAllExecTime( bool the_value, STS &sts )
{
    LockFd lock(sipc);

    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SHOW_ALL_EXEC_TIME,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write( the_value ? TRUE : FALSE ,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SHOW_ALL_EXEC_TIME, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_ShowAllExecTime( bool& the_value, STS &sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_SHOW_ALL_EXEC_TIME,hd,DSP_OK,sts);
    if (!sts.ok()) return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_SHOW_ALL_EXEC_TIME, sts);
     if (!sts.ok()) return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_value,sizeof(the_value),sts);
     if (!sts.ok()) return;
     msg.close_read(sts);
}

// BSB 150549 11-20-2013 TransientDetect support
void EAL_CLIENT::EAL_set_TransientDetect( const char* ParamName, bool the_value, STS& sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TRANSIENT_DETECT,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    // write the ParamName
    sts.clear();
    msg.write_lstr( (char *) ParamName, sts );
    if (!sts.ok()) return;

    //write the incoming value
    sts.clear();
    msg.write( the_value ? TRUE : FALSE ,sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_TRANSIENT_DETECT, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

// BSB 150549 11-20-2013 TransientDetect support
void EAL_CLIENT::EAL_get_TransientDetect( const char* ParamName, bool& the_value, STS& sts )
{
    LockFd lock(sipc);

    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TRANSIENT_DETECT,hd,DSP_OK,sts);
    if (!sts.ok()) return;

    // write the ParamName
    sts.clear();
    msg.write_lstr( (char *) ParamName, sts );
    if (!sts.ok()) return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_TRANSIENT_DETECT, sts);
    if (!sts.ok()) return;

    //read the result, using read_data()
    sts.clear();
    msg.read_data(&the_value,sizeof(the_value),sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_ENVDebugOption( int the_nums, const char* the_option[],
                                     bool the_syntax, envDbgData& the_data, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_ENVDEBUG_OPTION, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write( the_syntax ? TRUE : FALSE, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write( the_nums, sts );
   if( !sts.ok() ) return;

   for( int ii = 0; ii < the_nums; ii++ )
   {
      sts.clear();
      msg.write_lstr(( char* )the_option[ii], sts );
      if( !sts.ok() ) return;
   }

   msg.close_write( sts );
   sts.clear();
   
   wait_for_reply( CMD_R_ENVIF_ENVDEBUG_OPTION, sts );
   if( !sts.ok() ) return;

   the_data.destroy();

   sts.clear();
   msg.read_lstr(( TEXT*& )the_data.my_report, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.read_lstr(( TEXT*& )the_data.my_error, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.read_lstr(( TEXT*& )the_data.my_unknownArgs, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.read_lstr(( TEXT*& )the_data.my_help, sts );
   if( !sts.ok() ) return;

   msg.close_read( sts );
}

// =================================================================================
// =                                                                               =
// =                            Setup Menu Operations                              =
// =                                                                               =
// =================================================================================

// Setup Menu: AdapterBoard Selectction
//             Active Bin Map
//             Active Flow Selection
//             Trigger Selection
//             Active Wafer Selection

void EAL_CLIENT::EAL_get_num_active_objects ( int &num_active_obj, EVX_ACTIVEOBJECT_TYPE which_active_object, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_ACTIVE_OBJ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_get_num_active_objects().  The Active Object Type is: %d\n",which_active_object);
    sts.clear();
    msg.write(which_active_object,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_ACTIVE_OBJ, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_data(&num_active_obj,sizeof(num_active_obj),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_return_active_objects ( char *&active_obj_name, EVX_ACTIVEOBJECT_TYPE active_object_type, int which_active_object, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_RETURN_ACTIVE_OBJ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_return_active_objects().\n");
    //fprintf(stderr, "The Active Object Type is: %d.  The object is: %d.\n", active_object_type, which_active_object);
    sts.clear();
    msg.write(active_object_type,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(which_active_object,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_RETURN_ACTIVE_OBJ, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)active_obj_name,sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_active_object ( char *&active_obj_name, EVX_ACTIVEOBJECT_TYPE active_object_type, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ACTIVE_OBJ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
//     fprintf(stderr, "In EAL_CLIENT::EAL_get_active_objects().\n");
//     fprintf(stderr, "The Active Object Type is: %d.\n", active_object_type);
    sts.clear();
    msg.write(active_object_type,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_ACTIVE_OBJ, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)active_obj_name,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_active_object ( EVX_ACTIVEOBJECT_TYPE active_object_type, const char *active_obj_name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_ACTIVE_OBJ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    //fprintf(stderr, "In EAL_CLIENT::EAL_set_active_object().  The EVX_ACTIVEOBJECT_TYPE is: %d\n",active_object_type);
    sts.clear();
    msg.write(active_object_type,sts);
    if (!sts.ok())
	return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_active_object().  The name of the object to set is: %s\n",active_obj_name);
    sts.clear();
    msg.write_lstr((char *)active_obj_name,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_ACTIVE_OBJ, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

// Setup Menu: Datalog Setup
void EAL_CLIENT::EAL_set_sample_freq ( const char *sample_value_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SAMPLE_FREQ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_sample_freq().  The sample frequency to set is: %s\n",sample_value_to_set );
    sts.clear();
    msg.write_lstr((char *)sample_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SAMPLE_FREQ, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_sample_freq ( char *&get_sample_freq, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_SAMPLE_FREQ,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_SAMPLE_FREQ, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)get_sample_freq,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_sample_freq_for_dlog ( int DlogIndex, char *&get_sample_freq, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_SAMPLE_FREQ_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
      return;

    // write the dlog index
    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SAMPLE_FREQ_DLOG, sts);
    if (!sts.ok())
         return;

     //read the result

     sts.clear();
     msg.read_lstr((TEXT *&)get_sample_freq,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_sample_freq_for_dlog ( int DlogIndex, const char *sample_value_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SAMPLE_FREQ_DLOG, hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_sample_freq().  The sample frequency to set is: %s\n",sample_value_to_set );

    sts.clear();
    msg.write_lstr((char *)sample_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SAMPLE_FREQ_DLOG, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_testid_for_dlog(int DlogIndex, const char *testid_value_to_set, STS &sts )

{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TESTID_DLOG, hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_testid_dlog().  The testid to set is: %s\n",testid_value_to_set );

    sts.clear();
    msg.write_lstr((char *)testid_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_TESTID_DLOG, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_testid_for_dlog ( int DlogIndex, int displayMode, char *&get_testid, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TESTID_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
      return;

    // write the dlog index
    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    // write the displayMode
    sts.clear();
    msg.write(displayMode,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_TESTID_DLOG, sts);
    if (!sts.ok())
         return;

     //read the result

     sts.clear();
     msg.read_lstr((TEXT *&)get_testid,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_file_freq_for_dlog(int DlogIndex, const char *ff_value_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_FILEFREQ_DLOG, hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_file_freq_for_dlog().  The file freqto set is: %s\n",ff_value_to_set );

    sts.clear();
    msg.write_lstr((char *)ff_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_FILEFREQ_DLOG, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_file_freq_for_dlog ( int DlogIndex, int displayMode, char *&get_ff, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_FILEFREQ_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
      return;

    // write the dlog index
    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    // write displayMode
    sts.clear();
    msg.write(displayMode,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_FILEFREQ_DLOG, sts);
    if (!sts.ok())
         return;

     //read the result

     sts.clear();
     msg.read_lstr((TEXT *&)get_ff,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_file_dest_for_dlog(int DlogIndex, const char *f_dest_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_FILEDEST_DLOG, hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write_lstr((char *)f_dest_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_FILEDEST_DLOG, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_file_dest_for_dlog(int DlogIndex, int displayMode, char *& f_dest, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_FILEDEST_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
      return;

    // write the dlog index
    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    // write the display Mode
    sts.clear();
    msg.write(displayMode,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_FILEDEST_DLOG, sts);
    if (!sts.ok())
         return;

     //read the result

     sts.clear();
     msg.read_lstr((TEXT *&)f_dest,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_type_for_dlog(int DlogIndex, const char *type, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();

    // first write the command
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_TYPE_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(DlogIndex, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write_lstr((char *)type, sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    // now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_TYPE_DLOG, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_type_for_dlog(int DlogIndex, char *&type, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();

    msg.write_msg(sipc, dest, CMD_ENVIF_GET_TYPE_DLOG, hd, DSP_OK, sts);
    if (!sts.ok())
        return;

    // write the dlog index
    sts.clear();
    msg.write(DlogIndex,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_TYPE_DLOG, sts);
    if (!sts.ok())
        return;

     // read the result
     sts.clear();
     msg.read_lstr((TEXT *&)type, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

// ---------

void EAL_CLIENT::EAL_set_function_failcount ( const char *failcount_value_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_FUNC_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_func_failcount().  The functional failcount to set is: %s\n", failcount_value_to_set);
    sts.clear();
    msg.write_lstr((char *)failcount_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_FUNC_FAILCOUNT, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_function_failcount ( char *&get_failcount_value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_FUNC_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_FUNC_FAILCOUNT, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)get_failcount_value,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_scan_failcount ( const char *failcount_value_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SCAN_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr((char *)failcount_value_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SCAN_FAILCOUNT, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_scan_failcount ( char *&get_failcount_value, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_SCAN_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_SCAN_FAILCOUNT, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)get_failcount_value,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_before_failcount ( const char *before_fail_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_BEFORE_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_before_failcount().  The before failcount to set is: %s\n",before_fail_to_set );
    sts.clear();
    msg.write_lstr((char *)before_fail_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_BEFORE_FAILCOUNT, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_before_failcount ( char *&get_before_fail, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_BEFORE_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_BEFORE_FAILCOUNT, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)get_before_fail,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_after_failcount ( const char *after_fail_to_set, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_AFTER_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_after_failcount().  The after failcount to set is: %s\n",after_fail_to_set );
    sts.clear();
    msg.write_lstr((char *)after_fail_to_set,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_AFTER_FAILCOUNT, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_after_failcount ( char *&get_after_fail, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_AFTER_FAILCOUNT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_AFTER_FAILCOUNT, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)get_after_fail,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_default_datalog ( int on_off, int imm_buffer, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_DEFAULT_DATALOG,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_default_datalog().\n");
    sts.clear();
    msg.write(on_off,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(imm_buffer,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_DEFAULT_DATALOG, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_default_datalog ( int &datalog_state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DEFAULT_DATALOG,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_DEFAULT_DATALOG, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&datalog_state,sizeof(datalog_state),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_default_datalog_before( int &datalog_state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DFLT_DLOG_BEFORE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_DFLT_DLOG_BEFORE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&datalog_state,sizeof(datalog_state),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_datalog_string ( int dlog_row, int dlog_col, const char *dlog_string, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_DATALOG_STRING,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_datalog_string().\n");
    sts.clear();
    msg.write(dlog_row,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(dlog_col,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write_lstr((char *)dlog_string,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_DATALOG_STRING, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_datalog_string ( char *&dlog_string, int dlog_row, int dlog_col, int displayMode, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DATALOG_STRING,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_datalog_string().\n");
    sts.clear();
    msg.write(dlog_row,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(dlog_col,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(displayMode,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_DATALOG_STRING, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)dlog_string,sts);
    if (!sts.ok())
       return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_num_datalogs( int &num_datalogs, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_DATALOGS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_DATALOGS, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&num_datalogs,sizeof(num_datalogs),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_num_dlog_format ( int &dlog_format, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_DLOG_FORMAT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_DLOG_FORMAT, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&dlog_format,sizeof(dlog_format),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_dlog_format ( char *&the_dlog, int num_dlogs, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DLOG_FORMAT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_dlog_format().\n");
    sts.clear();
    msg.write(num_dlogs,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_DLOG_FORMAT, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)the_dlog,sts);
    if (!sts.ok())
       return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_num_dlog_attributes ( int &num_attributes, int column, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_DLOG_ATTRIBUTES,hd,DSP_OK,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(column,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_NUM_DLOG_ATTRIBUTES, sts);
    if (!sts.ok())
        return;


    //read the result, using read_data()
    sts.clear();
    msg.read_data(&num_attributes,sizeof(int),sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_dlog_attribute_string ( char *&attr_string, int column, int attribute, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_DLOG_ATTRIBUTE_STRING,hd,DSP_OK,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(column,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(attribute,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_DLOG_ATTRIBUTE_STRING, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)attr_string,sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_dlog_attribute ( int column, int attribute, bool value, STS &sts )
{
    LockFd lock(sipc);

    boolean Value = (value) ? TRUE : FALSE;
    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_DLOG_ATTRIBUTE,hd,DSP_OK,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(column,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(attribute,sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(Value,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_DLOG_ATTRIBUTE, sts);
    if (!sts.ok())
        return;
    
    msg.close_read(sts);
}

// Setup Menu: External Interface Setup
void EAL_CLIENT::EAL_delete_EIM ( char *current_externalInterface_babe, char *delete_this_externalInterface_babe, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_EIM,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the program name
    sts.clear();
    msg.write_lstr(current_externalInterface_babe,sts);
    if (!sts.ok())
	return;
    
    
    //write the copy mode 
    sts.clear();
    msg.write_lstr(delete_this_externalInterface_babe,sts);
    if (!sts.ok())
	return;
    
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_DELETE_EIM, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_delete_EIM(), DELETE unsuccessful\n");


}

void EAL_CLIENT::EAL_get_num_EIM_methods( int &num_methods, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_EIM_METHODS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_EIM_METHODS, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&num_methods,sizeof(num_methods),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_EIM_method( char *&the_method, int number, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EIM_METHOD,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_EIM_method().\n");
    sts.clear();
    msg.write(number,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EIM_METHOD, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)the_method,sts);
    if (!sts.ok())
       return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_num_EIM_objects( int &num_objects, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_EIM_OBJECTS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_EIM_OBJECTS, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&num_objects,sizeof(num_objects),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_EIM_object( char *&the_object, int number, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EIM_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_EIM_object().\n");
    sts.clear();
    msg.write(number,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EIM_OBJECT, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)the_object,sts);
    if (!sts.ok())
       return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_num_current_EIM_methods( int &num_selected, char *current_EIM_object_name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_CUR_EIM_METHODS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(current_EIM_object_name,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_NUM_CUR_EIM_METHODS, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&num_selected,sizeof(num_selected),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_EIM_selected( char *&the_selected, char *current_EIM_object_name, int number, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EIM_SELECTED,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(current_EIM_object_name,sts);
    if (!sts.ok())
	return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_get_EIM_selected().\n");
    sts.clear();
    msg.write(number,sts);
    if (!sts.ok())
	return;
    
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
      return;

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EIM_SELECTED, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.read_lstr((TEXT *&)the_selected,sts);
    if (!sts.ok())
       return;

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_insert_EIM ( char *current_externalInterface_babe, char *insert_this_externalInterface_babe, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_INSERT_EIM,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the program name
    sts.clear();
    msg.write_lstr(current_externalInterface_babe,sts);
    if (!sts.ok())
	return;
    
    
    //write the copy mode 
    sts.clear();
    msg.write_lstr(insert_this_externalInterface_babe,sts);
    if (!sts.ok())
	return;
    
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_INSERT_EIM, sts);
     if (!sts.ok())
	 return;

     
     //read the status of load command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_insert_EIM(), INSERT unsuccessful\n");
}

void EAL_CLIENT::EAL_set_EIM_current_object ( const char *current_EIM_object_name, STS &sts )
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //first write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_SET_CUR_EIM_OBJECT,hd,DSP_OK,sts);
  if(!sts.ok())
    return;
  
  //write the EIM object name
  sts.clear();
  msg.write_lstr((char *)current_EIM_object_name, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_CUR_EIM_OBJECT, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_get_EIM_current_object(char *&the_object, STS &sts)  
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_GET_CUR_EIM_OBJECT,hd,DSP_OK,sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_CUR_EIM_OBJECT, sts);
  if(!sts.ok())
    return;

  //get reply data
  sts.clear();
  msg.read_lstr((TEXT *&)the_object,sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_get_EIM_current_methods(char ** method_names, int number, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_GET_CUR_EIM_METHODS,hd,DSP_OK,sts);
  if(!sts.ok())
    return;

  //write data
  msg.write(number, sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_CUR_EIM_METHODS,sts);
  if(!sts.ok())
     return;
  
  for(int ii=0; ii<number; ii++) {
    sts.clear();
    msg.read_lstr((TEXT *&)method_names[ii], sts);
    if(!sts.ok())
      fprintf(stderr, "Error in CMD_R_ENVIF_GET_CUR_EIM_METHODS reading method_names[%d]: %s\n", ii,sts.msg());
  }

  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_delete_EIM_object(char *current_EIM_object_name, STS &sts)
{
    LockFd lock(sipc);

  //write the command
  sts.clear();  //LTXun18697 -phu      
  msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_EIM_OBJECT,hd,DSP_OK,sts);
  if (!sts.ok())
    return;

  sts.clear();
  msg.write_lstr(current_EIM_object_name,sts);
  if (!sts.ok())
    return;

  msg.close_write(sts);

  //now read the reply for the socket connection
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_DELETE_EIM_OBJECT, sts);
  if (!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}



void EAL_CLIENT::EAL_examine_EIM ( const char *, STS & )//Not implemented...
{

}

void EAL_CLIENT::EAL_load_EIM( STS & )//Not implemented...
{

}

void EAL_CLIENT::EAL_save_EIM( STS & )//Not implemented...
{

}
// Setup Menu: Summary
void EAL_CLIENT::EAL_get_summary( boolean &state, EVX_SUMMARY_TYPE summary_type, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
//     fprintf(stderr, "In EAL_CLIENT::EAL_get_summary().\n");
//     fprintf(stderr, "The Summary Type is: %d.\n", summary_type);
    sts.clear();
    msg.write(summary_type,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_SUMMARY, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_data(&state,sizeof(state),sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_summary( EVX_SUMMARY_TYPE summary_type, boolean state, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
//     fprintf(stderr, "In EAL_CLIENT::EAL_set_summary().\n");
//     fprintf(stderr, "The Summary Type is: %d.\n", summary_type);
//     fprintf(stderr, "The State is: %d.\n", state);

    sts.clear();
    msg.write(summary_type,sts);
    if (!sts.ok())
	return;

     sts.clear();
     msg.write(state,sts);
     if (!sts.ok())
        return;

     msg.close_write(sts);

     //fprintf(stderr, "Before Reply\n");
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_SUMMARY, sts);
     if (!sts.ok())
         return;

    msg.close_read(sts);
    //fprintf(stderr, "After Reply\n");
}

void EAL_CLIENT::EAL_set_summary_type( EVX_SUMMARY_QA_PROD summary_type, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_SUMMARY_QA, hd, DSP_OK, sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(summary_type,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();

    wait_for_reply(CMD_R_ENVIF_SET_SUMMARY_QA, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_output_partial_summary(STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_OUTPUT_PARTIAL_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_OUTPUT_PARTIAL_SUMMARY, sts);
    if (!sts.ok())
        return;

   msg.close_read(sts);
}

void EAL_CLIENT::EAL_output_final_summary(STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_OUTPUT_FINAL_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_OUTPUT_FINAL_SUMMARY, sts);
    if (!sts.ok())
        return;

   msg.close_read(sts);
}

void EAL_CLIENT::EAL_clear_partial_summary(STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_CLEAR_PARTIAL_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_CLEAR_PARTIAL_SUMMARY, sts);
    if (!sts.ok())
        return;

   msg.close_read(sts);
}

void EAL_CLIENT::EAL_clear_final_summary(STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_CLEAR_FINAL_SUMMARY,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_CLEAR_FINAL_SUMMARY, sts);
    if (!sts.ok())
        return;

   msg.close_read(sts);
}

void EAL_CLIENT::EAL_setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type, STS& sts )
{
    LockFd lock(sipc);

   sts.clear();
   msg.write_msg( sipc, dest, CMD_ENVIF_SET_LOT_TYPE_SUMMARY, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write( the_type, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );
   sts.clear();
   wait_for_reply( CMD_R_ENVIF_SET_LOT_TYPE_SUMMARY, sts );
   if( !sts.ok() ) return;
   msg.close_read( sts );
}

void EAL_CLIENT::EAL_getLotTypeSummary( EVX_LOT_TYPE_SUMMARY& the_type, STS& sts )
{
    LockFd lock(sipc);

   sts.clear();
   msg.write_msg( sipc, dest, CMD_ENVIF_GET_LOT_TYPE_SUMMARY, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_write( sts );
   sts.clear();
   wait_for_reply( CMD_R_ENVIF_GET_LOT_TYPE_SUMMARY, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.read_data( &the_type, sizeof( the_type ), sts );
   if( !sts.ok() ) return;
   msg.close_read(sts);
}

// Setup Menu: TestID
void EAL_CLIENT::EAL_get_testID(char *&the_testID, EVX_TESTID_TYPE testID_type, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TESTID,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    sts.clear();
    msg.write(testID_type,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_TESTID, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)the_testID,sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_testID(EVX_TESTID_TYPE testID_type, const char *the_testID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TESTID,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    sts.clear();
    msg.write(testID_type,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write_lstr((char *)the_testID,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_TESTID, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}


void EAL_CLIENT::EAL_get_testID_int(int &the_int_testID, EVX_TESTID_INT_TYPE testID_int_type, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TESTID_INT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    sts.clear();
    msg.write(testID_int_type,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_TESTID_INT, sts);
     if (!sts.ok())
         return;

     //read the result
     sts.clear();
     msg.read_data(&the_int_testID,sizeof(the_int_testID),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_testID_int(EVX_TESTID_INT_TYPE testID_int_type, int the_int_testID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TESTID_INT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //write the incoming value
    sts.clear();
    msg.write(testID_int_type,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(the_int_testID,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_TESTID_INT, sts);
     if (!sts.ok())
         return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_format_next_major_ID_default(char *buffer, int buffer_len, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_FORMAT_NEXT_MAJORID_DEFAULT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(buffer,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write(buffer_len,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_FORMAT_NEXT_MAJORID_DEFAULT, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_major_ID_type(EVX_TESTID_DATATYPE &majorID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_MAJORID_TYPE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_MAJORID_TYPE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&majorID,sizeof(majorID),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}
void EAL_CLIENT::EAL_get_minor_ID_type(EVX_TESTID_DATATYPE &minorID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_MINORID_TYPE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_MINORID_TYPE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&minorID,sizeof(minorID),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_testID_mode(EVX_TESTID_INTEGERMODE &the_mode, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_TESTID_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_TESTID_MODE, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&the_mode,sizeof(the_mode),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_testID_mode(EVX_TESTID_INTEGERMODE the_mode, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_TESTID_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the incoming value
    sts.clear();
    msg.write(the_mode,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_TESTID_MODE, sts);
     if (!sts.ok())
	 return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_insert_OpVar(const char *name, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //first write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_INSERT_OPVAR,hd,DSP_OK,sts);
  if(!sts.ok())
    return;
  
  //write the EIM object name
  sts.clear();
  msg.write_lstr((char *)name, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_INSERT_OPVAR, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_insert_OpVar_int(int rowID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_INSERT_OPVAR_INT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_default_datalog().\n");
    sts.clear();
    msg.write(rowID,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_INSERT_OPVAR_INT, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}


void EAL_CLIENT::EAL_delete_OpVar(const char *name, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //first write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_OPVAR,hd,DSP_OK,sts);
  if(!sts.ok())
    return;
  
  //write the EIM object name
  sts.clear();
  msg.write_lstr((char *)name, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_DELETE_OPVAR, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_delete_OpVar_int(int rowID, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_OPVAR_INT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //fprintf(stderr, "In EAL_CLIENT::EAL_set_default_datalog().\n");
    sts.clear();
    msg.write(rowID,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_DELETE_OPVAR_INT, sts);
     if (!sts.ok())
         return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_num_OpVar( int &num_opvars, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_NUM_OPVAR,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_NUM_OPVAR, sts);
     if (!sts.ok())
       return;


     //read the result, using read_data()
     sts.clear();
     msg.read_data(&num_opvars,sizeof(num_opvars),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_OpVar_Name(OpVarStruct *&ov_struct, const char *name, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_OPVAR_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr((char *)name,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_OPVAR_NAME, sts);
     if (!sts.ok())
       return;

     //read the result, using read_data()
    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr(( TEXT *&)ov_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.read_data(&ov_struct->direction,sizeof(ov_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&ov_struct->mode,sizeof(ov_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&ov_struct->internal,sizeof(ov_struct->internal),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_OpVar_Row(OpVarStruct *&ov_struct, int rowID, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_OPVAR_ROW,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(rowID,sts);
    if (!sts.ok())
	return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_OPVAR_ROW, sts);
     if (!sts.ok())
       return;

     //read the result, using read_data()
    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.read_lstr((TEXT *&)ov_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.read_data(&ov_struct->direction,sizeof(ov_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&ov_struct->mode,sizeof(ov_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&ov_struct->internal,sizeof(ov_struct->internal),sts);
     if (!sts.ok())
        return;

     msg.close_read(sts);
}


void EAL_CLIENT::EAL_set_OpVar_Name(const char *name, OpVarStruct *ov_struct, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_OPVAR_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write_lstr((char *)name,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write_lstr(ov_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.write(&ov_struct->direction,sizeof(ov_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.write(&ov_struct->mode,sizeof(ov_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.write(&ov_struct->internal,sizeof(ov_struct->internal),sts);
     if (!sts.ok())
        return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_OPVAR_NAME, sts);
     if (!sts.ok())
       return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_OpVar_Row(int rowID, OpVarStruct *ov_struct, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_OPVAR_ROW,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(rowID,sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.write_lstr(ov_struct->name,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_expression,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_value,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_multivalue,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->value_multirange,sts);
    if(!sts.ok())
      return;

    sts.clear();
    msg.write_lstr(ov_struct->comment,sts);
    if(!sts.ok())
      return;

     sts.clear();
     msg.write(&ov_struct->direction,sizeof(ov_struct->direction),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.write(&ov_struct->mode,sizeof(ov_struct->mode),sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.write(&ov_struct->internal,sizeof(ov_struct->internal),sts);
     if (!sts.ok())
        return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_SET_OPVAR_ROW, sts);
     if (!sts.ok())
       return;

     msg.close_read(sts);
}

void EAL_CLIENT::EAL_get_OpVar_list(OpVarStruct *&ov_list, int &length, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_OPVAR_LIST,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(CMD_R_ENVIF_GET_OPVAR_LIST, sts);
     if (!sts.ok())
       return;

    sts.clear();
    msg.read_data(&length, sizeof(length), sts);
    if(!sts.ok())
      return;

    // length is the number of opvars.  Allocate buffer to hold opvars
    ov_list = new OpVarStruct[length];
    
     for(int index = 0; index < length; index++)
     {
        sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].name),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].value_expression),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].value_value),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].value_multivalue),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].value_multirange),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_lstr((TEXT *&)(ov_list[index].comment),sts);
	if(!sts.ok())
	  return;

	sts.clear();
	msg.read_data(&ov_list[index].direction,sizeof(ov_list[index].direction),sts);
	if (!sts.ok())
	  return;

	sts.clear();
	msg.read_data(&ov_list[index].mode,sizeof(ov_list[index].mode),sts);
	if (!sts.ok())
	  return;

	sts.clear();
	msg.read_data(&ov_list[index].internal,sizeof(ov_list[index].internal),sts);
	if (!sts.ok())
	  return;
     }
     msg.close_read(sts);
}

void EAL_CLIENT::EAL_set_OpVar_list( OpVarStruct *ov_list, int length, STS &sts  )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_OPVAR_LIST,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.write(length,sts);
    if (!sts.ok())
	return;

    for(int index = 0; index < length; index++)
    {
      sts.clear();
      msg.write_lstr(ov_list[index].name,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write_lstr(ov_list[index].value_expression,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write_lstr(ov_list[index].value_value,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write_lstr(ov_list[index].value_multivalue,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write_lstr(ov_list[index].value_multirange,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write_lstr(ov_list[index].comment,sts);
      if(!sts.ok())
	return;

      sts.clear();
      msg.write(&ov_list[index].direction,sizeof(ov_list[index].direction),sts);
      if (!sts.ok())
        return;

      sts.clear();
      msg.write(&ov_list[index].mode,sizeof(ov_list[index].mode),sts);
      if (!sts.ok())
        return;

      sts.clear();
      msg.write(&ov_list[index].internal,sizeof(ov_list[index].internal),sts);
      if (!sts.ok())
        return;
    }
    msg.close_write(sts);


   //now read the reply for the socket connection
   sts.clear();
   wait_for_reply(CMD_R_ENVIF_SET_OPVAR_LIST, sts);
   if (!sts.ok())
     return;

   msg.close_read(sts);
}

void EAL_CLIENT::EAL_KillEngineerModeTools ( STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_KILL_ENG_MODE_TOOLS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

     msg.close_write(sts);

     sts.clear();
     wait_for_reply(CMD_R_ENVIF_KILL_ENG_MODE_TOOLS, sts);
     if (!sts.ok())
         return;

     //read the status of the command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "EAL_CLIENT::EAL_kill_eng_mode_tool, unsuccessful\n");
}

// =================================================================================
// =                                                                               =
// =                            Tool Menu Operations                               =
// =                                                                               =
// =================================================================================

//-h- void EAL_CLIENT::EAL_spawn_tool ( EVX_Tool, signed int, char *toolname = NULL, char *display_name = NULL, char *object_name = NULL);
//
// Sends the spawn tool command to the RPC server
//
void EAL_CLIENT::EAL_spawn_tool ( EVX_Tool tool, long windowID, const char *toolname, const char *display_name, const char *object_name, STS& sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_SPAWN_TOOL,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the incoming TOOL value
    sts.clear();
    msg.write(tool,sts);
    if (!sts.ok())
	return;

    //write the incoming window ID
    sts.clear();
    if (is32Bit)
        msg.write((uint32_t)windowID,sts);
    else
        msg.write(windowID,sts);
    if (!sts.ok())
	return;

    //write the incoming tool name
    sts.clear();
    msg.write_lstr(const_cast<TEXT*>(toolname),sts);
    if (!sts.ok())
	return;

    //write the incoming display name
    sts.clear();
    msg.write_lstr(const_cast<TEXT*>(display_name),sts);
    if (!sts.ok())
	return;

    //write the incoming object name
    sts.clear();
    msg.write_lstr(const_cast<TEXT*>(object_name),sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SPAWN_TOOL, sts);
    if (!sts.ok())
	return;

     
    //read the status of load command
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);

    if (bool_val)
	sts.error (STS_ERROR, "EAL_CLIENT::EAL_spawn_tool() unsuccessful\n");
}



// =================================================================================
// =                                                                               =
// =                           Site Information for EIMs                           =
// =                                                                               =
// =================================================================================


void EAL_CLIENT::EAL_StartOfWafer(const char * wafer_id, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write the command
  msg.write_msg(sipc, dest, CMD_ENVIF_START_OF_WAFER, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write the wafer id
  sts.clear();
  msg.write_lstr((char *)wafer_id, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_START_OF_WAFER, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_EndOfWafer(STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_END_OF_WAFER, hd, DSP_OK, sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_END_OF_WAFER, sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_StartOfLot(const char * lot_id, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write the command
  msg.write_msg(sipc, dest, CMD_ENVIF_START_OF_LOT, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write the lot id
  sts.clear();
  msg.write_lstr((char *)(lot_id ? lot_id : ""), sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_START_OF_LOT, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_EndOfLot(boolean do_final_summary, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_END_OF_LOT, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write data
  sts.clear();
  msg.write(do_final_summary, sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_END_OF_LOT, sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_SetSelectedSites(int array_size, int *site_array, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();     
  if (site_array == NULL) {
      sts.error (STS_ERROR, "site_array is NULL.");
      return;
  }

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_SET_SELECTED_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //send array_size
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //send site array
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_SELECTED_SITES, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);

}



void EAL_CLIENT::EAL_SetLoadedSites(int array_size, int *site_array, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();     
  if (site_array == NULL) {
      sts.error (STS_ERROR, "site_array is NULL.");
      return;
  }

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_SET_LOADED_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //send array_size
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //send site array
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_LOADED_SITES, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}



void EAL_CLIENT::EAL_GetNumberOfSelectedSites(int &numSites, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_NUM_SELECT_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_NUM_SELECT_SITES, sts);
  if(!sts.ok())
    return;

  //get number of sites
  sts.clear();
  msg.read(numSites, sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_GetNumberOfLoadedSites(int &numSites, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_NUM_LOAD_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_NUM_LOAD_SITES, sts);
  if(!sts.ok())
    return;

  //get number of sites
  sts.clear();
  msg.read(numSites, sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_GetSelectedSites(int array_size, int site_array[], STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write commsnd
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_SELECTED_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write site array
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
     return;

  //read reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_SELECTED_SITES, sts);
  if(!sts.ok())
    return;

  //read back site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}
  


void EAL_CLIENT::EAL_GetLoadedSites(int array_size, int site_array[], STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write commsnd
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_LOADED_SITES, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write site array
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
     return;

  //read reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_LOADED_SITES, sts);
  if(!sts.ok())
    return;

  //read back site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetNumberOfLoadedSitesModule(int &numSites, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_NUM_LOAD_SITES_MODULE, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_NUM_LOAD_SITES_MODULE, sts);
  if(!sts.ok())
    return;

  //get number of sites
  sts.clear();
  msg.read(numSites, sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}



void EAL_CLIENT::EAL_GetLoadedSitesModule(int array_size, int site_array[], STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write commsnd
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_LOADED_SITES_MODULE, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write site array
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
     return;

  //read reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_LOADED_SITES_MODULE, sts);
  if(!sts.ok())
    return;

  //read back site_array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;
  
  //close read
  sts.clear();
  msg.close_read(sts);
}
  

void EAL_CLIENT::EAL_SetWaferCoords(int array_size, int site_array[], int x_coord_array[], int y_coord_array[], STS &sts)
{
    LockFd lock(sipc);

  sts.clear();     
  if (site_array == NULL) {
      sts.error (STS_ERROR, "site_array is NULL.");
      return;
  }

  sts.clear();     
  if (x_coord_array == NULL) {
      sts.error (STS_ERROR, "x_coord_array_array is NULL.");
      return;
  }

  sts.clear();     
  if (y_coord_array == NULL) {
      sts.error (STS_ERROR, "y_coord_array_array is NULL.");
      return;
  }

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_SET_WAFER_COORDS, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write array_size
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //write site_array
  sts.clear();
  msg.write_data((int *)site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //write x_coord_array
  sts.clear();
  msg.write_data((int *)x_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //write y_coord_array
  sts.clear();
  msg.write_data((int *)y_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_WAFER_COORDS, sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}


void EAL_CLIENT::EAL_GetWaferCoords(int array_size, int site_array[], int x_coord_array[], int y_coord_array[], STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write command
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_WAFER_COORDS, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write array_size
  sts.clear();
  msg.write(array_size, sts);
  if(!sts.ok())
    return;

  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
     return;

  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_WAFER_COORDS, sts);
  if(!sts.ok())
    return;

  //get site array
  sts.clear();
  msg.read_data(site_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;


  //get x_coord_array
  sts.clear();
  msg.read_data(x_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //get y_coord_array
  sts.clear();
  msg.read_data(y_coord_array, array_size*sizeof(int), sts);
  if(!sts.ok())
    return;

  //close read
  sts.clear();
  msg.close_read(sts);
}



// =================================================================================
// =                                                                               =
// =                             Tester Operations                                 =
// =                                                                               =
// =================================================================================

void EAL_CLIENT::EAL_recalibrate_tester( STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc,dest,CMD_ENVIF_RECALIBRATE_TESTER,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_RECALIBRATE_TESTER, sts);
    if (!sts.ok())
        return;

   msg.close_read(sts);
}

// -h- EAL_CLIENT::EAL_reset_digital_system((int test_head, unsigned int flags)
//
// Reset the vx250 sigital system using the flags
//
void EAL_CLIENT::EAL_reset_digital_system(unsigned int flags, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    msg.write_msg(sipc, dest, MTP_RESET_SYSTEM_HARDWARE, hd, STS_OK, sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write_data(&flags, sizeof(flags), sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
        return;

    wait_for_reply(MTP_R_RESET_SYSTEM_HARDWARE, sts);
    if (!sts.ok())
        return;

    msg.close_read(sts);    
}


void EAL_CLIENT::EAL_addClient( char*       the_client,
                                EV_IO_TYPE  the_io_type,
                                STS&        sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_ADD_CLIENT, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write_lstr( the_client, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write(( int )the_io_type, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_ADD_CLIENT, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_read( sts );
}

void EAL_CLIENT::EAL_delClient( char*       the_client,
                                EV_IO_TYPE  the_io_type,
                                STS&        sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_DEL_CLIENT, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write_lstr( the_client, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write(( int )the_io_type, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_DEL_CLIENT, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_read( sts );
}


void EAL_CLIENT::EAL_SetFaultCheck(boolean state, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_SET_FAULT_CHECK, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write(state, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_FAULT_CHECK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    return;
}


void EAL_CLIENT::EAL_GetFaultCheck(boolean &state, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_FAULT_CHECK, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_FAULT_CHECK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.read(state, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    return;
}
  
//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_prepend_LTXPATH( char* the_path, STS&  sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_PREPEND_LTXPATH, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.write_lstr( the_path, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_PREPEND_LTXPATH, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_read( sts );
} // EAL_CLIENT::EAL_prepend_LTXPATH */


//-------------------------------------------------------------------------------
void EAL_CLIENT::EAL_execute_test_flow(evo_flow_entry_point entry_point, STS& sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_EXECUTE_TEST_FLOW, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  sts.clear();
  wait_for_reply(CMD_R_ENVIF_EXECUTE_TEST_FLOW, sts);
  if(!sts.ok())
    return;

  //close socket
  msg.close_read(sts);

}

//-------------------------------------------------------------------------------
void EAL_CLIENT::EAL_execute_flow(evo_flow_entry_point entry_point, STS& sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_EXECUTE_FLOW, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  sts.clear();
  wait_for_reply(CMD_R_ENVIF_EXECUTE_FLOW, sts);
  if(!sts.ok())
    return;

  //close socket
  msg.close_read(sts);

}

//-------------------------------------------------------------------------------
// The EAL_execute_flow function that executes the MINIDIAG is not doing the system
// reset. To solve the problem, added new function similar to EAL_execute_flow_with_reset 
// function with system_reset.

void EAL_CLIENT::EAL_execute_flow_with_reset(evo_flow_entry_point entry_point, STS& sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_EXECUTE_FLOW_WITH_RESET, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.write_data(&entry_point, sizeof(entry_point), sts);
  if(!sts.ok())
    return;

  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  sts.clear();
  wait_for_reply(CMD_R_ENVIF_EXECUTE_FLOW_WITH_RESET, sts);
  if(!sts.ok())
    return;

  //close socket
  msg.close_read(sts);

}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_SetForcePatternReload( boolean the_new_value,
                                            boolean the_flow_level_scope,
                                            STS&    sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_SET_FORCE_PATTERN_RELOAD, hd, DSP_OK,
                  sts );
   if( !sts.ok() ) return;

   // writing the new_value
   sts.clear();
   msg.write( the_new_value, sts );
   if( !sts.ok() ) return;

   // writing the_flow_level_scope
   sts.clear();
   msg.write( the_flow_level_scope, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_SET_FORCE_PATTERN_RELOAD, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_read( sts );
}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_GetForcePatternReload( EVP_OverrideMode& the_result,
                                            boolean           the_flow_level_scope,
                                            STS&              sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_GET_FORCE_PATTERN_RELOAD, hd, DSP_OK,
                  sts );
   if( !sts.ok() ) return;

   // writing the_flow_level_scope
   sts.clear();
   msg.write( the_flow_level_scope, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_GET_FORCE_PATTERN_RELOAD, sts );
   if( !sts.ok() ) return;

   //read the result, using read_data()
   sts.clear();
   msg.read_data( &the_result, sizeof( the_result ), sts );
   if( !sts.ok() ) return;

   msg.close_read( sts );
}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_SetSkipPatternLoad( boolean the_new_value,
                                         STS&    sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_SET_SKIP_PATTERN_LOAD, hd, DSP_OK,
                  sts );
   if( !sts.ok() ) return;

   // writing the new_value
   sts.clear();
   msg.write( the_new_value, sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_SET_SKIP_PATTERN_LOAD, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_read( sts );
}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_GetSkipPatternLoad( boolean& the_result,
                                         STS&     sts )
{
    LockFd lock(sipc);

   sts.clear();  //LTXun18697 -phu    
   msg.write_msg( sipc, dest, CMD_ENVIF_GET_SKIP_PATTERN_LOAD, hd, DSP_OK,
                  sts );
   if( !sts.ok() ) return;

   msg.close_write( sts );

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_GET_SKIP_PATTERN_LOAD, sts );
   if( !sts.ok() ) return;

   //read the result, using read_data()
   sts.clear();
   msg.read_data( &the_result, sizeof( the_result ), sts );
   if( !sts.ok() ) return;

   msg.close_read( sts );
}


//-h-  EAL_CLIENT::EAL_check_program_changed(BOOL &changeOccured, STS &sts)
//
// checks if the test program was changed in enVision
//
void EAL_CLIENT::EAL_check_program_changed(BOOL &changeOccured, STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_CHECK_PROGRAM_CHANGE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     msg.read_reply(CMD_R_ENVIF_CHECK_PROGRAM_CHANGE, sts);
     if (!sts.ok())
	 return;

     
     //read the status of reset command
     sts.clear();
     msg.read(changeOccured,sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.close_read(sts);

     }


// -h- EAL_CLIENT::EAL_objman_abort(int obj_action, STS &sts)
//
// Aborts objectManager save of a program.
//
void EAL_CLIENT::EAL_objman_abort(int obj_action, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_OBJMAN_ABORT, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  //write the action
  sts.clear();
  msg.write(obj_action, sts);
  if(!sts.ok())
    return;

  //close the write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  //read the reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_OBJMAN_ABORT, sts);
  if(!sts.ok())
    return;

  //read the result
  BOOL bool_val = FALSE;
  sts.clear();
  msg.read(bool_val, sts);
  if(!sts.ok())
    return;

  //close the read
  sts.clear();
  msg.close_read(sts);
  if(!sts.ok())
    return;

  if(bool_val)
    sts.error(STS_ERROR, "EAL_CLIENT::EAL_objman_abort, Abort unsuccessful\n");
}  
                                     

void EAL_CLIENT:: EAL_get_bin_name(char *&bin_name, int soft_bin_num, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  msg.write_msg(sipc, dest, CMD_ENVIF_GET_BIN_NAME, hd, DSP_OK, sts);
  if(!sts.ok())
    return;

  // write the bin number
  sts.clear();
  msg.write_data(&soft_bin_num, sizeof(soft_bin_num), sts);
  if(!sts.ok())
    return;

  // close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;

  // wait for reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_BIN_NAME, sts);
  if(!sts.ok())
    return;

  // get data
  sts.clear();
  msg.read_lstr((TEXT *&)bin_name, sts);
  if(!sts.ok())
    return;

  // close read
  sts.clear();
  msg.close_read(sts);
}



//-h-  EAL_CLIENT::EAL_get_max_bin_objects(int &bin_objects, STS &sts)
//
// gets the maximum number of bin objects
//
void EAL_CLIENT:: EAL_get_max_bin_objects(int &bin_objects, STS &sts)
    {
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //write the command
    msg.write_cmd(sipc,dest,CMD_ENVIF_GET_MAX_BIN_OBJECTS,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     msg.read_reply(CMD_R_ENVIF_GET_MAX_BIN_OBJECTS, sts);
     if (!sts.ok())
	 return;

     
     //read the maximum number of bin objects
     sts.clear();
     msg.read(bin_objects,sts);
     if (!sts.ok())
        return;

     sts.clear();
     msg.close_read(sts);

     }


//-h- EAL_get_num_loaded_patterns(int &num_loaded_pats, STS &sts)
//
//To get the number of loaded patterns

void EAL_CLIENT:: EAL_get_num_loaded_patterns(int &num_loaded_pats , STS &sts)
{
    LockFd lock(sipc);

  sts.clear(); 
  
  //write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_LOADED_PATTERNS,hd,DSP_OK,sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
  
   //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_NUM_LOADED_PATTERNS,sts);
  if(!sts.ok())
     return;
  
  //read the number of loaded patterns
  sts.clear();
  msg.read(num_loaded_pats,sts);
  if (!sts.ok())
    return;

  sts.clear();
  msg.close_read(sts);
}


//-h- EAL_get_loaded_patterns(char **loaded_pats, STS &sts)
//
//To get the loaded patterns

void EAL_CLIENT:: EAL_get_loaded_patterns(int num_loaded_pats ,char **loaded_pats , STS &sts)
{
    LockFd lock(sipc);

  sts.clear(); 
  
  //write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_GET_LOADED_PATTERNS,hd,DSP_OK,sts);
  if(!sts.ok())
    return;
  
  //write data
  msg.write(num_loaded_pats, sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
   //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_LOADED_PATTERNS,sts);
  if(!sts.ok())
     return;
  
  for(int ii=0; ii< num_loaded_pats; ii++) {
    sts.clear();
    msg.read_lstr((TEXT *&)loaded_pats[ii], sts);
    if(!sts.ok())
      return;
   }
   
  sts.clear();
  msg.close_read(sts);
}


//-h- EAL_get_bin_info(int array_size,char **bin_name, int *bin_count,int *hwbin,  STS &sts)
//
//To get the bin information

void EAL_CLIENT:: EAL_get_bin_info(int array_size,char **bin_name, int *bin_count,int *hwbin, int *swbin, char **bin_type, STS &sts)
{
    LockFd lock(sipc);

  sts.clear();  //LTXun18697 -phu    
  //write the command
  msg.write_msg(sipc,dest,CMD_ENVIF_GET_BIN_INFO,hd,DSP_OK,sts);
  if(!sts.ok())
    return;

  //write data
  msg.write(array_size, sts);
  if(!sts.ok())
    return;
  
  //close write
  sts.clear();
  msg.close_write(sts);
  if(!sts.ok())
    return;
  
  //get reply
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_GET_BIN_INFO,sts);
  if(!sts.ok())
     return;
  
  for(int ii=0; ii< array_size; ii++) {
    sts.clear();
    msg.read_lstr((TEXT *&)bin_name[ii], sts);
    if(!sts.ok())
        {
        fprintf(stderr, "Error in CMD_R_ENVIF_GET_BIN_INFO reading bin_name: %s\n", sts.msg());
        return;
        }
   }
   
  sts.clear();
  msg.read_data(bin_count,array_size*sizeof(int),sts);
  if(!sts.ok())
      {
      fprintf(stderr, "Error in CMD_R_ENVIF_GET_BIN_INFO reading bin_count: %s\n", sts.msg());
      return;
      }
      
  sts.clear();
  msg.read_data(hwbin,array_size*sizeof(int),sts);
  if(!sts.ok())
      {
      fprintf(stderr, "Error in CMD_R_ENVIF_GET_BIN_INFO reading hwbin: %s\n", sts.msg());
      return;
      }
  
  sts.clear();
  msg.read_data(swbin,array_size*sizeof(int),sts);
  if(!sts.ok())
      {
      fprintf(stderr, "Error in CMD_R_ENVIF_GET_BIN_INFO reading swbin: %s\n", sts.msg());
      return;
      }

  for(int i=0; i< array_size; i++) {
    sts.clear();
    msg.read_lstr((TEXT *&)bin_type[i], sts);
    if(!sts.ok())
        {
        fprintf(stderr, "Error in CMD_R_ENVIF_GET_BIN_INFO reading bin_type: %s\n", sts.msg());
        return;
        }
   }

  sts.clear();
  msg.close_read(sts);
}

// -h- void EAL_get_bin_counts(const std::string &bin_name, unsigned int site, 
//                             unsigned int &count, unsigned int &totalCount, 
//                             STS &sts)
bool EAL_CLIENT::EAL_get_bin_counts(const std::string &bin_name, unsigned int site, 
                                    unsigned int &count, unsigned int &totalCount, 
                                    STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_BIN_COUNTS, hd, DSP_OK, sts);
    if(!sts.ok())
	return false;

    // write the bin name
    sts.clear();
    msg.write_lstr((char*)bin_name.c_str(), sts);
    if(!sts.ok())
	return false;

    // write the site
    sts.clear();
    msg.write(site, sts);
    if(!sts.ok())
	return false;

    // close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return false;

    // wait for reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_BIN_COUNTS, sts);
    if(!sts.ok())
	return false;

    // get the counts back
    sts.clear();
    msg.read(count, sts);
    if(!sts.ok())
	return false;

    sts.clear();
    msg.read(totalCount, sts);
    if(!sts.ok())
	return false;

    // get the return value back
    BOOL returnStatus = false;
    sts.clear();
    msg.read(returnStatus, sts);
    if(!sts.ok())
	return false;

    // close read
    sts.clear();
    msg.close_read(sts);

    if (returnStatus)
	return true;
    else
	return false;
}

//-h- EAL_verify_pattern(char *pat_name, STS &sts)
//
//Verify the status of the pattern being passed

void EAL_CLIENT:: EAL_verify_pattern(const char *pat_name, boolean enable_log, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    //write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_VERIFY_PATTERN,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
    //write the incoming pattern name
    sts.clear();
    msg.write_lstr((char*) pat_name,sts);
    if (!sts.ok())
	return;
    
     // writing the enable_log value
   sts.clear();
   msg.write( enable_log, sts );
   if( !sts.ok() ) return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_VERIFY_PATTERN, sts);
    if (!sts.ok())
      return;

     sts.clear();
     msg.close_read(sts);
    
}

//-h- EAL_verify_patterns( STS &sts)
//
//Run VerifyPatterns on all the patterns

void EAL_CLIENT:: EAL_verify_patterns(boolean enable_log , STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    //write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_VERIFY_PATTERNS,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
      // writing the enable_log value
   sts.clear();
   msg.write( enable_log, sts );
   if( !sts.ok() ) return;
   msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_VERIFY_PATTERNS, sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.close_read(sts);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int EAL_CLIENT::EAL_getMainBackgroundResults( STS& sts )
{
    LockFd lock(sipc);

   sts.clear();
   msg.write_msg( sipc, dest, CMD_ENVIF_GET_MAIN_BGC_RESULT, hd, DSP_OK, sts );
   if( !sts.ok() ) return false;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return false;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_GET_MAIN_BGC_RESULT, sts );
   if( !sts.ok() ) return false;

   sts.clear();
   int val = 1;
   msg.read( val, sts );
   if( !sts.ok() ) return false;

   msg.close_read( sts );
   return val;
}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_enableMainBackgroundResults( STS& sts )
{
    LockFd lock(sipc);

   sts.clear();
   msg.write_msg( sipc, dest, CMD_ENVIF_ENABLE_MAIN_BGC_RESULT, hd, DSP_OK, sts );
   if( !sts.ok() ) return;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_ENABLE_MAIN_BGC_RESULT, sts );
   if( !sts.ok() ) return;

   sts.clear();
   int status = 1;
   msg.read( status, sts );
   if( !sts.ok() ) return;

   msg.close_read( sts );
   if( !status )
      sts.error( STS_ERROR, "unable to enable main background results" );
}

//------------------------------------------------------------------------------
void EAL_CLIENT::EAL_disableMainBackgroundResults( STS& sts )
{
    LockFd lock(sipc);

   sts.clear();
   msg.write_msg( sipc, dest, CMD_ENVIF_DISABLE_MAIN_BGC_RESULT, hd, DSP_OK, sts );

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_DISABLE_MAIN_BGC_RESULT, sts );
   if( !sts.ok() ) return;

   sts.clear();
   int status = 1;
   msg.read( status, sts );
   if( !sts.ok() ) return;

   msg.close_read( sts );
   if( !status )
      sts.error( STS_ERROR, "unable to disable main background results" );
}

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_isLogDefined( const char* the_name, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_IS_LOG_DEFINED, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_IS_LOG_DEFINED, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   int found = 0;
   msg.read( found, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return found;
} // EAL_CLIENT::EAL_isLogDefined */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogNumColumns( const char* the_name, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_NUM_COLUMNS, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_NUM_COLUMNS, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   int maxColumns = 0;
   msg.read( maxColumns, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return maxColumns;
} // EAL_CLIENT::EAL_LogNumColumns */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogNumRows( const char* the_name, int the_col, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_NUM_ROWS, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_NUM_ROWS, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   int maxRows = 0;
   msg.read( maxRows, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return maxRows;
} // EAL_CLIENT::EAL_LogNumRows */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogGetIntData( const char* the_name, int  the_col, int the_row,
				   int         the_site, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_DATA_INT, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_DATA_INT, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   int value = 0;
   msg.read( value, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return value;
} // EAL_CLIENT::EAL_LogGetIntData */

//------------------------------------------------------------------------------
double EAL_CLIENT::EAL_LogGetDoubleData( const char* the_name, int the_col,
					 int         the_row,  int the_site,
					 STS&        sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_DATA_DOUBLE, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_DATA_DOUBLE, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   double value = 0.0;
   msg.read_data( &value, sizeof( value ), sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return value;
} // EAL_CLIENT::EAL_LogGetDoubleData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogGetStringData( const char* the_name, int  the_col,
				      int         the_row,  int  the_site,
				      char*&      the_data, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_DATA_CHAR, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_DATA_CHAR, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.read_lstr( the_data, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return 1;
} // EAL_CLIENT::EAL_LogGetStringData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogGetData( const char* the_name,      int  the_col,
				int         the_storage[], int  the_storage_size,
				int         the_site,      STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_STORAGE_INT, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_storage_size, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_STORAGE_INT, sts );
   if( !sts.ok() ) return 0;

   if( the_storage_size > 0 )
   {
      sts.clear();
      msg.read_data( the_storage, the_storage_size * sizeof( int ), sts );
      if( !sts.ok() ) return 0;
   }

   msg.close_read( sts );
   return( the_storage_size > 0 );
} // EAL_Client::EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogGetData( const char* the_name,      int  the_col,
				double      the_storage[], int  the_storage_size,
				int         the_site,      STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_STORAGE_DOUBLE, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_storage_size, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_STORAGE_DOUBLE, sts );
   if( !sts.ok() ) return 0;

   if( the_storage_size > 0 )
   {
      sts.clear();
      msg.read_data( the_storage, the_storage_size * sizeof( double ), sts );
      if( !sts.ok() ) return 0;
   }

   msg.close_read( sts );
   return( the_storage_size > 0 );
} // EAL_CLIENT::EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogGetData( const char* the_name,      int  the_col,
				char*       the_storage[], int  the_storage_size,
				int         the_site,      STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_GET_STORAGE_CHAR, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_storage_size, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_GET_STORAGE_CHAR, sts );
   if( !sts.ok() ) return 0;

   if( the_storage_size > 0 )
      for( int ii = 0; ii < the_storage_size; ii++ )
      {
	 sts.clear();
	 msg.read_lstr( the_storage[ii], sts );
	 if( !sts.ok() ) return 0;
      }

   msg.close_read( sts );
   return( the_storage_size > 0 );
} // EAL_CLIENT::EAL_LogGetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogSetData( const char* the_name, int the_col,  int  the_row,
				int         the_data, int the_site, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_SET_DATA_INT, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_data, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_SET_DATA_INT, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return 1;
} // EAL_CLIENT::EAL_LogSetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogSetData( const char* the_name, int the_col,  int  the_row,
				double      the_data, int the_site, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_SET_DATA_DOUBLE, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_data( &the_data, sizeof( the_data ), sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_SET_DATA_DOUBLE, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return 1;
} // EAL_CLIENT::EAL_LogSetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogSetData( const char* the_name, int the_col,  int  the_row,
				char*       the_data, int the_site, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_SET_DATA_CHAR, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_col, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_row, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write( the_site, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr( the_data, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_SET_DATA_CHAR, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return 1;
} // EAL_CLIENT::EAL_LogSetData */

//------------------------------------------------------------------------------
int EAL_CLIENT::EAL_LogResetData( const char* the_name, STS& sts )
{
    LockFd lock(sipc);

   msg.write_msg( sipc, dest, CMD_ENVIF_LOG_RESET_DATA, hd, DSP_OK, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.write_lstr(( char* )the_name, sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   msg.close_write( sts );
   if( !sts.ok() ) return 0;

   sts.clear();
   wait_for_reply( CMD_R_ENVIF_LOG_RESET_DATA, sts );
   if( !sts.ok() ) return 0;

   msg.close_read( sts );
   return 1;
} // EAL_CLIENT::EAL_LogResetData */


//-h- EAL_verify_patterns( STS &sts)
//
//Run VerifyPatterns on all the patterns

void EAL_CLIENT:: EAL_get_int_data(int data_id, int &result , STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    //write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_INT_DATA,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
      // writing the enable_log value
   sts.clear();
   msg.write( data_id, sts );
   if( !sts.ok() ) return;
   msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_INT_DATA, sts);
    if (!sts.ok())
      return;

    // get the result
    sts.clear();
    msg.read(result, sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.close_read(sts);
    
}


//-h- EAL_convert_to_autobase (EVX_CONVERT_USER_MODE convert_user_mode, STS &sts)
//
//Convert the PatternSequence to use AutoConfigMode

void EAL_CLIENT::EAL_convert_to_autobase (EVX_CONVERT_USER_MODE convert_user_mode, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    //write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_CONVERT_TO_AUTOBASE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
    //write the convert_user_mode
    sts.clear();
    msg.write( convert_user_mode, sts );
    if (!sts.ok())
	return;
    
    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_CONVERT_TO_AUTOBASE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_read(sts);
}


//-h- EAL_program_validate (EVC_ProgramValidation validate, EVC_HeaderType header_type, EVC_AbortMode abort_mode)
//
//Do the ProgramValidation

void EAL_CLIENT::EAL_program_validate (EVC_ProgramValidation validate, EVC_HeaderType header_type, EVC_AbortMode abort_mode, STS& sts)
    {
    LockFd lock(sipc);

    sts.clear();
    //write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_PROGRAM_VALIDATE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
    // writing the validate value
    sts.clear();
    msg.write( validate, sts );
    if( !sts.ok() ) return;

    // writing the header_type value
    sts.clear();
    msg.write( header_type, sts );
    if( !sts.ok() ) return;

    // writing the validate value
    sts.clear();
    msg.write( abort_mode, sts );
    if( !sts.ok() ) return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_PROGRAM_VALIDATE, sts);
    if (!sts.ok())
	return;

    sts.clear();
    msg.close_read(sts);
}


// =================================================================================
// =                                                                               =
// =                           Robot APIs                                          =
// =                                                                               =
// =================================================================================

void EAL_CLIENT::EAL_SetCuriEquipList( const std::vector<std::string> &equipList, STS &sts)
{
    LockFd lock(sipc);

  //write the command
  sts.clear();  
  msg.write_msg(sipc,dest,CMD_ENVIF_SET_CURI_EQUIP_LIST,hd,DSP_OK,sts);
  if (!sts.ok())
    return;

  // send number of robots
  int num_equip = equipList.size();
  sts.clear();
  msg.write(num_equip,sts);
  if (!sts.ok())
      return;

  // send the robots
  for (int ii=0; ii<num_equip; ii++) {
      sts.clear();
      msg.write_lstr((TEXT *)equipList[ii].c_str(),sts);
      if (!sts.ok())
	  return;
  }

  msg.close_write(sts);

  //now read the reply for the socket connection
  sts.clear();
  wait_for_reply(CMD_R_ENVIF_SET_CURI_EQUIP_LIST, sts);
  if (!sts.ok())
    return;

  //read a value to sync
  int result = 0;     
  sts.clear();
  msg.read(result,sts);
  if (!sts.ok())
      return;

  //close read
  sts.clear();
  msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetNumberOfRobots(int &num_robots, STS &sts)
{
    LockFd lock(sipc);

    //first write the command
    sts.clear();   
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_ROBOTS,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_NUM_ROBOTS, sts);
    if (!sts.ok())
	return;


    //read the result, 
    sts.clear();
    msg.read(num_robots, sts);
    if (!sts.ok())
        return;
    
    // close the read
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetRobotNames(std::vector<std::string> &robotList, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ROBOT_NAMES,hd,DSP_OK,sts);
    if(!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;
  
    //get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_ROBOT_NAMES,sts);
    if(!sts.ok())
	return;
  
    // clear the vector
    if (robotList.size() > 0) {
	robotList.erase(robotList.begin(), robotList.end());
    }

    // Get the number of robots to stuff
    sts.clear();
    int num_robots = 0;
    msg.read(num_robots,sts);
    if (!sts.ok())
	return;
  
    // stuff the robots
    char *name = NULL; 
    for(int ii=0; ii<num_robots; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	robotList.push_back(name);
	delete []name;
	if(!sts.ok()) {
	    fprintf(stderr, "Error in CMD_R_ENVIF_GET_ROBOT_NAMES reading names[%d]: %s\n", ii,sts.msg());
	    return;
	}
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetRobotName(int index, std::string &robotName, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ROBOT_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //send the index
    sts.clear();
    msg.write(index,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_ROBOT_NAME, sts);
    if (!sts.ok())
        return;

    // get the robot name
    char *name = NULL;
    sts.clear();
    msg.read_lstr((TEXT *&)name,sts);
    if (!sts.ok())
       return;

    robotName = name;
    delete []name;

    // close the read
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_DeleteCuriEquip(const std::string &equipObjectName, const std::string &equipName, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_CURI_EQUIP,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the robot name
    sts.clear();
    msg.write_lstr((TEXT *)equipName.c_str(),sts);
    if (!sts.ok())
	return;
 

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_DELETE_CURI_EQUIP, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_InsertCuriEquip(const std::string &equipObjectName, const std::string &equipName, STS &sts) 
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_INSERT_CURI_EQUIP,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the robot name
    sts.clear();
    msg.write_lstr((TEXT *)equipName.c_str(),sts);
    if (!sts.ok())
	return;
 

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_INSERT_CURI_EQUIP, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_DeleteRobotOptions(const std::string &equipObjectName, const std::vector<std::string> &optionNames, STS &sts) 
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_ROBOT_OPTIONS,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the number of options
    int num_options = optionNames.size();
    sts.clear();
    msg.write(num_options,sts);
    if (!sts.ok())
	return;

    // send the options
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.write_lstr((TEXT *)optionNames[ii].c_str(),sts);
	if (!sts.ok())
	    return;
    }

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_DELETE_ROBOT_OPTIONS, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_SetRobotOptions(const std::string &equipObjectName, const std::vector<std::string> &optionNames, const std::vector<std::string> &optionValues, STS &sts) 
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_ROBOT_OPTIONS,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    // send the number of options
    int num_options = optionNames.size();
    sts.clear();
    msg.write(num_options,sts);
    if (!sts.ok())
	return;

    // send the options
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.write_lstr((TEXT *)optionNames[ii].c_str(),sts);
	if (!sts.ok())
	    return;
    }

    // send the values
    for (int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.write_lstr((TEXT *)optionValues[ii].c_str(),sts);
	if (!sts.ok())
	    return;
    }

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_ROBOT_OPTIONS, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetRobotEquipFromObject(const std::string &equipObjectName, std::string &robotName, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ROBOT_EQUIP_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //send the constainer name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_ROBOT_EQUIP_OBJECT, sts);
    if (!sts.ok())
        return;

    // get the robot name
    char *name = NULL;
    sts.clear();
    msg.read_lstr((TEXT *&)name,sts);
    if (!sts.ok())
       return;

    robotName = name;
    delete []name;

    // close the read
    msg.close_read(sts);

}

void EAL_CLIENT::EAL_GetRobotOptionsFromObject(const std::string &equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues, STS &sts) 
{
    LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ROBOT_OPTION_OBJECT,hd,DSP_OK,sts);
    if(!sts.ok())
	return;

    //send the constainer name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;
  
    //get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_ROBOT_OPTION_OBJECT,sts);
    if(!sts.ok())
	return;
  
    // clear the optionNames
    if (optionNames.size() > 0) {
	optionNames.erase(optionNames.begin(), optionNames.end());
    }

    // clear the optionValues
    if (optionValues.size() > 0) {
	optionValues.erase(optionValues.begin(), optionValues.end());
    }

    // Get the number of options to stuff
    sts.clear();
    int num_options = 0;
    msg.read(num_options,sts);
    if (!sts.ok())
	return;
  
    // stuff the names
    char *name = NULL; 
    for(int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	optionNames.push_back(name);
	delete []name;
	if(!sts.ok()) {
	    fprintf(stderr, "Error in CMD_ENVIF_GET_ROBOT_OPTION_OBJECT reading names[%d]: %s\n", ii,sts.msg());
	    return;
	}
    }

    // stuff the values
    for(int ii=0; ii<num_options; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	optionValues.push_back(name);
	delete []name;
	if(!sts.ok()) {
	    fprintf(stderr, "Error in CMD_ENVIF_GET_ROBOT_OPTION_OBJECT reading values[%d]: %s\n", ii,sts.msg());
	    return;
	}
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_SetActiveExtInterfaceObject(const std::string &equipObjectName, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_SET_ACT_EXTINTF_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_ACT_EXTINTF_OBJECT, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_GetActiveExtInterfaceObject(std::string &equipObjectName, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_ACT_EXTINTF_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_ACT_EXTINTF_OBJECT, sts);
    if (!sts.ok())
        return;

    // get the container name
    char *name = NULL;
    sts.clear();
    msg.read_lstr((TEXT *&)name,sts);
    if (!sts.ok())
       return;

    equipObjectName = name;
    delete []name;

    // close the read
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_DeleteEquipObject(const std::string &equipObjectName, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_DELETE_EXTINTF_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_DELETE_EXTINTF_OBJECT, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_InsertEquipObject(const std::string &equipObjectName, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();  
    msg.write_msg(sipc,dest,CMD_ENVIF_INSERT_EXTINTF_OBJECT,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    // send the container name
    sts.clear();
    msg.write_lstr((TEXT *)equipObjectName.c_str(),sts);
    if (!sts.ok())
	return;
 
    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_INSERT_EXTINTF_OBJECT, sts);
    if (!sts.ok())
	return;

    //read a value to sync
    int result = 0;
    sts.clear();
    msg.read(result,sts);
    if (!sts.ok())
	return;

    //close read
    sts.clear();
    msg.close_read(sts);
}

void  EAL_CLIENT::EAL_GetNumExtInterfaceObjects(int &num_objects, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_NUM_EXTINTF_OBJECTS,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    sts.clear();
    msg.close_write(sts);
    if (!sts.ok())
	return;

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_NUM_EXTINTF_OBJECTS, sts);
    if (!sts.ok())
        return;

    // get the number of ExtInterfaces
    char *name = NULL;
    sts.clear();
    msg.read(num_objects);
    if (!sts.ok())
       return;

    // close the read
    msg.close_read(sts);

}

void  EAL_CLIENT::EAL_GetExtInterfaceName(int number, std::string &objectName, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear(); 
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EXTINTF_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    //send the index
    sts.clear();
    msg.write(number,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);

    // read the reply from the socket
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EXTINTF_NAME, sts);
    if (!sts.ok())
        return;

    // get the robot name
    char *name = NULL;
    sts.clear();
    msg.read_lstr((TEXT *&)name,sts);
    if (!sts.ok())
       return;

    objectName = name;
    delete []name;

    // close the read
    msg.close_read(sts);
}

void  EAL_CLIENT::EAL_GetExtInterfaceNames(std::vector<std::string> &objectList, STS &sts)
{
    LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,CMD_ENVIF_GET_EXTINTF_NAMES,hd,DSP_OK,sts);
    if(!sts.ok())
	return;

    //close write
    sts.clear();
    msg.close_write(sts);
    if(!sts.ok())
	return;
  
    //get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_EXTINTF_NAMES,sts);
    if(!sts.ok())
	return;
  
    // clear the vector
    if (objectList.size() > 0) {
	objectList.erase(objectList.begin(), objectList.end());
    }

    // Get the number of robots to stuff
    sts.clear();
    int num_objects = 0;
    msg.read(num_objects,sts);
    if (!sts.ok())
	return;
  
    // stuff the robots
    char *name = NULL; 
    for(int ii=0; ii<num_objects; ii++) {
	sts.clear();
	msg.read_lstr((TEXT *&)name, sts);
	objectList.push_back(name);
	delete []name;
	if(!sts.ok()) {
	    fprintf(stderr, "Error in CMD_R_ENVIF_GET_EXTINTF_NAMES reading names[%d]: %s\n", ii,sts.msg());
	    return;
	}
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setWaferInformation(EVX_WAFER_UNIT unit, double wafer_size, double die_height, double die_width, double flat, unsigned int num_die, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_WAFER_INFORMATION, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(unit, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &wafer_size, sizeof(wafer_size), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &die_height, sizeof(die_height), sts );
    if( !sts.ok() ) return ;

    sts.clear();
    msg.write_data( &die_width, sizeof(die_width), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &flat, sizeof(flat), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data(&num_die, sizeof(num_die), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_WAFER_INFORMATION, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setSubstrateInformation(const std::string substrate_type, EVX_SUBSTRATE_UNIT unit, double wafer_size, double die_height, double die_width, unsigned num_x_die, unsigned num_y_die, double flat, unsigned num_die, EVX_SUBSTRATE_ORIGIN origin, STS &sts)
{
    LockFd lock(sipc);
    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_SUBSTRATE_INFORMATION, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_lstr((TEXT *)substrate_type.c_str(),sts);
    if (!sts.ok())
        return;

    sts.clear();
    msg.write(unit, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &wafer_size, sizeof(wafer_size), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &die_height, sizeof(die_height), sts );
    if( !sts.ok() ) return ;

    sts.clear();
    msg.write_data( &die_width, sizeof(die_width), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &num_x_die, sizeof(num_x_die), sts );
    if( !sts.ok() ) return;
    sts.clear();

    msg.write_data( &num_y_die, sizeof(num_y_die), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data( &flat, sizeof(flat), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data(&num_die, sizeof(num_die), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(origin, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_SUBSTRATE_INFORMATION, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setWaferCenterDie(int x, int y, STS &sts) 
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_WAFER_CENTER_DIE, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(x, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(y, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_WAFER_CENTER_DIE, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setWaferCoordDirection(bool left, bool up, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_WAFER_COORD_DIRECTION, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data(&left, sizeof(left), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write_data(&up, sizeof(up), sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_WAFER_COORD_DIRECTION, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setWaferFirstDie(int x, int y, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_WAFER_FIRST_DIE, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(x, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(y, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_WAFER_FIRST_DIE, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_setWaferReferenceDie(int x, int y, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg( sipc, dest, CMD_ENVIF_SET_WAFER_REFERENCE_DIE, hd, DSP_OK, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(x, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.write(y, sts );
    if( !sts.ok() ) return;

    sts.clear();
    msg.close_write( sts );
    if( !sts.ok() ) return;

    sts.clear();
    wait_for_reply( CMD_R_ENVIF_SET_WAFER_REFERENCE_DIE, sts );
    if( !sts.ok() ) return;

    //sync
    int result = 0;
    msg.read(result, sts);
    if( !sts.ok() ) return;

    msg.close_read( sts );
}

void EAL_CLIENT::EAL_getPluginList(std::vector<std::string> &pluginList, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_PLUGIN_LIST, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    int arr_type = 1;
    sts.clear();
    msg.write(arr_type,sts);
    if (!sts.ok())
        return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_PLUGIN_LIST,sts);
    if(!sts.ok())
        return;

    if (pluginList.size() > 0) 
    {
        pluginList.erase(pluginList.begin(), pluginList.end());
    }

    sts.clear();
    int num_libs = 0;
    msg.read(num_libs,sts);
    if (!sts.ok())
    return;

    char *lib = NULL;
    for(int ii=0; ii<num_libs; ii++) 
    {
        sts.clear();
        msg.read_lstr((TEXT *&)lib, sts);
        pluginList.push_back(lib);
        delete []lib;
        if(!sts.ok()) 
        {
            fprintf(stderr, "Error in CMD_R_ENVIF_GET_LOT_RETEST reading bins[%d]: %s\n", ii,sts.msg());
            return;
        }
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setQAMode(EVX_QA_MODE mode, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_QA_MODE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(mode, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_QA_MODE, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getQAMode(EVX_QA_MODE &mode, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_QA_MODE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_QA_MODE, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&mode, sizeof(mode), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setQARetestCount(LWORD retest_count, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_QA_RETEST_COUNT, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(retest_count, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_QA_RETEST_COUNT, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getQARetestCount(LWORD &retest_count, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_QA_RETEST_COUNT, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_QA_RETEST_COUNT, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&retest_count, sizeof(retest_count), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setSamplingEnable(BOOL enable, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_SAMPLING_ENABLE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(enable, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SAMPLING_ENABLE, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSamplingEnable(BOOL &enable, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SAMPLING_ENABLE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SAMPLING_ENABLE, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&enable, sizeof(enable), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setSamplingEnable(int test_number, BOOL enable, int start_after, int interval, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_SAMPLING_ENABLE_PER_TEST, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;
    
    sts.clear();
    msg.write(enable, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(start_after, sts);
    if (!sts.ok()) return;
    
    sts.clear();
    msg.write(interval, sts);
    if (!sts.ok()) return;
    
    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SAMPLING_ENABLE_PER_TEST, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSamplingEnable(int test_number, BOOL &enable, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SAMPLING_ENABLE_PER_TEST, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;
    
    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SAMPLING_ENABLE_PER_TEST, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&enable, sizeof(enable), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSamplingStartAfter(int test_number, int &start_after, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SAMPLING_START_AFTER, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;
    
    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SAMPLING_START_AFTER, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&start_after, sizeof(start_after), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSamplingInterval(int test_number, int &interval, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SAMPLING_INTERVAL, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;
    
    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SAMPLING_INTERVAL, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&interval, sizeof(interval), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setSkippingEnable(BOOL enable, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_SKIPPING_ENABLE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(enable, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SKIPPING_ENABLE, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSkippingEnable(BOOL &enable, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SKIPPING_ENABLE, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SKIPPING_ENABLE, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&enable, sizeof(enable), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_setSkipping(int test_number,BOOL enable, STS &sts)
{
    LockFd lock(sipc);

    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_SET_SKIPPING, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(enable, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    sts.clear();
    wait_for_reply(CMD_R_ENVIF_SET_SKIPPING, sts);
    if (!sts.ok()) return;

    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getSkipping(int test_number, BOOL &enable, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_SKIPPING, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    sts.clear();
    msg.write(test_number, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_SKIPPING, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&enable, sizeof(enable), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}

void  EAL_CLIENT::EAL_getTestNumbers(std::vector<int> &numbers, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_TEST_NUMBERS, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);
  
    // get reply
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_TEST_NUMBERS,sts);
    if (!sts.ok()) return;
  
    // clear the vector
    numbers.clear();

    // get the number of test numbers
    sts.clear();
    int num = 0;
    msg.read(num, sts);
    if (!sts.ok()) return;
  
    // get the numbers
    int testNum;
    for(int idx = 0; idx < num; ++idx) {
        sts.clear();
        msg.read_data(&testNum, sizeof(testNum), sts);
        if (!sts.ok()) return;

        numbers.push_back(testNum);
    }

    sts.clear();
    msg.close_read(sts);
}

void EAL_CLIENT::EAL_getProtectedProgram(BOOL &val, STS &sts)
{
    LockFd lock(sipc);

    // write the command
    sts.clear();
    msg.write_msg(sipc, dest, CMD_ENVIF_GET_PROTECTED_PROGRAM, hd, DSP_OK, sts);
    if (!sts.ok()) return;

    msg.close_write(sts);

    // read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_GET_PROTECTED_PROGRAM, sts);
    if (!sts.ok()) return;

    // read the result
    sts.clear();
    msg.read_data(&val, sizeof(val), sts);
    if (!sts.ok()) return;
    msg.close_read(sts);
}


// Expressions - multisite
void EAL_CLIENT::EAL_set_expression( boolean &status, const std::string &exprName, const std::vector<std::string> &exprValues, STS &sts )
{
    LockFd lock(sipc);

    sts.clear();  //LTXun18697 -phu    
    //first write the command
    msg.write_msg(sipc,dest,CMD_ENVIF_MULTISITE_SET_EXPRESSION,hd,DSP_OK,sts);
    if (!sts.ok())
      return;

    
    sts.clear();
    msg.write_lstr((char *)exprName.c_str(),sts);
    if (!sts.ok())
	return;

    // send the number of expression values so the other side knows how many to size for.
    int numVals = exprValues.size();
    sts.clear();
    msg.write(numVals,sts);
    if (!sts.ok())
	return;

    for (int ii = 0; ii < numVals; ii++)
    {
	sts.clear();
	msg.write_lstr((char *)exprValues[ii].c_str(),sts);
	if (!sts.ok())
	    return;
    }

    msg.close_write(sts);

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(CMD_R_ENVIF_MULTISITE_SET_EXPRESSION, sts);
    if (!sts.ok())
        return;

     sts.clear();
     msg.read_data(&status,sizeof(status),sts);
     if (!sts.ok())
        return;

    msg.close_read(sts);
    if( !status ) sts.error( STS_ERROR, "EAL_CLIENT::EAL_set_expression (multisite), set unsuccessful\n" );
}



///////////////////////
