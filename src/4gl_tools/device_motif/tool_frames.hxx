////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/CutPaste.h>
#include <Xm/DragDrop.h>
#include <Xm/AtomMgr.h>
#include <evm_multimenu.hxx>
#include <CacheTable.hxx>
#include "globalWid.hxx"
#include <UTL_SerMap.h>
#include <graphic_objects.hxx>
#include <Editorworks.hxx>
#include <evm_messagebox.hxx>  //86643 error handling dialog
#include <string>

#define NUM_STYLES 50
#define LEVEL_QUANTA   16
#define GROW_BY_SIZE 25
#define BS_LUT_CACHE_SIZE 55
#define TF_TREE_NA    0x00
#define TF_TREE_FILE    0x01
#define TF_TREE_FOLDER  0x02
#define TF_SELECT_NO    0x00
#define TF_SELECT_YES   0x01
#define TF_TREE_FOLDER_NADA    0x00
#define TF_TREE_FOLDER_NONE    0x01
#define TF_TREE_FOLDER_CLOSED  0x02
#define TF_TREE_FOLDER_OPENED  0x04
#define MAXX_STACK_EVENT 1000
#define NUM_ESTYLES 20
#define MAX_TRL                6

class TreeEditor;


//   ###   ####    ##   #   #  ####    ##   #    #
//  #      #   #  #  #  #   #  #   #  #  #   #  #
//  #      ####   ####   ###   ####   #  #    ##
//  #  ##  #   #  #  #    #    #   #  #  #    ##
//  #   #  #   #  #  #    #    #   #  #  #   #  #
//   ###   #   #  #  #    #    ####    ##   #    #
//// tag all kinds of data we get exposed to in the package tool
enum graybox_type
{
  gbt_graybox,
  gbt_pin,          // ???
  gbt_loadpin,      // packagepin object
  gbt_loadpin_conn, // packagepin connection object
  gbt_pingroup,     // pingroup object
  gbt_bus,          // not implemented yet...
  gbt_setup,        // setup editor
  gbt_calibration,  // calibration editor
  gbt_instanceMap,
  gbt_pintype,      // pintype editor/object
  gbt_adapter,      // loadboard object
  gbt_testprog,     // testprog object
  gbt_graphics,     // loadboard graphics
  gbt_hipower_editor, // High power editor
  gbt_sermap,
  gbt_site_sermap,
  gbt_pin_sermap,
  gbt_none          // squat.
};

enum sermap_icon
{
    SERMAP_ICON,
    SERMAP_PIN_ICON,
    SERMAP_SITE_ICON
};

class graybox
{
private :
  datablob *parent;               // if the data lives only in the context of another object
  graybox_type parent_data_type;  // what sort of data is contained
  datablob *data_source;          // where the data comes from <- put datablob here!
  graybox_type data_type;         // what sort of data is contained

public :
  // constructors
  graybox ( graybox_type = gbt_none, datablob *self = NULL ); // for self contained data types, or ones without parent relationships
  graybox ( graybox_type parent_type, datablob * parent_obj,
	        graybox_type obj_type, datablob *obj );  // for parented data sources
  graybox ( graybox* old ); // clone
  virtual ~graybox();

  graybox_type GetType() {return data_type;}      // return the type of data source
  graybox_type GetParentType() {return parent_data_type;} // return the type of parent data source, if any
  datablob *GetParent() {return parent;}
  datablob *GetObject() {return data_source;}

  // new methods to manage interactive use
  void SetObject ( datablob *obj = NULL ) { if ( data_source) delete data_source;  data_source = obj; }
  void SetOType  (graybox_type ntype = gbt_none ) { data_type = ntype; }
  void SetParent ( datablob *obj = NULL )  { if (parent) delete parent; parent = obj; }
  void SetPType  (graybox_type ntype = gbt_none ) { parent_data_type = ntype; }
  void Zap(); // sets the parent & object back to none, deletes and nulls pointers.
  void copy ( graybox* other ); // clone 7-18-02 VG
  void copy(  graybox_type parent_type, datablob *parent_obj,
                        graybox_type obj_type, datablob *obj  );
  const char *get_namm();

  // (semi)safe casts to get back native data types (only when in Object position).
  Loadboard *GetAB()
    {
      if ( data_type == gbt_adapter )
	return ( Loadboard*) ((datablob *)data_source)->get_base();
      else return NULL;
    }

  PackagePin *GetPackagePin()
    {
      if ( data_type == gbt_loadpin && data_source )
	return ( PackagePin *) ((datablob *)data_source)->get_base();
      else return NULL;
    }

  Connection *GetPinConnection()
    {
      if ( data_type == gbt_loadpin && parent_data_type == gbt_loadpin_conn )
	return ( Connection*) ((datablob *)parent)->get_base();
      else return NULL;
    }

  int GetPinConnectionNumber()
    {
      if ( data_type == gbt_loadpin && parent_data_type == gbt_loadpin_conn )
	return (int) ((datablob *)parent)->get_num();
      else return -1;
    }

  EVO_PinType *GetPinType()
    {
      if ( data_type == gbt_pintype )
	return ( EVO_PinType *) ((datablob *)data_source)->get_base();
      else return NULL;
    }

  Connection *GetConnection()
    {
      if ( data_type == gbt_loadpin_conn )
	return ( Connection*) ((datablob *)data_source)->get_base();
      else return NULL;
    }

  EVO_PinGroup *GetPinGroup()
    {
      if ( data_type == gbt_pingroup )
	return ( EVO_PinGroup *) ((datablob *)data_source)->get_base();
      else return NULL;
    }

   EVO_SetupConnection *GetSetup()
    {
      if ( data_type == gbt_setup )
	return ( EVO_SetupConnection *) ((datablob *)data_source)->get_base();
      else return NULL;
    }

  void *GetObjectPointer()
    {
      if ( data_source )
	return data_source->get_base();
      else return NULL;
    }
  void *GetParentPointer()
    {
      if ( parent )
	return parent->get_base();
      else return NULL;
    }
  const char *GetParentName()
    {
      if ( parent )
	return parent->get_namm();
      else return NULL;
    }
  UTL_SerMap *GetSerMap()
    {
        if ((data_type >= gbt_sermap) || (data_type <= gbt_pin_sermap))
            return (UTL_SerMap *)(((datablob *)data_source)->get_base());
        return NULL;
    }

  // ...
  // add all other returnable data types
  void DebugDump(); // 9-5-02 VG

};

// provides means to delete the contents of the tree node
// properly DO NOT ADD TO THIS CLASS.
class gb_tree_node : public tree_node
{
public:
  gb_tree_node( char ntype, void* ndata );
  ~gb_tree_node();
  void report();
};

// provides means to delete the contents of the tree house
// properly DO NOT ADD TO THIS CLASS.
class gb_tree_house : public tree_house
{
public:
  gb_tree_house(){};
  ~gb_tree_house(){};
  tree_node *create_node ( char ntype, void* ndata ); // creates  a folder|file and tags it with data.
};

