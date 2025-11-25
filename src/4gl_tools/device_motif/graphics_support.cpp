////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1996 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include "tool_globals.hxx"
#include "tool_frames.hxx"

#define M3_CREAT_xtrol 0  // popup menus
#define M3_WR_xtrol 1
#define M3_LPIN_xtrol 2
#define M3_GO_xtrol 3
#define M3_SEC_xtrol 4
#define M3_VOM_xtrol 5
#define M3_LOG_xtrol 6
#define M3_LAST_xtrol 7
#define DEF_GRID_SIZE 120
#define DEF_SNAP_SIZE 1


static int expose_1, expose_2, expose_3, expose_4; // for collection of expose rectangles
int locating = 0, panning = False, object_bg = 1;
int object_font = 0, per_pin_mode = 0, group_mode = 0;
int anchorX, anchorY;
int grid_size = DEF_GRID_SIZE;
static int push_scrw, push_scrh;
static int save_grid = 0;
static int snap_select = 0; // off
static int snap_size = DEF_SNAP_SIZE;
static float push_sf;
static float last_valid_scale = 0.1;
static int panX, panY;

//static Bgo_sm *TRANSFER_BGO = NULL, *SAVED_BGO = NULL;
extern void clear_transfer_bgo();
extern EV_Comm *parent_comm;
extern Gcm *gcm;
extern GraphicsPage *GraphicsFrame;

//extern known_pingroup global_pingroup_cache;  // new pingroup user model, 1-20-97 VG
//extern spreadsheet_frame *spreadsheet_obj;

int get_snapage();
int get_grid_size();
int get_x_snap();
int get_y_snap();
//void advance_pintype ( dt_pin* to_pin );  // assign pintype
void advance_ppid ( dt_pin* to_pin );  // assign pintype
void advance_tester_channel ( dt_pin* to_pin );  // assign tc
void advance_pinname ( dt_pin* to_pin );  // assign pinname
void change_ppid_tc_pin ( Bgo* old_pin, Bgo* new_pin );  // main interface to naming PPID, TCs
void clip_active_area();
void set_graphics_scrollbars();
void manage_colorDialog();
void pingroups_open();
void manage_adapterboardDialog();
void manage_pininfoDialog();
void manage_pindisplayDialog();
void manage_textExtryDialog(); // LTXtr10200 Can not edit Adapterboard text.
void manage_alignmentgridDialog();
void manage_scaleDialog();
void manage_workspacesizeDialog();

void float_scale ( float value, int /* update_text */, int /* update_sb */ )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;

  double old_value = 0.0;
  sCOORD *xco = headx->get_coord();

  old_value = xco->sfX(); // current scale factor
  xco->setScaling( value, value);  // define scaling factors
  int step1 = get_grid_size();
  int step2 = get_grid_size();

  int new_tx = xco->tX(); // this bunch of code forces alinment of grid and objects at any scale
  int new_ty = xco->tY(); // ( ideally ) 5/22/90 VG
  if ( new_tx > 0 ) new_tx = ( new_tx / step1 ) * step1; // force alignment
  if ( new_ty > 0 ) new_ty = ( new_ty / step2 ) * step2; // force alignment
  xco->setViewportOrigin ( new_tx, new_ty); // viewport origin

  EVM_position_scrollbar (  graphicsVscrollBar, xco->tY(), False );
  EVM_position_scrollbar (  graphicsHscrollBar, xco->tX(), False );
  last_valid_scale = value;
}

void set_autofit()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;

  headx->autosize_display();
  set_graphics_scrollbars();
  headx->clear_window();
  headx->draw_list();
}

void zoom_to_origin () // callback from interface
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  xco->setViewportOrigin ( 0,0 ); // viewport origin
  EVM_position_scrollbar ( graphicsVscrollBar, 0, False );
  EVM_position_scrollbar ( graphicsHscrollBar, 0, False );
  headx->clear_window ( );
  headx->draw_list();
}

void zoom_to_last ()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  float_scale ( last_valid_scale, 1, 1 ); //  sb_scale_change(100);
  headx->clear_window ();
  headx->draw_list();
}

void zoom_to_scale1()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  float_scale ( 1.0, 1, 1 ); //  sb_scale_change(100);
  headx->clear_window ();
  headx->draw_list();
}

