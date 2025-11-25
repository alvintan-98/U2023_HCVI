////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 5-14-93 VG

#define CELL_AREA 100
#define CELL_EXTENT 90
#define DEFAULT_NUM_DIE 21

#ifndef _wafer_list_hxx_
#include <wlist.hxx>
#endif
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include <TestProg.hxx>


extern Gcm *gcm;

int getSoftBinColorIndex ( int softbin_numer );  //r5.6.LTXtr05168,  5-8-96 VG
void set_message_text ( const char* string );



//  #    #     #    #####    #####  #    #    ##    #               #    #  #####
//  #    #     #    #    #     #    #    #   #  #   #               #    #  #    #
//  #    #     #    #    #     #    #    #  #    #  #               #    #  #    #
//  #    #     #    #####      #    #    #  ######  #               # ## #  #####
//   #  #      #    #   #      #    #    #  #    #  #               ##  ##  #
//    ##       #    #    #     #     ####   #    #  ###### #######  #    #  #

virtual_wp::virtual_wp () :  
  iXCoord(-1),
  iYCoord(-1),
  iSWBin(-2), // setup no test color
  iHWBin(-1),
  iSerialN(0),
  iSite ((ev_SiteNumber)1),
  iRetestFlag ((boolean)0 ),
  iState (EV_WaferPass),
  ireal_point(NULL), 
  idirty(100)
{ 
}

virtual_wp::~virtual_wp ()
{
  ireal_point = NULL;
}
  
void virtual_wp::debugdump()
{
  fprintf ( stderr, "virtual_wp 0x%tX, real = 0x%tX, x=%d, y%d, ", 
	    reinterpret_cast<uintptr_t>(this), reinterpret_cast<uintptr_t>(ireal_point),  // 32_to_64_porting
		iXCoord, iYCoord);
  fprintf ( stderr, "swbin=%d,hwbin=%d,Sn=%u,site=%d,", iSWBin,iHWBin,iSerialN,iSite );
  fprintf ( stderr, "retest=%d,state=%d,dirty=%d\n", iRetestFlag, (int)iState, idirty );
  
}


void virtual_wp::set_dirty (int value )
{
  idirty += value; // add them up so we know HOW dirty
}

void virtual_wp::reset_dirty()
{
  idirty = 0;
}


int virtual_wp::get_xcoord() { return iXCoord; }
int virtual_wp::get_ycoord() { return iYCoord; }
int virtual_wp::get_swbin() { return iSWBin; }
int virtual_wp::get_hwbin() { return iHWBin; }
int virtual_wp::get_dirty() { return idirty; }
unsigned virtual_wp::get_serial() { return iSerialN; }
ev_SiteNumber virtual_wp::get_site() { return iSite; }
ev_wfr_TestState virtual_wp::get_state() { return iState; }
EVW_WaferPoint *virtual_wp::get_wp() { return ireal_point; }
 
void virtual_wp::init_from_wp ( EVW_WaferPoint *real_pt )
{
  ireal_point = real_pt;
  set_dirty(0);
  if (ireal_point)
    {
      SharedMemory::lock shmLock; // get semaphore
      iXCoord = ireal_point->GetXCoord ();
      iYCoord = ireal_point->GetYCoord ();
      iSWBin = ireal_point->GetSWBin ();
      iHWBin = ireal_point->GetHWBin ();
      iSerialN = ireal_point->GetSerialN ();
      iState = ireal_point->GetState ();
      iSite = ireal_point->GetSite ();
      iRetestFlag = ireal_point->GetRetestFlag();
      set_dirty(9);
    }
}





//  #    #     #    #####    #####  #    #    ##    #               #    #    ##
//  #    #     #    #    #     #    #    #   #  #   #               #    #   #  #
//  #    #     #    #    #     #    #    #  #    #  #               #    #  #    #
//  #    #     #    #####      #    #    #  ######  #               # ## #  ######
//   #  #      #    #   #      #    #    #  #    #  #               ##  ##  #    #
//    ##       #    #    #     #     ####   #    #  ###### #######  #    #  #    #

virtual_wafer::virtual_wafer()
  :
  pointer_base(),
  last_add(0),
  loco_wd(NULL),
  view1(NULL),
  view2(NULL),
  total_die(0),
  xcoords(),
  ycoords(),
  last_hi(0),
  last_lo(0)
{
  int nn=0;
  for (nn=0; nn<ev_MaxSite+1; nn++)
    sel_sites[nn] = 0;
  set_grow_size ( 1024 ); // sets grow_by sizing
}

void virtual_wafer::debugdump() 
{
  int nn = 0;
  virtual_wp* vwp = NULL;
  fprintf ( stderr,"virtual_wafer=0x%tX, real=0x%tX\n", reinterpret_cast<uintptr_t>(this), reinterpret_cast<uintptr_t>(loco_wd) ); // 32_to_64_porting
  fprintf ( stderr,"num points = %d\n", num() );
  for ( nn=0; nn<num(); nn++ )
    {
      fprintf ( stderr, "vpt[%d]=  ", nn );
      vwp = get_vpoint (nn);
      if (vwp)
	{
	  vwp->debugdump();
	}
      else  fprintf ( stderr, "NULL\n" );
    } 
}

virtual_wp* virtual_wafer::alloc_node()
{
  return new virtual_wp;
}

