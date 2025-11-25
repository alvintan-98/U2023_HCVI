////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 2-9-95 VG

#include <cat_frame.hxx>
#include "include/motif_common.hxx"
#include "include/TestProg.hxx"
#include "4gl_tools/flow/view_frame.hxx"

#define ROW_HEADER  -1  // 3-18-94 VG
#define ROW_CAT_STR  0
#define ROW_CAT_VAL  1
#define CAT_START    2  // 2-11-95 VG

cat_frame::cat_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb  ) : prevRow()// constructor
{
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
   window_width = 800;
   window_height = 600;
   XtAddEventHandler ( da, ButtonPressMask | MotionNotify |
       Button1MotionMask | Button2MotionMask | Button3MotionMask | ButtonReleaseMask |
       ExposureMask | StructureNotifyMask | EnterWindowMask | LeaveWindowMask |
       KeyPressMask | OwnerGrabButtonMask, False, // handle non-maskable events
       (XtEventHandler)cat_frame::x_events_cat, (XtPointer)this  ); // client data pointer
   XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)cat_frame::scroll_vert, (XtPointer)this );
   XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)cat_frame::scroll_vert, (XtPointer)this );
   XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)cat_frame::scroll_horiz,(XtPointer)this );
   XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)cat_frame::scroll_horiz, (XtPointer)this );

   setWidth ( -1, 130 );
   setDefaultWidth ( 200 );
   for ( int i=0; i<10; i++) setWidth ( i, 200 );
   local_flownode = NULL;
   Specs = NULL;
   cache_spec = NULL;
   cache_spec_col = -1;  // simple cache to improve performance 2-12-95 VG

   setAppRows( 15 );
   setLocalRows( 15 );
   setLocalCols( 10 );
   setAppCols( 10 );
}

EVO_Spec* cat_frame::get_column_spec ( int app_col )
{
   if ( app_col < 0 ) return ( NULL ); // to stop crashes... 2-13-95 VG
   if ( Specs == NULL )  // nobody home, assumed un-inited
   {
       cache_spec_col = -1;
       cache_spec = NULL;
       return ( cache_spec );
   }
   else  // look in cache, of go fish for the spec
   {
      if ( ( app_col == cache_spec_col ) && cache_spec ) // we have a good cache
      {
         return ( cache_spec );  // simple cache to improve performance 2-12-95 VG
      }
      else
      {
          if ( Specs->get_entry(app_col) != NULL )
          {
	      SharedMemory::lock shmLock;  // get semaphore
              cache_spec_col = app_col; // recache
              cache_spec = ( EVO_Spec* )TR_FindSymbol ( Specs->get_entry(cache_spec_col), EV_SPEC );
              return ( cache_spec );
          }
          else
          {
             cache_spec_col = -1;
             cache_spec = NULL;
             return ( cache_spec );
          }
      }
   }
}

void cat_frame::recache_specs() // 2-11-95 VG
{
   SharedMemory::lock shmLock;
   delete Specs;
   int num = TR_GetNumOfNames( EV_SPEC );
   Specs = new char_list_xt ( num, 256 );
   TR_GetDisplayNameList ( Specs->get_list(), num, 256, EV_SPEC );
   //if ( getLocalCols() != num ) // removed because this will not reckonize the catagories if the specs stay the same. peh 08/24/01
   {
      int i = 0, top_cat = 0;
      EVO_Spec *spac = NULL;
      for ( i=0; i<num; i++ )
      {
          if ( Specs->get_entry(i) )
          {
             spac = (EVO_Spec* )TR_FindSymbol ( Specs->get_entry(i), EV_SPEC );
             if ( spac )
             {
                if ( spac->NumberOfCategories() > top_cat )
                  top_cat = spac->NumberOfCategories();
             }
          }
      }
      cache_spec_col = -1;   // clear cache
      cache_spec = NULL;
      setAppRows( top_cat + CAT_START );
      setLocalRows( top_cat + CAT_START );
      setLocalCols( num );  // tell the mat - new # of cols ( maybe )
      setAppCols( num );
      //update();
      //draw_list();
   }
}

cat_frame::~cat_frame() // destructor, clean up everything
{
   delete Specs;
   delete local_coord;
   cache_spec = NULL;
   local_flownode = NULL;
   local_coord = NULL;
   clear_out(); // destroy bgos
   bgo_cache = NULL;
   user_widths = NULL;
   user_heights = NULL;
   local_coord = NULL;
   local_gcm = NULL;
   local_icon = 0;
   app_rows = 0;
   app_cols = 0;
   cache_length = 0;
   widths_length = 0;
   heights_length = 0;
   selected_row = -1;
   selected_col = -1;
   scroll_row = 0;
   scroll_col = 0;
}

