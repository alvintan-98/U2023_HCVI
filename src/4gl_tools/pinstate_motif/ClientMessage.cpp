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

#include <tool_globals.hxx>
#include "include/EV_Comm.hxx"
#include "include/PinState.hxx"

extern pinstate_frame *pinstate_obj;
extern EV_Comm *parent_comm;
extern evm_noname *object_holder;
extern void reset_tool_cursor();
extern void exit_tool_really(int sig = 0);
extern void display_debug();
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
void set_watch_cursor();
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG

void client_message_handler( Widget, XtPointer, XEvent *event )
{
   if ( event->type != ClientMessage )
   {
      TR_DEBUG0( LWF_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
   }
   else
   {
     int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
     int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
     int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
     int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
     int queue_len = QLength(DisplayP); 
     for ( int ii=0; ii < queue_len; ii++)
       {
	 XEvent next_match_event;
	 XPeekEvent ( DisplayP, &next_match_event );
	 int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
	 int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
	 int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
	 int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
	 if ((next_msg1 == message1) && (next_msg2 == message2) &&
	       (next_msg3 == message3) && (next_msg4 == message4) )
	   {
	     // if event is exactly the same as previous one, remove it
	     XNextEvent (DisplayP, &next_match_event);
	   }
       }
     
     switch (message1)
     {
           case EV_CURSOR_CHANGE:
                 reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
                 break;
           case EV_ETEST:
           case EV_WFCAPTURE: 
           case EV_GLOBAL_REFRESH :
                 // set_message_text ( helpMessages, "EV_GLOBAL_REFRESH client message" );  // 8-4-93 VG
                 break;
           case EV_DELETE :
           case EV_CHANGE_USER_MODE :
                break;
           case EV_EXPR_ATTR_CHANGE :
	        pinstate_obj->update();
	        pinstate_obj->draw_list();
                break;

           case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	     if (message2 == EV_BEGIN_ACTIONS)
	     {
	       if (object_holder->get_object())
		 {
		   char *oname = XmTextGetString ( objNameText ); // get name out of tool, the object  
		   object_holder->clear_object_reference();         //LTXtr05295, 3-19-96 VG
		   UpdateStatus( "Overlaying object, it will be reloaded upon completion." );
		   set_message_text ( objNameText, "" );	  
		   set_message_text ( commandTextField, "" );
		   if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		   set_watch_cursor();
		   pinstate_obj->setPinstate(NULL);   // 3-31-95 VG
		   if (oname) XtFree((char*)oname );
		 }
	     }
	     else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
	       {
		 BaseSymbol *temp_ps = NULL;
		 if ( overlay_object_name != NULL )
		   {
		     SharedMemory::lock shmLock;
		     temp_ps = TR_FindSymbol ( overlay_object_name );
		     if ( temp_ps )
		       object_holder->object_change_comm_own ( temp_ps );
		     if (overlay_object_name) free (overlay_object_name);
		     overlay_object_name = NULL;
		     UpdateStatus( "Done with object overlay operation." );  
		     reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
		   }
	       }
	     break;
	     
           case EV_CHANGE:
                TR_DEBUG0( LWF_TOOL, BIT_3, 0, "EV_CHANGE client message" );
		if ( parent_comm != NULL )  // check for EV_Comm object present
		  {
		    SharedMemory::lock shmLock;
		    BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
		    if ( object_ptr != NULL )
		      {
			TR_DEBUG1( LWF_TOOL, BIT_3, 0, "EV_CHANGE PatternSequence is 0x%X", object_ptr );
			    // object_holder->object_change_tool_own ( object_ptr );
			object_holder->object_change_comm_own ( object_ptr );
			EVO_PinState *pinstate = (EVO_PinState *)object_ptr; // EV_WAVEFORM_TABLE
			set_message_text ( objNameText, pinstate->GetName() );
			char buffer[132];
			if (pinstate->GetName() == NULL) {
			  sprintf ( buffer, "Loaded Anonymous Levels Object" );
			}
			else {
			  sprintf ( buffer, "Loaded %s", EV_NS(pinstate->GetName() ));
			}
			UpdateStatus( buffer );  // 8-4-93 VG
		      }
		    // change cursor back to original
		    parent_comm->notify_parent(EV_CURSOR_CHANGE);
		  }
		break;
           case EV_TP_DELETE:  // SHUTDOWN TOOL
           case EV_QUIT:
              exit_tool_really();
              break;
           case EV_QUEUED_EVENTS:
	      /*
	      tr_count_filler();
	      pinstate_obj->update();
	      pinstate_obj->draw_list();
	      */
              break;
           default : 
              TR_DEBUG2( TOOL_CLASS, BIT_1, 0, 
                  "client message %d (%X) handled", message1,  message1); 
              break;
     }
   }
}

