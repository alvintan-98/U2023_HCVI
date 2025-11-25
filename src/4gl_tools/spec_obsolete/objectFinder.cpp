// Copied from /vobs/src/4gl_tools/flow/utlSupport.cpp and updated

#include <X11/XKBlib.h>
#include <Xm/DialogS.h>
#include <Xm/Form.h>
#include <Xm/ScrollBar.h>
#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>
#include <Xm/Text.h>
#include <Xm/PushB.h>
#include <Xm/RowColumn.h>
#include "symtab.hxx"
#include "PrivacyEnum.h"
#include "objectFinder.hxx"
#include "globalWid.hxx"
#include "EVO_Spec.hxx"
#include "EVO_Mask.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

static const char *cell_lock_xpm[] = {
"12 12 2 1",
". c None",
"# c #000000",
"............",
"....####....",
"...##..##...",
"..##....##..",
"..##....##..",
".##########.",
".####..####.",
".###....###.",
".####..####.",
".####..####.",
".##########.",
"................"};

#define NAME_COL_MIN_WIDTH 100

extern int match_params(EVO_Mask *mask, EVO_Spec *spec);

objFinderDialog* createObjectFinder(Gcm* gcm)
{
    objFinderDialog* finder = new objFinderDialog(gcm);
    if (finder && !finder->IsOk())
    {
      delete finder;
      return nullptr;
    }
    return finder;
}

void objFinderDialog::CallUserCb()
{
    // call ok callback
    XtCallCallbacks(loadSpecBox, XmNokCallback, nullptr);

    Hide();
}

/************************************************************************
 *  function : create_dlog                                              *
 *  Purpose:   This function will create a motif dialog box with the    *
 *             appropriate widgets and callbacks needed to allow for    *
 *             Unison object  selection.                                *
 ************************************************************************/
bool objFinderDialog::create_dlog()
{
    if (m_selection_box)
        return false;

    int argc = 0;
    Arg args[52];
    XmString xmstr[5];

    m_selection_box = loadSpecBox;

    Widget selectionfield = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_TEXT);
    if (selectionfield)
        XtVaGetValues(selectionfield, XmNbackground, &_bg_color, XmNforeground, &_fg_color, XmNhighlightColor, &_sel_color, nullptr);

    Widget hscrollBar, vscrollBar;
    Widget specObjSheet = XtVaCreateManagedWidget("specObjSheet", spreadsheetWidgetClass,
                          specWindow, XmNbackground, _bg_color, nullptr);
    XtVaGetValues(specWindow, XmNhorizontalScrollBar, &hscrollBar, XmNverticalScrollBar, &vscrollBar, nullptr);
    m_specSelectionSheet = new objSelectionSheet(m_global_gcm, this, specObjSheet, hscrollBar, vscrollBar, EV_SPEC, specInputText);

    Widget mhscrollBar, mvscrollBar;
    Widget maskObjSheet = XtVaCreateManagedWidget("maskObjSheet", spreadsheetWidgetClass,
                          maskWindow, XmNbackground, _bg_color, nullptr);
    XtVaGetValues(maskWindow, XmNhorizontalScrollBar, &mhscrollBar, XmNverticalScrollBar, &mvscrollBar, nullptr);
    m_maskSelectionSheet = new objSelectionSheet(m_global_gcm, this, maskObjSheet, mhscrollBar, mvscrollBar, EV_MASK, maskInputText);

    makeIcons(m_global_gcm);
    XtManageChild(m_selection_box);

    return true;
}

objFinderDialog::objFinderDialog(Gcm *gcm)
        : m_global_gcm(gcm), m_selection_box(nullptr), m_main_form(nullptr), m_is_inited(false),
          m_specSelectionSheet(nullptr), m_maskSelectionSheet(nullptr),
          m_icons(nullptr), m_filterMask(false)
{
    m_is_inited = create_dlog();
}

objFinderDialog::~objFinderDialog()
{
    if (m_icons)
    {
        delete m_icons;
        m_icons = nullptr;
    }
}