void cat_frame::setWindowExtents ( int width, int height, int )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"cat_frame::setWindowExtents ( %d, %d)", width, height );
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void cat_frame::clearWindow()
{
   XClearWindow ( local_gcm->get_display(), local_coord->swid );
}

void cat_frame::simpleConnect()
{
   SharedMemory::lock shmLock;  // get semaphore
   int arow = -1 , acol = -1, count = 0;
   for ( count=0; count<cache_length; count++ )
   {
      if ( bgo_cache[count] != NULL )
         if ( bgo_cache[count]->getSafe() == True )
         {
            arow = bgo_cache[count]->getAppRow();
            acol = bgo_cache[count]->getAppCol();
            if ( arow < CAT_START )
            {
               bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, GCM_CELL_HEADER  );
            }
            else
            {
               if ( acol >= 0 )  // added 2-13-95 VG
                 if ( isSelectedColCat( arow, acol ) )
                   bgo_cache[count]->setSelect(1);
            }
            bgo_cache[count]->setName( get_string( arow, acol ) );
        }
   }
}

bgo_frame* cat_frame::userCreateBgo()
{
   bgo_frame *return_bgo = (bgo_frame*) new xbin ( local_coord, local_gcm );  // default bgo_frame
          // constructor, when a new type bgo_frame is used, put it's constructor here.
   return_bgo->setColors ( 5, 3 );
   return_bgo->setIdentity ( TEXT_COLOR, 35 );
   return_bgo->setIdentity ( BORDER_COLOR, 34 );   // hack, hack, hack
   return_bgo->setIdentity ( RO_COLOR, 28 );
   return_bgo->setIdentity ( SELECT_COLOR, 37 );
   return_bgo->setIdentity ( ERROR_COLOR, 25 );
   return_bgo->setPixmap ( local_icon ); // perform additional initialization here also.
   return ( (bgo_frame*)return_bgo );   // send it back to matrix_frame::getBgo()
}

const char *cat_frame::get_string ( int app_row, int app_col ) // 9-22-93 VG
{
   static char buff1[1024];
   if ( app_col == -1 )  // this is the labels on the left side
   {
      if ( app_row == ROW_HEADER ) return ( "Spec Name" );
       else if ( app_row == ROW_CAT_STR ) return ( "Selected Spec.Cat" );
         else if ( app_row == ROW_CAT_VAL ) return ( "Selected Value" );
          else
          {
             sprintf ( buff1, "Category %d", app_row - CAT_START );
             return ( (char*)buff1);
          }
    }
    else // spec columns 0-n
    {
        SharedMemory::lock shmLock;  // get semaphore
        if ( app_row == ROW_HEADER )  // the top row - reports the spec name
        {
             if ( Specs == NULL ) return ( NULL );
             else return ( (char*)Specs->get_entry(app_col) );
        }
        else if ( app_row == ROW_CAT_STR )  // the row that shows the spec.cat selected string or expression...
        {
            if ( local_flownode )
            {
                 EVO_Spec *col_spec = get_column_spec ( app_col );
                 if ( col_spec )
                 {
                     Expr *cstr = local_flownode->GetCatNumExpr( col_spec );
                     if ( cstr )
                     {
                        return ( cstr->GetString() );
                     }
                 }
            }
        }
        if ( app_row == ROW_CAT_VAL )   // the row that shows the selected cat number
        {
            if ( local_flownode )
            {
                 EVO_Spec *col_spec = get_column_spec ( app_col );
                 if ( col_spec )
                 {
                    int num = local_flownode->GetCatNum( col_spec );
                    if ( num <0 ) sprintf ( buff1, "<none>"  );
                      else sprintf ( buff1, "%d", num );
                    return ( (char*)buff1 );
                 }
            }
        }
        else // its a spec category entry, show its name
        {
            int cnum = app_row - CAT_START;
            const char *cname = NULL;
            EVO_Spec *col_spec = get_column_spec ( app_col );
            if ( col_spec )
            {
                if ( cnum >= 0 && cnum < col_spec->NumberOfCategories() )
                {
//                  if ( col_spec->CatExists(cnum) )
                  {
                      if ( cname = col_spec->GetCategoryName(cnum) )
                         return ( cname );
                  }
               }
 //              else fprintf ( stderr, "cat_frame::get_string ( %d, %d ) %d out of range...\n", app_row, app_col, cnum );
            }
        }
    }
    return ( NULL );
}


