////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//	   a capital letter
//	 * Member variables begin with m_
//	 * Local variables begin with a lowercase letter
//	 * Constants are all-caps
//
//    2) Function names
//	 * Global functions and public member functions begin with a capital
//	   letter
//	 * module-local functions and private and protected member functions
//  	   begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//	   code or complete code block below them
//	 * Floating comments (no-contiguous code) apply generally to more
//	   than the first commented code section below them
//	 * Extended comments (blank // comment lines before and after) apply
//	   to entire routine or line groups until next extended comment
//
//
// This file contains code for initialization, client message dispatch, and
// setting and reading X resources.
//

#include <stdlib.h>
#include <locale.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <rtm.hxx>
#include <EV_Comm.hxx>
#include <ev_signal.hxx>
#include <common_code.hxx>
#include "include/ProgRes.hxx"
#include "include/bgo_base.hxx"
#include <evx_commands.hxx>
#include <motif_common.hxx> // Only for WindowID global for EV_CURTP->Register()
#include <ev_motif_common.hxx>
#include "include/primitives.h"
#include "include/tr_typedefs.h"
#include "EVO_SpecCompat.hxx"
#include "ZipperTable.hxx"
#include "array_typedefs.hxx"
#include "pt.hxx"
#include "patTool.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#ifndef SWTO_HXX
#endif
#ifndef WNID_HXX
#include <wnid.hxx>
#endif
#include <chrono>

#include "crash_handler/CrashHandler.h"
#include "stgcore/licensing/client/Check.h"
LICENSE_CHECK_WITH_GUI_ERROR("Development");

// 4gl/primitives/XdefaultDialog.cxx apparently has no header file???
void evm_initialize_xdefault_list ();
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,
     	const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
int tool_fatal_X11_errors ( Display * );
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error );
void initialize_gcm();
const char *ExtractPatternNameFromWFDataLog(EVW_WFDataLog *wfdLog, int cycle, int vsegid);

// tasatrya, SPR155654, 02 June 2015
void readCapData(PatToolApp *patApp);

Display *TheDisplay;
EV_Comm *ParentComm = NULL;
// evm_dashboard *idashboard = NULL; // 86643 to help with 129693 02-01-2011 
static char *overlay_object_name = NULL; // for object overlay 9/28/04 VG
#if 0
SwPatObject *swtest = NULL;
#endif
// The single pattern display window of this pattern tool.  Use of this
// variable should be seen as a flag for problems in converting to
// multi-window operation.
PatToolApp *ThePatApp = NULL;

// X resource specified options
AppResourceData AppResources;

// Xdefaults dialog
XDefaultsDialog XDefDialog;

// Flag for self-modification of TIPattern objects, set temporarily to TRUE
// by routines in this tool when they modify or delete an open TIPattern
// object, and don't want the change to trigger the reloading or clearing
// that a change by another pattern tool would otherwise force.
int IgnoreNotify = FALSE;

//To Unregister patternTool before exiting
void tool_cleanup(int sig = 0);
Gcm *gcm = NULL;

static void xDefaultsCB(Widget w, XtPointer clientData, XtPointer callData);
static void fatalErrorHandler(int sig, int code, sigcontext *scp, char *addr);
static void changeDisplayedObject(PatToolApp *window);
static void clientMessageHandler(Widget, XtPointer callData, XEvent *event,Boolean *);
static void load_object_on_start( PatToolApp *pta ); // start the timer to load an object on tool start

#define cellpin_groups_width 16
#define cellpin_groups_height 16
// c++0x and higher do not allow narrowing conversion (from int to char) in {}
// cast to char explicitly instead
static char cellpin_groups_bits[] = {
    char(0xff), char(0xff), char(0xff), char(0xe1), char(0x7f), char(0xdc), char(0x3f), char(0xd6), char(0x1f), char(0xaa), char(0x01), char(0xb6),
    char(0x21), char(0xaa), char(0x21), char(0xb6), char(0x21), char(0xaa), char(0x01), char(0xb6), char(0x1f), char(0xaa), char(0x3f), char(0xd6),
    char(0xff), char(0xdc), char(0xff), char(0xe3), char(0xff), char(0xff), char(0xff), char(0xff)};
Pixmap pin_groups_pix = None;

// Application (non-widget) resource definitions.  Note that most of the
// default values entered here are overridden by fallback resources, so that
// the Xdefaults dialog can see them in string form.
static XtResource AppResourceSpecs[] = {
  { (String)"headerEditFont", (String)"HeaderEditFont", XmRFontStruct, sizeof(XFontStruct *),
      XtOffsetOf(AppResourceData, headerFont), XmRString, (void*)"fixed"},
    {(String)"headerEditTitleFont", (String)"HeaderEditTitleFont", XmRFontStruct,
      sizeof(XFontStruct *), XtOffsetOf(AppResourceData, headerTitleFont),
      XmRString, (void*)"fixed"},
    {(String)"headerEditForeground", (String)"HeaderEditForeground", XmRPixel, sizeof(Pixel),
      XtOffsetOf(AppResourceData, headerFG), XmRString, (void*)"black"},
    {(String)"headerEditBackground", (String)"HeaderEditBackground", XmRPixel, sizeof(Pixel),
      XtOffsetOf(AppResourceData, headerBG), XmRString, (void*)"#e5e5e5"},
    {(String)"headerEditTitleBackground", (String)"HeaderEditTitleBackground", XmRPixel,
      sizeof(Pixel), XtOffsetOf(AppResourceData, headerTitleBG),
      XmRString, (void*)"#cccccc"},
    {(String)"readOnlyBackground", (String)"ReadOnlyBackground", XmRPixel, sizeof(Pixel),
      XtOffsetOf(AppResourceData, readOnlyBG), XmRString, (void*)"#F4E5D6"},
    {(String)"selectBackground", (String)"selectBackground", XmRPixel, sizeof(Pixel),
      XtOffsetOf(AppResourceData, headerSelectBG), XmRString, (void*)"#bbbbbb"},
    {(String)"headerEditMarginWidth", (String)"HeaderEditMarginWidth", XmRInt, sizeof(int),
      XtOffsetOf(AppResourceData, headerMarginWidth), XmRString, (void*)"3"},
    {(String)"headerEditMarginHeight", (String)"HeaderEditMarginHeight", XmRInt, sizeof(int),
      XtOffsetOf(AppResourceData, headerMarginHeight), XmRString, (void*)"2"},
};

