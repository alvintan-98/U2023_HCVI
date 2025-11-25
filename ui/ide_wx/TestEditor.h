/////////////////////////////////////////////////////////////////////////////
// Name:        TestEditor.h
// Purpose:     Test object editting component
// Author:      Val Greene
// Licence:	  LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef TESTEDITOR_H
#define TESTEDITOR_H  

#include <mutex>

#ifndef BASE_TEST_EDITOR_H
#include <BaseTestEditor.h>
#endif
#ifndef GEN_FINDERS_H
#include <GeneratedFinders.h>
#include "include/symtab.hxx"
#endif

#include <UTL_UTest.h>
#include <UNO_TestGroup.hxx>

#include "CopyToAllDlg.h"
#include "common/idelib_wx/EWDocView.h"
#include "common/idelib_wx/UnisonFramework.h"
#include "include/EV_Comm.hxx"
#include "4gl/privacy_wrappers/Wrap_UTL_UTest.h"

using namespace stgcore;

class IdeFrame;
class TestSheetTable;
class LtxCellAttrProvider;
class LtxSheetRendererRefData;
class TestDocument;
class TestWindow;
class TestEditorView;
class TestSetupSheet;
class TestSetupSheetTable;


// Create some free functions for handling the GetSpare3 functions...
inline int ENCODE_COL(int column)
{
    return column;
}

inline int ENCODE_ROW(int row)
{
    return row << 16;
}

inline int MAKE_ADDR_RC(int row, int column)
{
    return (ENCODE_ROW(row) | ENCODE_COL(column));
}

// I want to enforce passing in the entire cell rather than the int from GetSpare3()
// Reason being is to ensure that GetSpare3 is used rather than any integer being passed through
inline int EXTRACT_ROW(CacheCellWx *cell)
{
    if (!cell)
        return -1;
    int addr = cell->GetSpare3();
    return (0xFFFF0000 & addr) >> 16;
}

inline int EXTRACT_COL(CacheCellWx *cell)
{
    if (!cell)
        return -1;
    int addr = cell->GetSpare3();
    return (0x0000FFFF & addr);
}


class TestFinderContext : public FinderContext
{
  int _block;
  int _row;
  int _col;

public:
  TestFinderContext(PrivacyWrapper<UTL_UTest> tobj, int which_finder, int block, int row, int col); 
  virtual ~TestFinderContext() {}

  PrivacyWrapper<EVO_Test> GetTestObject();

  Expr * GetCellExpr();

  wxString GetCaption();
  ExprFinderListEntryArray* GetListEntries(int which, Expr *expr);

  bool ShowsRequiresTestObject();


};

// Get the exec object's full file name and path from the mid and/or the test program's
// dll register
extern wxString GetExecFilename(const char * name, const BaseSymbol *what);
// Get the alo that the exec object belongs

extern  bool doWhat(int bits, int what);


#define BLOCK_TITLE_CELL 0
#define BLOCK_ENABLE_CELL 1
#define BLOCK_METHOD_CELL 2

#define TAG_CELL_COLUMN 1
#define DEVICE_TASK_CELL 2

#define RESULT_PROCESSING_METHOD_CELL 3

/** TestSheet is the widget used to edit the block area of the
 *  test object.
*/
class TestSheet : public UnisonSheet
{
  DECLARE_CLASS(TestSheet)
  DECLARE_EVENT_TABLE()

  protected:
    wxTipWindow * tipper;
    wxTimer * m_tip_timer;
    wxString m_current_tip;
    wxRect m_current_rect;
    bool m_show_tool_tips;
    int m_tip_delay;
	bool enableToolTip;
    bool deviceSetupDialogCallback;
    wxSheetCoords cachedContextCoords;

    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
    void killTipTimer();
    void startTipTimer(const  wxString& tip, wxRect& cellRect);
    virtual void HandleCopyToAll (PrivacyWrapper<UTL_UTest> tobj, UUT_Block *srcBlock,	std::vector<BlockProperty *> props);
    virtual wxArrayInt decodeMenuIndices(int encodedMenus);
    virtual exVIEW_REASON doOnCommand ( wxCommandEvent& event); // 158302 MEM 06/02/2015 renamed OnCommand so we could wrap the function in SetIgnoreNotify

