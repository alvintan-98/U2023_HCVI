////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// This file initializes enVision specific UI objects after BX gets done.
#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

#include <tool_frames.hxx>
#include <toolbars.hxx>
#include "include/common_code.hxx"
#include <Xm/PanedW.h>
#include <Xm/ScrolledW.h>
#include <Xm/SashP.h>

#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly
#include <evm_messagebox.hxx>  //86643 error handling dialog
#include <evm_fast_help.hxx> // 100195 05-23-2005 MEM


#include <tool_swto.hxx>
extern SwMemoryObject *swtest; // 104427 10-26-2005 MEM

#define NUM_STK 6
#define TOFFSET 24

extern const char *program_name;
Cursor paneHc = None;

Expr *pin_expr = NULL, *bus_expr = NULL;
Gcm *gcm = NULL;
evm_noname *object_holder = NULL;
EV_Comm *parent_comm = NULL;
ev_SiteNumber siteNumber = 1;
Pixmap ltx_bm_pixmap = None;
EV_Comm *xexpr_comm = NULL;
evm_dashboard *idashboard = NULL; // 86643
EV_Comm_Container *commholder = NULL; // 88214 9/21/04 VG
static char *overlay_object_name = NULL; // for object overlay 9/9/04 VG
// 100195 05-20-2005 MEM
fast_help * fhelp = NULL;

Widget note1 = NULL, note2 = NULL, note3 = NULL, note4 = NULL;
Widget note5 = NULL, note5a = NULL, note6 = NULL, note7 = NULL;
Widget note8 = NULL; // addr lookup 3-20-01 VG
Widget fbutt1 = NULL,  fbutt2 = NULL, fbutt3 = NULL;
Widget fbutt4 = NULL, fbutt5 = NULL, fbutt6 = NULL;
evm_tab_manager * tman = NULL; // 108231 05-18-2006 MEM
Widget tbutt1 = NULL,  tbutt2 = NULL, tbutt3 = NULL;
Widget tbutt4 = NULL, tbutt5 = NULL, tbutt6 = NULL;
Widget pane1 = NULL, pane2 = NULL, repairMenu = NULL, repairRef = NULL;
Widget at_push = NULL, at_text = NULL;

Widget scrolledWindow1 = NULL, hScrollBar1 = NULL, vScrollBar1 = NULL;
Widget scrolledWindow2 = NULL, hScrollBar2 = NULL, vScrollBar2 = NULL;
Widget scrolledWindow3 = NULL, hScrollBar3 = NULL, vScrollBar3 = NULL;
Widget scrolledWindow4 = NULL, hScrollBar4 = NULL, vScrollBar4 = NULL;
Widget scrolledWindow5 = NULL, hScrollBar5 = NULL, vScrollBar5 = NULL;
Widget scrolledWindow5a = NULL, hScrollBar5a = NULL, vScrollBar5a = NULL;
Widget scrolledWindow6 = NULL, hScrollBar6 = NULL, vScrollBar6 = NULL;
Widget scrolledWindow7 = NULL, hScrollBar7 = NULL, vScrollBar7 = NULL;
Widget scrolledWindow8 = NULL, hScrollBar8 = NULL, vScrollBar8 = NULL;

flem_table *flem_frame = NULL;
buss_table *buss_frame = NULL;
busspin_table *busspin_frame = NULL;
dataaddr_table *dataaddr_frame = NULL;
addrtxr_table *addrtxr_frame = NULL;
addrtxc_table *addrtxc_frame = NULL;
sector_table *sector_frame = NULL;
redundancy_table *redun_frame = NULL;
lookup_table *lookup_frame = NULL;
Cursor WatchThis = None;

UndoList SharedUndoList;

extern void DestroyToolbars();
extern void SetUpToolbars();
extern Boolean CreateNewObject( Widget parent, char * obj_name);
extern void New_cb(Widget, XtPointer, XtPointer);
extern void PageChanged_cb(Widget, XtPointer, XtPointer);
extern Boolean enVision_site_locked();
extern void delete_anon_object();

Widget evm_create_xdefault_dialog ( Widget, Gcm *, const char*, XtCallbackProc );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void xdef_changed_cb( Widget, XtPointer, XtPointer);
void initalize_gcm ( Display *, Window, const char * );
void exit_tool_really(int sig = 0);
void init_matrix(Widget); // callbacks.cxx: setup the matrix
void set_motif_text (  Widget, const char* );
void establish_context ( char *new_name );
void ChangeSiteID( ev_SiteNumber );
void tool_sig_handler(int sig, int code=0, sigcontext *scp=0, char *addr=0);
void holder_loads_memory ( BaseSymbol *basesymbol_ptr );
void do_set_lookup( Widget, XtPointer, XtPointer );
void setup_tool_buttons ( EV_MemoryDescriptor *memory );  // 10-20-95 VG

extern base_table_state *LastSheet;
void UpdateLastSheet();


void global_select ( int row, int col, int personality );
void exit_tool_really_func()
{
    exit_tool_really();
}

void show_dialog ( Widget dialog ) // incorporates bquinn fix for disappeared boxes due to motif bug.
{
  XtUnmanageChild ( dialog ); // bquinn fix
  XtManageChild ( dialog );
  if (dialog == addrLookupForm) {
  }
  UnisonRaiseDialog(XtDisplay (dialog), XtWindow (XtParent (dialog))); //140398 replace XMapRaised
}

void
set_watch_cursor(Window window_id, const char * str)
{
   static Cursor cursor;
   Display *dpy;

   dpy = XtDisplay(main_window);
   if (!cursor) {
      cursor = XCreateFontCursor(dpy, XC_watch);
   }
   XUndefineCursor( dpy, window_id );
   XDefineCursor( dpy , window_id, cursor );

   set_message_text (str);

   XFlush ( DisplayP );
}

void
reset_tool_cursor(Window window_id, const char * str)
{
   //Display *dpy;

   /*dpy =*/ XtDisplay(main_window);
   XUndefineCursor( XtDisplay(main_window),window_id );
   set_message_text ( str );

   XFlush ( DisplayP ); // LTXtr25066, 01-21-03 MEM
}

void set_message_text ( const char* string ) // 8-4-93 VG
{
  if (idashboard)
    idashboard->SetMessage ( string );

   XFlush ( DisplayP ); // LTXtr25066, 01-21-03 MEM
}

