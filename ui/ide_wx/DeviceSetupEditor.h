
#pragma once

#ifndef _WX_WX_H_
    #include <wx/wx.h>
#endif
#ifndef EWDOCVIEWH 
    #include <EWDocView.h>
#endif
#ifndef LTX_CONTROLS_HXX
	// took a while to find this, but other headers in LimitTable (etc)
	// shortcutted out of the LTX_CONTROLS_HXX group from IdeDebugService.h through 
	// chain or else you get redundant defines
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
#include <wx/popupwin.h>
 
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
#include <GeneratedFinders.h>
#include <wx/tipwin.h>


/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.

    UTL integration

    the name of the document is the name of the test object.
 */
#include "UNO_DeviceSetup.h"
#include "UNO_DeviceSetupGUICommon.h"

#include "4gl/privacy_wrappers/Wrap_UNO_DeviceSetup.h"

class DeviceSetupDocument;
class DeviceSetupView;
class DeviceSetupPanel;
class DeviceSetupSheet;
class DeviceSetupCacheTable;

//=====================================================================================================
// Spreadsheet - displays cached information as represented by the UTL_ToolCell by the UNO_DeviceSetup
// =====================================================================================================
class DeviceSetupSheet: public UnisonSheet
{

	DECLARE_CLASS(DeviceSetupSheet)
	DECLARE_EVENT_TABLE()

	protected:
		wxTipWindow * tipper;
		wxTimer m_tip_timer;
		wxString m_current_tip;
		wxRect m_current_rect;
		bool m_show_tool_tips;
		int m_tip_delay;
		bool enableToolTip;

		void killTipTimer();
    	void startTipTimer(const  wxString& tip, wxRect& cellRect);

	public:
		DeviceSetupSheet(wxWindow *parent, wxWindowID id,const wxPoint& pos = wxDefaultPosition,
			 const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
			 const wxString& name = wxT("DeviceSetupSheet"));
		virtual ~DeviceSetupSheet();
		DeviceSetupPanel * GetDeviceSetupPanel () { return parentWindow; }

		virtual void DoSheetDoubleClickEvent(wxSheetEvent& event);

		void OnCommand 				(wxCommandEvent& event);
		void OnFind(wxFindDialogEvent& event); // find event handlers

		void ShowContextMenu		(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords);
		void ShowLabelContextMenu	(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords);

		void OnCellRightDown		(wxSheetEvent& ev );
		void OnCellLeftUp			(wxSheetEvent& ev );
		void OnCellLeftDown			(wxSheetEvent& ev );
		void OnRowLabelRightDown	(wxSheetEvent& ev );

		void OnRowLabelLeftDown		(wxSheetEvent& ev );

		void AddDefaultMenuItems	(DeviceSetupDocument* doc, wxMenu *menu, bool bSpecialFlag=true, bool headerRow=false );
		
		// // to help keep the tool robust, we only deal with the rows that are visible
		int GetColRangeBestWidth(int col, int from_row, int to_row) const;
		bool AutoSizeColRange(int col, int from_row, int to_row);

		virtual bool GetShowToolTips() {return m_show_tool_tips;}
		virtual void SetShowToolTips(bool setit) { m_show_tool_tips = setit;}
		virtual void SetTipDelay(int delay) { m_tip_delay = delay;}
		void OnTipTimer( wxTimerEvent& event );
		/// called with in the ProcessGridCellMouseEvent (base class) if we're moving and it means to do something with 
		/// the timer. 
		/// if this is a leaving event, then sends false so the any running tip timer can be killed.
		/// if not a leaving event, then sends in the result of GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL
    	virtual void UpdateToolTipHandler(wxMouseEvent& event, bool );

        void OnUpKillTipWindow(wxKeyEvent& event);

        bool AreWePasting()
        {
            return isPasting;
        }

private:
        void PasteCells(bool ignoreEmptyCells = false) override;

		bool CutRows				(int row);
		bool CopyRows				(int row);
		bool InsertCopiedCells		(int row);
		bool DeleteRows				(int row, bool skipCursorLoc);

		void SelectCurrentRow();
		void PasteRow(int row);
		wxSheetSelection GetRowSelection(int row);
		
		virtual void ProcessRowLabelMouseEvent( wxMouseEvent& event );
		void RangeSelected(wxSheetRangeSelectEvent &evt);
		void RangeSelecting(wxSheetRangeSelectEvent &evt);
		void Examine()		;
		void ValueChanged(wxSheetEvent &evt);
		
private:
    bool            isPasting; // use this boolean for tag management for parent's PastCells default behavior
	bool			bSelectingRows;
	DeviceSetupPanel *parentWindow;


};
class DeviceSetupPanel : public UnisonPanel
{
	DECLARE_EVENT_TABLE()

	public:
		//DECLARE_DYNAMIC_CLASS(DeviceSetupPanel)
		// by default, the panel takes a single view
		DeviceSetupPanel( ewView *vv, wxWindow *parent, wxWindowID id,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTAB_TRAVERSAL | wxNO_BORDER,
               const wxString& name = wxT("DeviceSetupPanel"));
		virtual ~DeviceSetupPanel();

