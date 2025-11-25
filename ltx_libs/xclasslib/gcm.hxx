//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: gcm.hxx
// Created: Nov 22, 1995
// Description:
//

#ifndef GCM_HXX
#define GCM_HXX

// Program Resource objects 
// started 5-26-91 VG
// The purpose of these objects is to better handle global program
// resources so that the can be handled more consistantly and elegantly.
// If there are similarities in these objects to expressions, that is intentional,
// at least I think it is. The current working theory is that these objects will
// make our programs more portable when we deceide that Open Dialog is a little too
// old for us, and we are forced to move to a younger, more agile UIMS.
//
// ...We'll see if this works.
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ( Yeah, right. ) ******
//
// static char *ProgRes_hxx_SCCS = "@(#) 8/25/93 8.2 ProgRes.hxx LTX";


#ifndef _stdio_h
#endif

#ifndef _stdlib_h
#include <stdlib.h>
#endif

#ifndef _string_h
#endif

#ifndef  _malloc_h_
#endif

#ifndef _XLIB_H_
#include  <X11/Xlib.h>
#endif

#ifndef _XUTIL_H_
#endif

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
#define GCM_MAX_COLORS 43   // maximum number of color entries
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

#define GCM_WHITE	0
#define GCM_BLACK	1
#define GRAPHICS_BG	3
#define TOP_SHADOW	27
#define BOTTOM_SHADOW	28

#define PRO_BASE_CLASS     100100
#define PRO_INT_CLASS      PRO_BASE_CLASS + 1
#define PRO_DOUBLE_CLASS   PRO_BASE_CLASS + 2
#define PRO_STRING_CLASS   PRO_BASE_CLASS + 3
#define PRO_COLOR_CLASS    PRO_BASE_CLASS + 4
#define PRO_FONT_CLASS     PRO_BASE_CLASS + 5
#define PRO_BITMAP_CLASS   PRO_BASE_CLASS + 6
#define PRO_UNUSED2_CLASS  PRO_BASE_CLASS + 7
#define PRO_UNUSED3_CLASS  PRO_BASE_CLASS + 8
#define PRO_UNUSED4_CLASS  PRO_BASE_CLASS + 9
               
#define PRO_FONT_POINT_8  0
#define PRO_FONT_POINT_10 1
#define PRO_FONT_POINT_12 2
#define PRO_FONT_POINT_14 3
#define PRO_FONT_POINT_18 4
#define PRO_FONT_POINT_24 5
#define PRO_FONT_WEIGHT_NORMAL 0
#define PRO_FONT_WEIGHT_BOLD   1
#define PRO_FONT_ANGLE_NORMAL  0
#define PRO_FONT_ANGLE_ITALIC  1
#define PRO_FONT_ANGLE_OBLIQUE 2

#define PRO_XDEF_DYNAMIC 0
#define PRO_XDEF_STARTUP 1
#define PRO_XDEF_X       2 
#define PRO_XDEF_APP     3
#define PRO_XDEF_FYI     4

class base_program_resource_object // mother of all objects...
{
    private :

    int program_resource_type;   // the type of the resource object
    char *xdefault_string;       // its xdefault search string
    char *default_value;         // string for default resource value
    char *current_value;         // string for current resource value
    int  ok_to_update_app;       // is it ok to update application ?
    int  value_delta;            // is current value == default value 6-8-92 VG
    int  change_status;          // when does the changed xdef take place 6-15-92 VG

    protected :

    void (*app_update)();        // function pointer for application update
    //   when resource changes
    public :

    void SetType ( int resource_type );      // handle resource type
    int  GetType ();
    void SetXdefaultString ( const char *string ); // string to search for
    char *GetXdefaultString ();              // in xrdb.
    void SetDefaultValue( const char *string );    // handle initial ( and Default ) value
    char *GetDefaultValue ();
    int  SetCurrentValue( const char *string );    // handle current value
    char *GetCurrentValue ();
    char *ProcessXdefaults( Display *dP, const char* program_name );  // check X resource database
    int  RestoreDefaultValue ();             // go back to initial value
    void assign_app_update ( void (*app_function)() );
    void set_enable_app_update ( int ok_to_update ) { ok_to_update_app = ok_to_update; }
    int  get_enable_app_update () { return (ok_to_update_app); }
    virtual int UpdateData();                // update data in derived class
    void set_value_delta ( int value ); // 6-8-92 VG
    int  get_value_delta ();            // 6-8-92 VG
    void change_xrdb_state ( char *prog_name );  // 6-8-92 VG
    void set_change_status ( int value ); // 6-15-92 VG
    int  get_change_status ();            // 6-15-92 VG

