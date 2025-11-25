// Copied from /vobs/src/4gl_tools/flow/utlSupport.hxx and updated
#pragma once
#include <set>
#include <vector>
#include "CacheTable.hxx"
#include "gcm_enh.hxx"
#include "pm_cache.hxx"
#include "spreadsheet.hxx"

class utlObjectFinderDialog;

// represents basic selection sheet
class utlSelectionSheet : public SpreadsheetInterface
{
private:
    int m_lastClick;
    int m_clickRow;
    int m_clickCol;

protected:
    SheetAdapter            *m_sheet_adapter;
    std::vector<bool>        m_selections;
    bool                     m_multi_selection;
    Gcm                     *_global_gcm;
    utlObjectFinderDialog   *_parent_dlog;

    // support the drawing of the icons
    bool getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);

    // support our selections... this is NOT the spreadsheet selection mechanism. In fact we don't use that in the listmode.
    void clearSelections(); // sets the selections to false
    bool is_double_click(int row, int col, Time currentTime);

    virtual const char *fetchCellText(int ss_row, int ss_col) = 0;
    virtual void fetchCellStyle(int ss_row, int ss_col, SHStyleData *style) = 0;

    virtual CacheCell *makeGridCell(const char * heading, int index = -1, bool indent = false); // makes a plain styled cell
    virtual void makeCache() = 0; // exoected to cycle through the content list(s) and create all cells in the cache w/ makeGridCell

    virtual int getPixmapIndex(int row, int col); // expect to convert row/col into an index into m_icons

    virtual bool can_double_click() { return true; }

public:
    utlSelectionSheet(Gcm *gcm, utlObjectFinderDialog *parent, bool multiselection, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar);
    ~utlSelectionSheet();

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

    // utlSelectionSheet controlled selections
    virtual void ToggleSelection(int row, int col, bool suppressRedraw = false);
    virtual void SetSelection(const char * seed, bool suppressRedraw = false);
    virtual void SetSelection(int row, bool selectIt, bool suppressRedraw = false);
    virtual bool IsSelected(int row, int col);
    virtual bool IsMultiSelection();

    // default doesn't expand
    virtual Boolean CanPasteClipboard() { return false; };

    virtual void SelectionChange();
    virtual void DrawCell(int row, int col);
    virtual Boolean MouseEvent(int row, int col, XEvent *event);
    virtual Boolean KeyEvent(int row, int col, const char *keyChars,XEvent *event);
};

class utlObjectSelectionSheet : public utlSelectionSheet
{
    int m_colWidth;

protected:
    virtual const char *fetchCellText(int ss_row, int ss_col);
    virtual void fetchCellStyle(int ss_row, int ss_col, SHStyleData *style);
    virtual void makeCache(); // exoected to cycle through the content list(s) and create all cells in the cache w/ makeGridCell

public:
    utlObjectSelectionSheet(Gcm *gcm, utlObjectFinderDialog *parent, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar);
    virtual ~utlObjectSelectionSheet();

    void ResizeEvent(bool suppressRedraw = false);

    int GetNumOfObjectRows();
    int GetNumOfDisplayRows();
    int GetNumOfDisplayCols() { return 1; }

    virtual void ToggleSelection(int row, int col, bool suppressRedraw = false);
    virtual void SetSelection(int row, bool selectIt, bool suppressRedraw = false);
    virtual void Reset(const char* seed = nullptr, bool suppressRedraw = false);
};

class utlObjectFinderDialog
{
    Widget                   m_selection_box;
    Widget                   m_filter_box;
    Widget                   m_main_form;
    bool                     m_is_inited;
    utlObjectSelectionSheet* m_objectSelectionSheet;
    Gcm*                     m_global_gcm;
    ev_type                  m_type;
    std::vector<std::string> m_object_names;
    std::set<std::string>    m_privates; // private objects
    std::set<std::string>    m_excludes; // object names to exclude
    bool                     m_getObjects;
    void*                    m_ptr;
    void*                    m_applicationData;
    Widget                   m_pullDownMenu;
    Widget                   m_optionMenu;

    void syncObjectList(const char* seed = nullptr);
    void setObjects(const std::vector<BaseSymbol*>& objs);
    Widget createOptionMenu();
    bool DoRegexFilter(const char* objectName);

protected:
    Pixel     _bg_color, _fg_color, _sel_color;
    pm_cache* m_icons;

    // create the main sections of the utlObjectFinderDialog.
    // create_dlog is the over all dialog
    bool create_dlog(Widget parent, bool optionMenu);

    static void filterItems_CB(Widget, XtPointer, XtPointer);

    // this is the callback function passed in by the last Show. We save this so
    // we can remove it on the next Show command in case the caller provides a different callback
    XtCallbackProc _user_callback;

    // make the icons and put them in the shared pm_cache
    void makeIcons(Gcm * g_gcm);

public:
    utlObjectFinderDialog(Widget parent, Gcm* gcm, bool optionMenu);
    ~utlObjectFinderDialog();
  
    // because creation and construction are done differnetly
    bool IsOk() { return m_is_inited; }
  
    void ShowFinder(ev_type type, XtCallbackProc user_callback, void* ptr = nullptr);
    void Hide();
    void CallUserCb();
    void filterSyncObjectList();
  
    // get the pixmap at index which. return None if error
    Pixmap GetPixmap(int which);
    int    GetPixmapIndex(ev_type, bool privateObj = false);
  
    std::vector<std::string>&  GetObjectNames() { return m_object_names; }
    std::set<std::string>&     GetPrivates()    { return m_privates; }
    ev_type                    GetType()        { return m_type; }
  
    Widget                   GetSelectionBox() { return m_selection_box; }
    Widget                   GetMainForm()     { return m_main_form; }
    Widget                   GetPullDownMenu() { return m_pullDownMenu; }
    Widget                   GetOptionMenu()   { return m_optionMenu; }
    utlObjectSelectionSheet* GetObjectList()   { return m_objectSelectionSheet; }

    void  SetApplicationData(void *data) { m_applicationData = data; }
    void* GetApplicationData()           { return m_applicationData; }
  
    void   SetSelectionText(const char *);
    Widget GetSelectionText();
    Widget GetSelectionBoxChild(unsigned char which);

    void SetExclude(const std::string& name) { m_excludes.insert(name); }
    void SetObjects(const std::vector<BaseSymbol*>& objects);
    void ClearObjects();
  
    friend class utlObjectSelectionSheet;
    friend class utlSelectionSheet;
};

utlObjectFinderDialog* utlCreateObjectFinder(Widget parent, Gcm* gcm, bool optionMenu = false);
