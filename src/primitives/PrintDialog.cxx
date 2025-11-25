////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//  started 2-4-93 VG
//
#include <stdio.h>
#ifndef __stdlib_h
#include <stdlib.h>
#endif
#ifndef __string_h
#include <string.h>
#endif
#include  <signal.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmSeparator_h
#include <Xm/Separator.h>
#endif
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#ifndef __sys_unistd_h
#include <unistd.h>
#endif
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef TR_ERROR_HANDLER_H
#include "tr_error_handler.h"
#endif
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif

#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>

/*******  list of widgets used in this dialog box  ***********

!! publically usable widgets
enVisionPrintDialog 
colorButton
monoButton
invertedButton
enableXwdButton
saveXwdButton
saveXwdText
enableJpgButton
saveJpgButton
saveJpgText
enablePsButton
savePsButton
savePsText
enablePrintButton
printerLabel
printerSiteText
xwdFileSelectionDialog
jpgFileSelectionDialog
psFileSelectionDialog

!! less useful widgets
mainForm
colorRadioBox
colorSeparator
xwdForm
jpgForm
psForm
printerForm

!! envision print utility standard app-defaults
*enVisionPrintDialog.dialogTitle:enVision Print Utility
*enVisionPrintDialog*colorButton.labelString :Color Postscript
*enVisionPrintDialog*monoButton.labelString :Grayscale Postscript 
*enVisionPrintDialog*invertedButton.labelString :Inverted Grayscale Postscript 
*enVisionPrintDialog*monoButton.set:True
*enVisionPrintDialog*enableXwdButton.labelString :
*enVisionPrintDialog*enableJpgButton.labelString :
*enVisionPrintDialog*enablePsButton.labelString :
*enVisionPrintDialog*enablePrintButton.labelString :
*enVisionPrintDialog*saveXwdButton.labelString :Save xwd file...
*enVisionPrintDialog*saveJpgButton.labelString :Save jpg file...
*enVisionPrintDialog*savePsButton.labelString :Save Postscript file...
*enVisionPrintDialog*printerLabel.labelString :Send to Printer
*enVisionPrintDialog*xwdFileSelectionDialog.dialogTitle:Save xwd file
*enVisionPrintDialog*jpgFileSelectionDialog.dialogTitle:Save jpg file
*enVisionPrintDialog*psFileSelectionDialog.dialogTitle:Save Postscript file

**************************************************************************/

static char file_seed_name[BUFSIZ];
static int print_out_number = 0;
static Widget print_dialog = NULL;
static Widget save_xwd_check = NULL, save_xwd_file = NULL, save_xwd_name = NULL;
static Widget save_jpg_check = NULL, save_jpg_file = NULL, save_jpg_name = NULL; // 90276 AE 111407
static Widget save_ps_check = NULL, save_ps_file = NULL, save_ps_name = NULL;
static Widget printer_check = NULL, printer_site = NULL;
static Widget color_radio = NULL, mono_radio = NULL, imono_radio = NULL;
static Widget XwdFileSelector = NULL, JpgFileSelector = NULL, PSFileSelector = NULL; // 90276 AE 111407
char execute_string[255];

void print_it(XtPointer , XtIntervalId)

{
   system( execute_string ); // run command
}

void enVision_print_utility ( // function to access the window storage utility
   Widget parent,             // widget that is the dialog's parent, only used for creation of the dialog
   Window window_to_print,    // window Id of the thing you want printed
   const char* program );           // name of the program, used to create default file names

// this callback maps the dialog box, and puts in new default file names
// is is used internally in this module.

// this callback maps the dialog box, and puts in new default file names
// is is used internally in this module.

static void enVision_print_map ( Widget , XtPointer , XmAnyCallbackStruct * ) 
{
    char buffer[80];
    snprintf ( buffer, sizeof(buffer), "%s_%02d.xwd", EV_NS(file_seed_name), print_out_number );
    XmTextReplace( save_xwd_name, (XmTextPosition) 0, XmTextGetLastPosition(save_xwd_name), buffer );
    snprintf ( buffer, sizeof(buffer), "%s_%02d.jpg", EV_NS(file_seed_name), print_out_number ); // 90276 AE 111407
    XmTextReplace( save_jpg_name, (XmTextPosition) 0, XmTextGetLastPosition(save_jpg_name), buffer ); // 90276 AE 111407
    snprintf ( buffer, sizeof(buffer), "%s_%02d.ps", EV_NS(file_seed_name), print_out_number );
    XmTextReplace( save_ps_name, (XmTextPosition) 0, XmTextGetLastPosition(save_ps_name), buffer );
    print_out_number++;
}

