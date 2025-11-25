////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 2-28-94 VG
// 2-8-2000 EH add scope frame


#define MENU_PINGROUP    0
#define MENU_DISPLAY     1
#define MENU_START_STOP  2
#define MENU_RESOLUTION  3
#define MENU_LEVELS      4
#define MENU_DATALOG     5
#define MENU_ONCONTINUOUS 6
// For scope frame's Hi Lo levels
#define MENU_HLLEVELS      1
#define MENU_INDEX      2
 
#define GCM_TEXT_COLOR 2
#define GCM_BORDER_COLOR 3
#define GCM_RO_COLOR 4
#define GCM_CELLSEL_COLOR 5

#define NUM_CAP_COLS 7

#ifndef _evm_noname_hxx_
#include  <evm_noname.hxx>  // added 8-6-93 VG
#endif
#include <evm_fast_help.hxx> // 100195 05-23-2005 MEM

#ifndef _wfcap_matrix_hxx_
#include <wfcap_matrix.hxx>
#endif
#include <Xm/Text.h>


// CONSTANT DECLARATION *******************************************************

// MODULE DATA STRUCTURES DECLARATIONS ****************************************
#include "globalWid.hxx"

// GLOBAL DECLARATIONS ********************************************************
extern UndoList SharedUndoList;
extern char *UnknownNewObjectString;
extern evm_toolbar *Toolbarx; // digital tool's toolbar
extern pm_cache *Tb_icons; // tool bar icons...
extern Widget BackButton;
extern Widget ForwardButton;
extern Widget ActiveObject;
extern Widget ValueMenu;
extern Widget UndoButton;
extern Widget RedoButton;
extern Widget TimeReportText;

extern Widget suStartText;   //setup vars 10-21-02 VG
extern Widget suStopText;
extern Widget suResolutionText;
extern Widget suStepsText;
// 100195 05-20-2005 MEM
extern fast_help * fhelp;

void establish_capture_context ( char *new_name ); // in capture_support.cxx
extern Pixmap tt_find_icon( char * );  // To be removed
extern void set_watch_cursor();
void UpdateStatus(const char *msg);
extern enum ev_ExprDisplayMode ExprMode;
extern char pin_paste[4095];  // 4-16-94 VG
extern pm_cache *pmcache;
extern EV_Comm *spec_comm; 
extern EV_Comm *expr_comm;  
extern EV_Comm *dt_comm;  
extern EV_Comm *testtool_comm;
extern UndoList SharedUndoList;
extern Widget pin_finder, uflow_finder, fcall_finder, dlog_finder, mainWindow;
void label_builder_ok ( Widget, XtPointer, XmAnyCallbackStruct * );
void create_label_builder_ui( Widget parent, const char *string, int column ); // in LabelBuilder.cxx 
void manage_findparam_resolution( Expr * expr );
void got_capture_fcall( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void got_capture_datalog( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern evm_noname *datalog_holder;
void manage_findparam_levels ( Expr * expr );
void got_pins (Widget, XtPointer, XtPointer call );
extern Pixel ro_pixel; // for spreadsheet 9-18-02 VG
void show_wfdatalog_editor ( Widget, XtPointer, XtPointer );
extern void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer );


#if 0

wcbgo:: wcbgo( COORD *system, Gcm *GCm ) : bgo_frame ( system, GCm  )
{
   setType ( BGO_FRAME_TYPE + 244 );
   setFont ( GCM_FONT_1 );
   setColors ( 11, 3 );
}

#endif



//   ####   ######   #####  #    #  #####   #        ####    ####     ##    #
//  #       #          #    #    #  #    #  #       #    #  #    #   #  #   #
//   ####   #####      #    #    #  #    #  #       #    #  #       #    #  #
//       #  #          #    #    #  #####   #       #    #  #       ######  #
//  #    #  #          #    #    #  #       #       #    #  #    #  #    #  #
//   ####   ######     #     ####   #       ######   ####    ####   #    #  ######

const char *merge_values[] = {
  "D+C", // EVW_Merge_DriveCompare
  "D+R", // EVW_Merge_DriveResponse
  "C+R", // EVW_Merge_CompareResponse
  "All", // EVW_Merge_All
  "None" // EVW_Merge_Unmerged
};

const char *merge_string ( evW_Merge_Type value )
{
  if ( value == EVW_Merge_DriveCompare ) return merge_values[0];
  else if ( value == EVW_Merge_DriveResponse ) return merge_values[1];
  else if ( value == EVW_Merge_CompareResponse ) return merge_values[2];
  else if ( value == EVW_Merge_All ) return merge_values[3];
  else if ( value == EVW_Merge_Unmerged ) return merge_values[4];
  else return "?";
}

const char *setup_headings[] = {
    "Enable",
    "Pins",
    "Bus",
    "Merge", // "Merge Streams",
    "Drive",
    "Size",
    "Response",
    "Size",
    "VOH",
    "VOL",
    "Scope",
    "Size",
    "Hi Level",
    "Lo Level"
};
 
const char *size_choices[] = {"0",  "1",  "2",  "3", 
			      "4",  "5",  "6",  "7", 
			      "8",  "9",  "10", "11",
			      "12", "13", "14", "15" };

#define TOGGLE_WIDTH 20
#define COMBO_WIDTH  33
#define TEXT_WIDTH   120

SetupLocalPage::SetupLocalPage ( Arg args[], Cardinal ac, Widget sheet, Widget cmd )
  : SpreadsheetInterface(), m_Column_Headings(NULL), m_cmdTextWidget(cmd),
    m_menu_control(NULL), m_expression_display(1), 
    m_object(NULL), m_min_col_width (TEXT_WIDTH)
{
  editorInit( setup_headings, 1, sizeof(setup_headings)/sizeof(char*) );
    
  XtSetValues ( sheet, args, ac );
  XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );
  
  //   Dimension width = 0;  
  // determine the size of the sheet. That will be our initial column size
  // if this is too big or we have more than one column, then we'll update it
  // later when we know more. Of course, this measurement is in pixels.
  //   XtVaGetValues ( sheet, XmNwidth, &width,  NULL );
  
  m_min_col_width = TEXT_WIDTH;
  int minWidths[] = {
    TOGGLE_WIDTH, // SLC_ENABLE 
    TEXT_WIDTH,   // SLC_PINS,
    TOGGLE_WIDTH, // SLC_BUS,
    COMBO_WIDTH+10,  // SLC_MERGE,
    TOGGLE_WIDTH, // SLC_DRIVE,
    COMBO_WIDTH,  // SLC_DSIZE,
    TOGGLE_WIDTH, // SLC_RESP,
    COMBO_WIDTH,  // SLC_RSIZE,
    TEXT_WIDTH,   // SLC_RVOH,
    TEXT_WIDTH,   // SLC_RVOL,
    TOGGLE_WIDTH, // SLC_SCOPE,
    COMBO_WIDTH,  // SLC_SSIZE,
    TEXT_WIDTH,   // SLC_SHI,
    TEXT_WIDTH    // SLC_SLO,
  };
  
  // set the first column to a specific width and do not allow the user
  // to change it. This provides our row operation access!
  SetColMinWidths(minWidths, True, 0, sizeof(setup_headings)/sizeof(char*), True, True);
  
  SetUndoList(&SharedUndoList);
}

SetupLocalPage::~SetupLocalPage() // destructor, dump data, pointers you've allocated.
{
  delete [] m_Column_Headings;
  delete m_menu_control;
  m_object = NULL;
}

void SetupLocalPage::editorInit( const char **headings, int rows, int cols )
{
  int nn = 0;
  SetDimensions( rows, cols );
  SetRowHeading( SH_NO_HEADING );
  if(headings) 
    {
      m_Column_Headings = new char*[cols + 1];
      for(nn = 0; nn < cols; nn++) 
	{
	  m_Column_Headings[nn] = SHStrDup(headings[nn]);
	}
      m_Column_Headings[cols] = NULL; // null terimated array of strings
      SetColHeading(SH_HEADING_STRING_LIST);
      SetColHeadings((const char **)m_Column_Headings);
    }
  else 
    {
      SetColHeading( SH_NO_HEADING );
    }
}

void SetupLocalPage::resync_size()
{
  int obj_rows = 1, obj_cols = 1, zrows = 0;    
  
  // take flatten into account, please.
  obj_rows = NumRows();
  
  int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
  
  // The total number of spreadsheet rows that we need is dependent upon
  // the number of rows in the object and the last row  that we use as the 
  // new item entry row.
  int total_rows = obj_rows + 1; 
  
  if ( total_rows < 1 ) total_rows = 1;
  
  // decide whether to shorten or lengthen our spreadsheet presentation
  // we have more rows than are visible than in the spreadsheet, so             
  // add more rows to the spreadsheet
  if (total_rows > ss_rows) {
    InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
  }
  // we have less visible rows than the number in the spreadsheet, so             
  // reduce the number of rows in the spreadsheet
  else if (ss_rows > total_rows) {
    DeleteRows(ss_rows - total_rows, 0, False ); // remove them from
    // the beginning
  }
}

int SetupLocalPage::NumRows()
{
  int row = -1;
  const EVW_WFCapture *cobj = get_const_object();
  if ( cobj )
    {
      SharedMemory::lock shmLock;
      row = cobj->NumRows();  
    }
  return row;
}

EVW_WFCapture *SetupLocalPage::get_object()
{
  return m_object;
}

const EVW_WFCapture *SetupLocalPage::get_const_object()
{
  return (const EVW_WFCapture *)m_object;
} 

