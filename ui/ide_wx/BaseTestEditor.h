/////////////////////////////////////////////////////////////////////////////
// Name:        BaseTestEditor.h
// Purpose:     Base Test editor
// Author:      Mylene Marquez
// Licence:	    2011 LTX-Credence Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#pragma once

  #ifndef _WX_WX_H_
    #include <wx/wx.h>
  #endif
  #ifndef EWDOCVIEWH 
    #include <EWDocView.h>
  #endif
  #ifndef IDEAPPLICATION_H
    #include <IdeApplication.h>
  #endif
  #ifndef LTX_CONTROLS_HXX
    #include <ltxControls.h>
  #endif
  #ifndef SHEET_WORKS_HXX
    #include <Sheetworks.h>
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "include/pointer_base.hxx"
#include "mtplib/ev_type.h"
  #endif
  #ifndef EWOBJECTFINDER_H
    #include <ewObjectFinder.h>
#include "include/primitives.h"
#include "include/shmptr_template.hxx"
#include "include/symtab.hxx"
  #endif
  #ifndef _WX_LISTCTRL_H_BASE_
    #include <wx/listctrl.h>
  #endif
  #ifndef _WX_ARRSTR_H
    #include <wx/arrstr.h>
  #endif
  #include <wx/artprov.h>
  #include "wx/imaglist.h"
  #ifndef _WX_MENU_H_BASE_
    #include <wx/menu.h>
  #endif
  #ifndef _WX_WXSTRINGH__
    #include <wx/string.h>
  #endif

  #ifndef ICONSUPPORTH
    #include <IconSupport.h>
#include "include/primitives.h"
  #endif

  #ifndef IDEFOCUSCTRLS_H
    #include <IdeFocusCtrls.h>
  #endif

  #ifndef IDECONFIG_H
    #include <IdeConfig.h>
  #endif

  #ifndef UNISON_FRAMEWORK_H
    #include <UnisonFramework.h>
#include "include/EV_Comm.hxx"
  #endif

  #include <wx/sheet/sheet.h>
  #include <wx/sheet/sheettbl.h>

  #include <UTL_UTest.h>

  #include <wx/dynarray.h>

  #include <ev_tree.hxx>
  #ifndef IDE_UTILITY_H
    #include <utility.h>
  #endif
  #include <wx/tipwin.h>

  #include "PrivacyEnum.h"

  #include "4gl/privacy_wrappers/Wrap_EVO_Test.h"

  using namespace stgcore;

  #define ICONHARDCODE 21
  #define LISTRESIZE 16

// forward declarations
class BaseTestDocument;
class BaseTestWindow;
class SetupListData;

// 145634 vsargsya 2013_11_07
class BaseSetupSheetTable;
class BaseSetupSheet;
class Dashboard;
class BaseSetupEnterCommand;

extern int resultToColor( const char *cell_value, const char *cell_expr ) ;
extern void  parseBreakpointInfo(UTL_BreakpointList& bpList, wxArrayString& choices, wxArrayInt& selected);
extern void setBreakpointInfo(UTL_BreakpointList& bpList, wxArrayString& choices, wxArrayInt& selected);

// 145634 vsargsya 2013_11_07
bool CanChangeSetup();

enum setup_object_type
{
    SETUP_ON_ENTRY = EVT_ON_ENTRY, // = 500,
    SETUP_ON_EXIT = EVT_ON_EXIT,
    SETUP_ON_MASK = EVT_MASK,
    SETUP_ON_GLOBAL_RESULT // this is why we can't use evt_object_type
};

class BaseTestCacheTable : public LTXSheetCacheTable
{
private:
  BaseTestDocument * _test_document; ///< needed for freeze handling

protected:
  CacheCellWx *m_default_cell;
  CacheCellWx *m_insensitive_default_cell;
  wxString m_formula_string; // place to save the data so we don't unnecessarily need a semaphore

  wxArrayInt _ColumnWidths;

public:
  BaseTestCacheTable (BaseTestDocument * doc, IdeConfigAccess * access );
  virtual ~BaseTestCacheTable();

  BaseTestDocument * GetDocument() {return _test_document;}