// This is the callback for the OK button, it preforms the printing functions.
static void enVision_print_ok ( Widget dialog, XtPointer client_data, XmAnyCallbackStruct *call_data ) 
{
   boolean SelectColor = FALSE, SelectMono = FALSE, SelectInvert = FALSE;
   boolean DoSaveXwd = FALSE, DoSaveJpg = FALSE, DoSavePS = FALSE, DoPrintOut = FALSE; // 90276 AE 111407
   char *XwdFile = NULL, *JpgFile = NULL, *PSFile = NULL, *Printer = NULL; // 90276 AE 111407
   FILE *fpXwd = NULL, *fpJpg = NULL, *fpPS = NULL; // 90276 AE 111407
   char ps_mode[20] = "";
   char PrinterString[80] = ""; // 5-13-93 VG
  
   if ( call_data != NULL )
   {
      switch ( call_data->reason )
      {
         case XmCR_CANCEL :
           XtUnmanageChild ( dialog );
           break;
         case XmCR_OK :
           {
           XtUnmanageChild ( dialog );   // take down the dialog box
           XmUpdateDisplay(XtParent(print_dialog));
           Window print_window = (Window)client_data;
           if ( print_window != 0 )
           {
              XtVaGetValues ( color_radio, XmNset, &SelectColor, NULL );    // collect info directly 
              XtVaGetValues ( mono_radio, XmNset, &SelectMono, NULL );      // from widgets in UI.
              XtVaGetValues ( imono_radio, XmNset, &SelectInvert, NULL );
              XtVaGetValues ( save_xwd_check, XmNset, &DoSaveXwd, NULL );
              XtVaGetValues ( save_jpg_check, XmNset, &DoSaveJpg, NULL ); // 90276 AE 111407
              XtVaGetValues ( save_ps_check, XmNset, &DoSavePS, NULL );
              XtVaGetValues ( printer_check, XmNset, &DoPrintOut, NULL );
              XwdFile = XmTextGetString( save_xwd_name );  // get name form widget
              JpgFile = XmTextGetString( save_jpg_name );  // get name form widget // 90276 AE 111407
              PSFile = XmTextGetString( save_ps_name );    // get name form widget
              Printer = XmTextGetString( printer_site );  // get name form widget

              // Change end of line character to end of string
              int ch_EOL = '\n';
              char *at_EOL = strchr( XwdFile, ch_EOL );
              if ( at_EOL != NULL )
              {
                 at_EOL[0] = '\0';  
              } /* No end of line character */
              at_EOL = strchr( JpgFile, ch_EOL ); // 90276 AE 111407
              if ( at_EOL != NULL )
              {
                 at_EOL[0] = '\0';  
              } /* No end of line character */
              at_EOL = strchr( PSFile, ch_EOL );
              if ( at_EOL != NULL )
              {
                 at_EOL[0] = '\0';  
              } /* No end of line character */
              
              if ( Printer != NULL && *Printer != '\0' )
              {
                  sprintf ( PrinterString, "-P%s", EV_NS(Printer) );
              }
              else PrinterString[0] = '\0';

              if ( DoSaveXwd )  // do checks for xwd file, is it ok to use ?
              {
                 if ( access( XwdFile, F_OK ) == 0 ) // file exists
                    if ( tr_error_handler ( ERR_YES_NO, UI_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                      XwdFile, "exists, Do you wish to overwrite it ?" ) == False )
                        DoSaveXwd = FALSE;  // override users original setting for this run.
              }
              if ( DoSaveXwd )
              { 
		UnisonRaiseDialog ( XtDisplay(print_dialog), print_window ); // 140398 replace XRaiseWindow
                sprintf ( execute_string, "xwd -out %s -id %ld", EV_NS(XwdFile), print_window );

                XtAppAddTimeOut(XtWidgetToApplicationContext(dialog),
                                (XtIntervalId)1000,
                                (XtTimerCallbackProc)print_it,
                                execute_string);
                
              }

              // 90276 AE 111407 begin
              //
              // Added call to 3rd-party program 'xsnap' to generate jpeg file.
              //
              // NOTES:
              // xsnap does not currently take a window-id argument, but it
              // will accept a -region argument of the window's absolute geometry.
              // It also requires a font name specified (-fn), because the
              // default font it uses may not be present.  For now, "*"
              // works as an argument, as it matches the first font it finds.
              //              
              // xsnap lives under /vobs/vendor and can be freely modified.
              //
              // Also, xsnap currently requires libjpg, which is standard on
              // Linux, but must be built for Solaris. We build the static
              // version, so there aren't any extra libraries to distribute.
              //
              if ( DoSaveJpg )  // do checks for jpg file, is it ok to use ?
              {
                 if ( access( JpgFile, F_OK ) == 0 ) // file exists
                    if ( tr_error_handler ( ERR_YES_NO, UI_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                      JpgFile, "exists, Do you wish to overwrite it ?" ) == False )
                        DoSaveJpg = FALSE;  // override users original setting for this run.
              }
              if ( DoSaveJpg )
              {
                int pw_x = 0, pw_y = 0;
                unsigned int pw_width = 0, pw_height = 0, pw_border_width = 0, pw_depth = 0;
                Window pw_root = 0, pw_child = 0;
                Display *display = XtDisplay(print_dialog);
                if (XGetGeometry(display, print_window, &pw_root, &pw_x, &pw_y, &pw_width, 
                                 &pw_height, &pw_border_width, &pw_depth) != 0) {
                   if (XTranslateCoordinates(display, print_window, pw_root, 0, 0, &pw_x, &pw_y, &pw_child)) {
		      UnisonRaiseDialog ( XtDisplay(print_dialog), print_window );
                      sprintf ( execute_string, "xsnap -region %dx%d+%d+%d -fn variable -jpg -file %s",
                                pw_width, pw_height, pw_x, pw_y, EV_NS(JpgFile) );

                      XtAppAddTimeOut(XtWidgetToApplicationContext(dialog),
                                      (XtIntervalId)1000,
                                      (XtTimerCallbackProc)print_it,
                                      execute_string);
                   }
                }
              }
              //
              // 90276 AE 111407 end

              if ( DoSavePS )  // do checks for PS file, is it ok to use ?
              {
                 if ( access(PSFile, F_OK ) == 0 ) // file exists
                   if ( tr_error_handler ( ERR_YES_NO, UI_SUPPORT, TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
                     PSFile, "exists, Do you wish to overwrite it ?" ) == False )
                        DoSavePS = FALSE;  // override users original setting for this run.
              } 
              if ( DoSavePS  )
              {
		UnisonRaiseDialog ( XtDisplay(print_dialog), print_window );
    // 32_to_64_porting
                sprintf ( execute_string, "XtoPS %s +frame +border -id 0x%lx %s &",
                   EV_NS(ps_mode), print_window, EV_NS(PSFile) );
                XtAppAddTimeOut(XtWidgetToApplicationContext(dialog),
                                (XtIntervalId)1000,
                                (XtTimerCallbackProc)print_it,
                                execute_string);
              }
              if ( SelectColor )  sprintf ( ps_mode, " -grayscale" );  // determine file output type
                else if ( SelectInvert ) sprintf ( ps_mode, " +swap +grayscale" );
                  else sprintf ( ps_mode, " +grayscale" );   // default to ( SelectMono == True )  
              if ( DoPrintOut )
              {
		 UnisonRaiseDialog ( XtDisplay(print_dialog), print_window );
     // 32_to_64_porting
                 sprintf ( execute_string, "XtoPS %s +frame +border -id 0x%lx  - | lpr %s &",
                   EV_NS(ps_mode), print_window, EV_NS(PrinterString)  );
                  XtAppAddTimeOut(XtWidgetToApplicationContext(dialog),
                                  (XtIntervalId)1000,
                                  (XtTimerCallbackProc)print_it,
                                  execute_string);
              }
            }
          }
          break;
        default :
          break;
     }
   }
   if( XwdFile ) XtFree( XwdFile );
   if( JpgFile ) XtFree( JpgFile ); // 90276 AE 111407
   if( PSFile ) XtFree( PSFile );
   if( Printer ) XtFree( Printer );
}

