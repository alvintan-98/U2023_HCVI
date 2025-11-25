/////////////////////////////////////////////////////////////////////////////
// Name:        FuncEditor.h
// Purpose:     Function Call object editting component
// Author:      Mylene Marquez
// Licence:	  LTX Propriorty Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef FUNCCALLEDITOR_H
#define FUNCCALLEDITOR_H  

#ifndef _WX_WX_H_
	#include <wx/wx.h>
#endif


#ifndef EWDOCVIEWH 
	#include "EWDocView.h"
#endif
#ifndef LTX_CONTROLS_HXX
	#include <ltxControls.h>
#include "include/pointer_base.hxx"
#include "include/spreadsheet.hxx"
#include "include/expr.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "mtplib/expr_fundemental_type.hxx"
#include "include/CacheTable.hxx"
#include "mtplib/ev_type.h"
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
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#include "include/EV_Comm.hxx"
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
#ifndef GEN_FINDERS_H
#include <GeneratedFinders.h>
#include "include/symtab.hxx"
#endif
#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>

#include <UTL_FunctionCall.h>
#include <wx/dynarray.h>

// we share the bank and parameter stream data structures
#include <TestEditor.h>

class IdeFrame;
class FuncCallSheetTable;
class FuncCallDocument;
class FuncCallWindow;
class FuncCallView;

class FuncFinderContext : public FinderContext
{
  int _row;
  int _col;
  EVO_Test* _test_obj;

public:
  FuncFinderContext(UTL_FunctionCall* fcobj, EVO_Test * tobj, int which_finder, int row, int col);
  virtual ~FuncFinderContext() {}

  EVO_Test* GetTestObject();

  Expr * GetCellExpr();

  wxString GetCaption();
  ExprFinderListEntryArray* GetListEntries(int which, Expr *expr);

  bool ShowsRequiresTestObject();

};


class FuncCallSheet : public UnisonSheet
{
	DECLARE_CLASS(FuncCallSheet)
	DECLARE_EVENT_TABLE()

	FuncCallWindow * _func_call_window;

protected:
  wxArrayInt decodeMenuIndices(int encodedMenus);
	virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

public:

	FuncCallSheet(wxWindow *parent, wxWindowID id,
								const wxPoint& pos = wxDefaultPosition,
								const wxSize& size = wxDefaultSize,
								signed int style = wxWANTS_CHARS,
								const wxString& name = wxT("FuncCallSheet"));	///< constructor
	virtual ~FuncCallSheet();	///< destructor

	/// convenience function to get this sheet's FuncCallWindow.
	virtual FuncCallWindow * GetFuncCallWindow();

	// event handlers
	void OnCellRightDown( wxSheetEvent& ev );
  void OnStringFinder(wxCommandEvent& event); // 143787 MEM 2012-10-04 GeneratedFinder support
	void OnCommand ( wxCommandEvent& event);
  void OnFind(wxFindDialogEvent& event); // find event handlers

