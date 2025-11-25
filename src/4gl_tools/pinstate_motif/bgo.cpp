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
// This file initializes enVision pin state specific UI objects after BX gets done.

#include "tool_globals.hxx"
#include "include/evm_multimenu.hxx"
#include "include/Device.hxx"
#include "include/ev_motif_common.hxx"
#include "include/PinState.hxx"

static char save_state[16]; // ad-hoc save mechanism

pinstate_frame *pinstate_obj = NULL;
extern EV_Comm *parent_comm;
evm_multimenu *menu_control_pinstate;
extern Gcm *gcm;
extern evm_noname *object_holder;

void x_events_pinstate ( Widget, XtPointer, XEvent * );
void init_menu_pinstate ();
void do_name_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
void do_state_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
void do_sortpinname_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
void do_sortpinstate_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
extern void manage_stateDialog(int, int);
extern EVO_PinState *pinstate_holder;
extern "C" int name_sort (const void *n1, const void *n2, void* ptr);
extern "C" int state_sort (const void *n1, const void *n2, void* ptr);
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG

void
initialize_pinstate()
{
   TR_DEBUG1( OPERATOR_TOOL,BIT_2,0,"initialize_pinstate() --> window id = 0x%X", XtWindow(pinstateDrawingArea) );

   pinstate_obj = new pinstate_frame( gcm, pinstateDrawingArea, pinstateVScrollBar, commandTextField);

   XtAddEventHandler ( pinstateDrawingArea,  // catch events OD style
      ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
        | EnterWindowMask | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask,   // which events to handle, get the ones you need
      False, // handle non-maskable events
      (XtEventHandler)x_events_pinstate, // the callback to connect to
        NULL ); // client data pointer

   strcpy ( save_state, ".");

   TR_DEBUG0( OPERATOR_TOOL,BIT_2,0,"initialize_pinstate() exit" );
}

