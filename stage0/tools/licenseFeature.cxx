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
// static char *SCCS = "@(#) 9/22/94 8.2 powertool_helper.cxx LTX";
// objectManagerHelper.cxx 7-25-94 VG
// Now the powertool message program 9-9-94 VG
// License feature display tool 2-13-96 VG
 
#define ALL_FLAG "-all"
#define TM_FLAG  "-exam"
#define ENG_FLAG "-eng"
#define INH_FLAG "-inh"
#define DST_FLAG "-dst"
#define DAEMON_FLAG  "-daemon"
#define SERVER_FLAG  "-server"
#define HELP_FLAG    "-help"
#define PROD_FLAG "-prod"

#define FEATURE_NONE  "None"
#define FEATURE_TM    "Examinator"
#define FEATURE_ENG   "Engineering"
#define FEATURE_PROD  "Production"
#define FEATURE_INH   "InHouse"
#define FEATURE_DST   "DeltaST" 

#define LTX_ICON   1
#define DISPLAY_MESSAGE 0

#define CR_NONE  0
#define CR_ONE   1
#define CR_TWO   2
#define CR_THREE 3 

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

#ifdef FLEXLM_VERSION_6
#include "lmclient.h"
#include "lsmaster.h"
#else
#include "lm_client.h"
#include "ls_master.h"
#endif

#include "lm_code.h"
#include "lm_attr.h"
#include "tester_types.h"
#include "AuthKeys.hxx"

// Global FlexLm Stuff

#ifdef FLEXLM_VERSION_6
LM_CODE(code, ENCRYPTION_SEED1, ENCRYPTION_SEED2, VENDOR_KEY1, VENDOR_KEY2,
					VENDOR_KEY3, VENDOR_KEY4, VENDOR_KEY5);
#else
LM_CODE(code, ENCRYPTION_CODE_1, ENCRYPTION_CODE_2, VENDOR_KEY1, VENDOR_KEY2, 
					VENDOR_KEY3, VENDOR_KEY4, VENDOR_KEY5);
#endif

static LM_HANDLE *lm_job;
// This file must be in this position.

#include "LicCoPolicy.hxx"

// The Valid LicTypes  are:
//          "None" means nothing required
//          "Examinator" means Examinator / Galaxy
//          "Engineering" means standard engineering development tools
//          "InHouse" means at the factory only. Customers don't get these
//          "DeltaST" ST Options Enabled
//


#define ltx_width 74   //127447 the "stock" ltx icon
#define ltx_height 31
static char ltx_bits[] = {
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x0c, 0x60, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60,
   0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x0c, 0x60, 0xcc, 0x83, 0xc1, 0x0f, 0x78, 0x60, 0x1e, 0x00, 0x0c, 0x60,
   0xec, 0x87, 0xe1, 0x1f, 0xfe, 0x61, 0x3f, 0x00, 0x0c, 0x60, 0x3c, 0x8e,
   0x71, 0x38, 0x87, 0xe3, 0x71, 0x00, 0x0c, 0x60, 0x1c, 0x8c, 0x31, 0x30,
   0x03, 0xe3, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x31, 0x80, 0x03, 0x67,
   0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x71, 0x80, 0x01, 0x66, 0x60, 0x00,
   0x0c, 0x60, 0x0c, 0x8c, 0xe1, 0x81, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60,
   0x0c, 0x8c, 0xc1, 0x8f, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c,
   0x01, 0x9e, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x01, 0xb8,
   0x01, 0x66, 0x60, 0x00, 0x1c, 0x70, 0x0c, 0x8c, 0x31, 0xb0, 0x03, 0x67,
   0x60, 0x00, 0x18, 0x30, 0x0c, 0x8c, 0x31, 0x30, 0x03, 0x63, 0x60, 0x00,
   0x38, 0x38, 0x0c, 0x8c, 0x61, 0x38, 0x87, 0x63, 0x60, 0x00, 0xf0, 0x1f,
   0x0c, 0x8c, 0xe1, 0x1f, 0xfe, 0x61, 0x60, 0x00, 0xc0, 0x07, 0x0c, 0x8c,
   0x81, 0x0f, 0x78, 0x60, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03};
 

