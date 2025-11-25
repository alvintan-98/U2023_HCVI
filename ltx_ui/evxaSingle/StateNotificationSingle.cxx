////////////////////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Shah Alam
// StateNotificationSingle.cxx
//
//  StateNotificationSingle class. This is part of the Envision++
//  Access Library. This class is used to register for state notifications.
//  This class must be sub-classed and the virtual methods corresponding to
//  the state notifications must be redefined. When a state notification
//  is generated, the corresponding virtual method get called.
//
// History
// -------
// 2002-07-23  phu    LTXun19034 -#include "EVXAHelper.hxx" Added EVX_ENVISION_UNLOADED
// 2002-05-07  daj    LTXun20865 - Added static members to keep track of
//                    StateNotificationSingle sockets so that during a load with
//                    the wait flag, the sockets for other StateNotificationSingle
//                    instances can be emptied, removing the possibility of
//                    filling up those other sockets with load time state
//                    notifications.
//
// 2006-05-05  msh    SPR:107531 - Added flag to StateNotificationImplSingle::closeNotification
//                    to enable updating status string. The flag defaults to true
//                    to be transparent to existing usage. It is set to false when
//                    closeNotification is called by the destructor. The reason for
//                    this change is because updating the string causes the underlying
//                    HString class to allocate memory. When this occurs during a
//                    signal handler event and particularly when the process is
//                    terminating an intermittant SEGV is generated. Memory allocation
//                    is not safe during signal handler processing.
// 2009-10-09  REP    SPR126887. Added initializer to initialize static members
//                    (s_notify_sids and s_sipc_notify) of StateNotificationImplSingle.
//                    The use of "new" does not provide initialized memory.
// 2010-05-14 tasatrya SPR129113. Add functionality to EVXA needed to support 
//                    OIC in Unison 1.0.
///////////////////////////////////////////////////////////////////////////////////

// LTXun20865 - daj - Pick up OPEN_MAX.


#include "StateNotificationSingle.hxx"
#include "ConnectionImplSingle.hxx"
#include "EVXAInternalStatusSingle.hxx"
#include "include/cmds.h"
#include "mtplib/envif_client.hxx"
#include "mtplib/mtp_client.hxx"
#include "../evxa/cached_state_info.hxx"
#include <sys/types.h>
#include <fcntl.h>

using namespace cached_state;

// SPR126887 - Russ P. Initialize static class members. Cannot rely on new giving initialized memory
namespace {
  fd_set *localfdSet; // Pointers to work with inside private namespace
  SOCK_IPC **localSipcNotify;
  class Initializer // Class to cause initialization when loaded
  {
  public:
    Initializer(void) { // Allocate and clear out memory
      unsigned int i;
      localfdSet = new fd_set;
      localSipcNotify = new SOCK_IPC *[OPEN_MAX];
      FD_ZERO(localfdSet);
      for (i = 0;i < OPEN_MAX;i++)
	localSipcNotify[i] = NULL;
    }
  };
  static Initializer fdInit;
}
    

//class StateNotificationImplSingle
class StateNotificationImplSingle
{
    
private:
  
    StateNotificationImplSingle(); 
    StateNotificationImplSingle(const StateNotificationImplSingle &); 
    StateNotificationImplSingle & operator=(const StateNotificationImplSingle &); 

public: 

    //StateNotificationImplSingle(SOCK_IPC *sock_ipc, const int head_num)
    StateNotificationImplSingle(const TestheadConnectionSingle testhead)
        : thc(new TestheadConnectionSingle(testhead)),
          sipc_head(thc->d_impl->socket()),
          head(thc->getHead()),
          thc_notification_index(-1),
	  m_deallocated(NO),
	  m_site(NULL),
	  m_serial(NULL),
	  m_sw_bin(NULL),
	  m_hw_bin(NULL),
	  m_pass(NULL),
	  m_value(NULL)
        {
        openSocket();
        
        // Create the envif client.
        envif_data = new envif_client(testhead.d_impl->socket(),
                                      testhead.getHead(), status.sts());
        if (!status.ok())
            {
            status.set(EVXA::BAD_STATUS,
                       "envif_client setup for object/expression notification unsuccessful: %s",
                       status.sts().msg());
            delete envif_data;
            envif_data = 0;
            }
    }

    ~StateNotificationImplSingle()
    {
        closeNotification(false); // SPR:107531 no status update on destruction
        delete sipc_notify;
        
        delete envif_data;
	delete thc;

	deleteRunDoneData();

	if (m_value) {
	  delete []m_value;
	  m_value = NULL;
	}
    }

    void deleteRunDoneData()
    {
	// The members below are deleted in the virtual functions
	// but the pointers are not NULLed.
	// the variable deallocated is used to determine if the members
	// need to be deleted.
	if(NO == m_deallocated)
	{
	    if (m_site) {
		delete []m_site;
		m_site = NULL;
	    }
	    if (m_serial) {
		delete []m_serial;
		m_serial = NULL;
	    }
	    if (m_sw_bin) {
		delete []m_sw_bin;
		m_sw_bin = NULL;
	    }
	    if (m_hw_bin) {
		delete []m_hw_bin;
		m_hw_bin = NULL;
	    }
	    if (m_pass) {
		delete []m_pass;
		m_pass = NULL;
	    }
	}
    }

    void openSocket();
    // SPR:107531 add flag to enable status string update
    void closeNotification(bool update_status = true);
    EVXAStatus reconnectNotification(int numTrys = 1, int interval = 0);

    // LTXun20865 - daj - Static array of notification socket pointers.
    //  This is array of pointers is not replacing the instance data,
    //  spic_notify, mostly to minimize the changes for this fix.  The
    //  methods that currently use the instance data, continue to use it.
    //  This new array simply keeps track of that instance data so it can
    //  be accessed from another instance when needed.
    static SOCK_IPC **s_sipc_notify;

    // LTXun20865 - daj - Static fd_set for all open notification sockets.
    static fd_set *s_notify_sids;

