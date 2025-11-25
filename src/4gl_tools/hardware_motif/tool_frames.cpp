////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#define ADDED_ROWS 10
#define TOOL_COLS   4

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#include <stdlib.h>
#include <strings.h>
#include <DoubleClick.hxx>

#include <PatternLV.hxx>

static char paste_buffer[4096];
static evh_memory hack_lut[EVH_MAX_MEMORY_ENTRY+1]; // 5-7-96 VG

extern ev_ExprDisplayMode ExprMode;
extern EV_Comm *expr_comm;
extern EV_Comm *spec_comm;
extern EV_Comm *pt_comm;
extern Gcm *gcm;
Time delta_click = 200;

void set_watch_cursor();
void autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
void UpdateStatus ( const char* string );  //86643 5/12/2004 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

////      #    ######  ######           #####  ####### ######  #######
////     # #   #     # #     #         #     # #     # #     # #
////    #   #  #     # #     #         #       #     # #     # #
////   #     # ######  ######          #       #     # #     # #####
////   ####### #       #               #       #     # #     # #
////   #     # #       #               #     # #     # #     # #
////   #     # #       #       #######  #####  ####### ######  #######


void spawn_label_builder ( int source, const char* seedstr ); // in callbacks.cxx  5-13-96 VG
void spawn_pin_finder ( int source, Expr* seedexpr ); // in callbacks.cxx  5-13-96 VG


void examine_pattern_label ( Expr *label_ptr ) // from the old tool.
{
   SharedMemory::lock shmLock;
   char * name = NULL;
   const char * pat_name = NULL;
   PatternLV* pat_ptr = NULL;
   EV_Plid plid;

   if ( label_ptr == NULL ) return;
   plid = label_ptr->GetPlid();
   if ( plid.Valid() )
   {
       pat_name = plid.PatObjName ();
       pat_ptr = (PatternLV *) TR_FindSymbol (pat_name, EV_PATTERN_LV );
       fprintf ( stderr, "examine_pattern_label %s = %p\n", EV_NS(pat_name), pat_ptr );
       if ( pat_ptr != NULL )
       {
           (void)pt_comm->examine_object ( pat_ptr );
           //    change_cursor_all (XC_watch);
       }
   }
   else
       fprintf ( stderr, " examine_pattern_label %p plid is invalid\n", label_ptr );

   TR_DEBUG0 ( HARDWARE_TOOL, BIT_5, 0, "m3_pattern_examine(): EXIT");
}

void vary_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
   {
       SharedMemory::lock shmLock;  // get semaphore
       ExprFundementalType etype = expr_to_vary->GetFundementalType ();
       if ( etype == EXPR_ENUM || etype == EXPR_BOOLEAN )
       {
           AlertStatus ("Can not vary an expression that is an EXPR_ENUM.");
           expr_comm->examine_object( expr_to_vary );
           return;
       }
       if ( etype == EXPR_PIN ) //SPAWN THE DEVICE_TOOL TO LOOK AT PIN EXPRESSIONS
       {
           //           device_comm->set_custom_dtype (EV_PIN_GROUP_EXPR);
           //           device_comm->set_custom_data (expr_to_vary);
           //           device_comm->examine_object ();
       }
       else //SPAWN THE VARY_TOOL TO LOOK AN REGULAR EXPRESSIONS
       {
           EV_Comm *new_comm = new(BASE_SHMINFO) EV_Comm (WindowID); //create a new EV_Comm object
           new_comm->set_tool_name (EVC_vary); // changed to enum instead of name, 10-19-94 VG
           new_comm->set_custom_dtype (EV_EXPR);
           new_comm->set_custom_data (expr_to_vary);
           new_comm->spawn_child_no_obj ();
       }
       //     set_watch_cursor();
   }
}

void expr_expression ( Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
   {
       SharedMemory::lock shmLock;  // get semaphore
        if (  expr_comm->examine_object( expr_to_vary ) )
            ; // set_watch_cursor();
   }
}

void hwBgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;  // unselected
   setPixmap ( None, 0, 0 );
   setColors ( 4, 0 );
   labelString ( NULL );
}

void hwBgo::display ( int x_entry, int y_entry )
{
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo

    int icon_offset = 0;

    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

    if ( identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_SET || identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_RESET )
    {
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
    }
    else if ( identity[BGO_SELECT_DISABLE] > 0 )   // Its a read only cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_SELECT_DISABLE]  ) );  // ro color
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( CELL_SELECT ) ); // invert fg/bg
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_BG] > 0 )   // its a colorized cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) ); // mask, etc.
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else // its a uncolored cell
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

    //if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    //   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG]) );  //invert fg/bg
    // else
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );  // normal text color

    Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
    if ( buffer[0] != '\0' )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4+icon_offset,
                      y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
                      buffer, strlen(buffer) );
    }
    else if ( BGOName != NULL )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4), // X params
                      x_entry + 6+icon_offset,
                      y_entry + Rect[0].height - 6,
                      BGOName, strlen(BGOName) );  // text
    }

    if ( identity[AXIS_BGO_SPECIAL] > 0 )  // "special_display" from exprTool
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(EXPR_COLOR) ); //special color
        int off = 3;
        XDrawRectangle (Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        Rect[0].x + off,  Rect[0].y + off,  Rect[0].width - 2*off, Rect[0].height - 2*off );
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(3) ); // border color
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x,
                Rect[0].y+Rect[0].height-2,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// bottom side
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x+Rect[0].width-2,
                Rect[0].y,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// Right side
}


////  #     # #     # #######  #####
////  #     # #  #  #    #    #     #
////  #     # #  #  #    #          #
////  ####### #  #  #    #     #####
////  #     # #  #  #    #    #
////  #     # #  #  #    #    #
////  #     #  ## ##     #    #######
////
////
////  ####### ######     #    #     # #######
////  #       #     #   # #   ##   ## #
////  #       #     #  #   #  # # # # #
////  #####   ######  #     # #  #  # #####
////  #       #   #   ####### #     # #
////  #       #    #  #     # #     # #
////  #       #     # #     # #     # #######


hwt2_frame::hwt2_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_hw( NULL ),
     local_site( 0 ),
     hsio_mem_num ( 0 )
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwt2_frame::hwt2_frame()");
    default_width = 80;
    if( user_widths ) delete[] user_widths;
    user_widths = NULL;
    widths_length = 0;
    setWidth( COL_MEMORY, 122 );
    setWidth( COL_EXECUTE, 122 );
    setWidth( COL_PINS, 122 );
    setWidth( COL_START, 122 );
    setWidth( COL_STOP, 122 );
    setHeight( -1, 30 );
    local_cols = TOOL_COLS;
    app_cols   = TOOL_COLS;
    local_rows = ADDED_ROWS;
    app_rows = ADDED_ROWS;
    setScrollCol( 0 );
    setScrollRow( 0 );
    if ( da )
    {
        Dimension width = 0, height=0;
        XtVaGetValues ( da, XmNwidth, &width, XmNheight, &height, NULL );
        //    XtVaSetValues ( da, XmNwidth, width, XmNheight, height, NULL );
        local_coord = new iCOORD;
        local_coord->swid = XtWindow(da);
        local_coord->setScaling ( 1.0, 1.0 ); // scaling
        local_coord->setViewportOrigin ( 0, 0 );
        local_coord->setViewportExtents ( width, height );
        local_coord->setLimits ( 0, 0, width*2, height*2 );
        setWindowExtents ( width, height, False );
        TR_DEBUG4( HARDWARE_TOOL,BIT_26,0,"hwt2_frame::hwt2_frame() %s = %d,%d window 0x%8X",
                   XtName(da), width, height, local_coord->swid );
    }
    setBgoPointers ( local_coord, lgcm, None );
    setExprDisplay ( (int)ev_ShowValue  );

    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)hwt2_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)hwt2_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)hwt2_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)hwt2_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)hwt2_frame::x_events, (XtPointer)this  );
    XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)hwt2_frame::command_exec, (XtPointer)this  );
    int used=0;
    while( used < (int)EVH_MAX_MEMORY_ENTRY+1 )   // init hack_lut  5-7-96 VG
    {
       hack_lut[used] = EVH_MAX_MEMORY_ENTRY;
       used++;
    }

    init_menus();

    setAppSelect( -2, -2 );
    paste_buffer[0] = '\0';
}

hwt2_frame::~hwt2_frame() // destructor, clean up everything
{
   TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::~hwt2_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;

   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;
   local_hw     = NULL;
}

void hwt2_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( HARDWARE_TOOL, BIT_16, 0,"hwt2_frame::setWindowExtents ( %d, %d )", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width*2, height*2 );
   local_coord->setViewportExtents ( width, height );
}

