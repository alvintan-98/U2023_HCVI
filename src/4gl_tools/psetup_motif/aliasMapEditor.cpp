#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h>
#include <Xm/Scale.h>

#ifndef DEVICE_HXX
#endif

#ifndef _tool_frames_hxx_
#include "include/evm_messagebox.hxx"
#endif

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

#include <algorithm> 

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
extern XmString ComboBoxGetSelectedItem( Widget combobox );
extern void ComboBoxDeleteAllItems( Widget combobox );

inline int max(int a, int b) { return a >= b ? a : b; }

const char ALIAS_NUM_DATA_COL = 0;
const char ALIAS_AVAILABLE_COL = ALIAS_NUM_DATA_COL + 1;
const char ALIAS_ALIAS_COL = ALIAS_AVAILABLE_COL+1;
const char ALIAS_SOURCE_COL = ALIAS_ALIAS_COL + 1;
const char ALIAS_REF_ALIAS_COL = ALIAS_SOURCE_COL + 1;
const char ALIAS_DIRECTION_COL = ALIAS_REF_ALIAS_COL + 1;
const char ALIAS_SCAN_COL = ALIAS_DIRECTION_COL + 1;

const char ALIAS_MAP_MAX_COL = ALIAS_SCAN_COL + 1 + 8; // 8 - MAX Num Data (Data1..Data8)

const int ALIAS_MAP_DEFAULT_FREEZE_COL = ALIAS_NUM_DATA_COL;

const int AMAP_GROUPS_MENU = 0;
const int AMAP_ALIAS_MENU = 1;
const int AMAP_SOURCE_MENU = 2;
const int AMAP_REFALIAS_MENU = 3;
const int AMAP_DIRECTION_MENU = 4;
const int AMAP_SCAN_MENU = 5;
const int AMAP_DATA_MENU = 6;

static PSET_CHOICE_STRING * gSOURCE_STR = NULL;
static PSET_CHOICE_STRING * gDIRECTION_STR = NULL;
static PSET_CHOICE_STRING * gSCAN_STR = NULL;
static PSET_CHOICE_STRING * gDATA_STR = NULL;
static PSET_CHOICE_STRING * gREF_ALIAS_STR = NULL;

const char *ALIAS_MAP_TITLE = "AliasMapTable";

const char * alias_map_headings[] =
{
    "Num Data", "Available", "Alias", "Source", "Ref Alias",
    "Direction", "Scan", "Data 1", "Data 2", "Data 3", "Data 4",
    "Data 5", "Data 6", "Data 7", "Data 8"
};

void DestroyAliasMapChoice(PSET_CHOICE_STRING * choices)
{
    if(choices)
    {
        for(int ii = 0; ii < choices->num_strings; ii++)
        {
            if(choices->strings && choices->strings[ii])
            {
                delete [] choices->strings[ii];
            }
        }
        delete [] choices->strings;
        delete choices;

        //choices = NULL;
    }
}

void delete_groups_ok_cb( Widget, XtPointer, XtPointer)
{
    psetToolApp->UpdateStatus("");
    AliasMapEditor *ed = (AliasMapEditor *) psetToolApp->GetActiveEditor();
    if(ed == NULL){return;}

    AliasMapSheet * sheet = (AliasMapSheet*)ed->GetSheet();
    if(sheet)
    {
        sheet->DeleteGroups();
    }
}

EW_Editor * aliasMapBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;
    // allows the aliasMapEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if (parent && context && context->m_editor_type == EW_ALIAS_MAP_EDITOR && molo && gcm)
    {
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {return NULL;}

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){return NULL;}

        AliasMapEditor * ed = new AliasMapEditor(molo,parent, context, gcm);
        AliasMapSheet * sheet = (AliasMapSheet*)ed->GetSheet();
        if(sheet)
        {
            sheet->SetUndoList(appTool->GetUndoList());
            sheet->UpdateDisplay();
            sheet->FlushContents();
        }

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager =appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        return ed;
    }

    return NULL;
}

/**********************************************************
* *
* *
* *          A L I A S M A P  V I E W   D A T A
* *
* *
**********************************************************/
AliasMapViewData::AliasMapViewData(PSetupToolApp *app)
: EditorViewData(app), m_current_context(NULL)
{
    clearView();
}

AliasMapViewData::~AliasMapViewData()
{
}

void  AliasMapViewData::clearView()
{
    m_num_sheet_rows = 1;
    m_num_sheet_cols = ALIAS_MAP_MAX_COL;
}

/// helper function to get the alias map name from the tree
const char * AliasMapViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return NULL;
}

EW_Context * AliasMapViewData::MakeEditorContext()
{
    return new AliasMapRowContext(GetContextName(), this);
}

// this is the application's browser data source. So we update the
// data and then tell the browser
void AliasMapViewData::ContextChanged(const EW_Context * cxt)
{
    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }

    if(cxt) m_current_context = new AliasMapRowContext(cxt->m_name, this);
}

void AliasMapViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_ALIAS_MAP_EDITOR){return;}

    AliasMapEditor * aliasMapEd = (AliasMapEditor*)ed;

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;

    if(aliasMapEd)
    {
        Widget vsb = aliasMapEd->GetVSB();
        if(vsb)
        {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
        }
        Widget hsb = aliasMapEd->GetHSB();
        if(hsb)
        {
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        EditorSheet * sheet = aliasMapEd->GetSheet();
        if(sheet == NULL){return;}

        sheet->EntryCell(m_current_entry_row, m_current_entry_col);

        m_num_sheet_rows = sheet->NRows();
        if(m_row_heights)
        {
            delete [] m_row_heights;
            m_row_heights = NULL;
        }
        if(m_num_sheet_rows > 0)
        {
            m_row_heights = new int[m_num_sheet_rows + 1];
            memset(m_row_heights, 0, sizeof(int)* m_num_sheet_rows);
            sheet->GetRowHeights(m_row_heights);
        }
        m_num_sheet_cols = sheet->NCols();
        if(m_col_widths)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }

        // we have to wait for the context to be loaded before
        // we can best guess
        if(m_num_sheet_cols > 0 && !NeedsApply())
        {
            m_col_widths = new int[m_num_sheet_cols + 1];
            memset(m_col_widths, 0, sizeof(int)* m_num_sheet_cols);
            sheet->GetColWidths(m_col_widths);
        }
    }
}

void AliasMapViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_ALIAS_MAP_EDITOR){return;}

    AliasMapEditor * aliasMapEd = (AliasMapEditor*)ed;

    AliasMapSheet * sheet = (AliasMapSheet*)aliasMapEd->GetSheet();
    if(sheet == NULL){return;}

    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    if(m_current_entry_row != -1 && m_current_entry_col != -1)
    {
        //sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col);
    }
    if(m_num_sheet_rows == sheet->NRows() && m_num_sheet_rows > 0 && m_row_heights != NULL)
    {
        sheet->SetRowHeights(m_row_heights, True, 0, m_num_sheet_rows-1, False, True);
    }

    if(!NeedsApply() && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        if (m_col_widths != NULL)
        {
            sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
        }
    }
    else
    {
        sheet->SetBestGuessColWidths();
        SetNeedsApply(False);

        // clear this out since we didn't use it.
        if (m_col_widths != NULL)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }
    }

    if(m_vsb >= 0)
    {
        if(m_num_sheet_rows != sheet->NRows()) m_vsb = 0; // by default
        sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0)
    {
        if(m_num_sheet_cols != sheet->NCols()) m_hsb = 0; // by default
        sheet->ScrollHorizontally(m_hsb);
    }
}

/**********************************************************
* *
* *
* *          A L I A S M A P   R O W   C O N T E X T
* *
* *
**********************************************************/
AliasMapRowContext::AliasMapRowContext(const char * name, AliasMapViewData * sharedAliasMapView)
: EW_Context(name, EV_ALIAS_MAP, EW_ALIAS_MAP_EDITOR), _sharedAliasMapView(sharedAliasMapView)
{
}

AliasMapRowContext::~AliasMapRowContext()
{
}

/**********************************************************
* *
* *
* *          A L I A S M A P   E D I T O R
* *
* *
**********************************************************/
AliasMapEditor::AliasMapEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_ALIAS_MAP_EDITOR)
{
    // SetTitle(1);
    Cardinal ac = 0;
    Arg      args[256];

    ac = 0;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 173); ac++;
    XtSetArg(args[ac], XmNwidth, 256); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;

    _editorWid = XmCreateForm(parent,(String)"aliasMapEditorForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "AliasMapTable", this);
        SetTitleString(ALIAS_MAP_TITLE);
    }

    if (!HasTitle() && _titleBarWid)
         XtUnmanageChild(_titleBarWid);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;
    Widget scrolledWindow = XmCreateScrolledWindow(_editorWid,(String)"scrolledWindow",args, ac);
    XtManageChild(scrolledWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("spreadsheet", spreadsheetWidgetClass,
                                               scrolledWindow,args, ac);
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget vscrollBar = XmCreateScrollBar(scrolledWindow,(String)"vscrollBar",args, ac);
    XtManageChild(vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledWindow,(String)"hscrollBar",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledWindow, args, ac);

    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    Widget formulaWidget = NULL;
    if(app)
    {
        EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)app->GetFormulabarManager();
        formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;
    }

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_sheet = new AliasMapSheet(this, args, ac, spreadsheet, g_gcm, 3);
}

