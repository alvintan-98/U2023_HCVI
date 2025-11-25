// Copied from /vobs/src/4gl_tools/flow/utlSupport.cpp and updated

#include <X11/XKBlib.h>
#include <Xm/DialogS.h>
#include <Xm/Form.h>
#include <Xm/ScrollBar.h>
#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>
#include <Xm/Label.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/PushB.h>
#include <Xm/RowColumn.h>
#include "symtab.hxx"
#include "PrivacyEnum.h"
#include "UtlObjectFinder.h"
#include <fnmatch.h>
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

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

utlObjectFinderDialog* utlCreateObjectFinder(Widget parent, Gcm* gcm, bool optionMenu)
{
    utlObjectFinderDialog* finder = new utlObjectFinderDialog(parent, gcm, optionMenu);
    if (finder && !finder->IsOk())
    {
      delete finder;
      return nullptr;
    }
    return finder;
}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 ************************************************************************/
#define RESIZEH 200
static void resize_handler(Widget, XtPointer client_data, XEvent *event)
{
    if (!client_data)
        return;
  
    utlObjectFinderDialog* dlog = (utlObjectFinderDialog*)client_data;
  
    switch(event->type) {
      case ConfigureNotify :
      {
        static unsigned int last_serial = 0;
  
        XConfigureEvent* configEvent = (XConfigureEvent*)event;
        if (configEvent->serial >= last_serial + 1000 && configEvent->window == XtWindow(dlog->GetSelectionBox()))
        {
          Dimension height = 0;
          Widget form = dlog->GetMainForm();
          if (form) {
            XtVaGetValues(form, XmNheight, &height, nullptr);
  
            height = ((event->xconfigure.height - RESIZEH) > 0)
                        ? event->xconfigure.height - RESIZEH
                        : height;
            XtVaSetValues(form, XmNheight, height, nullptr);
            last_serial = configEvent->serial;
          }
        }
      }
      break;
      default:
          break;
    }
}

void utlObjectFinderDialog::CallUserCb()
{
    if (_user_callback)
    {
        Widget txtw = GetSelectionText();
        char *tgname = XmTextGetString(txtw);
  
        // make a XmSelectionBoxCallbackStruct
        // and fill it up with the right stuff
        // otherwise its now crash code, Mylene.
        XmSelectionBoxCallbackStruct *mycbs = new XmSelectionBoxCallbackStruct;
  
        mycbs->reason = XmCR_OK;
        mycbs->event = nullptr;
        mycbs->value = XmStringCreateSimple(tgname);
        mycbs->length = 1;
  
        _user_callback(m_selection_box, (m_ptr ?: this), mycbs);
  
        XtFree(tgname);
    }
    Hide();
}

Widget utlObjectFinderDialog::GetSelectionText()
{
    return XmSelectionBoxGetChild(m_selection_box, XmDIALOG_TEXT);
}

Widget utlObjectFinderDialog::GetSelectionBoxChild(unsigned char which)
{
    return XmSelectionBoxGetChild(m_selection_box, which);
}

/************************************************************************
 *  function : create_dlog                                              *
 *  Purpose:   This function will create a motif dialog box with the    *
 *             appropriate widgets and callbacks needed to allow for    *
 *             Unison object  selection.                                *
 ************************************************************************/
#define DWIDTH 350
#define DHEIGHT 356
#define IHEIGHT 250

void utlObjectFinderDialog::filterItems_CB(Widget filterWidget, XtPointer dlogPointer, XtPointer)
{
    utlObjectFinderDialog *finderDialog = (utlObjectFinderDialog *)dlogPointer;
    if (!filterWidget || !finderDialog)
        return;

    finderDialog->filterSyncObjectList();
}

