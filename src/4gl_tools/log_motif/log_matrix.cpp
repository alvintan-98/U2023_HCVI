////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _log_matrix_hxx_
#include <log_matrix.hxx>
#include "include/Device.hxx"
#endif

extern Widget logarea;

void show_dialog ( Widget dialog )
{
    XtUnmanageChild ( dialog ); // bquinn fix
    XtManageChild ( dialog );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//
//  #      #####    ####    ####
//  #      #    #  #    #  #    #
//  #      #####   #       #    #
//  #      #    #  #  ###  #    #
//  #      #    #  #    #  #    #
//  #####  #####    ####    ####
//
///////////////////////////////////////////////////////////////////////////////////////////////////

lbgo::lbgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  ),
	toggle_behave( '\0' ),
         toggle_set( '\0' )
{
         setType ( BGO_FRAME_TYPE + LOGBGO_ID );
         setFont ( GCM_FONT_1 );
}


void lbgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
   setColors ( GCM_WHITE, GCM_BLACK );
   setColors ( GCM_CELL_FG, -1 );
   toggle_set = 1;  // default to on ! 2-23-94 VG
   toggle_behave = 0;  // LTXtr12572 LogTool comes up with graph icons all over the tool. 8-25-97 VG
}


void lbgo::set_toggle_behavior() // 2-23-94 VG
{
   toggle_behave = 1;
}

void lbgo::set_toggle_toggle()
{
  if ( toggle_set == 0 ) toggle_set = 1;
    else toggle_set = 0;
}

void lbgo::set_toggle_state ( char value )
{
   toggle_set = value;
}

int lbgo::get_toggle_state()
{
  return ( toggle_set );
}

void lbgo::display ( int x_entry, int y_entry )  // display actual object
{
  int toggle_offset;  // how big the toggle is

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );
  if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_SELECT ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_BG] > 0  ) // is it colored ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else // just clear the cell to parent widget background color.
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

  if ( toggle_behave == 1 )
  {
     toggle_offset = 30;
     if ( toggle_set == 1 )
     {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_WHITE ) );
        XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x+4, Rect[0].y+4,
         24, Rect[0].height-8 );
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_BLACK ) );
        XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
            Rect[0].x+4, Rect[0].y+Rect[0].height-8,   Rect[0].x+11,  Rect[0].y+((Rect[0].height-4)/3) );
        XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         Rect[0].x+11, Rect[0].y+((Rect[0].height-4)/3),   Rect[0].x+17, Rect[0].y+((Rect[0].height-4)/2)  );
        XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
         Rect[0].x+17, Rect[0].y+((Rect[0].height-4)/2), Rect[0].x+24, Rect[0].y+4 );
        XDrawRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x+4, Rect[0].y+4,
         24, Rect[0].height-8 );
     }
     else
     {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_READONLY ) );
        XFillRectangle ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect[0].x+4, Rect[0].y+4,
         24, Rect[0].height-8 );
     }
  }
  else
   toggle_offset = 4;

  if ( BGOName ) // is there anything in its label string ?
  {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
     Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
      XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
          x_entry+toggle_offset, y_entry + Gcmo->get_font_height ( identity[BGO_FONT] ) + 3,
            BGOName, strlen(BGOName) );
  }
  if ( buffer[0] != '\0' ) // is there anything in its label string ?
  {
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
     Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
     XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
        x_entry+toggle_offset, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
        buffer, strlen(buffer) );
   }
  else
  {
     if ( local_pixmap != None )
       XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
         0, 0, identity[BGO_ICON_WIDTH], identity[BGO_ICON_HEIGHT], x_entry+3, y_entry+3 );  // do icon
  }

  XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( GCM_CELL_BORDER ) );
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