void zoom_out() // make things smaller
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  float current = xco->sfX(); // current scale factor
  current = current - ( current * 0.20 ); // make it 20% smaller
  if ( current < 0.04 ) current = 0.04;
  float_scale ( current, 1, 1 );
  headx->clear_window ();
  headx->draw_list();
}

void zoom_in() // make things larger ( i.e like the scale factor )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  float current = xco->sfX(); // current scale factor
  current = current + ( current * 0.20 ); // make it 20% larger
  if ( current > 1.0) current = 1.0;
  float_scale ( current, 1, 1 );
  headx->clear_window ();
  headx->draw_list();
}


void m3_raise_object() // move selected object to place in list
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  Bgo_sm *tmp = (Bgo_sm*)headx->get_selected_object();
  if ( tmp ) headx->p0_push ( tmp ); // finds and pops entry to top, update list, toc, SM
  headx->draw_list();
}

void m3_lower_object()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  Bgo_sm *tmp = (Bgo_sm*)headx->get_selected_object();
  if ( tmp ) headx->p0_pop ( tmp );   // finds and pushes entry to bottom, update list, toc, SM
  headx->draw_list();
}

void m3_remove_object()
{
  SharedMemory::lock shmLock;
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  Bgo_sm *tdel = (Bgo_sm*)headx->get_selected_object();
  if ( tdel )
    {
      int key = tdel->GetKey();  // get key to LB  back index
      Loadboard* lb =(Loadboard *)GraphicsFrame->getAB();
//       if ( key ==  -1 ) // error !!!
// 	{
// 	  tr_error_handler(EVERROR, DEVICE_TOOL, TR, "ERROR_1_STR", 0,__FILE__,__LINE__,
// 			   "Attempting to delete a BGO with key = -1" );
// 	}
//       else
      if ( key > -1 )
	{
	  if ( lb )
	    {
	      tdel->SetKey(-1);      // reset key so it dont try to write to LB anymore ...
	      tdel->EraseALL();    // blast away !!
	      headx->p0_delete ( tdel );
	      lb->DelBack(key);   // delete it from loadboard
	      //           TRANSFER_BGO = NULL; // stop the seging,  2-27-97 VG
          clear_transfer_bgo(); // stop seging AGAIN 78298 01-14-2004 MEM
	    }
	}
      headx->delete_selected_objects();
    }
}

void m3_remove_packagepin()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  dt_pin *tp = NULL;

  SharedMemory::lock shmLock;
  TR_DEBUG0 ( DEVICE_TOOL, BIT_15, 0, "m3_remove_packagepin()");
  tp = (dt_pin*) headx->get_selected_type (  BGO_DT_ROUND  ); // check for round pins
  if ( tp )
    {
      headx->DeletePinFromDrawnArr(tp);
      tp->remove_sm_pin (0); // remove sm instance before BGO is dumped !!
      headx->delete_selected_objects(); // dump bgos
    }
  tp = (dt_pin*) headx->get_selected_type (  BGO_DT_SQUARE  ); // check for square ones too !!!
  if ( tp )
    {
      headx->DeletePinFromDrawnArr(tp);
      tp->remove_sm_pin (0); // remove sm instance before BGO is dumped !!
      headx->delete_selected_objects(); // dump bgos
    }
  ///   TRANSFER_BGO = NULL; // stop the seging,  2-27-97 VG
  clear_transfer_bgo(); // stop seging AGAIN 78298 01-14-2004 MEM

  // LTXtr13815 The Pin spread sheet does not update number of pins as you add new pins.
  // handled in LTXtr13804 10-31-97 VG

  //    if ( XtIsManaged(pinMainWindow) )
  //      {
  //        TR_DEBUG0( DEVICE_TOOL, BIT_16, 0, "m3_remove_packagepin(), update SS " );
  //        spreadsheet_obj->regen_flat_loadpins( (Loadboard *) object_holder->get_object()  );
  //        spreadsheet_obj->clearWindow();
  //        char nbu[23];
  //        sprintf(nbu,"%d", spreadsheet_obj->num_loadpins());
  //        XmTextSetString(numpinsTextField, nbu);
  //        spreadsheet_obj->update();
  //        spreadsheet_obj->draw_list();
  //      }

  clip_active_area();
  // update_windows ( (int)sheet_list_low_window );
}

