/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: window_notify.cxx - Implements the WindowNotify class.
                Provides IOC (interobject communication) for enVisions
                using the X ClientMessage mechanism.

        Created: Don Organ, March 15, 1990

    Revision 1: Ivy Chow, Feb. 8, 1993
                In this revision, window notify needs to send messages to
                either windows or socket file descriptors.

// 08-28-2001 ming  LTXun14937: WNQueue::WNQueue(...) changed to notify the
//                    errorTool only if ev_i_am_envif is not true.
// 01-04-99   JT    Add send_event_expression_socket to call expressionChange.
//                    This is only called in SendQueue for socket.  Since we need to
//                    know the name of the object inwhich the expression has changed
//                    I add another static double array of BaseSymbol.  One array
//                    Socket Id
// 01-29-99   RT    Change the type of queue_socket_list and BaseSymbol_list not to
//                    use the shared memory data type.
 ***************************************************************************/

#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <wnid.hxx>
#include <central_msg.hxx>
#include <TestProg.hxx>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <mtplib/generate_notification.hxx>

#include <mtplib/mtp_client.hxx>

#include <pthread.h>
#include <mutex>

extern int16 sender_id;
extern int16 command_id;

extern int ev_i_am_ghost;
extern int ev_i_am_object_mgr;

extern Display* DisplayP;
extern std::mutex DisplayPLock;
static VIntArray queue_socket_list;
// list of BaseSymbol that called QueueEvent() to add socket id  JT 01-06-99
// list of BaseSymbol saves an address and not the pointer to the object. RT.
static VIntPtr2dArray BaseSymbol_list; // 1 list for each socket id

void SetBlockNotify(boolean flag)
{
    WindowNotify::block_notify_flag = flag;
}

boolean GetBlockNotify()
{
    return WindowNotify::block_notify_flag;
}

/***************************************************************************
                        Class WindowNotify
 ***************************************************************************/
/*-------------------------------------------
        WindowNotify::WindowNotify()
  -------------------------------------------*/
WindowNotify::WindowNotify( void )
   : list(),
     wnid_list(),
     object_ptr (),
     socket_list(BASE_SHMINFO, -1, 5) // create stepsize of 5, with default -1
{
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_2, 0, "WindowNotify::WindowNotify(), this=%08x", this);
    list_length = 0;
    wnid_list_length = 0;
}

/*-------------------------------------------
        WindowNotify::WindowNotify()
  -------------------------------------------*/
WindowNotify::WindowNotify( BaseSharedObjectPtr new_object_ptr )
   : list(),
     wnid_list(),
     socket_list(BASE_SHMINFO, -1, 5) // create stepsize of 5, with default -1
{
    TR_DEBUG2 (WINDOW_NOTIFY, BIT_2, 0, "WindowNotify::WindowNotify(new_object=%s), this=%08x",
               new_object_ptr.to_cmd_line (), this);
    list_length = 0;
    wnid_list_length = 0;
    object_ptr = new_object_ptr;
}

/*-------------------------------------------
        WindowNotify::~WindowNotify()
  -------------------------------------------*/
WindowNotify::
~ WindowNotify ()
{
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_6, 0, "WindowNotify::~WindowNotify(), this=%08x", this);
    if (list_length != 0)
        list.free ();
    if (wnid_list_length != 0)
        wnid_list.free ();
}


/*-----------------------------------------------------------------
        WindowNotify::ClearWindowIdList used for TPCache 5-6-93 VG
  -----------------------------------------------------------------*/
void WindowNotify::
ClearWindowIdList ()
{
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_6, 0, "WindowNotify::ClearWindowIdList, this=%08x", this);
    if (list_length != 0)
        list.free ();
    if (wnid_list_length != 0)
        wnid_list.free ();
    list_length = 0;
    wnid_list_length = 0;
    socket_list.Zap();
}

//------------------------------------------------------------------------------
void WindowNotify::RegisterSocket( unsigned the_socket_id )
{
   TR_DEBUG2( WINDOW_NOTIFY, BIT_4, 0, "WindowNotify::RegisterSocket( "
              "the_socket_id = %d ), this = 0x%8x", the_socket_id, this );

   // Is the socket is in the list.  FindValue return the index where
   // the_socket_id is found.
   if( socket_list.FindValue( the_socket_id ) >= 0 ) return;

   int pos = socket_list.FindEmpty();
   socket_list[ pos ] = the_socket_id;
} // WindowNotify::RegisterSocket */

//------------------------------------------------------------------------------
void WindowNotify::UnRegisterSocket( unsigned the_socket_id )
{
   TR_DEBUG2( WINDOW_NOTIFY, BIT_5, 0, "WindowNotify::UnRegisterSocket( "
              "the_socket_id = %d ), this = 0x%8x", the_socket_id, this );

   int pos = socket_list.FindValue( the_socket_id );
   if( pos >= 0 ) socket_list.Zap( pos );
} // WindowNotify::UnRegisterSocket */

//------------------------------------------------------------------------------
int WindowNotify::IsSocketRegistered( unsigned the_socket_id )
{
   TR_DEBUG2( WINDOW_NOTIFY, BIT_7, 0, "WindowNotify::IsSocketRegistered( "
              "the_socket_id = %d ), this = 0x%8x", the_socket_id, this );
   return ( socket_list.FindValue( the_socket_id ) >= 0 );
} // WindowNotify::IsSocketRegistered */

//------------------------------------------------------------------------------
int WindowNotify::total_sockets( void ) const
{
   return ( socket_list.LargestDefined() + 1 );
} // WindowNotify::total_sockets */

//------------------------------------------------------------------------------
int WindowNotify::total_queue_sockets( void ) const
{
   return ( queue_socket_list.LargestDefined() + 1 );
} // WindowNotify::total_queue_sockets */


//------------------------------------------------------------------------------