AliasMapEditor::~AliasMapEditor()
{
    if(m_sheet)
    {
        Widget wid = m_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_sheet;
        m_sheet = NULL;
    }
}

void AliasMapEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);

    AliasMapSheet * sheet = (AliasMapSheet*)GetSheet();
    if(sheet == NULL){return;}
    sheet->UpdateDisplay();
    sheet->FlushContents();
}

void AliasMapEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }
}

void AliasMapEditor::DisableDialogs(Boolean enable)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }
}

void AliasMapEditor::ResetInternals(Boolean suppressRedraw)
{
    AliasMapSheet * sheet = (AliasMapSheet *)GetSheet();
    if(sheet)
    {
        sheet->FlushContents(True);
        sheet->SetObject(suppressRedraw);

        sheet->ScrollVertically(0);
        sheet->ScrollHorizontally(0);
    }
}

void AliasMapEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == COPY_MENU_ID ||
       value->_entry_id == CUT_MENU_ID ||
       value->_entry_id == PASTE_MENU_ID ||
       value->_entry_id == RENAME_MENU_ID ||
       value->_entry_id == DELETE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}

Boolean AliasMapEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    AliasMapSheet * sheet = (AliasMapSheet *)GetSheet();
    if(sheet)
    {
        return sheet->IsAllowed(entry_id);
    }
    return False;
}

void AliasMapEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        AliasMapSheet * sheet = (AliasMapSheet*)GetSheet();
        if(sheet == NULL){return;}

        ViewSheetAdapter * adapter = (ViewSheetAdapter*)sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "AliasMapEditor::onToolbarSelect got event %d", entry_id);
            // fprintf(stderr, "AliasMapEditor::onToolbarSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;
            }
        }
    }
}

void AliasMapEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        AliasMapSheet * sheet = (AliasMapSheet*)GetSheet();
        if(sheet == NULL){return;}

        ViewSheetAdapter * adapter = (ViewSheetAdapter *)sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( SPEC_TOOL, BIT_10, 0, "AliasMapEditor::onMenuSelect got event %d", entry_id);
            // fprintf(stderr, "AliasMapEditor::onMenuSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;
            }
        }
    }
}

/**********************************************************
* *
* *
* *     A  L  I  A  S   M  A  P     S   H   E   E   T
* *
* *
**********************************************************/
AliasMapSheet::AliasMapSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows)
    : EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, ALIAS_MAP_MAX_COL), m_adapter(NULL),
    m_bSerializeData(false), m_ParameterCommentDlg(NULL)
{
    // synchronize to the menu settings
    m_adapter = new ViewSheetAdapter();

    // to get past the internals of the spreadsheet otherwise
    // you'll never change the column widths
    int minWidths[ALIAS_MAP_MAX_COL] =
    {
        60, // Num Data
        60, // Available
        30, // Alias
        66, // Source
        60, // Ref Alias
        60, // Direction
        60, // Scan
        41, // Data 1
        41, // Data 2
        41, // Data 3
        41, // Data 4
        41, // Data 5
        41, // Data 6
        41, // Data 7
        41  // Data 8
    };

    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();

    //SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(ALIAS_MAP_DEFAULT_FREEZE_COL); // default freeze column
}

AliasMapSheet::~AliasMapSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}

void AliasMapSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if (GetCellLocation(rr, ALIAS_NUM_DATA_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    TR_DEBUG1 ( PSET_TOOL, BIT_15, 0, "AliasMapSheet::SetBestGuessColWidths starting row(%d)", first_visible_row);
    //  fprintf( stderr, "AliasMapSheet::SetBestGuessColWidths starting row(%d)\n",   first_visible_row);

    minWidths[ALIAS_NUM_DATA_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = ALIAS_NUM_DATA_COL; cc < num_cols; cc++  )
    {
        int textWidth = PSET_DEFAULT_MIN_COL_WIDTH;// by default I'm not going smaller than this
        if(cc == ALIAS_SOURCE_COL)
            textWidth = 66;
        else if(cc == ALIAS_SCAN_COL)
            textWidth = 60;

        Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set
        // everything to the default
        if(first_visible_row >= 0)
        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if (!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }
                    last_chance = True;
                }

                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);

                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { rowWidth += LEVEL_QUANTA; }
                }
                textWidth = maxWidth(rowWidth,textWidth);

                TR_DEBUG3( PSET_TOOL, BIT_16, 0, "AliasMapSheet::SetBestGuessColWidths (%d, %d) = %d",  rr, cc, textWidth);
                // fprintf(stderr, "(%d, %d) = %d\n", rr, cc, textWidth);
            }
        }

        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

void AliasMapSheet::MoveCursorDown()
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, ALIAS_ALIAS_COL, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, ALIAS_ALIAS_COL);
        SelectCells(toRow+1, ALIAS_ALIAS_COL, toRow+1, ALIAS_ALIAS_COL);
    }
}

evm_multimenu * AliasMapSheet::create_popup_menu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 7 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( AMAP_GROUPS_MENU, "amapGroupsMenu", (XtCallbackProc)AliasMapSheet::do_groups_menu);
    menu_control->add_menu( AMAP_ALIAS_MENU, "amapAliasMenu", (XtCallbackProc)AliasMapSheet::do_alias_menu);

    menu_control->add_menu( AMAP_SOURCE_MENU, "amapSourceMenu", (XtCallbackProc)AliasMapSheet::do_amap_cnt_menu);
    menu_control->add_menu( AMAP_REFALIAS_MENU, "amapRefAliasMenu", (XtCallbackProc)AliasMapSheet::do_amap_cnt_menu);
    menu_control->add_menu( AMAP_DIRECTION_MENU, "amapDirectionMenu", (XtCallbackProc)AliasMapSheet::do_amap_cnt_menu);
    menu_control->add_menu( AMAP_SCAN_MENU, "amapScanMenu", (XtCallbackProc)AliasMapSheet::do_amap_cnt_menu);
    menu_control->add_menu( AMAP_DATA_MENU, "amapDataMenu", (XtCallbackProc)AliasMapSheet::do_amap_cnt_menu);

    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmTITLE  ); // 0 Group Operations
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 8 Delete
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 10 Freeze
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 12 Help...

    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmTITLE  ); // 0 Alias Operations
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 8 Delete
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 10 Freeze

    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmTITLE  ); // 0 Source Operations
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_SOURCE_MENU, XmPUSHBUTTON ); // 6 Freeze

    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmTITLE  ); // 0 RefAlias Operations
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_REFALIAS_MENU, XmPUSHBUTTON ); // 6 Freeze

    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmTITLE  ); // 0 Direction Operations
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_DIRECTION_MENU, XmPUSHBUTTON ); // 6 Freeze

    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmTITLE  ); // 0 Scan Operations
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_SCAN_MENU, XmPUSHBUTTON ); // 6 Freeze

    menu_control->add_menu_entry( AMAP_DATA_MENU, XmTITLE  ); // 0 Data Operations
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AMAP_DATA_MENU, XmPUSHBUTTON ); // 6 Freeze

    return menu_control;
}

const char* AliasMapSheet::getCellObjectText(int ss_row, int ss_col,
                                             ev_ExprDisplayMode displayMode,
                                             Boolean autoCreateOK)
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

// Get the applications browser view data
AliasMapViewData * AliasMapSheet::getAliasMapViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return (AliasMapViewData * )app->GetViewData(EW_ALIAS_MAP_EDITOR, NULL);}
    return NULL;
}

Boolean AliasMapSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    // for objects loaded from theme library
    // we should not allow them to be deleted or renamed
    if(entry_id == RENAME_MENU_ID || entry_id == DELETE_MENU_ID)
    {
        return !IsReadOnly();
    }

    int ss_row = 0, ss_col = 0;
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "AliasMapSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION ||
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "AliasMapSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "AliasMapSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if(ss_col == ALIAS_NUM_DATA_COL && fromCol != toCol)
    {
        return False;
    }

    if(entry_id == COPY_MENU_ID && !(spare1 & PS_IS_EMPTY))
    {
        return True;
    }

    // Included through the Theme interface (always readonly)
    if(!IsReadOnly())
    {
        if (entry_id == CUT_MENU_ID && !(spare1 & PS_IS_EMPTY) && !(spare1 & PS_IS_READ_ONLY))
        {
            // sbadalya 153094 06-30-2014
            if(ss_col <= ALIAS_SCAN_COL)
            {
                return True;
            }
        }
        if (entry_id == PASTE_MENU_ID && ((spare1 & PS_IS_EMPTY) || !(spare1 & PS_IS_READ_ONLY)))
        {
            return True;
        }
    }
    return False;
}

