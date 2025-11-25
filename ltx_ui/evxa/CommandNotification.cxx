////////////////////////////////////////////////////////////////////////////////////
//             Copyright 2014, Xcerra Corporation
//
// Author: Jim Panopulos
// CommandNotification.cxx
//
//  CommandNotification class. This is part of the Envision++
//  Access Library. This class is used to register for command notifications.
//  This class must be sub-classed and the virtual methods corresponding to
//  the command notifications must be redefined. When a command notification
//  is generated, the corresponding virtual method get called.
//
// History
// -------
//
///////////////////////////////////////////////////////////////////////////////////


//-h- CommandNotification::CommandNotification(const TestheadConnection &testheadcxn) 
//
//  Constructor. Creates another socket connection for Command Notification.
//  Sends the command CMD_NEW_COMMAND_NOTIFICATION to nicif to set up
//  the notification for this process.
//

#include <unistd.h>
#include <errno.h>

#include "CommandNotification.hxx"
#include "evxa/MutexSupport.hxx"
#include "EVXAInternalStatus.hxx"
#include "TestheadConnection.hxx"
#include "ConnectionImpl.hxx"
#include "include/cmds.h"


namespace {
    // This array is provided as a convenience to
    // allow clients to display informational messages containing parse
    // information.  This array should be kept in synch with the EVX_RECIPE_PARSE_STATUS
    // enum type definition in EVX_Types.hxx.
    const char *RecipeParseStatusNames[] = {
	"EVX_RECIPE_PARSE_BEGIN",
	"EVX_RECIPE_PARSE_COMPLETE",
	"EVX_RECIPE_PARSE_FAIL",
	"EVX_RECIPE_PARSE_ABORT",
	"EVX_MAX_RECIPE_PARSE_STATUS"
    };
}

static pthread_mutex_t cnMutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

//class CommandNotificationImpl
class CommandNotificationImpl
{
    
private:
  
    CommandNotificationImpl(); 
    CommandNotificationImpl(const CommandNotificationImpl &); 
    CommandNotificationImpl & operator=(const CommandNotificationImpl &); 

public: 

    //CommandNotificationImpl(SOCK_IPC *sock_ipc, const int head_num)
    CommandNotificationImpl(const TestheadConnection testhead)
        : thc(new TestheadConnection(testhead)),
          sipc_head(thc->d_impl->socket()),
          head(thc->getHead()),
          thc_notification_index(-1),
          sipc_notify(NULL)
    {
        if (thc->d_impl->getTesterVersion() >= 520)
        {
            openSocket();
        }
        else
        	status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"CommandNotification is not supported in this version of Unison.");
    }

    ~CommandNotificationImpl()
    {
        if (thc->d_impl->getTesterVersion() >= 520)
        {
            closeNotification(false);
        }
        else
        	status.set(EVXA::KILL_FAILED,"CommandNotification is not supported in this version of Unison.");
        delete sipc_notify;
        delete thc;
    }

    void openSocket();
    // SPR:107531 add flag to enable status string update
    void closeNotification(bool update_status = true);
    EVXAStatus reconnectNotification(int numTrys = 1, int interval = 0);

    SOCK_IPC *sipc_notify; 	//new sock_ipc for Command Notification
    TestheadConnection *thc;  	//copy of the TestheadConnection
    SOCK_IPC *sipc_head;        //from TestheadConnection
    int head;                   //from TestheadConnection
    EVXAInternalStatus status;  //Internal status
    WORD notify_id;             //Notification ID for communication with nicif
    int thc_notification_index;
 	

};//class CommandNotificationImpl

//  Static array of notification socket pointers.
static SOCK_IPC *s_sipc_notify[FD_SETSIZE]; // Initialized to zero by compiler/loader

// Static fd_set for all open notification sockets.
static fd_set s_notify_sids;    // Initialized to zero by compiler/loader