/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// #        ####    ####           ######  #####     ##    #    #  ######
// #       #    #  #    #          #       #    #   #  #   ##  ##  #
// #       #    #  #               #####   #    #  #    #  # ## #  #####
// #       #    #  #  ###          #       #####   ######  #    #  #
// #       #    #  #    #          #       #   #   #    #  #    #  #
// ######   ####    ####  #######  #       #    #  #    #  #    #  ######
//
/////////////////////////////////////////////////////////////////////////////////////////////////////

log_frame::log_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea ( da ),
     holder( NULL ),
     log_control( NULL ),
     plot_x( NULL ),
     plot_y( NULL ),
     x_len( 0 ),
     y_len( 0 ),
     plot_dir( True ),
     local_site( 1)
{
   Dimension width = 0, height = 0;   // window extents

   if( user_heights ) delete[] user_heights;
   user_heights = NULL;
   heights_length = 0;  // reset sizing
   default_height = USER_HEIGHT;
   if ( da )
   {
       XtVaGetValues ( da, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
       local_coord = new iCOORD;
       local_coord->swid = XtWindow(da);
       local_coord->setScaling ( 1.0, 1.0 );     // scaling
       local_coord->setLimits ( 0, 0, width+200, height+200 );  // viewport origin
       local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
       local_coord->setViewportExtents ( width, height );  // viewport origin
       window_width = width;
       window_height = height;
   }
   setBgoPointers ( local_coord, lgcm, None );

   XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_sh_vert, (XtPointer)this );
   XtAddCallback ( vsb, XmNdragCallback, (XtCallbackProc)scroll_sh_vert, (XtPointer)this );
   XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_sh_horz, (XtPointer)this );
   XtAddCallback ( hsb, XmNdragCallback, (XtCallbackProc)scroll_sh_horz, (XtPointer)this );
   XtAddEventHandler ( da, // catch events OD style
        ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
          | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
          | EnterWindowMask | LeaveWindowMask | KeyPressMask,
        False, // handle non-maskable events
        (XtEventHandler)log_events,
          (XtPointer)this );

   setHeight ( -1, 36 );
   setWidth ( -1, 40 );
   TR_DEBUG0(LOG_TOOL,BIT_0,0," log_frame constructor calling set_log(NULL)");
   set_log ( NULL );
   setExprDisplay (0); // init this!

}


log_frame::~log_frame() // destructor, clean up everything
{

  if ( holder )
    {
      SharedMemory::lock shmLock;
      if ( holder->AmIRegistered() )
      holder->UnRegister (); // unregister object or youll get bad windows
    }
  if( local_coord ) delete local_coord;
  local_coord = NULL;
  if(log_control != NULL) delete log_control;
  log_control = NULL;
  if( plot_x ) delete[] plot_x;
  plot_x = NULL;
  if( plot_y ) delete[] plot_y;
  plot_y = NULL;
  commandLine = NULL;
  vScroll = NULL;
  hScroll = NULL;
  dArea = NULL;
  holder = NULL;
}

void log_frame::clearWindow()
{
  if (dArea )
   XClearWindow ( XtDisplay(dArea ), XtWindow(dArea ) );
}

void log_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"log_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void log_frame::simpleConnect()
{
  SharedMemory::lock shmLock;  // get semaphore
  int arow = -1 , acol = -1, count = 0;
  char buf [32];

  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	{
	  if ( bgo_cache[count]->getSafe() == True )
	    {
	      arow = bgo_cache[count]->getAppRow();
	      acol = bgo_cache[count]->getAppCol();
	      lbgo *xtemp = (lbgo *)bgo_cache[count];
	      xtemp->setIdentity(BGO_BG,-1);	// reset it, this is used but never set ??? BB
	      if ( arow == -1 && acol >= 1 )
		{
		  xtemp->set_toggle_behavior(); // 2-23-94 VG
		  xtemp->set_toggle_state( holder->GetColumnEnable(acol));
		  TR_DEBUG2( LOG_TOOL, BIT_3, 0,
			     "logTool col %d is %s",acol,holder->GetColumnEnable(acol)?"Set":"Clear" );
		}
	      if ( arow == -1 && acol == -1 )
		{
		  xtemp->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER );
		  xtemp->setIdentity( BGO_FG, GCM_CELL_FG );

		  xtemp->labelString( "Row" );
		}
	      else if ( arow >= 0 && acol == -1 )
		{
		  xtemp->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER );
		  xtemp->setIdentity( BGO_FG, GCM_CELL_FG );
		  sprintf ( buf, "%d", arow );
		  xtemp->labelString( buf );
		}
	      else if ( acol >= 0 )
		{
		  xtemp->setIdentity( BGO_FG, GCM_CELL_FG );
		  xtemp->labelString ( get_string( arow, acol, 0, get_site_number() ) );
		  if ( arow == -1 ) // add second title
		    xtemp->setName ( get_string( arow, acol, 1, get_site_number() ) );
		}
	    }
	}
    }
}