void m3_rotate_text_packagepin() // 3-13-94 VG
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  dt_pin *tp = NULL;
  PackagePin *lp = NULL;
  SharedMemory::lock shmLock;

  TR_DEBUG0 ( DEVICE_TOOL, BIT_15, 0, "m3_rotate_text_packagepin()");
  tp = (dt_pin*) headx->get_selected_type ( BGO_DT_ROUND ); // check for round pins
  if ( tp )
    {
      if ( tp->get_horz_text () )  // is horizontal, make vertical
	{
          tp->setType(BGO_DT_ROUND);
          tp->set_horz_text ( False );
          lp = tp->get_lp();
          if ( lp ) lp->PutShapeNumber( BGO_DT_ROUND  + 100 );
	}
      else
	{
          tp->setType(BGO_DT_ROUND);
          tp->set_horz_text ( True );
          lp = tp->get_lp();
          if ( lp ) lp->PutShapeNumber( BGO_DT_ROUND  );
	}
      tp->show ( 0,0,32000,32000 );
    }

  tp = (dt_pin*) headx->get_selected_type ( BGO_DT_SQUARE ); // check for square ones too !!!
  if ( tp )
    {
      if ( tp->get_horz_text () )
	{
          tp->setType(BGO_DT_SQUARE);
          tp->set_horz_text ( False );
          lp = tp->get_lp();
          if ( lp ) lp->PutShapeNumber( BGO_DT_SQUARE + 100 );
	}
      else
	{
          tp->setType(BGO_DT_SQUARE);
          tp->set_horz_text ( True );
          lp = tp->get_lp();
          if ( lp ) lp->PutShapeNumber( BGO_DT_SQUARE );
	}
      tp->show ( 0,0,32000,32000 );
    }
  // update_windows ( (int)sheet_list_low_window );
}


void set_graphics_scrollbars()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  int istep = 0, itick = 0;

  sCOORD *xco = headx->get_coord();
  if ( xco )
    {
      istep = (int)( (float)xco->vpH()/xco->sfX() );
      itick = (int)(istep /10);
      if ( itick < 1 ) itick = 1;
      EVM_configure_scrollbar (  graphicsVscrollBar,
				 xco->wsH(),         // max
				 istep,    // slider size of the scrollbar
				 itick,    // step size ( arrow clicked size )
				 istep );  // page increment size of scrollbar

      istep = (int)( (float)xco->vpW()/xco->sfY() );
      itick = (int)(istep /10);
      if ( itick < 1 ) itick = 1;
      EVM_configure_scrollbar (  graphicsHscrollBar,
				 xco->wsW()   ,         // max
				 istep ,  // slider size of the scrollbar
				 itick,   // step size ( arrow clicked size )
				 istep ); // page increment size of scrollbar
    }
}

void reset_expose_area()
{
  expose_1 = 32000;
  expose_2 = 32000;
  expose_3 = 0;
  expose_4 = 0; // reset (for collection of expose rectangles )
}

void redraw_expose ( node_list *headxy )
{
  if ( headxy)
    headxy -> redraw_list ( expose_1, expose_2, expose_3, expose_4 );
}

void make_big_rect (int x, int y, int width, int height ) // gets total area of exposures
{
  expose_1 = imin ( x, expose_1 );         expose_2 = imin ( y, expose_2 );
  expose_3 = imax ( x+width, expose_3 );   expose_4 = imax ( y+height, expose_4 );
}

void clip_active_area()
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  XRectangle expose3[1];
  expose3[0].x = 0;               expose3[0].y = 0;
  expose3[0].width = xco->vpW();   expose3[0].height = xco->vpH();
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(3), 0, 0, expose3, 1, Unsorted );
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(4), 0, 0, expose3, 1, Unsorted );
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, expose3, 1, Unsorted );
}


void deselect_last () // take care of the prevoiusly selected  object
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  Bgo_sm *tmp = (Bgo_sm*)headx->get_selected_object();
  if ( tmp ) tmp->EraseALL();
  headx->clear_select();
}