  public:

    TestSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("TestSheet")); ///< constructor
    virtual ~TestSheet(); ///< destructor

	  /// convenience function to get this sheet's TestWindow.
	  virtual TestWindow * GetTestWindow();

    /// iterates through the sheet selection and finds unique blocks that
    /// are selected. returns false if error
    virtual bool GetSelectedTestBlocks(wxArrayInt& blockArray);

    virtual bool DoAllBlocksWarning(bool isInherited, const wxString& message);

    // because i will call this VERY often, I want it in the test sheet.
    virtual bool GetShowToolTips() {return m_show_tool_tips;}
    virtual void SetShowToolTips(bool setit) { m_show_tool_tips = setit;}
    virtual void SetTipDelay(int delay) { m_tip_delay = delay;}

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );

    void OnCommand ( wxCommandEvent& event);
    void OnStringFinder(wxCommandEvent& event);

    void DoSheetDoubleClickEvent(wxSheetEvent& event);
    void OnBreakpointButton ( wxCommandEvent & );
    void OnTipTimer( wxTimerEvent& event );
    void OnFind(wxFindDialogEvent& event);
	void OnCellLeftUp( wxSheetEvent& ev );
	void OnCellLeftDown( wxSheetEvent& ev ) {ev.Skip(true);}

    void OnUpKillTipWindow(wxKeyEvent& event);

    /// called with in the ProcessGridCellMouseEvent if we're moving and it means to do something with 
    /// the timer. 
    /// if this is a leaving event, then sends false so the any running tip timer can be killed.
    /// if not a leaving event, then sends in the result of GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL
    virtual void UpdateToolTipHandler(wxMouseEvent& event, bool );
private:
	void IncludeAllObjectTypes(ExprCacheCellWx *exprCell, ev_type  &etype, wxArrayInt& inttypes,wxArrayString &arrTypes);

    void DoGroupMenuItems(wxMenu* menu, CacheCellWx *cell);
    void AddReExecuteMenus(wxMenu* menu, CacheCellWx *cell);
    void AppendResultsProcessingOptions(wxMenu* menu, CacheCellWx* cell);
    void OnIdle(wxIdleEvent& event);

	void InsertCopiedCells(CacheCellWx *cell, int block, int row, int col);
};

/** Unison test editor control that interfaces with the aui 
    editorfarm notebook. 
*/
class TestWindow : public BaseTestWindow  
{ 
  DECLARE_CLASS(TestWindow)
  DECLARE_EVENT_TABLE()
 private:
  TestSheet *m_blocks_sheet;  

protected:

  /// flush the cache and refresh the blocks sheet
  void refreshBlocks(bool flushCache);
  void rebuildBlocks(bool redrawTable);
// 145634 vsargsya 2013_11_07
  void refreshSetup(bool flushCache);

 public:

   // decode the update hint based upon the current state
   enum {
	 TE_DO_NOTHING = 0,
	 TE_REFRESH_PORT_INFO = 0x0001,
	 TE_REFRESH_BLOCK_INFO = 0x0002,
   TE_REFRESH_CONTROL_PANEL = 0x0004,
   TE_REFRESH_SETUP_OBJECTS = 0x0008,
	 TE_RESRESH_ALL = TE_REFRESH_PORT_INFO | TE_REFRESH_BLOCK_INFO|TE_REFRESH_CONTROL_PANEL|TE_REFRESH_SETUP_OBJECTS,
   TE_REBUILD_SETUP_OBJECTS = 0x0020,
	 TE_REBUILD_PORT_INFO = 0x0040 | TE_REFRESH_PORT_INFO,
     TE_REBUILD_BLOCK_INFO = 0x0080 | TE_REFRESH_BLOCK_INFO,
	 TE_REBUILD_ALL = TE_REBUILD_PORT_INFO | TE_REBUILD_BLOCK_INFO|TE_REBUILD_SETUP_OBJECTS|TE_REFRESH_CONTROL_PANEL,
     TE_UPDATE_TOOL_BAR  = 0x1000
   };
  /** TestWindow constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
   TestWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
   virtual ~TestWindow();
   /// one of our children has the focus, go tell the aui manager
   void OnChildFocus( wxChildFocusEvent& event);
                                              // 
   void OnSize( wxSizeEvent & event); // focus 
   void DoRefresh(int flushWhat);  // get the sheet to redraw
   void DoGlobalResultDialog ( ); // wxID_CANCEL or wxID_OK

   TestSheet *get_blocks_grid () { return m_blocks_sheet; }
   UnisonSheet *get_port_grid () { return m_port_sheet; }

   void SetDoubleClick(signed int dclick) {m_double_click = dclick;}
   signed int GetDoubleClick() {return m_double_click;}

   bool DoMakeLocal ();

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
   void OnCommand ( wxCommandEvent& event);
   void OnUpdateUI( wxUpdateUIEvent& event);
   void OnMakeLocal (wxCommandEvent &event );

   void IgnoreRightClick(wxMouseEvent& event);

   friend class TestEditorView;
   friend class TestDocument;
};

/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class TestEditorView : public BaseTestEditorView
{
  DECLARE_DYNAMIC_CLASS(TestEditorView)
  DECLARE_EVENT_TABLE()

private:

protected:

  // helper function to decode the update hint
  int checkTestBlock(int hint);
  int checkPortInfo( int hint );

  wxArrayString m_context_menus; // these are the context menus that the sheet uses for EXPR_STRING

//  virtual exIdHandles getActiveViewMenuHandles();

 public:  
  TestEditorView();
  virtual ~TestEditorView();
  void OnActivateView(bool activate, ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView));
  void OnChangeFilename();

  wxString GetContextMenu(int index);

  void UpdateMenus();
  void UpdateToolbars();

  exIdHandles GetMenuHandles();
   // get the view's set of toolbar handles that it can support at the moment
  exIdHandles GetToolbarHandles();

  virtual int GetLockedIcon();
  virtual int GetIcon();

  bool OnCreate(ewDocument *doc, signed int flags);
  void OnDraw(wxDC *dc);
  void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
  void OnFind(wxFindDialogEvent& event); 
  wxPrintout *OnCreatePrintout();

  void OnMakeLocal (wxCommandEvent &event);

  void OnCommand (wxCommandEvent & );

  wxString GetSelection();//AA.
};

class MapItem;

WX_DECLARE_OBJARRAY( MapItem*, AdapterMap ); 

class MapItem
{
public:
  int m_group; // helps for the spanning
  int m_span; // helps for the spanning

  int m_row; // this is the cache table row
  int m_previous;// the last index on the previous row, -1 on new group
  int m_last; // the last index handled by this map item
  bool m_treatAsBlockHeading;

  MapItem(int groupId, int row, int prev, int last);
  ~MapItem(){};                     
  int GetRow() {return m_row;}
  int GetPrevious() {return m_previous;}
  int GetEnd() {return m_last;}
  int GetGroupId() {return m_group;}

  void SetGroupSpan(int span) { m_span = span;}
  int GetGroupSpan() {return m_span;}
  bool StopSpan() {return m_treatAsBlockHeading;}

  void Set(int prev, int cache_col, bool treatAsBlockHeading = false) 
		{ m_previous = prev; m_last = cache_col; m_treatAsBlockHeading = treatAsBlockHeading;}
  void DebugDump();

};

class TestTreeHouse : public tree_house
{
public:

  TestTreeHouse();
  virtual ~TestTreeHouse();
};


#define BLOCK_HEADING_WIDTH 7
class TestSheetAdapter : public SheetAdapterWx
{
  wxSheetSelection* m_spannedCells;     // spanned blocks
  CacheDisplayWrapper * m_test_wrapper; // update the wrapper every time you update cachetable!
  TestTreeHouse * m_tree_datasource;

  bool m_wrapIt;
  signed int m_min_col_width;
  signed int m_max_col_width;

  /// Based upon the contents of the parameter stream and the 
  /// mapping, determine which cells should be spanned. 
  void makeSpans();

  /// Clears the spanned blocks and applies the newly defined span blocks
  void applySpanning(); 

  // tree access methods
  tree_node * getNode(int ss_row);
  int ssRowToWrapper(int ss_row);
  int ssColToWrapper(int ss_col);

protected:
  void zapTree();
  void fillTree(CacheDisplayWrapper *);

public:
  TestSheetAdapter();
  ~TestSheetAdapter();

  void Rebuild();

  /// the adapter's wrap it flag, although the blocks handle this, it is convenient to
  /// have this super flag that indicates if any one is wrapped. If no one is wrapped, then there
  /// is never any need to rebuild upon an OnSize event.. It doesn't cause a flush or a redraw so do that as
  /// necessary. I didn't have it do an automatic update as this might be part of
  /// a rebuild process.
  void SetWrap(bool wrap) {m_wrapIt = wrap;}
  bool IsWrapped() {return m_wrapIt;}

  /// for figuring out wrappting/BestGuessSize etc. We don't need a long, but the
  /// config settings seem to not have a GetInteger....
  void SetColumnBoundaries(signed int min_col_width,signed int max_col_width)
  { m_min_col_width = min_col_width;m_max_col_width = max_col_width;}

  signed int GetMinColBoundary() {return m_min_col_width;}
  signed int GetMaxColBoundary() {return m_max_col_width;}

  CacheDisplayWrapper * GetWrapper() {return m_test_wrapper;}
  CacheDisplayWrapper * ResetWrapper();

  /// convenience funtion to return our converted sheet table
  TestSheetTable * GetTestSheetTable() {return (TestSheetTable*)GetSheetTable();}

  virtual wxSheetSelection*  GetSpanSelection() const { return m_spannedCells;}
  virtual TestWindow * GetTestWindow();

  virtual int GetNumberRows();
  virtual int GetNumberCols();

  /// because of the wrapping, don't use these row/col to cache converters. Instead,
  /// use the SSCoordsToCacheCoords Wrapping requires that we determine these together
  virtual int SSRowToCache(int ss_row) {return -1;}
  virtual int SSColToCache(int ss_col) {return -1;}

  // converts both the spreadsheet row and column to the appropriate cache row and column
  // return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  friend class TestSheetTable;
};


/** TestSheetTable is a virtual 2d container that is the
    interface for object text and attributes at a r,c 
    location. It is equivelent (kinda) to the
    SpreadsheetInterface object.
*/ 
class TestSheetTable : public BaseTestCacheTable
{
private:

    struct CellHelperBuildStruct {
        CellHelperBuildStruct(UUT_Block* uutBLockParam, int obj_row, int obj_col, int group, bool inContext, bool outContext)
        {
            uutBlock          = uutBLockParam;
            objRow            = obj_row;
            objCol            = obj_col;
            groupIndex        = group;
            menuIndices       = 0;
            inOutOfContext    = inContext;
            outOutOfContext   = outContext;
            testCellAttribute = TestSheetTable::NO_ATTRIBUTES;
            cellAttr          = UTL_ToolCellInfo::NO_ATTRIBUTES;
            isInherited       = false;
            bitmap            = nullptr;
            isExpression      = false;
            isBreakpointCell  = false;
        }
        ~CellHelperBuildStruct()
        {
            uutBlock = nullptr;
        }

        UUT_Block*                       uutBlock;
        int                              groupIndex;
        int                              objRow;
        int                              objCol;
        unsigned int                     testCellAttribute;
        UTL_ToolCellInfo::CellAttributes cellAttr;
        bool                             isInherited;
        const char**                     bitmap;
        int                              menuIndices;
        bool                             inOutOfContext;
        bool                             outOutOfContext;
        bool                             isExpression;
        bool                             isBreakpointCell;
    };

    // Cell builder helpers
    void SetSheetFont();
    void SetBuilderDefaultData();
    void SetBuilderMetaData(CellHelperBuildStruct& buildStruct, UTL_ToolCellData& utlCellData);
    void SetBuilderBreakpointState(EVO_FlowNode* flowNode, CellHelperBuildStruct& buildStruct);
    void SetBuilderLabel(CellHelperBuildStruct& buildStruct);
    void SetBuilderString(CellHelperBuildStruct& buildStruct, UTL_ToolCellData& utlCellData);
    void SetBuilderExpression(CellHelperBuildStruct& buildStruct, UTL_ToolCellData& utlCellData);
    void SetBuilderObject(CellHelperBuildStruct& buildStruct, UTL_ToolCellData& utlCellData);
    int  SetBuilderGenericData(CellHelperBuildStruct& buildStruct, UTL_ToolCellData& utlCellData);
    void SetBuilderBitMap(CacheCellWx* cell, CellHelperBuildStruct& buildStruct, int prependOffset);