//   ####   #####     ##    #    #  #    #           ####    ####   #    #   #####
//  #       #    #   #  #   #    #  ##   #          #    #  #    #  ##   #     #
//   ####   #    #  #    #  #    #  # #  #          #       #    #  # #  #     #
//       #  #####   ######  # ## #  #  # #          #       #    #  #  # #     #
//  #    #  #       #    #  ##  ##  #   ##          #    #  #    #  #   ##     #
//   ####   #       #    #  #    #  #    # #######   ####    ####   #    #     #


// encode ENOUGH information to figure out what to edit. 9/6/01 VG
// have no idea how much of this stuff we really need. Pulled from one
// of Val's samples. 4/4/02 MEM
class spawn_context
{
protected :
  // graybox *envision_object; // THE object
  // graybox *parent_object; // its parent object context
  // CAN NOT USE POINTERS! must get the actual data otherwise
  // it goes out of scope, and when it's re-used its crash code.
  graybox envision_object; // THE object
  graybox parent_object;   // its parent object context, if any

public :
  spawn_context();
  virtual ~spawn_context();
  virtual void set_basesymbol ( graybox *eo ) { envision_object.copy(eo); }
  virtual void set_parensymbol ( graybox *ao ) { parent_object.copy(ao); }
  virtual void *get_basesymbol () { return &envision_object; }
  virtual void *get_parensymbol () { return &parent_object; }
  virtual void DebugDump();
};

//  #### #   # ###  ### #####  ###  #### #####  ##  # #
//  #    #   # #    #     #    #  # #      #   #  # # #
//  #### ##### ###  ###   #    #  # ###    #   #### # #
//     # #   # #    #     #    #  # #      #   #  # # #
//     # #   # #    #     #    #  # #      #   #  # # #
//  #### #   # ###  ###   #    ###  ###    #   #  # # ####
// This class Morphs the spreadsheet into a multi-column editor suitable for
// MSD support
class SheetDetail : public SpreadsheetInterface
{

protected :
  Widget        m_editor_form;
  Widget        m_cmdTextWidget; // we need this for the showing.
  SHStyleData   m_estyles[NUM_ESTYLES]; // styles for the tree stuff
  int           m_row_height;
  int           m_min_col_width;
  char          **m_Column_Headings;
  int           m_widget_height;       // how big is high container?
  evm_multimenu *m_menu_control; // pop-up menu
  int           m_expression_display; // 6-17-02 VG

  virtual Widget get_eform();  // set up col 0 and all of the data structures
  virtual void   editorInit( const char ** headings, int rows = 20, int cols = 1,
			     shHeadings type = SH_NO_HEADING );
public :
  SheetDetail(  Widget eform );
  SheetDetail( Arg args[], Cardinal ac, Widget sheet, Widget eform,
	       const char ** ColumnHeadings,int rows, int cols,
	       shHeadings type = SH_NO_HEADING );
  virtual ~SheetDetail();  // destructor, dump data, pointers you've allocated.
  virtual void SetViewable(int view);
  virtual int IsSheetViewable();
  void UpdateSheetDimensions( int width, int height );

  virtual void AppendRow(void*){};
  virtual void InsertRow(void*, Boolean doRedraw = True){doRedraw = doRedraw;};
  virtual void ShowFormulaBar();
  virtual void HideFormulaBar();
  virtual void Refresh ( int ); // was update_ed this should virtual!! - it is now.
  static  void editor_structure_handler ( Widget widget, XtPointer data, XEvent *event);
  virtual void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  virtual int GetExpressionDisplay() { return m_expression_display; }
  virtual Widget GetSheetWidget() { return GetWidget(); } // 7-19-02 VG
  virtual void ExamineObject(void *) {};
  virtual void scrollto(const char*) {};
  virtual void resync_size();
  virtual void UpdateColumnWidths( Boolean, Boolean ) {};
  virtual void InsertUndoEvent( SHUndoEvent * undoEvent, int row, int col,
				const char *new_string, int add_row );
  virtual void Unhide( int begin = -1, int end = -1, Boolean suppressRedraw=False );

};
//  #### #   # ###  ### #####  ### ###  # ##### ##  ####
//  #    #   # #    #     #    #   #  # #   #  #  # #   #
//  #### ##### ###  ###   #    ### #  # #   #  #  # ####
//     # #   # #    #     #    #   #  # #   #  #  # #   #
//     # #   # #    #     #    #   #  # #   #  #  # #   #
//  #### #   # ###  ###   #    ### ###  #   #   ##  #   #
// This class Morphs the spreadsheet into a multi-column editor suitable for
// MSD support
class XMLEvtHandler;

class SheetEditor : public SheetDetail
{
protected :
  char          *m_Name;


public :
  SheetEditor ( Widget sheet, Widget eform );
  SheetEditor( Arg args[], Cardinal ac, Widget sheet, Widget eform,
	       const char * EditorName, const char ** ColumnHeadings,
	       int rows, int cols );
  virtual ~SheetEditor();  // destructor, dump data, pointers you've allocated.
  virtual void AdvanceSeekCell( int dir );
  virtual void ResetSeekPosition ();
  virtual const char * GetEditorName() {return m_Name;}
  virtual Boolean CCPOk() { return True; }
  virtual void UpdateDisplay();
};



extern "C" {
  typedef int (*FunctForSort)( const void *tx1, const void *tx2 );
}

//  ####  #####   ####  #   #  ####  ####  ####
//  #   # #    #  #  #  #   #  #     #     #   #
//  ####  #####   #  #  #   #  ####  #     #   #
//  #   # #    #  #  #  # # #     #  ####  ####
//  #   # #    #  #  #  ## ##     #  #     #   #
//  ####  #    #  ####  #   #  ####  ####  #   #
// This class Morphs the SpreadsheetInterface into a single column browser
class Browser : public SpreadsheetInterface {
  // set up column 0 and all of the data structures
  void browserInit( const char ** headings, int rows = 20, int cols = 1 );

protected:
  tree_house    *m_DataSource;          // data in tree form
  SHStyleData   m_estyles[NUM_ESTYLES]; // styles for the tree stuff
  int           m_row_height;
  int           m_min_col_width;
  int           m_text_length;
  Dimension     m_pane_width;
  char          **m_Column_Headings;
  int           m_widget_height;       // how big is high container?
  char          *m_Name;
  evm_multimenu *m_menu_control; // pop-up menu
  Time     	lastClick;   // time for the double click
  int           clickRow;    // last row clicked for double click
  char *        m_active_load_board;
  int	        m_ignore_update;

  // ascending alpha, desc. alpha, none.
  // int (*m_sort_function)( const void *tx1, const void *tx2 );
  FunctForSort  m_sort_function;

  void                    resync_size();
  virtual void*           unwrap_object( void *obj);
  virtual int             get_nodeLevel(tree_node * tn) { return tn->get_level();}
  virtual evm_multimenu   *createSheetMenu();
  int ss2ds( int ss_row );   // convert from ss row to datasource row numbering
  int ds2ss( int ds_row );   // convert from datasource row to ss row numbering

public :
  Browser( Arg args[], Cardinal ac, Widget sheet, int rows = 1, int cols = 1 );
  virtual ~Browser();    // destructor, dump data, pointers you've allocated.