char *SetupLocalPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  Expr *expr = NULL;    
  const char *str = NULL;
  char nbuff[16];
  const EVW_WFCapture *cobj = get_const_object();
  
  if ( cobj == NULL ) return SHStrDup( "" );
  SharedMemory::lock shmLock;

  if ( row >= 0 && row < NumRows() )
    {
      if ( col == SLC_ENABLE )
	{
	  if ( cobj->GetRowEnable(row)) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}
      if ( col == SLC_PINS )
	{
	  expr = cobj->GetPins (row);
	}
      if ( col == SLC_BUS )
	{
	  if ( cobj->GetBusEnable (row)) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}
      if ( col == SLC_MERGE )
	{
	  return SHStrDup( merge_string (cobj->GetMergeRows (row)) ); // p1 11-12-02 VG
	}
      if ( col == SLC_DRIVE )
	{
	  if ( cobj->GetDriveEnable(row)) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}
      if ( col == SLC_DSIZE )
	{
	  sprintf ( nbuff, "%d", cobj->GetDriveRowSize(row) );
	  return SHStrDup( nbuff );
	}
	if ( col == SLC_RESP )
	  {
	    if ( cobj->GetResponseEnable(row)) return SHStrDup( "on" );
	    else return SHStrDup( "off" );
	  }
      if ( col == SLC_RSIZE )
	{
	  sprintf ( nbuff, "%d", cobj->GetResponseRowSize (row) );
	  return SHStrDup( nbuff );
	}
      if ( col == SLC_RVOH )
	{
	  expr = cobj->GetResponseVOH( row);
	}
      if ( col == SLC_RVOL )
	{
	  expr = cobj->GetResponseVOL( row);
	}
      if ( col == SLC_SCOPE )
	{
	  if ( cobj->GetScopeEnable(row)) return SHStrDup( "on" );
	  else return SHStrDup( "off" );
	}
      if ( col == SLC_SSIZE )
	{
	  sprintf ( nbuff, "%d", cobj->GetScopeRowSize(row) );
	  return SHStrDup( nbuff );
	}
      if ( col == SLC_SHI )
	{
	  expr = cobj->GetScopeHighLevel( row);
	}
      if ( col == SLC_SLO )
	{
	  expr = cobj->GetScopeLowLevel( row);
	}

      if (expr )
	{
	  if ( useValue == True )
	    str = expr->DisplayCell ( (ev_ExprDisplayMode) GetExpressionDisplay() );
	  else
	    str = expr->DisplayCell( ev_ShowExpr );
	  return (SHStrDup(str) );
	}
    }
  return SHStrDup( "" );
}

Boolean SetupLocalPage::StoreCellText( int row, int col, const char *string, Boolean,
                                   SHUndoEvent * ) 
{
  if ( m_object == NULL )
    {
      UpdateStatus ( "Create or Load an object to continue." );        
      return TRUE;
    }
  SharedMemory::lock shmLock;
  int added_row = -1;

  if ( row >= NumRows() ) // create the data row on demand.
    {
      m_object->InsertRow(row);
      m_object->SetRowEnable ( row, True); // enable the row by default! cheeze.
      resync_size();
      added_row = row;
      // UpdateStatus ( "Adding row." );
    }

  if ( row >= 0 && row < NumRows() )
    {
      if ( col == SLC_ENABLE )
	{
	  if (string) // only an "on" will set this bad boy, all else is false
	    {
	      if ( strcmp ("on",string ) == 0 ) m_object->SetRowEnable (row, True); 
	      else m_object->SetRowEnable (row, False);
	    }
	  else m_object->SetRowEnable (row, False);
	}
      if ( col == SLC_PINS )
	{
	  m_object->SetPins(row, string);
	}
      if ( col == SLC_BUS )
	{
	  if (string) 
	    {
	      if ( strcmp ("on", string ) == 0 ) m_object->SetBusEnable (row, True); 
	      else m_object->SetBusEnable (row, False);
	    }
	  else m_object->SetBusEnable (row, False);
 	}
      if ( col == SLC_MERGE )
	{
	  if (string) 
	    {
	      if ( strcmp ( string, merge_values[0] ) == 0 ) m_object->SetMergeRows (row, EVW_Merge_DriveCompare ); 
	      else if ( strcmp ( string, merge_values[1] ) == 0 ) m_object->SetMergeRows (row, EVW_Merge_DriveResponse ); 
	      else if ( strcmp ( string, merge_values[2] ) == 0 ) m_object->SetMergeRows (row, EVW_Merge_CompareResponse ); 
	      else if ( strcmp ( string, merge_values[3] ) == 0 ) m_object->SetMergeRows (row, EVW_Merge_All ); 
	      else if ( strcmp ( string, merge_values[4] ) == 0 ) m_object->SetMergeRows (row, EVW_Merge_Unmerged ); 
	      else m_object->SetMergeRows (row, EVW_Merge_Unmerged );
	    }
	  else m_object->SetMergeRows (row, EVW_Merge_Unmerged );
 	}
      if ( col == SLC_DRIVE )
	{
	  if (string) 
	    {
	      if ( strcmp ("on", string ) == 0 ) m_object->SetDriveEnable (row, True); 
	      else m_object->SetDriveEnable (row, False);
	    }
	  else m_object->SetDriveEnable (row, False);
 	}
      if ( col == SLC_DSIZE )
	{
	  m_object->SetDriveRowSize ( row, atoi(string) );
 	}
      if ( col == SLC_RESP )
	{
	  if (string) 
	    {
	      if ( strcmp ("on", string ) == 0 ) 
		{
		  m_object->SetResponseEnable (row, True); 
		  // auto-magically unselect scope if set.
		  if ( m_object->GetScopeEnable(row) )
		    {
		      m_object->SetScopeEnable (row, False); // lets see undo figure THAT out.
		      added_row = row; // and redraw the entire row to show the updated button states
		    }
		}
	      else m_object->SetResponseEnable (row, False);
	    }
	  else m_object->SetResponseEnable (row, False);
	}
      if ( col == SLC_RSIZE )
	{
	  m_object->SetResponseRowSize ( row, atoi(string) );
 	}
      if ( col == SLC_RVOH )
	{
	  m_object->SetResponseVOH ( row, string );
 	}
      if ( col == SLC_RVOL )
	{
	  m_object->SetResponseVOL ( row, string );
 	}
      if ( col == SLC_SCOPE )
	{
	  if (string) 
	    {
	      if ( strcmp ("on", string ) == 0 )
		{
		  m_object->SetScopeEnable (row, True); 
		  // auto-magically unselect resp if set.
		  if ( m_object->GetResponseEnable(row) )
		    {
		      m_object->SetResponseEnable (row, False); // lets see undo figure THAT out.
		      added_row = row; // and redraw the entire row to show the updated button states
		    }
		}
	      else m_object->SetScopeEnable (row, False);
	    }
	  else m_object->SetScopeEnable (row, False);
 	}
      if ( col == SLC_SSIZE )
	{
	  m_object->SetScopeRowSize ( row, atoi(string) );
 	}
      if ( col == SLC_SHI )
	{
	  m_object->SetScopeHighLevel ( row, string );
 	}
      if ( col == SLC_SLO )
	{
	  m_object->SetScopeLowLevel( row, string );
 	}
    }
  if ( added_row > -1 ) // update the current stuff
    {
      RedrawCells ( added_row, SLC_ENABLE, added_row, SLC_SLO );  // redraw this row...
      //   ChangeEntryCell( added_row+1, SLC_PINS); // make the entrycellchanged fire.

      // add the pin_finder remapper here ???
      if ( col == SLC_PINS )
	{
	  if ( pin_finder ) // is this bad boy alive
	    {
	      if ( XtIsManaged (pin_finder) ) // re-init
		{
		  Expr *pinz = m_object->GetPins( added_row+1 );
		  pin_finder = enVision_pin_finder( mainWindow, pin_finder, pinz, (XtCallbackProc)got_pins );
		}
	    }
	}
    }

  return TRUE;
} 


void SetupLocalPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
  style->baseStyle = SH_STY_PLAIN;

  if ( row >= 0 && row< NumRows() )
    {
      if ( col == SLC_ENABLE || col == SLC_BUS 
	   || col == SLC_DRIVE || col == SLC_RESP || col ==  SLC_SCOPE )
	{
	  style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
	}
      else if ( col == SLC_DSIZE || col == SLC_RSIZE || col == SLC_SSIZE )
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);
	  style->changeChoiceList(size_choices, 
				  sizeof(size_choices)/sizeof(const char*), 
				  False);
	}
      else if ( col == SLC_MERGE )
	{
	  style->changeBaseStyle(SH_STY_COMBO_BOX);
	  style->changeChoiceList(merge_values, 
				  sizeof(merge_values)/sizeof(const char*), 
				  False);
	}
    }
  else if ( col != SLC_PINS )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);   
      style->changeBackground( ro_pixel );
      // style->changeBackground(msd_READ_ONLY_COLOR);
    }

  if ( m_object == NULL ) // last stop 10-11-02 VG
    {
      style->changeBaseStyle( SH_STY_READ_ONLY);  //  SH_STY_ROW_HEADING);
      style->changeBackground( ro_pixel );
    }


}

void SetupLocalPage::ExamineObject(EVW_WFCapture *object)
{
  if(m_menu_control == NULL) // create our mouse pop-up menu
    m_menu_control = createSheetMenu();
  
  m_object = object;

  resync_size();  
  RedrawAll();
} 


// look for pin finder, if they switch cells, re-map it.
void SetupLocalPage::EntryCellChange(int row, int col ) // 10-10-02 VG
{
  if ( m_object == NULL ) return;
  if ( col == SLC_PINS )
    {
      if ( pin_finder ) // is this bad boy alive
	{
	  //fprintf ( stderr, "EntryCellChange(%d,%d) pf = 0X%X im = %s\n", 
	  // col, row, pin_finder, XtIsManaged (pin_finder)?"Y":"N" );  
	  if ( XtIsManaged (pin_finder) ) // re-init
	    {
	      SharedMemory::lock shmLock;
	      Expr *pinz = m_object->GetPins(row);
	      pin_finder = enVision_pin_finder( mainWindow, pin_finder, pinz, (XtCallbackProc)got_pins );
	    }
	}
    }
}
void SetupLocalPage::clear_column_contents ( int col, int , int   )  // global cell ops
{
  // setup globals undo op ???
  int row = 0, nrow = NumRows(); // how low can you go?
  SHStyleData style;

//   if ( fr < 0 ) fr = 0;
//   if ( tr < NumRows() ) nrow = tr;  // clip selected area

  for ( row = 0; row < nrow; row++ ) // walk down cells, 
    {
      GetCellStyleData(row, col, &style);
      if (style.displayMode == SH_TOGGLE_BUTTON_MODE  ) // if a toggle set off
	{
	   StoreCellText ( row, col, "off", False );
	}
      else if (style.displayMode == SH_COMBO_BOX_MODE 
	       || style.displayMode == SH_SPIN_BOX_MODE )  // if an omb, set it to the 1st entry. 
	{
	  // looks like there isnt a way to reverse lookup what is in a 
	  // choicelist for an embedded OMB, so we'll merrily hack away.
	  StoreCellText ( row, col, size_choices[0], False );
	}
      else // if a cell set it it null
	StoreCellText ( row, col, "", False );

    }
}

