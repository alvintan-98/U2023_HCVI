/////////////////////////////////////////////////////////////////////////////
// Name:        Bin.h
// Purpose:     Wafer descriptor object editing component
// Author:      Peter Reiter
// Licence:     LTX Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef BINEDITOR_H
#define BINEDITOR_H  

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
//#include "wx/imaglist.h"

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

#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>

#include <Bin.hxx>
#include <wx/dynarray.h>

#ifndef IDE_UTILITY_H
#include <utility.h>
#endif

#include <map>


class IdeFrame;
class BinSheetTable;
class BinDocument;
class BinWindow;
class BinView;


class BinSheet : public UnisonSheet
{
    DECLARE_CLASS(BinSheet)
    DECLARE_EVENT_TABLE()

    BinWindow * _bin_window;
    static const int num_bin_color;
    wxBitmap color_bitmap[10];
    static const int bin_color_map[];

protected:

    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

public:
    BinSheet(wxWindow *parent, wxWindowID id,
             const wxPoint& pos = wxDefaultPosition,
             const wxSize& size = wxDefaultSize,
             signed int style = wxWANTS_CHARS,
             const wxString& name = wxT("BinSheet"));    ///< constructor
    virtual ~BinSheet();    ///< destructor

    /// convenience function to get this sheet's BinWindow.
    virtual BinWindow * GetBinWindow();

    // event handlers
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
    static int GetBinColor (int bin)
    {
        return(bin >= 0 && bin < num_bin_color) ? bin_color_map[bin] : -1;
    }
    static int GetNumBinColor ()
    {
        return num_bin_color;
    }
};

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class binEnterCommand : public ewCommand
{
protected:
    BinDocument *m_doc;           // document it resides in 
    bool m_multicellEnter;           // this command is for multiple cells if true
    wxSheetCoords m_coords;        // cell coordinates
    wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
    wxString m_newname;            // name of entered object
    wxArrayString m_newname_array; // array of entered objects for multicell
    wxString m_oldname;            // save old object name
    wxArrayString m_oldname_array; // array of old object names for multicell
public:
    binEnterCommand( BinDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
    binEnterCommand( BinDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
    ~binEnterCommand(void);
    bool Do(void);
    bool Undo(void);
};

/** Unison test editor control that interfaces with the aui 
        editorfarm notebook. 
*/
class BinWindow : public UnisonPanel  
{
    DECLARE_EVENT_TABLE()
    private:
    BinSheet *m_sheet;  
    FormulaBar * m_command_text;
    wxToolBar *m_toolbar;
    wxTextCtrl *m_binmap_text;
    wxTextCtrl *m_active_binmap_text;
    wxSize m_oldSize;

public:

    // decode the update hint based upon the current state
    enum
    {
        FC_DO_NOTHING = 0,
        FC_REFRESH_SHEET_INFO = 0x0001,
        FC_REBUILD_SHEET_INFO = 0x0002,
        FC_REBUILD_ALL = FC_REFRESH_SHEET_INFO | FC_REBUILD_SHEET_INFO,
    };
    /** BinWindow constructor
            @param vv  is the view this controls is linked to
            @param parentw  is the aui notebook tab in the editor farm
            @param pos  is the position (aui notbook will override this)
            @param size  is the size of the control (aui notbook will override this)
            @param style  is the window styles flag
    */
    BinWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
    ~BinWindow();
    ewView *GetView() const
    {
        return(m_view);
    }
    void DoRefresh();   // get the sheet to redraw

    FormulaBar * GetFormulaBar()
    {
        return(m_command_text);
    }
    BinSheet *GetSheet ()
    {
        return(m_sheet);
    }

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
    void OnCommand ( wxCommandEvent& event);
    void OnUpdateUI( wxUpdateUIEvent& event);
    void OnFocusWindow( wxFocusEvent & event); // focus 
    void OnSize( wxSizeEvent & event); // focus 
    void RefreshBinMap();

    friend class BinView;
};


/** The ewView class can be used to model the viewing and editing component 
        of an application's file-based data. It is part of the document/view framework 
        and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class BinView : public ewView
{
    DECLARE_DYNAMIC_CLASS(BinView)
    DECLARE_EVENT_TABLE()

    private:
    wxWindow     *m_parent;  ///< pointer to the parent wxWindow object
    wxPanel      *m_panel;      ///< pointer to the composite parent

public:  
    BinView();
    ~BinView();
    wxPanel *GetEditor() const
    {
        return(m_panel);
    }

    exIdHandles GetMenuHandles();
    exIdHandles GetToolbarHandles();

    void UpdateMenus();
    void UpdateToolbars();

    void OnChangeFilename();

    bool OnCreate(ewDocument *doc, signed int flags);
    wxPrintout *OnCreatePrintout();
    void OnDraw(wxDC *dc);
    void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
    bool OnClose(bool deleteWindow = true);
    void OnCommand (wxCommandEvent & );

    void OnFind(wxFindDialogEvent& event); // find event handlers

    virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
    virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes

    wxString GetSelection();

};

#define BIN_HEADING_WIDTH 2

class BinSheetAdapter : public SheetAdapterWx
{

};

enum BIN_COLUMN
{
    BIN_COLUMN_SOFTBIN,
    BIN_COLUMN_NAME,
    BIN_COLUMN_COUNT,
    BIN_COLUMN_MAX_COUNT,
    BIN_COLUMN_HWBIN,
    BIN_COLUMN_PASSFAIL,
    BIN_COLUMN_OVERFLOW_ACTION,
    BIN_COLUMN_COMMENT,
    BIN_COLUMN_MAX,
    BIN_COLUMN_COLOR // not really a column on the sheet, but still a value we can set
};

enum BIN_ROW
{
    BIN_ROW_HEADING = 0,
    BIN_ROW_MAX
};
/** BinSheetTable is a virtual 2d container that is the
        interface for object text and attributes at a r,c 
        location. It is equivelent (kinda) to the
        SpreadsheetInterface object.
*/ 
class BinSheetTable : public LTXSheetCacheTable
{
private:
    BinDocument *m_document;
    wxArrayInt _ColumnWidths;
    wxString m_formula_string; // place to save the data so we don't unnecessarily need a semaphore

protected:

    /**
     * doViewRebuild updates the CacheDisplayWrapper and spanning.
     * It applies any column width changes.
     */
    virtual void doViewRebuild();

public:

    BinSheetTable (BinDocument *parent, LTXConfigAccess *access);
    virtual ~BinSheetTable();

    int GetNumberRows();
    int GetNumberCols();
    void SetValue( const wxSheetCoords&, const wxString& ); 
    void SetValue( const wxSheetBlock&, const wxArrayString & );

    wxString GetValue( const wxSheetCoords& coords );
    wxSheetCoords* GetCacheCellCoords(const wxSheetCoords &coords );

    bool IsEmptyCell( const wxSheetCoords& )
    {
        return(FALSE);
    }
    virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col, bool readOnlyRow = false);
    virtual void makeAll( );

    virtual void FlushCache();
    virtual void RefreshBinObj (EVO_Bin *bin_obj);
    virtual void RefreshColumn (int col);
    virtual void Rebuild(bool redrawTable = true);

    /// update the sheet's understanding of it's settings
    virtual void UpdateSettings();
    /**
     * In response to the user changing the column width either by dragging it or
     * double clicking on the column sizer, recalculates the
     * wrapper, and rebuilds the spanned blocks.
     */
    virtual void UserChangedColumnWidth();

    virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );

    virtual void ApplyColumnWidths();
    wxArrayInt & GetColumnWidthsArray()
    {
        return(_ColumnWidths);
    }

    /// Set the stored buffer string
    virtual wxString GetString(const wxSheetCoords &coords ) ;
    virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
    virtual void ResetString();

    virtual BinSheetAdapter* GetBinSheetAdapter()
    {
        return(BinSheetAdapter*)GetSheetAdapter();
    }
    virtual void SetBinSheetAdapter(BinSheetAdapter * adapter)
    {
        SetSheetAdapter(adapter);
    }

    /// convenience function to get this sheet's BinWindow.
    virtual BinWindow * GetBinWindow();

    friend class BinSheetAdapter;
};


