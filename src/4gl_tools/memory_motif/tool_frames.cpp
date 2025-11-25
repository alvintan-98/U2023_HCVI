//////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#define AL_OFFSET 1
#define DO_GROUP 20
#define DO_PIN 30
#define AT_ROWOFF 3
#define EXTRA_ROWS 20

#ifndef _undo_hxx_
#endif

#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif
#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#include <toolbars.hxx>
#include <ctype.h>
#include <evm_messagebox.hxx>  //86643 error handling dialog

static int GlobalRowSelect = -1;    // for all frames to use as a
static int GlobalColSelect = -1;    // single selection
static int GlobalPersonSelect = -1; // which frame is the selection in ?
static char GlobalPasteBuffer[4096];
static int pin_finder_mode = DO_GROUP; // 5-1-96 VG

//void manage_bit_finder( Widget parent); // in callbacks.cxx
void create_dadatbit_box();
void create_addrtx_box();
void UpdateUI_cb( Widget, XtPointer, XtPointer clientEvent);
extern void edit_cut( Widget, XtPointer, XtPointer );
extern void edit_copy( Widget, XtPointer, XtPointer );
extern void edit_paste( Widget, XtPointer, XtPointer );
extern void doScramble( Widget, XtPointer, XtPointer );
extern void scramble_map (Widget, XtPointer object, XtPointer );
extern void xcall_fwdtrack( Widget, XtPointer cdata, XtPointer );
extern void xcall_backtrack( Widget, XtPointer cdata, XtPointer );

extern flem_table *flem_frame;
extern buss_table  *buss_frame;
extern busspin_table  *busspin_frame;
extern dataaddr_table  *dataaddr_frame;
extern addrtxr_table  *addrtxr_frame;
extern addrtxc_table  *addrtxc_frame;

extern Expr *pin_expr, *bus_expr;
extern EV_Comm *xexpr_comm;
extern evm_tab_manager * tman; // tab manager
static Widget pin_finder = NULL, bus_finder = NULL, topobox = NULL;
Widget seq_finder = NULL, state_finder = NULL; // 3-7-96 VG
Widget load_topo = NULL, save_topo = NULL; // 10-28-98 VG
Widget dadatabit_finder = NULL;
Widget addrtx_finder = NULL;

base_table_state *addrtx_frame = NULL; // establish return context

extern void set_watch_cursor(Window window_id, const char * str);
extern void SetSensitive(Widget w, Boolean bSet);

void expr_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL && xexpr_comm != NULL ) {
       SharedMemory::lock shmLock;  // get semaphore
        if (  xexpr_comm->examine_object( expr_to_vary ) )
            set_watch_cursor(XtWindow(main_window), "Busy...");
   }
}

void set_addrtx_context ( base_table_state *frame_context ) // establish return context
{
  addrtx_frame = frame_context; // establish return context
}


void found_bus (Widget, XtPointer, XtPointer call)
{
  int row = -1, col = -1;
  char *pingroup = NULL;
  XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
  int tr=0, tc=0;

  if ( busspin_frame )
    {
      int nn = busspin_frame->HasSelection();
      if ( nn == SH_CELL_SELECTION )
	{
	  busspin_frame->SelectedCells( row, col, tr, tc);
          tr++;
	}
      else if ( nn == SH_NO_SELECTION )
	{
	  busspin_frame->EntryCell ( row, col );
          tr = row+1;
	}
    }
   else return;
  switch ( acs->reason )
    {
    case XmCR_OK:
    case XmCR_APPLY:
      if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
	  SharedMemory::lock shmLock;
	  TR_DEBUG3( AXIS_TOOL,BIT_17,0,"found_bus( %d, %d, %s )", row, col, pingroup );
	  EV_MemoryDescriptor *memory = NULL;
          if (busspin_frame) {
              memory =  busspin_frame->get_object();
          }
	  if ( memory ) {
	      int obj_row = -1; // frame->get_behavior();
              obj_row = busspin_frame->get_obj_row();
	      if ( ( obj_row < 0 ) || ( obj_row > memory->NumBusDescriptors() ) )
                {
		  delete bus_expr;
		  bus_expr = NULL;
		  return;
                }
	      const EVMD_BusDescriptor *qbus = memory->BusDescriptor (obj_row);
	      if ( qbus == NULL ) // do we have a row ?
                {                   // make one...
		  EVMD_BusDescriptor *xbus = new(BASE_SHMINFO) EVMD_BusDescriptor(memory);
		  memory->InsertBusDescriptor( obj_row, xbus );
                }
	      EVMD_BusDescriptor *gbus = memory->BusDescriptor (obj_row);
	      if ( gbus )  {
                  bus_expr->Change ( pingroup );

                  EV_Pgid xpid = bus_expr->GetPgid(); // get the pgid to extract the single pins
                  int pinz = xpid.NumPins();          // how many are in there...
                  EVO_Pin *pin_info = NULL;
                  EV_Pgid pgid;
                  const char *undo_text ="Add Pin"; //pingroup; // start with the whole name for the undo menu
                  if (pinz <= 0) {
                      set_message_text( "No pins were selected.");

                      EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                     "No pins were selected.", NULL, // send to the ok and yes buttons
                                     NULL); // send to the cancel and yes button
                      XBell ( XtDisplay(main_window), 0 );
                  }
                  else if (pinz > 1 && pin_finder_mode != DO_GROUP) {
                      EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                     "Use Find Bus to add pin groups or multiple pins.",
                                     NULL,  // send to the ok and yes buttons
                                     NULL); // send to the cancel and yes button
                      XBell ( XtDisplay(main_window), 0 );
                      set_message_text( "Use Find Bus to add pin groups or multiple pins.");
                  }
                  else if ( pin_finder_mode == DO_GROUP && pinz > 1)
		    {
                      int group_id = SharedUndoList.GetUndoGroupID();

                      // we decompose the pingroup into it's individuals.
                      // we copy each individual in each of the selected cells
                      // stopping when no more cells are sellected or there
                      // are no more pins to be copied.
                      for ( int count = 0, rr = row;
                            count < pinz && rr < tr;
                            count++, rr++) { // do the loop
                          pgid = xpid.GetPgid(count);              // get the pins pgid
                          if ( pgid.Valid() )
			    {
                              if ( row+count < gbus->BusSize() )    // a man's got to know his limitations.
				{
				// gbus->SetPinList(row+count, pgid ); // stick it in.
				// use SetCellText() instead of StoreCellText to get automatic undo
				  busspin_frame->SetCellText( row+count, col, pgid.GetName(),
                                                              group_id, undo_text);
				}
			    }
                      }
		    }
                  else if ( pin_finder_mode == DO_PIN || pinz == 1) {
		    // we already know that this only has a single pin. It may be
		    // duplicated in each of the selected cells.
		    int group_id = 0; //dont need to group this op. SharedUndoList.GetUndoGroupID();
		    pgid = xpid.GetPgid(0);              // get the pin's pgid
		    if ( pgid.Valid() )
		      {
			for ( int rr = row; rr < tr;  rr++ )
			  { // do the loop
			    busspin_frame->SetCellText( rr, col, pgid.GetName(),
							group_id, pgid.GetName());
			  }
		      }
                  }
              }
              busspin_frame->RedrawAll(); //update the display
          }

	  if( pingroup ) XtFree ( pingroup );
	  if ( acs->reason == XmCR_OK )
            {
	      delete bus_expr;
	      bus_expr = NULL;
            }
        }
      break;
    case XmCR_CANCEL:
    default:
      {
	SharedMemory::lock shmLock;
	delete bus_expr;
	bus_expr = NULL;
      }
    break;
    }
}

void manage_pin_finder( char *pins )
{
  SharedMemory::lock shmLock;
  if ( bus_expr != NULL ) delete bus_expr;
  bus_expr = new(BASE_SHMINFO) Expr();
  bus_expr->Change ( pins );
  pin_finder_mode = DO_PIN;

  pin_finder = enVision_object_list(  pin_finder, main_window,
                                      EV_PIN, (XtCallbackProc)found_bus,
                                      "Pin:", // list
                                      "Pin_enVisionObjectDialog" ); // 88916

  // just cause the first item to be selected.
  Widget list = XmSelectionBoxGetChild ( pin_finder,
                                         XmDIALOG_LIST );
  XmString selected = NULL;
  if (pins) {
      selected = XmStringCreate(pins, XmSTRING_DEFAULT_CHARSET);
  }
  if (selected) {
      XmListSelectItem(list, selected, False);
      XmStringFree(selected);

      Widget text = XmSelectionBoxGetChild ( pin_finder, XmDIALOG_TEXT );
      XmTextSetString( text, pins );  // clear it out
  }
  else XmListSelectPos(list, 1, True);

  UnisonRaiseDialog (XtDisplay (main_window), XtWindow (XtParent (pin_finder))); //140398 replace XMapRaised
}


void manage_bus_finder( const char *pins )
{
    SharedMemory::lock shmLock;
    if ( bus_expr != NULL ) delete bus_expr;
    bus_expr = new(BASE_SHMINFO) Expr();
    bus_expr->Change ( pins );
    pin_finder_mode = DO_GROUP;
    bus_finder = enVision_pin_finder( main_window, bus_finder, bus_expr, (XtCallbackProc) found_bus );
}


//  #####     ##     ####   ######
//  #    #   #  #   #       #
//  #####   #    #   ####   #####
//  #    #  ######       #  #
//  #    #  #    #  #    #  #
//  #####   #    #   ####   ######

base_table_state::base_table_state(  Widget sheet, Gcm *xgcm ) :
  local_gcm(xgcm),
  local_menu(NULL),
  object_rows(0),
  object_cols(0),
  expr_display(0),
  site_display(1),
  m_cmdTextWidget(NULL),
  local_object (NULL)
{
    // add a handler to keep the width of the spreadsheet in sync. with the
    // width of the controlling window
    XtAddEventHandler ( sheet, StructureNotifyMask, False,
                        (XtEventHandler)editor_structure_handler,
                        (XtPointer)this );

    XtVaSetValues( sheet, spreadsheetNgridColor,
                   local_gcm->get_color(CELL_BORDER_COLOR),
                   spreadsheetNforegroundColor,
                   local_gcm->get_color(CELL_TEXT_COLOR),
//                    spreadsheetNplainFont,
//                    local_gcm->get_font ( GCM_FONT_1),
                   NULL);
}

base_table_state::~base_table_state()
{
  delete local_menu;
  local_object = NULL;
}
/*
 * FUNCTION:    ShowFormulaBar
 * PURPOSE:     Causes the formula bar to be shown
 */
void base_table_state::ShowFormulaBar()
{
    Widget sheet = GetWidget();

    if (sheet) {
        if (m_cmdTextWidget) {
            XtVaSetValues(m_cmdTextWidget, XmNheight, 34, NULL);
        }
        XtVaSetValues( sheet, spreadsheetNtextEntryWidget, m_cmdTextWidget,  NULL );
    }
}

/*
 * FUNCTION:    HideFormulaBar
 * PURPOSE:     Causes the formula bar to be hidden
 */
void base_table_state::HideFormulaBar()
{
    Widget sheet = GetWidget();

    if (sheet) {
        if (m_cmdTextWidget) {
            XtVaSetValues(m_cmdTextWidget, XmNheight, 1, NULL);
        }
        XtVaSetValues( sheet, spreadsheetNtextEntryWidget, NULL,  NULL );
    }
}

/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search
 *              direction. This function interacts with NextSeekPosition to
 *              properly skip multiple finds in a single cell.
 */
