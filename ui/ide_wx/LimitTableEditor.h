/////////////////////////////////////////////////////////////////////////////
// Name:        LimitTableEditor.h
// Purpose:     LimitTble object editing component
// Author:      Mahesh Seetharaman
// Licence:	  	LTX-Credence Propriorty Licence
/////////////////////////////////////////////////////////////////////////////
 
#pragma once
 
#include <wx/popupwin.h>
 
#ifndef _WX_WX_H_
	#include <wx/wx.h>
#endif
#include <wx/listctrl.h>

#ifndef EWDOCVIEWH 
	#include "EWDocView.h"
#endif

#ifndef EWOBJECTFINDER_H
	#include <ewObjectFinder.h>
	#include "include/primitives.h"
	#include "include/shmptr_template.hxx"
	#include "include/symtab.hxx"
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

#include <wx/richtext/richtextctrl.h>
#ifndef IDECONFIG_H
#include <IdeConfig.h>
#endif

#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#include "include/EV_Comm.hxx"
#endif

#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>


/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.

    UTL integration

    the name of the document is the name of the test object.
 */
#include "UTL_LimitTable.h"
#include "include/symtab.hxx"
#include "include/Bin.hxx"

#include "4gl/privacy_wrappers/Wrap_UTL_LimitTable.h"

class LimitTableDocument;
class LimitSheetTable;
class UnisonChoice;
class LimitTableWindow;
class LimitTableView;
class DefaultSheetTable;
class DefaultsPanel;
class DefaultsView;
class SingleLinePopup;
class HyperLinkTipsTimer;

// this must be replaced by queries to the GuardBand info in UTL_LimitTable 
static const wxString gbChoices [] = { _T("Applied"), _T("Not Applied"), _T("Off")}; // choices for guard band
static const wxString gsrchChoices [] = { _T("Name"), _T("Test Number")}; // choices for guard band
static const wxSheetCoords InvalidLTCoords (0,0);
struct GRP_ROW
{
	int grp;
	int row;
	GRP_ROW(int g, int r)
	{grp = g; row = r;}
	
};
enum enumSearchColumn
{
	enum_TestNumber,
	enum_LSName
};


#define MAX_LT_NUM_COLS 10

class LTCacheTable : public CacheTableWx
{
  virtual wxCacheItem * get_item(int item);
    
  virtual int SSToElement(int ss_row, int ss_col); // get the element number based on orientation
  virtual int SSToItem(int ss_row, int ss_col); // get the item number based on orientation

public:
  LTCacheTable() : CacheTableWx(WX_ROW_ORIENTATION){}
  virtual ~LTCacheTable(){}
  virtual void SetCell(CacheCellWx * cell, int ss_row, int ss_col);
};

/// This doesn't store groups. Rather, it stores landmarks of the groups 
/// contained in the in focus test object
class LTDisplayGroup 
{
  // the ss_row values will change depending upon m_visible_rows 
  // and the state of previous groups
  int m_ss_row_start; // know where the ss rows start
  int m_ss_row_end;   // convenience variable so we can determine if a ss_row is in this group
  int m_visible_rows; // number of rows visible in the ss (either 1 or m_num_rows

  // the cache_row values don't change and they should match the LimitTable object
  int m_cache_row_start; // where the first cache row is for this group
  int m_cache_row_end;   // where the last cache row is for this group - inclusive
  int m_cache_num_rows;     // number of rows for the group in the object

  int m_group_id;     // block heading rows have group id = -1 <-- No according to Mira
  bool m_state;       // true if the group is open, false if closed

  bool hasEntry(int col, int num_cols, int row);

public:
  LTDisplayGroup(int the_group_id, bool state, int cache_row_start, int cache_num_rows, int ss_row_start);
  virtual ~LTDisplayGroup(){}

  // this is the number of rows visible in the sheet
  int GetDisplayRowCount() {return m_visible_rows;}
  ///< Updates the sheet coordinates based on the number of rows and start_ss_row
  void SetDisplayRowCount(int num_rows, int start_ss_row)
  { m_visible_rows = num_rows; m_ss_row_start = start_ss_row; m_ss_row_end = m_ss_row_start + m_visible_rows; }

  // returns the cache row that this group starts on
  int GetCacheRow() {return m_cache_row_start;}

  int GetSSRow() {return m_ss_row_start;}
  void SetSSRow(int start_ss_row) 
  { m_ss_row_start = start_ss_row; m_ss_row_end = m_ss_row_start + m_visible_rows; }

  int GetDisplayColCount() {return MAX_LT_NUM_COLS;}

  int GroupId() const  {return m_group_id;}

  bool IsOpen() const {return m_state;}
  void SetState(bool state);

  ///< returns the number of cache rows that are handled by this group
  int GetNumCacheRows() { return m_cache_num_rows;}
  ///< returns the number of cache columns that are handled by this group
 // int GetNumCacheCols() {return MAX_LT_NUM_COLS;}

  bool Contains(int ss_row);
  bool CacheContains(int cache_row);

  bool readGroupRow(int start_ss_row, int& the_end_row, int& obj_row);

/**
 * LTDisplayGroup::SSCoordsToCacheCoords converts the given row and column to where the cache
 * table coordinates. 
 * 
 * @param ss_row    Sheet or Tree row
 * @param ss_col    Sheet or Tree column
 * @param cache_row reference to the cache_row. On return, this is set to the row coordinate of the cache cell.
 * @param cache_col reference to the cache_col. On return, this is set to the col coordinate of the cache cell.However, if the column is beyond what is handled by this diplay row, then it returns -1.
 * 
 * @return bool True if both cache_row and cache_col are > -1.
 */
  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);
  bool CacheCoordsToSSCoords(int group_row, int& ss_row);

  void DebugDump();
};

WX_DECLARE_OBJARRAY( LTDisplayGroup*, LTDisplayGroupArray ); 

