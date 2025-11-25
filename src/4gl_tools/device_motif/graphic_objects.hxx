////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// example of a derived graphical object -- a DT pin prototype  12/4/89  VG
// example of a derived graphical object -- starting object for testtool  12/19/89  VG
// direct text entry object 12/12/89 VG
// PatternEdit cell object 12/19/90 VG
// PatternEdit hname ( horizontal name ) object 12/19/90 VG

#ifndef _rect_hxx_
#define _rect_hxx_

#define BGO_BKG 12
#define CGRIP 16
#define GRIP 16

#define PINNAME_COLOR           2
#define PINGROUP_COLOR_FG       3
#define PINGROUP_COLOR_BG       4
#define DEVICE_PIN_FG           5
#define DEVICE_PIN_BG           6
#define DEVICE_PIN_SELECT       7
#define DEVICE_PIN_TEXT         8
#define ALIGN_GRID              9
#define LOG_COLOR1              10
#define LOG_COLOR2              11
#define LOG_COLOR3              12
#define LOG_COLOR4              13
#define LOG_COLOR5              14
#define PAL_COLOR_1             15
#define PAL_COLOR_2             16
#define PAL_COLOR_3             17
#define PAL_COLOR_4             18
#define PAL_COLOR_5             19
#define PAL_COLOR_6             20
#define PAL_COLOR_7             21
#define PAL_COLOR_8             22
#define PAL_COLOR_9             23
#define SHADOW_TOP              24
#define SHADOW_BOTTOM           25
#define CELL_BORD_COLOR         26       // cell border color
#define CELL_TEXT_COLOR         27       // cell text color
#define TITLE_TEXT_COLOR        28       // title text color index
#define TOGGLE_COLOR            29       // toggle color index

#include <stdio.h>

#ifndef L_LIST_HXX
#endif

#ifndef _GNODE_HXX_
#include "gnode.hxx"
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef _coord_hxx_
#endif

#ifndef _gcm_enh_hxx_
#endif

#ifndef _cosu_hxx_
#endif

#ifndef _common_code_hxx_
#include  "common_code.hxx"
#include "include/ProgRes.hxx"
#include "include/bgo_base.hxx"
#endif

#include <bgo_sm.hxx>
#include <Device.hxx>