int WindowNotify::find_BaseSymbol( const char* the_BaseSymbol_name,
                                   int the_index ) const
{
   if( the_BaseSymbol_name == NULL ) return -2;
   for( int ii = 0; ii < BaseSymbol_list[the_index].GetSize(); ii++ )
   {
      BaseSymbol* ptr = (( BaseSymbol* )BaseSymbol_list[the_index][ii] );
      if( ptr )
      {
         const char* name = ptr->GetName();
         if( name && ( strcmp( name, the_BaseSymbol_name ) == 0 ))
            return ii;
      }
   }
   return -1;
} // int WindowNotify::find_BaseSymbol( void ) const */

//------------------------------------------------------------------------------
void WindowNotify::SendEvent( long  the_id, const BaseSharedObjectPtr& the_obj, int16 the_p1,
                              int16 the_p2, int16   the_p3,  int16 the_p4,
                              int   the_socket )
{
   if( the_socket )
      send_event_socket( the_id, the_obj, the_p1, the_p2, the_p3, the_p4 );
   else
      send_event_window( the_id, the_obj, the_p1, the_p2, the_p3, the_p4 );
} // WindowNotify::SendEvent */

//------------------------------------------------------------------------------
void WindowNotify::send_event_socket( signed int  the_id, const BaseSharedObjectPtr& the_obj,
                                      int16 the_p1, int16   the_p2,
                                      int16 the_p3, int16   the_p4 )
{
   TR_DEBUG8( WINDOW_NOTIFY, BIT_9, 0, "WindowNotify::send_event_socket( ID = %d, "
              "OBJ = %s, P1 = %d, P2 = %d, P3 = %d, P4 = %d ); DisplayP = 0x%8x"
              ", this = 0x%8x", the_id, the_obj.to_cmd_line(), the_p1, the_p2,
              the_p3, the_p4, DisplayP, this );
//    if( DisplayP == NULL ) return;

   // Create the Event struct to be sent.
   XClientMessageEvent CME = { ClientMessage, 0, FALSE, DisplayP, static_cast<Window>(the_id), 0, 16 }; //(SPR 163791) changed the last param (CME.format) from 32 to 16
   memset( &CME.data, 0, sizeof( CME.data ));

//    CME.type    = ClientMessage;
//    CME.window  = the_id;
//    CME.display = DisplayP;               /* A global variable! */
//    CME.format  = 16;

   // Overlay our window_notify_data_field onto the free data portion of the
   // XClientMessageEvent
   EV_ASSERT0( sizeof( struct window_notify_data_field ) <= 20,
               "WindowNotify::SendEvent() struct window_notify_data_field is "
               "too large for an event!" );
   struct window_notify_data_field* data_ptr
      = ( struct window_notify_data_field* ) & CME.data.l[0];

   data_ptr->param1 = the_p1;
   data_ptr->param2 = the_p2;
   data_ptr->param3 = the_p3;
   data_ptr->param4 = the_p4;
   data_ptr->param5 = 0;
   data_ptr->progno = EV_CURTP->GetProgNumber();
   data_ptr->sender_id = sender_id;
   data_ptr->command_id = command_id;
   data_ptr->object_ptr = the_obj;

   // send the notification
   const char* tester_sim_name = EV_NS( tr_sp->tester_name );

   STS sts;
   GenerateStateNotification *notify = EV_CURTP->GetStateNotificationPtr();
   if (notify != NULL) 
     {
       sts.clear();      // clear the output status for the next command
       notify->objectChange( the_id, CME, sts );
   
       if( !sts.ok() )
	 {                       /* If the call failed. */
	   /* This call will fail if the window_id is no longer valid - this occurs if the tool has
	      gone away, but not been able to UnRegister. Therefore I am ignoring this failure. this
	      case - we will ignore the window here. NOTE: This is not ideal - I can not tell that the
	      call failed due to illegal window_id rather than some other error - ideally I should
	      verify that the window_id is invalid before blaming the failed call on it! And once it
	      is known that the window_id is invalid, this routine should somehow notify the caller so
	      it may update its data. */
	   TR_DEBUG4( WINDOW_NOTIFY, BIT_9, 0, "WindowNotify::send_event_socket(), "
		      "this = 0x%8x, notify Object Change( ID = %d, data= 0x%x ) "
		      "status = %s", this, the_id, &CME, EV_NS( sts.msg() ));
	 }
     }
} // WindowNotify::send_event_socket */

//------------------------------------------------------------------------------

void WindowNotify::send_event_expression_socket( signed int  the_id,
                                                 const VIntPtrArray& the_symbols,
                                                 const char *expr_name,
                                                 const char *expr_value,
                                                 int expr_site )
{
   TR_DEBUG3( WINDOW_NOTIFY, BIT_15, 0, "Enter WindowNotify::send_event_"
              "expression_socket( ID = %d, DisplayP = 0x%8x, this = 0x%8x )",
              the_id, DisplayP, this );
   
   // send the notification
   const char* tester_sim_name = EV_NS( tr_sp->tester_name );

   STS sts;
   GenerateStateNotification *notify = EV_CURTP->GetStateNotificationPtr();
   if (notify != NULL) 
     {
       for( int ii = 0; ii < the_symbols.GetSize(); ii++ )
   
	 {
           BaseSymbol* temp = (( BaseSymbol* )the_symbols[ii] );
           const char *name = NULL;
           
	   if( temp && (name = temp->GetName()) )
	     {
	       TR_DEBUG1( WINDOW_NOTIFY, BIT_15, 0, "      WindowNotify::send_event_"
			  "expression_socket( notify Expression Change( object name "
			  "= %s )) ", name );
	       sts.clear();      // clear the output status for the next command
               notify->expressionChange( the_id, name, expr_name, expr_value, expr_site, sts );
	       if( !sts.ok() ) // if the call failed
		 { /* This call will fail if the window_id is no longer valid - this
		      occurs if the tool has gone away, but not been able to UnRegister.
		      Therefore I am ignoring this failure. this case - we will ignore
		      the window here. NOTE: This is not ideal - I can not tell that the
		      call failed due to illegal window_id rather than some other error
		      - ideally I should verify that the window_id is invalid before
		      blaming the failed call on it! And once it is known that the
		      window_id is invalid, this routine should somehow notify the
		      caller so it may update its data. */
		   TR_DEBUG2( WINDOW_NOTIFY, BIT_15, 0, "WindowNotify::send_event_"
			      "expression_socket( failed notify Expression Change( "
			      "object name = %s )) status = %s", name,
			      EV_NS( sts.msg() ));
		 } // if the call failed
	     }
	 }
     }
   TR_DEBUG3( WINDOW_NOTIFY, BIT_15, 0, "Exit  WindowNotify::send_event_"
              "expression_socket( ID = %d, DisplayP = 0x%8x, this = 0x%8x )",
              the_id, DisplayP, this );
} // WindowNotify::send_event_expression_socket */