char *program_name = "licenseFeature";
int display_mode = DISPLAY_MESSAGE; // 9-29-95 VG
Pixmap powericon_pix = NULL; 
Pixmap powericon_bitmap = NULL; 
Widget powericonLabel = NULL; 
Widget tool_shell = NULL;
XtAppContext app_context;
Widget label = NULL;
Widget fileText = NULL;
Widget pushButton = NULL;
Widget updateButton = NULL;
int do_all = True;
int do_deamon = False;
int do_server = False;
int do_tm = False;
int do_eng = False;
int do_prod = False;
int do_inh = False;
int do_dst = False;

char *defaults[] =
{
   "*title:Unison license Features",    // window title bar
   "*geometry:+444+474",                  // crude attempt to center it
   "*background:#CDC1C3",                 // lavblush3, the color of enVision
   "*fontList:variable", 
   "*timeLabel*fontList:fixed", 
   "*marginWidth:3",
   "*marginHeight:3",
   "*entryAlignment:XmALIGNMENT_CENTER",   
   "*terminateButton.labelString:OK",
   "*updateButton.labelString:Update",
   "*fileText.columns:80",
   "*fileText.rows:3",
   "*fileText.fontList:fixed",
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

void scan_input_args ( int argc, char **argv ) 
{
    if ( argc > 1 )  // Check for command line arguments for object name, etc.
    {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
            if ( strcmp (argv[arg_count], ALL_FLAG ) == 0 ) do_all = True;
            if ( strcmp (argv[arg_count], TM_FLAG  ) == 0 ) { do_tm = True; do_all = False; }
            if ( strcmp (argv[arg_count], ENG_FLAG ) == 0 ) { do_eng = True; do_all = False; }
            if ( strcmp (argv[arg_count], PROD_FLAG ) == 0 ) { do_prod = True; do_all = False; }
            if ( strcmp (argv[arg_count], INH_FLAG ) == 0 ) { do_inh = True; do_all = False; }
            if ( strcmp (argv[arg_count], DST_FLAG ) == 0 ) { do_dst = True; do_all = False; }
            if ( strcmp (argv[arg_count], DAEMON_FLAG ) == 0 ) do_deamon = True;
            if ( strcmp (argv[arg_count], SERVER_FLAG ) == 0 ) do_server = True;
            if ( strcmp (argv[arg_count], HELP_FLAG ) == 0 ) 
            {
                fprintf( stdout, "\n%s usage :\n", argv[0] );
                fprintf( stdout, "\t-eng     shows engineering license features and users.\n" );
                fprintf( stdout, "\t-prod    shows production license features and users.\n" );
                fprintf( stdout, "\t-tm      shows test method license features and users.\n" );
                fprintf( stdout, "\t-dst     shows DeltaST license features and users.\n" );
                fprintf( stdout, "\t-inh     shows InHouse license features and users.\n" );
                fprintf( stdout, "\t-all     shows all license features and users.\n" );
                fprintf( stdout, "\t-daemon  shows daemon status\n" );
                fprintf( stdout, "\t-server  shows license server status\n" );
                fprintf( stdout, "\t-help    shows arguments.\n" );
                exit(0);
            }
      }
   }
}

void write_out ( char *string, int number_cr = CR_NONE )
{
    if ( string )
        XmTextInsert ( fileText, XmTextGetLastPosition(fileText), string );     
    for ( int i=0; i<number_cr; i++)
        XmTextInsert ( fileText, XmTextGetLastPosition(fileText), "\n" );     
}

void close_tool( Widget, XtPointer, XtPointer )
{
     XFreePixmap ( XtDisplay(powericonLabel), powericon_bitmap );  // free up the bit,pixmaps
     XFreePixmap ( XtDisplay(powericonLabel), powericon_pix );
     exit (0); // otherwise shut down the tool
}