// this callback transferrs the selected xwd, jpg, and postscript file selections into the text widgets
static void file_select_ok ( Widget widget, XtPointer , XmFileSelectionBoxCallbackStruct *callback )
{
  char *text = NULL;
  if ( XmStringGetLtoR ( callback->value, XmSTRING_DEFAULT_CHARSET, &text ) )
  {
     if ( widget == XwdFileSelector ) {
        XmTextReplace( save_xwd_name, (XmTextPosition) 0, XmTextGetLastPosition(save_xwd_name), text );
     }
     if ( widget == JpgFileSelector ) { // 90276 AE 111407
        XmTextReplace( save_jpg_name, (XmTextPosition) 0, XmTextGetLastPosition(save_jpg_name), text );
     }
     if ( widget == PSFileSelector  ) {
        XmTextReplace( save_ps_name, (XmTextPosition) 0, XmTextGetLastPosition(save_ps_name), text );
     }
  }
  if ( text ) XtFree ( text );
  XtUnmanageChild ( widget );
}


// this function spawns and/or manages the requested file selection dialogs for the 
// xwd, jpg, and postscript file selections.
static void enVision_print_file ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *) 
{
  intptr_t choice = reinterpret_cast<intptr_t&>(client_data); // 90276 AE 111407

  if ( choice == 0 ) // spawn file selection box to save xwd files
  {
     if ( XwdFileSelector == NULL ) // create it
     {
       XwdFileSelector = XmCreateFileSelectionDialog ( widget, (String)"xwdFileSelectionDialog", NULL, 0 );
       XtAddCallback ( XwdFileSelector, XmNokCallback, (XtCallbackProc)file_select_ok, NULL );
       XtAddCallback ( XwdFileSelector, XmNcancelCallback, (XtCallbackProc)file_select_ok, NULL );
       XtUnmanageChild ( XmFileSelectionBoxGetChild ( XwdFileSelector, XmDIALOG_HELP_BUTTON ));
     }
     XtManageChild ( XwdFileSelector );
  }
  else if (choice == 1) // do it for JPG files // 90276 AE 111407
  {
     if ( JpgFileSelector == NULL ) // create it
     {
       JpgFileSelector = XmCreateFileSelectionDialog ( widget, (String)"jpgFileSelectionDialog", NULL, 0 );
       XtAddCallback ( JpgFileSelector, XmNokCallback, (XtCallbackProc)file_select_ok, NULL );
       XtAddCallback ( JpgFileSelector, XmNcancelCallback, (XtCallbackProc)file_select_ok, NULL );
       XtUnmanageChild ( XmFileSelectionBoxGetChild ( JpgFileSelector, XmDIALOG_HELP_BUTTON ));
     }
     XtManageChild ( JpgFileSelector );
  }
  else if (choice == 2) // do it for PS files
  {
     if ( PSFileSelector == NULL ) // create it
     {
       PSFileSelector = XmCreateFileSelectionDialog ( widget, (String)"psFileSelectionDialog", NULL, 0 );
       XtAddCallback ( PSFileSelector, XmNokCallback, (XtCallbackProc)file_select_ok, NULL );
       XtAddCallback ( PSFileSelector, XmNcancelCallback, (XtCallbackProc)file_select_ok, NULL );
       XtUnmanageChild ( XmFileSelectionBoxGetChild ( PSFileSelector, XmDIALOG_HELP_BUTTON ));
     }
     XtManageChild ( PSFileSelector );
  }

}

