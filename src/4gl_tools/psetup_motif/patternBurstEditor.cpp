////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>

#ifndef _PSETUP_TOOL_HXX
    #include "psetup.hxx"
#endif

const char *BURST_TITLE = "PatternBurst";

const int BURST_ROW_NUM_COL = 0;
const int BURST_PATTERN_COL = BURST_ROW_NUM_COL + 1;
const int BURST_ACTION_COL = BURST_PATTERN_COL + 1;
const int BURST_EXEC_ROW_COL = BURST_ACTION_COL + 1;
const int BURST_START_COL = BURST_EXEC_ROW_COL + 1;
const int BURST_END_COL = BURST_START_COL + 1;
const int BURST_GRAPHICAL_COL = BURST_END_COL + 1;

const int BURST_NUM_COLUMNS = BURST_GRAPHICAL_COL + 1;

const int BURST_ROW_NUM_MENU = 0;
const int BURST_ACTION_MENU = BURST_ROW_NUM_MENU + 1;
const int BURST_LABEL_MENU = BURST_ACTION_MENU + 1;
const int BURST_PATTERN_MENU = BURST_LABEL_MENU + 1;
// Actions-> ...
const int BURST_ACTION_SUB_MENU = BURST_PATTERN_MENU + 1;
const int BURST_GRAPHICS_MENU = BURST_ACTION_SUB_MENU + 1;

const char * burst_headings[] =
{
    "#", "Pattern", "Action", "Execute Row", "Start Label", "End Label", ""
};

#define ACTION_STATES_CNT 6
static const char *Action_States[ACTION_STATES_CNT] =
{
    "Start", "Continue", "End", "Execute", "Bypass", "Ref"
};

const int CHAR_ENGINE_NUM_COLUMNS = 4;
const int CHAR_ENGINE_NUM_ROWS = 2;

const int CHAR_ENGINE_MENU = 0;

const int BURST_DEFAULT_FREEZE_COL = 1;

const int BURST_SHEET_SIDE = 0;
const int CHAR_ENGINE_SIDE = 1;

const int DEFAULT_BURST_PERCENTAGE = 80;

const int MIN_CE_WIDTH = 60;

EW_Editor * burstBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget) toolkit_data;
    // allows the BurstEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if(parent && context && context->m_editor_type == EW_PATTERN_BURST_EDITOR && molo && gcm)
    {         
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {
            return(NULL);
        }

        EW_MenubarManager * menuManager = appTool->GetMenubarManager();
        if(menuManager == NULL){
            return(NULL);
        }

        BurstEditor * ed = new BurstEditor(molo,parent, context, gcm);

        BurstSheet * sheet = ed->GetSheet();
        if(sheet)
        {
            sheet->SetUndoList(appTool->GetUndoList());
            sheet->UpdateDisplay();
            sheet->FlushContents();
        }

        CharEngineSheet * charEngineSheet = ed->GetCharEngineSheet();
        if(charEngineSheet)
        {
            charEngineSheet->SetUndoList(appTool->GetUndoList());
            charEngineSheet->UpdateDisplay();
            charEngineSheet->FlushContents();
        }

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager = appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        return(ed);    
    }

    return(NULL);
}

BurstViewData::BurstViewData(PSetupToolApp *app)
: EditorViewData(app), m_current_context(NULL), 
    m_charEngineSheet_vsb(0), m_charEngineSheet_hsb(0), m_charEngineSheet_entry_row(-1), 
    m_charEngineSheet_entry_col(-1), m_charEngineSheet_row_heights(NULL),
    m_charEngineSheet_col_widths(NULL), m_sash_position(DEFAULT_BURST_PERCENTAGE)
{
    m_num_sheet_rows = m_num_charEngineSheet_rows = 1;
    m_num_sheet_cols = BURST_NUM_COLUMNS;
    m_num_charEngineSheet_cols = CHAR_ENGINE_NUM_COLUMNS;
}

BurstViewData::~BurstViewData()
{
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
}

void  BurstViewData::clearView()
{
    m_sash_position = DEFAULT_BURST_PERCENTAGE;

    // scrollbar settings
    m_charEngineSheet_vsb = m_charEngineSheet_hsb = 0;

    m_num_sheet_rows = m_num_charEngineSheet_rows = 1;
    m_num_sheet_cols = BURST_NUM_COLUMNS;
    m_num_charEngineSheet_cols = CHAR_ENGINE_NUM_COLUMNS;

    // entry cell settings
    m_charEngineSheet_entry_row = m_charEngineSheet_entry_col = -1;

    if (m_charEngineSheet_row_heights)
    {
        delete [] m_charEngineSheet_row_heights;
        m_charEngineSheet_row_heights = NULL;
    }
    if (m_charEngineSheet_col_widths)
    {
        delete [] m_charEngineSheet_col_widths;
        m_charEngineSheet_col_widths = NULL;
    }
}

EW_Context * BurstViewData::MakeEditorContext() 
{
    return(new BurstRowContext(GetContextName(), this));
}

/// helper function to get the pattern setup name from the tree
const char * BurstViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return(NULL);
}

// this is the application's browser data source. So we make our own copy
void BurstViewData::ContextChanged(const EW_Context * cxt)
{
    SharedMemory::lock shmLock;

    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }

    m_psetup_name.clear();

    if(cxt)
    {
        m_current_context = new BurstRowContext(cxt->m_name, this);

        TaggedAttr * tagged = ((EW_Context *) cxt)->GetSessionData(PATTERN_SETUP_NAME);
        if(tagged)
        {
            AData * data = tagged->GetAttributeData();
            if(data && data->GetType() == STRING_DATA)
            {
                m_psetup_name = (const char *)data->GetBlob();
            }
        }
    }
}

void BurstViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PATTERN_BURST_EDITOR){
        return;
    }
    BurstEditor * burstEd = (BurstEditor*)ed;

    BurstSheet * sheet = (BurstSheet*)burstEd->GetSheet();
    if(sheet == NULL){
        return;
    }

    m_vsb = m_hsb = m_charEngineSheet_vsb = m_charEngineSheet_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_charEngineSheet_entry_row = m_charEngineSheet_entry_col = -1;
    m_num_sheet_rows = m_num_charEngineSheet_rows = 1;
    m_num_sheet_cols = BURST_NUM_COLUMNS;
    m_num_charEngineSheet_cols = CHAR_ENGINE_NUM_COLUMNS;
    m_sash_position = DEFAULT_BURST_PERCENTAGE;

    if(burstEd)
    {
        Widget vsb = burstEd->GetVSB();
        if(vsb) {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) ++m_vsb;
        }
        Widget hsb = burstEd->GetHSB();
        if(hsb){
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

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

        CharEngineSheet * charEngineSheet = (CharEngineSheet*)burstEd->GetCharEngineSheet();
        if(charEngineSheet == NULL){
            return;
        } // we're done

        vsb = burstEd->GetCharEngineVSB();
        if(vsb) { 
            XtVaGetValues(vsb, XmNvalue, &m_charEngineSheet_vsb, NULL);
        }


        hsb = burstEd->GetCharEngineHSB();
        if(hsb){ 
            XtVaGetValues(hsb, XmNvalue, &m_charEngineSheet_hsb, NULL);
        }

        charEngineSheet->EntryCell(m_charEngineSheet_entry_row, m_charEngineSheet_entry_col);
        m_num_charEngineSheet_rows = charEngineSheet->NRows();
        if(m_charEngineSheet_row_heights)
        {
            delete [] m_charEngineSheet_row_heights;
            m_charEngineSheet_row_heights = NULL;
        }
        if(m_num_charEngineSheet_rows > 0)
        {
            m_charEngineSheet_row_heights = new int[m_num_charEngineSheet_rows + 1];
            memset(m_charEngineSheet_row_heights, 0, sizeof(int)* m_num_charEngineSheet_rows);
            charEngineSheet->GetRowHeights(m_charEngineSheet_row_heights);
        }
        m_num_charEngineSheet_cols = charEngineSheet->NCols();
        if(m_charEngineSheet_col_widths)
        {
            delete [] m_charEngineSheet_col_widths;
            m_charEngineSheet_col_widths = NULL;
        }
        // we have to wait for the context to be loaded before
        // we can best guess
        if(m_num_charEngineSheet_cols > 0 && !NeedsApply())
        {
            m_charEngineSheet_col_widths = new int[m_num_charEngineSheet_cols + 1];
            memset(m_charEngineSheet_col_widths, 0, sizeof(int)* m_num_charEngineSheet_cols);
            charEngineSheet->GetColWidths(m_charEngineSheet_col_widths);
        }

        evm_pane_manager *pane = burstEd->GetPaneManager();
        if(pane)
        {
            m_sash_position = pane->get_pane_percentage(BURST_SHEET_SIDE);
        }
    }
}


// this view covers 2 sheets 1) the main sheet, 2) the characterization engine sheet
void BurstViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PATTERN_BURST_EDITOR){
        return;
    }
    BurstEditor * burstEd = (BurstEditor*)ed;

    BurstSheet * sheet = (BurstSheet*)burstEd->GetSheet();
    if(sheet == NULL){
        return;
    }

    unsigned int cntColumnsWidthAdjusted = 0; 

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

    Boolean finishApply = NeedsApply();
    if(!finishApply && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        //if (m_col_widths != NULL)
        {
            sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
        }
    }
    else
    {
        sheet->SetBestGuessColWidths();
        //SetNeedsApply(False);
        ++cntColumnsWidthAdjusted;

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

    
    // now update the CharEngine sheet
    CharEngineSheet * charEngineSheet = (CharEngineSheet*)burstEd->GetCharEngineSheet();
    if(charEngineSheet != NULL)
    {
        // there is a sequencing hidden in here. If you restore the scrollbars
        // before restoring the current entry cell, then you end up loosing their
        // settings when you finally do restore the current entry cell. So restore
        // the entry cell first.
        if(m_charEngineSheet_entry_row != -1 && m_charEngineSheet_entry_col != -1)
        {
            //charEngineSheet->ChangeEntryCell(m_charEngineSheet_entry_row, m_charEngineSheet_entry_col);
        }
        if(m_num_charEngineSheet_rows == charEngineSheet->NRows() && m_num_charEngineSheet_rows > 0 
           && m_charEngineSheet_row_heights != NULL)
        {
            charEngineSheet->SetRowHeights(m_charEngineSheet_row_heights, True, 0, m_num_charEngineSheet_rows-1, False, True);
        }
    
        if(!finishApply && m_charEngineSheet_col_widths  && m_num_charEngineSheet_cols == charEngineSheet->NCols() && m_num_charEngineSheet_cols > 0 )
        {
            charEngineSheet->SetColMinWidths(m_charEngineSheet_col_widths, True, 0, m_num_charEngineSheet_cols-1, False, True);
        }
        else
        {
            charEngineSheet->SetBestGuessColWidths();
            //SetNeedsApply(False);
            ++cntColumnsWidthAdjusted;
    
            // clear this out since we didn't use it.
            if (m_charEngineSheet_col_widths != NULL)
            {
                delete [] m_charEngineSheet_col_widths;
                m_charEngineSheet_col_widths = NULL;
            }
        }
    
        if(m_charEngineSheet_vsb >= 0)
        {
            charEngineSheet->ScrollVertically(m_charEngineSheet_vsb);
        }
        if(m_charEngineSheet_hsb >= 0)
        {
            charEngineSheet->ScrollHorizontally(m_charEngineSheet_hsb);
        }
        evm_pane_manager *pane = burstEd->GetPaneManager();
        if(pane)
        {
            pane->set_pane_percentage(BURST_SHEET_SIDE, m_sash_position);
        }
    }

    if(cntColumnsWidthAdjusted == 2)
        SetNeedsApply(False);
}