void daemon_report (  LM_HANDLE *job )
{
    DAEMON *demons = NULL;

    write_out ( "Vendor Daemon status:", CR_ONE );     
#ifdef FLEXLM_VERSION_6
    demons = l_get_dlist( job );
#else
    demons = lc_get_dlist( job );
#endif
    if ( demons == NULL )
    {
        write_out ( lc_errstring(lm_job), CR_ONE  );     
    }
    else // walk down list, present LTX info, ignore others
    {
        time_t the_time = 0L;
        tm t;
        struct tm *clock = &t;
        char *atm = NULL;
        while ( demons )
        {
            if ( strstr( demons->name, "LTX" ) ) // check for quality.
            {
                write_out ("  " );     
                write_out ( demons->name );     
                write_out ( " up since " );
                the_time = time( (time_t *)demons->time_started );
                clock = localtime_r ( &the_time, clock );
                char acb[32];
                write_out ( asctime_r( clock, acb ) );
            }
            demons = demons->next;
        }
    }        
    write_out ( "", CR_ONE );
#ifdef FLEXLM_VERSION_6
    l_free_daemon_list ( job, demons );
#else
    lc_free_daemon_list ( job, demons );
#endif
}

void server_report ( LM_HANDLE *job )
{
    LM_SERVER* servers = NULL;
    
    write_out ( "Vendor Server status:", CR_ONE );     
    servers = lc_master_list( job);
    if ( servers == NULL )
    {
        write_out ( lc_errstring(lm_job), CR_ONE  );     
    }
    else // walk down list, present LTX info, ignore others
    {
        while ( servers )
        {
            write_out ("  " );     
            write_out ( servers->name );     
            write_out ( " license server up.", CR_ONE );
            servers = servers->next;
        }
    }        
    write_out ( "", CR_ONE );
}


void config_report ( LM_HANDLE *job, char* feature )  // dump out config information, if present.
{
    struct config *xconfig = NULL;
    char buffer[256];
    
    xconfig = lc_get_config ( job, feature );
    if ( xconfig == NULL ) // an error occured ?
    {
        write_out ( lc_errstring(lm_job), CR_ONE  );     
    }
    else
    {
        sprintf ( buffer, "%s version %s, from %s, %d licenses",
                  xconfig->feature,
                  xconfig->version,
                  xconfig->daemon,
                  xconfig->users
            );
        write_out ( buffer, CR_ONE  );
    }
}

void users_report ( LM_HANDLE *job, char* feature )  // dump out users for a feature.
{
    LM_USERS *xusers = NULL;
    
    xusers = lc_userlist( lm_job, feature  );
    if ( xusers == NULL ) // an error occured ?
    {
        write_out ( lc_errstring(lm_job), CR_ONE  );     
    }
    else
    {
        config_report ( job, feature );
        write_out ( "Users:" );     
        while ( xusers != NULL )
        {
            write_out ("  " );     
            write_out ( xusers->name );     
            write_out ("  " );     
            write_out ( xusers->node );     
            write_out ("  " );     
            write_out ( xusers->display );     
            write_out ("  " );     
            write_out ( xusers->vendor_def );     
            write_out ("   " );     
            write_out ( xusers->version, CR_ONE );     
            xusers = xusers->next;
        }
        write_out ( "", CR_ONE );
    }
}

void update_tool( Widget, XtPointer, XtPointer )  // main service to display information
{
    XmTextSetString(fileText, "" );  // clear display
    
    char *where = lc_lic_where ( lm_job );
    if ( where )
    {
        write_out( "License file: ", CR_NONE );     
        write_out( where, CR_TWO );     
    }
    else write_out( "License file : None", CR_TWO  );     
    
    if ( do_server ) server_report ( lm_job );
    
    if ( do_deamon ) daemon_report ( lm_job );
        
    if ( do_tm || do_all ) users_report ( lm_job, FEATURE_TM  );
    
    if ( do_inh || do_all ) users_report( lm_job, FEATURE_INH  );
    
    if ( do_dst || do_all ) users_report ( lm_job, FEATURE_DST );
    
    if ( do_eng || do_all ) users_report ( lm_job, FEATURE_ENG  );

    if ( do_prod || do_all ) users_report ( lm_job, FEATURE_PROD );
    
}