/*-------------------------------------------
        WindowNotify::SendEvent()
  -------------------------------------------*/
void WindowNotify::
SendEvent (long window_id, const BaseSharedObjectPtr & loc_object_ptr, int16 p1, int16 p2, int16 p3, int16 p4)
{
   send_event_window( window_id, loc_object_ptr, p1, p2, p3, p4 );
}

//------------------------------------------------------------------------------
void WindowNotify::send_event_window( long  window_id, const BaseSharedObjectPtr& loc_object_ptr,
                                      int16 p1,        int16   p2,
                                      int16 p3,        int16   p4 )
{
    TR_DEBUG8 (WINDOW_NOTIFY, BIT_8, 0,
               "Enter WindowNotify::SendEvent(window=%08x,obj_ptr=%s,p1=%d,p2=%d,p3=%d,p4=%d), DisplayP=%08x, this=%08x",
               window_id, loc_object_ptr.to_cmd_line (), p1, p2, p3, p4, DisplayP, this);

    if (DisplayP == NULL)
        return;
    /* Create the Event struct to be sent. */
   XClientMessageEvent CME = { ClientMessage, 0, FALSE, DisplayP, static_cast<Window>(window_id), 0, 16 }; //(SPR 163791) changed the last param (CME.format) from 32 to 16 
   memset( &CME.data, 0, sizeof( CME.data ));

//     CME.type = ClientMessage;
//     CME.window = window_id;
//     CME.display = DisplayP;               /* A global variable! */
//     CME.format = 16;

    /* Overlay our window_notify_data_field onto the free data portion of the XClientMessageEvent */
    EV_ASSERT0 (sizeof (struct window_notify_data_field) <= 20 /* sizeof(XClientMessageEvent.data) */ ,
          "WindowNotify::SendEvent() struct window_notify_data_field is too large for an event!");
    struct window_notify_data_field *data_ptr = (struct window_notify_data_field *) & CME.data.l[0];

    data_ptr -> param1 = p1;
    data_ptr -> param2 = p2;
    data_ptr -> param3 = p3;
    data_ptr -> param4 = p4;
    data_ptr -> param5 = (int)getpid();
    data_ptr -> progno = EV_CURTP->GetProgNumber();
    data_ptr -> sender_id = sender_id;
    data_ptr -> command_id = command_id;
    data_ptr -> object_ptr = loc_object_ptr;

    /* Send the Event. */
    //guard against thread cancellation around this call so to make sure X lock is not locked when the thread
    //is cancelled
    pthread_setcancelstate (PTHREAD_CANCEL_DISABLE, NULL);
    signed int status = XSendEvent (DisplayP /* HELP */ , window_id, 1, 0, (XEvent *) & CME);
    pthread_setcancelstate (PTHREAD_CANCEL_ENABLE, NULL);

    if (status != 1) {                       /* If the call failed. */
        /* This call will fail if the window_id is no longer valid - this occurs if the tool has
           gone away, but not been able to UnRegister. Therefore I am ignoring this failure. this
           case - we will ignore the window here. NOTE: This is not ideal - I can not tell that the
           call failed due to illegal window_id rather than some other error - ideally I should
           verify that the window_id is invalid before blaming the failed call on it! And once it
           is known that the window_id is invalid, this routine should somehow notify the caller so
           it may update its data. */
        TR_DEBUG5 (WINDOW_NOTIFY, BIT_0, 0,
                   "In    WindowNotify::SendEvent(), this=%08x, XSendEvent(DisplayP=%08x,window_id=%08x,data=%08x) status=%d",
                   this, DisplayP, window_id, &CME, status);
    }

    TR_DEBUG7 (WINDOW_NOTIFY, BIT_8, 0,
       "Exit  WindowNotify::SendEvent(window=%08x,obj_ptr=%s,p1=%d,p2=%d,p3=%d,p4=%d), this=%08x",
               window_id, loc_object_ptr.to_cmd_line (), p1, p2, p3, p4, this);
}

/*-------------------------------------------
        WindowNotify::SendWNIDEvent()
  -------------------------------------------*/
void WindowNotify::
SendWNIDEvent (int fd, const BaseSharedObjectPtr & loc_object_ptr, int16 p1, int16 p2, int16 p3, int16 p4)
{
    window_notify_data_field data_ptr;

    data_ptr.param1 = p1;
    data_ptr.param2 = p2;
    data_ptr.param3 = p3;
    data_ptr.param4 = p4;
    data_ptr.param5 = 0;
    data_ptr.progno = EV_CURTP->GetProgNumber();
    data_ptr.sender_id = sender_id;
    data_ptr.command_id = command_id;
    data_ptr.object_ptr = loc_object_ptr;

    EV_MsgHeader header;
    header.command = EV_WINDOW_NOTIFY;
    header.tcid = tr_sp->tcid;
    header.progno = EV_CURTP->GetProgNumber();
    header.size = sizeof (data_ptr);
    header.sender_id = sender_id;
    header.command_id = command_id;
    write(fd,(const char *)&header,sizeof(header));
    write(fd,(const char *)&data_ptr, sizeof (data_ptr));

    TR_DEBUG9 (WINDOW_NOTIFY, BIT_8, 0,
               "Exit  WindowNotify::SendWNIDEvent(fd=%d,obj_ptr=%s,p1=%d,p2=%d,p3=%d,p4=%d,p5=%d,p6=%d,this=%08x",
               fd, loc_object_ptr.to_cmd_line (), p1, p2, p3, p4, sender_id, command_id, this);

}