void base_table_state::AdvanceSeekCell(int dir)
{
    if (seek_right != INT_MAX) {
        if (!dir) {
            seek_pos = SEARCH_CELL_END;
        }
        else {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void base_table_state::ResetSeekPosition ()
{
    EntryCell(seek_row, seek_col);
    seek_pos=0;    // seed current locus
    seek_top=0;    // limit range top
    seek_bottom = INT_MAX; // limit range bottom
    seek_left=0;   // limit range left side
    seek_right= INT_MAX;   // limit range right side
}
void base_table_state::set_object ( EV_MemoryDescriptor *memex ) { local_object = memex; }
EV_MemoryDescriptor* base_table_state::get_object() { return local_object; }

evm_multimenu *base_table_state::get_menu()  // return menu object
{
  return local_menu;
}

void base_table_state::set_display_mode ( int value ) // display mode for expressions
{
  expr_display = value;
}
void base_table_state::set_site ( int value )
{
  site_display = value;
}

void base_table_state::resync_size()
{
}
/*
 * FUNCTION:    editor_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void base_table_state::editor_structure_handler ( Widget, XtPointer data, XEvent *event)
{
    base_table_state *editor = NULL;

    switch ( event->type ) {
    case ConfigureNotify :
        editor = (base_table_state*)data;
        if (editor) {
            editor->UpdateColumnWidths(-1, -1, True, False);
            editor->resync_size();
        }
        break;
    default:
        break;
    }
}

/*
 * FUNCTION:    Unhide
 * PURPOSE:     Reset the column widths to default sizes. This overrides the
 *              user's settings.
 */
void base_table_state::Unhide(int begin, int end, Boolean suppressRedraw)
{
    UpdateColumnWidths(begin, end, suppressRedraw, True);
}


// #####   #    #   ####    ####            #####    ##    #####   #       ######
// #    #  #    #  #       #                  #     #  #   #    #  #       #
// #####   #    #   ####    ####              #    #    #  #####   #       #####
// #    #  #    #       #       #             #    ######  #    #  #       #
// #    #  #    #  #    #  #    #             #    #    #  #    #  #       #
// #####    ####    ####    ####  #######     #    #    #  #####   ######  ######
// buss_table

const char *busscol[] = { "Field", "Bus Size", "Bus Type" };
const int busswidth[] = { 80, 80, 130 };
const char* Bus_Strings[] = {"X","Y","Z", "D", "E", "F", "G", "Q"};
buss_table::buss_table( Widget table, Widget sb1, Widget sb2, Widget text, Gcm *xgcm )
  : base_table_state (table, xgcm), busspins (NULL)
{
  SetDimensions( 10, 3 ); // start by declaring the number of rows and cols.
  SetColHeading(SH_HEADING_STRING_LIST); // we will use generated strings for the header
  SetColHeadings( busscol ); // these are the strings for the col headers
  DisableResizeDragging( True, False ); // no row resize function
  SetColMinWidths( busswidth, True, 0, NCols(), True, True ); // we want to size the cols ourselves.

  SetRowHeading( SH_HEADING_STRING_LIST ); // give us a blank

  // note: assign the above before telling the sheet about the interface class.

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 2 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "busRowOps", (XtCallbackProc)menu_busField );

  local_menu->add_menu_entry( 0, XmTITLE  );        //  Row Operations
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // insert row
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // delete row

  m_cmdTextWidget = text; // save for hiding/showing formulabar
  resync_size();
  EnableCutPaste(False); // Turn of ccp for this sheet....
}

buss_table::~buss_table() { local_object = NULL; busspins = NULL; }

void buss_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  resync_size();
  RedrawAll();
}

void buss_table::UpdateColumnWidths( int begin, int end,
                                     Boolean suppressRedraw,
                                     Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[3];
    int colWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );
    // 15 was changed to 22 when XmNotebook widget as integrated.
    width -= SCROLL_BAR_WIDTH + 22; //15; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .33); // "Field",
    minWidths[1] = (int)(width * .33); // "Bus Size",
    minWidths[2] = (int)(width * .34); // "Bus Type",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[2] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 3);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

void buss_table::set_select_row ( int row )  // to send busspin table a message to redraw
{
  // 87212 05-27-2004 MEM
  // added check for row to prevent crashing
  if ( busspins && row >= 0)
    {
      busspins->set_obj_row ( row );
      busspins->RedrawAll();
    }
}

Boolean buss_table::StoreCellText( int row, int col, const char *string, Boolean,
                                   SHUndoEvent * )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }
  if ( local_object && row >= ROW_0 )
    {
      SharedMemory::lock shmLock;
      const EVMD_BusDescriptor *busx = local_object->BusDescriptor ( row );
      if (string) {
          if ( busx == NULL ) // we didnt find a created position
            {
    	  EVMD_BusDescriptor *fool = new (BASE_SHMINFO) EVMD_BusDescriptor ( local_object );
    	  local_object->SetBusDescriptor ( row,  fool ); // fill the object, feel...
            }

          EVMD_BusDescriptor *busy = local_object->BusDescriptor ( row );
          if ( busy )
            {
              char * there = FetchCellText(row, col, False, False);
              if (there) {
                  if (strcmp(there, string) == 0) {
                      delete [] there;
                      return True; // no change, leave it alone!
                  }
                  delete [] there;
                  there = NULL;
              }
              if ( col == COL_0 ) // Field
                {
    	      if (( string[0] != EVMD_ADDRESS_FIELD_ATTR) &&
    		  ( string[0] != EVMD_SADDRESS_FIELD_ATTR) &&
    		  ( string[0] != EVMD_BANK_FIELD_ATTR) &&
    		  ( string[0] != EVMD_DATA_FIELD_ATTR) &&
    		  ( string[0] != EVMD_EDATA_FIELD_ATTR) &&
    		  ( string[0] != EVMD_FDATA_FIELD_ATTR) &&
    		  ( string[0] != EVMD_GDATA_FIELD_ATTR) &&
    		  ( string[0] != EVMD_OUTPUT_FIELD_ATTR ) &&
    		  ( string[0] != EVMD_OUTPUT_FIELD_ATTR))
                    {
		      AlertStatus ( "Valid characters are X, Y, Z, D, E, F, G, or Q" );
		      return True;
                    }
    	      if ( busy->FieldAttribute( string[0] ) == False )
                    {
                      AlertStatus( "That character is already being used." );
		      return True;
                    }
    	      if ( string[0] == EVMD_ADDRESS_FIELD_ATTR )
    		busy->BusType(EVMD_Address);
    	      else if ( string[0] == EVMD_SADDRESS_FIELD_ATTR )
    		busy->BusType(EVMD_SecondaryAddress);
    	      else if (( string[0] == EVMD_DATA_FIELD_ATTR ) ||
    		       ( string[0] == EVMD_EDATA_FIELD_ATTR ) ||
    		       ( string[0] == EVMD_FDATA_FIELD_ATTR ) ||
    		       ( string[0] == EVMD_GDATA_FIELD_ATTR ))
    		busy->BusType(EVMD_Data);
    	      else if ( string[0] == EVMD_OUTPUT_FIELD_ATTR )
    		busy->BusType(EVMD_Output);
    	      else if ( string[0] == EVMD_BANK_FIELD_ATTR )
    		busy->BusType(EVMD_Bank);
    	      set_select_row (row);
    	      RedrawAll(); // redraw pin list when number changes
                }
    	  else if ( col == COL_1 ) // Bus Size
                {
    	      unsigned32 value = (unsigned32)atoi ( string );

    	      if (busy->BusType() != EVMD_Output) {
    		  int MaxBit = (busy->BusType() == EVMD_Bank) ? EVMD_MAX_BANK_BIT : EVMD_MAX_ADDRESS_BIT;
    		  if (value > MaxBit) {
                       char buff[512];
                       sprintf (buff, "Bus %c is limited to a maximum bus size of %d bits.",
                                busy->FieldAttribute(), MaxBit);
                       EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                      buff, NULL,    // send to the ok and yes buttons
                                      NULL);         // send to the cancel and yes button
                       XBell ( XtDisplay(main_window), 0 );
    		      value = MaxBit;
    		    }
              }
    	      else {
    		  if (value > EVMD_MAX_OUTPUT_BIT) {
                       char buff[512];
                       sprintf (buff, "Bus %c is limited to a maximum bus size of %d bits.",
                                busy->FieldAttribute(), EVMD_MAX_OUTPUT_BIT);
                       EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                      buff, NULL,    // send to the ok and yes buttons
                                      NULL);           // send to the cancel and yes button
                       XBell ( XtDisplay(main_window), 0 );
    		       value = EVMD_MAX_OUTPUT_BIT;
    		    }
              }

    	      busy->BusSize( value );
    	      set_select_row (row);
    	      RedrawAll(); // redraw pin list when number changes
          }
    	  else if ( col == COL_2 )  //  Bus Type - no interaction required
                {
                }
          }
        }
    }

  return True;
}

char *buss_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( local_object && row >= ROW_0 )
    {
      SharedMemory::lock shmLock;
      static char buffx [20];

      const EVMD_BusDescriptor *busx = local_object-> BusDescriptor( row );
      TR_DEBUG4( AXIS_TOOL, BIT_17, 0, "memd_frame::get_bus (%d, %d), loco = %X, bus =%X",
		 row, col, local_object, busx );
      if ( busx )
        {
          if ( col == COL_0 ) // COLUMN_TYPE_BUSFIELD
            {
              sprintf ( buffx, "%c", toupper (busx->FieldAttribute()) );
              if (( buffx[0] != EVMD_ADDRESS_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_SADDRESS_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_BANK_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_DATA_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_EDATA_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_FDATA_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_GDATA_FIELD_ATTR) &&
                  ( buffx[0] != EVMD_OUTPUT_FIELD_ATTR))
                return ( SHStrDup("") ); // Fix bus field to be one of X/Y/Z/D/E/F/G
              if ( buffx[0] == ' ' )
                return ( SHStrDup("") ); // its annoying to backspace over a space! 3-7-96 VG
              return ( SHStrDup(buffx ));
            }
          else if ( col == COL_2 ) // COLUMN_TYPE_BUSTYPE
            {
              return (SHStrDup( busx->BusTypeString()) );
            }
          else if ( col == COL_1 ) // COLUMN_TYPE_BUSSIZE
            {
              sprintf ( buffx, "%d", busx->BusSize() );
              return ( SHStrDup(buffx ));
            }
        }
    }
  return ( SHStrDup(NULL));
}

void buss_table::EntryCellChange(int row, int   )
{
  set_select_row ( row );
}

void buss_table::resync_size()
{
  int obj_rows = 8, obj_cols = 1;

  if (local_object) {
      obj_rows = local_object->NumBusDescriptors() + 5;
  }
  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void buss_table::PostBGMenu(int row, int column, XEvent *event)
{
  evm_multimenu *menu = get_menu();  // return menu object

  int nn = HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      column = -1;  // give us the row operation menu
    }
  if ( menu )
    {
      switch ( column )
	{
	case -1:
        {
            // set up the delete
            // 87212 05-27-2004 MEM

            // figure out if any existing bus descriptor is selected
            EV_MemoryDescriptor *memory = NULL;
            int tr=0, tc=0, fr =row , fc = column;
            int is_bus_desc = 0;
            if ( SelectedCells( fr, fc, tr, tc))
             {
                tr++;
                memory = get_object();
            }
            else if (EntryCell( fr, fc ))
            {
                tr = row+1;
                memory = get_object();
            }

            if (memory) {
                SharedMemory::lock shmLock;

                for (int rr = fr; rr < tr; rr++) {

                    // using row instead of rr because Remove squeezes
                    EVMD_BusDescriptor * tmp = memory->BusDescriptor(rr);
                    if (tmp != NULL) {
                        is_bus_desc++;
                        break;
                    }
                }
            }
            if (is_bus_desc) {
                menu->enable_menu_entry ( 0, 3 );
            }
            else {
                menu->disable_menu_entry ( 0, 3 );
            }
            menu->popup_menu ( 0, (XButtonPressedEvent*) event );
        }
        break;
        default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void buss_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  Boolean empty = True;
  SharedMemory::lock shmLock;
  if (local_object) empty = (local_object->BusDescriptor ( row ) == NULL);

  if (col == COL_0 && local_object) {
      style->changeBaseStyle(SH_STY_COMBO_BOX);
      style->changeChoiceList((const char**)Bus_Strings,
                              sizeof(Bus_Strings)/sizeof(char*),
                              False);
  }
  else if ( col > COL_1 || empty)
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }
}

void buss_table::ProcessInsertRows(int num_rows, int at_row ) // ss undoable insert
{
  if (local_object)  // have EV_MemoryDescriptor
    {
      EVMD_BusDescriptor *xbus = NULL;
      SharedMemory::lock shmLock;
      for (int rr = at_row; rr<at_row+num_rows; rr++)
	{
	  xbus = new(BASE_SHMINFO) EVMD_BusDescriptor(local_object);
	  local_object->InsertBusDescriptor( at_row, xbus );
	}
    }
}

void buss_table::ProcessDeleteRows(int num_rows, int from_row )
{
  // 87212 05-27-2004 MEM
  if (local_object)  // have EV_MemoryDescriptor
    {
      EVMD_BusDescriptor * tmp = NULL;
      SharedMemory::lock shmLock;
      if (num_rows == 1)
	{
	  tmp = local_object->BusDescriptor(from_row );
	  if (tmp != NULL)
	    local_object->RemoveBusDescriptor (from_row );
	}
      else
      for (int rr = from_row+num_rows; rr >= from_row; rr--)
	{
	  // going backwards because Remove squeezes
	  tmp = local_object->BusDescriptor(rr);
	  if (tmp != NULL)
	    local_object->RemoveBusDescriptor (rr);
 	}
    }
}

void insertBusRows( Widget, XtPointer, XtPointer )
{
  int tr=0, tc=0, row =0 , col = 0;
  int nn = buss_frame->HasSelection();
  if ( nn == SH_ROW_SELECTION ) {
    buss_frame->SelectedCells( row, col, tr, tc);
    tr++;
  }
  else {
    buss_frame->EntryCell ( row, col );
    tr = row+1;
  }

  buss_frame->InsertRows( 1, row ); // use defults for rest of args
  buss_frame->resync_size();
  buss_frame->RedrawAll();
  buss_frame->set_select_row ( row+1 ); // to send busspin table a message to redraw

  /// we'll support undo for this now, though imperfect.
  /// SharedUndoList.Clear(); // clear undo list
}

void deleteBusRows ( Widget, XtPointer, XtPointer )
{
  int tr=0, tc=0, row =0 , col = 0;
  int nn = buss_frame->HasSelection();
  if ( nn == SH_ROW_SELECTION ) {
    buss_frame->SelectedCells( row, col, tr, tc);
  }
  else {
    buss_frame->EntryCell ( row, col );
    tr = row;
  }

  buss_frame->DeleteRows( 1, row ); // use defaults for rest of the args.
  buss_frame->resync_size();
  buss_frame->RedrawAll();
  buss_frame->set_select_row ( row ); // to send busspin table a message to redraw

  /// we'll support undo for this now, though imperfect.
  /// SharedUndoList.Clear(); // clear undo list
}

void buss_table::menu_busField ( Widget widget, XtPointer client_data, XtPointer )
{
  int row =0 , col = 0;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
      tr++;
    }
  else
    {
      state->EntryCell ( row, col );
      tr = row+1;
    }

  memory = state->get_object();
  if ( memory == NULL ) return;

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"buss_table::menu_busField (%d)", number );

  switch ( number )
    {
      case 2:  // insert row
	// EV_MessageBox( main_window, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
	// "Row insertion cannot be undone.\nOK to insert row(s)?",
	// insertBusRows,  // send to the ok and yes buttons
	// NULL);       // send to the cancel and yes button
	insertBusRows(NULL, NULL, NULL );
	break;
    case 3:   // delete row
      // EV_MessageBox( main_window, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
      // "Row deletion cannot be undone.\nOK to delete row(s)?",
      // deleteBusRows,  // send to the ok and yes buttons
      // NULL);       // send to the cancel and yes button
      deleteBusRows(NULL, NULL, NULL );
      break;
    default:
      break;
    }
}

int buss_table::GetContext1() { return TAB_BUSS_CONTEXT; } // tab 0
int buss_table::GetContext2() { return 1; } // sheet 1
int buss_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tab were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
        tman->select_tab(uox->GetContextInfo1());
	  if ( uox->GetContextInfo2() == GetContext2() )
	    XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT); // and sit in the corret widget
	}
    }
  return 0; // let the operation continue
}




// #####   #    #   ####    ####   #####      #    #    #           #####    ##
// #    #  #    #  #       #       #    #     #    ##   #             #     #  #
// #####   #    #   ####    ####   #    #     #    # #  #             #    #    #
// #    #  #    #       #       #  #####      #    #  # #             #    ######
// #    #  #    #  #    #  #    #  #          #    #   ##             #    #    #
// #####    ####    ####    ####   #          #    #    # #######     #    #    #

const char *busspincol[] = { "Id", "Pin Name", "Scrambling Term" }; // labels
const int busspinwidth[] = { 80, 80, 250 };

busspin_table::busspin_table( Widget table, Widget sb1, Widget sb2, Widget text, Gcm *xgcm )
  : base_table_state (table, xgcm), obj_row (-1), other_table(NULL)
{
  SetDimensions( 1, 3);  // this has to happen before you assign the spreadsheetNinterface
  SetColHeading(SH_HEADING_STRING_LIST); // otherwise it doesnt work.
  SetColHeadings( busspincol );
  DisableResizeDragging( True, False ); // no row resize
  SetColMinWidths( busspinwidth, True, 0, NCols(), True, True );

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 2 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "pinName", (XtCallbackProc) menu_pinName );
  local_menu->add_menu( 1, "Scrambling", (XtCallbackProc) menu_scramble );

  local_menu->add_menu_entry( 0, XmTITLE  );        // pin id
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // find bus pins...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // Clear all
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // find pins...
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // Clear pins
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // paste

  local_menu->add_menu_entry( 1, XmTITLE  );        // scrambler
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // expr...
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // paste

  m_cmdTextWidget = text; // save for hiding/showing formulabar
}

busspin_table::~busspin_table() { local_object = NULL; other_table = NULL;  }

void busspin_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  obj_row =-1;
  resync_size();
}