    std::unique_ptr<wxSheetCellBuilder> blockBuilder;
    UUT_Block*                          builderBlock;

    std::unique_ptr<ActiveBreakPointHelper> breakPointHelper;

    void GetSureTestBreakpoint(CellHelperBuildStruct& buildStruct);

  /**
   * In order to mirror the contents of the blocks' matrices this
   * function builds a single cache cell representing the object's
   * cell The cell has not yet been added to the cache table.
   * 
   * @param block   the block index
   * @param obj_row the row to find the object's cell
   * @param obj_col the col to find the object's cell
   * @param inInContext is the test object's input paramters in
   *                    context?
   * @param outInContext is the test object's output paramaters in
   *                     context?
   * 
   * @return returns the created cell or NULL if error. Caller owns any
   *         memory created. and should call delete on it when done.
   */
  CacheCellWx * makeCacheCell(UUT_Block * uutBLock, int obj_row, int obj_col, int group, 
                            bool inOutOfContext, bool outOutOfContext);

protected:

  virtual void clearSpans();
/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
  virtual void doViewRebuild();

public:

  TestSheetTable (TestDocument * doc, IdeConfigAccess * access = NULL);
  virtual ~TestSheetTable();

  // MEM 2009-03-24 124325 Added to decouple the object's cell attributes from the tool's cell attributes
  unsigned int UTLCellAttrToTest(UTL_ToolCellInfo::CellAttributes cellAttr);
  TestDocument* GetTestDocument();
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  void SetValue( const wxSheetBlock&, const wxArrayString & );
  wxString GetValue( const wxSheetCoords& coords );

  bool DoAllBlocksWarning(const wxSheetCoords& coords, int side_effects);
  bool DoAllBlocksWarning(const wxSheetBlock& selection, int side_effects);
  bool WarnOutputExpr(UTL_UTest * uTest, const wxSheetCoords& coords);

  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }

  virtual void makeAll();
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );

  /// helper function to determine what the SheetAdapterWx marker flags are from
  /// the cellAttr
  virtual int getMarkerEdges(UTL_ToolCellInfo::CellAttributes cellAttr);

  virtual PrivacyWrapper<UTL_UTest> GetTest();

  virtual void ReloadTest();

  virtual void FlushCache();

/**
 * Rebuild the default cells, cache, wrapper, tree, and spanning.
 * 
 * @param redrawTable if true, then we refresh the sheet at the
 *                    end.
 */
  virtual void Rebuild(bool redrawTable = true);
  virtual void UpdateSettings();