void virtual_wafer::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      virtual_wp* temp = (virtual_wp*) get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

virtual_wafer::~virtual_wafer()
{
  int ii=0;
  for (ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  loco_wd = NULL;
}

void virtual_wafer::register_view1 ( waferView *yav1 )
{ 
  view1 = yav1; 
}

void virtual_wafer::register_view2 ( resultSheet *yav2 ) 
{
  view2 = yav2; 
}

void virtual_wafer::Zap()
{
  int ii=0;
  for ( ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
  last_add = 0;
}

int virtual_wafer::num() 
{
  return get_last()+1; 
}

void virtual_wafer::set_wd( EVO_WaferDescriptor *value )
{
  total_die = 0;    // how many die encountered
  loco_wd = value; 
  if (loco_wd) // sync up to conditions 
    {
      Zap();
      SharedMemory::lock shmLock;
      int nn=0;
      for (nn=1; nn<ev_MaxSite+1; nn++ )
	{
	  if ( EV_CURTP->GetSelectedSites().IsSiteSet(nn) )
	    {
	      xcoords[nn] = EV_CURTP->GetWaferXCoord(nn); // get per site coords 124307
	      ycoords[nn] = EV_CURTP->GetWaferYCoord(nn);
	      sel_sites[nn] = 1;
	    }
	  else 
	    {
	      xcoords[nn] = ev_NoWaferCoord; // default coords
	      ycoords[nn] = ev_NoWaferCoord; 
	      sel_sites[nn] = 0;
	    }
	}
      
      EVW_WaferPoint *PointArr = loco_wd->GetPoints ();
      int points = loco_wd->GetNumPoints(); 
      int ii= 0, xx = 0, yy = 0;

      total_die = loco_wd->GetNumTested ();
      unsigned int sn = 0;
      for (nn= 0; nn<points; nn++)
	{
	  result_point ( &PointArr[nn] );
	  sn = PointArr[nn].GetSerialN();
	  if ( sn > last_hi) 
	    {
	      last_lo = last_hi;
	      last_hi = sn;
 	    } 
 	}
    }
}

EVO_WaferDescriptor * virtual_wafer::get_wd() { return loco_wd; }
int virtual_wafer::get_total_die() { return total_die; }

int virtual_wafer::selsite ( int value )
{
  if ( value >=1 && value < ev_MaxSite+1 )
    return sel_sites[value];
  return 0;
}


/// START OF TEST
void virtual_wafer::sot_action()  // client messages
{
  if(view2) view2->go_in_progress();
  // result_view->RedrawAll(); // too spammy
  // if (view1) view1->start_of_test_action();
}


//#define OLD_LEGACY_WAY 1

// END OF TEST
void virtual_wafer::eot_action( int skip_draw ) 
{
  if (loco_wd)
    {
      SharedMemory::lock shmLock;
      int nn=0; 
      for (nn=1; nn<ev_MaxSite+1; nn++ )  // find out what sites are valid to check
	{
 	  if ( EV_CURTP->GetSelectedSites().IsSiteSet(nn) ) 
	    {
	      xcoords[nn] = EV_CURTP->GetWaferXCoord(nn); // get per site coords 124307
	      ycoords[nn] = EV_CURTP->GetWaferYCoord(nn);
	    }
	  else
	    { 
	      xcoords[nn] = ev_NoWaferCoord; // default coords
	      ycoords[nn] = ev_NoWaferCoord; 
	    }
	}

      total_die = loco_wd->GetNumTested ();
      ev_multi_int32 ran = loco_wd->GetRunPoints();
      unsigned int sn = 0;
      for (nn=1; nn<ev_MaxSite+1; nn++ )  // find out what sites are valid to check
	{
	  if ( EV_CURTP->GetSelectedSites().IsSiteSet(nn) ) 
	    {
	      sel_sites[nn] = 1;
	      EVW_WaferPoint *wpx = loco_wd->GetRunPoint(nn);
	      result_point ( wpx ); // transfer its values into the virtual wpoint system	      
	      if( wpx ) sn = wpx->GetSerialN();
	      if ( sn > last_hi) 
		{
		  last_lo = last_hi;
		  last_hi = sn;
		} 
	      
// 	      fprintf ( stderr, "Tested[%d] serial number %d lasts = %d..%d  %s\n", 
// 			ran[nn], sn, last_lo, last_hi, (last_hi-last_lo > 1) ? "BAD" : " " );

	      if ( last_hi-last_lo > 1)
		{
		  // go back and get the previous indexes and process them
 		  int n3 = ran[nn]; 
		  if ( n3 > 0 )
		    {
		      int n2 =0;
		      for ( n2 = 0; n2 < (last_hi-last_lo); n2++ )
			{
			  result_point ( loco_wd->GetPoint(n3-n2) );  
// 		      fprintf ( stderr, "FiX0red [%d]   *************** \n", n3-n2 );
			}
 		    }
		}
	    }
	  else
	    {
	      sel_sites[nn] = 0;
	    }
	}
    }
  
  if( view2 && !skip_draw)  // either draw all the dirty bgos or let them collect for deferred drawing
    { 
      view2->done_with_test();
      view2->RedrawAll();
    }

  if (view1 && !skip_draw) 
    view1->end_of_test_action();

}

// START OF WAFER
void virtual_wafer::sow_action() // start of wafer
{
  last_hi=0;
  last_lo =0;
  total_die = 0;
   if (loco_wd) // sync up to conditions 
    {
      SharedMemory::lock shmLock;
      int nn=0;
      for (nn=1; nn<ev_MaxSite+1; nn++ )
	{
 	  if ( EV_CURTP->GetSelectedSites().IsSiteSet(nn) ) 
	    {
	      xcoords[nn] = EV_CURTP->GetWaferXCoord(nn); // get per site coords 124307
	      ycoords[nn] = EV_CURTP->GetWaferYCoord(nn);
	      sel_sites[nn] = 1;
	    }
	  else
	    { 
	      xcoords[nn] = ev_NoWaferCoord; // default coords
	      ycoords[nn] = ev_NoWaferCoord; 
	      sel_sites[nn] = 0;
	    }
	}
      Zap(); //wipe database
      
      EVW_WaferPoint *PointArr = loco_wd->GetPoints ();
      int points = loco_wd->GetNumPoints();
      total_die = loco_wd->GetNumTested ();
      unsigned int sn = 0;
      for (nn= 0; nn<points; nn++)
	{
	  result_point ( &PointArr[nn] );
	  sn = PointArr[nn].GetSerialN();
	  if ( sn > last_hi)
	    {
	      last_lo = last_hi; 
	      last_hi = sn;
 	    } 
	}

      if ( view1 ) // redo view one, since the virtual_wps have new pointers
	{
	  view1->start_of_wafer_action(); 
	}
    }
   
 }

// END OF WAFER
void virtual_wafer::eow_action()
{
  if ( view1 )
    {
      if ( view1->get_ui_status() == True ) // ui is ( partly ) off screen
	{
	  set_message_text ( "Part of the wafer was not visible, display offsets adjusted." );
	  EVO_WaferDescriptor *current_obj = get_wd(); 
	  if ( current_obj )
	    {
	      current_obj->XPosition1stDie( view1->get_xdie_offset() );
	      current_obj->YPosition1stDie( view1->get_ydie_offset() );
	    }
	}
    }
}


virtual_wp* virtual_wafer::get_vpoint (int xx, int yy ) // service  
{
  virtual_wp* vwpt = NULL;
  for ( int nn=0; nn<void_ptr_length; nn++ )
    {
      vwpt = (virtual_wp*) get_index ( nn );
      if (vwpt && vwpt->check_coord (xx, yy) )
	return vwpt;
    } 
  return NULL;
}

virtual_wp* virtual_wafer::get_vpoint ( int nn ) // service  
{
  return (virtual_wp*)get_index ( nn );
}

virtual_wp* virtual_wafer::get_vpoint (EVW_WaferPoint *awp ) // service  
{
  virtual_wp* vwpt = NULL;
  for ( int nn=0; nn<void_ptr_length; nn++ )
    {
      vwpt = (virtual_wp*)get_index ( nn );
      if (vwpt && vwpt->get_wp() == awp )
	return vwpt;
    } 
  return NULL;
} 

int virtual_wafer::result_point ( EVW_WaferPoint *awp )  // find or create vpoint for this result
{
  virtual_wp *found = get_vpoint ( awp );
  if ( found == NULL )
    {
      found = (virtual_wp *)alloc_node();
      found->init_from_wp (awp);
      insert_index ( num(), (void *)found );
      calculate_internals();
    }
  else found->init_from_wp (awp);

  if (awp) return 0;
  
  return -1;
}


//                                         #     #
// #     #    ##    ######  ######  #####  #     #     #    ######  #    #
// #  #  #   #  #   #       #       #    # #     #     #    #       #    #
// #  #  #  #    #  #####   #####   #    # #     #     #    #####   #    #
// #  #  #  ######  #       #       #####   #   #      #    #       # ## #
// #  #  #  #    #  #       #       #   #    # #       #    #       ##  ##
//  ## ##   #    #  #       ######  #    #    #        #    ######  #    #



wafer_bgo* waferView::alloc_node ()
{
  return ( new wafer_bgo( local_coord,local_gcm ) );  // we dont do this 
}

void waferView::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      wafer_bgo* temp = ( wafer_bgo*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

waferView::waferView( Gcm *gcm_ptr, Widget drawing, Widget sbh, Widget sbv )
  : pointer_base (),
    local_gcm(gcm_ptr),
    local_coord(NULL),
    vsb(sbv),
    hsb(sbh),
    da(drawing),
    result_display(0),
    wdiam(DEFAULT_NUM_DIE),
    diew(1.0),
    dieh(1.0),
    use_scale(0.25), // LTXtr06043 default scaling is not accetable for production, 5-8-96 VG
    autoscale_display(True),
    xcell_off(0),  // enVision coords  5-26-94 VG
    ycell_off(0),
    origin_x(0),  // user coords 3-8-95 VG
    origin_y(0),
    delta_x(1), // user coord, x goes right
    delta_y(1), // user coord, y goes down
    num_x_die(DEFAULT_NUM_DIE),
    num_y_die(DEFAULT_NUM_DIE), 
    ui_negative_flag(False),
    loco_wd(NULL),
    last_serial (0)
{
  set_grow_size (512); // sets grow_by sizing
  
  local_coord = new sCOORD();  // used for BGO creation
  local_coord->setSwid ( XtWindow(da) );
  local_coord->setViewportExtents ( 400, 400 );
  local_coord->setLimits ( 0, 0, CELL_AREA * (num_x_die+2), CELL_AREA * (num_y_die+2) );
} 

waferView::~waferView()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  last_add = 0;
  if( local_coord ) delete local_coord;
  local_coord = NULL;
  loco_wd = NULL;
}

void waferView::Zap()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
  calculate_internals();
}

wafer_bgo* waferView::get_wafer_bgo( int nn )
{ 
  if ( nn >= 0 && nn < void_ptr_length )
    {
      return (( wafer_bgo*)void_ptr[nn] );
    }
  return ( ( wafer_bgo*)NULL );
}

wafer_bgo* waferView::get_die ( int xcell, int ycell ) 
{ 
  int nn = 0;
  wafer_bgo *wbgo = NULL;
  for (nn = 0; nn < void_ptr_length; nn++ )
    {
      wbgo = ( wafer_bgo*)void_ptr[nn];
      if ( wbgo )
	if ( wbgo->lookup_wafer(xcell, ycell ) )
	  return (( wafer_bgo*)void_ptr[nn] );
    }
  return ( ( wafer_bgo*)NULL );
}

int waferView::num() 
{
  return get_last()+1;
}


void waferView::set_vwm ( virtual_wafer *wmx )
{
  // fprintf ( stderr, "waferView::set_vwm (0x%X) %s:%d \n", wmx, __FILE__, __LINE__  );
  loco_wd = wmx; //sync up with contents of the virtual_wafer
  Zap();
  if (loco_wd)
    {
      int nn = 0;
      wafer_bgo* bgo = NULL;
      virtual_wp *vwpx = NULL;
      for ( nn=0; nn<loco_wd->num(); nn++ )
	{
	  
	  vwpx = loco_wd->get_vpoint(nn);
	  if (vwpx)
	    {
	      bgo = alloc_node();
	      if (bgo)
		{
		  bgo->set_vwp ( vwpx );
		  bgo->setName ( get_wptext ( vwpx, result_display ) );
		  bgo->setColors( getSoftBinColorIndex ( get_wpswbin(vwpx)), -1 );
		  ///bgo->show();
		  insert_index ( num(), (void *)bgo );
		  calculate_internals();
		}
 	    }
	}
      revisualize_wafer();
      ///loco_wd->debugdump();
    }  
}


int waferView::get_wpswbin (virtual_wp *vwpx )
{
  if (vwpx)
    {
      if ( vwpx->get_dirty() > 0 )  // 148302 cache is out of date,
	{                           // use source data 
	  EVW_WaferPoint *wpx = vwpx->get_wp(); 
	  if (wpx)
	    return wpx->GetSWBin();
	}
      else
	return vwpx->get_swbin(); // use cache
    }
  return -1;
}

const char *waferView::get_wptext ( virtual_wp *vwpx, int dmode ) 
{
  static char wptext[32];
  if (vwpx)
    {
      if ( vwpx->get_dirty() > 0 )  // 148302 cache is out of date
	{                          // use source data 
	  EVW_WaferPoint *wpx = vwpx->get_wp(); 
	  if (wpx)
	    {
	      switch (dmode)
		{
		case DISPLAY_TEST_RESULTS :
		  if (wpx->GetState() == EV_WaferPass ) return "P";
		  else if (wpx->GetState() == EV_WaferFail ) return "F";
		  break;
		case DISPLAY_TEST_SOFTBIN :
		  if ( wpx->GetState () != EV_WaferNotest )
		    {
		      sprintf ( wptext, "%d", wpx->GetSWBin() );
		      return (char *) wptext;
		    }
		  break;
		case DISPLAY_TEST_HARDBIN :
		  if ( wpx->GetState () != EV_WaferNotest )
		    {
		      sprintf ( wptext, "%d", wpx->GetHWBin() );
		      return (char *) wptext;
		    } 
		  break;
		case DISPLAY_TEST_SERIALN :
		  if ( wpx->GetState () != EV_WaferNotest )
		    {
		      sprintf ( wptext, "%d", wpx->GetSerialN() );
		      return (char *) wptext;
		    }
		case DISPLAY_TEST_SITE :
		  if ( wpx->GetState () != EV_WaferNotest )
		    {
		      sprintf ( wptext, "%d", wpx->GetSite() );
		      return (char *) wptext;
		    }
		  break;
		default :
		  return NULL;
		}
	    }
	}
      else // get it from cached data
	{
	  switch (dmode)
	    {
	    case DISPLAY_TEST_RESULTS :
	      if ( vwpx->get_state() == EV_WaferPass ) return "P";
	      else if ( vwpx->get_state() == EV_WaferFail ) return "F";
	      break;
	    case DISPLAY_TEST_SOFTBIN :
	      if ( vwpx->get_state() != EV_WaferNotest )
		{
		  sprintf ( wptext, "%d",  vwpx->get_swbin() );
		  return (char *) wptext;
		}
	      break;
	    case DISPLAY_TEST_HARDBIN :
	      if (  vwpx->get_state() != EV_WaferNotest )
		{
		  sprintf ( wptext, "%d", vwpx->get_hwbin() );
		  return (char *) wptext;
		} 
	      break;
	    case DISPLAY_TEST_SERIALN :
	      if (  vwpx->get_state()  != EV_WaferNotest )
		{
		  sprintf ( wptext, "%d", vwpx->get_serial() );
		  return (char *) wptext;
		}
	      break;
	    case DISPLAY_TEST_SITE :
	      if (  vwpx->get_state() != EV_WaferNotest )
		{
		  sprintf ( wptext, "%d", vwpx->get_site() );
		  return (char *) wptext;
		}
	      break;
	    default :
	      return NULL;
	      break;
	    }
	}
    }
  return NULL;
}

int waferView::get_xdie_offset() { return (xcell_off); }  // 3-10-95 VG
int waferView::get_ydie_offset() { return (ycell_off); }  // 3-10-95 VG
float waferView::get_wm_scale() { return ( use_scale ); } 
sCOORD *waferView::get_coord() { return local_coord; }
Widget waferView::get_vsb() { return vsb; }
Widget waferView::get_hsb() { return hsb; }
int waferView::get_num_xdie() { return (num_x_die); }
int waferView::get_num_ydie() { return (num_y_die); }
void waferView::set_display_xdelta( int value ) {  delta_x = value; } // 3-8-95 VG
void waferView::set_display_ydelta ( int value ) {  delta_y = value; }// 3-8-95 VG
void waferView::set_diameter ( double wdiameter ) {  wdiam = wdiameter; }


// simple list replacement function
void waferView::draw_list( int only_changed ) 
{
  // fprintf ( stderr, "waferView::draw_list(%s) %s:%d %d bgos\n", only_changed?"True":"False", __FILE__, __LINE__, num() );
  int nn = 0, vmax = 0;
  wafer_bgo *bgo = NULL;
  virtual_wp *vwp = NULL;
  
  if ( only_changed )
    {
      // SPR 124536 2009-02-06 MEM added check for loco_wd not being NULL
      if (loco_wd)
      {
        vmax = loco_wd->num();
        for( nn=0; nn<vmax; nn++ ) // loop thru virtual points for dirties
        {
          vwp = loco_wd->get_vpoint(nn);
          if( vwp )
          {
            if( vwp->get_dirty() )
            {
              bgo = obtain_waferbgo ( vwp );
              if(bgo)
              {
                bgo->setColors( getSoftBinColorIndex ( get_wpswbin(vwp) ), -1 );
                bgo->setName ( (char*)get_wptext ( vwp, result_display ) );
                bgo->setWCXY( user_x_to_display ( bgo->get_wafer_x() ), 
                              user_y_to_display ( bgo->get_wafer_y() ) );
                bgo->show(); 
              }
              vwp->reset_dirty();
            }
          }
  	    }
      }
    }
  else // draw the whole wafer
    {
      for ( nn=0; nn<num(); nn++ )
	{
	  bgo = get_wafer_bgo(nn);
	  if (bgo)
	    bgo->show(); 
	}
    }
}

void waferView::change_display_mode( int mode )
{
  TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::set_result_display(%d)", mode );
  //  int wx, wy;
  result_display = mode;
  
  int nn =0;
  wafer_bgo *bgo = NULL;
  for ( nn=0; nn<num(); nn++ )
    {
      bgo = get_wafer_bgo(nn);
      if (bgo)
	{
	  bgo->setColors( getSoftBinColorIndex ( get_wpswbin(bgo->get_vwp()) ), -1 );
	  bgo->setName ( get_wptext ( bgo->get_vwp(), result_display ) );
  	  bgo->show(); 
	}
    }
}

void waferView::set_scale ( float value ) // 5-10-94 VG
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::set_scale ( %3.2f )", value );
    use_scale = value;
    if ( !autoscale_display )
    {
        local_coord->setScaling( use_scale, use_scale );    // define scaling factors 
        local_coord->clearWindow( local_gcm->get_display() );
        draw_list();
    }
}

