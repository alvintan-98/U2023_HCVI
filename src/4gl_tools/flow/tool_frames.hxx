////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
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

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef Spreadsheet_H
#endif

#ifndef CACHE_TABLE_HXX
#include "ev_tree.hxx"
#include "TagAttribute.hxx"
#include "Mid.hxx"
#endif

#ifndef EVM_MULTIMENU_HXX
#endif

#ifndef SYMTAB_HXX
#endif



class spec_frame : public matrix_frame
{
  protected :

   Widget commandLine;      // id of command line widget
   Widget vScroll;          // id of vertical scrollbar widget
   Widget hScroll;          // id of horizontal scrollbar widget
   Widget dArea;            // id of drawing area widget

  public :

   spec_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
   ~spec_frame();  // destructor
   void simpleConnect();
   void setWindowExtents ( int width, int height, int update_on_shrink = True );
   void clearWindow();
   Widget getVsb() { return vScroll; }
   Widget getHsb() { return hScroll; }
   Widget getDa()  { return dArea; }
   Widget getCmd() { return commandLine; }
   iCOORD *get_coord() { return (local_coord); }
   int DragStart ( int xpos, int ypos, int modifier_key );
   void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
   void display (int x_entry, int y_entry );
};


// everyting magical
#define MJ_BUTTON_HEIGHT 136      // height to leave for the OK button in the selection resize handler

class MajorIdDlog
{
    Widget         m_dlog_box;
    Widget         m_main_form;
    Widget		   eValueLabel;		//Widgets of MajorId Dlog SPR144507
    Widget 		   eExpressionLabel;
    Widget		   eValueText;
    Widget 		   eExpressionText;
    Gcm            *m_global_gcm;
    EVO_FlowNode   *_newfnode;

    protected:

        // these two function create the main sections of the MajorIdDlog.
        // create_dlog is the over all dialog
        void create_dlog(Widget parent, const char * title, const char * dlog_name);
        void create_sheet(Widget parent);
        void enable_dlog(Widget box, Boolean enableOk, Boolean enableApply);
        Widget get_main_form() { return m_main_form;}

        EVO_FlowNode * get_newfnode() {return _newfnode;}


    public:

    // pass the parent for the dlog. Probably going to be a main_window variation
    // dlog_name is the X name of the dialog allowing for you to have multiples if
    // you needed and still be ok w/ GUITEST. by default dlog_name is majorIdDialog
    MajorIdDlog(Widget parent, Gcm *gcm, const char * dlog_name = NULL);
    ~MajorIdDlog();

    void RefreshAll(); // zap the cache and redraw on both sheets
    //  zap the cache and release all envision pointers -- must be semaphore free!!
    //  particularly for the overlay feature
    void SyncMajorIds();

    Widget GetDlog() {return m_dlog_box;}

    void Show();
    void Hide();

    static void map_major_id( Widget w, XtPointer client_data, XtPointer );
    static void ok_major_ids( Widget w, XtPointer client_data, XtPointer ); //SPR144507
    static void cancel_major_ids( Widget w, XtPointer client_data, XtPointer );
    static void resize_handler( Widget, XtPointer , XEvent *event);

};

////////////////////////////////////////////////////////////////////////////////////////
//
// Need a menu popup that has two tables of arbitrary length (presently
// there is only a single item in each but over time both lists will grow).
//
// The first list is called "Program Mode Settings" and contains the following fields:
//
// Number of elements is read with EV_CURTP -> GetNumberModeControls();
//
// 	Description		// read only string description, read from
//                                   EV_CURTP -> GetModeControlName(index);
// 	Default			// bool default setting, read only if Forced
//                                   value is true, read-write if Forced value
//                                   is false, read from EV_CURTP -> GetModeControlValue(index)
//                                   and set with EV_CURTP -> SetModeControl(index, value);
// 	Forced			// read only forced setting, read from
//                                   EV_CURPT -> GetModeControlForce(index);
//
//
// The second list is called "User Control Settings" and contains the following fields:
//
// Number of elements is read with EV_CURTP -> GetNumberUserControls();
//
// 	Description		// read only string description, read from
//                                   EV_CURTP -> GetUserControlName(index);
// 	Value			// read only bool setting, read from
//                                   EV_CURTP -> GetUserControlValue(index);
//
/////////////////////////////////////////////////////////////////////////////////
#ifndef CAL_OBJ_DLOG_HXX
#include <CalObjectDlog.hxx> // needed for EditorSheets...
#include "4gl_tools/flow/tool_globals.hxx"
#endif

