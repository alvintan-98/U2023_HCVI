//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// nicif_client.cxx 
//
//      This class provides the client side of the RPC for the
//	nicif server process.
//
//      Client Applications (e.g., EVXA, envif etc.) must include
//	mtplib/nicif_client.hxx
//      and must link in any one of the following:
//		/vobs/ltx_mtp/mtplib/sun/nicif_client.o
//		/vobs/ltx_mtp/mtplib/envision/nicif_client.o
//
//
//
//////////////////////////////////////////////////////////////////////

#include "include/cmds.h"
#include "include/dsp_cmds.h"
#include "nicif_client.hxx"
#include "LockFd.h"

#include <unistd.h>
#include <atomic>

static std::atomic<bool> programRunning {false};

bool IsProgramRunning()          { return programRunning; }
void SetProgramRunning(bool val) { programRunning = val; }


//-h-  NICIF_CLIENT::NICIF_CLIENT(SOCK_IPC *sock_ipc, int head, STS &sts)
//
// Constructor
//
NICIF_CLIENT::NICIF_CLIENT(SOCK_IPC *sock_ipc, int /*head*/, STS &sts)
    {
    sipc = sock_ipc;
    hd = 1;
    dest = DEV_NICIF;
    }


//-h-  NICIF_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
//
//     Waits for the correct command and checks for timeouts
//
void NICIF_CLIENT::wait_for_reply(WORD expected_reply_cmd, STS &sts)
   {
   while (1)
	{
	sts.clear();
	msg.read_reply(expected_reply_cmd, sts);
	//command mismatch
	if (sts.code() == STS_BAD_REPLY)
	    {
	    fprintf(stderr, "Warning: NICIF_CLIENT(%d): Reply command mismatch due to previous timeout, gobbling data: %s\n",getpid(), sts.msg());
            }
	//timeouts and other errors
	else if ((sts.code() == UNIX_STS) && (strstr(sts.msg(),"timeout")))
	    {
	    return;
	    }
	else if (!sts.ok())
	    return;
	else
	    {
	    break;
	    }
	} 
   return;
    }

//-h-  NICIF_CLIENT::set_program_loaded(const BOOL pgm_loaded,STS &sts)
//
// Sends the set program loaded  command to the RPC server
//
void NICIF_CLIENT::set_program_loaded(const BOOL pgm_loaded, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_PGM_LOADED,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //the data
    msg.write(pgm_loaded,sts);
    if (!sts.ok())
	 return;

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_SET_PGM_LOADED, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_program_loaded() unsuccessful\n");
    
    }


//-h-  NICIF_CLIENT::set_program_running(const BOOL pgm_running,STS &sts)
//
// Sends the set program running  command to the RPC server
//
void NICIF_CLIENT::set_program_running(const BOOL pgm_running, STS &sts)
    {
    SetProgramRunning(pgm_running);

	LockFd lock(sipc);
    WORD actual_reply = 0;

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_PGM_RUNNING,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //the data
    msg.write(pgm_running,sts);
    if (!sts.ok())
	 return;

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    actual_reply = msg.read_reply_cmd(DSP_R_SET_PGM_RUNNING, sts);

    // SPR 127955
    // Sometimes you have to empty the socket to get the reply you want.  In
    // particular the errorTool system tends to leave junk in the socket.
    while ((sts.code() == STS_BAD_REPLY) && (actual_reply == MTP_ERROR_RESPONSE))
        actual_reply = msg.read_reply_cmd(DSP_R_SET_PGM_RUNNING, sts);

    // We'll still return if some other type of error occurs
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_program_running() unsuccessful\n");
    }




//-h-  NICIF_CLIENT::set_envision_loaded(const BOOL envision_loaded,STS &sts)
//
// Sends the set envision loaded  command to the RPC server
//
void NICIF_CLIENT::set_envision_loaded(const BOOL envision_loaded, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_ENVISION_LOADED,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //the data
    msg.write(envision_loaded,sts);
    if (!sts.ok())
	 return;

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_SET_ENVISION_LOADED, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_envision_loaded() unsuccessful\n");
    
    }