void busspin_table::set_obj_row ( int value )
{
  obj_row = value;

  //figure out how many rows we need from this info.
  int obj_rows = 1;
  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  if (local_object)
    {
      SharedMemory::lock shmLock;
      const EVMD_BusDescriptor *busx = local_object->BusDescriptor( obj_row );
      if ( busx )
	obj_rows = busx->BusSize();
    }
  int total_rows = obj_rows == 0 ? 1: obj_rows; // cant let it be zero :/

  if (total_rows > ss_rows)
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  else if (ss_rows > total_rows)
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning

  // and reset scroll position to row 0 too.
  ScrollVertically(0);
}

int busspin_table::get_obj_row()
{
  return (obj_row);
}

void busspin_table::set_other_table (buss_table *other )
{
  other_table = other;
}


buss_table *busspin_table::get_other_table()
{
  return other_table;
}

int busspin_table::SetScrambling(const char *term)
{
    int row = -1, col = -1;
    int tr=0, tc=0;
    int nn = HasSelection();
    if ( nn == SH_CELL_SELECTION ){
        SelectedCells( row, col, tr, tc);
        tr++;
    }
    else {
        EntryCell ( row, col );
        tr = row+1;
    }
    if (col == COL_2) {
        int group_id = 0;
        int rr = row;
        if (tr != row+1) group_id = SharedUndoList.GetUndoGroupID();
        for (/*row*/; rr<tr; rr++ ) {
            SetCellText(rr, col, term, group_id);
        }
        if (rr < NRows()-1) {
            ChangeEntryCell(rr, col);
        }
        RedrawAll();
        return 0;
     }
    return 1;
}
void busspin_table::resync_size()
{
  int obj_rows = 1, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      int selected_row = get_obj_row(); // if nothing is selected, then this returns -1
                                        // BusDescriptor crashes if sent -1
      if (selected_row >= 0) {
          const EVMD_BusDescriptor *busx = local_object->BusDescriptor( get_obj_row() );
          if ( busx )
            obj_rows = busx->BusSize();
      }
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows =  obj_rows == 0 ? 1: obj_rows; // cant let it be zero :/

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

Boolean busspin_table::StoreCellText( int row, int col, const char *string, Boolean,
                                      SHUndoEvent * )
{
  if ( local_object == NULL ) {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
  }

  if ( local_object && row >= ROW_0 ) {
      SharedMemory::lock shmLock;
      if ( obj_row < 0 ) return True;
      if ( obj_row > local_object->NumBusDescriptors() ) return True;
      EVMD_BusDescriptor *busx = local_object-> BusDescriptor( obj_row );
      if ( busx ) {
          char * there = FetchCellText(row, col, False, False);
          if (there) {
              if (strcmp(there, string) == 0) {
                  delete [] there;
                  return True; // no change, leave it alone!
              }
              delete [] there;
              there = NULL;
          }

          if (string && string[0]) {
              if ( col == COL_1 ) // COLUMN_TYPE_PINNAME
                {
                  EV_Pgid xpin = EV_Pgid::NameToPin(string); // 5-1-96 VG
                  if ( xpin.Valid() )
                    if ( xpin.IsPin() ) // check to see if its a pin too!!!! 5-2-96 VG
                      busx->SetPinList(row,xpin);//  EV_Pgid::NameToPin(string) );
                }
              if ( col == COL_2 ) // scramble
                {
                  busx->SetScramblerTerm (row,string );
                }
          }
          else {
              if (col == COL_1) {
                  // we be a clear'n this dern thing
                  busx->SetPinList(row, EV_Pgid::NIL );
              }
              else if (col == COL_2) {
                  busx->SetScramblerTerm (row,string );
              }
          }
      }
  }
  return True;
}


void busspin_table::UpdateColumnWidths( int begin, int end,
                                     Boolean suppressRedraw,
                                     Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[3];
    int colWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 5; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .20); // "id",
    minWidths[1] = (int)(width * .55); // "pin name",
    minWidths[2] = (int)(width * .25); // "scrambling term",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[1] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 3);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

char *busspin_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( local_object && row >= ROW_0 )
    {
      SharedMemory::lock shmLock;
      static char buffx [20];
      if ( obj_row < 0 ) return ( SHStrDup("") );
      if ( obj_row > local_object->NumBusDescriptors() ) return ( SHStrDup("") );
      const EVMD_BusDescriptor *busx = local_object->BusDescriptor( obj_row );
      TR_DEBUG4( AXIS_TOOL,BIT_17,0,"memd_frame::get_pins (%d, %d), loco = %X, bus =%X",
		 row, col, local_object, busx );
      if ( busx )
        {
	  if ( row >= busx->BusSize() ) return ( SHStrDup("") );
	  if ( col == COL_0 ) // COLUMN_TYPE_PINID
            {
              buffx[0] = '\0'; // zero it out.
              if (busx->FieldAttribute() != EVMD_NULL) {
                  sprintf ( buffx, "%c%d", busx->FieldAttribute(), row );
              }
	      return ( SHStrDup(buffx) );
            }
	  else if ( col == COL_1 ) // COLUMN_TYPE_PINNAME
            {
	      const EV_Pgid xpin = busx->GetPinList(row);
	      if ( xpin.Valid() )
                 return ( SHStrDup(xpin.GetName() ));
            }
	  else if ( col == COL_2)
            {
 		return ( SHStrDup( busx->GetScramblerTerm(row)) );
            }
        }
    }
  return ( SHStrDup((char*) NULL) );
}

void busspin_table::FetchCellStyle( int, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }

#if !defined (VX6)

   else if ( col > COL_1 )
     {
       style->changeBaseStyle(SH_STY_READ_ONLY);
       style->changeBackground(local_gcm->get_color( RO_COLOR ) );
     }
#endif

}

void busspin_table::PostBGMenu(int, int column, XEvent *event)
{
  evm_multimenu * menu = get_menu();  // return menu object
  if ( menu )
    {
      if ( event->xbutton.button == 3 ) // do popup menus
	{
	  switch ( column )
	    {
              case 1: menu->popup_menu ( 0, (XButtonPressedEvent*) event );  break;
#if defined (VX6)

              case 2: menu->popup_menu ( 1, (XButtonPressedEvent*) event );  break;
#endif
	    default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	      break;
	    }
	}
    }
}


void busspin_table::menu_pinName ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = 0, col = 0;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_CELL_SELECTION ){
      state->SelectedCells( row, col, tr, tc);
      tr++;
  }
  else {
      state->EntryCell ( row, col );
      tr = row+1;
  }
  TR_DEBUG3( AXIS_TOOL,BIT_2,0,"memd_frame::menu_pinId (%d at %d,%d)", number, row, col );

  switch ( number )
    {
      case 2: //find pin
         {
             char * seed = NULL;
             if (tr == row+1) {
                 seed = state->FetchCellText(row, col, False, False);
                 if (seed && !seed[0]) {
                     delete [] seed;
                     seed = NULL;
                 }
             }
             manage_pin_finder( seed );
             if (seed) {
                 delete [] seed;
             }
         }
      break;
      case 3: // clear pin
        memory = state->get_object();
        if ( memory )
          {
            SharedMemory::lock shmLock;
            busspin_table *bpt = (busspin_table*) state;
            int obj_row = bpt->get_obj_row();
            if ( obj_row < 0 ) return;
            if ( obj_row > memory->NumBusDescriptors() ) return;
            int group_id = SharedUndoList.GetUndoGroupID();

            for ( int rr=row; rr<tr; rr++)  {
                bpt->SetCellText(rr, col, "", group_id, "Clear Cell");
            }
            state->RedrawAll();
          }
      break;
      case 5: //find bus pins...
          // removed seeding b/c it was too painful with it in!
          // it makes the user have to unclick twice before starting fresh
          manage_bus_finder( "" );
      break;
      case 6: // clear pin list
        memory = state->get_object();
        if ( memory )
          {
            SharedMemory::lock shmLock;
            busspin_table *bpt = (busspin_table*) state;
            int obj_row = bpt->get_obj_row();
            if ( obj_row < 0 ) return;
            if ( obj_row > memory->NumBusDescriptors() ) return;
            EVMD_BusDescriptor *busx = memory->BusDescriptor( obj_row );
            if ( busx )
              {
                int group_id = SharedUndoList.GetUndoGroupID();
                for ( int rr=0; rr<busx->BusSize(); rr++)
                  bpt->SetCellText(rr, col, "", group_id, "Clear All");
              }
            state->RedrawAll();
          }
        break;
      case 8: /* cut */
          edit_cut( NULL, NULL, NULL );
	  state->RedrawAll();
      break;
      case 9: /* copy */
          edit_copy(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
      case 10: /*paste */
          edit_paste(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
    default:
      break;
    }
}

void busspin_table::menu_scramble( Widget widget, XtPointer client_data, XtPointer  )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"busspin_table::menu_scramble (%d)", number );

  switch ( number )
    {
      case 2: // Show scramble dlog...
        set_addrtx_context ( state );
        doScramble( NULL, NULL, NULL );
        break;
      case 4: /* cut */
          edit_cut( NULL, NULL, NULL );
	  state->RedrawAll();
      break;
      case 5: /* copy */
          edit_copy(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
      case 6: /*paste */
          edit_paste(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
    default:
      break;
    }
}

int busspin_table::GetContext1() { return TAB_BUSS_CONTEXT; } // tab 0
int busspin_table::GetContext2() { return obj_row; } // the dynamic object row 1-14-05 VG  sheet 2
int busspin_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tab were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  if ( get_obj_row() != uox->GetContextInfo2() ) // not the same row.. fiX0r
	    {
	      if (get_other_table())
		get_other_table()->set_select_row( uox->GetContextInfo2() );
	    }
	    return 0;
	}
      else // need to turn to the right page
	{
	  tman->select_tab(uox->GetContextInfo1());
	  if ( get_obj_row() != uox->GetContextInfo2() ) // not the same row.. fiX0r
	    {
	      if (get_other_table())
		get_other_table()->set_select_row( uox->GetContextInfo2() );
	    }
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT); // and fix the focus.
	}
    }
  return 0; // let the operation continue
}


// #####     ##     #####    ##      ##    #####   #####   #####            #####
// #    #   #  #      #     #  #    #  #   #    #  #    #  #    #             #
// #    #  #    #     #    #    #  #    #  #    #  #    #  #    #             #
// #    #  ######     #    ######  ######  #    #  #    #  #####              #
// #    #  #    #     #    #    #  #    #  #    #  #    #  #   #              #
// #####   #    #     #    #    #  #    #  #####   #####   #    # #######     #
// dataaddr_table

const int datrwidth[] = { 200, 200 };

dataaddr_table::dataaddr_table( Widget table, Widget sb1, Widget sb2, Widget text, Gcm *xgcm ) :
  base_table_state (table, xgcm), which_bit ( ' ' )
{
  SetDimensions(1, 2);  // this has to happen before you assign the spreadsheetNinterface
  DisableResizeDragging( True, False ); // no row resize
  SetColMinWidths( datrwidth, True, 0, NCols(), True, True );

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 2 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "dataAddress", (XtCallbackProc) menu_daddress );
  local_menu->add_menu( 1, "dataBit", (XtCallbackProc) menu_dbit );
  local_menu->add_menu_entry( 0, XmTITLE  );        //Data Address
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // paste

  local_menu->add_menu_entry( 1, XmTITLE  );        // Data Bit
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // find pins...
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // paste

  m_cmdTextWidget = text; // save for hiding/showing formulabar
  //  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // Clear list
}

dataaddr_table::~dataaddr_table() { local_object = NULL; }

void dataaddr_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  which_bit = ' ';
  if ( local_object )// do row check...
    {
      int ss_rows = NRows();    // get the number of rows currently in the spreadsheet
      int obj_rows = 1;

      SharedMemory::lock shmLock;
      const EVMD_DataAddress &nutz = local_object->GetDataAddress ();
      obj_rows = nutz.GetNumDataBits() + AT_ROWOFF;
      int total_rows = obj_rows == 0 ? 1 : obj_rows;
      if (total_rows > ss_rows)
	InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
      else if (ss_rows > total_rows)
	DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
    }
}

void dataaddr_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[2];
    int colWidths[2];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 5; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .20); // "Data Addresses",
    minWidths[1] = (int)(width * .81); // "Data",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[1] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 2);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

Boolean dataaddr_table::StoreCellText( int row, int col, const char *string, Boolean,
                                       SHUndoEvent *  )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }

  int num = -1;
  //int old_num = 0;
  int rows_needed = 0;
  if ( local_object == NULL ) return True;
  UndoList *undolist = GetUndoList(); // get sheet undo list

  // stop the spurious stuff from the spreadsheet widget
  char * there = FetchCellText(row, col, False, False);
  if (there) {
      if (strcmp(there, string) == 0) {
          delete [] there;
          return True; // no change, leave it alone!
      }
      delete [] there;
      there = NULL;
  }

  // figure out what we're changing from and to
  if ( row == ROW_1 && col == COL_0 ) // Number of Data Addresses
    {
      SharedMemory::lock shmLock;
      EVMD_DataAddress &nuty = local_object->GetDataAddress ();
      //old_num = nuty.GetNumDataAddress();
      num = atoi (string );
      if ( num <= 0 ) num = TR_NO_INT; // spreadsheet clear operaton.
    }
  else if ( row == ROW_1 && col == COL_1 ) // Number of Data
    {
      SharedMemory::lock shmLock;
      EVMD_DataAddress &nuty = local_object->GetDataAddress ();

      int dataNum = nuty.GetNumDataAddress();
      //old_num = nuty.GetNumDataBits();
      num = atoi (string );
      if ( num <= 0 || num == 1 << dataNum ) num = TR_NO_INT; // keyboard clear operaton.
    }

  // now make the changes
  if (row == ROW_1) {

      SharedMemory::lock shmLock;
      EVMD_DataAddress &nuty = local_object->GetDataAddress();
      if ( col == COL_0 ) // Number of Data Addresses
        {
          nuty.SetNumDataAddress ( num );
          nuty.SetNumDataBits ( TR_NO_INT );
        }

      if ( col == COL_1 ) // Number of Data
        {
          nuty.SetNumDataBits ( num );
        }
      // data scrambling works off of the number of data bits
      rows_needed = (nuty.GetNumDataBits() == TR_NO_INT) ? AT_ROWOFF: nuty.GetNumDataBits() + AT_ROWOFF;
      int ss_rows = NRows();    // get the number of rows currently in the spreadsheet
      if ( ss_rows < rows_needed ) {// make more!!
	  InsertRows(rows_needed - ss_rows, 0, False); // ad them at row 0.
      }
      else if (rows_needed < ss_rows) {
	  DeleteRows(ss_rows - rows_needed, 0, False); // ad them at row 0.
      }

  }
  else if ( row > ROW_1 ) // dbit rows
    {

      // set-up the undo stuff

      EV_MemoryDescriptor *memory = get_object();
      if ( memory ) {
	  SharedMemory::lock shmLock;
          EVMD_DataAddress &DA = memory->GetDataAddress ();
          if (string && *string) {
              EVMD_BitIdentifier FinderArr[EVMD_MAX_OUTPUT_BIT];
              int nn = 0,num_bits = DA.GetAvaliableDataBits (FinderArr, EVMD_MAX_OUTPUT_BIT);
              // we got the goods, bomb away...
              for ( nn=0; nn< num_bits; nn++)
                {
                  if ( strcmp ( string, FinderArr[nn].GetBitIdentifier() ) ==  0 )
                    {
                      DA.SetDecodedBit (row-AT_ROWOFF, FinderArr[nn] );
                      return True;
                    }
                }
              char * message  = new char[ strlen(string) + 100];
              sprintf(message, "Bit identifier \"%s\" was not found.", string);

              // if we pop out here then the identifier didn't exist!
              EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                             message, NULL,    // send to the ok and yes buttons
                             NULL); // send to the cancel and yes button
              set_message_text(message);
              XBell ( XtDisplay(main_window), 0 );
              delete [] message;
          }
          else {
              EVMD_BitIdentifier clearBit;
              DA.SetDecodedBit (row-AT_ROWOFF, clearBit);
              return True;
          }
      }
    }


  return True;
}