		void 	DoRefresh	() ;
		ewView* GetView		() 	{ return m_view;}
		DeviceSetupSheet  *GetSheet () { return(dsSheet);}


	private: //methods
		void IgnoreRightClick		(wxMouseEvent& event);
		void disableRightClick		(wxWindow * control);
		void KeyPressed(wxKeyEvent &keyEvt);

	private :  // Static IDs
		static const signed int ID_FORMULA_BAR ;

		static wxColour defaColor ;//= wxColor("WHITE") ; // saved bkColor

	private: // internal variables
		ewView 			*m_view;
		DeviceSetupSheet   *dsSheet;
		wxStatusBar		*StatusBar1;
		FormulaBar		*m_command_text;
		wxPanel 		*panel;
};

class DeviceSetupDocument: public ewDocument
{
	DECLARE_DYNAMIC_CLASS(DeviceSetupDocument)

	public:
		DeviceSetupDocument			();
		virtual ~DeviceSetupDocument	();
	
		virtual bool OnSaveDocument	(const wxString& filename);
		virtual bool OnOpenDocument	(const wxString& filename);
		virtual bool IsModified		(void) const;
		virtual void Modify			(bool mod);
	 	
		virtual PrivacyWrapper<UNO_DeviceSetup> GetObject();
		virtual int SetObject						(PrivacyWrapper<UNO_DeviceSetup>);
		void RenameObject							(BaseSymbol *bs);
		virtual bool OnNewDocument					(); 
		virtual void DebugDump 						();
		virtual void RegisterObjects				();
		virtual void UnregisterObjects				();
	
		virtual bool RefreshContext					(const wxString& filename);
		virtual DeviceSetupCacheTable *GetDeviceSetupCacheTable () { return m_table;}
		virtual void UpdateAllViews(ewView *sender = (ewView *) NULL, wxObject *hint = (wxObject *) NULL);
		virtual void UpdateRow (ewView *sender, wxObject *hint, int row);
		virtual void UpdateCell(ewView *sender = (ewView *) NULL, wxObject *hint = (wxObject *) NULL, int row=0, int col=0);

    	void OnTimer(wxTimerEvent& event);
	
		// default for handling a client message is to do nothing and return false
		bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
													int16 message3, int16 message4, int16 message5 );

	private: // variables

		DeviceSetupCacheTable 				*m_table;		
		PrivacyWrapper<UNO_DeviceSetup> 	deviceSetupObj;
};

//=====================================================================================================
/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
//=====================================================================================================
#define REBUILD_FREQUENCY 1.0

class DeviceSetupView : public ewView
{
  DECLARE_DYNAMIC_CLASS(DeviceSetupView)
  DECLARE_EVENT_TABLE()

  
protected:

	public:  
		DeviceSetupView();
		virtual ~DeviceSetupView();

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

// TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
// as an example for TestEditor use for the Breakpoint gutter
// struct BreakpointEnable
// {
// 	int blockNum;
// 	bool enabled;
// 	BreakpointEnable(int block, bool en): blockNum(block), enabled(en) {}
// 	private:
// 		BreakpointEnable();
// };

enum class DeviceSetupCTColumns
{
	TAG = 0,
	TASK,
	PINS,
	VALUE,
	COMMENT
};

class DeviceSetupCacheTable :  public LTXSheetCacheTable
{
	public:
		DeviceSetupCacheTable 					(DeviceSetupDocument * doc, IdeConfigAccess * access = NULL );
		virtual ~DeviceSetupCacheTable			();
		
		virtual wxSheetCellAttr GetAttr	( const wxSheetCoords&, wxSheetAttr_Type );
		virtual void makeAll				();
		
		virtual PrivacyWrapper<UNO_DeviceSetup> GetObject	(){ return dsObj;}
		void AddDefaultColumnWidth(int width);
		int GetDefaultColWidth(int col);
		
		virtual void SetObject			(PrivacyWrapper<UNO_DeviceSetup>);
		virtual void ApplyColumnWidths	();
		virtual void Rebuild				(bool redrawTable = true);
		virtual void UpdateSettings		(){}
		virtual void FlushCache			();
		
		/// Set the stored buffer string
		virtual wxString GetString		(const wxSheetCoords &coords ) ;
		virtual void SetString			(const wxSheetCoords& coords, const wxString& buffer);
		virtual void ResetString			();
		