void SetupLocalPage::toggle_column_ops ( int col, int  , int  , int operation )  // global toggle ops
{
  // setup globals undo op ???
  int row = 0, nrow = NumRows(); // how low can you go?

//   if ( fr < 0 ) fr = 0;
//   if ( tr < NumRows() ) nrow = tr;  // clip selected area

  SHStyleData style;
  for ( row = 0; row < nrow; row++ ) // walk down cells, 
    {
      GetCellStyleData(row, col, &style);
      if (style.displayMode == SH_TOGGLE_BUTTON_MODE ) // if a toggle set off
	{
	  if ( operation == 0 ) // clear 
	    StoreCellText ( row, col, "off", False );
	  else if ( operation == 1 ) // set
	    StoreCellText ( row, col, "on", False );
	  else // toggle
	    {
	      char *what = FetchCellText( row, col, False, False );
	      if (what )
		{
		  if ( strcmp ( what, "on" ) == 0 )
		    StoreCellText ( row, col, "off", False );
		  else StoreCellText ( row, col, "on", False );
		}
	      else StoreCellText ( row, col, "off", False );
	    }
	}
    }
}

void SetupLocalPage::PostBGMenu(int row, int col, XEvent *event )
{
  if( m_menu_control )
    {
      if ( row < 0 )
	{
	  if ( col == SLC_ENABLE || col == SLC_BUS
	       || col == SLC_DRIVE || col == SLC_RESP || col == SLC_SCOPE )
	    m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event );
	  else 
	    m_menu_control->popup_menu( 4, (XButtonPressedEvent*)event );
	}
      else if ( col == SLC_PINS ) m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event );
      else if (col == SLC_RVOH || col == SLC_RVOL || col == SLC_SHI || col == SLC_SLO ) 
	m_menu_control->popup_menu( 1, (XButtonPressedEvent*)event );
      else if ( col == SLC_ENABLE ) m_menu_control->popup_menu( 2, (XButtonPressedEvent*)event );
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else 
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

evm_multimenu *SetupLocalPage::createSheetMenu()
{
  evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 6 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( 0, "Pins", (XtCallbackProc) SetupLocalPage::do_menu1 );
  menu_control->add_menu( 1, "Levels", (XtCallbackProc) SetupLocalPage::do_menu2 );
  menu_control->add_menu( 2, "Index", (XtCallbackProc) SetupLocalPage::do_menu3 );
  menu_control->add_menu( 3, "toggle", (XtCallbackProc) SetupLocalPage::do_menu4 );
  menu_control->add_menu( 4, "Cell", (XtCallbackProc) SetupLocalPage::do_menu5 );
  
  menu_control->add_menu_entry( 0, XmTITLE  );      //  pingroup menu
  menu_control->add_menu_entry( 0, XmSEPARATOR );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // find...
  //  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // vary... LOL
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // expr...
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // cut
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // copy
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // paste
  
  menu_control->add_menu_entry( 1, XmTITLE  );      // levels
  menu_control->add_menu_entry( 1, XmSEPARATOR );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  //  Find Param...
  // menu_control->add_menu_entry( 1, XmPUSHBUTTON );  //  vary...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  //  expr...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  //  spec...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  //  clear
  
  menu_control->add_menu_entry( 2, XmTITLE  );      // Index
  menu_control->add_menu_entry( 2, XmSEPARATOR );
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //  Add row
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //  delete row
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  //  Insert row
  
  menu_control->add_menu_entry( 3, XmTITLE  );      // toggle
  menu_control->add_menu_entry( 3, XmSEPARATOR );
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //  Unset All
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //  Set All
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  //  Toggle All

  menu_control->add_menu_entry( 4, XmTITLE  );      // gen clear
  menu_control->add_menu_entry( 4, XmSEPARATOR );
  menu_control->add_menu_entry( 4, XmPUSHBUTTON );  //  clear
  
  return menu_control;
}
  
//  pingroup menu
void SetupLocalPage::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupLocalPage *page = ( SetupLocalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  char *str = NULL;
  SharedMemory::lock shmLock;
  Expr *pinz = NULL;
  EVW_WFCapture *wfcap = page->get_object(); 
  
  switch ( item_no )
    {
    case 0 : case 1 : break; // unused...
    case 2 : // find...
      {
	pinz = wfcap->GetPins(select_row);
	pin_finder = enVision_pin_finder( mainWindow, pin_finder, pinz, (XtCallbackProc)got_pins );
	// We need to set pin_finder to NULL so that the enVision_pin_finder() when called next time
	// can attach the correct callback handler if the user tries to set the scope pins using the
	// pin finder.
	//pin_finder = NULL;
	// And now we dont! so that "Apply" in the finder can work properly.
      }
    break;
//     case 3 : // vary...
//       UpdateStatus ( "Vary... LOL" );
//       break;
    case 3 : // expr...
      {
	pinz = wfcap->GetPins(select_row);
	if ( pinz )
	  {
	    if ( expr_comm->examine_object( (BaseSymbol *)pinz ) )
	      set_watch_cursor();
	  } 
	else 
	  { 
	    UpdateStatus ("Can not view this PinGroup Expression, it is NULL" );
	    return;
	  }
      }
    break;
    case 4 : // cut
      {
	// contents check - apparently evm_cut() does not protect itself from
	// empty cells and cores. 1/10/03 VG
	pinz = wfcap->GetPins(select_row);
	if ( pinz )
	  {
	    const char *pstr = pinz->GetString();
	    if (pstr)
	      {
		if ( strlen (pstr) < 1 ) return; // no contents, dont cut.
	      }
	    else return; // nothing to cut!
	  }
	else return; // nothing to cut!
	
	int row = 0, col = 0, tr1=0, tc1=0;
	
	// first set up the selection area if the focused widget is
	// a spreadsheet. Note that if there is already a selection,
	// we leave it alone.
	Widget focused_w = XmGetFocusWidget ( mainWindow );
	if ( focused_w ) {
	  if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ))
	    {
	      // because some panes contain multiple spreadsheets, the current 
	      // editor may not be the current spread sheet.
	      if (page->GetWidget() == focused_w )
		{
		  if (!page->SelectedCells( row, col, tr1, tc1 ))
		    {
		      page->EntryCell ( row, col );
		      page->SelectCells( row, col, row, col );
		    }
		  evm_cut(mainWindow); // now do the cut
		}
	    }
	}
 
	
	// needs help cutting... will need custom undo support too.
	//	  page->cut_cell ( select_row, select_col ); 
	page->RedrawAll();
      }
    break;
    case 5 : // copy
      evm_copy(mainWindow);
      break;
    case 6 : // paste
      evm_paste(mainWindow);
      page->RedrawAll();
      break;
    default:
      break;
    }
}

// levels
void SetupLocalPage::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
  {
    intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupLocalPage *page = ( SetupLocalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }
 
  SharedMemory::lock shmLock;
  const char *str = NULL;
  Expr *expr = NULL;
  EVW_WFCapture *wfcap = page->get_object();
 
  switch ( item_no )
    {
      case 0 : case 1 : break; // unused...
      case 2 : // find ...
	if ( select_col == SLC_RVOH ) expr = wfcap->GetResponseVOH (select_row);
	else if ( select_col == SLC_RVOL ) expr = wfcap->GetResponseVOL (select_row);
	else if ( select_col == SLC_SHI ) expr = wfcap->GetScopeHighLevel (select_row);
	else if ( select_col == SLC_SLO ) expr = wfcap->GetScopeLowLevel (select_row);
         if ( expr )
            manage_findparam_levels ( expr );
        break;
//     case 3 : // vary...
//       UpdateStatus("Vary... LOL");
//       break;
    case 3 : // expr...
      if ( select_col == SLC_RVOH ) expr = wfcap->GetResponseVOH (select_row);
      else if ( select_col == SLC_RVOL ) expr = wfcap->GetResponseVOL (select_row);
      else if ( select_col == SLC_SHI ) expr = wfcap->GetScopeHighLevel (select_row);
      else if ( select_col == SLC_SLO ) expr = wfcap->GetScopeLowLevel (select_row);
      if ( expr )
	{
	  if ( expr_comm->examine_object( (BaseSymbol *)expr ) )
	    set_watch_cursor();
	} 
      else 
        { 
	  UpdateStatus ( "Can not view this Expression, it is NULL" );
	  return;
        }
      break;
    case 4 : // spec...
      if ( select_col == SLC_RVOH ) expr = wfcap->GetResponseVOH (select_row);
      else if ( select_col == SLC_RVOL ) expr = wfcap->GetResponseVOL (select_row);
      else if ( select_col == SLC_SHI ) expr = wfcap->GetScopeHighLevel (select_row);
      else if ( select_col == SLC_SLO ) expr = wfcap->GetScopeLowLevel (select_row);
      if ( expr)
	str = expr->GetString();
      if ( evm_is_spec_param(str) ) // 103358 fix spec spawn crash
	{		    
	  spec_comm = spawn_spec_param ( spec_comm, WindowID, str ); // watch it ?
	}
      else
        { 
	  UpdateStatus("the Parameter is not valid, specTool will not be spawned.");
	  return;
        }
      break;
    case 5 : // clear alpha 81.7 5-25-94 VG
      {
	// contents check - apparently evm_cut() does not protect itself from
	// empty cells and cores. 1/10/03 VG
	
	if ( select_col == SLC_RVOH ) expr = wfcap->GetResponseVOH (select_row);
	else if ( select_col == SLC_RVOL ) expr = wfcap->GetResponseVOL (select_row);
	else if ( select_col == SLC_SHI ) expr = wfcap->GetScopeHighLevel (select_row);
	else if ( select_col == SLC_SLO ) expr = wfcap->GetScopeLowLevel (select_row);
	if ( expr)
	  {
	    str = expr->GetString();
	    if ( str )
	      {
		if ( strlen (str) < 1 ) return; // no contents, bail
	      }
	    else return; // no contents, bail
	  }
	else return; // no contents, bail
	
	int row = 0, col = 0, tr1=0, tc1=0;
	
	// first set up the selection area if the focused widget is
	// a spreadsheet. Note that if there is already a selection,
	// we leave it alone.
	Widget focused_w = XmGetFocusWidget ( mainWindow );
	if ( focused_w ) {
	  if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ))
	    {
	      // because some panes contain multiple spreadsheets, the current 
	      // editor may not be the current spread sheet.
	      if (page->GetWidget() == focused_w )
		{
		  if (!page->SelectedCells( row, col, tr1, tc1 ))
		    {
		      page->EntryCell ( row, col );
		      page->SelectCells( row, col, row, col );
		    }
		  evm_cut(mainWindow); // now do the cut
		}
	    }
	}

	// page->cut_cell ( select_row, select_col ); 
	page->RedrawAll();
      }
    break;
    default : 
      break; 
    }
  }  