static const int MINI_LOCK_ICON = 0;

void objFinderDialog::makeIcons(Gcm* g_gcm)
{
    int planes = XDisplayPlanes(g_gcm->get_display(), DefaultScreen(g_gcm->get_display()));
  
    m_icons = new pm_cache(XtParent(m_selection_box));
    m_icons->load_xpm_data ((char**) cell_lock_xpm, MINI_LOCK_ICON);
}

int objFinderDialog::GetPixmapIndex(ev_type, bool privateObj)
{
    return (privateObj ? MINI_LOCK_ICON : -1);
}

Pixmap objFinderDialog::GetPixmap(int which)
{
    if (m_icons)
    {
        // if which is greater than the number of icons the cache holds or is less than 0,
        // get_pm_at will return None.
        return m_icons->get_pm_at(which);
    }
    return None;
}

void objFinderDialog::SyncObjectList(bool clear, bool maskOnly)
{
    char *spec = XmTextGetString(specInputText);

    if (!maskOnly)
        m_specSelectionSheet->setObjects(nullptr);
    m_maskSelectionSheet->setObjects(spec);

    char *mask = XmTextGetString(maskInputText);

    if (!maskOnly)
    {
        m_specSelectionSheet->Reset(spec, true);
        m_specSelectionSheet->RedrawAll();
    }
    m_maskSelectionSheet->Reset(mask, true);
    m_maskSelectionSheet->RedrawAll();

    if (mask) XtFree(mask);
    if (spec) XtFree(spec);

    if (clear)
    {
        if (!m_filterMask)
            m_specSelectionSheet->ClearSelections();
        m_maskSelectionSheet->ClearSelections();
    }
}

void objSelectionSheet::setObjects(const char *specName)
{
    m_object_names.clear();
    m_privates.clear();

    bool filterMask = (_parent_dlog->GetFilterMask() && m_type == EV_MASK);
    if (filterMask && (!specName || strlen(specName) == 0)) // no masks if no spec
        return;

    std::vector<BaseSymbol*> objects;
    {
        SharedMemory::lock shmLock;
        objects = EV_GetObjectPtrVector(m_type);
    }

    std::set<std::string> names;
    for (auto obj : objects)
    {
        if (obj)
        {
            const char* name = obj->GetDisplayName();

            if (stgcore::PrivacyWrappers::IsDisplayAccessAllowed(obj))
            {
                names.insert(name);
                if (obj->GetDerivedPrivacy() == stgcore::Privacy::Private)
                    m_privates.insert(name);
            }
        }
    }

    // filter masks
    if (filterMask)
    {
        SharedMemory::lock shmLock;
        EVO_Spec* spec = static_cast<EVO_Spec*>(TR_FindSymbol(specName, EV_SPEC));
        if (spec)
        {
            for (auto itr = names.begin(); itr != names.end(); )
            {
                EVO_Mask* mask = static_cast<EVO_Mask*>(TR_FindSymbol(itr->c_str(), EV_MASK));
                if (!match_params(mask, spec))
                    itr = names.erase(itr);
                else
                    ++itr;
            }
        }
        SetSelectionText("");
    }

    m_object_names.assign(names.begin(), names.end()); // assign sorted list
}

void objSelectionSheet::SetSelectionText(const char* str)
{
    XmTextSetString(m_text, (char*)str);
}

/// cause the dialog to be redirected at the given allowed types and the supplied call back.
/// the supplied call back will be called when the user clicks the OK button or does a double click in the
/// object list.
void objFinderDialog::ShowFinder()
{
    SyncObjectList();
  
    m_specSelectionSheet->ResizeEvent();
    m_specSelectionSheet->ScrollVertically(0); // reset scroll positions
    m_maskSelectionSheet->ResizeEvent();
    m_maskSelectionSheet->ScrollVertically(0); // reset scroll positions
  
    // manage the dlog
    XtManageChild(m_selection_box);
}

void objFinderDialog::Hide()
{
    // unmanage the dlog
    XtUnmanageChild(m_selection_box);
}

