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

#ifndef _tool_frames_hxx_
#include "include/Device.hxx"
#endif
#include "tool_globals.hxx"

#include "include/PinState.hxx"

extern void set_message_text ( Widget, const char* );
extern evm_noname *object_holder;
//void establish_context(char *);  bad Bob, Bad boy... 3-31-95 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void UpdateStatus ( const char* string ); //86643 5/12/2004 VG

pinstate_frame::pinstate_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget cmd ) // constructor
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::pinstate_frame ( )" );
   known_num_pins = 0;
   known_valid_pins= 0;
   for ( int i=0; i<2500; i++) flat_lpins[i] = NULL;
   pinstate_holder = NULL;
   commandLine = cmd;
   vScroll = vsb;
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
   setWidth(-1,100);
}
 
pinstate_frame::~pinstate_frame() // destructor, clean up everything
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_13, 0, "instate_frame::~pinstate_frame()" );
   delete local_coord;
   commandLine = NULL;
   vScroll = NULL;
   dArea = NULL;
}

void pinstate_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( OPERATOR_TOOL, BIT_20, 0,"pinstate_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void pinstate_frame::clearWindow()
{
  if ( local_coord->getSwid() == 0 ) // window id was not valid on creation!
      local_coord->setSwid ( XtWindow(dArea) ); // try to re-install.

  if ( XtWindow(dArea) > 0 )
     XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

bgo_frame*
pinstate_frame::userCreateBgo()
{
   special_bgo* return_bgo = new special_bgo ( local_coord, local_gcm );  // default bgo_frame
          // constructor, when a new type bgo_frame is used, put it's constructor here.
   return_bgo->setFont(1);
   return_bgo->setColors(GCM_COLOR_0, GCM_COLOR_1);
   return_bgo->setIdentity ( BGO_20, GCM_COLOR_3 ); // GCM_COLOR_2
   return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}


void pinstate_frame::simpleConnect()
{
   TR_DEBUG0 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::simpleConnect()" );

   int arow = -1 , acol = -1, count = 0;

   for ( count=0; count<cache_length; count++ ) {
      if ( bgo_cache[count] != NULL )
         if ( bgo_cache[count]->getSafe() == True ) {
            arow = bgo_cache[count]->getAppRow();
            acol = bgo_cache[count]->getAppCol();
            if ( arow < 0 || acol == -1 ) {
                bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
            }
            if ( arow == -1 && acol == -1 ) { // install row counts
                 bgo_cache[count]->labelString ( "PinName" );
            }
            else if ( arow == -1 && acol == 0 ) { // install row counts
                 bgo_cache[count]->labelString ( "State" );
            }
            else { // install app specific data strings
	      // SharedMemory::lock shmLock;  // get semaphore
		 if ( get_pinstate_string(arow, acol, expr_display) != NULL ) {
		    bgo_cache[count]->labelString ( get_pinstate_string(arow, acol, expr_display) );
		 }
		 else {
		    bgo_cache[count]->labelString ( "" );
		 }
            }
         }
   }

}

void pinstate_frame::setPinstate ( EVO_PinState *holder )
{
   TR_DEBUG1 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::setPinstate (0x%X)", holder );

   int slider_size, page_size;
   pinstate_holder = holder;
   setAppRows(num_loadpins());
   setLocalRows(num_loadpins());
   update();
   draw_list();

   if (this->getCreatedRows() > 2) {
      slider_size = page_size = this->getCreatedRows()-2;
      EVM_configure_scrollbar ( pinstateVScrollBar,  this->getLocalRows(),
         slider_size, // slider size of the scrollbar
         1,  // step size ( arrow clicked size )
         page_size );  // page increment size of scrollbar
   }
   /* BQ
   if (this->getCreatedCols() > 2) {
      slider_size = page_size = this->getCreatedCols()-2;
      EVM_configure_scrollbar ( pinstateHScrollBar, this->getLocalCols(), // maximum value of the scrollbar
         slider_size, // slider size of the scrollbar
         1,    // step size ( arrow clicked size )
         page_size );    // page increment size of scrollbar
   }
   */

}

EVO_PinState * pinstate_frame::getPinstate()
{
   return( pinstate_holder );
}


const char *
pinstate_frame::get_pinstate_string( int row, int col, int display_mode)
{
    TR_DEBUG4 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::get_pinstate_string(%d,%d,%d) ps = 0x%X",
            row, col, display_mode,  pinstate_holder  );
    
   PackagePin *lp = NULL;
   static char buffer[1024];

   lp = (PackagePin*)get_flat_loadpin ( row );
   if ( lp ) {
      switch ( col ) {
         case  -1 :  // pin name
	   { 
	     if (pinstate_holder != NULL)
	       {
		 SharedMemory::lock shmLock;  
		 return (  lp->GetPinName() );
	       }
	     else return ((char*)NULL);
	   }
         case  0 :  // ppid
	   if (pinstate_holder != NULL) {
	     SharedMemory::lock shmLock;
	     if (display_mode == 0) {
                  sprintf( buffer,"%c", pinstate_holder->GetState(lp->GetPgid()) );
		  switch( pinstate_holder->GetState(lp->GetPgid()) ) {
		  case '.':
		  case 'x':
		  case '0':
		  case '1':
		  case 'P':
		  case 'z':
		  case '^':
		     return( buffer );
		  default:
		     return("???");
		  }
	       }
	       else if (display_mode == 2) {
                  sprintf( buffer,"%c", pinstate_holder->GetState(lp->GetPgid()) );
		  return( buffer );
	       }
	       else {
                  sprintf( buffer,"%c", pinstate_holder->GetState(lp->GetPgid()) );
                  switch( pinstate_holder->GetState(lp->GetPgid()) ) {
		  case '.':
		     return("PIN_STATE_NC");
		  case 'x':
		     return("PIN_STATE_OFF");
		  case '0':
		     return("PIN_STATE_ON_LO");
		  case '1':
		     return("PIN_STATE_ON_HI");
		  case 'P':
		     return("PIN_STATE_PAT");
		  case 'z':
		     return("PIN_STATE_DISC");
		  case '^':
		     return("PIN_STATE_ERROR");
		  default:
		     return( buffer );
		  }
	       }
            }
	    else {
               return ( (char *)NULL );
	    }
         default:
            break;
      }
   }
   return ( (char *)NULL );

}

PackagePin **pinstate_frame::get_flatpins()
{
   return ( flat_lpins ); // flat_lpins);
}

PackagePin *pinstate_frame::get_flat_loadpin ( int number ) // returns lps w/o holes 9-11-93 VG
{
  if ( number >= 0 && number < 2500 )
     return ( flat_lpins[number] );
   else return (NULL);
}

void pinstate_frame::regen_flat_loadpins( Loadboard *lbhead )  // fills lp array w/o holes 9-11-93 VG
{
  int i;
   TR_DEBUG1 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::regen_flat_loadpins(0x%X)" , lbhead );

  if ( lbhead == NULL )
  {
     for ( i=0; i<2500; i++ )
        flat_lpins[i] = NULL;
     known_valid_pins = 0;
     known_num_pins = 0;
     return;
  }
  
  SharedMemory::lock shmLock;

  int count = 0, num_pins = lbhead->NumOfPins();

   for ( i=0; i<num_pins; i++ )
     if ( lbhead->GetPin(i) )
       count++;

  known_valid_pins = count;

   if ( known_valid_pins != known_num_pins ) // recollect loadpins from AB
   {
     count = 0;
     for ( i=0; i<1024; i++ ) flat_lpins[i] = NULL;  // clear it
     for ( i=0; i<num_pins; i++ )
       if ( lbhead->GetPin(i) )
       {
           flat_lpins[count] =lbhead->GetPin(i);
           count++;
       }
     known_num_pins = known_valid_pins;
     TR_DEBUG2 ( OPERATOR_TOOL, BIT_13, 0, "regen_flat_loadpins() %d pins, %d valid", num_pins, count );
     setAppRows( count  );  // This value is intended to record the number of "rows"
     setLocalRows ( count  );  // can be used to set an artificial size of the matrix,
   }

}

int pinstate_frame::num_loadpins()  //  11-16-93 VG
{
   return ( known_num_pins );
}

void
pinstate_frame::set_pinstate_string( int row, int col, const char *str)
{

   TR_DEBUG4 ( OPERATOR_TOOL, BIT_13, 0, "pinstate_frame::set_pinstate_string(%d,%d,%s) ps = 0x%X",
            row, col, str,  pinstate_holder  );

   if ( pinstate_holder == NULL ) return;  // 3-31-95 VG

   SharedMemory::lock shmLock;
   PackagePin *lp = NULL;

   if (pinstate_holder != NULL) {
      lp = (PackagePin*)get_flat_loadpin ( row );
      if ( lp ) {
         switch ( col ) {
            case  0 :  // ppid
               if (strcmp("PIN_STATE_ERROR", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), '^');
	       }
               else if (strcmp("PIN_STATE_NC", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), '.');
	       }
               else if (strcmp("PIN_STATE_OFF", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), 'x');
	       }
               else if (strcmp("PIN_STATE_ON_LO", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), '0');
	       }
               else if (strcmp("PIN_STATE_ON_HI", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), '1');
	       }
               else if (strcmp("PIN_STATE_PAT", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), 'P');
	       }
               else if (strcmp("PIN_STATE_DISC", str) == 0) {
                  pinstate_holder->SetState(lp->GetPgid(), 'z');
	       }
	       else {
                  pinstate_holder->SetState(lp->GetPgid(), str[0]);
	       }
	       break;
            default:
              break;
         }
      }
   }

}

