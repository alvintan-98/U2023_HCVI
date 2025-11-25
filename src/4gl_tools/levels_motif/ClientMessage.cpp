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

#include <mtplib/mtp_client.hxx>
#include <lt_globals.hxx>
#include "include/ev_motif_common.hxx"
#include "levels_frame.hxx"
#include <time.h>
#define CLIENT_DATA(x) ((window_notify_data_field *)&((x)->xclient.data))

#define TIME_OUT 1.0  // num seconds
extern levels_frame *levels_obj;
extern EV_Comm *parent_comm;
extern evm_noname_privacy *object_holder;
extern Boolean enVision_site_locked();
//extern enVisionPcp *pcp;
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
void set_watch_cursor();
void UpdateStatus ( const char* string );  //86643 5/12/2004 VG 

// predicate returns true if the xevent in arg matches the xevent in event
extern "C" Bool predicate( Display * , XEvent *event, XPointer arg)
{
    Bool matches = False;
    if (arg && event)
    {
        XEvent *event_to_match = (XEvent*)arg;
        if (event->type == ClientMessage)
        {
            int16 message1 = CLIENT_DATA(event)->param1;
            int16 message2 = CLIENT_DATA(event)->param2;
            int16 message3 = CLIENT_DATA(event)->param3;
            int16 message4 = CLIENT_DATA(event)->param4;
            
            int16 message_to_match1 = CLIENT_DATA(event_to_match)->param1;
            int16 message_to_match2 = CLIENT_DATA(event_to_match)->param2;
            int16 message_to_match3 = CLIENT_DATA(event_to_match)->param3;
            int16 message_to_match4 = CLIENT_DATA(event_to_match)->param4;
            
            matches = ( (event_to_match->xclient.window == WindowID)  &&
                        (message_to_match1 == message1) && (message_to_match2 == message2) &&
                        (message_to_match3 == message3) && (message_to_match4 == message4) );
                  
            // for informational purposes to see all messages    
            TR_DEBUG2 (PSEQ_TOOL,(BIT_13) ,0, "%s ClientMessage %s",
                          matches?"gobbling":"", 
                          EV_Name_ev_action(message1) );   
                          
            // to only see gobbles                          
            if (matches) 
            {
                TR_DEBUG1(PSEQ_TOOL,(BIT_15), 0, 
                                    "gobbling ClientMessage %s",
                                    EV_Name_ev_action(message1) );     
            }             
        }            
    }
    return matches;
}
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

        // remove the rest of extactly same messages
        // remove the rest of extactly same messages
        // set a timer for how long we're going to look
        time_t start_time, current_time;
        start_time = current_time = time(NULL);
        
        // get the starting queue length
        int queue_len = QLength( gcm->get_display() );
        int starting_queue_length = queue_len;
        
        // while there is something in the queue, and we haven't gone past the original queue
        // length, and we haven't expired the time out, and we're still pulling things out
        // then keep looking for matches
        while ( queue_len > 0 && starting_queue_length > 0 
                && difftime(current_time, start_time) < TIME_OUT)
        {
            XEvent next_event;
        
            // XCheckIfEvent return true if we had a match in the queue -- false otherwise      
            if (XCheckIfEvent( gcm->get_display(), &next_event, 
                                (*::predicate), (XPointer)event))
            {
                starting_queue_length--; // remove one for the one we just pulled out
            }
            else
            {
                break; // there are no more matches so get on with it.
            }
            queue_len = QLength( gcm->get_display() );
            current_time = time(NULL);
        } 
	//if (pcp)
	 // pcp->collect_messages (message1, message2, message3, message4 );
        switch (message1)
        {
          case EV_DISPLAY_SITE_CHANGE: // multisite work
            {
		if(enVision_site_locked()) break;	// ignore if we're locked
                extern void ChangeSiteID( ev_SiteNumber );
                ChangeSiteID( EV_CURTP->GetDisplayableSite() );
                break;
            }
          case EV_CURSOR_CHANGE:
            reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
            break;
          case EV_ETEST:
          case EV_CTEST:
          case EV_WFCAPTURE: 
          case EV_GLOBAL_REFRESH :
            // set_message_text ( helpMessages, "EV_GLOBAL_REFRESH client message" );  // 8-4-93 VG
              
              // 85052 07-12-2005 MEM  force an update on our object
              // this means columns may have changed --- disappeared
              object_holder->object_change_comm_own ( levels_obj->getLevels() );
            break;
            case EV_DELETE :
                // 85052 07-12-2005 MEM  -- deal with the delete message!
              if ( object_holder->get_object() )
              {
                  levels_obj->setLevels ( NULL );
                  levels_obj->update_levels_frame();
                  object_holder->clear_object_reference();  // do these 1st, if not sooner
                  levels_obj->update();
                  levels_obj->draw_list();
              }
              break;
          case EV_CHANGE_USER_MODE :
	    // put something here...
            break;
          case EV_EXPR_ATTR_CHANGE :
            levels_obj->update();
            levels_obj->draw_list();
            break;

	  case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/10/04 VG
	    if ( message2 == EV_BEGIN_ACTIONS )
	      {
		if ( object_holder->get_object() )
		  {
		    UpdateStatus ( "Overlaying object, it will be reloaded upon completion." );  
		    char *oname = XmTextGetString (objNameText);
		    if ( oname ) overlay_object_name = strdup(oname); // save name for reload
 		    levels_obj->setLevels ( NULL ); 
        levels_obj->update_levels_frame();
		    object_holder->clear_object_reference();  // do these 1st, if not sooner
		    levels_obj->update();
		    levels_obj->draw_list();
		    set_watch_cursor();
		    set_message_text ( commandTextField, "" );
		    set_message_text ( objNameText, "" );
  		    XtFree((char*)oname );
		  }
 	      }
	    else if ( message2 == EV_END_ACTIONS )  // reload object from name
	      {
 		if ( overlay_object_name != NULL )
		  {
		    BaseSymbol *temp_lev = NULL;
		    SharedMemory::lock shmLock;
		    temp_lev = TR_FindSymbol ( overlay_object_name );
		    if ( temp_lev )
		      object_holder->object_change_comm_own ( temp_lev );
		    if (overlay_object_name) free (overlay_object_name);
		    overlay_object_name = NULL;
		    reset_tool_cursor();  // 8-4-93 VG enVisionInit.cxx
		    UpdateStatus ( "Done with object overlay operation." );  
 		  }
 	      }
	    break;

          case EV_CHANGE:
            // spam TR_DEBUG0( LWF_TOOL, BIT_3, 0, "EV_CHANGE client message" );
		if ( parent_comm != NULL )  // check for EV_Comm object present
		  {
		    SharedMemory::lock shmLock;
		    BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
		    if ( object_ptr != NULL )
		      {
			TR_DEBUG1( LWF_TOOL, BIT_3, 0, "EV_CHANGE PatternSequence is 0x%X", object_ptr );
			// object_holder->object_change_tool_own ( object_ptr );
			object_holder->object_change_comm_own ( object_ptr );
			Levels *levels = (Levels *)object_ptr; // EV_WAVEFORM_TABLE
      if (object_holder->is_object_accessible())
      {
          set_message_text ( objNameText, levels->GetName() );
          char buffer[132];
          if (levels->GetName() == NULL) {
            sprintf ( buffer, "Loaded Anonymous Levels Object" );
          }
          else {
            sprintf ( buffer, "Loaded %s", EV_NS(levels->GetName() ));
          }
          UpdateStatus ( buffer );  // 8-4-93 VG
      }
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
            levels_obj->update();
            levels_obj->draw_list();
            break;

          case EV_TEST_PROG:
          {
            switch(message2)
            {
              case EV_TP_NT_STARTBATCH: // starting a batch save like we're in an overlay MEM 08-23-2013 145836
            		if ( object_holder->force_get_object() )
            		  {
            		    UpdateStatus ( "Object will be reloaded upon completion." );  
                    char *oname = XmTextGetString (objNameText);
                    if(oname == NULL || *oname == '\0')
                    {
                      SharedMemory::lock shmLock;                  // ignore single point executions, they
                      /// this is an anonymous object and we need to save the fullname.
                      BaseSymbol* bs = object_holder->force_get_object();
                      oname = (char*)bs->GetFullName();
                      if( oname ) overlay_object_name = strdup(oname); // save name for reload 
                    }
                    else
                    {
                      overlay_object_name = strdup(oname); // save name for reload                 
                      XtFree((char*)oname );
                    }
                    oname = NULL;
             		    levels_obj->setLevels ( NULL ); 
                    levels_obj->update_levels_frame();
            		    object_holder->clear_object_reference();  // do these 1st, if not sooner
            		    levels_obj->update();
            		    levels_obj->draw_list();
            		    set_watch_cursor();
            		    set_message_text ( commandTextField, "" );
            		    set_message_text ( objNameText, "" );
   
            		  }
                break;

              case EV_TP_NT_ENDBATCH: // recover from a batch MEM 08-23-2013 145836
             		if ( overlay_object_name != NULL )
            		  {
            		    BaseSymbol *temp_lev = NULL;
            		    SharedMemory::lock shmLock;
            		    temp_lev = TR_FindSymbol ( overlay_object_name );
            		    if ( temp_lev )
            		      object_holder->object_change_comm_own ( temp_lev );
            		    if (overlay_object_name) free (overlay_object_name);
            		    overlay_object_name = NULL;
            		    reset_tool_cursor();  
                    if(temp_lev)
                    {
                      UpdateStatus("Object recreation complete.");
                    }
                    else
                    {            		    
                      UpdateStatus ( "Object was deleted." );  
                    }

             		  }
                break;

              case EV_TP_NT_STARTLIBCOMPILE: // compile has completed 
              {
                EV_TESTPROGSTATE state = EV_CURTP->GetState();
                if( state == EV_TP_LIBCOMPILING) // 129380 MEM added EV_TP_LIBCOMPILING
                {
                  if (executeButton) XtVaSetValues(executeButton, XmNsensitive, False, NULL); 
                }      
              }
              break;
              case EV_TP_NT_ENDLIBCOMPILE: // compile has completed 
              {
                if (executeButton) XtVaSetValues(executeButton, XmNsensitive, True, NULL); 
              }
              break;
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