    void DoSheetDoubleClickEvent(wxSheetEvent& event);
};

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class funcCallEnterCommand : public ewCommand
{
 protected:
  FuncCallDocument *m_doc;           // document it resides in 
  bool m_multicellEnter;           // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  funcCallEnterCommand( FuncCallDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
  funcCallEnterCommand( FuncCallDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~funcCallEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

/** Unison test editor control that interfaces with the aui 
		editorfarm notebook. 
*/
class FuncCallWindow : public UnisonPanel  
{ 
	DECLARE_EVENT_TABLE()
	private:
	FuncCallSheet *m_sheet;  
	FormulaBar * m_command_text;
	wxImageList *m_imageList;	// test editor specific images like the result expr button icons
    wxSize m_oldSize;

protected:

	/// flush the cache and refresh the blocks sheet
	void refreshBlocks(bool flushCache);
	void rebuildBlocks(bool redrawTable);

public:

	// decode the update hint based upon the current state
	enum {
		FC_DO_NOTHING = 0,
		FC_REFRESH_SHEET_INFO = 0x0001,
		FC_REBUILD_SHEET_INFO = 0x0002,
		FC_REBUILD_ALL = FC_REFRESH_SHEET_INFO | FC_REBUILD_SHEET_INFO,
	};
	/** FuncCallWindow constructor
			@param vv  is the view this controls is linked to
			@param parentw  is the aui notebook tab in the editor farm
			@param pos  is the position (aui notbook will override this)
			@param size  is the size of the control (aui notbook will override this)
			@param style  is the window styles flag
	*/
	FuncCallWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
	~FuncCallWindow();
	ewView *GetView() const { return(m_view);}
	void DoRefresh(int flushWhat);	 // get the sheet to redraw

	FormulaBar * GetFormulaBar() {return(m_command_text);}
	FuncCallSheet *GetSheet () { return(m_sheet);}

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
	void OnCommand ( wxCommandEvent& event);
	void OnUpdateUI( wxUpdateUIEvent& event);
	void OnFocusWindow( wxFocusEvent & event); // focus 
	void OnSize( wxSizeEvent & event); // focus 

	friend class FuncCallView;
};


/** The ewView class can be used to model the viewing and editing component 
		of an application's file-based data. It is part of the document/view framework 
		and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class FuncCallView : public ewView
{
	DECLARE_DYNAMIC_CLASS(FuncCallView)
  DECLARE_EVENT_TABLE()

	private:
	wxWindow     *m_parent;	 ///< pointer to the parent wxWindow object
	wxPanel      *m_panel;		///< pointer to the composite parent
	stgcore::Privacy cachePrivacy; // used because getting locked icon is run-time and may not be able to quickly get semaphore


protected:

	// helper function to decode the update hint
	int checkFunctionCall(int hint);
	bool doWhat(int bits, int what);

  wxArrayString m_context_menus; // these are the context menus that the sheet uses for EXPR_STRING

public:  
	FuncCallView();
	~FuncCallView();
	wxPanel *GetEditor() const { return(m_panel);}

  virtual BaseSymbol * GetBaseSymbol();

  exIdHandles GetMenuHandles();
  exIdHandles GetToolbarHandles();
  wxString GetContextMenu(int index);

  void UpdateMenus();
  void UpdateToolbars();

  void OnChangeFilename();

	bool OnCreate(ewDocument *doc, signed int flags);
        wxPrintout *OnCreatePrintout();
	void OnDraw(wxDC *dc);
	void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
	bool OnClose(bool deleteWindow = true);
	void OnFind(wxFindDialogEvent& event); 
	void OnCommand (wxCommandEvent & );
	virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
	virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes

    wxString GetSelection();//AA.
};

#define FUNCCALL_HEADING_WIDTH 2

class FuncCallSheetAdapter : public SheetAdapterWx
{
  wxSheetSelection* m_spannedCells;           // spanned blocks
  CacheDisplayWrapper * m_funccall_wrapper; // update the wrapper every time you update cachetable!

  bool m_wrapIt;
  signed int m_min_col_width;
  signed int m_max_col_width;

/// Based upon the contents of the wrapper, create the spanned blocks for  the sheet
  void makeSpans();

  /// Clears the spanned blocks and applies the newly defined span blocks
  void applySpanning(); 

protected:

public:
  FuncCallSheetAdapter();
  ~FuncCallSheetAdapter();

	void Rebuild();

    CacheDisplayWrapper * GetWrapper() {return m_funccall_wrapper;}
    CacheDisplayWrapper * ResetWrapper();

  /// the adapter's wrap it flag, note that this is temporary until the blocks can
  /// handle this on their own. It doesn't cause a flush or a redraw so do that as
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

  /// convenience funtion to return our converted sheet table
  FuncCallSheetTable * GetFuncCallSheetTable() {return(FuncCallSheetTable*)GetSheetTable();}
  virtual FuncCallWindow * GetFuncCallWindow();
  virtual int GetNumberRows();
  virtual int GetNumberCols();

  // since the tool prepends the heading label and value rows, the 
  // conversion from cache to object is stactically defined
  virtual int CacheRowToObj( int cache_row) { return cache_row;}
  virtual int CacheColToObj( int cache_col) { return cache_col;}

  // converts both the spreadsheet row and column to the appropriate cache row and column
  // return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual wxSheetSelection*  GetSpanSelection() const { return m_spannedCells;}

  friend class FuncCallSheetTable;

};
#define FUNC_CALL_SHEET_HEADING_VALUE 1 // special for SetValue of multiple coords

#define FUNC_CALL_HEADING_LABEL_ROW 0
#define FUNC_CALL_HEADING_VALUE_ROW 1
#define FUNC_CALL_PARAMETER_LABEL_ROW 2

#define FUNC_CALL_METHOD_CELL 0
#define FUNC_CALL_RETURN_CELL 1
#define FUNC_CALL_VALUE_CELL 2
#define FUNC_CALL_MIN_COL 3

#define FUNC_CALL_METHOD_CELL_ROW 1

/** FuncCallSheetTable is a virtual 2d container that is the
		interface for object text and attributes at a r,c 
		location. It is equivelent (kinda) to the
		SpreadsheetInterface object.
*/ 
class FuncCallSheetTable : public LTXSheetCacheTable
{
private:
  UTL_FunctionCall *m_func_call_obj; // needed for makeCell and GetAttr
  CacheCellWx *m_default_cell;
  CacheCellWx *m_insensitive_default_cell;
  wxArrayInt _ColumnWidths;

  wxString m_formula_string; // place to save the data so we don't unnecessarily need a semaphore

  CacheCellWx * makeDefaultCell(int which); // makes cell containing the default stuff. should only be called once

protected:

  /// helper function to create a bank of cell coordinates that are relative to the block
  /// returns the height of the bank or 0 if error
  virtual void clearSpans();
  CacheCellWx * getDefaultCell(bool useInsensitiveDefault = false);
  void freeDefaultCell( int which );

  /**
   * doViewRebuild updates the CacheDisplayWrapper and spanning.
   * It applies any column width changes.
   */
  virtual void doViewRebuild();

public:

	/// combination of UTL_ToolCellMatrix attributes and implied cell purpose
	/// we don't need the UTL_ToolCellMatrix cell type here as there are CacheCellWx classes
	/// that deal with the Objects, Expr, and String cells already EXCEPT for NO_CELL
	enum FuncCallCellAttributes { 
		// UTL_ToolCellMatrix attributes
		NO_ATTRIBUTES = 0x00000000, 
		INPUT_VALUE   = 0x00000001,			 // can pertain to both the in/out
		OUTPUT_VALUE  = 0x00000002,			 //   value and label cells
		PARAM_GROUP_LABEL = 0x00000004,
        BLOCK_WRAPPED = 0x00000008,
    BLOCK_DISABLED = 0x00000010,

		// UTL_ToolCellMatrix NO_CELL cell type
		NO_CELL = 0x00000100, 
    
		// Parameter Value Types
		ARRAY_OF_GROUP = 0x00000200, // this is part of an array of group

		// implied cell purpose
		FUNCALL_HEADING_ROW = 0x00001000,	 // purpose is a FunctionCall heading
		FUNCALL_VALUE_ROW = 0x00002000,		 // purpose is a FunctionCall heading value

		PARAM_HEADING_ROW = 0x00004000,	// purpose is a parameter heading
		PARAM_VALUE_ROW = 0x00008000,	// purpose is a parameter value
    FAKE_LAST_ROW = 0x00010000, // last row, probably in the array of group
	};


	FuncCallSheetTable (LTXConfigAccess *access);
	virtual ~FuncCallSheetTable();

  // MEM 2009-03-24 124325 Added to decouple the object's cell attributes from the tool's cell attributes
  unsigned int UTLCellAttrToFuncCall(UTL_ToolCellInfo::CellAttributes cellAttr);

	int GetNumberRows();
	int GetNumberCols();
	void SetValue( const wxSheetCoords&, const wxString& ); 
  void SetValue( const wxSheetBlock&, const wxArrayString & );

	wxString GetValue( const wxSheetCoords& coords );

	wxSheetCoords* GetCacheCellCoords(const wxSheetCoords &coords );

	bool IsEmptyCell( const wxSheetCoords& ) { return(FALSE);}
  virtual int getMarkerEdges(UTL_ToolCellInfo::CellAttributes cellAttr);
	virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col );
	virtual void makeAll( );
	virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );

	virtual UTL_FunctionCall *GetObject();

	/// refocuses the data containers on the new test object. Note that the cache table
	/// and parameter stream will be flushed. The sheet adapter and parameter stream will be rebuilt.
	virtual void SetObject( UTL_FunctionCall *);
	virtual void FlushCache();
	virtual void Rebuild(bool redrawTable = true);

	/// update the sheet's understanding of it's settings
	virtual void UpdateSettings();
    /**
     * In response to the user changing the column width either by dragging it or
     * double clicking on the column sizer, recalculates the
     * wrapper, and rebuilds the spanned blocks.
     */
	virtual void UserChangedColumnWidth();

	virtual void ApplyColumnWidths();
	wxArrayInt & GetColumnWidthsArray() {return(_ColumnWidths);}

	/// Set the stored buffer string
	virtual wxString GetString(const wxSheetCoords &coords ) ;
	virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
	virtual void ResetString();

	virtual FuncCallSheetAdapter* GetFuncCallSheetAdapter() { return(FuncCallSheetAdapter*)GetSheetAdapter();}
	virtual void SetFuncCallSheetAdapter(FuncCallSheetAdapter * adapter) {SetSheetAdapter(adapter);}

	/// convenience function to get this sheet's FuncCallWindow.
	virtual FuncCallWindow * GetFuncCallWindow();

	virtual bool HasA(const wxSheetCoords&, FuncCallSheetTable::FuncCallCellAttributes);
	virtual bool HasA(CacheCellWx *, FuncCallSheetTable::FuncCallCellAttributes);
  virtual bool HasExprFinder(ExprFundementalType fund);
  virtual bool HasAStringFinder(ExprFundementalType fund);
  virtual bool IsAExec(const wxSheetCoords& coords);

	friend class FuncCallSheetAdapter;
};