void waferView::set_autoscale ( int value )
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView:: set_autoscale ( %d )", value );
    autoscale_display = value;
    if ( value )
        autoscale();
    else 
    {
        local_coord->setScaling( use_scale, use_scale );    // define scaling factors 
        local_coord->clearWindow( local_gcm->get_display() );
        draw_list();
    }
    scale_scrollbars ();
}

void waferView::scroll_x ( int position ) // 5-9-94 VG
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::scroll_x (%d)", position );
    local_coord->setViewportOrigin ( -1, position ); 
    local_coord->clearWindow( local_gcm->get_display() );
    draw_list();
}

void waferView::scroll_y ( int position )
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::scroll_y (%d)", position );
    local_coord->setViewportOrigin ( position, -1  ); 
    local_coord->clearWindow( local_gcm->get_display() );
    draw_list();
}

void waferView::scale_scrollbars ()
{
    TR_DEBUG0 ( LWF_TOOL, BIT_6, 0, "waferView::scale_scrollbars ()" );
    if ( autoscale_display )
    {
        local_coord->setViewportOrigin ( 0, 0 ); 
        EVM_position_scrollbar ( get_vsb(), 0, False );
        EVM_configure_scrollbar ( get_vsb(), 1, 1, 1, 1  );
        EVM_position_scrollbar ( get_hsb(), 0, False );
        EVM_configure_scrollbar ( get_hsb(), 1, 1, 1, 1  );
    }  
    else
    {
        EVM_configure_scrollbar ( get_vsb(), local_coord->wsH(), 
                                  local_coord->vpH(), local_coord->vpH()/10, local_coord->vpH() );
        EVM_configure_scrollbar ( get_hsb(),  local_coord->wsW(), 
                                  local_coord->vpW(), local_coord->vpW()/10, local_coord->vpW() );
    }  
}

