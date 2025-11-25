////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#include <Xm/DialogS.h>
#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#include "bfWindow.hxx"

extern evm_noname *object_holder;
void establish_context(char *);
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
extern int_resource *ViewState;
extern EVO_FlowNode * get_selected_sheet_fn();
extern bfNode *get_known_flownode ();


spec_frame::spec_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
{
   commandLine = cmd;
   vScroll = vsb;
   hScroll = hsb;
   dArea = da;
   if ( da )
   {
       local_coord = new iCOORD;
       local_coord->swid = XtWindow(da);
       local_coord->setScaling ( 1.0, 1.0 );     // scaling
       local_coord->setLimits ( 0, 0, 1024, 1024 );  // viewport origin
       local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
       local_coord->setViewportExtents ( 1024, 1024 );  // viewport origin
   }
   setBgoPointers ( local_coord, lgcm, None );
   setWidth(-1,200);
}

spec_frame::~spec_frame() // destructor, clean up everything
{
   delete local_coord;
   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;
}

void spec_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"spec_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void spec_frame::clearWindow()
{
  if ( local_coord->getSwid() == 0 ) // window id was not valid on creation!
      local_coord->setSwid ( XtWindow(dArea) ); // try to re-install.

  if ( XtWindow(dArea) > 0 )
     XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void spec_frame::simpleConnect()
{

  SharedMemory::lock shmLock;  // get semaphore
  int arow = -1 , acol = -1, count = 0;

   for ( count=0; count<cache_length; count++ ) {
      if ( bgo_cache[count] != NULL )
         if ( bgo_cache[count]->getSafe() == True ) {
            arow = bgo_cache[count]->getAppRow();
            acol = bgo_cache[count]->getAppCol();
            if ( arow < 0 ) {
                bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
            }
            if ( arow == -1 && acol == -1 ) { // install row counts
                 bgo_cache[count]->labelString ( "Test Name" );
            }
            else if ( arow == -1 && acol == 0 ) { // install row counts
                 bgo_cache[count]->labelString ( "Majorld" );
            }
            else if ( arow == -1 && acol == 1 ) { // install row counts
                 bgo_cache[count]->labelString ( "AC_Spec" );
            }
            else if ( arow == -1 && acol == 2 ) { // install row counts
                 bgo_cache[count]->labelString ( "DC_Spec" );
            }
            else if ( arow == -1 && acol == 3 ) { // install row counts
                 bgo_cache[count]->labelString ( "Timer_Spec_Return" );
            }
            else { // install app specific data strings
                 bgo_cache[count]->labelString ( "" );
            }
         }
   }

}

int
spec_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{

    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
       int row = selectedBgo->getAppRow();
       if ( row >= 0 )
         if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE ) {
            if ( modifier_key & ControlMask ) {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
            }
            else {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
            }
            setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
            setDropStatus( True );
         }
   }
   return ( getDropStatus() );
}

void
spec_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{

   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;

   if ( getDropStatus() == True ) {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo ) {
         SharedMemory::lock shmLock;
         int row = selectedBgo->getAppRow();
         int col = selectedBgo->getAppCol();
         int udrag_row = getDragSource(EV_DRAG_ROW);
         int udrag_col = getDragSource(EV_DRAG_COL);
         if ( row == -1 ) {
            set_message_text( commandText, NULL );
            UpdateStatus ( "Incorrect destination for drag and drop operation" );
            setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_message_text( commandText, NULL );
            //set_message_text( helpMessages, NULL );
	    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
	    return;
	 }
         if ( modifier_key & ControlMask ) {  // copy
	   //printf("Copy from %d,%d to %d,%d\n", udrag_row,udrag_col,row,col);
	 }
	 else {  // move
	   //printf("Move from %d,%d to %d,%d\n", udrag_row,udrag_col,row,col);
	 }

      }
      set_message_text( commandText, NULL );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
   }

}


// with the concurrent test project, there was a decision to
// support only 1 majorID, this will be enforced. 138372
#define CTNUMMID 1

//Removed MajorIdSheet class for SPR 144507

// pass the parent for the dlog. Probably going to be a main_window variation
// dlog_name is the X name of the dialog allowing for you to have multiples if
// you needed and still be ok w/ GUITEST. by default dlog_name is majorIdDialog
MajorIdDlog::MajorIdDlog(Widget parent, Gcm *global_gcm, const char * dlog_name)
: m_dlog_box(NULL), m_main_form(NULL), m_global_gcm(global_gcm), _newfnode(NULL)
{
    // create the basic dialog
    create_dlog(parent, "Major ID Expression", dlog_name);
}