char *dataaddr_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( row == ROW_0 && col == COL_0 ) return ( SHStrDup( "Data Addresses") );
  if ( row == ROW_0 && col == COL_1 ) return ( SHStrDup( "Data") );
  if ( row == ROW_2 && col == COL_0 ) return ( SHStrDup( "Data Address") );
  if ( row == ROW_2 && col == COL_1 ) return ( SHStrDup( "Data Bit") );
  if ( local_object )
    {
      SharedMemory::lock shmLock;
      static char xbuff[20] = "";
      const EVMD_DataAddress &nutz = local_object->GetDataAddress ();
      if ( row == ROW_1 && col == COL_0 ) {
          sprintf ( xbuff, "%d", nutz.GetNumDataAddress() );
          return (SHStrDup((char*) xbuff ));
      }
      if ( row == ROW_1 && col == COL_1 ) {
          sprintf ( xbuff, "%d", nutz.GetNumDataBits () );
          return (SHStrDup((char*) xbuff ));
      }
      if ( row >= ROW_3 )
	{
	  if ( col == COL_0 )
	    {
	      EVMD_DataAddress &nuty = local_object->GetDataAddress ();
	      return (SHStrDup( nuty.GetDataAddressName (row-AT_ROWOFF)) );
	    }
	  if ( col == COL_1 )
	    {
	      EVMD_BitIdentifier buzz = nutz.GetDecodedBit ( row-AT_ROWOFF);
	      if ( buzz.Valid() )
		return ( SHStrDup(buzz.GetBitIdentifier()) );

	    }
	}
    }
  return ( SHStrDup((char*) NULL));
}


void dataaddr_table::resync_size()
{
  int obj_rows = 1, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      const EVMD_DataAddress &nutz = local_object->GetDataAddress ();
      obj_rows = nutz.GetNumDataBits() + AT_ROWOFF;
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row that we use as the
  // new item entry row.
  int total_rows = obj_rows;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void dataaddr_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row == ROW_0 || row == ROW_2)
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(local_gcm->get_color( HEADING_COLOR ) );
    }
  if ( row > ROW_2 && col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(local_gcm->get_color( RO_COLOR ) );
      style->changeTextJustify( SH_RIGHT_JUSTIFY );
    }
}


void dataaddr_table ::PostBGMenu(int row, int column, XEvent *event)
{
  evm_multimenu *menu = get_menu();  // return menu object
  if ( menu )
    {
      switch ( column )
	{
	case 0: if ( row == 1 ) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	case 1: if ( row == 1 ) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else if ( row > 2 ) menu->popup_menu (1, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void dataaddr_table::menu_dbit ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"dataaddr_table::menu_daddress (%d)", number );

  switch ( number )
    {
    case 2: // find   pins...
      if (dadatabit_finder == NULL ) create_dadatbit_box();
      XtManageChild ( dadatabit_finder );
      break;
    case 4: /* cut */
      edit_cut( NULL, NULL, NULL );
      state->resync_size();
      state->RedrawAll();
    break;
    case 5: /* copy */
      edit_copy(NULL, NULL, NULL);
    break;
    case 6: /*paste */
      edit_paste(NULL, NULL, NULL);
      state->resync_size();
      state->RedrawAll();
    break;
    default:
      break;
    }
}

void dataaddr_table::menu_daddress ( Widget widget, XtPointer client_data, XtPointer  )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"dataaddr_table::menu_daddress (%d)", number );

  switch ( number )
    {
      case 2: /* cut */
          edit_cut( NULL, NULL, NULL );
          state->resync_size();
	  state->RedrawAll();
      break;
      case 3: /* copy */
          edit_copy(NULL, NULL, NULL);
      break;
      case 4: /*paste */
          edit_paste(NULL, NULL, NULL);
          state->resync_size();
	  state->RedrawAll();
      break;
    default:
      break;
    }
}

void dadatabit_map (Widget widget, XtPointer table, XtPointer )
{
  dataaddr_table *tabx = (dataaddr_table* )table;
  Widget object_names = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );

  EV_MemoryDescriptor *memory = tabx->get_object();
  if ( memory )
    {
      SharedMemory::lock shmLock;
      char_list_xt *Items = NULL;
      EVMD_BitIdentifier FinderArr[EVMD_MAX_OUTPUT_BIT];
      Items = new char_list_xt ( EVMD_MAX_OUTPUT_BIT, OBJECT_NAME_LENGTH );

      XmListDeselectAllItems ( object_names );
      XmListDeleteAllItems ( object_names );

      EVMD_DataAddress &DA = memory->GetDataAddress ();
      int num_bits = DA.GetAvaliableDataBits (FinderArr, EVMD_MAX_OUTPUT_BIT);
      for (int ii = 0; ii < num_bits; ii++)
	Items->set_entry ( ii, FinderArr[ii].GetBitIdentifier() );  /* put string in finder somehow */

      XmListAddItems ( object_names, Items->create_string_table(), num_bits, 0 );
      if (Items) delete Items;
    }
}

void dadatabit_ok (Widget widget, XtPointer table, XtPointer )
{
  char *text = NULL;
  dataaddr_table *tabx = (dataaddr_table*) table;
  Widget object_names = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
  text = XmTextGetString( object_names );
  int row = -1, col = -1;

  int tr=0, tc=0;
  int nn = tabx->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      tabx->SelectedCells( row, col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      tabx->EntryCell ( row, col );
    }

  //tabx->StoreCellText ( row, col, text, False  );
  tabx->SetCellText( row, col, text );

  tabx->RedrawAll();
  XtFree ( text );
}

void create_dadatbit_box()
{
  if ( dadatabit_finder == NULL ) // create selection box if not initialized, otherwise just show it.
    {
      Cardinal ac = 0;
      Arg      args[256];
      XtSetArg(args[ac], XmNtitle, "Find Bus Pins"); ac++;
      dadatabit_finder = XmCreateSelectionDialog ( main_window, (String)"dadatabitBox", args, ac );  // create selection dialog
      XtAddCallback ( dadatabit_finder, XmNokCallback, (XtCallbackProc)dadatabit_ok, dataaddr_frame );
      XtAddCallback ( dadatabit_finder, XmNmapCallback, (XtCallbackProc)dadatabit_map, dataaddr_frame );
      XtUnmanageChild ( XmSelectionBoxGetChild ( dadatabit_finder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( dadatabit_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
      XtUnmanageChild ( XmSelectionBoxGetChild ( dadatabit_finder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( dadatabit_finder, XmDIALOG_TEXT ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( dadatabit_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
    }
}

int dataaddr_table::GetContext1() { return TAB_DATA_ADDR_CONTEXT; } // tab 1
int dataaddr_table::GetContext2() { return 1; } // sheet 1
int dataaddr_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}

//   ##    #####   #####   #####    #####  #    #  #####            #####  ####
//  #  #   #    #  #    #  #    #     #     #  #   #    #             #    #   #
// #    #  #    #  #    #  #    #     #      ##    #    #             #    #    #
// ######  #    #  #    #  #####      #      ##    #####              #    #####
// #    #  #    #  #    #  #   #      #     #  #   #   #              #    #  #
// #    #  #####   #####   #    #     #    #    #  #    # #######     #    #    #
// addrtxr_table


void addrtx_map (Widget widget, XtPointer table, XtPointer )
{
  addrtxr_table *tabx = ( addrtxr_table* )table;
  Widget object_names = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );

  EV_MemoryDescriptor *memory = tabx->get_object();
  if ( memory )
    {
      SharedMemory::lock shmLock;
      char_list_xt *Items = NULL;
      EVMD_BitIdentifier FinderArr[EVMD_NUM_FIELD_BITS*4];
      Items = new char_list_xt ( EVMD_NUM_FIELD_BITS*4, OBJECT_NAME_LENGTH );

      XmListDeselectAllItems ( object_names );
      XmListDeleteAllItems ( object_names );

      EVMD_AddressTransform &axt = memory->GetAddressTransform();
      int num_bits = axt.GetAvaliableBits (FinderArr, EVMD_NUM_FIELD_BITS*4);
      for (int ii = 0; ii < num_bits; ii++)
	Items->set_entry ( ii, FinderArr[ii].GetBitIdentifier());

      XmListAddItems ( object_names, Items->create_string_table(), num_bits, 0 );
      if (Items) delete Items;
    }
}

void addrtx_ok (Widget widget, XtPointer table, XtPointer )
{
  char *text = NULL;
  addrtxr_table *tabx = (addrtxr_table *) table;
  Widget object_names = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
  text = XmTextGetString( object_names );
  int row = 0, col = 0;

  if ( addrtx_frame ) // if it's set use the context....
    tabx = (addrtxr_table *)addrtx_frame; // upcast it, screw rhe type mismatch!

  int tr=0, tc=0;
  int nn = tabx->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      tabx->SelectedCells( row, col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      tabx->EntryCell ( row, col );
    }
  else
    {
      row = -1;
      col = -1;
    }

  //tabx->StoreCellText ( row, col, text, False  );
  tabx->SetCellText( row, col, text );

  tabx->RedrawAll();
  XtFree ( text );
}

void create_addrtx_box()
{
  if (addrtx_finder == NULL ) // create selection box if not initialized, otherwise just show it.
    {
      addrtx_frame = NULL;
      Cardinal ac = 0;
      Arg      args[256];
      XtSetArg(args[ac], XmNtitle, "Address Bits"); ac++;
      addrtx_finder = XmCreateSelectionDialog ( main_window, (String)"addrtxBox", args, ac );  // create selection dialog
      XtAddCallback ( addrtx_finder, XmNokCallback, (XtCallbackProc)addrtx_ok, addrtxr_frame );
      XtAddCallback ( addrtx_finder, XmNmapCallback, (XtCallbackProc)addrtx_map, addrtxr_frame );
      XtUnmanageChild ( XmSelectionBoxGetChild ( addrtx_finder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( addrtx_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
      XtUnmanageChild ( XmSelectionBoxGetChild ( addrtx_finder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( addrtx_finder, XmDIALOG_TEXT ));  // dump these, we dont
      XtUnmanageChild ( XmSelectionBoxGetChild ( addrtx_finder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
    }
}

int addrtxr_table::SetScrambling(const char *term)
{
    int row = -1, col = -1;
    int tr=0, tc=0;
    int nn = HasSelection();
    if ( nn == SH_CELL_SELECTION ){
        SelectedCells( row, col, tr, tc);
        tr++;
    }
    else {
        EntryCell ( row, col );
        tr = row+1;
    }
    if (col == COL_2) {
        int group_id = 0;
        int rr = row;
        if (tr != row+1) group_id = SharedUndoList.GetUndoGroupID();
        for (/*row*/; rr<tr; rr++ ) {
            SetCellText(rr, col, term, group_id);
        }
        if (rr < NRows()-1) {
            ChangeEntryCell(rr, col);
        }
        RedrawAll();
        return 0;
     }
    return 1;
}
void addrtxr_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  if ( local_object ) // do row check...
    {
      int obj_rows = 1;
      int ss_rows = NRows();

      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      obj_rows = atx.GetNumAddress(EVMD_ROW) + AT_ROWOFF;
      int total_rows = obj_rows == 0 ? 1 : obj_rows;
      if (total_rows > ss_rows)
	InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
      else if (ss_rows > total_rows)
	DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning

      XmTextSetString ( lookup_text, (char*) local_object->GetLookupFileName () );
    }
}

const int addrwidth[] = { 150, 200, 100 };

addrtxr_table::addrtxr_table( Widget table, Widget sb1, Widget sb2, Widget text, Widget lut, Gcm *xgcm )
  : base_table_state (table, xgcm)
{
  SetDimensions(1, 3);  // this has to happen before you assign the spreadsheetNinterface
  DisableResizeDragging( True, False ); // no row resize
  SetColMinWidths( addrwidth, True, 0, NCols(), True, True );

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  lookup_text = lut;
  XtAddCallback( lookup_text, XmNactivateCallback, addrtxr_table::change_lookup_cb, (XtPointer)this );

  local_menu = new evm_multimenu ( table, 3 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "addrtx1", (XtCallbackProc)menu_at1 );
  local_menu->add_menu( 1, "addrtx2", (XtCallbackProc)menu_at2 );
  local_menu->add_menu( 2, "addrtx3", (XtCallbackProc)menu_at3 );

  local_menu->add_menu_entry( 0, XmTITLE  );        //  addr & row
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // paste
  local_menu->add_menu_entry( 1, XmTITLE  );        // bit
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 2, XmTITLE  );        // term
  local_menu->add_menu_entry( 2, XmSEPARATOR );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );
  local_menu->add_menu_entry( 2, XmSEPARATOR );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );
  m_cmdTextWidget = text; // save for hiding/showing formulabar
}

addrtxr_table::~addrtxr_table() { local_object = NULL; }


void addrtxr_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[3];
    int colWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 5; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .33); // "Address",
    minWidths[1] = (int)(width * .33); // "Bit",
    minWidths[2] = (int)(width * .34); // "Term",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[0] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 3);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

Boolean addrtxr_table::StoreCellText( int row, int col, const char *string, Boolean,
                                      SHUndoEvent * )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }

  int num = -1;
  //int old_num = 0;
  int rows_needed = 0;

  if ( local_object )
    {

      char * there = FetchCellText(row, col, False, False);
      if (there) {
          if (strcmp(there, string) == 0) {
              delete [] there;
              return True; // no change, leave it alone!
          }
          delete [] there;
          there = NULL;
      }
      // figure out what's there now and what's going to change.
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      if ( row == ROW_1 && col == COL_0 )//"Number Row Address
	{
	  num = atoi (string );
          //old_num = atx.GetNumAddress(EVMD_ROW);
	  if ( num <= 0 ) num = TR_NO_INT; // spreadsheet clear operaton.
	  atx.SetNumAddress ( EVMD_ROW, num );
	}
      else if ( row == ROW_1 && col == COL_1 )// "Number of Rows"
	{
	  num = atoi (string );
          //old_num = atx.GetNumBits(EVMD_ROW);
	  if ( num <= 0 ) num = TR_NO_INT; // spreadsheet clear operaton.
	  atx.SetNumBits ( EVMD_ROW, num );
	}

      // do the changes
      if (row == ROW_1) {

          if ( col == COL_0 )//"Number Row Address
            {
              atx.SetNumAddress ( EVMD_ROW, num );
              atx.SetNumBits ( EVMD_ROW, TR_NO_INT );
            }
          else if ( col == COL_1 )// "Number of Rows"
            {
              atx.SetNumBits ( EVMD_ROW, num );
            }

          int ss_rows = NRows();
          rows_needed = (atx.GetNumAddress(EVMD_ROW) == TR_NO_INT)? 0 : atx.GetNumAddress(EVMD_ROW) + AT_ROWOFF;
          if (rows_needed > ss_rows)
            InsertRows(rows_needed - ss_rows, 0, False); // ad them at row 0.
          else if (ss_rows > rows_needed)
            DeleteRows(ss_rows - rows_needed, 0, False); // remove them from t
          RedrawAll(); // update all stuff
      }
      else if ( row >= AT_ROWOFF ) // row data
	{
                // set-up the undo stuff
	  if ( col == COL_1 ) // set addr bit
	    {
	      if (string && *string) {
                  EVMD_BitIdentifier inderArr[EVMD_NUM_FIELD_BITS*4];
                  int num_bits = atx.GetAvaliableBits (inderArr, EVMD_NUM_FIELD_BITS*4);
                  for (int ij = 0; ij < num_bits; ij++) {
                      if ( strcmp ( inderArr[ij].GetBitIdentifier(), string ) == 0 ) {
                          atx.SetBitAssignment ( EVMD_ROW, row-AT_ROWOFF, inderArr[ij]);
                          return True;
                      }
                  }

                  char * message  = new char[ strlen(string) + 100];
                  sprintf(message, "Bit identifier \"%s\" was not found.", string);

                  // if we pop out here then the identifier didn't exist!
                  EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                 message, NULL,    // send to the ok and yes buttons
                                 NULL); // send to the cancel and yes button
                  set_message_text(message);
                  XBell ( XtDisplay(main_window), 0 );
                  delete [] message;
              }
              else {
                  EVMD_BitIdentifier clearBit;
                  atx.SetBitAssignment ( EVMD_ROW, row-AT_ROWOFF, clearBit);
                  return True;
              }
	    }
	  if ( col == COL_2 ) // set addr term
	    {
	      atx.SetTopologyTerm ( EVMD_ROW, row-AT_ROWOFF, string );
	    }
	}
    }
  return True;
}

Boolean addrtxr_table::FetchCellOverlap( int row, int col,
                                            int &toRow, int &toCol,
                                            int &obscuringRow, int &obscuringCol)
{
    if ( row == ROW_0 &&  col == COL_1 ) { // this is the location of the top left cell of the overlap...

      toRow = ROW_0; //  give it back the bottom right cell
      toCol = COL_2;
    }
    else if ( row == ROW_0 && col == COL_2 ) // these are the cells under the overlap
    {
      obscuringRow = ROW_0; // give it back the top left cell
      obscuringCol = COL_1;
      return True;
    }
    else if ( row == ROW_1 &&  col == COL_1 ) { // this is the location of the top left cell of the overlap...

      toRow = ROW_1; //  give it back the top left cell
      toCol = COL_2;
    }
    else if ( row == ROW_1 && col == COL_2 ) // these are the cells under the overlap
    {
      obscuringRow = ROW_1; // give it back the top left cell
      obscuringCol = COL_1;
      return True;
    }
   return False;
}
char *addrtxr_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( row == ROW_0 && col == COL_0 ) return ( SHStrDup( "Row Addresses") );
  if ( row == ROW_0 && col == COL_1 ) return ( SHStrDup( "Rows" ));
  if ( row == ROW_2 && col == COL_0 ) return ( SHStrDup( "Row Address") );
  if ( row == ROW_2 && col == COL_1 ) return ( SHStrDup( "Address Bit") );
  if ( row == ROW_2 && col == COL_2 ) return ( SHStrDup( "Scrambling Terms") );

  if ( local_object )
    {
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      static char xbuff[20] = "";
      if ( row == ROW_1 && col == COL_0 )
	{
	  sprintf ( xbuff, "%d", atx.GetNumAddress(EVMD_ROW) ); // "Number Row Address"
	  return ( SHStrDup((char*)xbuff));
	}
      if ( row == ROW_1 && col == COL_1 )
	{
	  sprintf ( xbuff, "%d", atx.GetNumBits(EVMD_ROW) ); // "Number of Rows"
	  return ( SHStrDup((char*)xbuff));
	}
      if ( row >= AT_ROWOFF )
	{
	  if ( col == COL_0 ) return ( SHStrDup(atx.GetAddrBitName ( EVMD_ROW, row - AT_ROWOFF)) );
	  if ( col == COL_1 )
	    {
	      EVMD_BitIdentifier buzz = atx.GetBitAssignment ( EVMD_ROW, row - AT_ROWOFF );
	      if ( buzz.Valid() )
		return (SHStrDup( buzz.GetBitIdentifier()) );
	    }
	  if ( col == COL_2 )
	    {
	      return (SHStrDup( atx.GetTopologyTerm( EVMD_ROW, row - AT_ROWOFF )) );
	    }
	}
    }
  return (SHStrDup( (char*) NULL));
}

void addrtxr_table::resync_size()
{
  int obj_rows = 1, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      obj_rows = atx.GetNumAddress(EVMD_ROW) + AT_ROWOFF;
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows == 0 ? 1 : obj_rows;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void addrtxr_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row == ROW_0 || row == ROW_2 || ( row == ROW_1 && col == COL_2 ))
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( HEADING_COLOR ) );
    }
  if ( row > ROW_2 && col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
      style->changeTextJustify( SH_RIGHT_JUSTIFY );
    }
}