void AlertStatus ( const char* string ) //86643 5/12/2004 VG
{
  if (idashboard)
    idashboard->SetAlertMessage ( string );
}

void process_input_arg ( int argc, char **argv ) // in enVisionInit.cxx
{
   TR_DEBUG0( AXIS_TOOL, BIT_0, 0, "axisTool process_input_arg()" );
   if ( argc > 1 )     // Check for command line arguments for object name, etc.
   {
      for ( int arg_count = 1; arg_count<argc; arg_count++ )
      {
         if  (strcmp (argv[arg_count], "-shmptr" ) == 0 )
         {
            arg_count++;
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "PlotDataTool option -shmptr : EV_Comm = %s", argv[arg_count]);
            EV_CommPtr ss ( argv[arg_count] );  // contruct a shmptr from input
            parent_comm = ss.dref();
            TR_DEBUG1 ( AXIS_TOOL, BIT_0, 0, "plotDataTool  -shmptr, parent_comm = 0x%X", parent_comm );
         }
      }
   }
}

void client_message_handler( Widget, XtPointer, XEvent *event )
{
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( AXIS_TOOL, BIT_1, 0, "Ouch, that wasnt a client message !!!" );
    }
    else
    {
        int16 message1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        int16 message2 = ((window_notify_data_field *)&event->xclient.data)->param2;
        int16 message3 = ((window_notify_data_field *)&event->xclient.data)->param3;
        int16 message4 = ((window_notify_data_field *)&event->xclient.data)->param4;
        TR_DEBUG9( AXIS_TOOL, BIT_1, 0,
                   "axisTool client message ( %s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X) )",
                   EV_Name_ev_action(message1), message1, message1,
                   message2, message2, message3, message3, message4, message4 );
         // remove the rest of extactly same messages
        int queue_len = QLength( gcm->get_display()); // a.k.a the Shelley Jeng voyour function
        for ( int ii=0; ii < queue_len; ii++)
        {
            XEvent next_match_event;
            XPeekEvent ( gcm->get_display(), &next_match_event );
            int16 next_msg1 = ((window_notify_data_field *)&next_match_event.xclient.data)->param1;
            int16 next_msg2 = ((window_notify_data_field *)&next_match_event.xclient.data)->param2;
            int16 next_msg3 = ((window_notify_data_field *)&next_match_event.xclient.data)->param3;
            int16 next_msg4 = ((window_notify_data_field *)&next_match_event.xclient.data)->param4;
            if ((next_msg1 == message1) && (next_msg2 == message2) &&
                (next_msg3 == message3) && (next_msg4 == message4) )
            {
                 // if event is exactly the same as previous one, remove it
                XNextEvent (gcm->get_display(), &next_match_event);
            }
        }
        switch (message1)
        {
          case EV_DISPLAY_SITE_CHANGE: // multisite work
          {
              TR_DEBUG1 ( AXIS_TOOL, BIT_18, 0, "specTool client message EV_DISPLAY_SITE_CHANGE (%d)",
                          EV_CURTP->GetDisplayableSite() );
	      if(enVision_site_locked()) break;	// ignore if we're locked
              ChangeSiteID( EV_CURTP->GetDisplayableSite() );
	      // do all visible
          }
          break;
          case EV_CURSOR_CHANGE:
            reset_tool_cursor(XtWindow(main_window), " ");
            break;
          case  EV_GLOBAL_REFRESH :
            reset_tool_cursor(XtWindow(main_window), " ");
          break;

	case EV_DISCONNECT: // object about 2be overlayed, pull the ejection handle  9/9/04 VG
	  if ( message2 == EV_BEGIN_ACTIONS )
	    {
	      if ( object_holder->get_object() )
		{
		  UpdateLastSheet();
		  char *oname = XmTextGetString ( ActiveObject); // get name out of tool, the object
		  object_holder->clear_object_reference(); // 8-5-94 VG
		  if ( oname ) overlay_object_name = strdup(oname); // save name for reload
		  set_motif_text ( ActiveObject, "" );
		  set_message_text ( "Overlaying object, it will be reloaded upon completion." );
		  set_watch_cursor( XtWindow(main_window), "");
		  if (LastSheet) // attempt to clear the visibe page 1st
		    {
		      LastSheet->set_object ( NULL );
		      LastSheet->RedrawAll();
		    }
		  setup_tool_buttons ( NULL );  // 10-20-95 VG
		  LastSheet = NULL;
		  XtFree ((char*)oname );
		}
	    }
	  else if (message2 == EV_END_ACTIONS ) // suppose to reanimate object zapped via overlay
	    {
 	      if ( overlay_object_name != NULL )
		{
		  BaseSymbol *temp_obj = NULL;
		  SharedMemory::lock shmLock;
		  temp_obj = TR_FindSymbol ( overlay_object_name );
		  if ( temp_obj )
		     object_holder->object_change_comm_own ( temp_obj );
		  if (overlay_object_name) free (overlay_object_name);
		  overlay_object_name = NULL;
		  set_message_text ( "Done with object overlay operation." );
		  reset_tool_cursor(XtWindow(main_window), "");
		}
	      }
	  break;

          case EV_CHANGE:
            TR_DEBUG0( AXIS_TOOL, BIT_3, 0, "EV_CHANGE client message" );
            {
                if ( parent_comm != NULL )   // check for EV_Comm object present
                {
                    SharedMemory::lock shmLock;
		    BaseSymbol *new_obj = (BaseSymbol*)parent_comm->get_object_ptr();   // get data pointer  10-4-93 VG
                    TR_DEBUG1 ( AXIS_TOOL, BIT_1, 0,
                                "client_message_handler() parent_comm entry object = 0x%X", new_obj );
		    if ( new_obj )
                    {
		      object_holder->object_change_comm_own ( new_obj );
		    }
		    else  TR_DEBUG0 ( AXIS_TOOL, BIT_1, 0,
				      "client_message_handler() no object in parent_comm" );



                }
            }
            break;
          case EV_TP_DELETE:  // SHUTDOWN TOOL
          case EV_QUIT:
            tool_sig_handler(0);
            break;
          case EV_QUEUED_EVENTS:
	      // update visibles
              break;
           case EV_EXPR_ATTR_CHANGE :
	      // update visibles
              break;
          case  EV_INTERTOOL :
            break;
          default :
          {
              char buffer[234];
              sprintf ( buffer, "%s %d(0x%X), %d(0x%X), %d(0x%X), %d(0x%X)",
                        EV_NS(EV_Name_ev_action(message1)), message1,  message1,  message2,
                        message2,  message3,  message3,  message4,  message4 ) ;
              TR_DEBUG1( AXIS_TOOL, BIT_1, 0,
                         "client message %s, unhandled", buffer );
	      // set_message_text (buffer);
          }
          break;
        }
    }
}