		CacheCellWx * getDefaultCell		();
		int GetNumberRows					();
		int GetNumberCols					() {return DeviceSetupGUICommon::DeviceSetupColLabels().size(); } 
		void SetValue						( const wxSheetCoords&, const wxString& ); 
		wxString GetValue					( const wxSheetCoords& coords );
		bool IsEmptyCell					( const wxSheetCoords& ) { return FALSE; }
		// TODO remove comment code once DeviceSetup is incorporated into TestEditor. This is only kept around
		// as an example for TestEditor use for the Breakpoint gutter
		// void BuildBreakpointMap();
		void ExchangeExpansionTag(const string & oldTag, const BaseSymbol* tagObj, const string & newTag);
		void BuildDeviceSetupVisualInfo(const PrivacyWrapper<UNO_DeviceSetup> & dsObj, const string & parentTag, bool isExpanded, int embeddedLayers);
		Expr* GetObjExprCell(int row, int col);
		void SeedExpansionMap(const PrivacyWrapper<UNO_DeviceSetup> & dsObj, const string & parentTag);

		CacheCellWx * makeHeaderCell    (int col);
		CacheCellWx * makeAddCell       (int col); // for last row
		CacheCellWx * makeCacheCell		(int row, int col);
		bool skipCacheOnSetValue;
		vector<DeviceSetupGUICommon::DeviceSetupLocal::VisualInfo> deviceSetupVisualInfo; // index is visual row #, only includes VISUALIZED data
		map<string, DeviceSetupGUICommon::DeviceSetupLocal::ExpandInfo> tagExpansionMap; // track all objects (not just those expanded and visual)
	private:
		CacheCellWx * makeDefaultCell	();
		void 		  freeDefaultCell	();
	
	private: // internal variables 
 		DeviceSetupGUICommon::DeviceSetupColumnLabel GetColLabel(int col)
        {
            if (col < 0 || col >= DeviceSetupGUICommon::DeviceSetupColLabels().size())
                return {"", "", ""};
            return DeviceSetupGUICommon::DeviceSetupColLabels().at(col);
        }
        PrivacyWrapper<UNO_DeviceSetup> dsObj;        // needed for makeCell and GetAttr
        DeviceSetupDocument*            _ds_document; // needed to get back to the TestWindow
        CacheCellWx*                    m_default_cell;
        wxString                        m_formula_string; // place to save the data so we don't unnecessarily need a semaphore
        wxArrayInt                      _defaultWidths;   // store our default column widths;

        friend class D_S_SheetEnterCommand;
        friend class DSCacheTable;
};


class DSCacheTable : public CacheTableWx
{
  virtual wxCacheItem * get_item(int item);
    
  virtual int SSToElement(int ss_row, int ss_col); // get the element number based on orientation
  virtual int SSToItem(int ss_row, int ss_col); // get the item number based on orientation

public:
  DSCacheTable() : CacheTableWx(WX_ROW_ORIENTATION){}
  virtual ~DSCacheTable(){}
  virtual void SetCell(CacheCellWx * cell, int ss_row, int ss_col);
};

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class D_S_SheetEnterCommand : public ewCommand
{
 protected:
  DeviceSetupDocument *m_doc;           // document it resides in 
  bool skipCacheCell;
  bool isPasting;
  wxSheetCoords m_coords;        // cell coordinates
  wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
  wxString m_newname;            // name of entered object
  wxArrayString m_newname_array; // array of entered objects for multicell
  wxString m_oldname;            // save old object name
  wxArrayString m_oldname_array; // array of old object names for multicell
 public:
  D_S_SheetEnterCommand( DeviceSetupDocument*ddoc, const wxSheetCoords& coords, const wxString& objname, bool skipCacheCell, bool isPasting );
  D_S_SheetEnterCommand( DeviceSetupDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
  ~D_S_SheetEnterCommand(void);
  bool Do(void);
  bool Undo(void);
};

class DeviceSetupPrintout: public UnisonPrintout
{
protected:
    DeviceSetupPanel* m_panel;       // parent test object we are printing

    wxRect m_drawRect;        // rectangle in which to draw sheet page
    int m_LTHeight;
    int m_minPage;
    int m_maxPage;

    wxString m_header;         // header string
    wxString m_footer;         // footer string

public:
    DeviceSetupPrintout(DeviceSetupPanel* gridCtrl,const wxString& title, wxString header, wxString footer);

    void SetPanel(DeviceSetupPanel* panelCtrl);
    DeviceSetupPanel* GetPanel()const;

    virtual bool OnPrintPage(int page);
    virtual bool HasPage(int page);
    virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
    virtual void OnPreparePrinting();

protected:
    void CalculatePagination();
    bool DrawPage(wxDC *dc,int page);

private:
    DECLARE_ABSTRACT_CLASS(DeviceSetupPrintout)
};

class DeviceSetupFinderContext : public FinderContext
{
  int objRow;
  UNO_DeviceSetupRowField fld;
  EVO_Test* testObj;

public:
  DeviceSetupFinderContext(PrivacyWrapper<UNO_DeviceSetup> & dsobj, int objRow, UNO_DeviceSetupRowField fld, EVO_Test * tobj);
  virtual ~DeviceSetupFinderContext() {}

  EVO_Test* GetTestObject();

  Expr * GetCellExpr();

  wxString GetCaption();
  ExprFinderListEntryArray* GetListEntries(int which, Expr *expr);

  bool ShowsRequiresTestObject();

};