// Index - row ops
// //  Add row
// //  delete row
// //  Insert row
void SetupLocalPage::do_menu3 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupLocalPage *page = ( SetupLocalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = page->get_object(); 
  
  switch ( item_no )
    {
    case 0: // title
    case 1: // sep
      break;
    case 2: //  Add row
      {
	int nrow = wfcap->NumRows();
	wfcap->InsertRow ( nrow);
	wfcap->SetRowEnable (  nrow, True); // enable the row by default! cheeze.
	page->resync_size();
	page->RedrawAll();
      }
    break;
    case 3: //  delete row
      if (  wfcap->DeleteRow (select_row) )
	{
      SharedUndoList.Clear(); // hnalband: SPR148550 - clear the undo/redo list after row removal.

	  page->resync_size();
	  page->RedrawAll();
	}
      break;
    case 4: //  Insert row
      wfcap->InsertRow (select_row);
      wfcap->SetRowEnable ( select_row, True); // enable the row by default! cheeze.
      page->resync_size();
      page->RedrawAll();
      break;
    default:
      break;  
    }
}  

// Control which operates on the entire column (set / reset / toggle) - header popup ? 
void SetupLocalPage::do_menu4 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupLocalPage *page = ( SetupLocalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();

  //  fprintf ( stderr, "do_menu4 (%d) hs = %d\n", item_no,   nn );

  if ( nn == SH_COL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }
  //  fprintf ( stderr, "\t%d %d to %d %d\n",  select_row, select_col, tr, tc);  

  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = page->get_object(); 
  
  switch ( item_no )
    {
    case 0: // title
    case 1: // sep
      break;
    case 2: // unset all
      page->toggle_column_ops ( select_col, tr, tc, 0 );
      break;
    case 3: // set all
      page->toggle_column_ops ( select_col, tr, tc, 1);
      break;
    case 4: // toggle all
      page->toggle_column_ops ( select_col, tr, tc, 2 );
      break;
    default:
      break;  
    }
  page->resync_size();
  page->RedrawAll();
  
}  

// clear for embedded OMBs and text fields.
void SetupLocalPage::do_menu5 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupLocalPage *page = ( SetupLocalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_COL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = page->get_object(); 
  
  switch ( item_no )
    {
    default:
      page->clear_column_contents ( select_col, tr, tc );
      page->resync_size();
      page->RedrawAll();
      break;  
    }
}  

//custom undo for pins,exprs
void SetupLocalPage::cut_cell ( int row, int col, const char *str, Boolean isUndo ) 
{
  // fprintf ( stderr, "cut_cell (%d,%d,%s)\n", row, col, isUndo?"T":"F" );
	     
  if ( !isUndo ) // record action 
    {
      char tbuff[20];
      sprintf ( tbuff, "Cut Cell");
      SharedUndoList.AddOp ( new undoCharNullL ( this, row, col, tbuff ), False );
    }
  
  // Now, send the NULL directly to the correct place in the object.
  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = get_object(); 
  if ( wfcap )
    {
      if ( str == NULL ) str = "";
      if (col == SLC_PINS ) wfcap->SetPins (row, str);
      else if ( col == SLC_RVOH ) wfcap->SetResponseVOH ( row, str );
      else if ( col == SLC_RVOL ) wfcap->SetResponseVOL ( row, str );
      else if ( col == SLC_SHI ) wfcap->SetScopeHighLevel ( row, str );
      else if ( col == SLC_SLO ) wfcap->SetScopeLowLevel ( row, str );
    }
}


// class undoCharNullL : public UndoOperation 
// {     
// protected:
//   SetupLocalPage *target_sheet;
//   char *target_text;
//   int target_row, target_col;


undoCharNullL::undoCharNullL( SetupLocalPage *page, int row, int col, char *title ) :
  UndoOperation ( sizeof(undoCharNullL), 0, title ), target_sheet ( page ),
  target_text(NULL), target_row (row), target_col (col)
{
  if ( page ) // record text at the target location.
    {
      SharedMemory::lock shmLock;
      EVW_WFCapture *wfcap = page->get_object(); 
      if ( wfcap )
	{
	  Expr *ee = NULL;
	  char *got = NULL;
	  if ( target_col == SLC_PINS )ee = wfcap->GetPins ( target_row );
	  else if ( target_col == SLC_RVOH ) ee = wfcap->GetResponseVOH (target_row );
	  else if ( target_col == SLC_RVOL )ee = wfcap->GetResponseVOL (target_row );
	  else if ( target_col == SLC_SHI ) ee = wfcap->GetScopeHighLevel ( target_row);
	  else if ( target_col == SLC_SLO )ee = wfcap->GetScopeLowLevel (target_row );
	  
	  if (ee) // copy string if any exists
	    {
	      got = (char*)ee->GetString();
	      if ( got)
		{
		  int nn = strlen (got);
		  target_text = new char [nn+1];
		  strcpy ( target_text, got );
		}
	      ee->Change ( "" ); // send in clear 
	    }
	  page->RedrawCell (target_row, target_col);
	}
//       fprintf ( stderr, "undoCharNullL constructor, captured `%s` at %d,%d \n",
// 		EV_NS(target_text), target_row, target_col );
      
    }
}

undoCharNullL::~undoCharNullL() 
{
  if ( target_text ) delete target_text; 
  target_text  = NULL; 
  target_sheet = NULL;
  target_row = -1;
  target_col = -1; 
}

undoApplyResult undoCharNullL::Apply( UndoList *listx )
{
  if ( target_sheet )
    {
      // this line is to make the redo operate successfully. it collects the current
      // state of things ( basically the reverse of what you're about to do and slams
      // it into the redo list ( i.e listx ).
      
      // where the heck are we in the sheet, is target_row, target_col valid? Or
      // do we need to fish for it??
      
      char ubuff[20];
      sprintf ( ubuff, "Cut Cell" );
      listx->AddOp ( new undoCharNullL ( target_sheet, target_row, target_col, ubuff ), False );
      
      target_sheet->cut_cell ( target_row, target_col, target_text, True );
      target_sheet->RedrawCell (target_row, target_col);
      
//       fprintf ( stderr, "undoCharNullL::Apply at %d,%d \n",
// 		target_row, target_col );
      
      return UNDO_SUCCESS;
    }
  return UNDO_ABORT;
}




//   ####   ######   #####  #    #  #####    ####   #        ####   #####     ##     #      
//  #       #          #    #    #  #    #  #    #  #       #    #  #    #   #  #    #      
//   ####   #####      #    #    #  #    #  #       #       #    #  #####   #    #   #      
//       #  #          #    #    #  #####   #  ###  #       #    #  #    #  ######   #      
//  #    #  #          #    #    #  #       #    #  #       #    #  #    #  #    #   #      
//   ####   ######     #     ####   #        ####   ######   ####   #####   #    #   ###### 



#define SG_ROW0 0
#define SG_ROW1 1
#define SG_COL0 0
#define SG_COL1 1
#define SG_COL2 2
#define SG_COL3 3
#define SG_COL4 4
#define SG_COL5 5
#define SG_COL6 6
#define SG_COL7 7

#define SG_LABEL_COL 0
#define SG_DATA_COL  1
  
const char *status_headings[] = {
    "Reference Domain", // hnalband: SPR154817 - Renamed the "Reference Segment" to "Reference Domain".
    "Reference Data Ratio", // hnalband: SPR154817 - Added a new label field below the existing "Reference Domain" label and named it "Reference Data Ratio".
    "Start",
    "Stop",
    "Resolution",
    "Voltage Steps",
    "On Continuous",
    "Result WFDatalog"
};
 

SetupGlobalPage::SetupGlobalPage ( Arg args[], Cardinal ac, Widget sheet, Widget cmd )
  : SpreadsheetInterface(), m_Column_Headings(NULL), m_cmdTextWidget(cmd),
    m_menu_control(NULL), m_expression_display(1), m_object(NULL), m_min_col_width (5),
    nsegments(0), segmentnames(NULL)
{
    //  editorInit( status_headings, sizeof(status_headings)/sizeof(char*), 1 );
     editorInit( status_headings, 2, 8 );

  Dimension width = 0;  
  // determine the size of the sheet. That will be our initial column size
  // if this is too big or we have more than one column, then we'll update it
  // later when we know more. Of course, this measurement is in pixels.
  XtVaGetValues ( sheet, XmNwidth, &width,  NULL );
  
  width = width - 48;
  m_min_col_width = width/8;
  int minWidths[] = 
  {
    m_min_col_width,
    m_min_col_width,
    m_min_col_width,
    m_min_col_width,
    m_min_col_width,
    m_min_col_width,
    m_min_col_width,
    m_min_col_width
  };
  
  XtAddEventHandler ( sheet, StructureNotifyMask, False, 
		      (XtEventHandler)sheet_structure_handler, (XtPointer)this ); 
  
  // set the first column to a specific width and do not allow the user
  // to change it. This provides our row operation access!
  // SetColMinWidths(minWidths, True, 0, sizeof(status_headings)/sizeof(char*), True, True);
  SetColMinWidths(minWidths, True, 0, 8, True, True);
  
  XtSetValues ( sheet, args, ac );
  XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );
  
  SetUndoList(&SharedUndoList);
}


SetupGlobalPage::~SetupGlobalPage() // destructor, dump data, pointers you've allocated.
{
  if (segmentnames) delete segmentnames;
  segmentnames = NULL;
  delete [] m_Column_Headings;
  delete m_menu_control;
  m_object = NULL;
}

void SetupGlobalPage::sheet_structure_handler ( Widget /*widget*/, XtPointer data, XEvent *event)
{
  SetupGlobalPage *editor = ( SetupGlobalPage*)data;
  switch ( event->type ) 
    {
    case ConfigureNotify :
      if (editor) 
	{
	  // spread the size evenly over the number of columns
	  int cols = editor->NCols();
	  int width = event->xconfigure.width - 48;
	  if (cols > 1) 
	    width = width/cols;
	  
	  //  editor->UpdateSheetDimensions( width, event->xconfigure.height);
	  editor->ScrollHorizontally(0); // needed incase theve scrolled inadvertently
	  editor->ScrollVertically(0);
	  editor->SetColMinWidth( width, True, 0, INT_MAX, False, True);
	}
      break;
    default:
      break;
    }
}


