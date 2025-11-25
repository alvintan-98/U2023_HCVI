////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright 1989 by LTX/Trillium,           //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// graphics context manager  12/20/89 VG
// Gcm enhanced version       6/21/91 VG
// added Cursors              1/16/93 VG
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//

#ifndef _gcm_enh_hxx_
#define _gcm_enh_hxx_

#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <ProgRes.hxx>
#include <Xm/Xm.h>

enum gcm_attribute
{
   GCM_COLOR =	0,
   GCM_FONT,
   GCM_BITMAP,
   GCM_CURSOR   // added 1-16-93 VG
};

#define GCM_RESOURCE_DEFAULT 0
#define GCM_RESOURCE_CURRENT 1

#define GCM_MAX_GCS 8       // maximum number of GCs
#define GCM_MAX_FONTS  12   // maximum number of fonts
#define GCM_MAX_COLORS 80   // 01-10-2013 MEM 146324  maximum number of color entries
#define GCM_MAX_BITMAPS 10
#define GCM_MAX_CURSORS 10

#define GCM_FONT_0	0
#define GCM_FONT_1	1
#define GCM_FONT_2	2
#define GCM_FONT_3	3
#define GCM_FONT_4	4
#define GCM_FONT_5	5
#define GCM_FONT_6	6
#define GCM_FONT_7	7
#define GCM_FONT_8	8
#define GCM_FONT_9	9
#define GCM_FONT_10	10
#define GCM_FONT_11	11

#define GCM_TITLE_FONT	0
#define GCM_CELL_FONT	1
#define GCM_XDEF_FONT	2
#define GCM_TEXT_FONT	3

#define GCM_BITMAP_0 0
#define GCM_BITMAP_1 1
#define GCM_BITMAP_2 2
#define GCM_BITMAP_3 3
#define GCM_BITMAP_4 4
#define GCM_BITMAP_5 5
#define GCM_BITMAP_6 6
#define GCM_BITMAP_7 7
#define GCM_BITMAP_8 8
#define GCM_BITMAP_9 9

#define GCM_CURSOR_0   0
#define GCM_CURSOR_1   1
#define GCM_CURSOR_2   2
#define GCM_CURSOR_3   3
#define GCM_CURSOR_4   4
#define GCM_CURSOR_5   5
#define GCM_CURSOR_6   6
#define GCM_CURSOR_7   7
#define GCM_CURSOR_8   8
#define GCM_CURSOR_9   9

#define GCM_0		0
#define GCM_1		1
#define GCM_2		2
#define GCM_3		3
#define GCM_4		4
#define GCM_5		5
#define GCM_6		6
#define GCM_7		7

#define GCM_WHITE		0
#define GCM_BLACK		1
#define TOP_SHADOW		2
#define BOTTOM_SHADOW		3
#define GRAPHICS_BG		4
#define GCM_CELL_FG		5
#define GCM_CELL_BORDER		6
#define GCM_CELL_TITLE		7
#define GCM_CELL_READONLY	8
#define GCM_CELL_SELECT		9
#define GCM_CELL_ERROR		10
#define GCM_CELL_HEADER		11

class Gcm
{
   private :
      int Planes;          // number of video planes
      Display* dP;         // display pointer
      int screen;          // which screen of the display
      Colormap cmap;       // default workstation colormap
      GC *GCS[GCM_MAX_GCS];                    // static arrays of gcs
      font_resource *gc_font[ GCM_MAX_FONTS ];     // static array of resources
      color_resource *gc_color[ GCM_MAX_COLORS ];  // static array of resources
      bitmap_resource *gc_bitmap[ GCM_MAX_BITMAPS ];  // static array of resources
      int gcfont_TOC[ GCM_MAX_GCS ];  		   // GC-FONT table of contents
      Cursor gc_cursor[ GCM_MAX_CURSORS ];
      XmFontList gc_fontlist[ GCM_MAX_FONTS ]; // xrt support
   public :

   Gcm (); // constructor

  ~Gcm () // destructor
   {
      unload_gcm();
   }
   /////////////////////////////////////////////////////////// utility  methods

