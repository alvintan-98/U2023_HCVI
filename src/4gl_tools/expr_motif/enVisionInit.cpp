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
// This file initializes enVision specific UI objects after BX gets done.

#define MAX_EXPRS 129

#include <tool_globals.hxx>
#include "include/common_code.hxx"
#include <Xm/MainW.h>
#include <time.h>     /* added 3-29-93, 12-9-93, 2-25-94 VG */
#include <include/dynhlp.h>
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly

siplot_config pconfig[] =
{
  { "#000000", XtMARKER_CIRCLE,     0 },   //0
  { "#FFFF00", XtMARKER_DIAMOND,    0 },   //1
  { "#000080", XtMARKER_SQUARE,     0 },   //2
  { "#FF00FF", XtMARKER_BOWTIE,     0 },   //3
  { "#008000", XtMARKER_UTRIANGLE,  0 },   //4
  { "#FF0000", XtMARKER_HOURGLASS,  0 },   //5
  { "#008080", XtMARKER_DTRIANGLE,  0 },   //6
  { "#00FFFF", XtMARKER_FUTRIANGLE, 0 },   //7
  { "#800000", XtMARKER_LTRIANGLE,  0 },   //8
  { "#00FF00", XtMARKER_FSQUARE,    0 },   //9
  { "#800080", XtMARKER_RTRIANGLE,  0 },   //10
  { "#0000FF", XtMARKER_FCIRCLE,    0 },   //11
  { "#808000", XtMARKER_FRTRIANGLE, 0 },   //12
  { "#808080", XtMARKER_FLTRIANGLE, 0 },   //13
  { "#C0C0C0", XtMARKER_FDTRIANGLE, 0 },   //14
  { "#FFFFFF", XtMARKER_FDIAMOND,   0 }    //15
};

array_frame *text_array = NULL;
expr_frame *button_array = NULL; //5-16-97 VG
Gcm *gcm = NULL; // a graphics context manager
EV_Comm *parent_comm = NULL;
Pixmap ltx_bm_pixmap = None, tool_icon_pixmap = None;
Expr *expr_holder = NULL;           // holder expr object
int array_view_mode = MODE_VIEW_GRAPH;
Widget xdef_dialog = NULL;
double global_max, global_min;
int userDataPoints = -1; // LTXtr11724 add user selectable initial number of data points to display. 7-9-97 VG
double userMin = TR_NO_FLOAT, userMax = TR_NO_FLOAT;
char userUnits[20];
int keepUserValues = False;
int useUserAnnotation = False;
evm_dashboard *idashboard = NULL; // 86643
Widget graph = NULL; // 101268 Sciplot integration
siplot_key sci_list_ref[256]; // 101268

double xlowlimit= 0.0;   // x axis low value
double xhighlimit= 0.0;  // x axis hi value
int num_steps = 0;       // how many steps on the x axis
double step_value = 0.0; // value of a step
double scroll_to = 0.0;  // where we are scrolled to
double range_to = 0.0;   // thumb size, ie how much we can view.

ev_ExprTransport_duh *expr_stack[MAX_EXPRS]; // used for expression "views" 5-15-97 VG
ev_ExprTransport_duh *wait_transport = NULL; // used for expression "views" 5-15-97 VG
int ui_x_dimension = 0;        // user selected dimension for x axis
int ui_y_dimension = 1;        // user selected dimension for y axis