void SetupGlobalPage::editorInit( const char ** , int rows, int cols )
{
  int nn = 0;
  SetDimensions( rows, cols );
  SetColHeading( SH_NO_HEADING );

#if 0
  // this is broken in the 9-15-02 version of the spreadsheet,
  // but appaers to be fixed in the next version. We'll work
  // around it for now.

  if(headings) // warning, were going to do row heading here
    {
      m_Column_Headings = new char*[rows + 1];
      for(nn = 0; nn < rows; nn++) 
	{
	  m_Column_Headings[nn] = SHStrDup(headings[nn]);
	}
      m_Column_Headings[rows] = NULL; // null terimated array of strings

      for(nn = 0; nn < rows+1; nn++) 
	fprintf ( stderr, "%d) %s \n",nn,  m_Column_Headings[nn]? m_Column_Headings[nn]:"NULL" );
      ///// this is broken in the spreadsheet widget
      SetRowHeading(SH_HEADING_STRING_LIST);
      SetRowHeadings((const char **)m_Column_Headings);
    }
  else 
#endif
    {
      SetRowHeading( SH_NO_HEADING );
    }
}

void SetupGlobalPage::resync_size()
{
  // this sheet stays the same size, always.
  int hcols[3];
  hcols[0] = 2;
  hcols[1] = 4;
  hcols[2] = 6;
 
  SetColSeparators(hcols, 3);
}

EVW_WFCapture *SetupGlobalPage::get_object()
{
  return m_object;
}


char *SetupGlobalPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
  Expr *expr = NULL;    
  const char *str = NULL;
  EVW_WFCapture *cobj = m_object;

  if ( row == SG_ROW0 && col == SG_COL0 ) return SHStrDup( status_headings[SG_REFDOM] ); // hnalband: SPR154817 - Changed SG_REFSEG to SG_REFDOM.
  if ( row == SG_ROW0 && col == SG_COL2 ) return SHStrDup( status_headings[SG_START] );
  if ( row == SG_ROW0 && col == SG_COL4 ) return SHStrDup( status_headings[SG_RES] );
  if ( row == SG_ROW0 && col == SG_COL6 ) return SHStrDup( status_headings[SG_OCONT] );
  if ( row == SG_ROW1 && col == SG_COL0 ) return SHStrDup( status_headings[SG_REFDATRAT] ); // hnalband: SPR154817 - Added for new label filed: "Reference Data Ratio".
  if ( row == SG_ROW1 && col == SG_COL2 ) return SHStrDup( status_headings[SG_STOP] );
  if ( row == SG_ROW1 && col == SG_COL4 ) return SHStrDup( status_headings[SG_VSTEP] );
  if ( row == SG_ROW1 && col == SG_COL6 ) return SHStrDup( status_headings[SG_WFDLG] );
  
  if ( cobj == NULL ) return SHStrDup( "" );
  SharedMemory::lock shmLock;

  if ( row == SG_ROW0 && col == SG_COL1 ) // ref seg 
    {
      return SHStrDup( cobj->GetReferenceDomainName() );
    }
  else if ( row == SG_ROW1 && col == SG_COL1 ) // hnalband: SPR154817 - "Reference Data Ratio".
  {
      char dataRatio[128];
      sprintf ( dataRatio, "%d", cobj->GetReferenceDataRatio() );
      return SHStrDup( dataRatio );
  }
  else if ( row == SG_ROW0 && col == SG_COL7 ) // On Continuous
    {
       UTL_FunctionCall* fcall = cobj->GetOnContinuousFunctionCall();
       if ( fcall )
         {
           return SHStrDup( fcall->GetName() );
         }
    }  
  else if ( row == SG_ROW1 && col == SG_COL7 ) // Result WFDatalog 
    {
      EVW_WFDataLog *dlogx = cobj->GetResultDatalog ();
      //   fprintf ( stderr, "%s:%d FetchCellText = 0x%X, wfdlg =0x%X\n", __FILE__, __LINE__, cobj, dlogx  );
      if ( dlogx )
	return SHStrDup( dlogx->GetName() );
    }  
  else // get expressions or nutin
    {
      if ( row == SG_ROW0 && col == SG_COL3 ) expr = cobj->GetStart();// start
      if ( row == SG_ROW1 && col == SG_COL3 ) expr = cobj->GetStop(); // stop 
      if ( row == SG_ROW0 && col == SG_COL5 ) expr = cobj->GetResolution(); // Resolution
      if ( row == SG_ROW1 && col == SG_COL5 ) expr = cobj->GetVoltageSteps (); // Voltage steps
      if ( expr )
	{
	  if ( useValue == True )
	    {
          // hnalband: SPR154999 - for label expressions start/stop fields will always display label text.
          if (  (row == SG_ROW0 || row == SG_ROW1) && col == SG_COL3 && (ev_ExprDisplayMode)GetExpressionDisplay() == ev_ShowValue)
              str = expr->DisplayCell ( ev_ShowExpr );              
          else
              str = expr->DisplayCell ( (ev_ExprDisplayMode) GetExpressionDisplay() );
	    }
	  else
	    str = expr->DisplayCell( ev_ShowExpr );

	  if ( row == SG_ROW0 && col == SG_COL3 && suStartText )  // update toolbar echoed cells
	    XmTextFieldSetString ( suStartText, (char*)(str?str:"") );

	  if ( row == SG_ROW1 && col == SG_COL3 && suStopText )  // update toolbar echoed cells
	    XmTextFieldSetString ( suStopText, (char*)(str?str:"") );

	  return (SHStrDup(str) );
	}
    }  
  return SHStrDup( "" );
}

Boolean SetupGlobalPage::StoreCellText( int row, int col, const char *string, Boolean,
                                   SHUndoEvent * ) 
{
  if ( m_object == NULL ) 
    {
      UpdateStatus ( "Create or Load an object to continue." );        
      return TRUE;
    }
  SharedMemory::lock shmLock;

  // fprintf ( stderr, "%s:%d  StoreCellText = 0x%X,  \n", __FILE__, __LINE__, m_object );
  
  if ( row == SG_ROW0 && col == SG_COL1 ) // ref seg 
    {
      m_object->SetReferenceSegment (string);
    }
  if ( row == SG_ROW0 && col == SG_COL3 ) // start
    {
      m_object->SetStart (string);
    }
  if ( row == SG_ROW1 && col == SG_COL3 ) // stop
    {
      m_object->SetStop  (string);
    }
  if ( row == SG_ROW0 && col == SG_COL5 ) // res
    {
      m_object-> SetResolution(string);
    }
  if ( row == SG_ROW1 && col == SG_COL5 ) // vstep
    {
      m_object->SetVoltageSteps (string);
    }
  if ( row == SG_ROW0 && col == SG_COL7 ) // oncont 
    {
       UTL_FunctionCall *fcallx = ( UTL_FunctionCall*) TR_FindSymbol ( string,EV_FUNCTION_CALL );
       if (fcallx)
         m_object-> SetOnContinuousFunctionCall (fcallx );
    }
  if ( row == SG_ROW1 && col == SG_COL7 ) // datalog 
    {
      EVW_WFDataLog *dlgx = ( EVW_WFDataLog *) TR_FindSymbol ( string, EV_WFC_TABLE );
      if (dlgx) // convert str to wfdlog object
	m_object-> SetResultDatalog (dlgx );
    }
  return TRUE;
} 

void SetupGlobalPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
  style->baseStyle = SH_STY_PLAIN;
  
  if ( col == SG_COL0 || col == SG_COL2 || col == SG_COL4 || col == SG_COL6  )
    {
      style->changeBaseStyle( SH_STY_READ_ONLY);  //  SH_STY_ROW_HEADING);
      style->changeBackground( ro_pixel );
    }  
  if ( col == SG_COL1 && ( row == SG_ROW0 || row == SG_ROW1 )) // hnalband: SPR154817 - Changed style of "Reference Domain" value field to SH_STY_READ_ONLY. Do not need combo box here.
    {
      style->changeBaseStyle( SH_STY_READ_ONLY);  //  SH_STY_ROW_HEADING);
      style->changeBackground( ro_pixel );
    }  
 

  if ( m_object == NULL ) // last stop 10-11-02 VG
    {
      style->changeBaseStyle( SH_STY_READ_ONLY);  //  SH_STY_ROW_HEADING);
      style->changeBackground( ro_pixel );
    }
}

void SetupGlobalPage::ExamineObject(EVW_WFCapture *object)
{
  if(m_menu_control == NULL) // create our mouse pop-up menu
    {
      m_menu_control = createSheetMenu();
    }
  if (segmentnames) 
    {
      delete segmentnames;
      segmentnames = NULL;
    }
  nsegments = 0;
  m_object = object;
  if (m_object)
    {
      collect_segments(); // build combobox strings
    }
  resync_size();  
  RedrawAll();
  // fprintf ( stderr, "%s:%d ExamineObject = 0x%X\n", __FILE__, __LINE__, m_object );
} 


void SetupGlobalPage::PostBGMenu(int row, int col, XEvent *event )
{
  if( m_menu_control )
    {
      if ( row == SG_ROW0 && col == SG_COL3 ) //start
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event ); 
      else  if ( row == SG_ROW1 && col == SG_COL3 ) // stop
	m_menu_control->popup_menu( 0, (XButtonPressedEvent*)event ); 
      else  if ( row == SG_ROW0 && col == SG_COL5 ) // res
	m_menu_control->popup_menu( 1, (XButtonPressedEvent*)event ); 
      else  if ( row == SG_ROW1 && col == SG_COL5 ) // vstep
	m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event ); 
      else  if ( row == SG_ROW0 && col == SG_COL7 ) // oncont 
	m_menu_control->popup_menu( 2, (XButtonPressedEvent*)event ); 
      else  if ( row == SG_ROW1 && col == SG_COL7 ) // datalog 
	m_menu_control->popup_menu( 3, (XButtonPressedEvent*)event ); 
      else m_menu_control->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
    }
  else 
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void SetupGlobalPage::collect_segments()  // build combobox strings
{
  SharedMemory::lock shmLock;  

  // all programs have 2 default segment which we don't show. So, reduce the number
  // by 2  103329 09-07-2005 MEM
  int numseg = EV_CURTP->Stage2()->GetNumSegmentIds()- EV_NUM_DEFAULT_SEGMENT_NAMES;
  numseg = (numseg < 0)? 0:numseg; // sanity check: make sure we didn't reduce too much
  
  if ( numseg > 0 && numseg != nsegments ) // conditions for collecting strings
    {                                      // also to catch number of changes...
      if (segmentnames == NULL) // if you build it...
	segmentnames = new char_list(1,80);
      
      int wacko = 0;
      segmentnames->set_entry ( 0, "" ); // Create an empty choice for non-multiseg contexts
      for ( wacko = 0; wacko < numseg; wacko++) 
	{ // starts at 2, dont include the default segment (i.e.__DFSEG__, __ALLTESTERSEG__)
          EVP_DomainId domainId(wacko + EV_NUM_DEFAULT_SEGMENT_NAMES);

	  segmentnames->set_entry ( wacko+1, domainId.GetDomainName() );
	} // at the moment I DONT CARE if the name of the segment is NULL. I may care later :)
      nsegments = numseg;
    }
}


