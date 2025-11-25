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
// 11-5-96  VG

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#include "include/motif_common.hxx"
#endif
#include <Xm/Text.h>
#include <Xm/TextF.h>

void set_message ( const char *string ); // 1-23-97 VG happy bday, Roger
int get_scale_coord ( int coord_number ); // 12-16-98 VG

ev_ExprTransport_duh::ev_ExprTransport_duh()
{
   for ( int ii = 0; ii<128; ii++ ) button[ii] = '\0';
}

ev_ExprTransport_duh::~ev_ExprTransport_duh ()
{
   for ( int ii = 0; ii<128; ii++ ) button[ii] = '\0';
}

void ev_ExprTransport_duh::set_button ( const char *text )
{
  sprintf ( button, "%s" , EV_NS(text) );
}

char *ev_ExprTransport_duh::get_button()
{
  return ( button );
}

array_frame::array_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
{
   Dimension width = 0, height = 0;   // window extents

   holder = NULL;
   menu_control = NULL;
   if (user_heights) delete [] user_heights; //104427 10-18-2005 MEM
   user_heights = NULL;
   heights_length = 0;  // reset sizing
   default_height = USER_HEIGHT;
   commandLine = cmd;
   vScroll = vsb;
   hScroll = hsb;
   dArea = da;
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

   XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddCallback ( vsb, XmNdragCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_horz, (XtPointer)this );
   XtAddCallback ( hsb, XmNdragCallback, (XtCallbackProc)scroll_horz, (XtPointer)this );
   XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)command_exec, (XtPointer)this );
   XtAddEventHandler ( da, // catch events OD style
        ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
          | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
          | EnterWindowMask | LeaveWindowMask | KeyPressMask,
        False, // handle non-maskable events
        (XtEventHandler)x_events,
          (XtPointer)this );

   setHeight ( -1, 36 );
   setWidth ( -1, 100 );
   setWidth ( 0, 140 );
   setWidth ( 1, 240 );
   TR_DEBUG0(LOG_TOOL,BIT_0,0," array_frame constructor calling set_dataset(NULL)");
   set_dataset ( NULL );
   set_expr ( NULL );
   epoints = 0;  // LTXtr13171 better view of array expr data
   index_quanta = 1.0;
   index_offset = 0.0;
   xunit[0] = '\0';
   yunit[0] = '\0';
}

void array_frame::set_expr ( Expr *expr )  // 5-16-97 VG
{
  epoints = 0;  // LTXtr13171 better view of array expr data
  xunit[0] = '\0';
  yunit[0] = '\0';
  setAppRows( NO_OBJECT_ROWS );
  setLocalRows( NO_OBJECT_ROWS );
  expr_context = expr;
  if ( expr_context )
    {
      SharedMemory::lock shmLock;
      if (  expr_context->GetFundementalType() == EXPR_ARRAY )
	{
	  ev_ArrayId eArray = expr_context->GetArrayId( EV_CURTP ->GetDisplayableSite () );
	  if ( eArray.IsValid() )
	    {
	      ev_ArrayCoordinate citer_run = eArray.GetMaxCoord(); // get max coord
	      int target_dimension = eArray.GetNumDimensions()-1; // how many weve got...
	      const ExprType &arrayType = eArray.GetDataType();    // collect local expr array stats
	      const ExprType &indexType = eArray.GetIndexType(target_dimension);
	      //126800 epoints = eArray.GetNumPoints(target_dimension); //--HELP ignoring target_dimension
	      // epoints = eArray.GetNumPointsInSite( EV_CURTP->GetDisplayableSite() );
	      epoints = eArray.GetNumPoints(target_dimension); //129091


              // D. Snitily, 8/98 - updated this to get units printed for the new types.
              // PrintUnit returns "" when there are no units, so removed type check
              // completely. There is a new function, FundementalTypeHasUnits, that can
              // be used to determine if a type has units (note that it DOES NOT
              // include EXPR_INTEGER because they are not suppose to have units).
              sprintf ( yunit, "%s", EV_NS(indexType.PrintUnit() ));
              sprintf ( xunit, "%s", EV_NS(arrayType.PrintUnit() ));

	      setAppRows( epoints );  // should really scan columns for the max row index....
	      setLocalRows( epoints );
	    }
	}
    }
  setScrollRow(0);
  setScrollCol(0);
  setAppSelect ( SELECT_NOWHERE, SELECT_NOWHERE );
  setAppCols(2);
  setLocalCols(2);
  update();
  draw_list();
  update_scrollbars();
  EVM_position_scrollbar ( getHsb(), 0, False );
  EVM_position_scrollbar ( getVsb(), 0, False );

  // mem - 09-10-02 - LTXun20763 incorrect display of index values in ExpressionTool
  // problem 2
  // Removed second copy of this function which was added by a merge (LTXsj22785)
  // gone terribly wrong.


}