void waferView::autoscale ()
{
    TR_DEBUG0 ( LWF_TOOL, BIT_6, 0, "waferView::autoscale ()" );
    int xdim = get_num_xdie(), ydim=get_num_ydie();               
    float xscale=0.0, yscale=0.0;

    if ( autoscale_display )
    {
        xscale = local_coord->vpW() / float(xdim*CELL_AREA); 
        yscale = local_coord->vpH() / float(ydim*CELL_AREA); 

        if ( xscale < yscale )
        {
            if ( xscale < 0.05 ) xscale = 0.05; // spr.534 9-21-92 VG
            if ( xscale > 1.0 ) xscale = 1.0;
            local_coord->setViewportOrigin ( 0,0  ); 
            local_coord->setScaling( xscale, xscale );    // define scaling factors 
        } 
        else 
        {
            if ( yscale < 0.05 ) yscale = 0.05; // spr.534 9-21-92 VG
            if ( yscale > 1.0 ) yscale = 1.0;
            local_coord->setScaling( yscale, yscale );    // define scaling factors 
        }
        local_coord->setViewportOrigin ( 0,0  ); 
        local_coord->clearWindow( local_gcm->get_display() );
        EVM_position_scrollbar ( get_hsb(), 0, False );
        EVM_position_scrollbar ( get_vsb(), 0, False );
        draw_list();
    }
}