Boolean AliasMapSheet::DoCustomCut()
{
    int row = 0, col = 0, tr=0, tc=0;
    if(!SelectedCells(row, col, tr, tc))
    {
        if(!EntryCell(row, col))
        {
            return True; // we'll not do anything w/ this
        }
        tr = row;
        tc = col;
    }
    tr++;
    tc++;

    if(col == ALIAS_NUM_DATA_COL && tc >= ALIAS_NUM_DATA_COL)
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

        if(m_adapter == NULL) { return True; } // shouldn't even have made it here...

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(row, tr - 1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            for (int i = 0; i < num_rows; i++)
            {
                SetCellText(row, ALIAS_NUM_DATA_COL, "", groupId, "Cut" ,True);
            }
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }

    if( row > 0 && (col <= ALIAS_ALIAS_COL && tc >= ALIAS_ALIAS_COL) )
    {
        if(GetAliasMap() == NULL) { return True; }

        // during paste operation we have a problem
        // with a blank alias row, so remove it first,
        // then cut
        for(int rr = row; rr < tr; rr++)
        {
            char *pText = GetCellText(rr, ALIAS_ALIAS_COL);
            if( (pText == NULL || *pText == '\0') && m_adapter )
            {
                CacheCell * cell = m_adapter->GetCell(rr, ALIAS_ALIAS_COL);
                if( cell && ( cell->GetSpare1() & PS_IS_MAIN_ROW ) )
                {
                    DeleteRows(1, rr, False,-1, NULL, True);
                    ProcessDeleteRows(1, rr);
                    tr--;

                    SelectCells(row, col, tr - 1, tc - 1);
                    break;

                    //AlertStatus("Before cut remove empty alias.");
                    //SelectCells(rr, ALIAS_ALIAS_COL, rr, ALIAS_ALIAS_COL);
                    //return True;
                }
            }
        }

        // uses the same selection process as the edit_cut_cb
        edit_copy_cb(GetWidget(), NULL, NULL);

        int groupId = undoList->GetUndoGroupID();

        for(int rr = tr - 1; rr >= row; rr--)
        {
            SetCellText(rr, ALIAS_ALIAS_COL, "", groupId, "Cut" ,True);
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }
    return False; // let it do the standard cut!!
}

void AliasMapSheet::zapCache()
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void AliasMapSheet::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){return;}

    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    Boolean bReadOnly = IsReadOnly();
    Boolean bGrayedOut =  False;;
    Boolean bHeading = IsHeadingRow(ss_row);
    Boolean bComboBox = False;

    shJustifyType eJustType = (bHeading || ss_col == ALIAS_NUM_DATA_COL || ss_col == ALIAS_ALIAS_COL) ?
        SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;

    shAlignType eAlignType = (ss_col == ALIAS_NUM_DATA_COL || ss_col == ALIAS_AVAILABLE_COL) ?
        SH_CENTER_ALIGN : SH_TOP_ALIGN;

    CacheCellBuilder builder;
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    if (bHeading)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        // this is a heading cell
        if(ss_col >= ALIAS_NUM_DATA_COL && ss_col < NCols())
        {
            bool blank = false;

            if(ss_col > ALIAS_SCAN_COL)
            {
                int group_index = 0;
                int sub_row = SSRowToSubRow(ss_row, group_index);

                UNO_AliasMap * aliasMap = GetAliasMap();
                if(aliasMap)
                {
                    SharedMemory::lock shmLock;
                    int numData = aliasMap->GetGroupNumData(group_index);
                    blank = (ss_col - ALIAS_SCAN_COL) > numData;
                }
            }

            // display string
            const char * heading = blank ? "" : getColumnHeading(ss_col);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION|SH_NO_TEXT_EDIT
                                                               |SH_NO_SELECT|SH_COL_HEADING_BEHAVIOR
                                                               |SH_READ_ONLY|SH_HEADING_SHADOWS));

            Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            spare_1 |= PS_IS_HEADING;

            builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
        }
    }
    else
    {
        int group_index = 0;
        int sub_row = SSRowToSubRow(ss_row, group_index);

        if (IsLastSubRow(group_index, sub_row) && !bReadOnly && ss_col != ALIAS_NUM_DATA_COL)
        {
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

            bGrayedOut = (ss_col != ALIAS_ALIAS_COL);
        }
        else
        {
            UNO_AliasMap * aliasMap = GetAliasMap();
            if(aliasMap)
            {
                // "Data 1" - "Data 8"
                if(ss_col > ALIAS_SCAN_COL && ss_col < ALIAS_MAP_MAX_COL)
                {
                    bComboBox = True;

                    SharedMemory::lock shmLock;
                    char refalias = aliasMap->GetReferenceAlias(group_index, sub_row);
                    int numData = aliasMap->GetGroupNumData(group_index);
                    int data = aliasMap->GetAliasData(group_index, sub_row);

                    int index = ss_col - (ALIAS_SCAN_COL + 1);
                    bGrayedOut = ( !!refalias ) || ( numData < ( index + 1 ) );
                    char alias = aliasMap->GetAlias(group_index, sub_row);
                    UNAM_DIR unamDir = aliasMap->GetAliasDirection(alias);

                    const char *buf = bGrayedOut ? "" : aliasMap->UnpackData(data, index + 1, unamDir);

                    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf)));
                    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buf)));
                }
                else
                {
                    switch (ss_col)
                    {
                        case ALIAS_NUM_DATA_COL:
                        {
                            SharedMemory::lock shmLock;
                            int numData = aliasMap->GetGroupNumData(group_index);

                            static char buf[256];
                            sprintf(buf, "%d", numData);
                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(buf)));
                        }
                        break;
                        case ALIAS_AVAILABLE_COL:
                        {
                            bGrayedOut = True;

                            SharedMemory::lock shmLock;
                            const char* name = aliasMap->GetGroupAvailability(group_index);

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                        }
                        break;
                        case ALIAS_ALIAS_COL:
                        {
                            spare_1 |= PS_IS_MAIN_ROW;

                            SharedMemory::lock shmLock;
                            char alias = aliasMap->GetAlias(group_index, sub_row);

                            char buf_alias[2] = {0};
                            buf_alias[0] = (alias == UNAM_EMPTY_ALIAS ? 0 : alias);

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf_alias)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buf_alias)));
                        }
                        break;
                        case ALIAS_SOURCE_COL:
                        {
                            bComboBox = True;

                            SharedMemory::lock shmLock;
                            const char* name = UNO_AliasMap::GetSourceString(
                                aliasMap->GetAliasSource(group_index, sub_row), true );

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                        }
                        break;
                        case ALIAS_REF_ALIAS_COL:
                        {
                            bComboBox = True;

                            char buf_ref[2] = {0};

                            SharedMemory::lock shmLock;
                            buf_ref[0] = aliasMap->GetReferenceAlias(group_index, sub_row);

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf_ref)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buf_ref)));
                        }
                        break;
                        case ALIAS_DIRECTION_COL:
                        {
                            bComboBox = True;

                            SharedMemory::lock shmLock;
                            bGrayedOut = !!aliasMap->GetReferenceAlias(group_index, sub_row);

                            const char* name = ( bGrayedOut ? "" : UNO_AliasMap::GetDirString(
                                aliasMap->GetAliasDirection(group_index, sub_row) ) );

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                        }
                        break;
                        case ALIAS_SCAN_COL:
                        {
                            bComboBox = True;

                            SharedMemory::lock shmLock;
                            bGrayedOut = !!aliasMap->GetReferenceAlias(group_index, sub_row);

                            const char* name = ( bGrayedOut ? "" : UNO_AliasMap::GetScanDirString(
                                aliasMap->GetAliasScanDirection(group_index, sub_row) ) );

                            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                        }
                        break;
                        default:
                        break;
                    } // switch
                } // not data column
            } // aliasMap
        } // not LastSubRow (else)
    } // not Title (else)

    if(!bHeading && (bGrayedOut || bReadOnly))
    {
        spare_1 |= PS_IS_READ_ONLY;

        // no need to show combo box if readonly
        bComboBox = False;

        Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY | SH_NO_TEXT_EDIT));
    }

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));
    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    if(bComboBox)
    {
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
    }

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

UNO_AliasMap * AliasMapSheet::GetAliasMap()
{
    AliasMapViewData * view = getAliasMapViewData();
    if(view == NULL){return NULL;}

    // alias map sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    return GetAliasMapObject(rootCxt);
}

int AliasMapSheet::GetMaxNumData()
{
    UNO_AliasMap * alias_map = GetAliasMap();
    if(alias_map == NULL) { return 0; }

    int retValue = 0;
    int tmpValue;

    SharedMemory::lock shmLock;
    int group_count = alias_map->GetNumberOfGroups();

    for(int group_index = 0; group_index < group_count; group_index++)
    {
        tmpValue = alias_map->GetGroupNumData(group_index);
        if( tmpValue > retValue) { retValue = tmpValue; }
    }

    //if(retValue == 0 && alias_map->GetNumberOfGroups() == 0) { retValue = 1; }

    return retValue;
}

int AliasMapSheet::GetNumOfDisplayRows()
{
    int numOfGroups = GetNumberOfGroups();

    int sum = 0;

    for(int i = 0; i < numOfGroups; i++)
        sum += ( GetNumRowsInGroup(i) + 1 ); // add 1 for title

    return ( sum > 0 ? sum : 1 );
}

int AliasMapSheet::GetNumOfDisplayCols()
{
    return(ALIAS_SCAN_COL + GetMaxNumData() + 1);
}

Boolean AliasMapSheet::IsReadOnly()
{
    UNO_AliasMap * alias_map = GetAliasMap();
    if(alias_map == NULL) { return True; }

    SharedMemory::lock shmLock;
    return alias_map->IsReadOnly();
}