extern Widget AppShell; /* The Main Application Shell */
extern Widget expressionTool;

Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,  // 7-19-94 VG
     const char* local_program_name, XtCallbackProc update_callback );
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );
void evm_initialize_xdefault_list ();
void evm_destroy_xdefault_dialog ();
void set_message ( const char *string ); // 1-23-97 VG happy bday, Roger
void clear_pick ();
void tool_sig_handler(int);
void graph_actions(Widget, XtPointer, XEvent *);
void xrt_pick(Widget widget, XtPointer client, XtPointer call);
void expr_sig_handler (int sig, int code=0, sigcontext* scp=NULL, char* addr=NULL);
void load_current_expr_ptr (Expr *expr_ptr);
void make_uif_current( char *result_title = NULL );
void change_array_display(Widget w, XtPointer client, XtPointer call);
void update_uif_fast();  // in support.cxx 12-2-96 VG
void zap_expr_stack(); // 5-15-97 VG
void do_remake_buttons(Widget, XtPointer, XtPointer  );
void reload_expr_ptr (Expr *expr_ptr ); // for use in expr views dialog box.
void reload_transport ( ev_ExprTransport_duh *transport ); // for use in expr views dialog box.
boolean GetToggle( Widget w);

extern "C"
{
int tool_fatal_X11_errors ( Display * );
int  tool_non_fatal_X11_errors (Display *dP, XErrorEvent *x_error );
}

void set_watch_cursor()
{
    gcm->change_window_cursor( XtWindow(mainWindow ), GCM_CURSOR_0 );  // 8-6-93 VG
    XFlush( gcm->get_display() );
}

void reset_tool_cursor ()
{
    Cursor arrow_cur = Cursor();

    arrow_cur = XCreateFontCursor( XtDisplay(mainWindow ), XC_arrow );
    XUndefineCursor( XtDisplay(mainWindow ), XtWindow (mainWindow ) );
    XDefineCursor( XtDisplay(mainWindow ), XtWindow (mainWindow ), arrow_cur );
    XFlush( XtDisplay(mainWindow ) );
}

void exit_tool()
{
    extern XtAppContext app;
    TR_DEBUG0 ( EXPR_TOOL, BIT_13, 0, "exit_tool(): ENTER" );
    zap_expr_stack(); // 5-15-97 VG
    if ( tool_icon_pixmap != None )
        XFreePixmap ( XtDisplay ( expressionTool ), tool_icon_pixmap );
    if ( ltx_bm_pixmap != None )
        XmDestroyPixmap ( XtScreen(expressionTool), ltx_bm_pixmap );
    if (idashboard) delete idashboard; idashboard = NULL; // 86643
    expr_sig_handler (0);
    TR_DEBUG0 ( EXPR_TOOL, BIT_13, 0, "exit_tool(): EXIT" );
    exit(0);
}

void update_tool_for_xdefaults()
{
    text_array->update();
    text_array->draw_list();
}

void load_parent_comm ()
{
    TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): ENTER, parent_comm = 0x%X ", parent_comm );
    if ( parent_comm != NULL)      // check for EV_Comm object present
    {
        TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): parent comm present");
        Expr *expr_ptr = NULL;
        {
            SharedMemory::lock shmLock;
            expr_ptr = (Expr *)parent_comm->get_object_ptr ();
            TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): object present = %X", expr_ptr);
        }

        if ( expr_ptr != NULL )
        {
	  TR_DEBUG1 (EXPR_TOOL, BIT_9, 0,
		     "load_parent_comm (): comm's expr_ptr = 0x%X", expr_ptr);

	  load_current_expr_ptr ( expr_ptr );
	  parent_comm->notify_parent (EV_CURSOR_CHANGE);
        }
	else
	  {
	    //148492 add expr name and address spawn options
	    if ( parent_comm->get_opt_uif1() ) // an string alternate was specified in EV_Comm set_opt_uif1()/get_opt_uif1()
	      {                                // and steal some code from shmem.cpp
		SharedMemory::lock shmLock;
		if (strncmp ("shm:", parent_comm->get_opt_uif1(), sizeof ("shm:") - 1) == 0) {	/* shared memory address */
		  ExprPtr s1 (parent_comm->get_opt_uif1() );
		  expr_ptr = s1.dref ();
		  TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): expr address %s = %X", EV_NS(parent_comm->get_opt_uif1()), expr_ptr);
		}
		else  /* expression name */
		  {
		    expr_ptr = BaseSymbol::ExprLookup ( parent_comm->get_opt_uif1() );
		    TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): expr name %s = %X", EV_NS(parent_comm->get_opt_uif1()), expr_ptr);
		  }

		if (expr_ptr)
		  {
		    load_current_expr_ptr ( expr_ptr );  // and establish the context
		  }
		parent_comm->notify_parent (EV_CURSOR_CHANGE);
	      }
	  }

        // hold off these to the end 3-3-94 VG
        parent_comm->register_child (WindowID); // register child for window notify
        parent_comm->set_child_top_wid (WindowID); // 6-19-92 VG, same for motif tools
    }
    else
    {
        TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): no parent_comm detected");
    }
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "load_parent_comm (): EXIT");
}

