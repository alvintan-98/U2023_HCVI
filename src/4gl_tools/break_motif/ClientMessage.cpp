/////////////////////////////////////////////////////////////////////////////////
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
//  History:  Rev    Date    Intls  Comments                                      //
//           ----  --------  -----  --------------------------------------------  //
//           R10.4 11-03-99   alam  Added AT_EVX_BREAKPOINT state notification    //
//           R7.0  02-18-98   JT    Use name object to create profile             //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// file that handles complex client message interactions.

///#include <mtplib/mtp_client.hxx>
///#include <include/sock_ipc.hxx>
///#include <include/ipc_msg.hxx>
#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif
#include <tool_globals.hxx>

//extern enVisionPcp *pcp;
static int break_number = -1;
static int break_size = -1;
//XWindowAttributes xwa;
static boolean start_time = ev_True;
void setup_break_togglebutton();     // LTXun23476  12-16-02 MEM

// for communication with child tools

/*int get_pcp(EV_TESTPROGSTATE state)
{
   switch ( state )
   {
      case EV_TP_READY:
       return ( PCPS_Ready );

      case EV_TP_RUNNING:
         return ( PCPS_Running );

      case EV_TP_BREAK:
         return ( PCPS_Break );

      case EV_TP_RESET:
         return ( PCPS_Reset );
      default:
         return ( PCPS_NONE );
   }
}*/

// 102082 fix yux hacking creation.cxx, sheesh.
//extern Widget nextBrktBtn; //hack to get the nextBreakPoint button
extern void enable_diag_loop_form(Boolean enableIt);