void
x_events_pinstate ( Widget drawingArea, XtPointer, XEvent *event )  // bgo-like event handler
{
  SharedMemory::lock shmLock;
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  int row = 0;
  int col = 0;
  int slider_size = 0, page_size = 0;
  static int first_expose = False;
  Dimension width = 0, height = 0;
  int row_max = 0;
  Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();

  switch ( event->type )
  {
     case Expose :
        TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() Expose");
	if ( first_expose == False ) {
	   pinstate_obj->clearWindow();
           XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
           pinstate_obj->setWindowExtents ( width, height );
	   pinstate_obj->regen_flat_loadpins( lb );
           row_max = pinstate_obj->num_loadpins();
           pinstate_obj->setLocalRows(row_max);
           pinstate_obj->setAppRows(row_max);
           pinstate_obj->setLocalCols(1);
           pinstate_obj->setAppCols(1);
	   pinstate_obj->update();
	   first_expose = True;
        if (pinstate_obj->getCreatedRows() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedRows()-2;
           EVM_configure_scrollbar ( pinstateVScrollBar,  pinstate_obj->getLocalRows(),
              slider_size, // slider size of the scrollbar
              1,  // step size ( arrow clicked size )
              page_size );  // page increment size of scrollbar
        }
	/* BQ
        if (pinstate_obj->getCreatedCols() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedCols()-2;
           EVM_configure_scrollbar ( pinstateHScrollBar, pinstate_obj->getLocalCols(), // maximum value of the scrollbar
              slider_size, // slider size of the scrollbar
              1,    // step size ( arrow clicked size )
              page_size );    // page increment size of scrollbar
        }
	*/
	}
	XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
	//BQ pinstate_obj->setWidth(-1, width/2);
	pinstate_obj->setWidth(0, width-pinstate_obj->getWidth(-1));
        pinstate_obj->update();
        pinstate_obj->draw_list();
        break;
     case ConfigureNotify :
        TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() ConfigureNotify");
        pinstate_obj->clearWindow();
        pinstate_obj->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        pinstate_obj->update();
        if (pinstate_obj->getCreatedRows() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedRows()-2;
           EVM_configure_scrollbar ( pinstateVScrollBar,  pinstate_obj->getLocalRows(),
              slider_size, // slider size of the scrollbar
              1,  // step size ( arrow clicked size )
              page_size );  // page increment size of scrollbar
        }
	/* BQ
        if (pinstate_obj->getCreatedCols() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedCols()-2;
           EVM_configure_scrollbar ( pinstateHScrollBar, pinstate_obj->getLocalCols(), // maximum value of the scrollbar
              slider_size, // slider size of the scrollbar
              1,    // step size ( arrow clicked size )
              page_size );    // page increment size of scrollbar
        } 
	*/
        XFlush( gcm->get_display() );
        break;
     case ButtonPress:
       TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() ButtonPress");
          if ( event->xbutton.button == 1 || event->xbutton.button == 3 ) {
             selectedBgo = pinstate_obj->findBgo ( event->xbutton.x, event->xbutton.y );
             if ( selectedBgo ) {
                lastTh = pinstate_obj->getSelectedBgo(); // get pointer to last selected BGO
                if ( lastTh ) {
                  lastTh->setSelect(0);
                  lastTh->show();
                }
                selectedBgo->setSelect(1); // try to set this BGO to selected
		if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) {
		   ev_ProcessTraversal( commandTextField, XmTRAVERSE_CURRENT );
                   selectedBgo->show();  // and process the real selected BGO
                   pinstate_obj->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
		   row = selectedBgo->getAppRow();
		   col = selectedBgo->getAppCol();
   		   // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   		   // contain format specifiers, so added "%s" format to the sprintfs below.
   		   // sprintf(buf, "%s", pinstate_obj->get_pinstate_string(row, col, 2) );
		   set_message_text( commandTextField, pinstate_obj->get_pinstate_string(row, col, 2) );
		}
             }
          }
          if ( event->xbutton.button == 2 ) {
             int dnd = pinstate_obj->DragStart ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
             if ( dnd == False ) // cant drag anything, lets try resizing it !
             {
                XRectangle Rc[1];
                Rc[0].x = Rc[0].y = 0;
                Rc[0].width = Rc[0].height = 32000;
                XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
                pinstate_obj->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
             }
          }
          if ( event->xbutton.button == 3 ) {
              int column = -1;
              if ( selectedBgo ) {
                 column = selectedBgo->getAppCol();
                 row = selectedBgo->getAppRow();
                 if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) {
		    menu_control_pinstate-> popup_menu ( column+1,  (XButtonPressedEvent*)event );
                 }
		 else {
                    if (row == -1) {
		       if (column==-1) {
		          menu_control_pinstate-> popup_menu ( 2,  (XButtonPressedEvent*)event );
		       }
		       else {
		          menu_control_pinstate-> popup_menu ( 3,  (XButtonPressedEvent*)event );
		       }
		    }
		    else menu_control_pinstate-> popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
		 }
              } 
	      else menu_control_pinstate-> popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
          }
       break;
     case EnterNotify :
       break;
     case LeaveNotify :
       pinstate_obj->DragCancel();
       pinstate_obj->stopDragArea( event->xcrossing.x, event->xcrossing.y );
     case ButtonRelease:
       TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() ButtonRelease");
       if ( event->xbutton.button == 2 ) { 
            pinstate_obj->DropSiteUpdate( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            pinstate_obj->stopDragArea( event->xbutton.x, event->xbutton.y );
        if (pinstate_obj->getCreatedRows() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedRows()-2;
           EVM_configure_scrollbar ( pinstateVScrollBar,  pinstate_obj->getLocalRows(),
              slider_size, // slider size of the scrollbar
              1,  // step size ( arrow clicked size )
              page_size );  // page increment size of scrollbar
        }
	/*
        if (pinstate_obj->getCreatedCols() > 2) {
           slider_size = page_size = pinstate_obj->getCreatedCols()-2;
           EVM_configure_scrollbar ( pinstateHScrollBar, pinstate_obj->getLocalCols(), // maximum value of the scrollbar
              slider_size, // slider size of the scrollbar
              1,    // step size ( arrow clicked size )
              page_size );    // page increment size of scrollbar
        }
	*/
        XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
	pinstate_obj->setWidth(0, width-pinstate_obj->getWidth(-1));
        pinstate_obj->update();
        pinstate_obj->draw_list();
       }
       break;
     case MotionNotify:
       TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() MotionNotify");
       if ( event->xmotion.state & Button2Mask  ) 
            pinstate_obj->motionDragArea( event->xmotion.x, event->xmotion.y );
       break;
     case KeyPress :
     case KeyRelease :
     default :
       TR_DEBUG0 ( OPERATOR_TOOL, BIT_3, 0, "x_events_pinstate() default");
       break;
   }
}