    SOCK_IPC *sipc_notify; //new sock_ipc for State Notification
    TestheadConnectionSingle *thc;  //copy of the TestheadConnectionSingle
    SOCK_IPC *sipc_head;            //from TestheadConnection
    int head;                       //from TestheadConnection
    EVXAInternalStatusSingle status;      //Internal status
    WORD notify_id;                 //Notification ID for communication with nicif
    envif_client *envif_data;       //connection to envif
    int thc_notification_index;

    // variables needed in StateNotificationSingle
    BOOL m_deallocated;
    int *m_site;
    int *m_serial;
    int *m_sw_bin;
    int *m_hw_bin;
    int *m_pass;
    char *m_value;

};//class StateNotificationImplSingle

// LTXun20865 - daj - Initialize static member data.
// SPR126887 - Russ P. Initialize with pre-cleared structures
SOCK_IPC **StateNotificationImplSingle::s_sipc_notify = localSipcNotify;
fd_set *StateNotificationImplSingle::s_notify_sids = localfdSet;


void StateNotificationImplSingle::openSocket()
    {

    STS sts;
    IPC_MSG msg;
    
    //set up the new socket
    sts.clear();
    status.clear();

    sipc_notify = new SOCK_IPC ((char *)thc->getName(),eNicif,sts);

    // LTXun20865 - daj - Save the pointer to the static array at the
    //  index of its socket id and then set the bit for that socket id
    //  in the static fd_set.
    s_sipc_notify[sipc_notify->sid()] = sipc_notify;
    FD_SET(sipc_notify->sid(), s_notify_sids);

    if (!sts.ok())
    {
    status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
    return;
    }

    //send command to NICIF to register for notification 
    msg.write_cmd(sipc_notify,DEV_NICIF,CMD_NEW_STATE_NOTIFICATION,head,DSP_OK,sts);
    if (!sts.ok())
    {
    status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
    return;
    }
    
    //now read the reply for the socket connection
    msg.read_reply(CMD_R_NEW_STATE_NOTIFICATION,sts);
    if (!sts.ok())
        {
        status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
        return;
        }

    //read the status of the command
    BOOL bool_val;
    msg.read(bool_val,sts);
    if (!sts.ok())
        {
        status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
        return;
        }
     
    if (bool_val)
        {
        status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED, "Initial State Notification registration  unsuccessful\n");   
        notify_id = 0;
        return;
        }
    else
        {
        msg.read(notify_id,sts);
        if (!sts.ok())
            {
            status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
            notify_id = 0;
            return;
            }    
        }

    msg.close_read(sts);
    if (!sts.ok())
        {
        status.set(EVXA::NOTIFICATION_REGISTRATION_FAILED,sts.msg());
        }

    // Have the testhead connection hold a pointer to this socket so
    //  restarts can be handled, and save the index so the connection
    //  can drop the socket later.
    thc_notification_index = thc->d_impl->holdNotificationSocket(sipc_notify);

    return;
    }


//-h- StateNotificationImplSingle::reconnectNotification()
//
//
//  Reestablishes socket connection to NICIF
//
EVXAStatus StateNotificationImplSingle::reconnectNotification(int numTrys,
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
            FD_CLR(oldSid, s_notify_sids);
            FD_SET(newSid, s_notify_sids);
            }
        }

    return stat;
    }


//-h- StateNotificationImplSingle::closeNotification()
//
//
//  Sends the command CMD_CLOSE_STATE_NOTIFICATION to NICIF.
//
void StateNotificationImplSingle::closeNotification(bool update_status)
    {
    STS sts;
    IPC_MSG msg;

    
    //send command to NICIF to close connection for notification using the 1st socket
    msg.write_msg(sipc_head,DEV_NICIF,CMD_CLOSE_STATE_NOTIFICATION,head,DSP_OK,sts);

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
    msg.read_reply(CMD_R_CLOSE_STATE_NOTIFICATION,sts);
    if (!sts.ok() && update_status)
    {
    status.set(EVXA::KILL_FAILED,"Error replying to CMD_R_CLOSE_STATE_NOTIFICATION: %s",sts.msg());
    return;
    }

    //read the status of the command
    BOOL bool_val = FALSE;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok() && update_status)
    {
    status.set(EVXA::KILL_FAILED,"Error reading status of CMD_CLOSE_STATE_NOTIFICATION: %s",sts.msg());
    return;
    }
     

    if (bool_val && update_status)
    {
    status.set(EVXA::KILL_FAILED,"State Notification close request unsuccessful");
    return;
    }
     
    msg.close_read(sts);

    thc->d_impl->dropNotificationSocket(thc_notification_index);

    // LTXun20865 - daj - Update the static info.
    s_sipc_notify[sipc_notify->sid()] = 0;
    FD_CLR(sipc_notify->sid(), s_notify_sids);
    
    return;

    }



//-h- StateNotificationSingle::StateNotificationSingle(const TestheadConnection &testheadcxn) 
//
//  Constructor. Creates another socket connection for State Notification.
//  Sends the command CMD_NEW_STATE_NOTIFICATION to nicif to set up
//  the notification for this process.
//

StateNotificationSingle::StateNotificationSingle(const TestheadConnectionSingle &thc)
    : notify_data(new StateNotificationImplSingle(thc))
    {
    }



//-h- StateNotificationSingle::~StateNotificationSingle()
//
// Destructor
//
StateNotificationSingle::~StateNotificationSingle()
    {
    delete (notify_data);

    }


//-h- int StateNotificationSingle::getSocketId(void) const
//
//  Returns the State Notification socket id
//
int StateNotificationSingle::getSocketId(void) const
    {

    if (notify_data)
    return (notify_data->sipc_notify->sid());
    else
    return -1;

    }

//-h- int *StateNotificationSingle::getAllSocketIds(void) const
//
//  Returns the static fd_set which is set with all of the active
//       state notification socket ids.
//
fd_set *StateNotificationSingle::getAllSocketIds(void) const
{
    if (notify_data)
        return notify_data->s_notify_sids;
    else
    return 0;
}