MajorIdDlog::~MajorIdDlog()
{
}


// these three function create the main sections of the CalObjectDlog.
// create_dlog is the over all dialog
void MajorIdDlog::create_dlog(Widget parent, const char * title, const char * dlog_name)
{
    Cardinal ac = 0;
    Arg      args[256];
    Cardinal cdc = 0;
    Boolean  argok = False;
    int dlog_width = 490;
    int dlog_height = 250;

    const char * name = dlog_name;
    if (name == NULL || *name == '\0')
    {
        name = "majorIdDialog";
    }

    ac = 0;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNtitle, title); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 108363 06-13-2006 MEM
    XtSetArg(args[ac], XmNnoResize, False); ac++;             // 108363 06-13-2006 MEM
    XtSetArg(args[ac], XmNwidth, dlog_width); ac++;
    XtSetArg(args[ac], XmNheight, dlog_height); ac++;
    Widget dlog = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args,  ac);

    ac = 0;
    argok = False;
    {
        XmString    tmp0;

        tmp0 = (XmString) BX_CONVERT(dlog, "", XmRXmString, 0, &argok);
        XtSetArg(args[ac], XmNselectionLabelString, tmp0); if (argok) ac++;
        tmp0 = (XmString) BX_CONVERT(dlog, "Resync MajorIds", XmRXmString, 0, &argok);
        XtSetArg(args[ac], XmNapplyLabelString, tmp0); if (argok) ac++;
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 108363 06-13-2006 MEM
        XtSetArg(args[ac], XmNnoResize, False); ac++;             // 108363 06-13-2006 MEM
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, dlog_width); ac++;
        XtSetArg(args[ac], XmNheight, dlog_height); ac++;
        m_dlog_box = XmCreateSelectionBox(dlog, (String)"majorIdSelectionBox", args, ac);

        /*
         * Free any memory allocated for resources.
         */
        XmStringFree((XmString)tmp0);
    }

    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_TEXT) );
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_SELECTION_LABEL ));

    XtAddCallback(m_dlog_box, XmNmapCallback, MajorIdDlog::map_major_id, (XtPointer)this);
    XtAddCallback(m_dlog_box, XmNcancelCallback, MajorIdDlog::cancel_major_ids, (XtPointer)this); //CallBack for Cancel button on MajorId Dlog SPR144507

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
    XtSetArg(args[ac], XmNnoResize, False ); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 422); ac++;	//SPR144507
    XtSetArg(args[ac], XmNheight, 66); ac++;	//SPR144507
    m_main_form = XmCreateForm(m_dlog_box, (String)"majorIdForm", args, ac);
    XtManageChild(m_main_form);

	//Add ExpressionLabel, ExpressionText, ValueLabel, ValueText on the MajorId Dlog SPR144507

    ac = 0;
    XtSetArg(args[ac], XmNbackground,
        BX_CONVERT(m_main_form, "Gray",
        XmRPixel, 0, &argok)); if (argok) ac++;
    XtSetArg(args[ac], XmNx, 97); ac++;
    XtSetArg(args[ac], XmNy, 33); ac++;
    XtSetArg(args[ac], XmNwidth, 325); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    XtSetArg(args[ac], XmNeditable, False); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, False); ac++;
    eValueText = XmCreateText(m_main_form,
        (String) "eValueText" /* Fix for -Wwrite-strings */,
        args,
        ac);
    XtManageChild(eValueText);

    ac = 0;
    XtSetArg(args[ac], XmNx, 97); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 325); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    eExpressionText = XmCreateText(m_main_form,
        (String) "eExpressionText" /* Fix for -Wwrite-strings */,
        args,
        ac);
    XtManageChild(eExpressionText);
    XtAddCallback(m_dlog_box, XmNokCallback, MajorIdDlog::ok_major_ids, (XtPointer)eExpressionText);

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 33); ac++;
    XtSetArg(args[ac], XmNwidth, 65); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    eValueLabel = XmCreateLabel(m_main_form,
        (String) "eValueLabel" /* Fix for -Wwrite-strings */,
        args,
        ac);
    XtManageChild(eValueLabel);

    ac = 0;
    XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 82); ac++;
    XtSetArg(args[ac], XmNheight, 33); ac++;
    eExpressionLabel = XmCreateLabel(m_main_form,
        (String) "eExpressionLabel" /* Fix for -Wwrite-strings */,
        args,
        ac);
    XtManageChild(eExpressionLabel);

	///////////////////////////////////////////////////////////////////////////////////

    // heres the final bit of magic, add the resize handler so that when the
    // selectionbox gets resized, we go and adjust the inards ourselves. 108363 06-13-2006 MEM
    XtAddEventHandler ( m_dlog_box, StructureNotifyMask, False,
                       (XtEventHandler)resize_handler, (XtPointer)m_main_form );
}