/**
 * In response to the user changing the column width either by dragging it or
 * double clicking on the column sizer, recalculates the
 * wrapper, and rebuilds the tree and the spanned blocks.
 */
  virtual void UserChangedColumnWidth();

  virtual void ApplyColumnWidths();
  wxArrayInt & GetColumnWidthsArray() {return _ColumnWidths;}
  virtual void SetColumnWidthsArray(wxArrayInt& columnWidths) {_ColumnWidths = columnWidths;}

  /// Set the stored buffer string
  virtual wxString GetString(const wxSheetCoords &coords ) ;
  virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
  virtual void ResetString();

  virtual TestSheetAdapter* GetTestSheetAdapter() { return (TestSheetAdapter*)GetSheetAdapter();}
  virtual void SetTestSheetAdapter(TestSheetAdapter * adapter) {SetSheetAdapter(adapter);}

  /// convenience function to get this sheet's TestWindow.
  virtual TestWindow * GetTestWindow();

  virtual bool HasA(const wxSheetCoords&, TestSheetTable::TestCellAttributes);
  virtual bool HasA(CacheCellWx *, TestSheetTable::TestCellAttributes);
  virtual bool HasExprFinder(ExprFundementalType fund);
  virtual bool HasAStringFinder(ExprFundementalType fund);

  virtual bool IsAExec(const wxSheetCoords& coords);
  virtual bool IsATitle(const wxSheetCoords& coords);
  virtual bool IsAArrayOf(const wxSheetCoords& coords);

  friend class TestSheetAdapter;
};



class PortTable;

/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.

    UTL integration

    the name of the document is the name of the test object.
 */
class TestDocument: public BaseTestDocument
{
  DECLARE_DYNAMIC_CLASS(TestDocument)
 private:
  TestSheetTable *m_table;
  void doSetTestGroup(bool isReload);
  int initTest();

  int reloadTest();

  bool m_input_context;
  bool m_output_context;
  bool m_is_block_inherited;

 public:
  TestDocument();
  ~TestDocument();

  void UpdateTest(); // update the menus and toolbars

  wxSTD ostream& SaveObject(wxSTD ostream& stream);
  wxSTD istream& LoadObject(wxSTD istream& stream);
  bool OnOpenDocument(const wxString& filename);  // 143919 MEM 2012-08-08

  virtual bool IsWrapped();

  virtual void DisplayFreeze(); ///< helper to deal with freezing/unfreezing widgets
  virtual void MakeActiveContext(PrivacyWrapper<UTL_UTest> utest);
  virtual void SetControlPanel();

  virtual TestSheetTable *GetTableData();
  // 144853 MEM 2012-09-27 
  virtual bool IsBlocksInherited(bool use_cache);

  // 144853 MEM 2012-09-27 
  virtual bool IsTestInherited(bool use_cache);
  virtual bool GetSetupIsInherited(setup_object_type);
  virtual bool GetPortsIsInherited();

  virtual void MakePortDefinitionLocal();
  virtual void MakeListLocal(setup_object_type);

  /// Get the list to document adapter object
  virtual SetupListData *GetSetupData(setup_object_type which);
  /// Get the allowed setup types from the test object.
  virtual void GetAllowedSetupTypes(setup_object_type which, wxArrayString& allowedTypesArray);

  // Test Object  Handling - goes to the actual object Note: 2 versions so call the one you need.
  virtual PrivacyWrapper<UTL_UTest> GetUTest_no_sem(); // does not get the semaphore
  virtual PrivacyWrapper<UTL_UTest> GetUTest_sem(); // gets the semaphore

  virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored names

  virtual PortTable * GetPortTable() { return m_portTable;}
  virtual bool OnNewDocument(); // 116488 needed to add new object naming
  virtual void DebugDump ();

  // default for handling a client message is to do nothing and return false
  bool OnClientMessage( void* client_obj_ptr, int16 message1, 
					    int16 message2,int16 message3, int16 message4, 
						int16 message5 );

  virtual bool UsesGlobalResult();
  virtual void ChangeGlobalResultExpr(const wxString& exprString);
  virtual void UpdateGlobalResultDisplay();

  virtual bool HasInputContext() {return (m_input_context);}
  virtual void SetInputContext(bool hasContext) {m_input_context = hasContext;}
  virtual bool HasOutContext() {return (m_output_context);}
  virtual void SetOutputContext(bool hasContext) {m_output_context = hasContext;}

// 145634 vsargsya 2013_11_07
  virtual int GetNumOfSpecObjects();
  virtual BaseSymbol * GetSpecObject(int where );

// 145634 vsargsya 2013_11_07
  bool Inherit(const wxString* testGroup=NULL);
  void UpdateSetupData();
  void ChangeGlobalResultExprImpl(const wxString& exprString);

