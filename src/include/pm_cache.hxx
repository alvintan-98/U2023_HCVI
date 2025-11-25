//
// Copyright (C) LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: pm_cache.hxx
// Created: Jul 08, 1998
// Description:
//  a local cache of x pixmaps, since the global
//   cache is no longer usable for distributed
//   clients on different xservers.

#ifndef PM_CACHE_HXX
#define PM_CACHE_HXX

#define EVOICON_GET_CMAP  0
#define EVOICON_DUMP_CMAP 1
#define EVOICON_CMAP_1    2
#define EVOICON_CMAP_2    3
#define EVOICON_CMAP_3    4
#define EVOICON_CMAP_4    5
#define EV_ICON_LUT_SIZE 256
#define LUT_SIZE 256
#define MAX_PIXMAPS 256

#include <stdlib.h>
#include <ctype.h>
#include <X11/X.h>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <char_list.hxx>
#include <string.h>
#ifndef DO_SAUILIB
#ifndef PRIMITIVES_H  // for EV_ASSERTn
#include <primitives.h>
#endif
#else
#include <SaUi_Utility.hxx>
#endif


#include <xpm.h>

Pixmap CreateXpmPixmap( Widget, XpmImage *xpm);
Pixmap CreateTransparentPixmap( Widget , Pixmap pixmap, Pixmap mask,
			       unsigned int width, unsigned int height);

class pm_cache  // replacement for EVO_Icons
{
private:
  char_list *pm_names;
  Pixmap pm[MAX_PIXMAPS];
  int pm_width[MAX_PIXMAPS];
  int pm_height[MAX_PIXMAPS];
  int num_pm;
  Window seed_wid;
  Display *display;
  int sentinal_pm_index;
  int use_sentinal_mode; // LTXun02509 flowTool take awhile to come up...
  Widget parent_w;

protected:

  int find_empty();
  XColor *colors;   // LTXtr14414 Get ride of the out of color error messages.
  void photo_error( const char *strg, int line_number );
  int is_in( char target, const char *selection );
  int find_keyword( char *instr );
  void get_token();

public:

  pm_cache( Window wid, Display *dpy );
  pm_cache( Widget parent );  // new constructor
  ~pm_cache();

  int find_name( const char *name );   // find name in cache, returns index
  Pixmap get_pm( const char *name );   // returns icon based on name, if not found, attempts to create
  Pixmap get_pm_at( int number ); // get icon at index
  char *get_name_at ( int number ); // get name at index
  int get_pm_width( int number ); // returns width of index
  int get_pm_height( int number ); // return height of index
  void set_seed_wid ( Window wid ); // sets window id used to create icons
  void set_display ( Display *dpy ); // sets the display pointer for icon creation, destruction
  int get_num(); // index of last icon used
  void color_map_action ( Display *dpy, Colormap cmap, int state );  //color search buffer stuff
  int get_close_color ( Display *dpy, Colormap cmap, XColor target ); // returns a close color index in 8 b
  int load_file ( const char *name, int slot, const char* the_look_into = 0 ); // creates an icon based on the name ( from EVO_Icon )-- load pixel map from a photofile
  void DebugDump(); // report on cache contents.

  void set_sentinal_mode( int value );
  void set_sentinal_index( int value );
  int get_sentinal_mode();
  int get_sentinal_index(); // LTXun02509 flowTool take awhile to come up...

  int load_xpm_file ( const char *name, int slot, const char* the_look_into = 0 ); // creates an icon based on the name ( from EVO_Icon )-- load pixel map from a XPM file
  int load_ph_file ( const char *name, int slot, const char* the_look_into = 0 ); // creates an icon based on the name ( from EVO_Icon )-- load pixel map from a _ph file
  const char* find_icon_file( const char* fname, const char* the_look_into);
  int find_file_type(const char* name, const char* the_look_into =0); // Return: 0 if file type (xpm or photo) is identified. -1 file type not identified.

  int load_xpm_data ( char **data_string, int slot  ); // 3-13-02 VG
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

