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
// started 5-5-94 VG

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmMessage_h
#include <Xm/MessageB.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#include <Xm/Text.h>
#include <Xm/Scale.h>
#include <Xm/ToggleB.h>
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef _evm_noname_hxx_
#include  <evm_noname.hxx>  // added 8-6-93 VG
#endif
#include <common_code.hxx>
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <ev_motif_common.hxx>
#include <globalWid.hxx>

#ifndef _wafer_list_hxx_
#include <wlist.hxx>
#endif

#define STDF_MAGNUM -32000

extern char *program_name;
extern Gcm *gcm;
extern evm_noname *object_holder;
extern EV_Comm *parent_comm;

extern waferView *main_list;
extern virtual_wafer *vwd; // the new container class
extern resultSheet *result_view;
extern char eow_printer_name[128]; // 5-11-94 VG
extern Pixel bkgColor;
extern char_list *name_cache;

const char *PassStr = "PASS";
const char *FailStr = "FAIL";
Widget wmt_finder = NULL;
Widget debugDialog = NULL;
static int expose_1, expose_2, expose_3, expose_4; // for collection of expose rectangles
static int processing_tests = False; // gate end of test data collection

void set_message_text ( const char* string );  // in enVisionInit.cxx
void deiconify_tool();
void pop_tool();
void got_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void end_of_test_response( int lastbin );
void start_of_test_response( int xcoord, int ycoord );
void capture_test_prog_names();

// stop processing end of test actions
void suspend_processing()
{
  processing_tests = False;
}

void resume_processing()
{
  processing_tests = True;
}

void read_data_set (Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    char buf1[1000];
    FILE* fp = NULL;
    int xcoord = 0, ycoord = 0, binn = 0, sn = 0;
    int counter = 0, tbin = 0, hibin = 0;
    char *choice = NULL;
    SharedMemory::lock shmLock;
    EVO_Bin *xbin = NULL;
    EVO_WaferDescriptor *lwd = NULL;
#if READY
    main_list->get_wafer();
#endif
   EVO_BinMap *abm = (EVO_BinMap*)EV_CURTP->GetActiveBinMap ();
    if ( abm == NULL )
    {
        set_message_text ( "No active BinMap, aborting"  );
        return;
    }
    if ( lwd == NULL )
    {
        set_message_text ( "No WaferDescriptor loaded, aborting"  );
        return;
    }
#if READY
    main_list->reset_wafer_display();
#endif
    for ( tbin = 0; tbin < 128; tbin++)  // find the largest bin defined in
    {                                    // the binmap
        xbin = abm->GetBin (tbin);
        if ( xbin ) hibin = tbin;
        if ( xbin == NULL ) break;
    }


    if ( XmStringGetLtoR(callback_data->value, XmSTRING_DEFAULT_CHARSET, &choice) )
    {
       counter=0;
       fp = fopen ( choice, "r" );
       if ( fp )
       {
          sprintf ( buf1, "debug dataset previewer processing %s", EV_NS(choice ));
          set_message_text ( buf1 );
          while ( fscanf (fp, "%d %d %d", &xcoord, &ycoord, &binn ) != EOF )
          {
             EV_CURTP->SetWaferCoords( xcoord, ycoord );
             xbin = abm->GetBin ( counter ); // get softbin ?! No!
             if ( xbin )
             {
                 lwd ->SetPoint (xbin->GetSoftBinNumber(),
                                 ( xbin->GetBinType() == EVB_PASS ),
                                 xbin->GetHWBin(), sn, sn%4+1,
                                 xbin->GetFullName());
                 TR_DEBUG7( LWF_TOOL, BIT_1, 0, "WMT PROCESSING user coord %3d, %3d, bin %3d = 0x%X, sw = %3d, hw =%2d, binname = %s",
                             xcoord, ycoord, binn, xbin, xbin->GetSoftBinNumber(),
                             xbin->GetHWBin() , xbin->GetFullName());
             }
             else  lwd->SetPoint ( EVB_NullBin, False, EVB_NullBin, sn, sn%4+1, NULL );
             sn++;
             counter++;
             if ( counter > hibin ) counter = 0; // rotate thru the list of bins
             if ( sn > 1000 ) break;
          }
          fclose ( fp );
       }
       else
       {
           sprintf ( buf1, "debug dataset previewer could not open %s", EV_NS(choice ));
           set_message_text ( buf1 );
       }
       XtFree ( choice );
    }
#if READY
    main_list->get_ui_status();
    main_list->revisualize_wafer();
#endif
}