/*-------------------------------------------
        WindowNotify::Register()
  -------------------------------------------*/
#define INCREMENT 5                       /* How long to lengthen the list by */
void WindowNotify::
Register (long window_id)
{
    TR_DEBUG2 (WINDOW_NOTIFY, BIT_10, 0, "Enter WindowNotify::Register(Window=%08x), this=%08x",
               window_id, this);

    EV_ASSERT1 (window_id != 0, "WindowNotify::Register(Window=%08x) Window = 0!", window_id);
    EV_SharedMemory::MapAll();
    WN_list_type *ptr_list = list.dref ();
    int index = -1;

    int ii = 0;
    for (ii = 0; ii < list_length; ii++)        /* Verify it is not already in the list. */
        if (ptr_list != NULL &&  ptr_list[ii].window_id == window_id) {        /* Already in list - just return */
            TR_DEBUG3 (WINDOW_NOTIFY, BIT_10, 0, "Exit  WindowNotify::Register(Window=%08x), this=%08x index=%d",
                       window_id, this, ii);
            return;
        }                               /* if window_id */

    for (ii = 0; ii < list_length; ii++)        /* Find a free slot, if any */
        if (ptr_list != NULL && ptr_list[ii].window_id == 0) {
            index = ii;
            break;
        }

    if (index == -1) {                       /* No slot available - must extend the list */
        TR_DEBUG2 (WINDOW_NOTIFY, BIT_11, 0,
                   "In WindowNotify::Register(Window=%08x), this=%08x, Extending the list.",
                   window_id, this);
        list.realloc ((list_length + INCREMENT) * sizeof (WN_list_type), BASE_SHMINFO);
        index = list_length;
        list_length += INCREMENT;
        ptr_list = list.dref ();
        for (ii = index; ii < list_length; ii++)
            ptr_list[ii].window_id = 0;
    }                                       /* if index == -1 */

    /* Now - index points to the slot to which we want to add the new entry */
    ptr_list[index].window_id = window_id;

    TR_DEBUG2 (WINDOW_NOTIFY, BIT_10, 0, "Exit  WindowNotify::Register(Window=%08x), this=%08x",
               window_id, this);

}                                       /* WindowNotify::Register() */

/*-------------------------------------------
        WindowNotify::Register()
  -------------------------------------------*/
void WindowNotify::
Register (int16 id, unsigned int port)
{
    TR_DEBUG3 (WINDOW_NOTIFY, BIT_10, 0, "Enter WindowNotify::Register(id=%d,port=%d), this=%08x",
               id, port, this);

    //EV_ASSERT1 (port != 0, "WindowNotify::Register(port=%d)", port);
    EV_SharedMemory::MapAll();
    WN_port_list_type *ptr_list = wnid_list.dref ();
    int index = -1;

    int ii = 0;
    for (ii = 0; ii < wnid_list_length; ii++)        /* Verify it is not already in the list. */
        if (ptr_list !=NULL && ptr_list[ii].wn_id == id && ptr_list[ii].port == port) {        /* Already in list - just
                                                                           return */
            TR_DEBUG3 (WINDOW_NOTIFY, BIT_10, 0, "Exit  WindowNotify::Register(port=%d), this=%08x index=%d",
                       port, this, ii);
            return;
        }                               /* if wn_id */

    for (ii = 0; ii < wnid_list_length; ii++)        /* Find a free slot, if any */
        if (ptr_list != NULL && ptr_list[ii].wn_id == 0 && ptr_list[ii].port == 0) {
            index = ii;
            break;
        }

    if (index == -1) {                       /* No slot available - must extend the list */
        TR_DEBUG2 (WINDOW_NOTIFY, BIT_11, 0,
                   "In WindowNotify::Register(port=%d), this=%08x, Extending the list.",
                   port, this);
        wnid_list.realloc ((wnid_list_length + INCREMENT) * sizeof(WN_port_list_type),
			   BASE_SHMINFO);
        index = wnid_list_length;
        wnid_list_length += INCREMENT;
        ptr_list = wnid_list.dref ();
        for (ii = index; ii < wnid_list_length; ii++)
		{
            ptr_list[ii].wn_id = 0;
        	ptr_list[ii].port = 0;
		}
    }                                       /* if index == -1 */

    /* Now - index points to the slot to which we want to add the new entry */
    ptr_list[index].wn_id = id;
    ptr_list[index].port = port;

    TR_DEBUG2 (WINDOW_NOTIFY, BIT_10, 0, "Exit  WindowNotify::Register(port=%d), this=%08x",
               port, this);

}                                       /* WindowNotify::Register() */


/*-------------------------------------------
        WindowNotify::UnRegister()
  -------------------------------------------*/
void WindowNotify::
UnRegister (long window_id)
{
    TR_DEBUG2 (WINDOW_NOTIFY, BIT_12, 0, "Enter WindowNotify::UnRegister(Window=%08x), this=%08x",
               window_id, this);
    //EV_SharedMemory::MapAll();
    WN_list_type *ptr_list = list.dref ();

    for (int ii = 0; ii < list_length; ii++)
        if (ptr_list != NULL && ptr_list[ii].window_id == window_id) {
            ptr_list[ii].window_id = 0;
            return;
        }

    /* Get here only if window_id is not in the list. */
    //EV_ASSERT1 (0, "WindowNotify::UnRegister(Window=%08x) Window was not on list!", window_id);
    char str[80];
    //6 - 23 - 92 VG, in an effort to make enVision more friendly.
    sprintf (str, "WindowNotify::UnRegister(Window=%08lx) Window was not on list!", window_id);
    tr_error_handler (ERR_EVERROR, WINDOW_NOTIFY, ERR_TR, "ERROR_1_STR",
                      0, __FILE__, __LINE__, str);
}                                       /* WindowNotify::UnRegister() */