void cancel_magnifying_glass( int lx, int ly )  // recomputes rox,roy & returns to selected mode
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  int x1 =  xco->dX(lx);
  int y1 =  xco->dY(ly);   // viewport origin
  x1 = ( x1 /get_grid_size() ) * get_grid_size();
  y1 = ( y1 /get_grid_size() ) * get_grid_size();
  xco->setViewportOrigin ( x1, y1 );      // viewport origin
  xco->setScaling( push_sf, push_sf );    // restore scaling factors to last known scale.
  EVM_position_scrollbar (  graphicsVscrollBar,  xco->tY() / get_grid_size() , False );
  EVM_position_scrollbar (  graphicsHscrollBar,  xco->tX() / get_grid_size(), False );
  save_grid = 0;
  push_scrw = -1;
  push_scrh = -1;
  push_sf = 0.0;
  locating = 0;
  headx->clear_window();        // clears our favorite subwindows
  headx->draw_list();           // draw whole screen
}

void mag_xor ( int ctrx, int ctry ) // makes locator lines in magnify mode.....
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  int scxw = xco->sX( xco->vpW() ); // get scale viewport box size push_scrw;   // scale viewport box
  int scyw = xco->sY( xco->vpH() ); // push_scrh;
  // draw box that represents the normal size screen ...
  XDrawLine ( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx,      ctry,      ctrx+scxw, ctry ); // top
  XDrawLine ( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+scxw, ctry,      ctrx+scxw, ctry+scyw ); // left
  XDrawLine ( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+scxw, ctry+scyw, ctrx,      ctry+scyw ); // bottom
  XDrawLine ( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx,      ctry+scyw, ctrx,      ctry ); // right
  // add the other 4 lines ....
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+(scxw/2), ctry+scyw, ctrx+(scxw/2), xco->vpH()+100  );  //  draw vert line down   \/
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), 0, ctry+(scyw/2), ctrx, ctry+(scyw/2) );               //  draw horz line left  <---
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+scxw,     ctry+(scyw/2), xco->vpW(), ctry+(scyw/2) );  //  draw horz line right --->
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+(scxw/2), 0,         ctrx+(scxw/2), ctry );              //  draw vert line up     
    //    XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), ctrx+(scxw/2), ctry+scyw, ctrx+(scxw/2), 0 );  //  draw vert line down   
}

void locator_mode()  // dt locator mode initiator
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  float fxs = 0.0, fys = 0.0;

  sCOORD *xco = headx->get_coord();
  if ( locating == 1 ) return;  // dont re-enter if already locating ....
  //   save_grid = ishow_check->GetValue();
  //   if ( save_grid == -1 ) ishow_check->SetValue( 0 ); // shut off the grid, if on
  headx->clear_window ();  // clears our favorite subwindows
  locating = 1; // start locating !!
  push_scrw =  xco->sX( xco->vpW() );   // get scale viewport box size
  push_scrh =  xco->sY( xco->vpH() );
  push_sf = xco->sfX(); // save old scale factor -- assume both dims are scaled the same
  anchorX = xco->tX();  // save current position in viewport
  anchorY = xco->tY();
  fxs = scale_factor ( xco->vpW(), 0, xco->wsW() ); // recompute screen so the workspace
  fys = scale_factor ( xco->vpH(), 0, xco->wsH() ); // fits into the subwindow viewport.
  xco->setScaling( fxs, fys );            // define scaling factors
  xco->setViewportOrigin ( 0, 0 );        // viewport origin zeroed
  headx->draw_list();                     // draw whole screen
}

void pan_start ( int px, int py ) // makes locator lines in pan mode.....
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  XRectangle r[1];
  sCOORD *xco = headx->get_coord();
  r[0].x = 0;  r[0].y = 0;
  r[0].width = xco->vpW();
  r[0].height = xco->vpH();
  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, r, 1, Unsorted ); // update rubberband GC clipping area
  panX = px;
  panY = py;
  panning = True;
}

void pan_xor ( int ctrx, int ctry ) // makes locator lines in pan mode.....
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  if (panning == False ) return;
  if ( ctrx < 0 ) return;
  if ( ctry < 0 ) return;
  sCOORD *xco = headx->get_coord();
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), panX, panY, ctrx, panY );
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), panX, panY, panX, ctry );
  XDrawLine( gcm->get_display(), xco->swid, (GC)gcm->get_GC(5), panX, panY, ctrx, ctry );
}