/**
 * This represents the object's blocks as key landmarks. this
 * helps us in building the wrapping map and the spanning
 * blocks. It provides landmarks to the groups and the parameter
 * banks.
 * It contains all of the landmarks in a test object regardless
 * to the blocks. block headings are treated as groups.
 */
class LTLandmarks
{
  LTDisplayGroupArray m_group_array;
  int m_visible_rows;

public:
  LTLandmarks(){m_visible_rows=0;}
  virtual ~LTLandmarks(){Flush();}

  virtual void Flush();
  virtual void AddGroup(LTDisplayGroup *pg ) {m_group_array.Add(pg);}
  virtual bool readGroupRow(int start_ss_row, int& group, int& end_row, int& obj_row);

  virtual void SetNumVisible(int num_visible) {m_visible_rows = num_visible;}
  virtual int GetNumVisible() {return m_visible_rows;}

  /** sets the state of the target group and then update all
   *  groups that follow
   * 
   *  @return cache_row where this group starts (so we can
   *          get the new icon for the +/-)
   */
   virtual int SetState(int group, bool state); 

  /**
   * returns the number of groups in the group array.
   * 
   * @return 
   */
  virtual int GetNumGroups() { return m_group_array.GetCount();}
  /**
   * GetDisplayGroup gets the display group at the given index. It returns NULL if group is out of bounds.
   * 
   * @param group  index for the group to get.
   * 
   * @return Ptr to display group or NULL
   */
  virtual LTDisplayGroup* GetDisplayGroup(int group);

  /**
   * FindDisplayGroupIndex locates the group that STARTS at ss_row
   * 
   * @param ss_row
   * 
   * @return int index of the desired group or -1 if not found
   */
  virtual int FindDisplayGroupIndex(int ss_row);
  /**
   * SSCoordsToCacheCoords - given the sheet row and column,
   * return the corresponding cache row and column
   * 
   * @param ss_row
   * @param ss_col
   * @param cache_row
   * @param cache_col
   * 
   * @return bool true if found, false otherwise
   */
  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  /**
   * CacheCoordsToSSCoords - given the group and group row, return
   * the corresponding sheet row
   * 
   * @param group
   * @param group_row
   * @param ss_row
   * 
   * @return bool true if found, false otherwise
   */
  bool CacheCoordsToSSCoords(int group, int group_row, int& ss_row);

  virtual void DebugDump();
};

class Click_DblClick_Timer;
typedef std::map <wxString, wxSheetCoords> LTMapStringToCell;
typedef map<int,LTMapStringToCell *>  ColumnMapping;
//=====================================================================================================
// Spreadsheet - displays cached information as represented by the UTL_ToolCell by the UTL_LimitTable
// =====================================================================================================
class LimitTableSheet: public UnisonSheet
{

	DECLARE_CLASS(LimitTableSheet)
	DECLARE_EVENT_TABLE()

  bool isGroupRow(int ss_row);


	public:
		LimitTableSheet(wxWindow *parent, wxWindowID id,const wxPoint& pos = wxDefaultPosition,
			 const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
			 const wxString& name = wxT("LimitTableSheet"));
		virtual ~LimitTableSheet();
		LimitTableWindow * GetLimitTableWindow () { return parentWindow; }

		virtual void DoSheetDoubleClickEvent(wxSheetEvent& event);

    enum LT_STATE_CHANGE{
      LT_STATE_TOGGLE,
      LT_STATE_CLOSE,
      LT_STATE_OPEN
    };

    /** ChangeGroupState either toggles the state of the row
     *  denoted by ss_row if ss_row != -1 otherwise it
     *  either closes all or opens all of the groups
     * 
     * @param ss_row
     * @param state
     */
    void ChangeGroupState(int ss_row, LT_STATE_CHANGE state);
    /** UpdateState - refreshes the table's view of the
     *  open/closed state of the groups
     * 
     *  @param state 0=close, 1=open 0=closed
     *  @param grp that target group to start at.
     */
    void UpdateState(int state, int grp);

		//tag-unused void SetLimitTable			(LimitSheetTable *tbl, bool bFlag);  
		void OnCommand 				(wxCommandEvent& event);
		void OnFind(wxFindDialogEvent& event); // find event handlers

		void ShowContextMenu		(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords);
		void ShowLabelContextMenu	(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords);

		void OnCellRightDown		(wxSheetEvent& ev );
		void OnCellLeftUp			(wxSheetEvent& ev );
		void OnRowLabelRightDown	(wxSheetEvent& ev );
		virtual void OnCellLeftDClick(wxSheetEvent& ev );

		int  SelectAllRowsInGroup 	(int row_num);

		void OnRowLabelLeftDown		(wxSheetEvent& ev );

		void AddDefaultMenuItems	(LimitTableDocument* doc, wxMenu *menu, bool bSpecialFlag=true );

		void PasteRows				(int group, int idx);
		virtual void OnTimerExpired(wxPoint pt, wxString str){ EndShowingHyperlinkTips(pt, str);}
		virtual void BeginReloading() { SetMouseCursorMode (LTX_CURSOR_HOURGLASS,m_gridWin);}
		virtual void EndReloading() { SetMouseCursorMode (0,m_gridWin); }

    // to help keep the tool robust, we only deal with the rows that are visible
    int GetColRangeBestWidth(int col, int from_row, int to_row) const;
    bool AutoSizeColRange(int col, int from_row, int to_row);
    int GetDefaultColWidth(int col); // note this doesn't replace GetDefaultColWidth()


private:
		bool CutRows2				( PrivacyWrapper<UTL_LimitTable> tobj);
		bool CopyRows2				(bool pre_cut =false);
		void InsertCopiedCells		(int group, int idx);
		bool DeleteSelectedRows		(PrivacyWrapper<UTL_LimitTable> tobj);