int AliasMapSheet::GetNumberOfGroups()
{
    UNO_AliasMap * alias_map = GetAliasMap();
    if(alias_map == NULL) { return 0; }

    SharedMemory::lock shmLock;
    return alias_map->GetNumberOfGroups();
}

int AliasMapSheet::GetNumRowsInGroup(int group_index)
{
     UNO_AliasMap * alias_map = GetAliasMap();
    if(alias_map == NULL) { return 0; }

    SharedMemory::lock shmLock;
    return (alias_map->GetNumAliases(group_index) + int(!alias_map->IsReadOnly()) );
}

/** CanAutoAddRow: virtual function that allows the concrete spreadsheet to
 * say whether or not it can automatically add a row.
 */
Boolean AliasMapSheet::CanAutoAddRow(int row, int )
{
    return (row <= NRows()-1);
}

/**
 * paste operation can be done till the first heading row,
 * after it no paste
*/
Boolean AliasMapSheet::CanPasteCell(int row, int col)
{
    if(m_bEnablePaste && IsHeadingRow(row)) { m_bEnablePaste = False; }

    // in other words the cell has to exist
    return  (m_bEnablePaste && row < NRows() && col < NCols());
}

void AliasMapSheet::SelectReallyPastedCells()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        for(int row = fromRow; row < toRow; row++)
        {
            if(IsHeadingRow(row))
            {
                SelectCells(fromRow, fromCol, row, toCol);
                break;
            }
        }
    }
}

// how many categories do we have?
Boolean AliasMapSheet::calculate_internals()
{
    return True;
}

void AliasMapSheet::EntryCellChange(int , int )
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL) { return; }

    AliasMapEditor * ed = (AliasMapEditor*)GetEditor();
    if(ed == NULL) { return; }

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL) { return; }

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);
}

void AliasMapSheet::UpdateDisplay()
{
    bool bSetColWidths = ( GetNumOfDisplayCols() != NCols() );

    SetObject();

    if(bSetColWidths) { SetBestGuessColWidths(); }
}

Boolean AliasMapSheet::IsHeadingRow(int ss_row)
{
    // first row is always title
    if (ss_row == 0) { return True; }

    if(m_adapter)
    {
        CacheCell * cell = m_adapter->GetCell(ss_row, ALIAS_ALIAS_COL);
        if(cell)
        {
            return (cell->GetSpare1() & PS_IS_HEADING);
        }
    }

    int numOfGroups = GetNumberOfGroups();
    int temp_row = 0;

    for(int group_index = 0; group_index < numOfGroups; group_index++)
    {
        if(ss_row == temp_row) { return True; }

        temp_row += (GetNumRowsInGroup(group_index) + 1);
    }

    return False;
}

int AliasMapSheet::SSRowToSubRow(int ss_row, int & group_index)
{
    int numOfGroups = GetNumberOfGroups();
    int tmp_sub_row_first = 1, tmp_sub_row_last = 1;

    for(int index = 0; index < numOfGroups; index++)
    {
        tmp_sub_row_last += GetNumRowsInGroup(index);
        if(tmp_sub_row_first <= ss_row && tmp_sub_row_last > ss_row)
        {
            group_index = index;
            return ss_row - tmp_sub_row_first;
        }
        else if( (tmp_sub_row_first - 1) == ss_row) // title
        {
            group_index = index;
            break;
        }
        tmp_sub_row_first = ++tmp_sub_row_last;
    }

    // not found
    return -1;
}

Boolean AliasMapSheet::IsLastSubRow(int group_index, int sub_row_id)
{
    return ((GetNumRowsInGroup(group_index) - 1) == sub_row_id);
}

const char * AliasMapSheet::getColumnHeading(int ss_col)
{
    return ( (ss_col >= ALIAS_NUM_DATA_COL && ss_col < ALIAS_MAP_MAX_COL) ?
             alias_map_headings[ss_col] : NULL );
}

int AliasMapSheet::GetGroupIDByHeadingRow(int ss_row)
{
    int numOfGroups = GetNumberOfGroups();
    int temp_row = 0;

    for(int group_index = 0; group_index < numOfGroups; group_index++)
    {
        if(ss_row == temp_row) return group_index;

        temp_row += (GetNumRowsInGroup(group_index) + 1);
    }

    return -1;
}

// refresh, clear undo/redo list and unselect
void AliasMapSheet::ResetSheet(Boolean suppressRedraw)
{
    UpdateDisplay();
    FlushContents(suppressRedraw);

    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();

    Unselect();
}

// sbadalya 153094 06-30-2014
bool AliasMapSheet::CanClearData(int groupIndex)
{
    UNO_AliasMap *aliasMap = GetAliasMap();
    if(aliasMap)
    {
        SharedMemory::lock shmLock;
        return aliasMap->ClearActive(groupIndex);
    }

    return false;
}

// sbadalya 153094 06-30-2014
void AliasMapSheet::ClearData()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            return; // we'll not do anything w/ this
        }

        toRow = fromRow;
        toCol = fromCol;
    }

    int groupId = undoList->GetUndoGroupID();
    for(int rr = fromRow; rr <= toRow; ++rr)
    {
        SetCellText(rr, fromCol, "", groupId, "Clear" ,True);
    }

    RedrawAll();
}

Boolean AliasMapSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                        int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;

    if ( m_adapter && (ss_col == ALIAS_NUM_DATA_COL || ss_col == ALIAS_AVAILABLE_COL) &&
         !IsHeadingRow(ss_row) && ss_row > 0 && ss_row < NRows() )
    {
        int group_index = 0;
        int sub_row = SSRowToSubRow(ss_row, group_index);

        if (sub_row == 0)
        {
            toRow = ss_row + GetNumRowsInGroup(group_index) - 1;
            toCol = ss_col;
        }
        else if (sub_row != -1)
        {
            hideit = True;
            obscuringRow = ss_row - sub_row;
            obscuringCol = ss_col;
        }
    }

    return hideit;
}

PSET_CHOICE_STRING * AliasMapSheet::getAliasMapChoice(int ss_row, int ss_col)
{
    if(IsHeadingRow(ss_row) || IsReadOnly()) { return NULL; }

    if(ss_col > ALIAS_SCAN_COL && ss_col < ALIAS_MAP_MAX_COL)
    {
        if (gDATA_STR == NULL)
        {
            gDATA_STR = getDataChoice();
        }

        return gDATA_STR;
    }
    else
    {
        switch(ss_col)
        {
            // these are static through out the life of the tool
            case ALIAS_SOURCE_COL:
                if (gSOURCE_STR == NULL)
                {
                    gSOURCE_STR = getSourceChoice();
                }
                return gSOURCE_STR;
            case ALIAS_DIRECTION_COL:
                if (gDIRECTION_STR == NULL)
                {
                    gDIRECTION_STR = getDirectionChoice();
                }
                return gDIRECTION_STR;
            case ALIAS_SCAN_COL:
                if (gSCAN_STR == NULL)
                {
                    gSCAN_STR = getScanChoice();
                }
                return gSCAN_STR;
            // these are changeable through out the life of the tool
            case ALIAS_REF_ALIAS_COL:
                {
                    DestroyAliasMapChoice(gREF_ALIAS_STR);
                    gREF_ALIAS_STR = getRefAliasChoice(ss_row);
                }
                return gREF_ALIAS_STR;
            default:
                break;
        }
    }

    return NULL;
}

/// caller must release memory when done.
PSET_CHOICE_STRING * AliasMapSheet::getSourceChoice()
{
    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    // remove UNAM_SOURCE_UNDEF from list (-1)
    choices->num_strings = UNAM_SOURCE_LAST - 1; // total num of source options, including options not valid for GUI

    if (choices->num_strings>0)
    {
        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

        int valid_index = 0;
        for(int i = 0; i < choices->num_strings; i++)
        {
            const char * token = UNO_AliasMap::GetSourceString(UNAM_SOURCE(i+1), true);
            if(strcmp(token, "")) // if valid for GUI
            {
                choices->strings[valid_index] = SHStrDup(token);
                valid_index++;
            }
        }

        choices->num_strings = valid_index; // update to use number of valid strings
    }

    return choices;
}

/// caller must release memory when done.
PSET_CHOICE_STRING * AliasMapSheet::getDirectionChoice()
{
    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    // remove UNAM_DIR_UNDEF from list (-1)
    choices->num_strings = UNAM_DIR_LAST - 1;
    if (choices->num_strings>0)
    {
        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

        for(int i = 0; i < choices->num_strings; i++)
        {
            const char * token = UNO_AliasMap::GetDirString(UNAM_DIR(i+1));
            choices->strings[i] = SHStrDup(token);
        }
    }
    return choices;
}

/// caller must release memory when done.
PSET_CHOICE_STRING * AliasMapSheet::getScanChoice()
{
    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    // remove UNAM_SCAN_DIR_UNDEF from list (-1)
    choices->num_strings = UNAM_SCAN_DIR_LAST - 1;
    if (choices->num_strings>0)
    {
        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

        for(int i = 0; i < choices->num_strings; i++)
        {
            const char * token = UNO_AliasMap::GetScanDirString(UNAM_SCAN_DIR(i+1));
            choices->strings[i] = SHStrDup(token);
        }
    }
    return choices;
}