evm_multimenu *SetupGlobalPage::createSheetMenu()
{
  evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 6 );
  menu_control->set_info_pointer ( (XtPointer)this );
  menu_control->add_menu( 0, "StartStop", (XtCallbackProc) SetupGlobalPage::do_menu1 );
  menu_control->add_menu( 1, "Resolution", (XtCallbackProc) SetupGlobalPage::do_menu2 );
  menu_control->add_menu( 2, "OnContinuous", (XtCallbackProc) SetupGlobalPage::do_menu3 );
  menu_control->add_menu( 3, "Datalog", (XtCallbackProc) SetupGlobalPage::do_menu4 );
  
  menu_control->add_menu_entry( 0, XmTITLE  );      // start-stop 
  menu_control->add_menu_entry( 0, XmSEPARATOR );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // Find Label...
  // menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // vary...
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // expr...   
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // clear
  
  menu_control->add_menu_entry( 1, XmTITLE  );      // resolution
  menu_control->add_menu_entry( 1, XmSEPARATOR );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // Find Param...
  //  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // vary...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // expr...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // spec...
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // clear
  
  menu_control->add_menu_entry( 2, XmTITLE  );      // oncontinuous
  menu_control->add_menu_entry( 2, XmSEPARATOR );
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // find...
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // examine
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // clear
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // New FunctionCall
  
  menu_control->add_menu_entry( 3, XmTITLE  );      // datalog
  menu_control->add_menu_entry( 3, XmSEPARATOR );
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  // find...
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  // examine
  menu_control->add_menu_entry( 3, XmPUSHBUTTON );  // clear
   
  return menu_control;
}

// start-stop 
void SetupGlobalPage::do_menu1 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupGlobalPage *page = ( SetupGlobalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  char *str = NULL;
  SharedMemory::lock shmLock;
  Expr *expr = NULL;
  EVW_WFCapture *wfcap = page->get_object(); 
 
  switch ( item_no )
    {
    case 0 : case 1 : break; // unused...
    case 2 : // find label...
      if ( select_row == SG_ROW0 && select_col == SG_COL3  ) expr = wfcap->GetStart();
      else if ( select_row == SG_ROW1 && select_col == SG_COL3 ) expr = wfcap->GetStop();
      if ( expr )
	{
	  str = (char*)expr->GetString();
	  if ( str )
	    create_label_builder_ui( mainWindow, str, 1 ); 
	  else   
	    create_label_builder_ui( mainWindow, "", 1 ); // 6-1-94 VG 
	}
      break;
//     case 3 : // vary...
//       UpdateStatus ( "Vary ... LOL ");
//       break;
    case 3 : // expr...
      if ( select_row == SG_ROW0 && select_col == SG_COL3 ) expr = wfcap->GetStart();
      else if (select_row == SG_ROW1 && select_col == SG_COL3 ) expr = wfcap->GetStop();
      if ( expr )
	{
	  if ( expr_comm->examine_object( (BaseSymbol *)expr ) )
	    set_watch_cursor();
        } 
      else 
        { 
	  UpdateStatus ( "Can not view this Expression, it is NULL" );
	  return;
        }
      break;
    case 4 : // clear alpha 81.7 5-25-94 VG
      {
	// contents check - apparently evm_cut() does not protect itself from
	// empty cells and cores. 1/10/03 VG
	if ( select_row == SG_ROW0 && select_col == SG_COL3 ) expr = wfcap->GetStart();
	else if (select_row == SG_ROW1 && select_col == SG_COL3 ) expr = wfcap->GetStop();
	if ( expr )
	  {
	    const char *stre = expr->GetString();
	    if ( stre )
	      {
		if ( strlen (stre) < 1 ) return; // bail no contents 
	      }
	  else return; // bail no contents
	  } 
	else return; // bail no contents

	int row = 0, col = 0, tr1=0, tc1=0;
	
	// first set up the selection area if the focused widget is
	// a spreadsheet. Note that if there is already a selection,
	// we leave it alone.
	Widget focused_w = XmGetFocusWidget ( mainWindow );
	if ( focused_w ) {
	  if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ))
	    {
	      // because some panes contain multiple spreadsheets, the current 
	      // editor may not be the current spread sheet.
	      if (page->GetWidget() == focused_w )
		{
		  if (!page->SelectedCells( row, col, tr1, tc1 ))
		    {
		      page->EntryCell ( row, col );
		      page->SelectCells( row, col, row, col );
		    }
		  evm_cut(mainWindow);// now do the cut
		}
	    }
	}
	 
	
	if ( select_row == SG_ROW0 && select_col == SG_COL3 ) wfcap->SetStart(NULL);
	else if (select_row == SG_ROW1 && select_col == SG_COL3 ) wfcap->SetStop(NULL);
	page->RedrawAll();
      }
    break;
    default:
      break;
    }
}
  
// resolution
void SetupGlobalPage::do_menu2 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupGlobalPage *page = ( SetupGlobalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }

  SharedMemory::lock shmLock;
  char *str = NULL;
  Expr *expr = NULL;
  EVW_WFCapture *wfcap = page->get_object(); 
  
  switch ( item_no )
    {
    case 0 : case 1 : break; // unused...
    case 2 : // find ...
      //        show_dialog ( resolutionSpecBox );
      expr = wfcap->GetResolution();
      if ( expr )
	manage_findparam_resolution( expr );
      break;
//     case 3 : // vary...
//       UpdateStatus( "Vary ... LOL "); 
//       break;
    case 3 : // expr...
      expr = wfcap->GetResolution();
      if ( expr )
        {
	  if ( expr_comm->examine_object( (BaseSymbol *)expr ) )
	    set_watch_cursor();
        } 
      else 
        { 
	  UpdateStatus ( "Can not view this Expression, it is NULL" );
	  return;
        }
      break;
    case 4 : // spec...
      expr = wfcap->GetResolution();
      if ( expr )
	str = (char*)expr->GetString();
      
      if ( evm_is_spec_param(str) )
	{
	  spec_comm = spawn_spec_param ( spec_comm, WindowID, str ); // watch it ?
	}
      else
	{
	  UpdateStatus("the Parameter is not valid, specTool will not be spawned.");
	  return;
	}
      break;
    case 5 : // clear alpha 81.7 5-25-94 VG
      {
	// contents check - apparently evm_cut() does not protect itself from
	// empty cells and cores. 1/10/03 VG
	expr = wfcap->GetResolution();
	if ( expr )
	  {
	    const char *stre = expr->GetString();
	    if ( stre )
	      {
		if ( strlen (stre) < 1 ) return; // bail no contents 
	      }
	    else return; // no contents
	  }
	else return; // no contents
	
	int row = 0, col = 0, tr1=0, tc1=0;
	
	// first set up the selection area if the focused widget is
	// a spreadsheet. Note that if there is already a selection,
	// we leave it alone.
	Widget focused_w = XmGetFocusWidget ( mainWindow );
	if ( focused_w )
	  {
	    if ( XtIsSubclass( focused_w, spreadsheetWidgetClass ))
	      {
		// because some panes contain multiple spreadsheets, the current 
		// editor may not be the current spread sheet.
		if (page->GetWidget() == focused_w )
		  {
		    if (!page->SelectedCells( row, col, tr1, tc1 ))
		      {
			page->EntryCell ( row, col );
			page->SelectCells( row, col, row, col );
		      }
		    evm_cut(mainWindow); // now do the cut
		  }
	      }
	  }
	
	wfcap->SetResolution (NULL);
	page->RedrawAll();
      }
      break;
    default : 
      break; 
    }
}  

// oncontinuous
void SetupGlobalPage::do_menu3 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupGlobalPage *page = ( SetupGlobalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }
  
  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = page->get_object();
  
  switch ( item_no )
    {
    case 0 :
    case 1 : break; // unused...
    case 2 : // find...
       fcall_finder = enVision_object_list ( fcall_finder, mainWindow, EV_FUNCTION_CALL,
                                             (XtCallbackProc)got_capture_fcall,
                                             NULL, "UFlow_enVisionObjectDialog" ); //88916
      break;
    case 3 : // examine
      if ( wfcap != NULL && wfcap->GetOnContinuousFunctionCall()  ) // check to see if its got a functioncall object.
	{
	  // We need to open the testtool and the functioncallct.
 	  if (testtool_comm->examine_object(wfcap->GetOnContinuousFunctionCall()))
 	    set_watch_cursor();
	}
      break;
    case 4:  // clear
      //  Take care that the wfcapture object's pointer to uflow is nullified.
      if (wfcap != NULL && wfcap-> GetOnContinuousFunctionCall() ) 
	{
	  wfcap->ClearOnContinuousFunctionCall ();    // clear out the pointer to uflow object from the wfcapture object
	  page->RedrawAll();
	}
      break;
     case 5:  // new function call
    if ( wfcap != NULL )
    {
      extern char * getTypeLabel(ev_type type);
      extern void getPromptDialog ( Widget box, const char * labelString, 
                       const char * textString, ev_type ev_objType) ;
      char *objString = NULL;
      char *typeString = NULL;

      objString = getUniqueName(EV_FUNCTION_CALL );
      typeString = getTypeLabel(EV_FUNCTION_CALL );

      getPromptDialog ( newBox, typeString, objString, EV_FUNCTION_CALL );
      // spawn newBox
      delete [] objString;
      delete [] typeString;
      page->RedrawAll();
    }
      break;
    default:
      break;  
    }
}  