int
pinstate_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{

    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
       int row = selectedBgo->getAppRow();
       int col = selectedBgo->getAppCol();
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
pinstate_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{

   SharedMemory::lock shmLock;
   bgo_frame *selectedBgo = NULL;

   if ( getDropStatus() == True ) {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo ) {
         int row = selectedBgo->getAppRow();
         int col = selectedBgo->getAppCol();
         int udrag_row = getDragSource(EV_DRAG_ROW);
         int udrag_col = getDragSource(EV_DRAG_COL);
         if ( row == -1 || (col != udrag_col) ) {
            set_message_text( commandTextField, "" );
            UpdateStatus ("Incorrect destination for drag and drop operation" );
            setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_message_text( commandTextField, "" );
	    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
	    return;
	 }
         if ( modifier_key & ControlMask ) {  // copy
            set_pinstate_string( row, col, get_pinstate_string(udrag_row, udrag_col, 1) );
	 }
	 else {  // move
            set_pinstate_string( row, col, get_pinstate_string(udrag_row, udrag_col, 1) );
            set_pinstate_string( udrag_row, udrag_col, "." );
	 }

      }
      set_message_text( commandTextField, "" );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
   }

}

special_bgo::special_bgo( COORD *system, Gcm *GCm )
			: bgo_frame ( system, GCm  )
{
        setType ( BGO_FRAME_TYPE + 1  );
        setFont ( GCM_FONT_1 );
}