void hwt2_frame::clearWindow()
{
   TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::clearWindow()");
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void hwt2_frame::configure_bgo ( bgo_frame *bgo, int row, int col ) // 5-7-96 VG
{
    if ( row < 0 ) // in headers
    {
       bgo->setIdentity( BGO_SELECT_DISABLE, HEADING_COLOR );  // make it gray
       if ( col == COL_MEMORY ) bgo->labelString ( "Display Type" );
       else if ( col == COL_EXECUTE) bgo->labelString ( "Execute" );
       else if ( col == COL_PINS  ) bgo->labelString ( "Pin Group" );
       else if ( col == COL_START ) bgo->labelString ( "Start Label/Location" );
       else if ( col == COL_STOP ) bgo->labelString ( "Stop Label/ #Vectors" );
    }
    else  // in object rows, possibly
    {
       SharedMemory::lock shmLock;
       const Expr *display_me = NULL;
       EVO_Hardware *hw2 = get_hardware_ptr();
       if ( hw2 )
       {
          EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
          if ( dx )
          {
	      const EVH_DisplayRow *xrow = dx->GetRow (row );
	      if ( xrow )
	      {
                  if ( col == COL_EXECUTE ) bgo->labelString ( "Execute Row" );
                  else if ( col == COL_MEMORY )
                  {
                      bgo->labelString ( evH_MemoryName ( xrow->GetMemType () ) );
                  }
                  else if ( col == COL_PINS  )
                  {
                      display_me = xrow->GetPinExpr ();
                      if ( display_me )
                         bgo->labelString ( display_me->DisplayCell ((ev_ExprDisplayMode)getExprDisplay() ) );
                  }
                  else if ( col == COL_START )
                  {
                      display_me = xrow-> GetStartExpr();
                      if ( display_me )
			{
			  if ( display_me->GetFundementalType () == EXPR_PAT_LABEL )   // LTXtr11355 Pattern label expression
			    bgo->labelString ( display_me->DisplayCell ( ev_ShowExpr ) );   // hack 7-14-97 VG
			  else
			    bgo->labelString ( display_me->DisplayCell ((ev_ExprDisplayMode)getExprDisplay() ) );
			}
                      if ( !xrow->StartValid() ) bgo->setIdentity( BGO_SELECT_DISABLE, RO_COLOR );  // make it gray
                  }
                  else if ( col == COL_STOP )
                  {
                      display_me = xrow->GetStopExpr();
                      if ( display_me )
			{
			  if ( display_me->GetFundementalType () == EXPR_PAT_LABEL )   // LTXtr11355 Pattern label expression
			    bgo->labelString ( display_me->DisplayCell ( ev_ShowExpr ) );   // hack 7-14-97 VG
			  else
                         bgo->labelString ( display_me->DisplayCell ((ev_ExprDisplayMode)getExprDisplay() ) );
			}
                      if ( !xrow->StopValid() ) bgo->setIdentity( BGO_SELECT_DISABLE, RO_COLOR );  // make it gray
                  }
	      }

          }
       }
    }
}

void hwt2_frame::simpleConnect()
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::simpleConnect()");
    int arow = -1, acol = -1, count = 0;
    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                configure_bgo ( bgo_cache[count], arow, acol );  // it does it all !
            }
    }
}

int hwt2_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo )
    {
        int row = selectedBgo->getAppRow();
        int col = selectedBgo->getAppCol();
        if ( row >= -1 && col != 0 )
            if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
            {
                if ( modifier_key & ControlMask )
                    local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
                else
                    local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
                setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
                setDropStatus( True );
            }
    }
    return ( getDropStatus() );
}