array_frame::~array_frame() // destructor, clean up everything
{
   delete local_coord;
   if(menu_control != NULL)
	 delete menu_control;
   local_coord = NULL;
   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;
   holder = NULL;
}

void array_frame::clearWindow()
{
   if ( local_coord )
     if ( local_coord->getSwid() == 0 )
     local_coord->setSwid( XtWindow(dArea) );
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void array_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"array_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void array_frame::simpleConnect()
{
    SharedMemory::lock shmLock;  // get semaphore
    int arow = -1 , acol = -1, count = 0;

    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
        {
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                if ( acol < 1 )
		  {
		    bgo_cache[count]->setColors (3,4);
		    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
 		  }
                if ( arow == -1 )
		  {
		    bgo_cache[count]->setColors ( 6,4 );
		    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
		  }
                bgo_cache[count]->setName ( get_string ( arow, acol, 0 ) );
            }
        }
    }
}


const char *array_frame::get_string( int row, int col, int   )
{
   SharedMemory::lock shmLock;
   static char buff[128];
   if ( row == -1 && col == -1 ) return ( "Index" );
   if ( row == -1 && col == 0 ) return ( "Index Value" );
   if ( row == -1 && col > 0 ) return ( "Data Values" );
   if ( col == -1 )
   {
     if ( row < epoints )
       if ( expr_context )
       {
	 sprintf ( buff, "%d", row );
	 if ( row < epoints )
	   return ( (char*) buff );
       }
   }

   if ( col ==0 )
   {
       if ( expr_context )
       {
          if ( row < epoints )
          {
              // mem - 09-10-02 - LTXun20763 incorrect display of index values in ExpressionTool
              // problem 1 where the row numbers were displayed instead of the IndexDisplay
              // Value.

              // sprintf ( buff, "%s%s", feng ( row*index_quanta+index_offset, 5), yunit );

              ev_ArrayId eArray = expr_context->GetArrayId( EV_CURTP -> GetDisplayableSite () );
              if ( eArray.IsValid() )
              {
                  int target_dimension = eArray.GetNumDimensions ()-1; // how many weve got...
                  double value = eArray.GetIndexDisplayValue ( row,target_dimension );
                  if ( value == TR_NO_FLOAT ) sprintf ( buff, "???" );
                  else sprintf ( buff, "%s%s", EV_NS ( feng ( value, 5 )), yunit );
                  return ( (char*) buff );
              }
          }
       }
   }

   if ( row < epoints )
     {
       if ( expr_context )
	 {
	   ev_ArrayId eArray = expr_context->GetArrayId( EV_CURTP -> GetDisplayableSite () );
	   if ( eArray.IsValid() )
	     {
	       ev_ArrayCoordinate citer_run = eArray.GetMaxCoord(); // get max coord
	       int target_dimension = eArray.GetNumDimensions()-1; // how many weve got...

	       if ( col == 0 )
		 {
		   double iquanta =  eArray.GetIndexStep (target_dimension).GetValue();
		   double ioffset = (float)eArray.GetIndexOffset(target_dimension).GetValue();
		   sprintf ( buff, "%s%s", feng (row*iquanta+ioffset, 5), yunit );
		   return ( (char*) buff );
		 }

	       if ( col == 1 )
		 {
		   for ( int extract = 0; extract< target_dimension; extract++ ) // retrieve slider values
		     citer_run.SetCoord( extract, get_scale_coord ( extract ) );

		   citer_run.SetCoord( target_dimension, row ); // set the damn coord

		   double value = eArray.GetDisplayValue( citer_run, EV_CURTP -> GetDisplayableSite () );
		   if ( value == TR_NO_FLOAT ) sprintf ( buff, "???" );
		   else sprintf ( buff, "%s%s", feng (value, 5), xunit );
		   return ( (char*) buff );
		 }
	     }
	 }
     }
   return("");
}