// List of resources to be displayed in the Xdefaults dialog
const int N_DIALOG_RESOURCES = 28;
static const char *DialogResourceNames[N_DIALOG_RESOURCES] = {
    	"cellColor10", "cellColor9", "cellColor8", "cellColor7", "cellColor6",
    	"cellColor5", "cellColor4", "cellColor3", "cellColor2", "cellColor1",
	"headerEditTitleBackground", "headerEditBackground",
	"readOnlyBackground", "headerEditForeground", "headerEditTitleFont",
	"headerEditFont", "prohibColor", "failColor", "headerBackground",
	"headerSignalBoldFont", "headerSignalFont", "headerTitleFont",
	"selectBackground", "patternForeground", "patternBackground",
	"boldPatternFont", "patternFont", "scanWrapMargin"
};
	
// ProgRes.hxx resource types for each of the Xdefaults dialog resources used
// for putting the resources in the ProgRes.hxx form required by the dialog
static int DialogResourceTypes[N_DIALOG_RESOURCES] = {
	PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS,
	PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS,
	PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS,
	PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_FONT_CLASS, PRO_FONT_CLASS,
	PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS, PRO_FONT_CLASS,
	PRO_FONT_CLASS, PRO_FONT_CLASS, PRO_COLOR_CLASS, PRO_COLOR_CLASS,
	PRO_COLOR_CLASS, PRO_FONT_CLASS, PRO_FONT_CLASS, PRO_INT_CLASS};
	
// At startup, before Xt converts the resource names to values, copies are made
// of the dialog-resource value strings, so they can be passed to ProgRes.hxx
static char *DialogResourceValues[N_DIALOG_RESOURCES];

// When the Xdefaults dialog is invoked, Progres.hxx-style resource
// definitions are stored here for access by the dialog.  If a change is
// made to a resource in the dialog, these resource objects maintain the
// font/color allocation for the resource.
static base_program_resource_object *ProgRes[N_DIALOG_RESOURCES];

void UpdateStatus ( const char* string ) //86643 5/12/2004 VG 
{
  // 129693 02-01-2011 to help with verification also done in R15.7
  if (ThePatApp)
    ThePatApp->UpdateStatus(string);
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  // 129693 02-01-2011 to help with verification also done in R15.7
  if (ThePatApp)
    ThePatApp->AlertStatus ( string );   
}

// for future UDIG work, a self-monitor for memory usage.
//
// http://stackoverflow.com/questions/1558402/memory-usage-of-current-process-in-c
// This is a terribly ugly and non-portable way of getting the memory usage, but 
// since getrusage()'s memory tracking is essentially useless on Linux, reading 
// /proc/pid/statm is the only way I know of to get the information on Linux.
// 
// VG added ALL member, for those who just want a value...
// removed lib and dt members, they are not used in linux
typedef struct {
  unsigned int size, resident, share, text, lib, data, dt, ALL;
} statm_t;

void read_off_memory_status(statm_t& result)
{
  char statm_path[80];
  sprintf ( statm_path, "/proc/%d/statm", getpid());
  FILE *ff = fopen( statm_path, "r");
  if(ff)
    {
      if( 7 != fscanf(ff,"%u %u %u %u %u %u %u",
		      &result.size,
		      &result.resident,
		      &result.share,
		      &result.text,
		      &result.lib,
		      &result.data,
		      &result.dt ))
	{
	  result.size=0;
	  result.resident=0; 
	  result.share=0;
	  result.text=0; 
	  result.lib=0;
	  result.data=0; 
	  result.dt=0;
	}
      result.ALL = result.size + result.resident + result.share + result.text + result.data; //+ result.lib + result.dt
      fclose(ff);
    }
}

//   statm_t mymemory;
//   read_off_memory_status(mymemory);
//   printf ( "process memory usage = %ld (%ld %ld %ld %ld %ld)\n",
//   mymemory.ALL, mymemory.size, mymemory.resident, mymemory.share, mymemory.text, mymemory.data );

#define MEMACCESS 10000

signed int lastmem = 0L;
void memory_timer ( XtPointer parenptr, XtIntervalId myid )
{
  statm_t mymemory;
  read_off_memory_status(mymemory);
  
  if ( lastmem != mymemory.ALL ) 
    {

    TR_DEBUG6(PATTERN_TOOL, BIT_2, 0, "patternTool process memory usage = %ld (siz%ld res%ld shr%ld txt%ld dat%ld)",
	       mymemory.ALL, mymemory.size, mymemory.resident, mymemory.share, mymemory.text, mymemory.data ); 
//       printf ( "patternTool process memory usage = %ld (siz%ld res%ld shr%ld txt%ld dat%ld)\n",
// 	       mymemory.ALL, mymemory.size, mymemory.resident, mymemory.share, mymemory.text, mymemory.data );
      lastmem = mymemory.ALL;
    }
  
  PatToolApp *pta = (PatToolApp *)parenptr;
  if (pta) 
    XtAppAddTimeOut( XtWidgetToApplicationContext(pta->GetShell() ), 
		     MEMACCESS, 
		     (XtTimerCallbackProc)memory_timer, 
		     (XtPointer)pta );  
}