void
init_menu_pinstate ()
{

   menu_control_pinstate = new evm_multimenu ( pinstateDrawingArea, 4 );
   menu_control_pinstate->add_menu( 0, "nameMenu", (XtCallbackProc)do_name_menu );
   menu_control_pinstate->add_menu( 1, "stateMenu", (XtCallbackProc)do_state_menu );
   menu_control_pinstate->add_menu( 2, "sortnameMenu", (XtCallbackProc)do_sortpinname_menu );
   menu_control_pinstate->add_menu( 3, "sortstateMenu", (XtCallbackProc)do_sortpinstate_menu );

   menu_control_pinstate->add_menu_entry( 0, XmTITLE  );
   menu_control_pinstate->add_menu_entry( 0, XmSEPARATOR );
   menu_control_pinstate->add_menu_entry( 0, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 0, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 0, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 0, XmPUSHBUTTON );

   menu_control_pinstate->add_menu_entry( 1, XmTITLE  );
   menu_control_pinstate->add_menu_entry( 1, XmSEPARATOR );

   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // x  added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // 0 added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // 1 added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // P added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // z added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON ); // . added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmSEPARATOR );  // added 3-31-95 VG
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON );
   menu_control_pinstate->add_menu_entry( 1, XmPUSHBUTTON );

   menu_control_pinstate->add_menu_entry( 2, XmTITLE  );
   menu_control_pinstate->add_menu_entry( 2, XmSEPARATOR );
   menu_control_pinstate->add_menu_entry( 2, XmPUSHBUTTON );

   menu_control_pinstate->add_menu_entry( 3, XmTITLE  );
   menu_control_pinstate->add_menu_entry( 3, XmSEPARATOR );
   menu_control_pinstate->add_menu_entry( 3, XmPUSHBUTTON );

}

void
do_name_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
// 32_to_64_porting
   intptr_t number = reinterpret_cast<intptr_t>(client_data);
   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;
   int row = 0;
   int col = 0;

   selectedBgo = pinstate_obj->getSelectedBgo();
   if ( selectedBgo ) {
      row = pinstate_obj->getSelectRow();
      col = pinstate_obj->getSelectCol();
   }
   switch ( number ) {
   case 2 :  /* Cut */
      printf("Not implemented yet\n");
      break;
   case 3 :  /* Copy */
      printf("Not implemented yet\n");
      break;
   case 4 :  /* Paste */
      printf("Not implemented yet\n");
      break;
   case 5 :  /* Remove */
      printf("Not implemented yet\n");
      break;
   default:
      break;
   }
   pinstate_obj->update();
   pinstate_obj->draw_list();

}

void
do_state_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
// 32_to_64_porting
   intptr_t number = reinterpret_cast<intptr_t>(client_data);
   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;
   int row=0;
   int col = 0;

   selectedBgo = pinstate_obj->getSelectedBgo();
   if ( selectedBgo ) {
      row = pinstate_obj->getSelectRow();
      col = pinstate_obj->getSelectCol();
   }

   if ( object_holder->get_object() == NULL)  // if no object, create one HERE 3-31-95 VG
   {
     EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
     EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
     XFlush(gcm->get_display());            // now flush that message out quickly

       object_holder->object_change_tool_own ( (BaseSymbol *)new(BASE_SHMINFO) EVO_PinState ()  );

       EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
       EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly
   }

   switch ( number ) {
     case 2:   // x  added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "x" ); break;
     case 3:   // 0 added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "0" ); break;
     case 4:   // 1 added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "1" ); break;
     case 5:   // P added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "P" ); break;
     case 6:   // z added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "z" ); break;
     case 7:   // . added 3-31-95 VG
        pinstate_obj->set_pinstate_string( row, col, "." ); break;
     case 8:   // added 3-31-95 VG
       break;
   case 9 :  /* find... */
      manage_stateDialog(row, col);
      break;
   case 10 :  /* cut */
   // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   // contain format specifiers, so added "%s" format to the sprintfs below.
      sprintf(save_state, "%s", pinstate_obj->get_pinstate_string( row, col, 0));
      pinstate_obj->set_pinstate_string( row, col, ".");
      break;
   case 11 :  /* copy */
   // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   // contain format specifiers, so added "%s" format to the sprintfs below.
      sprintf(save_state, "%s", pinstate_obj->get_pinstate_string( row, col, 0));
      break;
   case 12 :  /* paste */
     pinstate_obj->set_pinstate_string( row, col, (const char *)save_state );
      break;
   default:
      break;
   }
   pinstate_obj->update();
   pinstate_obj->draw_list();

}