//******************************************************************************
//
//     B U R S T   R O W   C O N T E X T 
//
//******************************************************************************
BurstRowContext::BurstRowContext(const char * name, BurstViewData* sharedBurstView)
: EW_Context(name, EV_THREAD, EW_PATTERN_BURST_EDITOR), _sharedBurstView(sharedBurstView)
{
}

BurstRowContext::~BurstRowContext()
{
}
//******************************************************************************
//
//      B U R S T   E D I T O R
//
//******************************************************************************
void BurstEditor::PushContext(EW_Context *cxt)
{
    if(cxt )
    {
    }
}

void BurstEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    sheet = GetCharEngineSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }
}

void BurstEditor::DisableDialogs(Boolean enable)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }
}

void BurstEditor::ResetInternals(Boolean suppressRedraw)
{
    // all three sheets that make up this editor must be zapped and flapped
    BurstSheet * burstSheet = (BurstSheet*)GetSheet();
    if(burstSheet)
    {
        burstSheet->FlushContents(True); // suppress the redraw before the restructure
        burstSheet->SetObject(suppressRedraw); 
    }

    CharEngineSheet * charEngineSheet = GetCharEngineSheet();
    if (charEngineSheet)
    { 
        charEngineSheet->FlushContents(True); // suppress the redraw before the restructure
        charEngineSheet->SetObject(suppressRedraw); 
    }
}

BurstEditor::BurstEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_PATTERN_BURST_EDITOR), m_pane_manager(NULL),
    _charEngineHSB(NULL), _charEngineVSB(NULL)
{
    //  SetTitle(1);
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

    _editorWid = XmCreateForm(parent,(String)"burstForm",args, ac);
    XtManageChild(_editorWid);


    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "burstTitle", this);
        SetTitleString(BURST_TITLE);
    }

    if(!HasTitle()&& _titleBarWid)
        XtUnmanageChild(_titleBarWid);

    ac = 0;

    m_pane_manager = new evm_pane_manager(_editorWid, EVM_PANE_HORIZONTAL);
    Widget managerForm = m_pane_manager->get_pane(); // Is NOT the paneForm we just gave it.

    XtVaSetValues( managerForm,
                   XmNtopAttachment, XmATTACH_FORM,
                   XmNrightAttachment, XmATTACH_FORM,
                   XmNbottomAttachment, XmATTACH_FORM,
                   XmNleftAttachment, XmATTACH_FORM,
                   XmNtopOffset, HasTitle() ? TITLE_BAR_HEIGHT : 0,
                   XmNbottomOffset, HasResize() ? 5 : 0,
                   NULL);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////// burst spreadsheet widgets here ///////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget sheetForm = XmCreateForm(managerForm,(String)"sheetForm",args, ac);
    XtManageChild(sheetForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledSheetWindow = XmCreateScrolledWindow(sheetForm,(String)"scrolledSheetWindow",args, ac);
    XtManageChild(scrolledSheetWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("burstSpreadsheet", spreadsheetWidgetClass,
                                        scrolledSheetWindow,args, ac);    
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget vscrollBar = XmCreateScrollBar(scrolledSheetWindow,(String)"burstVSB",args, ac);
    XtManageChild(vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledSheetWindow,(String)"burstHSB",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledSheetWindow, args, ac);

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
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, NULL); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_burst_sheet = new BurstSheet(this, args, ac, spreadsheet, g_gcm, 2);
    // insert the sheetForm into the pane manager
    m_pane_manager->set_pane_child(BURST_SHEET_SIDE, sheetForm);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// CharEngine spreadsheet widgets here /////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget charEngineForm = XmCreateForm(managerForm,(String)"charEngineForm",args, ac);
    XtManageChild(charEngineForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget charEngineWindow = XmCreateScrolledWindow(charEngineForm,(String)"scrolledCharEngineWindow",args, ac);
    XtManageChild(charEngineWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("charEngineSpreadsheet", spreadsheetWidgetClass,
                                        charEngineWindow,args, ac);    

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 16); ac++;
    _charEngineVSB = XmCreateScrollBar(charEngineWindow,(String)"charEngineVSB",args, ac);
    XtManageChild(_charEngineVSB);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    _charEngineHSB = XmCreateScrollBar(charEngineWindow,(String)"synHSB",args, ac);
    XtManageChild(_charEngineHSB);


    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(charEngineWindow, args, ac);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, _charEngineHSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, _charEngineVSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_charEngine_sheet = new CharEngineSheet(this, args, ac, spreadsheet, g_gcm, 2);
    // insert the sheetForm into the pane manager
    m_pane_manager->set_pane_child(CHAR_ENGINE_SIDE, charEngineForm);
}

BurstEditor::~BurstEditor()
{
    if(m_burst_sheet)
    {
        Widget wid = m_burst_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_burst_sheet;
        m_burst_sheet = NULL;
    }

    if(m_charEngine_sheet)
    {
        Widget wid = m_charEngine_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_charEngine_sheet;
        m_charEngine_sheet = NULL;
    }
}
void BurstEditor::Unhide()
{
    BurstSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->Unhide();
    }

    CharEngineSheet * charEngineSheet = GetCharEngineSheet();
    if(charEngineSheet)
    {
        charEngineSheet->Unhide();
    }
}

void BurstEditor::FlushContents(Boolean suppressRedraw)
{
    // this editor has more than one sheet
    BurstSheet * sheet = GetSheet();
    if(sheet) { sheet->FlushContents(suppressRedraw); }
    
    CharEngineSheet * charEngineSheet = GetCharEngineSheet();
    if(charEngineSheet) { charEngineSheet->FlushContents(suppressRedraw); }
}

void BurstEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);

    // this editor has more than one sheet
    BurstSheet * sheet = GetSheet();
    if(sheet) { sheet->UpdateDisplay(); }
    
    CharEngineSheet * charEngineSheet = GetCharEngineSheet();
    if(charEngineSheet) { charEngineSheet->UpdateDisplay(); }
}


Boolean BurstEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    Boolean isAllowed = False;

    EditorSheet * sheet = GetLastSheet( );
    BurstSheet * burstSheet = (BurstSheet *)GetSheet();
    CharEngineSheet * charEngineSheet = GetCharEngineSheet();    
    
    if(sheet == burstSheet)
    {
        return burstSheet->IsAllowed(entry_id);
    }

    if(sheet == charEngineSheet)
    {
        return charEngineSheet->IsAllowed(entry_id);
    }

    return False;
}

void BurstEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == COPY_MENU_ID ||
       value->_entry_id == CUT_MENU_ID ||
       value->_entry_id == PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
    else if(value->_entry_id == RENAME_MENU_ID ||
            value->_entry_id == CLONE_MENU_ID ||
            value->_entry_id == DELETE_MENU_ID)
    {
        // disable rename, clone and delete menus
        value->_sensistive = False;
    }
}

void BurstEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { 
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL){
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){
            return;
        }

        BurstSheet * sheet = GetSheet();
        if(sheet == NULL){
            return;
        }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "BurstEditor::onToolbarSelect got event %d", entry_id);
            //fprintf(stderr, "BurstEditor::onToolbarSelect got event %d\n", entry_id);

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

void BurstEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { 
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){
            return;
        }

        BurstSheet * sheet = GetSheet();
        if(sheet == NULL){
            return;
        }

        ViewSheetAdapter * adapter =sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "BurstEditor::onMenuSelect got event %d", entry_id);
        //    fprintf(stderr, "BurstEditor::onMenuSelect got event %d\n", entry_id);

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