// datalog
void SetupGlobalPage::do_menu4 ( Widget wid, XtPointer client_data, XtPointer )
{
  intptr_t item_no  = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
  SetupGlobalPage *page = ( SetupGlobalPage *)evm_get_info_pointer ( wid );
  int select_row = -1, select_col = -1, tr=0, tc=0;
  int nn = page->HasSelection();
  if ( nn == SH_CELL_SELECTION )
    {
      page->SelectedCells( select_row, select_col, tr, tc);
    }
  else if ( nn == SH_NO_SELECTION )
    {
      page->EntryCell ( select_row, select_col );
    }
  
  SharedMemory::lock shmLock;
  EVW_WFCapture *wfcap = page->get_object();
  
  switch ( item_no )
    {
      case 0 : case 1 : break; // unused...
      case 2 : // find...
         dlog_finder = enVision_object_list ( dlog_finder, mainWindow, EV_WFC_TABLE,
            (XtCallbackProc)got_capture_datalog, NULL, "Dlog_enVisionObjectDialog" ); // 88916
        break;
      case 3 : // examine
        { 
           if ( wfcap->GetResultDatalog() ) // check to see if its got a datalog.
           {
              datalog_holder->object_change_comm_own ( 
		     (BaseSymbol *)wfcap->GetResultDatalog() ); // load it in...

	      // switch to wfd editor...
	        show_wfdatalog_editor ( NULL, NULL, NULL );
           }  // changed from _tool_ to _comm_ 5-26-94 VG	
        }
        break;
    case 4:  // clear wfdlg
      if (wfcap != NULL && wfcap->GetResultDatalog() ) 
	{
	  wfcap->SetResultDatalog(NULL); 
	  page->RedrawAll();
	}
      break;
    default:
      break;  
    }
}  





// MODULE DECLARATIONS ********************************************************              

// variables for the tool bars

// PROTOTYPES *****************************************************************    
void toolBarOpen_cb( Widget, XtPointer, XtPointer  );

void AddToolTip ( Widget widget, const char* tip );
extern void Comment_cb(Widget, XtPointer, XtPointer);
extern Boolean OpenObject(char * string, ev_type type, XtCallbackProc openCallback);
extern void Print_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void UnknownOpen_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void SetSensitive(Widget w, Boolean bSet);
extern void UnknownNew_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void ViewExpressions( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomIn( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomOut( Widget w, XtPointer client_data, XtPointer call_data);
void DisplayMode_cb( Widget , XtPointer client_data, XtPointer call_data);
extern void New_cb( Widget w, XtPointer client_data, XtPointer call_data);

void enter_timeperscreen (Widget, XtPointer, XtPointer);
void one_cycle_callback (Widget, XtPointer, XtPointer);
void zoom_in_callback (Widget, XtPointer, XtPointer);
void zoom_out_callback (Widget, XtPointer, XtPointer);
void all_cycles_callback (Widget, XtPointer, XtPointer);
void execute_button_callback (Widget, XtPointer, XtPointer);
void halt_button_callback (Widget, XtPointer, XtPointer);
void show_setup_editor ( Widget, XtPointer, XtPointer );
void show_wfdatalog_editor ( Widget, XtPointer, XtPointer );
void do_print(Widget, XtPointer client, XtPointer);
void find_like_objects ( Widget, XtPointer client, XtPointer);
void find_like_comments ( Widget, XtPointer client, XtPointer);
void time_per_screen_callback(Widget, XtPointer, XtPointer);
void spawn_goto_cycle ( Widget, XtPointer, XtPointer );
void spawn_header_info( Widget, XtPointer, XtPointer );

void setup_set_start( Widget, XtPointer, XtPointer ); // 10-21-02 VG
void setup_set_stop( Widget, XtPointer, XtPointer );
void setup_set_resolution( Widget, XtPointer, XtPointer );
void setup_set_steps( Widget, XtPointer, XtPointer );
void enter_objname (Widget, XtPointer, XtPointer); // LTXun25296



// this is the data needed for the standard toolbar. we should be able to move 
// the elements around and the program should be ok. Once we're cooking, we'll 
// have to change this to pre-loaded images
// WARNING: Maximum number of items is 30! as defined by the evm_multi_menu
ToolBarConfig Standard_tb_config[] =
{   
/*0 B_NEW     */  {"New", blankdoc_xpm, "New", XmPUSHBUTTON, -1, New_cb },
/*1 B_OPEN    */  {"Open", open_xpm, "Open", XmPUSHBUTTON, -1, find_like_objects },
/*2 B_PRINT   */  {"Print", printer_xpm, "Print", XmPUSHBUTTON, -1, do_print },        
/*3 separator */  { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*4 B_CUT     */  {"Cut", cut_xpm, "Cut", XmPUSHBUTTON, -1, NULL},        
/*5 B_COPY    */  {"Copy", copy_xpm, "Copy", XmPUSHBUTTON, -1, NULL},     
/*6 B_PASTE   */  {"Paste", paste_xpm, "Paste", XmPUSHBUTTON, -1, NULL},       
/*7 separator */ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*8 B_UNDO    */ {"Undo", undo_xpm, "Undo", XmPUSHBUTTON, -1, NULL},          
/*9 B_REDO    */ {"Redo", redo_xpm, "Redo", XmPUSHBUTTON, -1, NULL},          
/*10 separator */ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*-- B_FIND    {"Find", find_xpm,"Find", XmPUSHBUTTON, -1, NULL},    */ 
/*-- B_EXPR    {"Expression Wizard", func_xpm,"Expression Wizard", XmPUSHBUTTON, -1, ViewExpressions}, */   
/*11 B_COMMENTS */{"Comments", comment_xpm,"Comment Editor", XmPUSHBUTTON, -1, find_like_comments },       
/*12 B_SAVE_GEO */{"Save Geometry", ev_savegeo_xpm, "Save Geometry", XmPUSHBUTTON, -1, NULL},         
/*13 separator  */{ NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*-- B_BACKWARD {"Back", back_xpm,"Back Page",  XmPUSHBUTTON, -1, NULL},  */ 
/*-- B_FORWARD  {"Forward", forward_xpm,"Forward Page",  XmPUSHBUTTON, -1, NULL},  */ 
/*14 B_ZOOM_OUT */{"Zoom Out", zoomout_xpm, "Zoom Out", XmPUSHBUTTON, -1, ZoomOut },        
/*15 B_ZOOM_IN  */{"Zoom In", zoomin_xpm, "Zoom In", XmPUSHBUTTON, -1, ZoomIn },         
};

ToolBarConfig Tool_tb_config[] = 
{
/*0 Title    */     {"Editor", NULL, "ObjectEditor",  XmTITLE, -1, NULL }, 
/*1 setup    */     {"Setup",(const char**)icosetup_xpm, "SetupEditor", XmPUSHBUTTON, -1, show_setup_editor }, 
/*2 wfdlog   */     {"WFDatalog",(const char**)icodlog_xpm, "WfdataloEditor", XmPUSHBUTTON, -1, show_wfdatalog_editor }, 
/*3 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*4 Title    */     {"Active Object:", NULL, "Object Finder", XmPUSHBUTTON, -1, find_like_objects }, 
/*5 Field    */     {"Active Object Name", NULL, "Object Name", XmValTEXTFIELD, -1, enter_objname },
/*6 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*7 Display mode */ {"Display", NULL, "Display Mode", XmValOPTIONMENU, 0, NULL}, 
/*8 separator*/     { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*9 Execute  */     {"Execute", NULL, "ExecuteButton", XmPUSHBUTTON, -1, execute_button_callback }, 
/*10 Halt  */        {"Halt", NULL, "HaltButton", XmPUSHBUTTON, -1, halt_button_callback }
};

// hnalband: SPR155493 - changed tool tips.
ToolBarConfig Datalog_tb_config[] = 
{
/*0 label    */ {"Viewing", NULL, "Set Time Per Screen", XmPUSHBUTTON, -1, time_per_screen_callback }, 
/*1 text     */ {"TimePerScreen", NULL, "Time Per Screen", XmValTEXTFIELD, -1, enter_timeperscreen },
/*2 separator*/ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*3 pb 1     */ {"1 Cycle", NULL ,"View Cursor Cycle", XmPUSHBUTTON, -1, one_cycle_callback  },         
/*4 pb zin   */ {"Zoom In", NULL ,"Zoom In", XmPUSHBUTTON, -1, zoom_in_callback  },         
/*5 pb zout  */ {"Zoom Out", NULL ,"Zoom Out", XmPUSHBUTTON, -1, zoom_out_callback  },         
/*6 pb all   */ {"All", NULL ,"View All Cycles", XmPUSHBUTTON, -1, all_cycles_callback },       
/*7 pb goto  */ {"Goto", NULL , "Go To Cycle", XmPUSHBUTTON, -1, spawn_goto_cycle },        
/*8 pb info  */ {"Header", NULL , "Set Header Content", XmPUSHBUTTON, -1, spawn_header_info },        
/*9 separator*/ { NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*10 Title   */ {"Start", NULL, "Start Cycle",  XmTITLE, -1, NULL }, 
/*11 text    */ {"SuStart", NULL, "Start Cycle Setting", XmValTEXTFIELD, -1, setup_set_start },
/*12 Title   */ {"Stop", NULL, "Stop Cycle",  XmTITLE, -1, NULL }, 
/*13 text    */ {"SuStop", NULL, "Stop Cycle Setting", XmValTEXTFIELD, -1, setup_set_stop } 
};




/*
 * FUNCTION:    DestroyToolbars
 * PURPOSE:     Release any memory allocated during the setup of the tool bars.
 */
void DestroyToolbars()
{
   if (Tb_icons) {
       delete Tb_icons;
       Tb_icons = NULL;
   }
   if (Toolbarx) {
       delete Toolbarx;
       Toolbarx = NULL;
   }
}
/*
 * FUNCTION:    SetUpToolbars
 * PURPOSE:     Set up the pixmaps, widgets, and tips for out toolbars. Currently only the
 *              Standard toolbar is defined.
 */
void SetUpToolbars() 
{

    evm_shadow_bar *currentTB  = NULL;
    Widget          widget     = NULL;    
    int             max_std_toolbar_buttons  = 0; 
    int             max_tool_toolbar_buttons  = 0; 
    int             max_datalog_toolbar_buttons  = 0; 
    int             current_cache_id         = 0;
    int             ii;

    // programatically determine the number of items in our array
    max_std_toolbar_buttons = sizeof(Standard_tb_config)/sizeof(ToolBarConfig);
    max_tool_toolbar_buttons = sizeof(Tool_tb_config)/sizeof(ToolBarConfig);
    max_datalog_toolbar_buttons = sizeof(Datalog_tb_config)/sizeof(ToolBarConfig);

    // create the holder of xpm icons for our toolbar icons
    Tb_icons = new pm_cache (mainWindow);

    // note that we don't have all the pixmaps installed here. we miss the separator and
    // spaces around the separators.
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        if(Standard_tb_config[ii].pixmap_data != NULL) {
	  // fprintf(stderr, "loading %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
	  /// Tb_icons->get_pm ((char*)Standard_tb_config[ii].pixmap_data ); // embed XPMs... 8-30-02 VG
	  Tb_icons->load_xpm_data ((char**) Standard_tb_config[ii].pixmap_data, current_cache_id );
	  Standard_tb_config[ii].id = current_cache_id++;
        }
    }

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) { // MORE MORE MORE!
      if(Tool_tb_config[ii].pixmap_data != NULL) {
	// fprintf(stderr, "loading %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
	/// Tb_icons->get_pm ((char*)Standard_tb_config[ii].pixmap_data ); // embed XPMs... 8-30-02 VG
	Tb_icons->load_xpm_data ((char**) Tool_tb_config[ii].pixmap_data, current_cache_id );
	Tool_tb_config[ii].id = current_cache_id++;
      }
    }
    

    // create the toolbar construct
    Toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS ); 

    // this points at the thing/object that gets passed as the client data
    // pointer in the callback. ( none in this demo ).
    Toolbarx->set_info_pointer ( (XtPointer)NULL );

    // create our standard toolbar.
    Toolbarx->create_toolbar ( TB_STANDARD, "StandardToolbar", (XtCallbackProc)NULL );

    // create our digital tool toolbar.
    Toolbarx->create_toolbar ( TB_DIGITAL_TOOL, "DigitalToolbar", (XtCallbackProc)NULL );

    // create our wfdatalog specific toolbar.
    Toolbarx->create_toolbar ( TB_DATALOG, "DigitalToolbar", (XtCallbackProc)NULL );

    // create our option menu for the display setting
    Toolbarx->add_menu ( 0, "Display", (XtCallbackProc) DisplayMode_cb ); 

    // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Standard_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
                //  fprintf(stderr, "creating button %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 
                                                Tb_icons->get_pm_at(Standard_tb_config[ii].id), 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmTITLE:
                // fprintf(stderr, "creating title %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating TEXTFIELD %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, -1, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
                // fprintf(stderr, "creating separator %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type ); 
                break;

            case XmValOPTIONMENU:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, Standard_tb_config[ii].id, 0,
                                                Standard_tb_config[ii].name); 

                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "Value" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "Expression" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "MultiValue" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "MultiRange" ); 

                break;
        }
    }

        // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Tool_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
	      //       fprintf(stderr, "creating button %s at location %d.\n", (char*)Tool_tb_config[ii].name, ii);
                 if(Tool_tb_config[ii].id >= 0) {
                     Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 
                                                     Tb_icons->get_pm_at(Tool_tb_config[ii].id), 
                                                     Tool_tb_config[ii].name ); 
                 }
                 else {
                     Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 0, 
                                                     Tool_tb_config[ii].name ); 
                 }
                break;
            case XmTITLE:
	      //   fprintf(stderr, "creating title %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
              //   fprintf(stderr, "creating separator at location %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating TEXTFIELD  %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, -1, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;

            case XmValOPTIONMENU:
	      //   fprintf(stderr, "creating option menu %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_DIGITAL_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, 0, 0,
                                                Tool_tb_config[ii].name); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Value" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Expression" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiValue" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiRange" ); 

                break;
        }
    }

        // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_datalog_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Datalog_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
            case XmCHECKBUTTON:
	    case XmRADIOBUTTON:
	      //       fprintf(stderr, "creating button %s at location %d.\n", (char*)Datalog_tb_config[ii].name, ii);
                 if(Datalog_tb_config[ii].id >= 0) {
                     Toolbarx->create_toolbar_entry( TB_DATALOG, Datalog_tb_config[ii].button_type, 
                                                     True, True, -1, 
                                                     Tb_icons->get_pm_at(Datalog_tb_config[ii].id), 
                                                     Datalog_tb_config[ii].name ); 
                 }
                 else {
                     Toolbarx->create_toolbar_entry( TB_DATALOG, Datalog_tb_config[ii].button_type, 
                                                     True, True, -1, 0, 
                                                     Datalog_tb_config[ii].name ); 
                 }
                break;
            case XmTITLE:
	      //   fprintf(stderr, "creating title %s at location %d.\n", Datalog_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_DATALOG, Datalog_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Datalog_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
              //   fprintf(stderr, "creating separator at location %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DATALOG, Datalog_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating title %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_DATALOG, Datalog_tb_config[ii].button_type, 
                                                True, ii>1 ?11:-1, -1, 0, // 7==11
                                                Datalog_tb_config[ii].name ); 
                break;
        }
    }

    // do necessary items for the correct operation of the toolbars
    Toolbarx->finalize(); 

    // 100195 05-21-2005 MEM
    fhelp = new fast_help(mainWindow);
    fhelp->set_output_callback(fast_help_cb);
    fhelp->set_enabled(XmToggleButtonGetState(viewMenuEnableToolTips));

    // Now add the tool tips. cannot do this until after the finalize
    currentTB = Toolbarx->get_toolbar(TB_STANDARD);
        // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_STANDARD),"Standard Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Standard Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
            if(Standard_tb_config[ii].tip !=  NULL) {
                AddToolTip ( widget, Standard_tb_config[ii].tip );
            }
            if(Standard_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Standard_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
            if(Standard_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }

            // ok, this is pretty lazy, but for now, save these buttons for
            // later use by the editor Manager.
            if(Standard_tb_config[ii].name != NULL) {
                if(strcmp(Standard_tb_config[ii].name, "Back") == 0) {
                    BackButton = widget;   
                }
                if(strcmp(Standard_tb_config[ii].name, "Forward") == 0) {
                    ForwardButton = widget;   
                }

                if(strcmp(Standard_tb_config[ii].name, "Undo") == 0) {
                    UndoButton = widget;   
                }
                if(strcmp(Standard_tb_config[ii].name, "Redo") == 0) {
                    RedoButton = widget;   
                }
            }
        }
    }


    // Now add the tool tips. cannot do this until after the finalize
    currentTB = Toolbarx->get_toolbar(TB_DIGITAL_TOOL);
    // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_DIGITAL_TOOL),"Object Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Object Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
            if(Tool_tb_config[ii].tip !=  NULL) {
               AddToolTip ( widget, (char*)Tool_tb_config[ii].tip ); // hnalband: SPR155493 - enabled tool tips (this line was commented out).
            }
            if(Tool_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }
            else if(Tool_tb_config[ii].button_type == XmValTEXTFIELD) {
               if(strcmp(Tool_tb_config[ii].name, "Active Object Name") == 0) {
                    ActiveObject = widget;
                    XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);
                } 
            }

            else if(Tool_tb_config[ii].button_type == XmValOPTIONMENU) {
               if(strcmp(Tool_tb_config[ii].name, "Display") == 0) {
                    ValueMenu = widget;
                } 
            }
            if(Tool_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Tool_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
        }
    }

    currentTB = Toolbarx->get_toolbar(TB_DATALOG);
    // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_DATALOG),"Datalog Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Datalog Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_datalog_toolbar_buttons; ii++) 
      {
        widget = currentTB->get_widget(ii);
        if(widget)
	  {
	    if(Datalog_tb_config[ii].tip !=  NULL)
	      {
            AddToolTip ( widget, (char*) Datalog_tb_config[ii].tip ); // hnalband: SPR155493 - enabled tool tips (this line was commented out).
	      }
	    if( Datalog_tb_config[ii].activateCallback != NULL)
	      {
		XtAddCallback ( widget, XmNactivateCallback,  
				Datalog_tb_config[ii].activateCallback, 
				reinterpret_cast<XtPointer>(ii));
	      }
	    if(Datalog_tb_config[ii].button_type == XmSEPARATOR)
	      {
		XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
	      }
	    if( Datalog_tb_config[ii].name != NULL) 
	      {
                if(strcmp( Datalog_tb_config[ii].name, "TimePerScreen") == 0) 
		  TimeReportText = widget;   
                if(strcmp( Datalog_tb_config[ii].name, "SuStart") == 0) 
		   suStartText = widget;   
                if(strcmp( Datalog_tb_config[ii].name, "SuStop") == 0) 
		   suStopText = widget;   
	      }
	    
	  }
      }
    
    if (UndoButton) SharedUndoList.RegisterUndoButton(UndoButton);
    if (RedoButton) SharedUndoList.RegisterRedoButton(RedoButton);

    // these calls can be done at any time, but if they are done here,
    // the tool wont be a-flashin.

    Toolbarx->min_toolbar (TB_STANDARD);
    Toolbarx->max_toolbar (TB_DIGITAL_TOOL);
    Toolbarx->min_toolbar (TB_DATALOG);

   // Toolbarx->DebugDump();
}