void client_message_handler( Widget widget , XtPointer, XEvent *event )
{
  TR_DEBUG1 ( OPERATOR_TOOL, BIT_10, 0,  "client_message_handler() entry serial %d", event->xany.serial);

  if ( event->type != ClientMessage )
    {
      TR_DEBUG0( OPERATOR_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
  else
    {
      int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
      int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
      int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
      int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
      TR_DEBUG9( OPERATOR_TOOL, BIT_1, 0,
		 "operatorTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) ) ",
		 EV_Name_ev_action(message1), message1, message1,
		 message2, message2, message3, message3, message4, message4 );
      switch (message1)
        {
	case EV_CURSOR_CHANGE:
        case EV_GLOBAL_REFRESH:
	  break;
	case EV_TP_DELETE:  // SHUTDOWN TOOL
	case EV_QUIT:
	  output_message ( __FILE__ ,__LINE__, "Please do EV_TP_DELETE,EV_QUIT  "); //5-30-97 VG
	  exit_tool( widget, False );
	  break;

       case EV_TEST_PROG:
	  {
	    TR_DEBUG2( OPERATOR_TOOL, BIT_10, 0,  "ot_go_cb_r() received EV_TEST_PROG, msg2=%d, msg3=%d",
		       message2,message3 );
	    switch(message2)
	      {
	      case EV_TP_NT_RESET:
		{
		  output_message ( __FILE__ ,__LINE__, "Please do EV_TP_NT_RESET"); //5-30-97 VG
		  // EV_CentralCommand(EV_CENTRAL_DORESET,NULL, 0, EV_CURTP->GetProgNumber(), 0);
		  //     reset_cb_r();
		  do_the_reset();
		}
	      break;
              case EV_TP_NT_TRIG:
                    setup_break_togglebutton();      // LTXun23476  12-16-02 MEM
                break;
	      case EV_TP_NT_BREAK:
		{
		  SharedMemory::lock shmLock;
		  if ( message3 < 0 ) return; // EV_GetTestProgPtr() does tr_assert on negative numbers
		  int old_break_size = break_size;
		  break_size = EV_CURTP->GetBreakSize();
		  TR_DEBUG3 ( OPERATOR_TOOL, BIT_8, 0,
			      "ot_go_cb_r() case EV_TP_NT_BREAK. break_size = %d, old size = %d, resetmode = %d",
			      break_size, old_break_size, tr_sp->reset_flag );
		  break_number = message3;   // remember which test program doing breakpoint
		  Chrptr1dArray *breakArray = EV_CURTP->GetBreakStack();
		  XmTextSetString(breakpointText, NULL);
		  for (int ii = 0; ii < break_size + 1; ii++)
		    {
		      char *str = (*breakArray)[ii].dref();
		      XmTextPosition pos = XmTextGetLastPosition(breakpointText);
		      XmTextInsert ( breakpointText, pos, str );
		      output_message ( __FILE__ ,__LINE__, str); //5-30-97 VG
		    }

		  /* the (break_size == old_break_size) code below must follow the dlg_replace_asciz_array() above */
		  if (break_size == old_break_size)
		      break_size--;           /* will make an equal break be seen as increment next time */
		  char buf[132];
		  sprintf(buf,"Breakpoint %d for Test Program %d head %d",
			  EV_CURTP->GetBreakId() , break_number, tr_sp->test_head+1 );
		  TR_DEBUG1 ( OPERATOR_TOOL, BIT_8, 0,
			      "ot_go_cb_r() case EV_TP_NT_BREAK. message = %s", EV_NS(buf) );
		  XtVaSetValues( XtParent(breakWindow), XmNtitle, buf, XmNiconName, buf, NULL );
		  output_message ( __FILE__ ,__LINE__, buf); //5-30-97 VG
                  //if it's enter breakpoint, set breakpoint state; if it's exit breakpoint, don't set it
                  if (message4 == 0) //(from EV_CURTP->PushBreakPt)
                      {
                      EV_CURTP->SetState(EV_TP_BREAK);
                      EV_CURTP->Notify(EV_TP_NT_SHOW_STATE,0,0);
                      XtVaSetValues( breakpointnextbreakpointButton, XmNsensitive, True, NULL); //nextBrktBtn

                      // 105757 01/20/2006 MEM
                      if (EV_CURTP->DiagBreakpointValid())
                      {
                          enable_diag_loop_form(True);
                      }
                  }
                  else //message4 == 1 (from EV_CURTP->PopBreakPt)
                      {
                      //while it's running don't allow next break
                      XtVaSetValues( breakpointnextbreakpointButton, XmNsensitive, False, NULL); //nextBrktBtn

                      // 105757 01/20/2006 MEM
                      if (EV_CURTP->DiagBreakpointValid())
                        {
                        enable_diag_loop_form(False);
                        }
                      }
		  establish_TestTool_context();
		  {
            // If we've already raised the BreakPoint Tool
            // let's just not keep raising it for EVERY breakpoint hit
            // It's kind of annoying and removes focus from TestTool for keyboard shortcuts
            static bool hasBeenRaised = false;
            if (!hasBeenRaised)
            {
		        UnisonRaiseTool (DisplayP, WindowID);
                hasBeenRaised = true;
            }
 		  }
		  TR_DEBUG2 ( OPERATOR_TOOL, BIT_8, 0,
			      "ot_go_cb_r() case EV_TP_NT_BREAK manage brkpt. brksize = %d, msg = %s", break_size, EV_NS(buf) );
		}

	      break;

              case EV_END_OF_TEST:
              {
                  SharedMemory::lock shmLock;
                  break_size = EV_CURTP->GetBreakSize();
                  if (break_size < 0) // program really finished running
                  {
                      break_number = 0;
                      if ( tr_sp->test_head == 0 )
                         XtVaSetValues( XtParent(breakWindow), XmNtitle, "BreakPoint head 1",
                                    XmNiconName, "BreakPoint head 1", NULL );
                      else XtVaSetValues( XtParent(breakWindow), XmNtitle, "BreakPoint head 2",
                                    XmNiconName, "BREAKPOINT head 2", NULL );
                      XmTextSetString ( breakpointText, (char *)"" );
                      iconify_tool();
                      EV_CURTP->SetState(EV_TP_READY);
                      EV_CURTP->Notify(EV_TP_NT_SHOW_STATE,0,0);
                      TR_DEBUG0 ( OPERATOR_TOOL, BIT_8, 0, "ot_go_cb_r() case EV_TP_NT_BREAK. break_size = -1, returning." );
                      output_message ( __FILE__ ,__LINE__, "breakpoint done" ); //5-30-97 VG
                   }
                break;
              }
	      default:
		break;
	      } // switch
	  }  // share memory
	break;  // EV_TEST_PROG
	default :
	  TR_DEBUG9(OPERATOR_TOOL,BIT_10,0,"operatorTool unhandled client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
		    EV_Name_ev_action(message1), message1, message1, message2, message2, message3, message3, message4, message4 );
	  break;
        }
    }
  TR_DEBUG0 ( OPERATOR_TOOL, BIT_10, 0,  "client_message_handler() exit. \n");

}

////// call TestTool //////////////////////////////////////////////
void establish_TestTool_context() // 10-29-92 VG
{
  SharedMemory::lock shmLock;
  EV_Comm *comm = NULL;
  EVO_FlowNode *flownode = EV_CURTP->GetActiveEVOFlowNode();
  TR_DEBUG0 (OPERATOR_TOOL, BIT_6, 0, "establish_TestTool_context()" );

  if (flownode)
    {
      BaseSymbol *exec = flownode->GetExecuteObj();
      if (exec)
        {
          if (EVT_OBJ_IS_CTEST(exec)) comm = ttd_comm;
          else if (EVT_OBJ_IS_ETEST(exec)) comm = ettd_comm;

          if (comm && comm->get_child_wid())
            {
              TR_DEBUG2 (OPERATOR_TOOL, BIT_6, 0, "establish_TestTool_context() comm = %X, fn = %X", comm, flownode);
              comm->set_object_type (exec->GetType());
              if (comm->change_object(flownode))
                  set_watch_cursor();
              else
		{
		  // tr_error_handler( ERR_EVERROR, OPERATOR_TOOL, ERR_TR, "ERROR_1_STR",
		  //    0,__FILE__,__LINE__, "EV_Comm failed to spawn TestTool");
		  // dont annoy the user any more than this .... 86643
		   XBell(XtDisplay(breakWindow), 0);
		}
            }
        }
    }
}


void break_continue_cb_r()
{
  TR_DEBUG1(OPERATOR_TOOL,BIT_1,0,"Enter break_continue_cb_r() break_number = %d ", break_number );

  // if ( break_number > 0 ) // added 5-21-98 VG
  if ( EV_CURTP->GetState() == EV_TP_BREAK )
    {   // LTXsj22539 breakpoint integration 8-18-98 VG
        TR_DEBUG0 ( OPERATOR_TOOL, BIT_6, 0, "send EV_Command(EXEC_CONTINUE)");
        //evtc takes care of setting up the right state and notification
      // EV_MsgToGhostNo(EXEC_CONTINUE,break_number);

        // 105757 01/20/2006 MEM
        if (EV_CURTP->DiagBreakpointValid())
        {
            EV_CURTP->StopDiagLoop();
            enable_diag_loop_form(False);
        }
        EV_Command(EXEC_CONTINUE);
    }
  else
    {
      XmTextSetString ( breakpointText, (char *)"\n\n\n\t\tNot at a Breakpoint." );
    }
  TR_DEBUG0(OPERATOR_TOOL,BIT_1,0, "Exit break_continue_cb_r()");
}

char *get_breapoint_stats()  // 2-23-93 VG
{
   static char buf[80];
   memset( buf, 0, sizeof( buf ));
   sprintf(buf,"Breakpoint %d for Test Program %d", EV_CURTP->GetBreakId(), break_number );
  return ( buf );
}


void reparent_evo_icons () // finds all existing EVO_Icons in SM and reparents them to the new ot wid
{
    SharedMemory::lock shmLock;
    int num = 0;
    char_list_xt *Items = NULL;  // char list object for converting char** list to motif
    EVO_Icon *my_icon = NULL;

    TR_DEBUG0 ( UI_SUPPORT, BIT_0, 0, "enter reparent_evo_icons" );
    num = TR_GetNumOfNames ( EV_ICON );
    TR_DEBUG1 ( UI_SUPPORT, BIT_0, 0, "reparent_evo_icons found %d entries", num );
    if ( num > 0 )
    {
       Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
       TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, EV_ICON );

       for ( int icons=0; icons<num; icons++)
       {
          my_icon = (EVO_Icon *)TR_FindSymbol( Items->get_entry(icons), EV_ICON );
          if ( my_icon )
          {
            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(DisplayP);            // now flush that message out quickly

            my_icon -> Destruct();
            my_icon = NULL;

            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                               // Note that we're sort of hacking this but, we want the flow tool
                                                               // to reread the subflow when this message is recieved
            XFlush(DisplayP);            // now flush that message out quickly
          }
       }
       delete Items;
    }
    TR_DEBUG0 ( UI_SUPPORT, BIT_0, 0, "enter reparent_evo_icons" );
}