bool utlObjectFinderDialog::create_dlog(Widget parent, bool optionMenu)
{
    if (!parent || m_selection_box)
        return false;

    int argc = 0;
    Arg args[52];
    XmString xmstr[5];

    XtInitializeWidgetClass(xmDialogShellWidgetClass);
    argc = 0;
    XtSetArg(args[argc], XmNtitle, "Find Object"); argc++;
    // XtSetArg(args[argc], XmNwidth, DWIDTH); argc++;
    // XtSetArg(args[argc], XmNheight, DHEIGHT); argc++;
    Widget dlog = XtCreatePopupShell("utlObjectFinder", xmDialogShellWidgetClass, parent, args, argc);

    XtInitializeWidgetClass(xmSelectionBoxWidgetClass);
    argc = 0;

    XtSetArg(args[argc], XmNcancelLabelString, (xmstr[0]=XmStringCreateLtoR(
    (char *)"Cancel", XmSTRING_DEFAULT_CHARSET))); argc++;
  
    XtSetArg(args[argc], XmNdialogType, XmDIALOG_PROMPT); argc++;
        XtSetArg(args[argc], XmNwidth, 340); argc++;
    // XtSetArg(args[argc], XmNresizable, true); argc++;
    XtSetArg(args[argc], XmNnoResize, false); argc++;
    XtSetArg(args[argc], XmNresizePolicy, XmRESIZE_NONE); argc++;
    m_selection_box = XtCreateWidget("utlObjectFinderSelBox", xmSelectionBoxWidgetClass, dlog, args, argc);
    XtRealizeWidget(m_selection_box);
  
    XmStringFree(xmstr[0]);

    XtAddEventHandler(m_selection_box, StructureNotifyMask, false, (XtEventHandler)resize_handler, (XtPointer)this);

    Widget selectionLabel = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_SELECTION_LABEL);
    if (selectionLabel)
    {
        xmstr[0] = XmStringCreateLtoR((char *)"Selected Object", XmSTRING_DEFAULT_CHARSET);
        XtVaSetValues(selectionLabel, XmNlabelString, xmstr[0], nullptr);
        XmStringFree(xmstr[0]);
    }

    Widget selectionfield = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_TEXT);
    if (selectionfield)
        XtVaGetValues(selectionfield, XmNbackground, &_bg_color, XmNforeground, &_fg_color, XmNhighlightColor, &_sel_color, nullptr);
  
    XtUnmanageChild(XmSelectionBoxGetChild(m_selection_box, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild(m_selection_box, XmDIALOG_APPLY_BUTTON));
  
    XtInitializeWidgetClass(xmFormWidgetClass);
    argc = 0;
    XtSetArg(args[argc], XmNheight, IHEIGHT); argc++;
    XtSetArg(args[argc], XmNresizable, true); argc++;
    XtSetArg(args[argc], XmNnoResize, false); argc++;
    XtSetArg(args[argc], XmNresizePolicy, XmRESIZE_GROW); argc++;
    m_main_form = XtCreateWidget("ObjectFinderForm", xmFormWidgetClass, m_selection_box, args, argc);
    XtManageChild(m_main_form);

    Widget scrolledWindowObj = XtVaCreateManagedWidget("scrolledWindowObj", xmScrolledWindowWidgetClass, m_main_form,
                                  XmNscrollingPolicy, XmAPPLICATION_DEFINED,XmNrefigureMode, false, XmNallowResize, false,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNtopOffset, 50,
                                  nullptr);
    Widget hscrollBarObj = XtVaCreateManagedWidget("selHScrollObj", xmScrollBarWidgetClass, scrolledWindowObj,
                                    XmNorientation, XmHORIZONTAL, XmNheight, 14, nullptr);
    Widget vscrollBarObj  = XtVaCreateManagedWidget("selVScrollObj",xmScrollBarWidgetClass, scrolledWindowObj,
                                    XmNorientation, XmVERTICAL, XmNwidth, 14, nullptr);
    // set background not to have grid line
    Widget selectionObjectSheet = XtVaCreateManagedWidget("selectionObjectSheet", spreadsheetWidgetClass, scrolledWindowObj, XmNbackground, _bg_color, nullptr);
  
    XmScrolledWindowSetAreas(scrolledWindowObj, hscrollBarObj, vscrollBarObj, selectionObjectSheet);

    if (optionMenu)
        createOptionMenu();
    else
    {
        argc = 0;
        Boolean argok = False;
        XmString    tmp0;
        
        tmp0 = (XmString) BX_CONVERT(m_main_form, "Filter:", 
                XmRXmString, 0, &argok);
        XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
        XtSetArg(args[argc], XmNx, 0); argc++;
        XtSetArg(args[argc], XmNy, 6); argc++;
        Widget filterLabel = XmCreateLabel(m_main_form,
            (String) "filterLabel" /* Fix for -Wwrite-strings */,
            args, 
            argc);
        XtManageChild(filterLabel);
        
        /*
        * Free any memory allocated for resources.
        */
        XmStringFree((XmString)tmp0);

        argc = 0;
        XtSetArg(args[argc], XmNx, 0); argc++;
        XtSetArg(args[argc], XmNy, 0); argc++;
        XtSetArg(args[argc], XmNtopAttachment, XmATTACH_NONE); argc++;
        XtSetArg(args[argc], XmNrightAttachment, XmATTACH_FORM); argc++;
        XtSetArg(args[argc], XmNleftWidget, filterLabel); argc++;
        XtSetArg(args[argc], XmNleftAttachment, XmATTACH_WIDGET); argc++;
        XtSetArg(args[argc], XmNbottomAttachment, XmATTACH_NONE); argc++;
        m_filter_box = XmCreateTextField(m_main_form,
            (String) "filterTextField" /* Fix for -Wwrite-strings */,
            args, 
            argc);
        XtManageChild(m_filter_box);
        XtAddCallback(m_filter_box, XmNvalueChangedCallback, (XtCallbackProc)utlObjectFinderDialog::filterItems_CB, (XtPointer)this);
    }

    m_objectSelectionSheet = new utlObjectSelectionSheet(m_global_gcm, this, selectionObjectSheet, hscrollBarObj, vscrollBarObj);

    makeIcons(m_global_gcm);
    XtManageChild(m_selection_box);

    return true;
}