void array_frame::set_string( int , int  col, const char *,  int  )
{
    if ( col == 0 )
    {
        if ( holder )
        {
        }                                                   // expr context ???
    }
}

void array_frame::update_scrollbars()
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

void array_frame::set_dataset ( char *x_holder )
{
   setScrollRow(0);
   setScrollCol(0);
   setAppSelect ( SELECT_NOWHERE, SELECT_NOWHERE );
   holder = x_holder;
   if ( holder )
   {
      setAppRows( 10 );  // should really scan columns for the max row index....
      setLocalRows( 10 );
      setAppCols(2);
      setLocalCols(2);
      update();
      draw_list();
   }
   else
   {
      setAppRows( NO_OBJECT_ROWS );
      setLocalRows( NO_OBJECT_ROWS );
      setAppCols( NO_OBJECT_ROWS );
      setLocalCols(  NO_OBJECT_ROWS );
   }
   update_scrollbars();
   EVM_position_scrollbar ( getHsb(), 0, False );
   EVM_position_scrollbar ( getVsb(), 0, False );
}

void array_frame::scroll_horz(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
   array_frame *frame = (array_frame *)lframe;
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

void array_frame::scroll_vert(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
   array_frame *frame = (array_frame *)lframe;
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

Gcm *array_frame::get_gcm()
{
  return local_gcm;
}

void array_frame::command_exec( Widget cmd_text, XtPointer lframe, XmAnyCallbackStruct * )
{
    array_frame *frame = (array_frame *)lframe;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_string( row, col, str );
    frame->update();
    frame->draw_list();
}

void array_frame::x_events ( Widget dav, XtPointer lframe, XEvent *event )  // bgo-like event handler
{
  array_frame *frame = (array_frame *)lframe;
  bgo_frame *selectedBgo = NULL, *lastTh = NULL;
  static Time oldtime; // 11-3-93 VG
  static int first_expose = True;

  switch ( event->type )
  {
     case Expose :
         if ( first_expose )
         {
            first_expose = False;
            iCOORD *cord = frame->get_coord();
            if ( cord )
              if ( cord->getSwid() == 0 )
                cord->setSwid( XtWindow( dav ) );
         }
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
        frame->update();
        frame->update_scrollbars();
        break;
     case ButtonPress:
          if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
          {
             selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
             if ( selectedBgo )
	     {
                lastTh = frame->getSelectedBgo();
                if (lastTh )
                {
                  lastTh->setSelect(0);
                  lastTh->show();
                }
                selectedBgo->setSelect(1);   // try to set this BGO to selected
                selectedBgo->show(); // and process the real selected BGO
                frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());
		ev_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );
                XmTextSetString( frame->getCmd(),
                                 (char*)frame->get_string ( selectedBgo->getAppRow(), selectedBgo->getAppCol() ) );
		move_insert_position( frame->getCmd() ); // LTXtr04961, 1-16-98 VG

              }
              oldtime = event->xbutton.time;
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

expr_frame::expr_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
{
   Dimension width = 0, height = 0;   // window extents
   menu_control = NULL;
   if (user_heights) delete [] user_heights; //104427 10-18-2005 MEM
   user_heights = NULL;
   heights_length = 0;  // reset sizing
   default_height = USER_HEIGHT;
   commandLine = cmd;
   vScroll = vsb;
   hScroll = hsb;
   dArea = da;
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

   XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddCallback ( vsb, XmNdragCallback, (XtCallbackProc)scroll_vert, (XtPointer)this );
   XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_horz, (XtPointer)this );
   XtAddCallback ( hsb, XmNdragCallback, (XtCallbackProc)scroll_horz, (XtPointer)this );
   XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)command_exec, (XtPointer)this );
   XtAddEventHandler ( da, // catch events OD style
        ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
          | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
          | EnterWindowMask | LeaveWindowMask | KeyPressMask,
        False, // handle non-maskable events
        (XtEventHandler)x_events,
          (XtPointer)this );

   setHeight ( -1, 36 );
   setWidth ( -1, 36 );
   setWidth ( 0, 200 );
   setWidth ( 1, 1024 );
   setAppRows( 20 );
   setLocalRows( 20 );
   setAppCols( 2 );
   setLocalCols(  2 );
   buttons = new char_list( 20, 132 );
   expressions = new char_list( 20, 1024 );
   menu_control = NULL;
}

int expr_frame::num_entries()
{
    if ( buttons )
    {
        return ( buttons->list_length() );
    }
    return (0);
}