   // free components of this GCM
   void unload_gcm ();// free components ( colors, fonts, gcs) of this GCM
   void set_display ( Display *display ) { dP = display; }
   Display *get_display() { return (dP); } // returns display pointer
   void set_planes ( int nplanes ) { Planes = nplanes; }
   int get_planes () { return ( Planes); } // returns number of video memory planes
   void set_screen ( int nscreen ) { screen = nscreen; }
   int get_screen () { return ( screen); } // returns screen initialized
   void set_cmap ( Colormap colormap ) {  cmap = colormap; }
   Colormap get_cmap () { return (cmap); }
   GC *get_GC ( int wanted_gc ); // returns the wanted GC structure
   font_resource *get_font_resource( int wanted_font );    // new access methods
   color_resource *get_color_resource( int wanted_color );
   bitmap_resource *get_bitmap_resource( int wanted_bitmap );

   /////////////////////////////////////////////////////////// initialization  methods

   // initializes allocated GCs with the resolved colors
   // and modes and sets GraphicsExpose events.
   void color_init();  // if Planes > 1 ( color )

   // initializes allocated GCs for a mono node
   void mono_init();   // if Planes = 1 ( mono )

   void scan_Xdefaults  // next generation scanner
   (
      const char *tool_name          // what tool is calling this method.
   );

   void init_gc  // creates and initializes a GC
   (
     int which,                // which slot to alocate 0-5 or -1 for all 6 GCs.
     signed int window_id,           // any (sub)window id
     int font_number,          // default font number ( 0 - GCM_MAX_FONTS )
     int gfx_expose            // 0 = no, !0 = get graphics_expose events
   );

   int init_color  // creates and loads a color resource
   (
     int index,                // which location
     Display*  displayP,       // display_pointer
     Colormap  cmap,           // a colormap
     const char      *named_color,   // what you want
     const char      *xdef_name,     // what to search for
     const char      *tool_name,     // what tool
     int       mono_color      // what mono color should it be
   );

   void init_tool_colors( const char *tool_name );		// BB 11/96
   void init_bin_colors( int start_index, const char *tool_name );

   int init_font  // creates and loads a font resource
   (
     int index,               // which location
     Display*  displayP,      // display_pointer
     const char      *named_font,   // what you want
     const char      *xdef_name,    // what to search for
     const char      *tool_name     // what tool
    );

   void init_tool_fonts( const char *tool_name );		// BB 11/96

   int init_standard_cursor  // creates and loads a cursor  1-16-93
   (
     int index,               // which location
     Display*  displayP,      // display_pointer
     Window    Swid,          // any valid window ID
     unsigned int shape       // from file X11/cursorfont.h
    );

   /////////////////////////////////////////////////////////// change methods

   int change_color  // changes a color at a specific index
   (
     int which_color,
     char *new_color
   );

   int change_bitmap  // changes a bitmap at a specific index
   (
     int which_bitmap,
     char *new_bitmap
   );

   void change_font_in_gc  // changes font assigned to a gc
   (  // assign font links a font index ( 0-MAX) to a GC index (0-MAX)
      int which_font,   // font index ( 0-5 )
      int which_gc      // GC index ( 0-5 )
   );

   int set_color_to_default  // reverts color to default selection
   (
     int which_color
   );

   int set_font_to_default  // reverts font to default selection
   (
     int which_font
   );

   int set_bitmap_to_default  // reverts bitmap to default selection
   (
     int which_bitmap
   );

   /////////////////////////////////////////////////////////// color  methods

   // returns usable color value for X calls
   signed int get_color
   (
      int which_index  //  which color to retrieve
   );

   /////////////////////////////////////////////////////////// font methods

   // returns font structure for application use
   XFontStruct *get_font
   (
      int which_font    // which font to return based on gcm font index
   );

   int get_font_from_gc     // returns font number assigned to
   (               	// the selected GCS.
     int which_gc
   );

   int get_font_height  // returns font height in pixels
   (                    // for a loaded font
     int which_font
   );

   int get_font_descent  // returns font height in pixels
   (                    // for a loaded font
     int which_font
   );

   /////////////////////////////////////////////////////////// bitmap methods

   Pixmap get_bitmap
   (
     int which_bitmap
   );

   int get_bitmap_height
   (
     int which_bitmap
   );

   int get_bitmap_width
   (
     int which_bitmap
   );


   ///////////////////////////////////////////////////////// cursor methods  1-16-93 VG

   void change_window_cursor ( Window window_id, int gcm_cursor_number );
   Cursor get_cursor ( int gcm_cursor_number );  // for XRT widgets 9/25/00 VG
   void create_fontlist ( Widget parent, int gcm_font_number, char *font_name ); // for XRT widgets 9/25/00 VG
   XmFontList get_fontlist ( int gcm_font_number );  // for XRT widgets 9/25/00 VG
};

#endif