CacheCell* baseSelectionSheet::makeGridCell(const char* string, int icon_index, bool indent)
{
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(string)));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(string)));

    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_GRAPHIC));   // so we get the behavior
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
    builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(SH_GRAPHICS_MODE));

    if (icon_index >= 0 || indent)
    {
      // indentation is mod 16.
      int * rect = new int[4];
      rect[0] = 12 + 3; rect[1] = 0; rect[2] = 0; rect[3] = 0;
      builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));

    }
    builder.SetAttribute(ATTR_SPARE_1, new IntAData(icon_index));

    builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(_parent_dlog->_bg_color));
    builder.SetAttribute(ATTR_FG_COLOR, new PixelAData(_parent_dlog->_fg_color));

    return builder.MakeCacheCell();
}

baseSelectionSheet::baseSelectionSheet(Gcm *gcm, objFinderDialog *parent, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar)
        : _global_gcm(gcm), _parent_dlog(parent),
          m_lastClick(0), m_clickRow(-1), m_clickCol(-1)
{
    m_sheet_adapter = new SheetAdapter();
  
    //XtVaGetValues (spreadsheet, XmNbackground, &parent->_bg_color, nullptr);
  
    XtVaSetValues (spreadsheet, spreadsheetNinterface, this,
                    spreadsheetNhScrollBar, hscrollBar,
                    spreadsheetNvScrollBar, vscrollBar,
                    spreadsheetNgridColor, parent->_bg_color,
                    spreadsheetNplainFont, _global_gcm->get_font (GCM_CELL_FONT),
                    nullptr);
  
    SetColHeading(SH_NO_HEADING);
    SetRowHeading(SH_NO_HEADING);
    EnableListMode(true);
}

baseSelectionSheet::~baseSelectionSheet()
{
}

void baseSelectionSheet::SelectionChange()
{
}

// returns true if the cell has been clicked on again
// within the double click time
bool baseSelectionSheet::is_double_click(int row, int col, Time currentTime)
{
    if (currentTime <= (m_lastClick +
                        XtGetMultiClickTime(XtDisplay(GetWidget()))))
    {
        // find out if we clicked in the same cell before (we only
        // get this call if it was a mixed cell) we do the double
        // click spawn
        if (m_clickRow == row && m_clickCol == col)
        {
            // we truely have a double click
            m_lastClick = 0; // prevent a triple click!
            m_clickRow = -1;
            m_clickCol = -1;
            return true;
        }
    }
    m_lastClick = currentTime;
    m_clickCol = col;
    m_clickRow = row;
    return false;
}

Pixmap baseSelectionSheet::GetPixmap(int row, int col)
{
    int which = getPixmapIndex(row, col);
    return _parent_dlog->GetPixmap(which);
}

void baseSelectionSheet::DrawCell(int ss_row, int ss_col)
{
    // should cause the spreadsheet to use its own drawing code to do this
    DrawListText(ss_row, ss_col);
  
    Widget wid = GetWidget();
    Display *display = XtDisplay(wid);
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, true);
  
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);
  
    // we'll have to draw the icon here
    Pixmap pixmap = GetPixmap(ss_row, ss_col);
    if (pixmap != None)
    {
        int width = 0, height = 0;
        if (getIconDimensions(pixmap, (unsigned int *)&width, (unsigned int *)&height))
            width = height = 12;
        XCopyArea(display, pixmap, window, gc, 0, 0, width, height, left, top);  // do icon
    }
}

// returns true if it could determine the dimensions of the pixmap. otherwise false
bool baseSelectionSheet::getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height)
{
    if (pm != None)
    {
        Window ignore;
        int x = 0, y = 0;
        unsigned int border = 0, depth = 0;

        // XGetGeometry returns a status of 0 on failure
        if (XGetGeometry(XtDisplay(GetWidget()),pm, &ignore, &x, &y, width, height, &border, &depth))
            return true;
    }
    return false;
}

void baseSelectionSheet::clearSelections()
{
    m_selections.assign(m_selections.size(), false);
}