//******************************************************************************
//
//     B U R S T    S   H   E   E   T
//
//******************************************************************************
BurstSheet::BurstSheet(EW_Editor* ed,Arg args[], Cardinal ac,
                       Widget sheet, Gcm *gcm, int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, BURST_NUM_COLUMNS),
    m_adapter(NULL), m_pattern_finder(NULL), m_label_finder(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  BurstSheetAdapter();

    SetColMinWidth(50);

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[BURST_NUM_COLUMNS] = 
    {   30,     // #
        70,     // Pattern
        70,     // Action
        70,     // Execute Row
        60,     // Start Label
        70,     // End Label 
        50      // GRAPHICAL
    };
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(BURST_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

BurstSheet::~BurstSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    if(m_pattern_finder)
    {
        delete m_pattern_finder;
    }

    if(m_label_finder)
    {
        delete m_label_finder;
    }
}

void BurstSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

void BurstSheet::AbortDialogs()
{
    if(m_pattern_finder)
    {
        m_pattern_finder->Hide();
    }

    if(m_label_finder)
    {
        m_label_finder->Hide();
    }
}

void BurstSheet::DisableDialogs(Boolean enable)
{
    if(m_pattern_finder)
    {
        Widget wid = m_pattern_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_pattern_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }

    if(m_label_finder)
    {
        Widget wid = m_label_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_label_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }
}

void BurstSheet::invokeLabelFinder()
{
    if(m_label_finder == NULL)
    {
        m_label_finder = new ev_object_finder(GetWidget());
        m_label_finder->SetCallback(XmNmapCallback, labelFinder_mapCB);
        m_label_finder->SetApplicationData(this);
    }

    m_label_finder->Show(EV_TI_PATTERN, labelFinder_changeCB, "Labels", "" );
}

void BurstSheet::fillPatternLabel(EVO_TIPattern *pat_ptr, char_list_xt *LabelItems)
{
    if (pat_ptr && LabelItems)
    {
        SharedMemory::lock shmLock;

        int num = pat_ptr->GetNumLabels();
        if(num > 0)
        {
            int length = LabelItems->list_length();
            LabelItems->grow_list(length + num);
            int counter = length;
            EV_String msg;
            for(int entry = 0; entry < num; entry++)
            {
                const char* label_name = NULL;
                int start_addr, start_count, end_addr, end_count, lstatus;
                pat_ptr->GetLabelInfo(entry,
                                      label_name,
                                      start_addr,
                                      start_count,
                                      end_addr,
                                      end_count,
                                      lstatus);

                msg.sprintf("%s.%s", pat_ptr->GetName(), label_name);
                LabelItems->set_entry( counter, msg.getSafeString() );
                counter++;
            }
        }
    }
}

void BurstSheet::labelFinder_mapCB( Widget, XtPointer client_data, XtPointer )
{
    ev_object_finder * objFinder = (ev_object_finder*)client_data;
    if(objFinder == NULL) { return; }

    BurstSheet * sheet = (BurstSheet*)objFinder->GetApplicationData();
    if(sheet == NULL) { return; }

    if(sheet->m_adapter == NULL) { return; }

    int ss_row = 0, ss_col = 0;
    if(!sheet->EntryCell(ss_row, ss_col))
    {
        sheet->UpdateStatus("No cell is selected.");
        return;
    }

    int row_index = sheet->m_adapter->SSRowToObj(ss_row);
    EVO_PatSetup *psetup;
    int burst_index;
    if(!sheet->getRequiredData(&psetup, burst_index)) { return; }

    Widget label_list = objFinder->GetSelectionBoxChild ( XmDIALOG_LIST );
    XmListDeleteAllItems ( label_list );

    SharedMemory::lock shmLock;

    if(row_index < 0 || row_index >= psetup->GetPatternBurstNumRows(burst_index))
    {
        return;
    }

    char_list_xt *LabelItems = new char_list_xt ( 0, 150 );

    const char * pat_name = psetup->GetPatternBurstRowPatternName(burst_index, row_index);
    if(pat_name)
    {
        EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( pat_name, EV_TI_PATTERN);
        if (pat_ptr)
        {
            sheet->fillPatternLabel(pat_ptr, LabelItems);
        }
    }
    else
    {
        int  num_patterns = psetup->GetNumPatternListRows();
        for(int index = 0; index < num_patterns; index++)
        {
            const char * pat_name = psetup->GetPatternListRowObjectName(index);
            if(pat_name)
            {
                EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( pat_name, EV_TI_PATTERN);
                if (pat_ptr)
                {
                    sheet->fillPatternLabel(pat_ptr, LabelItems);
                }
            }
        }
    }

    int length = LabelItems->list_length();
    if(length > 0)
    {
        LabelItems->sort_list();
        XmListAddItems(label_list, LabelItems->create_string_table(), length, 0);
    }

    delete LabelItems;

    // initialize text field widget
    Widget text = objFinder->GetSelectionBoxChild( XmDIALOG_TEXT );
    XmTextSetString( text, (char *)"" );
}

void BurstSheet::labelFinder_changeCB(Widget, XtPointer clientData, XtPointer)
{
    ev_object_finder * objFinder = (ev_object_finder*)clientData;
    if(objFinder)
    {
        BurstSheet * sheet = (BurstSheet*)objFinder->GetApplicationData();
        if(sheet == NULL){return;}

        Widget textWidget = objFinder->GetSelectionBoxChild( XmDIALOG_TEXT );
        if(textWidget == NULL){return;}

        char * text = XmTextGetString(textWidget);

        sheet->setBurstLabel(text);

        if(text)
        {
            XtFree(text);
            text = NULL;
        }

        objFinder->Hide();
    }
}

void BurstSheet::setBurstLabel(const char *label_str)
{
    if(label_str == NULL) { return; }

    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
        return;
    }

    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }

    if(m_adapter == NULL) { return; }
    int row_index = m_adapter->SSRowToObj(ss_row);
    SharedMemory::lock shmLock;
    if(row_index < 0 || row_index >= psetup->GetPatternBurstNumRows(burst_index))
    {
        return;
    }

    // first set pattern if no defined
    if(!psetup->GetPatternBurstRowPatternName(burst_index, row_index))
    {
        std::string str(label_str);
        size_t pos = str.find_first_of('.');
        if(pos == std::string::npos) { return; }
        std::string str_pat = str.substr(0, pos);

        if(str_pat.length() > 0)
        {
            // set via SetCellText for undo/redo operations...
            //psetup->SetPatternBurstRowPatternName(burst_index, row_index, str_pat.c_str());
            SetCellText(ss_row, BURST_PATTERN_COL, str_pat.c_str());
        }
    }

    SetCellText(ss_row, ss_col, label_str);
}

void BurstSheet::invokePatternFinder()
{
    if(m_pattern_finder == NULL)
    {
        m_pattern_finder = new ev_object_finder(GetWidget());
        m_pattern_finder->SetCallback(XmNmapCallback, patternFinder_mapCB);
        m_pattern_finder->SetApplicationData(this);
    }

    m_pattern_finder->Show(EV_TI_PATTERN, patternFinder_changeCB, "Patterns", "" );
}

void BurstSheet::patternFinder_mapCB( Widget, XtPointer client_data, XtPointer )
{
    ev_object_finder * objFinder = (ev_object_finder*)client_data;
    if(objFinder == NULL) { return; }

    BurstSheet * sheet = (BurstSheet*)objFinder->GetApplicationData();
    if(sheet == NULL) { return; }

    EVO_PatSetup *psetup;
    int burst_index;
    if(!sheet->getRequiredData(&psetup, burst_index)) { return; }

    Widget pattern_list = objFinder->GetSelectionBoxChild ( XmDIALOG_LIST );
    XmListDeleteAllItems ( pattern_list );

    SharedMemory::lock shmLock;

    int  num_patterns = psetup->GetNumPatternListRows();

    if(num_patterns > 0)
    {
        char_list_xt *PatternItems = new char_list_xt ( num_patterns, EV_SYMBOL_NAME_LEN );
        int counter = 0, index;

        for(index = 0; index < num_patterns; index++)
        {
            const char *pat_name = psetup->GetPatternListRowObjectName(index);
            if(pat_name && *pat_name != '\0')
            {
                PatternItems->set_entry ( counter, pat_name );
                counter++;
            }
        }

        // remove excess entries
        for (index = counter; index < num_patterns; index++)
        {
            PatternItems->delete_entry(counter);
        }

        // sort list
        PatternItems->sort_list();
        XmListAddItems ( pattern_list, PatternItems->create_string_table(), counter, 0 );
        delete PatternItems;
    }
}

void BurstSheet::patternFinder_changeCB(Widget, XtPointer clientData, XtPointer)
{
    ev_object_finder * objFinder = (ev_object_finder*)clientData;
    if(objFinder)
    {
        BurstSheet * sheet = (BurstSheet*)objFinder->GetApplicationData();
        if(sheet == NULL){return;}

        Widget textWidget = objFinder->GetSelectionBoxChild( XmDIALOG_TEXT );
        if(textWidget == NULL){return;}

        char * text = XmTextGetString(textWidget);

        int ss_row = 0, ss_col = 0;
        if(!sheet->EntryCell(ss_row, ss_col))
        {
            sheet->UpdateStatus("No cell is selected.");
            return;
        }

        sheet->SetCellText(ss_row, ss_col, text);

        char * new_text = sheet->FetchCellText(ss_row, ss_col, True, False);
        if(new_text && *new_text && strcmp(text, new_text) == 0)
        {
            int next_row = ss_row + 1;
            sheet->ChangeEntryCell(next_row < sheet->NRows() ? next_row : (sheet->NRows() - 1), ss_col);
        }

        if(new_text)
        {
            delete [] new_text;
        }

        if(text)
        {
            XtFree(text);
            text = NULL;
        }

        objFinder->Hide();
    }
}

/// Get the applications browser view data
BurstViewData * BurstSheet::getBurstViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){
        return(BurstViewData *)app->GetViewData(EW_PATTERN_BURST_EDITOR, NULL);
    }
    return(NULL);
}

void BurstSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, BURST_ACTION_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    //minWidths[BURST_ROW_NUM_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = BURST_ROW_NUM_COL; cc < num_cols; cc++  )
    {
        int textWidth = PSET_DEFAULT_MIN_COL_WIDTH;// by default I'm not going smaller than this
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
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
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
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc == BURST_PATTERN_COL) {
            textWidth += (LEVEL_QUANTA + 2);
        } else if(cc == BURST_GRAPHICAL_COL) {
            textWidth = maxWidth(50, textWidth);
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// zap the cache
void BurstSheet::zapCache()
{
    if(m_adapter) m_adapter->Zap();
}

const char* BurstSheet::getCellObjectText(int ss_row, int ss_col,
                                          ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK )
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

Boolean BurstSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "BurstSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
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

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "BurstSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);
    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "BurstSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if(!(spare1 & PS_IS_EMPTY) &&
       (entry_id == COPY_MENU_ID || (entry_id == CUT_MENU_ID && !(spare1 & PS_IS_READ_ONLY))))
    {
        return True;
    }

    if(!(spare1 & PS_IS_READ_ONLY) && entry_id == PASTE_MENU_ID)
    {
        return True;
    }

    return False;
}

const char * BurstSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= BURST_ROW_NUM_COL && ss_col <= BURST_GRAPHICAL_COL) {
        return burst_headings[ss_col];
    }

    return NULL;
}