		void SelectCurrentRow();
		void PasteRow();
		virtual wxSheetSelection GetEffectiveSelection(bool copy_cursor = true,bool bEntireRow = false);
		virtual bool DoCopyCurrentSelectionToInternalSelection(bool copy_cursor= true);
		virtual bool DoCopyCurrentSelectionToClipboard(bool copy_cursor= true,
                                       const wxChar& colSep = wxT('\t'));
		bool RowHasA (int row, int flags);
		
		virtual void ChangeGroupName(wxString &currName);
		virtual void ProcessGridCellMouseEvent( wxMouseEvent& event );
		virtual void ProcessRowLabelMouseEvent( wxMouseEvent& event );
		void RangeSelected(wxSheetRangeSelectEvent &evt);
		void RangeSelecting(wxSheetRangeSelectEvent &evt);
		void Examine()		;
		static void HyperLinkCB(LimitTableSheet *sh, wxSheetEvent &evt) { if(sh != NULL)
																			sh->Examine();}
		void ValueChanged(wxSheetEvent &evt);
		void EndShowingHyperlinkTips(wxPoint, wxString);
		wxString ShowIncrTypeSelector(PrivacyWrapper<UTL_LimitTable> tobj, wxString &str);
		
private:
	bool			 bSelectingRows;
	LimitTableWindow *parentWindow;
	wxSortedArrayString listOfTestNums;
	wxSortedArrayString listOfLimitStructNames;
	//SingleLinePopup *m_duplicates;
	SingleLinePopup *m_PopupMsg;
	Click_DblClick_Timer *m_tmr ;//= NULL;


};
class LimitTableWindow : public UnisonPanel
{
	DECLARE_EVENT_TABLE()

	public:
		//DECLARE_DYNAMIC_CLASS(LimitTableWindow)
		// by default, the panel takes a single view
		LimitTableWindow( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
               const wxString& name = wxT("LimitTableWindow"));
		virtual ~LimitTableWindow();

		void 	DoRefresh	() ;
		ewView* GetView		() 	{ return m_view;}
		LimitTableSheet  *GetSheet () { return(m_table);}
		void 	EnableReload (bool bEnable);
		void UpdateReloadProgress(int percent);


	private: //methods
		void SetupGBOptionsDisplay	(UTL_LimitTable::GuardBandOption gbOpt);
		void SetupCSVFileNameDisplay(wxString strCSVName);
		void IgnoreRightClick		(wxMouseEvent& event);
		void disableRightClick		(wxWindow * control);
		void OnGBOptionsChanged		(wxCommandEvent &event);
		void OnReloadButtonClicked	(wxCommandEvent &event);
		void OnHeaderButtonClicked	(wxCommandEvent &event);
		void OnExternalFileButtonClicked(wxCommandEvent &event);
		void OnExportButtonClicked  (wxCommandEvent &event);
		void OnDefaultsButtonClicked  (wxCommandEvent &event);
		void KeyPressed(wxKeyEvent &keyEvt);

	private :  // Static IDs
		static const signed int ID_FORMULA_BAR ;
		static const signed int ID_NAME_TEXT ;
		static const signed int ID_ASCII_LIMIT_FILES ;
		static const signed int ID_GUARD_BAND_TEXT ;
		static const signed int ID_GUARD_BAND_APPLY_BTN ;
		static const signed int ID_RELOAD_BTN ;
		static const signed int ID_HEADER_BTN ;
		static const signed int ID_FLAGS_BTN ;
		static const signed int ID_CHOICE;
		static const signed int ID_CSV_FILEBUTTON;
		static const signed int ID_DEFAULTS_BTN;
		static const signed int ID_POPUPMSG_TXT;

		static wxColour defaColor ;//= wxColor("WHITE") ; // saved bkColor

		public:
		static const signed int ID_DEFAULTSDIALOG;


	private: // internal variables
		ewView 			*m_view;
		LimitTableSheet *m_table;
		wxTextCtrl		*AsciiLimitsFileTxt;
		wxStaticText	*GuardBandTxt;
		//wxTextCtrl	*PopupMsgTxt;
		SingleLinePopup  *m_duplicates;
		wxButton		*FlagsBtn;
		wxStatusBar		*StatusBar1;
		wxStaticText	*nameText;
		FormulaBar		*m_command_text;
		wxButton		*ReloadBtn;
		wxButton		*HeaderBtn;
		UnisonChoice	*m_choice;
		wxPanel 		*panel;
		wxButton   		*FileDlgBtn;
		wxButton   		*exportBtn;
		wxButton		*DefaultsBtn;
        wxArrayString   m_BinPriorities;

};


//=====================================================================================================
// Adapter that provides access to the cached information in LimitSheetTable
//=====================================================================================================
class LimitTableSheetAdapter : public SheetAdapterWx
{
	private:
		wxSheetSelection* m_spannedCells;     // spanned blocks
		LTLandmarks * m_lt_landmarks; // update the wrapper every time you update cachetable!
	
	  signed int m_min_col_width;
	  signed int m_max_col_width;
      int m_max_columns; // added because we may have user defined number of columns
		
	protected:
	  
	public:
	  LimitTableSheetAdapter();
	  ~LimitTableSheetAdapter();

    virtual LTDisplayGroup* GetDisplayGroup(int group) {return m_lt_landmarks->GetDisplayGroup(group);}
    virtual LTLandmarks* GetDisplayWrapper() {return m_lt_landmarks;}
    virtual int ChangeState_no_sem(PrivacyWrapper<UTL_LimitTable> lobj,int grp, int state);

	  virtual int GetNumberRows();
	  virtual int GetNumberCols();
	virtual void SetNumberCols(int num) {m_max_columns = num;}

	  /// because of the wrapping, don't use these row/col to cache converters. Instead,
	  /// use the SSCoordsToCacheCoords Wrapping requires that we determine these together
	  virtual int SSRowToCache(int ss_row) { return -1;};
	  virtual int SSColToCache(int ss_col) { return -1;};
	