  void RenameObject(BaseSymbol*bs); //Rename m_test_group_name variable  SPR155341 31.10.2014 Lidia
};


// wxCommand is a base class for modelling an application command,
// which is an action usually performed by selecting a menu item,
// pressing a toolbar button or any other means provided by the
// application to change the data or view.

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class testEnterCommand : public ewCommand
{
 protected:
  ewDocument *doc; ///< document it resides in 
  int row, col;    ///< location in the document
  wxString deletedText; ///< save old text
	  
 public:
  testEnterCommand(const wxString& cmdname, ewDocument *ddoc, int rr, int cc, const char *str );
  ~testEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

// Undo type for undoing and redoing buffer modification, only
class testBufferCommand: public ewCommand
{
 protected:
  ewDocument *doc; // document it resides in 
  int row, col;    // location in the document
  wxString deletedText; // save old text
 public:
  testBufferCommand(const wxString& cmdname, ewDocument *ddoc, int rr, int cc, const char *str );
  ~testBufferCommand (void);
  bool Do(void);
  bool Undo(void);
};

// Undo types for undoing row and column insert/delete.
class testRowInsCommand: public ewCommand
{
 protected:
  ewDocument *doc;
  int fromRow;
  int thruRow;
 public:
  testRowInsCommand(const wxString& cmdname, ewDocument *ddoc, int from, int thru );
  ~testRowInsCommand (void);
  bool Do(void);
  bool Undo(void);
};

class testColInsCommand: public ewCommand
{
 protected:
  ewDocument *doc;
  int fromCol;
  int thruCol;
  
 public:
  testColInsCommand(const wxString& cmdname, ewDocument *ddoc, int from, int thru );
  ~testColInsCommand (void);
  bool Do(void);
  bool Undo(void);
};

class testRowDelCommand: public ewCommand
{
 protected:
  ewDocument *doc;
  int atRow;
  int nRows;
  char *deletedData;

 public:
  testRowDelCommand(const wxString& cmdname, ewDocument *ddoc, int at, int nn );
  ~testRowDelCommand (void);
  bool Do(void);
  bool Undo(void);
};

class testColDelCommand: public ewCommand
{
 protected:
  ewDocument *doc;
  int atCol;
  int nCols;
  char *deletedData;

 public:
  testColDelCommand(const wxString& cmdname, ewDocument *ddoc, int at, int nn );
  ~testColDelCommand (void);
  bool Do(void);
  bool Undo(void);
};


/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class sheetEnterCommand : public ewCommand
{
 protected:
  TestDocument *m_doc;           // document it resides in 
  bool m_multicellEnter;           // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  sheetEnterCommand( TestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  sheetEnterCommand( TestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~sheetEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

 
class sheetAddBlockCommand : public ewCommand
{
 protected:
  TestDocument *m_doc;        // document it resides in 
  int m_block;                // block number
 public:
  sheetAddBlockCommand( TestDocument *ddoc, int block  );
  ~sheetAddBlockCommand();
  bool Do(void);
  bool Undo(void);
};

class sheetDeleteBlockCommand : public ewCommand
{
 protected:
  TestDocument *m_doc;        // document it resides in 
  int m_block;                // block number
 public:
  sheetDeleteBlockCommand( TestDocument *ddoc, int block );
  ~sheetDeleteBlockCommand ();
  bool Do(void);
  bool Undo(void);
};

//--------------------------------------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

enum TEST_SETUP_COLUMN
{
  TEST_SETUP_SPEC_MASK,
  TEST_SETUP_SPEC_NAME,
  TEST_SETUP_SPEC_CATEGORY,
  TEST_SETUP_ENTRY_OBJECT,
  TEST_SETUP_EXIT_OBJECT,
  TEST_SETUP_MISC_NAME,
  TEST_SETUP_MISC_VALUE,
  TEST_SETUP_COLUMN_MAX,
}; 

// 145634 vsargsya 2013_11_07
enum TEST_SETUP_MISC
{
  TEST_SETUP_MISC_HEADER,
  TEST_SETUP_MISC_RESULT_EXP,
  TEST_SETUP_MISC_INHERIT,
  TEST_SETUP_MISCS,
};

// 145634 vsargsya 2013_11_07

class TestSetupSheet : public BaseSetupSheet
{
  DECLARE_CLASS(TestSetupSheet)
  DECLARE_EVENT_TABLE()

protected:

  virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);
  virtual BaseSetupEnterCommand* CreateSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock& selection, const wxArrayString& objname);
  exVIEW_REASON doOnCommand(wxCommandEvent& event);

public:

  TestSetupSheet(wxWindow *parent, wxWindowID id,
            const wxPoint& pos = wxDefaultPosition,
            const wxSize& size = wxDefaultSize,
            signed int style = wxWANTS_CHARS,
            const wxString& name = wxT("TestSetupSheet")); 
  virtual ~TestSetupSheet(); 

  /// convenience function to get this sheet's TestWindow.
  virtual TestWindow * GetTestWindow();

  // event handlers
  void OnCommand ( wxCommandEvent& event);
  void DoSheetDoubleClickEvent(wxSheetEvent& event);

  void InheritTestGroup(const wxSheetCoords& coords);
  void SelectCategory(const wxSheetCoords& coords);

  virtual void DeleteCellsImpl(int col, int startRow, int delCount, bool bCut);
  
  const wxSheetCoords& ContextCoords(){return m_context_coords;};
};