void BurstSheet::spawnExprTool(int ss_row, int ss_col)
{
    if(m_adapter && ss_row > 0 &&
        (ss_col == BURST_ACTION_COL || ss_col == BURST_START_COL || ss_col == BURST_END_COL))
    {
        EVO_PatSetup *psetup;
        int burst_index;
        if(!getRequiredData(&psetup, burst_index)) { return; }

        SharedMemory::lock shmLock;
        int row_index = m_adapter->SSRowToObj(ss_row);
        if(row_index >= psetup->GetPatternBurstNumRows(burst_index)) { return; }

        const char *expr_name = NULL;

        switch(ss_col)
        {
            case BURST_ACTION_COL:
                expr_name = psetup->GetPatternBurstRowAction(burst_index, row_index, ev_ShowExprName);
                break;
            case BURST_START_COL:
                expr_name = psetup->GetPatternBurstRowStartLabel(burst_index, row_index, ev_ShowExprName);
                break;
            case BURST_END_COL:
                expr_name = psetup->GetPatternBurstRowEndLabel(burst_index, row_index, ev_ShowExprName);
                break;

            default:
                break;
        }

        if(expr_name)
        {
            if(expr_comm)
            {
                expr_comm->set_opt_uif1(expr_name);
                expr_comm->examine_object();
                psetToolApp->SetWatchCursor(True);
            }
        }
        else
        {
            EV_String evs;
            evs.sprintf("No expression name was found.");
            UpdateStatus(evs.getSafeString());
        }
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void BurstSheet::makeCell(int ss_row, int ss_col)
{
    if(ss_row < 0 || ss_row >= NRows() || ss_col < 0 || ss_col >= NCols() )
    {
        return;
    }

    if(m_adapter == NULL) { return; }
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return; }

    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }

    SharedMemory::lock shmLock;
    bool bInherited = psetup->PatternBurstIsInherited(burst_index);
    bool bReadOnly = false;
    bool bErrorCell = false;

    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
    bool bCenter = false;
    bool bHeading = false;
    const char * name = NULL;
    int row_index = m_adapter->SSRowToObj(ss_row);

    CacheCellBuilder builder;
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    shAlignType eAlignType = SH_TOP_ALIGN;

    // is this the heading row?
    if(ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        name = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        spare_1 |= PS_IS_HEADING | PS_IS_READ_ONLY;

        bCenter = true;
        bHeading = true;
    }
    // look if this is the very last row in which case we need to set all
    // non Action cells to readonly (if no inhereted)
    else if(!bInherited && ss_row == NRows()-1 && ss_col != BURST_PATTERN_COL)
    {
        if(ss_col == BURST_ROW_NUM_COL)
        {
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_ROW_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

            bHeading = true;
        }
        else
        {
            bReadOnly = true;
        }
    }
    else if(row_index < psetup->GetPatternBurstNumRows(burst_index))
    {
        spare_1 |= PS_IS_MAIN_ROW;
        ev_ExprDisplayMode mode = app->GetDisplayMode();
        const char * display_string = NULL;
        const char * cmd_string = NULL;
        const char * val_string = NULL;

        UTL_PatBurstRowFlags cellStatus = (UTL_PatBurstRowFlags) psetup->GetPatternBurstRowStatusFlags(burst_index, row_index);
        //fprintf(stderr, "UTL_PatBurstRowFlags cellStatus: %d, row_index: %d\n", cellStatus, row_index);

        if(ss_col == BURST_ROW_NUM_COL)
        {
            name = psetup->GetPatternBurstRowTag(burst_index, row_index);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_ROW_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

            bHeading = true;
        }
        else if(ss_col == BURST_ACTION_COL)
        {
            bErrorCell = ( cellStatus & EV_PBR_ActionErr );
            bReadOnly = ( cellStatus & EV_PBR_ActionReadOnly );

            display_string = psetup->GetPatternBurstRowAction(burst_index, row_index, mode);
            cmd_string = display_string;
            val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetPatternBurstRowAction(burst_index, row_index, ev_ShowExpr);
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetPatternBurstRowAction(burst_index, row_index, ev_ShowValue);
            }
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));
        }
        else if(ss_col == BURST_EXEC_ROW_COL)
        {
            bReadOnly = ( cellStatus & EV_PBR_ExecuteRowReadOnly );
            bCenter = true;

            name = psetup->GetPatternBurstRowExecutableTag(burst_index, row_index);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        }
        else if(ss_col == BURST_START_COL)
        {
            bErrorCell = ( cellStatus & EV_PBR_StartLabelErr );
            bReadOnly = ( cellStatus & EV_PBR_StartLabelReadOnly );

            UTL::BURST_ACTION act = psetup->GetPatternBurstRowAction(burst_index, row_index);

            display_string = psetup->GetPatternBurstRowStartLabel(burst_index, row_index, mode);
            cmd_string = display_string;
            val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetPatternBurstRowStartLabel(burst_index, row_index, ev_ShowExpr);
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetPatternBurstRowStartLabel(burst_index, row_index, ev_ShowValue);
            }
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));
        }
        else if(ss_col == BURST_PATTERN_COL)
        {
            bErrorCell = ( cellStatus & EV_PBR_PatErr );
            bReadOnly = ( cellStatus & EV_PBR_PatReadOnly );

            name = psetup->GetPatternBurstRowPatternName(burst_index, row_index);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            if (name && *name)
            {
                // for show pattern icon
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + 2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }
        }
        else if(ss_col == BURST_END_COL)
        {
            bErrorCell = ( cellStatus & EV_PBR_EndLabelErr );
            bReadOnly = ( cellStatus & EV_PBR_EndLabelReadOnly );

            UTL::BURST_ACTION act = psetup->GetPatternBurstRowAction(burst_index, row_index);

            display_string = psetup->GetPatternBurstRowEndLabel(burst_index, row_index, mode);
            cmd_string = display_string;
            val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetPatternBurstRowEndLabel(burst_index, row_index, ev_ShowExpr);
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetPatternBurstRowEndLabel(burst_index, row_index, ev_ShowValue);
            }
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));
        }
        else if(ss_col == BURST_GRAPHICAL_COL)
        {
            builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_GRAPHIC));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));

            Pixel newColor = gcm->get_color(BURST_BG_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

            spare_1 = PS_IS_READ_ONLY;

            UTL::BURST_ACTION action = psetup->GetPatternBurstRowAction(burst_index, row_index);
            builder.SetAttribute(ATTR_SPARE_2, new IntAData(action));
        }
    }

    if(bReadOnly || bInherited)
    {
        Pixel newColor = gcm->get_color(ss_col == BURST_GRAPHICAL_COL ? BURST_BG_COLOR : GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));

        spare_1 |= PS_IS_READ_ONLY;
    }
    if(bErrorCell)
    {
        Pixel newColor = _gcm->get_color(GCM_CELL_ERROR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        newColor = _gcm->get_color(CELL_ERROR_FG_COLOR);
        builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
    }

    if(bCenter)
    {
        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
    }
    else
    {
        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_LEFT_JUSTIFY));
    }

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    if(bHeading)
    {
        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    }

    builder.GetStringAttribute( ATTR_CMD_STRING, &name);
    if(name == NULL || *name == '\0')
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

void BurstSheet::DrawCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) { return; }
    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed == NULL) { return; }

    if (ss_row <= 0 || ss_row >= NRows()) { return; }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) { return; }

    if(ss_col == BURST_PATTERN_COL)
    {
        int spare1 = cell->GetSpare1();
        if(spare1 & PS_IS_EMPTY) { return; }

        Widget wid = GetWidget();  
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(ss_row, ss_col, True); 

        int width = 0, height = 0; 
        int left= 0, top=0, right=0, bottom=0;
        GetCellLocation(ss_row, ss_col, left, top, right, bottom);

        Pixmap tsPixMap = ed->GetPixmap(PSETUP_PATTERN_PIXMAP);
        if (getIconDimensions(tsPixMap, (unsigned int *)&width,
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (tsPixMap != None)
        {
            XCopyArea( display, tsPixMap, window,  gc, 0, 0, width, height, left, top );  // do icon
        }
    }
    else if(ss_col == BURST_GRAPHICAL_COL)
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(ss_row, ss_col, True);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(ss_row, ss_col, left, top, right, bottom);
        GetCellStyleData ( ss_row, ss_col, &stylen );

        int w20, w80;       // 20, 80% points in the bgo width
        int h20, h50, h80;  // 20, 50, 80% height points
        int offset, direction;
        XPoint arrow[4];

        w20 = int ( (right-left) * 0.2 );  // calculate common coordinates
        w80 = int ( (right-left) * 0.8 );
        h50 = int ( (bottom-top) * 0.5 );
        h20 = int ( (bottom-top) * 0.2 ); 
        h80 = int ( (bottom-top) * 0.8 );
        int  thickness = 2;

        XSetLineAttributes ( display, gc, thickness, LineSolid, CapProjecting, JoinMiter );
        XSetForeground ( display, gc, stylen.background );
        // clear!
        XFillRectangle ( display, window, gc,
                         left , top, (right-left), (bottom-top));

        UTL::BURST_ACTION action = (UTL::BURST_ACTION) cell->GetSpare2();

        XSetForeground ( display, gc, gcm->get_color(DRIVE_FG_COLOR) );

        switch ( action )
        {
        case UTL::ACTION_ENTER :
            XDrawLine ( display, window, gc,
                        left+w20, top-2, left+w20, top+h50 );
            XDrawLine ( display, window, gc,
                        left+w20, top+h50, left+w80, top+h50 );
            XDrawLine ( display, window, gc,
                        left+w80, top+h50, left+w80, top+(bottom-top)+2 );
            break;
        case UTL::ACTION_EXIT : 
            XDrawLine ( display, window, gc,
                        left+w80, top-2, left+w80, top+h50 );
            XDrawLine ( display, window, gc,
                        left+w80, top+h50, left+w20,  top+h50);
            XDrawLine ( display, window, gc,
                        left+w20, top+h50, left+w20, top+(bottom-top)+2 );
            break;
        case UTL::ACTION_ENTER_EXIT :
            XDrawLine ( display, window, gc,
                        left+w20, top-2, left+w20, top+h20 );
            XDrawLine ( display, window, gc,
                        left+w20, top+h20, left+w80, top+h20 );
            XDrawLine ( display, window, gc,
                        left+w80, top+h20, left+w80, top+h80 );
            XDrawLine ( display, window, gc,
                        left+w80, top+h80, left+w20, top+h80 );
            XDrawLine ( display, window, gc,
                        left+w20, top+h80, left+w20, top+(bottom-top)+2 );
            break;
        case UTL::ACTION_REFERENCE:
        case UTL::ACTION_ERROR:
            {
                bool bError = ( action == UTL::ACTION_ERROR );
                // "???" - Error
                // "R" - Reference
                const char *str = bError  ? "???" : "R";
                int len = strlen(str);
                int f50 = (stylen.font->ascent + stylen.font->descent ) / 2;
                int text_width = XTextWidth (stylen.font, str, len );
                int w50 = int ( (right-left) * 0.5 );

                if(bError)
                {
                    XSetForeground ( display, gc, gcm->get_color(GCM_CELL_ERROR) );
                }

                XDrawString(display, window, gc, left + w50 - text_width / 2, top + h50 + f50, str, len);
            }
            break;
        case UTL::ACTION_NOACTION:
        case UTL::ACTION_CONTINUE:
            {
                //fprintf(stderr, "burst_index: %d, row_index: %d, ss_row: %d, ss_col: %d, ACTION: %s\n",
                //        burst_index, row_index, ss_row, ss_col, action == UTL::ACTION_NOACTION ? "ACTION_NOACTION" : "ACTION_CONTINUE");

                if(action == UTL::ACTION_NOACTION)
                {
                    XSetLineAttributes ( display, gc, thickness, LineOnOffDash, CapProjecting, JoinMiter );
                }

                UTL::BURST_ACTION prev_action = getPreviousRowAction(ss_row);

                if(prev_action == UTL::ACTION_ENTER)// draw line, swing to the right
                {
                    XDrawLine (  display, window, gc,
                                 left+w80, top-2, left+w80, top+(bottom-top)+2 );
                }
                else
                {
                    XDrawLine ( display, window, gc,
                                left+w20, top-2, left+w20, top+(bottom-top)+2 );
                }
            }
            break;
        } // switch
    } // BURST_GRAPHICAL_COL
}

void BurstSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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
        }
    }
}

evm_multimenu * BurstSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 6 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( BURST_ROW_NUM_MENU, "burstNumMenu", (XtCallbackProc)BurstSheet::do_number_menu);
    menu_control->add_menu( BURST_ACTION_MENU, "burstActionMenu", (XtCallbackProc)BurstSheet::do_action_menu);
    menu_control->add_menu( BURST_LABEL_MENU, "burstLabelMenu", (XtCallbackProc)BurstSheet::do_label_menu);
    menu_control->add_menu( BURST_PATTERN_MENU, "burstPatternMenu", (XtCallbackProc)BurstSheet::do_pattern_menu);

    // actions submenu
    menu_control->add_menu( BURST_ACTION_SUB_MENU, "burstActionSubMenu",
                            (XtCallbackProc)BurstSheet::do_action_sub_menu);

    // graphics popup menu
    menu_control->add_menu( BURST_GRAPHICS_MENU, "burstGraphicsPopupMenu",
                            (XtCallbackProc)BurstSheet::do_action_sub_menu);

    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmTITLE  );        // 0 Row Operations
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 2 Cut
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 3 Copy
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 4 Paste
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 6 Insert
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 7 Append
    menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON );    // 8 Delete

    menu_control->add_menu_entry( BURST_ACTION_MENU, XmTITLE  );     // 0 Action Operations
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmCASCADEBUTTON, True, False, BURST_ACTION_SUB_MENU ); // 2 Actions
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 7 Paste

    int index;

    // actions submenu
    for(int index = 3; index < ACTION_STATES_CNT; index++)
    {
        menu_control->add_menu_entry( BURST_ACTION_SUB_MENU, XmPUSHBUTTON, True, False,
                                      -1, 0, Action_States[index] );
    }

    // graphics popup menu
    extern Pixmap burst_start_bitmap, burst_end_bitmap, burst_execute_bitmap,
        burst_continue_bitmap, burst_bypass_bitmap, burst_reference_bitmap;

    index = 0;

    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_start_bitmap, Action_States[index] ); index++;
    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_continue_bitmap, Action_States[index] ); index++;
    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_end_bitmap, Action_States[index] ); index++;
    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_execute_bitmap, Action_States[index] ); index++;
    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_bypass_bitmap, Action_States[index] ); index++;
    menu_control->add_menu_entry( BURST_GRAPHICS_MENU, XmPUSHBUTTON, True, False,
                                  -1, burst_reference_bitmap, Action_States[index] );

    menu_control->add_menu_entry( BURST_LABEL_MENU, XmTITLE  );     // 0 Label Operations
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 2 Find Label...
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 7 Paste

    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmTITLE  );     // 0 Label Operations
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 2 Find Pattern...
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 6 Paste
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 8 Insert
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 9 Append
    menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 10 Delete

    return(menu_control);
}

/**
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmTITLE  );     // 0 Row Operations
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( BURST_ROW_NUM_MENU, XmPUSHBUTTON ); // 8 Delete
*/
void BurstSheet::do_number_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    BurstSheet *page = ( BurstSheet *)evm_get_info_pointer ( widget );

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( page->SelectedCells(fromRow, fromCol, toRow, toCol) != SH_ROW_SELECTION)
     {
         page->UpdateStatus("No rows are selected.");
         return;
    }
    toRow++;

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
             page->InsertActionRows();
             break;
         case 7: // Append a row
             page->AppendActionRows();
             break;
         case 8: // Delete a row
             page->DeleteActionRows();
             break;
    }

    page->Unselect();
}

void BurstSheet::setupNumMenu(int , int )
{
    int menu = BURST_ROW_NUM_MENU;

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    SelectedCells(fromRow, fromCol, toRow, toCol);

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete

    int selection_type = HasSelection();
    if(selection_type != SH_ROW_SELECTION) { return; }

    CacheCell * cell = m_adapter->GetCell(fromRow, BURST_PATTERN_COL);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep

    m_popup_menu->enable_menu_entry(menu,4); // Paste

    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,2); // Cut
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        m_popup_menu->enable_menu_entry(menu,8); // Delete

        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu,6); // Insert

            if(m_adapter->SSRowToObj(fromRow) < GetNumOfObjectRows() - 1)
            {
                m_popup_menu->enable_menu_entry(menu,7); // Append
            }
        }
    }
}

/**
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmTITLE  );     // 0 Action Operations
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmCASCADEBUTTON, True, False, BURST_ACTION_SUB_MENU ); // 2 Actions
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 3 Expr...
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( BURST_ACTION_MENU, XmPUSHBUTTON ); // 7 Paste
*/
void BurstSheet::do_action_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    BurstSheet *page = ( BurstSheet *)evm_get_info_pointer ( widget );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
        case 3: // Expr...
           page->spawnExprTool(ss_row, ss_col);
           break;

        case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 7: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;
     }
}

void BurstSheet::do_action_sub_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    BurstSheet *page = ( BurstSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    //fprintf(stderr, "%s\n", XtName (w));
    const char *pchAction = XtName (w);
    if(pchAction)
    {
        std::string strAction = std::string("Burst:") + pchAction;
        page->setAction( strAction.c_str() );
    }
}

void BurstSheet::setupActionMenu(int ss_row, int ss_col)
{
    int menu = BURST_ACTION_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Action
    m_popup_menu->disable_menu_entry(menu,3); // Expr...
    m_popup_menu->disable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste

    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "BurstSheet::setupActionMenu got spare1 %0X", spare1);

    if( !(spare1 & PS_IS_READ_ONLY) )
    {
        if( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Action

            if(!(spare1 & PS_IS_EMPTY))
            {
                m_popup_menu->enable_menu_entry(menu,3); // Expr...
            }
        }

        // if you're not empty
        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu, 5); // Cut
            m_popup_menu->enable_menu_entry(menu, 6); // Copy
        }

        m_popup_menu->enable_menu_entry(menu, 7); // Paste
    }
}

/**
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmTITLE  );     // 0 Label Operations
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 2 Find Label...
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 3 Expr...
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( BURST_LABEL_MENU, XmPUSHBUTTON ); // 7 Paste
*/
void BurstSheet::do_label_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    BurstSheet *page = ( BurstSheet *)evm_get_info_pointer ( widget );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
        case 2: // Find Label...
            page->invokeLabelFinder();
            break;

        case 3: // Expr...
            page->spawnExprTool(ss_row, ss_col);
            break;

        case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 7: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;
    }
}

void BurstSheet::setupLabelMenu(int ss_row, int ss_col)
{
    int menu = BURST_LABEL_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find Label...
    m_popup_menu->disable_menu_entry(menu,3); // Expr...
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    if( !(spare1 & PS_IS_READ_ONLY) )
    {
        if( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find Label...

            if(!(spare1 & PS_IS_EMPTY))
            {
                m_popup_menu->enable_menu_entry(menu,3); // Expr...
            }
        }

        // if you're not empty
        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu, 5); // Cut
            m_popup_menu->enable_menu_entry(menu, 6); // Copy
        }

        m_popup_menu->enable_menu_entry(menu, 7); // Paste
    }
}

/**
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmTITLE  );     // 0 Label Operations
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 2 Find Label...
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 6 Paste
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 8 Insert
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 9 Append
*     menu_control->add_menu_entry( BURST_PATTERN_MENU, XmPUSHBUTTON ); // 10 Delete
*/
void BurstSheet::do_pattern_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    BurstSheet *page = ( BurstSheet *)evm_get_info_pointer ( widget );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
        case 2: // Find Pattern...
            page->invokePatternFinder();
            break;

        case 4: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 5: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 6: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

        case 8: // Insert a row
             page->InsertActionRows();
             break;
        case 9: // Append a row
             page->AppendActionRows();
             break;
        case 10: // Delete a row
             page->DeleteActionRows();
             break;
    }
}

void BurstSheet::setupPatternMenu(int ss_row, int ss_col)
{
    int menu = BURST_PATTERN_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find Pattern...
    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste
    m_popup_menu->disable_menu_entry(menu,8); // Insert
    m_popup_menu->disable_menu_entry(menu,9); // Append
    m_popup_menu->disable_menu_entry(menu,10); // Delete

    if( ss_row < 0 || ss_col < 0 ||
        (HasSelection() == SH_NO_SELECTION && ss_row == 0) )
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for Append
    }
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        if( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find Pattern...
        }

        // if you're not empty
        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu, 4); // Cut

            if(spare1 & PS_IS_MAIN_ROW)
            {
                m_popup_menu->enable_menu_entry(menu,8); // Insert

                if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
                {
                    m_popup_menu->enable_menu_entry(menu,9); // Append
                }
            }

            m_popup_menu->enable_menu_entry(menu, 5); // Copy
        }

        m_popup_menu->enable_menu_entry(menu, 6); // Paste

        if(spare1 & PS_IS_MAIN_ROW)
        {
            m_popup_menu->enable_menu_entry(menu,10); // Delete
        }
    }
}