	  // converts both the spreadsheet row and column to the appropriate cache row and column
	  // return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
	  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);


	  LTLandmarks * ResetLandmarks();
    LTLandmarks * GetLandmarks() {return m_lt_landmarks;}

	  signed int GetMinColBoundary() {return m_min_col_width;}
	  signed int GetMaxColBoundary() {return m_max_col_width;}

	  void makeSpans();
	  void applySpanning();
	  virtual wxSheetSelection*  GetSpanSelection() const { return m_spannedCells;}
	  friend class LimitTableSheet;
};






//=====================================================================================================
// Caching mechanism for spread sheet information (similar to TestSheetTable
//===================================================================================================== 
// From UTL_ToolCellMatrix.h
// num CellAttributes { NO_ATTRIBUTES = 0x0000, 
//                         INPUT_VALUE   = 0x0001,      // can pertain to both the in/out
//                         OUTPUT_VALUE  = 0x0002,      //   value and label cells
//                         PARAM_GROUP_LABEL = 0x0004,
//                         ARRAY_OF_ELEMENT  = 0x0008,
//                         HAS_TOP_EDGE      = 0x0010,
//                         HAS_BOTTOM_EDGE   = 0x0020,
//                         HAS_LEFT_EDGE     = 0x0040,
//                         HAS_RIGHT_EDGE    = 0x0080,
//                         IS_PARAM_GROUP_CELL = 0x0100,
//                         IS_BUILT_IN_VALUE   = 0x0200,
//                         COLLAPSIBLE         = 0x0400,
//                         REDUNDANT_DATA      = 0x0800,
//                         NOT_EDITABLE        = 0x1000
//                       };
class LimitSheetTable :  public LTXSheetCacheTable
{
	public:// enum
		enum SpecialCellAttributes { 
			  // UTL_ToolCellMatrix attributes
			  NO_ATTRIBUTES = 0x00000000, 
			  INPUT_VALUE   = 0x00000001,      // can pertain to both the in/out
			  OUTPUT_VALUE  = 0x00000002,      //   value and label cells
			  PARAM_GROUP_LABEL = 0x00000004,

				// parameter attributes
			  CONTAINS_DESCRIPTION = 0x00000020,
				
			  // UTL_ToolCellMatrix NO_CELL cell type
			  NO_CELL = 0x0100, 
		      // Parameter Value Types
			  ARRAY_OF_GROUP = 0x00000200,    // this is part of an array of group
			 COLLAPSIBLE         = 0x0400,
			  REDUNDANT_DATA      = 0x0800,
			  NOT_EDITABLE        = 0x1000,
			  NO_UNITS            = 0x2000,

			  // implied cell purpose
			  GROUP_HEADING_ROW = 0x00010000, // purpose is a block heading
			  VALUE_STRING = 0x00020000,      // cell is a string type
			  PARAM_VALUE_ROW  = 0x00040000,   // purpose is a parameter value
			  FAKE_LAST_ROW = 0x00080000,     // this is the last row and is fake The context menu will want to 
											  //   know this to shut off capability
			 HYPERLINK = 0x00100000,
			 INCR_TEST_TYPE = 0x00200000,
		};

	public:
		LimitSheetTable 					(LimitTableDocument * doc, IdeConfigAccess * access = NULL );
		virtual ~LimitSheetTable			();
		
		virtual wxSheetCellAttr GetAttr	( const wxSheetCoords&, wxSheetAttr_Type );
		virtual void makeAll				();
    LTLandmarks * makeLandmarks(int& total_num_rows);
		
		virtual LimitTableSheetAdapter * GetLimitTableSheetAdapter	() {return (LimitTableSheetAdapter*)GetSheetAdapter();}
		
		virtual void SetLimitTableSheetAdapter(LimitTableSheetAdapter * adapter) {SetSheetAdapter(adapter);}
		
		virtual PrivacyWrapper<UTL_LimitTable> GetObject	(){ return m_limitTable;}
    void AddDefaultColumnWidth(int width);
    int GetDefaultColWidth(int col);
		
		virtual void SetObject			(PrivacyWrapper<UTL_LimitTable>);
		virtual void ApplyColumnWidths	();
		virtual void Rebuild				(bool redrawTable = true);
		virtual void UpdateSettings		(){}
		virtual void FlushCache			();
		
		/// Set the stored buffer string
		virtual wxString GetString		(const wxSheetCoords &coords ) ;
		virtual void SetString			(const wxSheetCoords& coords, const wxString& buffer);
		virtual void ResetString			();
		virtual void clearSpans			();
		
		CacheCellWx * getDefaultCell		(bool useInsensitiveDefault);
		int GetNumberRows					();
		int GetNumberCols					();
		void SetValue						( const wxSheetCoords&, const wxString& ); 
		wxString GetValue					( const wxSheetCoords& coords );
		bool IsEmptyCell					( const wxSheetCoords& ) { return FALSE; }
		bool HasA							(CacheCellWx * cell, SpecialCellAttributes attr);
		static unsigned int  UTLCellAttrToTest	(UTL_ToolCellInfo::CellAttributes cellAttr);
		void AddSearchableColumn (int colNum ) { searchableColumns[colNum] = new LTMapStringToCell();}

		wxSheetCoords GetCoordsForString (int colNum, wxString str) 
		{
			if (searchableColumns[colNum]) {
				return((*searchableColumns[colNum])[str]);
			}
			return wxNullSheetCoords;
		}
private:
	
		void ClearSearchableColumnsList()
		{
			ColumnMapping::iterator it;
			for(it = searchableColumns.begin();it != searchableColumns.end(); it++  )
			{
				((LTMapStringToCell *)(*it).second)->erase((*it).second->begin(), (*it).second->end());
			}
		}

public:
		CacheCellWx * makeCacheCell		(int group, int obj_row, int obj_col, int ssRowNum);
    void localFishExpr(wxSheetCellBuilder& builder, Expr * ee, const ExprType &etype, ev_ExprDisplayMode mode, ev_SiteNumber siteNumber);