int main( int argc, char **argv ) 
{
    int return_code;
    
    scan_input_args ( argc, argv );
    
    if ( XOpenDisplay( "" ) == NULL )
    {
       fprintf ( stderr,"Can not establish X display connection for %s\n", program_name );
       exit (0); 
    }
   
    return_code = lc_init((LM_HANDLE *)0, VENDOR_NAME, &code, &lm_job);
    if( return_code )
    {
        switch ( return_code )
        {
          case LM_DEMOKIT:
            fprintf ( stderr, "Can not establish license connection for %s\n", program_name );
            exit(1);
          default:
            lc_perror(lm_job, "lm_init failed, exiting");
            exit(return_code );
        }
    }
    {
      char *ltx_path = ":/opt/LTXflexlm/license.dat";
      int len = strlen( ltx_path ) + 1;
      char *lm_license_file = getenv("LM_LICENSE_FILE");
      if ( lm_license_file )
	 len += strlen( lm_license_file );
      char *lic_file = new char[ len ];
      memset( lic_file , 0 , len );
      if ( lm_license_file != NULL )
	 strcpy( lic_file , lm_license_file );
      else
	 ltx_path++;
      strcat( lic_file , ltx_path );
      lc_set_attr( lm_job, LM_A_LICENSE_FILE_PTR, (LM_A_VAL_TYPE)lic_file);
      lc_set_attr( lm_job, LM_A_DISABLE_ENV, (LM_A_VAL_TYPE) 1);
    }
    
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

     Widget main_area = XtVaCreateManagedWidget("mainRowColumn", xmFormWidgetClass,
        tool_shell, NULL);
     powericonLabel = XtVaCreateManagedWidget( "powericonLabel", xmLabelWidgetClass,
        main_area, XmNtopAttachment, XmATTACH_FORM, XmNbottomAttachment, XmATTACH_NONE, 
        XmNleftAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_NONE, NULL  );

     Arg arg[7];
     XtSetArg(arg[0], XmNtopAttachment, XmATTACH_FORM );
     XtSetArg(arg[1], XmNrightAttachment, XmATTACH_FORM );
     XtSetArg(arg[2], XmNleftAttachment, XmATTACH_WIDGET);
     XtSetArg(arg[3], XmNleftWidget, powericonLabel );
     XtSetArg(arg[4], XmNbottomAttachment, XmATTACH_FORM );
     XtSetArg(arg[5], XmNbottomOffset, 35 );
     XtSetArg(arg[6], XmNheight, 400 );
     fileText = XmCreateScrolledText ( main_area, "fileText", arg, 7 );
     XtVaSetValues ( fileText, XmNeditMode, XmMULTI_LINE_EDIT,
               XmNcursorPositionVisible, False, XmNeditable, False,
               NULL );
     XtManageChild ( fileText );

     updateButton = XtVaCreateManagedWidget( "updateButton", xmPushButtonWidgetClass,
         main_area, XmNtopAttachment, XmATTACH_WIDGET, XmNbottomAttachment, XmATTACH_NONE, 
         XmNleftAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_WIDGET,
         XmNtopWidget,powericonLabel,  XmNrightWidget, fileText,
         XmNtopOffset, 20, NULL  );

     pushButton = XtVaCreateManagedWidget( "terminateButton", xmPushButtonWidgetClass,
         main_area, XmNtopAttachment, XmATTACH_NONE, XmNbottomAttachment, XmATTACH_FORM, 
         XmNleftAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_FORM, NULL  );

     XtAddCallback ( pushButton, XmNactivateCallback, close_tool, NULL );
     XtAddCallback ( updateButton, XmNactivateCallback, update_tool, NULL );
     XtRealizeWidget(tool_shell);
     Atom WmDeleteWindow = XmInternAtom( XtDisplay(tool_shell), "WM_DELETE_WINDOW", False ); 
     XmAddWMProtocolCallback( tool_shell, WmDeleteWindow, (XtCallbackProc)close_tool, NULL);
     logo_me( LTX_ICON );

update_tool ( NULL, NULL, NULL );  // the function that does things

     XtAppMainLoop( app_context );
}