void CommandNotificationImpl::openSocket()
{

    STS sts;
    IPC_MSG msg;
    
    //set up the new socket
    sts.clear();
    status.clear();

    sipc_notify = new SOCK_IPC ((char *)thc->getName(),eNicif,sts);

    //  Save the pointer to the static array at the
    //  index of its socket id and then set the bit for that socket id
    //  in the static fd_set.
    s_sipc_notify[sipc_notify->sid()] = sipc_notify;
    FD_SET(sipc_notify->sid(), &s_notify_sids);

    if (!sts.ok())
    {
	status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
	return;
    }

    //send command to NICIF to register for notification 
    msg.write_cmd(sipc_notify,DEV_NICIF,CMD_NEW_COMMAND_NOTIFICATION,head,DSP_OK,sts);
    if (!sts.ok())
    {
	status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
	return;
    }
    
    //now read the reply for the socket connection
    msg.read_reply(CMD_R_NEW_COMMAND_NOTIFICATION,sts);
    if (!sts.ok())
    {
        status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
        return;
    }

    //read the status of the command
    BOOL bool_val;
    msg.read(bool_val,sts);
    if (!sts.ok())
    {
        status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
        return;
    }
     
    if (bool_val)
    {
        status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED, "Initial Command Notification registration  unsuccessful\n");   
        notify_id = 0;
        return;
    }
    else
    {
        msg.read(notify_id,sts);
        if (!sts.ok())
	{
            status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
            notify_id = 0;
            return;
	}    
    }

    msg.close_read(sts);
    if (!sts.ok())
    {
        status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,sts.msg());
    }

    // Have the testhead connection hold a pointer to this socket so
    //  restarts can be handled, and save the index so the connection
    //  can drop the socket later.
    thc_notification_index = thc->d_impl->holdCmdNotificationSocket(sipc_notify);

    return;
}


//-h- CommandNotificationImpl::reconnectNotification()
//
//
//  Reestablishes socket connection to NICIF
//
EVXAStatus CommandNotificationImpl::reconnectNotification(int numTrys,
                                                        int interval)
{
    EVXAStatus stat;
    int newSid = -1;
    int oldSid = -1;

    if(sipc_notify)
    {
        oldSid = sipc_notify->sid();
        delete sipc_notify;
        sipc_notify = NULL;
    }
    int i = 2;
    
    openSocket();
    while((stat = status.code()) != EVXA::OK && i <= numTrys)
    {
        sleep(interval);
        openSocket();
        i++;
    }

    if (stat == EVXA::OK)
    {
        newSid = sipc_notify->sid();
        if (oldSid >= 0 && newSid >= 0 && oldSid != newSid)
	{
            dup2(sipc_notify->sid(), oldSid);
            // LTXun20865 - daj - Update the static info.
            s_sipc_notify[oldSid] = 0;
            s_sipc_notify[newSid] = sipc_notify;
            FD_CLR(oldSid, &s_notify_sids);
            FD_SET(newSid, &s_notify_sids);
	}
    }

    return stat;
}


//-h- CommandNotificationImpl::closeNotification()
//
//
//  Sends the command CMD_CLOSE_COMMAND_NOTIFICATION to NICIF.
//
void CommandNotificationImpl::closeNotification(bool update_status)
{
    STS sts;
    IPC_MSG msg;

    
    //send command to NICIF to close connection for notification using the 1st socket
    msg.write_msg(sipc_head,DEV_NICIF,CMD_CLOSE_COMMAND_NOTIFICATION,head,DSP_OK,sts);

    //write the notification id
    sts.clear();
    msg.write(notify_id,sts);
    // SPR:107531 add flag to enable status string update (several locations)
    if (!sts.ok() && update_status)
    {
	status.set(EVXA::KILL_FAILED,"Error writing notify_id: %s",sts.msg());
	return;
    }

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    msg.read_reply(CMD_R_CLOSE_COMMAND_NOTIFICATION,sts);
    if (!sts.ok() && update_status)
    {
	status.set(EVXA::KILL_FAILED,"Error replying to CMD_R_CLOSE_COMMAND_NOTIFICATION: %s",sts.msg());
	return;
    }

    //read the status of the command
    BOOL bool_val = FALSE;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok() && update_status)
    {
	status.set(EVXA::KILL_FAILED,"Error reading status of CMD_CLOSE_COMMAND_NOTIFICATION: %s",sts.msg());
	return;
    }
     

    if (bool_val && update_status)
    {
	status.set(EVXA::KILL_FAILED,"Command Notification close request unsuccessful");
	return;
    }
     
    msg.close_read(sts);

    thc->d_impl->dropCmdNotificationSocket(thc_notification_index);

    // LTXun20865 - daj - Update the static info.
    s_sipc_notify[sipc_notify->sid()] = 0;
    FD_CLR(sipc_notify->sid(), &s_notify_sids);
    
    return;

}