int BurstSheet::GetNumOfObjectRows()
{
    EVO_PatSetup *psetup;
    int burst_index;

    if(getRequiredData(&psetup, burst_index))
    {
        SharedMemory::lock shmLock;
        return psetup->GetPatternBurstNumRows(burst_index);
    }

    return 0;
}

int BurstSheet::GetNumOfDisplayRows()
{
    EVO_PatSetup *psetup;
    int burst_index;

    bool bReadOnly = true;

    if(getRequiredData(&psetup, burst_index))
    {
        SharedMemory::lock shmLock;
        bReadOnly = psetup->PatternBurstIsInherited(burst_index);
    }

    return (GetNumOfObjectRows() + (bReadOnly ? 1 : 2));
}

int BurstSheet::GetNumOfObjectCols()
{
    return BURST_NUM_COLUMNS;
}

int BurstSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

// how many categories do we have?
Boolean BurstSheet::calculate_internals()
{
    return(True);
}

bool BurstSheet::getRequiredData(EVO_PatSetup **psetup, int &burst_index)
{
    bool ret_value = false;

    BurstViewData * view = getBurstViewData();
    if(view)
    {
        // cxt contains the burst name
        BurstRowContext *cxt = (BurstRowContext*)getRowContext(0);
        if(cxt && cxt->m_name)
        {
            SharedMemory::lock shmLock;
            *psetup = (EVO_PatSetup *) TR_FindSymbol(view->GetPSetupName(), EV_PAT_SETUP);
            if(*psetup)
            {
                burst_index = (*psetup)->GetBurstIdxByName(cxt->m_name);
                ret_value = (burst_index != -1);
            }
        }
    }

    return ret_value;
}

UTL::BURST_ACTION BurstSheet::getPreviousRowAction(int ss_row)
{
    if(ss_row > 1 && ss_row < NRows())
    {
        CacheCell *cell;

        for(int row = ss_row - 1; row > 0; row--)
        {
            cell = m_adapter->GetCell(row, BURST_GRAPHICAL_COL);
            if(cell)
            {
                UTL::BURST_ACTION action = (UTL::BURST_ACTION) cell->GetSpare2();

                // skip ACTION_ERROR and ACTION_REFERENCE
                if(action == UTL::ACTION_ENTER || action == UTL::ACTION_EXIT
                   || action == UTL::ACTION_ENTER_EXIT)
                {
                    return action;
                }
            } // cell
        } // for
    }

    return UTL::ACTION_ERROR;
}

Boolean BurstSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                   Boolean isCellOp, SHUndoEvent * doEvent)
{
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    if( m_adapter == NULL ) { return(True); }

    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return True; }

    SharedMemory::lock shmLock;

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    bool isSuccess = false;
    bool needsRefresh = false;

    int row_index = m_adapter->SSRowToObj(ss_row);

    if(ss_col == BURST_PATTERN_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for pattern names.
        if (doEvent)
        {
            doEvent->SetDone(True);
        }

        int num_rows = psetup->GetPatternBurstNumRows(burst_index);
        Boolean isNewRow = (row_index >= num_rows);

        EV_String * undoData = serialize(ss_row, row_index);

        // are we adding or changing?
        if(text && *text != '\0')
        {
            if(isNewRow)
            {
                InsertRows(1, ss_row, False, -1, NULL, True);
                insertRows(ss_row, ss_row+1);
            }

            // BSB. PBE. Waiting for Peter API (change function return value from 'void' to 'bool')
            //isSuccess = psetup->SetPatternBurstRowPatternName(burst_index, row_index, text);
            // temp solution
            psetup->SetPatternBurstRowPatternName(burst_index, row_index, text);
            const char *new_text = psetup->GetPatternBurstRowPatternName(burst_index, row_index);
            isSuccess = (new_text && strcmp(text, new_text) == 0);

            if(!isSuccess)
            {
                EV_String msg;
                if(isNewRow)
                {
                    msg.sprintf("Failed to add \"%s\" to the burst.", text);
                }
                else
                {
                    msg.sprintf("Failed to set \"%s\" in the burst.", text);
                }

                UpdateStatus(msg.getSafeString());

                if(isNewRow)
                {
                    deleteRows(ss_row, ss_row+1);
                    DeleteRows(1, ss_row, False, -1, NULL, True);
                }
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, row_index, -1,
                                                   undoData, groupId, label));
                undoData = NULL;

                zapCache();
                needsRefresh = true;
            }
        }
        // else we're cutting this...
        else
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (row_index == num_rows - 1) ? False: True;
            if(!psetup->RemovePatternBurstRow(burst_index, row_index))
            {
                if(safe_got)
                {
                    EV_String msg;
                    msg.sprintf("Failed to remove \"%s\" from the burst.", safe_got);
                    UpdateStatus(msg.getSafeString());
                }
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
                                                   this, row_index, -1, undoData, groupId, label));
                undoData = NULL;

                DeleteRows(1, ss_row, False, -1, NULL, True);

                isSuccess = true;
                needsRefresh = true;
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
    else if(ss_col == BURST_ACTION_COL)
    {
        psetup->SetPatternBurstRowAction(burst_index, row_index, text);
        isSuccess = true;
    }
    else if(ss_col == BURST_START_COL)
    {
        psetup->SetPatternBurstRowStartLabel(burst_index, row_index, text);
        isSuccess = true;
    }
    else if(ss_col == BURST_END_COL)
    {
        psetup->SetPatternBurstRowEndLabel(burst_index, row_index, text);
        isSuccess = true;
    }

    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed && isSuccess)
    {
        UpdateDisplay();
        ed->FlushContents();

        // if we've changed the structure of the patternSetup object
        // then make sure we tell the browser to do something.
        if(needsRefresh)
        {
            EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
            ed->sendEvent(event);

            delete event;
            event = NULL;
        }
    }

    delete [] safe_got;
    safe_got = NULL;

    return(True);
}

Boolean BurstSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) 
    {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) 
                {
                    if(is_double_click(ss_row, ss_col, event->xbutton.time))
                    {
                        if(ss_col == BURST_PATTERN_COL && ss_row > 0 && ss_row < NRows())
                        {
                            spawnPatternTool(ss_row, ss_col);
                        }
                    }
                }
#if 0
                // show actions submenu ...
                else if ( ss_col == BURST_GRAPHICAL_COL && event->xbutton.button == 3 )
                {
                    EVO_PatSetup *psetup;
                    int burst_index;
                    if(getRequiredData(&psetup, burst_index))
                    {
                        SharedMemory::lock shmLock;

                        if(!psetup->PatternBurstIsInherited(burst_index) && m_popup_menu)
                        {
                            Unselect();
                            ChangeEntryCell(ss_row, ss_col);
                            m_popup_menu->popup_menu(BURST_GRAPHICS_MENU, (XButtonPressedEvent*)event);
                        }
                    }
                }
#endif
            }
            break;
    }
    return TRUE;
}

int BurstSheet::columnToBurstMenu(int ss_col)
{
    int ret_value = MULTIMENU_DEFAULT;

    EVO_PatSetup *psetup;
    int burst_index;
    if(getRequiredData(&psetup, burst_index))
    {
        SharedMemory::lock shmLock;
        if(psetup->PatternBurstIsInherited(burst_index))
        {
            return MULTIMENU_DEFAULT;
        }
    }

    if(HasSelection() == SH_ROW_SELECTION || ss_col == BURST_ROW_NUM_COL)
    {
        return BURST_ROW_NUM_MENU;
    }
    else
    {
        switch(ss_col)
        {
            case BURST_ACTION_COL:
                return BURST_ACTION_MENU;
            case BURST_START_COL:
            case BURST_END_COL:
                return BURST_LABEL_MENU;
            case BURST_PATTERN_COL:
                return BURST_PATTERN_MENU;
        }
    }

    return MULTIMENU_DEFAULT;
}

void BurstSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    //SharedMemory::lock shmLock;
    //EVO_PatSetup *psetup;
    //int burst_index;
    //if(!getRequiredData(&psetup, burst_index) || psetup->PatternBurstIsInherited(burst_index)) { return; }

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

    //if((mouse_row >= 0 || mouse_col >= 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    if((mouse_row != 0 || mouse_col != 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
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

                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;

            if ( mouse_col == 0  )
            {
                SelectRows(mouse_row, mouse_row);
            }
        }

        // for now until we get a final answer, the column must match - exception the row column
        if(fromCol != BURST_ROW_NUM_COL && fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToBurstMenu(mouse_col);
        switch(menu_to_use)
        {
            case BURST_ROW_NUM_MENU:
                setupNumMenu(mouse_row, mouse_col);
                break;
            case BURST_ACTION_MENU:
                setupActionMenu(mouse_row, mouse_col);
                break;
            case BURST_LABEL_MENU:
                setupLabelMenu(mouse_row, mouse_col);
                break;
            case BURST_PATTERN_MENU:
                setupPatternMenu(mouse_row, mouse_col);
                break;
            default:
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

void BurstSheet::spawnPatternTool(int ss_row, int ss_col)
{
    const char * name = getCellObjectText(ss_row, ss_col, ev_ShowValue,False);
    if(name)
    {
        SharedMemory::lock shmLock;
        BaseSymbol * bs = TR_FindSymbol(name);
        if (bs)
        {
            EV_Comm * comm = get_ev_comm(bs);
            if (comm && bs)
            {
                comm->set_uif1(0); // if we ever want to send the segment....
                comm->set_uif2(0); // which vector?
                if ( comm->examine_object ( bs ) )
                {
                    psetToolApp->SetWatchCursor(True);
                    return;
                }
            }
        }
    }
}

void BurstSheet::InsertMainRow(int row_index)
{
    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "BurstSheet::InsertMainRow(%d)", row_index);   
    psetup->InsertPatternBurstRow(burst_index, row_index);
}

void BurstSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed) { ed->FlushContents(); } // for CharEngineSheet too
}

void BurstSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed) { ed->FlushContents(); } // for CharEngineSheet too
}