  // spreadsheet overrides etc.
  void        FetchCellStyle( int row, int col, SHStyleData *style );
  char        *FetchCellText( int row, int col, Boolean useValue, Boolean isCellOp );
  Boolean     StoreCellText( int, int, const char *, Boolean, SHUndoEvent *undoEvent=NULL )
    {return True;}
  Boolean     MouseEvent( int row, int col, XEvent *event );
  void        DrawCell( int row, int col );
  void        PostBGMenu( int row, int, XEvent *event );
  void        EntryCellChange( int row, int col );
  Boolean 	  CanEntryCellChange(int row, int col);

  void        AdvanceSeekCell( int dir );
  void        ResetSeekPosition();

  // browser data handling
  void    load_basesymbol( graybox *bs, boolean supressRedraw = False );
  void    UpdateBrowserDimensions( int width, int height );
  static void browser_structure_handler( Widget widget, XtPointer data, XEvent *event );
  void    defolder_obj1( tree_node *parent, void * );
  void    ResyncObject( const char * child_name = NULL );
  void    SetBrowserToChild( const char *child_name, const char *parent_name = NULL );
  Boolean SetBrowserToPath( char **trl );
  char ** GetLocator();

  // node information
  tree_node* get_root();
  void 	select_clear();
  int 	select_number();
  int 	get_selected_items ( tree_node **buffer );
  void 	make_eref_from_selected( char *, char *, int );
  void 	range_select_from_row( int );
  int 	is_folder ( tree_node *target );
  int 	is_folder_open ( tree_node *target );
  const char *get_object_name ( void * ); // penetrate hidden object data.
  tree_house *getDataSource ();
  tree_node *findChild ( tree_node *parent, const char *child_name, int &row, bool forceExpand=true );
  int num_children( tree_node *parent);
  int CopyState(tree_node *src, tree_node *target);
  void 	reload_target_object();
  void  doubleClickIt(int row, int col);
  // SPR 112323 02-21-2007 MEM
  graybox_type getRowGrayboxType(int row);
  const char * getRowLoadboardString(int row);

  void  clear_no_sem(); // 88214 object overlay work

  // changed signature to be able to check for double clicks in the toggle event LTXun25773 02-26-03 MEM
  virtual int toggle_folder_state( int row, int bgox, XEvent* event ); // select, open/close
  void 	sort_folder( tree_node *target );
  void 	Sort( Boolean reReadData ); // sort the object data... if reReadData is True then reload
  void 	Expand(); // expand all folders
  void 	Collapse(); //close all folder
  void 	SetMenuSelected( int menu_number, int item_no, Boolean bSet );
  void  setPath( tree_node *target, graybox_type gbt_type );

  // SPR 112323 02-21-2007 MEM
  const char * GetSavedActiveLoadboard() {return m_active_load_board;}
  void SetSavedActiveLoadboard(const char * name);
  // called by ChangeActiveLoadboardOk to do the actual work of setting the active adapterboard
  void SetActiveLoadboard(int row);

  // message box callbacks
  // SPR 112323 02-21-2007 MEM
  static void ChangeActiveLoadboardOk(Widget, XtPointer, XtPointer);
  // popup menu callbacks
  static void menu_1( Widget widget, XtPointer client_data, XmAnyCallbackStruct *data );
};

enum PINSS_COLUMN_NAMES
{
  PINSS_COMMON = 0,
  PINSS_BUS = 0,
  PINSS_PINTYPE,
  PINSS_PPID,
  PINSS_COMMENT,
  PINSS_RESOURCE_TYPE,
  PINSS_INSTRUMENTS,
  PINSS_RES_SITE1,    // this is the first site column, all remaining columns are site columns
};

enum PINSS_MENUS
{
  PINSS_MENU_PINNAME = 0,
  PINSS_MENU_PPID,
  PINSS_MENU_SHAPE,
  PINSS_MENU_PINTYPE,
  PINSS_MENU_COMMENT,
  PINSS_MENU_RES,
  PINSS_MENU_INSTR,
  PINSS_MENU_TSCH,
  PINSS_MENU_SORT1,
  PINSS_MENU_SORT2,
  PINSS_MENU_SORT3,
  PINSS_MENU_ROW,
  PINSS_MENU_LAST
};


class adata_map;
class cell_map;
class was_list;

class AdaptersPage : public SheetEditor
{
public :

  AdaptersPage( Arg args[], Cardinal ac,  Widget sheet, Widget eform,
				const char * EditorName  ); // constructor
  virtual ~AdaptersPage();  // destructor, dump data, pointers you've allocated.
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void SelectionChange(); // do header sort stuff
  Boolean FetchCellOverlap(int row, int col,
				    int &toRow, int &toCol,
				    int &obscuringRow, int &obscuringCol);
  void Remap();
  void ExamineObject(void * object);
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  void DeletePinRow( int row, Boolean suppressRedraw );
  void SaveText( FILE *fp );// 86847 5-14-04 MEM save adapter text to file
  void perform_sort ( int row, int col, Boolean isUndo=False, Boolean noflip=False );
  // everybody should filter to here.

  static void do_spreadsheetrow_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetpinname_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetppid_menu ( Widget, XtPointer, XtPointer);
  static void do_spreadsheettsch_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetpintype_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetmux_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetdiff_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetcomment_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheetresource_menu ( Widget, XtPointer, XtPointer );
  static void do_spreadsheet_instruments_menu ( Widget, XtPointer, XtPointer );
  static void do_sort1_menu ( Widget, XtPointer, XtPointer );
  static void do_sort2_menu ( Widget, XtPointer, XtPointer );
  static void do_sort3_menu ( Widget, XtPointer, XtPointer );
  int get_sort_col () { return sort_col; }
  void set_sort_col ( int new_col ) { sort_col = new_col; }
  int get_sort_type () { return sort_type; }
  void add_new_pins( int, int last = -1);
  cell_map ** get_flattened( int& count, was_list* wl );
  void unflatten( int count, cell_map**flat, was_list *wl );
  void ClearCacheData();//SPR 99003 Clear the cache data
  void EntryCellChange(int row, int col);
  void setInstrumentSourceWidget(Widget* widget ){m_InstrumentSource = widget;};
  Widget* getInstrumentSourceWidget(){return m_InstrumentSource;};

protected :
  adata_map *local_pins;
  graybox adapter;
  int sort_col;
  int sort_type;
  Widget* m_InstrumentSource;

private:
  PackagePin *lookup_pin ( int index ); // find a pin entity.
  void * get_object();
  virtual evm_multimenu * createSheetMenu();
  int find_object_row( PackagePin * xpin );
};


