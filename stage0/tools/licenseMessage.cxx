////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1996 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// static char *SCCS = "@(#) 9/22/94 8.2 powertool_helper.cxx LTX";
// objectManagerHelper.cxx 7-25-94 VG
// Now the powertool message program 9-9-94 VG
// License message display tool, 2-13-96 VG

 
#define VIOLATE_FLAG     "-violation"
#define WARN_FLAG        "-warning"
#define ERROR_FLAG       "-error"
#define NOMSG_FLAG       "-none"
#define STRING_FLAG      "-string"
#define TITLE_FLAG       "-title"
#define TIMESTAMP_FLAG   "-time"
#define HELP_FLAG        "-help"
#define LTX_ICON   1

#define DISPLAY_VIOLATION  22
#define DISPLAY_WARNING    33
#define DISPLAY_ERROR      44
#define DISPLAY_NOMESSAGE  55
#define DISPLAY_STRING     66

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <X11/Intrinsic.h>
#include <X11/StringDefs.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/PushB.h>
#include <Xm/ScrollBar.h>
#include <Xm/Frame.h>
#include <Xm/RowColumn.h>
#include <Xm/Form.h>
#include <Xm/Text.h>
#
#define ltx_width 64   // the "stock" ltx icon
#define ltx_height 24
static char ltx_bits[] = {
   0x07, 0xff, 0xff, 0xff, 0xff, 0x83, 0x0f, 0x78, 0x07, 0xff, 0xff, 0xff,
   0xff, 0xc7, 0x07, 0x7c, 0x07, 0xff, 0xff, 0xff, 0xff, 0xef, 0x03, 0x3e,
   0x07, 0x07, 0x00, 0x00, 0x00, 0xff, 0x01, 0x1f, 0x07, 0x07, 0x00, 0x00,
   0x00, 0xfe, 0x80, 0x0f, 0x07, 0x07, 0x00, 0x00, 0x00, 0x7c, 0xc0, 0x07,
   0x07, 0x07, 0x00, 0x00, 0x00, 0x38, 0xe0, 0x03, 0x07, 0xff, 0x1f, 0xfc,
   0x1f, 0x10, 0xf0, 0x01, 0x07, 0xff, 0x1f, 0xfc, 0x3f, 0x00, 0xf8, 0x00,
   0x07, 0xff, 0x1f, 0xfc, 0x7f, 0x00, 0x7c, 0x00, 0x07, 0x07, 0x1c, 0x1c,
   0xf8, 0x00, 0x3e, 0x00, 0x07, 0x07, 0x1c, 0x1c, 0xf0, 0x01, 0x1f, 0x00,
   0x07, 0x07, 0x1c, 0x1c, 0xf0, 0x01, 0x1f, 0x00, 0x07, 0x07, 0x1c, 0x1c,
   0xf8, 0x00, 0x3e, 0x00, 0x07, 0xff, 0x1f, 0xfc, 0x7f, 0x00, 0x7c, 0x00,
   0x07, 0xff, 0x1f, 0xfc, 0x3f, 0x10, 0xf8, 0x00, 0x07, 0xff, 0x1f, 0xfc,
   0x1f, 0x38, 0xf0, 0x01, 0x07, 0x00, 0x1c, 0x1c, 0x00, 0x7c, 0xe0, 0x03,
   0x07, 0x00, 0x1c, 0x1c, 0x00, 0xfe, 0xc0, 0x07, 0x07, 0x00, 0x1c, 0x1c,
   0x00, 0xff, 0x81, 0x0f, 0x07, 0x00, 0x1c, 0x1c, 0x80, 0xff, 0x03, 0x1f,
   0xff, 0xff, 0x1f, 0xfc, 0xff, 0xcf, 0x07, 0x3e, 0xff, 0xff, 0x1f, 0xfc,
   0xff, 0x87, 0x0f, 0x7c, 0xff, 0xff, 0x1f, 0xfc, 0xff, 0x03, 0x1f, 0x78};

//  Global variables

static char* violation_message = "You were unable to get the license feature requested.";
static char*   warning_message = "You are attempting to use a program that requires an 'InHouse' license.\nThis license is for LTX employee's only.";
static char*     error_message = "Unison is unable to connect to FlexLm";
static char* nomessage_message = "This space intentionally left blank, Genius";