//-h- void NICIF_CLIENT::set_program_load_status(const EVX_LOAD_STATUS status,
//                                               const char *status_string,
//                                               STS &sts) 
// 
//       status         - EVX_LOAD_SUCCEEDED, EVX_LOAD_FAILED, or
//                         EVX_LOAD_NO_INFO.
//       *status_string - Status output of the load.
//       &sts           - status for this function call.
// 
//
void NICIF_CLIENT::set_program_load_status(const EVX_LOAD_STATUS status,
                                           const char *status_string,
                                           STS &sts)
    {
	LockFd lock(sipc);

    // Write the command.
    sts.clear();
    msg.write_msg(sipc, dest, DSP_SET_PGM_LOAD_STATUS, hd, DSP_OK, sts);
    if (!sts.ok()) { return; }

    // Write the data.
    msg.write(status, sts);
    if (!sts.ok()) { return; }
    
    msg.write_lstr((char *)status_string, sts);
    if (!sts.ok()) { return; }

    msg.close_write(sts);
    if (!sts.ok()) { return; }

    // Read the reply.
    sts.clear();
    wait_for_reply(DSP_R_SET_PGM_LOAD_STATUS, sts);
    if (!sts.ok()) { return; }

    // Read the status of the command.
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val, sts);
    if (!sts.ok()) { return; }

    msg.close_read(sts);
    if (!sts.ok()) { return; }
    
    if (bool_val)
        {
        sts.error(STS_ERROR,
                  "NICIF_CLIENT::set_program_load_status() unsuccessful\n");
        }
    
    return;
    }


//-h-  NICIF_CLIENT::set_program_name(const char *pgm_name, STS &sts)
//
// Sends the set program name command to the RPC server
//
void NICIF_CLIENT::set_program_name(const char *pgm_name, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_PGM_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the data
    msg.write_lstr((char *)pgm_name,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);
      
    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_SET_PGM_NAME, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_program_name() unsuccessful\n");
    
    }

//-h-  NICIF_CLIENT::set_program_path(const char *pgm_path, STS &sts)
//
// Sends the set program path command to the RPC server
//
void NICIF_CLIENT::set_program_path(const char *pgm_path, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_PGM_PATH,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the data
    msg.write_lstr((char *)pgm_path,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);
      
    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_SET_PGM_PATH, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_program_path() unsuccessful\n");
    
    }


//-h-  NICIF_CLIENT::set_user_name(const char *user_name, STS &st)
//
// Sends the set user name command to the RPC server
//
void NICIF_CLIENT::set_user_name(const char *user_name, STS &sts)
    {
	LockFd lock(sipc);

    // Write the command.
    sts.clear();
    msg.write_msg(sipc, dest, DSP_SET_USER_NAME, hd, DSP_OK, sts);
    if (!sts.ok()) { return; }

    // Write the data.
    msg.write_lstr((char *)user_name, sts);
    if (!sts.ok()) { return; }

    msg.close_write(sts);
    if (!sts.ok()) { return; }
      
    // Read the reply for the socket connection.
    sts.clear();
    wait_for_reply(DSP_R_SET_USER_NAME, sts);
    if (!sts.ok()) { return; }
    
    //read the status of the command
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val, sts);
    if (!sts.ok()) { return; }

    msg.close_read(sts);
    if (!sts.ok()) { return; }

    if (bool_val)
        {
        sts.error (STS_ERROR, "NICIF_CLIENT::set_user_info() unsuccessful\n");
        }
    
    return;
    }
  

//-h-  NICIF_CLIENT::set_display(const char *display, STS &sts)
//
// Sends the set display command to the RPC server
//
void NICIF_CLIENT::set_display(const char *display, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_DISPLAY,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //write the data
    msg.write_lstr((char *)display,sts);
    if (!sts.ok())
	return;

    msg.close_write(sts);
      
    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_SET_DISPLAY, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_display() unsuccessful\n");
   
        
    }


//-h- NICIF_CLIENT::set_start_time(const char *start_time, STS &sts)
//
// Sends the set start time as command to the RPC server
//

void NICIF_CLIENT::set_start_time(const char *start_time, STS &sts)
    {
	LockFd lock(sipc);
    
    //first write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_START_TIME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //write the data
    sts.clear();
    msg.write_lstr((char *)start_time,sts);
    if (!sts.ok())
	return;
    
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_SET_START_TIME, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_start_time() unsuccessful\n");
    }


//-h-  NICIF_CLIENT::set_operation_mode(const EVX_OPERATION_MODE op_mode, STS &sts)
//
// Sends the set operation mode command to the RPC server
//
void NICIF_CLIENT::set_operation_mode(const EVX_OPERATION_MODE op_mode, STS &sts)
    {
	LockFd lock(sipc);
         
    //first write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_OPERATION_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   
    
    //write the data
    sts.clear();
    msg.write(op_mode,sts);
    if (!sts.ok())
	return;
     
     msg.close_write(sts);

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_SET_OPERATION_MODE, sts);
     if (!sts.ok())
	 return;
    
     //read the status of the  command
     BOOL bool_val;
     sts.clear();
     msg.read(bool_val,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

     if (bool_val)
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_operation_mode() unsuccessful\n");

    }




