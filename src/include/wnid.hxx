#ifndef WNID_HXX
#define WNID_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: wnid.hxx 

	Created: Ivy Chow   Feb.3, 1993

	Purpose: This file defines the class of EV_WNIDRec (window_notify id record)
             and its member functions. This record includes an id number which 
             is needed for all  production processes in an enVision session. This
             id number identify a production process, enable other production
             processes to communicate with it. Associate with each id number, 
             there are other data such as hostname or xdisplay string, port number
             or window id number and the type of the interface. These data are stored
             in the shared memory tr_sp->wnid_array. When an enVision production 
             process is spawned, it gets a id number from the shared memory, then 
             uses this id number and a port number to register or unregister a 
             4gl object. Every 4gl class has a window_notify object as its member, 
             whenever the 4gl object changes its vital data, it executes 
             window_notify object to send the information to registered processes.  
             The older version of window_notify only registers a X window id, now
             in this new revision, it maintains a list of production id and port
             number, and can accept a socket communication. Since the socket 
             descriptor is local to a process, a global link list of id-port-socket 
             map is maintained by a process whenever a window_notify object needs to send 
             a message through a socket mechanism.
		
 ***************************************************************************/

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sm_chrptr.hxx>

#include "pointer_typedefs.hxx"
// Following enum defines the type of enVision processes.
// This list is only temporary by now, will have more
// when the need is identified.
// Depend on the type, window_notify uses different ways to send its messages.
// Also, if ot wants to inform the operator pannel process, it can use this
// type to locate the operator pannel's communication channel.

enum  EV_WN_TYPE {
    EV_NO_PROCESS,      // Process exits
    EV_X_OT,            // OperatorTool
    EV_X_TOOL,          // Any X based tool
    EV_CNTRAL,          // Central process
    EV_FOREMAN,          // Foreman Ev_exec
    EV_EXTIF           // Any non X external interface
};

// This class is used for communication purposes
// tr_sp maintains an array of EV_WNIDRec, call wnid_array 
// wn_id is used by ControlNotify. Any process which is concerned 
// about some functions that are not 4gl objects related such as
// load a test program, save a test program, delete a test program,
// execute a test program is a control process. Examples of control process
// are the central, OperatorTool and Foreman.
// WindowNotify also sends message to registered control process. 
// A control process register with an object by register its wn_id.
// After a process called my_sender_id= ev_create_new_wnid(), this process
// becomes a control process. It is ready to receive control messages.
// If the control process is a X Tool, read Xlib ClientMessage to find the
// control message. 
// If the control process is a socket oriented process, read its socket.
// If the control process is a Foreman process, read the message queue.
// Use EV_WN_TYPE to determine the communication method.
// Control messages are defined in tr_typedefs.h. They are part of 
// ev_actions.
  
class EV_WNIDRec : public BaseSharedObject
{

    int16 wn_id;          // A unique number to identify a process.
                          // Can't be pid, because process can be on different
                          // host, pid is not unique among hosts.
                          // Use second byte for foreman id, that is start from 256.
                          // This number needs to be int16 because it is sent
                          // in the window_notify messages which consist only
                          // int16s. Consult struct window_notify_data_field.

    sm_chrptr display;    // For socket, it is the hostname, for x it is the
                          // string to open XDisplay such as "hostname:1.0".
    unsigned int wn_port;    // For socket, it is a port number, for x, it is
                          // a window id

    unsigned int async_port;  // for Asynchronous message send.

    signed int  msgkey;             // for message queue key
    EV_WN_TYPE wn_type;   // A XTOOL? EXTIF? PANEL? XOT?

    public:

    EV_WNIDRec(char *name, unsigned int syn_port, EV_WN_TYPE ty, unsigned int as_port=0xFFFFFFFF, signed int msg_key=-1, int16 foreman_id=-1);
    const char *GetDisplayName();
    int16      GetWNID();
    unsigned int GetWNPort();
    signed int GetMsgKey();
    EV_WN_TYPE GetWNType();
    ~EV_WNIDRec();
};


// The actual file descriptors for ports in wnid_array are not on the tr_sp.
// They are maintained locally to each process.
struct LocalWnMap
{
      int16 wn_id;
      unsigned int port;  // can be either socket port or window id
      EV_WN_TYPE type;
      int socket_fd;     // file descriptor for socket
      void *display;   // display pointer for external X server
      LocalWnMap *next;
};

struct LocalAsyncMap
{
    int16 wn_id;
    unsigned int port;  // can be either socket port or window id
    EV_WN_TYPE type;
    int socket_fd;     // file descriptor for socket
    LocalAsyncMap *next;
};

struct LocalMsgMap
{
    int16 wn_id;
    signed int msgkey;   // message queue key
    int msgid;     // message queue id
    LocalMsgMap *next;
};

// Following are library routines to get informations

              // This routine defines a control process. It returns a newly
              // created wnid. My_sender_id should always be equal to the
              // returned value. Foreman's wnid is allocated by ev_cm, called
              // foreman_id. Central process registers Foreman's foreman_id
              // and returns wnid to be the same as foreman_id.
              // Display is the host name. Port_wid is either the port number
              // of a socket or a window id of a X tool. Ptype determines how
              // to communicate. Async_port is an async socket port of a Foreman
              // process. Msgkey is the message queue key of a Foreman process.

int16         ev_create_new_wnid(char *display, unsigned int port_wid, EV_WN_TYPE ptype,
				 unsigned int async_port=0xFFFFFFFF,signed int msgkey=-1, int forman_id=-1);

              // Get a WNIDRec record
int16         ev_get_wnid(char display,unsigned int port_wid); // These two info uniquely define a id

              // Get a WNIDRec record
EV_WNIDRec*   ev_get_wnid_rec(int16 id);


              // When a process exits, call this one 
void          ev_remove_wnid_rec(int16 id);  
              // This routine returns a local map, if not found, create one
LocalWnMap*   ev_get_create_local_wn_map(int16 id,unsigned int port);

              // Remover routine
void          ev_remove_local_wn_map(int16 id);

              // Following six routines are same as previous three routines.
void          ev_remove_local_async_map(int16 id);

void          ev_remove_local_msg_map(signed int msgkey);

              // This routine uses p1 as ev_action and param1 in the message
              // body. It carries three short intergers as param2 to param4
void ControlNotify(int16 p1,int16 p2,int16 p3, int16 p4);

              // This routine only has command, no parameters
void ControlNotify(ev_action p1);

              // This routine is used by Ev_exec for asynchronic communication
              // purposes such as error reporting or remotely executing a mid.
void EV_ForemanCommand(ev_action command,char *data,int size, int16 com_id);
#endif