    base_program_resource_object
    (
        int resource_type,     // set resource type ?
        const char *XdefaultString,  // set xdefault resource match string
        const char *DefaultString,   // otherwise default value
        const char *CurrentString    // the objects current value.
	)
    {
        program_resource_type = resource_type;  // initialize to known values
        xdefault_string = NULL;
        default_value = NULL;
        current_value = NULL;
        SetXdefaultString ( XdefaultString );   // assert new constructor data    
        SetDefaultValue( DefaultString ); 
        SetCurrentValue( CurrentString );
        set_enable_app_update ( False );
        assign_app_update ( NULL );
        set_value_delta ( True ); // 6-8-92 VG
        set_change_status ( PRO_XDEF_DYNAMIC );    // 6-15-92 VG
        UpdateData();
    }

    virtual ~base_program_resource_object()    // destructor, free allocated memory
    { 
        if ( xdefault_string ) free (xdefault_string );
        if ( default_value )   free (default_value);
        if ( current_value )   free (current_value);
    }
};

class int_resource : public base_program_resource_object
{
    private :

    int actual_value;  // data for int class.

    public :

    int_resource ( int resource_type, // set resource type ?
                   char *XdefaultString,  // set xdefault resource match string
                   char *DefaultString,   // otherwise default value
                   char *CurrentString    // the objects current value.
        ) : base_program_resource_object ( resource_type, XdefaultString,
                                           DefaultString, CurrentString  )
    {  
        SetType ( PRO_INT_CLASS );
        actual_value = 0;
    }

    int GetValue();                      // returns current int value
    void SetValue ( int current_value ); // jam in value, backfill string
    int UpdateData();                    // update data in derived class
};

class double_resource : public base_program_resource_object
{
    private :

    double actual_value;

    public :

    double_resource ( int resource_type, // set resource type ?
                      char *XdefaultString,  // set xdefault resource match string
                      char *DefaultString,   // otherwise default value
                      char *CurrentString    // the objects current value.
        ) : base_program_resource_object ( resource_type, XdefaultString,
                                           DefaultString, CurrentString  )
    {  
        SetType ( PRO_DOUBLE_CLASS );
        actual_value = 0.0;
    }

    double GetValue(); // returns current double value
    int  UpdateData();      // update data in derived class
};

class string_resource : public base_program_resource_object
{
    private :

    char* actual_value;

    public :

    string_resource ( int resource_type, // set resource type ?
                      char *XdefaultString,  // set xdefault resource match string
                      char *DefaultString,   // otherwise default value
                      char *CurrentString    // the objects current value.
        ) : base_program_resource_object ( resource_type, XdefaultString,
                                           DefaultString, CurrentString  )
    {  
        SetType ( PRO_STRING_CLASS );
        actual_value = NULL;
    }

    char* GetValue(); // returns current char* value
    int  UpdateData();      // update data in derived class
};

class color_resource : public base_program_resource_object
{
    private :

    signed int actual_color;    // global colormap index, suitable for entry in XSetForeground call.
    int Gcm_index;        // where it lives when inside a Gcm object
    int black_white_mode; // are we initialized in mono mode ?
    Colormap cmap;        // colormap reference
    Display *dp;          // display reference

    public : 

    color_resource ( int resource_type, // set resource type ?
                     const char *XdefaultString,  // set xdefault resource match string
                     const char *DefaultString,   // otherwise default value
                     const char *CurrentString    // the objects current value.
        ) : base_program_resource_object( resource_type, XdefaultString,
                                          DefaultString, CurrentString  )
    {             
        SetType ( PRO_COLOR_CLASS );
        dp = NULL;
        actual_color = -1;
        black_white_mode = -1;
        Gcm_index = -1;
    }

    ~color_resource ()
    {    
        release_color();  // deallocs x color from cmap.
    }

    signed int GetValue();                                   // returns current int value
    int  UpdateData();                                 // update data in derived class
    int  initialize ( Display *display, Colormap colormap, int mono_preference );   // additional initialization
    void release_color(); 
	                             // deallocs x color from cmap.
    void SetGcmIndex( int value );
};