wafer_bgo* waferView::obtain_waferbgo ( virtual_wp *xvwp )
{
  int nn = 0;
  wafer_bgo *bgo = NULL;
  for ( nn=0; nn<num(); nn++ )
    {
      bgo = get_wafer_bgo(nn);
      if (bgo)
	if ( bgo->get_vwp() == xvwp )
	  return ( bgo ); 
    }
  
  bgo = alloc_node();
  if (bgo)
    {
      bgo->set_vwp ( xvwp );
      insert_index ( num(), (void *)bgo );
      calculate_internals();
    }

  return bgo;
}

int waferView::user_x_to_display( int user_x )
{
   int txfx = origin_x - xcell_off; 
   int real_x = ( user_x * delta_x ) - txfx;  // calc enVision coord
   int ui_x = real_x * CELL_AREA; // calc ui location
   TR_DEBUG4 ( LWF_TOOL, BIT_7, 0,
               "waferView::user_x_to_display(%d) txfx = %d, real_x = %d, ui_x = %d ",
               user_x, txfx, real_x, ui_x );
   if ( ui_x < 0 )
   {
       ui_negative_flag = False;
       local_neg_flag = xcell_off; // 3-13-95 VG
       if ( real_x < 0 ) xcell_off -= real_x;   // adjust LTX offsets to make it positive, and revis 
       TR_DEBUG3 ( LWF_TOOL, BIT_7, 0,
 "******  waferView::user_x_to_display(%d) will be negative, changing xcell_off to %d from %d ******",
                   user_x, xcell_off, local_neg_flag );
       revisualize_wafer(); // 3-8-95 VG
   }
   return ( ui_x ); 
}

