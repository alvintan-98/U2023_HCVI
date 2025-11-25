#ifndef EVO_ICON_HXX
#define EVO_ICON_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: EVO_Icon - trilliums answer to color pixmaps

	Created: 10-19-90 Val Greene

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	probably...

	Limitations & Side effects: ditto

	Coding and Maintenance Information: See bugs

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/

#include <X11/Xlib.h>
#include <symtab.hxx>

#define EV_ICON_LUT_SIZE 256

#define EVOICON_GET_CMAP  0
#define EVOICON_DUMP_CMAP 1
#define EVOICON_CMAP_1    2  
#define EVOICON_CMAP_2    3 
#define EVOICON_CMAP_3    4 
#define EVOICON_CMAP_4    5 


class EVO_Icon : public BaseSymbol
{   
  protected :       
         
    Pixmap photo_pixmap;    // color icon
    int photo_w, photo_h;   // icon w,h
    int map_status;         // 0 = "usable"
    int common_photo_mode;   // to produce a low-photo count mode 6-2-94 VG
    XColor *colors;   // LTXtr14414 Get ride of the out of color error messages.

  public:

    EVO_Icon( char *name );
    EVO_Icon();
    boolean reload_file( Display *dP, int common_photo = 0 );  // TRUE = success 4-22-92 VG
    boolean Register_ot();    // TRUE = success, FALSE = failure
    Pixmap  get_pixmap();   // returns valid pixmap ptr or NULL
    int     get_pheight();  // returns pixmap height
    int     get_pwidth();   // returns pixmap width

};


#endif

