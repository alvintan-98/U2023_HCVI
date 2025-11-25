// Copied from /vobs/src/4gl_tools/flow/utlSupport.hxx and updated
#pragma once
#include <set>
#include <vector>
#include "CacheTable.hxx"
#include "gcm_enh.hxx"
#include "pm_cache.hxx"
#include "spreadsheet.hxx"

class objFinderDialog;

// represents basic selection sheet
class baseSelectionSheet : public SpreadsheetInterface
{
private:
    int m_lastClick;
    int m_clickRow;
    int m_clickCol;

protected:
    SheetAdapter       *m_sheet_adapter;
    std::vector<bool>   m_selections;
    Gcm                *_global_gcm;
    objFinderDialog    *_parent_dlog;

    // support the drawing of the icons
    bool getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);

    void clearSelections(); // sets the selections to false
    bool is_double_click(int row, int col, Time currentTime);

    virtual const char *fetchCellText(int ss_row, int ss_col) = 0;
    virtual void fetchCellStyle(int ss_row, int ss_col, SHStyleData *style) = 0;

    virtual CacheCell *makeGridCell(const char * heading, int index = -1, bool indent = false); // makes a plain styled cell
    virtual void makeCache() = 0; // exoected to cycle through the content list(s) and create all cells in the cache w/ makeGridCell

    virtual int getPixmapIndex(int row, int col); // expect to convert row/col into an index into m_icons

    virtual bool can_double_click() { return true; }

public:
    baseSelectionSheet(Gcm *gcm, objFinderDialog *parent, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar);
    ~baseSelectionSheet();

    virtual Boolean CanEntryCellChange(int, int) { return true; }

    virtual int GetNumOfDisplayRows() = 0;
    virtual int GetNumOfDisplayCols() = 0;

    virtual char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    virtual void FetchCellStyle(int ss_row, int ss_col, SHStyleData *style);

    /// rebuild the cache based upon  the parent dialog.
    virtual void Reset(const char * seed = nullptr, bool suppressRedraw = false);

    /// searches the sheet starting at row 1 and in the given column
    virtual int FindString(const char * string, int col = 0);

    virtual Pixmap GetPixmap(int row, int col); // expect to convert row/col into an index into m_icons

    // baseSelectionSheet controlled selections
    virtual void ToggleSelection(int row, int col, bool suppressRedraw = false);
    virtual void SetSelection(const char * seed, bool suppressRedraw = false);
    virtual void SetSelection(int row, bool selectIt, bool suppressRedraw = false);
    virtual bool IsSelected(int row, int col);

    // default doesn't expand
    virtual Boolean CanPasteClipboard() { return false; };

    virtual void SelectionChange();
    virtual void DrawCell(int row, int col);
    virtual Boolean MouseEvent(int row, int col, XEvent *event);
    virtual Boolean KeyEvent(int row, int col, const char *keyChars,XEvent *event);
};

class objSelectionSheet : public baseSelectionSheet
{
    int                      m_colWidth;
    ev_type                  m_type;
    Widget                   m_text;
    std::vector<std::string> m_object_names;
    std::set<std::string>    m_privates; // private objects

    void SetSelectionText(const char*);

protected:
    virtual const char *fetchCellText(int ss_row, int ss_col);
    virtual void fetchCellStyle(int ss_row, int ss_col, SHStyleData *style);
    virtual void makeCache();

public:
    objSelectionSheet(Gcm *gcm, objFinderDialog *parent, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar, ev_type type, Widget text);
    virtual ~objSelectionSheet();

    void ResizeEvent(bool suppressRedraw = false);

    int GetNumOfObjectRows();
    int GetNumOfDisplayRows();
    int GetNumOfDisplayCols() { return 1; }

    virtual void ToggleSelection(int row, int col, bool suppressRedraw = false);
    virtual void SetSelection(int row, bool selectIt, bool suppressRedraw = false);
    virtual void Reset(const char* seed = nullptr, bool suppressRedraw = false);

    void setObjects(const char* spec);
    void ClearSelections();
};

class objFinderDialog
{
    Widget                   m_selection_box;
    Widget                   m_main_form;
    bool                     m_is_inited;
    objSelectionSheet*       m_specSelectionSheet;
    objSelectionSheet*       m_maskSelectionSheet;
    Gcm*                     m_global_gcm;
    bool                     m_filterMask;

protected:
    Pixel     _bg_color, _fg_color, _sel_color;
    pm_cache* m_icons;

    // create the main sections of the objFinderDialog.
    // create_dlog is the over all dialog
    bool create_dlog();

    // make the icons and put them in the shared pm_cache
    void makeIcons(Gcm * g_gcm);

public:
    objFinderDialog(Gcm* gcm);
    ~objFinderDialog();
  
    // because creation and construction are done differnetly
    bool IsOk() { return m_is_inited; }
  
    void ShowFinder();
    void Hide();
    void CallUserCb();
    void SyncObjectList(bool clear = false, bool maskOnly = false);
  
    // get the pixmap at index which. return None if error
    Pixmap GetPixmap(int which);
    int    GetPixmapIndex(ev_type, bool privateObj = false);
  
    Widget GetSelectionBox() { return m_selection_box; }
    Widget GetMainForm()     { return m_main_form; }

    bool GetFilterMask() const      { return m_filterMask; }
    void SetFilterMask(bool filter) { m_filterMask = filter; }
  
    friend class objSelectionSheet;
    friend class baseSelectionSheet;
};

objFinderDialog* createObjectFinder(Gcm* gcm);