int waferView::user_y_to_display( int user_y )
{
   int txfy = origin_y - ycell_off;
   int real_y = ( user_y * delta_y ) - txfy;  // calc enVision coord
   int ui_y = real_y * CELL_AREA; // calc ui location
   TR_DEBUG4 ( LWF_TOOL, BIT_7, 0,
               "waferView::user_y_to_display(%d) txfy = %d, real_y = %d, ui_y = %d ",
               user_y, txfy, real_y, ui_y );
   if ( ui_y < 0 ) 
   {
       local_neg_flag = False; // 3-13-95 VG
       ui_negative_flag = ycell_off;
       if ( real_y < 0 ) ycell_off -= real_y;
       TR_DEBUG3 ( LWF_TOOL, BIT_7, 0,
 "******* waferView::user_y_to_display(%d) will be negative, changing ycell_off to %d from %d ******",
                   user_y, ycell_off, local_neg_flag );
       revisualize_wafer(); // 3-8-95 VG 
   }
   return ( ui_y );
}

void waferView::die_width ( double dwidth ) 
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::die_width (%f)", dwidth );
    diew = dwidth; 
    num_x_die = (int)( wdiam / diew ); 
    if ( num_x_die < 2 ) num_x_die = DEFAULT_NUM_DIE; // protection
}

void waferView::die_height ( double dheight ) 
{
    TR_DEBUG1 ( LWF_TOOL, BIT_6, 0, "waferView::die_height (%f)", dheight );
    dieh = dheight; 
    num_y_die = (int)( wdiam / dieh ); 
    if ( num_y_die < 2 ) num_y_die = DEFAULT_NUM_DIE; // protection
}

void waferView::set_coord_origin( int xcoord, int ycoord ) // 3-8-95 VG
{
    TR_DEBUG2 ( LWF_TOOL, BIT_6, 0, "waferView::set_coord_origin(%d,%d)", xcoord, ycoord );
    origin_x = xcoord;
    origin_y = ycoord;
}

