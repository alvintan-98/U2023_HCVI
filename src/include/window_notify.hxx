#ifndef WINDOW_NOTIFY_HXX
#define WINDOW_NOTIFY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: window_notify.hxx

	Created: Don Organ - February 10, 1990

	Purpose: For sharing object between different tools.
		Each tool is a separate Unix process which has
		an X window id. Objects reside in shared memory.

    Revision 1: Ivy Chow - February 5, 1993
        In a production environment, X server and X tools may not exist.
        enVision software is generalized to work either with or without X server
        . Window_notify class is also generalized to send notifications to 
        either a X window or a socket. Each process has an WN id number created 
        on the shared memory tr_sp->wnid_array. For enVision X window tools, 
        registration with window_notify is not changed. For Xless processes, 
        two parameters WN id and port number are needed to register with a
        object. This is because the port number is not unique across the workstations.
        This registration mechanism can be used also by a external X window process.
        In that case, WN id and X window id can be used to register. Since a external
        enVision process( running outside a TC ) requires a RPC server which is not
        implemented in this revision, window_notify will not support that type of process in
        this revision. But the ground work has been laid out so that the extension 
        in the future will be easy. To extend it, add a new type in EV_WN_TYPE,
        then at the Notify(), switch on the new type.

        For each message, there are 5 parameters, first is used to identify
        which class type, second shows the message of the object. Third parameter
        is used to indicate the test program number. the fourth is the WNid to 
        identify which process issued the message or command. The fifth is the
        command id number assigned by the process which issued the command.
 ***************************************************************************/

#include <stdio.h>
#include <PrimitiveArrays.hxx>
#include <dev/VirtArray.h>

#include <array_typedefs.hxx>

 /* This is the paradigm: 1) An object that needs to be shared is created in shared memory. This
    shared object must contain a member of this (WindowNotify) class. This object may be created by
    any process.
 
 Other tools that are interested locate this shared object (probably through the symbol table).
    These tools register with the shared object by using the Register() method of this class. By
    registering, the tool is indicating that it wants to be notified when the shared object is
    modified (by another process).
 
 Normal stuff happens with the shared object; it is modified or added to or deleted, etc. The
    methods that make this stuff happen are members of the shared object. It is the programmer of
    these methods responsibility to call the Notify() method of the WindowNotify class as
    appropriate.
 
 The Notify() method uses the X protocol to inform each interested tool that the action has
    occurred.
 
 The notification occurs by sending an XClientMessage event to the tool. It is the tool's event
    handler's responsibility to detect this event. This Class assumes there are no other
    XCLientMessage events being sent (i.e. this class defines the data portion of the event for its
    own usage).
 
 The tool, after the event is received, uses the the ClientMessage's event's members for
    decoding the information in the event (which shared memory object was affected and in
    what way).
 
 When a tool is no longer interested in an object (i.e. it goes away or focuses on a different
    object), it calls the UnRegister() method.
 
 Dateline June 17, 1992, news flash, There is now a method available to check to see if
  a tool is registered with an object before an unregister is preformed. VG

 Routine SetBlockNotify is used to disallow over runnning WindowNotify buffers which causes
 problems during load of large programs. RS
 */

extern void SetBlockNotify(boolean flag);
extern boolean GetBlockNotify();

struct window_notify_data_field {
	/* This struct overlays the data sub-field of the XClientMessageEvent. */
	int16 param1, param2, param3, param4, param5;
    int16 progno,sender_id, command_id;
	BaseSharedObjectPtr object_ptr;
};


/*-------------------------------------------
        struct WN_list_type
  -------------------------------------------*/
 /* The WindowNotify class contains a list of structures of this type. Each structure identifies
    which X Window that should be sent to that window. */
struct WN_list_type {
    long  window_id;
};

/* In Revision 1, the WindowNotify class also contains a list of WNID for non X processes */
struct WN_port_list_type {
    int16  wn_id;
    unsigned int    port;

      WN_port_list_type( void ) : wn_id( 0 ), port( 0 ) {}
};

/*-------------------------------------------
        class WindowNotify
  -------------------------------------------*/
class WindowNotify {
    friend void SetBlockNotify(boolean flag);
    friend boolean GetBlockNotify();
    private:
	WindowNotify ();		/* Don't use. */

	WN_list_type_Ptr list;			/* List of interested (Registers) processes and their
						keys */
	int list_length;

        WN_port_list_type_Ptr wnid_list;
  
        int wnid_list_length;

	BaseSharedObjectPtr object_ptr;		/* Pointer to the shared object - this will be passed to
				          tools on the Notify method. */

	static WN_list_type *queue_ptr;
	static int queue_length;	/* Physical length of the queue (number of entries there
					   is room for). */
	static int queue_entries;	/* Number of entries in the queue (must be less then or equal
					   to queue_length). */
	static boolean block_notify_flag;	/* set during load to prevent buffer over runs */

      IntArray socket_list;

