////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2003 by LTX,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 4-5-03 VG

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

#include <Xm/TextF.h>
#include <Xm/DrawingA.h>
#include <Xm/ScrolledW.h>
#include <X11/cursorfont.h>
#include <Xm/PanedW.h>
#include <Xm/SashP.h>
#include <Xm/PanedWP.h>
#include <X11/keysym.h>
#include <time.h>
#include <ctype.h>
#include <Xm/Text.h>
#include <pm_cache.hxx>
#include <hardware_sheet.hxx>
#include "include/TestProg_TRIL.hxx"
#include "include/evm_toolbar.hxx"
// CONSTANT DECLARATION *******************************************************

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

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

void establish_capture_context ( char *new_name ); // in capture_support.cxx
extern Pixmap tt_find_icon( char * );  // To be removed
extern void set_watch_cursor();
extern enum ev_ExprDisplayMode ExprMode;
extern char pin_paste[4095];  // 4-16-94 VG
extern pm_cache *pmcache;
extern EV_Comm *spec_comm; 
extern EV_Comm *expr_comm;  
extern EV_Comm *dt_comm;  
extern UndoList SharedUndoList;
extern evm_noname *hw_holder;
extern Widget pin_finder, uflow_finder, dlog_finder, mainWindow;
void label_builder_ok ( Widget, XtPointer, XmAnyCallbackStruct * );
void create_label_builder_ui( Widget parent, char *string, int column ); // in LabelBuilder.cxx 
void manage_findparam_resolution( Expr * expr );
void got_capture_datalog( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void manage_findparam_levels ( Expr * expr );
void got_pins (Widget, XtPointer, XtPointer call );
extern Pixel ro_pixel; // for spreadsheet 9-18-02 VG
 


// #     #                                                         ######
// #     #    ##    #####   #####   #    #    ##    #####   ###### #     #    ##
// #     #   #  #   #    #  #    #  #    #   #  #   #    #  #      #     #   #  #
// #######  #    #  #    #  #    #  #    #  #    #  #    #  #####  ######   #    #
// #     #  ######  #####   #    #  # ## #  ######  #####   #      #        ######
// #     #  #    #  #   #   #    #  ##  ##  #    #  #   #   #      #        #    #
// #     #  #    #  #    #  #####   #    #  #    #  #    #  ###### #        #    #


const char *hardware_headings[] = {
    "Execute",
    "Type",
    "Pins",
    "Segment",
    "Start", 
    "End" 
};


HardwarePage::HardwarePage ( Arg args[], Cardinal ac, Widget sheet, Widget cmd )
  : SpreadsheetInterface(), m_Column_Headings(NULL), m_cmdTextWidget(cmd),
    m_menu_control(NULL), m_expression_display(1), 
     m_min_col_width (TEXT_WIDTH)
{
  editorInit( hardware_headings, 1, sizeof(hardware_headings)/sizeof(char*) );
    
  XtSetValues ( sheet, args, ac );
  XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );
  
  //   Dimension width = 0;  
  // determine the size of the sheet. That will be our initial column size
  // if this is too big or we have more than one column, then we'll update it
  // later when we know more. Of course, this measurement is in pixels.
  //   XtVaGetValues ( sheet, XmNwidth, &width,  NULL );
  
  m_min_col_width = TEXT_WIDTH;
  int minWidths[] = {
    TEXT_WIDTH , // exec
    COMBO_WIDTH+10,  // TYPE
    TEXT_WIDTH,   // PINS,
    TEXT_WIDTH ,  // SEG  
    TEXT_WIDTH,   // Start
    TEXT_WIDTH    // End
 
  };
  
  // set the first column to a specific width and do not allow the user
  // to change it. This provides our row operation access!
  SetColMinWidths(minWidths, True, 0, sizeof(hardware_headings)/sizeof(char*), True, True);
  SetUndoList(&SharedUndoList);
}

HardwarePage::~HardwarePage() // destructor, dump data, pointers you've allocated.
{
  delete [] m_Column_Headings;
  delete m_menu_control;
}

void HardwarePage::editorInit( const char **headings, int rows, int cols )
{
  int nn = 0;
  SetDimensions( rows, cols );
  SetRowHeading(SH_NO_HEADING);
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
      SetColHeading(SH_NO_HEADING);
    }
}


char *HardwarePage::FetchCellText(int  , int  , Boolean  , Boolean )
{
 
#ifdef HW_IMP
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
	  return (SHStrDup((char*)str) );
	}
    }
#endif

  return SHStrDup( "" );
}

Boolean HardwarePage::StoreCellText( int  , int  , const char * , Boolean,
                                   SHUndoEvent * ) 
{
#ifdef HW_IMP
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
#endif
  return TRUE;
} 


void HardwarePage::FetchCellStyle( int  , int  , SHStyleData *style )
{
  style->baseStyle = SH_STY_PLAIN;

#ifdef HW_IMP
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
#endif
}



// look for pin finder, if they switch cells, re-map it.
void HardwarePage::EntryCellChange(int  , int   ) // 10-10-02 VG
{
#ifdef HW_IMP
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
#endif
}


void HardwarePage::PostBGMenu(int  , int  , XEvent *  )
{
#ifdef HW_IMP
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
#endif
    XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

