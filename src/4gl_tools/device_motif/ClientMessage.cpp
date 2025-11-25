////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val Greene (VG)
// Module:      ClientMessage.cxx
// Created:     5 2, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as Mylene maintains it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the callback handling code for the Digital Tool.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes

// C Includes

// Envision Includes
#include <mtplib/mtp_client.hxx>

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#include "tool_frames.hxx"
#include "tool_globals.hxx"

// CONSTANT DECLARATION *******************************************************
char **overlay_trl = NULL;
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG


// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************
extern EV_Comm *parent_comm;
extern Browser *Explorer;
extern ev_SiteNumber siteNumber;
// MODULE DECLARATIONS ********************************************************


// PROTOTYPES *****************************************************************    
void ChangeSiteID( ev_SiteNumber newID );
extern Boolean enVision_site_locked();
extern void dt_cleanup (int sig = 0);
extern void reset_tool_cursor( Window window_id, const char * str );
extern void RefreshTool(); 
void set_log ( EVO_Log *log_object );
void SetBusyCursor ( Widget widget, int to_set ); // in enVisionInit.cxx
void LoadObject(BaseSymbol *object_ptr);  // in enVisionInit.cxx

// make the trl in reverse order
// 0 = sermapName
// 1 = leaf
// 2 = ab name
// 3 == test program
char **gen_a_trl ( const char *abname, const char *leaf, const char *serMapName )
{ 
  if ( abname == NULL && leaf == NULL && serMapName == NULL) return NULL;
  char ** trlx = NULL;
  trlx = new char*[MAX_TRL];
  if ( trlx )
  {
      int nn = 0, count = 0;
      for ( nn=0; nn<MAX_TRL; nn++ ) trlx[nn] = NULL;

      if (serMapName)
      {
          trlx[count] = SHStrDup(serMapName);
          count++;
      }
      if ( leaf )
	  {
          trlx[count] = SHStrDup(leaf);
          count ++;
      }
      
      if ( abname )
      {
          trlx[count] = SHStrDup(abname);
          count ++;
      }
      
      trlx[count] = SHStrDup("Test Program" );
  }
  return trlx;
}


/*
 * FUNCTION:    ClientMessageHandler
 * PURPOSE:     Handle the messages sent from the optool or where ever.
 *              Digital tool handles a multiple of object types.
 */