void do_stack_init ()
{
    // 108042 05-16-2006 MEM converted from XmNnotebook to evm_tab_manager
  tman = new evm_tab_manager ( actionBoard, EVM_TAB_BOTTOM, 7 );

  // test user callback
  tman->add_page_change ( PageChanged_cb );

  Widget manager = tman->get_manager();
  int page = 0;

  // create the Bus Definition page here;
  fbutt1 = XtVaCreateManagedWidget("fbutt1", xmFormWidgetClass, manager, NULL);
  tman->insert_tab( page, "Bus Definition", fbutt1 );
  page++;

  // create the Data Address Encoding here
  fbutt2 = XtVaCreateManagedWidget("fbutt2", xmFormWidgetClass, manager,NULL);
  tman->insert_tab( page, "Data Address Encoding", fbutt2 );
  page++;

  // create the Address Transform here
  fbutt3 = XtVaCreateManagedWidget("fbutt3", xmFormWidgetClass, manager, NULL);
  tman->insert_tab( page, "Address Transform", fbutt3 );
  page++;

  // create the Log Setup here
  fbutt4 = XtVaCreateManagedWidget("fbutt4", xmFormWidgetClass, manager, NULL);
  tman->insert_tab( page, "Log Setup", fbutt4 );
  page++;

  // create the Sector Definition here
  fbutt5 = XtVaCreateManagedWidget("fbutt5", xmFormWidgetClass, manager,  NULL);
  tman->insert_tab( page, "Sector Definition", fbutt5 );
  page++;

  // create the Redundancy Definition here
  fbutt6 = XtVaCreateManagedWidget("fbutt6", xmFormWidgetClass, manager, NULL);
  tman->insert_tab( page, "Redundancy Definition", fbutt6 );
  page++;
}

void update_visible_areas()
{
   if ( XtIsManaged ( flem_frame->GetWidget() ) ) flem_frame->RedrawAll();
   if ( XtIsManaged ( buss_frame->GetWidget() ) )  buss_frame->RedrawAll();
   if ( XtIsManaged ( dataaddr_frame->GetWidget() ) ) dataaddr_frame->RedrawAll();
   if ( XtIsManaged ( addrtxr_frame->GetWidget() ) ) addrtxr_frame->RedrawAll();
   if ( XtIsManaged ( addrtxc_frame->GetWidget() ) ) addrtxc_frame->RedrawAll();
   if ( XtIsManaged ( sector_frame->GetWidget() ) ) sector_frame->RedrawAll();
   if ( XtIsManaged ( redun_frame->GetWidget() ) ) redun_frame->RedrawAll();
   if ( XtIsManaged ( lookup_frame->GetWidget() ) ) lookup_frame->RedrawAll();
}