void hwt2_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::DropSiteUpdate ()");
    bgo_frame *selectedBgo = NULL;
    const char *instr = NULL;

    if ( getDropStatus() == True )
    {
        XUndefineCursor( local_gcm->get_display(), local_coord->swid );
        XFlush( local_gcm->get_display() );
        selectedBgo = findBgo ( xpos, ypos );
        if ( selectedBgo )
        {
            SharedMemory::lock shmLock;
            int row = selectedBgo->getAppRow();
            int col = selectedBgo->getAppCol();
            int udrag_row = getDragSource(EV_DRAG_ROW);
            int udrag_col = getDragSource(EV_DRAG_COL);
            if ( row == -1 && col != 0 )
            {
                set_motif_text( getCmd(), NULL );
                //  set_motif_text( helpMessages, "Incorrect destination for drag and drop operation" );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( (row == udrag_row) && (col == udrag_col) ) {
                set_motif_text( getCmd(), NULL );
                //  set_motif_text( helpMessages, "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
                //  set_motif_text( helpMessages, NULL );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( modifier_key & ControlMask )
            {  //  copy
                TR_DEBUG4( HARDWARE_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
                instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
                if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0';
                set_text ( row, col, paste_buffer, 0, get_site_number() );
                //  set_motif_text( helpMessages, "Completed Copy drag and drop operation." );
            }
            else
            {  // move
                TR_DEBUG4( HARDWARE_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
             instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
             else paste_buffer[0] = '\0';
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             set_text ( udrag_row, udrag_col, NULL, 0, get_site_number() );
             //  set_motif_text( helpMessages, "Completed Move drag and drop operation." );
            }
        }
        set_motif_text( getCmd(), NULL );
        setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
        setDropStatus ( False );
        update();
        draw_list();
    }
}

evm_multimenu *hwt2_frame::get_menu()  { return (menu_control); }  // return menu object

void hwt2_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, MENU_LAST  ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( MENU_MEMORY, "memory", (XtCallbackProc)hwt2_frame::menu_memory  );
    menu_control->add_menu( MENU_EXECUTE, "execute", (XtCallbackProc)hwt2_frame::menu_execute  );
    menu_control->add_menu( MENU_PINS, "pins", (XtCallbackProc)hwt2_frame::menu_pins  );
    menu_control->add_menu( MENU_START, "start", (XtCallbackProc)hwt2_frame::menu_start  );
    menu_control->add_menu( MENU_STOP, "stop", (XtCallbackProc)hwt2_frame::menu_stop  );
    menu_control->add_menu( MENU_HSIO_MEMORY, "hsio_memory", (XtCallbackProc)hwt2_frame::menu_hsio_memory);

    menu_control->add_menu_entry(  MENU_START, XmTITLE  );      // start
    menu_control->add_menu_entry(  MENU_START, XmSEPARATOR );
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry(  MENU_START, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry(  MENU_STOP, XmTITLE  );      // stop
    menu_control->add_menu_entry(  MENU_STOP, XmSEPARATOR );
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry(  MENU_STOP, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry(  MENU_PINS, XmTITLE  );        // pins
    menu_control->add_menu_entry(  MENU_PINS, XmSEPARATOR );
    menu_control->add_menu_entry(  MENU_PINS, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry(  MENU_PINS, XmPUSHBUTTON );    // expr...
    menu_control->add_menu_entry(  MENU_PINS, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry(  MENU_PINS, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry(  MENU_PINS, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry(  MENU_EXECUTE, XmTITLE  );        // execute menu
    menu_control->add_menu_entry(  MENU_EXECUTE, XmSEPARATOR );
    menu_control->add_menu_entry(  MENU_EXECUTE, XmPUSHBUTTON );    // Execute
    menu_control->add_menu_entry(  MENU_EXECUTE, XmPUSHBUTTON );    // insert row
    menu_control->add_menu_entry(  MENU_EXECUTE, XmPUSHBUTTON );    // delete row
    menu_control->add_menu_entry(  MENU_EXECUTE, XmPUSHBUTTON );    // clear row
    menu_control->add_menu_entry(  MENU_EXECUTE, XmPUSHBUTTON );    // execute all rows, LTXtr07820, 10-2-96 VG

    menu_control->add_menu_entry(  MENU_MEMORY, XmTITLE  );        // execute menu
    menu_control->add_menu_entry(  MENU_MEMORY, XmSEPARATOR );

    int used = 0;

    for ( int wacko = EVH_PATTERN; wacko < EVH_MAX_MEMORY_ENTRY; wacko++)
    {
       if ( evH_MemoryValid ((evh_memory)wacko ) )
       {
        //we need EVH_HSIO_SDRAM, EVH_HSIO_BRAM, EVH_HSIO_TX_SEQUENCER, EVH_HSIO_RX_SEQUENCER, EVH_HSIO_SEQUENCER  to be shown in HSIOMemory as sub-menus
        if( EVH_HSIO_SDRAM == wacko
            || EVH_HSIO_BRAM == wacko
            || EVH_HSIO_TX_SEQUENCER == wacko
            || EVH_HSIO_RX_SEQUENCER == wacko
            || EVH_HSIO_SEQUENCER  == wacko
        )
        {
            if( wacko == EVH_HSIO_SDRAM )//do this once
            {
              menu_control->add_menu_entry( MENU_MEMORY, XmCASCADEBUTTON,
              True, False, MENU_HSIO_MEMORY, 0, "HsioMemory"  );
              //save the HSIO menu number to use in callback
              hsio_mem_num = used;
            }
            //Add sub-menu SDRAM, BRAM, TX-SEQ, RX-SEQ to HsioMemory
            menu_control->add_menu_entry( MENU_HSIO_MEMORY, XmPUSHBUTTON,
            True, False, -1, 0, (char*) EV_NS( evH_MemoryName((evh_memory)wacko) ) );
        }
        else
        {
            menu_control->add_menu_entry( MENU_MEMORY, XmPUSHBUTTON,
            True, False, -1, 0,
            (char*) EV_NS( evH_MemoryName((evh_memory)wacko) )  ); // LTXun13600 hardwaretool menu is broken 10-10-00 VG
        }
        hack_lut[used] = (evh_memory)wacko;
        used++;
       }
    }
}

void hwt2_frame::refresh_object_display() //use loaded object, extract new states 5-9-96 VG
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_17,0,"hwt2_frame::refresh_object_display()"  );
    set_hardware_ptr ( local_hw );
}

void hwt2_frame::set_hardware_ptr ( EVO_Hardware *hardware_ptr )  // assign the local spec pointer
{
    TR_DEBUG1( HARDWARE_TOOL,BIT_17,0,"hwt2_frame::set_hardware_ptr ( 0x%X )",  hardware_ptr );
    local_hw = hardware_ptr;
    if ( local_hw )
    {
        SharedMemory::lock shmLock;  // get semaphore
        int rows = ADDED_ROWS;
        EVH_Display *dx = (EVH_Display*)local_hw->GetSetup( EVH_HWT_Display );
        if ( dx )
        {
            rows = dx->NumRows() + ADDED_ROWS;
        }
        local_cols = TOOL_COLS;
        app_cols   = TOOL_COLS;
        local_rows = rows;
        app_rows = rows;
    }
    else
    {
        local_cols = TOOL_COLS;
        app_cols = TOOL_COLS;
        local_rows = ADDED_ROWS;
        app_rows = ADDED_ROWS;
    }
    update();
    EVM_configure_scrollbar ( getVsb(), getLocalRows(),
                              getCreatedRows()-3, // slider size of the scrollbar
                              1,  getCreatedRows()-2 );  // page increment size of scrollbar
    EVM_configure_scrollbar ( getHsb(), getLocalCols(),
                              getCreatedCols() -3, // slider size of the scrollbar
                              1,  getCreatedCols()-2 );  // page increment size of scrollbar
}

void hwt2_frame::set_text ( int row, int col, const char *string, int, int  )  // user entered text, or dnd-ed it
{
    TR_DEBUG3( HARDWARE_TOOL,BIT_17,0,"hwt2_frame::set_text (%d, %d, %s )", row, col, string );
    if ( row >= 0 )
    {
        autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
        SharedMemory::lock shmLock;
        Expr *display_me = NULL;
        EVO_Hardware *hw2 = get_hardware_ptr();
        if ( hw2 )
        {
            if ( string == NULL ) string = ""; // trap the bad.
            EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
            if ( dx )
            {
                if ( string == NULL && col == COL_MEMORY  ) dx->ClearRow ( row );
                if ( string[0] == '\0' && col == COL_MEMORY  ) dx->ClearRow ( row );
                else
                {
                    EVH_DisplayRow *xrow = dx->ObtainRow ( row ); // get writable row
                    if ( xrow )
                    {
                        if ( col == COL_MEMORY )
                        {
                            const char *mem_name = NULL;
                            int counter = EVH_PATTERN;
                            for ( counter = EVH_PATTERN; counter <EVH_MAX_MEMORY_ENTRY; counter++)
                            {
                                mem_name = evH_MemoryName( (evh_memory)counter ); // get name
                                if ( string == NULL ) string = "";
                                if ( mem_name == NULL ) mem_name = "";
                                if ( strcasecmp( mem_name, string ) == 0 )
                                {
                                    xrow->SetMemType ( (evh_memory)counter  );  // hack me, matey...
                                }
                            }
                        }
                        else if ( col == COL_PINS  )
                        {
                            display_me = xrow->ObtainPinExpr ();
                            display_me->Change ( string );
                        }
                        else if ( col == COL_START )
                        {
                            display_me = xrow->ObtainStartExpr();
                            display_me->Change ( string );
                        }
                        else if ( col == COL_STOP )
                        {
                            display_me = xrow->ObtainStopExpr();
                            display_me->Change ( string );
                        }
                    }
                }
            }
        }
    }
}

const char *hwt2_frame::get_text ( int row, int col, int dmode, int  )  // display, command line needs the current text
{
    if ( row < 0 ) // in headers
    {
       if ( col == COL_MEMORY ) return ( "Memory Type" );
       else if ( col == COL_EXECUTE) return ( "Execute" );
       else if ( col == COL_PINS  ) return ( "Pin Group" );
       else if ( col == COL_START ) return ( "Start" );
       else if ( col == COL_STOP )  return( "Stop" );
    }
    else  // in object rows, possibly
    {
       SharedMemory::lock shmLock;
       const Expr *display_me = NULL;
       EVO_Hardware *hw2 = get_hardware_ptr();
       if ( hw2 )
       {
          EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
          if ( dx )
          {
	      const EVH_DisplayRow *xrow = dx->GetRow (row );
	      if ( xrow )
	      {
                  if ( col == COL_EXECUTE ) return ( "Execute Row" );
                  else if ( col == COL_MEMORY )
                  {
                       return( evH_MemoryName ( xrow->GetMemType() ) );
                  }
                  else if ( col == COL_PINS  )
                  {
                      display_me = xrow->GetPinExpr();
                      if ( display_me )
                         return ( display_me->DisplayCell( (ev_ExprDisplayMode)dmode ) );
                  }
                  else if ( col == COL_START )
                  {
                      display_me = xrow->GetStartExpr();
                      if ( display_me )
                         return ( display_me->DisplayCell ((ev_ExprDisplayMode)dmode ) );
                   }
                  else if ( col == COL_STOP )
                  {
                      display_me = xrow->GetStopExpr();
                      if ( display_me )
                         return ( display_me->DisplayCell ((ev_ExprDisplayMode)dmode ) );
                  }
	      }

          }
       }
    }
    return ( NULL );
}


Expr *hwt2_frame::get_cell_expr ( int row, int col )  // 5-13-96 VG
{
    if ( row >= 0 )  // in object rows, possibly
    {
       SharedMemory::lock shmLock;
       EVO_Hardware *hw2 = get_hardware_ptr();
       if ( hw2 )
       {
          EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
          if ( dx )
          {
	      const EVH_DisplayRow *xrow = dx->GetRow (row );
	      if ( xrow )
	      {
                  if ( col == COL_PINS  )
                  {
                       return ( (Expr*)xrow->GetPinExpr() );
                  }
                  else if ( col == COL_START )
                  {
                      return (  (Expr*)xrow->GetStartExpr() );
                   }
                  else if ( col == COL_STOP )
                  {
                      return ( (Expr*)xrow->GetStopExpr() );
                  }
	      }

          }
       }
    }
    return ( NULL );
}

void hwt2_frame::execute_row ( bgo_frame *bgo, int row ) // 5-7-96 VG
{
       //flash it, and call execute too.
     SharedMemory::lock shmLock;
     const Expr *display_me = NULL;
     EVO_Hardware *hw2 = get_hardware_ptr();
     if ( row < 0 ) return;
     if ( hw2 )
     {
         EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
         if ( dx )
         {
             if ( dx->ValidRow (row ) )
             {
                 EVH_DisplayRow *xrow = dx->ObtainRow ( row );
                 if ( xrow )
                 {
                     if ( bgo )
                         if ( bgo->getAppCol() == COL_EXECUTE )
                         {
                             bgo->show();
                             bgo->labelString ( "...Working..." );
                             bgo->show();
                         }
                     xrow->Execute ();
                     if ( bgo )
                         if ( bgo->getAppCol() == COL_EXECUTE )
                         {
                             bgo->labelString ( "Execute Row" );
                             bgo->show();
                         }
                 }
             }
         }
     }
}

void hwt2_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    hwt2_frame *frame = (hwt2_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

void hwt2_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    hwt2_frame *frame = (hwt2_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

static int first_expose = False;

void hwt2_frame::x_events ( Widget widget, XtPointer client, XEvent *event )
{
    hwt2_frame *frame = (hwt2_frame *)client;
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
    int row = 0, col = 0;
    char string[1024];
    static Time oldtime;

    switch ( event->type )
    {
      case Expose :
        if ( first_expose == False )
        {
            Dimension width = 0, height = 0;
            XtVaGetValues ( widget, XmNwidth, &width, XmNheight, &height, NULL );
            iCOORD *xix = frame->get_coord();
            TR_DEBUG5 ( HARDWARE_TOOL, BIT_26, 0,
                        "hwt2_frame::x_events(), first_expose == False, widget %s = %d,%d wid = 0x%X, 0x%X",
                    XtName(widget), width, height,  XtWindow (widget),  xix->swid );
            if ( xix->swid == 0 )
            {
                xix->swid = XtWindow (widget);
                frame->setWindowExtents ( width, height ); //event->xexpose.width, event->xexpose.height  );
                frame->clearWindow();
                frame->update();
                EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                          frame->getCreatedRows()-3, // slider size of the scrollbar
                                          1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
                EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                          frame->getCreatedCols() -3, // slider size of the scrollbar
                                          1,  frame->getCreatedCols()-2 );  // page increment size of scrollbar
            }
                frame->draw_list();
            first_expose = True;
        }
        else
            frame->draw_list();
        break;
      case ConfigureNotify :
        TR_DEBUG3( HARDWARE_TOOL,BIT_26,0,"hwt2_frame::x_events () ConfigureNotify event %s = %d,%d ",
                 XtName(widget),  event->xconfigure.width, event->xconfigure.height );
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        frame->update();
        EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                  frame->getCreatedRows()-3, // slider size of the scrollbar
                                  1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
        EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                  frame->getCreatedCols()-3, // slider size of the scrollbar
                                  1, frame->getCreatedCols()-2 );  // page increment size of scrollbar
        break;
      case ButtonPress:
        if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
            selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( selectedBgo )
            {
                lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
                if ( lastTh )
                {
                    lastTh->setSelect(0);
                    lastTh->show();
                }
                if ( selectedBgo->getAppCol() == -1 )
                {
                   selectedBgo->show();  // and process the real selected BGO
                }
                selectedBgo->setSelect(1); // try to set this BGO to selected
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    if ( DoubleClickAction(event->xbutton.time, oldtime,
		    	delta_click) )  // ** HANDLE DOUBLE CLICK ACTION **
                    {
                        frame->execute_row ( selectedBgo, selectedBgo->getAppRow()  ); // 5-7-96 VG
                    }
                    selectedBgo->show();  // and process the real selected BGO
                    frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                    ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
		    row = selectedBgo->getAppRow();
		    col = selectedBgo->getAppCol();
		    if ( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) != NULL  ) {
		       sprintf( string, frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
		    }
		    else {
		       string[0] = '\0';
		    }

		    set_motif_text( frame->getCmd(), string );
                    XmTextSetSelection ( frame->getCmd(), 0,
                           XmTextGetLastPosition(frame->getCmd()),
                           event->xbutton.time );  // will THIS work ??? 5-14-96 VG
                }
            }
        }
        if ( event->xbutton.button == 2 )
        {
            int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            if ( is_wacked == False )
                frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
        if ( event->xbutton.button == 3 )
        {
            TR_DEBUG0( HARDWARE_TOOL,BIT_16,0,"hwt2_frame::x_events() ButtonPress 3  event ");
            evm_multimenu *menu = frame->get_menu();
            int column = -2, /*row_inner = -2,*/ cell_type = 2001;
            if ( selectedBgo )
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    column = selectedBgo->getAppCol();
                    //row_inner = selectedBgo->getAppRow();
                }

            if ( column == COL_MEMORY ) menu->popup_menu ( MENU_MEMORY, (XButtonPressedEvent*)event );
            else if ( column == COL_EXECUTE ) menu->popup_menu ( MENU_EXECUTE, (XButtonPressedEvent*)event );
            else if ( column == COL_PINS ) menu->popup_menu ( MENU_PINS, (XButtonPressedEvent*)event );
            else if ( column == COL_START ) menu->popup_menu ( MENU_START, (XButtonPressedEvent*)event );
            else if ( column == COL_STOP ) menu->popup_menu ( MENU_STOP, (XButtonPressedEvent*)event );
	    else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
        }
        oldtime = event->xbutton.time;
        break;
      case LeaveNotify :
      {
          frame->DragCancel();
          frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
      break;
      case ButtonRelease:
        if ( event->xbutton.button == 2 )
        {
            frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
            frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
        break;
      case MotionNotify:
        if (  event->xmotion.state & Button2Mask )
        {
            frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
        break;
      default :
        TR_DEBUG2 ( HARDWARE_TOOL, BIT_26, 0,
                    "hwt2_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

void hwt2_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{
    char string[1024];

    hwt2_frame *frame = (hwt2_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_text ( row, col, str );
    if ( col == COL_MEMORY )
    {
        frame->refresh_object_display();
        frame->update();
        frame->draw_list();
    }
    TR_DEBUG3 ( HARDWARE_TOOL, BIT_16, 0,"hwt2_frame::command_exec ( %d, %d, %s )", row, col, str );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
	if ( frame->get_text( row, col, (int)ev_ShowExpr ) != NULL ) {
	   sprintf( string, frame->get_text( row, col, (int)ev_ShowExpr ) );
	}
	else {
	   string[0] = '\0';
	}
        set_motif_text( frame->getCmd(), string );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}

void hwt2_frame::menu_start ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_start (%d)", number );

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 : /* Find ... */
         instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
         spawn_label_builder ( FRAME_MEMORY, instr ); // in callbacks.cxx  5-13-96 VG
        break;
      case 3 :  /* Expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 4 :  /* examine... */
        examine_pattern_label ( frame->get_cell_expr ( row, col ) ); // from the old tool.
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, "", 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void hwt2_frame::menu_stop ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_stop (%d)", number );

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* Find ... */
         instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
         spawn_label_builder ( FRAME_MEMORY, instr ); // in callbacks.cxx  5-13-96 VG
        break;
      case 3 :  /* Expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 4 :  /* examine... */
        examine_pattern_label ( frame->get_cell_expr ( row, col ) ); // from the old tool.
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, "", 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void hwt2_frame::menu_pins( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_pins (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2: // find...
        {
            SharedMemory::lock shmLock;
            EVO_Hardware *hw2 = frame->get_hardware_ptr();
            if ( hw2 )
            {
                EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
                if ( dx )
                {
                    EVH_DisplayRow *xrow = dx->ObtainRow ( row ); // get writable row
		    // Pass the ObtainPinExpr() so that the current pin selection is shown in the pin finder
                    spawn_pin_finder ( FRAME_MEMORY, xrow->ObtainPinExpr() ); // in callbacks.cxx  5-13-96 VG
                }
            }
        }
        break;
      case 3 :  /* expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 4 :  /* copy */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* cut  */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, "", 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      default:
        break;
    }
}

void hwt2_frame::menu_execute( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0/*, col = 0*/;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_execute (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    row = frame->getSelectRow();
    //col = frame->getSelectCol();

    EVH_Display *dx = NULL;
    EVO_Hardware *hw2 = frame->get_hardware_ptr();
    if ( hw2 )
    {
         dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
    }

    switch ( number )
    {
      case 2:  // execute
        frame->execute_row ( selectedBgo, row );
        break;
      case 3: // clear row
        if ( dx )
        {
            dx->ClearRow( row );
        }
        break;
      case 4: // insert row
        if ( dx )
        {
            dx->InsertRow( row );
        }
        break;
      case 5: // delete row
        if ( dx )
        {
            dx->DeleteRow( row );
        }
        break;
      case 6: //execute all rows, LTXtr07820, 10-2-96 VG
        if ( dx )
        {
            EVH_DisplayRow *xrow = NULL;
            int numrows=0, dorow=0;

            numrows = dx->NumRows();
            for ( dorow=0; dorow < numrows;  dorow++)
            {
                if ( dx->ValidRow ( dorow ) )
                {
                    xrow = dx->ObtainRow ( dorow );
                    if ( xrow )
                        xrow->Execute ();
                }
            }
        }
        break;
       default:
        break;
    }
    frame->update();
    frame->draw_list();
}

void hwt2_frame::menu_memory( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row =0, col =0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_memory(%d) ", number );
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    if ( row >= 0 )
    {
       SharedMemory::lock shmLock;
       EVO_Hardware *hw2 = frame->get_hardware_ptr();
       if ( hw2 )
       {
          EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
          if ( dx )
          {
	      EVH_DisplayRow *xrow = dx->ObtainRow ( row ); // get writable row
	      if ( xrow )
	      {
                  if ( col == COL_MEMORY )
                  {
                      xrow->SetMemType ( hack_lut[ number-2 ] );  // hack me, matey...
                      frame->refresh_object_display();
                  }
	      }

          }
       }
    }
    frame->update();
    frame->draw_list();
}


void hwt2_frame::menu_hsio_memory( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row =0, col =0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
    hwt2_frame *frame = (hwt2_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_2,0,"hwt2_frame::menu_hsio_memory(%d) ", number );

    row = frame->getSelectRow();
    col = frame->getSelectCol();
    if ( row >= 0 )
    {
        SharedMemory::lock shmLock;
        EVO_Hardware *hw2 = frame->get_hardware_ptr();
        if ( hw2 )
        {
            EVH_Display *dx = (EVH_Display*) hw2->GetSetup( EVH_HWT_Display );
            if ( dx )
            {
                EVH_DisplayRow *xrow = dx->ObtainRow ( row ); // get writable row
                if ( xrow )
                {
                    if ( col == COL_MEMORY )
                    {
                        xrow->SetMemType ( hack_lut[number + frame->get_hsio_num()] );  //get HsioMemory number for its sub-menus
                        frame->refresh_object_display();
                    }
                }//if ( xrow  )
            }//if ( dx )
        }// if ( hw2 )
    }//if ( row >= 0 )
    frame->update();
    frame->draw_list();
}


bgo_frame* hwt2_frame::userCreateBgo()
{
    hwBgo* return_bgo = new hwBgo ( local_coord, local_gcm );  // default bgo_frame
     // constructor, when a new type bgo_frame is used, put it's constructor here.
    return_bgo->setIdentity ( BGO_SAFE, False);       // make bgo undisplayable
    return_bgo->setIdentity ( BGO_SELECT_DISABLE, 0); // not disabled
    return_bgo->setIdentity ( BGO_SELECT, 0);  // unselected
    return_bgo->setIdentity ( AXIS_BGO_MODE , 0);
    return_bgo->setIdentity ( AXIS_BGO_SPECIAL,  0);
    return_bgo->setIdentity ( AXIS_BGO_TRIANGLE, 0);
    return_bgo->setColors ( 4, 0 );
    return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

//// #     # #     # ####### ######
//// #     # #  #  #    #    #     #
//// #     # #  #  #    #    #     #
//// ####### #  #  #    #    ######
//// #     # #  #  #    #    #
//// #     # #  #  #    #    #
//// #     #  ## ##     #    #
////
////  ####### ######     #    #     # #######
////  #       #     #   # #   ##   ## #
////  #       #     #  #   #  # # # # #
////  #####   ######  #     # #  #  # #####
////  #       #   #   ####### #     # #
////  #       #    #  #     # #     # #
////  #       #     # #     # #     # #######

hwtp_frame::hwtp_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_hw( NULL ),
     local_site( 0 ),
     personality( 0 ),
     max_segs(0),    // how many do we have to create a TOC for?
     which_segment(0), // which one are we looking at?
     is_multiple_segs(HW_SINGLE_SEGMENT),  // is it a multiple segment view?
     segTocList(NULL)  // list widget that is the table of contents
{
    default_width = 160;
    default_height = 24;
    if( user_heights ) delete[] user_heights;
    user_heights = NULL;
    heights_length = 0;
    local_cols = STATUS_SETUP_COLS;
    app_cols = STATUS_SETUP_COLS;
    local_rows = ADDED_ROWS;
    app_rows = ADDED_ROWS;
    setWidth( COL_LABEL1, 160 );
    setWidth( COL_VALUE1, 160 );
    setWidth( COL_LABEL2, 160 );
    setWidth( COL_VALUE2, 160 );
    if ( da )
    {
        Dimension width = 0, height = 0;
        XtVaGetValues ( da, XmNwidth, &width, XmNheight, &height, NULL );
        //     XtVaSetValues ( da, XmNwidth, width, XmNheight, height, NULL );
        local_coord = new iCOORD;
        local_coord->swid = XtWindow(da);
        local_coord->setScaling ( 1.0, 1.0 ); // scaling
        local_coord->setLimits ( 0, 0, width*2, height*2 );
        local_coord->setViewportOrigin ( 0, 0 );
        local_coord->setViewportExtents ( width, height );
        setWindowExtents (  width, height, False );
        TR_DEBUG3( HARDWARE_TOOL,BIT_25,0,"hwtp_frame::hwtp_frame() %s = %d,%d", XtName(da),width,height );
    }
    setBgoPointers ( local_coord, lgcm, None );
    setExprDisplay ( (int)ev_ShowValue  );

    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)hwtp_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)hwtp_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)hwtp_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)hwtp_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)hwtp_frame::x_events, (XtPointer)this  );
    if ( cmd )
        XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)hwtp_frame::command_exec, (XtPointer)this  );

    init_menus();

    setAppSelect( -2, -2 );
    paste_buffer[0] = '\0';

}

hwtp_frame::~hwtp_frame() // destructor, clean up everything
{
   TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::~hwtp_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;
   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;
   local_hw     = NULL;
}

void hwtp_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
    TR_DEBUG2 ( HARDWARE_TOOL, BIT_26, 0,"hwtp_frame::setWindowExtents ( %d, %d)", width, height );
    if (  window_width > width || window_height > height )
        if ( update_on_shrink )
            draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
    window_width = width;
    window_height = height;
    local_coord->setLimits ( 0, 0, width+200, height+200 );
    local_coord->setViewportExtents ( width, height );
}

void hwtp_frame::clearWindow()
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::clearWindow()");
    XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void hwtp_frame::configure_bgo ( bgo_frame *bgo, int row, int col ) // 5-7-96 VG
{
    const char *txt = NULL;
    if ( bgo )
    {
        if ( get_personality() == SETUP_PERSONALITY )
        {
            if ( col == COL_LABEL1 || col == COL_LABEL2 )
                bgo->setIdentity( BGO_SELECT_DISABLE, HEADING_COLOR );  // make it gray
        }
        else if ( get_personality() == STATUS_PERSONALITY  )
        {
            bgo->setIdentity( BGO_SELECT_DISABLE, RO_COLOR );  // make it gray
        }
        txt = get_text ( row, col, getExprDisplay() );
        if ( txt == NULL ) txt = "";
        bgo->labelString ( txt );
    }
}

void hwtp_frame::simpleConnect()
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::simpleConnect()");
    int arow = -1, acol = -1, count = 0;
    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                configure_bgo ( bgo_cache[count], arow, acol );  // it does it all !
            }
    }
}