expr_frame::~expr_frame() // destructor, clean up everything
{
    delete local_coord;
    if ( buttons != NULL )
        delete buttons;
    if ( expressions != NULL )
        delete expressions;
    if(menu_control != NULL)
        delete menu_control;
    local_coord = NULL;
    commandLine = NULL;
    vScroll = NULL;
    hScroll = NULL;
    dArea = NULL;
}

void expr_frame::clearWindow()
{
    if ( local_coord )
        if ( local_coord->getSwid() == 0 )
            local_coord->setSwid( XtWindow(dArea) );
    XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void expr_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
    TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"expr_frame::setWindowExtents ( %d, %d)", width, height );
    if (  window_width > width || window_height > height )
        if ( update_on_shrink )
            draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
    window_width = width;
    window_height = height;
    local_coord->setLimits ( 0, 0, width+200, height+200 );
    local_coord->setViewportExtents ( width, height );
}

void expr_frame::simpleConnect()
{
    SharedMemory::lock shmLock;  // get semaphore
    int arow = -1 , acol = -1, count = 0;

    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
        {
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                if ( acol == -1 )
		  {
		    bgo_cache[count]->setColors (3,4);
		    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
		  }
                if ( arow == -1 )
		  {
		    bgo_cache[count]->setColors ( 6,4 );
		    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
		  }
                  bgo_cache[count]->setName ( get_string ( arow, acol ) );
            }
        }
    }
}


const char *expr_frame::get_string( int row, int col  )
{
    static char buff[1024];
    if ( row == -1 && col == -1 ) return ( "#" );
    if ( row == -1 && col == 0 ) return ( "Button Text" );
    if ( row == -1 && col == 1 ) return ( "Button Formula" );
    if ( col == -1 )
    {
        sprintf ( buff, "%d", row );
        return ( (char*) buff );
    }
    else if ( col == 0 )
    {
       return ( buttons->get_entry( row ) );
    }
    else if ( col == 1 )
    {
       return ( expressions->get_entry( row ) );
    }
    return("");
}

void expr_frame::set_string( int row, int col, const char *string )
{
  int nrow = getAppRows();
  if ( row + 20 > nrow ) // advance rows if we enter more data..
    {
      setAppRows( row + 20  );
      setLocalRows( row + 20 );
    }

    if ( col == 0 && row >= 0 )
    {
        buttons->set_entry( row, string );
	return;
    }
    else if ( col == 1 && row >= 0 )
    {
        expressions->set_entry( row, string );
        return;
    }
    update();
}

void expr_frame::command_exec( Widget cmd_text, XtPointer lframe, XmAnyCallbackStruct * )
{
    expr_frame *frame = (expr_frame *)lframe;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_string( row, col, str );
    frame->update();
    frame->draw_list();
}

void expr_frame::scroll_horz(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
    expr_frame *frame = (expr_frame *)lframe;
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

void expr_frame::scroll_vert(Widget, XtPointer lframe, XmScrollBarCallbackStruct *acs )
{
    expr_frame *frame = (expr_frame *)lframe;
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

Gcm *expr_frame::get_gcm()
{
    return local_gcm;
}

void expr_frame::x_events ( Widget dav, XtPointer lframe, XEvent *event )  // bgo-like event handler
{
    expr_frame *frame = (expr_frame *)lframe;
    bgo_frame *selectedBgo = NULL, *lastTh = NULL;
    static Time oldtime; // 11-3-93 VG
    static int first_expose = True;

    switch ( event->type )
    {
      case Expose :
        if ( first_expose )
        {
            first_expose = False;
            iCOORD *cord = frame->get_coord();
            if ( cord )
                if ( cord->getSwid() == 0 )
                    cord->setSwid( XtWindow( dav ) );
            frame->clearWindow();
            frame->setWindowExtents ( 600,800  );
            frame->update();
        }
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
        frame->update();
        break;
      case ButtonPress:
        if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
            selectedBgo = (bgo_frame*)frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( selectedBgo )
            {
                lastTh = frame->getSelectedBgo();
                if (lastTh )
                {
                  lastTh->setSelect(0);
                  lastTh->show();
                }
                selectedBgo->setSelect(1);   // try to set this BGO to selected
                selectedBgo->show(); // and process the real selected BGO
                frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol());
		ev_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );
                XmTextSetString( frame->getCmd(),
                                 (char*)frame->get_string ( selectedBgo->getAppRow(), selectedBgo->getAppCol() ) );
		move_insert_position( frame->getCmd() ); // LTXtr04961, 1-16-98 VG
            }
            oldtime = event->xbutton.time;
        }
        if ( event->xbutton.button == 2 )
        {
            int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            if ( is_wacked == False )
            {
                Gcm *gcm = frame->get_gcm();
                XRectangle Rc[1];
                Rc[0].x = Rc[0].y = 0;
                Rc[0].width = Rc[0].height = 32000;
                XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
                frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            }
        }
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

int expr_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
        int row = selectedBgo->getAppRow();
        int col = selectedBgo->getAppCol();
        if ( row >= -1 && col >= 0 )
            if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
            {
                if ( modifier_key & ControlMask )
                    local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
                else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
                setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
                setDropStatus( True );
            }
    }
    return ( getDropStatus() );
}

