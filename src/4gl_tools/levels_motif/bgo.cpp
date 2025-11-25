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
// This file initializes enVision specific UI objects after BX gets done.

#include "lt_globals.hxx"
#include "levels_frame.hxx"
#include <spec_finder.hxx>

levels_frame *levels_obj=NULL;
spec_finder *finder = NULL;
extern EV_Comm *parent_comm;
extern evm_multimenu *menu_control;
extern evm_noname_privacy *object_holder;
extern Time delta_click;
extern Time oldtime_arg_obj;
extern enum ev_ExprDisplayMode ExprMode;
void do_insert_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
static void found_param( Widget, XtPointer, XtPointer );
static void manage_findparam( Expr * );
void UpdateStatus (const char* string );  //86643 5/12/2004 VG 
void AlertStatus (const char* string ); //86643 5/12/2004 VG
#include "ToolManager.h"
using namespace LTXC::GUI;

ToolManager::LaunchPoint GetCharToolLaunchPoint()
{
    ToolManager * manager = ToolManager::GetInstance();
    if (!manager)
        throw std::runtime_error("No tool manager");
    
    manager->LoadConfigFiles();
    try
    {
        return manager->GetLaunchPoints("char_tool_launcher").front();
    }
    catch (std::exception &)
    {
    }
    return ToolManager::LaunchPoint("","","","","");
}

ToolManager::LaunchPoint myCharToolLaunchPoint = GetCharToolLaunchPoint();

enum AXIS
{
    X,
    Y,
    Z
};

void pre_init() // to install new translations on widgets
{    // MUST be done before they are managed.

//   if ( !XmIsText(commandTextField) )
//     tr_error_handler ( EVERROR, AXIS_TOOL, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
//                        "The command line widget NEEDS to be an XmText, please fix in bx" );

  matrix_install_translations ( commandTextField );  // add traverse translations

  XtVaSetValues ( commandTextField,  // do multiline pop-out
                  XmNnavigationType,XmEXCLUSIVE_TAB_GROUP,
                  XmNbottomAttachment,XmATTACH_NONE,
                  XmNeditMode, XmMULTI_LINE_EDIT,
                  XmNresizeHeight, True, NULL );

  XtVaSetValues ( drawingArea, XmNnavigationType,XmEXCLUSIVE_TAB_GROUP, NULL );
}

void initialize_graphics( Widget drawingArea_local )
{
  SharedMemory::lock shmLock;
  Dimension width = 0, height = 0;
  
  XtVaGetValues ( drawingArea_local, XmNheight, &height,  XmNwidth, &width, NULL );
  levels_obj = new levels_frame(gcm, drawingArea_local, verticalScrollBar, horizontalScrollBar, commandTextField);
  
  levels_obj->setWindowExtents( width, height );
  levels_obj->fix_num_cols();
  if ( parent_comm )  // is parent comm alive ?  6-19-92 VG
    if ( WindowID != 0 )   // is top wid real
      parent_comm->set_child_top_wid (WindowID);  // tell parent my windowid
  
  if ( parent_comm != NULL )  // check for EV_Comm object present
    {     
      parent_comm->register_child(WindowID); // comm object needs to register child for window notifies
      parent_comm->notify_parent(EV_CURSOR_CHANGE); // change cursor in parent back to original
    }
  levels_obj->update();
  XtAddEventHandler ( drawingArea_local,  // catch events OD style
		      ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
		      | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
		      | EnterWindowMask | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, 
		      False, // handle non-maskable events
		      (XtEventHandler)x_events, // the callback to connect to
		      NULL ); // client data pointer
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
  if ( wid == 0 ) return;
  if ( gcm != NULL ) return;
 // WindowID = wid;// 08-26-2004 91722 MEM
 // DisplayP = dpy;// 08-26-2004 91722 MEM
  if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
  if ( gcm )  // set up the basics first ...
    {
      gcm->set_display (dpy);
      gcm->set_screen ( DefaultScreen( gcm->get_display()) );
      gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
      gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
      if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
      else gcm->mono_init();
      
      gcm->init_tool_fonts( program_name );
      
      gcm->init_tool_colors( program_name );
      
      gcm->init_gc ( -1, wid, GCM_TEXT_FONT, 0 ); // init all GCs
      
      gcm->scan_Xdefaults ( program_string );
      
      gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_5 );
      gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_6 );
      gcm->change_font_in_gc ( GCM_TEXT_FONT, GCM_7 );
      gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
      gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
      gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
      gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
      gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
    }
}