  /// combination of UTL_ToolCellMatrix attributes and implied cell purpose
  /// we don't need the UTL_ToolCellMatrix cell type here as there are CacheCellWx classes
  /// that deal with the Objects, Expr, and String cells already EXCEPT for NO_CELL
  /// 
  /// NOTE: TestCellAttributes overlap some of the same bits as UTL_ToolCellMatrix. Don't
  /// confuse the two or there will be very odd behavior.

  enum TestCellAttributes { 
    // UTL_ToolCellMatrix attributes
    NO_ATTRIBUTES = 0x00000000, 
    INPUT_VALUE   = 0x00000001,      // can pertain to both the in/out
    OUTPUT_VALUE  = 0x00000002,      //   value and label cells
    PARAM_GROUP_LABEL = 0x00000004,
    BLOCK_DISABLED = 0x00000008,
    BLOCK_WRAPPED = 0x00000010,

    // parameter attributes
    CONTAINS_DESCRIPTION = 0x00000020,
    HAS_SIDE_EFFECTS = 0x00000040,
    CELL_HAS_SIDE_EFFECTS = 0x00000080,
    IS_INHERITED = 0x00000100, // 144853 2012-09-26 

    NOT_EDITABLE = 0x00000200,

    // UTL_ToolCellMatrix NO_CELL cell type
    NO_CELL     = 0x0400, 
    COLLAPSIBLE = 0x0800,

    // Parameter Value Types
    ARRAY_OF_GROUP = 0x00001000,    // this is part of an array of group
    BREAKPOINT_CELL = 0x00002000,
    VALUE_STRING = 0x00004000,      // cell is a string type

    // implied cell purpose
    BLOCK_HEADING_ROW = 0x00008000, // purpose is a block heading
    SECTION_HEADING_ROW = BLOCK_HEADING_ROW,
    EXEC_HEADING_ROW = BLOCK_HEADING_ROW,
    BLOCK_VALUE_ROW = 0x00010000,   // purpose is a block value
    PARAM_HEADING_ROW = 0x00020000, // purpose is a parameter heading
    PARAM_VALUE_ROW = 0x00040000,   // purpose is a parameter value
    DEVICE_SETUP_CELL = 0x00080000,
    RESULT_PROCESSING_CELL = 0x00100000,
    SURE_TEST_BREAKPOINT = 0x00200000,
    FAKE_LAST_ROW = 0x00400000,     // this is the last row and is fake The context menu will want to 
    //   know this to shut off capability
  };

    virtual void FlushCache();
    CacheCellWx * makeDefaultCell(int which); // makes cell containing the default stuff. should only be called once
    void freeDefaultCell(int which);
    CacheCellWx * getDefaultCell(bool useInsensitiveDefault = false);
    unsigned int UTLCellAttrToTest(UTL_ToolCellInfo::CellAttributes cellAttr);
    wxArrayInt & GetColumnWidthsArray() {return(_ColumnWidths);}
    virtual void SetColumnWidthsArray(wxArrayInt& columnWidths) {_ColumnWidths = columnWidths;}
    virtual bool HasA(const wxSheetCoords&, BaseTestCacheTable::TestCellAttributes);
    virtual bool HasA(CacheCellWx *, BaseTestCacheTable::TestCellAttributes);
    virtual bool HasExprFinder(ExprFundementalType fund);
    virtual bool HasAStringFinder(ExprFundementalType fund);
};


//***********************************************************************************************************
//
//                                          Setup Classes
// 
//***********************************************************************************************************
// for mask, entry, exit lists
WX_DEFINE_ARRAY_INT(int, IconIndex );

class SetupListData
{
protected :
  setup_object_type m_section; //  EVT_ON_ENTRY, EVT_ON_EXIT, EVT_MASK
  BaseTestDocument *m_doc;  // test document pointer, and access to UTL_UTest
  wxArrayString m_allowed_types; // list of type names that are allowed to be here

  bool m_isSetupInherited; // 144853 MEM 2012-09-27 assumes that setup up is all or nothing inherited
  /// if m_allowed_types hasn't been made, then make it.
  void makeAllowedTypesList();

public:
// 145634 vsargsya 2013_11_07
  SetupListData (BaseTestDocument *, setup_object_type);
  virtual ~SetupListData();