//-h- CommandNotification::CommandNotification(const TestheadConnection &testheadcxn) 
//
//  Constructor. Creates another socket connection for Command Notification.
//  Sends the command CMD_NEW_COMMAND_NOTIFICATION to nicif to set up
//  the notification for this process.
//

CommandNotification::CommandNotification(const TestheadConnection &thc)
    : command_data(new CommandNotificationImpl(thc))
{  
    EvxaMutex mutexLock(cnMutex);
}



//-h- CommandNotification::~CommandNotification()
//
// Destructor
//
CommandNotification::~CommandNotification()
{  
    EvxaMutex mutexLock(cnMutex);
    if (command_data != NULL) {
	delete (command_data);
	command_data = NULL;
    }
}


//-h- int CommandNotification::getSocketId(void) const
//
//  Returns the Command Notification socket id
//
int CommandNotification::getSocketId(void) const
{  
    EvxaMutex mutexLock(cnMutex);
    if (command_data && command_data->sipc_notify)
{
	return (command_data->sipc_notify->sid());
}
    else
	return -1;
}

//-h- int *CommandNotification::getAllSocketIds(void) const
//
//  Returns the static fd_set which is set with all of the active
//       command notification socket ids.
//
fd_set *CommandNotification::getAllSocketIds(void) const
{  
    EvxaMutex mutexLock(cnMutex);
    if (command_data)
        return &s_notify_sids;
    else
	return 0;
}

//-h-  TestheadConnection *CommandNotification::getTestheadConnection() const
//
//  Returns the TestheadConnection 
//
TestheadConnection *CommandNotification::getTestheadConnection(void) const
{  
    EvxaMutex mutexLock(cnMutex);
    if (command_data)
	return ((TestheadConnection *)command_data->thc);
    else
	return NULL;

}


//-h- EVXAStatus ::registerNotification (const int array_size, const EVX_NOTIFY_COMMANDS evx_command[])
//
//
//  Sends the command CMD_APPEND_COMMAND_NOTIFICATION to NICIF along with the
//  EVX_NOTIFY_COMMANDS as data. 
//
EVXAStatus CommandNotification::registerNotification (const int array_size, const EVX_NOTIFY_COMMANDS evx_cmds[])
{  
    if (command_data->thc->d_impl->getTesterVersion() >= 520)
    {
        EvxaMutex mutexLock(cnMutex);
        STS sts;
        IPC_MSG msg;

        clearStatus();
        
        //send command to NICIF to register for notification using the 1st socket
        msg.write_msg(command_data->sipc_head,DEV_NICIF,CMD_APPEND_COMMAND_NOTIFICATION,command_data->head,DSP_OK,sts);

        //write the notification id
        sts.clear();
        msg.write(command_data->notify_id,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Error writing notify_id: %s",sts.msg());
        return (getStatus());
        }

        //write the array size
        sts.clear();
        msg.write(array_size,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Error writing array_size: %s",sts.msg());
        return (getStatus());
        }

        //write the command
        msg.write_data((EVX_NOTIFY_COMMANDS *)evx_cmds,array_size*sizeof(EVX_NOTIFY_COMMANDS),sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Error writing EVX_NOTIFY_COMMANDS: %s",sts.msg());
        return (getStatus());
        }
        
        msg.close_write(sts);

        
        //now read the reply for the socket connection
        sts.clear();
        msg.read_reply(CMD_R_APPEND_COMMAND_NOTIFICATION,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Error sending CMD_R_APPEND_COMMAND_NOTIFICATION: %s",sts.msg());
        return (getStatus());
        }

        //read the status of the command
        BOOL bool_val;
        sts.clear();
        msg.read(bool_val,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Error reading status of CMD_APPEND_COMMAND_NOTIFICATION: %s",sts.msg());
            return (getStatus());
        }
        

        if (bool_val)
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Command Notification registration  unsuccessful");
        }
        
        msg.close_read(sts);
    }
    else
    {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Command Notification is not supported by this version of Unison");
    }
    return (getStatus());
}
     