void x_events ( Widget, XtPointer, XEvent *event )
{
  bgo_frame *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  int row = 0, col = 0;
  
  switch ( event->type ) 
    {
    case Expose :
      levels_obj->draw_list();
      break;
    case ButtonPress :
      if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
	{
	  selectedBgo = levels_obj->findBgo ( event->xbutton.x, event->xbutton.y );
	  if ( selectedBgo ) {
	    lastTh = levels_obj->getSelectedBgo();
	    if ( lastTh ) {
	      lastTh->setSelect(0);
	      lastTh->show();
	    }
	    selectedBgo->setSelect(1);
	    if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) {
	      ev_ProcessTraversal( commandTextField, XmTRAVERSE_CURRENT );
	      selectedBgo->show();
	      row = selectedBgo->getAppRow();
	      col = selectedBgo->getAppCol();
	      levels_obj->setAppSelect(row, col);
	      set_message_text( commandTextField, levels_obj->get_levels_string(row, col, ev_ShowExpr) );
	    }
	  }
	}
      if ( event->xbutton.button == 1 ) {
	if ( selectedBgo ) {
	  if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) {
	    row = selectedBgo->getAppRow();
	    check_double_click(event, row);
	  }
	}
      }
      if ( event->xbutton.button == 2 ) {
	int dnd = levels_obj->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	if ( dnd == False ) // cant drag anything, lets try resizing it !
	  {
	    XRectangle Rc[1];
	    Rc[0].x = Rc[0].y = 0;
	    Rc[0].width = Rc[0].height = 32000;
	    XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
	    levels_obj->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  }
      }
      if ( event->xbutton.button == 3 )
	{
	  row = -1;
	  col = -1;
	  if ( selectedBgo ) 
	    {
	      if ( selectedBgo->setSelect(BGO_QUERY) == 1 )
		{
		  row = selectedBgo->getAppRow();
		  col = selectedBgo->getAppCol();
		}
	      if (col != -1)
		{
		  switch (row) 
		    {
		    case -1: menu_control-> popup_menu ( 0, (XButtonPressedEvent*)event );  break;
		    case 0: menu_control-> popup_menu ( 1, (XButtonPressedEvent*)event );  break;
		    default:
                Expr *expr = NULL;
                bool enable = true;
                if (object_holder->get_object() == NULL)
                    enable = false;
                if (enable)
                    selectedBgo = levels_obj->getSelectedBgo();
                else
                    selectedBgo = NULL;
                if (!selectedBgo)
                    enable = false; 
                if (!expr_comm)
                    enable = false;
                if (enable)
                {
                    SharedMemory::lock shmLock;
                    row = levels_obj->getSelectRow();
                    col = levels_obj->getSelectCol();
                    expr = levels_obj->get_levels_expr ( col, row );
                    if (!expr || (expr->GetName() == NULL))
                        enable = false;
                    int real_col = levels_obj->col_map.get_map_entry(col);
                    if (levels_obj->getLevels() && levels_obj->getLevels()->GetColumn(real_col))
                    {
                        LevelsColumnType col_type = levels_obj->getLevels()->GetColumnType(real_col);
                        EVResource evr ((EVResource::EVResourceTypes)col_type);
                        std::string colLabel = "";
                        if (row - 1 >= evr.GetNumOfResources())
                            enable = false;
                        else
                            colLabel = levels_obj->getLevels()->GetLabel(real_col, row-1) ? : "";
                        if (colLabel.empty() || !strcmp(colLabel.c_str(), "ExecSeq"))
                            enable = false;
                    }
                    else
                        enable = false;
                }
                // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
                /*
                if (!enable)
                    menu_control-> disable_menu_entry ( 2, QUICKSHMOO_MENU_ENTRY );
                else
                    menu_control-> enable_menu_entry ( 2, QUICKSHMOO_MENU_ENTRY );
                */
                menu_control-> popup_menu ( 2, (XButtonPressedEvent*)event );
                break;
		    }
		}
	      else menu_control-> popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	    }
	  else menu_control-> popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
	}
      break;
    case ConfigureNotify :
      levels_obj->setWindowExtents( event->xconfigure.width, event->xconfigure.height);
      levels_obj->update();
      EVM_configure_scrollbar ( verticalScrollBar,  levels_obj->getLocalRows(),
				levels_obj->getCreatedRows()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedRows()-2 );  // page increment size of scrollbar
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      break;
    case LeaveNotify :
      TR_DEBUG0 ( LWF_TOOL, BIT_3, 0, "LeaveNotify");
      levels_obj->DragCancel();
      levels_obj->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
    case ButtonRelease:
      TR_DEBUG0 ( LWF_TOOL, BIT_3, 0, "ButtonRelease");
      if ( event->xbutton.button == 2  )
	{
	  levels_obj->DropSiteUpdate( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  levels_obj->stopDragArea( event->xbutton.x, event->xbutton.y );
	  EVM_configure_scrollbar ( verticalScrollBar,  levels_obj->getLocalRows(),
				    levels_obj->getCreatedRows()-2, // slider size of the scrollbar
				    1,  // step size ( arrow clicked size )
				    levels_obj->getCreatedRows()-2 );  // page increment size of scrollbar
	  EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				    levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				    1,  // step size ( arrow clicked size )
				    levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
	  
	}
      break;
    case MotionNotify:
      TR_DEBUG0 ( LWF_TOOL, BIT_3, 0, "MotionNotify");
      if ( event->xmotion.state & Button2Mask )
	levels_obj->motionDragArea( event->xmotion.x, event->xmotion.y );
      break;
    }  
}