//--------------------------------------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

class TestSetupSheetAdapter : public BaseSetupSheetAdapter
{
public:
	TestSetupSheetAdapter(){}
	~TestSetupSheetAdapter(){}

	virtual int ColToObj(int cache_col);

	virtual int ObjToCol(setup_object_type type);
};

//--------------------------------------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

class TestSetupSheetTable : public BaseSetupSheetTable
{
	enum ESetupListData
	{
		SLD_SPEC_MASK,
		SLD_ENTRY_OBJ,
		SLD_EXIT_OBJ,
	};

protected:

    int GetNumberOfObjs(ESetupListData eSetupListData) {return m_setupArray[eSetupListData]->GetNumOfObjectRows();};

public:

    TestSetupSheetTable (BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray& setupArray);
    virtual ~TestSetupSheetTable();

    const SetupListDataArray& GetSetupData() const { return m_setupArray; };

    int GetNumberRows();
    int GetNumberCols();

    void SetValue( const wxSheetCoords&, const wxString& ); 

    void SetValue( const wxSheetBlock&, const wxArrayString & );

    wxString GetValue( const wxSheetCoords& coords );

    virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col, bool readOnlyRow = false);

    virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );

    wxArrayInt & GetColumnWidthsArray() { return(_ColumnWidths); }

    virtual wxString GetString(const wxSheetCoords &coords ) ;

    virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);

    virtual void ResetString();
	
    virtual TestSetupSheetAdapter* GetSetupSheetAdapter() { return (TestSetupSheetAdapter*)BaseSetupSheetTable::GetSheetAdapter();}

	void GlobalResultExpr(wxString& exp, wxString& value);

    friend class TestSetupSheetAdapter;
};

//--------------------------------------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

class TestSetupEnterCommand : public BaseSetupEnterCommand
{
public:
    TestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname);
    TestSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock& selection, const wxArrayString& objname);

    virtual ~TestSetupEnterCommand(void);

protected:
	  bool DoImpl(int cache_row, int cache_col, const wxString& newname, wxString& oldname, bool first=true);
}; 

//--------------------------------------------------------------------------------------------------------
// 145634 vsargsya 2013_11_07

class TestSetupDelCommand : public BaseSetupDelCommand
{
public:
    TestSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut=false);

    virtual ~TestSetupDelCommand(void);

protected:
    virtual bool DoImpl(int cache_row, int cache_col, wxString& oldname, bool first=true);
	virtual bool UnDoImpl(int cache_row, int cache_col, const wxString& oldname);
}; 


#endif