//-h-  TestheadConnectionSingle *StateNotificationSingle::getTestheadConnection() const
//
//  Returns the TestheadConnectionSingle 
//
TestheadConnectionSingle *StateNotificationSingle::getTestheadConnection(void) const
    {

    if (notify_data)
    return ((TestheadConnectionSingle *)notify_data->thc);
    else
    return NULL;

    }

//-h- EVXAStatus ::unregisterNotification (const int array_size, const EVX_STATE evx_state[])
//
//
//  Sends the command CMD_DELETE_STATE_NOTIFICATION to NICIF along with the
//  EVX_STATE as data. 
//
EVXAStatus StateNotificationSingle::unregisterNotification(const int array_size, const EVX_STATE evx_state[])
    {
    STS sts;
    IPC_MSG msg;

    clearStatus();
    //send command to NICIF to unregister for notification using the 1st socket
    msg.write_msg(notify_data->sipc_head,DEV_NICIF,CMD_DELETE_STATE_NOTIFICATION,notify_data->head,DSP_OK,sts);

    //write the notification id
    sts.clear();
    msg.write(notify_data->notify_id,sts);
    if (!sts.ok())
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"Error writing notify_id: %s",sts.msg());
    return (getStatus());
    }

    //write the array size
    sts.clear();
    msg.write(array_size,sts);
    if (!sts.ok())
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"Error writing array_size: %s",sts.msg());
    return (getStatus());
    }

    //write the states
    msg.write_data((EVX_STATE *)evx_state,array_size*sizeof(EVX_STATE),sts);
    if (!sts.ok())
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"Error writing EVX_STATE: %s",sts.msg());
    return (getStatus());
    }

    msg.close_write(sts);
    
    //now read the reply for the socket connection
    sts.clear();
    msg.read_reply(CMD_R_DELETE_STATE_NOTIFICATION,sts);
    if (!sts.ok())
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"Error replying to CMD_R_DELETE_STATE_NOTIFICATION: %s",sts.msg());
    return (getStatus());
    }

    //read the status of the command
    BOOL bool_val;
    sts.clear();
    msg.read(bool_val,sts);
    if (!sts.ok())
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"Error reading status of CMD_DELETE_STATE_NOTIFICATION: %s",sts.msg());
    return (getStatus());
    }
     

    if (bool_val)
    {
    notify_data->status.set(EVXA::NOTIFICATION_UNREGISTRATION_FAILED,"State Notification unregistration  unsuccessful");
    return (getStatus());
    }
     
    msg.close_read(sts);
    return (getStatus());

    }

//-h- EVXAStatus ::unregisterNotification (const EVX_STATE evx_state)
//
//
//  Sends the command CMD_DELETE_STATE_NOTIFICATION to NICIF along with the
//  EVX_STATE as data. Calls the overloaded unregisterNotification().
//
EVXAStatus StateNotificationSingle::unregisterNotification(const EVX_STATE evx_state)
    {

    unregisterNotification(1,&evx_state);
    return (getStatus());
    }
  

//-h- StateNotificationSingle::reconnectNotification()
//
//
//  Reestablishes socket connection to NICIF
//
EVXAStatus StateNotificationSingle::reconnectNotification(int numTrys,int interval)
    {
    return(notify_data->reconnectNotification(numTrys,interval));
    }