		int ObjRowToSS (int grp, int obj_row);
	private:
		CacheCellWx * makeDefaultCell	(int which );
		void 		  freeDefaultCell	(int which);
	
	private: // internal variables 
	
		PrivacyWrapper<UTL_LimitTable>  		m_limitTable; // needed for makeCell and GetAttr
		LimitTableDocument 		*_limit_document; // needed to get back to the TestWindow
		CacheCellWx 			*m_default_cell;
		CacheCellWx 			*m_insensitive_default_cell;
		wxString 				 m_formula_string; // place to save the data so we don't unnecessarily need a semaphore
		ColumnMapping 		searchableColumns;
    wxArrayInt       _defaultWidths; // store our default column widths;

		friend class L_T_SheetEnterCommand;


};


//=====================================================================================================
// LimitTable specific document type
// =====================================================================================================
class DefaultSheetTable;
class LimitTableDocument: public ewDocument
{
	DECLARE_DYNAMIC_CLASS(LimitTableDocument)
	int m_start_cache_row;
  int m_end_cache_row;

  // added so we can grey out the context menus if necessary
  bool has_qa;
  bool has_skipping;
  bool has_sampling;

	public:
		LimitTableDocument			();
		virtual ~LimitTableDocument	();
	
		virtual bool OnSaveDocument	(const wxString& filename);
		virtual bool OnOpenDocument	(const wxString& filename);
		virtual bool IsModified		(void) const;
		virtual void Modify			(bool mod);
	 	
		virtual DefaultSheetTable *GetDefaultsTableData (){ return m_defaultsTable;} // defaults

		virtual PrivacyWrapper<UTL_LimitTable> GetObject			();
		virtual int SetObject						(PrivacyWrapper<UTL_LimitTable>);
		virtual bool OnNewDocument					(); 
		virtual void DebugDump 						();
		virtual void RegisterObjects				();
		virtual void UnregisterObjects				();
	
		virtual bool RefreshContext					(const wxString& filename);
		virtual LimitSheetTable *GetLimitSheetTable () { return m_table;}
		virtual DefaultSheetTable *GetDefaultsSheetTable () { return m_defaultsTable;}	// defaults
		virtual void AddDefaultsView(DefaultsView *view) {m_defaultsView = view; }	// defaults
		virtual void DeleteDefaultsView();	
		virtual DefaultsView *GetDefaultsView() { return m_defaultsView;}			// defaults
		virtual void SetDefaultsTable (DefaultSheetTable *tab) { m_defaultsTable = tab;}
		virtual void UpdateAllViews(ewView *sender = (ewView *) NULL, wxObject *hint = (wxObject *) NULL);
		virtual void UpdateRow (ewView *sender, wxObject *hint, int grp, int row);
		virtual void UpdateCell(ewView *sender = (ewView *) NULL, wxObject *hint = (wxObject *) NULL,int grp=0, int row=0, int col=0);

        bool HasSkippingCol() {return has_skipping;}
        void SetSkippingCol(bool skip) {has_skipping = skip;}
        bool HasSamplingCols() {return has_sampling;}
        void SetSamplingCols(bool sample) {has_sampling = sample;}
        bool HasQALimitSet() {return has_qa;}
        void SetQALimitSet(bool qa) {has_qa = qa;}

    /**
     * UpdateState updates the state of the target group. It does
     * NOT change the state.
     * 
     * @param state 0=close, 1=open
     * @param grp
     */
    virtual void UpdateState (int state, int grp);

    void OnTimer(wxTimerEvent& event);
	
		// default for handling a client message is to do nothing and return false
		bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
													int16 message3, int16 message4, int16 message5 );
		wxSheetCoords GetLimitByTestNumber (wxString str)
		{
			return GetLimitSheetTable()->GetCoordsForString(UTL_LimitStruct::TestNum, str);
		}
		wxSheetCoords GetLimitByName (wxString str)
		{
			return GetLimitSheetTable()->GetCoordsForString(UTL_LimitStruct::Name, str);
		}
		bool SelectCell (wxString str);

	private: // variables

		LimitSheetTable 				*m_table;		
        bool 							m_input_context; // input parameters have context
		bool 							m_output_context; // output parameters have 
		wxString 						m_strCSVName;
		UTL_LimitTable::GuardBandOption m_gbOpt;
		PrivacyWrapper<UTL_LimitTable> m_lim_table_obj;
		//defaults
		DefaultsView 					*m_defaultsView;
		DefaultSheetTable 				*m_defaultsTable;
	
};

//=====================================================================================================
/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
//=====================================================================================================
#define REBUILD_FREQUENCY 1.0

class LimitTableView : public ewView
{
  DECLARE_DYNAMIC_CLASS(LimitTableView)
  DECLARE_EVENT_TABLE()

  
protected:

	public:  
		LimitTableView();
		virtual ~LimitTableView();

		virtual BaseSymbol * GetBaseSymbol	() override;
		virtual void ChangeAuiTitle			(const wxString & ) override; ///< for aui gui changes
		virtual void ChangeAuiBitmap		(ewViewIcons ) override; ///< for aui gui changes

		void OnActivateView			(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView)) override;
		void OnChangeFilename		() override;
		
		wxPanel *GetEditor			() const { return m_panel; }
		void UpdateMenus			();
		void UpdateToolbars			();
		
		exIdHandles GetMenuHandles	() override;

		exIdHandles GetToolbarHandles() override;// get the view's set of toolbar handles that it can support at the moment
		
		bool 		OnCreate				(ewDocument *doc, signed int flags) override;
		void 		OnDraw					(wxDC *dc) override;
		void 		OnUpdate				(ewView *sender, wxObject *hint = (wxObject *) NULL) override;
		bool 		OnClose					(bool deleteWindow = true) override;
		void		OnFind					(wxFindDialogEvent& event); 
        void		OnCommand 				(wxCommandEvent & );
		wxPrintout *OnCreatePrintout() override;

        wxString GetSelection();//AA.
		
  private:
	  wxWindow     *m_parent;  ///< pointer to the parent wxWindow object
	  wxPanel      *m_panel;    ///< pointer to the composite parent
      time_t        m_last_rebuild; ///< last time the view was rebuilt. Used mainly during clientmessage floods

};