Widget utlObjectFinderDialog::createOptionMenu()
{
    Arg     args[52];
    Boolean argok = False;

    int argc = 0;
    XtSetArg(args[argc], XmNresizePolicy, XmRESIZE_GROW); argc++;
    XtSetArg(args[argc], XmNx, 11); argc++;
    XtSetArg(args[argc], XmNy, 11); argc++;
    Widget openObjectForm = XmCreateForm(m_selection_box, (String) "openObjectForm", args, argc);
    XtManageChild(openObjectForm);
    
    argc = 0;
    XmString tmp0;
    tmp0 = (XmString) BX_CONVERT(openObjectForm, "Object Type:", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    XtSetArg(args[argc], XmNx, 0); argc++;
    XtSetArg(args[argc], XmNy, 0); argc++;
    m_optionMenu = XmCreateOptionMenu(openObjectForm, (String) "openObjectOptionMenu", args, argc);
    XtManageChild(m_optionMenu);
    XmStringFree((XmString)tmp0);
    
    argc = 0;
    XtSetArg(args[argc], XmNx, 0); argc++;
    XtSetArg(args[argc], XmNy, 0); argc++;
    m_pullDownMenu = XmCreatePulldownMenu(XtParent(m_optionMenu),
        (String) "openObjectPulldownMenu", args, argc);
    
    argc = 0;
    tmp0 = (XmString) BX_CONVERT(m_pullDownMenu, "Pattern Setup", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    Widget psetupButton_open = XmCreatePushButton(m_pullDownMenu,
        (String) "psetupButton_open", args, argc);
    XtManageChild(psetupButton_open);
    XmStringFree((XmString)tmp0);
    
    argc = 0;
    tmp0 = (XmString) BX_CONVERT(m_pullDownMenu, "WaveformTable", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    Widget wftButton_open = XmCreatePushButton(m_pullDownMenu,
        (String) "wftButton_open", args, argc);
    XtManageChild(wftButton_open);
    XmStringFree((XmString)tmp0);
    
    argc = 0;
    tmp0 = (XmString) BX_CONVERT(m_pullDownMenu, "SyncTable", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    Widget syncTableButton_open = XmCreatePushButton(m_pullDownMenu,
        (String) "syncTableButton_open", args, argc);
    XtManageChild(syncTableButton_open);
    XmStringFree((XmString)tmp0);
    
    argc = 0;
    tmp0 = (XmString) BX_CONVERT(m_pullDownMenu, "AliasMap", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    Widget aliasMapButton_open = XmCreatePushButton(m_pullDownMenu,
        (String) "aliasMapButton_open", args, argc);
    XtManageChild(aliasMapButton_open);
    XmStringFree((XmString)tmp0);
    
    argc = 0;
    tmp0 = (XmString) BX_CONVERT(m_pullDownMenu, "FormatSet", XmRXmString, 0, &argok);
    XtSetArg(args[argc], XmNlabelString, tmp0); if (argok) argc++;
    Widget formatSetButton_open = XmCreatePushButton(m_pullDownMenu,
        (String) "formatSetButton_open", args, argc);
    XtManageChild(formatSetButton_open);
    XmStringFree((XmString)tmp0);

    argc = 0;
    XtSetArg(args[argc], XmNsubMenuId, m_pullDownMenu); argc++;
    XtSetValues(m_optionMenu, args, argc);

    return openObjectForm;
}

utlObjectFinderDialog::utlObjectFinderDialog(Widget parent, Gcm *gcm, bool optionMenu)
        : m_global_gcm(gcm), m_selection_box(nullptr), m_main_form(nullptr),
          m_is_inited(false), _user_callback(nullptr),
          m_type(EV_NOTHING), m_objectSelectionSheet(nullptr), m_icons(nullptr),
          m_getObjects(true), m_ptr(nullptr),
          m_pullDownMenu(nullptr), m_optionMenu(nullptr), m_filter_box(nullptr)
{
    m_is_inited = create_dlog(parent, optionMenu);
}

utlObjectFinderDialog::~utlObjectFinderDialog()
{
    if (m_icons)
    {
        delete m_icons;
        m_icons = nullptr;
    }
}

static const int MINI_LOCK_ICON = 0;

void utlObjectFinderDialog::makeIcons(Gcm* g_gcm)
{
    int planes = XDisplayPlanes(g_gcm->get_display(), DefaultScreen(g_gcm->get_display()));
  
    m_icons = new pm_cache(XtParent(m_selection_box));
    m_icons->load_xpm_data ((char**) cell_lock_xpm, MINI_LOCK_ICON);
}

int utlObjectFinderDialog::GetPixmapIndex(ev_type, bool privateObj)
{
    return (privateObj ? MINI_LOCK_ICON : -1);
}

Pixmap utlObjectFinderDialog::GetPixmap(int which)
{
    if (m_icons)
    {
        // if which is greater than the number of icons the cache holds or is less than 0,
        // get_pm_at will return None.
        return m_icons->get_pm_at(which);
    }
    return None;
}

void utlObjectFinderDialog::filterSyncObjectList()
{
    syncObjectList();
}

bool utlObjectFinderDialog::DoRegexFilter(const char* objName)
{
    if (!m_filter_box || XmTextGetString(m_filter_box) == nullptr || std::string(XmTextGetString(m_filter_box)).empty() || objName == nullptr)
        return true;

    // filter item
    std::string searchFilterString = XmTextGetString(m_filter_box);
    // If the beginning and the end of the string do not contain the character '*',
    // add it for the "glob" search behavior
    if (searchFilterString[0] != '*')
        searchFilterString = '*' + searchFilterString;
    if (searchFilterString[searchFilterString.length() - 1] != '*')
        searchFilterString += '*';
    return (fnmatch(searchFilterString.c_str(), objName, FNM_CASEFOLD) == 0);
}

void utlObjectFinderDialog::syncObjectList(const char* seed)
{
    SharedMemory::lock shmLock;
    if (m_getObjects)
        setObjects(EV_GetObjectPtrVector(m_type));

    m_objectSelectionSheet->Reset(seed, true);
    m_objectSelectionSheet->RedrawAll();
}

void utlObjectFinderDialog::setObjects(const std::vector<BaseSymbol*>& objects)
{
    m_object_names.clear();
    m_privates.clear();

    std::set<std::string> names;
    for (auto obj : objects)
    {
        if (obj)
        {
            const char* name = obj->GetDisplayName();
            if (name == nullptr || m_excludes.count(name) > 0)
                continue;

            if (stgcore::PrivacyWrappers::IsDisplayAccessAllowed(obj) && DoRegexFilter(name))
            {
                names.insert(name);
                if (obj->GetDerivedPrivacy() == stgcore::Privacy::Private)
                    m_privates.insert(name);
            }
        }
    }

    m_object_names.assign(names.begin(), names.end()); // assign sorted list
}

void utlObjectFinderDialog::SetObjects(const std::vector<BaseSymbol*>& objects)
{
    m_getObjects = false;
    setObjects(objects);
}

void utlObjectFinderDialog::ClearObjects()
{
    m_getObjects = true;
}

void utlObjectFinderDialog::SetSelectionText(const char *nuobj)
{
    Widget selectionfield = GetSelectionText();
    if (selectionfield)
        XmTextSetString(selectionfield, (char *)nuobj);
}

extern void UnisonRaiseTool(Display*, Window);

/// cause the dialog to be redirected at the given allowed types and the supplied call back.
/// the supplied call back will be called when the user clicks the OK button or does a double click in the
/// object list.
void utlObjectFinderDialog::ShowFinder(ev_type type, XtCallbackProc user_callback, void* ptr)
{
    std::string seed;
    if (m_selection_box)
    {
        // in the event that this dialog had already been used, then remove the previous callbacks and
        if (_user_callback)
            XtRemoveCallback(m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, (ptr ?: this));
        _user_callback = user_callback;
    
        // add the new ones.
        if (_user_callback)
            XtAddCallback(m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, (ptr ?: this));

        // get the previous selection
        Widget widget = GetSelectionText();
        char *name = XmTextGetString(widget);
        if (name)
            seed = name;
        XtFree(name);
    }
  
    m_type = type;
    m_ptr  = ptr;
    syncObjectList(seed.c_str());
  
    m_objectSelectionSheet->ResizeEvent();
    m_objectSelectionSheet->ScrollVertically(0); // reset scroll positions
  
    // manage the dlog
    XtManageChild(m_selection_box);
    if (m_filter_box)
    {
        // If displayed and anytime we show the finder, clear out the filter selection
        XmTextSetString(m_filter_box, (char*)"");
        XtManageChild(m_filter_box);
    }

    UnisonRaiseTool(XtDisplay(m_selection_box), XtWindow(m_selection_box));
}

void utlObjectFinderDialog::Hide()
{
    // unmanage the dlog
    XtUnmanageChild(m_selection_box);
    if (m_filter_box)
    {
        XtUnmanageChild(m_filter_box);
    }
}

CacheCell* utlSelectionSheet::makeGridCell(const char* string, int icon_index, bool indent)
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

utlSelectionSheet::utlSelectionSheet(Gcm *gcm, utlObjectFinderDialog *parent, bool multiselect, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar)
        : _global_gcm(gcm), _parent_dlog(parent), m_multi_selection(multiselect),
          m_lastClick(0), m_clickRow(-1), m_clickCol(-1)
{
    m_sheet_adapter = new SheetAdapter();
  
    //XtVaGetValues (spreadsheet, XmNbackground, &parent->_bg_color, nullptr);
  
    XtVaSetValues (spreadsheet, spreadsheetNinterface, this,
                    spreadsheetNhScrollBar, hscrollBar,
                    spreadsheetNvScrollBar, vscrollBar,
                    spreadsheetNgridColor, parent->_bg_color,
                    spreadsheetNplainFont, _global_gcm->get_font (GCM_CELL_FONT),
                    //spreadsheetNheadingFont, _global_gcm->get_font (GCM_CELL_FONT),
                    //spreadsheetNboldHeadingFont, _global_gcm->get_font (GCM_CELL_FONT),
                    nullptr);
  
    SetColHeading(SH_NO_HEADING);
    SetRowHeading(SH_NO_HEADING);
    EnableListMode(true);
}

utlSelectionSheet::~utlSelectionSheet()
{
}

void utlSelectionSheet::SelectionChange()
{
}

// returns true if the cell has been clicked on again
// within the double click time
bool utlSelectionSheet::is_double_click(int row, int col, Time currentTime)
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

Pixmap utlSelectionSheet::GetPixmap(int row, int col)
{
    int which = getPixmapIndex(row, col);
    return _parent_dlog->GetPixmap(which);
}

void utlSelectionSheet::DrawCell(int ss_row, int ss_col)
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
bool utlSelectionSheet::getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height)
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

void utlSelectionSheet::clearSelections()
{
    m_selections.assign(m_selections.size(), false);
}

bool utlSelectionSheet::IsMultiSelection()
{
    return m_multi_selection;
}

int utlSelectionSheet::FindString(const char* str, int col)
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

void utlSelectionSheet::SetSelection(const char* seed, bool suppressRedraw)
{
  int row = FindString(seed);
  if (row >= 0)
      SetSelection(row, true, suppressRedraw);
}

void utlSelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
    if (row < m_selections.size())
    {
        if (!IsMultiSelection())
            clearSelections();
        m_selections[row] = selectIt;

        if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    }
}

void utlSelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
    if (row < m_selections.size())
    {
        bool currentState = IsSelected(row, col);
        if (!IsMultiSelection())
            clearSelections();
        m_selections[row] = !currentState;
        if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
    }
}

bool utlSelectionSheet::IsSelected(int row, int)
{
    return (row < m_selections.size() ?  m_selections[row] : false);
}

Boolean utlSelectionSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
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
Boolean utlSelectionSheet::KeyEvent(int entry_row, int, const char *keyChars, XEvent *event)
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

int utlSelectionSheet::getPixmapIndex(int ss_row, int ss_col)
{
    CacheCell* cell = m_sheet_adapter->GetCell(ss_row, ss_col);
    return (cell ? cell->GetSpare1() : -1);
}

void utlSelectionSheet::Reset(const char * seed, bool suppressRedraw)
{
    //suppress the redraw until the end
    SetDimensions(GetNumOfDisplayRows(),GetNumOfDisplayCols(), true);
    makeCache();
    SetSelection(seed, true);
  
    SetRowHeight(12, true, 0, INT_MAX, true, true);
  
    // redraw suppression is caller's choice
    ResizeEvent(suppressRedraw); // because SetDimensions resets the column widtsh
}

char *utlSelectionSheet::FetchCellText(int ss_row, int ss_col, Boolean, Boolean)
{
    return SHStrDup(fetchCellText(ss_row, ss_col));
}

void utlSelectionSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    fetchCellStyle(ss_row, ss_col, style);
}

utlObjectSelectionSheet::utlObjectSelectionSheet(Gcm *gcm, utlObjectFinderDialog *parent,
                                                 Widget spreadsheet, Widget hscrollBar, Widget vscrollBar)
        : utlSelectionSheet(gcm, parent, false, spreadsheet, hscrollBar, vscrollBar), m_colWidth(NAME_COL_MIN_WIDTH)
{
    SetDimensions(1, 1);
    ChangeEntryCell(0, 0);
    SetScrollRow(0); // scroll from the 1st row
    DisableResizeDragging(true, true);
}

utlObjectSelectionSheet::~utlObjectSelectionSheet()
{
}

int utlObjectSelectionSheet::GetNumOfObjectRows()
{
    return _parent_dlog->GetObjectNames().size();
}

int utlObjectSelectionSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows();
}