void wait_for_it ( ev_ExprTransport_duh *wait_exprt ) // sync execute-global_refresh
{
  TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "wait_for_it( 0x%X)", wait_exprt );
  wait_transport = wait_exprt;
}

int process_waiting_exprt()
{
  if ( wait_transport != NULL ) // we were waiting in this
    {
      SharedMemory::lock shmLock;
      reload_transport ( wait_transport );
      TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "process_waiting_exprt() 0x%X, return True", wait_transport  );
      wait_transport = NULL;
      return ( True );
    }
  wait_transport = NULL;
  TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "process_waiting_exprt() 0x%X, return False", wait_transport  );
  return ( False );
}

void expr_client_message ( Widget FOR_DEBUG( wid ), XtPointer, XEvent *event )
{
    TR_DEBUG1( EXPR_TOOL, BIT_12, 0, "expr_client_message( %s )", XtName(wid) );
    if ( event->type != ClientMessage )
    {
        TR_DEBUG0( EXPR_TOOL, BIT_12, 0, "Not a client message !!!" );
    }
    else
    {
        int16 msg1 = ((window_notify_data_field *)&event->xclient.data)->param1;
        TR_DEBUG3( EXPR_TOOL, BIT_12, 0, "expr_client_message window = 0x%X (): msg1 = %d ( 0x%X )",
                   XtWindow(wid), msg1, msg1 );
        switch (msg1)
        {
          case EV_CHANGE:                 // Change object
            TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0,
                        "expr_client_message():  EV_CHANGE ClientMessage: %d", msg1);
            if ( parent_comm )
            {
                Expr *expr_ptr = NULL;
                {
                    SharedMemory::lock shmLock;
                    expr_ptr = (Expr *)parent_comm->get_object_ptr ();
		    TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0, "expr_client_message(): EV_CHANGE get_object_ptr = %X", expr_ptr );
                }
		//148492 add expr name and address spawn options
		if (expr_ptr == NULL && parent_comm->get_opt_uif1() ) // an string alternate was specified in EV_Comm set_opt_uif1()/get_opt_uif1()
		  {                                // and steal some code from shmem.cpp
                    SharedMemory::lock shmLock;
		    if (strncmp ("shm:", parent_comm->get_opt_uif1(), sizeof ("shm:") - 1) == 0) {	/* shared memory address */
		      ExprPtr s1 (parent_comm->get_opt_uif1());
		      expr_ptr = s1.dref ();
		      TR_DEBUG2 ( EXPR_TOOL, BIT_12, 0, "expr_client_message(): EV_CHANGE %s = %X", EV_NS( parent_comm->get_opt_uif1()), expr_ptr  );
		    }
		    else  /* expression name */
		      {
			expr_ptr = BaseSymbol::ExprLookup ( parent_comm->get_opt_uif1() );
			TR_DEBUG2 ( EXPR_TOOL, BIT_12, 0, "expr_client_message(): EV_CHANGE %s = %X", EV_NS( parent_comm->get_opt_uif1()), expr_ptr  );
		      }
		  }

		if ( expr_ptr != NULL )
		{
		  load_current_expr_ptr ( expr_ptr );
		  parent_comm->notify_parent (EV_CURSOR_CHANGE);
		}
            }
            break;
          case EV_CURSOR_CHANGE:
            TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0,
                        "expr_client_message():  EV_CURSOR_CHANGE ClientMessage: %d", msg1);
            break;

          case EV_QUIT:                   // Shutdown Tool
            TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0,
                        "expr_client_message ():  EV_QUIT ClientMessage: %d", msg1);
            expr_sig_handler(0);
            break;

          case EV_TP_DELETE:              // Shutdown Tool
            TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0,
                        "expr_client_message():  EV_TP_DELETE ClientMessage: %d", msg1);
            expr_sig_handler(0);
            break;

          case EV_GLOBAL_REFRESH:
            TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0,
                        "expr_client_message(): EV_GLOBAL_REFRESH ClientMessage: %d", msg1);
	    set_message ( " " );
	    reset_tool_cursor ();
	    if (  process_waiting_exprt() == False ) // did we wait, or not ?
	       update_uif_fast();   // in response to EV_GLOBAL_REFRESH 12-2-96 VG
            break;

          case EV_EXPR_ATTR_CHANGE:
            TR_DEBUG1 (EXPR_TOOL, BIT_12, 0,
                       "expr_client_message: EV_EXPR_ATTR_CHANGE ClientMessage: %d", msg1);
            make_uif_current();
            break;

          case EV_DISPLAY_SITE_CHANGE: // multisite work
            {
                TR_DEBUG1 ( EXPR_TOOL, BIT_12, 0, "expr_client_message  EV_DISPLAY_SITE_CHANGE (%d)",
                            EV_CURTP->GetDisplayableSite() );
                //   ChangeSiteID( EV_CURTP->GetDisplayableSite() );
            }
            make_uif_current ();
            break;

          default:
            TR_DEBUG2( EXPR_TOOL, BIT_12, 0, "expr_client_message: ignoring message %d ( 0x%X) ", msg1, msg1  );
            break;
        }
    }
}