/// caller must release memory when done.
PSET_CHOICE_STRING * AliasMapSheet::getDataChoice()
{
    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    vector<std::string>& aliasMapNames = UNO_AliasMap::GetAliasMapNames();// Data0, Data1, MidBand, Valid
    choices->num_strings = aliasMapNames.size();//4;

    choices->strings = new char *[choices->num_strings+1];
    memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

    for(int i = 0; i < choices->num_strings; i++)
    {
        choices->strings[i] = SHStrDup(aliasMapNames[i].c_str());
    }

    return choices;
}

/// caller must release memory when done.
PSET_CHOICE_STRING * AliasMapSheet::getRefAliasChoice(int ss_row)
{
    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    UNO_AliasMap * alias_map = GetAliasMap();

    if(alias_map == NULL) { return NULL; }

    int group_index = 0;
    int sub_row = SSRowToSubRow(ss_row, group_index);

    SharedMemory::lock shmLock;
    const char * pAliases = alias_map->GetGroupAliases(group_index);

    std::string str;
    // temporary solution (remove UNAM_EMPTY_ALIAS chars)
    if (pAliases)
    {
        str = pAliases;
        str.erase( std::remove( str.begin(), str.end(), UNAM_EMPTY_ALIAS ), str.end() );
    }

    // remove current alias from group
    if(str.size() > 0)
    {
        char alias = alias_map->GetAlias(group_index, sub_row);

        if(alias != '\0')
        {
            str.erase( std::remove( str.begin(), str.end(), alias ), str.end() );
        }
    }

    choices->num_strings = str.size();

    choices->strings = new char *[choices->num_strings+1];
    memset(choices->strings, 0, sizeof(char*)*choices->num_strings+1);

    for(int i = 0; i < choices->num_strings; i++)
    {
        char buf[2] = {0};
        buf[0] = str[i];

        choices->strings[i] = SHStrDup(buf);
    }

    return choices;
}

void AliasMapSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;

            if( !(cell_style->flagsToSet & SH_READ_ONLY) )
            {
                PSET_CHOICE_STRING * choices = getAliasMapChoice(ss_row, ss_col);
                if(choices && choices->num_strings > 0 && choices->strings)
                {
                   style->changeChoiceList((const char**)choices->strings,
                                           choices->num_strings, False);
                }
            } // !READ_ONLY
        } // cell_style
    } // cell
}

void AliasMapSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

Boolean AliasMapSheet::getSelectRegion(int fromRow, int toRow, int& fromGroupIndex, int& toGroupIndex)
{
    fromGroupIndex = -1;
    toGroupIndex = -1;

    if(SSRowToSubRow(fromRow, fromGroupIndex) == -1 || SSRowToSubRow(toRow, toGroupIndex) == -1)
    {
        return false;
    }
    return (fromGroupIndex > -1 && toGroupIndex >= fromGroupIndex);
}

void AliasMapSheet::FlushContents(Boolean suppressRedraw)
{
    zapCache();

    DestroyAliasMapChoice(gSOURCE_STR); gSOURCE_STR = NULL;
    DestroyAliasMapChoice(gDIRECTION_STR); gDIRECTION_STR = NULL;
    DestroyAliasMapChoice(gSCAN_STR); gSCAN_STR = NULL;
    DestroyAliasMapChoice(gDATA_STR); gDATA_STR = NULL;
    DestroyAliasMapChoice(gREF_ALIAS_STR); gREF_ALIAS_STR = NULL;

    if( !suppressRedraw ){RedrawAll();}
}

Boolean AliasMapSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                     Boolean isCellOp, SHUndoEvent * doEvent)
{
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr );
    if ( got == NULL && text && strlen(text) == 0 ) // object string is NULL,
    {
        return True; // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {
        //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, MAX_UNDO_LABEL_LEN + 10);
    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }

    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL || m_adapter == NULL || IsHeadingRow(ss_row)){return True;}

    Boolean bRedraw = False;
    int group_index = 0;
    int sub_row = SSRowToSubRow(ss_row, group_index);

    if(ss_col == ALIAS_NUM_DATA_COL)
    {
        SharedMemory::lock shmLock;

        bool bCut = false;

        // are we changing
        if(text && *text != '\0')
        {
            aliasMap->SetGroupNumData(group_index, text);
        }
        // else we're cutting group
        else
        {
            // we should never use the default ss entry undo for cut
            if (doEvent) 
            {
                doEvent->SetDone(True);
            }

            bCut = aliasMap->RemoveGroup(group_index);

            // no undo operation
            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
        }

        UpdateDisplay();
        FlushContents();
        if(bCut) { ScrollVertically(0); }
    }
    else if(ss_col == ALIAS_ALIAS_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_alias_rows = aliasMap->GetNumAliases(group_index);
        Boolean isNewRow = (sub_row >= num_alias_rows);

        EV_String * undoData = serialize(ss_row, group_index);

        // are we adding or changing?
        if(text && *text != '\0')
        {
            if(strlen(text) > 1)
            {
                AlertStatus("Alias can accept only one character.");
            }
            else
            {
                if(isNewRow)
                {
                    InsertRows(1, ss_row, False, -1, NULL, True);
                    insertRows(ss_row, ss_row+1);
                }
    
                if(!aliasMap->SetAlias(group_index, sub_row, text[0]))
                {
                    if(isNewRow)
                    {
                        deleteRows(ss_row, ss_row+1);
                        DeleteRows(1, ss_row, False, -1, NULL, True);
                    }
                }
                else 
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, group_index,
                                                       sub_row, undoData, groupId, label));
                    undoData = NULL;

                    UpdateDisplay();
                    FlushContents();
                }
            }
        }
        // else we're cutting this...
        else
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            //  have serialize encode it.
            Boolean bInsertToRecover = (sub_row == (num_alias_rows-1))? False: True;
            if(!aliasMap->RemoveAliasRow(group_index, sub_row)) 
            {
                if(safe_got)
                {
                    EV_String msg;
                    msg.sprintf("Failed to remove \"%s\" from the Group.", safe_got);
                    UpdateStatus(msg.getSafeString());
                }
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
                                                   this, group_index, sub_row, undoData, groupId, label));
                undoData = NULL;

                DeleteRows(1, ss_row, False, -1, NULL, True);

                UpdateDisplay();
                FlushContents();
            }
        }

        // we didn't do anything... don't add an undo then
        if(undoData)
        {
            delete undoData;
            undoData = NULL;
        }

        psetToolApp->SetWatchCursor(False);
    }
    else if(ss_col == ALIAS_SOURCE_COL)
    {
        SharedMemory::lock shmLock;
        char alias = aliasMap->GetAlias(group_index, sub_row);

        if(alias != 0)
        {
            bRedraw = aliasMap->SetAliasSource(alias, text, true);
        }
    }
    else if(ss_col == ALIAS_REF_ALIAS_COL)
    {
        if (text)
        {
            int len = strlen(text);
            if(len > 1)
            {
                AlertStatus("Ref Alias can accept only one character.");
            }
            else
            {
                char ref_alias = ( len ? text[0] : 0 );

                SharedMemory::lock shmLock;
                bRedraw = aliasMap->SetReferenceAlias(group_index, sub_row, ref_alias);

                if(bRedraw)
                {
                    m_adapter->ZapRow(ss_row, ALIAS_DIRECTION_COL, NCols() - 1);
                    RedrawCells(ss_row, ALIAS_DIRECTION_COL, ss_row, NCols() - 1);
                }
            }
        }
    }
    else if(ss_col == ALIAS_DIRECTION_COL)
    {
        SharedMemory::lock shmLock;
        char alias = aliasMap->GetAlias(group_index, sub_row);

        if(alias != 0)
        {
            bRedraw = aliasMap->SetAliasDirection(alias, text);
        }
    }
    else if(ss_col == ALIAS_SCAN_COL)
    {
        SharedMemory::lock shmLock;
        char alias = aliasMap->GetAlias(group_index, sub_row);

        if(alias != 0)
        {
            bRedraw = aliasMap->SetAliasScanDirection(alias, text);
        }
    }
    else if(ss_col > ALIAS_SCAN_COL && ss_col < ALIAS_MAP_MAX_COL) // Data1..Data8
    {
        bool bCut = !(text && *text != '\0');

        // sbadalya 153094 06-30-2014
        if(!bCut || CanClearData(group_index))
        {
            EV_String * undoData = NULL;
            if(bCut)
            {
                if (doEvent)
                {
                    doEvent->SetDone(True);
                }

                m_bSerializeData = true;
                undoData = serialize(ss_row, group_index);
                m_bSerializeData = false;
            }

            int index = ss_col - (ALIAS_SCAN_COL + 1);

            SharedMemory::lock shmLock;
            int data = aliasMap->GetAliasData(group_index, sub_row);
            int prevData = data;
            bRedraw = aliasMap->PackData(data, index + 1, text, group_index, sub_row);
            if(bRedraw)
            {
                bRedraw = aliasMap->SetAliasData(group_index, sub_row, data);

                if( bRedraw && ( prevData != data && (prevData == -1 || data == -1) ) )
                {
                    m_adapter->ZapRow(ss_row, ALIAS_SCAN_COL + 1, NCols() - 1);
                    RedrawCells(ss_row, ALIAS_SCAN_COL + 1, ss_row, NCols() - 1);
                }

                if(bCut)
                {
                    // sbadalya 153094 06-30-2014
                    strcpy(label, "Clear");

                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, group_index,
                                                       sub_row, undoData, groupId, label));
                    undoData = NULL;
                }
            }

            // we didn't do anything... don't add an undo then
            if(undoData)
            {
                delete undoData;
                undoData = NULL;
            }
        } // !bCut || CanClearData
    }

    if(bRedraw)
    {
        // update cell
        m_adapter->ZapCell(ss_row, ss_col);
        RedrawCell(ss_row, ss_col);

        // Always update 'Available' column
        // BSB. Should be changed to:
        // m_adapter->ZapColl(ALIAS_AVAILABLE_COL); 
        // RedrawCells(1, ALIAS_AVAILABLE_COL, NRows() -1, ALIAS_AVAILABLE_COL); 
        UpdateDisplay();
        FlushContents();
    }

    return True;
}

void AliasMapSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void AliasMapSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

PSetXMLEvtHandler * AliasMapSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new AliasMapXmlParser(this);
}

EV_String * AliasMapSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0){ return rtval;}

    AliasMapViewData * view = getAliasMapViewData();
    if(view == NULL){return(rtval);}

    AliasMapRowContext *amapRowCxt = (AliasMapRowContext*)getRowContext(0);
    UNO_AliasMap * aliasMap = GetAliasMapObject(amapRowCxt);
    if(aliasMap == NULL) {return(rtval);}

    int num_amap_groups = aliasMap->GetNumberOfGroups();
    int group_index;
    int sub_row = SSRowToSubRow(ss_row, group_index);
    if(sub_row == -1 || group_index != main_row) {return(rtval);}
    int num_aliases = aliasMap->GetNumAliases(main_row);

    const char alias = ( main_row >= num_amap_groups || sub_row >= num_aliases) ?
        0 : aliasMap->GetAlias(main_row, sub_row);

    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n";

    if(!m_bSerializeData)
    {
        //if(alias != 0)
        {
            output += "<Alias>";
            sprintf(buff, "%c", alias);
            output += buff;
            output += "</Alias>\n";
        }
        const char * pSource = UNO_AliasMap::GetSourceString(aliasMap->GetAliasSource(main_row, sub_row), true);
        if(pSource && *pSource != '\0')
        {
            output += "<Source>";
            output += pSource;
            output += "</Source>\n";
        }
        const char refAlias = aliasMap->GetReferenceAlias(main_row, sub_row);
        if(refAlias != 0)
        {
            output += "<RefAlias>";
            sprintf(buff, "%c", refAlias);
            output += buff;
            output += "</RefAlias>\n";
        }
        const char * pDirection = UNO_AliasMap::GetDirString(aliasMap->GetAliasDirection(main_row, sub_row));
        if(pDirection && *pDirection != '\0')
        {
            output += "<Direction>";
            output += pDirection;
            output += "</Direction>\n";
        }
        const char * pScan = UNO_AliasMap::GetScanDirString(aliasMap->GetAliasScanDirection(main_row, sub_row));
        if(pScan && *pScan != '\0')
        {
            output += "<Scan>";
            output += pScan;
            output += "</Scan>\n";
        }
    }
    // Data 1 ... Data 8
    {
        output += "<Data>";
        sprintf(buff, "%d", aliasMap->GetAliasData(main_row, sub_row));
        output += buff;
        output += "</Data>\n";
    }

    output += "</MainRow>\n";
    return(rtval);
}

void AliasMapSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL){return;}

    SharedMemory::lock shmLock;
    bool succeeded = true;

    int group_index = -1;
    int sub_row = SSRowToSubRow(fromRow, group_index);

    if(sub_row == -1 || group_index == -1) { return; }

    psetToolApp->SetWatchCursor(True);

    if(atEnd) sub_row++;

    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = aliasMap->AddAlias(group_index, UNAM_EMPTY_ALIAS, -1, UNAM_DIR_UNDEF, UNAM_SOURCE_PAT, sub_row);
    }

    psetToolApp->SetWatchCursor(False);
}

void AliasMapSheet::deleteRows(int fromRow, int toRow)
{
    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL){return;}

    SharedMemory::lock shmLock;
    bool succeeded = true;

    toRow--;

    psetToolApp->SetWatchCursor(True);

    for(int rr = toRow; rr >= fromRow; rr--)
    {
        int group_index = -1;
        int sub_row = SSRowToSubRow(rr, group_index);

        if(sub_row == -1 || group_index == -1) { continue; }

        aliasMap->RemoveAliasRow(group_index, sub_row);
    }

    psetToolApp->SetWatchCursor(False);
}

void AliasMapSheet::InsertSubRow(int group_index, int alias_index)
{
    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL){return;}

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "AliasMapSheet::InsertSubRow(%d, alias_index)", group_index);   
    aliasMap->AddAlias(group_index, UNAM_EMPTY_ALIAS, -1, UNAM_DIR_UNDEF, UNAM_SOURCE_PAT, alias_index);
}

void AliasMapSheet::SetData(int ss_row, int data)
{
    int group_index = 0;
    int sub_row = SSRowToSubRow(ss_row, group_index);
    if(sub_row == -1) { return; }

    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL || m_adapter == NULL) { return; }

    if(aliasMap->SetAliasData(group_index, sub_row, data))
    {
        m_adapter->ZapRow(ss_row, ALIAS_SCAN_COL + 1, NCols() - 1);
        RedrawCells(ss_row, ALIAS_SCAN_COL + 1, ss_row, NCols() - 1);
    }
}

/// \todo SyncRefSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo SyncRefSheet::PostBGMenu for now, menus only work on individual columns
void AliasMapSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

    m_curRowSel =  m_curColSel = -1;

    if((mouse_row >= 0 || mouse_col >= 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;
                }
            }
        }
        else if (IsHeadingRow(mouse_row))
        {
            m_curRowSel = mouse_row;
            m_curColSel = mouse_col;
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
            }
        }
        else
        {
            // EntryCell(fromRow, fromCol); already done in the else if above
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
             }
        }

        // for now until we get a final answer, the column must match
        if(fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToAliasMapMenu(mouse_row, mouse_col);

        if(menu_to_use != MULTIMENU_DEFAULT)
        {
            if(menu_to_use == AMAP_GROUPS_MENU || IsHeadingRow(menu_to_use))
            {
                setupGroupsMenus(mouse_row, mouse_col);
            }
            else
            {
                setupMenus(mouse_row, mouse_col, menu_to_use);
            }
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

int AliasMapSheet::columnToAliasMapMenu(int ss_row, int ss_col)
{
    if(ss_col == ALIAS_NUM_DATA_COL || IsHeadingRow(ss_row))
    {
        return AMAP_GROUPS_MENU;
    }
    else if(ss_col == ALIAS_ALIAS_COL)
    {
        return AMAP_ALIAS_MENU;
    }
    else if(ss_col == ALIAS_SOURCE_COL)
    {
        return AMAP_SOURCE_MENU;
    }
    else if(ss_col == ALIAS_REF_ALIAS_COL)
    {
        return AMAP_REFALIAS_MENU;
    }
    else if(ss_col == ALIAS_DIRECTION_COL)
    {
        return AMAP_DIRECTION_MENU;
    }
    else if(ss_col == ALIAS_SCAN_COL)
    {
        return AMAP_SCAN_MENU;
    }
    else if(ss_col > ALIAS_SCAN_COL && ss_col < NCols())
    {
        return AMAP_DATA_MENU;
    }

    return MULTIMENU_DEFAULT;
}

/**
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmTITLE  ); // 0 Group Operations
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 2 Cut
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 3 Copy
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 4 Paste
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 6 Insert
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 7 Append
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 8 Delete
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 10 Freeze
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 12 Help...
*/
void AliasMapSheet::do_groups_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    AliasMapSheet *page = ( AliasMapSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if(page->m_curRowSel == -1 && page->m_curColSel == -1)
    {
        if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
        {
            if(!page->EntryCell(ss_row, ss_col))
            {
                page->UpdateStatus("No cell is selected.");
                return;
            }
        }
    }
    else
    {
        ss_col = page->m_curColSel;
    }

    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;
        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 6: // Insert a group
            page->InsertGroups();
            break;
        case 7: // Append a group
            page->AppendGroups();
            break;
        case 8: // Delete a group
            //page->DeleteGroups();
            // BSB. Temp solution
            EV_MessageBox( main_window, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                           "There is no undo for delete of group functionality.\nDo you want to continue?",
                           delete_groups_ok_cb, NULL);
            break;

        case 10: // Freeze
            page->Freeze(ss_col);
            break;

        case 12: // Help...
            page->showParameterHelpDlg(ss_col);
            break;
    }
}

/**
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmTITLE  ); // 0 Group Operations
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 2 Cut
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 3 Copy
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 4 Paste
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 6 Insert
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 7 Append
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 8 Delete
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 10 Freeze
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmSEPARATOR );
*    menu_control->add_menu_entry( AMAP_GROUPS_MENU, XmPUSHBUTTON ); // 12 Help...
*/
void AliasMapSheet::setupGroupsMenus(int ss_row, int ss_col)
{
    int menu = AMAP_GROUPS_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete
    m_popup_menu->disable_menu_entry(menu,9); // sep
    m_popup_menu->disable_menu_entry(menu,10); // Freeze
    m_popup_menu->disable_menu_entry(menu,11); // sep
    m_popup_menu->disable_menu_entry(menu,12); // Help...

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep
    m_popup_menu->enable_menu_entry(menu,10); // Freeze
    m_popup_menu->enable_menu_entry(menu,11); // sep
    m_popup_menu->enable_menu_entry(menu,12); // Help...

    if(IsHeadingRow(ss_row)) // title
    {
        m_popup_menu->show_menu_entry(menu, 11); // sep
        m_popup_menu->show_menu_entry(menu, 12); // Help...
    }
    else
    {
        m_popup_menu->hide_menu_entry(menu, 11); // sep
        m_popup_menu->hide_menu_entry(menu, 12); // Help...
    }

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "AliasMapSheet::setupGroupsMenus got spare1 %0X", spare1);

    bool bEmpty = !!(spare1 & PS_IS_EMPTY);
    bool bHeading = IsHeadingRow(ss_row);
    bool bReadOnly = !!(spare1 & PS_IS_READ_ONLY);

    m_popup_menu->enable_menu_entry(menu,6); // Insert
    m_popup_menu->enable_menu_entry(menu,7); // Append

    if(GetNumberOfGroups() > 0)
    {
        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }

    if(!bHeading ||
       (HasSelection() == SH_COL_SELECTION && ss_col == ALIAS_NUM_DATA_COL))
    {
        if(!bEmpty)
        {
            if(!bReadOnly)
            {
                m_popup_menu->enable_menu_entry(menu,2); // Cut
            }

            m_popup_menu->enable_menu_entry(menu,3); // Copy
        }

        if(!bReadOnly)
        {
            m_popup_menu->enable_menu_entry(menu,4); // Paste
        }
    }
}