void do_debug_data_set()  // 3-10-95 VG
{
    if ( debugDialog == NULL )
    {
       set_message_text ( "Creating debug dataset previewer." );
       debugDialog = XmCreatePromptDialog( mainWindow, (String)"debugDataSetDialog", NULL, 0 );
       XtManageChild( XmSelectionBoxGetChild( debugDialog, XmDIALOG_APPLY_BUTTON));
       XtUnmanageChild( XmSelectionBoxGetChild( debugDialog, XmDIALOG_HELP_BUTTON));
       XtAddCallback ( debugDialog, XmNokCallback, (XtCallbackProc)read_data_set, NULL);
       XtAddCallback ( debugDialog, XmNapplyCallback, (XtCallbackProc)read_data_set, NULL);
    }
    XtManageChild (debugDialog);
    set_message_text ( "Manage debug dataset previewer." );
}

void update_text_statistics() // 5-5-94 VG
{
    char buffer[8000];
   // char progname_str[1024];
   char time_str[30];
   // char lot_str[30];
   // char wafer_str[30];
   // char device_str[80];
   char stat_str1[100];
   char stat_str2[100];
   TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT update_text_statistics()" );

   // if ( EV_CURTP->GetProgName () ) sprintf ( progname_str, "Program : %s", EV_NS(EV_CURTP->GetProgName () ));
   // else sprintf ( progname_str, "Program :(None)" );

   time_t the_time = time(NULL);
   tm t;
   struct tm *clock= localtime_r (&the_time, &t);
   char acb[32];
   sprintf ( time_str, "%s", EV_NS(asctime_r( clock, acb ) ));

   // if ( EV_CURTP->GetLotId() ) sprintf ( lot_str, "Lot ID : %s", EV_NS(EV_CURTP->GetLotId() ));
   //   else sprintf ( lot_str, "Lot ID : (None)" );
   // if ( EV_CURTP->GetWaferId () ) sprintf ( wafer_str, "Wafer ID : %s", EV_NS(EV_CURTP->GetWaferId () ));
   // else sprintf ( wafer_str, "Wafer ID : (None)" );
   // if ( EV_CURTP->GetDevice () ) sprintf ( device_str, "Device : %s", EV_NS(EV_CURTP->GetDevice() ));
   // else sprintf ( device_str, "Device : (None)" );
   float ppc = 0.0, fpc = 0.0;
   int allpass = 0, allfail = 0;

   { // the easy way...
     SharedMemory::lock shmLock;
     allpass = EV_CURTP->GetTotalPass ( ev_AllSites );
     allfail = EV_CURTP->GetTotalFail ( ev_AllSites );
   }

   if ( vwd )
     {
       // SPR 159073 in case get_total_die() = 0 wrong "%" calculation
       int totalDie = vwd->get_total_die();
       if (totalDie)
       {
          if (allpass > 0 )
            ppc = ((float) allpass / (float)vwd->get_total_die() ) * 100.0;
          if (allfail > 0 )
            fpc = ((float) allfail / (float)vwd->get_total_die()) * 100.0;
       }
       else
       {
          float passF = (float) allpass;
          float failF = (float) allfail;
          int allTest = allpass + allfail;
          if (allTest)
          {
            ppc = ( passF / (passF + failF)) *100.0;
            fpc = ( failF / (passF + failF)) *100.0;
          }
          else
          {
            ppc = 0.0;
            fpc = 0.0;
          }
       }
       sprintf ( stat_str1, "Statistics :  PASS = %d (%3.1f%%), FAIL = %d (%3.1f%%)",
		 allpass, ppc, allfail, fpc );
       sprintf ( stat_str2, "Tested = %d", vwd->get_total_die()  );
     }
   else
     {
       sprintf ( stat_str1, "%s", "Statistics :  PASS = 0 (0.0%%), FAIL =  0 (0.0%%)" );
       sprintf ( stat_str2, "%s", "Tested = 0" );
     }

   sprintf ( buffer, "%s\n%s%s      %s     %s\n%s\n%s\n",
	     name_cache->get_entry(0),
	     EV_NS(time_str),
	     name_cache->get_entry(3),
	     name_cache->get_entry(2),
	     name_cache->get_entry(1),
	     stat_str1, stat_str2 );

   XmTextSetString ( staticInfoText, buffer );
   //    XmString xmstring = XmStringCreateLtoR (buffer, XmSTRING_DEFAULT_CHARSET );
   //    XtVaSetValues( staticInfoText, XmNlabelString, xmstring, NULL );
   //    XmStringFree( xmstring );
   //    xmstring = NULL;
}