void cat_frame::set_flownode ( EVO_FlowNode *floptr )
{
    local_flownode = floptr;
    recache_specs();  // 2-11-95 VG
}

char* cat_frame::get_row_categorynumber ( int app_col, int app_row )
{
   static char buff[1024];  // make it static to avoid bad strings!
   EVO_Spec *col_spec = get_column_spec ( app_col );
   buff[0]            = '\0';  // init string
   if ( col_spec )
   {
      SharedMemory::lock shmLock;  // get semaphore
      sprintf ( buff,"%s.", EV_NS(col_spec->GetDisplayName() ));  // assumes spec has a name - probably a bad assumption...
      int row_cat = app_row - CAT_START;
      if ( row_cat >= 0 && row_cat < col_spec->NumberOfCategories() )
/////         if ( col_spec->CatExists( row_cat) )
             if ( col_spec->GetCategoryName(row_cat) != NULL )
             {
                strcat ( buff, col_spec->GetCategoryName(row_cat) );
                return ( buff );
             }
   }
   return ( NULL );
}

int cat_frame::isSelectedColCat( int row, int col )  // 2-12-95 VG
{
   EVO_Spec *col_spec = get_column_spec ( col );
   if ( col_spec && local_flownode )
   {
      SharedMemory::lock shmLock;  // get semaphore
      if ( (row - CAT_START) == local_flownode->GetCatNum( col_spec ) )
         return ( True );
   }
   return ( False );
}

void cat_frame::changeColSelect( int row, int col ) // 2-12-95 VG
{
   if ( local_flownode == NULL ) return;

    // a new selection has come in, change the flownode...

   if ( get_row_categorynumber ( col, row ) ) // can make the change ...
   {
       EVO_Spec *col_spec = get_column_spec ( col );
       if ( col_spec )
       {
           SharedMemory::lock shmLock;  // get semaphore
           if ( local_flownode->GetCatNum( col_spec ) != -1 )  // free up spec pair if need be...
               local_flownode->DeleteSpecPair( col_spec);
           local_flownode->AddSpecPair( col_spec, get_row_categorynumber ( col, row ) );
           local_flownode->ExecSpec();
           EVO_Test *exec_obj = (EVO_Test *)local_flownode->GetExecuteObj();
           if (exec_obj && EVT_OBJ_IS_TEST(exec_obj)) exec_obj->ExecMasks();
           update();
           draw_list();
       }
   }
}

// a static method, the cat_frame pointer is passed in thru the client data area
void cat_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
   cat_frame *frame = (cat_frame *)client;
   TR_DEBUG1 ( OPERATOR_TOOL, BIT_2, 0,"cat_frame::scroll_horiz() = %d", call->value );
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

void cat_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
   cat_frame *frame = (cat_frame *)client;
  TR_DEBUG1 ( OPERATOR_TOOL, BIT_2, 0,"cat_frame::scroll_vert() = %d", call->value );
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