//
// Pattern tool main program
//
int tr_main(int argc, char **argv)
{
    DisplayP = NULL; // 08-26-2004 91722 MEM
    WindowID = 0;

    // Set locale for C library functions
    setlocale(LC_CTYPE, "");
    XtSetLanguageProc (NULL, NULL, NULL);
    
    // Initialize toolkit and open display.

    XtToolkitInitialize();
    XtAppContext context = XtCreateApplicationContext();

    // Open the display, read X database and generic X command line args
    TheDisplay = XtOpenDisplay (context, NULL, APP_NAME, APP_CLASS, NULL,
    	    0, &argc, argv);
    if (!TheDisplay) {
	XtWarning ("Can't open display\n");
	exit(1);
    } 
    DisplayP = TheDisplay;// 08-26-2004 91722 MEM
        
    //    printf ("PatternTool(%d) declared DisplayP as %X at %s:%d\n", getpid(), DisplayP, __FILE__, __LINE__ );

    // Save a copy of resource values for the Xdefaults dialog, before the
    // XtConverters convert them into something it can't handle
    for (int i=0; i<N_DIALOG_RESOURCES; i++) {
	char *value = XGetDefault(TheDisplay, APP_NAME, DialogResourceNames[i]);
	DialogResourceValues[i] = value == NULL ? NULL : strdup(value);
    }
    
    // Set up signal and fatal error handlers
    ev_set_cleanup((void *)fatalErrorHandler);
    ev_signal_handler( (void*)fatalErrorHandler);
    
    // Process command line arguments (all we have is -shmptr), and find the
    // EV_Comm object.  (XtOpenDisplay has removed the arguments it handles)
    if (argc == 3 && !strcmp(argv[1], "-shmptr")) {
    	EV_CommPtr tt_shmptr(argv[2]);
        ParentComm = tt_shmptr.dref();
    	if (ParentComm == NULL) {
	    fprintf(stderr, "patternTool: invalid or failed -shmptr reference");
	    exit(1);
	}
    } else if (argc != 1) {
	fprintf(stderr, "usage: patternTool [-shmptr ptr]\n");
	exit(1);
    }

    TR_DEBUG1(PATTERN_TOOL, BIT_2, 0, "patternTool, ParentComm = %X", ParentComm );   
    // Make X errors come out the error tool
    // turn on our x error handlers. Note that we feed in our own fatal as we want to
    // try and clean up 79760 03/17/04 MEM
    evSetupX11ErrorHandlers((void*)tool_non_fatal_X11_errors, // 86384 06/08/04 MEM
                            (void*)tool_fatal_X11_errors);

    // setup crash handler
    stgcore::CommUtils::CrashHandler::getInstance()->enableCrashReporting(true);
    stgcore::CommUtils::CrashHandler::getInstance()->setToolName("PatternTool");
 
    // Put up the tool w/ the default display
    ThePatApp = new PatToolApp();
    TR_DEBUG1(PATTERN_TOOL, BIT_2, 0, "patternTool, ThePatApp = %X", ThePatApp );   
    
    // Fill in application resource values (allocates fonts an colors)
    XtGetApplicationResources(ThePatApp->GetShell(), &AppResources,
	    AppResourceSpecs, XtNumber(AppResourceSpecs), NULL, 0);
    
    // moved so that we get a decent windowid
    WindowID = XtWindow(ThePatApp->GetShell());// 08-26-2004 91722 MEM
    if (DisplayP == NULL || WindowID == 0){
        XtWarning("patternTool cannot create windows, exiting");
        exit(1);
    }
    TR_DEBUG1(PATTERN_TOOL, BIT_2, 0, "patternTool, WindowID = %X", WindowID);   

    // create the gcm after the PatToolApp has been created
    initialize_gcm();
    Pixel fg = gcm->get_color(GCM_BLACK);
    Pixel bg = gcm->get_color(GCM_WHITE);
    int planes = XDisplayPlanes( XtDisplay(ThePatApp->GetShell()), 
                                 DefaultScreen(XtDisplay(ThePatApp->GetShell())) );

    pin_groups_pix = XCreatePixmapFromBitmapData( XtDisplay(ThePatApp->GetShell()), 
                                                  XtWindow(ThePatApp->GetShell()),
                                                  (char*)cellpin_groups_bits, 
                                                  cellpin_groups_width, 
                                                  cellpin_groups_height,
                                                  fg, bg, planes );
    
    // Initialize communication with parent
    if (ParentComm != NULL) 
    {
      {
    	SharedMemory::lock shmLock;
        // pop magic 6-19-92 VG (whatever that means)
    	ParentComm->set_child_top_wid(XtWindow(ThePatApp->GetShell())); 
    	// register child for window notifies
        ParentComm->register_child(XtWindow(ThePatApp->GetShell()));
    	// install client message event handling function
      }
 
      XtAppAddTimeOut( context, 
		       MEMACCESS, 
		       (XtTimerCallbackProc)memory_timer, 
		       (XtPointer)ThePatApp ); 

       
      // If we were passed a pattern or fail log to display, do so
      //UDIG the tool isnt set up enough to load an object right here
      //  so we'll start a timer and wait till after the tool initializes
      //  to load the object stuffed in the parentcomm
      load_object_on_start(ThePatApp); // changeDisplayedObject
      TR_DEBUG0(PATTERN_TOOL, BIT_2, 0, "patternTool, called changeDisplayedObject()\n" );   

      if (ParentComm) 
      { // Tell parent we're up and it can restore its original (non-watch) cursor
    	SharedMemory::lock shmLock;
	ParentComm->notify_parent(EV_CURSOR_CHANGE);
      }
    }
    
    // Register for notification on changes to default waveform tables -- not needed in UDIG
    
    // Register for notification of changes to active pattern map which arrive
    // via EV_TEST_PROG dispatch message in clientMessageHandler. The WindowID
    // global variable is not used elsewhere, as far as I know (MWE).
    {
      SharedMemory::lock shmLock;
      EV_CURTP->Register();

      stgcore::CommUtils::CrashHandler::getInstance()->setTesterName(tr_sp->tester_name);
      const char *progName = EV_CURTP->GetProgName();
      if (progName)
          stgcore::CommUtils::CrashHandler::getInstance()->setApplicationName(progName);
    }
    ThePatApp->UiRegister ( ev_create_new_wnid(getenv("DISPLAY"), WindowID, EV_X_TOOL ) );
      TR_DEBUG0(PATTERN_TOOL, BIT_2, 0, "patternTool, register some objects, go to main loop\n" );   
 
      //moved the CME handler here, so it can load patterns if spawned from command line...
    XtAddEventHandler(ThePatApp->GetShell(), NoEventMask, TRUE, clientMessageHandler, ThePatApp);

#if 0
    swtest = new SwPatObject( XtWidgetToApplicationContext(ThePatApp->GetShell()),
			      "patternTool", ThePatApp->GetShell() );
     /// \todo FIXME need to add pattern map editor sheets to the swtest object.
    //  swtest->InsertSheet( PatMapEdit->GetWidget(), PatMapEdit );
#endif

    // Loop forever, processing events
    XtAppMainLoop(context);
    
    // Not reached (for picky compilers)
    return 0;
}