void utlObjectSelectionSheet::ResizeEvent(bool suppressRedraw)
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
void utlObjectSelectionSheet::Reset(const char* seed, bool suppressRedraw)
{
    utlSelectionSheet::Reset(seed, suppressRedraw);

    SetColMinWidth(NAME_COL_MIN_WIDTH, true, 0, INT_MAX, suppressRedraw, true);
    ResizeEvent(suppressRedraw);
}

const char *utlObjectSelectionSheet::fetchCellText(int ss_row, int ss_col)
{
    CacheCell* cell = m_sheet_adapter->GetCell(ss_row, ss_col);
    return (cell ? cell->FetchCellDisplayStr() : nullptr);
}

void utlObjectSelectionSheet::fetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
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
void utlObjectSelectionSheet::makeCache()
{
    m_sheet_adapter->Zap();
  
    std::vector<std::string>& objectNames = _parent_dlog->GetObjectNames();
    std::set<std::string>&    privates    = _parent_dlog->GetPrivates();
    ev_type                   type        = _parent_dlog->GetType();

    bool         indent = !privates.empty();
    XFontStruct* font   = (_global_gcm ? _global_gcm->get_font(GCM_CELL_FONT) : nullptr);
    m_colWidth = NAME_COL_MIN_WIDTH;

    int obj_row = 0;
    for (auto const& obj : objectNames)
    {
        int icon_index = _parent_dlog->GetPixmapIndex(type, privates.count(obj) > 0);
  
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
    if (_parent_dlog)
        _parent_dlog->SetSelectionText("");
}

void utlObjectSelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
    if (row >= m_selections.size())
        return;

    if (!IsMultiSelection())
        clearSelections();
    m_selections[row] = selectIt;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());

    if (_parent_dlog)
        _parent_dlog->SetSelectionText(selectIt ? _parent_dlog->GetObjectNames()[row].c_str() : "");
}


void  utlObjectSelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
    if (row >= m_selections.size())
        return;

    bool currentState = IsSelected(row, col);
    if (!IsMultiSelection())
        clearSelections();
    m_selections[row] = !currentState;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());

    if (_parent_dlog)
        _parent_dlog->SetSelectionText(m_selections[row] ? _parent_dlog->GetObjectNames()[row].c_str() : "");
}