/*
 * FUNCTION:    toolBarOpen_cb
 * PURPOSE:     This is the toolbal open/create call back when using the
 *              text field on the toolbar.
 *
 */
void toolBarOpen_cb( Widget, XtPointer, XtPointer  )
{
    ev_type         which_evtype    = EV_NOTHING;
    BaseSymbol      *obj = NULL;

    // get the text string from out active object toolbar text widget
    char * string = XmTextGetString( ActiveObject );
#if NOT_FIXED_YET_DUH
    
    if((string) && (string[0])) {
        // if object exists, then get the type and then send that to the open command.
        SharedMemory::lock shmLock;
        // if it doesn't exist, then report it as an error
        if ((obj = TR_FindSymbol ( string )) ) {
            which_evtype = obj->GetType();
            OpenObject(string, which_evtype, NULL);
        }
        else {
            if(UnknownNewObjectString != NULL) {
                delete UnknownNewObjectString;
            }
            UnknownNewObjectString = SHStrDup(string);
            char * adornment = " does not exist. Do you want to create it? ";
            char * message = new char[ strlen(string) + strlen(adornment) + 20 ];
            if( message ) {
                sprintf( message, "\"%s\"%s", string, adornment );
            }
            // it doesn't exist, so ask if the user wants to create it?
            EV_MessageBox( mainWindow, EV_MB_WARNING, 
                           EV_MB_YES_NO_STYLE, "Warning", 
                           message, NULL/* UnknownNew_cb */,    // send to the ok and yes buttons
                           NULL); // send to the cancel and yes button
            if(string) {
                XtFree( string );
                string = NULL;
            }
            if( message ) {
                delete message;
            }
        }
    }
#endif
    if(string) {
        XtFree(string);
    }
}


/*
 * FUNCTION:    AddToolTip
 * PURPOSE:     Simple helper function to add a tool tip to the widget that has 
 *              been provided.
 */
void AddToolTip ( Widget widget, const char* tip ) 
{
    if(widget == NULL) {
      ///     fprintf(stderr, "MEM - TODO: Val needs to fix. Cannot attach tip %s\n", tip);
        return;
    }
    fhelp->add_help(widget, tip,FH_POPUP|FH_STATUS); // 100195 05-21-2005 MEM
}