//-h- EVXAStatus StateNotificationSingle::respond(int sock_id, void *data) 
//
//
//  This function is called from the application's select() loop.
//  First verifies that the sid is the notification socket.Then reads from
//  the socket, looks inside the DSP_MSG to determine what type of tester
//  state change, reads any additional data from the socket and sets up any
//  data structures. Finally calls the appropriate functions passing in any
//  data structures needed.
//
EVXAStatus StateNotificationSingle::respond(int sock_id, void *data)
    {
#if defined (NEVER)
	// For SPR 138613 I added a lock mechanism so only 1 thread can access a function at a time.
	// The root cause of the issue in this function was the end of test variables 
	// (site, serial, hw_bin, sw_bin, pass) were static and being shared across threads
	// and modules.  That is fixed and we don't need the Lock.
	// I'm keeping the Lock code here so we have a reference of how to use it
	// if we need it in the future.
    int l_module = getTestheadConnection()->d_impl->m_Id;
    evxaSemaphoreCtrl *l_semCtrl = ImaTesterConnections::getInstance()->GetSemaphoreModuleControl(l_module);
    evxaLockThread Lock(*l_semCtrl, 3600000);
#endif 

    IPC_MSG *ipc_msg;
    DSP_HDR *hdr;
    STS sts;
    char text_msg[BUFSIZ] = "";
    EVX_PROGRAM_STATE prog_state;
    EVX_DLOG_STATE    dlog_state;
    int array_size;
    int id = 0;
    int length = 0;
    unsigned int dsp_status = 0;
    BOOL allocated = NO;
    XClientMessageEvent msg;
    int name_specified       = FALSE;
    int value_specified      = FALSE; 
    char object_name[BUFSIZ] = "";
    char expr_name[BUFSIZ]   = "";
    char new_value[BUFSIZ]   = "";
    int expr_site            = 0; 
    static int connected_nicif=0;
    
    //printf("sock_id passed in = %d\n",sock_id);
    //printf("sock_id stored    = %d\n",notify_data->sipc_notify->sid());

    clearStatus();
    
    ipc_msg = (IPC_MSG *)data;
    
    //read the DSP_HDR and call the appropriate redefined virtual functions
    if (ipc_msg == NULL)
    {
    ipc_msg = new IPC_MSG();
    hdr = new DSP_HDR;
    allocated = YES;
        // LTXun20865 - daj - Use the socket that matches the socket id
        //  that was passed in.
    ipc_msg->read_msg(notify_data->s_sipc_notify[sock_id],*hdr,sts);
    if (!sts.ok())
        {
            if(connected_nicif == 0)
                {
                connected_nicif = 1;
                cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().restartTester();
                restartTester();
                }
        notify_data->status.set(EVXA::CONNECTION_RESET,"Nicif Connection Broken, %s\n",sts.msg());
        delete ipc_msg;
        delete hdr;
        return (getStatus());
        
        }
    }
    else
    hdr = ipc_msg->rhdr();

    // LTXun20865 - daj - If we're responding to a different socket, just
    //  flush the socket using gobble_data.
    if (notify_data->sipc_notify->sid() != sock_id)
    {
            ipc_msg->gobble_data(sts);
            return (getStatus());
    }

    switch(hdr->cmd)
    {
    case CMD_PROG_CHANGE:
        //read the exact nature of change
        sts.clear();
        ipc_msg->read_data(&prog_state,sizeof(prog_state),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the state in CMD_PROG_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return (getStatus());
        }
    
        //read the program name
        sts.clear();
        ipc_msg->read_lstr_buff((char *)text_msg,BUFSIZ,sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the text msg in CMD_PROG_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
        }
            
        ipc_msg->close_read(sts);

        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().programChange(prog_state, text_msg);
        //call the virtual function
        programChange(prog_state,text_msg);
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().programChangeDone(prog_state);
        break;
        case CMD_MODVAR_CHANGE:
            //read in the id and new value
            sts.clear();
            ipc_msg->read_data(&id, sizeof(int), sts);
            if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the id of the new mod var in CMD_EXPR_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                return  (getStatus());
        }
            ipc_msg->read_data(&length, sizeof(int), sts);
            if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the length of new mod var in CMD_EXPR_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                return  (getStatus());
        }
            if (length > 0)
                {
		if (notify_data->m_value != NULL)
		    {
		    delete []notify_data->m_value;
		    notify_data->m_value = NULL;
		    }
                notify_data->m_value = new char[length + 1];
                ipc_msg->read_data(notify_data->m_value, length + 1, sts);
                if (!sts.ok())
                    {
                    notify_data->status.set(EVXA::BAD_STATUS,"Error reading the new modvar name in CMD_EXPR_CHANGE, %s\n",sts.msg());
                    //clean up
                    if (allocated && ipc_msg)
                        delete ipc_msg;
                    if (allocated && hdr)
                        delete hdr;
                    return  (getStatus());
                    }
                }
            ipc_msg->close_read(sts);

            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().modVarChange(id, notify_data->m_value);
            //call the virtual function
            modVarChange(id, notify_data->m_value);
            //cleanup
            if (notify_data->m_value) {
                delete [] notify_data->m_value;
		notify_data->m_value = NULL;
	    }
            break;
    case CMD_PROG_RUN_DONE:
        //read the array size
        sts.clear();
        ipc_msg->read(array_size,sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading array size in CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
 	notify_data->deleteRunDoneData();
        notify_data->m_site    = new int[array_size];
        notify_data->m_serial  = new int[array_size];
        notify_data->m_sw_bin  = new int[array_size];
        notify_data->m_hw_bin  = new int[array_size];
        notify_data->m_pass    = new int[array_size];
    
        //read arrays of site#, serial#, bin#, pass
        sts.clear();
        ipc_msg->read_data(notify_data->m_site,array_size*sizeof(int),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading site in CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        
        ipc_msg->read_data(notify_data->m_serial,array_size*sizeof(int),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading serial in  CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        
        ipc_msg->read_data(notify_data->m_sw_bin,array_size*sizeof(int),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading sw_bin in  CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        
        ipc_msg->read_data(notify_data->m_hw_bin,array_size*sizeof(int),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading hw_bin in  CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        
        ipc_msg->read_data(notify_data->m_pass,array_size*sizeof(int),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading pass in  CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        ipc_msg->read(dsp_status,sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading dsp_status in CMD_PROG_RUN_DONE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                notify_data->m_deallocated = NO;
                return  (getStatus());
        }
        
        ipc_msg->close_read(sts);

            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().programRunDone();
        //call the virtual function
            programRunDone(array_size,notify_data->m_site,notify_data->m_serial,notify_data->m_sw_bin,notify_data->m_hw_bin,notify_data->m_pass,dsp_status);
            notify_data->m_deallocated = YES;
 	    notify_data->m_site = notify_data->m_serial = notify_data->m_sw_bin = notify_data->m_hw_bin = notify_data->m_pass = NULL;
           break;
    case CMD_STREAM_CHANGE:
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().streamChange();
        //no data, call the virtual function
        streamChange();
        break;
    case CMD_RESET:
        //nicif is exiting try to reconnect
        // printf("StateNotificationSingle: Connection lost to nicif,  Trying To Reconnect...\n");
//      if ((notify_data->reconnectNotification(20,5) == EVXA::OK)
//             && ((getTestheadConnection()->reconnect(20,5)) == EVXA::OK))
//             printf("StateNotificationSingle: Successfully Reconnected.\n");
//      else
//             printf("StateNotificationSingle: Reconnection Failed.\n");
        
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().restartTester();
        //no data, call the virtual function
        restartTester();
        break;
    case CMD_TC_BOOTING:
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().tcBooting();
        //no data, call the virtual function
        tcBooting();
        break;
    case CMD_TESTER_READY:
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().testerReady();
        //no data, call the virtual function
        testerReady();
        break;
    case CMD_DLOG_CHANGE:
        //read the exact nature of change
        sts.clear();
        ipc_msg->read_data(&dlog_state,sizeof(dlog_state),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading state in CMD_DLOG_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                return  (getStatus());
        }
        ipc_msg->close_read(sts);

        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().dlogChange(dlog_state);
        //call the virtual function
        dlogChange(dlog_state);
        break;
    case CMD_OBJECT_CHANGE:
            //read the exact nature of change
        sts.clear();
        ipc_msg->read_data(&msg,sizeof(msg),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading state in CMD_OBJECT_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                return  (getStatus());
        }
        ipc_msg->close_read(sts);

        //cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().objectChange(msg);
        //call the virtual function
        objectChange(msg);
        break;
    case CMD_EXPR_CHANGE:
            // Reset data
            name_specified  = FALSE;
            value_specified = FALSE;
            bzero(expr_name, BUFSIZ);
            bzero(new_value, BUFSIZ);
            
            //read the expression object name
        sts.clear();
        ipc_msg->read_lstr_buff((char *)object_name,BUFSIZ,sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the object_name in CMD_EXPR_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                return  (getStatus());
        }

            // read the flag for expression name
            sts.clear();
            ipc_msg->read(name_specified, sts);
            if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading data flag in CMD_EXPR_CHANGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
                 return  (getStatus());
        }

            if ( name_specified == TRUE )
                {
                sts.clear();
                ipc_msg->read_lstr_buff((char *)expr_name,BUFSIZ,sts);
                if (!sts.ok())
                    {
                    notify_data->status.set(EVXA::BAD_STATUS,"Error reading the expr_name in CMD_EXPR_CHANGE, %s\n",sts.msg());
                    //clean up
                        if (allocated && ipc_msg)
                            delete ipc_msg;
                        if (allocated && hdr)
                            delete hdr;
                        return  (getStatus());
                    }
                
                // read the flag for expression data
                sts.clear();
                ipc_msg->read(value_specified, sts);
                if (!sts.ok())
            {
                    notify_data->status.set(EVXA::BAD_STATUS,"Error reading data flag in CMD_EXPR_CHANGE, %s\n",sts.msg());
                    //clean up
                    if (allocated && ipc_msg)
                        delete ipc_msg;
                    if (allocated && hdr)
                        delete hdr;
                     return  (getStatus());
                    }
                
                if (value_specified == TRUE)
                    {
                    sts.clear();
                    ipc_msg->read_lstr_buff((char *)new_value,BUFSIZ,sts);
                    if (!sts.ok())
                {
                        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the new_value in CMD_EXPR_CHANGE, %s\n",sts.msg());
                        //clean up
                        if (allocated && ipc_msg)
                            delete ipc_msg;
                        if (allocated && hdr)
                            delete hdr;
                        return  (getStatus());
                        }
                    }
                
                // read the site number
                sts.clear();
                ipc_msg->read(expr_site, sts);
                if (!sts.ok())
            {
                    notify_data->status.set(EVXA::BAD_STATUS,"Error reading site in CMD_EXPR_CHANGE, %s\n",sts.msg());
                    //clean up
                    if (allocated && ipc_msg)
                        delete ipc_msg;
                    if (allocated && hdr)
                        delete hdr;
                     return  (getStatus());
                    }
                }
            
        ipc_msg->close_read(sts);
            
            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().expressionChange(object_name, name_specified ? expr_name : NULL, value_specified ? new_value : NULL, expr_site);
        //call the virtual function
            expressionChange(object_name);  /* Keep this, other tools might still rely on this note */
            expressionChange(object_name, name_specified ? expr_name : NULL, value_specified ? new_value : NULL, expr_site);
            
        break;

        case CMD_ALARM_CHANGE:
            {
            // Variables for alarm notification
            ALARM_TYPE type;
            EVX_ALARM_STATE state;
            EVXA_LONG time;
            int descLen;
    
        // Read the alarm info
            sts.clear();
        ipc_msg->read_data(&state, sizeof(EVX_ALARM_STATE), sts);
        if (!sts.ok())
                {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading EVX_ALARM_STATE: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
            delete ipc_msg;
            if (allocated && hdr)
            delete hdr;
            return  (getStatus());
                }
            
        sts.clear();
        ipc_msg->read_data(&type, sizeof(ALARM_TYPE), sts);
        if (!sts.ok())
                {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading ALARM_TYPE: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
            delete ipc_msg;
            if (allocated && hdr)
            delete hdr;
            return  (getStatus());
                }
            
        sts.clear();
        ipc_msg->read_data(&time, sizeof(EVXA_LONG), sts);
        if (!sts.ok())
                {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading alarm time: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
            delete ipc_msg;
            if (allocated && hdr)
            delete hdr;
            return  (getStatus());
                }  
            
        sts.clear();
        ipc_msg->read_data(&descLen, sizeof(int), sts);
        if (!sts.ok())
                {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading alarm description: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
            delete ipc_msg;
            if (allocated && hdr)
            delete hdr;
            return  (getStatus());
                }
            
        if (descLen > 0)
                {
        sts.clear();
        ipc_msg->read_data(text_msg, descLen, sts);
        text_msg[descLen] = '\0'; // just to make sure
        if (!sts.ok())
                    {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading alarm description %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
            delete ipc_msg;
            if (allocated && hdr)
            delete hdr;
            return  (getStatus());
                    }
                }
            
        // Done reading
        ipc_msg->close_read(sts);
            
            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().alarmChange(state, type, time, text_msg);
        // Now call the virtual function to handle this event
            alarmChange(state, type, time, text_msg);
            }
            
        break;
            
    case CMD_GEM_RUNNING:
        cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().gemRunning();
        //no data, call the virtual function
        gemRunning();
        break;

        case CMD_TESTER_STATE_CHANGE:
            {
            EVX_TESTER_STATE state;

            //read the nature of change
            sts.clear();
            ipc_msg->read_data(&state, sizeof(state),  sts);
            if (!sts.ok())
                {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading EVX_TESTER_STATE: %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
                }

            ipc_msg->close_read(sts);
            
            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().testerStateChange(state);
        //call the virtual function to handle this event
            testerStateChange(state);
            }
        break;

    case CMD_WAFER_CHANGE:
        {
            EVX_WAFER_STATE state;
        char wafer_id[BUFSIZ] = "";
            
            //read the exact changed state
            sts.clear();
            ipc_msg->read_data(&state, sizeof(state),  sts);
            if (!sts.ok())
                {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading EVX_WAFER_STATE: %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
                }
            
        //read the wafer id
        sts.clear();
        ipc_msg->read_lstr_buff(wafer_id,BUFSIZ,sts);
        if (!sts.ok())
                {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading wafer id for CMD_WAFER_CHANGE cmd: %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
                }
            
        ipc_msg->close_read(sts);

            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().waferChange(state, wafer_id);
        //call the virtual function
            waferChange(state, wafer_id);
            }
        break;
            
        case CMD_LOT_CHANGE:
            {
            EVX_LOT_STATE state;
            char lot_id[BUFSIZ] = "";

            //read the exact changed state
            sts.clear();
            ipc_msg->read_data(&state, sizeof(state),  sts);
            if (!sts.ok())
                {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading EVX_LOT_STATE: %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
                }
            
            //read the lot id
        sts.clear();
        ipc_msg->read_lstr_buff(lot_id,BUFSIZ,sts);
        if (!sts.ok())
                {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading lot id for CMD_LOT_CHANGE cmd: %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
                }
            
        ipc_msg->close_read(sts);

            cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().lotChange(state, lot_id);
        //call the virtual function
            lotChange(state, lot_id);
            }
        break;
        case CMD_SELECTED_SITES_CHANGE:
            {
            // get maxSite
            int mMaxSite = 0;
            ipc_msg->read(mMaxSite, sts);
            if (!sts.ok())
            {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading maxSite for CMD_SELECTED_SITES_CHANGE cmd: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
                delete ipc_msg;
            if (allocated && hdr)
                delete hdr;
            return  (getStatus());
            }
        
            //  get number of int's
            int num_ints = 0;
            ipc_msg->read(num_ints, sts);
            if (!sts.ok())
            {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading num_ints for CMD_SELECTED_SITES_CHANGE cmd: %s\n",sts.msg());
            //clean up
            if (allocated && ipc_msg)
                delete ipc_msg;
            if (allocated && hdr)
                delete hdr;
            return  (getStatus());
            }
        
            // get the OverallSelectedSitesList
            std::vector<int>mSelectedSitesList;
            int value = 0;
            for (int ii=0; ii<num_ints; ii++) {
            ipc_msg->read(value, sts);
            if (!sts.ok())
            {
                notify_data->status.set(EVXA::BAD_STATUS,"Error reading value %d for CMD_SELECTED_SITES_CHANGE cmd: %s\n",ii, sts.msg());
                //clean up
                if (allocated && ipc_msg)
                delete ipc_msg;
                if (allocated && hdr)
                delete hdr;
                return  (getStatus());
            }
            mSelectedSitesList.push_back(value);
            }
        
            // call the virtual function
            selectedSitesChange(mMaxSite, mSelectedSitesList);	    
            selectedSitesChangeWithModule(mMaxSite, mSelectedSitesList, 0);	    
            }
	    break;
    case CMD_LOADED_SITES_CHANGE:
		{
			// get maxSite
			int oMaxSite = 0;
			ipc_msg->read(oMaxSite, sts);
			if (!sts.ok())
			{
			notify_data->status.set(EVXA::BAD_STATUS,"Error reading maxSite for CMD_LOADED_SITES_CHANGE cmd: %s\n",sts.msg());
			//clean up
			if (allocated && ipc_msg)
				delete ipc_msg;
			if (allocated && hdr)
				delete hdr;
			return  (getStatus());
			}
		
			//  get number of int's
			int num_ints = 0;
			ipc_msg->read(num_ints, sts);
			if (!sts.ok())
			{
			notify_data->status.set(EVXA::BAD_STATUS,"Error reading num_ints for CMD_LOADED_SITES_CHANGE cmd: %s\n",sts.msg());
			//clean up
			if (allocated && ipc_msg)
				delete ipc_msg;
			if (allocated && hdr)
				delete hdr;
			return  (getStatus());
			}
		
			// get the OverallSelectedSitesList
			std::vector<int>mLoadedSitesList;
			int value = 0;
			for (int ii=0; ii<num_ints; ii++) {
			ipc_msg->read(value, sts);
			if (!sts.ok())
			{
				notify_data->status.set(EVXA::BAD_STATUS,"Error reading value %d for CMD_LOADED_SITES_CHANGE cmd: %s\n",ii, sts.msg());
				//clean up
				if (allocated && ipc_msg)
				delete ipc_msg;
				if (allocated && hdr)
				delete hdr;
				return  (getStatus());
			}
			mLoadedSitesList.push_back(value);
			}
		
			// call the virtual function
			loadedSitesChange(oMaxSite, mLoadedSitesList);	    
			loadedSitesChangeWithModule(oMaxSite, mLoadedSitesList, 0);	    
		}
		break;
    case CMD_TESTER_MESSAGE:
	{
        //read the exact nature of change
	EVX_TESTER_MESSAGE_TYPE msg_type;
        sts.clear();
        ipc_msg->read_data(&msg_type,sizeof(msg_type),sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the state in CMD_TESTER_MESSAGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return (getStatus());
        }
    
        //read the program name
        sts.clear();
        ipc_msg->read_lstr_buff((char *)text_msg,BUFSIZ,sts);
        if (!sts.ok())
        {
        notify_data->status.set(EVXA::BAD_STATUS,"Error reading the text msg in CMD_TESTER_MESSAGE, %s\n",sts.msg());
                //clean up
                if (allocated && ipc_msg)
                    delete ipc_msg;
                if (allocated && hdr)
                    delete hdr;
        return  (getStatus());
        }
            
        ipc_msg->close_read(sts);

        //call the virtual function
	testerMessage(msg_type,text_msg);
	}
        break;
        case CMD_EVTC_DISCONNECTED:
          cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().evtcDisconnected();
          //no data, call the virtual function
          evtcDisconnected();
          break;
        case CMD_EVTC_CONNECTED:
          cached_state_info_rw(getTestheadConnection()->d_impl->m_Id).data().evtcConnected();
          //no data, call the virtual function
          evtcConnected();
          break;   
    case CMD_DATALOG_CHANGE:
        {
            // read the DATALOG_STATE
            bool pass_result = true;
            EVX_DATALOG_STATE state;
            sts.clear();
            ipc_msg->read_data(&state, sizeof(state),  sts);
            if (!sts.ok()) {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading DATALOG_STATE for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
            pass_result = false;
            }

                // read size of datalogType
            int rsize = 0;
            sts.clear();
            ipc_msg->read_data(&rsize, sizeof(rsize), sts);
            if (!sts.ok()) {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading datalogType size for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                    //clean up
            pass_result = false;
            }

            char *datalogType = new char[rsize + 4];
            strcpy(datalogType, "");
            if (rsize > 0) {
            //read the datalogType
            sts.clear();
            ipc_msg->read_lstr_buff(datalogType,rsize + 4,sts);
            if (!sts.ok()) {
                notify_data->status.set(EVXA::BAD_STATUS,"Error reading datalogType for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                //clean up
                pass_result = false;
            }
            }
                            
                // read size of identifier
            int rsize1 = 0;
            sts.clear();
            ipc_msg->read_data(&rsize1, sizeof(rsize1), sts);
            if (!sts.ok()) {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading identifier size for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                    //clean up
            pass_result = false;
            }

            char *identifier = new char[rsize1 + 4];
            strcpy(identifier, "");
            if (rsize1 > 0) {
            //read the identifier msg
            sts.clear();
            ipc_msg->read_lstr_buff(identifier,rsize1 + 4,sts);
            if (!sts.ok()) {
                notify_data->status.set(EVXA::BAD_STATUS,"Error reading identifier for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                //clean up
                pass_result = false;
            }
            }
                
                // read size of interim
            int rsize2 = 0;
            sts.clear();
            ipc_msg->read_data(&rsize2, sizeof(rsize2), sts);
            if (!sts.ok()) {
            notify_data->status.set(EVXA::BAD_STATUS,"Error reading interim size for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                    //clean up
            pass_result = false;
            }

            char *interim = new char[rsize2 + 4];
            strcpy(interim, "");
            if (rsize2 > 0) {
            //read the identifier msg
            sts.clear();
            ipc_msg->read_lstr_buff(interim,rsize2 + 4,sts);
            if (!sts.ok()) {
                notify_data->status.set(EVXA::BAD_STATUS,"Error reading interim for CMD_DATALOG_CHANGE cmd: %s\n",sts.msg());
                //clean up
                pass_result = false;
            }
            }
                
            ipc_msg->close_read(sts);
            
            if (true == pass_result) {
            cached_state_info_rw().data().datalogChange();
            //call the virtual function
            datalogChange(state, datalogType, identifier, interim);
            }
            
            if (datalogType) {
            delete []datalogType;
            datalogType = NULL;
            }
            if (identifier) {
            delete []identifier;
            identifier = NULL;
            }
            if (interim) {
            delete []interim;
            interim = NULL;
            }
        }
          break;     
        default:
        {
        notify_data->status.set(EVXA::UNKNOWN_COMMAND,"StateNotificationSingle: Unknown command: %d\n",hdr->cmd);
            //clean up
            if (allocated && ipc_msg)
                delete ipc_msg;
            if (allocated && hdr)
                delete hdr;
            return (getStatus()); 
        }
        
    }

    //clean up
    if (allocated && ipc_msg)
    delete ipc_msg;
    if (allocated && hdr)
    delete hdr;
    
    return (getStatus()); 
    }


//-h- int StateNotificationSingle::getStatus() const
// 
//  Return the status code
//
EVXAStatus StateNotificationSingle::getStatus() const
    {

    return(notify_data->status.code());
    
    }


//-h- const char *StateNotificationSingle::getStatusBuffer() const
//
//  Return the status buffer
//
const char *StateNotificationSingle::getStatusBuffer() const
    {

    return(notify_data->status.buffer());

    }


//-h- int StateNotificationSingle::clearStatus() 
//
//  Clear the status and return the status code
//
EVXAStatus StateNotificationSingle::clearStatus()
    {

    notify_data->status.force(EVXA::OK, "\0");
    return (notify_data->status.code());

    }


//-h- ::programChange(const EVX_PROGRAM_STATE prog_state, const char *text_message)
//
//
//  Default virtual member function, turn off the state notification
//
void StateNotificationSingle::programChange(const EVX_PROGRAM_STATE prog_state, 
                      const char * /*text_message*/)
    {
       switch( prog_state )
       {
#ifdef UNUSED_CADENCE
          case EVX_PROGRAM_CAD:
             MTP_Client::SetSessionType( EVX_CADENCE_SESSION_TYPE );
             break;
#endif // UNUSED_CADENCE
          case EVX_PROGRAM_UTL:
             MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
             break;
          case EVX_PROGRAM_NONE:
          case EVX_PROGRAM_UNLOADED:
             MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
             break;
          default:
	     break;
       }

    //printf("Unregistering EVX_PROGRAM_CHANGE notification\n");
    unregisterNotification(EVX_PROGRAM_CHANGE);

    }


//-h- ::programRunDone(const int array_size, const int site[],
//             const int serial[], const int sw_bin[],
//             const int hw_bin[], const int pass[],
//                     const EVXA_ULONG dsp_status)
//
//
//  Default virtual member function, turn off the state notification
//
void StateNotificationSingle::programRunDone(const int /*array_size*/, int site[],
                       int serial[], int sw_bin[], int hw_bin[], int pass[], EVXA_ULONG /*dsp_status*/)
    {

    //printf("Unregistering EVX_PROGRAM_RUN_DONE notification\n");
    unregisterNotification(EVX_PROGRAM_RUN_DONE);

    // Reclaim any unused memory for the virtual calls.
    if (site)
    delete [] site;
    if (serial)
    delete [] serial;
    if (sw_bin)
    delete [] sw_bin;
    if (hw_bin)
    delete [] hw_bin;
    if (pass)
    delete [] pass;
    //yux: dereference
    site = serial = sw_bin = hw_bin = pass = NULL;
    }


//-h- StateNotificationSingle::tcBooting(void)
//
//
//  Default virtual member function, turn off the state notification
//
void StateNotificationSingle::tcBooting(void)
    {

    //printf("Unregistering EVX_TC_BOOTING notification\n");
    unregisterNotification(EVX_TC_BOOTING);

    }


//-h- StateNotificationSingle::testerReady(void)
//
//
//  Default virtual member function, turn off the state notification
//
void StateNotificationSingle::testerReady(void)
    {

    //printf("Unregistering EVX_TESTER_READY notification\n");
    unregisterNotification(EVX_TESTER_READY);

    }


//-h- StateNotificationSingle::gemRunning()
//
//    Default virtual member function, turn off the state notification
//
//
void StateNotificationSingle::gemRunning(void)
    {
    //printf("Unregistering EVX_GEM_RUNNING notification\n");
    unregisterNotification(EVX_GEM_RUNNING);
    }


//-h- StateNotificationSingle::alarmChange()
//
//    Default virtual member function, turn off the state notification
//
//
void StateNotificationSingle::alarmChange(const EVX_ALARM_STATE, const ALARM_TYPE, const EVXA_LONG, const char *)
    {
    //printf("Unregistering EVX_ALARM_CHANGE notification\n");
    unregisterNotification(EVX_ALARM_CHANGE); 
    }


//-h- StateNotificationSingle::testerStateChange()
//
//    Default virtual member function, turn off the state notification
//
//
void StateNotificationSingle::testerStateChange(const EVX_TESTER_STATE)
    {
    //printf("Unregistering EVX_TESTER_STATE_CHANGE notification\n");
    unregisterNotification(EVX_TESTER_STATE_CHANGE);
    }


//-h- StateNotificationSingle::waferChange()
//    Default virtual member function, turn off the state notification
//
void StateNotificationSingle::waferChange(const EVX_WAFER_STATE, const char *)
    {
    //printf("Unregistering EVX_WAFER_CHANGE notification\n");
    unregisterNotification(EVX_WAFER_CHANGE);
    }


//-h- StateNotificationSingle::lotChange()
//    Default virtual member function, turn off the state notification
//
void StateNotificationSingle::lotChange(const EVX_LOT_STATE, const char *)
    {
    //printf("Unregistering EVX_LOT_CHANGE notification\n");
    unregisterNotification(EVX_LOT_CHANGE);
    }

//-h- StateNotificationSingle::dlogChange(const EVX_DLOG_STATE state)
//
//
//  Default virtual member function, turn off the state notification
//  
void StateNotificationSingle::dlogChange(const EVX_DLOG_STATE /*state*/)
    {

    //printf("Unregistering EVX_DLOG_CHANGE notification\n");
    unregisterNotification(EVX_DLOG_CHANGE);

    }


//-h- StateNotificationSingle::streamChange(void) 
//
//
//  Default virtual member function, turn off the state notification
//
void StateNotificationSingle::streamChange(void)
    {

    //printf("Unregistering EVX_STREAM_CHANGE notification\n");
    unregisterNotification(EVX_STREAM_CHANGE);

    }

//-h- StateNotificationSingle::objectChange(const XClientMessageEvent xmsg)
//
//
//  Default virtual member function, do nothing
//
void StateNotificationSingle::objectChange(const XClientMessageEvent /*xmsg*/)
    {

    //do nothing
    
    }


//-h- StateNotificationSingle::expressionChange(const char *expr_obj_name=NULL)
//
//
//  Default virtual member function, do nothing
//
void StateNotificationSingle::expressionChange(const char* /* expr_obj_name */)
    {

    //do nothing
    
    }



//-h- StateNotificationSingle::expressionChange(const char *expr_obj_name,
//                                        const char *expr_name,
//                                        const char *expr_value)
//
//
//  Default virtual member function, do nothing
//
void StateNotificationSingle::expressionChange(const char *, const char *, const char *, int)
    {
    
    //do nothing

    }


//-h- StateNotificationSingle::restartTester(void)
//
//
//  Default virtual member function, do nothing
//
void StateNotificationSingle::restartTester(void)
    {

    //do nothing
    
    }

void StateNotificationSingle::evtcDisconnected(void)
    {
      // do nothing
    }

void StateNotificationSingle::evtcConnected(void)
    {
      // do nothing
    }

void StateNotificationSingle::modVarChange(const int, char *)
    {
    //do nothing
    }

void StateNotificationSingle::testerDisconnect()
    {
      // do nothing
    }

void StateNotificationSingle::siteEnable(unsigned int /*siteNumber*/)
    {
      // do nothing
    }

void StateNotificationSingle::siteDisable(unsigned int /*siteNumber*/)
    {
      // do nothing
    }

void StateNotificationSingle::sitesReady(unsigned int /*numberOfSites*/, unsigned int* /*sites*/)
    {
      // do nothing
    }

void StateNotificationSingle::deviceStart(unsigned int/* siteNumber*/)
    {
    //do nothing
    }


void StateNotificationSingle::deviceEnd(const DmdDeviceResultRecord& /*deviceResult*/)
    {
    //do nothing
    }

void StateNotificationSingle::selectedSitesChange(int /*nmaxSite*/, std::vector<int> /*MSelectedSitesList*/)
    {
    //do nothing
    }

void StateNotificationSingle::loadedSitesChange(int /*overallMaxSite*/, std::vector<int> /*MSelectedSitesList*/)
    {
    //do nothing
    }
void StateNotificationSingle::selectedSitesChangeWithModule(int /*overallMaxSite*/, std::vector<int> /*moduleSelectedSitesList*/, int /*iModule*/)
	{
		//do nothing
	}
void StateNotificationSingle::loadedSitesChangeWithModule(int /*overallMaxSite*/, std::vector<int> /*MSelectedSitesList*/, int /*iModule*/)
    {
	//do nothing
    }

void StateNotificationSingle::testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *text_msg)
    {
    //do nothing
    }

void StateNotificationSingle::datalogChange(const EVX_DATALOG_STATE state, const char *datalogType, const char *identifier, const char *interim)
    {
    //do nothing
    }