  /// returns the number of objects in the list
  int GetNumOfObjectRows(); 

  // 144853 MEM 2012-09-27 assumes that setup up is all or nothing inherited
  bool IsSetupInherited(bool use_cache);

  /// returns the number of object in the list plus 1 for the blank row
  int GetNumOfDisplayRows() {return(GetNumOfObjectRows() + 1);}

  bool DoSetupWarning();

// 145634 vsargsya 2013_11_07
  bool EnterObject ( int where, const wxString& newname, wxString& oldname);
  bool InsertObject ( int where, const wxString& name);
  bool DeleteObject ( int where, wxString& oldname);

  const char* GetName( int where );
  const BaseSymbol *GetObject ( int where );
  ev_type GetType ( int where );
// 145634 vsargsya 2013_11_07
  setup_object_type GetSectionType(){return(m_section);};

  /// cache the m_allowed_types member variable for this setup type and return it.
  wxArrayString& GetAllowedTypes();

  static evt_object_type ConvertSetupType(setup_object_type);

};

WX_DECLARE_OBJARRAY( SetupListData*, SetupListDataArray ); 

//------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07
class BaseSetupSheetAdapter : public SheetAdapterWx
{
private:
	signed int m_min_col_width;  // SPR154849 12.01.2015 Lidia 
	signed int m_max_col_width;

public:
	BaseSetupSheetAdapter() {m_min_col_width = 30; m_max_col_width = 100; }  // SPR154849 12.01.2015 Lidia
	virtual ~BaseSetupSheetAdapter() { }

	virtual int RowToObj(int cache_row) { return cache_row - 1;}
	virtual int ColToObj(int cache_col) { return cache_col;}

	virtual int ObjToRow(int obj) { return obj + 1;}
	virtual int ObjToCol(setup_object_type type) = 0;

	// SPR154849 12.01.2015 Lidia
	void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
	{ m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

	signed int GetMinColBoundary() {return m_min_col_width;}
	signed int GetMaxColBoundary() {return m_max_col_width;}

	/// convenience funtion to return our converted sheet table
    BaseSetupSheetTable * GetTestSheetTable() {return (BaseSetupSheetTable*)GetSheetTable();}

}; 

//------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class BaseSetupSheet : public UnisonSheet
{
  DECLARE_CLASS(BaseSetupSheet)
  DECLARE_EVENT_TABLE()

protected:

  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords) = 0;

  virtual BaseSetupEnterCommand* CreateSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock& selection, const wxArrayString& objname) = 0;

  void FindSetupObj(BaseTestDocument *tdoc, SetupListData *setupListData, const wxSheetBlock& block );

public:

  BaseSetupSheet(wxWindow *parent, wxWindowID id,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxWANTS_CHARS,
            const wxString& name = wxT("BaseSetupSheet")); 
  virtual ~BaseSetupSheet(); 

  virtual void CutCells();

  virtual void DeleteCells(bool bCut=false);
  virtual void DeleteCellsImpl(int col, int startRow, int delCount, bool bCut) = 0;

  // event handlers
  virtual void OnCellRightDown( wxSheetEvent& ev );

  virtual void DoSheetDoubleClickEvent(wxSheetEvent& event) = 0;

  virtual void MoveSelectionUp(int col, int startRow, int lastRow);
  virtual void MoveCellsDown(int col, int startRow, int lastRow);
};

//------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class BaseSetupSheetTable : public LTXSheetCacheTable
{
protected:
    BaseTestDocument *m_document;
	SetupListDataArray& m_setupArray;
	wxArrayInt _ColumnWidths;
	wxString m_formula_string; // place to save the data so we don't unnecessarily need a semaphore
	int windWidth;

public:

    BaseSetupSheetTable (BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray& setupArray);
    virtual ~BaseSetupSheetTable();

	const SetupListDataArray& GetSetupData() const { return m_setupArray; };

    virtual void Rebuild(bool redrawTable = true);
	virtual void UpdateSettings();

	virtual void FlushCache();

    virtual void makeAll( );

	virtual void ApplyColumnWidths();

    virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col, bool readOnlyRow = false) = 0;

    virtual BaseSetupSheetAdapter* GetSetupSheetAdapter() { return (BaseSetupSheetAdapter*)GetSheetAdapter();}

	virtual void SetSetupSheetAdapter(BaseSetupSheetAdapter * adapter){SetSheetAdapter(adapter);}

    BaseTestDocument * GetDocument(){return m_document;};

	/**
	* In response to the user changing the column width either by dragging it or
	* double clicking on the column sizer
	*/
	virtual void UserChangedColumnWidth();

	wxArrayInt & GetColumnWidthsArray() {return _ColumnWidths;}

	void SetWindowWidth(wxSize newSize) { windWidth = newSize.GetWidth();}
	int GetWindowWidth() {return windWidth;}

    friend class BaseSetupSheetAdapter;
};