void  addrtxr_table::PostBGMenu(int row, int column, XEvent *event)
{
  evm_multimenu * menu = get_menu();  // return menu object
  if ( menu )
    {
      switch ( column )
	{
	case 0: if ( row == 1) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	case 1: if ( row == 1 ) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else if ( row > 2) menu->popup_menu ( 1, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	case 2: if ( row > 2) menu->popup_menu ( 2, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void addrtxr_table::change_lookup_cb(Widget wid, XtPointer pobject, XtPointer )
{
  base_table_state *state = (base_table_state*)pobject;
  char *text = NULL;
  if ( text = XmTextGetString(wid) )
    {
      SharedMemory::lock shmLock;
      EV_MemoryDescriptor *lo = state->get_object();
      if ( lo  )
	{
	  lo->SetLookupFileName ( text );
	}
      XtFree(text);
    }
}

void addrtxr_table::menu_at1 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxr_table::menu_at1 (%d)", number );

  switch ( number )
    {
      case 2: /* cut */
          edit_cut( NULL, NULL, NULL );
          state->resync_size();
	  state->RedrawAll();
      break;
      case 3: /* copy */
          edit_copy(NULL, NULL, NULL);
      break;
      case 4: /*paste */
          edit_paste(NULL, NULL, NULL);
          state->resync_size();
	  state->RedrawAll();
      break;
    default:
      break;
    }
}

void addrtxr_table::menu_at2 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxr_table::menu_at2 (%d)", number );

  switch ( number )
    {
    case 2: // find   pins...
      set_addrtx_context ( state );
      if (addrtx_finder == NULL ) create_addrtx_box();
      XtManageChild ( addrtx_finder  );
      break;
    case 4: /* cut */
      edit_cut( NULL, NULL, NULL );
      state->resync_size();
      state->RedrawAll();
    break;
    case 5: /* copy */
      edit_copy(NULL, NULL, NULL);
    break;
    case 6: /*paste */
      edit_paste(NULL, NULL, NULL);
      state->resync_size();
      state->RedrawAll();
    break;

    default:
      break;
    }
}

void addrtxr_table::menu_at3 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxr_table::menu_at3 (%d)", number );

  switch ( number )
    {
    case 2: // Show scramble dlog...
      set_addrtx_context ( state );
      doScramble( NULL, NULL, NULL );
      break;
    case 4: /* cut */
        edit_cut( NULL, NULL, NULL );
        state->resync_size();
        state->RedrawAll();
    break;
    case 5: /* copy */
        edit_copy(NULL, NULL, NULL);
    break;
    case 6: /*paste */
        edit_paste(NULL, NULL, NULL);
        state->resync_size();
        state->RedrawAll();
    break;
    default:
      break;
    }
}

int addrtxr_table::GetContext1() { return TAB_ADDR_TXR_CONTEXT; } // tab 2
int addrtxr_table::GetContext2() { return 1; } // sheet 1
int addrtxr_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}


//   ##    #####   #####   #####    #####  #    #  #####            #####   #####
//  #  #   #    #  #    #  #    #     #     #  #   #    #             #    #
// #    #  #    #  #    #  #    #     #      ##    #    #             #    #
// ######  #    #  #    #  #####      #      ##    #####              #    #
// #    #  #    #  #    #  #   #      #     #  #   #   #              #    #
// #    #  #####   #####   #    #     #    #    #  #    # #######     #     ######
// addrtxc_table
void addrtxc_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  if ( local_object ) // do row check...
    {
      int obj_rows = 1;
      int ss_rows = NRows();
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      obj_rows  = atx.GetNumAddress(EVMD_COL) + AT_ROWOFF;
      int total_rows = obj_rows == 0  ? 1 : obj_rows;

      if (total_rows > ss_rows)
	InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
      else if (ss_rows > total_rows)
	DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
    }
}

int addrtxc_table::SetScrambling(const char *term)
{
    int row = -1, col = -1;
    int tr=0, tc=0;
    int nn = HasSelection();
    if ( nn == SH_CELL_SELECTION ){
        SelectedCells( row, col, tr, tc);
        tr++;
    }
    else {
        EntryCell ( row, col );
        tr = row+1;
    }
    if (col == COL_2) {
        int group_id = 0;
        int rr = row;
        if (tr != row+1) group_id = SharedUndoList.GetUndoGroupID();
        for (/*row*/; rr<tr; rr++ ) {
            SetCellText(rr, col, term, group_id);
        }
        if (rr < NRows()-1) {
            ChangeEntryCell(rr, col);
        }
        RedrawAll();
        return 0;
     }
    return 1;
}
addrtxc_table::addrtxc_table( Widget table,Widget sb1, Widget sb2, Widget text, Gcm *xgcm )
 : base_table_state (table, xgcm)
{
  DisableResizeDragging( True, False ); // no row resize
  SetDimensions(1, 3);  // this has to happen before you assign the spreadsheetNinterface
  SetColMinWidths( addrwidth, True, 0, NCols(), True, True );

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 3 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "addrtxc1", (XtCallbackProc)menu_at1 );
  local_menu->add_menu( 1, "addrtxc2", (XtCallbackProc)menu_at2 );
  local_menu->add_menu( 2, "addrtxc3", (XtCallbackProc)menu_at3 );

  local_menu->add_menu_entry( 0, XmTITLE  );        //  addr
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // paste
  local_menu->add_menu_entry( 1, XmTITLE  );        // bit
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // find bit
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );    // paste
  local_menu->add_menu_entry( 2, XmTITLE  );        // term
  local_menu->add_menu_entry( 2, XmSEPARATOR );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );
  local_menu->add_menu_entry( 2, XmSEPARATOR );
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // cut
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // copy
  local_menu->add_menu_entry( 2, XmPUSHBUTTON );    // paste

  m_cmdTextWidget = text; // save for hiding/showing formulabar
}

addrtxc_table::~addrtxc_table() { local_object = NULL; }

void addrtxc_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[3];
    int colWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 5; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .33); // "Address",
    minWidths[1] = (int)(width * .33); // "Bit",
    minWidths[2] = (int)(width * .34); // "Term",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[0] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 3);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

Boolean addrtxc_table::StoreCellText( int row, int col, const char *string, Boolean,
                                      SHUndoEvent *  )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }
  int num = -1;
  //int old_num = 0;
  int rows_needed = 0;

  if ( local_object )
    {
      char * there = FetchCellText(row, col, False, False);
      if (there) {
          if (strcmp(there, string) == 0) {
              delete [] there;
              return True; // no change, leave it alone!
          }
          delete [] there;
          there = NULL;
      }
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      if ( row == ROW_1 && col == COL_0 )//"Number Row Address
	{
	  num = atoi (string );
          //old_num = atx.GetNumAddress(EVMD_COL);
	  if ( num <= 0 ) num = TR_NO_INT; // spreadsheet clear operaton.
	  atx.SetNumAddress ( EVMD_COL, num );
	}
      else if ( row == ROW_1 && col == COL_1 )// "Number of Rows"
	{
	  num = atoi (string );
          //old_num = atx.GetNumBits(EVMD_COL);
	  if ( num <= 0 ) num = TR_NO_INT; // spreadsheet clear operaton.
	  atx.SetNumBits ( EVMD_COL, num );
	}

      // do the changes
      if (row == ROW_1) {

          if ( col == COL_0 )//"Number Row Address
            {
              atx.SetNumAddress ( EVMD_COL, num );
              atx.SetNumBits ( EVMD_COL, TR_NO_INT );
            }
          else if ( col == COL_1 )// "Number of Rows"
            {
              atx.SetNumBits ( EVMD_COL, num );
            }

          int ss_rows = NRows();
          rows_needed = (atx.GetNumAddress(EVMD_COL) == TR_NO_INT)? 0 : atx.GetNumAddress(EVMD_COL) + AT_ROWOFF;
          if (rows_needed > ss_rows)
            InsertRows(rows_needed - ss_rows, 0, False); // ad them at row 0.
          else if (ss_rows > rows_needed)
            DeleteRows(ss_rows - rows_needed, 0, False); // remove them from t
          RedrawAll(); // update all stuff
      }
      else if ( row >= AT_ROWOFF )
      { // row data
	  // COL_0 is not user settable?
	  if ( col == COL_1 ) // set addr bit
	    {
	      if (string && *string) {
                  EVMD_BitIdentifier inderArr[EVMD_NUM_FIELD_BITS*4];
                  int num_bits = atx.GetAvaliableBits (inderArr, EVMD_NUM_FIELD_BITS*4);
                  for (int ij = 0; ij < num_bits; ij++) {
                      if ( strcmp ( inderArr[ij].GetBitIdentifier(), string ) == 0 )
                      {
                          atx.SetBitAssignment ( EVMD_COL, row-AT_ROWOFF, inderArr[ij]);
                          return True;
                      }
                  }
                  char * message  = new char[ strlen(string) + 100];
                  sprintf(message, "Bit identifier \"%s\" was not found.", string);

                  // if we pop out here then the identifier didn't exist!
                  EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                 message, NULL,    // send to the ok and yes buttons
                                 NULL); // send to the cancel and yes button
                  set_message_text(message);
                  XBell ( XtDisplay(main_window), 0 );
                  delete [] message;
              }
              else {
                  EVMD_BitIdentifier clearBit;
                  atx.SetBitAssignment ( EVMD_COL, row-AT_ROWOFF, clearBit );
                  return True;
              }
	    }
	  if ( col == COL_2 ) // set addr term
	    {
	      atx.SetTopologyTerm ( EVMD_COL, row-AT_ROWOFF, string );
	    }
	}
    }
  return True;
}