void print_wafer()
{

   TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT  print_wafer()" );
    char execute_string[255], PrinterString[80]; // borrowed code from PrintDialog.cxx 5-11-94 VG
    Window win = XtWindow(mainWindow);
    UnisonRaiseTool ( XtDisplay(mainWindow), win ); //140398 replace XRaiseWindow
    if ( eow_printer_name[0] != '\0' )
        snprintf ( PrinterString, sizeof(PrinterString), "-P%s &", EV_NS(eow_printer_name ));
    else snprintf ( PrinterString, sizeof(PrinterString), " &" );
    system ( "sleep 1" ); // purposely left in because it so beautifully stupid
    snprintf ( execute_string, sizeof(execute_string), "XtoPS +grayscale +frame +border -id %ld - | lpr %s",
              win, EV_NS(PrinterString ));
    system ( execute_string );  // 4-11-93 VG


    set_message_text ( "PRINTING WAFER" );
}

void start_of_wafer_response()
{
  set_message_text ( "START OF WAFER" );
  TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT start_of_wafer_response()" );
  capture_test_prog_names();
  vwd->sow_action();
  set_message_text ( "" );
}

void end_of_wafer_response()
{
  TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT end_of_wafer_response()" );
  set_message_text ( "END OF WAFER" );
  capture_test_prog_names();
  vwd->eow_action();
  if ( XmToggleButtonGetState ( uiEowButton ) ) deiconify_tool();
  if ( XmToggleButtonGetState ( popEowButton ) ) pop_tool();
  if ( XmToggleButtonGetState ( printWaferButton ) ) print_wafer();
}

void start_of_test_response( int, int )
{
  TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT start_of_test_response()" );
  vwd->sot_action();
  // too spammy at 4500 die! /// set_message_text ( "START OF TEST" );
}

void end_of_test_response( int skipdraw )
{
  TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT end_of_test_response()" );
  //    SharedMemory::lock shmLock;
  if ( processing_tests == True ) // can be shut off for actions of signifigance
    {                             // that need to be done with interruption
      vwd->eot_action(skipdraw);
      update_text_statistics(); // 5-5-94 VG
      if ( XmToggleButtonGetState ( uiEotButton ) ) deiconify_tool();
      if ( XmToggleButtonGetState ( popEotButton ) ) pop_tool();
    }
  //  too spammy at 4500 die! /// set_message_text ( "END OF TEST" );
}

void scroll_horiz ( Widget, XtPointer, XmScrollBarCallbackStruct *call )
{
   TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT scroll_horiz()" );
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        if ( main_list )
          main_list->scroll_y ( call->value );
        break;
      default :
        break;
    }
}