void initialize_gcm()
{
    // The pattern tool now uses gcms and ProgRes.hxx resource objects for
    // support dialogs as well as the purpose of using the enVision Xdefaults 
    // dialog, so they are now created by default and the instantiated gcm is
    // global
    
    // Create and initialize a Gcm
    Display *display = XtDisplay(ThePatApp->GetShell());
    gcm = new Gcm;
    gcm->set_display(display);
    gcm->set_screen(DefaultScreen(display));
    gcm->set_planes(XDisplayPlanes(display, gcm->get_screen()));
    gcm->set_cmap(DefaultColormap(display, gcm->get_screen()));
    if (gcm->get_planes() > 1 )
        gcm->color_init();
    else
        gcm->mono_init();

    gcm->init_tool_colors(APP_NAME);

    gcm->init_color( HEADING_COLUMN_COLOR, gcm->get_display(), gcm->get_cmap(),
                     "#C0C0C0", "headingColumnColor", APP_NAME, GCM_BLACK );

  //  gcm->init_font(GCM_FONT_0, display, "variable", "xdefFont", APP_NAME);
    gcm->init_tool_fonts(APP_NAME);

    gcm->scan_Xdefaults(APP_NAME);
    gcm->init_gc(-1, XtWindow(ThePatApp->GetShell()), GCM_TEXT_FONT, 0);
}

//
// Pop up the envision Xdefaults dialog to set resource values.
//
// This dialog requires lots of support from envision user-interface mechanisms
// that the pattern tool doesn't otherwise use, so setting it up is hairy and
// wastes resources.
//
// Note that this function is will fail in a multi-window pattern tool.  It's
// probably ok that it's not reentrant (you really only need one Xdefaults
// dialog) but it will not react well to having it's parent window destroyed,
// and re-creating it with a different parent probably has pitfalls as well.
//
void XDefaultsDialog::Show()
{
    // If the dialog has already been created, just pop it up
    if (m_dialog != NULL) {
	XtManageChild(m_dialog);
	RaiseShellWindow(XtParent(m_dialog));
	return;
    }
        
    // Create the dialog (why does this need to be done before the
    // resource list is created?)
    m_dialog = evm_create_xdefault_dialog(ThePatApp->GetShell(), gcm,
	    APP_CLASS, xDefaultsCB);
    Display * display = gcm->get_display();

    // Create and initialize ProgRes.hxx-style resources for the dialog,
    // using ascii values cached at application start-up time, before
    // the resources were converted.
    int i = 0;
    for (i=0; i<N_DIALOG_RESOURCES; i++) {
	const char *name = DialogResourceNames[i];
	char *value = DialogResourceValues[i];
	if (DialogResourceTypes[i] == PRO_COLOR_CLASS) {
	    ProgRes[i] = new color_resource(PRO_COLOR_CLASS, name,
		    value, value);
	    ((color_resource *)ProgRes[i])->initialize(display,
		    DefaultColormap(display, DefaultScreen(display)), 0);
	} else if (DialogResourceTypes[i] == PRO_FONT_CLASS) {
	    ProgRes[i] = new font_resource(PRO_FONT_CLASS, name,
		    value, value);
	    ((font_resource *)ProgRes[i])->initialize(display);
	    ((font_resource *)ProgRes[i])->SetGcmIndex(0);
	} else if (DialogResourceTypes[i] == PRO_INT_CLASS) {
	    ProgRes[i] = new int_resource(PRO_INT_CLASS, name, value, value);
	}
    	evm_add_xdefault_resource(ProgRes[i]);
    }
    evm_initialize_xdefault_list();

    // evm_initialize_xdefault_list triggers an unsuccessful attempt to read
    // current X resource values which have already been through the Xt
    // resource converters.  This can sometimes NULL-out the values stored
    // there.  This sets them back.
    for (i=0; i<N_DIALOG_RESOURCES; i++)
	ProgRes[i]->SetCurrentValue(DialogResourceValues[i]);
    
    // Mark all resources as unchanged so xDefaultsCB can figure out which
    // one was changed in the dialog
    for (i=0; i<N_DIALOG_RESOURCES; i++)
 	ProgRes[i]->set_change_status(PRO_XDEF_DYNAMIC);
   
    // Pop up the dialog
    XtManageChild(m_dialog);
}

//
// Called when an X resource gets changed by EnVision Xdefaults dialog
//
static void xDefaultsCB(Widget, XtPointer, XtPointer)
{
    // Figure out which resource was changed
    base_program_resource_object *changedProgRes = NULL;
    for (int i=0; i<N_DIALOG_RESOURCES; i++) {
	if (ProgRes[i]->get_change_status() == PRO_XDEF_FYI) {
	    changedProgRes = ProgRes[i];
	    break;
	}
    }
    if (changedProgRes == NULL)
	return;
    changedProgRes->set_change_status(PRO_XDEF_DYNAMIC);

    // Get the new value (color/font allocation was done by the dialog, and
    // cached in the program resource data structure, so no need to store it
    // in the XtConverter cache as well.  Just use it, and let allocation be
    // managed by the ProgRes.hxx code).
    XtArgVal value = 0;
    int type = changedProgRes->GetType();
    if (type == PRO_COLOR_CLASS)
	value = ((color_resource *)changedProgRes)->GetValue();
    else if (type  == PRO_FONT_CLASS)
	value = (XtArgVal)((font_resource *)changedProgRes)->GetFont();
    else if (type  == PRO_INT_CLASS)
	value = ((int_resource *)changedProgRes)->GetValue();
    
    // Set the resource in the pattern display widget and in the application
    // resources (don't bother trying to figure out which the resource belongs
    // to).  At this writing, all application resources are for the signal
    // header editor and the pattern map editor, so to apply new app resources,
    // just refresh them.
    ThePatApp->SetPatDispResource(changedProgRes->GetXdefaultString(), value);
    XtVaSetSubvalues(&AppResources, AppResourceSpecs,XtNumber(AppResourceSpecs),
	    changedProgRes->GetXdefaultString(), value, NULL);		// 32_to_64_porting
}