char *addrtxc_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( row == ROW_0 && col == COL_0 ) return ( SHStrDup( "Column Addresses") );
  if ( row == ROW_0 && col == COL_1 ) return ( SHStrDup( "Columns") );
  if ( row == ROW_2 && col == COL_0 ) return ( SHStrDup( "Column Address") );
  if ( row == ROW_2 && col == COL_1 ) return ( SHStrDup( "Address Bit") );
  if ( row == ROW_2 && col == COL_2 ) return (SHStrDup(  "Scrambling Terms") );

  if ( local_object )
    {
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      static char xbuff[20] = "";
      if ( row == ROW_1 && col == COL_0 )
	{
	  sprintf ( xbuff, "%d", atx.GetNumAddress(EVMD_COL) ); // "Number Column Address"
	  return ( SHStrDup((char*)xbuff));
	}
      if ( row == ROW_1 && col == COL_1 )
	{
	  sprintf ( xbuff, "%d", atx.GetNumBits(EVMD_COL)  ); // "Number of Columns"
	  return ( SHStrDup((char*)xbuff));
	}
      if ( row >= AT_ROWOFF )
	{
	  if ( col == COL_0 ) return ( SHStrDup(atx.GetAddrBitName ( EVMD_COL, row - AT_ROWOFF )));
	  if ( col == COL_1 )
	    {
	      EVMD_BitIdentifier buzz = atx.GetBitAssignment ( EVMD_COL, row - AT_ROWOFF );
	      if ( buzz.Valid() )
		return (SHStrDup( buzz.GetBitIdentifier()));
	    }
	  if ( col == COL_2 )
	    {
	      return (SHStrDup( atx.GetTopologyTerm( EVMD_COL, row-AT_ROWOFF)));
	    }
	}
    }
  return ( SHStrDup( (char*) NULL));
}

void addrtxc_table::resync_size()
{
  int obj_rows = 1, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      EVMD_AddressTransform &atx = local_object->GetAddressTransform();
      obj_rows  = atx.GetNumAddress(EVMD_COL) + AT_ROWOFF;
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows == 0  ? 1 : obj_rows;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void addrtxc_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row == ROW_0 || row == ROW_2 )
    {
          style->changeBaseStyle(SH_STY_READ_ONLY);
          style->changeBackground( local_gcm->get_color( HEADING_COLOR ) );
    }
  if ( row > ROW_2 && col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
      style->changeTextJustify( SH_RIGHT_JUSTIFY );
    }
}
// this method appears to define the overlap start cell and
// tell you if the cell requested is covered by an overlap.
// cheese.
Boolean addrtxc_table::FetchCellOverlap(int row, int col,
				 int &toRow, int &toCol,
				 int &obscuringRow, int &obscuringCol)
{
    if ( row == ROW_0 &&  col == COL_1 ) { // this is the location of the top left cell of the overlap...

      toRow = ROW_0; //  give it back the bottom right cell
      toCol = COL_2;
    }
    else if ( row == ROW_0 && col == COL_2 ) // these are the cells under the overlap
    {
      obscuringRow = ROW_0; // give it back the top left cell
      obscuringCol = COL_1;
      return True;
    }
    else if ( row == ROW_1 &&  col == COL_1 ) { // this is the location of the top left cell of the overlap...

      toRow = ROW_1; //  give it back the top left cell
      toCol = COL_2;
    }
    else if ( row == ROW_1 && col == COL_2 ) // these are the cells under the overlap
    {
      obscuringRow = ROW_1; // give it back the top left cell
      obscuringCol = COL_1;
      return True;
    }
   return False;
}

void addrtxc_table::PostBGMenu(int row, int column, XEvent *event)
{
  evm_multimenu *menu = get_menu();  // return menu object
  if ( menu )
    {
      switch ( column )
	{
	case 0: if ( row == 1) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	case 1: if ( row == 1 ) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	else if ( row > 2) menu->popup_menu ( 1, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	case 2: if ( row > 2) menu->popup_menu ( 2, (XButtonPressedEvent*) event );
	else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void addrtxc_table::menu_at1 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxc_table::menu_at1 (%d)", number );

  switch ( number )
    {
      case 2: /* cut */
          edit_cut( NULL, NULL, NULL );
          state->resync_size();
	  state->RedrawAll();
      break;
      case 3: /* copy */
          edit_copy(NULL, NULL, NULL);
      break;
      case 4: /*paste */
          edit_paste(NULL, NULL, NULL);
          state->resync_size();
	  state->RedrawAll();
      break;
    default:
      break;
    }
}

void addrtxc_table::menu_at2 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxc_table::menu_at2 (%d)", number );

  switch ( number )
    {
    case 2: // find   pins...
      set_addrtx_context ( state );
      if (addrtx_finder == NULL ) create_addrtx_box();
      XtManageChild ( addrtx_finder  );
      break;
    case 4: /* cut */
      edit_cut( NULL, NULL, NULL );
      state->resync_size();
      state->RedrawAll();
    break;
    case 5: /* copy */
      edit_copy(NULL, NULL, NULL);
    break;
    case 6: /*paste */
      edit_paste(NULL, NULL, NULL);
      state->resync_size();
      state->RedrawAll();
    break;

    default:
      break;
    }
}

void addrtxc_table::menu_at3 ( Widget widget, XtPointer client_data, XtPointer )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );

  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"addrtxc_table::menu_at3 (%d)", number );

  switch ( number )
    {
    case 2: // Show scramble dlog...
      set_addrtx_context ( state );
      doScramble( NULL, NULL, NULL );
      break;
    case 4: /* cut */
        edit_cut( NULL, NULL, NULL );
        state->resync_size();
        state->RedrawAll();
    break;
    case 5: /* copy */
        edit_copy(NULL, NULL, NULL);
    break;
    case 6: /*paste */
        edit_paste(NULL, NULL, NULL);
        state->resync_size();
        state->RedrawAll();
    break;
    default:
      break;
    }
}


int addrtxc_table::GetContext1() { return TAB_ADDR_TXR_CONTEXT; } // tab 3
int addrtxc_table::GetContext2() { return 2; } // sheet 2
int addrtxc_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}

// ######  #       ######  #    #           #####    ##    #####   #       ######
// #       #       #       ##  ##             #     #  #   #    #  #       #
// #####   #       #####   # ## #             #    #    #  #####   #       #####
// #       #       #       #    #             #    ######  #    #  #       #
// #       #       #       #    #             #    #    #  #    #  #       #
// #       ######  ######  #    # #######     #    #    #  #####   ######  ######
// flemy table ( log )

const int flemwidth[] = { 150, 200, 150, 200 };
const char *Log_Strings[] = {"Logical","Physical","AsDefined"};

flem_table::flem_table ( Widget table, Widget sb1 ,Widget sb2, Widget text, Gcm *xgcm )
  : base_table_state (table, xgcm)
{
  SetDimensions(2, 4);
  DisableResizeDragging( True, False ); // no row resize
  SetColMinWidths( flemwidth, True, 0, NCols(), True, True );

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 1 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "genData", (XtCallbackProc) menu_genData );

  local_menu->add_menu_entry( 0, XmTITLE  );        // General Data
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );    // Expr...

  m_cmdTextWidget = text; // save for hiding/showing formulabar

  resync_size();
  UpdateColumnWidths( -1,-1, False, False);
}

flem_table::~flem_table()
{
  local_object = NULL;
}

void flem_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[4];
    int colWidths[4];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 7; // reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .20); // "def. view heading",
    minWidths[1] = (int)(width * .20); // "def. view value",
    minWidths[2] = (int)(width * .30); // "Bit latency heading",
    minWidths[3] = (int)(width * .30); // "Bit latency value",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2] + minWidths[3]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[1] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 4);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}
void flem_table::resync_size()
{
  int obj_rows = 2;
  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}


Boolean flem_table::StoreCellText( int row, int col, const char *string, Boolean,
                                   SHUndoEvent *  )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }

  if ( local_object ) {
      char * there = FetchCellText(row, col, False, False);
      if (there) {
          if (strcmp(there, string) == 0) {
              delete [] there;
              return True; // no change, leave it alone!
          }
          delete [] there;
          there = NULL;
       }
  }

  Expr *exp = NULL;
  if ( col == COL_1 && row == ROW_0 ) // COLUMN_TYPE_GENDATA1
    {
      SharedMemory::lock shmLock;
      if (( string == NULL ) || ( string[0] == '\0' ))
        local_object->ClearTotalFails();
      else
        {
          exp =local_object->ObtainTotalFailsExpr ();
          if ( exp )
            exp->Change ( string);
        }
    }
  else if ( col == COL_1 && row == ROW_1 ) // default view
    {
      SharedMemory::lock shmLock;
      if (( string != NULL ) && ( string[0] != '\0' ))
        {
          if ( string[0] == 'L' || string[0] == 'l' )
            local_object->SetDefaultView (EVM_Logical);
          else if ( string[0] == 'P' || string[0] == 'p' )
            local_object->SetDefaultView (EVM_Physical);
          else if ( string[0] == 'A' || string[0] == 'a' )
            local_object->SetDefaultView (EVM_AsDefined);
          else local_object->SetDefaultView (EVM_Logical);
        }
    }
  else if ( col == COL_3 && row == ROW_0 ) // COLUMN_TYPE_GENDATA2
    {
      SharedMemory::lock shmLock;
      if (( string == NULL ) || ( string[0] == '\0' ))
        local_object->ClearDUTLatency();
      else
        {
          exp =local_object->ObtainDUTLatencyExpr();
          if ( exp )
            exp->Change ( string);
        }
    }
  return TRUE;
}

Boolean flem_table::FetchCellOverlap( int row, int col,
                                            int &toRow, int &toCol,
                                            int &obscuringRow, int &obscuringCol)
{
    if ( row == ROW_1 &&  col == COL_2 ) { // this is the location of the top left cell of the overlap...

      toRow = ROW_1; //  give it back the bottom right cell
      toCol = COL_3;
    }
    else if ( row == ROW_1 && col == COL_3 ) // these are the cells under the overlap
    {
      obscuringRow = ROW_1; // give it back the top left cell
      obscuringCol = COL_2;
      return True;
    }
   return False;
}
char *flem_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr; // its for the commandline or cell editting

  if ( row == ROW_0 && col == COL_0 ) return ( SHStrDup("Total Fails" ));
  if ( row == ROW_0 && col == COL_2 ) return ( SHStrDup("Bitmap Latency") );
  if ( row == ROW_1 && col == COL_0 ) return ( SHStrDup("Default View") );

  const Expr *exp = NULL;
  if (  row == ROW_0 && col == COL_1 ) // COLUMN_TYPE_GENDATA1
    {
      if ( local_object )
	{
	  SharedMemory::lock shmLock;
	  exp =local_object->GetTotalFailsExpr ();
	  if ( exp )
	    return (SHStrDup(  exp->DisplayCell((ev_ExprDisplayMode)dmode )) );
	}
    }
  else if ( row == ROW_0 && col == COL_3 ) // COLUMN_TYPE_GENDATA2
    {
      if ( local_object )
	{
	  SharedMemory::lock shmLock;
	  exp =local_object->GetDUTLatencyExpr();
	  if ( exp )
	    return (SHStrDup( exp->DisplayCell((ev_ExprDisplayMode)dmode )) );
	}
    }
  else if ( row == ROW_1 && col == COL_1 ) // default view
    {
      if ( local_object )
	{
	  SharedMemory::lock shmLock;
	  return (SHStrDup( EV_BitMapViewTypeToName( local_object->GetDefaultView()) ));
	}
    }
  return (SHStrDup((char*)NULL ));
}

void flem_table::examine_expr ( int row, int col ) // for double click & others
{
  SharedMemory::lock shmLock;
  if (local_object )
    {
      if ( row == ROW_0 && col == COL_1 )
	expr_expression ( local_object->GetTotalFailsExpr() );
      if ( row == ROW_0 && col == COL_3 )
	expr_expression ( local_object->GetDUTLatencyExpr() );
    }
}


void flem_table::PostBGMenu(int row, int column, XEvent *event)
{
  evm_multimenu *menu = get_menu();  // return menu object
  if ( menu )
    {
      switch ( column )
	{
	case 1:
	case 3:
	  if (row == 0 ) menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	  else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
  else
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void flem_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( row == ROW_0 && ( col == COL_0 || col == COL_2 ) )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( HEADING_COLOR ) );
    }
  if ( row == ROW_1 && col == COL_0  )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( HEADING_COLOR ) );
    }
  if ( row == ROW_1 && ( col == COL_2 || col == COL_3 ) )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }
  if ( row == ROW_1 && col == COL_1 )
    {
      style->changeBaseStyle(SH_STY_COMBO_BOX);
      style->changeChoiceList((const char**)Log_Strings,
                              sizeof(Log_Strings)/sizeof(char*),
                              False);
    }
}

void flem_table::menu_genData ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = -1, col= -1;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  flem_table *state = (flem_table *) evm_get_info_pointer ( widget );
  TR_DEBUG1( AXIS_TOOL,BIT_2,0,"flem_table::menu_genData(%d)", number );

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      state->EntryCell ( row, col );
    }
  else
    {
      row = -1;
      col = -1;
    }


  switch ( number )
    {
    case 2: // expr...
      {
	if ( state )
	  state->examine_expr (row, col);
      }
    break;
    default :
      break;
    }
}

int flem_table::GetContext1() { return TAB_FLEM_CONTEXT; } // tab 3
int flem_table::GetContext2() { return 1; } // sheet 1
int flem_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}


//  ####   ######   ####    #####   ####   #####
// #       #       #    #     #    #    #  #    #
//  ####   #####   #          #    #    #  #    #
//      #  #       #          #    #    #  #####
// #    #  #       #    #     #    #    #  #   #
//  ####   ######   ####      #     ####   #    #
// sectordefz
void sector_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  if ( local_object ) // do row check...
    {
      int obj_rows = 1;
      int ss_rows = NRows();
      SharedMemory::lock shmLock;
      obj_rows  = local_object->NumSectorDef()+1;
      int total_rows = obj_rows;

      if (total_rows > ss_rows)
	InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
      else if (ss_rows > total_rows)
	DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
    }
}