void
manage_stateDialog(int row, int col)
{

   Widget list_widget = NULL;
   XmString xmstr = NULL;

   if (! XtIsRealized(pinstateSelectionBox)) {
      XtUnmanageChild(XmSelectionBoxGetChild(pinstateSelectionBox, XmDIALOG_HELP_BUTTON));
   }
   xmstr = XmStringCreateLtoR( (char*)pinstate_obj->get_pinstate_string(row, col, NATURAL_FORMAT), XmSTRING_DEFAULT_CHARSET);
   list_widget = XmSelectionBoxGetChild(pinstateSelectionBox, XmDIALOG_LIST);
   XmListDeselectAllItems(list_widget);
   if (XmListItemExists(list_widget, xmstr)) {
      XmListSelectItem(list_widget , xmstr, True);
   }
   else {
      XtVaSetValues(pinstateSelectionBox, XmNtextString, xmstr, NULL);
   }
   XmStringFree( xmstr );
   XtManageChild(pinstateSelectionBox);

}

void
do_sortpinstate_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
// 32_to_64_porting
   intptr_t number = reinterpret_cast<intptr_t>(client_data);
   SharedMemory::lock shmLock;
   int i = 0, num=0;
   PackagePin **lpins = pinstate_obj->get_flatpins();

   for ( i=0; i<2500; i++ )
      if ( lpins[i] )
         num = i;  // num of valid ptrs
    num++;

   switch ( number ) {
   case 2 :  /* sort */
      qsort_r ((void *)lpins, num, sizeof (PackagePin*), state_sort, pinstate_obj );
      break;
   default:
      break;
   }
   pinstate_obj->update();
   pinstate_obj->draw_list();

}

int state_sort (const void *n1, const void *n2, void* ptr)
{
    SharedMemory::lock shmLock;
    PackagePin *b1 = *(PackagePin **) n1;
    PackagePin *b2 = *(PackagePin **) n2;
    EVO_PinState *pinstate_tmp = NULL;

    pinstate_frame* pPinstateObj = (pinstate_frame*)ptr;
    pinstate_tmp = pPinstateObj->getPinstate();
    char s1 = ' ';;
    char s2 = ' ';
    if ( b1 != NULL )
       s1 = pinstate_tmp->GetState(b1->GetPgid());
    if ( b2 != NULL  )
       s2 = pinstate_tmp->GetState(b2->GetPgid());
         return (s1 - s2);
}

void
do_sortpinname_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
// 32_to_64_porting
   intptr_t number = reinterpret_cast<intptr_t>(client_data);
   SharedMemory::lock shmLock;
   int i = 0, num=0;
   PackagePin **lpins = pinstate_obj->get_flatpins();

   for ( i=0; i<2500; i++ )
      if ( lpins[i] )
         num = i;  // num of valid ptrs
    num++;

   switch ( number ) {
   case 2 :  /* sort */
      qsort_r ((void *)lpins, num, sizeof (PackagePin*), name_sort, NULL );
      break;
   default:
      break;
   }
   pinstate_obj->update();
   pinstate_obj->draw_list();

}

int name_sort (const void *n1, const void *n2, void*)
{
    SharedMemory::lock shmLock;
    PackagePin *b1 = *(PackagePin **) n1;
    PackagePin *b2 = *(PackagePin **) n2;
    const char *s1 = "";
    const char *s2 = "";
    if ( b1 != NULL )
       if ( b1->GetPinName() != NULL ) s1 = b1->GetPinName();
    if ( b2 != NULL  )
       if ( b2->GetPinName() != NULL ) s2 = b2->GetPinName();
         return strcmp (s1, s2);
}