void initialize_dynamic_help()
{
  (void ) dynhlp_open((NC_TEXT)"ExpressionTool", (NC_TEXT)"TestProgData");
    // Add more objects here, if desired.
    // First arg should by "ExpressionTool"
    // Second arg should be objectname
}

void free_dynamic_help()
{
    // Since the copying of the file has been removed from the build, we can
    // never find the file. THis leaves us with nothing but -1 file handles.
    // because some of the code in dynhlp.c doesn't check for file handle < 0,
    // this call crashes.... Not visible to the user, but clutters up the
    // crash logs
   // dynhlp_close(dynhlp_reopen("TestProgData"));
    // Add more objects here, if desired.
    // Same format as above
}

void init_builtin_function_names()  // 12-7-94 VG
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "init_builtin_function_names()" );
    Widget list = XmSelectionBoxGetChild ( builtinBox, XmDIALOG_LIST );
    int i=0, num = 0 ,j =0;
    char_list_xt *Items = NULL;
    const char *function_name = NULL;
    SharedMemory::lock shmLock;
    num = Expr::MaxBuiltInFunctionIndex();
    int already_added = 0;
    if ( num > 0 )
    {
        Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
        for (int count = 0; count < num; count++)
        {
            function_name = Expr::GetBuiltInFunction(count);
            if ( function_name) {
		for (j = 0 ; j <= Items->list_length(); j++)
		    if (Items->get_entry(j) != NULL)
			if (strcmp(Items->get_entry(j),function_name) == 0){
			    already_added = 1;
			    break;
			}

		if (already_added != 1)
		    Items->set_entry ( i++, function_name );
		else
		    already_added = 0;
	    }
	}
        Items->sort_list();  // make it pretty...
        XmListAddItems ( list, Items->create_string_table(), i, 0 );
        delete Items;
    }
}