int hwtp_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{

    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
        int row = selectedBgo->getAppRow();
        int col = selectedBgo->getAppCol();
        if ( col == 0 || col == 2 )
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

void hwtp_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::DropSiteUpdate ()");
    bgo_frame *selectedBgo = NULL;
    const char *instr = NULL;

    if ( getDropStatus() == True )
    {
        XUndefineCursor( local_gcm->get_display(), local_coord->swid );
        XFlush( local_gcm->get_display() );
        selectedBgo = findBgo ( xpos, ypos );
        if ( selectedBgo ) {
            SharedMemory::lock shmLock;
            int row = selectedBgo->getAppRow();
            int col = selectedBgo->getAppCol();
            int udrag_row = getDragSource(EV_DRAG_ROW);
            int udrag_col = getDragSource(EV_DRAG_COL);
            if ( col == -1 || col == 2 )
            {
                if ( getCmd() )
                    set_motif_text( getCmd(), NULL );
                //            set_motif_text( helpMessages, "Incorrect destination for drag and drop operation" );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( (row == udrag_row) && (col == udrag_col) )
            {
                if ( getCmd() )
                    set_motif_text( getCmd(), NULL );
                //     set_motif_text( helpMessages, "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
                //           set_motif_text( helpMessages, NULL );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( modifier_key & ControlMask )
            {  // copy
                TR_DEBUG4( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
                instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
                if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0';
                set_text ( row, col, paste_buffer, 0, get_site_number() );
                //        set_motif_text( helpMessages, "Completed Copy drag and drop operation." );
            }
            else
            {  // move
                TR_DEBUG4( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
                instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
                if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0';
                set_text ( row, col, paste_buffer, 0, get_site_number() );
                set_text ( udrag_row, udrag_col, NULL, 0, get_site_number() );
                //       set_motif_text( helpMessages, "Completed Move drag and drop operation." );
            }
        }
        if ( getCmd() )
            set_motif_text( getCmd(), NULL );
        setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
        setDropStatus ( False );
        update();
        draw_list();
    }
}

evm_multimenu *hwtp_frame::get_menu()  { return (menu_control); }  // return menu object

void hwtp_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::init_menus()");

    if ( get_personality() == SETUP_PERSONALITY )
    {
        menu_control = new evm_multimenu ( dArea, MENU_SHARE_LAST ); // the big one, 7-17-93 VG
        menu_control->set_info_pointer ( (XtPointer)this );
        menu_control->add_menu( MENU_SHARE_EXPR, "expr", (XtCallbackProc)hwtp_frame::menu_1  );
        menu_control->add_menu( MENU_SHARE_BOOL, "bool", (XtCallbackProc)hwtp_frame::menu_2  );
        menu_control->add_menu( MENU_SHARE_INT, "int", (XtCallbackProc)hwtp_frame::menu_3  );
        menu_control->add_menu( MENU_SHARE_CONTROL, "control", (XtCallbackProc)hwtp_frame::menu_4 );
        menu_control->add_menu( MENU_SHARE_OUTPUT, "output", (XtCallbackProc)hwtp_frame::menu_5 );
        menu_control->add_menu( MENU_SHARE_EXECUTE, "execCont", (XtCallbackProc)hwtp_frame::menu_6 );

        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmTITLE  );      // expr ( pat label expr... )
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmPUSHBUTTON );  // find label...
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmPUSHBUTTON );  // expr...
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmPUSHBUTTON );  // copy
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmPUSHBUTTON );  // paste
        menu_control->add_menu_entry( MENU_SHARE_EXPR, XmPUSHBUTTON );  // cut

        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmTITLE  );      // bool
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // True
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // False
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // expr...
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // copy
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // paste
        menu_control->add_menu_entry( MENU_SHARE_BOOL, XmPUSHBUTTON );  // cut

        menu_control->add_menu_entry( MENU_SHARE_INT, XmTITLE  );        //  int
        menu_control->add_menu_entry( MENU_SHARE_INT, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_INT, XmPUSHBUTTON );    // expr...
        menu_control->add_menu_entry( MENU_SHARE_INT, XmPUSHBUTTON );    // copy
        menu_control->add_menu_entry( MENU_SHARE_INT, XmPUSHBUTTON );    // paste
        menu_control->add_menu_entry( MENU_SHARE_INT, XmPUSHBUTTON );    // cut

        menu_control->add_menu_entry( MENU_SHARE_CONTROL, XmTITLE  );        //datalog control
        menu_control->add_menu_entry( MENU_SHARE_CONTROL, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_CONTROL, XmPUSHBUTTON );    // no log
        menu_control->add_menu_entry( MENU_SHARE_CONTROL, XmPUSHBUTTON );    // multipass
        menu_control->add_menu_entry( MENU_SHARE_CONTROL, XmPUSHBUTTON );    // single pass

        menu_control->add_menu_entry( MENU_SHARE_OUTPUT, XmTITLE  );        // datalog output
        menu_control->add_menu_entry( MENU_SHARE_OUTPUT, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_OUTPUT, XmPUSHBUTTON );    // DV
        menu_control->add_menu_entry( MENU_SHARE_OUTPUT, XmPUSHBUTTON );    // PatternTool

        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmTITLE  );        // datalog output
        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmSEPARATOR );
        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmPUSHBUTTON );    //
        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmPUSHBUTTON );    //
        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmPUSHBUTTON );    //
        menu_control->add_menu_entry( MENU_SHARE_EXECUTE, XmPUSHBUTTON );    //
 }
}

