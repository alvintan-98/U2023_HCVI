
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: GhostExec.cxx 

	Created: Mike Carney, Ivy Chow

	Purpose: Contains all routines that enVision process uses them to 
             send a command to Ev_exec process. 

	Coding and Maintenance Information: 

	History:
          09-19-96  vas  Code cleanup (Purify) SPR LTXtr07960

 ***************************************************************************/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <signal.h>
#include <sys/msg.h>
#include <X11/Xlib.h>
#include <TestProg.hxx>
#include <ghost_msgstruct.hxx>

#include <sys/socket.h>
#include <mtplib/mtp_client.hxx>
#include <mtplib/evx_msg.hxx>

extern Display* DisplayP;
extern int16 sender_id, command_id;

extern int ev_i_am_envif, ev_i_am_evtc, ev_i_am_evrt, ev_i_am_utlrt;

static SOCK_IPC our_sock;
static STS      sts;

boolean 
EV_AttachGhost()
    // Took away the implementation here. If the code to do the sock_ipc
    // connection is here then there can be a race condition with some code in
    // the operator tool (which spawns the Ev_exec process).
{
    return TRUE;
}

void 
EV_RmGhostMsgId()
{
}


static boolean
ev_send_msg(const msgstruct& message, LTXService service, boolean syncronous = FALSE)
    // This is the routine that actually sends the data through the socket to
    // the evtc process. All of the routines that want to send the message to
    // evtc (later in this file) should call this to do so.
    //
    // Note: this sends message to evtc process either the main thread or the execution thread, not for
    // any other purpose
{
    EVX_MSG  msg;    //changed to EVX_MSG so it can serve other command/message while waiting for reply
    sts.clear();
    static SOCK_IPC* our_sock_local = NULL;
    //boolean newsock = FALSE;
    //envif is special here to use MTP_Client::GetSocket because later when get reply for
    //this command(if it's synchronous), it waits in the server loop for the reply, so the
    //service must be registered
    if (!ev_i_am_evtc && !ev_i_am_evrt && !ev_i_am_utlrt)
        our_sock_local = MTP_Client::GetSocket(service, sts);
    else
    {
        //for evtc, first test if the client socket is already created
        if (syncronous == TRUE)
        {
            //in synchronous mode, need a server loop wait, so create the client service
            //newsock = (MTP_Client::Connection(service) == NULL); //if newsock is true, MTP_Client::GetSocket will create a new socket
            our_sock_local = MTP_Client::GetSocket(service, sts); //mtp_get_socket(service, sts);
        }
        else //non-synchronous mode, only need a client socket connection for sending message
            our_sock_local = mtp_get_socket(service, sts);
    }
    boolean rval = TRUE;
    if (our_sock_local != NULL)
    {
        //write an EV_INTERTOOL command to nicif - for what purpose?
        msg.write_msg(our_sock_local, 1, EV_INTERTOOL, 1, 1, sts);
        if (sts.ok() == TRUE)
            // server closed since last try, so try to reconnect
        {
            sts.clear();
            msg.write_data((void*)&message, sizeof(message), sts);
            sts.clear();
            msg.write_data((void*)&syncronous, sizeof(syncronous), sts);
            sts.clear();
            if (syncronous == TRUE)
            {
                LWORD status = 0;
                //release shared memory semaphore so evtc can have it, we need to be careful so evtc itself does not
                //do this, this may happen if evtc main thread wants to send a message to the execution thread
                if (ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt)
                {
                    //it turns out that the evtc main thread may need to handle other command while at here too, for example,
                    //during an "unload", it send out a command to the execution thread to unload and wait for reply, if
                    //the execution thread get stucked and we want to reset, the main thread has to be able to accept the
                    //reset command. - yux 08/27/2003
                    //msg.close_write(sts);
                    //msg.read_reply_msg(status, sts);
                    msg.close_write(our_sock_local, EV_INTERTOOL+1, sts);                    
                    sts.clear();
                    msg.read_data(&rval, sizeof(rval), sts);
                    sts.clear();
                    msg.close_read(sts);
                    
                    //if the socket is new, we should delete it so it will not be used by the next server loop of the
                    //other thread, e.g. if it's the evtc main thread calls the execution thread, this will prevent
                    //this socket from being served by the execution thread the next session
                    //don't delete this socket, maintain it as a persistent connection to the execution thread, because
                    //this DspMsgDispatch handler is locked and owned by the main thread, it won't be acquired by the
                    //execution thread even though the service belongs to the execition thread
                    /*if (newsock)
                    {
                        //remove the socket from the current server loop
                        MTP_Server_ServerLoop *top_server = MTP_Server_ServerLoop::Get_MTP_Server();
                        if (top_server)
                            top_server->Delete_Fd(our_sock_local->sid());
                        MTP_Client::Disconnect(service); //delete the service
                        }*/
                    
 
                    return rval; //evtc itself shouldn't mess up with shared memory semaphore here, so just return
                }
                
                SharedMemory::reverse_lock reverseShmMutex; //note this won't be run for evtc process
                // wait for a boolean result to come back indicating that the work was
                // done. Note that this will hang if the given command in message does
                // not write a reply into the socket.
                //sts.clear();
                if (ev_i_am_envif) //envif needs to handle other possible commands here(try all services)
                    msg.close_write(our_sock_local, EV_INTERTOOL+1, sts);
                else
                {
                    msg.close_write(sts);
                    msg.read_reply_msg(status, sts);
                }
                sts.clear();
                msg.read_data(&rval, sizeof(rval), sts);
                sts.clear();
                msg.close_read(sts);
            }
            else
            {
                msg.close_write(sts);
            }

        }
        else
            rval = FALSE;
    }
    else
        rval = FALSE;
    return rval;
}

