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
// application specific container for WafermapTool
// derived from simple_list, with DF-lite features.
// 5-14-93,  VG

#ifndef _wafer_list_hxx_
#define _wafer_list_hxx_

#define RESULT_ROW_COUNT      -1
#define RESULT_ROW_X          0
#define RESULT_ROW_Y          1
#define RESULT_ROW_RESULT     2
#define RESULT_ROW_SWBIN      3
#define RESULT_ROW_HWBIN      4
#define RESULT_ROW_SERIAL     5
#define RESULT_ROW_SITE       6
#define RESULT_ROW_EXTRA1     7
#define RESULT_ROW_EXTRA2     8


#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _WBGO_hxx_
#include  <wbgo.hxx> 
#endif

#ifndef WAFER_DESCRIPTOR_HXX
#include <WaferDescriptor.hxx>
#endif

#ifndef MULTISITE_HXX
#endif

#ifndef MULTI_INT_HXX
#endif

#include <X11/X.h>

#include <Xm/Xm.h>

#include <Xm/DrawingA.h>
#include <Xm/ScrollBar.h>

#include <spreadsheet.hxx>

// virtual wafer point, all sets get passed on to
// the real wafer point, but all reads are from
// unsemiphored local cache.

class virtual_wp
{
protected :
  int iXCoord;
  int iYCoord;
  int iSWBin;
  int iHWBin;
  unsigned iSerialN;
  ev_SiteNumber iSite;
  boolean iRetestFlag;
  ev_wfr_TestState iState;
  EVW_WaferPoint *ireal_point;
  int idirty;

public:
  virtual_wp ();
  ~virtual_wp (); 
 
  EVW_WaferPoint *get_wp (); 
  void init_from_wp (EVW_WaferPoint *); 
  void set_dirty (int);
  void reset_dirty();
  
  int get_xcoord();
  int get_ycoord();
  int get_swbin();
  int get_hwbin();
  int get_dirty();
  unsigned get_serial();
  ev_SiteNumber get_site();
  ev_wfr_TestState get_state(); 
   
  inline boolean check_coord(int xx, int yy) const 
    {
      return boolean ((iXCoord == xx) && (iYCoord == yy)); 
    }
  void debugdump();
  
};

class waferView;
class resultSheet;

// class that takes care of raw wafer operations
// collects real time information from client events
class virtual_wafer : public pointer_base  
{
protected :
  int last_add;
  virtual_wp* alloc_node ();
  void dealloc_node ( int at_index );
  EVO_WaferDescriptor *loco_wd; // local pointer 
  int total_die;    // how many die encountered
  int sel_sites[ev_MaxSite+1]; // cache what sites there are
  ev_multi_int32 xcoords; // test coords
  ev_multi_int32 ycoords;
  waferView* view1;
  resultSheet *view2;
  int last_hi, last_lo;  // missing die detection

public :
  virtual_wafer();
  virtual ~virtual_wafer();  
  virtual void Zap(); 
  int num(); 
  void set_wd ( EVO_WaferDescriptor * );
  EVO_WaferDescriptor* get_wd();
  int get_total_die();
  void register_view1 ( waferView * );
  void register_view2 ( resultSheet * );

  void sot_action();  // client messages
  void eot_action( int ); 
  void sow_action();
  void eow_action();
  virtual_wp* get_vpoint (int, int); // service  
  virtual_wp* get_vpoint (int ); // service  
  virtual_wp* get_vpoint ( EVW_WaferPoint * ); // service  

  int result_point ( EVW_WaferPoint *); // find or create vpoint for this result
  ev_multi_int32 get_xcoords() { return xcoords; }
  ev_multi_int32 get_ycoords() { return ycoords; }
  int selsite ( int ); 
  void debugdump();
 
};



class waferView : public pointer_base  
{
protected :
  wafer_bgo* alloc_node ();
  void dealloc_node ( int at_index );
  int last_add;
  Widget vsb, hsb, da;       // widget refs
  Gcm *local_gcm;
  sCOORD *local_coord;       // used for BGO creation
  int result_display;        // what the display mode is
  double wdiam, diew, dieh;  // local wafer dimensions, used for ui scaling
  float use_scale;           // user defined scale, used when not autocaled
  int autoscale_display;     // flag to autoscale or not.
  int xcell_off, ycell_off;  // for ui translation
  int origin_x, origin_y;    // for ui translation
  int delta_x, delta_y;      // for ui translation 
  int num_x_die, num_y_die;  // for ui translation
  int ui_negative_flag, local_neg_flag; // flag to detect negative coords ( bad - unviewable ).
  virtual_wafer *loco_wd;   // local pointer 
  unsigned int last_serial; // to detect skipped points

public :
  waferView( Gcm *gcm_ptr, Widget drawing, Widget sbh, Widget sbv);
  virtual ~waferView();  
  virtual void Zap(); 
  int num(); 
  wafer_bgo* get_wafer_bgo ( int );

  Widget get_da();
  Widget get_vsb();
  Widget get_hsb();
  sCOORD *get_coord();
  void set_vwm ( virtual_wafer * );

  void start_of_wafer_action();  // 7-19-95 VG
  void end_of_test_action();
  void draw_list( int only_changed = False ); // fake it out
  
  // ----------  display mode  ---------- 
  int get_result_display();
  wafer_bgo* get_die ( int xcell, int ycell ); 
  void set_die_offsets ( int xdie, int ydie );
  int get_xdie_offset();
  int get_ydie_offset();
  
  // ---------- wafer sizes, used for ui scaling  -----------------------
  void set_diameter ( double wdiameter );
  void die_width ( double dheight );
  void die_height ( double dwidth );
  double get_diameter();
  double get_die_width();
  double get_die_height();
  void extent_max( int *xmax, int *ymax );  
  void set_scale ( float value );
  void set_autoscale ( int value );
  void scale_scrollbars ();
  float get_wm_scale();
  void autoscale ();
  
  // ----------  basic visualization ---------- 
  void scroll_x ( int position );     
  void scroll_y ( int position );
  void set_coord_origin( int xcoord, int ycoord );
  int user_x_to_display( int user_x );
  int user_y_to_display( int user_y );
  void set_display_xdelta( int value );
  void set_display_ydelta ( int value );
  int get_display_xorigin();
  int get_display_yorigin();
  int get_display_xdelta();
  int get_display_ydelta();
  int get_num_xdie();
  int get_num_ydie();
  
  void revisualize_wafer();
  void change_display_mode( int mode ); // requires a list walk
  int get_ui_status(); // 3-8-95 VG
  wafer_bgo* obtain_waferbgo ( virtual_wp * ); 
  const char *get_wptext (  virtual_wp *, int );
  int get_wpswbin (virtual_wp * );
};






//                                                 
//  #####   ######   ####   #    #  #        ##### 
//  #    #  #       #       #    #  #          #   
//  #    #  #####    ####   #    #  #          #   
//  #####   #            #  #    #  #          #   
//  #   #   #       #    #  #    #  #          #   
//  #    #  ######   ####    ####   ######     #   
//  7-17-95 VG, 7-23-05 VG

class resultSheet : public SpreadsheetInterface
{
protected:
  virtual_wafer *wafer;
  int in_progress;
  
public:
  resultSheet();
  ~resultSheet();
  
  char *FetchCellText(int row, int col, Boolean useValue=True,
		      Boolean isCellOp=True);
  Boolean StoreCellText(int row, int col, const char *text,
			Boolean isCellOp=True, SHUndoEvent* undo=NULL);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  
  void go_in_progress();
  void done_with_test();
  void set_wafer ( virtual_wafer *vw );  
};




#endif