const char *seccol[] = { "Sector Number", "Row Size", "Col Size", "Set Origin", "Row Sectors", "Column Sectors"  };

sector_table::sector_table( Widget table,Widget sb1, Widget sb2, Widget text, Gcm *xgcm )
: base_table_state (table, xgcm)
{
  SetDimensions( 1, 6);
  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings( seccol );
  DisableResizeDragging( True, False ); // no row resize

  SetRowHeading( SH_HEADING_STRING_LIST ); // give us a blank

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  local_menu = new evm_multimenu ( table, 3 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "sector1", (XtCallbackProc)menu_at1 );
  local_menu->add_menu( 1, "sector2", (XtCallbackProc)menu_rowOp );

  local_menu->add_menu_entry( 0, XmTITLE  );        //  row/col size
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );  //cut
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );  //copy
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );  //paste

  local_menu->add_menu_entry( 1, XmTITLE  );        //  row/col size
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );  //insert row
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );  //delete row
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );  //cut
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );  //copy
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );  //paste

  m_cmdTextWidget = text; // save for hiding/showing formulabar
 }

sector_table::~sector_table() { local_object = NULL; }


void sector_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[6];
    int colWidths[6];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 6*3 + 22; //15; // reduce by the size of the scroll bar and borders
    minWidths[0] = (int)(width * .17); // "sector number",
    minWidths[1] = (int)(width * .10); // "row size",
    minWidths[2] = (int)(width * .10); // "col size",
    minWidths[3] = (int)(width * .21); // "set origin",
    minWidths[4] = (int)(width * .21); // "row sectors",
    minWidths[5] = (int)(width * .21); // "column sectors",


    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2] + minWidths[3] + minWidths[4] +
                          minWidths[5]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[3] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 6);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}


Boolean sector_table::StoreCellText( int row, int col, const char *string, Boolean,
                                     SHUndoEvent *  )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }
   int num = atoi(string);
   int old_value = -1;

   if ( local_object )
    {
      char * there = FetchCellText(row, col, False, False);
      if (there) {
          if (strcmp(there, string) == 0) {
              delete [] there;
              return True; // no change, leave it alone!
          }
          delete [] there;
          there = NULL;
      }
      SharedMemory::lock shmLock;
      EVM_SectorDef &sdef = local_object->ObtainSectorDef (row);

      switch ( col )
	{
	case 0: break;  // readonly
	case 1: sdef.SetRowSize( atoi(string) ); break;
	case 2: sdef.SetColSize( atoi(string) ); break;
	  //	case 3: sdef.SetNumSects ( atoi(string) ); break;
	case 3:
	  {
	    EVM_Coord &orgn = sdef.GetOrigin();
	    orgn.Set( string );
	  }
	break;
	case 4: sdef.SetNumRowSectors ( atoi(string) ); break;
	case 5: sdef.SetNumColSectors ( atoi(string) ); break;
	default: break;
	}
      resync_size();
    }
   RedrawAll(); // this really only needs to be done when a new row is added...
   return TRUE;
}

char *sector_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( local_object )
    {
      static char sbuf[1024];
      SharedMemory::lock shmLock;
      int nums = local_object->NumSectorDef(); // how many we got
      if ( row < nums )
	{
	  sbuf[0] = '\0';
	  const EVM_SectorDef *sdef = local_object->GetSectorDef (row);
	  if ( sdef )
	    {
	      switch ( col )
		{
		case 0: sprintf ( sbuf, "%d", sdef->GetSectorNumber() ); break;
		case 1: sprintf ( sbuf, "%d", sdef->GetRowSize() ); break;
		case 2: sprintf ( sbuf, "%d", sdef->GetColSize() ); break;
		  //	case 3: sprintf ( sbuf, "%d", sdef->GetNumSects() ); break;
		case 3:
		  {
		    EVM_Coord orgn = sdef->GetOrigin();
		    sprintf ( sbuf, "%s", orgn.Id() );
		  }
		break;
		case 4: sprintf ( sbuf, "%d", sdef->GetNumRowSectors () ); break;
		case 5: sprintf ( sbuf, "%d", sdef->GetNumColSectors () ); break;
		default: break;
		}
	      return (SHStrDup( (char*)sbuf) );
	    }
	}
    }
  return ( SHStrDup((char*) NULL));
}

void sector_table::FetchCellStyle( int row, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;

  int obj_rows = 0;
   SharedMemory::lock shmLock;
  if (local_object) obj_rows = local_object->NumSectorDef() + 1;
  if ( col == COL_0 || row > obj_rows )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }
}

void sector_table::resync_size()
{
  int obj_rows = 0, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      obj_rows = local_object->NumSectorDef();
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows + 1;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void sector_table::PostBGMenu(int, int column, XEvent *event)
{
  evm_multimenu * menu = get_menu();  // return menu object

  int nn = HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      column = -1;  // give us the row operation menu
    }
  if ( menu )
    {
      switch ( column )
	{
	case -1:
            menu->popup_menu ( 1, (XButtonPressedEvent*) event );
	  break;
	case 1:
	case 2:
        case 3:
	case 4:
	case 5:
            menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	  break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void sector_table::menu_at1 ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = -1, col = -1;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;
  char *got = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      state->EntryCell ( row, col );
    }

  TR_DEBUG1( AXIS_TOOL,BIT_2,0," sector_table::menu_at1(%d)", number );

  memory = state->get_object();
  if (memory == NULL) {
      return;
  }
  switch ( number )
    {
      case 2: /* cut */
          edit_cut( NULL, NULL, NULL );
          memory->UpdateDefNumbers();
	  state->RedrawAll();
      break;
      case 3: /* copy */
          edit_copy(NULL, NULL, NULL);
          memory->UpdateDefNumbers();
	  state->RedrawAll();
      break;
      case 4: /*paste */
          edit_paste(NULL, NULL, NULL);
          memory->UpdateDefNumbers();
	  state->RedrawAll();
      break;

    default:
      break;
    }
}

void sector_table::ProcessInsertRows(int nInserted, int atRow)
{
    EV_MemoryDescriptor *memory = get_object();

    if (memory) {
        SharedMemory::lock shmLock;
        for (int rr = atRow; rr < atRow+nInserted; rr++) {
            memory->InsertSectorDef (atRow);
        }
        memory->UpdateDefNumbers();
    }
}
void sector_table::ProcessDeleteRows(int nDeleted, int fromRow)
{
    EV_MemoryDescriptor *memory = get_object();

    if (memory) {
        SharedMemory::lock shmLock;
        for (int rr = fromRow; rr < fromRow+nDeleted; rr++) {
            memory->DeleteSectorDef (fromRow);
        }
        memory->UpdateDefNumbers();
    }
}
void sector_table::menu_rowOp ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = -1, col = -1;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;
  char *got = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
      tr++;
    }
  else return;

  TR_DEBUG1( AXIS_TOOL,BIT_2,0," sector_table::menu_rowOp(%d)", number );

  memory = state->get_object();
  if (memory == NULL) {
      return;
  }
  switch ( number )
    {
    case 2:  // insert row
          state->InsertRows( tr - row, row, True, SharedUndoList.GetUndoGroupID(),
                             "Insert Row(s)", True );
          state->resync_size();
	  state->RedrawAll();
       break;
    case 3:   // delete row
          state->DeleteRows( tr - row, row, True, SharedUndoList.GetUndoGroupID(),
                             "Delete Row(s)", True );
          state->resync_size();
	  state->RedrawAll();
       break;

      case 5: /* cut */
          edit_cut( NULL, NULL, NULL );
          memory->UpdateDefNumbers();
          state->resync_size();
	  state->RedrawAll();
      break;
      case 6: /* copy */
          edit_copy(NULL, NULL, NULL);
          memory->UpdateDefNumbers();
          state->resync_size();
	  state->RedrawAll();
      break;
      case 7: /*paste */
          edit_paste(NULL, NULL, NULL);
          memory->UpdateDefNumbers();
          state->resync_size();
	  state->RedrawAll();
      break;
    default:
      break;
    }
}


int sector_table::GetContext1() { return TAB_SECTOR_CONTEXT; } // tab 4
int sector_table::GetContext2() { return 1; } // sheet 1
int sector_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if (pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}


// #####   ######  #####   #    #  #    #  #####     ##    #    #   #####
// #    #  #       #    #  #    #  ##   #  #    #   #  #   ##   #     #
// #    #  #####   #    #  #    #  # #  #  #    #  #    #  # #  #     #
// #####   #       #    #  #    #  #  # #  #    #  ######  #  # #     #
// #   #   #       #    #  #    #  #   ##  #    #  #    #  #   ##     #
// #    #  ######  #####    ####   #    #  #####   #    #  #    #     #
// redundant
void redundancy_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
  if ( local_object ) // do row check...
    {
      int obj_rows = 1;
      int ss_rows = NRows();

      SharedMemory::lock shmLock;
      obj_rows = local_object->NumRedundancyDef ()+ 1;
      int total_rows = obj_rows;
      if (total_rows > ss_rows)
	InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
      else if (ss_rows > total_rows)
	DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning

      EVM_set_option ( repair_omb, (int)local_object->GetRepairSolution() );
      EVM_set_option ( repair_ref, (int)local_object->GetSolutionRef () );
    }
}


const char* redcol[] = { "Element", "Row Size", "Col Size", "Top Left", "Bottom Right",
		      "Repair Row Modulo", "Repair Column Modulo", "Repair Display" };

redundancy_table::redundancy_table( Widget table,Widget sb1, Widget sb2,
				    Widget text, Widget omb, Widget romb, Gcm *xgcm )
  : base_table_state (table, xgcm), m_choices(NULL)
{
  int ii = 0;
  SetDimensions( 1, 8);
  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings( redcol );
  DisableResizeDragging( True, False ); // no row resize

  SetRowHeading( SH_HEADING_STRING_LIST ); // give us a blank

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  int children = 0;
  Widget menu, *kids = NULL;

  repair_omb = omb;
  XtVaGetValues ( repair_omb, XmNsubMenuId, &menu, NULL );
  XtVaSetValues ( menu, XmNuserData,(XtPointer)this, NULL );  // encode this
  XtVaGetValues ( menu, XmNchildren, &kids, XmNnumChildren, &children, NULL );
  for ( ii=0; ii<children; ii++ )
    if ( kids[ii] ) {
        XtAddCallback ( kids[ii], XmNactivateCallback, (XtCallbackProc) change_repair_solution, reinterpret_cast<XtPointer>(ii));
    }

  repair_ref = romb;
  XtVaGetValues ( repair_ref, XmNsubMenuId, &menu, NULL );
  XtVaSetValues ( menu, XmNuserData,(XtPointer)this, NULL );  // encode this
  XtVaGetValues ( menu, XmNchildren, &kids, XmNnumChildren, &children, NULL );
  for ( ii=0; ii<children; ii++ )
    if ( kids[ii] ){
        XtAddCallback ( kids[ii], XmNactivateCallback, (XtCallbackProc) change_repair_ref, reinterpret_cast<XtPointer>(ii));
    }

  local_menu = new evm_multimenu ( table, 3 );
  local_menu->set_info_pointer ( (XtPointer)this );
  local_menu->add_menu( 0, "redun1", (XtCallbackProc)menu_at1 );
  local_menu->add_menu( 1, "redun2", (XtCallbackProc)menu_rowOp );

  local_menu->add_menu_entry( 0, XmTITLE  );        //  r/c size
  local_menu->add_menu_entry( 0, XmSEPARATOR );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );
  local_menu->add_menu_entry( 0, XmPUSHBUTTON );

  local_menu->add_menu_entry( 1, XmTITLE  );        //  r/c size
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmSEPARATOR );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );
  local_menu->add_menu_entry( 1, XmPUSHBUTTON );

  m_cmdTextWidget = text; // save for hiding/showing formulabar
}

redundancy_table::~redundancy_table() { local_object = NULL; }

/*
 * FUNCTION:   GenerateChoices
 * PURPOSE:    Hides Spreadsheet's GenerateChoices. Called before popping up a
 *             combo box menu or spinning a spin box, to create or modify the
 *             menu or spin choices.
 */
void redundancy_table::GenerateChoices( int, int col, SHStyleData *style )
{
    if ( col == COL_7 && style && local_object) {

       int ii = 0;
       if (m_choices) {
           // delete our copy as the style has made its own copy
           for ( ii = 0; ii < EVM_NumSolutionDisplay; ii++ ) {
               if (m_choices[ii]) delete [] m_choices[ii];
               m_choices[ii] = NULL;
           }
           delete [] m_choices;
           m_choices = NULL;
       }
       m_choices = new char*[EVM_NumSolutionDisplay];
       if ( m_choices ) {

           // fill in the list
           for ( ii = 0; ii < EVM_NumSolutionDisplay; ii++ ) {
               m_choices[ii] = SHStrDup( EV_NS( EVM_SolutionDisplayToName ((EVM_SolutionDisplay )ii)));
           }

           // set the list
           style->changeChoiceList( (const char**)m_choices, EVM_NumSolutionDisplay,
                                    False );
       }
    }
}
void redundancy_table::UpdateColumnWidths( int begin, int end,
                                         Boolean suppressRedraw,
                                         Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[8];
    int colWidths[8];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 8*3 + 22; //15; // reduce by the size of the scroll bar
                                          // and the borders
    minWidths[0] = (int)(width * .07); // "element",
    minWidths[1] = (int)(width * .08); // "row size",
    minWidths[2] = (int)(width * .08); // "col size",
    minWidths[3] = (int)(width * .11); // "top left",
    minWidths[4] = (int)(width * .11); // "bottom right",
    minWidths[5] = (int)(width * .19); // "repair row modulo",
    minWidths[6] = (int)(width * .19); // "repair column modulo",
    minWidths[7] = (int)(width * .14); // "repair display",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2] + minWidths[3] + minWidths[4] +
                          minWidths[5] + minWidths[6] + minWidths[7]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[7] += remainder;

    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 8);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}


void redundancy_table::ProcessInsertRows(int nInserted, int atRow)
{
    EV_MemoryDescriptor *memory = get_object();

    if (memory) {
        SharedMemory::lock shmLock;
        for (int rr = atRow; rr < atRow+nInserted; rr++) {
            memory->InsertRedundancyDef (atRow);
        }
    }
}
void redundancy_table::ProcessDeleteRows(int nDeleted, int fromRow)
{
    EV_MemoryDescriptor *memory = get_object();

    if (memory) {
        SharedMemory::lock shmLock;
        for (int rr = fromRow; rr < fromRow+nDeleted; rr++) {
            memory->DeleteRedundancyDef (fromRow);
        }
    }
}


