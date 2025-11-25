/* This source file is the Property of LTX Corporation    */
/*    Copyright 1991 LTX Corporation, Westwood, MA        */
/*               All rights reserved                      */

/*  Revision History:
 *
 *      95-12-06    alam    Added support for printing from a constant pixmap and WYSIWYP
 *      03/04/94    alb     Add currentOffset method, stpg parameter to 
 *                          constructor, stplot member to class, 
 *                          statusPage() inline
 *      02-mar-94   sherryl Original version pushed into 5.0 DSEE src_lib.
 *      08/24/93    dmax    Placed tearoff and print function in Plot Area.
 *      07/28/93    dmax    Merged xgc functionality directly into plot_area
 *                          xgc was dependent on plot_area, and separating
 *                          them required unnecessary indirection.
 *      06/24/93    dmax    Added an xsetfill and xresetfill member function
 *                          for pattern drawing. xgc class moved to its own
 *                          file.
 *      10/23/91    REC     Removed X graphics context from the plot_area
 *                          class.  Now the PLOT_AREA class uses an instance
 *                          of an XGC class when dealing with X graphics
 *                          context.
 *      10/21/91    REC     added method xsetclipwindow, which sets up
 *                          a clipping window inside the plotting area.
 *                          added method "", which 
 *      10/16/91    REC     Implemented cursor control methods for setting
 *                          cursor colors and establishing cursor shape from
 *                          bitmap data.  
 *      10/15/91    REC     implemented member function xsetcoordinate_origin
 *                          which establishes x and y offsets to be used in
 *                          ALL subsequent graphics operations.
 *      10/04/91    REC     provided coordinate, position, window
 *                          and offset types (which aid in port
 *                          from Apollo GPR to X
 *      10/01/91    REC     added drawing routines for basic drawing
 *                          line, box, circle, text strings, etc
 *      09/22/91    REC     added public methods for setting and
 *                          retrieving current mouse coordinates
 *      09/21/91    REC     added public methods for handling 
 *                          graphics contexts in X
 *      09/12/91    REC     initial creation
 */

#ifndef PLOT_AREA_HXX
#define PLOT_AREA_HXX

#include <util/ltx_trans_path.h>
#include <X11/Intrinsic.h>
#include <X11/Xlib.h>
#include "include/ltx_std.h"
#include "include/ltxprint.hxx"

typedef struct
    {
    int   x_pos;
    int   y_pos;
    unsigned int  width; 
    unsigned int  height;
    } windowGeometry;


// font id's for small, regular and bold fonts
#define     CFID        3                       // Current Font
#define     SFID        0
#define     RFID        1
#define     BFID        2

// line-style id's
#define     LSOLID      0
#define     LDASHED     1


// define constants pertaining to X (to facilite drawing)
#define     FULL_CIRCLE_X_ANGLE       (360 * 64)
#define     MAX_X_COLORS              169

//note the old code compiles ok with GNU but not with SUNpro, there's no easy
//way to fix it without change the class, so here it is - yux
const int PLOT_AREA_nColors = 32;

// Declare these because the friend statement no longer does this.
VOID pa_mouse_handler   (Widget, caddr_t, XEvent *);
VOID pa_refresh_handler (Widget, caddr_t, XExposeEvent *);