//-h- EVXAStatus CommandNotification::registerNotification (const EVX_NOTIFY_COMMANDS evx_cmd)
//
//
//  Sends the command CMD_APPEND_COMMAND_NOTIFICATION to NICIF along with the
//  EVX_NOTIFY_COMMANDS as data. Calls the overloaded registerNotification().
//
EVXAStatus CommandNotification::registerNotification (const EVX_NOTIFY_COMMANDS evx_cmd)
{  
    EvxaMutex mutexLock(cnMutex);
    registerNotification(1,&evx_cmd);
    return (getStatus());
}
  
//-h- EVXAStatus ::unregisterNotification (const int array_size, const EVX_NOTIFY_COMMANDS evx_cmd[])
//
//
//  Sends the command CMD_DELETE_COMMAND_NOTIFICATION to NICIF along with the
//  EVX_NOTIFY_COMMANDS as data. 
//
EVXAStatus CommandNotification::unregisterNotification(const int array_size, const EVX_NOTIFY_COMMANDS evx_cmds[])
{  
    if (command_data->thc->d_impl->getTesterVersion() >= 520)
    {
        EvxaMutex mutexLock(cnMutex);
        STS sts;
        IPC_MSG msg;

        clearStatus();
        //send command to NICIF to unregister for notification using the 1st socket
        msg.write_msg(command_data->sipc_head,DEV_NICIF,CMD_DELETE_COMMAND_NOTIFICATION,command_data->head,DSP_OK,sts);

        //write the notification id
        sts.clear();
        msg.write(command_data->notify_id,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Error writing notify_id: %s",sts.msg());
        return (getStatus());
        }

        //write the array size
        sts.clear();
        msg.write(array_size,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Error writing array_size: %s",sts.msg());
        return (getStatus());
        }

        //write the commands
        msg.write_data((EVX_NOTIFY_COMMANDS *)evx_cmds,array_size*sizeof(EVX_NOTIFY_COMMANDS),sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Error writing EVX_NOTIFY_COMMANDS: %s",sts.msg());
        return (getStatus());
        }

        msg.close_write(sts);
        
        //now read the reply for the socket connection
        sts.clear();
        msg.read_reply(CMD_R_DELETE_COMMAND_NOTIFICATION,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Error replying to CMD_R_DELETE_COMMAND_NOTIFICATION: %s",sts.msg());
        return (getStatus());
        }

        //read the status of the command
        BOOL bool_val;
        sts.clear();
        msg.read(bool_val,sts);
        if (!sts.ok())
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Error reading status of CMD_DELETE_COMMAND_NOTIFICATION: %s",sts.msg());
        return (getStatus());
        }
        

        if (bool_val)
        {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Command Notification unregistration  unsuccessful");
        return (getStatus());
        }
        
        msg.close_read(sts);
    }
    else
    {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_UNREGISTRATION_FAILED,"Command Notification is not supported by this version of Unison");
    }
    return (getStatus());
}

//-h- EVXAStatus ::unregisterNotification (const EVX_NOTIFY_COMMANDS evx_cmds)
//
//
//  Sends the command CMD_DELETE_COMMANDS_NOTIFICATION to NICIF along with the
//  EVX_NOTIFY_COMMANDS as data. Calls the overloaded unregisterNotification().
//
EVXAStatus CommandNotification::unregisterNotification(const EVX_NOTIFY_COMMANDS evx_cmd)
{  
    EvxaMutex mutexLock(cnMutex);
    unregisterNotification(1,&evx_cmd);
    return (getStatus());
}

//-h- CommandNotification::reconnectNotification()
//
//
//  Reestablishes socket connection to NICIF
//
EVXAStatus CommandNotification::reconnectNotification(int numTrys,int interval)
{ 
    EvxaMutex mutexLock(cnMutex);
    if (command_data->thc->d_impl->getTesterVersion() >= 520)
        return(command_data->reconnectNotification(numTrys,interval));
    else
    {
        command_data->status.set(EVXA::COMMAND_NOTIFICATION_REGISTRATION_FAILED,"Command Notification is not supported by this version of Unison");
        return (getStatus());
    }
}