//
// Handle X ClientMessage events, which bring dynamic update information
// from other EnVision tools and processes.
//
static void clientMessageHandler(Widget, XtPointer callData, XEvent *event,Boolean *)
{
    PatToolApp *patApp = (PatToolApp *)callData;
    //static unsigned int lastSerial = 0;

    //   printf ("PatternTool(%d) declared DisplayP as %X  CME = %X at %s:%d\n", getpid(), DisplayP, event->xany.display, __FILE__, __LINE__ );
 
    // Skip events which are not of type XClientMessage
    if (event->type != ClientMessage)
	return;

    // This is a hack inherited from the old pattern tool, for the storms
    // of client messages dumped on the pattern tool as the waveform data
    // log accumulates.  One message is sent for every entry in the log!
    // I'm not entirely sure how this works (why the events all have the
    // same serial number, and indeed how serial numbers get assigned to
    // ClientMessage events).
    //      if (event->xany.serial == lastSerial)
    //  	return;

    // use the code below, like the rest of the tools do. 9-28-04 VG
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
    
        TR_DEBUG4 ( LWF_TOOL, BIT_15, 0, "PT raw clientmsg %X %X %X %X", message1,message2,message3,message4);

	// Dispatch message
	window_notify_data_field *notifyData =
	  (window_notify_data_field *)&event->xclient.data;
	
        int queue_len = QLength(DisplayP); 
        for ( int ii=0; ii < queue_len; ii++)
        {
            XEvent next_match_event;
            XPeekEvent ( DisplayP, &next_match_event );
            int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
            int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
            int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
            int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
            if ((next_msg1 == message1) && (next_msg2 == message2) &&
                (next_msg3 == message3) && (next_msg4 == message4) )
            {
                 // if event is exactly the same as previous one, remove it
                XNextEvent (DisplayP, &next_match_event);
            }
        }
 
    switch (message1) {
    case EV_CURSOR_CHANGE:  	    // Get rid of watch cursor
    	if (patApp) patApp->ResetCursor();
        break;
    case EV_DELETE: //... When another pattern tool can delete a pattern,
	    	    //    find out here and do something appropriate
        break;
    case EV_DISPLAY_SITE_CHANGE:    // Change active site
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Active site changed");
        if (patApp) patApp->ResetWindowTitle();
        break;
    case EV_CHANGE:
	// Notice of a change to a default waveform table comes via EV_CHANGE
	// message.  This use of EV_CHANGE is specific to waveform tables, and
	// makes the protocol for deciphering the source of an EV_CHANGE message
	// unusually contorted.  The best clue is if param2 holds something
	// other than its default value of -1.
// 	if ( message2 != -1) {
// 	    if (message2  != EVW_NothingChanged) {
// 	        SharedMemory::lock shmLock;
// 		BaseSymbol *objectPtr =
// 			(BaseSymbol*)notifyData->object_ptr.dref();
// 		if (objectPtr!= NULL && objectPtr->GetType()==EV_WAVEFORM_TABLE)
// 		    defaultWFTChanged((EVO_WFTable *)objectPtr, ThePatApp);
// 	    }
// 	    break;
// 	}
// the above is not needed in UDIG

    	changeDisplayedObject(patApp);
        if (ParentComm )
	  ParentComm->notify_parent(EV_CURSOR_CHANGE);
        break;

        case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	  if ( message2 == EV_BEGIN_ACTIONS )
	  {
	    if (patApp)
	    {
    		const char *oname = patApp->GetPatName(); 
    		// sometimes patternTool gets 2 messages in a row, this prevents the orig name
    		// from gettting whacked. 
    		if ( oname && overlay_object_name == NULL )
    		  {
    		    overlay_object_name = strdup(oname); // save name for reload
    		  }
    		UpdateStatus ( "Overlaying object, it will be reloaded upon completion." ); 
    		patApp->WatchCursor();
     		// patApp->ClearWindow(False); << sema
    		XtFree ((char*)oname );
 	    }
	  } 
	  else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay 
	  {
	    if ( overlay_object_name != NULL )
	      {
     		patApp->AttachExistingPattern( overlay_object_name  );
     		if (overlay_object_name) free (overlay_object_name);
    		overlay_object_name = NULL;
    		UpdateStatus ( "Done with object overlay operation." ); 
    		patApp->ResetCursor();
 	      }
	  }
	  break;

     case EV_GLOBAL_REFRESH: 
     {
        const char *name = patApp->GetPatName(); 
        if (name)
        {
            patApp->SetPatName(name);

            {
                SharedMemory::lock shmLock;
                BaseSymbol *pat = TR_FindSymbol(name, EV_TI_PATTERN);
                if (pat)
                {
                    if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowed(pat))
                        patApp->setDisplayAccessAllowed(false);
                    else
                        patApp->setDisplayAccessAllowed(true);
                }
                patApp->updateAccessDisplay();
            }
        }
 	break;
     }

     case EV_TI_PATTERN: 
 	break;
 
    case EV_TEST_PROG:
       	break;

    case EV_TP_DELETE:      	    // Shutdown Tool
    case EV_QUIT:
        //commented tr_cleanup(), and replaced with tool_cleanup()
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Shutdown PatternTool");
        tool_cleanup();
        exit(0);
	break;

     case 2012 : // this is a message from the wide world of cap...
      {
        TR_DEBUG4 ( LWF_TOOL, BIT_7, 0, "PT 2012 clientmsg %X %X %X %X", message1,message2,message3,message4);
 	//find out how many messages are pending...

        // tasatrya, SPR155654, 02 June 2015
        readCapData(patApp);
      }
      break;
    default: 
      break;
    }
    //lastSerial = event->xany.serial;
}