void do_sheet_init()
{
  // Find out how wide the tab area is so that we can specify some
  // widget sizes to make the panes act right (actionBoard)
  Dimension main_width = 1;
  XtVaGetValues ( actionBoard, XmNwidth, &main_width, NULL );

  pane1 = XtVaCreateWidget("pane1",xmPanedWindowWidgetClass, fbutt1,
			   XmNorientation, XmHORIZONTAL,
			   XmNtopAttachment, XmATTACH_FORM,
			   XmNbottomAttachment, XmATTACH_FORM,
			   XmNrightAttachment, XmATTACH_FORM,
			   XmNleftAttachment, XmATTACH_FORM,
			   XmNsashShadowThickness, 1,
                           XmNsashIndent, 0,
                           XmNsashWidth, 10,
                           XmNspacing, 20,
                           XmNshadowThickness, 0,
                           XmNsashHeight, 700,
			   // XmseparatorShow, True,
			   XmNpaneMinimum, 1,
			   XmNpaneMaximum, 1000,
 			   NULL);

  scrolledWindow2 = XtVaCreateWidget("scrolledWindow",
				     xmScrolledWindowWidgetClass, pane1,
				     XmNscrollingPolicy, XmAPPLICATION_DEFINED,
				     XmNwidth,  Dimension (main_width / 2.5),
				     NULL);
  hScrollBar2 = XtVaCreateManagedWidget("hScrollBar",
				     xmScrollBarWidgetClass, scrolledWindow2,
				     XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar2 = XtVaCreateManagedWidget("vScrollBar",
				     xmScrollBarWidgetClass, scrolledWindow2,
				     XmNorientation, XmVERTICAL, NULL);
  note2 = XtVaCreateManagedWidget("note2",
				     spreadsheetWidgetClass, scrolledWindow2,
                                      NULL);

  scrolledWindow3 = XtVaCreateWidget("scrolledWindow",
				     xmScrolledWindowWidgetClass, pane1,
				     XmNscrollingPolicy, XmAPPLICATION_DEFINED,
				     XmNwidth, main_width - Dimension (main_width/2.5),
				     NULL);
  hScrollBar3 = XtVaCreateManagedWidget("hScrollBar",
				     xmScrollBarWidgetClass, scrolledWindow3,
				     XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar3 = XtVaCreateManagedWidget("vScrollBar",
				     xmScrollBarWidgetClass, scrolledWindow3,
				     XmNorientation, XmVERTICAL, NULL);
  note3 = XtVaCreateManagedWidget("note3",
				     spreadsheetWidgetClass, scrolledWindow3,
                                     NULL);

  buss_frame = new buss_table ( note2,hScrollBar2,vScrollBar2, commandText, gcm );
  busspin_frame = new busspin_table ( note3,hScrollBar3,vScrollBar3, commandText, gcm );
  buss_frame->set_busspins ( busspin_frame ); // let it know about the companion frame
  busspin_frame->set_other_table(buss_frame); // and vice versa 1-14-05 VG
  scrolledWindow1 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, fbutt4,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNtopAttachment, XmATTACH_FORM,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    NULL);
  hScrollBar1 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow1,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar1 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow1,
					XmNorientation, XmVERTICAL, NULL);
  note1 = XtVaCreateManagedWidget("note1",   // create the matrix, like tom cruise....
				 spreadsheetWidgetClass, scrolledWindow1,
                                 NULL);
  flem_frame = new flem_table ( note1, hScrollBar1, vScrollBar1, commandText, gcm );

  scrolledWindow4 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, fbutt2,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNtopAttachment, XmATTACH_FORM,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    NULL);
  hScrollBar4 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow4,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar4 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow4,
					XmNorientation, XmVERTICAL, NULL);
  note4 = XtVaCreateManagedWidget("note4", // create the matrix, like tom cruise....
				 spreadsheetWidgetClass,  scrolledWindow4,
                                 NULL);
  dataaddr_frame = new dataaddr_table( note4,hScrollBar4, vScrollBar4, commandText, gcm );

  at_push = XtVaCreateManagedWidget("alpush", xmPushButtonWidgetClass , fbutt3,
			     XmNtopAttachment, XmATTACH_FORM,
			     XmNbottomAttachment, XmATTACH_NONE,
			     XmNrightAttachment, XmATTACH_NONE,
			     XmNleftAttachment, XmATTACH_FORM,
			     NULL);
  XtAddCallback( at_push, XmNactivateCallback, do_set_lookup, (XtPointer)0);

  at_text = XtVaCreateManagedWidget("altext", xmTextWidgetClass, fbutt3,
			     XmNtopAttachment, XmATTACH_FORM,
			     XmNbottomAttachment, XmATTACH_NONE,
			     XmNrightAttachment, XmATTACH_FORM,
			     XmNleftAttachment, XmATTACH_WIDGET,
			     XmNleftWidget, at_push,
			     NULL);

  pane2 = XtVaCreateWidget("pane2", xmPanedWindowWidgetClass, fbutt3,
			   XmNtopAttachment, XmATTACH_WIDGET,
			   XmNtopWidget, at_push,
			   XmNtopOffset, 3,
			   XmNbottomAttachment, XmATTACH_FORM,
			   XmNrightAttachment, XmATTACH_FORM,
			   XmNleftAttachment, XmATTACH_FORM,
			   XmNorientation, XmHORIZONTAL,
                           XmNsashShadowThickness, 1,
                           XmNsashIndent, 0,
                           XmNsashWidth, 10,
                           XmNspacing, 20,
                           XmNshadowThickness, 0,
                           XmNsashHeight, 700,
			   // XmNseparatorShow, True,
			   NULL);

  scrolledWindow5 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, pane2,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNwidth, main_width / 2,
					    NULL);
  hScrollBar5 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow5,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar5 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow5,
					XmNorientation, XmVERTICAL, NULL);
  note5 = XtVaCreateManagedWidget("note5",
                                  spreadsheetWidgetClass, scrolledWindow5,
                                  NULL);

  scrolledWindow5a = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, pane2,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNwidth, main_width / 2,
					    NULL);
  hScrollBar5a = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow5a,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar5a = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow5a,
					XmNorientation, XmVERTICAL, NULL);
  note5a = XtVaCreateManagedWidget("note5a",
                                   spreadsheetWidgetClass, scrolledWindow5a,
                                   NULL);
  addrtxr_frame = new addrtxr_table( note5, hScrollBar5, vScrollBar5, commandText, at_text, gcm );
  addrtxc_frame = new addrtxc_table( note5a,hScrollBar5a, vScrollBar5a, commandText, gcm );

  scrolledWindow6 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, fbutt5,
                                            XmNresizePolicy, XmRESIZE_ANY,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNtopAttachment, XmATTACH_FORM,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    NULL);
  hScrollBar6 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow6,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar6 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow6,
					XmNorientation, XmVERTICAL, NULL);
  note6 = XtVaCreateManagedWidget("note6",   // sectordef
				 spreadsheetWidgetClass, scrolledWindow6 ,
                                 NULL);
  sector_frame = new sector_table( note6, hScrollBar6, vScrollBar6, commandText, gcm );

  Arg wargs[11];
  memset( wargs, 0, sizeof( Arg[11] ));
  XmString xmstr[2] = { NULL, NULL };

  xmstr[0] = XmStringCreateLtoR((char *)"Repair Solution", XmSTRING_DEFAULT_CHARSET);
  Widget xparent = fbutt6;  // get the widget parent, it's not global.
  Widget mpopup = XmCreatePulldownMenu ( xparent, (String)"repairSPopup", wargs, 0 );
  int ii = (int)EVM_Default;
  for ( ii = (int)EVM_Default; ii< (int)EVM_NumRepairSolutions; ii++ )
    Widget yyy = XtVaCreateManagedWidget (  EVM_RepairSolutionToName( (EVM_RepairSolution)ii),
					    xmPushButtonWidgetClass, mpopup, NULL );
  XtSetArg ( wargs[0], XmNsubMenuId,        mpopup );
  XtSetArg ( wargs[1], XmNtopAttachment,    XmATTACH_FORM );
  XtSetArg ( wargs[2], XmNbottomAttachment, XmATTACH_NONE );
  XtSetArg ( wargs[3], XmNrightAttachment,  XmATTACH_NONE );
  XtSetArg ( wargs[4], XmNleftAttachment,   XmATTACH_FORM );
  XtSetArg ( wargs[5], XmNadjustLast,       False );
  XtSetArg ( wargs[6], XmNlabelString,      xmstr[0] );
  repairMenu = XmCreateOptionMenu ( xparent, (String)"repairMenu", wargs, 7 );
  XtManageChild ( repairMenu );
  XmStringFree( xmstr[0] );

  xmstr[0] = XmStringCreateLtoR((char *)"Repair Reference", XmSTRING_DEFAULT_CHARSET);
  Widget mpopup2 = XmCreatePulldownMenu ( xparent, (String)"repairRPopup", wargs, 0 );
  for ( ii = (int)EVM_LocalCoord; ii<(int)EVM_NumSolutionRef; ii++ )
    Widget yyy = XtVaCreateManagedWidget (  EVM_SolutionRefToName ( (EVM_SolutionRef )ii),
					    xmPushButtonWidgetClass, mpopup2, NULL );
  XtSetArg ( wargs[0], XmNsubMenuId,        mpopup2 );
  XtSetArg ( wargs[1], XmNtopAttachment,    XmATTACH_FORM );
  XtSetArg ( wargs[2], XmNbottomAttachment, XmATTACH_NONE );
  XtSetArg ( wargs[3], XmNrightAttachment,  XmATTACH_NONE );
  XtSetArg ( wargs[4], XmNleftAttachment,   XmATTACH_WIDGET );
  XtSetArg ( wargs[5], XmNadjustLast,       False );
  XtSetArg ( wargs[6], XmNlabelString,      xmstr[0] );
  XtSetArg ( wargs[7], XmNleftWidget,       repairMenu );
  repairRef = XmCreateOptionMenu ( xparent, (String)"repairRef", wargs, 8 );
  XtManageChild ( repairRef );
  XmStringFree( xmstr[0] );

  scrolledWindow7 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass, fbutt6,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNtopAttachment, XmATTACH_WIDGET,
					    XmNtopWidget, repairMenu,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    NULL);
  hScrollBar7 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow7,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar7 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow7,
					XmNorientation, XmVERTICAL, NULL);
  note7 = XtVaCreateManagedWidget("note7",   // redundancydef
				 spreadsheetWidgetClass, scrolledWindow7,
                                 NULL);
  redun_frame = new redundancy_table( note7 ,hScrollBar7, vScrollBar7,
                                      commandText, repairMenu, repairRef, gcm );

  scrolledWindow8 = XtVaCreateManagedWidget("scrolledWindow",
					    xmScrolledWindowWidgetClass,  alForm,
					    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					    XmNtopAttachment, XmATTACH_FORM,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    NULL);
  hScrollBar8 = XtVaCreateManagedWidget("hScrollBar",
					xmScrollBarWidgetClass, scrolledWindow8,
					XmNorientation, XmHORIZONTAL, NULL);
  vScrollBar8 = XtVaCreateManagedWidget("vScrollBar",
					xmScrollBarWidgetClass, scrolledWindow8,
					XmNorientation, XmVERTICAL, NULL);
  note8 = XtVaCreateManagedWidget("note8",   // lookup address
				 spreadsheetWidgetClass, scrolledWindow8,
                                 NULL);

  lookup_frame = new lookup_table( note8,hScrollBar8,vScrollBar8, lookupCommandText, addrLookupForm, gcm );

  XmScrolledWindowSetAreas(scrolledWindow1, hScrollBar1, vScrollBar1, note1);
  XmScrolledWindowSetAreas(scrolledWindow2, hScrollBar2, vScrollBar2, note2);
  XmScrolledWindowSetAreas(scrolledWindow3, hScrollBar3, vScrollBar3, note3);
  XmScrolledWindowSetAreas(scrolledWindow4, hScrollBar4, vScrollBar4, note4);
  XmScrolledWindowSetAreas(scrolledWindow5, hScrollBar5, vScrollBar5, note5);
  XmScrolledWindowSetAreas(scrolledWindow5a, hScrollBar5a, vScrollBar5a, note5a);
  XmScrolledWindowSetAreas(scrolledWindow6, hScrollBar6, vScrollBar6, note6);
  XmScrolledWindowSetAreas(scrolledWindow7, hScrollBar7, vScrollBar7, note7);
  XmScrolledWindowSetAreas(scrolledWindow8, hScrollBar8, vScrollBar8, note8);

  Expr::SetDisplayMode(ev_ShowValue);
  flem_frame->set_display_mode ( (int)ev_ShowValue );
  buss_frame->set_display_mode ( (int)ev_ShowValue );
  busspin_frame->set_display_mode ( (int)ev_ShowValue );
  dataaddr_frame->set_display_mode ( (int)ev_ShowValue );
  addrtxr_frame->set_display_mode ( (int)ev_ShowValue );
  addrtxc_frame->set_display_mode ( (int)ev_ShowValue );
  sector_frame->set_display_mode ( (int)ev_ShowValue );
  redun_frame->set_display_mode ( (int)ev_ShowValue );
  lookup_frame->set_display_mode ( (int)ev_ShowValue );

  flem_frame->SetUndoList(&SharedUndoList);
  buss_frame->SetUndoList(&SharedUndoList);  // doesn't support cut/copy/paste
  busspin_frame->SetUndoList(&SharedUndoList);
  dataaddr_frame->SetUndoList(&SharedUndoList);
  addrtxr_frame->SetUndoList(&SharedUndoList);
  addrtxc_frame->SetUndoList(&SharedUndoList);
  sector_frame->SetUndoList(&SharedUndoList);
  redun_frame->SetUndoList(&SharedUndoList);
  lookup_frame->SetUndoList(&SharedUndoList); //Put on separate list? No, but its hokey-ish.


  XtManageChild ( scrolledWindow2 );  // DONT CHANGE THIS ORDERING
  XtManageChild ( pane1 );            // OR ELSE THE INITIAL DISPLAY COMES
  XtManageChild ( scrolledWindow3 );  // UP SCREWY  1-11-04 VG


  XtManageChild ( pane2 );

  Dimension height = 0;
  XtVaGetValues(pane1, XmNheight, &height, NULL);
  XtVaSetValues( pane1,
                 XmNsashHeight, height,
                 XmNsashWidth, 10,
                 XmNsashIndent, 0, NULL );
  XtVaGetValues(pane2, XmNheight, &height, NULL);
  XtVaSetValues( pane2,
                 XmNsashHeight, height,
                 XmNsashWidth, 10,
                 XmNsashIndent, 0, NULL );


  // val's special paned window sash resizer
  XtAddEventHandler ( pane1, StructureNotifyMask, False,
                      (XtEventHandler)ev_sash_handler, (XtPointer)NULL );  // 103094 08-25-2005
  XtAddEventHandler ( pane2, StructureNotifyMask, False,
                      (XtEventHandler)ev_sash_handler, (XtPointer)NULL );  // 103094 08-25-2005

  if ( paneHc == None ) // create new cursor for sashes
      paneHc = XCreateFontCursor (XtDisplay(pane1), XC_sb_h_double_arrow );
  Widget *children = NULL;  // this section of code changes CREATED sash cursors. It will not
  int ww = 0, num_children; // get the uncreated ones... maybe have to do something on child manages.
  XtVaGetValues ( pane1, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
  for( ww=0; ww<num_children; ww++) {
      if (( children[ww] )
          && ( XmIsSash ( children[ww] )) // 103094 08-25-2005
        && ( XtWindow (children[ww]) )) {
          XDefineCursor ( XtDisplay(pane1), XtWindow (children[ww]), paneHc );
      }
  }
  XtVaGetValues ( pane2, XmNchildren, &children, XmNnumChildren, &num_children, NULL );
  for( ww=0; ww<num_children; ww++) {
      if (( children[ww] )
          && ( XmIsSash ( children[ww] )) // 103094 08-25-2005
        && ( XtWindow (children[ww]) )) {
          XDefineCursor ( XtDisplay(pane2), XtWindow (children[ww]), paneHc );
      }
  }

  SharedUndoList.RegisterUndoMenuItem(editUndoButton);
  SharedUndoList.RegisterRedoMenuItem(reDoButton);

  SharedUndoList.MonitorActivate(repairMenu, "Repair Solution");
  SharedUndoList.MonitorActivate(repairRef, "Repair Reference");

}