//-------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class BaseSetupEnterCommand : public ewCommand
{
protected:
	BaseTestDocument *m_doc;           // document it resides in
	bool m_multicellEnter;           // this command is for multiple cells if true
	wxSheetCoords m_coords;        // cell coordinates
	wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
	wxString m_newname;            // name of entered object
	wxArrayString m_newname_array; // array of entered objects for multicell
	wxString m_oldname;            // save old object name
	wxArrayString m_oldname_array; // array of old object names for multicell

public:
	BaseSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname);
	BaseSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname);

	virtual ~BaseSetupEnterCommand(void);

	virtual bool Do(void);
	virtual bool Undo(void);

protected:
	virtual bool DoImpl(int cache_row, int cache_col, const wxString& newname, wxString& oldname, bool first=true) = 0;
}; 

//-------------------------------------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class BaseSetupDelCommand : public ewCommand
{
protected:
	BaseTestDocument *m_doc;    // document it resides in
	int m_col;             		
	int m_startRow;             // start location in the list
	int m_delCount;				// number of deleted rows
	wxArrayString m_oldname_array; // array of old object names for multicell

public:
	BaseSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut=false);

	virtual ~BaseSetupDelCommand(void);

	virtual bool Do(void);
	virtual bool Undo(void);

protected:
	virtual bool DoImpl(int row, int col, wxString& oldname, bool first=true) = 0;
	virtual bool UnDoImpl(int row, int col, const wxString& oldname) = 0;
}; 

//-------------------------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class SetupInsertCommand : public ewCommand
{
protected:
	BaseTestDocument *m_doc;          // document it resides in
	SetupListData *m_setupListData;
	setup_object_type m_listtype;       // type of list  EVT_ON_ENTRY, EVT_ON_EXIT or EVT_MASK
	int m_row;                        // location in the list
	wxArrayString m_newList;          // name of entered object
public:
	SetupInsertCommand(BaseTestDocument *ddoc, SetupListData *setListData, setup_object_type lt, int row, wxArrayString& objList);
	virtual ~SetupInsertCommand(void);
	bool Do(void);
	bool Undo(void);
}; 

//-------------------------------------------------------------------------------------------------

// 145634 vsargsya 2013_11_07
class SetupMoveCommand : public ewCommand
{
public:
	enum EMove
	{
		MOVE_UP,
		MOVE_DOWN
	};

private:
	BaseTestDocument *m_doc;        // document it resides in
	SetupListData *m_setupListData;
	setup_object_type m_listtype; // type of list  EVT_ON_ENTRY, EVT_ON_EXIT or EVT_MASK
	int m_startrow;
	int m_numrows;
	int m_endRow;

	EMove m_move; // if true, this is a move up record, if false, then this is a move down record

public:
	SetupMoveCommand(BaseTestDocument *ddoc, SetupListData *setListData, setup_object_type lt, EMove move, int startrow, int numrows);
	virtual ~SetupMoveCommand(void);
	bool Do(void);
	bool Undo(void);
}; 


//***********************************************************************************************************
//
//                                          Port Handling Classes
// 
//***********************************************************************************************************
class PortInterface
{
  protected:
    BaseTestDocument * m_doc;
    IdeConfigAccess * m_access;
    bool m_portInherited;

  public:
  PortInterface(BaseTestDocument * doc,  IdeConfigAccess * access)
                       : m_doc(doc), m_access(access), m_portInherited(false){}
  virtual ~PortInterface(){}