	/* The following Queue methods are intended for use with the expression processor.
		There may be many expressions that are changed for single object - we want
		to send only a single Notify message (XClientMessage event) to the tool(s)
		that are displaying that object. While expressions are recalculating (ripple
		through may affect many different expressions), a Queue is built of the
		tools that need to be notified. This queue filters out duplicate entries.
		At the completion of the evaluation, the SendQueue() method will send the
		messages to the tools in the queue. The InitQueue method should be called
		by a routine that knows it will be doing something that may cause a lot of
		expression re-evaluations. Each evaluation may call QueueEvent, once for
		each tool that needs to be notified. Finally, SendQueue should be called by
		the same routine that called InitQueue().
		Note that InitQueue() and SendQueue() should normally be invoked only
		indirectly via the WNQueue class defined below.
	*/
      void InitQueue();
      int SendQueue(long remove_id = -1, const char *expr_name = NULL,
                     const char *expr_value = NULL, int expr_site = 1 ); /* returns number of events sent */

      friend class WNQueue;

      void send_event_window( long  window_id, const BaseSharedObjectPtr& object_ptr, int16 p1,
                              int16 p2,        int16   p3,         int16 p4 );
      void send_event_socket( signed int  the_id, const BaseSharedObjectPtr& the_obj, int16 the_p1,
                              int16 the_p2, int16   the_p3,  int16 the_p4 );

      void send_event_expression_socket( signed int the_id,
                                         const VIntPtrArray& the_symbols,
                                         const char *expr_name  = NULL,
                                         const char *expr_value = NULL,
                                         int expr_site          = 1 );
      int total_BaseSymbols( int index ) const;
      // return position starts from 0, -1 means valid name and not found
      // -2 means the_BaseSymbol_name == NULL
      int find_BaseSymbol( const char* the_BaseSymbol_name, int index ) const; 

     public:
	WindowNotify (BaseSharedObjectPtr object_ptr); /* Use this contructor only. */
	~WindowNotify ();
	void Register (long window_id);     // for x tools compatibility
        void Register (int16 wnid, unsigned int port);   // for all processes either external or internal in a TC.

	void UnRegister (long window_id);
        void Notify (int16 p1, int16 p2= -1, int16 p3 = -1, int16 p4 = -1);
	void Notify (const BaseSharedObjectPtr& object_ptr, int16 p1, int16 p2= -1, int16 p3 = -1, int16 p4 = -1);
	void QueueEvent( BaseSymbol* base_symbol_ptr = NULL );
        int  AmIRegistered (long window_id); /* 6-17-92 VG, returns True if YES else False */
        // Function to return true if there is any tool registered
        void who(); /* 6-17-92 VG, prints list with tr_debug BIT_26 */

	void SendEvent( long, const BaseSharedObjectPtr& object_ptr, int16 p1, int16 p2, int16 p3, int16 p4 );
	void SendWNIDEvent( int fd, const BaseSharedObjectPtr& object_ptr, int16 p1, int16 p2, int16 p3, int16 p4);

        void ClearWindowIdList();  /* used for TPCache 5-6-93 VG */
	void DebugDump(FILE *fout=stderr,int indent=0) const;

      void RegisterSocket( unsigned the_socket_id );
      void UnRegisterSocket( unsigned the_socket_id );
      int  IsSocketRegistered( unsigned the_socket_id );
      void SendEvent( long    the_id, const BaseSharedObjectPtr& the_obj, int16   the_p1,
                      int16   the_p2, int16   the_p3,  int16   the_p4,
                      int     the_socket );
      int  total_sockets( void ) const;
      unsigned get_socket( int the_index ) const;
      int  total_queue_sockets( void ) const;


      int total_WN_list( void ) const { return list_length; }
      long get_WN_list( int the_index ) const;
      int total_WN_port_list( void ) const { return wnid_list_length; }
      WN_port_list_type get_WN_port_list( int the_index ) const;
};				       /* Class WindowNotify */


/*-------------------------------------------
        class WNQueue
  -------------------------------------------*/
/* This class is used to handle InitQueue() and SendQueue().
	Users should declare an automatic object of this class
	in the block where they are doing QueueEvent()s.
	The constructor will perform the InitQueue() and
	the destructor will perform the SendQueue().
	This class determines if it was nested (i.e. if
	InitQueue() had already been performed). If so,
	the object acts as a NOP.
*/
class WNQueue {
    private:
	boolean previously_initialized;
	const char *file_name;
	int line_number;
        int block_id;
        char *expr_name;
        char *expr_value;
        int expr_site;
    public:
	WNQueue(const char *file = NULL, int line = 0,  const char *exprName = NULL,
                const char *exprValue = NULL, int site = 1);
	WNQueue(int my_id, const char *exprValue = NULL, const char *exprName = NULL, int site = 1);
	~WNQueue();
	void DebugDump(FILE *fout=stderr,int indent=0) const;
};					/* Class WNQueue */

#endif