void init_user_function_names()
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "init_user_function_names()" );
    Widget list = XmSelectionBoxGetChild ( userFunctionBox, XmDIALOG_LIST );
    XmListDeleteAllItems ( list );
    int num = 0;
    char_list_xt *Items = NULL;
    SharedMemory::lock shmLock;
    num = TR_GetNumOfNames (EV_MID_USER_FUNC ); // get number of SM objects
    if ( num > 0 )
    {
        Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
        TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, EV_MID_USER_FUNC );
        XmListAddItems ( list, Items->create_string_table(), num, 0 );
        delete Items;
    }
}

void init_sys_enum_names()
{
    TR_DEBUG0( EXPR_TOOL, BIT_9, 0, "init_sys_enum_names()" );
    Widget list = XmSelectionBoxGetChild ( systemEnumBox, XmDIALOG_LIST );
    XmListDeleteAllItems ( list );
    int i=0, num = 0;
    char_list_xt *Items = NULL;
    const char *enum_type_name = NULL;
    SharedMemory::lock shmLock;
    num = ev_EnumNumberOfTypes();
    if ( num > 0 )
    {
        Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
        for (int count = 0; count < num; count++)
        {
            enum_type_name = ev_EnumTypeName(count);
            if ( ( ev_EnumGetType ( ev_EnumTypeLookup (enum_type_name) ) ) == (ev_ExprEnumType) SystemDefined )
                Items->set_entry ( i++, enum_type_name );
        }
        XmListAddItems ( list, Items->create_string_table(), i, 0 );
        delete Items;
    }
}

void init_user_enum_names()
{
    TR_DEBUG0( EXPR_TOOL, BIT_9, 0, "init_user_enum_names()" );
    Widget list = XmSelectionBoxGetChild ( userEnumBox, XmDIALOG_LIST );
    XmListDeleteAllItems ( list );
    int i=0, num = 0;
    char_list_xt *Items = NULL;
    const char *enum_type_name = NULL;
    SharedMemory::lock shmLock;
    num = ev_EnumNumberOfTypes();
    if ( num > 0 )
    {
        Items = new char_list_xt ( 1, OBJECT_NAME_LENGTH );
        for (int count = 0; count < num; count++)
        {
            enum_type_name = ev_EnumTypeName(count);
            if ( ( ev_EnumGetType ( ev_EnumTypeLookup (enum_type_name) ) ) == (ev_ExprEnumType) UserDefined )
                Items->set_entry ( i++, enum_type_name );
        }
        XmListAddItems ( list, Items->create_string_table(), i, 0 );
        delete Items;
    }
}