/*-------------------------------------------
        WindowNotify::AmIRegistered()
  -------------------------------------------*/
int WindowNotify::
AmIRegistered (long window_id)
{                                       /* 6-17-92 VG, returns True if YES else returns False */
    TR_DEBUG2 (WINDOW_NOTIFY, BIT_12, 0, "Enter WindowNotify::AmIRegistered(Window=%08x), this=%08x",
               window_id, this);
    EV_SharedMemory::MapAll();
    WN_list_type *ptr_list = list.dref ();
    for (int ii = 0; ii < list_length; ii++) {
        if (ptr_list != NULL && ptr_list[ii].window_id == window_id)        /* is registered */
            return (True);
    }
    return (False);                       /* not registered with object */
}


/*-------------------------------------------
        WindowNotify::Notify()
  -------------------------------------------*/
void WindowNotify::
Notify (int16 param1, int16 param2, int16 param3, int16 param4)
{
    if (block_notify_flag == TRUE)
        return;

    std::lock_guard<std::mutex> lock(DisplayPLock);
    TR_DEBUG5 (WINDOW_NOTIFY, BIT_14, 0, "Enter WindowNotify::Notify(params:%d,%d,%d,%d), this=%08x",
               param1, param2, param3, param4, this);
    int events_sent = 0;
    EV_SharedMemory::MapAll();
    WN_list_type *ptr_list = list.dref ();

    if(( list_length > 0 ) || ( total_sockets() > 0 )) {
        if (DisplayP == NULL)
            DisplayP = XOpenDisplay ("");
        if (DisplayP != NULL) {
	    int ii = 0;
            for (ii = 0; ii < list_length; ii++)
                if (ptr_list != NULL && ptr_list[ii].window_id != 0) {
                    SendEvent (ptr_list[ii].window_id, object_ptr, param1, param2, param3, param4);
                    events_sent++;
                }
            for( ii = 0; ii < total_sockets(); ii++ )
               if( socket_list.GetData( ii ) != socket_list.GetDefault() )
                  SendEvent( socket_list.GetData( ii ), object_ptr, param1,
                             param2, param3, param4, 1 );
        }
    }

    if ((events_sent > 0) && DisplayP )
        XFlush (DisplayP);               /* DisplayP is a global variable! */

    WN_port_list_type *port_list = wnid_list.dref ();
    for (int ii = 0; ii < wnid_list_length; ii++) {
        int16 id = port_list[ii].wn_id;
        unsigned int port = port_list[ii].port;
        if (id != 0 && port != 0) {
            LocalWnMap *rec = ev_get_create_local_wn_map (id, port);
            if (rec != NULL) {
                EV_WN_TYPE type = rec -> type;
                if (type == EV_CNTRAL) {
                    if (rec -> socket_fd != 0) {
                        SendWNIDEvent (rec -> socket_fd, object_ptr, param1, param2, param3, param4);
                        events_sent++;
                    }
                }
            }
        }
    }


    TR_DEBUG6 (WINDOW_NOTIFY, BIT_14, 0,
               "Exit  WindowNotify::Notify(params:%d,%d,%d,%d), this=%08x, Sent %d events",
               param1, param2, param3, param4, this, events_sent);
}                                       /* WindowNotify::Notify() */

/*-------------------------------------------
        WindowNotify::Notify()
  -------------------------------------------*/
void WindowNotify::
Notify (const BaseSharedObjectPtr& object, int16 param1, int16 param2, int16 param3, int16 param4)
{
    if (block_notify_flag == TRUE)
        return;
    std::lock_guard<std::mutex> lock(DisplayPLock);
    TR_DEBUG6 (WINDOW_NOTIFY, BIT_14, 0, "Enter WindowNotify::Notify(object:%s params:%d,%d,%d,%d), this=%08x",
               object.to_cmd_line(), param1, param2, param3, param4, this);
    int events_sent = 0;
    EV_SharedMemory::MapAll();
    WN_list_type *ptr_list = list.dref ();

    if(( list_length > 0 ) || ( total_sockets() > 0 )) {
        if (DisplayP == NULL)
            DisplayP = XOpenDisplay ("");
        if (DisplayP != NULL) {
	    int ii = 0;
            for (ii = 0; ii < list_length; ii++)
                if (ptr_list != NULL && ptr_list[ii].window_id != 0) {
                    SendEvent (ptr_list[ii].window_id, object, param1, param2, param3, param4);
                    events_sent++;
                }
            for( ii = 0; ii < total_sockets(); ii++ )
               if( socket_list.GetData( ii ) != socket_list.GetDefault() )
                  SendEvent( socket_list.GetData( ii ), object, param1,
                             param2, param3, param4, 1 );
        }
    }
    if (events_sent > 0)
        XFlush (DisplayP);               /* DisplayP is a global variable! */

    WN_port_list_type *port_list = wnid_list.dref ();
    for (int ii = 0; ii < wnid_list_length; ii++) {
        int16 id = port_list[ii].wn_id;
        unsigned int port = port_list[ii].port;
        if (id != 0 && port != 0) {
            LocalWnMap *rec = ev_get_create_local_wn_map (id, port);
            if (rec != NULL) {
                EV_WN_TYPE type = rec -> type;
                if (type == EV_CNTRAL) {
                    if (rec -> socket_fd != 0) {
                        SendWNIDEvent (rec -> socket_fd, object, param1, param2, param3, param4);
                        events_sent++;
                    }
                }
            }
        }
    }

    TR_DEBUG7 (WINDOW_NOTIFY, BIT_14, 0,
               "Exit  WindowNotify::Notify(object:%s params:%d,%d,%d,%d), this=%08x, Sent %d events",
               object.to_cmd_line(), param1, param2, param3, param4, this, events_sent);
}                                       /* WindowNotify::Notify() */

#define MINIMUM_QUEUE_LENGTH 10
/*-------------------------------------------
        WindowNotify::InitQueue()
  -------------------------------------------*/