void cancel_pan ( int px, int py ) // makes locator lines in pan mode.....
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  if ( panning == True )
    {
      sCOORD *xco = headx->get_coord();
      int x1 =0, y1 = 0;   // calculate difference between anchor and input values and pan viewport
      int ppx = px;
      int ppy = py;
      if ( px < 0 ) ppx = 0;
      if ( py < 0 ) ppy = 0;
      x1 = xco->dX( panX - ppx ) + xco->tX();
      y1 = xco->dY( panY - ppy ) + xco->tY();
      x1 = ( x1 / get_grid_size()) * get_grid_size();
      y1 = ( y1 / get_grid_size()) * get_grid_size();
      xco->setViewportOrigin ( x1, y1 );   // viewport origin
      TR_DEBUG2 ( DEVICE_TOOL, BIT_12, 0, "cancel_pan () real pixels = %d, %d ", x1, y1 );
      EVM_position_scrollbar (  graphicsVscrollBar,  xco->tY() / get_grid_size(), False );
      EVM_position_scrollbar (  graphicsHscrollBar,  xco->tX() / get_grid_size(), False );
      TR_DEBUG2 ( DEVICE_TOOL, BIT_12, 0, "cancel_pan() ended_up at  %d, %d",
		  ( xco->tX() / get_grid_size()), (xco->tY() / get_grid_size()) );
      panX = 0;
      panY = 0;
      headx->clear_window ();  // clears our favorite subwindows
      headx->draw_list();      // draw whole screen
    }
  panning = False;        // turn it off.
}

void grow_pin_area ( int x1, int y1, int x2, int y2 )  // gotten from PE
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  int x = 0, y = 0, ex = 0, ey = 0, mx = 0, my = 0, len = 0, tw = 0;
  int xs = 0, ys = 0, xe = 0, ye = 0, tx = 0, ty = 0;
  int grid = get_grid_size();
  int pin_size = 100; // pixels
  char buffer [20];
  sCOORD *xco = headx->get_coord();

  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x1, y1, x2, y1  ); // top
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x2, y1, x2, y2  ); // left
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x2, y2, x1, y2  ); // bottom
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x1, y2, x1, y1  ); // grow rect ...

  if ( x1 < x2 ) { x = x1; ex = x2; } else { x = x2; ex = x1; }
  if ( y1 < y2 ) { y = y1; ey = y2; } else { y = y2; ey = y1; }
  mx = (ex-x)/2+x;
  my = (ey-y)/2+y;

  x = xco->dTX ( x );   // convert to proper coord system
  y = xco->dTY ( y );
  ex = xco->dTX ( ex );
  ey = xco->dTY ( ey );

  xs = (  x / grid ) * grid; // snap anchor to minimum
  ys = (  y / grid ) * grid;
  xe = ( ex / grid ) * grid; // snap free to maximum
  ye = ( ey / grid ) * grid;
  if ( ex - xe > 0 ) xe += grid;  // snap up
  if ( ey - ye > 0 ) ye += grid;

  tx = (xe - xs) / grid;
  ty = (ye - ys) / grid;
  if ( tx == 0 ) tx++;
  if ( ty == 0 ) ty++;

  sprintf ( buffer, "%dx%d=%d", tx, ty, tx*ty );  // how many pins !
  len = strlen (buffer);

  tw = XTextWidth ( gcm->get_font(GCM_5), buffer, len ) / 2 ;  // get text width in pixels ...
  XDrawString ( gcm->get_display(), xco->swid, (GC)gcm->get_GC(GCM_5),
		mx-tw, my, buffer,len );
}

