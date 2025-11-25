/*
 * include file for plot_pad.cxx
 *
 * Revision History:
 *
 *      14-Oct-94   alam    changed PLOT_WINDOW_MINIMUM_HEIGHT to 380 to show full stats
 *      07-Jun-94   alb     added XtPointer parameter to bannerCallBack
 *      15-may-94   alb     added typedef APP_MODE, app_mode member, and
 *                          APP_MODE argument to constructor
 *      04-apr-94   alb     added externs declarations: plot_window_name, 
 *                          uic_file_name, app_resource_name
 *      04-mar-94   alb     added prototype of status page style constructor
 *                          stplot member, statusPage() inline
 *      04-mar-94   sherryl Changed PlotPad constructor to take display and mgeom
 *                              instead of requiring them to be global variables.
 *      02-mar-94   sherryl Original version pushed into 5.0 DSEE src_lib.
 *      08/09/93    dmax    - Original
 */

#ifndef PLOT_PAD_HXX
#define PLOT_PAD_HXX

#include <util/ltx_trans_path.h>
#include "include/plot_area.hxx"
#include "include/interface.hxx"
#include "include/bpagemgrw.hxx"
#include "include/tpad.hxx"
#include "include/list.hxx"


// define plot_pad constants for defaults of application
#define     MENUBAR_HEIGHT                      35
#define     PLOT_WINDOW_MINIMUM_HEIGHT          380

#define PLOT_GEOM           "465x350+350+545"
#define DFLT_WIDTH           465
#define DFLT_HEIGHT              350
#define DFLT_FONT           "variable"
#define DFLT_BACKGRND       "White"
#define DFLT_FOREGRND       "Black"


/* structure to contain all plotter command line options */
typedef struct 
    {                              
    String      plot_geom; 
    String      font_pattern;
    long        background;
    long        foreground;
    } plotter_args;
typedef plotter_args *plotter_args_ptr;
extern  plotter_args  plot_args;    // global instance of the above structure 

// application mode: APP_PLOT (plotter), APP_DPLOT (dplot), APP_STATUS_PAGE(debugger)
typedef enum {APP_PLOT, APP_DPLOT, APP_STATUS_PAGE} APP_MODE;

class PlotPad
    {
    public:
        TEXT        stackTitle [256];          // Stack's title
        BOOL        working;                   // TRUE if working stack

        PLOT_AREA   *plotArea;                 // Plotting Area
        BanneredPageManagerWidgetType *banner; // The banner

        INTERFACE   *userConfigInterface;      // Menubar
        Widget      plotMenu;
        Widget      panel;

        TranscriptPad   *tpad;                 // The transcript pad
        COUNT           padHeight;             // Height of Transcript Pad
        BOOL            padOn;                 // YES if pad is on

        Widget      plotShell;                 // Main Shell for plot window
        Widget      plotWindow;                // Widget for main window
        Widget      paneWindow; 
        APP_MODE app_mode;                     // APP_PLOT or APP_DPLOT


        VOID  becomeWorking();                 // Makes it the working stack
        VOID  transferToWork ();               // Moves plot to workstack

        VOID  toggleTPad ();

        VOID  clear ();                        // Clears plots from stack
        VOID  quit ();                         // Quits the current stack

        PlotPad  (Display *display, windowGeometry mgeom, 
                  TEXT *title = NULL, APP_MODE appmode = APP_PLOT); 

        // constructor used by debugger StatusPage class
        PlotPad (BanneredPageManagerWidgetType *ban, Widget plotshell, 
                 PLOT_AREA *plotarea);  

        ~PlotPad (VOID);  
 
        BOOL stplot;     // YES if instantiated by debugger status display

        BOOL statusPage()
            { return stplot; }

    };



DEFINE_LIST (PlotPad *, PLOT_PAD_LIST, NULL);   // List of Plot Pad Pointers
extern PLOT_PAD_LIST plotPadList;
extern PLOT_AREA     *pa;                       // Current Pointer 
extern TEXT plot_window_name[];
extern TEXT uic_file_name[]; 
extern TEXT app_resource_name[]; 
extern APP_MODE app_mode;

extern VOID cmd_err_trap  (const char *);

// Support Non-Member Functions
extern Widget   shellOf            (Widget w);
extern PlotPad *get_plot_window    (Widget w);
extern PlotPad *get_plot_window    (TEXT *name);
extern VOID     match_pa           (Widget w);
extern PLOT_ID  current_id         (Widget w);

extern VOID            do_newStack        (Widget w, BOOL empty, const char *name);
extern VOID            remove_plot (TEXT *name);
extern VOID            addStack    (TEXT *name, TEXT *stack);
extern VOID            addWork    (TEXT *name);

// The CallBacks - for banner, pad, and menu
extern VOID     bannerCallBack     (TEXT *name, XtPointer);
extern VOID     padCB              (Widget w, XtPointer data, XtPointer);
extern VOID     plot_cmd_processor (Widget w, XtPointer data, XtPointer);


#endif