void scroll_vert ( Widget, XtPointer, XmScrollBarCallbackStruct *call )
{
   TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT scroll_vert()" );
   switch ( call->reason )
   {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        if ( main_list )
          main_list->scroll_x ( call->value );
        break;
      default :
        break;
    }
}

void make_big_rect (int x, int y, int width, int height ) // gets total area of exposures
{
//   TR_DEBUG4 ( DEVICE_TOOL, BIT_15, 0, "WMT make_big_rect ( %d, %d, %d, %d )", x, y,  width, height );
   expose_1 = imin ( x, expose_1 );
   expose_2 = imin ( y, expose_2 );
   expose_3 = imax ( x+width, expose_3 );
   expose_4 = imax ( y+height, expose_4 );
}

void x_events ( Widget widget, XtPointer, XEvent *event )
{
    sCOORD *coord = NULL;
    TR_DEBUG0 ( LWF_TOOL, BIT_4, 0, "WMT x_events()" );
    switch ( event->type )
    {
      case Expose :
      {
          expose_1 = expose_2 = 32000;
          expose_3 = expose_4 = 0; // reset (for collection of expose rectangles )
          do
          {
             make_big_rect ( event->xexpose.x, event->xexpose.y,    // collect rectangles
                             event->xexpose.width, event->xexpose.height );
          }
          while ( XCheckWindowEvent( gcm->get_display(), XtWindow(widget), ExposureMask, event) );
          if ( main_list )
	    main_list->draw_list();
      }
      break;
      case ConfigureNotify :
        if ( main_list )
        {
           coord = main_list->get_coord();
	   if (coord )
	     coord->setViewportExtents ( event->xconfigure.width, event->xconfigure.height );
           main_list->autoscale();
           main_list->scale_scrollbars();
           XmTextShowPosition ( staticInfoText, (XmTextPosition)0 );
        }
        break;
    }
}


void call_obj_finder()  // in wafer_support.cxx 5-11-94 VG
{
    TR_DEBUG0 ( LWF_TOOL, BIT_4, 0, "WMT  call_obj_finder()" );
    if ( TR_DEBUG ( LWF_TOOL, BIT_0, 0 ) )
        do_debug_data_set();

    wmt_finder = enVision_object_list ( wmt_finder, mainWindow, EV_WAFER_DESCRIPTOR,
                                        (XtCallbackProc)got_object );
}