Boolean redundancy_table::StoreCellText( int row, int col, const char *string, Boolean,
                                         SHUndoEvent *  )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }
   int num = -1;
   int old_value = -1;

   if ( local_object )
    {
       char * there = FetchCellText(row, col, False, False);
       if (there) {
           if (strcmp(there, string) == 0) {
               delete [] there;
               return True; // no change, leave it alone!
           }
           delete [] there;
           there = NULL;
       }
      SharedMemory::lock shmLock;
      EVM_RedundancyDef &deaf = local_object->ObtainRedundancyDef  (row);

      switch ( col )
	{
	case 0: break;  // readonly
	case 1: deaf.SetRowSize( atoi(string) ); break;
	case 2: deaf.SetColSize( atoi(string) ); break;
	case 3:
	  {
	    EVM_Coord &orgnt = deaf.GetTopLeft ();
	    orgnt.Set( string );
	  }
	break;
	case 4:
	  {
	    EVM_Coord &orgnb = deaf.GetBotRight ();
	    orgnb.Set( string );
	  }
	break;
	case 5:  // Repair Row Modulo
	  {
	    EVM_Coord &orgnr = deaf.GetRepairMod ();
	    orgnr.SetRow( (unsigned32)atoi( string ));
	  }
	break;
	case 6:  // Repair Col Modulo
	  {
	    EVM_Coord &orgnr = deaf.GetRepairMod ();
	    orgnr.SetCol( (unsigned32)atoi(string) );
	  }
	break;
	case 7:  // Repair display
	  {
	    int nn, didit = False;
	    for ( nn=(int)EVM_BothPoints; nn<(int)EVM_NumSolutionDisplay; nn++ )
	      {
		if ( strcasecmp ( string, EVM_SolutionDisplayToName ((EVM_SolutionDisplay)nn) ) == 0 )
		  {
		    deaf.SetSolutionDisplay ( (EVM_SolutionDisplay)nn );
		    didit= True;
		  }
	      }
	    if ( didit == False ) deaf.SetSolutionDisplay ( EVM_BothPoints ); // fallback
	  }
	break;
	default: break;
	}
      // row check
      int obj_rows = local_object->NumRedundancyDef() + 1;
      if ( obj_rows > NRows())
        {
          InsertRows( obj_rows-NRows(), 0, False );
        }
      resync_size();
    }
   RedrawAll(); // this really only needs to be done when a new row is added...
   return TRUE;
}

char *redundancy_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  /*int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr;*/ // its for the commandline or cell editting

  if ( local_object )
    {
      SharedMemory::lock shmLock;
      static char dbuf[1024];
      int numd = local_object->NumRedundancyDef();
      dbuf[0] = '\0';
      if ( row < numd )
	{
	  const EVM_RedundancyDef *deaf =local_object-> GetRedundancyDef (row);
	  if ( deaf )
	    {
	      switch ( col )
		{
		case 0: sprintf ( dbuf, "%d", deaf->GetElementNumber() ); break;
		case 1: sprintf ( dbuf, "%d", deaf->GetRowSize () ); break;
		case 2: sprintf ( dbuf, "%d", deaf->GetColSize () ); break;
		case 3:
		  {
		    EVM_Coord orgnt = deaf->GetTopLeft ();
		    sprintf ( dbuf, "%s", orgnt.Id() );
		  }
		break;
		case 4:
		  {
		    EVM_Coord orgnb = deaf->GetBotRight ();
		    sprintf ( dbuf, "%s", orgnb.Id() );
		  }
		break;
		case 5: // Repair Row Modulo
		  {
		    EVM_Coord orgnr = deaf->GetRepairMod ();
		    sprintf ( dbuf, "%d", orgnr.GetRow() );
		  }
		break;
		case 6: // Repair Col Modulo
		  {
		    EVM_Coord orgnr = deaf->GetRepairMod ();
		    sprintf ( dbuf, "%d", orgnr.GetCol() );
		  }
		break;
		case 7: // repair display
		  sprintf ( dbuf, "%s", EVM_SolutionDisplayToName ( deaf->GetSolutionDisplay()) );
		  break;
		default: break;
		}
	    }
	  return ( SHStrDup((char*)dbuf) );
	}
    }
  return ( SHStrDup((char*) NULL));
}

void redundancy_table::resync_size()
{
  int obj_rows = 0, obj_cols = 1;

  if ( local_object ) // decode objects new extents here
    {
      SharedMemory::lock shmLock;
      obj_rows = local_object->NumRedundancyDef();
    }

  int ss_rows = NRows();    // get the number of rows currently in the spreadsheet

  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the
  // new item entry row.
  int total_rows = obj_rows + 1;

  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
  }
}

void redundancy_table::FetchCellStyle( int, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }

  if ( col == COL_7) {
    style->changeBaseStyle(SH_STY_COMBO_BOX);
  }
}

void redundancy_table::PostBGMenu(int, int column, XEvent *event)
{
  evm_multimenu *menu = get_menu();  // return menu object

  int nn = HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      column = -1;  // give us the row operation menu
    }
  if ( menu )
    {
      switch ( column )
	{
	case -1:  menu->popup_menu ( 1, (XButtonPressedEvent*) event );
	  break;
	case 1:
	case 2: menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	case 3:
	case 4:  menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	case 5:
	case 6:  menu->popup_menu ( 0, (XButtonPressedEvent*) event );
	  break;
	default: menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*) event );
	  break;
	}
    }
}

void redundancy_table::change_repair_solution ( Widget wid, XtPointer number, XtPointer )
{
  XtPointer pointer = NULL;
  Widget paren = XtParent(wid);
  intptr_t which = reinterpret_cast<intptr_t>(number); // 32_to_64_porting
  TR_DEBUG1( AXIS_TOOL,BIT_2,0," redundancy_table:: change_repair_solution (%d)", which  );
  XtVaGetValues ( paren, XmNuserData, &pointer, NULL );
  redundancy_table *state = (redundancy_table *) pointer;
  if ( state)
    {
      EV_MemoryDescriptor *memory = state->get_object();
      if ( memory )
	{
	  SharedMemory::lock shmLock;
	   memory->SetRepairSolution((EVM_RepairSolution)which );
	}
    }
}

void redundancy_table::change_repair_ref ( Widget wid, XtPointer number, XtPointer )
{
  XtPointer pointer = NULL;
  Widget paren = XtParent(wid);
  intptr_t which = reinterpret_cast<intptr_t>(number); // 32_to_64_porting
  TR_DEBUG1( AXIS_TOOL,BIT_2,0," redundancy_table:: change_repair_ref (%d)", which  );
  XtVaGetValues ( paren, XmNuserData, &pointer, NULL );
  redundancy_table *state = (redundancy_table *) pointer;
  if ( state)
    {
      EV_MemoryDescriptor *memory = state->get_object();
      if ( memory )
	{
	  SharedMemory::lock shmLock;
	   memory->SetSolutionRef ((EVM_SolutionRef )which );
	}
    }
}

void redundancy_table::menu_at1 ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = -1, col = -1;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;
  char *got = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      state->EntryCell ( row, col );
    }

  TR_DEBUG1( AXIS_TOOL,BIT_2,0," redundancy_table::menu_at1(%d)", number );

  memory = state->get_object();
  if (memory == NULL) {
      return;
  }
  switch ( number )
    {
      case 2: /* cut */
          edit_cut( NULL, NULL, NULL );
	  state->RedrawAll();
      break;
      case 3: /* copy */
          edit_copy(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
      case 4: /*paste */
          edit_paste(NULL, NULL, NULL);
	  state->RedrawAll();
      break;

    default:
      break;
    }
}

void redundancy_table::menu_rowOp ( Widget widget, XtPointer client_data, XtPointer )
{
  int row = -1, col = -1;
  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  base_table_state *state = (base_table_state*) evm_get_info_pointer ( widget );
  EV_MemoryDescriptor *memory = NULL;
  char *got = NULL;

  int tr=0, tc=0;
  int nn = state->HasSelection();
  if ( nn == SH_ROW_SELECTION )
    {
      state->SelectedCells( row, col, tr, tc);
      tr++;
    }
  else return;

  memory = state->get_object();
  if ( memory == NULL ) return;

  TR_DEBUG1( AXIS_TOOL,BIT_2,0," redundancy_table::menu_rowOp(%d)", number );

  switch ( number )
    {
    case 2:  // insert row
          state->InsertRows( tr - row, row, True, SharedUndoList.GetUndoGroupID(),
                             "Insert Row(s)", True );
          state->resync_size();
	  state->RedrawAll();
       break;
    case 3:   // delete row
          state->DeleteRows( tr - row, row, True, SharedUndoList.GetUndoGroupID(),
                             "Delete Row(s)", True );
          state->resync_size();
	  state->RedrawAll();
       break;

      case 5: /* cut */
          edit_cut( NULL, NULL, NULL );
	  state->RedrawAll();
      break;
      case 6: /* copy */
          edit_copy(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
      case 7: /*paste */
          edit_paste(NULL, NULL, NULL);
	  state->RedrawAll();
      break;
    default:
      break;
    }
}


int redundancy_table::GetContext1() { return TAB_REDUNDANCY_CONTEXT; } // tab 5
int redundancy_table::GetContext2() { return 1; } // sheet 1
int redundancy_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      // get what tabe were currently on.
      int pagex = tman->selected_tab(); // 0 based tab index

      // if were already at the right page, just return
      if ( pagex == uox->GetContextInfo1() )
	{
	  return 0;
	}
      else // need to turn to the right page
	{
	   tman->select_tab(uox->GetContextInfo1());
	  XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
	}
    }
  return 0; // let the operation continue
}

//   ##    #        ####    ####   #    #  #    #  #####
//  #  #   #       #    #  #    #  #   #   #    #  #    #
// #    #  #       #    #  #    #  ####    #    #  #    #
// ######  #       #    #  #    #  #  #    #    #  #####
// #    #  #       #    #  #    #  #   #   #    #  #
// #    #  ######   ####    ####   #    #   ####   #


void lookup_table::set_object ( EV_MemoryDescriptor *memex )
{
  local_object = memex;
}

const char *lookcol[] = { "Index", "X Address", "Y Address"  };

lookup_table::lookup_table( Widget table,Widget sb1, Widget sb2, Widget text, Widget dia, Gcm *xgcm )
  : base_table_state (table, xgcm),
    mydialog (dia)
{
  SetDimensions( 20, 3);  // static size
  SetColHeading(SH_HEADING_STRING_LIST);
  SetColHeadings( lookcol );
  DisableResizeDragging( True, False ); // no row resize

  XtVaSetValues ( table, spreadsheetNinterface, this, NULL );
  XtVaSetValues ( table, spreadsheetNhScrollBar, sb1, NULL );
  XtVaSetValues ( table, spreadsheetNvScrollBar, sb2, NULL );
  XtVaSetValues ( table, spreadsheetNtextEntryWidget, text, NULL );

  XtAddCallback ( table, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

  m_cmdTextWidget = text; // save for hiding/showing formulabar
 }

lookup_table::~lookup_table() { local_object = NULL;  }


void lookup_table::UpdateColumnWidths( int begin, int end,
                                     Boolean suppressRedraw,
                                     Boolean overrideUser )
{
   // this sheet stays the same size, always.
    int minWidths[3];
    int colWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width,  NULL );

    width -= SCROLL_BAR_WIDTH + 22; //15;// reduce by the size of the scroll bar
    minWidths[0] = (int)(width * .20); // "index",
    minWidths[1] = (int)(width * .40); // "X Address",
    minWidths[2] = (int)(width * .40); // "Y Address",

    // finish this off. To make the columns fit snuggly in the ss widget,
    // we need to determine what remainder exists and update which ever of the
    // columns we'll dump the extra into.
    int remainder = 0;
    remainder =  width - (minWidths[0] + minWidths[1] + minWidths[2]);
    if (remainder < 0) {
        remainder = 0;
    }
    minWidths[2] += remainder;
    // update what we need to
    if (begin >= 0 && begin < NCols() && end >= 0 && end < NCols()) {
        GetColWidths( colWidths, 0, 3);
        for (/*begin*/; begin < end; begin++) {
            minWidths[begin] = colWidths[begin];
        }
    }
    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

Boolean lookup_table::StoreCellText( int row, int col, const char *string, Boolean,
                                     SHUndoEvent * )
{
  if ( local_object == NULL )
    {
      set_message_text ( "Create or Load an object to continue." );
      XBell(XtDisplay(main_window), 0);
      return TRUE;
    }

  if ( local_object )
    {

      char * there = FetchCellText(row, col, False, False);
      if (there) {
          if (strcmp(there, string) == 0) {
              delete [] there;
              return True; // no change, leave it alone!
          }
          delete [] there;
          there = NULL;
      }
      SharedMemory::lock shmLock;
      Expr *setit = NULL;
      EVMD_ADDRESS_TYPE addr = EVMD_XADDR;
      if ( col == COL_1 ) addr = EVMD_XADDR;
      if ( col == COL_2 ) addr = EVMD_YADDR;
      setit = local_object->ObtainAddressLookup ( addr, row+AL_OFFSET );
      if (setit ) {

          if (string == NULL || string[0] == '\0') {
              setit ->SetOutputExpr();
          }
          setit->Change (string);
      }

      resync_size();
      RedrawAll();
    }
  return TRUE;
}

char *lookup_table::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  int dmode = get_display_mode ();
  if ( useValue == True ) dmode = get_display_mode (); // normal cell display
  else dmode = (int)ev_ShowExpr; // its for the commandline or cell editting

  static char numberx[20];
  const Expr *getit = NULL;
  int rows = -1;

  if ( col == COL_0 )
    {
      sprintf ( numberx, "mem_alg%d", row + AL_OFFSET );
      return ( SHStrDup((char*)numberx ));
    }

  if ( local_object )
    {
      SharedMemory::lock shmLock;
      EVMD_ADDRESS_TYPE addr = EVMD_XADDR;
      rows = local_object->NumAddressLookup ();
      if ( row < rows )
	{
	  if ( col == COL_1 ) addr = EVMD_XADDR;
	  if ( col == COL_2 ) addr = EVMD_YADDR;
	  getit = local_object->GetAddressLookup ( addr, row+AL_OFFSET );
	  if ( getit )
	    {
	      return ( SHStrDup( getit->DisplayCell( (ev_ExprDisplayMode)dmode )) );
	    }
	}
    }
  return ( SHStrDup((char*) NULL));
}

void lookup_table::FetchCellStyle( int, int col, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;
  if ( col == COL_0 )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground( local_gcm->get_color( RO_COLOR ) );
    }
}

void lookup_table::PostBGMenu(int, int, XEvent *)
{
  XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}


int lookup_table::GetContext1() { return LOOKUP_DLOG_SHEET_CONTEXT; } // dialog box ... 6
int lookup_table::GetContext2() { return 1; } // sheet 1
int lookup_table::CustomUndoPreApply( UndoOperation *uox ) // setup app context for undo 8-17-04 VG
{
  if (uox )
    {
      if ( !XtIsManaged (mydialog) ) // is the dialog box managed ? and popped ?
	XtManageChild (mydialog);
      else
	UnisonRaiseDialog (XtDisplay (mydialog), XtWindow (XtParent (mydialog)));

      XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT);
    }
  return 0; // let the operation continue
}