// This routine sends a message and 4 short integers to Ev_exec.
boolean
EV_Command(ev_action type,
           const BaseSharedObjectPtr &data,
           int16 p1,
           int16 p2,
           int16 p3,
           int16 p4,
           boolean syncronous)
{
    EV_ASSERT1((type > EV_BEGIN_ACTIONS) && (type < EV_END_ACTIONS),
               "Illegal msg type %d", type);

    msgstruct       msg;	/* structure to hold data to send to
                                 * ghost */
    msg.data       = data;
    msg.param1     = p1;
    msg.param2     = p2;
    msg.param3     = p3;
    msg.param4     = p4;
    msg.sender_id  = sender_id;
    msg.command_id = command_id;
    msg.tcid       = tr_sp ? tr_sp->tcid : 0;
    msg.progno     = EV_CURTP ? EV_CURTP->GetProgNumber() : 0; 
    msg.mtype      = type;

    return ev_send_msg(msg, eEv_execOT_1, syncronous);
}

// This routine only sends command and object pointer
boolean 
EV_MsgToGhost(ev_action type, const BaseSharedObjectPtr & data, boolean syncronous)
{
    msgstruct       msg;	/* structure to hold data to send to
                                 * ghost */
    msg.data       = data;
    msg.mtype      = type;
    msg.sender_id  = sender_id;
    msg.command_id = command_id;
    msg.tcid       = tr_sp ? tr_sp->tcid : 0;
    msg.progno     = EV_CURTP ? EV_CURTP->GetProgNumber() : 0; 
    msg.param1     = 0;   // Purify UMR cleanup
    msg.param2     = 0;
    msg.param3     = 0;
    msg.param4     = 0;

    return ev_send_msg(msg, eEv_execOT_1, syncronous);
}


// This routine only sends command and object pointer
// This function is similar to the above one, but instead of sending to EvTC execution thread, it sends command
// to the main thread
//
// Usage example: for reset, for signal program load start
boolean 
EV_MsgToEvTCMain(ev_action type, const BaseSharedObjectPtr & data, boolean syncronous)
{
    msgstruct       msg;	/* structure to hold data to send to
                                 * ghost */
    msg.data       = data;
    msg.mtype      = type;
    msg.sender_id  = sender_id;
    msg.command_id = command_id;
    msg.tcid       = tr_sp ? tr_sp->tcid : 0;
    msg.progno     = EV_CURTP ? EV_CURTP->GetProgNumber() : 0; 
    msg.param1     = 0;   // Purify UMR cleanup
    msg.param2     = 0;
    msg.param3     = 0;
    msg.param4     = 0;

    return ev_send_msg(msg, eEvTC_main, syncronous); //send to EvTC main thread service
}

/* number means test program number, sometimes ot desires to send a message to a test program other than the current one
 */
//shu boolean
//shu EV_MsgToGhostNo(ev_action type, int number)
//shu {
//shu     msgstruct       msg;    /* structure to hold data to send to
//shu                              * ghost */
//shu         
//shu     msg.data.SetNull();
//shu     msg.mtype      = type;
//shu     msg.sender_id  = sender_id;
//shu     msg.command_id = command_id;
//shu     msg.tcid       = tr_sp->tcid;
//shu     msg.progno     = number; 
//shu     msg.param1     = 0;   // Purify UMR cleanup
//shu     msg.param2     = 0;
//shu     msg.param3     = 0;
//shu     msg.param4     = 0;
//shu     return ev_send_msg(msg);
//shu }

void EV_MsgReset()
{
    LTXService service = ( eEv_execOT_1 );
    sts.clear();
    MTP_Client::Disconnect(service);
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
