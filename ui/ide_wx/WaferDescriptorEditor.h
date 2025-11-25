/////////////////////////////////////////////////////////////////////////////
// Name:        WaferDescriptor.h
// Purpose:     Wafer descriptor object editing component
// Author:      Peter Reiter
// Licence:     LTX Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef WAFERDESCRIPTOREDITOR_H
#define WAFERDESCRIPTOREDITOR_H  

#ifndef _WX_WX_H_
    #include <wx/wx.h>
#endif


#ifndef EWDOCVIEWH 
    #include "EWDocView.h"
#endif
#ifndef LTX_CONTROLS_HXX
    #include <ltxControls.h>
#include "include/spreadsheet.hxx"
#endif
#ifndef SHEET_WORKS_HXX
#endif

#ifndef EWOBJECTFINDER_H
    #include <ewObjectFinder.h>
#include "include/UTL_ImmediateMode.h"
#endif
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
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
#endif

#ifndef IDEFOCUSCTRLS_H
    #include <IdeFocusCtrls.h>
#endif

#include <wx/sheet/sheet.h>
#include <wx/sheet/sheettbl.h>

#include <WaferDescriptor.hxx>
#include <wx/dynarray.h>

// we share the bank and parameter stream data structures
//#include <TestEditor.h>

class IdeFrame;
class WaferDescriptorSheetTable;
class WaferDescriptorDocument;
class WaferDescriptorWindow;
class WaferDescriptorView;




class WaferDescriptorSheet : public UnisonSheet
{
    DECLARE_CLASS(WaferDescriptorSheet)
    DECLARE_EVENT_TABLE()

    WaferDescriptorWindow * _wafer_descriptor_window;

protected:

    virtual void ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords);

public:

    WaferDescriptorSheet(wxWindow *parent, wxWindowID id,
                         const wxPoint& pos = wxDefaultPosition,
                         const wxSize& size = wxDefaultSize,
                         signed int style = wxWANTS_CHARS,
                         const wxString& name = wxT("WaferDescriptorSheet"));    ///< constructor
    virtual ~WaferDescriptorSheet();    ///< destructor

    // event handlers
    void OnFind(wxFindDialogEvent& event); //AA.
    void OnCellRightDown( wxSheetEvent& ev );
    void OnCommand ( wxCommandEvent& event);
    void DoSheetDoubleClickEvent(wxSheetEvent& event);
    WaferDescriptorWindow *GetWindow()
    {
        return _wafer_descriptor_window;
    }
};

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
class waferDescriptorEnterCommand : public ewCommand
{
protected:
    WaferDescriptorDocument *m_doc;           // document it resides in 
    bool m_multicellEnter;           // this command is for multiple cells if true
    wxSheetCoords m_coords;        // cell coordinates
    wxSheetBlock m_selection;      // selection description (rows/cols for multicell enter)
    wxString m_newname;            // name of entered object
    wxArrayString m_newname_array; // array of entered objects for multicell
    wxString m_oldname;            // save old object name
    wxArrayString m_oldname_array; // array of old object names for multicell
public:
    waferDescriptorEnterCommand( WaferDescriptorDocument *ddoc, const wxSheetCoords& coords, const wxString& objname );
    waferDescriptorEnterCommand( WaferDescriptorDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname );
    ~waferDescriptorEnterCommand(void);
    bool Do(void);
    bool Undo(void);
};