void WindowNotify::
InitQueue ()
{
    if (block_notify_flag == TRUE)
        return;
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_16, 0, "Enter WindowNotify::InitQueue(), this=%08x", this);
    EV_ASSERT1 (queue_ptr == NULL, "WindowNotify::InitQueue() Queue pointer not NULL (already initialized?) (%08x)",
                queue_ptr);
    EV_ASSERT1 (queue_length == 0, "WindowNotify::InitQueue() Queue length not 0 (already initialized?) (%d)", queue_length);
    EV_ASSERT1 (queue_entries == 0, "WindowNotify::InitQueue() Queue entries not 0 (already initialized?) (%d)", queue_entries);

    EV_ASSERT1( total_queue_sockets() == 0, "WindowNotify::InitQueue() Socket "
                "Queue entries not 0 (already initialized?) (%d)",
                total_queue_sockets() );

    queue_length = MINIMUM_QUEUE_LENGTH;
    queue_ptr = (WN_list_type *) malloc (queue_length * sizeof (WN_list_type));
    EV_ASSERT1 (queue_ptr != NULL, "WindowNotify::InitQueue() Can't malloc(%d)!", queue_length * sizeof (WN_list_type));

    for (int ii = 0; ii < queue_length; ii++) {
        queue_ptr[ii].window_id = (unsigned long)-1;
    }
    queue_entries = 0;

    TR_DEBUG2( WINDOW_NOTIFY, BIT_16, 0, "Initializing queue socket list with "
               "current size: %d and MINIMUM_QUEUE_LENGTH %d",
               queue_socket_list.GetSize(), MINIMUM_QUEUE_LENGTH );

    if( queue_socket_list.GetSize() < MINIMUM_QUEUE_LENGTH )    // not yet presize
       queue_socket_list.PreSize( MINIMUM_QUEUE_LENGTH - 1 );

    queue_socket_list.Zap();

    TR_DEBUG1( WINDOW_NOTIFY, BIT_16, 0, "Initializing BaseSymbol list "
               "with current size: %d", BaseSymbol_list.GetSize() );
    if( BaseSymbol_list.GetSize() < MINIMUM_QUEUE_LENGTH )    // not yet presize
       BaseSymbol_list.PreSize( MINIMUM_QUEUE_LENGTH - 1, MINIMUM_QUEUE_LENGTH - 1 );

//     for( ii = 0; ii < BaseSymbol_list.GetSize(); ii++ )
//        BaseSymbol_list[ii].Zap(); // clear all elements
    
    BaseSymbol_list.Zap(); // clear all elements
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_16, 0, "Exit  WindowNotify::InitQueue(), this=%08x", this);
}

/*-------------------------------------------
        WindowNotify::QueueEvent()
  -------------------------------------------*/
void WindowNotify::
QueueEvent( BaseSymbol* base_symbol_ptr )
{
    if (block_notify_flag == TRUE)
        return;
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_18, 0, "Enter WindowNotify::QueueEvent(), this=%08x", this);

    EV_ASSERT0 (queue_ptr != NULL, "WindowNotify::QueueEvent() queue_ptr is NULL (Not initialized?)");
    WN_list_type *ptr_list = list.dref ();

    /* For each tool that has registered with this object, add to the queue (if not already there) */
    for (int list_index = 0; list_index < list_length; list_index++) {        /* for each tool */
        boolean in_queue = FALSE;

        if (ptr_list != NULL && ptr_list[list_index].window_id != 0) {        /* if this entry is valid */
            TR_DEBUG3 (WINDOW_NOTIFY, BIT_19, 0,
                       "In WindowNotify::QueueEvent: this=%08x, ptr_list[%d].window_id=%08x",
                       this, list_index, ptr_list[list_index].window_id);

            /* Is this entry already in the queue? */
            for (int queue_index = 0; queue_index < queue_entries; queue_index++) {
                if (queue_ptr[queue_index].window_id == ptr_list[list_index].window_id) {
                    in_queue = TRUE;
                    break;
                }                       /* if */
            }                               /* for queue_index */
            if (in_queue == FALSE) {   /* must add to list */
                TR_DEBUG2 (WINDOW_NOTIFY, BIT_19, 0,
                           "In WindowNotify::QueueEvent: Adding to queue list. queue_entries=%d, queue_length=%d",
                           queue_entries, queue_length);
                if (queue_entries == queue_length) {        /* then must extend the list. */
                    TR_DEBUG0 (WINDOW_NOTIFY, BIT_19, 0, "In WindowNotify::QueueEvent: Extending list.");
                    int old_length = queue_length;

                    /* Increase the queue size */
                    queue_length *= 2;
                    queue_ptr = (WN_list_type *) realloc ((char *) queue_ptr, queue_length * sizeof (WN_list_type));
                    EV_ASSERT0 (queue_ptr != NULL, "WindowNotify::QueueEvent() Can't realloc()!");
                    for (int ii = old_length; ii < queue_length; ii++) {
                        queue_ptr[ii].window_id = (unsigned long)-1;
                    }

                }                       /* if queue_entries == queue_length */
                queue_ptr[queue_entries++] = ptr_list[list_index];        /* Add to queue */
            }                               /* if in_queue == FALSE */
        }                               /* if ptr_list[].window_id != 0 */
    }                                       /* for list_index */

    TR_DEBUG1( WINDOW_NOTIFY, BIT_18, 0, "WindowNotify::QueueEvent() -- Socket "
               "List with %d sockets", total_sockets() );

    for( int ii = 0; ii < total_sockets(); ii++ )
       if( socket_list.GetData( ii ) != socket_list.GetDefault() )
       {
          int pos = queue_socket_list.FindValue( socket_list.GetData( ii ));
          if( pos < 0 )
          {
             pos = queue_socket_list.FindEmpty();
             queue_socket_list[ pos ] = socket_list.GetData( ii );
          }
          // add BaseSymbols per socket id
          if( base_symbol_ptr )
          {
             if( find_BaseSymbol( base_symbol_ptr->GetName(), pos ) == -1 )
             { // only BaseSymbol with unique name
                TR_DEBUG2( WINDOW_NOTIFY, BIT_18, 0, "WindowNotify::QueueEvent("
                           ") -- Add BaseSymbol named %s to the list at %d",
                           base_symbol_ptr->GetName(), pos );
                int sub_pos = BaseSymbol_list[pos].FindEmpty();
                BaseSymbol_list[pos][sub_pos] = reinterpret_cast<intptr_t>(base_symbol_ptr);
             }
          }
       }
    
    TR_DEBUG1 (WINDOW_NOTIFY, BIT_18, 0, "Exit  WindowNotify::QueueEvent(), this=%08x", this);
}                                       /* QueueEvent */