// zap the cache and redraw on both sheets
void MajorIdDlog::RefreshAll()
{
    if (XtIsManaged(m_dlog_box))
    {
		//SPR144507
	bfNode *bn = get_known_flownode(); // returns single selected flownode 2-9-95 VG
	bfNode *bnold = get_view_bfn(FT_MAJI); // get the old viewed bfNode

	if ( bn == NULL && bnold == NULL ) return; // were cool, get out
	else if ( bn != NULL && bn == bnold ) return; // same bfnode, get out
	else if (bn == NULL && bnold ) // clear out dialog.
	{
	    set_view_bfn ( FT_EXEX, bn );
	    set_motif_text ( MajorIdDlog::eExpressionText, "" );
	    set_motif_text ( MajorIdDlog::eValueText, "" );
	}
	else if(bn) // we have new content, we go a flow node
	{
	    set_view_bfn ( FT_EXEX, bn );
	    EVO_FlowNode *fn = bn->flownode(); // returns single selected flownode 2-9-95 VG
	    if ( fn )
	    {
		SharedMemory::lock shmLock;
		const Expr *expr =  fn->GetTestIDExpr();
		set_motif_text ( MajorIdDlog::eExpressionText, expr->GetString() );
		char str[1024];
		memset(str, 0, sizeof(str));
		double dvalue = expr->GetValue();
		if ( dvalue < 1000000000000000.0 )  // we didnt overflow the int64, so keep
		{ //showing interger. Numbers bigger than this get off by 1 issues
			int64 ivalue = (int64) tr_round(dvalue,1e-14);   // round-ish
			sprintf( str, "%ld", ivalue );
		}
		else // we have problems, revert to old double display
			sprintf( str, "%s", expr->DisplayCell(ev_ShowValue));
		set_motif_text ( MajorIdDlog::eValueText, str );
	    }
	}
    }
}

void MajorIdDlog::SyncMajorIds()
{
    if (XtIsManaged(m_dlog_box))
    {
        RefreshAll();
    }
}

void MajorIdDlog::Show()
{
    // manage the dlog
    XtManageChild(m_dlog_box);
}

void MajorIdDlog::Hide()
{
    // unmanage the dlog
    XtUnmanageChild(m_dlog_box);
}

//Callback of OK Button on MajorId Dlog SPR144507
void MajorIdDlog::ok_major_ids( Widget w, XtPointer client_data, XtPointer call_data)
{
    Widget eExpressionText = (Widget) client_data;
    char * value = XmTextGetString(eExpressionText);
    bfNode *bn = get_known_flownode(); // returns single selected flownode 2-9-95 VG
    bfNode *bnold = get_view_bfn(FT_MAJI); // get the old viewed bfNode

    if ( bn == NULL && bnold == NULL ) return; // were cool, get out
    else if ( bn != NULL && bn == bnold ) return; // same bfnode, get out
    else if (bn == NULL && bnold ) // clear out dialog.
    {
	set_view_bfn ( FT_EXEX, bn );
    }
    else if(bn) // we have new content, we go a flow node
    {
	set_view_bfn ( FT_EXEX, bn );
	EVO_FlowNode *fn = bn->flownode(); // returns single selected flownode 2-9-95 VG
	if ( fn )
	{
             SharedMemory::lock shmLock;
	     fn->SetTestID(value);
	}
    }
}

//Callback of Cancel Button on MajorId Dlog SPR144507
void MajorIdDlog::cancel_major_ids( Widget, XtPointer client_data, XtPointer )
{
    MajorIdDlog * this_dlog = (MajorIdDlog*)client_data;
    if (this_dlog)
    {
        this_dlog->SyncMajorIds();
    }
}