void enVisionInitialization ( const char *local_program_name, Widget shell )
{
    Pixel bg = 0, fg=1;
    SharedMemory::lock shmLock;
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter enVisionInitialization");

    // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
    // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM

    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);

    EV_SetIconTitle(shell, local_program_name, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon MemoryTool icon
    EV_SetToolXpmIcon( shell, "MemoryTool.xpm");

    EV_SetToolTitle( WindowID, DisplayP,
                    local_program_name, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(), EV_CURTP->GetDisplayableSite());
    SetUpToolbars();

    XtUnmanageChild(main_window);
    idashboard = new evm_dashboard ( main_window, "ltx.bm" ); // 86643
    XtManageChild(main_window);
    XtVaSetValues(main_window,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    initalize_gcm ( DisplayP, WindowID, local_program_name );
    evm_create_xdefault_dialog ( shell, gcm, local_program_name , xdef_changed_cb );
    evm_initialize_xdefault_list ();

    object_holder = new evm_noname ( shell ); // 4-8-93
    object_holder->set_tool_exit_function( exit_tool_really_func );
    object_holder->set_tool_load_function ( holder_loads_memory );
    object_holder->set_tool_delo_function ( delete_anon_object );


    do_stack_init(); // make containers
    do_sheet_init(); // make spreadsheets

    // LTXun24434 11-08-02 MEM
    if(tr_sp->hwp_to_hw) {
        set_message_text("Connected to tester hardware.");
    }
    else {
        set_message_text("Connected to simulator.");
    }
    // LTXun24434 11-08-02 MEM

    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
       (XtEventHandler)client_message_handler, NULL );   // event handling function

    commholder = EV_CURTP->GetCommContainer();
    if (commholder)
      {
	 xexpr_comm = commholder->alloc_comm (parent_comm, WindowID, EVC_expr);
	 if (xexpr_comm)
	   xexpr_comm->set_custom_dtype( EV_PIN_GROUP_EXPR ); // sets custom data type for custom_data !!!! VG 4-9-91
      }

    if ( parent_comm != NULL )
    {
        TR_DEBUG0( AXIS_TOOL, BIT_2, 0, "enter tr_main() EV_Comm object present, do init " );
        parent_comm->set_child_top_wid (WindowID);
        parent_comm->register_child (WindowID);
        parent_comm->notify_parent ( EV_CURSOR_CHANGE );
    }

    if ( parent_comm != NULL )
    {
        BaseSymbol *object_ptr = (BaseSymbol *)parent_comm->get_object_ptr();
	if ( object_ptr != NULL )
        {
	  object_holder->object_change_comm_own ( object_ptr );
	}
    }

    // set our active object field to the current focus
    XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);

    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Exit enVisionInitialization()");
}