/*-------------------------------------------
        WindowNotify::SendQueue()
  -------------------------------------------*/
int WindowNotify::
SendQueue (long block_id, const char *expr_name,  const char *expr_value, int expr_site)
{
    int events_sent = 0;
    if (block_notify_flag == TRUE)
        return events_sent;
    TR_DEBUG2 (WINDOW_NOTIFY, BIT_20, 0, "Enter WindowNotify::SendQueue(), this=%08x, entries=%d",
               this, queue_entries);
    EV_ASSERT0 (queue_ptr != NULL, "WindowNotify::SendQueue() Queue is NULL (not initialized?)");

    for (int queue_index = 0; queue_index < queue_entries; queue_index++) {

	if (queue_ptr[queue_index].window_id != block_id) {
            SendEvent (queue_ptr[queue_index].window_id, object_ptr, EV_QUEUED_EVENTS, 0, 0, 0);
            events_sent++;
	}
    }

    TR_DEBUG1( WINDOW_NOTIFY, BIT_20, 0, "WindowNotify::SendQueue() -- Queue "
               "of Socket List with %d sockets", total_queue_sockets() );
    int socket_send = 0;
    for( int ii = 0; ii < total_queue_sockets(); ii++ )
       if( queue_socket_list.GetData( ii ) != queue_socket_list.GetDefault() )
       {
//          SendEvent( queue_socket_list.GetData( ii ), object_ptr, EV_QUEUED_EVENTS, 0,
//                     0, 0, 1 );
          send_event_expression_socket( queue_socket_list.GetData( ii ),
                                        BaseSymbol_list[ii], expr_name,
                                        expr_value, expr_site );
          socket_send++;
       }
    
    if(( events_sent > 0 ) && ( DisplayP != NULL ))
       XFlush (DisplayP);
    else if( events_sent > 0 )
       tr_error_handler( ERR_EVERROR, WINDOW_NOTIFY, ERR_TR, "ERROR_1_STR",
                         0, __FILE__, __LINE__,
                         "WindowNotify::SendQueue() DisplayP is NULL. Do NOT "
                         "refresh display!" );

    free ((char *) queue_ptr);
    queue_ptr = NULL;
    queue_entries = queue_length = 0;
    queue_socket_list.Zap();
    BaseSymbol_list.Zap();
    TR_DEBUG3( WINDOW_NOTIFY, BIT_20, 0, "Exit WindowNotify::SendQueue(), "
               "this=%08x, Sent %d window events, %d socket events.",
               this, events_sent, socket_send );
    return events_sent;
}




/*-------------------------------------------
        WindowNotify::DebugDump()
  -------------------------------------------*/