/** Unison test editor control that interfaces with the aui 
        editorfarm notebook. 
*/
class WaferDescriptorWindow : public UnisonPanel  
{
    DECLARE_EVENT_TABLE()
    private:
    WaferDescriptorSheet *m_sheet;  
    FormulaBar * m_command_text;
    wxImageList *m_imageList;   // test editor specific images like the result expr button icons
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
    /** WaferDescriptorWindow constructor
            @param vv  is the view this controls is linked to
            @param parentw  is the aui notebook tab in the editor farm
            @param pos  is the position (aui notbook will override this)
            @param size  is the size of the control (aui notbook will override this)
            @param style  is the window styles flag
    */
    WaferDescriptorWindow(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
    ~WaferDescriptorWindow();
    ewView *GetView() const
    {
        return(m_view);
    }
    void DoRefresh(int flushWhat);   // get the sheet to redraw

    FormulaBar * GetFormulaBar()
    {
        return(m_command_text);
    }
    WaferDescriptorSheet *GetSheet ()
    {
        return(m_sheet);
    }

/*    void OnGridContextMenu( wxSheetEvent& event); // void OnGridContextMenu(wxContextMenuEvent& event); */
    void OnUpdateUI( wxUpdateUIEvent& event);
    void OnFocusWindow( wxFocusEvent & event); // focus 
    void OnSize( wxSizeEvent & event); // focus 

    friend class WaferDescriptorView;
};


/** The ewView class can be used to model the viewing and editing component 
        of an application's file-based data. It is part of the document/view framework 
        and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
*/
class WaferDescriptorView : public ewView
{
    DECLARE_DYNAMIC_CLASS(WaferDescriptorView)
    DECLARE_EVENT_TABLE()

    private:
    wxWindow     *m_parent;  ///< pointer to the parent wxWindow object
    wxPanel      *m_panel;      ///< pointer to the composite parent

protected:

    // helper function to decode the update hint
    int checkWaferDescriptor(int hint);
    bool doWhat(int bits, int what);

public:  
    WaferDescriptorView();
    ~WaferDescriptorView();
    wxPanel *GetEditor() const
    {
        return(m_panel);
    }

    virtual BaseSymbol * GetBaseSymbol();

    exIdHandles GetMenuHandles();
    exIdHandles GetToolbarHandles();

    void UpdateMenus();
    void UpdateToolbars();

    void OnChangeFilename();

    bool OnCreate(ewDocument *doc, signed int flags);
    wxPrintout *OnCreatePrintout();
    void OnUpdate( ewView *sender, wxObject *hint = (wxObject *) NULL);
    bool OnClose(bool deleteWindow = true);
    void OnCommand (wxCommandEvent & );
    void OnFind(wxFindDialogEvent& event); // find event handlers //AA.
    virtual void OnDraw(wxDC*)
    {
    };
    virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
    virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes

    wxString GetSelection();//AA.
};

#define WAFERDESCRIPTOR_HEADING_WIDTH 2

class WaferDescriptorSheetAdapter : public SheetAdapterWx
{

};

enum WAFER_DESCRIPTOR_COLUMN
{
    WAFER_DESCRIPTOR_COLUMN_LABEL,
    WAFER_DESCRIPTOR_COLUMN_DATA,
    WAFER_DESCRIPTOR_COLUMN_MAX
};

enum WAFER_DESCRIPTOR_ROW
{
    WAFER_DESCRIPTOR_ROW_LABEL,
    WAFER_DESCRIPTOR_ROW_WAFER_SIZE,
    WAFER_DESCRIPTOR_ROW_DIE_X_SIZE,
    WAFER_DESCRIPTOR_ROW_DIE_Y_SIZE,
    WAFER_DESCRIPTOR_ROW_NUM_OF_DIE,
    WAFER_DESCRIPTOR_ROW_FLAT_ORIENTATION,
    WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_COORD,
    WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_COORD,
    WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_POS,
    WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_POS,
    WAFER_DESCRIPTOR_ROW_INCREASING_X_DIR,
    WAFER_DESCRIPTOR_ROW_INCREASING_Y_DIR,
    WAFER_DESCRIPTOR_ROW_MAX
};
/** WaferDescriptorSheetTable is a virtual 2d container that is the
        interface for object text and attributes at a r,c 
        location. It is equivelent (kinda) to the
        SpreadsheetInterface object.
*/ 
class WaferDescriptorSheetTable : public LTXSheetCacheTable
{
private:
    EVO_WaferDescriptor *m_wafer_descriptor_obj; // needed for makeCell and GetAttr
    CacheCellWx *m_default_cell;
    CacheCellWx *m_insensitive_default_cell;
    wxArrayInt _ColumnWidths;

