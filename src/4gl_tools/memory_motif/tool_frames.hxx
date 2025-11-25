////////////////////////////////////////////////////////////////////////////////////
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

#ifndef _tool_frames_hxx_
#define _tool_frames_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif
#ifndef _motif_common_hxx_
#endif
#ifndef _ev_motif_common_hxx_
#include <ev_motif_common.hxx>
#endif
#ifndef SYMTAB_HXX
#endif
#ifndef _POINTER_BASE_
#endif

#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>

#ifndef MEMORY_DESCRIPTOR_HXX
#endif
#include <Xm/ScrollBar.h>
#include <spreadsheet.hxx>

#define ROW_0 0
#define ROW_1 1
#define ROW_2 2
#define ROW_3 3
#define ROW_4 4
#define ROW_5 5
#define COL_0 0
#define COL_1 1
#define COL_2 2
#define COL_3 3
#define COL_4 4
#define COL_5 5
#define COL_6 6
#define COL_7 7
#define ACCESS_RW 0
#define ACCESS_RO 1
#define ACCESS_WO 2

#define BGO_DEF1       BGO_I13
#define BGO_DEF2       BGO_19
#define BGO_OBJ_INDEX  BGO_20
#define BGO_MODE       BGO_21
#define BGO_SPECIAL    BGO_22
#define BGO_TRIANGLE   BGO_23
#define BGO_TRACKING   BGO_23

#define BGO_DISPLAY_NONE        0
#define BGO_DISPLAY_TRACK       1
#define BGO_DISPLAY_CHECK_SET   2
#define BGO_DISPLAY_CHECK_RESET 3

#define PERSONALITY_BUS         0
#define PERSONALITY_PINS        1
#define PERSONALITY_GENERAL     2

#define COLUMN_TYPE_BUSHEADER   10
#define COLUMN_TYPE_BUSFIELD    11
#define COLUMN_TYPE_BUSTYPE     12
#define COLUMN_TYPE_BUSLOG      13
#define COLUMN_TYPE_BUSSIZE     14
#define COLUMN_TYPE_PINHEADER   20
#define COLUMN_TYPE_PINID       21
#define COLUMN_TYPE_PINNAME     22
#define COLUMN_TYPE_GENLABEL1   30
#define COLUMN_TYPE_GENDATA1    31
#define COLUMN_TYPE_GENLABEL2   32
#define COLUMN_TYPE_GENDATA2    33
#define COLUMN_TYPE_NONE        -1

#define MENU_BUSHEADER   0
#define MENU_BUSFIELD    1
#define MENU_BUSTYPE     2
#define MENU_BUSLOG      3
#define MENU_BUSSIZE     4
#define MENU_PINHEADER   5
#define MENU_PINID       6
#define MENU_PINNAME     7
#define MENU_GENDATA     8
#define MENU_LAST        9

#define MAXX_STACK_EVENT    1000
#define SCROLL_BAR_WIDTH    20

class buss_table;

class base_table_state : public SpreadsheetInterface  // interface between ss and envision object it talks to.
{
protected:
  EV_MemoryDescriptor *local_object; // a pointer to the top object
  Gcm *local_gcm;    // pointer to colors, fonts
  evm_multimenu *local_menu;  // popup menu object
  int object_rows, object_cols; // the size of the abstract enVision object.
  int expr_display, site_display; // primitive display options.
  Widget m_cmdTextWidget; // track formula bar for hiding/showing
public:
  base_table_state( Widget sheet, Gcm * );
  virtual ~base_table_state();
  virtual evm_multimenu *get_menu();  // return menu object
  virtual void set_display_mode ( int value ); // display mode for expressions
  virtual int get_display_mode () { return expr_display; } // display mode for expressions
  virtual void set_site ( int value );
  virtual void set_object ( EV_MemoryDescriptor* );
  virtual EV_MemoryDescriptor* get_object();
  virtual Gcm *get_gcm() { return local_gcm; }
  virtual void resync_size();
  virtual void ShowFormulaBar();
  virtual void HideFormulaBar();
  virtual void AdvanceSeekCell(int direction);
  virtual void ResetSeekPosition();
  virtual void UpdateColumnWidths( int, int, Boolean, Boolean ) {}
  virtual void Unhide(int begin = -1, int end = -1, Boolean suppressRedraw=False);
  static void editor_structure_handler ( Widget, XtPointer data, XEvent *event );

};

class flem_table : public base_table_state
{
public :
  flem_table ( Widget,Widget,Widget,Widget, Gcm * );
  ~flem_table();

  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);

  Boolean FetchCellOverlap( int row, int col, int &toRow, int &toCol,
			    int &obscuringRow, int &obscuringCol);
  void resync_size();

  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void examine_expr ( int row, int col ); // for double click & others
  static void menu_genData ( Widget, XtPointer, XtPointer );
  static void menu_defview ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
};