void WindowNotify::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sWindowNotify::DebugDump: this=%p\n", EV_NS(BaseSharedObject::Indent (indent)), this);
    fprintf (fout, "%sobject_ptr=%s\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(object_ptr.to_cmd_line ()));
    BaseSymbol* temp = (BaseSymbol*) object_ptr.dref();
    if( temp ) fprintf( fout, "%sobject_name=%s\n",
                        EV_NS(BaseSharedObject::Indent( indent )),
                        EV_NS(temp->GetName()) );
    
    fprintf (fout, "%slist=%s, list_length=%d\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(list.to_cmd_line ()), list_length);
    WN_list_type *ptr_list = list.dref ();
    int ii = 0;
    for (ii = 0; ii < list_length; ii++)
        fprintf (fout, "%slist[%2d]: WindowId=%lx\n",
                    EV_NS(BaseSharedObject::Indent (indent + 1)), ii, ptr_list[ii].window_id);

    fprintf (fout, "%swnid_list=%s, wnid_list_length=%d\n", EV_NS(BaseSharedObject::Indent (indent)), EV_NS(wnid_list.to_cmd_line ()), wnid_list_length);
    WN_port_list_type *wnid_ptr_list = wnid_list.dref ();
    for (ii = 0; ii < wnid_list_length; ii++)
        fprintf (fout, "%swnid_list[%2d]: Wnid=%04x, Port=%x\n",
                    EV_NS(BaseSharedObject::Indent (indent + 1)), ii, wnid_ptr_list[ii].wn_id, wnid_ptr_list[ii].port);
    fprintf (fout, "%sStatic Data Members: queue_length=%d, queue_entres=%d\n", EV_NS(BaseSharedObject::Indent (indent)), queue_length, queue_entries);
    for (ii = 0; ii < queue_entries; ii++)
        fprintf (fout, "%squeue_ptr[%2d]: WindowId=%lx\n",
                    EV_NS(BaseSharedObject::Indent (indent + 1)), ii, queue_ptr[ii].window_id);

    fprintf( fout, "%sSocket ID's list: length = %d\n",
                EV_NS( BaseSharedObject::Indent( indent + 1 )),
                total_sockets() );
    for( ii = 0; ii < total_sockets(); ii++ )
    {
        fprintf( fout, "%sSocketID[%d]: %d",
                EV_NS( BaseSharedObject::Indent( indent + 1 )), ii,
                socket_list.GetData( ii ));
//        // has nothing
//        for( int jj = 0; jj < total_BaseSymbols( ii ); jj++ )
//        {
//           BaseSymbol* temp = (( BaseSymbol* )BaseSymbol_list[ii][jj] );
//           if( temp )
//              fprintf( fout, "%s ", temp->GetName() );
//        }
        fprintf( fout, "\n" );
    }

    fprintf (fout, "%sEnd of WindowNotify::DebugDump: this=%p\n", EV_NS(BaseSharedObject::Indent (indent)), this);

};                                       /* WindowNotify::DebugDump() */

//------------------------------------------------------------------------------
long WindowNotify::get_WN_list( int the_index ) const
{
   if(( 0 <= the_index ) && ( the_index < total_WN_list() ))
   {
      WN_list_type* ptr = list.dref();
      if( ptr ) return ptr[the_index].window_id;
   }

   return 0;
}

//------------------------------------------------------------------------------
WN_port_list_type WindowNotify::get_WN_port_list( int the_index ) const
{
   if(( 0 <= the_index ) && ( the_index < total_WN_port_list() ))
   {
      WN_port_list_type* ptr = wnid_list.dref();
      if( ptr ) return ptr[the_index];
   }

   static WN_port_list_type temp;
   return temp;
}

//------------------------------------------------------------------------------
unsigned WindowNotify::get_socket( int the_index ) const
{
   return( (( 0 <= the_index ) && ( the_index < total_sockets() ))
           ? socket_list[the_index]
           : 0 );
}

/***************************************************************************
                        Class WNQueue
 ***************************************************************************/

extern char *tr_program_name;

/*-------------------------------------------
        WNQueue::WNQueue()
  -------------------------------------------*/
WNQueue::
WNQueue (const char *file, int line, const char *exprName, const char *exprValue, int site)
  : file_name (file), line_number (line), block_id (-1), expr_name(NULL),
    expr_value(NULL), expr_site(site)
{
    TR_DEBUG6 (WINDOW_NOTIFY, BIT_24, 0, "Enter WNQueue::WNQueue(%s,%d), this=%08x, queue_ptr=%08x (%s) Count=%lld",
       file, line, this, WindowNotify::queue_ptr, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());

    if (exprName)
        expr_name = strdup(exprName);
    if (exprValue)
        expr_value = strdup(exprValue);
        
    previously_initialized = boolean (WindowNotify::queue_ptr != NULL);
    if (!previously_initialized) {
        TR_DEBUG4 (WINDOW_NOTIFY, BIT_25, 0, "In    WNQueue::WNQueue(%s,%d) - Initializing the queue (%s) Count=%lld",
                   file, line, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());
        WindowNotify KLUDGE;
        KLUDGE.InitQueue ();

    }
    TR_DEBUG6 (WINDOW_NOTIFY, BIT_24, 0, "Exit  WNQueue::WNQueue(%s,%d), this=%08x, queue_ptr=%08x, previously_initialized=%d (%s)",
               file, line, this, WindowNotify::queue_ptr, previously_initialized, tr_program_name);
}

WNQueue::
WNQueue (int my_id, const char *exprName, const char *exprValue, int site)
  : file_name (NULL), line_number (0), block_id (my_id), expr_name(NULL),
    expr_value(NULL), expr_site(site)
{
    TR_DEBUG5 (WINDOW_NOTIFY, BIT_24, 0, "Enter WNQueue::WNQueue(%d), this=%08x, queue_ptr=%08x (%s) Count=%lld",
       my_id, this, WindowNotify::queue_ptr, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());

    if (exprName)
        expr_name = strdup(exprName);
    if (exprValue)
        expr_value = strdup(exprValue);
    
    previously_initialized = boolean (WindowNotify::queue_ptr != NULL);
    if (!previously_initialized) {
        TR_DEBUG3 (WINDOW_NOTIFY, BIT_25, 0, "In    WNQueue::WNQueue(%d) - Initializing the queue (%s) Count=%lld",
                   my_id, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());
        WindowNotify KLUDGE;
        KLUDGE.InitQueue ();

        //fprintf(stderr, "Process %d WNQueue (%d)\n", getpid(), my_id);
    }	
    TR_DEBUG5 (WINDOW_NOTIFY, BIT_24, 0, "Exit  WNQueue::WNQueue(%d), this=%08x, queue_ptr=%08x, previously_initialized=%d (%s)",
               my_id, this, WindowNotify::queue_ptr, previously_initialized, tr_program_name);
}




/*-------------------------------------------
        WNQueue::~WNQueue()
  -------------------------------------------*/
WNQueue::
~ WNQueue ()
{
    TR_DEBUG6 (WINDOW_NOTIFY, BIT_24, 0, "Enter WNQueue::~WNQueue(), this=%08x, queue_ptr=%08x, [%s,%d] (%s) Count=%lld",
               this, WindowNotify::queue_ptr, file_name, line_number, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());
    if (!previously_initialized) {
        WindowNotify KLUDGE;
        int events_sent = KLUDGE.SendQueue (block_id, expr_name, expr_value, expr_site);
        TR_DEBUG5 (WINDOW_NOTIFY, BIT_25, 0, "In    WNQueue::~WNQueue() - Sent the queue %d events [%s,%d] (%s) TransCount=%lld",
             events_sent, file_name, line_number, tr_program_name, ev_ExprGetTransactionCount ().GetInt64());
    }

    if (expr_name) free(expr_name);
    if (expr_value) free(expr_value);
    
    TR_DEBUG6 (WINDOW_NOTIFY, BIT_24, 0, "Exit  WNQueue::~WNQueue(), this=%08x, queue_ptr=%08x, previously_initialized=%d [%s.%d] (%s)",
               this, WindowNotify::queue_ptr, previously_initialized, file_name, line_number, tr_program_name);
}

/*-------------------------------------------
        WNQueue::DebugDump()
  -------------------------------------------*/
void WNQueue::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sWNQueue::DebugDump: this=%p: previously_initialized=%s, File=%s, Line=%d\n", 
             EV_NS(BaseSharedObject::Indent (indent)), this, EV_NS(BooleanName (previously_initialized)), EV_NS(file_name), line_number);
};                                       /* DebugDump() */