class undoColSort : public UndoOperation
{
protected:
  AdaptersPage *target_sheet;
  was_list *was;
  char ** m_trl;

public:
  undoColSort ( AdaptersPage *page, const char *title, was_list *wl, char **trl );
  virtual ~undoColSort();
  undoApplyResult Apply(UndoList*);
  char ** copyTRL(char ** original);

};


enum PINGROUP_COLS
{
  PG_NAME,
  PG_PINS,
  PG_LASTCOL
};

class PingroupsPage : public SheetEditor
{
public :
  PingroupsPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
				 const char * EditorName ); // constructor
  virtual ~PingroupsPage();  // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void * object);
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  void resync_size();
  void InsertRow(void*, Boolean doRedraw = True);
  void AppendRow(void*);
  static void do_pingroups_name_menu ( Widget, XtPointer, XmAnyCallbackStruct *);
  static void do_pingroups_menu( Widget, XtPointer, XmAnyCallbackStruct *);
  void SelectionChange(); // do header sort stuff
  void EntryCellChange(int row, int col); // 7-17-02 VG
  void perform_sort ( int row, int col ); // everybody should filter to here.
  Boolean CCPOk();

private:
  evm_multimenu *createSheetMenu();
  PointerKeeper<graybox>local_pingroups;
};

enum PINTYPE_COLS
{
  PTY_NAME,
  PTY_DIRECTION,
  // PTY_MUX, removed 133787
  PTY_TYPE,
  PTY_COMMENT,
  PTY_LASTCOL
};

class PintypesPage : public SheetEditor
{
public :
  PintypesPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
				const char * EditorName ); // constructor
  virtual ~PintypesPage();  // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void * object);
  void InsertRow(void*, Boolean doRedraw = True);
  void AppendRow(void*);
  void SelectionChange(); // temp to make paramater sheet change
  void EntryCellChange(int row, int col); // 7-15-02 VG
  void perform_sort ( int row, int col ); // everybody should filter to here.
  Boolean CCPOk();
  void UpdateColumnWidths( Boolean suppressRedraw,
                           Boolean overrideUser );
  void SetHighPowerToggle( Boolean is_power );
  static void do_name_menu ( Widget widget, XtPointer , XtPointer );
  static void do_comment_menu ( Widget widget, XtPointer , XtPointer );
  void ClearSubeditors(); // 130946 packagetool crashes after pintype delete
  void SetParametersToggle ( Boolean show ); //133787 more modularity
  Boolean HasSerdesBehaviorFlags(EVO_PinType *) const; // true for serdes or behavior flags


private:
  Dimension m_height;
  evm_multimenu *createSheetMenu();
  PointerKeeper<graybox>local_pintypes;
};

class HighPowerPage : public SpreadsheetInterface
{
protected :
  Widget m_cmdTextWidget; // we need this for the showing.
  evm_multimenu *m_menu_control; // pop-up menu
  int m_expression_display; // 6-17-02 VG
  char          **m_Column_Headings;
  evm_multimenu *createSheetMenu();
  void editorInit( const char ** headings, int rows = 20, int cols = 1);
  void resync_size();

public :
  HighPowerPage( Arg args[], Cardinal ac, Widget sheet, Widget cmd ); // constructor
  virtual ~HighPowerPage();  // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void* object );
  void SelectionChange(); // temp to make paramater sheet change
  void EntryCellChange(int row, int col); // 7-15-02 VG
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );

  static void do_high_power_name_menu( Widget widget, XtPointer , XtPointer );
  static void highpower_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event );
  void ClearEditor(); // 130946 packagetool crashes after pintype delete

private:
  EVP_BasePowerPinType * local_highpower;
  int m_num_objects;
  ev_RTLS_pin_type m_local_type; // 100657 AE 110607
};

class HighPowerEditorPage : public SheetDetail
{
public :
  HighPowerEditorPage( Arg args[], Cardinal ac, Widget sheet, Widget eform ); // constructor
  virtual ~HighPowerEditorPage();  // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void* object);
  void InsertRow(void*, Boolean doRedraw = True);
  void AppendRow(void*);
  void SelectionChange(); // temp to make paramater sheet change
  void EntryCellChange(int row, int col); // 7-15-02 VG
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );

  static void do_select_menu ( Widget widget, XtPointer, XtPointer );
  EVP_BasePowerPinType *get_hip(); // 100271
  void ClearEditor(); // 130946 packagetool crashes after pintype delete

private:
  //evm_multimenu *createSheetMenu();
  void createSheetMenu();
  EVP_BasePowerPinType * local_highpower_editor;
};


// the types of cells in the SerDesParameters
enum HSIO_SS_COLS
{
  etHSIO_COUPLING_LBL,
  etHSIO_COUPLING_VAL,
  etHSIO_SYNCWORD_LBL,
  etHSIO_SYNCWORD_VAL,
  etBEHAVIORFLAG_LBL, // added for BehaviorFlags 133787
  etBEHAVIORFLAG_VAL,
  etHSIO_LAST_COL
};

// map of cells in the sheet
class sbf_cell
{
public:
  HSIO_SS_COLS m_celltype; // type of cell
  int m_row;  // row position in sheet
  int m_col;  // column position in sheet
  int m_bfindex; // if its a BehaviorFlags, what index
  sbf_cell (HSIO_SS_COLS ct, int row, int col, int sbfi ) // ctor
    : m_celltype(ct),m_row(row),m_col(col), m_bfindex(sbfi)
  {
  }
  ~sbf_cell() { }
  HSIO_SS_COLS get_type() const { return m_celltype; }
  int get_row() const { return m_row; }
  int get_col() const { return m_col; }
  int get_index() const { return m_bfindex; }
};

class SerDesParameters : public SheetDetail
{
    EVO_PinType*                m_pPinType;
    static const EVP_Coupling   ms_defaultPinCoupling;
    std::vector <sbf_cell> m_cells;
public :

    SerDesParameters( Arg args[], Cardinal ac, Widget sheet, Widget eform );
    virtual ~SerDesParameters();

    void FetchCellStyle( int row, int col, SHStyleData *style);
    char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
    void ExamineObject(void* object);
    void ClearEditor(); // brought in at the PMOS->UTL rebase to adjust for 130946 packagetool crashes after pintype delete
    bool IsValid();

    void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
    static void pintype_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event );

    // merge serdes and behaviorflag access 133787
    HSIO_SS_COLS get_cellmap_type ( int row, int col ); // return cell type for coord
    int get_cellmap_index ( int row, int col ); // return bfindex for coord
    void encode_cellmap ( HSIO_SS_COLS ct, int count, int sbfi=-1 ); // fill up cellmap
};


enum PARAMETER_COLS
{
  PTY_PARAMETER,
  PTY_MIN,
  PTY_MAX
};