class PLOT_AREA
    {
    private:
        static const int nColors; // Number of defined colors
        static const TEXT *defaultColorTable[PLOT_AREA_nColors];

    public:
        Widget         id;
        windowGeometry geom;
        BOOL           isColor;       // YES if Color Display, NO for B/W
        GC             xgc;           // Graphics / Text Graphics Contexts
	
        GPA_POS  mp;                  // current mouse position
        VOID     setmousepos (PA_COORD x, PA_COORD y);

        // Fonts
        XFontStruct *sfd;                            // small   font
        XFontStruct *rfd;                            // regular font
        XFontStruct *bfd;                            // bold    font
        XFontStruct *cfd;                            // current font pointer
        

        // graphics output routines
        VOID  xsetfill       (INT);
        VOID  xresetfill     ();
        VOID  xdrawline      (PA_COORD, PA_COORD, INT GCfunction = GXcopy);
        VOID  xdrawbox       (PA_COORD, PA_COORD, PA_COORD, PA_COORD, BOOL,
			      INT GCfunction = GXcopy);
        VOID  xdrawcircle    (GPA_POS, COUNT, BOOL, INT GCfunction = GXcopy);
        VOID  xclearwindow   ();
        VOID  xcleararea     (PA_COORD, PA_COORD, PA_COORD, PA_COORD);

        // text output routines
        VOID  xdrawstring (const char *s);
        VOID  xdrawcolorstring (TEXT *s, COUNT fg_color);

        // misc graphics routines
        VOID  xmove                 (PA_COORD x, PA_COORD y);
        VOID  xsetcoordinate_origin (GPA_POS);
        VOID  xsetclipwindow        (WINDOW_TYPE clip_wind);

        // graphics context routines
        VOID  setGCFont (INT);
        VOID  setGCFunction (INT mode);
        VOID  setGCForeground (COUNT color);
        VOID  setGCLineStyle  (COUNT ls, COUNT scale);
        VOID  saveColors ();
        VOID  restoreColors ();
        VOID  saveGCLineStyle ();
        VOID  restoreGCLineStyle ();
        VOID  saveFont ();
        VOID  restoreFont ();
	
        VOID  tearoff();
        VOID  print (TEXT *prn);               // Prints to printer 'prn'
        VOID  currentOffset (OFFSET &offset);   // returns x_offset, y_offset values

        // utility methods
        PA_COORD  getmousexcoord ()     { return(mp.x_coord);             }
        PA_COORD  getmouseycoord ()     { return(mp.y_coord);             }
        PA_COORD  getpawidth ()         { if (wysiwyp)
                                              return (geom.width);
                                          else
                                              return ltxprint_width;      }
        PA_COORD  getpaheight ()        { if (wysiwyp)
                                              return (geom.height);
                                          else
                                              return ltxprint_height;     }
        INT       getgcfontid ()        { return(cpfid);                  }
        INT       getgcfontheight ()    { return(cfd->ascent +
                                                 cfd->descent);           }
        INT       getgcfontwidth ()     { return(cfd->max_bounds.width);  }
        INT       getgclinestyle ()     { return(lid);                    }
        INT       getgclinedashscale()  { return(dscale);                 }
        Display   *getDisplay()         { return(display);                }
        COUNT     getdisplayplanes()    { return (DefaultDepthOfScreen
                                                  (XtScreen(id)));        }
        Window    xwin ();             
        BOOL statusPage()              { return stplot; }
	
        // Virtual Screen Support
        Pixmap virtualScreen;              // Offscreen Bitmap
        VOID   updateVirtualScreen ();     // pops it onto the screen
        VOID   refresh ();
        BOOL   VSwrite;
        BOOL   disableRefresh;


        // Constant Pixmap Support
        Pixmap constPmap;
        BOOL wysiwyp;
        INT ltxprint_width;                 //width of the constant size pixmap
        INT ltxprint_height;                //height of  the constant size pixmap


        // constructor 
        // stpg: YES means instantiated by debugger status display
        PLOT_AREA (Widget, windowGeometry, BOOL stpg = NO, BOOL wysiwyp = YES);

        // Initializes things that require the widget to already be realized
        // including, setting cursors, graphics contexts, color maps, etc....
        VOID initialize (const char *newColors = NULL);

        // friend methods - used as X event handlers for  plotting area
        friend VOID pa_mouse_handler   (Widget, caddr_t, XEvent *);
        friend VOID pa_refresh_handler (Widget, caddr_t, XExposeEvent *);


    private:
        PA_POS         cp;                 // plotter maintains notion
                                           //       of "current position"
        INT            cpfid;              // Its id
        XGCValues      xgcvalues;          // X graphics context values
        Display        *display;           // X display pointer
        Window         xw;                 // X window - plotting area widget
        Pixmap         cross_pm,
                       arrow_pm,           // X Cursor pixmaps
                       d_arrow_pm;
        XColor         cfg, cbg, xrgb;     // cursor colors
        Cursor         pa_cursor;
        COUNT          x_offset, y_offset;
        COUNT          dscale;             // dash
        COUNT          dashtype;
        COUNT          savedashtype;
        COUNT          lid;                // line-style id
        COUNT          linestyle;          // LineStyle
        COUNT          savelinestyle;
        XFontStruct    *savefont;

        // Colors
        Colormap xgccolormap;
        Pixel    fc;
        Pixel    fcolor;             // Current Colors
        Pixel    fsc;                // Saved Colors
        Pixel    black, white;       // B/W - common colors...
        Pixel    colors [PLOT_AREA_nColors];
        VOID     init_colors (const char *newColors);
        BOOL stplot;                    // YES if instantiated by debugger
                                    // status display
    };


extern PLOT_AREA  *pa; 
extern INT        fontHeight  (INT fontID);
extern INT        fontWidth   (INT fontID);


#endif