//
// Change the object displayed by the pattern tool, based on what's passed
// in via the EV_Comm (ParentComm) object.
//
static void changeDisplayedObject(PatToolApp *patApp)
{
  BaseSymbol *objectPtr = NULL;
  PatternEditor *patternEditor = NULL;
  int domain_number = -1;
  int vector = -1;
  std::string objName;
  int objType = 0;
  
  TR_DEBUG3(PATTERN_TOOL, BIT_2, 0,
	    "changeDisplayedObject(%X) ParentComm=%X SEM[%d]",
	    patApp, ParentComm, SharedMemory::Locked() );
  
  if (ParentComm) 
  {
    SharedMemory::lock shmLock;
    // Get the object passed from the parent
    objectPtr = (BaseSymbol*)ParentComm->get_object_ptr(); 
    if (objectPtr)
      {
	if (objectPtr->GetName()) 
	  objName = objectPtr->GetName();
	objType = objectPtr->GetType();
      }
  }

  TR_DEBUG3(PATTERN_TOOL, BIT_2, 0,
	    "changeDisplayedObject() object=%X, name=%s, ev_type=%d",
	    objectPtr, objName.c_str(), objType );
  
  if (objectPtr == NULL)
    return;
  
  // Process either new pattern, or fail log
  if ( objType == EV_TI_PATTERN)
    {
      if (ParentComm) 
      {
	SharedMemory::lock shmLock;
	domain_number = ParentComm->get_uif1(); // not really set up for this yet... man
	vector = ParentComm->get_uif2(); // what's our vector man?
      }
      
      TR_DEBUG3(PATTERN_TOOL, BIT_2, 0,
		"changeDisplayedObject(%X) EV_TI_PATTERN domain=%d, vector=%d",
		patApp, domain_number, vector );
      
      if ( !objName.empty() )
	{
	  TR_DEBUG4 ( PATTERN_TOOL, BIT_2, 0, "changeDisplayedObject(pta=%X) %s,%d SEM[%d]\n",
		      patApp, objName.c_str(), DEFAULT_DOMAIN, SharedMemory::Locked() );
	  patApp->CapOpenPattern( objName.c_str(), DEFAULT_DOMAIN ); // was AttachExistingPattern(...);
	}
  
    } else  // INTERNAL_ERR("Unrecognized object type");
      AlertStatus("Attemping to load unrecognized object type");
}


// see if we are suppose to go to a specific line after the pattern is loaded
void PostPatternLoadActions()  // in main.cpp
{
  PatternEditor *patternEditor = NULL;
  int domain_number = 0, vector = 0;
  if (ParentComm) 
    {
      SharedMemory::lock shmLock;
      domain_number = ParentComm->get_uif1(); // not really set up for this yet... man
      vector = ParentComm->get_uif2(); // what's our vector man?
    }
  
  TR_DEBUG2(PATTERN_TOOL, BIT_2, 0,
	    "PostPatternLoadActions passed args: domain[%d], vector=%d",
	    domain_number, vector );
  
  patternEditor = ThePatApp->GetPatternEditor();
  if (patternEditor)
    {
      TR_DEBUG1(PATTERN_TOOL, BIT_2, 0, "PostPatternLoadActions () acting on domain[%d] ... ", patternEditor->GetDomain()  );
    }

  // LTXun25805 01-26-2004 MEM
  PatternData * patData = NULL;
  if (patternEditor) patData = patternEditor->GetData();
  if ( patData && vector > 0 ) // if you want to scroll to 0, youre already there.
    {
      if (vector >= patData->NVectors() )
	{
	  vector = patData->NVectors() - 1;
	}
      if (vector < 0 ) // 118553 02-13-2008 AE
	{               // swapped places with the ">=" conditional
	  vector = 0;
	}
      
      TR_DEBUG3(PATTERN_TOOL, BIT_2, 0, "PostPatternLoadActions() domain[%d] selecting vector %d to vector+1 %d",
		patData->GetDomainNumber(), vector, vector+1);

      patData->VectorSelect(vector, vector+1);
      
      if (patternEditor)
	{
	  TR_DEBUG2(PATTERN_TOOL, BIT_2, 0, "PostPatternLoadActions () domain[%d] setting the cursor at vector %d", patternEditor->GetDomain(), vector );
	  patternEditor->PatternSetCursorPos(patternEditor->GetLastFocus(), vector, patternEditor->GetVectorId(), 0);
	}
    }
  else if (  ThePatApp->GetReloadPosition() > -1 ) // 155651 update pattern location after update workspace
    {
      if (patternEditor)
	{
	  TR_DEBUG2(PATTERN_TOOL, BIT_2, 0, "PostPatternLoadActions () domain[%d] reload to vector %d", 
		    patternEditor->GetDomain(), ThePatApp->GetReloadPosition () );
	  patternEditor->PatternSetCursorPos(patternEditor->GetLastFocus(), ThePatApp->GetReloadPosition(), patternEditor->GetVectorId(), 0);
	}
      
    }
  
  ThePatApp->CheckMenuDimming(); // 152653 do this here, since SCAN and DOMAIN arent known until the pattern is loaded.

  // really ensure the focus goes to the pattern edit area
  if (patternEditor) ev_ProcessTraversal( patternEditor->GetLastFocus(), XmTRAVERSE_CURRENT ); 
}
  