void AliasMapSheet::setupMenus(int ss_row, int ss_col, int menu)
{
    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep

    if(menu == AMAP_ALIAS_MENU)
    {
        m_popup_menu->disable_menu_entry(menu,6); // Insert
        m_popup_menu->disable_menu_entry(menu,7); // Append
        m_popup_menu->disable_menu_entry(menu,8); // Delete
        m_popup_menu->disable_menu_entry(menu,9); // sep
        m_popup_menu->disable_menu_entry(menu,10); // Freeze
    }
    else
    {
        m_popup_menu->disable_menu_entry(menu,6); // Freeze
    }

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    if(menu == AMAP_ALIAS_MENU)
    {
        m_popup_menu->enable_menu_entry(menu,9); // sep
        m_popup_menu->enable_menu_entry(menu,10); // Freeze
    }
    else
    {
        m_popup_menu->enable_menu_entry(menu,6); // Freeze
    }

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for alias Append
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "AliasMapSheet::setupMenus got spare1 %0X", spare1);

    bool bEmpty = !!(spare1 & PS_IS_EMPTY);
    bool bHeading = IsHeadingRow(ss_row);
    bool bReadOnly = !!(spare1 & PS_IS_READ_ONLY);

    if(!bEmpty)
    {
        if(!bReadOnly)
        {
            // sbadalya 153094 06-30-2014
            if(ss_col > ALIAS_SCAN_COL && ss_col < ALIAS_MAP_MAX_COL) // Data1..Data8
            {
                int groupIndex = 0;
                SSRowToSubRow(ss_row, groupIndex);

                if(CanClearData(groupIndex))
                {
                    m_popup_menu->enable_menu_entry(menu,2); // Clear
                }
            }
            else
            {
                m_popup_menu->enable_menu_entry(menu,2); // Cut
            }
        }

        m_popup_menu->enable_menu_entry(menu,3); // Copy
    }

    if(!bReadOnly)
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }

    if(spare1 & PS_IS_MAIN_ROW) // AMAP_ALIAS_MENU
    {
        if(!bEmpty)
        {
            m_popup_menu->enable_menu_entry(menu,6); // Insert

            // 150074 10-11-2013 BSB
            int group_index = -1;
            int sub_row = SSRowToSubRow(ss_row, group_index);
            if(sub_row != -1 && group_index != -1 && sub_row < GetNumRowsInGroup(group_index) - 2) // with magic_row: -2
            {
                m_popup_menu->enable_menu_entry(menu,7); // Append
            }
        }

        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }
}

void AliasMapSheet::InsertGroups()
{
    if(m_curRowSel != -1)
    {
        UNO_AliasMap * aliasMap = GetAliasMap();
        if(aliasMap)
        {
            InsertRows(2, m_curRowSel, False, -1, NULL,True);

            SharedMemory::lock shmLock;
            int groupID = GetGroupIDByHeadingRow(m_curRowSel);
            int new_group_index = aliasMap->AddGroup(groupID == -1 ? 0 : groupID);
            aliasMap->SetGroupNumData(new_group_index, 1);

            ResetSheet();
        }

        return;
    }

    bool bNoGroups = false;

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }

        // if only heading is selected
        if(IsHeadingRow(fromRow))
        {
            bNoGroups = ( GetNumberOfGroups() < 1 );
            fromRow = bNoGroups ? fromRow : fromRow+1;
        }

        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (bNoGroups || getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;

            int num_rows = bNoGroups ? 1 : (toMainRow - fromMainRow);
            InsertRows(num_rows * 2, fromRow, False,-1, NULL,True);

            insertGroups(fromRow, fromRow + num_rows, bNoGroups);

            ResetSheet();
        }
    }
}

void AliasMapSheet::insertGroups(int fromRow, int toRow, Boolean atEnd)
{
    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL){return;}

    SharedMemory::lock shmLock;

    int am_index = -1;

    if(SSRowToSubRow(fromRow, am_index) == -1 || am_index == -1)
    {
        return;
    }
    if(atEnd) am_index++;

    int new_group_index;

    for(int rr = fromRow; rr < toRow; rr++)
    {
        new_group_index = aliasMap->AddGroup(am_index);
        aliasMap->SetGroupNumData(new_group_index, 1);
    }

    psetToolApp->SetWatchCursor(False);
}

void AliasMapSheet::AppendGroups()
{
    if(m_curRowSel != -1)
    {
        UNO_AliasMap * aliasMap = GetAliasMap();
        if(aliasMap)
        {
            InsertRows(2, m_curRowSel, False, -1, NULL,True);

            SharedMemory::lock shmLock;
            int groupID = GetGroupIDByHeadingRow(m_curRowSel) + 1;
            int new_group_index = aliasMap->AddGroup(groupID);
            aliasMap->SetGroupNumData(new_group_index, 1);

            ResetSheet();
        }

        return;
    }

    bool bNoGroups = false;

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }

        // if only heading is selected
        if(IsHeadingRow(fromRow))
        {
            bNoGroups = ( GetNumberOfGroups() < 1 );
            fromRow = bNoGroups ? fromRow : fromRow+1;
        }

        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if(bNoGroups || getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = bNoGroups ? 1 : (toMainRow - fromMainRow);
            InsertRows(num_rows * 2, fromRow, False,-1, NULL,True);

            insertGroups(fromRow, fromRow + num_rows, True);

            ResetSheet();
        }
    }
}

void AliasMapSheet::deleteGroups(int fromRow, int toRow)
{
    UNO_AliasMap * aliasMap = GetAliasMap();
    if(aliasMap == NULL){return;}

    SharedMemory::lock shmLock;

    int am_index = -1;
    if(SSRowToSubRow(fromRow, am_index) == -1 || am_index == -1)
    {
         return;
    }

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow; rr++)
    {
        aliasMap->RemoveGroup(am_index);
    }

    psetToolApp->SetWatchCursor(False);
}

void AliasMapSheet::DeleteGroups()
{
    if(m_curRowSel != -1)
    {
        UNO_AliasMap * aliasMap = GetAliasMap();
        if(aliasMap)
        {
            SharedMemory::lock shmLock;
            int groupID = GetGroupIDByHeadingRow(m_curRowSel);
            if(groupID != -1)
            {
                aliasMap->RemoveGroup(groupID);

                ScrollVertically(0);
                ResetSheet();
            }
        }

        return;
    }

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }

        // if only heading is selected
        if(IsHeadingRow(fromRow))
        {
            fromRow++;
        }

        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;

            deleteGroups(fromRow, fromRow + num_rows);

            ScrollVertically(0);
            ResetSheet();
        }
    }
}

/**
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmTITLE  ); // 0 Alias Operations
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmPUSHBUTTON ); // 8 Delete
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( AMAP_ALIAS_MENU, XmSEPARATOR ); // 10 Freeze
*/
void AliasMapSheet::do_alias_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    AliasMapSheet *page = ( AliasMapSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0;
    if(!page->EntryCell(ss_row, ss_col))
    {
        page->UpdateStatus("No cell is selected.");
        return;
    }

    if(page) page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;
        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 6: // Insert a row
            page->InsertAliasRow();
            break;
        case 7: // Append a row
            page->AppendAliasRow();
            break;
        case 8: // Delete a row
            page->DeleteAliasRow();
            break;

        case 10: // Freeze
            page->Freeze();
            break;
    }
}

void AliasMapSheet::InsertAliasRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }

        toRow = fromRow;
        toCol = fromCol;
    }

    toRow++;

    if(toRow > fromRow)
    {
        InsertRows(toRow - fromRow, fromRow, False, -1, NULL,True);
        ProcessInsertRows(toRow-fromRow, fromRow);

        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();

        Unselect();
    }
}