void cat_frame::x_events_cat ( Widget drawingArea, XtPointer client, XEvent *event )  // bgo-like event handler
{
  cat_frame *cframe = (cat_frame *)client;
  bgo_frame *selectedBgo = NULL;
  int slider_size = 0, page_size = 0;
  static int first_expose = False;
  Dimension width = 0, height = 0;
  iCOORD *coord = cframe->get_coord();
  Gcm *dgcm = cframe->get_local_gcm ();

  switch ( event->type )
  {
     case Expose :
        TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "Expose");
	if ( first_expose == False )
        {
           if ( coord->swid == 0 )
              coord->swid = XtWindow(drawingArea);

	   cframe->clearWindow();
           XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
           cframe->setWindowExtents ( width, height );
	   cframe->update();
	   first_expose = True;
           if ( cframe->getCreatedRows() > 2)
           {
               slider_size = page_size = cframe->getCreatedRows()-2;
               EVM_configure_scrollbar ( cframe->getVsb(),  cframe->getLocalRows(),
                slider_size,1,  page_size );
           }
           if (cframe->getCreatedCols() > 2)
           {
              slider_size = page_size = cframe->getCreatedCols()-2;
              EVM_configure_scrollbar ( cframe->getHsb(), cframe->getLocalCols(), // maximum value of the scrollbar
              slider_size, 1, page_size );
           }
	}
        cframe->draw_list();
        break;
     case ConfigureNotify :
        TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "ConfigureNotify");
        cframe->clearWindow();
        cframe->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        cframe->update();
        if (cframe->getCreatedRows() > 2) {
           slider_size = page_size = cframe->getCreatedRows()-2;
           EVM_configure_scrollbar ( cframe->getVsb(),  cframe->getLocalRows(),
              slider_size, 1, page_size );
        }
        if (cframe->getCreatedCols() > 2) {
           slider_size = page_size = cframe->getCreatedCols()-2;
           EVM_configure_scrollbar ( cframe->getHsb(), cframe->getLocalCols(), // maximum value of the scrollbar
              slider_size, 1, page_size );
        }
        XFlush( dgcm->get_display() );
        break;
     case ButtonPress:
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "ButtonPress");
          if ( event->xbutton.button == 1 )
          {
             selectedBgo = cframe->findBgo ( event->xbutton.x, event->xbutton.y );
             if ( selectedBgo )
             {
                selectedBgo->setSelect(1); // try to set this BGO to selected
		if ( selectedBgo->setSelect(BGO_QUERY) == 1 )
                {
                    cframe->changeColSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
		}
             }
          }
          if ( event->xbutton.button == 2 ) // do column, row resize op
          {
             XRectangle Rc[1];
             Rc[0].x = Rc[0].y = 0;
             Rc[0].width = Rc[0].height = 32000;
             XSetClipRectangles( dgcm->get_display(), (GC)dgcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
             cframe->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
          }
       break;
     case EnterNotify :
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "EnterNotify");
       break;
     case LeaveNotify :
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "LeaveNotify");
       cframe->stopDragArea( event->xcrossing.x, event->xcrossing.y );
     case ButtonRelease:
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "ButtonRelease");
       if ( event->xbutton.button == 2 )
       {
            cframe->stopDragArea( event->xbutton.x, event->xbutton.y );
            if ( cframe->getCreatedRows() > 2 )
            {
                slider_size = page_size = cframe->getCreatedRows()-2;
                EVM_configure_scrollbar ( cframe->getVsb(),  cframe->getLocalRows(),
                    slider_size, // slider size of the scrollbar
                    1,  // step size ( arrow clicked size )
                  page_size );  // page increment size of scrollbar
            }
            if ( cframe->getCreatedCols() > 2)
            {
                slider_size = page_size = cframe->getCreatedCols()-2;
                EVM_configure_scrollbar ( cframe->getHsb(), cframe->getLocalCols(), // maximum value of the scrollbar
                   slider_size, // slider size of the scrollbar
                   1,    // step size ( arrow clicked size )
                   page_size );    // page increment size of scrollbar
            }
       }
       break;
     case MotionNotify:
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "MotionNotify");
       if ( event->xmotion.state & Button2Mask  )
            cframe->motionDragArea( event->xmotion.x, event->xmotion.y );
       break;
     default :
       TR_DEBUG0 ( FLOW_TOOL, BIT_3, 0, "default");
       break;
   }
}

//     #####     #    #######         ####### ######     #    #     # #######
//    #     #   # #      #            #       #     #   # #   ##   ## #
//    #        #   #     #            #       #     #  #   #  # # # # #
//    #       #     #    #            #####   ######  #     # #  #  # #####
//    #       #######    #            #       #   #   ####### #     # #
//    #     # #     #    #            #       #    #  #     # #     # #
//     #####  #     #    #    ####### #       #     # #     # #     # #######
//
//                                         ###
//        #    #  ######   ####   #    #   ###
//        ##  ##  #       #    #  #    #   ###
//        # ## #  #####   #    #  #    #    #
//        #    #  #       #    #  # ## #
//        #    #  #       #    #  ##  ##   ###
//        #    #  ######   ####   #    #   ###
//
//       #
//      # #    #####   #####
//     #   #   #    #  #    #
//    #     #  #    #  #    #
//    #######  #####   #####
//    #     #  #       #
//    #     #  #       #
//
//

#ifndef _evm_noname_hxx_
#endif
#include <stdlib.h>
#include <string.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <globalWid.hxx>

extern Gcm *gcm;
cat_frame *cat_sheet = NULL;

void initialize_cats()
{
   TR_DEBUG1( FLOW_TOOL,BIT_2,0,"initialize_cats() enter --> window id = 0x%X", XtWindow(nodeCatArea) );
   // need to realize the widget before we can get any information about it.
   XtRealizeWidget(XtParent(nodeCategoryBox));
   cat_sheet = new cat_frame( gcm, nodeCatArea, nodeCatVBar, nodeCatHBar  );
   TR_DEBUG0( FLOW_TOOL,BIT_2,0,"initialize_cats() exit" );
}

