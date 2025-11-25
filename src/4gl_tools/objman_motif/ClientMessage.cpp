////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// file that handles complex client message interactions.


#include "tool_globals.hxx"
#include "include/wnid.hxx"

extern int16 my_sender_id;
extern int16 sender_id;
extern int16 command_id;

extern Gcm *gcm;
extern void load_list();
extern void load_selected_list();
extern void reset_tool_cursor();
extern void set_message_text( Widget, char* );
extern void enable_menu_bar();
extern void disable_menu_bar();
extern obj_frame *upperArea;
void UpdateStatus (const char* string ); //86643 5/12/2004 VG
void AlertStatus (const char* string ); //86643 5/12/2004 VG

void client_message_handler( Widget widget, XtPointer , XEvent *event )
{
  char bufx[1024];
  SharedMemory::lock shmLock;
  
  if ( event->type != ClientMessage )
    {
      TR_DEBUG0( TOOL_CLASS, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
  else
    {
      int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
      int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
      int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
      int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
      
//       sprintf ( bufx, "client message %d %d %d", message1, message2, message3 );
//       fprintf ( stderr, "OMT %s\n", bufx );
     
      int queue_len = QLength( gcm->get_display()); // a.k.a the Shelley Jeng voyeur function
      XEvent next_match_event;
      for ( int ii=0; ii < queue_len; ii++)
	{
	  XPeekEvent ( gcm->get_display(), &next_match_event );
	  int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
	  int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
	  int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
	  int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
	  if ((next_msg1 == message1) && (next_msg2 == message2) &&
	      (next_msg3 == message3) && (next_msg4 == message4) )
	    {
	      // if event is exactly the same as previous one, remove it
	      XNextEvent (gcm->get_display(), &next_match_event);
	    }
	}
        sprintf ( bufx, "client message %d %d %d", message1, message2, message3 );
	//       fprintf ( stderr, "OMT %s\n", bufx );
	// set_message_text( message_text, bufx );
	TR_DEBUG1( LWF_TOOL, BIT_1, 0, "OMT: %s" , bufx );
	
	switch (message1)
	  {
	  case EV_CURSOR_CHANGE:
	  reset_tool_cursor();
	  break;
	case EV_DELETE:
	  {
	    load_list(); // Load lower area
	  }
	break;
	case EV_TEST_PROG:
	  {
	    TR_DEBUG2( LWF_TOOL, BIT_1, 0, "OMT: EV_TEST_PROG message %d %d", message2, message3 );
	    if ( message2 == EV_OBJECT_NEW  )
	      {
		UpdateStatus( "New object, loading..." );
		load_list();  
	      }
	    if ( message2 == EV_OBJECT_DEL )
	      {
		UpdateStatus( "Object deleted, loading..." );
		load_list();  
	      }
	  }
	break;
	case EV_TP_DELETE:  // SHUTDOWN TOOL
	case EV_QUIT:
	  exit_tool( widget, False );
	  break;
	case EV_LOAD_TP:
	  {
	    if (my_sender_id != 1) 
	      {
		UpdateStatus( "Loading..." );
		XFlush(DisplayP);
		disable_menu_bar();
		gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );
	      }
	  }
	break;
	case EV_END_LOAD_TP:
	  {
	    if (my_sender_id != 1) 
	      {
		ev_remove_wnid_rec(my_sender_id);
		sender_id = my_sender_id = 1;
		TR_SwitchTestProgram(message2);
		// BQ XtVaSetValues(loadButton, XmNsensitive, False, NULL);
		load_list();
		enable_menu_bar();
		reset_tool_cursor();
		UpdateStatus ("Loading Completed." );
	      }
	  }
	break;
	case EV_SAVE_TP:
	  {
	    if (my_sender_id != 1) 
	      {
		UpdateStatus( "Saving..." );
		XFlush(DisplayP);
		disable_menu_bar();
		gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );
	      }
	  }
	break;
	case EV_END_SAVE_TP:
	  {
	    if (my_sender_id != 1) 
	      {
		ev_remove_wnid_rec(my_sender_id);
		sender_id = my_sender_id = 1;
		enable_menu_bar();
		reset_tool_cursor();
		UpdateStatus ("Saving Completed." );
	      }
	  }
	break;
	default : 
	  TR_DEBUG2( TOOL_CLASS, BIT_1, 0, 
		     "client message %d (%X) handled", message1,  message1); 
	  break;
	}
    }
}