void
init_multimenu ( Widget Parent )
{
   menu_control = new evm_multimenu ( Parent, 8 );
   menu_control->add_menu( 0, "titleMenu", (XtCallbackProc)do_title_menu );
   menu_control->add_menu( 1, "pingroupMenu", (XtCallbackProc)do_pingroup_menu );
   menu_control->add_menu( 2, "cellMenu", (XtCallbackProc)do_cell_menu );
   menu_control->add_menu( 4, "insertMenu", (XtCallbackProc)do_insert_menu );
   // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
   //menu_control->add_menu( QUICKSHMOO_MENU, "quickshmoo", (XtCallbackProc)do_shmoo );

   menu_control->add_menu_entry( 0, XmTITLE  );  // title
   menu_control->add_menu_entry( 0, XmSEPARATOR );
   menu_control->add_menu_entry( 0, XmCASCADEBUTTON, TRUE, TRUE, 4 ); // insert column
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete column
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy column
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // paste column
   menu_control->add_menu_entry( 0, XmSEPARATOR );
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // paste
   menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // cut

   menu_control->add_menu_entry( 1, XmTITLE  ); // pingroup
   menu_control->add_menu_entry( 1, XmSEPARATOR );
   menu_control->add_menu_entry( 1, XmCASCADEBUTTON, TRUE, TRUE, 4 ); // insert column
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // delete column
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy column
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste column
   menu_control->add_menu_entry( 1, XmSEPARATOR );
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // find ...
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // cut
   menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // find pin... 6-19-2000 peh 
 
   menu_control->add_menu_entry( 2, XmTITLE  ); // cell
   menu_control->add_menu_entry( 2, XmSEPARATOR );
   menu_control->add_menu_entry( 2, XmCASCADEBUTTON, TRUE, TRUE, 4 ); // insert column
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // delete column
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // copy column
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // paste column
   menu_control->add_menu_entry( 2, XmSEPARATOR );
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // find ...
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // expr ...
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // copy
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // paste
   menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // cut
   menu_control->add_menu_entry( 2, XmSEPARATOR );
   // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
   //menu_control->add_menu_entry( 2, XmCASCADEBUTTON, TRUE, FALSE, QUICKSHMOO_MENU, 0); // TM 10/21/2015 160039 QuickShmoo Setup

   // popup menu for column types
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // dig
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // DC reference   
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // DC_TEST, 77042 add new column types   
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // hsio   
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // power sequence  
   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // cal
//   menu_control->add_menu_entry( 4, XmPUSHBUTTON ); // pow

   // quick shmoo menu 10/21/2015 TM 160039
   // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
   //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // X
   //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // Y
   //menu_control->add_menu_entry( QUICKSHMOO_MENU, XmPUSHBUTTON ); // Z
}