void expr_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0,"expr_frame::DropSiteUpdate ()");
    bgo_frame *selectedBgo = NULL;
    const char *instr = NULL;
    if ( getDropStatus() == True )
    {
        XUndefineCursor( local_gcm->get_display(), local_coord->swid );
        XFlush( local_gcm->get_display() );
        selectedBgo = findBgo ( xpos, ypos );
        if ( selectedBgo )
        {
            int row = selectedBgo->getAppRow();
            int col = selectedBgo->getAppCol();
            int udrag_row = getDragSource(EV_DRAG_ROW);
            int udrag_col = getDragSource(EV_DRAG_COL);
            if ( row == -1 )
            {
                set_motif_text( getCmd(), NULL );
                set_message ( "Incorrect destination for drag and drop operation" );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( (row == udrag_row) && (col == udrag_col) )
            {
                set_motif_text( getCmd(), NULL );
                setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
                setDropStatus ( False );
                return;
            }
            if ( modifier_key & ControlMask )
            {  // copy
                instr = get_string( udrag_row, udrag_col );
                set_string ( row, col, instr  );
		set_message( "Completed Copy drag and drop operation." );
            }
            else
            {  // move
                instr = get_string( udrag_row, udrag_col  );
                set_string ( row, col, instr );
                set_string ( udrag_row, udrag_col, ""  );
		set_message( "Completed Move drag and drop operation." );
            }
        }
        set_motif_text( getCmd(), NULL );
        setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
        setDropStatus ( False );
        update();
        draw_list();
    }
}

void  expr_frame::stopDragArea( int current_x, int current_y, int modifier_key )

{
    int target_size = 0, neighbor_size = 0;
    int peter_paul = False;

    if (  modifier_key & ShiftMask ) peter_paul = True;

    XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
    XFlush( local_gcm->get_display() );

    if ( drag_mode == LEFT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
           {
               neighbor_size = getWidth( drag_origin_rc - 1 ) + (current_x - drag_origin_pixel);
               setWidth ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getWidth( drag_origin_rc ) - (current_x - drag_origin_pixel);  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setWidth ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink left column, grow origin column
           {
                neighbor_size = getWidth( drag_origin_rc - 1 ) - (drag_origin_pixel - current_x);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getWidth( drag_origin_rc ) + (drag_origin_pixel - current_x);
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setWidth ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
         {
             if ( peter_paul == True )

             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) - (current_x - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth()-20)
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 26);  // get current col size
             else if (current_x >=  getWindowWidth()- 20)
                  target_size = getWindowWidth() - 26; //don't allow the column to be bigger
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) + (drag_origin_pixel - current_x);
                setWidth ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth()-20)
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 26);  // get current col size
             else if (current_x >= getWindowWidth()-20)
                  target_size = getWindowWidth() - 26; //don't allow the column to be bigger
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();   // change screen
    }
    else if ( drag_mode == TOP_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_y > drag_origin_pixel ) //  shrink origin column, grow upper column
           {
               neighbor_size = getHeight( drag_origin_rc - 1 ) + ( current_y - drag_origin_pixel );
               setHeight ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getHeight( drag_origin_rc ) - ( current_y - drag_origin_pixel );  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !

                setHeight ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == BOTTOM_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5),
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line

         if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) - (current_y - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) + (drag_origin_pixel - current_y);
                setHeight ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();  // change screen
    }
   drag_mode = NO_RESIZE_ZONE;
   old_drag_value = 0;
   drag_origin_pixel = 0;
   drag_origin_rc = 0;
}