void xdef_changed_cb( Widget, XtPointer, XtPointer)
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"Enter xdef_changed_cb()");
    // update visibles
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"End xdef_changed_cb()");
}


void minimum_cleanup()
{
    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter minimum_cleanup()");
    SharedMemory::lock shmLock;
    BaseSymbol *current_obj = object_holder->get_object();
    if ( current_obj )
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
}

void exit_tool_really(int sig)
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

   // fprintf(stderr, "exit_tool_really memoryTool %d and %d\n",
   //             (int)DisplayP, (int)WindowID);

    TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: Enter exit_tool_really()");
    static int exit_tool_sema= 0;
    
    if (!exit_tool_sema && DisplayP) { // 08-26-2004 91722 MEM
      exit_tool_sema = 1;
      if (swtest != NULL) // 104427 10-26-2005 MEM
      {
          delete swtest;
          swtest = NULL;
      }

      if (main_window) { // 08-26-2004 91722 MEM
          // stop listening client message event handling function
          // we cannot accept incoming messages when we are shutting down.
          XtRemoveEventHandler ( XtParent(main_window), NoEventMask, TRUE,
                                 (XtEventHandler)client_message_handler,  NULL  );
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
            SharedMemory::lock shmLock;

        //  SPR155972 8.01.2015 Lidia
        if ( parent_comm && parent_comm->get_child_wid())
	  parent_comm->unregister_child( parent_comm->get_child_wid() ); // stopping this instance of the tool

        if (object_holder) {// 08-26-2004 91722 MEM
            BaseSymbol *current_obj = object_holder->get_object();
            if ( current_obj )
                if ( current_obj->AmIRegistered() )
                    current_obj->UnRegister (); // unregister object
        }

	commholder = EV_CURTP->GetCommContainer();
	if (commholder)
	  {
		if ( parent_comm && xexpr_comm ) {
			xexpr_comm->set_parent_comm(0);
			xexpr_comm->set_parent_wid(parent_comm->get_parent_wid());
		}
	    commholder->dealloc_comm(parent_comm );
	    xexpr_comm = NULL;
	    parent_comm = NULL;
	  }

        TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: End tool_cleanup()");
        if (main_window) {
            if ( ltx_bm_pixmap != None ) XmDestroyPixmap ( XtScreen(main_window),
                                                           ltx_bm_pixmap );
            ltx_bm_pixmap = None;
        }
        // 08-26-2004 91722 MEM
        if ( pin_expr ) {delete pin_expr;pin_expr = NULL;}
        if ( bus_expr ) {delete bus_expr;bus_expr= NULL;}
        if (object_holder) {delete object_holder;object_holder= NULL;}
        if (flem_frame ) {delete flem_frame;flem_frame= NULL;}
        if (buss_frame ) {delete buss_frame;buss_frame= NULL;}
        if ( busspin_frame) {delete busspin_frame;busspin_frame= NULL;}
        if (dataaddr_frame ) {delete dataaddr_frame;dataaddr_frame= NULL;}
        if (addrtxr_frame ) {delete addrtxr_frame;addrtxr_frame= NULL;}
        if (addrtxc_frame ) {delete addrtxc_frame;addrtxc_frame= NULL;}
        if (sector_frame ) {delete sector_frame;sector_frame= NULL;}
        if (redun_frame ) {delete redun_frame;redun_frame= NULL;}
        if (lookup_frame ) {delete lookup_frame;lookup_frame= NULL;}
        if (gcm) {delete gcm;gcm= NULL;}
        SharedUndoList.UnRegisterAll();
        if (fhelp){delete fhelp;fhelp = NULL;} // 100195 5-21-2005 MEM

 	if (idashboard) delete idashboard; idashboard = NULL; // 86643
        DestroyToolbars();
      }
      if (tmp_display) XCloseDisplay(tmp_display);  // close the tmp display.
      // 08-26-2004 91722 MEM
      tmp_display = NULL;
      if (DisplayP) XCloseDisplay(DisplayP);
      DisplayP = NULL;
      tr_cleanup();
    }
    exit(0);
}