void waferView::set_die_offsets ( int xdie, int ydie )
{
    TR_DEBUG2 ( LWF_TOOL, BIT_6, 0, "waferView::set_die_offsets(%d,%d)", xdie, ydie );
    xcell_off = xdie;
    ycell_off = ydie;
}

void waferView::revisualize_wafer() // 3-8-95 VG
{
  // fprintf ( stderr, "waferView::revisualize_wafer () %s:%d\n", __FILE__, __LINE__ );
   wafer_bgo *wbgo = NULL;
   TR_DEBUG6( LWF_TOOL, BIT_7, 0, "waferView::revisualize_wafer() off=%d,%d org=%d,%d delta=%d,%d ",
	      xcell_off, ycell_off, origin_x, origin_y, delta_x, delta_y);
   TR_DEBUG0 ( LWF_TOOL, BIT_7, 0, 
   "vvvvvvvvvvvvvvvvvvvvvvvv     waferView::revisualize_wafer()   vvvvvvvvvvvvvvvvvvvv" );

   if ( autoscale_display )  // 3-9-95 VG
   {
      int xdim = get_num_xdie(), ydim=get_num_ydie();               
      float xscale=0.0, yscale=0.0;
      xscale = local_coord->vpW() / float(xdim*CELL_AREA); 
      yscale = local_coord->vpH() / float(ydim*CELL_AREA); 
      if ( xscale < yscale )
      {
         if ( xscale < 0.05 ) xscale = 0.05; // spr.534 9-21-92 VG
         if ( xscale > 1.0 ) xscale = 1.0;
         local_coord->setScaling( xscale, xscale );    // define scaling factors 
      } 
      else 
      {
         if ( yscale < 0.05 ) yscale = 0.05; // spr.534 9-21-92 VG
         if ( yscale > 1.0 ) yscale = 1.0;
         local_coord->setScaling( yscale, yscale );    // define scaling factors 
      }
   } // 3-9-95 VG
   local_coord->setLimits ( 0, 0, CELL_AREA * ( num_x_die+2), CELL_AREA * ( num_y_die+2 ) );
   local_coord->clearWindow( local_gcm->get_display() );


   int nn =0;
   for ( nn=0; nn<num(); nn++ )
     {
       wbgo = get_wafer_bgo(nn);
       if (wbgo)
	 {
	   wbgo->setWCXY(
			 user_x_to_display ( wbgo->get_wafer_x () ), 
			 user_y_to_display ( wbgo->get_wafer_y () ) );
	   wbgo->show();
	 }
       
     }
   TR_DEBUG0 ( LWF_TOOL, BIT_2, 0,
   "^^^^^^^^^^^^^^^^^^^^     waferView::revisualize_wafer()  ^^^^^^^^^^^^^^^^^^^^^^^" );
}

int waferView::get_ui_status() // 3-8-95 VG
{
  TR_DEBUG0 ( LWF_TOOL, BIT_6, 0, "wafer_list::get_ui_status()" );
  if ( ui_negative_flag )
    {
      ui_negative_flag = False;  // reset the flag
      return ( True );  
    }   
  else return ( False); 
} 


void waferView::start_of_wafer_action()  // 7-19-95 VG
{
  TR_DEBUG0 ( LWF_TOOL, BIT_6, 0, " waferView::start_of_wafer_action()" );
  // reset_wafer_display(); 
  Zap();
  //local_coord->clearWindow( local_gcm->get_display() );
  if (loco_wd) // resync to new 
    {
      int nn = 0;
      wafer_bgo* bgo = NULL;
      for ( nn=0; nn<loco_wd->num(); nn++ )
	{
        // don't create a bgo if we don't have a virtual point.
        // this would probably be for the zero-ith point based on
        // the weirdness of get_last in the pointer_base stuff.
        // SPR 130369 MEM 08-06-2010 
        if(loco_wd->get_vpoint(nn))
        {
          bgo = alloc_node();
        }
 	  if (bgo)
	    {
	      bgo->set_vwp ( loco_wd->get_vpoint(nn) );
	      bgo->setWCXY( user_x_to_display ( bgo->get_wafer_x () ), 
			    user_y_to_display ( bgo->get_wafer_y () ) );
	      bgo->setColors( getSoftBinColorIndex ( get_wpswbin(bgo->get_vwp()) ), -1 );

        // don't insert an empty bgo SPR 130369 MEM 08-06-2010
        insert_index ( num(), (void *)bgo );
	    }
	}
    }

  // moved the calculate_internals out of the for loop since internal to 
  // insert_index there is a call to this already.... could be expensive
  // SPR 130369 MEM 08-06-2010
  calculate_internals();
}


void waferView::end_of_test_action()
{
  TR_DEBUG0 ( LWF_TOOL, BIT_6, 0, "waferView::end_of_test_action()" );
  draw_list( True );
}


//                                                 #######
//  #####   ######   ####   #    #  #        ##### #        #####     ##    #    #
//  #    #  #       #       #    #  #          #   #        #    #   #  #   ##  ##
//  #    #  #####    ####   #    #  #          #   #####    #    #  #    #  # ## #
//  #####   #            #  #    #  #          #   #        #####   ######  #    #
//  #   #   #       #    #  #    #  #          #   #        #   #   #    #  #    #
//  #    #  ######   ####    ####   ######     #   #        #    #  #    #  #    #
//  7-18-95 VG