void do_insert_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  int /*row =0,*/col=0;
  
  if ( levels_obj == NULL ) return;
  
  selectedBgo = levels_obj->getSelectedBgo();
  if ( selectedBgo ) 
    {
      //row = levels_obj->getSelectRow();
      col = levels_obj->getSelectCol();
    }
  switch ( number ) // new unified LT
    {
    case 0: levels_obj->insert_col( col, evDigitalType );  break;  
//    case 1: levels_obj->insert_col( col, evDCRefType ); break; 
    case 1: levels_obj->insert_col( col, evDCRefType ); break;
    case 2: levels_obj->insert_col( col, evDCTestType ); break;
    case 3: levels_obj->insert_col( col, evSerDesType ); break;
    case 4: levels_obj->insert_col( col, evSeqPowerType ); break;
    case 5: levels_obj->insert_col( col, evCalibrationType ); break; 

    }
  EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
			    levels_obj->getCreatedCols()-2, // slider size of the scrollbar
			    1,  // step size ( arrow clicked size )
			    levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
  levels_obj->update();
  levels_obj->draw_list();
}


void do_title_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  int row =0,col=0;
  
  if ( levels_obj == NULL ) return;
  
  selectedBgo = levels_obj->getSelectedBgo();
  if ( selectedBgo ) 
    {
      row = levels_obj->getSelectRow();
      col = levels_obj->getSelectCol();
    }
  switch ( number ) // new unified LT
    {
    case 0: break; // label
    case 1: break; // seperator
    case 2: break; // insert col menu
    case 3: // delete col
      levels_obj->delete_col( col ); 
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 4: // copy col
      levels_obj->copy_col ( col );
      break;
    case 5: // paste col
      levels_obj->paste_col( col );
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 6: break; // seperator
    case 7: levels_obj->do_copy(); //copy
      break;
    case 8: levels_obj->do_paste();// paste
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 9: levels_obj->do_copy(); // cut
      levels_obj->set_levels_string(row, col, NULL);
      set_message_text( commandTextField, NULL );
      levels_obj->update();
      levels_obj->draw_list();
      break; 
    default:
      break;
    }
}

void
do_pingroup_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  int row =0,col=0;
  
  if ( levels_obj == NULL ) return;
  
  selectedBgo = levels_obj->getSelectedBgo();
  if ( selectedBgo ) 
    {
      row = levels_obj->getSelectRow();
      col = levels_obj->getSelectCol();
    }
  switch ( number ) // new unified LT
    {
    case 0: break; // label
    case 1: break; // seperator
    case 2: break; // insert col menu
    case 3: // delete col
      levels_obj->delete_col( col ); 
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 4: // copy col
      levels_obj->copy_col ( col );
      break;
    case 5: // paste col
      levels_obj->paste_col( col );
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 6: break; // seperator
    case 7 :  /* find */
      manage_findpingroupDialog();
      break;
    case 8: levels_obj->do_copy(); //copy
      break;
    case 9:  levels_obj->do_paste(); //paste
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 10: levels_obj->do_copy(); //cut
      levels_obj->set_levels_string(row, col, NULL);
      set_message_text( commandTextField, NULL );
      levels_obj->update();
      levels_obj->draw_list();
      break; 
    case 11: /* Find Pins */
      manage_pinsonlyDialog();
    default:
      break;
    }
}