class PintypeParameters : public SpreadsheetInterface
{
protected :
  Widget m_cmdTextWidget; // we need this for the showing.
  evm_multimenu *m_menu_control; // pop-up menu
  int m_expression_display; // 6-17-02 VG
  char          **m_Column_Headings;
  graybox ptsource;
  evm_multimenu *createSheetMenu();
  void editorInit( const char ** headings, int rows = 20, int cols = 1);
  void resync_size();

public :
   PintypeParameters ( Arg args[], Cardinal ac, Widget sheet, Widget cmd );
  ~PintypeParameters();  // destructor, dump data, pointers you've allocated.

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void FetchCellStyle( int row, int col, SHStyleData *style);
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void *object);
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }
  int GetExpressionDisplay() { return m_expression_display; }
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );

  static void do_pintypemin_menu ( Widget, XtPointer, XtPointer );
  static void do_pintypemax_menu ( Widget, XtPointer, XtPointer );
  void Refresh() {  RedrawAll();}

  static void pintype_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event );
  void ClearEditor(); // 130946 packagetool crashes after pintype delete
  EVO_PinType *GetObject(); // 130946 packagetool crashes after pintype delete

};


enum CALIBRATION_COLS
{
  CAL_NAME,
  CAL_FACTOR
};


class CalibrationsPage : public SheetEditor
{
public :
  CalibrationsPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
					const char * EditorName ); // constructor
  virtual ~CalibrationsPage();  // destructor, dump data, pointers you've allocated
  void FetchCellStyle( int row, int col, SHStyleData *style );
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* undoEvent = NULL );
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void *object);
  void EntryCellChange(int row, int col );
  Boolean CCPOk();
  static void do_caltc_menu ( Widget, XtPointer , XtPointer );
  static void do_calexpr_menu ( Widget, XtPointer , XtPointer );
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  void resync_size();
  void DeleteCalRow( int row, Boolean suppressRedraw = False );
  void SetExpressionDisplay ( int value ) { m_expression_display = value; }

private:
  evm_multimenu *createSheetMenu();
  graybox absource;
  int m_num_objects;
  int m_expression_display;
};

enum INSTANCE_COLS
{
  INS_INSTANCE,
  INS_SITES
};


class InstanceMapsPage : public SheetEditor
{
public :
  InstanceMapsPage( Arg args[], Cardinal ac, Widget sheet, Widget eform, const char * EditorName );
  virtual ~InstanceMapsPage();
  void FetchCellStyle( int row, int col, SHStyleData *style );
  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void EntryCellChange(int row, int col);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* undoEvent = NULL );
  void resync_size();
  void ExamineObject(void *object);
  static void do_instance_menu ( Widget, XtPointer , XtPointer );
  void PostBGMenu(int row, int, XEvent *event);

  

private:
    evm_multimenu *createSheetMenu();
    graybox absource;
    int m_num_objects;
    int m_expression_display;
};


#define EVDT_INTERFACE_EDIT_AB  10
#define EVDT_INTERFACE_EDIT_PP  11
#define EVDT_INTERFACE_EDIT_PG  12
#define EVDT_INTERFACE_VARY     13
#define EVDT_INTERFACE_LOG      14
#define EVDT_INTERFACE_VOM      15

class GraphicsPage : public SheetEditor
{
public :
  GraphicsPage( Arg args[], Cardinal , Widget , Widget,
				const char * EditorName ); // constructor
  virtual ~GraphicsPage(); // destructor, dump data, pointers you've allocated
  void ExamineObject(void *object);
  void log_widgets ( Widget, Widget,Widget,Widget,  Widget,Widget,Widget );
  static void x_events ( Widget drawing_area, XtPointer client, XEvent *event );
  void init_gfx();
  node_list *get_head() { return head; }
  int get_mode () { return internal_mode; }
  void set_mode ( int ); // change the mode in the graphics editor
  int get_draw_type () { return add_object_type; }
  void set_draw_type ( int ); // change the object in the graphics editor
  int get_draw_fg () { return object_fg; }
  void set_draw_fg ( int ); // change the fg color in the graphics editor
  int get_draw_keep () { return  keeper; }
  void set_draw_keep ( int ); // keep selection in the graphics editor
  Loadboard *getAB();  // GetAB()
  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scrollbar actions
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * ); // scrollbar actions

  //defeature unused items
  char *FetchCellText(int , int , Boolean , Boolean ) { return NULL; }
  Boolean StoreCellText( int , int , const char * , Boolean, SHUndoEvent* ){ return (Boolean)0; }
  void ShowFormulaBar() { ; }
  void HideFormulaBar() { ; }
  void Refresh ( int ); // 81709 04-22-2004 MEM
  void UpdateTreeDimensions(int, int ) { ; }

protected:
  void editorInit( const char **, int, int, shHeadings ) { ; }
  void resync_size() { ; }

private:
  graybox lbsource;
  node_list *head; // legacy pandora's box of graphics
  sCOORD *CO;
  Widget Da, Vsb, Hsb, Edit;
  Widget Oomb, Comb, Keepsel;
  int done_init;
  int internal_mode, add_object_type, object_fg, keeper;
};



///// pin spreadsheet IIa support 7-18-03 VG
class cell_map
{
protected :
  int objrow;  // counting row number, what count it is depends on the sort...
  int objcon; // which connection number this row is
  int objmax; // the total number of connections for this pin
  PackagePin *ppin; // PackagePin pointer
  int uuid; // absolute position in object (order read in)

public:
  cell_map ( int n1=-1, int n2=0, int n3=0, PackagePin *n4=NULL );
  ~cell_map();
  void set_row ( int );  // preceived object row number ?
  void set_con( int );   // which con number it is
  void set_max( int );   // total number of cons in this loadpin
  void set_ppin(PackagePin *);
  int get_row();
  int get_con();
  int get_max();
  PackagePin *get_ppin();
  int get_uuid() { return uuid;}
  void set_uuid(int new_uuid) {uuid = new_uuid;}
  void DebugDump();
};


class was_list {
    int     *list; // mapping list
    int     listSize;
    int     reverse;
    int     mode;
    int     col;
    char    *label;

public:
    was_list( const char *iLabel, int icol, int imode, int ireverse );
    ~was_list();

    int get_size() {return listSize;}
    int get_col() {return col;}
    int get_mode() {return mode;}
    int get_reverse() {return reverse;}
    int get_was_row( int irow );

    const int *get_list() {return list;}
    const char *get_label() {return label;}

    int init( int size );
    void set( int irow, int iuuid );
    cell_map * get_cell( int icell, int max_cell, cell_map**map);

};

// this class is to make a map between the native object rows and
// contents into the regular 1:1 row col mappin of the spreadsheet.
class adata_map : public pointer_base
{
protected :
  cell_map* alloc_node ();
  void dealloc_node ( int at_index );
  AdaptersPage *sheet;      // we sometimes need to tell the sheet somethin
  Loadboard *loadboard; // the pointer to the currently edited adapterboard
  int num_sites;

public :
  adata_map(); // constructor
  virtual ~adata_map (); // destructor
  void set_loadboard ( Loadboard * ); // access to loadboard ptr
  void set_sheet ( AdaptersPage *);   // access to sheet ptr
  void remap_object_to_sheet(); // walk down object "rows" and fix the internal rowmap to match.
  int get_num_sites() { return num_sites; } // so we know how wide the panel should be
  cell_map ** get_flattened(int& resultant_size, was_list * wl); // creates a flattened copy of the array
  void unflatten( int count, cell_map**flat, was_list *wl );