const char *m_headings[] = {
    "X Coord",
    "Y Coord",
    "Last Results",
    "Software Bin",
    "Hardware Bin",
    "Serial Number",
    "Site"
};

resultSheet::resultSheet()
  : 
  SpreadsheetInterface(),
  wafer(NULL),
  in_progress(0)
{
   SetDimensions ( ev_MaxSite, RESULT_ROW_EXTRA1);
   SetRowHeading( SH_NUMBERED );
   SetColHeadings((const char **)m_headings);
   
   int *minWidths = new int[RESULT_ROW_EXTRA1];
   
   minWidths[0] = 75; 
   minWidths[1] = 75;
   minWidths[2] = 110;
   minWidths[3] = 60;
   minWidths[4] = 60;
   minWidths[5] = 90;
   minWidths[6] = 70;
   
   SetColMinWidths(minWidths, True, 0, RESULT_ROW_EXTRA1, True, True);
   
   delete [] minWidths;  
}

resultSheet::~resultSheet() 
{
  wafer = NULL;
}

Boolean resultSheet::StoreCellText(int, int, const char *, Boolean, SHUndoEvent* )
{
  return True;
}

char *resultSheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  static char buffx[128];
  if (wafer)
    {
      // get info from other columns
      
      if (in_progress) /// --------------  if in progress, ONLY show x,y coods under test.
	{
	  if ( col == RESULT_ROW_RESULT) return SHStrDup( "Running" );
	  else return SHStrDup( NULL);
	}

      virtual_wp *vwp = wafer->get_vpoint( wafer->get_xcoords().GetValue(row+1), 
					   wafer->get_ycoords().GetValue(row+1) );
      
      if ( col == RESULT_ROW_RESULT )
	{
	  if ( wafer->selsite(row+1) ) // get results!!!
	    {
	      if( vwp)
		{
		  if (vwp->get_state() == EV_WaferPass ) return  SHStrDup( "PASS" );
		  else if ( vwp->get_state() == EV_WaferFail )  return  SHStrDup( "FAIL" );
		  else return  SHStrDup( "UNTESTED" );
		}
	      else return  SHStrDup( "UNTESTED" ); // no test handling 
	    }
	  else  
	    {
	      return SHStrDup( "Not used" ); 
	    }
	}
      else if ( col == RESULT_ROW_X )
	{
	  if ( wafer->selsite(row+1) )
	    {
	      int xcrd = wafer->get_xcoords().GetValue(row+1);
	      if ( xcrd == ev_NoWaferCoord ) return SHStrDup( NULL );
	      sprintf ( buffx, "%d",  xcrd ); //, ycoords.GetValue(row+1) );
	      return SHStrDup( buffx );
	    }
	}
      else if ( col == RESULT_ROW_Y )
	{
	  if ( wafer->selsite(row+1) )
	    {
	      int ycrd = wafer->get_ycoords().GetValue(row+1);
	      if ( ycrd == ev_NoWaferCoord ) return SHStrDup( NULL );
	      sprintf ( buffx, "%d", ycrd );
	      return SHStrDup( buffx );
	    }
	}
      else if ( col == RESULT_ROW_SWBIN )
	{
	  if (wafer->selsite(row+1) )
	    {
	      if( vwp )
		{
		  sprintf ( buffx, "%d", vwp->get_swbin() );
		  return SHStrDup( buffx );
		}
	    }
	}
      else if ( col == RESULT_ROW_HWBIN)
	{
	  if ( wafer->selsite(row+1) )
	    {
	      if( vwp )
		{
		  sprintf ( buffx, "%d", vwp->get_hwbin() );
		  return SHStrDup( buffx );
		}
	    }
	}
      else if ( col == RESULT_ROW_SERIAL)
	{
	  if ( wafer->selsite(row+1) )
	    {
	      if( vwp )
		{
		  sprintf ( buffx, "%d", vwp->get_serial() );
		  return SHStrDup( buffx );
		}
	    }
	}
      else if ( col == RESULT_ROW_SITE )
	{
	  if ( wafer->selsite(row+1) )
	    {
	      if( vwp )
		{
		  sprintf ( buffx, "%d", vwp->get_site() );
		  return SHStrDup( buffx );
		}
	    }
	}
    }
  return SHStrDup(NULL);
}

void resultSheet::FetchCellStyle(int row, int, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( wafer )
    {
      if (in_progress )
	style->changeBackground ( gcm->get_color(4) ); 
      else
	{
	  if ( wafer->selsite(row+1) )
	    {
	      virtual_wp *vwp = wafer->get_vpoint( (int)wafer->get_xcoords().GetValue(row+1), 
						   (int)wafer->get_ycoords().GetValue(row+1) );
 	      if ( vwp )
		{
		  style->changeBackground ( gcm->get_color( getSoftBinColorIndex( vwp->get_swbin()) ) );
		}
	      else // its a no test, ie coord -32768,-32768
		style->changeBackground ( gcm->get_color( 9 ) ); // untested color index 
	    }
	}
    }
}

void resultSheet::go_in_progress() 
{
  in_progress = 1;
}

void resultSheet::done_with_test() 
{
  in_progress = 0; 
}

void resultSheet::set_wafer ( virtual_wafer *vw )
{
  wafer = vw;
}