/** The ewDocument class can be used to model an application's object and 
		file-based data. It is part of the document/view framework, and cooperates 
		with the ewView, ewDocTemplate and ewDocManager classes.

		UTL integration

		the name of the document is the name of the test object.
 */
class FuncCallDocument: public ewDocument
{
	DECLARE_DYNAMIC_CLASS(FuncCallDocument)
	private:
	FuncCallSheetTable *m_table;
	UTL_FunctionCall * m_func_call_obj;
  wxString m_func_obj_name; // used in recovery after overlay 

public:
	FuncCallDocument();
	~FuncCallDocument();

	wxSTD ostream& SaveObject(wxSTD ostream& stream);
	wxSTD istream& LoadObject(wxSTD istream& stream);
	virtual bool OnSaveDocument(const wxString& filename);
	virtual bool OnOpenDocument(const wxString& filename);
	virtual bool IsModified(void) const;
	virtual void Modify(bool mod);

	virtual bool ValidBaseSymbol(bool checkEmpty = false);// 152294 MEM returns true if its basesymbol is still valid

	virtual bool IsWrapped();

	virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name

	virtual FuncCallSheetTable *GetTableData();
	virtual UTL_FunctionCall *GetObject();
	virtual int SetObject( UTL_FunctionCall *);
	virtual bool OnNewDocument(); 
	virtual void DebugDump ();

	// default for handling a client message is to do nothing and return false
	bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
												int16 message3, int16 message4, int16 message5 );
	virtual void RegisterObjects();
	virtual void UnregisterObjects();

	void RenameObject(BaseSymbol*bs); //Rename m_func_obj_name variable  SPR155341 31.10.2014 Lidia
};


class FuncCallPrintout: public UnisonPrintout {
protected:
    FuncCallWindow* m_panel;       // parent test object we are printing

    wxRect m_drawRect;        // rectangle in which to draw sheet page
    int m_flags;
    int m_minPage;
    int m_maxPage;

    wxString m_header;         // header string
    wxString m_footer;         // footer string

public:
	FuncCallPrintout(FuncCallWindow* gridCtrl,const wxString& title, wxString header, wxString footer);

	void SetPanel(FuncCallWindow* panelCtrl);
	FuncCallWindow* GetPanel()const;

	virtual bool OnPrintPage(int page);
	virtual bool HasPage(int page);
	virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
        virtual void OnPreparePrinting();
	
protected:
	void CalculatePagination();
        bool DrawPage(wxDC *dc,int page);

 private:
	DECLARE_ABSTRACT_CLASS(FuncCallPrintout)
};

#endif // FUNCCALLEDITOR_H