void program_new_wafer_description() // 5-11-94 VG
{
   SharedMemory::lock shmLock;
   Expr *expr = NULL;
   char *string = NULL;
   int direct = 0, install_new = False;
   boolean state = FALSE;
   TR_DEBUG0 ( LWF_TOOL, BIT_5, 0, "WMT program_new_wafer_description()" );

   EVO_WaferDescriptor *current_obj = (EVO_WaferDescriptor*)object_holder->get_object();
   if ( current_obj == NULL )
   {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      current_obj = new(BASE_SHMINFO) EVO_WaferDescriptor();
      install_new = True ;
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                          // Note that we're sort of hacking this but, we want the flow tool
                                                          // to reread the subflow when this message is recieved
       XFlush(gcm->get_display());            // now flush that message out quickly
   }

   if ( current_obj )
   {
       string = XmTextGetString( diameterText );
       if ( string )
       {
          expr = current_obj->GetDiamterExpr();
          if ( expr ) expr->Change ( string );
          XtFree ( string );
          string = NULL;
       }
       string = XmTextGetString( dieXLengthText );
       if ( string )
       {
          expr = current_obj->GetDieXExpr();
          if ( expr ) expr->Change ( string );
          XtFree ( string );
          string = NULL;
       }
       string = XmTextGetString( dieYLengthText );
       if ( string )
       {
          expr = current_obj->GetDieYExpr();
          if ( expr ) expr->Change ( string );
          XtFree ( string );
          string = NULL;
       }

       string = XmTextGetString( numOfDieText );
       if ( string )
       {
          current_obj->NumberOfDie( (unsigned)atoi(string) );
          XtFree ( string );
          string = NULL;
       }

       string = XmTextGetString( firstDieXcoordText );
       if ( string )
       {
          current_obj->XCoord1stDie( atoi(string) );
          XtFree ( string );
          string = NULL;
       }
       string = XmTextGetString( firstDieYCoordText );
       if ( string )
       {
          current_obj->YCoord1stDie( atoi(string) );
          XtFree ( string );
          string = NULL;
       }

       string = XmTextGetString( firstDieXPositionText );
       if ( string )
       {
          current_obj->XPosition1stDie( atoi(string) );
          XtFree ( string );
          string = NULL;
       }
       string = XmTextGetString( firstDieYPositionText );
       if ( string )
       {
          current_obj->YPosition1stDie( atoi(string) );
          XtFree ( string );
          string = NULL;
       }

       string = XmTextGetString( saveDestinationText );
       if (string)
       {
           current_obj->SaveDestination( string );
           XtFree( string );
           string = NULL;
       }
       state = XmToggleButtonGetState( autoSaveCheckBox );
       expr = current_obj->GetAutoSaveEnableExpr();
       if ( expr ) expr->Change ( state ? "TRUE" : "FALSE" );

       direct = EVM_get_option(orientationOptionMenu);
       switch ( direct )
       {
          case 0 :  current_obj->Orientation( Top ); break;
          case 1 :  current_obj->Orientation( Right ); break;
          case 2 :  current_obj->Orientation( Bottom ); break;
          case 3 :  current_obj->Orientation( Left ); break;
          case 4 :  current_obj->Orientation( Undefined_direction ); break;
       }
       direct = EVM_get_option(xIncreaseOptionMenu);
       switch ( direct )
       {
          case 0 :  current_obj->IncreasingXDirection( Left ); break;
          case 1 :  current_obj->IncreasingXDirection( Right ); break;
          case 2 :  current_obj->IncreasingXDirection( Undefined_direction ); break;
       }
       direct = EVM_get_option(yIncreaseOptionMenu);
       switch ( direct )
       {
          case 0 :  current_obj->IncreasingYDirection( Top ); break;
          case 1 :  current_obj->IncreasingYDirection( Bottom ); break;
          case 2 :  current_obj->IncreasingYDirection( Undefined_direction ); break;
       }

       if ( main_list )  // do we have one ? get stats from object
       {
          double xval = 0.0;
          expr = current_obj->GetDiamterExpr();
          if ( expr ) xval = expr->GetValue();
            else xval = 0;
          main_list->set_diameter ( xval );

          expr = current_obj->GetDieXExpr();
          if ( expr ) xval = expr->GetValue();
            else xval = 0;
          main_list->die_width ( xval );

          expr = current_obj->GetDieYExpr();
          if ( expr ) xval = expr->GetValue();
            else xval = 0;
          main_list->die_height (xval );

          if ( current_obj->IncreasingXDirection() == Left ) main_list->set_display_xdelta( -1 ); // user coords
              else main_list->set_display_xdelta( 1 );

          if ( current_obj->IncreasingYDirection() == Top ) main_list->set_display_ydelta( -1 ); // user coords
              else main_list->set_display_ydelta( 1 );

          main_list->set_coord_origin ( current_obj->XCoord1stDie(), current_obj->YCoord1stDie() ); // user coords
          main_list->set_die_offsets ( current_obj->XPosition1stDie(), current_obj->YPosition1stDie() );  // enVision coords

          main_list->revisualize_wafer();
#ifdef READY
          if ( main_list->get_ui_status() == True ) // ui is ( partly ) off screen
          {
               EV_WARNING0(FALSE,"Part of the wafer was not visible, display offsets adjusted." );
               if ( current_obj && main_list )
               {
                   current_obj->XPosition1stDie( main_list->get_xdie_offset() );
                   current_obj->YPosition1stDie( main_list->get_ydie_offset() );
               }
          }
#endif
       }
    }
    if ( install_new == True )
   {
      object_holder->object_change_tool_own ( (BaseSymbol *)current_obj );
   }
}