int baseSelectionSheet::FindString(const char* str, int col)
{
    int row = -1;
    if (col < GetNumOfDisplayCols() && str && *str)
    {
        int max_rows = GetNumOfDisplayRows();
        for(int rr = 0; rr < max_rows; rr++)
        {
            const char * text = fetchCellText(rr, col);
            if (text && *text && strcmp(text, str) == 0)
              return rr;
        }
    }
    return row;
}

void baseSelectionSheet::SetSelection(const char* seed, bool suppressRedraw)
{
  int row = FindString(seed);
  if (row >= 0)
      SetSelection(row, true, suppressRedraw);
}

void baseSelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
    if (row < m_selections.size())
    {
        clearSelections();
        m_selections[row] = selectIt;

        if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    }
}

void baseSelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
    if (row < m_selections.size())
    {
        bool currentState = IsSelected(row, col);
        clearSelections();
        m_selections[row] = !currentState;
        if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    }
}

bool baseSelectionSheet::IsSelected(int row, int)
{
    return (row < m_selections.size() ?  m_selections[row] : false);
}

Boolean baseSelectionSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch(event->type) {
    case ButtonPress:
        if (event->xbutton.button == 1)
	{
	    if (can_double_click() &&  is_double_click(ss_row, ss_col, event->xbutton.time) && ss_row >= 0)
	    {
	        SetSelection(ss_row, true, true); // set the selection, but don't bother redrawing.
	        _parent_dlog->CallUserCb();
	    }
	    else
	    {
	        ToggleSelection(ss_row, ss_col);
	        ChangeEntryCell(ss_row, 0);
	    }
	}
    break;
    }
    return TRUE;
}

// The actions _SpreadsheetRec::processUpAP and _SpreadsheetRec::processDownAP have already been applied
// by the time we get here. So we need to deal with the aftermath
Boolean baseSelectionSheet::KeyEvent(int entry_row, int, const char *keyChars, XEvent *event)
{
    if (event && event->type == KeyRelease)
    {
        XKeyEvent * keyEvent = (XKeyEvent*)event;
        KeySym keySym = XkbKeycodeToKeysym(keyEvent->display, keyEvent->keycode, 0, event->xkey.state & ShiftMask ? 1 : 0);
  
        switch (keySym)
        {
          case XK_Up:
              SetSelection(entry_row, true);
              break;
          case XK_Down:
              if (entry_row < GetNumOfDisplayRows())
                  SetSelection(entry_row, true);
              break;
        }
    }
    return true;
}

int baseSelectionSheet::getPixmapIndex(int ss_row, int ss_col)
{
    CacheCell* cell = m_sheet_adapter->GetCell(ss_row, ss_col);
    return (cell ? cell->GetSpare1() : -1);
}

void baseSelectionSheet::Reset(const char * seed, bool suppressRedraw)
{
    //suppress the redraw until the end
    SetDimensions(GetNumOfDisplayRows(),GetNumOfDisplayCols(), true);
    makeCache();
    SetSelection(seed, true);
  
    SetRowHeight(12, true, 0, INT_MAX, true, true);
  
    // redraw suppression is caller's choice
    ResizeEvent(suppressRedraw); // because SetDimensions resets the column widtsh
}

char *baseSelectionSheet::FetchCellText(int ss_row, int ss_col, Boolean, Boolean)
{
    return SHStrDup(fetchCellText(ss_row, ss_col));
}

void baseSelectionSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    fetchCellStyle(ss_row, ss_col, style);
}

objSelectionSheet::objSelectionSheet(Gcm *gcm, objFinderDialog *parent,
                                     Widget spreadsheet, Widget hscrollBar, Widget vscrollBar,
                                     ev_type type, Widget text)
        : baseSelectionSheet(gcm, parent, spreadsheet, hscrollBar, vscrollBar),
          m_colWidth(NAME_COL_MIN_WIDTH), m_type(type), m_text(text)
{
    SetDimensions(1, 1);
    ChangeEntryCell(0, 0);
    SetScrollRow(0); // scroll from the 1st row
    DisableResizeDragging(true, true);
}