static void fatalErrorHandler(int sig, int code=0, sigcontext *scp=0, char *addr=0)
{
    static int alreadyBeenHere = False;
    // We're already dead
    if (!alreadyBeenHere)// 83895 3-10-04 MEM
        {
        alreadyBeenHere = True;

       sur_main_rtm.set_exit_stack(sig,code,scp,addr);
 
       // Clean up state information kept by PatternLV for callers who fetch
       // vector data from the pattern (us). DO NOT MOVE THIS, it needs to
       // be done first, to make sure the Pattern object does not cause more
       // crashes after this one.

        switch (sig)
          {
          case EV_X_FATAL_ERROR_SIGNAL : // comes from our X error handler.
          case 0 :       // called directly
          case SIGHUP :
          case SIGINT :
          case SIGTERM :
          case SIGPIPE : // these are not crashes
            break;
          default :
	    { 	      
	      std::string crsh;
	      evm_get_stack(sig, crsh); // VG generate stack traceback
              ev_mtbfErrorLog(sig, "crash", "patternTool", crsh.c_str() ); // add it to crash log file
	    }
            break;
          }
    
       if (sig == SIGSEGV || sig == SIGBUS)
           tr_cleanup();  
    
 
        // Shut down communication with enVision, clean up system resources
        //commented tr_cleanup(), and replaced with tool_cleanup()
        //tr_cleanup();
        tool_cleanup(sig);
        }
    else 
        {
        exit(0);
        }
}
int tool_fatal_X11_errors ( Display * )
{
    // Game over
    fatalErrorHandler(EV_X_FATAL_ERROR_SIGNAL);
   
    return 0; // to satisfy the prototype, but should never return!
              // if we do, then X will exit for us.
}

// 86384 06/08/04 MEM
#define MAX_EVOBJECTS 32000     
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{ 
   char msg[256];
   memset(msg, 0, sizeof(msg));

   if (dP && x_error) 
   {
      XGetErrorText ( dP, x_error->error_code, msg, sizeof(msg)-1 );
      if ( x_error->error_code == BadWindow )
      {
      	if ( x_error->resourceid > 0 )
	      {
        	  // clean up the bad windows as best as we can... otherwise we might 
        	  // have system performance issues.
        	 TR_DEBUG0 ( PATTERN_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() BadWindow detected.");

        	 SharedMemory::lock shmLock;
        	 int matched = False;

        	 matched = EV_CURTP->UnregisterAll ( x_error->resourceid ); // check testprog, both lists

        	 TR_DEBUG2 ( PATTERN_TOOL,BIT_1,0,
        	   "tool_non_fatal_X11_errors() WindowID 0x%X %s in the TestProg", 
                        	x_error->resourceid, (matched == TRUE) ? "was":"wasnt" );

        	 if ( matched == FALSE )                 // it wasn't in the testprog
        	 {                                       // we'll have to search the symboltable
        	    BaseSymbol *objects[MAX_EVOBJECTS];  // and check all the objects.
        	    int ii=0, num=0;
        	    //for ( ii = 0; ii<MAX_EVOBJECTS; ii++ ) objects[num] = NULL; // zip list 7-29-93 VG
        	    memset(objects, 0, sizeof(objects));

        	    num = EV_GetObjectPtrList( objects, MAX_EVOBJECTS, EV_NOTHING, NULL, TRUE );
        	    TR_DEBUG1 ( PATTERN_TOOL,BIT_1,0,
                	 "tool_non_fatal_X11_errors() BadWindow scanning symbol table %d objects", num );
        	    for ( ii = 0; ii<num; ii++ )
        	    {
        	       if ( objects[ii] )
        	       { 
                	  if ( objects[ii]->AmIRegistered( x_error->resourceid ) )
                	  {
                	     TR_DEBUG2 ( PATTERN_TOOL,BIT_1,0,
                	       "tool_non_fatal_X11_errors() WindowID 0x%X is in object %s, removing...", 
                        	x_error->resourceid, objects[ii]->GetFullName()  );
                	     objects[ii]->UnRegister( x_error->resourceid );
                	     matched = True;
                	  }
        	       }
        	    }
        	 }
		  TR_DEBUG1 ( PATTERN_TOOL,BIT_1,0,"tool_non_fatal_X11_errors() done with scan. matched = %d", matched );
	}
        
         return ( 0 ); // we were may or may not have been successful in cleaning 
                       // up the bad window 
      }
      
      // we either didn't get a BadWindow or we weren't able to clean it up
      // all messages go to the tool's status bar.
      int msg_length = strlen(msg);
      const char *msg_format = " Display %X, Resource %X, Serial number %d, code %d:%d";
      int format_length = strlen(msg_format) + 51; // leave plenty of room for the additional
      
      if (msg_length < sizeof(msg)-format_length) 
      {
          msg_length += sprintf( &msg[msg_length], msg_format,dP, 
                                 x_error->resourceid, x_error->serial, 
                                 x_error->request_code, x_error->minor_code );

          UpdateStatus (msg);
      }
      else 
      {
          UpdateStatus ("Unknown non-fatal X error occurred.");
      }
   }
   return 0;
}
//
// Redisplay the contents of a window if a wfTable is a default waveform
// table of the displayed pattern's group (the default waveform table holds
// alias and color information for the patterns in the group)
// not done this way in UIDG
  
//
// Register to receive update notification for anything that looks like a
// default waveform table (the pattern tool needs to refresh if any of the
// default waveform tables associated with the group of the loaded pattern
// get changed).
// not needed in UDIG


void tool_cleanup(int sig)
{
      /*
     *                        IMPORTANT
     * 
     * this call can be called at any point in the program's
     * life after the signal handlers have been attached. Do not rely
     * on pointers to always be initialized - CHECK EVERYTHING!
     * If you delete or close something - NULL IT!
     *
     *                      TRUST NO ONE
     */

   // fprintf(stderr, "exit_tool_really patternTool %d and %d\n", 
   //             (int)DisplayP, (int)WindowID);

    static int exit_tool_sema= 0;
    if (!exit_tool_sema && DisplayP){ // 08-26-2004 91722 MEM
      exit_tool_sema = 1;
#if 0
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
        delete swtest;
        swtest = NULL;
      }
#endif 
      if (ThePatApp && ThePatApp->GetShell()) {// 08-26-2004 91722 MEM
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( ThePatApp->GetShell(), NoEventMask, TRUE,  
                                 (XtEventHandler)clientMessageHandler,  NULL  );
      }

      // do this now so as not to risk ErrorTool w/ non-fatal x errors
      ev_reset_X11_error_handlers();   // send x errors back to stdout

      // if we're in the fatal x error situation, check to see if we still can
      // talk with the display
      Display *tmp_display = NULL;
      if (sig == EV_X_FATAL_ERROR_SIGNAL) tmp_display = XOpenDisplay(NULL);

      // We really want to clean up if we can. If we don't clean up, it leads to BadWindows.
      // If we're not in a fatal x error condition, then we can ask for the semaphore 
      // and wait until we can get it. If we ARE in a fatal x error condition, then 
      // first we must have a display and the semaphore must be available otherwise 
      // we'll hang around fer ever. 79760 3-15-04 MEM
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if ( sig != EV_X_FATAL_ERROR_SIGNAL 
           || (tmp_display && tryShmLock)) {
    	    if (ParentComm != NULL)
         		ParentComm->set_child_pid(0); // stopping this instance of the tool
     	    
    	    EV_Comm_Container *commholder = EV_CURTP->GetCommContainer(); // 88214 9/28/04 VG
    	    if ( commholder && ParentComm )
    	    {
				if ( ThePatApp->GetEvComm() ) {
					ThePatApp->GetEvComm()->set_parent_comm(0);
					ThePatApp->GetEvComm()->set_parent_wid(ParentComm->get_parent_wid());
				}
    	      commholder->dealloc_comm ( ParentComm );  
     	      ParentComm = NULL;
    	    }  

            if (ThePatApp && ThePatApp->GetShell()) {// 08-26-2004 91722 MEM

	      // we dont do this wft unregister in UDIG
 
                if(EV_CURTP)EV_CURTP->UnRegister();
 
                if ( pin_groups_pix != None)
                {
                    XmDestroyPixmap ( XtScreen(ThePatApp->GetShell()), pin_groups_pix );
                    pin_groups_pix = None;
                }
             }
        }
      //   if (idashboard) { delete idashboard; idashboard = NULL; } 129693 02-01-2011
        if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
        tmp_display = NULL;
        // 08-26-2004 91722 MEM
        if (DisplayP)  XCloseDisplay(DisplayP);
        DisplayP = NULL;
        tr_cleanup();
    }
    exit(0);
}