void MajorIdDlog::map_major_id( Widget, XtPointer client_data, XtPointer )
{
    MajorIdDlog * this_dlog = (MajorIdDlog*)client_data;
    if (this_dlog)
    {
        this_dlog->RefreshAll();
    }
}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
void MajorIdDlog::resize_handler ( Widget, XtPointer client, XEvent *event)
{
    switch( event->type ) {
        case ConfigureNotify :
            {
                Widget main_area = (Widget)client;
                Dimension height = 0;
                if (main_area) {
                    XtVaGetValues(main_area, XmNheight, &height, NULL);
                    // MJ_BUTTON_HEIGHT represents the area that the buttons
                    // use of the entire selection box.
                    height = ((event->xconfigure.height - MJ_BUTTON_HEIGHT) > 0)
                                ? event->xconfigure.height - MJ_BUTTON_HEIGHT
                                : height;
                    XtVaSetValues(main_area, XmNheight, height, NULL);
                }
            }
            break;
        default:
            break;
    }
}


////////////////////////////////////////////////////////////////////////////////////////
//
// 117879
//
// Need a menu popup that has two tables of arbitrary length (presently
// there is only a single item in each but over time both lists will grow).
//
// The first list is called "Program Mode Settings" and contains the following fields:
//
////////////////////////////////////////////////////////////////////////////////////////

extern ModeSettingsDlog *modeSettingDialog;

// create_dlog - creates the main ModeSettingsDlog dialog
void ModeSettingsDlog ::create_dlog(Widget parent, const char * title, const char * dlog_name)
{
  Cardinal ac = 0;
  Arg      args[256];
  Cardinal cdc = 0;
  Boolean  argok = False;

  const char * name = dlog_name;
  if (name == NULL || *name == '\0')
    {
      name = "Mode Settings Dialog";
    }

  ac = 0;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNtitle, title); ac++;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
  XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
  XtSetArg(args[ac], XmNwidth, 504); ac++;
  XtSetArg(args[ac], XmNheight, 300); ac++;
  Widget dlog = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args,  ac);

  ac = 0;
  argok = False;
  {
    XmString    tmp0;

    tmp0 = (XmString) BX_CONVERT(dlog, "", XmRXmString, 0, &argok);
    XtSetArg(args[ac], XmNselectionLabelString, tmp0); if (argok) ac++;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 504); ac++;
    XtSetArg(args[ac], XmNheight, 387); ac++;
    m_dlog_box = XmCreateSelectionBox(dlog, (String)"modeSettingBox", args, ac);

    /*
     * Free any memory allocated for resources.
     */
    XmStringFree((XmString)tmp0);
  }
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_CANCEL_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_APPLY_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_TEXT) );
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_SELECTION_LABEL ));

    XtAddCallback(m_dlog_box, XmNmapCallback, ModeSettingsDlog::map_dialog, (XtPointer)this);
    XtAddCallback(m_dlog_box, XmNokCallback, ModeSettingsDlog::change_dialog, (XtPointer)this);

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
    XtSetArg(args[ac], XmNnoResize, False ); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 504); ac++;
    XtSetArg(args[ac], XmNheight, 387); ac++;
    m_main_form = XmCreateForm(m_dlog_box, (String)"modeForm", args, ac);
    XtManageChild(m_main_form);

    // heres the final bit of magic, add the resize handler so that when the
    // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
    XtAddEventHandler ( m_dlog_box, StructureNotifyMask, False,
                       (XtEventHandler)resize_handler, (XtPointer)m_main_form );
}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
void ModeSettingsDlog::resize_handler ( Widget, XtPointer client, XEvent *event)
{
  switch( event->type )
    {
    case ConfigureNotify :
      {
	Widget main_area = (Widget)client;
	Dimension height = 0;
	if (main_area) {
	  XtVaGetValues(main_area, XmNheight, &height, NULL);
	  // CAL_BUTTON_HEIGHT represents the area that the buttons
	  // use of the entire selection box.
	  height = ((event->xconfigure.height - CAL_BUTTON_HEIGHT) > 0)
	    ? event->xconfigure.height - CAL_BUTTON_HEIGHT
	    : height;
	  XtVaSetValues(main_area, XmNheight, height, NULL);
	}
      }
      break;
    default:
      break;
    }
}

// wrapper to cause BOTH sheets to re-fill their cache
void ModeSettingsDlog::FillCache()
{
    for (std::map<const char*, ConfigVariablesSheet*>::iterator it = m_pConfigVariablesSheetArray.begin(); it != m_pConfigVariablesSheetArray.end(); ++it)
    {
        it->second->fillCache(m_content_provider);
    }
}