void initalize_gcm ( Display *dpy, Window wid, const char *FOR_DEBUG( program_string ) )  // generic gcm initialization
{
   TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_tool: Enter initalize_gcm(%s)", program_string );

   if ( wid == 0 ) return;
   if ( gcm != NULL ) return;
   // WindowID = wid; // 08-26-2004 91722 MEM
   // DisplayP = dpy;

   if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
   if ( gcm )
   {
       gcm->set_display(dpy);
       gcm->set_screen ( DefaultScreen( gcm->get_display() ));
       gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
       gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));
       if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
       else gcm->mono_init();

       gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );
       gcm->init_font ( GCM_FONT_1, gcm->get_display(), "-adobe-courier-medium-r-normal-*-14-*-*-*-*-*-*-*",
                         "cellFont", program_name );

       gcm->init_color( RO_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "#B6AEA6", "readOnlyColor", program_name, GCM_WHITE );
       gcm->init_color( CELL_BORDER_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "gray60", "cellBorder", program_name, GCM_BLACK );
       gcm->init_color( CELL_TEXT_COLOR, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellText", program_name, GCM_BLACK );
       gcm->init_color( HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
			"#DBECFC", "headingBackground", program_name, GCM_BLACK );
       gcm->init_gc ( -1, wid, GCM_FONT_0, 0 );   // init all GCs
       gcm->scan_Xdefaults ( program_name );
       gcm->change_font_in_gc ( GCM_FONT_0, GCM_0 );
       gcm->change_font_in_gc ( GCM_FONT_0, GCM_1 );
       gcm->change_font_in_gc ( GCM_FONT_0, GCM_2 );
       gcm->change_font_in_gc ( GCM_FONT_0, GCM_4 );
       gcm->change_font_in_gc ( GCM_FONT_1, GCM_3 );
       gcm->change_font_in_gc ( GCM_FONT_1, GCM_5 );
       gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
       gcm->change_font_in_gc ( GCM_FONT_1, GCM_7 );
       gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch );
       gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox );
       gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
       gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
       gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
   }

  TR_DEBUG0( AXIS_TOOL,BIT_2,0,"axis_tool: End initalize_gcm()");
}


void ChangeSiteID( ev_SiteNumber newID )
{
    EV_SetToolTitle( WindowID, DisplayP,  program_name, tr_sp->tshost,
                     tr_sp->tcid, EV_CURTP->GetProgNumber(), newID );
    siteNumber = newID; // redundent if called from siteChangeCB
    // update visibles
}

void siteChangeCB( Widget parent, XtPointer, XtPointer)
{
    siteNumber = (ev_SiteNumber)enVision_get_site(parent);
    ChangeSiteID( siteNumber );
}

void establish_memory_context ( char *new_name )
{
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( AXIS_TOOL, BIT_9, 0, "establish_memory_context(%s)", new_name );
    EV_MemoryDescriptor *memory = NULL;

    if ( memory = (EV_MemoryDescriptor*) TR_FindSymbol ( new_name, EV_MEMORY_DESCRIPTOR ) )
        object_holder->object_change_tool_own ( (BaseSymbol *)memory );
    else // name dont exist
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

        memory = new(BASE_SHMINFO)  EV_MemoryDescriptor ( new_name );
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

        object_holder->object_change_tool_own ( (BaseSymbol *)memory );
    }
    SharedUndoList.Clear(); // clear undo list
}

// callback for object finder dialog box defined in ev_motif_common.hxx
void got_memory_object( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
   SharedMemory::lock shmLock;
   char *string = NULL;
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   set_watch_cursor(XtWindow(memoryFinder),"Loading EV_MemoryDescriptor object..." );

   if (string) {
       if ( TR_SymbolExists ( string ) ) {
           establish_memory_context ( string );
           set_motif_text ( ActiveObject, string );
           XtUnmanageChild( memoryFinder );
           UpdateToolbars( );
           char * message = new char[ strlen(string) + 100 ];
           sprintf(message, "Loaded EV_MemoryDescriptor object \"%s\"", string);
           set_message_text (message);
           delete [] message;
       }
       else if (string[0]){
           char * message = new char[ strlen(string) + 100 ];
           if( message ) {
               sprintf( message, "\"%s\" does not exist. Do you want to create it? ",
                        string );
               Widget text = XmSelectionBoxGetChild ( newBox, XmDIALOG_TEXT );
               XmTextSetString( text, string );  // clear it out
               reset_tool_cursor (XtWindow(memoryFinder),"");
               // it doesn't exist, so ask if the user wants to create it?
               EV_MessageBox( main_window, EV_MB_WARNING,
                              EV_MB_YES_NO_STYLE, "Warning",
                              message, New_cb,    // send to the ok and yes buttons
                              NULL); // send to the cancel and yes button
               delete [] message;
           }
       }
       else {
           reset_tool_cursor (XtWindow(memoryFinder),"No EV_MemoryDescriptor object name was entered.");
           EV_MessageBox( main_window, EV_MB_ERROR,
                          EV_MB_OK_STYLE, "Error",
                          "No EV_MemoryDescriptor object name was entered.", NULL, // send to the ok and yes buttons
                          NULL); // send to the cancel and yes button
       }
       XtFree(string);
   }
   else {
       reset_tool_cursor (XtWindow(memoryFinder),"No EV_MemoryDescriptor object name was entered.");
       EV_MessageBox( main_window, EV_MB_ERROR,
                      EV_MB_OK_STYLE, "Error",
                      "No EV_MemoryDescriptor object name was entered.", NULL, // send to the ok and yes buttons
                      NULL); // send to the cancel and yes button
   }
}