void pin_block ( int pin_shape, int x1, int y1, int x2, int y2, int grid ) // toggle pins at grid points
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;

  sCOORD *xco = headx->get_coord();
  int x = 0, y =0;
  Bgo *found = NULL;
  int xs = ( x1 / grid ) * grid;
  int ys = ( y1 / grid ) * grid; // "snap" seed point
  int xe = ( x2 / grid ) * grid;
  int ye = ( y2 / grid ) * grid;

  int has_deletes = 0; // have we deleted pins and need to reorder the LB ???
  SharedMemory::lock shmLock;

  for ( x = xs; x <= xe; x+=grid )
    {
      for (y = ys; y <= ye; y+= grid ) // do the matrix ...
	{
	  found = (Bgo*)headx->find_exact( x, y, 8/*pixels*/ ); // any takers ( + or - 4 pixels ) ???
	  if ( found ) // found something ...
	    {
	      if (( found->setType (BGO_QUERY) == BGO_DT_ROUND ) ||
		  ( found->setType (BGO_QUERY) == BGO_DT_SQUARE  ))  // the right kind - delete this pin
		{
		  dt_pin *tp = NULL;
		  tp = (dt_pin*) found; // recast
		  tp->remove_sm_pin (0); // remove sm instance before BGO is dumped !!
		  tp->setName("DELETE_ME");
		  tp->EraseALL(); //  -- is THIS what causes all the redraws ????? -- yes !!!
		  headx->named_object_actions("DELETE_ME", 3 ); // delete based on name
		  has_deletes++;
		}
	      else // not a pin, create one here !!
		{
		  headx->pin_factory( pin_shape, x, y, 0, 0 );
		  //                {
		  //                   char buffer[40];
		  //                   sprintf ( buffer, "have been created. (%d)", ev_max_pins );
		  //                   tr_error_handler(ERR_EVERROR,FLOW_TOOL,TR,"ERROR_2_STR",0,__FILE__,__LINE__,
		  // 		    "The maximum number of pins in this test program",
		  //                     buffer );
		  //                   update_windows ( sheet_list_low_window );
		  //                   return;
		  //                }
		}
	    }
	  else // nothing here create a pin
	    {
	      headx->pin_factory( pin_shape, x, y, 0, 0 );
	      //                {
	      //                   char buffer[40];
	      //                   sprintf ( buffer, "have been created. (%d)", ev_max_pins );
	      //                   tr_error_handler(ERR_EVERROR,FLOW_TOOL,TR,"ERROR_2_STR",0,__FILE__,__LINE__,
	      // 		    "The maximum number of pins in this test program",
	      //                     buffer );
	      //                   update_windows ( sheet_list_low_window );
	      //                   return;
	      //                }
	    }
	}
    }
  headx->draw_list( );  // is this needed?
  // LTXtr13815 The Pin spread sheet does not update number of pins as you add new pins.
  // handled in LTXtr13804 10-31-97 VG

  //     if ( XtIsManaged(pinMainWindow) )
  //       {
  // 	TR_DEBUG0( DEVICE_TOOL, BIT_16, 0, "pin_block(intx6) update spreadsheet " );
  // 	spreadsheet_obj->regen_flat_loadpins( (Loadboard *) object_holder->get_object()  );
  // 	if ( has_deletes > 0 ) spreadsheet_obj->clearWindow();
  // 	char nbu[23];
  // 	sprintf(nbu,"%d", spreadsheet_obj->num_loadpins());
  // 	XmTextSetString(numpinsTextField, nbu);
  // 	spreadsheet_obj->update();
  // 	spreadsheet_obj->draw_list();
  //       }

}


void pin_block_area ( int pin_style, int x1, int y1, int x2, int y2 )
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  TR_DEBUG5 ( DEVICE_TOOL, BIT_12, 0, "pin_block_area (%d, %d, %d, %d, %d, %d)",
	      pin_style, x1, y1, x2, y2 );
  int x = 0,y = 0,ex = 0,ey = 0;
  sCOORD *xco = headx->get_coord();

  if ( x1 < x2 )
    {
      x = x1;
      ex = x2;
    }
  else
    {
      x = x2;
      ex = x1;
    }

  if ( y1 < y2 )
    {
      y = y1;
      ey = y2;
    }
  else
    {
      y = y2;             // compute new origin
      ey = y1;
    }

  x = xco->dTX ( x );
  y = xco->dTY ( y );
  ex = xco->dTX ( ex );
  ey = xco->dTY ( ey );   // convert to proper coord system

  int grid = get_grid_size();    // look at grid size, snap percentage if  size is < 100 set to 120
  int snap = get_snapage();

  if ( grid < 100 /*pixels*/ )
    {
      if ( snap == 4 ) // snap at 200%
	{
	  if ( (grid * 2) > 100 )  // enough room !!!
	    {
	      pin_block ( pin_style, x, y, ex, ey, grid * 2); // pinstyle 1=round, 2=square
	    }
	}
    }
  else // grid > 100, put at grid points
    {
      pin_block ( pin_style, x, y, ex, ey, grid);
    }
}