class font_resource : public base_program_resource_object
{
    private :

    Display *dp;
    XFontStruct* actual_font;  // font actual value 
    int Gcm_index;     // where it lives when inside a Gcm object
    int font_height;   // how tall this font is
    int font_decent;   // how far below the line is goes
    int total_height;  // how tall totally...

    public :

    font_resource ( int resource_type, // set resource type ?
                    const char *XdefaultString,  // set xdefault resource match string
                    const char *DefaultString,   // otherwise default value
                    const char *CurrentString    // the objects current value.
        ) : base_program_resource_object( resource_type,
                                          XdefaultString, DefaultString, CurrentString  )
    {  
        SetType ( PRO_FONT_CLASS );
        dp = NULL;
        actual_font = NULL; 
        font_height = 0;
        font_decent = 0;
        total_height = 0;
        Gcm_index = -1;
    }

    ~font_resource()            // destructor
    {
        release_font();
    }
    XFontStruct* GetFont(); 
    int GetFontHeight(); 
    int GetFontDecent();
    int initialize ( Display *display );  // additional initialization
    void release_font();                   // deallocs x font
    int  UpdateData();                     // update data in derived class
    void SetGcmIndex( int value );
    int  GetGcmIndex();
};

class bitmap_resource : public base_program_resource_object
{
    private :

    Pixmap actual_bitmap;       // the actual bitmap data
    unsigned int actual_width;  // size, when created
    unsigned int actual_height;
    int Gcm_index;              // where it lives when inside a Gcm object
    Display *dp;                // display reference
    Window wn;                  // a window ID for creation

    public : 

    bitmap_resource ( int resource_type, // set resource type ?
                      char *XdefaultString,  // set xdefault resource match string
                      char *DefaultString,   // otherwise default value
                      char *CurrentString    // the objects current value.
        ) : base_program_resource_object( resource_type,
                                          XdefaultString, DefaultString, CurrentString  )
    {             
        SetType ( PRO_BITMAP_CLASS );
        actual_bitmap = None;
        dp = NULL;
        wn = None;
        Gcm_index = -1;
        actual_width = 0;
        actual_height = 0;
    }

    ~bitmap_resource ()
    {    
        release_bitmap();  // deallocs x color from cmap.
    }

    Pixmap GetValue();
    int  UpdateData();                     // update data in derived class
    void release_bitmap();     
};

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1990 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// Photo class 12/20/89 VG
// photo rev 2 6-5-90 VG
// bitmap/stipple object 7-11-90 VG
// static char *STIPPLE_HXX_SCCS = "%Z% %G% %I% %M% LTX";

class Stipple  // bitmap based object
{ 
   private : 
     Display *dP;

   public:  
     Pixmap stipple_pixmap;  // mono only icon
     unsigned int stipple_w, stipple_h; // icon w,h 

     Stipple (char *disk_file, Display *displayP, Window swid );
     ~Stipple ();
     int load (char *disk_file, Display *displayP, Window swid );  
     Pixmap getStipple() { return (stipple_pixmap); }
     int swidth() { return (stipple_w); }
     int sheight() { return (stipple_h); }
};    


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
// graphics context manager  12/20/89 VG
// Gcm enhanced version       6/21/91 VG
// added Cursors              1/16/93 VG
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******
//
// static char *gcm_enh_hxx_SCCS = "%Z% %G% %I% %M% LTX";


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
        const char *named_color,   // what you want
        const char *xdef_name,     // what to search for
        const char *tool_name,     // what tool
        int       mono_color      // what mono color should it be
        );   

    int init_font  // creates and loads a font resource
    (
        int index,               // which location
        Display*  displayP,      // display_pointer
        const char      *named_font,   // what you want
        const char      *xdef_name,    // what to search for
        const char      *tool_name     // what tool
        );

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

    void change_font_in_gc  // changes font assigned to a gc
    (  // assign font links a font index ( 0-MAX) to a GC index (0-MAX)
        int which_font,   // font index ( 0-5 )
        int which_gc      // GC index ( 0-5 )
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


    ///////////////////////////////////////////////////////// cursor methods  1-16-93 VG

    void change_window_cursor ( Window window_id, int gcm_cursor_number );

};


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
//   coordinate system object  11/22/89 VG
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******, that means YOU, neela!
//  9-20-93 VG added DebugDump() nad initializing values in constructors.
//
//                          
// static char *coord_hxx_SCCS = "@(#) 9/20/93 8.3 coord.hxx LTX";
                             