void setup_tool_buttons ( EV_MemoryDescriptor *memory )  // 10-20-95 VG
{
  if ( memory == NULL )
    {
      set_motif_text ( ActiveObject, NULL );
    }
  else
    {
      set_motif_text ( ActiveObject, memory->GetName() );
    }

  flem_frame->set_object ( memory );
  buss_frame->set_object ( memory );
  busspin_frame->set_object ( memory );
  dataaddr_frame->set_object ( memory );
  addrtxr_frame->set_object ( memory );
  addrtxc_frame->set_object ( memory );
  sector_frame->set_object ( memory );
  redun_frame->set_object ( memory );
  lookup_frame->set_object ( memory );
  update_visible_areas();
}

void holder_loads_memory ( BaseSymbol *basesymbol_ptr )
{
    SharedMemory::lock shmLock;
    char *names = NULL;
    BaseSymbol *name_obj = NULL, *current_obj = object_holder->get_old_object();
    TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_memory ( 0x%X ) oldie = 0x%X", basesymbol_ptr, current_obj );
    if ( current_obj == basesymbol_ptr ) // same object, just freshen up a bit
    {
        setup_tool_buttons ( (EV_MemoryDescriptor *)current_obj );
        return;
    }
    if ( current_obj )
    {
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_memory ( 0x%X ) old obj = 0x%X",
                    basesymbol_ptr, current_obj );
        if ( current_obj->AmIRegistered() )
            current_obj->UnRegister (); // unregister object
    }

    if ( basesymbol_ptr == NULL )  // no context, clear everything
    {
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0, "holder_loads_memory  ( 0x%X ) current_obj = 0x%X, clearing context",
                  basesymbol_ptr, current_obj );
        current_obj = NULL;
        setup_tool_buttons ( NULL );
    }
    else // new context
    {
        EV_MemoryDescriptor *memory = ( EV_MemoryDescriptor* )basesymbol_ptr;
        TR_DEBUG2 ( AXIS_TOOL, BIT_9, 0,
                    "holder_loads_memory  ( 0x%X ) current_obj = 0x%X, loading context", basesymbol_ptr, memory );
        memory->Register();  // register object
        setup_tool_buttons ( memory );
    }
    TR_DEBUG0 ( AXIS_TOOL, BIT_9, 0, "exit holder_loads_memory ()" );
}



/*
 * FUNCTION:    SetSensitive
 * PURPOSE:     Sets or Clears the XmNsensitve resource of the provided widget.
 */
void SetSensitive(Widget w, Boolean bSet)
{
    XtVaSetValues ( w, XmNsensitive, bSet, NULL );
}

/*
 * FUNCTION:    SetBackground
 * PURPOSE:     Support function to set the background of the target widget to
 *              the background of the parent widget
 */
void SetBackground(Widget parent, Widget w)
{
    Pixel bg;
    XtVaGetValues ( parent, XmNbackground, &bg, NULL );
    XtVaSetValues ( w, XmNbackground, bg , NULL );
}


/*
 * FUNCTION:    SetToggle
 * PURPOSE:     Sets or Clears the XmNSet resource of the provided widget.
 */
void SetToggle( Widget w, boolean bSet)
{
    XtVaSetValues(w, XmNset, bSet, NULL);
}
/*
 * FUNCTION:    GetToggle
 * PURPOSE:     Gets value of the XmNSet resource of the provided widget.
 */
boolean GetToggle( Widget w)
{
    boolean bSet = FALSE;

    XtVaGetValues(w, XmNset, &bSet, NULL);
    return bSet;
}
/*
 * FUNCTION:    AddToolTip
 * PURPOSE:     Simple helper function to add a tool tip to the widget that has
 *              been provided.
 */
void AddToolTip ( Widget widget, const char* tip )
{
    if(widget == NULL || fhelp == NULL) {
        return;
    }
    fhelp->add_help(widget, tip,FH_POPUP|FH_STATUS); // 100195 05-21-2005 MEM
}

/*
 * FUNCTION:    GetSheetFromPage
 * PURPOSE:     Given the page's form widget, figure out what sheet it must
 *              be.
 */
base_table_state *GetSheetFromPage(Widget page)
{
    base_table_state* sheet = NULL;
    if (page == fbutt1) {
        // the first page has two sheets, assume the left most sheet
        sheet = buss_frame;
    }
    else if (page == fbutt2) {
        sheet = dataaddr_frame;
    }
    else if (page == fbutt3) {
        sheet = addrtxr_frame;
    }
    else if (page == fbutt4) {
        // the first page has two sheets, assume the left most sheet
        sheet = flem_frame;
    }
    else if (page == fbutt5) {
        sheet = sector_frame;
    }
    else if (page == fbutt6) {
        sheet = redun_frame;
    }
    return sheet;
}

/*
 * FUNCTION:    GetSheetInterface
 * PURPOSE:     Given the spreadsheet widget, figure out what sheet it must
 *              be.
 */
base_table_state *GetSheetInterface(Widget w)
{
    base_table_state* sheet = NULL;
    if (buss_frame && w == buss_frame->GetWidget()) {
        sheet = buss_frame;
    }
    else if (dataaddr_frame && w == dataaddr_frame->GetWidget()) {
        sheet = dataaddr_frame;
    }
    else if (addrtxr_frame && w == addrtxr_frame->GetWidget()) {
        sheet = addrtxr_frame;
    }
    else if (flem_frame && w == flem_frame->GetWidget()) {
        sheet = flem_frame;
    }
    else if (sector_frame && w == sector_frame->GetWidget()) {
        sheet = sector_frame;
    }
    else if (redun_frame && w == redun_frame->GetWidget()) {
        sheet = redun_frame;
    }
    else if (busspin_frame && w == busspin_frame->GetWidget()) {
        sheet = busspin_frame;
    }
    else if (addrtxc_frame && w == addrtxc_frame->GetWidget()) {
        sheet = addrtxc_frame;
    }
    else if (lookup_frame && w == lookup_frame->GetWidget()) {
        sheet = lookup_frame;
    }

    return sheet;
}

