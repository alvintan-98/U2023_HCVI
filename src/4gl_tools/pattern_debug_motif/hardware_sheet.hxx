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

#ifndef _hardware_sheet_hxx_
#define _hardware_sheet_hxx_
 
#define CT_ALL_STR "AllStreams"
#define CT_SIM_STR "Simulate"
#define CT_CAP_STR "Capture"
#define CT_SIMCAP_STR "Simulate,Capture" 
#define CT_CAPSIM_STR "Capture,Simulate"
#define CT_MERGED_STR "MergedStreams"
#define CT_CMPCAP_STR "Compare,Capture"

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#include <evm_multimenu.hxx>
#include <X11/cursorfont.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <Xm/Xm.h>

#ifndef PM_CACHE_HXX
#endif

#ifndef EV_TREE_HXX
#endif

#ifndef  Spreadsheet_H
#include <spreadsheet.hxx>
#endif

#ifndef _undo_hxx_
#endif

#define TOGGLE_WIDTH 20
#define COMBO_WIDTH  33
#define TEXT_WIDTH   120

enum HW_COLUMN
{
  HWC_EXEC = 0,
  HWC_TYPE,
  HWC_PINS,
  HWC_SEG,
  HWC_START,
  HWC_END,
  HWC_LAST
};

class HardwarePage : public SpreadsheetInterface 
{
protected :
  Widget m_cmdTextWidget;  
  char **m_Column_Headings;
  int m_min_col_width;
  evm_multimenu *m_menu_control; 
  int m_expression_display;
  void editorInit( const char ** headings, int rows = 20, int cols = 1); 
  
public : 
  HardwarePage( /* Widget cform */ ) {};  // constructor
  HardwarePage( Arg args[], Cardinal ac, Widget sheet, Widget cmd ); 
  ~HardwarePage ();  // destructor, dump data, pointers you've allocated.
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean,
			 SHUndoEvent *undoEvent=NULL );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col); 
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  int GetExpressionDisplay() { return m_expression_display; }
  void cut_cell ( int row, int col, char *str=NULL, Boolean isUndo=False ); //custom undo for pins, exprs
};


#endif