extern const char *comm_context;
void ClientMessageHandler( Widget, XtPointer, XEvent *event ) 
{
    char buffer[128];
    comm_context = NULL;
    UpdateStatus("");
    if( event->type != ClientMessage ) {
        TR_DEBUG0( DEVICE_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
        // LTXtr09408 The Pattern Sequence tool will not grow with window.
        if( event->type == ConfigureNotify ) {
            TR_DEBUG2( DEVICE_TOOL, BIT_4, 0,"client_message_handler, ConfigureNotify %d,%d",
                       event->xconfigure.width, event->xconfigure.height);
        }
    }
    else {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        // remove the rest of extactly same messages
        int queue_len = QLength( DisplayP );
        for(int i=0; i < queue_len; i++) {
            XEvent next_match_event;
            XPeekEvent ( DisplayP, &next_match_event);
            int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
            int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
            int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
            int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
            if((next_msg1 == message1) && (next_msg2 == message2) &&
               (next_msg3 == message3) && (next_msg4 == message4) ) {
                // if event is exactly the same as previous one, remove it
                XNextEvent ( DisplayP, &next_match_event);
            }
        }
        sprintf ( buffer,
                  "PackageTool ClientMessage %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) serial = 0x%lX\n", 
                  EV_NS(EV_Name_ev_action(message1)), message1, message1, message2, message2,
                  message3, message3, message4, message4, event->xany.serial );		// 32_to_64_porting
        
	// fprintf( stderr, "%s", buffer );

	TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "%s", buffer );
	switch(message1) { 
	case EV_CURSOR_CHANGE :
	  reset_tool_cursor( XtWindow(mainWindow), "");
	  break;
	case EV_CHANGE :
	  TR_DEBUG0( DEVICE_TOOL, BIT_4, 0, "EV_CHANGE client message" );
	  if( parent_comm != NULL ) {  // check for EV_Comm object present
	    SharedMemory::lock shmLock;
	    char **mytrl = NULL;
        if ( Explorer && ( EV_CURTP->GetActiveLoadboard() != NULL )) { // mode switcher if active AB
           Explorer->ChangeEntryCell(1, 0);
           Explorer->ResyncObject( EV_CURTP->GetActiveLoadboard()->GetName() ); 
        }
	    BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
        comm_context = parent_comm->get_opt_uif1();
	    if ( object_ptr != NULL )
	      {
		TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "EV_CHANGE deviceTool is 0x%X", object_ptr );
		if ( object_ptr->GetType() == EV_LOADBOARD)
		  {
		    TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "EV_CHANGE LoadBoard is 0x%X", object_ptr );
		    // Note : object manager does not send the object over
		    if (object_ptr->GetName())
		      {
            if (Explorer) {
                if (comm_context && comm_context[0] != '\0')
                    mytrl = gen_a_trl (object_ptr->GetName(), "Serialization Map", comm_context);
                else
                    mytrl = gen_a_trl ( object_ptr->GetName(), NULL, NULL );
                Explorer->SetBrowserToPath( mytrl );

            }
			delete [] mytrl;
			mytrl = NULL;
		      }
		  }
		else if ( object_ptr->GetType() == EV_PIN_GROUP ) {
		  TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "EV_CHANGE PinGroup is 0x%X", object_ptr );
		  //  object manager does not send the object over
		  mytrl = gen_a_trl ( "Pin Groups", NULL, NULL );
		  if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
		  delete [] mytrl;
		  mytrl = NULL;
  		}
		else if ( object_ptr->GetType() == EV_PIN_TYPE ) {
		  TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "EV_CHANGE PinType is 0x%X", object_ptr );
		  //  object manager does not send the object over 
		  mytrl = gen_a_trl ( "Pin Types", NULL, NULL );
		  if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
		  delete [] mytrl;
		  mytrl = NULL;
 		}
		else if ( object_ptr->GetType() == EV_CONNECTION_SETUP ) {
		  TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "EV_CHANGE Setup is 0x%X", object_ptr );
		  //  object manager does not send the object over 
		  mytrl = gen_a_trl ( "Setup", NULL, NULL );
		  if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
		  delete [] mytrl;
		  mytrl = NULL;
 		}
		else if ( object_ptr->GetType() == EV_LOG ) {
		  // fprintf( stderr, "Log %s recieved\n", EV_NS(object_ptr->GetFullName()) );
		  if ( EV_CURTP->GetActiveLoadboard() != NULL )
		    {
		      mytrl = gen_a_trl ( EV_CURTP->GetActiveLoadboard()->GetName(),
					  "Graphics", NULL );
		      if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
		      delete [] mytrl;
		      mytrl = NULL;
		    }
		  EVO_Log *our_log = (EVO_Log *)object_ptr;
		  set_log (our_log);
		} else if (object_ptr->GetType() == EV_PIN ) {
            if ( EV_CURTP->GetActiveLoadboard() != NULL )
              {
                mytrl = gen_a_trl ( EV_CURTP->GetActiveLoadboard()->GetName(),
                        NULL, NULL );
                if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
                delete [] mytrl;
                mytrl = NULL;
              }
	      }
        }
	    else // unpack log object
	      {
		BaseSharedObject* temp1 = parent_comm->get_custom_data(); // get shmptr for pin expression
		ev_comm_dtype dtype = parent_comm->get_custom_dtype();
		switch (dtype)
		  {
		  case EV_LOG_DATA:
		    {
		      if ( EV_CURTP->GetActiveLoadboard() != NULL )
			{
			  mytrl = gen_a_trl ( EV_CURTP->GetActiveLoadboard()->GetName(),
					      "Graphics", NULL );
			  if ( Explorer ) Explorer-> SetBrowserToPath( mytrl );
			  delete [] mytrl;
			  mytrl = NULL;
			}
		      
		      TR_DEBUG1 (DEVICE_TOOL,BIT_3,0,
				 "RECIEVED EV_CHANGE ClientMessage: %x dtype = EV_LOG_DATA",
				 message1);
		      EVO_Log *our_log = (EVO_Log *)temp1;
		      TR_DEBUG1 (DEVICE_TOOL, BIT_3, 0,  "Got our_log = %X", our_log);
		      set_log (our_log);
		    }
		  default : break;
		  }
	      }
	    RefreshTool();
	    
	    // change cursor back to original
	    parent_comm->notify_parent(EV_CURSOR_CHANGE);
	  }
	  break;
	case EV_GLOBAL_REFRESH :
	  // significant changes has been made. Reexamine your data and update 
	  // as needed
	  TR_DEBUG0 ( DEVICE_TOOL,BIT_4,0,"EV_GLOBAL_REFRESH ClientMessage start");
	  {
	    SharedMemory::lock shmLock;
	    WNQueue ralph; 
	    RefreshTool();
	  }
	  TR_DEBUG0 ( DEVICE_TOOL,BIT_4,0,"EV_GLOBAL_REFRESH ClientMessage end");
	  break;
	case EV_RENAME :
	  // relative to registered objects
	  RefreshTool();
	  
	  break;
	case EV_QUEUED_EVENTS:  // expressions have changed
	  {
	    TR_DEBUG0 ( DEVICE_TOOL,BIT_4,0,"EV_QUEUED_EVENTS ClientMessage");
	    SharedMemory::lock shmLock;
	    WNQueue ralph; // collects number of events coming in and gives only the last
	    
	    RefreshTool();
	  }
	break;
	case EV_TEST_PROG:  // some test prog message is coming thru
	  {
	    TR_DEBUG0 ( DEVICE_TOOL,BIT_4,0,"EV_TEST_PROG, ClientMessage");
	    RefreshTool();
	  }
	break;
	case EV_DELETE:  // Currently registered object is being deleted
	  {
	    TR_DEBUG0 ( DEVICE_TOOL,BIT_4,0,"EV_DELETE ClientMessage");
	    if (PintypesFrame) 
	      PintypesFrame->ClearSubeditors(); // 130946 packagetool crashes after pintype delete
	    RefreshTool();
	  }
	break;
	case EV_TP_DELETE:  // SHUTDOWN TOOL
	  TR_DEBUG0( DEVICE_TOOL, BIT_4, 0, "EV_TP_DELETE client message" );
	  dt_cleanup( );
	  break;
	case EV_QUIT:
	  // parent tool has quit. Children must all quit.
	  TR_DEBUG0( DEVICE_TOOL, BIT_4, 0, "EV_QUIT client message" );
	  dt_cleanup( );
	  break;
	case EV_DISPLAY_SITE_CHANGE : // multisite work 
	  {
	  TR_DEBUG0( DEVICE_TOOL, BIT_4, 0, "EV_DISPLAY_SITE_CHANGE client message" );
  if (overlay_object_name != NULL ) return;
	    if(enVision_site_locked()) break;   // ignore if we're locked
	    ChangeSiteID( EV_CURTP->GetDisplayableSite() );
	    
	  }
	break;
	case EV_INTERTOOL:  // from one tool to another
	  TR_DEBUG0( DEVICE_TOOL, BIT_4, 0, "EV_INTERTOOL client message" );
	  RefreshTool();
	  
	  break;

	case EV_DISCONNECT: // object overlayed processing 88214 9-23-04 VG
	  if ( message2 == EV_BEGIN_ACTIONS ) // seek context information, clear tool.
	    {
	      UpdateStatus("Overlaying object, it will be reloaded upon completion.");
	      char *oname = XmTextFieldGetString( ActiveObject );
	      if ( oname ) overlay_object_name = strdup(oname); // save name for reload
	      SetBusyCursor ( mainWindow, True ); // in enVisionInit.cxx
	      Explorer->clear_no_sem();
	      XmTextFieldSetString ( ActiveObject, (char *)"" );
	      if ( CurrentEd ) 
		{
 		  LastSheet = NULL; // can't go back
		  TocFrame->empty_out();
		  CurrentEd->SetViewable ( False );
		  CurrentEd = (SheetEditor *)TocFrame; 
 		  CurrentEd->SetViewable ( True ); 
		}
	      XtFree ((char*)oname );
	    }
	  else if (message2 == EV_END_ACTIONS ) // reanimate tool after overlay 
	    {
	      BaseSymbol *temp_obj = NULL;
	      SharedMemory::lock shmLock;
	      if ( overlay_object_name )
		temp_obj = TR_FindSymbol ( overlay_object_name );

	      if (Explorer) // we need to set this up first in this tool.
		Explorer->load_basesymbol ( NULL );

	      if (CurrentEd)   
		  if (CurrentEd == TocFrame )
		    TocFrame->ExamineObject ( NULL );
	      
	      if ( EV_CURTP->GetActiveLoadboard() != NULL ) { // mode switcher if active AB
		Explorer->ResyncObject( EV_CURTP->GetActiveLoadboard()->GetName() ); 
	      }
	      else Explorer->ChangeEntryCell(1, 0);
	      
	      LoadObject(temp_obj);

	      if (overlay_object_name)
		{
		  free (overlay_object_name);
		  overlay_object_name = NULL;
		}
 	      SetBusyCursor ( mainWindow, False ); // in enVisionInit.cxx
 	 
	      UpdateStatus("Done with object overlay operation.");
	    }
	  break; 
	default : 
	  // set_message_text ( helpMessages, buffer );
	  TR_DEBUG1( DEVICE_TOOL, BIT_4, 0, "UNHANDLED %s", buffer ); 
	  break;
        }
    }
}

void ChangeSiteID( ev_SiteNumber newID )
{
   // 81709 04-22-2004 MEM
   TR_DEBUG1(DEVICE_TOOL,BIT_0,0,"New SiteID is %d",(int)newID);
   EV_SetToolTitle(WindowID, DisplayP,
         program_name, tr_sp->tshost,
         tr_sp->tcid, EV_CURTP->GetProgNumber(),newID);
   siteNumber = newID;  

   if (CurrentEd) {
       CurrentEd->Refresh(0);
   }
}