// wrapper to cause BOTH sheets to recalculate their dimensions
void ModeSettingsDlog::ReDimension(Boolean suppressRedraw)
{
  if (XtIsManaged(m_dlog_box))
    {
      for (std::map<const char*, ConfigVariablesSheet*>::iterator it = m_pConfigVariablesSheetArray.begin(); it != m_pConfigVariablesSheetArray.end(); ++it)
      {
          it->second->ReDimension(suppressRedraw);
      }
    }
}
// wrapper to cause BOTH sheets to redraw everything
void ModeSettingsDlog::RedrawAll()
{
    for (std::map<const char*, ConfigVariablesSheet*>::iterator it = m_pConfigVariablesSheetArray.begin(); it != m_pConfigVariablesSheetArray.end(); ++it)
    {
        it->second->RedrawAll();
    }
}

// wrapper to cause BOTH sheets to re-fill their cache,
// recalculate their dimensions, and then redraw everything
void ModeSettingsDlog::RefreshAll()
{
  if (XtIsManaged(m_dlog_box))
    {
      fill_list();

      // dump and reread the data
      FillCache();

      // resize based upon the size of the tables
      ReDimension(True);

      // redraw all of the cells in the tables
      RedrawAll();
    }
}

// map callback
void ModeSettingsDlog::map_dialog( Widget , XtPointer client_data, XtPointer )
{
  ModeSettingsDlog* this_dlog = ( ModeSettingsDlog*)client_data;
  if (this_dlog)
    {
      this_dlog->RefreshAll();
    }
}

void  ModeSettingsDlog::change_dialog( Widget , XtPointer client_data, XtPointer )
{
  ModeSettingsDlog* this_dlog = ( ModeSettingsDlog*)client_data;
  if (this_dlog)
    {
      // get it ready to appropriately sort upon comming up
      StringList * list = this_dlog->GetContentProvider();
      if (list)
        {
	  list->ZapStringList();
        }
    }
}

// creates the composite page of the dialog
void ModeSettingsDlog::add_config_var_page(int page_num, const char * tab_name, const char * tab, Widget manager)
{
  Cardinal ac = 0;
  Arg      args[256];
  Cardinal cdc = 0;
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
  XtSetArg(args[ac], XmNnoResize, False ); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 504); ac++;
  XtSetArg(args[ac], XmNheight, 387); ac++;
  Widget page = XmCreateForm(manager, (String)"prgPageForm", args, ac);
  XtManageChild(page);

  Widget scrolledWindow = XtVaCreateManagedWidget("prgScrolledWindow",
						  xmScrolledWindowWidgetClass, page,
						  XmNscrollingPolicy, XmAPPLICATION_DEFINED,
						  XmNrefigureMode, False, XmNallowResize, False,
						  XmNtopAttachment, XmATTACH_FORM,
						  XmNrightAttachment, XmATTACH_FORM,
						  XmNleftAttachment, XmATTACH_FORM,
						  XmNbottomAttachment, XmATTACH_FORM,
						  NULL );

  Widget hscrollBar = XtVaCreateManagedWidget ("prgHScroll",
					       xmScrollBarWidgetClass, scrolledWindow,
					       XmNorientation, XmHORIZONTAL,
					       XmNheight, 16,
					       NULL );
  Widget vscrollBar = XtVaCreateManagedWidget ("prgVScroll",
						xmScrollBarWidgetClass, scrolledWindow,
						XmNorientation, XmVERTICAL,
						XmNwidth, 16,
						NULL );
  Widget spreadsheet = XtVaCreateManagedWidget("prgSSWidget",
					       spreadsheetWidgetClass, scrolledWindow,
					       NULL);

  XmScrolledWindowSetAreas( scrolledWindow, hscrollBar, vscrollBar, spreadsheet );

  ConfigVariablesSheet* pConfigVariablesSheet = new ConfigVariablesSheet(m_global_gcm, this, spreadsheet, hscrollBar, vscrollBar);
  strcpy(pConfigVariablesSheet->m_szSection, tab);

  m_pConfigVariablesSheetArray[tab] = pConfigVariablesSheet;

  XtAddEventHandler ( spreadsheet, StructureNotifyMask, False,
		      (XtEventHandler) ConfigVariablesSheet::sheet_structure_handler,
		      (XtPointer)pConfigVariablesSheet );

  XtAddCallback ( spreadsheet, XmNlosingFocusCallback,
		  (XtCallbackProc)EditorSheet::focus_cb, pConfigVariablesSheet );

  m_tab_mgr->insert_tab(page_num, tab_name, page); // insert a new tab name, child
}