void load_object_callback( XtPointer parenptr, XtIntervalId myid )
{
  PatToolApp *pta = (PatToolApp *)parenptr;
  TR_DEBUG2(PATTERN_TOOL, BIT_2, 0, "load_object_callback(%X, %d)", pta, myid );
  changeDisplayedObject(pta);
}

#define OBJWAIT 1500 
static void load_object_on_start( PatToolApp *pta ) // start the timer to load an object on tool start
{                                                   // do it once, after a delay
  TR_DEBUG1( PATTERN_TOOL, BIT_2, 0, "load_object_on_start(%X)", pta );
  if (pta) 
    XtAppAddTimeOut( XtWidgetToApplicationContext(pta->GetShell() ), 
		     OBJWAIT, 
		     (XtTimerCallbackProc) load_object_callback, 
		     (XtPointer)pta );
}

// tasatrya, SPR155654, 02 June 2015
void readCapData(PatToolApp *patApp)
{
    if (patApp == NULL)
    {
        return;
    }

	Cosmos::CapArea::Pointer aCap = patApp->GetCap();
	if ( aCap && aCap.valid() )
	  {
	    int nn = 0, num=0;
	    try
	      {
		aCap->getI("notify.num.item", num );
	      }
	    catch (...)
	      {
		//something went wrong, assume num is zero
		num = 0;
	      }

	    auto startTime = std::chrono::system_clock::now();

            TR_DEBUG1 ( LWF_TOOL, BIT_7, 0, "PT 2012 clientmsg %d cap messages patiently waiting", num);

 	    for ( nn=0; nn<num; nn++ ) // read in the message(s) 
	      {
		std::string mystring;
		try
		  {
		    aCap->getS("notify.string.item", mystring );
		  }
		catch(...) // read failed, ignore results, the
		  {        // data should remain cached, and be read
		  }        // at a later time.

		TR_DEBUG2 ( LWF_TOOL, BIT_8, 0, "PT 2012 clientmsg message[%d] = `%s`", nn, mystring.c_str() );

		if ( !mystring.empty() )
		  {
		    try
		      {
			json::Object directive;
			std::istringstream myiss( mystring );
			json::Reader::Read( directive, myiss );
			
			// read the resource to forward this bad boy
			std::string myres;
			if( get_json_str ( directive, "resource", myres ) )
			  {
			    int gots = 0, viewh = -1, domainh = -1;
			    if ( get_json_int ( directive, "view", &gots ) )
			      viewh = gots;
 
			    TR_DEBUG3 ( LWF_TOOL, BIT_7, 0, "PT 2012 clientmsg Retrieved message[%d]%d sendto %s",
					nn, num, myres.c_str() );
			    TR_DEBUG2( LWF_TOOL, BIT_27, 0, "PT 2012 CME %s = %s",
					myres.c_str(), mystring.c_str() );
			    UIBlock *uib = patApp->GetUiblock( myres, viewh, domainh ); // resource to uiblock
			    if (uib)
			      uib->JSONCommand ( directive ); // and dispatch json object
			  }
		      }
		    catch ( json::Reader::ParseException& ee)
		      {
			// lines/offsets are zero-indexed, so bump them up by one for human presentation
			std::cout << "Caught json::ParseException: " 
				  << ee.what()
				  << ", Line/offset: "
				  << ee.m_locTokenBegin.m_nLine + 1
				  << '/' 
				  << ee.m_locTokenBegin.m_nLineOffset + 1 
				  << std::endl 
				  << std::endl;
		      }
		    catch(...) // ignore
		      {
		      }
		  }

		auto timeDiff = std::chrono::system_clock::now() - startTime;

		if ( std::chrono::duration_cast<std::chrono::milliseconds>(timeDiff).count() > 500 )
		  break;  // its taking to long to process the message, bounce out and get it later
	      }
	  }
}