class gen_fcircle : public Bgo_sm
{
   public:
     gen_fcircle ( COORD *system, Gcm *GCm ) ;
     void display ( int x_entry, int y_entry );   // display actual object
     void rubberInit(  int x_entry, int y_entry, int exist, int snap_x = 1, int snap_y = 1 );
     void rubberBand(  int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void rubberEnd( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void xorBox(  int fx, int fy, int ax, int ay );
     void Box( int fx, int fy, int ax, int ay );
     void write_back_sm( Loadboard *plb );
};

class gen_circle : public Bgo_sm
{
   public:
     gen_circle ( COORD *system, Gcm *GCm ) ;
     void display ( int x_entry, int y_entry );   // display actual object
     void rubberInit( int x_entry, int y_entry, int exist, int snap_x = 1, int snap_y = 1 );
     void rubberBand( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void rubberEnd( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void xorBox( int fx, int fy, int ax, int ay );
     void Box( int fx, int fy, int ax, int ay );
     void write_back_sm( Loadboard *plb );
};

class gen_rect : public Bgo_sm
{
   public:

     gen_rect( COORD *system, Gcm *GCm );

     void display ( int x_entry, int y_entry );   // display actual object
     void rubberInit(  int x_entry, int y_entry, int exist, int snap_x = 1, int snap_y = 1 );
     void rubberBand( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void rubberEnd( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void xorBox(  int fx, int fy, int ax, int ay );
     void Box( int fx, int fy, int ax, int ay );
     void write_back_sm( Loadboard *plb );
};

class gen_frect : public Bgo_sm
{
   public:

     gen_frect( COORD *system, Gcm *GCm );
     void display ( int x_entry, int y_entry );   // display actual object
     void rubberInit(  int x_entry, int y_entry, int exist, int snap_x = 1, int snap_y = 1 );
     void rubberBand(  int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void rubberEnd(  int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 );
     void xorBox( int fx, int fy, int ax, int ay );
     void Box( int fx, int fy, int ax, int ay );
     void write_back_sm( Loadboard *plb );
};

class gen_line : public Bgo_sm
{
   public:

     gen_line( COORD *system, Gcm *GCm ) : Bgo_sm( system, GCm  )
     {
        setType ( BGO_generic_line );
     }
     void display ( int x_entry, int y_entry );   // display actual object
     void write_back_sm( Loadboard *plb );
};

class evui_write : public Bgo_sm
{
   public :

     evui_write( COORD *system, Gcm *GCm ) ;    // 0 = xdrawimagestring  !0= xdrawstring.
     void display ( int x_entry, int y_entry );   // display actual object
     int display_font( int disp_font );
     int display_style ( int value );
     void calc_extents ();
     int  calc_font ();
     void write_back_sm( Loadboard *plb );

     void rubberInit    // start rubberbanding (RB) process
     (  int x_entry,    // VPrel X origin of area to erase
        int y_entry,    // VPrel Y origin of area to erase
        int exist,      // previously created flag
        int snap_x = 1,
        int snap_y = 1
     );

     void rubberBand      // RBing
     (   int x_entry,     // VPrel X
         int y_entry,     // VPrel Y
         int snap_x = 1,
         int snap_y = 1
     );

     void rubberEnd      // complete RB process
     (  int x_entry,     // VPrel X
        int y_entry,     // VPrel Y
        int snap_x = 1,
        int snap_y = 1
     );

};

class dt_pin : public Bgo_sm
{
   private :
     int borderX, borderY;
     XRectangle trex[1];    // for text clipping
     PackagePin *local_pin;    // pointer to target PackagePin
     int dtop,dbot;         // what to display at top and bottom, 0=nothing
     char *user_1;
     char *user_2;
     int horz_text; // text drawing orientation

   public:

     dt_pin ( COORD *system, Gcm *GCm ) ;

     ~dt_pin ()
     {
        local_pin = NULL;
        if ( user_1 != NULL ) free ( user_1 );
        if ( user_2 != NULL ) free ( user_2 );
        user_1 = NULL;
        user_2 = NULL;
     }

     void display ( int x_entry, int y_entry );   // display actual object
     void rubberEnd( int x_entry, int y_entry, int snap_x = 1, int snap_y = 1 ); // updates lbpin
     void text_view ( int upper, int lower );  // what text is displayed in the pin
     int link_pin ( Loadboard *lb, PackagePin *lp ); // maps dt_pin to local_pin ( PackagePin )
     char* pin_text ( int param );  // get pin text back for display
     int remove_sm_pin ( int which_one ); // removes packagepin or pinname
     int setFont ( int font_number );    // for pin displays
     PackagePin *get_lp();

     void set_user_char ( int which, const char *string );
     char* get_user_char ( int which );
     void reset_user();
     void set_horz_text ( int value ){  horz_text = value; }
     int get_horz_text () {  return horz_text; }
     int get_dtop() { return dtop; } // 88916
     int get_dbot() { return dbot; }
};

#define EVdt_NUM_OF_BGOS 8192

/// -------------------------------   ///
///    New ( to DT2 ) node lister     ///
///            3/12/90 VG             ///
///    Added plane0 8-4-90 VG         ///
/// -------------------------------   ///

class node_list
{
  private :
    sCOORD *ico;
    Gcm *igcm;
    Loadboard *ilb;
    gnode* header_node;
    Bgo_sm* plane0[EVdt_NUM_OF_BGOS];  // plane 0 of bgo background graphics
    int plane0_toc [EVdt_NUM_OF_BGOS] ; // table of contents for SM
    int plane0_enable;  // enables this plane for display, selection
    int plane0_last;    // total number of bgos in list
    int composite_flag;  // multisite stuff 11-10-94 VG
    int tile_xoffset, tile_yoffset; // multisite stuff 11-10-94 VG
    int top_view_text, bot_view_text, font_view;
    int top_lok, bot_lok, fnt_lok;
    std::vector<dt_pin*> m_arrDrawedPins;

    bool IsPinDrawn(dt_pin* pin);
    void MarkPinAsDrawn(dt_pin* pin);

  public :

   void assign_coordgcm ( sCOORD *xcoord, Gcm *xgcm );
   void assign_loadboard ( Loadboard* xlb );
   sCOORD *get_coord() { return ico; }

   node_list(void);
   virtual ~node_list(void);

   void   insert_top(gnode* a_node_ptr);
   void   insert_bot(gnode* a_node_ptr);
   gnode* get_top(void);
   void   empty_out(void);
   int    empty(void);

   void  draw_list(int draw_dirt = 0 );     // draw entire viewport or only the dirty things at 1
   void  redraw_list( int rect, int recl, int recb, int recr, int draw_grid = 1 ); // redraw after an expose event
   void  redraw_from( Bgo *here ); // redraws contents from this bgo
   void* find_exact(int findx, int findy, int delta );  // finds exact match
   void* find_loadpin ( void* load_pin ); // finds object with this load pin pointer and returns it.
   void* find_object(int findx, int findy);     // finds first object in list at findx,findy
   void  clear_select( int select_level = 1 );        // unselects ALL selected objects in the list
   int   element_count();             // number of nodes in list
   void* get_element( int count );    // get node # count from list
   void  graphics_raise();            // move selected object to place in list above obscurers
   void  graphics_lower();            // move selected object to place in list below obscurers
   void  delete_selected_objects();   // deletes ALL selected objects in the list
   void* get_selected_object( int level = 1 );   // gets first selected object in the list
   void* get_selected_type( int bgo_object_type, int select_level = 1); // finds selected type object in the list
   void* get_bgo_at_loadboard_index (int index ); // returns dt_pin at lb index N
   void  set_bgo_int(int bgo_object_type, int target_int, int value ); // globally sets a bgo or derived integer
   void  select_bgo(int bgo_object_type, int target_int, int value ); //globally selects a bgo or derived integer
   void* named_object_actions( const char *name , int action ); // find, delete, select, based on name, returns obj ptr
   void  select_screen( int start_x, int start_y, int extx, int exty, int action, int data );  // select everything in the rectangle
   void  extent_max( int *xmax, int *ymax );  // collect maximums
   void  erase_all_pin_graphics(); // for use with autogenerated adapterboard

   int   p0_enable ( int value );   // gets/sets  plane0 enable value
   void  p0_init ();   // initializes everything
   void  p0_clear();   // dumps every thing
   void  p0_insert ( Bgo_sm *entry, int entry_index  );   // inserts entry at entry index, update list, toc, SM
   void  p0_push ( Bgo_sm *entry );   // finds and pushes entry to bottom, update list, toc, SM
   void  p0_pop  ( Bgo_sm *entry );   // finds and pops entry to top, update list, toc, SM
   void  p0_delete ( Bgo_sm *entry ); // finds and removes entry from list, update list, toc, SM
   void  p0_add ( Bgo_sm *entry );    // adds entry to top of list, update list, toc, SM
   Bgo_sm* p0_get ( int entry_index );  // gets object at entry_index
   int     p0_find( Bgo_sm *entry );  // finds object and returns entry_index
   void    p0_write_toc(); // writes plane0 toc to SM
   int     p0_count(); // returns number of things in plane.
   int     p0_num_bgos(); // gets the number of things in the plane 88916

   int get_composite_mode();  // multisite stuff 11-10-94 VG

   void pin_factory ( Loadboard* xlb) ;
   void pin_factory( int what_kind, int x, int y, int icolor, int ifont, int usepin = -1 );
   void graphics_factory( int what_kind, int x, int y, int icolor, int ifont );
   void graphics_factory( int position,  int sm_key, int data[16], char* name );
   void set_text_view( int top, int bot );
   void set_font_view ( int ifont );
   int get_top_view();
   int get_bot_view();
   int get_font_view();
   void p0_update_sm ( Bgo_sm *entry );  // updates bgo/sm
   void clear_window();
   void autosize_display();
   void set_top_lok ( int );
   void set_bot_lok ( int );
   void set_fnt_lok ( int );
   int get_top_lok();
   int get_bot_lok();
   int get_fnt_lok();

   void DeletePinFromDrawnArr(dt_pin* dt_Pin);
   void DeletePackagePinFromDrawnArr(PackagePin* pPin);
};


#endif