bgo_frame* log_frame::userCreateBgo()
{
   lbgo* return_bgo = new lbgo ( local_coord, local_gcm );  // default bgo_frame
          // constructor, when a new type bgo_frame is used, put it's constructor here.
   return_bgo->setFont(1);
   return_bgo->setColors( 0, 1 );
   //return_bgo->setIdentity ( SELECT_COLOR, 13 ); // select color
   //return_bgo->setIdentity ( RO_COLOR, 12 ); // ro color
   return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

double log_frame::get_data( int row, int col, int *status )  // for graphs 3-1-94 VG
{
  SharedMemory::lock shmLock;
  double ddata = 0.0;
  *status = FALSE;
  if ( holder == NULL ) return ( 0.0 );
  if ( row == ROW_TITLE1 ) return ( 0.0 ); // = -1
  else // data area, offset row + 1 because of title2
    {
      int real_row = row - ROW_DSTART;
      EV_LogComposite *trash = NULL; // come pick it up...
      if ( col > holder->GetMaxColumnIndex() ) return ( 0.0 );
      if ( real_row > holder->GetMaxRowIndex(col) ) return ( 0.0 );
      evs_basic_type column_type = holder->GetBasicType( col );
      if ( column_type == EVS_TYPE_PIN )
	{
	  return ( (double)row );
	}
      else if ( column_type == EVS_TYPE_RESULT )
	{
	  int value = holder->GetIntValue (col, real_row, get_site_number() );
	  if(value == TR_NO_INT)
	    {
	      *status = TRUE;
	      return((double)0.0);
	    }
	  else
	    return ( (double)value );
	}
      else if ( column_type == EVS_TYPE_EXPR )
	{
	  ddata = (double)holder->GetFloatValue( col, real_row, get_site_number() );
	  if(ddata==TR_NO_FLOAT)
	    {
	      *status = TRUE;
	      return( (double)0.0 );
	    }
	  else
	    return ( ddata );
	}
      else if ( column_type != EVS_TYPE_COMPOSITE )
	{
	  const char *vstring = holder->GetValue ( col, real_row, get_site_number() );
	  if ( vstring ) return ( atof ( vstring ) );
          else return (  0.0  );
	}
      else // if ( column_type == EVS_TYPE_COMPOSITE )
	{
	  ddata = (double)holder->GetFloatValue ( col, real_row, get_site_number() );
	  if(ddata==TR_NO_FLOAT) {
	    *status = TRUE;
	    return ( (double)0.0 );
	  }else
	    return (ddata );
	  //         trash = holder->GetLogComposite ( col, real_row );
	  //         if ( trash )
	  //         {
	  //	     return ( trash->GetCompositeExprMeasValue() );
	  //         }
	}
    }
}

const char *log_frame::get_string( int row, int col, int sub, int nsite  )
{
   SharedMemory::lock shmLock;
   static char buff[80];
   if ( row == ROW_TITLE1 ) // = -1
     {
       if ( col < 0 ) return ( NULL );
       if ( holder )
	 {
	   if ( sub == 0 ) return ( holder->ColumnTitle(col) );
	   if ( sub == 1 ) return ( holder->ColumnTitle2(col) );
	 }
     }
   //   else if ( row == ROW_TITLE2 ) // = 0
   //   {
   //      if ( col < 0 ) return ( NULL );
   //      if ( holder )
   //       return ( holder->ColumnTitle2(col) );
   //   }
   else // data area, offset row + 1 because of title2
     {
       int real_row = row - ROW_DSTART;
       EV_LogComposite *trash = NULL; // come pick it up...
       if ( col > holder->GetMaxColumnIndex() ) return ( NULL );
       if ( real_row > holder->GetMaxRowIndex(col) ) return ( NULL );
       evs_basic_type column_type = holder->GetBasicType( col );
       if ( column_type == EVS_TYPE_PIN )
	 {
	   Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
	   if (lb )
	     {
	       int log_pin = holder->GetIntValue( col, real_row, nsite );
	       if ( log_pin >= 0 )
		 {
		   PackagePin *pp = lb->GetPin(log_pin);
		   if (pp) return ( pp->GetPinName() );
		 }
	     }
	 }
       else if ( column_type == EVS_TYPE_RESULT )
	 {
	   int value = holder->GetIntValue (col, real_row, nsite );
	   switch (value)
	     {
	     case EVS_LOG_RESULT_FAIL : return ("FAIL");
	     case EVS_LOG_RESULT_PASS : return ("PASS");
	     }
	 }
       else if ( column_type == EVS_TYPE_EXPR )
	 {
	   return ( holder->GetValue ( col, real_row, nsite ) );
	 }
       else if ( column_type != EVS_TYPE_COMPOSITE )
	 {
	   return ( holder->GetValue ( col, real_row, nsite  ) );
	 }
       else // if ( column_type == EVS_TYPE_COMPOSITE )
	 {
	   trash = holder->GetLogComposite ( col, real_row, nsite  );
	   if ( trash )
	     {
	       // from log_actions.cxx
	       int result = trash->GetCompositeResult();		// get the result
	       const char *value = holder->GetValue(col,real_row, nsite );	// get the value
	       switch (result)
		 {
		 case EVS_LOG_RESULT_FAIL:
		   sprintf (buff,"*F* %s", EV_NS(value));
		   return ( buff );
		 case EVS_LOG_RESULT_PASS:
		 default:
		   sprintf (buff,"    %s", EV_NS(value));
		   return ( buff );
		 }
	       //	    return ( trash->GetCompositeMeasValue() );
	     }
	 }
     }
   return(NULL);
}


void log_frame::update_scrollbars()
{
   int slider = getCreatedCols()-3;
   EVM_configure_scrollbar ( getHsb(), getLocalCols(),
      ( slider < 1 ) ? 1 : slider, // slider size of the scrollbar
         1,  // step size ( arrow clicked size )
            ( slider < 1 ) ? 1 : slider+1 ); // page increment size of scrollbar
   slider = getCreatedRows()-3;
   EVM_configure_scrollbar ( getVsb(), getLocalRows(),
       ( slider < 1 ) ? 1 : slider,     // slider size of the scrollbar
         1,                               // step size ( arrow clicked size )
          ( slider < 1 ) ? 1 : slider+1 ); // page increment size of scrollbar
}

void log_frame::set_log ( EVO_Log *log_holder )
{
  SharedMemory::lock shmLock;

  if ( holder )
    {
      if ( holder != log_holder )
	if (holder->AmIRegistered() )
	  holder->UnRegister (); // unregister object
    }

  holder = log_holder;
  if ( holder )
    {
      holder->Register(); // register object to get site change updates

      TR_DEBUG1( LOG_TOOL, BIT_0, 0, "IN set_log, '%s'",log_holder->GetName() );
      TR_DEBUG0( LOG_TOOL, BIT_1, 0, "   set_log getting dimensions of log object" );
      setAppRows( holder->GetMaxRowIndex(0) + 1 );  // should really scan columns for the max row index....
      setLocalRows( holder->GetMaxRowIndex(0) + 1 );
      setAppCols( holder->GetMaxColumnIndex()+1 );
      setLocalCols( holder->GetMaxColumnIndex()+1 );
    }
  else
    {
      TR_DEBUG0( LOG_TOOL, BIT_0, 0, "IN set_log, argument is NULL." );
      TR_DEBUG0( LOG_TOOL, BIT_1, 0, "   set_log log object is null!" );
      setAppRows( NO_OBJECT_ROWS );
      setLocalRows( NO_OBJECT_ROWS );
      setAppCols( NO_OBJECT_ROWS );
      setLocalCols(  NO_OBJECT_ROWS );
    }

   setScrollRow(0);
   setScrollCol(0);

   setAppSelect ( SELECT_NOWHERE, SELECT_NOWHERE );

   update();

   EVM_position_scrollbar ( getHsb(), 0, False );
   EVM_position_scrollbar ( getVsb(), 0, False );

   update_scrollbars();

   draw_list();
	TR_DEBUG0( LOG_TOOL, BIT_0, 0, "OUT set_log" );
}

void log_frame::reset_log()
{
   SharedMemory::lock shmLock;
   if ( holder )
   {
      setAppRows( holder->GetMaxRowIndex(0) + 1 );
      setLocalRows( holder->GetMaxRowIndex(0) + 1 );
      setAppCols( holder->GetMaxColumnIndex() +1 );
      setLocalCols( holder->GetMaxColumnIndex() +1 );
   }
   else
   {
      setAppRows( NO_OBJECT_ROWS );
      setLocalRows( NO_OBJECT_ROWS );
      setAppCols( NO_OBJECT_ROWS );
      setLocalCols(  NO_OBJECT_ROWS );
   }
   update();
   update_scrollbars();
   draw_list();
}


void log_frame::scroll_sh_horz(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
   log_frame *frame = (log_frame *)lframe;
   switch ( acs->reason )
   {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
           frame->setScrollCol( acs->value );
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}

void log_frame::scroll_sh_vert(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
   log_frame *frame = (log_frame *)lframe;
   switch ( acs->reason )
   {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
        frame->setScrollRow( acs->value );
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}

Gcm *log_frame::get_gcm()
{
  return local_gcm;
}

void log_frame::log_events ( Widget dav, XtPointer lframe, XEvent *event )  // bgo-like event handler
{
  log_frame *frame = (log_frame *)lframe;
  lbgo *selectedBgo = NULL;
  bgo_frame *lastTh = NULL;
  //static Time oldtime; // 11-3-93 VG
   SharedMemory::lock shmLock;

  switch ( event->type )
  {
     case Expose :
         do  // to compress the expose events in the queue ??
         {
            ;
         }
         while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
         frame->draw_list();
        break;
     case ConfigureNotify :
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        frame->reset_log();
        break;
     case ButtonPress:
          if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
          {
             selectedBgo = (lbgo*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
             if ( selectedBgo )
			   {
				   EVO_Log *lholder;
                lastTh = frame->getSelectedBgo();
                if (lastTh )
                {
                  lastTh->setSelect(0);
                  lastTh->show();
                }
				   lholder = frame->get_log();
                selectedBgo->setSelect(1);   // try to set this BGO to selected
                selectedBgo->set_toggle_toggle();  // 2-23-94 VG
				if( lholder && selectedBgo->getAppRow()==(-1)){
					int sbgo = selectedBgo->getAppCol();
					if( selectedBgo->get_toggle_state()) // lholder->GetColumnEnable( sbgo ) )
					  lholder->SetColumnEnable( sbgo, 1 );
					else
					  lholder->SetColumnEnable( sbgo, 0 );
					TR_DEBUG2 ( LOG_TOOL, BIT_3, 0, "Connect col %d is %s",sbgo,
								lholder->GetColumnEnable(sbgo)?"Enabled":"Disabled");
				}

                selectedBgo->show(); // and process the real selected BGO
                frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());
              }
              //oldtime = event->xbutton.time;
          }
          if ( event->xbutton.button == 2 )
          {
                 Gcm *gcm = frame->get_gcm();
                 XRectangle Rc[1];
                 Rc[0].x = Rc[0].y = 0;
                 Rc[0].width = Rc[0].height = 32000;
                 XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
                 frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
           }
          break;
     case LeaveNotify :
            frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
         break;
     case ButtonRelease:
         if ( event->xbutton.button == 2 )
         {
            frame->stopDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
         }
         break;
     case MotionNotify:
       if ( event->xmotion.state & Button2Mask )
            frame->motionDragArea( event->xmotion.x, event->xmotion.y );
         break;
     default :
        break;
   }
}

//   ####   #####     ##    #####   #    #           ####   #    #  ######  ######
//  #    #  #    #   #  #   #    #  #    #          #       #    #  #       #
//  #       #    #  #    #  #    #  ######           ####   ######  #####   #####
//  #  ###  #####   ######  #####   #    #               #  #    #  #       #
//  #    #  #   #   #    #  #       #    #          #    #  #    #  #       #
//   ####   #    #  #    #  #       #    # #######   ####   #    #  ######  ######
#define OFFSET 4

static int on_dash_value = 0x4;
static int off_dash_value = 0x4;
static char dash75[2] = { 1,1 };
static char dash50[2] = { 1,2 };
static char dash25[2] = { 1,3 };
static char dash00[2] = { 1,4 };

#include <math.h>
#include <float.h>

#define powi(a,i) (float)pow(a,(double)((int)i))
#define NUMBER_MINOR	8
#define MAX_MAJOR	8
static float pretty_nums[8] =
{
  0.1,
  0.2,
  0.25,
  0.5,
  1.0,
  2.0,
  2.5,
  5.0
};

double bigger ( double value )
{
  double range = 0.0, rnorm = 0.0, delta = 0.0, calcmax = 0.0;
  int nexp = 0, majornum = 0, minornum = 0, majordecimals = 0, ii = 0;

  range = value; // new ranger, always starts at 0
  if (range==0.0) nexp=0;
  else nexp = (int) floor(log10(range));
  rnorm = range / powi(10.0, nexp);
  for (ii = 0; ii < NUMBER_MINOR; ii++)
    {
      delta = pretty_nums[ii];
      majornum = (int) ((rnorm + 0.9999 * delta) / delta);
      if (majornum <= MAX_MAJOR)
	break;
    }
  delta *= powi(10.0, nexp);

  if (value > 0.0)
    calcmax = ((float) ((int) (( value + .9999 * delta) / delta))) * delta;
  else
    calcmax = value;

  return calcmax;
}


graph_sheet::graph_sheet() :
  SpreadsheetInterface(),
  titles(NULL),
  labels(NULL),
  bucket_counts(NULL),
  max_count (0.0),
  max_bucket(0),
  num_buckets(0)
{
  titles = new char_list ( 5, 1024 );
  labels = new char_list (20, 1024 );
  init_sheet();
}

graph_sheet::~graph_sheet()
{
  if (titles) delete titles;
  if (labels ) delete labels;
  if (bucket_counts) delete [] bucket_counts;
}

void graph_sheet::init_sheet()
{
  Dimension width = 480;

  if ( logarea )
    XtVaGetValues ( logarea, XmNwidth, &width, NULL );

  int numcols = 2;
  int minWidths[] = { 120, width-120-44 };
  SetRowHeading( SH_NUMBERED );
  SetDimensions( 20, numcols );
  SetColMinWidths(minWidths, True, 0, numcols, True, True);
  DisableResizeDragging ( True, False );
  resync_size();
}

void graph_sheet::set_num_buckets( int num )
{
  if (bucket_counts) delete [] bucket_counts;
  bucket_counts = NULL;
  max_count = 1.0;
  max_bucket = 0;
  num_buckets = num;
  if ( num > 0 )
    {
      bucket_counts = new int[num_buckets];
      int nn=0;
      for ( nn=0; nn<num; nn++)
	{
	  bucket_counts[nn]=0;
	  labels->set_entry(nn,"");
	}
    }
}


void graph_sheet::resync_size()
{
  int obj_rows = num_buckets+(HDATA_OFFSET-1);

  int ss_rows = NRows(); // get the number of rows in the spreadsheet

  int total_rows = obj_rows;

  if (total_rows > ss_rows)
    {
      InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
    }
  else if (ss_rows > total_rows)
    {
      DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
    }
}

Boolean graph_sheet::StoreCellText(int row, int col, const char* str, char, SHUndoEvent* )
{
  if ( row == 0 && col == 1 )
    {
      if (titles)
	titles->set_entry(row, str);
    }
  else if ( row == 1 && col == 1 )
    {
      if (titles)
	titles->set_entry(row, str);
    }
  else if ( row == 2 && col == 1 )
    {
      if (titles)
         titles->set_entry(row, str);
    }
  else
    {
      if ( row > (HDATA_OFFSET-1) && row < num_buckets+HDATA_OFFSET )
	{
	  if ( col == 0 && labels )
	    labels->set_entry(row-HDATA_OFFSET, str);
	  if ( col == 1 && bucket_counts )
	    {
	      bucket_counts [row-HDATA_OFFSET] = atoi(str);
	      if ( bucket_counts [row-HDATA_OFFSET] > max_bucket ) // change maxes
		{
		  max_bucket = bucket_counts [row-HDATA_OFFSET];
		  max_count = bigger ( (double)max_bucket );
		}
	    }
	}
    }
  return True;
}

char *graph_sheet::FetchCellText (int row, int col, Boolean , Boolean )
{
  static char buffer[1024];

  if ( row == 0 && col == 1 )
    {
      if ( titles )
	return SHStrDup(titles->get_entry(0) );
    }
  else if ( row == 1 && col == 1 )
    {
      if ( titles )
	return SHStrDup(titles->get_entry(1) );
    }
  else if ( row == 2 && col == 1 )
    {
      if ( titles )
	return SHStrDup(titles->get_entry(2) );
    }
  else if ( row == 3 && col == 0 )
    {
	return SHStrDup( "Values/Counts" );
    }
  else
    {
      if (row > (HDATA_OFFSET-1) && row < num_buckets+HDATA_OFFSET )
	{
	  if ( col == 0 && labels )  // range value
	    {
 	      return SHStrDup( labels->get_entry(row-HDATA_OFFSET)  );
	    }
	  if ( col == 1 && bucket_counts ) // count
	    {
	      sprintf ( buffer, "%d", bucket_counts [row-HDATA_OFFSET] );
	      return SHStrDup( buffer );
	    }
	}
    }
  return SHStrDup( "" );
}

void graph_sheet::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row >= (HDATA_OFFSET-1) && col == 1 )
    {
      style->baseStyle = SH_STY_GRAPHIC;
    }
}

void graph_sheet::DrawCell(int row, int col )
{
  SHStyleData style;
  Widget wid = GetWidget();
  Display *display = XtDisplay(wid);
  Window window = XtWindow(wid);
  GC gc = GetGC(row, col);
  int left= 0, top=0, right=0, bottom=0, ox=0, oy = 0;

  GetCellStyleData(row, col, &style);
  GetCellLocation(row, col, left, top, right, bottom);

  if ( style.baseStyle = SH_STY_GRAPHIC )
    {
      //XClearArea ( display, window, left, top, (right-left), (bottom-top), False );
      XSetForeground( display, gc, style.background);
      XFillRectangle( display, window, gc, left, top, (right-left), (bottom-top));

      // do bargraph  -- countmax is determined elsewhere
      char *fct = FetchCellText ( row, col, False, False); // get copy of text value
      if (fct) // check mr.pointer
	{
	  int slen = fct ? strlen(fct): 0;
	  int cellvalue = atoi ( fct );  // convert it to integer

	  double step = (double)(right-left) / max_count; // a step size of the max

	  double graphit = (double)cellvalue * step; // this cells pixel value

	  int plus00 = 0;
	  int plus25 = int (max_count * 0.25 * step);
	  int plus50 = int (max_count * 0.50 * step);
	  int plus75 = int (max_count * 0.75 * step);

	  // draw the 0%,25%,50%,75% lines
	  XSetLineAttributes ( display, gc, 0, FillStippled, CapButt, JoinMiter );
	  XSetForeground( display, gc, style.foreground);
	  XSetDashes ( display, gc, 0, dash00, 2 );
	  XDrawLine ( display, window, gc, left+plus00, top, left+plus00, bottom );
	  XSetDashes ( display, gc, 0, dash25, 2 );
	  XDrawLine ( display, window, gc, left+plus25, top, left+plus25, bottom );
	  XSetDashes ( display, gc, 0, dash50, 2 );
	  XDrawLine ( display, window, gc, left+plus50, top, left+plus50, bottom );
	  XSetDashes ( display, gc, 0, dash75, 2 );
	  XDrawLine ( display, window, gc, left+plus75, top, left+plus75, bottom );

	  if ( graphit > 0.0 ) // draw bar
	    {
	      XSetForeground( display, gc, style.foreground);
	      XFillRectangle( display, window, gc,
			      left,
			      top + 1,
			      (int)graphit,
			      (bottom-top) - 1 );
	    }

	  if ( row == (HDATA_OFFSET-1) ) // only label the 1st row...
	    {
	      //xor the gc
	      XSetState ( display, gc, style.background, style.foreground, GXxor, AllPlanes );
	      char number25[40], number50[40], number75[40], number100[40];
	      int fw25 = 0, fw50 = 0, fw75 = 0, fw100 = 0;
	      int s25 = 0, s50 = 0, s75 = 0;

	      sprintf (number25, "%d", int ( max_count * 0.25) ); // build the strings
	      fw25 = XTextWidth (style.font, number25, strlen(number25) ); // get the widths
	      sprintf (number50, "%d", int ( max_count * 0.5 ));
	      fw50 = XTextWidth (style.font, number50, strlen(number50) );
	      sprintf (number75, "%d", int ( max_count * 0.75));
	      fw75 = XTextWidth (style.font, number75, strlen(number75) );
	      sprintf (number100, "%d", int (max_count ) );
	      fw100 = XTextWidth (style.font, number100, strlen(number100) );

	      if ( (right-left) > (fw100 + fw25+ fw50 + fw75 + 16 ) ) { s25 = 1; s50 = 1; s75 = 1; }
	      else if ( (right-left) > ( fw100 + fw50 + 8 ) ) { s50 = 1; }

	      if (s25 > 0) XDrawString( display, window, gc, // draw 25% text
                 left + plus25 - fw25 - 4, top + (bottom-top) - 1, number25, strlen(number25) );
	      if (s50 > 0) XDrawString( display, window, gc, // draw 50% text
                 left + plus50 - fw50 - 4, top + (bottom-top) - 1, number50, strlen(number50) );
	      if (s75 > 0) XDrawString( display, window, gc, // draw 75% text
                 left + plus75 - fw75 - 4, top + (bottom-top) - 1, number75, strlen(number75) );
	      XDrawString( display, window, gc, // always draw 100% text
                 left + (right-left) - fw100 - 4, top + (bottom-top) - 1, number100, strlen(number100) );

	      // un-xor the gc
	      XSetState ( display, gc, style.foreground, style.background, GXcopy, AllPlanes );
	    }
	  XtFree (fct);
	}
    }
}