  void recalculate() {calculate_internals();} // get access
  // sheet view of things...
  int num_rows_sheet(); // how many map/sheet rows are created.
  cell_map* get_row_sheet ( int );  // returns a map/sheet row
  int get_object_row ( int sheet_row ); // what object index does this map/sheet row point at?
  int get_object_con ( int sheet_row ); // which con# in the object row does this point at?
  void remove_unused_rows ( int from );
  void insert_row_sheet ( int position, int objrow=-1, int objcon=0, int objmax = 0, PackagePin *pp = NULL, int iuuid = -1 ); // inserts a map/sheet row
  void delete_row_sheet ( int position );  // removes a map/sheet row
  void move_rows_sheet ( int fromRow, int toRow, int targetRow ); // move rows around - or can we just remap?

  // sheet i/o
  int is_primary ( int sheet_row_num, int &maxcon );
  int is_overlap ( int sheet_row_num, int &sentinal );
  void set_object_text ( int sheet_row, int sheet_col, const char *text,
                          SHUndoEvent* undoEvent = NULL ); // for inside sheet store cell text
  std::string get_object_text ( int sheet_row, int sheet_col );  // for sheet fetch cell text

  // object view of things
  int num_rows_object(); // number of object rows.
  void insert_row_object ( int position ); // inserts a row in the object
  void delete_row_object ( int position ); // deletes a row from the object
  int num_cons_in_row ( int position ); // is row in the object inherited
  void add_con_in_row( int ); // adds a additional segment to the row in the object.
  void remove_con_in_row( int ); // removes segment to the row in the object.

  void Zap();
  void row_sort ( int (*compar)(const void *, const void *, void*), was_list* wl, void* sort ); // 7-10-02 VG
};


enum TOC_COLS
{
  TOC_NAME,
  TOC_NUMPINS,
  TOC_NUMSITES,
  TOC_COMMENTS
};

class TocPage : public SheetEditor
{
public :

  TocPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
		   const char * EditorName ); // constructor
  virtual ~TocPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style);
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void*); // collect objects...
  static void menu_1( Widget, XtPointer , XtPointer );
  static void menu_2( Widget, XtPointer , XtPointer );
  static void menu_3( Widget, XtPointer , XtPointer );
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  void resync_size();
  Boolean CCPOk();
  void empty_out(); // 88214

private:
  evm_multimenu *createSheetMenu();
  PointerKeeper<graybox>local_adapters;

  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click

};



enum SETUP_COLS
{
  SETUP_NAME,
  SETUP_ONCONNECT,
  SETUP_ONDISCONNECT
};

class SetupsPage : public SheetEditor
{
public :
  SetupsPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~SetupsPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void PostBGMenu(int row, int, XEvent *event);
  void ExamineObject(void * object);
  static void do_row_menu ( Widget, XtPointer , XtPointer );
  static void do_routine_menu ( Widget, XtPointer , XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  void examine_testmethod( int row, int col );
  void EntryCellChange(int row, int  );
  Boolean CCPOk();

private:
  evm_multimenu *createSheetMenu();
  PointerKeeper<graybox>local_setups;
};

enum PINSITE_SERMAP_COL {
    SERMAP_NAME = 0,
    SERMAP_SITE1
};

class PinSiteSerMapPage : public SheetEditor
{
public :
  PinSiteSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~PinSiteSerMapPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_row_menu ( Widget, XtPointer , XtPointer );
  static void do_name_menu ( Widget, XtPointer, XtPointer );
  static void do_site_menu ( Widget, XtPointer , XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
  void empty_out();
private:
  evm_multimenu *createSheetMenu();
  void setupRowMenu(int row, int col);
  void setupNameMenu(int row, int col);
  void setupSiteMenu(int row, int col);
  int numSites();
  PointerKeeper<graybox>local_sermaps;
  Loadboard *lb;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click

};

enum REF_SERMAP_COL {
    REFSERMAP_NAME = 0,
    SM_NAME
};
class RefSerMapPage : public SheetEditor
{
public :
  RefSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~RefSerMapPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_row_menu ( Widget, XtPointer , XtPointer );
  static void do_name_menu ( Widget, XtPointer , XtPointer );
  static void do_refexpr_menu ( Widget, XtPointer, XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
  void empty_out();
private:
  void setupRowMenu(int row, int col);
  void setupNameMenu(int row, int col);
  evm_multimenu *createSheetMenu();
  PointerKeeper<graybox>local_refSerMaps;
  Loadboard *lb;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click
};



#include "expat.h"

/**
 * Base class for event handlers.
 */
class XMLEvtHandler
{
public:

	XMLEvtHandler();
	virtual ~XMLEvtHandler() {}

	virtual void OnPostCreate(void);
	virtual void OnStartElement(const XML_Char* name, const XML_Char** attrs);
	virtual void OnEndElement(const XML_Char* name);
	virtual void OnCharacterData(const XML_Char* data, int len);
	virtual void OnProcessingInstruction(const XML_Char* target, const XML_Char* data);
	virtual void OnComment(const XML_Char* data);
	virtual void OnStartCdataSection(void);
	virtual void OnEndCdataSection(void);
	virtual void OnDefault(const XML_Char* data, int len);
	virtual bool OnUnknownEncoding(const XML_Char* name, XML_Encoding* pInfo);
	virtual void OnStartNamespaceDecl(const XML_Char* prefix, const XML_Char* uri);
	virtual void OnEndNamespaceDecl(const XML_Char* prefix);
	virtual void OnXmlDecl(const XML_Char* version, const XML_Char* encoding, bool isStandalone);
	virtual void OnStartDoctypeDecl(const XML_Char* doctype, const XML_Char* sysId, const XML_Char* pubId, bool hasInternalSubset);
	virtual void OnEndDoctypeDecl(void);
};

class XMLParser
{
private:

	XML_Parser     m_parser;
	XMLEvtHandler* m_pHandler;

public:

	XMLParser(XMLEvtHandler* pHandler);

	~XMLParser();

	/**
	 * Create a new parser.
	 */
	bool Create(const XML_Char* encoding = NULL, const XML_Char* sep = NULL);

	/**
	 * Destroy the current parser, if any.
	 */
	void Destroy(void);

	/**
	 * Parse the data pointed to by buf.
	 */
	bool Parse(const char* buf, size_t len, bool isFinal = true);

	/**************************** Parser callback enable/disable methods **/

	/**
	 * Enable/Disable the start element handler.
	 */
	void EnableStartElementHandler(bool enable = true);

	/**
	 * Enable/Disable the end element handler.
	 */
	void EnableEndElementHandler(bool enable = true);

	/**
	 * Enable/Disable the element handlers.
	 */
	void EnableElementHandler(bool enable = true);