/** The ewDocument class can be used to model an application's object and 
        file-based data. It is part of the document/view framework, and cooperates 
        with the ewView, ewDocTemplate and ewDocManager classes.

        UTL integration

        the name of the document is the name of the test object.
 */
class BinDocument: public ewDocument
{
    DECLARE_DYNAMIC_CLASS(BinDocument)
    private:
    BinSheetTable *m_table;
    std::vector <wxString> m_bin_obj_name;
    std::map <wxString, EVO_Bin *> m_bin_obj;
    int m_selected_bin;
    wxString m_view_bin_map;
    EVO_BinMap *m_view_bin_map_obj;

    bool m_is_active; // flag to track if the current bin map is the active bin map

public:
    BinDocument();
    ~BinDocument();

    bool SelectBin (wxString binName, bool createIfNotFound); // return true if successful
    bool SelectBinMap (wxString binMapName);                  // return true if successful
    wxSTD ostream& SaveObject(wxSTD ostream& stream);
    wxSTD istream& LoadObject(wxSTD istream& stream);
    virtual bool OnSaveDocument(const wxString& filename);
    virtual bool OnOpenDocument(const wxString& filename);
    virtual bool IsModified(void) const;
    virtual void Modify(bool mod);
    virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name


    void QuitObject();
    bool ValidBaseSymbol(bool checkEmpty = false);

    bool IsBinMapActive() {return m_is_active;}
    void SetBinMapActive(bool is_active) {m_is_active = is_active;}

    wxString GetBinObjectName (int which) const;
    EVO_Bin *GetBinObject (wxString name);
    int GetBinObjectCount() const;
    EVO_BinMap *GetViewBinMap();
    void SetViewBinMap(EVO_BinMap *binMap);
    const wxString &GetViewBinMapName() const;
    void SetViewBinMapByName(wxString binMapName);
    virtual BinSheetTable *GetTableData();
    void UpdateBinList( bool update_views = false );
    virtual bool OnNewDocument(); 
    virtual void DebugDump ();

    // default for handling a client message is to do nothing and return false
    bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
                          int16 message3, int16 message4, int16 message5 );
    virtual void RegisterObjects();
    virtual void UnregisterObjects();

    friend class BinSheetTable;
    friend class binEnterCommand;
};

class BinPrintout: public UnisonPrintout
{
protected:
    BinWindow* m_panel;       // parent test object we are printing

    wxRect m_drawRect;        // rectangle in which to draw sheet page
    int m_binmapHeight;
    int m_minPage;
    int m_maxPage;

    wxString m_header;         // header string
    wxString m_footer;         // footer string

public:
    BinPrintout(BinWindow* gridCtrl,const wxString& title, wxString header, wxString footer);

    void SetPanel(BinWindow* panelCtrl);
    BinWindow* GetPanel()const;

    virtual bool OnPrintPage(int page);
    virtual bool HasPage(int page);
    virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
    virtual void OnPreparePrinting();

protected:
    void CalculatePagination();
    bool DrawPage(wxDC *dc,int page);

private:
    DECLARE_ABSTRACT_CLASS(BinPrintout)
};


#endif // BINEDITOR_H