// pass the parent for the dlog. Probably going to be a main_window variation
ModeSettingsDlog::ModeSettingsDlog(Widget parent,
				   Gcm * global_gcm,
				   const char * dlog_name)
  : m_global_gcm(global_gcm),
    m_dlog_box(NULL),
    m_tab_mgr(NULL),
    m_content_provider(NULL),
    m_iSectionCount(0)
{
  // create the basic dialog
  create_dlog(parent, "Mode Settings", dlog_name);

  // create the tab manager and place it into the dialog
  m_tab_mgr = new evm_tab_manager ( m_main_form, EVM_TAB_TOP, 7 );

  Widget manager = m_tab_mgr->get_manager();  // the widget that contains this assembly, use
  // this widget to parent user tab children
  // create our empty content provide here
  m_content_provider = new StringList();

  // add the Program Mode Page to the tab manager widget
  m_iSectionCount = EV_CURTP->GetNumberOfConfigSections();
  if (m_iSectionCount > 0)
  {
      for (int i = 0; i < m_iSectionCount; ++i)
      {
          add_config_var_page(i, EV_CURTP->GetSectionHeader(i), EV_CURTP->GetConfigSectionName(i), manager);
      }
  }
}

ModeSettingsDlog::~ModeSettingsDlog()
{
  // delete at least the tab manager
  if (m_tab_mgr)
    {
      delete m_tab_mgr;
      m_tab_mgr = NULL;
    }
  for (std::map<const char*, ConfigVariablesSheet*>::iterator it = m_pConfigVariablesSheetArray.begin(); it != m_pConfigVariablesSheetArray.end(); ++it)
  {
      delete it->second;
  }
  m_pConfigVariablesSheetArray.clear();
  if (m_content_provider)
    {
      delete m_content_provider;
      m_content_provider = NULL;
    }
}

void ModeSettingsDlog::fill_list()
{
}

void ModeSettingsDlog::Show()
{
    // if already managed, then turn to page 0
    if (m_dlog_box && !XtIsManaged(m_dlog_box) && XtIsRealized(m_dlog_box))
    {
        m_tab_mgr->select_tab(0);
        m_content_provider->ZapStringList();
    }
    // manage the dlog
    XtManageChild(m_dlog_box);
}


//******************************************************************************
//******************************************************************************
//
//**************   C O N F I G  V A R I A B L E S  S H E E T    ****************
//
//******************************************************************************
//******************************************************************************
ConfigVariablesSheet::ConfigVariablesSheet( Gcm *global_gcm,
				    ModeSettingsDlog *parent,
				    Widget spreadsheet,
				    Widget hscrollBar,
				    Widget vscrollBar)
  : EditorSheet(global_gcm, (CalObjectDlog*)parent, 4, 2)

{
  XtVaSetValues ( spreadsheet, spreadsheetNinterface, this,
		  spreadsheetNhScrollBar, hscrollBar,
		  spreadsheetNvScrollBar, vscrollBar,
		  spreadsheetNplainFont, global_gcm->get_font (GCM_CELL_FONT),
		  spreadsheetNheadingFont, global_gcm->get_font (GCM_CELL_FONT),
		  spreadsheetNboldHeadingFont, global_gcm->get_font (GCM_CELL_FONT),
		  NULL);

  m_popup_menu = createSheetMenu();
}

ConfigVariablesSheet::~ConfigVariablesSheet()
{
}

Boolean ConfigVariablesSheet::StoreCellText(int ss_row, int ss_col, const char *text, Boolean, SHUndoEvent* )
{
  Boolean rval = True; // returning anything but True causes the EntryCell not to advance
  // this may be the right thing to do, but it confuses users.
  if (m_cache_table)
    {
      switch(ss_col)
        {
	case 1:
	  {
        SharedMemory::lock shmLock;
	const char *varName = EV_CURTP->GetConfigVariableName(m_szSection, ss_row - 1);

        // if analytics is from options.cfg, don't allow to change
        if (strcmp(m_szSection, "analytics") == 0 &&
            !EV_CURTP->GetConfigVariableLocal(m_szSection, varName))
            break;

        // update mode control flags for mode_controls section
        if (strcmp(m_szSection, "mode_controls") == 0) {
	    int set_state = true;
	    if ( strcasecmp ( text, "false" ) == 0 ) set_state = false;
	    if (EV_CURTP->SetModeCtrlValue(varName, set_state))
		fillCache(NULL);
            break;
	}
	  }
	  break;
        }
    }
  UpdateVerifyBinDisplay();

  return rval;
}

const char *PRG_MODE_HEADING[] = {"Description", "Value"};