	/**
	 * Enable/Disable the character data handler.
	 */
	void EnableCharacterDataHandler(bool enable = true);

};

class PinSerMapPage;
class PinSerMapXMLEvtHandler : public XMLEvtHandler
{
protected:
    PinSerMapPage * _sheet;

    EV_String m_element;
    int m_main_row;
    int m_sub_row;
    int  m_sheet_row;
    int  m_mode;
    char * m_label;
    int m_group_id;
    Boolean m_keep_going;
 public:
	PinSerMapXMLEvtHandler(PinSerMapPage * sheet);
    ~PinSerMapXMLEvtHandler();
    virtual void SetLabel(const char * label);
    virtual void SetGroupId(int groupId){m_group_id = groupId;}
    virtual int GetGroupID(){return m_group_id;}
    virtual const char * GetLabel(){return m_label;}
    /** collect the element name for use in OnCharacterData() */
    /** retrieve the name of the current element name */
    void SetElement( const char * );

    virtual int getSelectionRow(int& ss_row);
    virtual int getSelectionRow();
    virtual int getMainRow(int ss_row);
};



class PinSerMapXmlParser : public PinSerMapXMLEvtHandler
{
 private :
     char * m_pin_string;// so we know if we have an empty pin string during undo

  protected:

 public:
  PinSerMapXmlParser(PinSerMapPage *sheet );
  virtual ~PinSerMapXmlParser();

  /** Called when a start element is encountered. `name' contains name of
      the element, and `attrs' element's attributes. `attrs' is an array
      of strings, each a pair with the attribute name first, with its
      value in the element following.
  */
  void OnStartElement(const XML_Char* name, const XML_Char** attrs);

  /** Called when an end element is encountered. See above.
   */
  void OnEndElement(const XML_Char* name);

  /**  A block of plain text. -- note, it will need white space removed */
  void OnCharacterData(const XML_Char* data, int len);


};

//******************************************************************************
//
//     P I N S E R M A P     A  D  A  P  T  E  R
//
//******************************************************************************


class    PinSerMapAdapter : public SheetAdapter
{
    public:
        PinSerMapAdapter();
        ~PinSerMapAdapter();

        virtual int SSRowToView(int ss_row)  { return ss_row+1;}
		virtual void ZapRow(int ss_row, int from_col, int to_col);

};


//*********************************************************************************
//
//         T R E E R O W C O N T E X T
//
//*********************************************************************************
class TreeRowContext : public EW_Context
{
    protected:
        int m_main_row;
        int m_sub_row;

    public:
        TreeRowContext(const char * context_name, ev_type context_type,
                       int main_row=-1, int sub_row=-1);
        ~TreeRowContext();

        virtual int GetMainRow(){return m_main_row;}
        virtual int GetSubRow(){return m_sub_row;}
};


// these are generally meant to help the application w/ proper context when the pointer might be
// grabbed, but can be used any time after makeCell has been called. These will reside in spare_1
// of the cacheCell
enum CellObjBits {
    CELL_DEFAULT = 0,
    CELL_IS_MAIN_ROW = (1 << 0),    // if 0, then it's a sub row unless row 0 (heading row)
    CELL_READ_ONLY = (1 << 1),      // if 0, then writable
    CELL_EMPTY = (1 << 2 ),         // row or column headings
};

/**********************************************************
* *
* *              P I N S E R M A P   R O W   C O N T E X T
* *
**********************************************************/
class PinSerMapRowContext : public TreeRowContext
{
    protected:
        const char *pinRowStr;
        bool mainNode;

    public:
        PinSerMapRowContext(const char * smname, const char * pin_row_str = NULL, int main_row = -1,
                           int sub_row=-1, bool main_node=false);
        ~PinSerMapRowContext();

        const char * GetPinRowStr(){return pinRowStr;}
        bool isMainNode() { return mainNode; }
};


enum PIN_SERMAP_COL {
   PIN_SM_NAME = 0,
   PIN_SM_SITE1
};

#define MAX_UNDO_LABEL_LEN 25

class PinSerMapPage : public SheetEditor
{
public :
  PinSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~PinSerMapPage(); // destructor, dump data, pointers you've allocated
  void FlushContents(Boolean suppressRedraw = False);


        /**
         * Copies the deep selection string onto the xclipboard
         *
         * @param fromRow Starting spreadsheet row
         * @param toRow   Ending spreadsheet row.
         */
   virtual void DeepCopyToClipboard(int fromRow, int toRow);

       /**
        * First does a deep copy of the selected main rows and then clears the selected main rows by
        * calling clearDeepSelection.
        *
        * @param fromRow Starting spreadsheet row.
        * @param toRow   Ending spreadsheet row.
        */
   virtual void DeepCutToClipboard(int fromRow, int toRow);

   virtual void DeepPasteFromClipboard(int fromRow, int toRow);
  const char* getCellObjectText(int ss_row, int ss_col,
                                           ev_ExprDisplayMode displayMode,
                                           Boolean autoCreateOK = true );

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_row_menu(Widget , XtPointer, XtPointer);
  static void do_name_menu ( Widget, XtPointer, XtPointer );
  static void do_site_menu ( Widget, XtPointer , XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
  void empty_out();
  void defolder(tree_node *parent, UTL_SerMap *smObj);
  void makeCell(int ss_row, int ss_col);

  int GetGroupId();
  int getMaxMainRows();
  PinSerMapXMLEvtHandler *GetXMLEvtHandler();
  EV_String* serialize(int ss_row, int main_row, int mode=0);
  void MoveCursorDown();
  void DeepClear(int ss_row, int groupId, const char * label);

  void MakeLabel(const char * currentLabel, const char * newText, char * buff, int buffSize);
  Boolean SetField(int main_row, int ss_col, int sub_row, const char * field_string);
  tree_house * GetDataSource() {return m_DataSource;}
  void SetDataSource(tree_house * new_ds) {m_DataSource = new_ds;}
  /// returns the pointer in the view tree for this visible row
  const PinSerMapRowContext *GetRowContext(int view_row);
  int GetNumMainRows();

  //virtual EW_Context * MakeEditorContext() = 0;
  //virtual void ContextChanged(const  EW_Context*) = 0;
  void ExpandAll(Boolean expand);
  void OpenFolder(int view_row);
  void CloseFolder(int view_row);

  /// returns the pixel area for the folder's toggle area - available on TreeEditorViewData only
  void getToggleArea( int ss_row, int ss_col, int& from_x,
                                  int& from_y,  int& to_x, int& to_y );
  /// calculate the offset where the toggle would be
  void getCellToggleOffset(int ss_row, int, int& fromOffset, int& toOffset);

  /// returns tree node type - available on TreeEditorViewData only
  char getRowNodeType(int ss_row);
  /// returns open/close state - available on TreeEditorViewData only
  char getRowFolderState(int ss_row);
  /// returns tree node level - available on TreeEditorViewData only
  int getRowNodeLevel(int ss_row);

  void setRowFileSelectState(int ss_row, char value);
  char getRowFileSelectState(int ss_row);
  int toggle_folder_state ( int ss_row, int ss_col, XEvent* event );
  Boolean is_double_click(int, int, Time);

  int getMainRow(int ss_row);
  void setMainRow(int ss_row);
  int getNumOfObjectRows();
  int getNumOfDisplayRows();
  void UpdateDisplay();


  void RebuildData();
  void SetPasteMode(bool mode)  { pasteMode = mode; }
  void DeletePinGroupRows();
  void ProcessDeleteRows(int ndelete, int fromRow);
  void InsertMainRow(int main_row);

  friend class PinSerMapXmlParser;
private:
    /**
           * Convert spreadsheet row numbers to object main row numbers
           *
           * @param fromRow   Starting spreadsheet row
           * @param toRow     Ending spreadsheet row
           * @param fromMainRow
           *                  Staring main object row
           * @param toMainRow Ending object main row.
           *
           * @return False if an invalid row is given or if the result is non sensical.
           */
    Boolean getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow);