  virtual BaseTestDocument * GetTestDocument() { return m_doc;}
  PrivacyWrapper<EVO_Test> GetTest_no_sem();
  PrivacyWrapper<EVO_Test> GetTest_sem();

  virtual bool IsPortsInherited(bool use_cache);
  virtual void MakePortDefinitionLocal(); 

  virtual int GetExitedPort(ev_SiteNumber site);  
  virtual int GetPortStat(int row, ev_SiteNumber site); 
  virtual Expr* GetPortPtr(int row);
  virtual Expr* GetPortActionPtr(int row);
};



  #define PORTROW_NOTHING  -1
  #define PORTCOL_NUMBER   0
  #define PORTCOL_COUNT    1
  #define PORTCOL_EXPR     2
  #define PORTCOL_ACTION   3
  #define PORTCOL_LAST     4

class PortSheet : public UnisonSheet
{
  DECLARE_CLASS(PortSheet)
  DECLARE_EVENT_TABLE()

  protected:

  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

public:

  PortSheet(wxWindow *parent, wxWindowID id,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxWANTS_CHARS,
            const wxString& name = wxT("PortSheet")); ///< constructor
  virtual ~PortSheet(); ///< destructor

  /// convenience function to get this sheet's TestWindow.
 // virtual BaseTestWindow * GetTestWindow();

  // event handlers
  void OnCellRightDown( wxSheetEvent& ev );
  void OnCommand ( wxCommandEvent& event);
  void DoSheetDoubleClickEvent(wxSheetEvent& event);
};


class PortSheetAdapter : public SheetAdapterWx
{
public:
  PortSheetAdapter(){}
  ~PortSheetAdapter(){}

  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};

class PortTable : public BaseTestCacheTable
{
private:
  PortInterface * m_portInterface;
  CacheCellWx * makeDefaultCell(int which );
  void freeDefaultCell(int which);
  CacheCellWx * getDefaultCell(bool useInsensitiveDefault = false);

public:
  PortTable (BaseTestDocument * doc, PortInterface * interface, IdeConfigAccess * access = NULL );
  virtual ~PortTable();
  int GetNumberRows();
  int GetNumberCols();
  void ClearPort(const wxSheetCoords& coords);

  void SetValue( const wxSheetCoords&, const wxString& ); 
  void SetValue( const wxSheetBlock& block, const wxArrayString &mystr );