CacheCell *ConfigVariablesSheet::MakeHeadingCell(int column)
{
  CacheCellBuilder builder;

  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(PRG_MODE_HEADING[column])));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(PRG_MODE_HEADING[column])));
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_READ_ONLY));
  builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT
						     |SH_NO_TEXT_EDIT
						     |SH_TRACK_SELECTION
						     |SH_COL_HEADING_BEHAVIOR
						     |SH_HEADING_SHADOWS));
  Pixel bg = m_global_gcm->get_color(GCM_CELL_HEADER);
  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));
  return builder.MakeCacheCell();
}

CacheCell *ConfigVariablesSheet::MakeTCell( const char *string )
{
  CacheCellBuilder builder; // just using the default builder
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_TOGGLE_BUTTON|SH_STY_READ_ONLY));
  Pixel bg = m_global_gcm->get_color(GCM_CELL_READONLY);
  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(string)));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(string)));
  return builder.MakeCacheCell();
}

CacheCell *ConfigVariablesSheet::MakeSCell( const char* string )
{
  CacheCellBuilder builder;
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_PLAIN));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(string)));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(string)));
  return builder.MakeCacheCell();
}

CacheCell *ConfigVariablesSheet::MakeFCell( const char* string )
{
  CacheCellBuilder builder;
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_PLAIN|SH_STY_READ_ONLY));
  Pixel bg = m_global_gcm->get_color(GCM_CELL_READONLY);
  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(string)));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(string)));
  return builder.MakeCacheCell();
}

int ConfigVariablesSheet::GetNumOfDisplayCols()
{
  // 1 col for description, 1 col for defaulr, 1 col for forced
  return 2;
}

int ConfigVariablesSheet::GetNumOfDisplayRows()
{
    if (m_szSection)
    {
        SharedMemory::lock shmLock;
        return EV_CURTP->GetNumberOfConfigVariables(m_szSection) + HEADER_ROW;
    }
    return 0;
}

void ConfigVariablesSheet::PostBGMenu(int ss_row, int ss_col, XEvent * event)
{
  int menu_to_use = MULTIMENU_DEFAULT;

  setup_menu_0(ss_row, ss_col);

  m_popup_menu->popup_menu(0, (XButtonPressedEvent*)event);
}

void ConfigVariablesSheet::adjustColumns(Boolean suppressRedraw)
{
    // how many columns
  int num_ss_cols = NCols();
  if (num_ss_cols != 2) {  return; }

  // what should the column sizes be?
  int minWidths [2];
  Dimension width = 0;
  XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);

  // column == 0 is the selection toggle
  minWidths[PRG_COL_DESC] = PRG_DESC_WIDTH;
  minWidths[PRG_COL_DEFAULT] = width - PRG_DESC_WIDTH - SHEET_SCROLLBAR_WIDTH - 5;

  // resize the columns, but don't override the user
  SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw, False);
}

void ConfigVariablesSheet::fillCache(StringList * )
{
  m_cache_table = zap_table();

  CacheCell *head = MakeHeadingCell(PRG_COL_DESC );
  m_cache_table->SetCell(head, 0, PRG_COL_DESC );

  head = MakeHeadingCell(PRG_COL_DEFAULT );
  m_cache_table->SetCell(head, 0, PRG_COL_DEFAULT );

  SharedMemory::lock shmLock;

  int nn = 0, num = EV_CURTP->GetNumberOfConfigVariables(m_szSection);
  CacheCell *xcell = NULL;
  for ( nn=0; nn<num; nn++)
  {
    const char* ConfVar = EV_CURTP->GetConfigVariableName(m_szSection, nn);
    char ConfVarName[1024];
    const char* szCONFVN = EV_CURTP->GetConfigVariableHeader(m_szSection, ConfVar);
    if (szCONFVN)
    {
        strcpy(ConfVarName, szCONFVN);
    }
    xcell = MakeFCell(szCONFVN == NULL ? ConfVar : ConfVarName);
    m_cache_table->SetCell(xcell, nn+1, PRG_COL_DESC );

    bool bForce = false;
    char ConfVarValue[1024];
    // get data from mode control flags if mode_controls
    bool modeCtrl = (strcmp(m_szSection, "mode_controls") == 0);
    if (modeCtrl)
        strcpy(ConfVarValue, EV_CURTP->GetModeCtrlValue(ConfVar, bForce));
    else
        EV_CURTP->GetConfigVariableValue(m_szSection, ConfVar, ConfVarValue);
    xcell = (modeCtrl && (bForce == false)) ? MakeSCell(ConfVarValue) : MakeFCell(ConfVarValue);
    m_cache_table->SetCell(xcell, nn+1,PRG_COL_DEFAULT  );

  }

  adjustColumns(True);
}