// =====================================================================================================
// WxChoice implementation
// to allow the guardband selection 
// we could move this to the generic section (idelib_wx) in the future
// =====================================================================================================
class UnisonChoice : public wxChoice
{
	public:
		UnisonChoice(wxWindow *parent,
				   wxWindowID id,
				   const wxPoint& pos = wxDefaultPosition,
				   const wxSize& size = wxDefaultSize,
				   int n = 0, const wxString choices[] = NULL,
				   signed int style = 0,
				   const wxValidator& validator = wxDefaultValidator,
								  const wxString& name = wxChoiceNameStr)
						: wxChoice(parent, id, pos, size, n, choices,
						 style, validator, name)
						 {
						 }
	
	
	
	
	protected:
		void OnFocusGot(wxFocusEvent& event)
		{
			event.Skip();
		}
	
		void OnFocusLost(wxFocusEvent& event)
		{
			event.Skip();
		}
		void OnChoiceEvent (wxCommandEvent &evt)
		{
			evt.Skip(true);
		}
	private:
	   DECLARE_EVENT_TABLE()
};
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class L_T_SheetEnterCommand : public ewCommand
{
 protected:
  LimitTableDocument *m_doc;           // document it resides in 
  bool m_multicellEnter;           // this command is for multiple cells if true
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  L_T_SheetEnterCommand( LimitTableDocument*ddoc, const wxSheetCoords& coords, const wxString& objname );
  L_T_SheetEnterCommand( LimitTableDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~L_T_SheetEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

// class FlagsDialog :public wxDialog
// {
// public:
// 	FlagsDialog (wxWindow *parent, wxWindowID id, const wxString &title,UTL_LimitTable::ControlFlagValues &flags);
// 	bool m_nonEntryErrorFlag;
// 	bool m_nonUniqueErrorFlag;
// 	bool m_dataLogModifyFlag;
// 	bool m_limitsModifyFlag;
// 	bool m_FailBinModifyFlag;
// 	UTL_LimitTable::ControlFlagValues cflags;
// private:
//
// 	wxCheckBox *m_ErrorOnAdditionCBox;
// 	wxCheckBox *m_TestNumberErrorCBox;
// 	wxCheckBox *m_DlogTextCBox;
// 	wxCheckBox *m_allowModifyUnitsCBox;
// 	wxCheckBox *m_LimitsCBox;
// 	wxCheckBox *m_BinCBox;
//
// 	void ModifyFlags (wxCommandEvent &evt);
//
//
// };
class HeaderDialog:public wxDialog
{
public:
	HeaderDialog (wxWindow *parent, wxWindowID id, const wxString &title,UTL_LimitTable::FileHeaderValues &fhv,
                  wxArrayString& binPriorities, wxArrayString& failBinsArray, wxArrayString& passBinsArray);
	UTL_LimitTable::FileHeaderValues fileHeaderVals;
private:
	
	void ModifyHeader(wxCommandEvent &evt);
    void FindQASubFlow(wxCommandEvent &evt);
    void FindQADefaultBin(wxCommandEvent &evt);
    void FindQASampleBin(wxCommandEvent &evt);

	wxTextCtrl *nameTxt;
	wxTextCtrl *fileTypeTxt;
	wxTextCtrl *revTxt;
	wxTextCtrl *dateTxt;
	wxTextCtrl *commentTxt;

    wxTextCtrl *qaSubFlowText;
    wxTextCtrl *qaDefaultBin;
    wxTextCtrl *qaSampleBin;
    wxTextCtrl *qaStartAfter;
    wxTextCtrl *qaInterval;
    wxTextCtrl *qaStopAfter;
    wxTextCtrl *qaRetestCount;

    wxCheckBox *checkInlineQA;
    wxCheckBox *checkQALimitsRequired;
    wxCheckBox *checkDowngrading;
    wxCheckBox *checkSkipping;
    wxCheckBox *checkSampling;
    wxCheckBox *checkKeepProdPassBin;
    wxCheckBox *checkQASampleAllSites;
    wxCheckBox *improvedScaling;

    wxChoice *comboBinPriority;

    wxArrayString m_failBins;
    wxArrayString m_passBins;
};

/////////////////////// Defaults Editor ////////////////////////////////////////////////////////////////////////
class DefaultSpreadSheet;
class DefaultSheetTable;
class  DefaultSpreadSheetAdapter : public SheetAdapterWx
{

};
class DefaultsView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DefaultsView)
  DECLARE_EVENT_TABLE()

  
protected:

	public:  
		DefaultsView();
		virtual ~DefaultsView();

		virtual BaseSymbol * GetBaseSymbol	();
		

		void OnActivateView			(bool WXUNUSED(activate), ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView));
		void OnChangeFilename		();
		
		wxPanel *GetEditor			()  { return (wxPanel *)(m_panel); }
		LimitTableDocument *GetDefaultDocument() { return m_limdoc;}
		
		
		bool 		OnCreate				(ewDocument *doc, signed int flags);
		void 		OnDraw					(wxDC *dc);
		void 		OnUpdate				(ewView *sender, wxObject *hint = (wxObject *) NULL);
		bool 		OnClose					(bool deleteWindow = true);
		virtual void SetDefaultsDocument (ewDocument *doc)
												{ 
													m_limdoc = dynamic_cast<LimitTableDocument *>(doc);
												 }

		virtual LimitTableDocument* GetDefaultsDocument () { return m_limdoc;}
		
		virtual void SetDocument(ewDocument *doc){ 
													m_limdoc = dynamic_cast<LimitTableDocument *>(doc);
													ewView::SetDocument(doc);
												 }
		virtual void Cleanup();
		virtual DefaultsPanel *GetPanel(){ return m_panel;}
		