    wxString m_formula_string; // place to save the data so we don't unnecessarily need a semaphore

protected:

    /**
     * doViewRebuild updates the CacheDisplayWrapper and spanning.
     * It applies any column width changes.
     */
    virtual void doViewRebuild();

public:

    WaferDescriptorSheetTable (LTXConfigAccess *access);
    virtual ~WaferDescriptorSheetTable();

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
    virtual CacheCellWx* makeCacheCell( int grid_row, int grid_col );
    virtual void makeAll( );

    virtual EVO_WaferDescriptor *GetObject();

    /// refocuses the data containers on the new test object. Note that the cache table
    /// and parameter stream will be flushed. The sheet adapter and parameter stream will be rebuilt.
    virtual void SetObject( EVO_WaferDescriptor *);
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
    wxArrayInt & GetColumnWidthsArray()
    {
        return(_ColumnWidths);
    }

    /// Set the stored buffer string
    virtual wxString GetString(const wxSheetCoords &coords ) ;
    virtual void SetString( const wxSheetCoords& coords, const wxString& buffer);
    virtual void ResetString();

    virtual WaferDescriptorSheetAdapter* GetWaferDescriptorSheetAdapter()
    {
        return(WaferDescriptorSheetAdapter*)GetSheetAdapter();
    }
    virtual void SetWaferDescriptorSheetAdapter(WaferDescriptorSheetAdapter * adapter)
    {
        SetSheetAdapter(adapter);
    }

    friend class WaferDescriptorSheetAdapter;
};


/** The ewDocument class can be used to model an application's object and 
        file-based data. It is part of the document/view framework, and cooperates 
        with the ewView, ewDocTemplate and ewDocManager classes.

        UTL integration

        the name of the document is the name of the test object.
 */
class WaferDescriptorDocument: public ewDocument
{
    DECLARE_DYNAMIC_CLASS(WaferDescriptorDocument)
    private:
    WaferDescriptorSheetTable *m_table;
    EVO_WaferDescriptor * m_wafer_descriptor_obj;
    wxString m_wafer_descriptor_obj_name; // used in recovery after overlay 

public:
    WaferDescriptorDocument();
    ~WaferDescriptorDocument();

    wxSTD ostream& SaveObject(wxSTD ostream& stream);
    wxSTD istream& LoadObject(wxSTD istream& stream);
    virtual bool OnOpenDocument(const wxString& filename);

    virtual void GlobalRefresh(); // this is a big hammer, reconstruct using the stored name

    virtual WaferDescriptorSheetTable *GetTableData();
    virtual EVO_WaferDescriptor *GetObject();
    virtual int SetObject( EVO_WaferDescriptor *);
    virtual bool OnNewDocument(); 
    virtual void DebugDump ();

    // default for handling a client message is to do nothing and return false
    bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
                          int16 message3, int16 message4, int16 message5 );
    virtual void RegisterObjects();
    virtual void UnregisterObjects();
};


class WaferDescriptorPrintout: public UnisonPrintout
{
protected:
    WaferDescriptorWindow* m_panel;       // parent test object we are printing

    wxRect m_drawRect;        // rectangle in which to draw sheet page
    int m_minPage;
    int m_maxPage;

    wxString m_header;         // header string
    wxString m_footer;         // footer string

public:
    WaferDescriptorPrintout(WaferDescriptorWindow* gridCtrl,const wxString& title, wxString header, wxString footer);

    void SetPanel(WaferDescriptorWindow* panelCtrl);
    WaferDescriptorWindow* GetPanel()const;

    virtual bool OnPrintPage(int page);
    virtual bool HasPage(int page);
    virtual void GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo);
    virtual void OnPreparePrinting();

protected:
    void CalculatePagination();
    bool DrawPage(wxDC *dc,int page);

private:
    DECLARE_ABSTRACT_CLASS(WaferDescriptorPrintout)
};


#endif // WAFERDESCRIPTOREDITOR_H