// everyting magical
#define PRG_DESC_WIDTH     250  // width of the desc column, default col is calced, forced col is fixed too
#define PRG_FORCED_WIDTH   44  // width of the selection toggle column
#define USER_DESC_WIDTH    250  // default cal object name column width for the composition page

#define PRG_COL_DESC    0   // column number defines
#define PRG_COL_DEFAULT 1
#define PRG_COL_FORCED  2
#define USER_COL_DESC   0
#define USER_COL_VALUE  1

#define HEADER_ROW 1

class ModeSettingsDlog;

// tasatrya, SPR151526
class ConfigVariablesSheet : public EditorSheet
{
 protected:

  virtual void fillCache(StringList *calItems);
  virtual CacheCell *MakeHeadingCell(int column);
  void adjustColumns(Boolean suppressRedraw);
  evm_multimenu *createSheetMenu();
  virtual CacheCell *MakeFCell( const char* string );
  virtual CacheCell *MakeSCell( const char* string );
  virtual CacheCell *MakeTCell( const char* string );

 public:
  ConfigVariablesSheet (Gcm * gcm, ModeSettingsDlog *parent, Widget spreadsheet,
		    Widget hscrollBar, Widget vscrollBar);
  virtual ~ConfigVariablesSheet();
  virtual int GetNumOfDisplayCols();
  virtual int GetNumOfDisplayRows();
  virtual void setup_menu_0(int ss_row, int ss_col);
  void PostBGMenu(int , int , XEvent * event);
  Boolean StoreCellText(int ss_row, int ss_col, const char *text, Boolean, SHUndoEvent* );
  static void sheet_structure_handler( Widget, XtPointer data, XEvent *event);
  static void do_selection_menu( Widget w, XtPointer client_data, XmAnyCallbackStruct * );
  friend class ModeSettingsDlog;

  char m_szSection[4096];
};

class ModeSettingsDlog
{
 protected:
  Widget              m_dlog_box;
  Widget              m_main_form;
  StringList          *m_content_provider;
  evm_tab_manager     *m_tab_mgr;
  std::map<const char*, ConfigVariablesSheet*> m_pConfigVariablesSheetArray;
  Gcm                 *m_global_gcm;
  int                 m_iSectionCount;

  // these three function create the main sections of the CalObjectDlog.
  // create_dlog is the over all dialog
  void create_dlog(Widget parent, const char * title, const char * dlog_name);
  // add_selection_page creates the selection page
  void add_config_var_page(int page_num, const char * tab_name, const char * tab, Widget manager);
/*  // add_selection_page creates the selection page
  void add_program_page(int page_num, const char * tab_name, Widget manager);
  // add_composite_page creates the composite page
  void add_user_page(int page_num, const char * tab_name, Widget manager);*/
  virtual void fill_list();
  StringList * GetContentProvider() { return m_content_provider;}

 public:

  // pass the parent for the dlog. Probably going to be a main_window variation
  // dlog_name is the X name of the dialog allowing for you to have multiples if
  // you needed and still be ok w/ GUITEST. by default dlog_name is calibrationSelectionDialog
  ModeSettingsDlog (Widget parent, Gcm *gcm, const char * dlog_name = NULL);
  virtual ~ModeSettingsDlog ();

  void RefreshAll(); // zap the cache and redraw on both sheets
  void Sort();
  void FillCache();
  void ReDimension(Boolean suppressRedraw = False);
  void RedrawAll();
  Widget GetDlog() {return m_dlog_box;}
  void Show();

//  EditorSheet * GetProgramSheet() {return m_programSheet;}
//  EditorSheet * GetConfigVariableSheet() {return m_pConfigVariablesSheet;}
//  EditorSheet * GetUserSheet() { return m_userSheet; }
  static void map_dialog( Widget w, XtPointer client_data, XtPointer );
  static void change_dialog( Widget w, XtPointer client_data, XtPointer );
  static void resize_handler ( Widget, XtPointer , XEvent *event) ;
  friend class EditorSheet;
};

#endif