    /**
           * Provides the framework for a multiple row deep clear..
           *
           * @param fromRow Starting spreadsheet row
           * @param toRow   Ending spreadsheet row.
           * @param label   This is the undo label
           */
    void clearDeepSelection(int fromRow, int toRow, const char *);

    /**
     * Makes an XML string representing the selected rows in serialized form.
           * Selected rows are interpreted by the derived sheet. Caller is
           * responsible for deleting the returned string.
           *
           * @param fromRow Starting spreadsheet row
           * @param toRow   Ending spreadsheet row
           *
           * @return allocatedString
           */
    EV_String* makeDeepSelectionString( int fromRow, int toRow );

          /**
           * Serializes the nested contents of the main row pointed to by ss_row.
           * Caller is responsible for deleting returned string.
           *
           * @param ss_row The sheet row, only needed if we're doing an
           *               undo
           * @param main_row Main row to be serialized
           * @param mode - 0 means this is an undo, 1 means it is a paste
           *
           * @return Returns an allocated XML string representing the seraialized main
           * row of object data.If no data available will return NULL.
           *
           */
          // virtual char * serialize(int ss_row, int main_row, int mode = 0) {ss_row; main_row; mode;return NULL;}
  void deleteRows(int fromRow, int toRow);


  void setupRowMenu(int row, int col);
  void setupNameMenu(int row, int col);
  void setupSiteMenu(int row, int col);
  bool foundMatch(IntArray *);

  evm_multimenu *createSheetMenu();
  int numSites();
  tree_house    *m_DataSource;          // data in tree form
  graybox pinSerMap;
  PinSerMapAdapter *m_adapter; // talks w/ our cache table
  Loadboard *lb;
  bool     pasteMode;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click
  IntArray m_nMatchLoop;

};

enum SITE_SERMAP_COL {
    SITE_SM_NAME = 0,
    SITE_SM_SITE1,
};
class SiteSerMapPage : public SheetEditor
{
public :
  SiteSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~SiteSerMapPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  //Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_name_menu ( Widget, XtPointer , XtPointer );
  static void do_site_menu ( Widget, XtPointer, XtPointer );
  UTL_SerMap *GetSerMap() { return siteSerMap.GetSerMap(); }
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
private:
  evm_multimenu *createSheetMenu();
  int numSites();
  graybox siteSerMap;
  Loadboard *lb;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click
};


enum PIN_USEREXPR_COL {
    PIN_USEREXPR_NAME = 0,
    PIN_USEREXPR
};

class PinUserExprPage : public SheetEditor
{
public :
  PinUserExprPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~PinUserExprPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  //Boolean MouseEvent( int row, int col, XEvent *event );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_row_menu ( Widget, XtPointer , XtPointer );
  static void do_name_menu ( Widget, XtPointer, XtPointer );
  static void do_expr_menu ( Widget, XtPointer , XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
  void MapObjectToDataSheet();
  Boolean DeleteUserExpr_EntryCell( int row, Boolean suppressRedraw );
private:
  void setupRowMenu(int row, int col);
  void setupNameMenu(int row, int col);

  evm_multimenu *createSheetMenu();
  int numSites();
  PointerKeeper<graybox>local_exprs;
  graybox pinSerMap;
  int      m_num_userexprs;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click

};

enum SITE_USEREXPR_COL {
   SITE_USEREXPR_NAME = 0,
   SITE_USEREXPR
};
class SiteUserExprPage : public SheetEditor
{
public :
  SiteUserExprPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ); // constructor
  virtual ~SiteUserExprPage(); // destructor, dump data, pointers you've allocated

  char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  void FetchCellStyle( int row, int col, SHStyleData *style );
  Boolean StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* ) ;
  void DrawCell( int row, int col );
  void PostBGMenu(int row, int, XEvent *event);
  void EntryCellChange(int row, int col );
  void ExamineObject(void * object);
  static void do_row_menu ( Widget, XtPointer , XtPointer );
  static void do_name_menu ( Widget, XtPointer, XtPointer );
  static void do_expr_menu ( Widget, XtPointer, XtPointer );
  void resync_size();
  void UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser );
  Boolean CCPOk();
  Boolean DeleteUserExpr_EntryCell( int row, Boolean suppressRedraw );
  void MapObjectToDataSheet();
private:
  evm_multimenu *createSheetMenu();
  void setupRowMenu(int row, int col);
  void setupNameMenu(int row, int col);
  PointerKeeper<graybox>local_exprs;
  graybox sm;
  Time     lastClick;   // time for the double click
  int      clickRow;    // last row clicked for double click
  int      clickCol;    // last col clicked for double click
  int      m_num_userexprs;
};




// simplest class to capture/undo the page setting of the editors.
class simpleOp : public UndoOperation
{
protected:
  char * m_new;
  char * m_old;
  SheetDetail*  m_sheet;
  int  m_row;
  int  m_col;
  char ** m_trl;
  int m_add_row;

public:
  simpleOp ( SheetDetail* sheet, int row, int col, const char * old_value,
             const char * new_value, char ** trl, int undType,
             const char *string, int add_row );
  virtual ~simpleOp();
  undoApplyResult Apply(UndoList*);
  char ** copyTRL(char ** original);
};



enum deepCommands {
    DEEP_CLEAR_COMMAND = 0,
    DEEP_PASTE_COMMAND,
    DEEP_REPLACE_COMMAND
};
/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
class deepCommandOp : public UndoOperation
{
protected:
  PinSerMapPage * _sheet;
  int m_view_command;
  int m_main_row;   // in terms of the object
  EV_String* m_undoData; // 2nd command argument
  int m_option; // spare argument for sheet use.

public:
    /// deepCommandOp owns the undoData. caller relinquishes ownership!
  deepCommandOp( int command, PinSerMapPage * sheet, int main_row, EV_String* undoData, int groupId, const char * label);
  virtual ~deepCommandOp();
  undoApplyResult Apply(UndoList*);
  int GetOption() {return m_option;}
  void SetOption(int option) {m_option = option;}

};

#endif