#ifndef __math_h
#endif

#ifndef _XLIB_H_
#endif

class COORD  // the base coordinate system
{
  protected:             
    int wsx, wsy;                // workspace origin,
    int wsw, wsh;                // workspace extents
    int vpw, vph;                // viewport extents
    int translatex, translatey;  // viewport origin
    float scalex, scaley;        // default scaling factors

  public:      
    signed int swid;          // public subwindow id
    COORD () 
    {
        wsx = 0;
        wsy = 0;         // workspace origin,
        wsw = 32000;
        wsh = 32000;     // workspace extents
        vpw = 0;
        vph = 0;         // viewport extents
        translatex = 0;
        translatey = 0;  // viewport origin
        scalex = 1.0;
        scaley = 1.0;    // default scaling factors
        swid = 0;
    }

    virtual ~COORD() {}
    virtual void setLimits ( int xorigin, int yorigin, int xextent, int yextent ); // define limits 
    virtual void setViewportOrigin ( int transx, int transy );                     // viewport origin
    virtual void setViewportExtents ( int vmin, int vmax );                        // viewport limits 
    virtual int tX();               // returns current translateX (viewport origin)
    virtual int tY();               // returns current translateY (vp origin)
    virtual int wsW();              // returns workspace X extent ( ws origin is assumed to be 0,0 )
    virtual int wsH();              // returns workspace Y extent
    virtual int vpW();              // returns viewport X extent
    virtual int vpH();              // returns viewport Y extent
    virtual void setScaling( float xscale, float yscale ); // define scaling factors 
    virtual float sfX();            // returns current X scaling factor 
    virtual float sfY();            // returns current Y scaling factor 
    virtual int sX ( int valueX );  // return scaled X coordinate
    virtual int sY ( int valueY );  // return scaled Y coordinate
    virtual int dX ( int valueX );  // return unscaled X coordinate
    virtual int dY ( int valueY );  // return unscaled Y coordinate
    virtual int sTX ( int valueX ); // return scaled X coordinate - offset
    virtual int sTY ( int valueY ); // return scaled Y coordinate - offset
    virtual int dTX ( int valueX ); // return unscaled X coordinate + offset
    virtual int dTY ( int valueY ); // return unscaled Y coordinate + offset
    virtual signed int get_window_id ()  {   return swid; }
    signed int getSwid () { return swid; }      
    void setSwid ( signed int wid ) { swid = wid; }      
    void clearWindow( Display *display_pointer ); // clears "swid" window, and flushes 3-16-93 VG
    virtual void DebugDump();  // 9-20-93 VG
};       

class sCOORD  : public COORD  // float scaling coordinate system
{
};       

class iCOORD  : public COORD  // integer scaling coordinate system
{
    private :
    int iscaleX;                // scale factor to apply
    int iscaleY;                

    public :
    iCOORD()
    {
        wsx = 0;
        wsy = 0;          // workspace origin,
        wsw = 32000;
        wsh = 32000;      // workspace extents
        vpw = 0;
        vph = 0;          // viewport extents
        translatex = 0;
        translatey = 0;   // viewport origin
        scalex = 1.0;
        scaley = 1.0;     // default scaling factors
        swid = 0;
        iscaleX = 0;      // scale factor to apply
        iscaleY = 0;                
    }
    void setScaling( float xscale, float yscale ); // define scaling factors 
    float sfX();            // returns current X scaling factor 
    float sfY();            // returns current Y scaling factor 
    int sX ( int valueX );  // return scaled X coordinate
    int sY ( int valueY );  // return scaled Y coordinate
    int dX ( int valueX );  // return unscaled X coordinate
    int dY ( int valueY );  // return unscaled Y coordinate
    int sTX ( int valueX ); // return scaled X coordinate - offset
    int sTY ( int valueY ); // return scaled Y coordinate - offset
    int dTX ( int valueX ); // return unscaled X coordinate + offset
    int dTY ( int valueY ); // return unscaled Y coordinate + offset
    void DebugDump();  // 9-20-93 VG
};       


#endif