char *program_name = "licenseMessage";
int display_mode = DISPLAY_WARNING;
Pixmap powericon_pix = NULL; 
Pixmap powericon_bitmap = NULL; 
Widget powericonLabel = NULL; 
Widget tool_shell = NULL;
char labelstring[1024];
char titlestring[256];  // 9-22-94 VG
char messagestring[1024];  // 9-29-95 VG
XtAppContext app_context;
Widget label = NULL;
Widget pushButton = NULL;
int call_time = False;


char *defaults[] =   // app-defaults for the licenseMessage program
{
   "*title:Unison license message",     // default window title bar message
   "*geometry:+444+474",                  // crude attempt to center it
   "*background:#CDC1C3",                 // lavblush3, the color of enVision
   "*fontList:variable", 
   "*timeLabel*fontList:fixed", 
   "*marginWidth:3",
   "*marginHeight:3",
   "*entryAlignment:XmALIGNMENT_CENTER",   
   "*terminateButton.labelString:OK",
   NULL
};

void logo_me( int which_icon )  // stuff in the POWERICON bitmap, pixmap, 8-17-94 VG
{
    XGCValues values;
    char *icon_ref = NULL;
    int width = 0, height = 0;
    
    if ( which_icon == LTX_ICON ) // 9-29-95 VG
    {
  	icon_ref = (char*)ltx_bits ;
  	width =  ltx_width;
  	height =  ltx_height;
    }
    XtUnmanageChild (powericonLabel);
    XtVaGetValues ( powericonLabel, XmNforeground, &values.foreground, 
                    XmNbackground, &values.background, NULL ); 
    GC copygc = XtGetGC ( powericonLabel, GCForeground|GCBackground, &values );
    powericon_bitmap = XCreateBitmapFromData (  XtDisplay(powericonLabel),
                                                XtWindow(powericonLabel), icon_ref, width, height );
    powericon_pix = XCreatePixmap ( XtDisplay(powericonLabel), XtWindow(powericonLabel),
                                    width, height, DefaultDepthOfScreen ( XtScreen(powericonLabel)) ); 
    XCopyPlane ( XtDisplay(powericonLabel), powericon_bitmap, powericon_pix, copygc, 0, 0,
                 width, height, 0, 0, 1 );
    XtVaSetValues ( powericonLabel, XmNlabelType, XmPIXMAP, XmNlabelPixmap,
                    powericon_pix, NULL );
    XtVaSetValues ( tool_shell, XmNiconName, program_name, XmNiconPixmap, 
                    powericon_bitmap, NULL );
    XtManageChild (powericonLabel);
}

void word_up ()  // installs message into the labelstring, which will appear in the tool.
{
    if ( display_mode == DISPLAY_VIOLATION) sprintf ( labelstring, "%s", violation_message );
    if ( display_mode == DISPLAY_WARNING ) sprintf ( labelstring, "%s", warning_message );
    if ( display_mode == DISPLAY_ERROR ) sprintf ( labelstring, "%s", error_message );
    if ( display_mode == DISPLAY_NOMESSAGE ) labelstring[0] = '\0';
    if ( messagestring[0]  != '\0' ) // cat on a message to the end of the string
    {
        strcat ( labelstring, "\n" );
        strcat ( labelstring, messagestring );
    }
    if ( call_time )
    {
        time_t the_time = time(NULL);
        tm t;
        struct tm *clock = &t;
        localtime_r (&the_time, clock);
        strcat ( labelstring, "\n\n" );
        char acb[32];
        strcat ( labelstring, asctime_r( clock, acb ) ); 
    }
}