void grow_select_area ( int x1, int y1, int x2, int y2 )  // gotten from PE
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  sCOORD *xco = headx->get_coord();
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x1, y1, x2, y1  ); // top   -- GCS[5] is the XOR GC
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x2, y1, x2, y2  ); // left
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x2, y2, x1, y2  ); // bottom
  XDrawLine ( gcm->get_display(), xco->swid,(GC)gcm->get_GC(5), x1, y2, x1, y1  ); // grow rect ...
}

void set_select_area (int x1, int y1, int x2, int y2 ) // From PE
{
  if ( GraphicsFrame == NULL ) return;
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return;
  TR_DEBUG4 ( DEVICE_TOOL, BIT_12, 0, "set_select_area (%d, %d, %d, %d)",
	      x1, y1, x2, y2 ); // From PE
  sCOORD *xco = headx->get_coord();
  int x = 0,y = 0,ex = 0,ey = 0;
  if ( x1 < x2 )
    {
      x = x1;  ex = x2;
    }
  else
    {
      x = x2;  ex = x1;
    }
  if ( y1 < y2 )
    {
      y = y1;  ey = y2;
    }
  else
    {
      y = y2;   ey = y1;
    }
  x = xco->dTX ( x );
  y = xco->dTY ( y );
  ex = xco->dTX ( ex );
  ey = xco->dTY ( ey );   // convert to proper coord system
  headx->select_screen ( x, y, ex, ey, 0, 0 );  // select ANYthing....
  headx->redraw_list ( 0, 0, xco->vpW(), xco->vpH(),  0); // or else
}


int get_snapage() { return ( snap_select ); }
void set_grid_size ( int value ) { grid_size = value; }
int get_grid_size() { return ( grid_size ); }
int get_x_snap()
{
  if ( GraphicsFrame == NULL ) return (1);
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return (1);
  int zz = 0;
  sCOORD *xco = headx->get_coord();
  if ( ( zz = xco->sX( snap_size )) > 0 ) return (zz);
  else return (1);
}

int get_y_snap()
{
  if ( GraphicsFrame == NULL ) return (1);
  node_list *headx =  GraphicsFrame->get_head();
  if (headx == NULL ) return (1);
  int zz = 0;
  sCOORD *xco = headx->get_coord();
  if ( ( zz = xco->sY( snap_size )) > 0 ) return (zz);
  else return (1);
}


void do_creat_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "do_creat_menu(%d) ", number );
  switch ( number )
    {
    case 2: locator_mode(); break; // locator
    case 3: zoom_to_origin(); break; // move to 0.0
    case 4: zoom_in(); break; // zoom in
    case 5: zoom_out(); break; // zoom out
    case 6: zoom_to_scale1(); break; // zoom to scale 1
    case 7: zoom_to_last();  break; // zoom to last scale
    case 8: manage_alignmentgridDialog(); break;
    case 9: manage_workspacesizeDialog(); break;
    case 10: manage_scaleDialog(); break;
    case 11: set_autofit(); break; // autofit
    default:
      break;
    }
}

void do_wrgo_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "do_wrgo_menu(%d) ", number );
  switch ( number )
    {
    case 2: m3_raise_object(); break; // raise
    case 3: m3_lower_object(); break; // lower
    case 4: m3_remove_object(); break; // delete
    case 5: manage_colorDialog(); break; // recolor...
    case 6: manage_textExtryDialog (); break; // LTXtr10200 enter text...
    default:
      break;
    }
}

void do_lpin_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "do_lpin_menu(%d) ", number );
  switch ( number )
    {
    case 2: m3_remove_packagepin(); break; // delete
    case 3: m3_rotate_text_packagepin(); break; // rotate text
    default : break;
    }
}

void do_vomlog_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "do_vomlog_menu(%d) ", number );
  switch ( number )
    {
    case 2: manage_pindisplayDialog(); break; // display...
    case 3: locator_mode(); break; // locator
    case 4: zoom_to_origin(); break; // move to 0.0
    case 5: zoom_in(); break; // zoom in
    case 6: zoom_out(); break; // zoom out
    case 7: zoom_to_scale1(); break; // zoom to scale 1
    case 8: set_autofit(); break; // autofit
    case 9: break; //exit
    default:
      break;
    }
}

void do_sec_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
  TR_DEBUG1( DEVICE_TOOL, BIT_3, 0, "do_sec_menu(%d) ", number );
  switch ( number )
    {
    case 2: break; // delete pinname
    default : break;
    }
}