// 		void		OnFind					(wxFindDialogEvent& event);
//         void		OnCommand 				(wxCommandEvent & );
// 		wxPrintout *OnCreatePrintout();
//
  private:
	  wxWindow     *m_parent;  ///< pointer to the parent wxWindow object
	  DefaultsPanel      *m_panel;    ///< pointer to the composite parent
	  LimitTableDocument *m_limdoc;

};

class DefaultsPanel : public UnisonPanel
{
	DECLARE_EVENT_TABLE()

	public:
		//DECLARE_DYNAMIC_CLASS(LimitTableWindow)
		// by default, the panel takes a single view
		DefaultsPanel( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
               const wxString& name = wxT("DefaultsPanel"));
		virtual ~DefaultsPanel() {
		}

		void 	DoRefresh	(int flushWhat) ;
		DefaultSpreadSheet  *GetSheet () { return(m_defaultsSpreadSheet);}
        virtual ewView *GetView() const { return(m_view);}
		DefaultsView *GetDefaultsView() { return m_Defaultsview;}
		
		void OnClose(wxCloseEvent& event);
	private: // internal variables
		DefaultsView 			*m_Defaultsview;
		DefaultSpreadSheet *m_defaultsSpreadSheet;
			static const signed int  ID_SPREADSHEET ;

		DefaultSheetTable  *defaTable; // back end;
		wxButton *okBtn, *cancelBtn;
		FormulaBar		*m_command_text;
};
class DefaultSpreadSheet : public UnisonSheet
{
public:
	DECLARE_CLASS(DefaultSpreadSheet)
	DECLARE_EVENT_TABLE()
public:
	DefaultSpreadSheet (wxWindow *parent, wxWindowID id,const wxPoint& pos = wxDefaultPosition,
		 const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
		 const wxString& name = wxT("LimitStruct Defaults"));
	virtual ~DefaultSpreadSheet(){}
	virtual void DoSheetDoubleClickEvent(wxSheetEvent& event);
	virtual void OnCellLeftDown( wxSheetEvent& ev );
	void ProcessGridCellMouseEvent( wxMouseEvent& event );
	DefaultsPanel * GetDefaultsPanel () { return parentWindow; }
	void SaveUnfinishedData ();
 
private:
	DefaultsPanel *parentWindow;

};
class DefaultSheetTable : public LTXSheetCacheTable
{
	DECLARE_CLASS(DefaultSpreadSheet)
private: 
	PrivacyWrapper<UTL_LimitTable> m_limitTable;
	void SetLimitTable (PrivacyWrapper<UTL_LimitTable> tab) { m_limitTable = tab; Rebuild(false);}

public:
  DefaultSheetTable(LimitTableDocument * doc);// , DefaultSpreadSheet *sheet = NULL);
  virtual ~DefaultSheetTable(){};
  void AttachSheet (DefaultSpreadSheet *sheet); // this is so weirdly convoluted - need a better way
  wxString GetValue( const wxSheetCoords &coord);
  void SetValue	( const wxSheetCoords&, const wxString& ); 

  // it is a 2 column spread sheet, 
  // first column is the name of the field
  // second column wil be the default value specified for this field
  // This should work independent of the changes to the underlying UTL_LimitTable Structure.
  virtual int GetNumberRows() { if (m_limitTable != NULL) { return m_limitTable->GetMaxNumCellCols(); } return 0;
  }
  virtual int GetNumberCols(){ return 2;}
  int GetDefaultRowLabelWidth()  const { return WXSHEET_DEFAULT_ROW_LABEL_WIDTH; }
  int GetDefaultColLabelHeight() const { return WXSHEET_DEFAULT_COL_LABEL_HEIGHT; }

  virtual DefaultSpreadSheetAdapter * GetDefaultsSheetAdapter	() {return (DefaultSpreadSheetAdapter*)GetSheetAdapter();}

  virtual void SetDefaultsSheetAdapter(DefaultSpreadSheetAdapter * adapter) {SetSheetAdapter(adapter);}

  virtual PrivacyWrapper<UTL_LimitTable> GetObject	(){ return m_limitTable;}

  virtual void SetObject			(PrivacyWrapper<UTL_LimitTable>);
  virtual void ApplyColumnWidths	(){};
  virtual void Rebuild				(bool redrawTable = true);
  virtual void UpdateSettings		(){}
  virtual void FlushCache			(){};
  virtual void makeAll				();
  virtual CacheCellWx * makeCacheCell( int obj_row, int obj_col );
  virtual bool HasA(CacheCellWx * cell, LimitSheetTable::SpecialCellAttributes attr);
  virtual wxString GetString(const wxSheetCoords &coords )  ;
  virtual void SetString(const wxSheetCoords &coords, const wxString& buffer)  ;


private:

		DefaultSpreadSheet *m_sheet;
		LimitTableDocument 		*_limit_document; // needed to get back to the TestWindow
		wxString 				 m_formula_string; // place to save the data so we don't unnecessarily need a semaphore

};
class DefaultsDialog:public wxDialog
{
public:
	DefaultsDialog(LimitTableDocument *doc, wxWindow *parent, wxWindowID id, const wxString &title, PrivacyWrapper<UTL_LimitTable> tab);
	DefaultsView *CreateView(LimitTableDocument *doc);
	void OnClose(wxCloseEvent& event);
	
private:
	DefaultsView *m_currView;
	wxButton *okBtn;
	DefaultsPanel *m_DefaPanel;
	static const signed int  ID_DONE;


DECLARE_EVENT_TABLE ();
};
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class TestDialog:public wxDialog
{
public:
	TestDialog (wxWindow *parent, wxWindowID id, const wxString &title);

};
class LimitStructsList: public wxListCtrl
{
	public:
		LimitStructsList(wxWindow* parent, wxWindowID id,const wxArrayString &strArr);
	wxString OnGetItemText(long item, long column) const;
private:
	wxArrayString strListOfLS;

};
wxString ShowFinder(wxWindow *parent, const UTL_LimitTable::LimitNames listofLimits);
wxString ShowFinder(wxWindow *parent, const UTL_LimitTable::TestNumbers tests);