//-h- EVXAStatus CommandNotification::respond(int sock_id, void *data) 
//
//
//  This function is called from the application's select() loop.
//  First verifies that the sid is the notification socket.Then reads from
//  the socket, looks inside the DSP_MSG to determine what type of tester
//  command, reads any additional data from the socket and sets up any
//  data structures. Finally calls the appropriate functions passing in any
//  data structures needed.
//
EVXAStatus CommandNotification::respond(int cb_sock_id, void *data)
{ 
    int sock_id = cb_sock_id;
    IPC_MSG *ipc_msg;
    DSP_HDR *hdr;
    STS sts;
    BOOL allocated = NO;
    { 
	EvxaMutex mutexLock(cnMutex);

	//printf("sock_id passed in = %d\n",sock_id);
	//printf("sock_id stored    = %d\n",command_data->sipc_notify->sid());

	clearStatus();
    
	ipc_msg = (IPC_MSG *)data;
    
	//read the DSP_HDR and call the appropriate redefined virtual functions
	if (ipc_msg == NULL)
	{
	    // Verify there is still data on the socket now that we hold the mutex:
	    {
		fd_set readfds;
		FD_ZERO(&readfds);
		FD_SET(cb_sock_id, &readfds);

		struct timeval tv;
		tv.tv_sec = tv.tv_usec = 0;

		int selectRet = 0;
		// TEMP_FAILURE_RETRY will retry the select if it got an EINTR due to a signal/etc
		TEMP_FAILURE_RETRY(selectRet = select(cb_sock_id+1, &readfds, 0, 0, &tv));
		if (selectRet < 0)
		    return EVXA::OK;

		if (!FD_ISSET(cb_sock_id, &readfds))
		    return EVXA::OK;
	    }
    
	    ipc_msg = new IPC_MSG();
	    hdr = new DSP_HDR;
	    allocated = YES;
	    // LTXun20865 - daj - Use the socket that matches the socket id
	    //  that was passed in.
	    ipc_msg->read_msg(s_sipc_notify[sock_id],*hdr,sts);
	    if (!sts.ok())
	    {
		command_data->status.set(EVXA::CONNECTION_RESET,"Nicif Connection Broken, %s\n",sts.msg());
		delete ipc_msg;
		delete hdr;
		return (getStatus());
        
	    }
	}
	else
	    hdr = ipc_msg->rhdr();

	// LTXun20865 - daj - If we're responding to a different socket, just
	//  flush the socket using gobble_data.
	if (command_data->sipc_notify->sid() != sock_id)
	{
            ipc_msg->gobble_data(sts);
            return (getStatus());
	}
    }
    switch(hdr->cmd)
    {
    case CMD_RECIPE_AVAILABLE_NOTIFICATION:
	{
	    char *recipe_text = NULL;
	    bool result = false;
	    {	
		EvxaMutex mutexLock(cnMutex);
		sts.clear();
		int rsize = 0;
		ipc_msg->read_data(&rsize, sizeof(rsize), sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error reading rsize in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
		recipe_text = new char[rsize + 4];
		memset (recipe_text, 0, rsize+4);

		if (rsize > 0) {
		    sts.clear();
		    ipc_msg->read_lstr_buff(recipe_text, rsize + 4,sts);
		    if (!sts.ok()) {
			command_data->status.set(EVXA::BAD_STATUS,"Error reading recipe for CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
			//clean up
			if (allocated && ipc_msg)
			    delete ipc_msg;
			if (allocated && hdr)
			    delete hdr;
			allocated = NO;
			return  (getStatus());
		    }
		}
		sts.clear();
		ipc_msg->close_read(sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error close_read in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
		// send reply back
		sts.clear();
		ipc_msg->reply(STS_OK, sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error reply in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
	    }

	    // call the function
	    RecipeDecodeAvailable(recipe_text, result);

	    // special case, Need to send reply back to nicif.
	    {
		EvxaMutex mutexLock(cnMutex);
		// send the result back
		sts.clear();
		ipc_msg->write_data(&result, sizeof(result), sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error write result in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
		sts.clear();
		ipc_msg->close_write(sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error close_write in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}	
		if (recipe_text) {
		    delete []recipe_text;
		    recipe_text = NULL;
		}
	    }	
	}
	break;
    case CMD_RECIPE_DECODE_NOTIFICATION:
	{
	    char *recipe_text = NULL;
	    {	
		EvxaMutex mutexLock(cnMutex);
		sts.clear();
		int rsize = 0;
		ipc_msg->read_data(&rsize, sizeof(rsize), sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error reading rsize in CMD_RECIPE_DECODE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
		recipe_text = new char[rsize + 4];
		memset (recipe_text, 0, rsize+4);

		if (rsize > 0) {
		    sts.clear();
		    ipc_msg->read_lstr_buff(recipe_text, rsize + 4,sts);
		    if (!sts.ok()) {
			command_data->status.set(EVXA::BAD_STATUS,"Error reading recipe for CMD_RECIPE_DECODE_NOTIFICATION: %s\n",sts.msg());
			//clean up
			if (allocated && ipc_msg)
			    delete ipc_msg;
			if (allocated && hdr)
			    delete hdr;
			allocated = NO;
			return  (getStatus());
		    }
		}
		sts.clear();
		ipc_msg->close_read(sts); // don't check status after close_read.
	    }

	    // call the function
	    RecipeDecode(recipe_text);

	    {
		EvxaMutex mutexLock(cnMutex);
		if (recipe_text) {
		    delete []recipe_text;
		    recipe_text = NULL;
		}
	    }	
	}
	break;
    case CMD_RECIPE_STATUS_NOTIFICATION:
	{
	    EVX_RECIPE_PARSE_STATUS recipe_status = EVX_RECIPE_PARSE_FAIL;
	    {	
		EvxaMutex mutexLock(cnMutex);
		sts.clear();
		ipc_msg->read_data(&recipe_status, sizeof(recipe_status), sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error reading rsize in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
		sts.clear();
		ipc_msg->close_read(sts);
		if (!sts.ok()) {
		    command_data->status.set(EVXA::BAD_STATUS,"Error close_read in CMD_RECIPE_AVAILABLE_NOTIFICATION: %s\n",sts.msg());
		    //clean up
		    if (allocated && ipc_msg)
			delete ipc_msg;
		    if (allocated && hdr)
			delete hdr;	
		    allocated = NO;
		    return (getStatus());
		}
	    }

	    // call the function
	    RecipeStatus(recipe_status);
	}
	break;
    default:
	{ 
	    EvxaMutex mutexLock(cnMutex);
	    command_data->status.set(EVXA::UNKNOWN_COMMAND,"CommandNotification: Unknown command: %d\n",hdr->cmd);
	    //clean up
        }
	break;
    }	

    EvxaMutex mutexLock(cnMutex);
    //clean up
    if (allocated && ipc_msg)
	delete ipc_msg;
    if (allocated && hdr)
	delete hdr;

    return (getStatus()); 
}

//-h- int CommandNotification::getStatus() const
// 
//  Return the status code
//
EVXAStatus CommandNotification::getStatus() const
{ 
    EvxaMutex mutexLock(cnMutex);
    return(command_data->status.code());
}


//-h- const char *CommandNotification::getStatusBuffer() const
//
//  Return the status buffer
//
const char *CommandNotification::getStatusBuffer() const
{ 
    EvxaMutex mutexLock(cnMutex);
    return(command_data->status.buffer());
}


//-h- int CommandNotification::clearStatus() 
//
//  Clear the status and return the status code
//
EVXAStatus CommandNotification::clearStatus()
{ 
    EvxaMutex mutexLock(cnMutex);
    command_data->status.force(EVXA::OK, "\0");
    return (command_data->status.code());

}

//-h- const char *CommandNotification::getRecipeParseStatusName(EVX_RECIPE_PARSE_STATUS state)
// 
//       state - The EVX recipe status whose name is to be returned
//
// Returns the name corresponding to the EVX_RECIPE_PARSE_STATUS enum type.
//
const char *CommandNotification::getRecipeParseStatusName(EVX_RECIPE_PARSE_STATUS state)
{ 
    EvxaMutex mutexLock(cnMutex);
    int array_size = sizeof (RecipeParseStatusNames) / sizeof (RecipeParseStatusNames[0]);
    return (state < array_size ? RecipeParseStatusNames[state] : RecipeParseStatusNames[array_size - 1]);

}


// DEFAULT VIRTUAL MEMBER FUNCTIONS

void CommandNotification::RecipeDecodeAvailable(const char *recipe_text, bool &result)
{
    result = false;
    // Don't unregister because nicif is waiting for reply from this.
}

void CommandNotification::RecipeDecode(const char *recipe_text)
{
    unregisterNotification(EVX_CMD_RECIPE_DECODE);
}

void CommandNotification::RecipeStatus(const EVX_RECIPE_PARSE_STATUS recipe_status)
{
    unregisterNotification(EVX_CMD_RECIPE_STATUS);
}