objSelectionSheet::~objSelectionSheet()
{
}

int objSelectionSheet::GetNumOfObjectRows()
{
    return m_object_names.size();
}

int objSelectionSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows();
}

void objSelectionSheet::ResizeEvent(bool suppressRedraw)
{
    int sheet_width = 0;
    Widget sb;
    XtVaGetValues(GetWidget(), XmNwidth, &sheet_width, spreadsheetNvScrollBar, &sb, nullptr);

    // if vertical scroll bar is visible, then knock of that width
    if (sb && XtIsManaged(sb))
    {
        int sb_width = 13;
        XtVaGetValues(sb, XmNwidth, &sb_width, nullptr);
        sheet_width -= sb_width;
    }

    int width = sheet_width > m_colWidth ? sheet_width : m_colWidth;
    SetColMinWidth(width, true, 0, INT_MAX, suppressRedraw, true);
}

// Set column width
void objSelectionSheet::Reset(const char* seed, bool suppressRedraw)
{
    baseSelectionSheet::Reset(seed, suppressRedraw);

    SetColMinWidth(NAME_COL_MIN_WIDTH, true, 0, INT_MAX, suppressRedraw, true);
    ResizeEvent(suppressRedraw);
}

const char *objSelectionSheet::fetchCellText(int ss_row, int ss_col)
{
    CacheCell* cell = m_sheet_adapter->GetCell(ss_row, ss_col);
    return (cell ? cell->FetchCellDisplayStr() : nullptr);
}

void objSelectionSheet::fetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    CacheCell* cell = m_sheet_adapter->GetCell(ss_row, ss_col);
    if (!cell)
        return;

    const SHStyleData *cellStyle = cell->FetchCellStyle();
    *style = *cellStyle;

    if (IsSelected(ss_row, ss_col))
    {
        style->changeBackground(_parent_dlog->_sel_color);
        style->changeForeground(_global_gcm->get_color(GCM_WHITE));
    }
}

// clean out the current cache and rebuild it based upon strings held in the parent dlog
void objSelectionSheet::makeCache()
{
    m_sheet_adapter->Zap();
  
    bool         indent = !m_privates.empty();
    XFontStruct* font   = (_global_gcm ? _global_gcm->get_font(GCM_CELL_FONT) : nullptr);
    m_colWidth = NAME_COL_MIN_WIDTH;

    int obj_row = 0;
    for (auto const& obj : m_object_names)
    {
        int icon_index = _parent_dlog->GetPixmapIndex(m_type, m_privates.count(obj) > 0);
  
        // align the text to make space for an icon
        CacheCell* cell = makeGridCell(obj.c_str(), icon_index, indent);
        m_sheet_adapter->SetCell(cell, obj_row++, 0);

        // find largest width
        if (font)
        {
            int width = XTextWidth(font, obj.c_str(), obj.size());
            if (width > m_colWidth)
                m_colWidth = width;
        }
    }

    if (indent)
        m_colWidth += 16; // icon space
  
    m_selections.clear();
    int num_rows = GetNumOfDisplayRows();
    if (num_rows)
        m_selections.resize(num_rows, false);
  
    // the selection is cleared, swat the selected object
    SetSelectionText("");
}

void objSelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
    if (row >= m_selections.size())
        return;

    clearSelections();
    m_selections[row] = selectIt;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());

    SetSelectionText(selectIt ? m_object_names[row].c_str() : "");
}

void objSelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
    if (row >= m_selections.size() || IsSelected(row, col))
        return;

    clearSelections();
    m_selections[row] = true;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    SetSelectionText(m_object_names[row].c_str());

    // update mask list
    if (m_type == EV_SPEC && _parent_dlog->GetFilterMask())
        _parent_dlog->SyncObjectList(false, true);
}

void objSelectionSheet::ClearSelections()
{
    clearSelections();
    RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    SetSelectionText("");
}