void scan_input_args ( int argc, char **argv ) 
{
    titlestring[0] = '\0';  // 9-22-94 VG
    messagestring[0] = '\0';  // 9-22-94 VG
    if ( argc > 1 )  // Check for command line arguments for object name, etc.
    {
        for ( int arg_count = 1; arg_count<argc; arg_count++ )
        {
            if ( strcmp (argv[arg_count], VIOLATE_FLAG ) == 0 )  display_mode = DISPLAY_VIOLATION;
            if ( strcmp (argv[arg_count], WARN_FLAG ) == 0 )  display_mode = DISPLAY_WARNING;
            if ( strcmp (argv[arg_count], ERROR_FLAG) == 0 )  display_mode = DISPLAY_ERROR;
            if ( strcmp (argv[arg_count], NOMSG_FLAG ) == 0 )  display_mode = DISPLAY_NOMESSAGE;
            if ( strcmp (argv[arg_count], TIMESTAMP_FLAG ) == 0 ) call_time = True;
            if ( strcmp (argv[arg_count], TITLE_FLAG ) == 0 )  // found expected flag
                if ( arg_count+1 < argc ) // is there really something there to get ?
                    sprintf ( titlestring, "%s", argv[arg_count+1] );
            if ( strcmp (argv[arg_count], STRING_FLAG ) == 0 )  // found expected flag
                if ( arg_count+1 < argc ) 
                {
                    sprintf ( messagestring, "%s", argv[arg_count+1] );
                }
            if ( strcmp (argv[arg_count], HELP_FLAG ) == 0 ) 
            {
                fprintf( stdout, "\n%s usage :\n", argv[0] );
                fprintf( stdout, "\t-violation     shows license violation message.\n" );
                fprintf( stdout, "\t-warning       shows license warning message.\n" );
                fprintf( stdout, "\t-error         shows license error message.\n" );
                fprintf( stdout, "\t-none          shows no message.\n" );
                fprintf( stdout, "\t-time          adds a timestamp to the message.\n" );
                fprintf( stdout, "\t-string <message> adds a string to the requested message.\n" );
                fprintf( stdout, "\t-title <message>  changes the title string.\n" );
                fprintf( stdout, "\t-help          shows arguments.\n" );
                exit(0);
            }
        }
    }
}

void close_tool( Widget, XtPointer, XtPointer )
{
    XFreePixmap ( XtDisplay(powericonLabel), powericon_bitmap );  // free up the bit,pixmaps
    XFreePixmap ( XtDisplay(powericonLabel), powericon_pix );
    exit (0); // otherwise shut down the tool
}

int main( int argc, char **argv ) 
{
    scan_input_args ( argc, argv );  // look for flags, 7-28-94 VG 
    if ( XOpenDisplay( "" ) == NULL )
    {
       fprintf ( stderr,"Can not establish X display connection for %s\n", program_name );
       exit (0); 
    }
    word_up(); // create the message to display.
    tool_shell = XtAppInitialize ( &app_context, program_name,
#ifndef XtSpecificationRelease
        0, 0, (Cardinal*)&argc, argv, defaults, NULL, 0 );
#else
#if XtSpecificationRelease == 4
        0, 0, (Cardinal*)&argc, argv, defaults, NULL, 0);
#else
        0, 0, &argc, argv, defaults, NULL, 0);
#endif
#endif
     XtAddCallback( tool_shell, XmNdestroyCallback, close_tool, (XtPointer)0);
     if ( titlestring[0] != '\0' )
        XtVaSetValues(tool_shell, XmNtitle, titlestring, NULL );  // 9-22-94 VG
     Widget main_area = XtVaCreateManagedWidget("mainRowColumn", xmFormWidgetClass,
        tool_shell, NULL);
     powericonLabel = XtVaCreateManagedWidget( "powericonLabel", xmLabelWidgetClass,
        main_area, XmNtopAttachment, XmATTACH_FORM, XmNbottomAttachment, XmATTACH_NONE, 
        XmNleftAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_NONE, NULL  );

     XmString mess = XmStringCreateLtoR( labelstring, XmSTRING_DEFAULT_CHARSET );
     label = XtVaCreateManagedWidget( "defaultLabel", xmLabelWidgetClass,
          main_area, XmNtopAttachment, XmATTACH_FORM, XmNbottomAttachment,
          XmATTACH_FORM, XmNrightAttachment,XmATTACH_FORM, XmNleftAttachment,
          XmATTACH_WIDGET, XmNleftWidget, powericonLabel, XmNbottomOffset, 35, XmNlabelString, mess, NULL );
     XmStringFree ( mess );

     pushButton = XtVaCreateManagedWidget( "terminateButton", xmPushButtonWidgetClass,
           main_area, XmNtopAttachment, XmATTACH_NONE, XmNbottomAttachment, XmATTACH_FORM, 
           XmNleftAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_FORM, 
           NULL );

     XtAddCallback ( pushButton, XmNactivateCallback, close_tool, NULL );
     XtRealizeWidget(tool_shell);
     Atom WmDeleteWindow = XmInternAtom( XtDisplay(tool_shell), "WM_DELETE_WINDOW", False ); 
     XmAddWMProtocolCallback( tool_shell, WmDeleteWindow, (XtCallbackProc)close_tool, NULL);
     logo_me( LTX_ICON );
     XtAppMainLoop( app_context );
}