void hwtp_frame::set_hardware_ptr ( EVO_Hardware *hardware_ptr )  // assign the local spec pointer
{
    TR_DEBUG1( HARDWARE_TOOL,BIT_27,0,"hwtp_frame::set_hardware_ptr (0x%X)", hardware_ptr );
    local_hw = hardware_ptr;
    if ( local_hw )
    {
        int rows = ADDED_ROWS;
        SharedMemory::lock shmLock;  // get semaphore
        local_rows = rows;
        app_rows = rows;
        if ( get_personality() == SETUP_PERSONALITY ) local_rows = app_rows = SETUP_ROWS;
        else if ( get_personality() == STATUS_PERSONALITY ) local_rows = app_rows = STATUS_ROWS-1;
        local_cols = STATUS_SETUP_COLS;
        app_cols= STATUS_SETUP_COLS;
    }
    else
    {
        local_cols = STATUS_SETUP_COLS;
        app_cols= STATUS_SETUP_COLS;
        local_rows = ADDED_ROWS;
        app_rows = ADDED_ROWS;
    }
    update();
    EVM_configure_scrollbar ( getVsb(), getLocalRows(),
                              getCreatedRows()-3, // slider size of the scrollbar
                              1,  getCreatedRows()-2 );  // page increment size of scrollbar
    EVM_configure_scrollbar ( getHsb(), getLocalCols(),
                              getCreatedCols() -3, // slider size of the scrollbar
                              1,  getCreatedCols()-2 );  // page increment size of scrollbar
}

Expr *hwtp_frame::get_cell_expr ( int row, int col ) // 5-13-96 VG
{
    if ( get_personality() == SETUP_PERSONALITY )
    {
       SharedMemory::lock shmLock;
       EVH_Execute *dx = NULL;
       EVO_Hardware *hwx = get_hardware_ptr();
       if ( hwx )
       {
           const Expr *xexpr = NULL;
           dx = (EVH_Execute *)hwx->GetSetup( EVH_HWT_Execute );
           if ( dx )
           {
              if ( col == COL_VALUE1 && row == ROW_0 ) xexpr = dx->GetSetupExpr(EVH_FailLimit);
              else if ( col == COL_VALUE1 && row == ROW_1 ) xexpr = dx->GetSetupExpr(EVH_PatternStart);
              else if ( col == COL_VALUE1 && row == ROW_2 ) xexpr = dx->GetSetupExpr(EVH_StopOnAddress);
              else if ( col == COL_VALUE1 && row == ROW_3 ) xexpr = dx->GetSetupExpr(EVH_StopOnCount);
              else if ( col == COL_VALUE2 && row == ROW_0 ) xexpr = dx->GetSetupExpr(EVH_IgnoreAddress);
              else if ( col == COL_VALUE2 && row == ROW_1 ) xexpr = dx->GetSetupExpr(EVH_IgnoreCount);
              else if ( col == COL_VALUE2 && row == ROW_2 ) xexpr = dx->GetSetupExpr(EVH_IgnoreFails);
              return ( (Expr*)xexpr );
           }
       }
    }
    return ( NULL );
}