void initalize_gcm ( Display *dpy, Window wid, const char *program_string )  // generic gcm initialization
{
    TR_DEBUG0 ( OPERATOR_TOOL, BIT_23, 0, "initalize_gcm()");
    if ( wid == 0 ) return;
    if ( gcm != NULL ) return;
    // WindowID = wid;// 08-26-2004 91722 MEM
    // DisplayP = dpy;// 08-26-2004 91722 MEM
    if ( gcm == NULL ) gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )  // set up the basics first ...
    {
        gcm->set_display (dpy);
        gcm->set_screen ( DefaultScreen( gcm->get_display()) );
        gcm->set_planes ( XDisplayPlanes ( gcm->get_display(), gcm->get_screen()) );
        gcm->set_cmap   ( DefaultColormap( gcm->get_display(), gcm->get_screen()) );
        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else gcm->mono_init();

        gcm->init_font ( GCM_FONT_1, gcm->get_display(), "variable", "mainFont", program_name );
        gcm->init_font ( GCM_FONT_0, gcm->get_display(), "variable", "xdefFont", program_name );


        gcm->init_color( 2, gcm->get_display(), gcm->get_cmap(),"#5F9EA0",
                         "bgoSelect", program_name, GCM_BLACK );
        gcm->init_color( 3, gcm->get_display(), gcm->get_cmap(), "#B6AEA6",
                         "readOnlyColor", program_name, GCM_BLACK );
        gcm->init_color( 4, gcm->get_display(), gcm->get_cmap(),"black",
                         "cellText", program_name, GCM_BLACK );
        gcm->init_color( 5, gcm->get_display(), gcm->get_cmap(),"black",
                         "cellBorder", program_name, GCM_BLACK );
	gcm->init_color( 6, gcm->get_display(), gcm->get_cmap(),
			"#DBECFC", "headingBackground", program_name, GCM_BLACK );

        // xrt consumed colors
//         gcm->init_color( 6, gcm->get_display(), gcm->get_cmap(),"#f11",
//                          "markerColor", program_name, GCM_BLACK );
//         gcm->init_color( 7, gcm->get_display(), gcm->get_cmap(),"#1f1",
//                          "lineColor", program_name, GCM_BLACK );
//         gcm->init_color( 8, gcm->get_display(), gcm->get_cmap(),"#11f",
//                          "barColor", program_name, GCM_BLACK );


        gcm->init_gc ( -1, wid, GCM_FONT_0, 0 ); // init all GCs
        gcm->scan_Xdefaults ( program_string );

        gcm->change_font_in_gc ( GCM_FONT_1, GCM_4 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_5 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_6 );
        gcm->change_font_in_gc ( GCM_FONT_1, GCM_7 );

        gcm->init_standard_cursor ( GCM_CURSOR_0, gcm->get_display(), WindowID, XC_watch ); // creates and loads a cursor  1-16-93
        gcm->init_standard_cursor ( GCM_CURSOR_1, gcm->get_display(), WindowID, XC_dotbox ); // creates and loads a cursor  1-16-93
        gcm->init_standard_cursor ( GCM_CURSOR_2, gcm->get_display(), WindowID, XC_icon );
        gcm->init_standard_cursor ( GCM_CURSOR_3, gcm->get_display(), WindowID, XC_sb_v_double_arrow );
        gcm->init_standard_cursor ( GCM_CURSOR_4, gcm->get_display(), WindowID, XC_sb_h_double_arrow );
    }
}

Position drag_start_x, drag_start_y, drag_end_x, drag_end_y, gheight;
void zoom_range( int xdatamin, int xdatamax, int ydatamin, int ydatamax ); // in support.cxx 1-24-97 VG


void initialize_spreadsheet()
{
    text_array = new array_frame ( gcm, sheetArea, scrollVBar, scrollHBar, sheetText );
    button_array = new expr_frame ( gcm, exprDrawingArea, exprVScrollBar, exprHScrollBar, exprCommandText );
}

void initialize_graph()
{
  // 101268 install, integrate Sciplot as array view mechanism. 6-17-05 VG
  int nn = 0;
  for ( nn=0; nn<256; nn++ )
    {
      sci_list_ref[nn].num = 0;
      sci_list_ref[nn].x_array = NULL;
      sci_list_ref[nn].y_array = NULL;
      sci_list_ref[nn].name = NULL;
    }

  graph = XtVaCreateManagedWidget("graph",
				     sciplotWidgetClass, deployForm,
				     XmNtopAttachment, XmATTACH_FORM,
				     XmNrightAttachment, XmATTACH_FORM,
				     XmNleftAttachment, XmATTACH_FORM,
				     XmNbottomAttachment, XmATTACH_FORM,
				     NULL);
   if ( graph ) // allocate colors
    {
      for ( nn=0; nn<16; nn++ )
	pconfig[nn].pixel = SciPlotAllocNamedColor( graph, pconfig[nn].color );
    }

   if (graph && gcm)
     XtVaSetValues ( graph, XmNbackground,  gcm->get_color(GCM_WHITE), NULL );
}

#define LINE_SIZE 1024