void special_bgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;         // unselected
   labelString ( NULL );             // fast dump of string
}


void special_bgo::display (int x_entry, int y_entry )    // final displayer in chain
{  

  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

  if ( identity[BGO_SELECT_DISABLE] > 0 )  // is selection ability turned off ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_20] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else if ( identity[BGO_SELECT] > 0 ) // is it selected ?
  {
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
    XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
  }
  else // just clear the cell to parent widget background color.
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

  if ( BGOName || cxc_name ) // is there anything in its label string ?
  {
     if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
     else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
     Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
     if ( cxc_mode != 0 )  // char by char mode
     {
       if ( cxc_name != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
           x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
             cxc_name, strlen(cxc_name) );
     }
     else  // just draw whatever is in there
     {
        if ( BGOName != NULL ) XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
          x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
            BGOName, strlen(BGOName) );
     }
  }
  if ( buffer[0] != '\0' ) // is there anything in its label string ?
  {
     //if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
       XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
     //else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );
     Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
     XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
        x_entry+4, y_entry + Rect[0].height - Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
        buffer, strlen(buffer) );
   }
  else
  {
     if ( local_pixmap != None )
       XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
         0, 0, identity[BGO_ICON_WIDTH], identity[BGO_ICON_HEIGHT], x_entry+3, y_entry+3 );  // do icon
  }


//  if ( identity[BGO_SELECT] > 0 || identity[BGO_SELECT_DISABLE] > 0 )  // is it selected or disabled ?
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) );
//   else XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );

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