  bool DoAllPortsWarning(bool isInherited);
  bool DoAllPortsWarning(const wxSheetCoords&, int side_effect);
  bool DoAllPortsWarning(const wxSheetBlock& selection, int side_effect);

  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return(FALSE);}

  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int grid_row, int grid_col );
  virtual void makeAll();

  virtual PortSheetAdapter * GetPortAdapter() {return(PortSheetAdapter*)GetSheetAdapter();}
  virtual void SetPortAdapter(PortSheetAdapter * adapter) {SetSheetAdapter(adapter);}

  ///< returns the portinterface -- all test object methods are reached through the portInterface
  PortInterface * GetPortInterface() {return(m_portInterface);}
  virtual PrivacyWrapper<EVO_Test> GetTest_no_sem();
  virtual PrivacyWrapper<EVO_Test> GetTest_sem();

  virtual void Rebuild(bool redrawTable = true);

  virtual void ApplyColumnWidths();
  virtual void UpdateSettings(){}
  virtual void FlushCache();

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

};

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class portEnterCommand : public ewCommand
{
protected:
  BaseTestDocument *m_doc;        // document it resides in 
  wxSheetCoords m_coords;     // unconverted cell coordinates
  wxString m_newname;         // name of entered cell text
  wxString m_oldname;         // save old cell text
  // 
  // 
  bool m_multicellEnter;           // this command is for multiple cells if true
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxArrayString m_oldname_array; // array of old object names for multicell

  const char * getObjectText(const wxSheetCoords& coords);
  PortTable *  getPortTable();
  bool setObjectText(const wxSheetCoords& coords, wxString& value);

public:
  portEnterCommand( BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  portEnterCommand( BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  virtual ~portEnterCommand();
  bool Do(void);
  bool Undo(void);
};

/// Undo type for undoing M3->Clear
class portClearCommand : public ewCommand
{
protected:
  BaseTestDocument *m_doc;        // document it resides in 
  wxSheetCoords m_coords;     // unconverted cell coordinates
  wxString m_oldname;         // save old cell text
  // 
  // 
  const char * getObjectText(const wxSheetCoords& coords);
  PortTable *  getPortTable();
  bool setObjectText(const wxSheetCoords& coords, wxString& value);

public:
  portClearCommand( BaseTestDocument *ddoc, const wxSheetCoords& coords );
  virtual ~portClearCommand();
  bool Do(void);
  bool Undo(void);
};


//***********************************************************************************************************
//
//                                          Base Document Handling Classes
// 
//***********************************************************************************************************


class BaseTestWindow : public UnisonPanel  
{ 
  DECLARE_CLASS(BaseTestWindow)
  DECLARE_EVENT_TABLE()
  private:

  protected:

  signed int  m_double_click; // until the libraries catch up so we can get from gtk
  bool m_setup_expanded; //until the settings/preferences are defined
  double m_block_height; //until the settings/preferences are defined
  double m_port_height; //until the settings/preferences are defined  bool m_show_tagname; 
  wxImageList *m_imageList; // test editor specific images like the result expr button icons
  int m_current_icon;
  wxSize m_oldSize;
  FormulaBar * m_command_text;

// 145634 vsargsya 2013_11_07
  Dashboard* m_dashboard;

// 145634 vsargsya 2013_11_07
  BaseSetupSheet *m_setup_sheet;  

  UnisonSheet *m_port_sheet;

  virtual int getGlobalResultIconIndex();

  virtual bool isActiveTest();

  /// flush the cache and refresh the port sheet
  virtual void refreshPorts(bool flushCache);
  virtual void rebuildPorts(bool redrawTable);
  virtual void rebuildSetup();

  void disableRightClick(wxWindow * control); ///<temporarily turning off the default context menu since this behavior is not yet defined.

public:

  enum {
    RESULT_EXPR_NULL = 0,
    RESULT_EXPR_ACTIVE = 1,
    RESULT_EXPR_ERROR = 2,
    RESULT_EXPR_NO_FLOW = 3,
    RESULT_EXPR_NOT_AVAIL = 4  // at a breakpoint
  };

  /** BaseTestWindow constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
  BaseTestWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style, const wxString&);
  virtual ~BaseTestWindow();

  virtual ewView *GetView() const { return(m_view);}

  void IgnoreRightClick(wxMouseEvent& event);

  virtual BaseTestDocument *GetDocument();

// 145634 vsargsya 2013_11_07
   BaseSetupSheet *get_setup_sheet () { return m_setup_sheet; }

// 145634 vsargsya 2013_11_07
  void updateDashboard();

// 145634 vsargsya 2013_11_07
  void updateBreakpointText();

// 145634 vsargsya 2013_11_07
  FormulaBar * get_command_text() {return m_command_text;}

// 145634 vsargsya 2013_11_07
  void widgetHasContext(int widgetId);
  
  friend class BaseTestDocument;
};


/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class BaseTestEditorView : public ewView
{
  DECLARE_ABSTRACT_CLASS(BaseTestEditorView)

  private:

protected:
    wxWindow     *m_parent;  ///< pointer to the parent wxWindow object
    wxPanel      *m_panel;    ///< pointer to the composite parent
    stgcore::Privacy cachePrivacy; // used because getting locked icon is run-time and may not be able to quickly get semaphore

  public:  
  BaseTestEditorView();
  virtual ~BaseTestEditorView();

  wxPanel *GetEditor() const { return(m_panel);}
  virtual wxPrintout *OnCreatePrintout() = 0;
  virtual int GetLockedIcon() = 0;
  virtual int GetIcon() = 0;

  virtual BaseSymbol* GetBaseSymbol();
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
  bool OnClose(bool deleteWindow = true);

};


/** The BaseTestDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.

    UTL integration

    the name of the document is the name of the test object.
 */
class BaseTestDocument: public ewDocument
{
  DECLARE_ABSTRACT_CLASS(BaseTestDocument)
  DECLARE_NO_COPY_CLASS(BaseTestDocument)

  protected:

  SetupListDataArray _setupArray; ///< Holds the array of setup list docs
  

  wxString m_test_group_name; // GetFullName used in recovery after overlay

  bool m_isTestInherited; // 144853 MEM 2012-09-27
  ev_type m_evtype; // 144853 MEM 2012-09-27

  PortTable *m_portTable;
  EVO_SharedFlowNode *m_testGroup;
  PrivacyWrapper<EVO_Test>  m_tobj;
  IdeCommandProcessor * m_CommandProcessor;
  bool m_display_modified;

  bool m_ignore_notify; // 151429 MEM 2014-01-07 Some times we need to ignore the ClientMessage - USE WITH CAUTION!!

  bool m_has_subflow_parent; // 143919 MEM 2012-08-08 If this is a top level TestGroup/ConcurrentTestGroup, then we do not allow
                             // them to execute.

// 145634 vsargsya 2013_11_07
  BaseSetupSheetTable *m_setupTable;

  ///< Called when SetTestGroup is called so that the set testgroup can be pushed out to the derived documents
  virtual void doSetTestGroup(bool isReload) = 0;

public:
  BaseTestDocument();
  ~BaseTestDocument();

  virtual bool IgnoreNotify() {return m_ignore_notify;} // 151429 MEM 2014-01-07 Some times we need to ignore the ClientMessage - USE WITH CAUTION!!
  virtual void SetIgnoreNotify(bool ignoreIt) {m_ignore_notify = ignoreIt;} // 151429 MEM 2014-01-07 Some times we need to ignore the ClientMessage - USE WITH CAUTION!!

  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename){return true;} // 143919 MEM 2012-08-08 - derived classes behave differently

  virtual void QuitObject();  // 146032 MEM sets the base symbol to NULL - DON'T delete, DON'T unregister. our pointer is dead!
  virtual bool ValidBaseSymbol(bool checkEmpty = false);// 146032 MEM returns true if its basesymbol is still valid

  virtual ewCommandProcessor * GetCommandProcessor() {return m_CommandProcessor;}
  virtual void UpdateTest() = 0; //refresh the menus and toolbars
  virtual bool HasSubFlowParent(); // 143919 MEM 2012-08-08 If this is a top level TestGroup/ConcurrentTestGroup, then we do not allow
                             // them to execute.
  virtual wxString& GetTestGroupName() {return m_test_group_name;}

  // Test Object  Handling - goes to the actual object Note: 2 versions so call the one you need.
  virtual PrivacyWrapper<EVO_Test> GetTest_no_sem(); // does not get the semaphore
  virtual PrivacyWrapper<EVO_Test> GetTest_sem(); // gets the semaphore

  // 144853 MEM 2012-09-27 
  virtual ev_type GetType() {return m_evtype;}

  // 144853 MEM 2012-09-27 
  virtual bool IsTestInherited(bool use_cache) {return m_isTestInherited;}
  virtual bool GetSetupIsInherited(setup_object_type) {return false;}
  virtual bool GetPortsIsInherited(){return false;}

  virtual void MakePortDefinitionLocal(){} // default does nothing
  virtual void MakeListLocal(setup_object_type) {} // default does nothing

  void SetTestGroup(EVO_SharedFlowNode*fn); // 143919 MEM 2012-08-08 - moved the in-line code
  EVO_SharedFlowNode * GetTestGroup() {return m_testGroup;}

  // convenience function to get the first flownode. 
  virtual EVO_FlowNode * GetFlowNode_no_sem(); // does not get the semaphore
  virtual EVO_FlowNode * GetFlowNode_sem(); // gets the semaphore

  // Get the current breakpoint text from the object and set the
  // breakpoint string
  virtual void UpdateBreakpointText();

  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
  virtual void DisplayModify(bool mod);
  virtual bool IsDisplayModified() const;
  virtual void SetMenuStrings();

  virtual void DisplayFreeze() = 0; ///< helper to deal with freezing/unfreezing widgets

  // Setup Handling - goes to the actual object
  virtual int GetNumOfSetupObjects(setup_object_type which);
  virtual BaseSymbol * GetSetupObject(setup_object_type which, int where );

  // goes to the list NOT the object
  virtual int GetNumberSetupLists() {return _setupArray.GetCount();}
  virtual SetupListData * GetSetuplist(int ii) {return ii >= 0 && ii <_setupArray.GetCount() ? (SetupListData*)_setupArray.Item(ii) : NULL;}

  // SPR 142131 2012-04-23 MEM Added this function uses a pointer 
  // compare as we need a way to see if an open document is
  // supportting an object that is bad/deleted so we can close it
  bool SupportsBaseSymbol(BaseSymbol * bs) {return bs == m_testGroup || bs == m_tobj;}

  /// Get the list to document adapter object
  virtual SetupListData *GetSetupData(setup_object_type which) = 0;

  /// Helpers to get specific list to document adapter objects
  virtual SetupListData *GetMaskData() {return(GetSetupData(SETUP_ON_MASK));}
  virtual SetupListData *GetEntryData() {return(GetSetupData(SETUP_ON_ENTRY));}
  virtual SetupListData *GetExitData() {return(GetSetupData(SETUP_ON_EXIT));}

  /// Get the allowed setup types from the test object.
  virtual void GetAllowedSetupTypes(setup_object_type which, wxArrayString& allowedTypesArray) = 0;

  // Test Object  Handling - goes to the actual object
  virtual bool GlobalResultIsValid();
  virtual Expr* GetGlobalResultExpr();

  virtual void GlobalRefresh() = 0; // this is a big hammer, reconstruct using the stored names

  virtual ewView *GetTestView(const wxString &viewname ) ;
  virtual PortTable * GetPortTable() { return(m_portTable);}
  virtual bool OnNewDocument() = 0; // 116488 needed to add new object naming
  virtual void DebugDump () = 0;

  // Global Result Handling - goes to the actual object
  virtual bool UsesGlobalResult() = 0;
  virtual void ChangeGlobalResultExpr(const wxString& exprString) = 0;
  virtual void UpdateGlobalResultDisplay() = 0; // update the view on the front front of the tool

  virtual bool OnClientMessage( void* client_obj_ptr, int16 message1, 
                        int16 message2,int16 message3, int16 message4, 
                        int16 message5 ) = 0;
  virtual void RegisterObjects();
  virtual void UnregisterObjects();

// 145634 vsargsya 2013_11_07
  BaseSetupSheetTable * GetSetupTable(){ return m_setupTable;};
};

//***********************************************************************************************************
//
//                                         Test Dialog Classes
// 
//***********************************************************************************************************


// 136312 11-07-12 MEM Modified to handle both Test and Concurrent Test
// support dialog for the global result
class GlobalResultDialog : public wxDialog
{
  DECLARE_CLASS(GlobalResultDialog)
  DECLARE_EVENT_TABLE()

  protected:
  BaseTestDocument * m_doc;
  wxTextCtrl   * _exprText; // control that displays the expression text
  wxTextCtrl   * _valueText;

  void mapDialog();

public:
  GlobalResultDialog(wxWindow * parent, BaseTestDocument * tdoc, const wxSize& size);
  virtual ~GlobalResultDialog() {}

  wxString GetExprString() {return(_exprText->GetValue());}
  void OnApplyGlobalResult(wxCommandEvent& event);
  void ApplyDialogChanges();
};

//------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

class Dashboard : public wxPanel
{
	DECLARE_EVENT_TABLE()
private:
	FocusTextCtrl *m_enable_text;
	FocusTextCtrl *m_majorId_text;
	FocusTextCtrl *m_breakpoint_text;
	FocusTextCtrl *m_test_result;

	wxColour m_default_text_fg_color; // cached so we can return turn the text foregrounds as appropriate
	wxColour m_default_text_bg_color; // cached so we can return turn the text backgrounds as appropriate

public:
	/// parent is the panel in which this will live
	Dashboard(wxWindow *parent, wxWindowID id = wxID_ANY);
	~Dashboard() { }

	void IgnoreRightClick(wxMouseEvent& event);

	void disableRightClick(wxWindow *control); ///<temporarily turning off the default context menu since this behavior is not yet defined.

	void OnEnterKeyText(wxCommandEvent& event);

	void OnFocusKillText(wxFocusEvent& event);

	void updateEnableText();
	void updateMajorIdText();
	void updateBreakpointText();
	void updateResultText();
  };