// does not include toRow
void BurstSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }
    if(m_adapter == NULL) { return; }

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;

    bool succeeded = true;
    int row_index = m_adapter->SSRowToObj(fromRow);

    if(atEnd) row_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = psetup->InsertPatternBurstRow(burst_index, row_index);
    }

    psetToolApp->SetWatchCursor(False);
}

// does not include toRow
void BurstSheet::deleteRows(int fromRow, int toRow)
{
    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }
    if(m_adapter == NULL) { return; }

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;
    bool succeeded = true;
    int row_index = m_adapter->SSRowToObj(fromRow);

    psetToolApp->SetWatchCursor(True);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        psetup->RemovePatternBurstRow(burst_index, row_index);
    }

    psetToolApp->SetWatchCursor(False);
}

Boolean BurstSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
    if(m_adapter == NULL) { return False; }

    fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

void BurstSheet::InsertActionRows()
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
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;

            int num_rows = toMainRow - fromMainRow;
            InsertRows(toRow - fromRow, fromRow, False,-1, NULL,True);
            ProcessInsertRows(num_rows, fromRow);

            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
            Unselect();

            refreshBrowser();
        }
    }
}

void BurstSheet::AppendActionRows()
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
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;

            InsertRows(toRow - fromRow, NRows()-1, False, -1, NULL,True);
            insertRows(fromRow, fromRow+num_rows, True);

            UpdateDisplay();
            BurstEditor * ed = (BurstEditor*)GetEditor();
            if(ed) { ed->FlushContents(); } // for CharEngineSheet too

            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
            Unselect();

            refreshBrowser();
        }
    }
}

void BurstSheet::DeleteActionRows()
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
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            DeleteRows(toRow - fromRow, fromRow, False, -1, NULL, True);
            ProcessDeleteRows(num_rows, fromRow);

            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
            Unselect();

            refreshBrowser();
        }
    }

}

void BurstSheet::refreshBrowser()
{
    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed == NULL) { return; }

    // if we've changed the structure of the patternSetup object
    // then make sure we tell the browser to do something.
    EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
    ed->sendEvent(event);

    delete event;
    event = NULL;
}

void BurstSheet::EntryCellChange(int ss_row, int ss_col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed == NULL){return;}

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)  {return;}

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

    UpdateStatus("");

    BurstViewData *pView = getBurstViewData();
    if(pView)
    {
        BurstRowContext *pCxt = (BurstRowContext *) getRowContext(0);
        if(pCxt && pCxt->m_name)
        {
            SharedMemory::lock shmLock;
            EVO_PatSetup * psetup = (EVO_PatSetup *) TR_FindSymbol(pView->GetPSetupName(), EV_PAT_SETUP);
            if(ss_row > 0 && m_adapter && psetup) // except heading
            {
                int burst_idx = psetup->GetBurstIdxByName(pCxt->m_name);
                if(burst_idx != -1)
                {
                    int row_index = m_adapter->SSRowToObj(ss_row);
                    if(row_index < psetup->GetPatternBurstNumRows(burst_idx))
                    {
                        const char *info = psetup->GetPatternBurstRowStatusMessage(burst_idx, row_index);

                        if(info && *info)
                        {
                            EV_String msg;
                            msg.sprintf("%s", info);
                            UpdateStatus(msg.getSafeString());
                        }
                    }
                } // if(burst_idx != -1)
            }
        } // if(pCxt)
    } // if(pView)
}

PSetXMLEvtHandler * BurstSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new PBurstXmlParser(this);
}

EV_String * BurstSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    if (main_row < 0) { return rtval; }
    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return rtval; }

    SharedMemory::lock shmLock;

    int num_rows = psetup->GetPatternBurstNumRows(burst_index);

    const char *action_str = NULL;
    const char *start_label_str = NULL;
    const char *pattern_str = NULL;
    const char *end_label_str = NULL;

    if(main_row < num_rows)
    {
        action_str = psetup->GetPatternBurstRowAction(burst_index, main_row, ev_ShowExpr);
        start_label_str = psetup->GetPatternBurstRowStartLabel(burst_index, main_row, ev_ShowExpr);
        pattern_str = psetup->GetPatternBurstRowPatternName(burst_index, main_row);
        end_label_str = psetup->GetPatternBurstRowEndLabel(burst_index, main_row, ev_ShowExpr);
    }

    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<PatternName>";
    output += (pattern_str ? pattern_str : "");
    output += "</PatternName>\n";
    if(action_str)
    {
        output += "<ActionName>";
        output += action_str;
        output += "</ActionName>\n";
    }
    if(start_label_str)
    {
        output += "<StartLabel>";
        output += start_label_str;
        output += "</StartLabel>\n";
    }
    if(end_label_str)
    {
        output += "<EndLabel>";
        output += end_label_str;
        output += "</EndLabel>\n";
    }
    output += "</MainRow>\n";

    //fprintf(stderr, "BurstSheet::serialize:\n%s\n", rtval->getSafeString());

    return(rtval);
}

void BurstSheet::SetAction(int ss_row, const char *action_name)
{
    if(action_name == NULL || m_adapter == NULL) { return; }
    int row_index = m_adapter->SSRowToObj(ss_row);

    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }

    SharedMemory::lock shmLock;

    if(row_index < 0 || row_index >= psetup->GetPatternBurstNumRows(burst_index))
    {
        return;
    }

    psetup->SetPatternBurstRowAction(burst_index, row_index, action_name);
}

void BurstSheet::setAction(const char *action_name)
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
    }

    if(action_name)
    {
        SetCellText(ss_row, BURST_ACTION_COL, action_name);
    }
}

void BurstSheet::SetLabel(int ss_row, const char *label, bool bStart)
{
    if(label == NULL || m_adapter == NULL) { return; }
    int row_index = m_adapter->SSRowToObj(ss_row);

    EVO_PatSetup *psetup;
    int burst_index;
    if(!getRequiredData(&psetup, burst_index)) { return; }

    SharedMemory::lock shmLock;

    if(row_index < 0 || row_index >= psetup->GetPatternBurstNumRows(burst_index))
    {
        return;
    }

    if(bStart)
    {
        psetup->SetPatternBurstRowStartLabel(burst_index, row_index, label);
    }
    else
    {
        psetup->SetPatternBurstRowEndLabel(burst_index, row_index, label);
    }
}

Boolean BurstSheet::DoCustomCut()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            return False; // we'll not do anything w/ this
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;
    toCol++;

    // reverseDeleteSelected will recalculate the selected.
    if ( fromCol <= BURST_PATTERN_COL && toCol >= BURST_PATTERN_COL)
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            for (int i = 0; i < num_rows; i++)
            {
                const char *pStr = GetCellText(fromRow, BURST_PATTERN_COL);
                if(pStr && *pStr == '\0')
                {
                    fromRow++; // skip blank ("") Pattern cells
                }
                else
                {
                    SetCellText(fromRow, BURST_PATTERN_COL, "", groupId, "Cut" ,True);
                }
            }
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }

    return False;
}

//******************************************************************************
//
//     C H A R E N G I N E    S   H   E   E   T
//
//******************************************************************************
CharEngineSheet::CharEngineSheet(EW_Editor* ed,Arg args[], Cardinal ac,
                                 Widget sheet, Gcm *gcm, int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, CHAR_ENGINE_NUM_COLUMNS),
    m_adapter(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  ViewSheetAdapter();

    SetColMinWidth(50);

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[CHAR_ENGINE_NUM_COLUMNS] = 
    {
        MIN_CE_WIDTH * 3,  // Num Rows label (read only)
        MIN_CE_WIDTH,      // Num Rows value
        MIN_CE_WIDTH * 2,  // Ignore Count label (read only)
        MIN_CE_WIDTH * 2   // Ignore Count value
    };
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

CharEngineSheet::~CharEngineSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}

/// Get the applications browser view data
BurstViewData * CharEngineSheet::getBurstViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){
        return(BurstViewData *)app->GetViewData(EW_PATTERN_BURST_EDITOR, NULL);
    }
    return(NULL);
}