void
do_cell_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  bgo_frame *selectedBgo = NULL;
  int row =0,col=0;
  Expr * expr = NULL;
  
  if ( levels_obj == NULL ) return;
  
  selectedBgo = levels_obj->getSelectedBgo();
  if ( selectedBgo ) 
    {
      row = levels_obj->getSelectRow();
      col = levels_obj->getSelectCol();
      expr = levels_obj->get_levels_expr ( col, row );
    }
  switch ( number ) // new unified LT
    {
    case 0: break; // label
    case 1: break; // seperator
    case 2: break; // insert col menu
    case 3: // delete col
      levels_obj->delete_col( col ); 
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 4: // copy col
      levels_obj->copy_col ( col );
      break;
    case 5: // paste col
      levels_obj->paste_col ( col );
      EVM_configure_scrollbar ( horizontalScrollBar,  levels_obj->getLocalCols(),
				levels_obj->getCreatedCols()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				levels_obj->getCreatedCols()-2 );  // page increment size of scrollbar
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 6: break; // seperator
    case 7:  /* find */
            manage_findparam( expr );
         break;      
    case 8:  /* expr... */
      invoke_expr();
      break;
    case 9: levels_obj->do_copy();
      break;
    case 10:  levels_obj->do_paste(); //paste
      levels_obj->update();
      levels_obj->draw_list();
      break;
    case 11: levels_obj->do_copy(); //cut
      levels_obj->set_levels_string(row, col, NULL);
      set_message_text( commandTextField, NULL );
      levels_obj->update();
      levels_obj->draw_list();
      break; 
    default:
      break;
    }
}

void invoke_expr()
{
  SharedMemory::lock shmLock;
  bgo_frame *selectedBgo = NULL;
  Expr *expr_ptr = NULL;
  int row=0,col=0;
  
  if (object_holder->get_object() == NULL) return;
  
  selectedBgo = levels_obj->getSelectedBgo();
  if ( selectedBgo )
    {
      row = levels_obj->getSelectRow();
      col = levels_obj->getSelectCol();
      expr_ptr = levels_obj->get_levels_expr ( col, row );
      if ( expr_comm )
	if (expr_ptr != NULL)
	  {
	    expr_comm->examine_object( expr_ptr );
	    gcm->change_window_cursor( WindowID, GCM_CURSOR_0 );
	  }
    }
}

void check_double_click(XEvent *xevent, int row)
{
  Time newtime = xevent->xbutton.time;
  if (DoubleClickAction ( newtime, oldtime_arg_obj, delta_click))
    {
      switch( row )
	{
	case -1:
	  break;
	case 0:
	  manage_findpingroupDialog(); 
	  break;
	default:
	  invoke_expr(); 
	  break;
	}
    }
  oldtime_arg_obj = newtime; 
}

void found_param(Widget, XtPointer user_data, XtPointer)
    {
    finder = ( spec_finder *) user_data;
    char *spec = finder->get_spec_value();
    
    char param[132], junk[122];
    memset( param, 0, sizeof( char[132] ));
    memset( junk, 0, sizeof( char[122] ));    
    
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    int row=0,col=0;
    
    if ( levels_obj == NULL ) return;
    
    selectedBgo = levels_obj->getSelectedBgo();
    if ( selectedBgo ) 
    {
        row = levels_obj->getSelectRow();
        col = levels_obj->getSelectCol();
    }
    if ( spec && *spec )
        {
        
        sscanf ( spec, "%s %s", param, junk );
        
        levels_obj->set_levels_string( row, col, param );
        set_message_text( commandTextField, param );
        levels_obj->update();
        levels_obj->draw_list();
        }
    if (spec) XtFree(spec);
    }


void manage_findparam( Expr * expr )
{
    if ( finder == NULL )  // SPR 84131
	finder = new spec_finder;
    finder->manage ( main_window, expr, (XtCallbackProc)found_param );
}