void merge_expression_buttons ( FILE *fp )  // i guess merge is a bad word, blast would be good...
{
    char line_buffer[LINE_SIZE ];
    int ii = 0, count = 0, readbutt = False;

    if ( fp == NULL ) return;

    if ( button_array )  // can we ?
    {
        // seek next empty locale, if neccessary...
        // the file is open... unpack lines
        // 1st line = button text
        // next line = expression, ad infinitum

        while ( fgets ( line_buffer, LINE_SIZE , fp ) )  // parse thru file
        {
            for ( ii=0; ii< LINE_SIZE; ii++ )
                if ( line_buffer[ii] == '\n' )
                    line_buffer[ii] = '\0'; // strip off <CR> at the EOL from fgets()
            if ( readbutt == False )
            {
                button_array->set_string ( count, 0, line_buffer );
                readbutt = True;
            }
            else
            {
                button_array->set_string ( count, 1, line_buffer );
                readbutt = False;
                count ++;
            }
        }
    }
}

void enVisionInitialization ( const char *program_name_local, Widget shell )
{
    TR_DEBUG0( EXPR_TOOL,BIT_2,0,"expressionTool Enter enVisionInitialization()");

    // DisplayP = XtDisplay(shell);// 08-26-2004 91722 MEM
    // WindowID = XtWindow (shell);// 08-26-2004 91722 MEM

    // turn on our x error handlers. Note that we feed in our own fatal as we want to
    // try and clean up 79760 03/17/04 MEM
    evSetupX11ErrorHandlers((void*)tool_non_fatal_X11_errors, // 86384 06/08/04 MEM
                            (void*)tool_fatal_X11_errors);

    InitFMHelpServer(EV_FM_TOOL_RPC_EXPRT);
    //  setup_bitmap( logoBitmap, "ltx.bm" );
    XtAddEventHandler ( shell, NoEventMask, TRUE,  // install client message
                        (XtEventHandler)expr_client_message,  NULL  );   // event handling function
    EV_SetIconTitle( shell, program_name_local, tr_sp->tcid, EV_CURTP->GetProgNumber());

    // set up the icon ExprTool icon
    EV_SetToolXpmIcon( shell, "ExprTool.xpm");

    EV_SetToolTitle(XtWindow(shell), XtDisplay(shell),
                    program_name_local, tr_sp->tshost,
                    tr_sp->tcid, EV_CURTP->GetProgNumber(),
		    EV_CURTP->GetDisplayableSite());

    XtUnmanageChild(mainWindow);
    idashboard = new evm_dashboard ( mainWindow, "ltx.bm" ); // 86643
    {
        SharedMemory::lock shmLock;
        idashboard->SetWatermarkFile(EV_CURTP->GetWatermarkFile());
    }
    MotifCommon::SetPrivacyLabel(privacyLabel, false);
    XtManageChild(mainWindow);
    XtVaSetValues(mainWindow,
 		  XmNmessageWindow, idashboard->GetWidget(EMV_D_CONTAINER),
		  NULL);

    initalize_gcm ( DisplayP, WindowID, program_name_local );

    dump_selection_box_items ( saveBox, XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( mergeBox, XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( printerBox, XmDIALOG_HELP_BUTTON, 0,0,0 );
    dump_selection_box_items ( siteBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( userFunctionBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( decendentBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( ancestorBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( systemEnumBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( userEnumBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( nameBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( userEnumInfoBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( sysEnumInfoBox, XmDIALOG_HELP_BUTTON, XmDIALOG_APPLY_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL );
    dump_selection_box_items ( builtinBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON ); // 12-7-94 VG
    dump_selection_box_items ( globalBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, XmDIALOG_APPLY_BUTTON ); // 12-7-94 VG
    dump_selection_box_items ( globalBox, XmDIALOG_OK_BUTTON, 0, 0,0 ); // 12-7-94 VG
    dump_selection_box_items ( titleBox, XmDIALOG_HELP_BUTTON, 0, 0,0 ); // 12-7-94 VG
    dump_selection_box_items ( exprViewsBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 ); // 12-7-94 VG
    dump_selection_box_items ( limitBox, XmDIALOG_HELP_BUTTON, XmDIALOG_TEXT, XmDIALOG_SELECTION_LABEL, 0 );
    init_user_function_names();
    init_sys_enum_names();
    init_user_enum_names();
    init_builtin_function_names();  // 12-7-94 VG

    xdef_dialog = evm_create_xdefault_dialog ( shell, gcm, program_name_local,
                                               (XtCallbackProc)update_tool_for_xdefaults );
    evm_initialize_xdefault_list ();

    initialize_spreadsheet();
    initialize_graph();
    initialize_dynamic_help();


    // see if the user has set an xdefault for line/sheet array display
    if ( !GetToggle( linesButton ) ) array_view_mode = MODE_VIEW_SHEET;


    //  EVM_set_option ( arrayDisplayMenu, array_view_mode  );
    // XtSetSensitive( sheetText, False ); // dont let this genie out of the bottle yet. 5-19-97 VG

    unsigned char current_direction = '\0';
    XtVaGetValues ( hideButton, XmNarrowDirection, &current_direction, NULL ); // get info out of widget
    if ( current_direction == XmARROW_DOWN )
      XtUnmanageChild (valueAttributeForm);
    else if ( current_direction == XmARROW_UP )
      XtManageChild (valueAttributeForm);

    // open file which contains the expression button definitions, overlay them
    const char *ebfile = tr_find_file ( getenv("PATH"), "exprbuttons.txt" );
    if ( ebfile == NULL ) // couldnt fint it, put in some defaults
    {
        TR_DEBUG0 (EXPR_TOOL, BIT_10, 0, "Couldnt locate exprbuttons.txt" );
        if ( button_array )
        {
            button_array->set_string ( 0,0, "DFT" );
            button_array->set_string ( 0,1, "DFT(evCurrentExpr1)" );
            button_array->set_string ( 1,0, "DFTV" );
            button_array->set_string ( 1,1, "DFTV(evCurrentExpr1)" );
            do_remake_buttons( NULL, NULL, NULL );
        }
    }
    else // unpack file
    {
        FILE *fp = fopen ( ebfile, "r" ); // open for reads
        if ( fp )
        {
            merge_expression_buttons ( fp );
            fclose (fp);
            do_remake_buttons(NULL, NULL, NULL );
        }
    }

   char *option = XGetDefault( DisplayP, program_name_local, "dataPoints" );
   if ( option ) // LTXtr11724 add user selectable initial number of data points to display. 7-9-97 VG
   {
     int number =  atoi ( option );
     userDataPoints = number;
   }
   TR_DEBUG1 (EXPR_TOOL, BIT_10, 0, "expressionTool*dataPoints:%d ", userDataPoints );


    if ( parent_comm != NULL )   // check for EV_Comm object present
    {
        TR_DEBUG1 (EXPR_TOOL, BIT_10, 0,"tr_main() parent_comm = 0x%X ",  parent_comm );
        load_parent_comm ();
    }
    if ( EV_CURTP != NULL )
    {
        SharedMemory::lock shmLock;
        EV_CURTP->GlobalRegister ( WindowID );
        TR_DEBUG1 (EXPR_TOOL, BIT_10, 0,"tr_main() EV_CURTP->GlobalRegister ( 0x%X ) ", WindowID );

        char numbers[21];  // 10-14-94 VG
        sprintf ( numbers, "%d/%d", EV_CURTP->GetDisplayableSite(),
		  EV_CURTP->GetLoadedSites().GetMaxSite() );
        set_motif_text ( siteNumberText, numbers );
        if ( parent_comm != NULL ) parent_comm->notify_parent(EV_CURSOR_CHANGE);  // 12-7-94 VG
    }
    TR_DEBUG0( EXPR_TOOL,BIT_2,0,"ExprTool: End enVisionInitialization()");
}


void enVisionShutdown()
{
    free_dynamic_help();
}