class FinderDlg:public wxDialog
{
public:
	FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title,const wxArrayString listOfItems);
	FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title,const UTL_LimitTable::TestNumbers listofTests);
	FinderDlg(wxWindow *parent, wxWindowID id, const wxString &title,const UTL_LimitTable::LimitNames listofLimits);
	void TextChanged(wxCommandEvent &evt);
	void OKBtnPressed(wxCommandEvent &evt);
	void ItemSelected(wxCommandEvent &evt);

	wxString GetStringSelection() { return strUsersChoice;}
	enum TypeOfFinder{
		FindByTestNumber=1,
		FindByName
	};
private:
	//LimitStructsList *mResults_lbox;
	void Create(const wxArrayString &listOfItems);
private: 

	TypeOfFinder finderType ;
	wxListCtrl *mResults_lbox;
	wxTextCtrl *srchTxt;
	static const signed int SRCH_COMBOBOX_ID;
	static const signed int RESULTS_LBOX_ID;
	wxString strUsersChoice;
	int nSelectedIdx;


};
class LimitTablePrintout: public UnisonPrintout
{
protected:
    LimitTableWindow* m_panel;       // parent test object we are printing

    wxRect m_drawRect;        // rectangle in which to draw sheet page
    int m_LTHeight;
    int m_minPage;
    int m_maxPage;

    wxString m_header;         // header string
    wxString m_footer;         // footer string

public:
    LimitTablePrintout(LimitTableWindow* gridCtrl,const wxString& title, wxString header, wxString footer);

    void SetPanel(LimitTableWindow* panelCtrl);
    LimitTableWindow* GetPanel()const;

    virtual bool OnPrintPage(int page);
    virtual bool HasPage(int page);
    virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
    virtual void OnPreparePrinting();

protected:
    void CalculatePagination();
    bool DrawPage(wxDC *dc,int page);

private:
    DECLARE_ABSTRACT_CLASS(LimitTablePrintout)
};

typedef void (*HyperlinkCallback)(LimitTableSheet *, wxSheetEvent& );
class SingleLinePopup: public wxPopupTransientWindow
{
private:
  DECLARE_CLASS(SingleLinePopup)
  DECLARE_EVENT_TABLE()
 
  
  void OnMouse		( wxMouseEvent &event );
  void OnCheck		( wxCommandEvent &event);
  void OnSize		( wxSizeEvent &event );
  void OnSetFocus	( wxFocusEvent &event );
  void OnKillFocus	( wxFocusEvent &event );
  void OnKeyDown	( wxKeyEvent& event);
  
 public:
  SingleLinePopup( wxWindow *parent , wxPoint pos, wxColour Fore, wxColour Back);
  virtual ~SingleLinePopup();
  
  // wxPopupTransientWindow virtual methods are all overridden to log them
  virtual void Popup( wxPoint pos, wxWindow *focus = NULL);
  virtual void OnDismiss();
  virtual void OnTimerExpired(){ Show (false);}
  virtual bool ProcessLeftDown(wxMouseEvent& event);
  void CloseButtonClicked(wxCommandEvent &event);
  virtual bool Show( bool show = true );
  virtual void SetString (wxString strDupl){
									  		PopupMsgTxt->BeginTextColour(wxColour("BLUE"));
                                            strToShow = strDupl; 
											PopupMsgTxt->ChangeValue(strDupl);
											PopupMsgTxt->EndTextColour();
											} 
  virtual wxString GetString (){return strToShow ;}
  void UpdateWindow();
  void SetCallback(HyperlinkCallback cb) { callBackFn=cb;}

  virtual void SetCellLocation (wxSheetCoords &coords, wxPoint &pt){ 
																		bFromSpreadSheet = true;
																		cellCoords = coords, 
																		mousePt = pt;
																	}
  
  static const signed int ID_POPUPMSG_TXT;
  static const signed int ID_OBJNAME_TXT;
  static const signed int ID_HIDE_TXT;
  
private:
	wxString strToShow;
	bool 	bFromSpreadSheet;
	wxRichTextCtrl *PopupMsgTxt;
	wxTextCtrl *objNameTxt ;
	//wxRichTextCtrl *HideTxt;
	wxButton *CloseBtn;
	wxSheetCoords cellCoords;
	wxPoint mousePt;
	HyperLinkTipsTimer *m_tipsTimer;
	HyperlinkCallback callBackFn;
	
};
class HyperLinkTipsTimer : public wxTimer
{
	// override this in your wxTimer-derived class if you want to process timer
	// messages in it, use non default ctor or SetOwner() otherwise
public:
	virtual void SetOwner (SingleLinePopup *owner) { m_ownerWin = owner;}
	
	virtual void Notify() { 
		m_ownerWin->OnTimerExpired();
	}
	private:
		SingleLinePopup *m_ownerWin;
};

class Click_DblClick_Timer : public wxTimer
{
public:
	Click_DblClick_Timer (LimitTableSheet *owner ) { SetOwner(owner);}
	virtual void SetOwner (LimitTableSheet *owner) { m_ownerWin = owner;}
	
	virtual void Notify() { 
		m_ownerWin->OnTimerExpired(pt,strDups);
	}
	virtual void SetLocation (wxPoint p, wxString str) {
			pt = p; 
			strDups = str;
	}
	private:
		LimitTableSheet *m_ownerWin;
		wxPoint pt;
		wxString strDups;
};