void hwtp_frame::set_text ( int row, int col, const char *string, int, int  )  // user entered text, or dnd-ed it
{
    TR_DEBUG3( HARDWARE_TOOL,BIT_27,0,"hwtp_frame::set_text (%d, %d, %s )", row, col, string );
    EVO_Hardware *hw2 = NULL;
    EVH_Execute *dx = NULL;
    Expr *xexpr = NULL;

    if ( get_personality() == SETUP_PERSONALITY )
    {
        autogen_hardware(); // when you dont have one and you need one... 5-29-96 VG
        SharedMemory::lock shmLock;
        hw2 = get_hardware_ptr();
        if ( hw2 )
        {
	    if ( string == NULL ) string = ""; // trap the bad.
            dx = (EVH_Execute *)hw2->GetSetup( EVH_HWT_Execute );
            if ( dx )
            {
                if ( col == COL_VALUE1 && row == ROW_4 )
                {
                    if ( string[0] == 'N' || string[0] == 'n' ) dx->SetDLControl ( EVH_NoLogging );
                    else if ( string[0] == 'M' || string[0] == 'm' ) dx->SetDLControl ( EVH_MultiPass );
                    else if ( string[0] == 'S' || string[0] == 's' ) dx->SetDLControl ( EVH_SinglePass );
                    return;
                }
                else if ( col == COL_VALUE2 && row == ROW_4 )
                {
                    if ( string[0] == 'D' || string[0] == 'd' ) dx->SetDLOutput ( EVH_OutputToExec  );
                    else if ( string[0] == 'P' || string[0] == 'p' ) dx->SetDLOutput ( EVH_OutputToPatTool  );
                    return;
                }
                if ( col == COL_VALUE2 && row == ROW_3 )
                {
                    if ( string[0] == 'N' || string[0] == 'n' ) dx->SetExecuteControl ( EVH_Normal );
                    else if ( string[0] == 'A' || string[0] == 'a' ) dx->SetExecuteControl ( EVH_X2APass );
                    else if ( string[0] == 'B' || string[0] == 'b' ) dx->SetExecuteControl ( EVH_X2BPass );
                    else if ( string[0] == 'X' || string[0] == 'x' ) dx->SetExecuteControl ( EVH_X2Both );
                    return;
                }
                else if ( col == COL_VALUE1 && row == ROW_0 ) xexpr = dx->ObtainSetupExpr(EVH_FailLimit);

		// Set the type of the PatternStartExpr based on the user inputs.
		else if ( col == COL_VALUE1 && row == ROW_1 ) {
		  xexpr = dx->ObtainSetupExpr(EVH_PatternStart);
		  if ((string != NULL) && (string[0] != '\0')) {
		    double temp_d = atof (string);
		    int    temp_i = atoi (string);
		    if ((temp_d == 0.0) && (temp_i == 0) && (string[0] != '0')) {
		      xexpr -> FixType (EXPR_PAT_LABEL);
		    }
		    else if (temp_d == temp_i) {
		      xexpr -> FixType (EXPR_INTEGER);
		    }
		    else {
		      xexpr -> FixType (EXPR_REAL);
		    }
		  }
		  else {
		    xexpr -> FixType (EXPR_INTEGER);
		  }
		}
		else if ( col == COL_VALUE1 && row == ROW_2 ) xexpr = dx->ObtainSetupExpr(EVH_StopOnAddress);
                else if ( col == COL_VALUE1 && row == ROW_3 ) xexpr = dx->ObtainSetupExpr(EVH_StopOnCount);
                else if ( col == COL_VALUE2 && row == ROW_0 ) xexpr = dx->ObtainSetupExpr(EVH_IgnoreAddress);
                else if ( col == COL_VALUE2 && row == ROW_1 ) xexpr = dx->ObtainSetupExpr(EVH_IgnoreCount);
                else if ( col == COL_VALUE2 && row == ROW_2 ) xexpr = dx->ObtainSetupExpr(EVH_IgnoreFails);
                if ( xexpr )
                {
                   xexpr->Change ( string );
                }
            }
        }
    }
}

const char *hwtp_frame::get_text ( int row, int col, int expr_mode,  int )  // display, command line needs the current text
{
    EVO_Hardware *hw2 = NULL;
    EVH_Execute *dx = NULL;
    const Expr *xexpr = NULL;
    TR_DEBUG2( HARDWARE_TOOL,BIT_27,0,"hwtp_frame::get_text (%d, %d )", row, col );

    if ( get_personality() == SETUP_PERSONALITY )
    {
        if ( col == COL_LABEL1 && row == ROW_0 ) return ( PatSetupName(EVH_FailLimit) );
        if ( col == COL_LABEL1 && row == ROW_1 ) return ( PatSetupName(EVH_PatternStart) );
        if ( col == COL_LABEL1 && row == ROW_2 ) return ( PatSetupName(EVH_StopOnAddress) );
        if ( col == COL_LABEL1 && row == ROW_3 ) return ( PatSetupName(EVH_StopOnCount) );
        if ( col == COL_LABEL1 && row == ROW_4 ) return ("Datalog Control" );

        if ( col == COL_LABEL2 && row == ROW_0 ) return ( PatSetupName(EVH_IgnoreAddress) );
        if ( col == COL_LABEL2 && row == ROW_1 ) return ( PatSetupName(EVH_IgnoreCount) );
        if ( col == COL_LABEL2 && row == ROW_2 ) return ( PatSetupName(EVH_IgnoreFails) );
        if ( col == COL_LABEL2 && row == ROW_3 ) return ("Execution Control" );
        if ( col == COL_LABEL2 && row == ROW_4 ) return ("Datalog Output" );
        SharedMemory::lock shmLock;
        hw2 = get_hardware_ptr();
        if ( hw2 )
        {
            dx = (EVH_Execute *)hw2->GetSetup( EVH_HWT_Execute );
            if ( dx )
            {
                if ( col == COL_VALUE1 && row == ROW_4 )
                {
                    return (  DatalogControlName ( dx->GetDLControl() ) );
                }
                else if ( col == COL_VALUE2 && row == ROW_4 )
                {
                    return (  DatalogOutputName  ( dx->GetDLOutput() ) );
                }
                else if ( col == COL_VALUE2 && row == ROW_3 )
                {
                    return (  ExecuteControlName ( dx->GetExecuteControl() ) );
                }
               else if ( col == COL_VALUE1 && row == ROW_0 ) xexpr = dx->GetSetupExpr(EVH_FailLimit);
                else if ( col == COL_VALUE1 && row == ROW_1 ) xexpr = dx->GetSetupExpr(EVH_PatternStart);
                else if ( col == COL_VALUE1 && row == ROW_2 ) xexpr = dx->GetSetupExpr(EVH_StopOnAddress);
                else if ( col == COL_VALUE1 && row == ROW_3 ) xexpr = dx->GetSetupExpr(EVH_StopOnCount);
                else if ( col == COL_VALUE2 && row == ROW_0 ) xexpr = dx->GetSetupExpr(EVH_IgnoreAddress);
                else if ( col == COL_VALUE2 && row == ROW_1 ) xexpr = dx->GetSetupExpr(EVH_IgnoreCount);
                else if ( col == COL_VALUE2 && row == ROW_2 ) xexpr = dx->GetSetupExpr(EVH_IgnoreFails);
                if ( xexpr )
                {
		  if ( xexpr->GetFundementalType () == EXPR_PAT_LABEL )   // LTXtr11355 Pattern label expression
		    return(  xexpr->DisplayCell ( ev_ShowExpr ) );   // hack 7-14-97 VG
		  else
                    return ( xexpr->DisplayCell ((ev_ExprDisplayMode)expr_mode ) );
                }
            }
        }
    }
    else if (  get_personality() == STATUS_PERSONALITY )
      {
#if !defined (VX6)

	// dnt, vx 500 views
        if ( col == COL_LABEL1 && row == ROW_0 ) return ( PatStatusName(EVH_CpmStartLabel ) );
        if ( col == COL_LABEL1 && row == ROW_1 ) return ( PatStatusName(EVH_DpmStartLabel ) );
        if ( col == COL_LABEL1 && row == ROW_2 ) return ( PatStatusName(EVH_CpmStopLabel ) );
        if ( col == COL_LABEL1 && row == ROW_3 ) return ( PatStatusName(EVH_DpmStopLabel ) );
        if ( col == COL_LABEL1 && row == ROW_4 ) return ( PatStatusName(EVH_ApgStopLabel ) );
        if ( col == COL_LABEL1 && row == ROW_5 ) return ( PatStatusName(EVH_StopCountUser ) );
        if ( col == COL_LABEL2 && row == ROW_0 ) return ( PatStatusName(EVH_CpmStartAbs ) );
        if ( col == COL_LABEL2 && row == ROW_1 ) return ( PatStatusName(EVH_DpmStartAbs ) );
        if ( col == COL_LABEL2 && row == ROW_2 ) return ( PatStatusName(EVH_CpmStopAbs ) );
        if ( col == COL_LABEL2 && row == ROW_3 ) return ( PatStatusName(EVH_DpmStopAbs ) );
        if ( col == COL_LABEL2 && row == ROW_4 ) return ( PatStatusName(EVH_ApgStopAbs ) );
        if ( col == COL_LABEL2 && row == ROW_5 ) return ( PatStatusName(EVH_StopCountAct ) );
#else
	// newer vx4 displays
        if ( col == COL_LABEL1 && row == ROW_0 ) return ( PatStatusName( EVH_SegName ) );
        if ( col == COL_LABEL2 && row == ROW_0 ) return ( PatStatusName( EVH_NumSegs ) );
        if ( col == COL_LABEL1 && row == ROW_1 ) return ( PatStatusName( EVH_SegId ) );
        if ( col == COL_LABEL2 && row == ROW_1 ) return ( PatStatusName( EVH_VSegId ) );
        if ( col == COL_LABEL1 && row == ROW_2 ) return ( PatStatusName( EVH_SeqStartAbs ) );
        if ( col == COL_LABEL2 && row == ROW_2 ) return ( PatStatusName( EVH_SeqStopAbs ) );
        if ( col == COL_LABEL1 && row == ROW_3 ) return ( PatStatusName( EVH_CpmStartLabel ) );
        if ( col == COL_LABEL2 && row == ROW_3 ) return ( PatStatusName( EVH_CpmStartAbs ) );
        if ( col == COL_LABEL1 && row == ROW_4 ) return ( PatStatusName( EVH_DpmStartLabel ) );
        if ( col == COL_LABEL2 && row == ROW_4 ) return ( PatStatusName( EVH_DpmStartAbs ) );
        if ( col == COL_LABEL1 && row == ROW_5 ) return ( PatStatusName( EVH_CpmStopLabel ) );
        if ( col == COL_LABEL2 && row == ROW_5 ) return ( PatStatusName( EVH_CpmStopAbs ) );
        if ( col == COL_LABEL1 && row == ROW_6 ) return ( PatStatusName( EVH_DpmStopLabel  ) );
        if ( col == COL_LABEL2 && row == ROW_6 ) return ( PatStatusName( EVH_DpmStopAbs  ) );
        if ( col == COL_LABEL1 && row == ROW_7 ) return ( PatStatusName( EVH_StopCountAct  ) );
        if ( col == COL_LABEL2 && row == ROW_7 ) return ( PatStatusName( EVH_StopCountUser  ) );
#endif

        SharedMemory::lock shmLock;
        hw2 = get_hardware_ptr();
        if ( hw2 )
	  {
            dx = (EVH_Execute *)hw2->GetSetup( EVH_HWT_Execute );
            if ( dx )
	      {
#if !defined (VX6)

		if ( col == COL_VALUE1 && row == ROW_0 ) return ( dx->GetStatusStr(EVH_CpmStartLabel ) );
		if ( col == COL_VALUE1 && row == ROW_1 ) return ( dx->GetStatusStr(EVH_DpmStartLabel ) );
		if ( col == COL_VALUE1 && row == ROW_2 ) return ( dx->GetStatusStr(EVH_CpmStopLabel ) );
		if ( col == COL_VALUE1 && row == ROW_3 ) return ( dx->GetStatusStr(EVH_DpmStopLabel ) );
		if ( col == COL_VALUE1 && row == ROW_4 ) return ( dx->GetStatusStr(EVH_ApgStopLabel ) );
		if ( col == COL_VALUE1 && row == ROW_5 ) return ( dx->GetStatusStr(EVH_StopCountUser ) );
		if ( col == COL_VALUE2 && row == ROW_0 ) return ( dx->GetStatusStr(EVH_CpmStartAbs ) );
		if ( col == COL_VALUE2 && row == ROW_1 ) return ( dx->GetStatusStr(EVH_DpmStartAbs ) );
		if ( col == COL_VALUE2 && row == ROW_2 ) return ( dx->GetStatusStr(EVH_CpmStopAbs ) );
		if ( col == COL_VALUE2 && row == ROW_3 ) return ( dx->GetStatusStr(EVH_DpmStopAbs ) );
		if ( col == COL_VALUE2 && row == ROW_4 ) return ( dx->GetStatusStr(EVH_ApgStopAbs ) );
		if ( col == COL_VALUE2 && row == ROW_5 ) return ( dx->GetStatusStr(EVH_StopCountAct ) );
#else
		// vx4 multiseg
		if ( col == COL_VALUE1 && row == ROW_0 ) return ( dx->GetStatusStr( EVH_SegName ) );
		if ( col == COL_VALUE2 && row == ROW_0 ) return ( dx->GetStatusStr( EVH_NumSegs ) );
		if ( col == COL_VALUE1 && row == ROW_1 ) return ( dx->GetStatusStr( EVH_SegId ) );
		if ( col == COL_VALUE2 && row == ROW_1 ) return ( dx->GetStatusStr( EVH_VSegId ) );
		if ( col == COL_VALUE1 && row == ROW_2 ) return ( dx->GetStatusStr( EVH_SeqStartAbs ) );
		if ( col == COL_VALUE2 && row == ROW_2 ) return ( dx->GetStatusStr( EVH_SeqStopAbs ) );
		if ( col == COL_VALUE1 && row == ROW_3 ) return ( dx->GetStatusStr( EVH_CpmStartLabel ) );
		if ( col == COL_VALUE2 && row == ROW_3 ) return ( dx->GetStatusStr( EVH_CpmStartAbs ) );
		if ( col == COL_VALUE1 && row == ROW_4 ) return ( dx->GetStatusStr( EVH_DpmStartLabel ) );
		if ( col == COL_VALUE2 && row == ROW_4 ) return ( dx->GetStatusStr( EVH_DpmStartAbs ) );
		if ( col == COL_VALUE1 && row == ROW_5 ) return ( dx->GetStatusStr( EVH_CpmStopLabel ) );
		if ( col == COL_VALUE2 && row == ROW_5 ) return ( dx->GetStatusStr( EVH_CpmStopAbs ) );
		if ( col == COL_VALUE1 && row == ROW_6 ) return ( dx->GetStatusStr( EVH_DpmStopLabel ) );
		if ( col == COL_VALUE2 && row == ROW_6 ) return ( dx->GetStatusStr( EVH_DpmStopAbs ) );
		if ( col == COL_VALUE1 && row == ROW_7 ) return ( dx->GetStatusStr( EVH_StopCountAct ) );
		if ( col == COL_VALUE2 && row == ROW_7 ) return ( dx->GetStatusStr( EVH_StopCountUser ) );
#endif
	      }
	  }
      }
    return ( NULL );
}