// This function call will create ( if necessary ) and map an enVision print dialog
// It has integrated into it the mapping callback, so that  every time it is invoked,
// uses the most recent list from shared memory.
void enVision_print_utility ( 
   Widget parent,          // widget that is the dialog's parent, only used for creation of the dialog
   Window window_to_print, // window Id of the thing you want printed
   const char* program )         // name of the program, used to create default file names
{
   Arg wargs[16];
   int num_args = 0;
   
   sprintf( file_seed_name, "%s", EV_NS(program) ); // cache this for auto file name generation. 
   if ( print_dialog == NULL ) // create selection box if not initialized, otherwise just show it.
   {
     print_dialog = XmCreatePromptDialog( parent, (String) "enVisionPrintDialog", NULL, 0 );  // create selection dialog
     XtAddCallback ( print_dialog, XmNokCallback, (XtCallbackProc)enVision_print_ok, (XtPointer)window_to_print );
     XtAddCallback ( print_dialog, XmNmapCallback, (XtCallbackProc)enVision_print_map, NULL );
     XtUnmanageChild ( XmSelectionBoxGetChild ( print_dialog, XmDIALOG_HELP_BUTTON ));  // dump these, we dont 
     XtUnmanageChild ( XmSelectionBoxGetChild ( print_dialog, XmDIALOG_TEXT ));        // dump these, we dont 
     XtUnmanageChild ( XmSelectionBoxGetChild ( print_dialog, XmDIALOG_SELECTION_LABEL )); // want to look at them!
     num_args = 0;

     Widget table_container = XtCreateManagedWidget ( "mainForm", xmFormWidgetClass, print_dialog, NULL, 0 );
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     Widget radio_box = XmCreateRadioBox ( table_container, (String) "colorRadioBox", wargs,  num_args );
     num_args = 0;
     color_radio = XtVaCreateManagedWidget( "colorButton", xmToggleButtonWidgetClass, radio_box, NULL );
     mono_radio = XtVaCreateManagedWidget( "monoButton", xmToggleButtonWidgetClass, radio_box, NULL );
     imono_radio = XtVaCreateManagedWidget( "invertedButton", xmToggleButtonWidgetClass, radio_box, NULL );
     XtManageChild ( radio_box );
     
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNtopWidget,       radio_box );       num_args++;
     Widget sep2 = XtCreateManagedWidget( "colorSeparator", xmSeparatorWidgetClass, table_container, wargs, num_args );
     num_args = 0;

     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNtopWidget,        sep2 );           num_args++;
     Widget xwd_form = XtCreateManagedWidget ( "xwdForm", xmFormWidgetClass, table_container, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_NONE );  num_args++;
     save_xwd_check = XtCreateManagedWidget( "enableXwdButton", xmToggleButtonWidgetClass, xwd_form, wargs, num_args );  
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftWidget,       save_xwd_check  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightPosition,    50  ); num_args++;
     save_xwd_file = XtCreateManagedWidget( "saveXwdButton", xmPushButtonWidgetClass, xwd_form, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNleftPosition,     50  ); num_args++;
     save_xwd_name = XtCreateManagedWidget( "saveXwdText", xmTextWidgetClass, xwd_form, wargs, num_args );
     num_args = 0;

     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNtopWidget,        xwd_form );           num_args++;
     // 90276 AE 111407 begin
     //
     Widget jpg_form = XtCreateManagedWidget ( "jpgForm", xmFormWidgetClass, table_container, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_NONE );  num_args++;
     save_jpg_check = XtCreateManagedWidget( "enableJpgButton", xmToggleButtonWidgetClass, jpg_form, wargs, num_args );

     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftWidget,       save_jpg_check  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightPosition,    50  ); num_args++;
     save_jpg_file = XtCreateManagedWidget( "saveJpgButton", xmPushButtonWidgetClass, jpg_form, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNleftPosition,     50  ); num_args++;
     save_jpg_name = XtCreateManagedWidget( "saveJpgText", xmTextWidgetClass, jpg_form, wargs, num_args );
     num_args = 0;

     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNtopWidget,        jpg_form );       num_args++;
     //
     // 90276 AE 111407 end
     Widget ps_form = XtCreateManagedWidget ( "psForm", xmFormWidgetClass, table_container, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_NONE );  num_args++;
     save_ps_check = XtCreateManagedWidget( "enablePsButton", xmToggleButtonWidgetClass, ps_form, wargs, num_args );

     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftWidget,       save_ps_check  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightPosition,    50  ); num_args++;
     save_ps_file = XtCreateManagedWidget( "savePsButton", xmPushButtonWidgetClass, ps_form, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNleftPosition,     50  ); num_args++;
     save_ps_name = XtCreateManagedWidget( "savePsText", xmTextWidgetClass, ps_form, wargs, num_args );
     num_args = 0;

     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_NONE );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNtopWidget,        ps_form );        num_args++;
     Widget printer_form = XtCreateManagedWidget ( "printerForm", xmFormWidgetClass, table_container, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_NONE );  num_args++;
     printer_check = XtCreateManagedWidget( "enablePrintButton", xmToggleButtonWidgetClass, printer_form, wargs, num_args );

     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_WIDGET );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftWidget,       printer_check  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNrightPosition,    50  ); num_args++;
     Widget printer_label = XtCreateManagedWidget( "printerLabel", xmLabelWidgetClass, printer_form, wargs, num_args );
     num_args = 0;
     XtSetArg ( wargs[num_args], XmNtopAttachment,    XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNbottomAttachment, XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNrightAttachment,  XmATTACH_FORM );  num_args++;
     XtSetArg ( wargs[num_args], XmNleftAttachment,   XmATTACH_POSITION  ); num_args++;
     XtSetArg ( wargs[num_args], XmNleftPosition,     50  ); num_args++;
     printer_site = XtCreateManagedWidget( "printerSiteText", xmTextWidgetClass, printer_form, wargs, num_args );

     XtAddCallback ( save_xwd_file, XmNactivateCallback, (XtCallbackProc)enVision_print_file, (XtPointer)0 );
     XtAddCallback ( save_jpg_file, XmNactivateCallback, (XtCallbackProc)enVision_print_file, (XtPointer)1 ); // 90276 AE 111407
     XtAddCallback ( save_ps_file,  XmNactivateCallback, (XtCallbackProc)enVision_print_file, (XtPointer)2 ); // 90276 AE 111407
     XtManageChild ( table_container );  // make the selection dialog box show up.
   }
   XtManageChild ( print_dialog );  // make the selection dialog box show up.
}