//-h-  NICIF_CLIENT::set_envif_pid(const pid_t envif_pid, STS &sts)
//
// Sends the set envif pid command to the RPC server
//
void NICIF_CLIENT::set_envif_pid(const pid_t envif_pid, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_msg(sipc,dest,DSP_SET_ENVIF_PID,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //the data
    msg.write(envif_pid,sts);
    if (!sts.ok())
	 return;

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_SET_ENVIF_PID, sts);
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
	 sts.error (STS_ERROR, "NICIF_CLIENT::set_envif_pid() unsuccessful\n");
    
    }

//-h-  NICIF_CLIENT::is_tester_ready(BOOL &tetser_ready, STS &sts)
//
// Sends the is tester ready command to the RPC server
//
void NICIF_CLIENT::is_tester_ready(BOOL &tester_ready, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_IS_TESTER_READY,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_TESTER_READY, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(tester_ready,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }


//-h-  NICIF_CLIENT::is_program_loaded(BOOL &pgm_loaded,STS &sts)
//
// Sends the is program loaded  command to the RPC server
//
void NICIF_CLIENT::is_program_loaded(BOOL &pgm_loaded, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_IS_PGM_LOADED,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_PGM_LOADED, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(pgm_loaded,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }


//-h-  NICIF_CLIENT::is_program_running(BOOL &pgm_running,STS &sts)
//
// Sends the is program running command to the RPC server
//
void NICIF_CLIENT::is_program_running(BOOL &pgm_running, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_IS_PGM_RUNNING,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_PGM_RUNNING, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(pgm_running,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }

#ifdef UNUSED_CADENCE
//-h-  NICIF_CLIENT::is_cadence_loaded(BOOL &cadence_loaded,STS &sts)
//
// Sends the is cadence loaded  command to the RPC server
//
void NICIF_CLIENT::is_cadence_loaded(BOOL &cadence_loaded, STS &sts)
    {
    }
#endif // UNUSED_CADENCE

//-h-  NICIF_CLIENT::is_envision_loaded(BOOL &envision_loaded,STS &sts)
//
// Sends the is envision loaded  command to the RPC server
//
void NICIF_CLIENT::is_envision_loaded(BOOL &envision_loaded, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_IS_ENVISION_LOADED,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_ENVISION_LOADED, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(envision_loaded,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }



//-h-  NICIF_CLIENT::is_tester_loaded(BOOL &pgm_loaded,STS &sts)
//
// Sends the is tester loaded  command to the RPC server
//
void NICIF_CLIENT::is_tester_loaded(BOOL &tester_loaded, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_IS_TESTER_LOADED,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_TESTER_LOADED, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(tester_loaded,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }


//-h- void NICIF_CLIENT::get_program_load_status(EVX_LOAD_STATUS &status,
//                                               char *&status_string,
//                                               STS &sts) 
// 
//       &status         - EVX_LOAD_SUCCEEDED, EVX_LOAD_FAILED, or
//                         EVX_LOAD_NO_INFO.
//       *&status_string - Status output of the load.
//       &sts            - Status for this function call.
// 
//
void NICIF_CLIENT::get_program_load_status(EVX_LOAD_STATUS &status,
                                           char *&status_string, STS &sts)
    {
	LockFd lock(sipc);
    // Write the command.
    sts.clear();
    msg.write_cmd(sipc, dest, DSP_GET_PGM_LOAD_STATUS, hd, DSP_OK, sts);
    if (!sts.ok()) { return; }

    // Read the reply for the socket connection.
    sts.clear();
    wait_for_reply(DSP_R_GET_PGM_LOAD_STATUS, sts);
    if (!sts.ok()) { return; }

    // Read the result.
    msg.read_data(&status, sizeof(status), sts);
    if (!sts.ok()) { return; }

    msg.read_lstr((TEXT *&)status_string, sts);
    if (!sts.ok()) { return; }

    msg.close_read(sts);
    if (!sts.ok()) { return; }

    return;
    }


//-h-  NICIF_CLIENT::get_tester_sim_tcid(int &tester_tcid,STS &sts)
//
// Sends the get tpa tcid command to the RPC server
//
void NICIF_CLIENT::get_tester_tcid(int &tester_tcid, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_TESTER_TCID,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_GET_TESTER_TCID, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read(tester_tcid,sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }




//-h-  NICIF_CLIENT::get_program_name(char *&pgm_name, STS &sts)
//
// Sends the get program name command to the RPC server
//
void NICIF_CLIENT::get_program_name(char *&pgm_name, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_PGM_NAME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_PGM_NAME, sts);
     if (!sts.ok())
	 return;
   
     //read the result
     msg.read_lstr((TEXT *&)pgm_name,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);    
    }


//-h-  NICIF_CLIENT::get_program_path(char *&pgm_path, STS &sts)
//
// Sends the get program path command to the RPC server
//
void NICIF_CLIENT::get_program_path(char *&pgm_path, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_PGM_PATH,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_PGM_PATH, sts);
     if (!sts.ok())
	 return;
   
     //read the result
     msg.read_lstr((TEXT *&)pgm_path,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);    
    }


//-h-  NICIF_CLIENT::get_user_name(char *&user_name, STS &st)
//
// Sends the get user name command to the RPC server
//
void NICIF_CLIENT::get_user_name(char *&user_name, STS &sts)
    {
	LockFd lock(sipc);
    // Write the command.
    sts.clear();
    msg.write_cmd(sipc, dest, DSP_GET_USER_NAME, hd, DSP_OK, sts);
    if (!sts.ok()) { return; }
     
    // Now read the reply for the socket connection.
    sts.clear();
    wait_for_reply(DSP_R_GET_USER_NAME, sts);
    if (!sts.ok()) { return; }
    
    // Read the result.
    sts.clear();
    msg.read_lstr((TEXT *&)user_name, sts);
    if (!sts.ok()) { return; }

    msg.close_read(sts);
    if (!sts.ok()) { return; }

    return;
    }
  

//-h-  NICIF_CLIENT::get_display(char *&display, STS &sts)
//
// Sends the get display command to the RPC server
//
void NICIF_CLIENT::get_display(char *&display, STS &sts)
    {
	LockFd lock(sipc);
    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_DISPLAY,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_DISPLAY, sts);
     if (!sts.ok())
	 return;

    
     //read the data
     sts.clear();
     msg.read_lstr((TEXT *&)display,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
        
    }


//-h-  NICIF_CLIENT::get_nic_ltxhome(char *&ltx_home, STS &sts);
//
// Sends the get nic ltxhome command to the RPS server
//
void NICIF_CLIENT::get_nic_ltxhome(char *&ltx_home, STS &sts)
    {
	LockFd lock(sipc);
    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_NIC_LTXHOME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_NIC_LTXHOME, sts);
     if (!sts.ok())
	 return;

    
     //read the data
     sts.clear();
     msg.read_lstr((TEXT *&)ltx_home,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);
        
    }


//-h-  NICIF_CLIENT::get_user_id(int &user_id, STS &sts)
//
// Sends the get user id command to the RPC server
//
void NICIF_CLIENT::get_user_id(int &user_id, STS &sts)
    {
	LockFd lock(sipc);
     
    //first write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_USER_ID,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_GET_USER_ID, sts);
    if (!sts.ok())
	return;

     
     //read the result
     sts.clear();
     msg.read(user_id,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

    }


//-h-  NICIF_CLIENT::get_tester_host_id(long &host_id, STS &sts)
//
// gets the tester host id
//
void NICIF_CLIENT::get_tester_host_id(long &host_id, STS &sts)
{
	LockFd lock(sipc);
     
    //first write the command
    sts.clear();
    msg.write_cmd(sipc,dest, DSP_GET_TESTER_HOSTID,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_GET_TESTER_HOSTID, sts);
    if (!sts.ok())
	return;

     
     //read the result
     sts.clear();
     msg.read(host_id,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

    }


//-h- NICIF_CLIENT::get_start_time(char *&start_time, STS &sts)
//
// Sends the get start time as command to the RPC server
//

void NICIF_CLIENT::get_start_time(char *&start_time, STS &sts)
    {
	LockFd lock(sipc);
    
    
    //first write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_START_TIME,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   

   
     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_START_TIME, sts);
     if (!sts.ok())
	 return;
    
     //read the result
     sts.clear();
     msg.read_lstr((TEXT *&)start_time,sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

    }


//-h-  NICIF_CLIENT::get_operation_mode(EVX_OPERATION_MODE &op_mode, STS &sts)
//
// Sends the get operation mode command to the RPC server
//
void NICIF_CLIENT::get_operation_mode(EVX_OPERATION_MODE &op_mode, STS &sts)
    {
	LockFd lock(sipc);
    WORD actual_reply = 0;

    //first write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_OPERATION_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;   
    
    //now read the reply for the socket connection
    sts.clear();
    actual_reply = msg.read_reply_cmd(DSP_R_GET_OPERATION_MODE, sts);
    
    // SPR 127955
    // Sometimes you have to empty the socket to get the reply you want.  In
    // particular the errorTool system tends to leave junk in the socket.
    while ((sts.code() == STS_BAD_REPLY) && (actual_reply == MTP_ERROR_RESPONSE))
        actual_reply = msg.read_reply_cmd(DSP_R_GET_OPERATION_MODE, sts);

    // We'll still return if some other type of error occurs
    if (!sts.ok())
        return;
    
    //read the result
    sts.clear();
    msg.read_data(&op_mode,sizeof(op_mode),sts);
    if (!sts.ok())
        return;
    msg.close_read(sts);
    }


//-h- NICIF_CLIENT::get_tester_mode(EVX_TESTER_MODE &tester_mode, STS &sts)
//
// Sends the get tester mode command to the RPC server
//
void NICIF_CLIENT::get_tester_mode(EVX_TESTER_MODE &tester_mode, STS &sts)
    {
	LockFd lock(sipc);
     
    //first write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_TESTER_MODE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;  

     //now read the reply for the socket connection
     sts.clear();
     wait_for_reply(DSP_R_GET_TESTER_MODE, sts);
     if (!sts.ok())
	 return;
    
     //read the result
     sts.clear();
     msg.read_data(&tester_mode,sizeof(tester_mode),sts);
     if (!sts.ok())
        return;
     msg.close_read(sts);

    }


//-h-  NICIF_CLIENT::is_led_running(BOOL &led_running,STS &sts)
//
// Sends the is led running  command to the RPC server
//
void NICIF_CLIENT::is_led_running(BOOL &led_running, STS &sts)
    {
    }


//-h-  NICIF_CLIENT::is_gem_running(BOOL &gem_running,STS &sts)
//
// Sends the is_gem_running command to the RPC server
//
void NICIF_CLIENT::is_gem_running(BOOL &gem_running, STS &sts)
    {
	LockFd lock(sipc);

    // Set default value
    gem_running = FALSE;
    
    //write the command
    msg.write_cmd(sipc,dest,DSP_IS_GEM_RUNNING,hd,DSP_OK,sts);
    if (!sts.ok())
	return;
    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_IS_GEM_RUNNING, sts);
    if (!sts.ok())
	return;
     
    //read the result
    sts.clear();
    msg.read(gem_running,sts);
    if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }

//-h-  NICIF_CLIENT::get_session_type(EVX_SESSION_TYPE &type,STS &sts)
//
// Sends the get session type command to the RPC server
//
void NICIF_CLIENT::get_session_type(EVX_SESSION_TYPE &type, STS &sts)
    {
	LockFd lock(sipc);

    //write the command
    sts.clear();
    msg.write_cmd(sipc,dest,DSP_GET_SESSION_TYPE,hd,DSP_OK,sts);
    if (!sts.ok())
	return;

    
    //now read the reply for the socket connection
    sts.clear();
    wait_for_reply(DSP_R_GET_SESSION_TYPE, sts);
    if (!sts.ok())
	return;
     
     //read the result
     sts.clear();
     msg.read_data(&type,sizeof(type),sts);
     if (!sts.ok())
        return;
    
    msg.close_read(sts); 
    
    }

void NICIF_CLIENT::get_default_file_filter(const std::string& filterType, std::string& defaultFilter, STS &sts)
{
	LockFd lock(sipc);

    // Write the command.
    sts.clear();
    msg.write_msg(sipc, dest, DSP_GET_DEFAULT_FILE_FILTER, hd, DSP_OK, sts);
    if (!sts.ok()) { return; }

    // Write the data.
    msg.write_lstr((char *)filterType.c_str(), sts);
    if (!sts.ok()) { return; }

    msg.close_write(sts);
    if (!sts.ok()) { return; }

    // Read the reply.
    sts.clear();
    wait_for_reply(DSP_R_GET_DEFAULT_FILE_FILTER, sts);
    // if (!sts.ok()) { return; } // do I still need to close the read?

    char *l_rStr = NULL;
    if (sts.ok()) {
    // Read the status of the command.
    	sts.clear();
    	msg.read_lstr(l_rStr, sts);
    	if (!sts.ok()) { return; }
    }

    sts.clear();
    msg.close_read(sts);
    if (!sts.ok()) { return; }
    
    if (NULL != l_rStr) {
        defaultFilter = l_rStr;
        delete [] l_rStr;
    }
    else {
        sts.error(STS_ERROR,
                  "NICIF_CLIENT::get_default_file_filter() unsuccessful\n");
    }
    
    return;
}