void ConfigVariablesSheet::do_selection_menu( Widget w, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  ConfigVariablesSheet *sheet = ( ConfigVariablesSheet *)evm_get_info_pointer ( w );
  int ss_row = -1, ss_col = -1, tr = -1, tc = -1;

  if (sheet == NULL) return;

  switch ( number )
    {
    case 2 : // true
      {
	XmProcessTraversal( sheet->GetWidget(), XmTRAVERSE_CURRENT);
	// the spreadsheet's ccp works off of the selected cells
	if ( !sheet->SelectedCells( ss_row, ss_col, tr, tc ) )
	  {
	    // no one is selected... try to select the entry cell
	    if ( sheet->EntryCell ( ss_row, ss_col ) )
	      {
		sheet->SelectCells( ss_row, ss_col, ss_row, ss_col );
 	      }
 	  }
	sheet->SetCellText(ss_row, ss_col, "true" );
      }
      break;
    case 3: // false
      {
	XmProcessTraversal( sheet->GetWidget(), XmTRAVERSE_CURRENT);
	// the spreadsheet's ccp works off of the selected cells
	if ( !sheet->SelectedCells( ss_row, ss_col, tr, tc ) )
	  {
	    // no one is selected... try to select the entry cell
	    if ( sheet->EntryCell ( ss_row, ss_col ) )
	      {
		sheet->SelectCells( ss_row, ss_col, ss_row, ss_col );
 	      }
 	  }
	sheet->SetCellText(ss_row, ss_col, "false" );
      }
      break;
    case 4: // sep
      break;
    case 5:
      // 7 copy
      {
	XmProcessTraversal( sheet->GetWidget(), XmTRAVERSE_CURRENT);
	// the spreadsheet's ccp works off of the selected cells
	if ( !sheet->SelectedCells( ss_row, ss_col, tr, tc ) )
	  {
	    // no one is selected... try to select the entry cell
	    if ( sheet->EntryCell ( ss_row, ss_col ) )
	      {
		sheet->SelectCells( ss_row, ss_col, ss_row, ss_col );
	      }
	    // otherwise nothing is selected
	  }
	// now do the copy
	evm_copy(modeSettingDialog->GetDlog());
      }
      break;
    case 6:  //  Paste
      {
	XmProcessTraversal( sheet->GetWidget(), XmTRAVERSE_CURRENT);
	// the spreadsheet's ccp works off of the selected cells
	if ( !sheet->SelectedCells( ss_row, ss_col, tr, tc ) )
	  {
	    // no one is selected... try to select the entry cell
	    if ( sheet->EntryCell ( ss_row, ss_col ) )
	      {
		sheet->SelectCells( ss_row, ss_col, ss_row, ss_col );
	      }
	    // otherwise nothing is selected
	  }
	// now do the paste
	evm_paste( modeSettingDialog->GetDlog());
      }
      break;
    }
}

void ConfigVariablesSheet::setup_menu_0(int ss_row, int ss_col)
{
  int menu = 0;
  // can't do these things if there ain't nothing to do it with
  if ( !isReadOnly(ss_row, ss_col) && ss_col == 1 )
    {
      m_popup_menu->enable_menu_entry(menu, 2 );
      m_popup_menu->enable_menu_entry(menu, 3 );
      m_popup_menu->enable_menu_entry(menu, 5 );
      m_popup_menu->enable_menu_entry(menu, 6 );
    }
  else
    {
      m_popup_menu->disable_menu_entry(menu, 2 );
      m_popup_menu->disable_menu_entry(menu, 3 );
      m_popup_menu->disable_menu_entry(menu, 5 );
      m_popup_menu->disable_menu_entry(menu, 6 );
    }
}

evm_multimenu * ConfigVariablesSheet::createSheetMenu()
{
  evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 );
  menu_control->set_info_pointer ( (XtPointer)this );

  menu_control->add_menu( 0, "settingSelection", (XtCallbackProc)do_selection_menu);

  menu_control->add_menu_entry( 0, XmTITLE  ); // 0 Heading
  menu_control->add_menu_entry( 0, XmSEPARATOR );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 2 true
  menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 3 false
  menu_control->add_menu_entry( 0, XmSEPARATOR );  // 4
  menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 5 Copy
  menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 6 paste
  return menu_control;
}

void ConfigVariablesSheet::sheet_structure_handler( Widget, XtPointer data, XEvent *)
{
  ConfigVariablesSheet * sheet = (ConfigVariablesSheet *)data;
  if (sheet) sheet->adjustColumns(False);
}