void hwtp_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    hwtp_frame *frame = (hwtp_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

void hwtp_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    hwtp_frame *frame = (hwtp_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

static int first_status = False;
static int first_setup = False;

void hwtp_frame::x_events ( Widget widget, XtPointer client, XEvent *event )
{
    hwtp_frame *frame = (hwtp_frame *)client;
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
    int row = 0, col = 0;
    char string[1024];
    static Time oldtime;

    switch ( event->type )
    {
      case Expose :
        if ( first_status == False && frame->get_personality() == STATUS_PERSONALITY )
        {
            if ( XtWindow (widget) != 0 )
            {
                Dimension width = 0, height = 0;
                XtVaGetValues ( widget, XmNwidth, &width, XmNheight, &height, NULL );
                TR_DEBUG3 ( HARDWARE_TOOL, BIT_26, 0,"hwtp_frame::x_events(), first_status == False, widget %s = %d,%d",
                            XtName(widget), width, height );
                iCOORD *xix = frame->get_coord();
                if ( xix->swid == 0 )
                {
                    xix->swid = XtWindow (widget);
                    frame->setWindowExtents ( width, height );
                    frame->clearWindow();
                    frame->update();
                }
                EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                          frame->getCreatedRows()-3, // slider size of the scrollbar
                                          1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
                EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                          frame->getCreatedCols() -3, // slider size of the scrollbar
                                          1,  frame->getCreatedCols()-2 );  // page increment size of scrollbar
                frame->draw_list();
                first_status = True;
            }
        }
        else if ( first_setup == False && frame->get_personality() == SETUP_PERSONALITY )
        {
            if ( XtWindow (widget) != 0 )
            {
                iCOORD *xix = frame->get_coord();
                Dimension width = 0, height = 0;
                XtVaGetValues ( widget, XmNwidth, &width, XmNheight, &height, NULL );
                TR_DEBUG3 ( HARDWARE_TOOL, BIT_26, 0,"hwtp_frame::x_events(), first_setup == False, widget %s = %d,%d",
                    XtName(widget), width, height );
                if ( xix->swid == 0 )
                {
                    xix->swid = XtWindow (widget);
                    frame->setWindowExtents ( width, height ) ; // event->xexpose.width, event->xexpose.height  );
                    frame->clearWindow();
                    frame->update();
                }
                EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                          frame->getCreatedRows()-3, // slider size of the scrollbar
                                          1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
                EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                          frame->getCreatedCols() -3, // slider size of the scrollbar
                                          1,  frame->getCreatedCols()-2 );  // page increment size of scrollbar
                frame->draw_list();
                first_setup = True;
            }
        }
        else
            frame->draw_list();
        break;
      case ConfigureNotify :
        TR_DEBUG3( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::x_events () ConfigureNotify event %s = %d,%d",
                 XtName(widget),  event->xconfigure.width, event->xconfigure.height );
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        frame->update();
        EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                  frame->getCreatedRows()-3, // slider size of the scrollbar
                                  1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
        EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                  frame->getCreatedCols()-3, // slider size of the scrollbar
                                  1, frame->getCreatedCols()-2 );  // page increment size of scrollbar
        break;
      case ButtonPress:
        if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
            selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( selectedBgo )
            {
                lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
                if ( lastTh )
                {
                    lastTh->setSelect(0);
                    lastTh->show();
                }
                if ( selectedBgo->getAppCol() == -1 )
                {
                   selectedBgo->show();  // and process the real selected BGO
                }
                selectedBgo->setSelect(1); // try to set this BGO to selected
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    if ( DoubleClickAction(event->xbutton.time, oldtime,
		    	delta_click))  // ** HANDLE DOUBLE CLICK ACTION **
                    {
                    }
                    selectedBgo->show();  // and process the real selected BGO
                    frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                    if ( frame->getCmd() )
                        ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
		    row = selectedBgo->getAppRow();
		    col = selectedBgo->getAppCol();
		    if ( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) != NULL  ) {
		       sprintf( string, frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
		    }
		    else {
		       string[0] = '\0';
		    }
                    if ( frame->getCmd() )
                    {
                        set_motif_text( frame->getCmd(), string );
                        XmTextSetSelection ( frame->getCmd(), 0,
                           XmTextGetLastPosition(frame->getCmd()),
                           event->xbutton.time );  // will THIS work ??? 5-14-96 VG
                    }
                }
            }
        }
        if ( event->xbutton.button == 2 )
        {
            int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            if ( is_wacked == False )
                frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
        if ( event->xbutton.button == 3 )
        {
            TR_DEBUG0( HARDWARE_TOOL,BIT_27,0,"hwtp_frame::x_events() ButtonPress 3  event ");
            if ( frame->get_personality() == SETUP_PERSONALITY )
            {
                evm_multimenu *menu = frame->get_menu();
                int /*column = -2,*/ row_inner = -2, cell_type = 2001;
                if ( menu )
		  if ( selectedBgo )
		    {
		      if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
			{
			  //column = selectedBgo->getAppCol();
			  row_inner = selectedBgo->getAppRow();
			  if ( col == COL_VALUE1 && row_inner == ROW_4 ) menu->popup_menu ( MENU_SHARE_CONTROL, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE2 && row_inner == ROW_4 ) menu->popup_menu ( MENU_SHARE_OUTPUT, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE2 && row_inner == ROW_2 ) menu->popup_menu ( MENU_SHARE_BOOL, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE1 && row_inner == ROW_0 ) menu->popup_menu ( MENU_SHARE_INT, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE1 && row_inner == ROW_3 ) menu->popup_menu ( MENU_SHARE_INT, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE2 && row_inner == ROW_1 ) menu->popup_menu ( MENU_SHARE_INT, (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE2 && row_inner == ROW_3 ) menu->popup_menu ( MENU_SHARE_EXECUTE , (XButtonPressedEvent*)event );
			  else if ( col == COL_VALUE1 || col == COL_VALUE2 ) menu->popup_menu ( MENU_SHARE_EXPR, (XButtonPressedEvent*)event );
			  else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
			}
		      else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                    }
		  else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
            }
        }
        oldtime = event->xbutton.time;
        break;
      case LeaveNotify :
      {
          frame->DragCancel();
          frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
      break;
      case ButtonRelease:
        if ( event->xbutton.button == 2 )
        {
            frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
            frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
        break;
      case MotionNotify:
        if (  event->xmotion.state & Button2Mask )
        {
            frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
        break;
      default :
        TR_DEBUG2 ( HARDWARE_TOOL, BIT_26, 0,
                    "hwtp_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

void hwtp_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{
    char string[1024];

    hwtp_frame *frame = (hwtp_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_text ( row, col, str );
    TR_DEBUG3 ( HARDWARE_TOOL, BIT_26, 0,"hwtp_frame::command_exec ( %d, %d, %s )", row, col, str );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
	if ( frame->get_text( row, col, (int)ev_ShowExpr ) != NULL ) {
	   sprintf( string, frame->get_text( row, col, (int)ev_ShowExpr ) );
	}
	else {
	   string[0] = '\0';
	}
        set_motif_text( frame->getCmd(), string );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}

void hwtp_frame::menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    //bgo_frame *selectedBgo = NULL;
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_1 (%d)", number );
    //selectedBgo = frame->getSelectedBgo();
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    switch ( number )
    {
      case 2 :  /* Find ... */
         instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
         spawn_label_builder ( FRAME_SETUP, instr ); // in callbacks.cxx  5-13-96 VG
        break;
      case 3 :  /* Expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 4 : /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void hwtp_frame::menu_2 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col =0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    //bgo_frame *selectedBgo = NULL;
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_2 (%d) ", number );
    //selectedBgo = frame->getSelectedBgo();
    row = frame->getSelectRow();
    col = frame->getSelectCol();
    switch ( number )
    {
      case 2: //true
        frame->set_text ( row, col, "TRUE", 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 3: //false
        frame->set_text ( row, col, "FALSE", 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 4:  /* expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 5:  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6:  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7:  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void hwtp_frame::menu_3( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    //bgo_frame *selectedBgo = NULL;
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_3 (%d)", number );
    //selectedBgo = frame->getSelectedBgo();
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    switch ( number )
    {
      case 2 : /* Expr... */
        expr_expression ( frame->get_cell_expr ( row, col ) );
        break;
      case 3 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 4 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 5 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void hwtp_frame::menu_4( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    //bgo_frame *selectedBgo = NULL;
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_4 (%d) ", number );
    //selectedBgo = frame->getSelectedBgo();
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    EVH_Execute *dx = NULL;
    EVO_Hardware *hw2 = frame->get_hardware_ptr();
    if ( hw2 )
    {
         dx = (EVH_Execute*) hw2->GetSetup( EVH_HWT_Execute );
         if ( dx )
         {
              if ( col == COL_VALUE1 && row == ROW_4 )
              {
                    if ( number == 2 ) dx->SetDLControl ( EVH_NoLogging );
                    else if ( number == 3 ) dx->SetDLControl ( EVH_MultiPass );
                    else if ( number == 4 ) dx->SetDLControl ( EVH_SinglePass );
              }
         }
    }

    frame->update();
    frame->draw_list();
}

void hwtp_frame::menu_5( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_5(%d) ", number );
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    SharedMemory::lock shmLock;
    EVO_Hardware *hw2 = frame->get_hardware_ptr();
    if ( hw2 )
    {
        EVH_Execute *dx = ( EVH_Execute*) hw2->GetSetup( EVH_HWT_Execute );
        if ( dx )
        {
            if ( col == COL_VALUE2 && row == ROW_4 )
            {
                if ( number == 2  ) dx->SetDLOutput ( EVH_OutputToExec  );
                else if ( number == 3 ) dx->SetDLOutput ( EVH_OutputToPatTool );
            }
         }
    }
    frame->update();
    frame->draw_list();
}

void hwtp_frame::menu_6( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    hwtp_frame *frame = (hwtp_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( HARDWARE_TOOL,BIT_26,0,"hwtp_frame::menu_6(%d) ", number );
    row = frame->getSelectRow();
    col = frame->getSelectCol();

    SharedMemory::lock shmLock;
    EVO_Hardware *hw2 = frame->get_hardware_ptr();
    if ( hw2 )
    {
        EVH_Execute *dx = ( EVH_Execute*) hw2->GetSetup( EVH_HWT_Execute );
        if ( dx )
        {
            if ( col == COL_VALUE2 && row == ROW_3 )
            {
                if ( number == 2) dx->SetExecuteControl ( EVH_Normal );
                else if ( number == 3 ) dx->SetExecuteControl ( EVH_X2Both );
                else if ( number == 4 ) dx->SetExecuteControl ( EVH_X2APass );
                else if ( number == 5 ) dx->SetExecuteControl ( EVH_X2BPass );
            }
        }
    }
    frame->update();
    frame->draw_list();
}

bgo_frame* hwtp_frame::userCreateBgo()
{
    hwBgo* return_bgo = new hwBgo ( local_coord, local_gcm );  // default bgo_frame
     // constructor, when a new type bgo_frame is used, put it's constructor here.
    return_bgo->setIdentity ( BGO_SAFE, False);       // make bgo undisplayable
    return_bgo->setIdentity ( BGO_SELECT_DISABLE, 0); // not disabled
    return_bgo->setIdentity ( BGO_SELECT, 0);  // unselected
    return_bgo->setIdentity ( AXIS_BGO_MODE , 0);
    return_bgo->setIdentity ( AXIS_BGO_SPECIAL,  0);
    return_bgo->setIdentity ( AXIS_BGO_TRIANGLE, 0);
    return_bgo->setColors ( 4, 0 );
    return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

// LTXun26056 multisegment display  3-13-03 VG
void hwtp_frame::set_view_toc ( Widget widget )  // tell the sheet about the widget
{
  segTocList = widget;
}
void hwtp_frame::set_view_seg ( int value )  // set the seg number currently viewed
{
  //  fprintf ( stderr,"set_view_seg(%d) \n", value );
  which_segment = value;
#if defined (VX6)

  // only get in here on a vx4 LTXun26056
  SharedMemory::lock shmLock;
  EVO_Hardware *hw2 = get_hardware_ptr();
  if ( hw2 )
    {
      EVH_Execute *dx = (EVH_Execute *)hw2->GetSetup( EVH_HWT_Execute );
      if ( dx )
	dx->SetSegmentDisplay (get_view_seg());
    }
#endif
}

void hwtp_frame::set_seg_mode ( int value )  // setup ui depending if its a single seg or multiseg.
{
  is_multiple_segs = value;
}

void hwtp_frame::guess_ui_change() // examine the object, tool, determine if change is necessary.
{
  if ( get_personality() != STATUS_PERSONALITY ) return;

#if defined (VX6)

  // only get in here on a vx4 LTXun26056
  SharedMemory::lock shmLock;
  EVO_Hardware *hw2 = get_hardware_ptr();// check object
  if ( hw2 )
    {
      EVH_Execute *dx = (EVH_Execute *)hw2->GetSetup( EVH_HWT_Execute );
      if ( dx )
	{
	  const char *num_segs_char = dx->GetStatusStr( EVH_NumSegs );
	  if (num_segs_char == NULL)
	    set_max_seg ( 1 );  // force single segment if can't read segments
	  else
	    set_max_seg ( atoi( num_segs_char ) ); // this is a HACK FYI
	  if ( get_max_seg() > 1 ) // multiple seg mode
	    {
	      if ( get_seg_mode() == HW_SINGLE_SEGMENT )
		{
		  // create list of segments...
		  char sname[1024];
		  char_list_xt *Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
		  int nn=0;
		  for ( nn = 0; nn<get_max_seg(); nn++)
		    {
		      dx->SetSegmentDisplay (nn); // tell the object we want new strings...
		      sprintf (sname, "Segment %2s,  VSegId %2s,  %s",
			        dx->GetStatusStr( EVH_SegId ),
			        dx->GetStatusStr( EVH_VSegId ),
			        dx->GetStatusStr( EVH_SegName ) );
		      Items->set_entry ( nn, (char*)sname );
		    }
		  XmStringTable table = Items->create_string_table();
		  XmListAddItems ( segTocList, table, Items->list_length(), 1 );
		  delete Items; // destroy transport data structures

		  // we need to form the list of segments to put in the list
		  if ( XtIsManaged ( segTocList ) ) // already up, ignore
		    {
		    }
		  else // not there, bring it up
		    {
		    }

		  // we need to init the start view segment
		  set_view_seg (0);
		  XmListSelectPos ( segTocList, 1, False );
		  set_seg_mode ( HW_MULTIPLE_SEGMENT ); // flag it
		}
	    }
	  else // single seg mode
	    {
	      XmListDeleteAllItems (segTocList);
	      set_view_seg (0);
	      set_seg_mode ( HW_SINGLE_SEGMENT ); // flag it
	    }
	} // else no dx! eeek
    }
  else // no object - clear it
    {
      XmListDeleteAllItems ( segTocList  );
      set_seg_mode ( HW_SINGLE_SEGMENT ); // flag it
      set_max_seg (0);
      set_view_seg (0);
    }
#endif
}