void AliasMapSheet::AppendAliasRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    int nRowsToProcess = toRow - fromRow;
    if(nRowsToProcess > 0)
    {
        InsertRows(nRowsToProcess, NRows()-1, False, -1, NULL,True);
        insertRows(fromRow, fromRow+nRowsToProcess, True);

        ResetSheet();
    }
}

void AliasMapSheet::DeleteAliasRow()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        DeleteRows(toRow - fromRow, fromRow, False,-1, NULL, True);
        ProcessDeleteRows(toRow - fromRow, fromRow);

        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();

        Unselect();
    }
}

/**
*     menu_control->add_menu_entry( AMAP_..._MENU, XmTITLE  ); // 0 AliasMap Control Operations
*     menu_control->add_menu_entry( AMAP_..._MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( AMAP_..._MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( AMAP_..._MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( AMAP_..._MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( AMAP_..._MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( AMAP_..._MENU, XmSEPARATOR ); // 6 Freeze
*/
void AliasMapSheet::do_amap_cnt_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    AliasMapSheet *page = ( AliasMapSheet *)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0;
    if(!page->EntryCell(ss_row, ss_col))
    {
        page->UpdateStatus("No cell is selected.");
        return;
    }

    if(page) page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // cut Entry Cell
            // sbadalya 153094 06-30-2014
            if(ss_col > ALIAS_SCAN_COL && ss_col < ALIAS_MAP_MAX_COL) // Data1..Data8
            {
                 page->ClearData();
            }
            else
            {
                XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
                edit_cut_cb(NULL, NULL, NULL);
            }
            break;
        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;
        case 4: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 6: // Freeze
            page->Freeze();
            break;
    }
}

void AliasMapSheet::AbortDialogs()
{
    if(m_ParameterCommentDlg)
    {
        XtUnmanageChild(m_ParameterCommentDlg);
    }
}

void AliasMapSheet::DisableDialogs(Boolean enable)
{
    if(m_ParameterCommentDlg)
    {
        //Widget wid = XmSelectionBoxGetChild ( m_ParameterCommentDlg, XmDIALOG_OK_BUTTON );
        //if(wid && XtIsManaged(wid))
        //{
        //    XtSetSensitive(wid, enable);
        //}
    }
}

void AliasMapSheet::showParameterHelpDlg(int ss_col)
{
    extern void dlg_hide_cb( Widget, XtPointer client_data, XtPointer );

    static Widget text = NULL, createShell = NULL;

    if(ss_col > ALIAS_MAP_MAX_COL || ss_col < 0) { return; }

    if(m_ParameterCommentDlg == NULL)
    {
        Widget okButton;
        Cardinal ac = 0;
        Arg args[256];

        ac = 0;
        XtSetArg(args[ac], XmNsensitive, True); ac++;
        XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
        XtSetArg(args[ac], XmNminWidth, 500); ac++;
        XtSetArg(args[ac], XmNminHeight, 340); ac++;
        createShell = XtCreatePopupShell("parameterHelpShell",
                                         xmDialogShellWidgetClass,
                                         main_window, args, ac);

        XtSetArg(args[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL); ac++;
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNdefaultPosition, True); ac++;
        XtSetArg(args[ac], XmNautoUnmanage, False); ac++;
        XtSetArg(args[ac], XmNchildPlacement, XmPLACE_BELOW_SELECTION); ac++;
        XtSetArg(args[ac], XmNuserData, 0); ac++;

        m_ParameterCommentDlg = XmCreateForm(createShell,(String)"parameterHelpForm",args, ac);

        ac = 0;
        XmString btn_txt = XmStringCreateLocalized((char*)"OK");
        XtSetArg(args[ac], XmNlabelString, btn_txt); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftOffset, 220); ac++;
        XtSetArg(args[ac], XmNrightOffset, 220); ac++;
        okButton = XmCreatePushButton(m_ParameterCommentDlg, (char*)"parameterHelpOKButton", args, ac);
        XmStringFree(btn_txt);
        XtAddCallback(okButton, XmNactivateCallback, dlg_hide_cb, (XtPointer)m_ParameterCommentDlg);

        ac = 0;
        XtSetArg(args[ac], XmNeditMode, XmMULTI_LINE_EDIT); ac++;
        XtSetArg(args[ac], XmNwordWrap, True); ac++;
        XtSetArg(args[ac], XmNcursorPositionVisible, False); ac++;
        XtSetArg(args[ac], XmNautoShowCursorPosition, False); ac++;
        XtSetArg(args[ac], XmNtraversalOn, False); ac++;
        XtSetArg(args[ac], XmNeditable, False); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNbottomWidget, okButton); ac++;
        text = XmCreateText (m_ParameterCommentDlg, (char*)"parameterHelpText", args, ac);

        XtManageChild (text);
        XtManageChild (okButton);
    }

    if(createShell)
    {
        std::string title = std::string("Help: ") + (ss_col > ALIAS_SCAN_COL ? "Data" : GetCellText(0, ss_col));
        XtVaSetValues(createShell, XmNtitle, title.c_str(), NULL );
    }

    if(text)
    {
        UNAM_PARAM_TYPE type = (ss_col > ALIAS_SCAN_COL ?
                                UNAM_PARAM_TYPE_DATA : UNAM_PARAM_TYPE(ss_col + 1));
        //XtVaSetValues(text, XmNvalue, UNO_AliasMap::GetParameterHelpInfo(type), NULL );
        XmTextSetString( text, (char*)UNO_AliasMap::GetParameterHelpInfo(type) );
    }

    XtManageChild(m_ParameterCommentDlg);
}
//******************************************************************************
//
//     AliasMapXmlParser
//
//******************************************************************************

AliasMapXmlParser::AliasMapXmlParser(AliasMapSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_alias_string(NULL)
{
}

AliasMapXmlParser::~AliasMapXmlParser()
{
    _sheet = NULL;
    if(m_alias_string)
    {
        delete [] m_alias_string;
        m_alias_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void AliasMapXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    static unsigned int m_status = 0;

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )  
    {   
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "Alias" ) ==  0 )  
    {
        if(m_alias_string)
        {
            delete [] m_alias_string;
            m_alias_string = NULL;
        }
    }    
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if (m_element.compare("Source") == 0)
    {
    }
    else if (m_element.compare("RefAlias") == 0)
    {
    }
    else if (m_element.compare("Direction") == 0)
    {
    }
    else if (m_element.compare("Scan") == 0)
    {
    }
    else if (m_element.compare("Data") == 0)
    {
    }
}

/**  
    @param name  element tag name
 */
void AliasMapXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";

        // prepare for the next main row
        AliasMapSheet * amsheet = (AliasMapSheet*)_sheet;
        if (m_mode == 1) amsheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "Alias" ) ==  0 )  
    {
        if(m_alias_string == NULL)
        {
            AliasMapSheet * amsheet = (AliasMapSheet*)_sheet;

            amsheet->SetCellText(m_sheet_row, ALIAS_ALIAS_COL, "", m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);
        }
        nextElement = "MainRow";
    }
    else if (m_element.compare("Source") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("RefAlias") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("Direction") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("Scan") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("Data") == 0)
    {
        nextElement = "MainRow";
    }

    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void AliasMapXmlParser::OnCharacterData(const XML_Char* data, int len)
{
    int nn = 0;
    char *tbuff = new char[len+1];
    for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
    strncpy (tbuff, data, len); // capture the data

    removeWhiteSpace (tbuff); // remove what we dont need ...

    if (strlen (tbuff) == 0 )
    {
        delete [] tbuff;
        return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(tbuff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "Alias" ) ==  0 )  
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        if(m_alias_string)
        {
            delete [] m_alias_string;
            m_alias_string = NULL;
        }
        m_alias_string = SHStrDup(tbuff);

        amSheet->SetCellText(m_sheet_row, ALIAS_ALIAS_COL, tbuff, m_group_id, m_label);
        psetToolApp->SetWatchCursor(True);

        // reset the entry cell incase SetCellText changes the row numbers
        amSheet->ChangeEntryCell(m_sheet_row, ALIAS_ALIAS_COL);// reset to the currently active cell
    }
    else if (m_element.compare("Source") == 0)
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        amSheet->SetCellText(m_sheet_row, ALIAS_SOURCE_COL, tbuff, m_group_id, m_label);
    }
    else if (m_element.compare("RefAlias") == 0)
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        amSheet->SetCellText(m_sheet_row, ALIAS_REF_ALIAS_COL, tbuff, m_group_id, m_label);
    }
    else if (m_element.compare("Direction") == 0)
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        amSheet->SetCellText(m_sheet_row, ALIAS_DIRECTION_COL, tbuff, m_group_id, m_label);
    }
    else if (m_element.compare("Scan") == 0)
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        amSheet->SetCellText(m_sheet_row, ALIAS_SCAN_COL, tbuff, m_group_id, m_label);
    }
    else if (m_element.compare("Data") == 0)
    {
        AliasMapSheet* amSheet = (AliasMapSheet*)_sheet;
        amSheet->SetData(m_sheet_row, atoi(tbuff));
    }

    delete [] tbuff;
    tbuff = NULL;
}