class busspin_table : public base_table_state
{
private :
  int obj_row; // which row in the buss_table is selected
  buss_table *other_table;
public :
  busspin_table( Widget, Widget,Widget,Widget, Gcm * );
  ~busspin_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  int SetScrambling(const char *term);
  void set_object ( EV_MemoryDescriptor* );
  void set_obj_row ( int value );
  int get_obj_row();
  void set_other_table (buss_table *);
  buss_table *get_other_table();

  static void menu_pinName ( Widget, XtPointer, XtPointer );
  static void menu_scramble ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // use this as the (dynamic) object row in the bus table 1-14-05 VG
};

class buss_table : public base_table_state
{
private:
  busspin_table *busspins;
public :
  buss_table( Widget, Widget,Widget,Widget, Gcm * );
  ~buss_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );
  void set_busspins ( busspin_table *value ) {  busspins = value; }
  void set_select_row ( int row ); // to send busspin table a message to redraw
  static void menu_busField ( Widget, XtPointer, XtPointer );
  void EntryCellChange(int row, int col); // to fill out busspins sheet

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
  void ProcessInsertRows(int nRows, int atRow);  // ss undoable insert
  void ProcessDeleteRows(int nDeleted, int fromRow);
};


class dataaddr_table : public base_table_state
{
private :
  char which_bit;

public :
   dataaddr_table( Widget, Widget,Widget,Widget, Gcm * );
  ~dataaddr_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );
  char get_bit ();
  static void menu_daddress ( Widget, XtPointer, XtPointer );
  static void menu_dbit ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
};

class addrtxr_table : public base_table_state // addr tx rows
{
protected:
  Widget lookup_text;
public :
  addrtxr_table( Widget, Widget, Widget, Widget, Widget, Gcm * );
  ~addrtxr_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();

  int SetScrambling(const char *term);
  Boolean FetchCellOverlap( int row, int col, int &toRow, int &toCol,
			    int &obscuringRow, int &obscuringCol);
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );
  static void menu_at1 ( Widget, XtPointer, XtPointer );
  static void menu_at2 ( Widget, XtPointer, XtPointer );
  static void menu_at3 ( Widget, XtPointer, XtPointer );
  static void change_lookup_cb(Widget wid, XtPointer pobject, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
};

class addrtxc_table : public base_table_state // addr tx column
{
public :
  addrtxc_table( Widget, Widget,Widget,Widget, Gcm * );
  ~addrtxc_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  int SetScrambling(const char *term);
  Boolean FetchCellOverlap( int row, int col, int &toRow, int &toCol,
			    int &obscuringRow, int &obscuringCol);

  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );
  static void menu_at1 ( Widget, XtPointer, XtPointer );
  static void menu_at2 ( Widget, XtPointer, XtPointer );
  static void menu_at3 ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
};

class sector_table : public base_table_state // sectordefz 12-11-00 VG
{
public :
  sector_table( Widget, Widget,Widget,Widget, Gcm * );
  ~sector_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );

  void set_object ( EV_MemoryDescriptor* );
  static void menu_at1 ( Widget, XtPointer, XtPointer );
  static void menu_rowOp ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
  void ProcessInsertRows(int nRows, int atRow);
  void ProcessDeleteRows(int nDeleted, int fromRow);
};

class redundancy_table : public base_table_state // redundancydefz 12-11-00 VG
{
protected:
  Widget repair_omb;
  Widget repair_ref;
  char ** m_choices;
public :
  redundancy_table( Widget, Widget, Widget, Widget,Widget, Widget, Gcm * );
  ~redundancy_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void resync_size();
  void GenerateChoices( int row, int col, SHStyleData *style );
  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );
  static void menu_at1 ( Widget, XtPointer, XtPointer );
  static void menu_rowOp ( Widget, XtPointer, XtPointer );
  static void change_repair_solution ( Widget, XtPointer, XtPointer );
  static void change_repair_ref ( Widget, XtPointer, XtPointer );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
  void ProcessInsertRows(int nRows, int atRow);
  void ProcessDeleteRows(int nDeleted, int fromRow);
};

class lookup_table : public base_table_state // 03-20-01 VG
{
protected:
  Widget mydialog;
public :
  lookup_table( Widget, Widget,Widget,Widget, Widget, Gcm * );
  ~lookup_table();
  Boolean StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                        SHUndoEvent *undoEvent= NULL);
  char *FetchCellText (int row, int col, Boolean useValue, Boolean isCellOp );
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);

  void UpdateColumnWidths( int begin, int end, Boolean suppressRedraw,
                           Boolean overrideUser );
  void set_object ( EV_MemoryDescriptor* );

  int CustomUndoPreApply(UndoOperation *); // called at the beginning of undo Apply
  // values for encoding spreadsheetInferface identity into embedded undo 8-17-04 VG
  int GetContext1();
  int GetContext2(); // 1-12-05 VG
};


#endif