void CharEngineSheet::SetBestGuessColWidths()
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
        if(GetCellLocation(rr, 0, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[0] = PSET_DEFAULT_MIN_COL_WIDTH;

    for(int cc = 0; cc < num_cols; cc++  )
    {
        int textWidth = MIN_CE_WIDTH;// by default I'm not going smaller than this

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
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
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
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }

        if(cc == 0)
        {
            textWidth = maxWidth(MIN_CE_WIDTH * 3, textWidth);
        }
        else if(cc == 2 || cc == 3)
        {
            textWidth = maxWidth(MIN_CE_WIDTH * 2, textWidth);
        }

        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// zap the cache
void CharEngineSheet::zapCache()
{
    if(m_adapter) m_adapter->Zap();
}

const char* CharEngineSheet::getCellObjectText(int ss_row, int ss_col,
                                               ev_ExprDisplayMode displayMode,
                                               Boolean autoCreateOK )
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

Boolean CharEngineSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "CharEngineSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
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

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "CharEngineSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);
    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "CharEngineSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if(!(spare1 & PS_IS_EMPTY) &&
       (entry_id == COPY_MENU_ID || (entry_id == CUT_MENU_ID && !(spare1 & PS_IS_READ_ONLY))))
    {
        return True;
    }

    if(!(spare1 & PS_IS_READ_ONLY) && entry_id == PASTE_MENU_ID)
    {
        return True;
    }

    return False;
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void CharEngineSheet::makeCell(int ss_row, int ss_col)
{
    if(ss_row < 0 || ss_row >= CHAR_ENGINE_NUM_ROWS || ss_col < 0 || ss_col >= CHAR_ENGINE_NUM_COLUMNS )
    {
        return;
    }

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return; }

    if( m_adapter == NULL ) { return; }

    BurstViewData * view = getBurstViewData();
    if(view == NULL) { return; }

    // cxt contains the burst name
    BurstRowContext *cxt = (BurstRowContext*)getRowContext(0);
    if(cxt == NULL || cxt->m_name == NULL) { return; }

    SharedMemory::lock shmLock;
    EVO_PatSetup * psetup = (EVO_PatSetup *) TR_FindSymbol(view->GetPSetupName(), EV_PAT_SETUP);
    if( psetup == NULL ) { return; }

    int burst_idx = psetup->GetBurstIdxByName(cxt->m_name);
    if( burst_idx == -1 ) { return; }

    bool bReadOnly = psetup->PatternBurstIsInherited(burst_idx);
    int spare_1 = PS_IS_DEFAULT;
    shJustifyType eJustType = (ss_col == 1 || ss_col == 3) ? SH_LEFT_JUSTIFY : SH_RIGHT_JUSTIFY;

    CacheCellBuilder builder;
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    ev_ExprDisplayMode mode = app->GetDisplayMode();
    const char * display_string = NULL;
    const char * cmd_string = NULL;
    const char * val_string = NULL;

    if(ss_row == 0)
    {
        bReadOnly |= (ss_col != 3);

        switch (ss_col)
        {
        case 0:
            {
                display_string = "Executable Rows";
                cmd_string = display_string;
                val_string = display_string;
            }
            break;
        case 1:
            {
                int num_pburst_exec_rows = psetup->GetPatternBurstNumExecutableRows(burst_idx);

                static char buff[24];
                sprintf(buff, "%d", num_pburst_exec_rows);

                display_string = buff;
                cmd_string = display_string;
                val_string = display_string;
            }
            break;
        case 2:
            {
                display_string = "Ignore Count";
                cmd_string = display_string;
                val_string = display_string;
            }
            break;
        case 3:
            {
                display_string = psetup->GetPatternBurstIgnoreCount(burst_idx, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternBurstIgnoreCount(burst_idx, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternBurstIgnoreCount(burst_idx, ev_ShowValue);
                }
            }
            break;
        }
    }
    else // ss_row == 1
    {
        bReadOnly |= (ss_col == 0 || ss_col == 2);

        switch (ss_col)
        {
        case 0:
            {
                display_string = "Single Row Execution";
                cmd_string = display_string;
                val_string = display_string;
            }
            break;
        case 1:
            {
                display_string = psetup->GetPatternBurstSingleRowExecution(burst_idx, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternBurstSingleRowExecution(burst_idx, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternBurstSingleRowExecution(burst_idx, ev_ShowValue);
                }
            }
            break;
        case 2:
            {
                display_string = "Stop Count";
                cmd_string = display_string;
                val_string = display_string;
            }
            break;
        case 3:
            {
                display_string = psetup->GetPatternBurstStopCount(burst_idx, mode);
                if(mode != ev_ShowExpr)
                {
                    cmd_string = psetup->GetPatternBurstStopCount(burst_idx, ev_ShowExpr);
                }
                if(mode != ev_ShowValue)
                {
                    val_string = psetup->GetPatternBurstStopCount(burst_idx, ev_ShowValue);
                }
            }
            break;
        }
    }

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
    builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));

    if(bReadOnly)
    {
        Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));

        spare_1 = PS_IS_READ_ONLY;
    }

    builder.GetStringAttribute( ATTR_CMD_STRING, &display_string);
    if(display_string == NULL || *display_string == '\0')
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

evm_multimenu * CharEngineSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 1 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( CHAR_ENGINE_MENU, "charEngineMenu", (XtCallbackProc)CharEngineSheet::do_charEngine_menu);

    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmTITLE  ); // 0 Edit
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 4 Paste

    return(menu_control);
}

int CharEngineSheet::GetNumOfObjectRows()
{
    return 2;
}

int CharEngineSheet::GetNumOfDisplayRows()
{
    return GetNumOfObjectRows();
}

int CharEngineSheet::GetNumOfObjectCols()
{
    return CHAR_ENGINE_NUM_COLUMNS;
}

int CharEngineSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

// how many categories do we have?
Boolean CharEngineSheet::calculate_internals()
{
    return(True);
}

void CharEngineSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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
        }
    }
}

void CharEngineSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if((mouse_row != 0 || mouse_col != 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {         
            // There is a selection, is our point in the selection?
            if ( (mouse_row < fromRow) || (mouse_row > toRow) 
                 || (mouse_col < fromCol) || (mouse_col > toCol) )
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

        menu_to_use = toCharEngineMenu(mouse_row, mouse_col);
        if(menu_to_use == CHAR_ENGINE_MENU)
        {
            setupCharEngineMenu(mouse_row, mouse_col);
        }
    }

    if(m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

int CharEngineSheet::toCharEngineMenu(int ss_row, int ss_col)
{
    if(m_adapter)
    {
        CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
        int spare1 = PS_IS_READ_ONLY;
        if(cell) { spare1 = cell->GetSpare1(); }

        if(!(spare1 & PS_IS_READ_ONLY))
        {
            return CHAR_ENGINE_MENU;
        }
    }

    return MULTIMENU_DEFAULT;
}

/**
*     menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmTITLE  ); // 0 Edit
*     menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 4 Paste
*/
void CharEngineSheet::setupCharEngineMenu(int ss_row, int ss_col)
{
    int menu = CHAR_ENGINE_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        if(!(spare1 & PS_IS_READ_ONLY))
        {
            m_popup_menu->enable_menu_entry(menu, 2); // Cut
        }

        m_popup_menu->enable_menu_entry(menu, 3); // Copy
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu, 4); // Paste
    }
}

void CharEngineSheet::EntryCellChange(int , int )
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed == NULL){return;}

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)  {return;}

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

/**
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmTITLE  ); // 0 Edit
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CHAR_ENGINE_MENU, XmPUSHBUTTON ); // 4 Paste
*/
void CharEngineSheet::do_charEngine_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    CharEngineSheet *page = ( CharEngineSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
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
    }
}

Boolean CharEngineSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                        Boolean isCellOp, SHUndoEvent * doEvent)
{
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return(True); }

    if( m_adapter == NULL ) { return(True); }

    BurstViewData * view = getBurstViewData();
    if(view == NULL) { return(True); }

    // cxt contains the burst name
    BurstRowContext *cxt = (BurstRowContext*)getRowContext(0);
    if(cxt == NULL || cxt->m_name == NULL) { return(True); }

    SharedMemory::lock shmLock;
    EVO_PatSetup * psetup = (EVO_PatSetup *) TR_FindSymbol(view->GetPSetupName(), EV_PAT_SETUP);
    if( psetup == NULL ) { return(True); }

    int burst_idx = psetup->GetBurstIdxByName(cxt->m_name);
    if( burst_idx == -1 || psetup->PatternBurstIsInherited(burst_idx) ) { return(True); }

    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    bool isSuccess = false;

    if(ss_row == 0 && ss_col == 3)
    {
        psetup->SetPatternBurstIgnoreCount(burst_idx, text);
        isSuccess = true;
    }
    else if(ss_row == 1)
    {
        if(ss_col == 1)
        {
            psetup->SetPatternBurstSingleRowExecution(burst_idx, text);
            isSuccess = true;
        }
        else if(ss_col == 3)
        {
            psetup->SetPatternBurstStopCount(burst_idx, text);
            isSuccess = true;
        }
    }

    BurstEditor * ed = (BurstEditor*)GetEditor();
    if(ed && isSuccess)
    {
        ed->FlushContents();
    }

    return(True);
}

//******************************************************************************
//
//     PBurstXmlParser
//
//******************************************************************************
PBurstXmlParser::PBurstXmlParser(BurstSheet *sheet ) 
  : PSetXMLEvtHandler(sheet), m_pattern_string(NULL)
{
}

PBurstXmlParser::~PBurstXmlParser()
{
    _sheet = NULL;
    if(m_pattern_string)
    {
        delete [] m_pattern_string;
        m_pattern_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void PBurstXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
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
    else if ( m_element.compare ( "PatternName" ) ==  0 )
    {
        if(m_pattern_string)
        {
            delete [] m_pattern_string;
            m_pattern_string = NULL;
        }
    }
    else if ( m_element.compare ( "ActionName" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
    }
    else if (m_element.compare("StartLabel") == 0)
    {
    }
    else if (m_element.compare("EndLabel") == 0)
    {
    }
}

/**  
    @param name  element tag name
 */
void PBurstXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )
    {
        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "PatternName" ) ==  0 )
    {
        if(m_pattern_string == NULL)
        {
            BurstSheet * sheet = (BurstSheet*)_sheet;

            sheet->SetCellText(m_sheet_row, BURST_PATTERN_COL, "", m_group_id, m_label);
        }
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "ActionName" ) ==  0 )
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("StartLabel") == 0)
    {
        nextElement = "MainRow";
    } 
    else if (m_element.compare("EndLabel") == 0)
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
void PBurstXmlParser::OnCharacterData(const XML_Char* data, int len)
{
    int nn = 0;
    char *pb_buff = new char[len+1];
    for ( nn=0; nn<len+1; nn++ ) pb_buff[nn] = '\0';
    strncpy (pb_buff, data, len); // capture the data

    removeWhiteSpace (pb_buff); // remove what we dont need ...

    if (strlen (pb_buff) == 0 )
    {
        delete [] pb_buff;
        return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )
    {
        m_mode = atoi(pb_buff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
        m_sheet_row = atoi(pb_buff);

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
    else if ( m_element.compare ( "ActionName" ) ==  0 )
    {
        BurstSheet* sheet = (BurstSheet*)_sheet;
        if(sheet)
        {
            sheet->SetAction(m_sheet_row, pb_buff);
        }
    }
    else if ( m_element.compare ( "PatternName" ) ==  0 )
    {
        BurstSheet* sheet = (BurstSheet*)_sheet;
        if(m_pattern_string)
        {
            delete [] m_pattern_string;
            m_pattern_string = NULL;
        }
        m_pattern_string = SHStrDup(pb_buff);

        if(sheet)
        {
            sheet->SetCellText(m_sheet_row, BURST_PATTERN_COL, pb_buff, m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);

            // reset the entry cell incase SetCellText changes the row numbers
            sheet->ChangeEntryCell(m_sheet_row, BURST_PATTERN_COL);// reset to the currently active cell
        }
    }
    else if (m_element.compare("StartLabel") == 0)
    {
        BurstSheet* sheet = (BurstSheet*)_sheet;
        if(sheet)
        {
            sheet->SetLabel(m_sheet_row, pb_buff, true);
        }
    } 
    else if (m_element.compare("EndLabel") == 0)
    {
        BurstSheet* sheet = (BurstSheet*)_sheet;
        if(sheet)
        {
            sheet->SetLabel(m_sheet_row, pb_buff, false);
        }
    } 

    delete [] pb_buff;
    pb_buff = NULL;
}

