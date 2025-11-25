////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h>
#include <Xm/Scale.h>

#ifndef _tool_frames_hxx_
#endif

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

const char WFS_ROW_NUMBER_COL = 0;
const char WFS_NAME_COL = WFS_ROW_NUMBER_COL + 1;
const char WFS_PINS_COL = WFS_NAME_COL + 1;

const int WFS_NUM_COLUMNS = 3; // if this value changes, update the array we send SetColMinWidths

const char *WAVEFORM_FORMAT_SET_TITLE = "WaveformFormatSet";

const char WFS_ROW_NUMBER_MENU = 0;
const char WFS_NAME_MENU = WFS_ROW_NUMBER_MENU + 1;
const char WFS_PINS_MENU = WFS_NAME_MENU + 1;

const char * formatset_list_headings[] =
{
    "", "FormatSet", "Pins"
};

EW_Editor * waveformFormatSetBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget) toolkit_data;
    // allows the WaveformFormatSetEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if(parent && context && context->m_editor_type == EW_WAVEFORM_FORMAT_SET_EDITOR && molo && gcm)
    {
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {
            return(NULL);
        }

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){
            return(NULL);
        }

        WaveformFormatSetEditor * ed = new WaveformFormatSetEditor(molo,parent, context, gcm);
        WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)ed->GetSheet();
        if(sheet)
        {
            sheet->SetUndoList(appTool->GetUndoList());
            // update the sheet and default FormatSet
            ed->ShowContents();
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

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
WaveformFormatSetViewData::WaveformFormatSetViewData(PSetupToolApp *app)
  : EditorViewData(app), m_current_context(NULL)
{
    clearView();
}

WaveformFormatSetViewData::~WaveformFormatSetViewData()
{
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
}

EW_Context * WaveformFormatSetViewData::MakeEditorContext() 
{
    return(new WaveformFormatSetRowContext(GetContextName(), this));
}

/// helper function to get the pattern setup name from the tree
const char * WaveformFormatSetViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return(NULL);
}

// this is the application's browser data source. So we make our own copy
void WaveformFormatSetViewData::ContextChanged(const EW_Context * cxt)
{
    SharedMemory::lock shmLock;

    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
    if(cxt) m_current_context = new WaveformFormatSetRowContext(cxt->m_name, this);
}

void WaveformFormatSetViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_WAVEFORM_FORMAT_SET_EDITOR) { return; }
    WaveformFormatSetEditor * fslEd = (WaveformFormatSetEditor*)ed;

    WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)fslEd->GetSheet();
    if(sheet == NULL){return;}

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;

    Widget vsb = fslEd->GetVSB();
    if(vsb)
    {
        XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
        if(m_vsb) ++m_vsb;
    }
    Widget hsb = fslEd->GetHSB();
    if(hsb)
    {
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
}

void WaveformFormatSetViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_WAVEFORM_FORMAT_SET_EDITOR) { return; }
    WaveformFormatSetEditor * fslEd = (WaveformFormatSetEditor*)ed;

    fslEd->ShowContents();


    WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)fslEd->GetSheet();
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

//******************************************************************************
//
//     F O R M A T S E T   R O W   C O N T E X T 
//
//******************************************************************************
// this designates the row context for the timing List 
WaveformFormatSetRowContext::WaveformFormatSetRowContext(const char * wfs_name, WaveformFormatSetViewData* sharedWFSView)
: EW_Context(wfs_name, EV_UWAVEFORM_TABLE, EW_WAVEFORM_FORMAT_SET_EDITOR), _sharedWFSView(sharedWFSView)
{
}

WaveformFormatSetRowContext::~WaveformFormatSetRowContext()
{
}

//******************************************************************************
//
//      F O R M A T S E T   E D I T O R
//
//******************************************************************************
WaveformFormatSetEditor::WaveformFormatSetEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor(lo, context, EW_WAVEFORM_FORMAT_SET_EDITOR), m_waveformFormatSet_sheet(NULL), m_formatset_finder(NULL)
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

    _editorWid = XmCreateForm(parent,(String)"WaveformFormatSetForm",args, ac);
    XtManageChild(_editorWid);


    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "WaveformFormatSetTitle", this);
        SetTitleString(WAVEFORM_FORMAT_SET_TITLE);
    }

    if(!HasTitle()&& _titleBarWid)
        XtUnmanageChild(_titleBarWid);

    const int formatset_list_cntrl_height = 35;
    const int elementsHeight = 32;
    const int offset = 5;

    ac = 0;
    XtSetArg(args[ac], XmNheight, formatset_list_cntrl_height); ac++;
    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;

    _control_form = XmCreateForm(_editorWid,(String)"WaveformFormatSetControlForm",args, ac);
    XtManageChild(_control_form);

    XmString tmp;

    // create "Default FormatSet:" button
    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Default FormatSet:" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, offset); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;

    _default_formatset_btn = XmCreatePushButton(_control_form,(String)"defaultFormatSetButton",args, ac);
    XtManageChild(_default_formatset_btn);
    XmStringFree(tmp);
    XtAddCallback(_default_formatset_btn, XmNactivateCallback, select_def_formatset_cb, (XtPointer)this);

    // create _default_formatset_txt
    ac = 0;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightOffset, offset); ac++;
    XtSetArg(args[ac], XmNleftOffset, offset); ac++;
    XtSetArg(args[ac], XmNleftWidget, _default_formatset_btn); ac++;
    XtSetArg(args[ac], XmNheight, elementsHeight); ac++;
    XtSetArg(args[ac], XmNcursorPositionVisible, true); ac++;
    XtSetArg(args[ac], XmNeditable, true); ac++;

    _default_formatset_txt = XmCreateTextField(_control_form,(String)"defaultFormatSetText",args, ac);
    XtManageChild(_default_formatset_txt);
    XtAddCallback(_default_formatset_txt, XmNactivateCallback, def_formatset_change_cb, (XtPointer)this);

    ///////////////////////////////////////////////////////////////////
    ////////////// Sheet //////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopWidget, _control_form); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, offset); ac++;
    XtSetArg(args[ac], XmNtopOffset, offset); ac++;
    XtSetArg(args[ac], XmNbottomOffset, HasResize()?5:0); ac++;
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

    m_waveformFormatSet_sheet = new WaveformFormatSetSheet(this, args, ac, spreadsheet, g_gcm);
}

WaveformFormatSetEditor::~WaveformFormatSetEditor()
{
    if(m_waveformFormatSet_sheet)
    {
        Widget wid = m_waveformFormatSet_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_waveformFormatSet_sheet;
        m_waveformFormatSet_sheet = NULL;
    }

    if(m_formatset_finder)
    {
        delete m_formatset_finder;
        m_formatset_finder = NULL;
    }
}

Boolean WaveformFormatSetEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet *) GetSheet();

    if(sheet)
    {
        return sheet->IsAllowed(entry_id);
    }

    return False;
}

void WaveformFormatSetEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == COPY_MENU_ID ||
       value->_entry_id == CUT_MENU_ID ||
       value->_entry_id == PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}

void WaveformFormatSetEditor::ShowContents(Boolean suppressUpdates)
{
    if(!suppressUpdates)
    {
        WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet *) GetSheet();

        if(sheet)
        {
            sheet->UpdateDisplay();
            sheet->FlushContents();
        }
    }

    EW_Context * cxt = GetContext();
    UNO_WaveformTable *pWaveformTable = NULL;

    SharedMemory::lock shmLock;

    if(cxt)
    {
        pWaveformTable = GetWaveformTableObject(cxt);
    }

    if(pWaveformTable == NULL)
    {
        return;
    }

    const char* def_formatset_str = pWaveformTable->GetDefaultFormatSetName();
    if(_default_formatset_txt)
    {
        XmTextSetString(_default_formatset_txt,
                        def_formatset_str ? (char *)def_formatset_str : (char *)"");
    }
}

void WaveformFormatSetEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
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

        WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet *) GetSheet();
        if( sheet == NULL){
            return;
        }

        if(sheet->GetSheetAdapter() == NULL){
            return;
        }

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "WaveformFormatSetEditor::onMenuSelect got event %d", entry_id);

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

void WaveformFormatSetEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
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

        WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet *) GetSheet();
        if( sheet == NULL){
            return;
        }

        if(sheet->GetSheetAdapter() == NULL){
            return;
        }

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "WaveformFormatSetEditor::onToolbarSelect got event %d", entry_id);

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

void WaveformFormatSetEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);

    WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet *) GetSheet();

    if(sheet)
    {
        sheet->UpdateDisplay();
    }
}

void WaveformFormatSetEditor::AbortDialogs()
{
    if(m_formatset_finder)
    {
        m_formatset_finder->Hide();
    }

    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }
}

void WaveformFormatSetEditor::DisableDialogs(Boolean enable)
{
    if(m_formatset_finder)
    {
       Widget wid = m_formatset_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }

       wid = m_formatset_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }
    }

    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }
}

void WaveformFormatSetEditor::ShowFinder()
{
    if(m_formatset_finder == NULL)
    {
        m_formatset_finder = new ev_object_finder( _editorWid );
        m_formatset_finder->SetApplicationData(this);
        m_formatset_finder->SetCallback(XmNokCallback, set_def_formatset_cb);
    }

    m_formatset_finder->ClearList(); // to force a remapping
    m_formatset_finder->Show(EV_FORMAT_SET);
}

void  WaveformFormatSetEditor::select_def_formatset_cb( Widget, XtPointer map_ptr, XtPointer )
{
    WaveformFormatSetEditor * ed = (WaveformFormatSetEditor *) map_ptr;
    if(ed)
    {
        ed->ShowFinder();
    }
}

void WaveformFormatSetEditor::set_def_formatset_cb( Widget, XtPointer client, XtPointer)
{
    WaveformFormatSetEditor * ed = NULL;
    ev_object_finder * finder = (ev_object_finder*)client;
    if(finder)
    {
        ed = (WaveformFormatSetEditor*)finder->GetApplicationData();
    }
    if(ed)
    {
        Widget textWidget = finder->GetSelectionBoxChild( XmDIALOG_TEXT );
        if(textWidget)
        {
            char *text = XmTextGetString(textWidget);
            if(text)
            {
                XmTextSetString(ed->_default_formatset_txt, text);
                ed->DefFormatSetChange();

                XtFree(text);
            }
        }
    }
}

void WaveformFormatSetEditor::DefFormatSetChange()
{
    EW_Context * cxt = GetContext();
    UNO_WaveformTable *pWaveformTable = NULL;
    SharedMemory::lock shmLock;
    if(cxt) { pWaveformTable = GetWaveformTableObject(cxt); }
    if(pWaveformTable == NULL) { return; }

    char* text = XmTextGetString(_default_formatset_txt);

    const char *got = pWaveformTable->GetDefaultFormatSetName();
    if ( got == NULL && text && strlen(text) == 0 ) { return; }

    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {   //have contents, current and new equal contents
        if (strcmp ( got, text ) == 0 ) {
            return; // just return, there is no change, do not tell the object.
        }
    }

    bool isSuccess = false;

    if(text)
    {
        // sbadalya 151085 02-19-2014
        //  make sure that is existing formatset object
        if(*text != '\0' && TR_FindSymbol(text, EV_FORMAT_SET) == NULL)
        {
            // if the formatset object doesn't exist, then report the error
            // show error because this isn't already handled by the ErrorTool
            NonExistingObjMsg("FormatSet", text);
        }
        else
        {
            isSuccess = pWaveformTable->SetDefaultFormatSet(text);
        }

        XtFree(text);
    }

    text = (char*)pWaveformTable->GetDefaultFormatSetName();

    XmTextSetString( _default_formatset_txt, (char *) (text ? text : "") );

    // if we've changed the structure of the patternSetup object (i.e., change default formatset)
    // then make sure we tell the browser to do something.
    if(isSuccess) { RefreshBrowser(); }
}

void  WaveformFormatSetEditor::def_formatset_change_cb( Widget, XtPointer map_ptr, XtPointer )
{
    WaveformFormatSetEditor * ed = (WaveformFormatSetEditor *) map_ptr;
    if(ed)
    {
        ed->DefFormatSetChange();
    }
}

void WaveformFormatSetEditor::RefreshBrowser()
{
    // if we've changed the structure of the patternSetup object (i.e., add/delete FormatSet)
    // then make sure we tell the browser to do something.
    EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
    sendEvent(event);

    delete event;
    event = NULL;
}

//******************************************************************************
//
//      W A V E F O R M F O R M A T S E T   S H E E T
//
//******************************************************************************
WaveformFormatSetSheet::WaveformFormatSetSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, 1, 3), m_adapter(NULL), m_formatset_finder(NULL)
{
    m_adapter = new  WaveformFormatSetSheetAdapter();

    m_icons = new pm_cache(sheet);
    m_icons->load_xpm_data ((char**) FORMAT_SET_XPM, FORMAT_SET_ICON );

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[] = 
    {
        20,        // Num
        150,    // FormatSet
        250        // Pins
    };

    SetColMinWidths((const int*)&minWidths, True, 0, INT_MAX, False, True);

    SetScrollRow(1); // so that the column drag cursors show up properly

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

WaveformFormatSetSheet::~WaveformFormatSetSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    if( m_formatset_finder ) delete m_formatset_finder;
    m_formatset_finder = NULL;

    if( m_icons ) delete m_icons;
    m_icons = NULL;
}

void WaveformFormatSetSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

void WaveformFormatSetSheet::AbortDialogs()
{
    if(m_formatset_finder)
    {
        m_formatset_finder->Hide();
    }
}

void WaveformFormatSetSheet::DisableDialogs(Boolean enable)
{
    if(m_formatset_finder)
    {
        Widget wid = m_formatset_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }

        wid = m_formatset_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
        if(wid && XtIsManaged(wid))
        {
            XtSetSensitive(wid, enable);
        }
    }
}

void WaveformFormatSetSheet::invokeFormatSetFinder()
{
    if(m_formatset_finder == NULL)
    {
        m_formatset_finder = new ev_object_finder(GetWidget());
        m_formatset_finder->SetApplicationData(this);
    }

    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
        return;
    }
    const char * seed = GetCellText(ss_row, WFS_NAME_COL);
    m_formatset_finder->ClearList(); // to force a remapping
    m_formatset_finder->Show(EV_FORMAT_SET, changeFormatSetCB, "FormatSets", seed?seed: "" );
}

void WaveformFormatSetSheet::changeFormatSetCB(Widget, XtPointer clientData, XtPointer)
{
    ev_object_finder * objFinder = (ev_object_finder*)clientData;
    if(objFinder)
    {
        WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)objFinder->GetApplicationData();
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
        sheet->SetCellText(ss_row, WFS_NAME_COL, text?text:"");

        if(text)
        {
            XtFree(text);
            text = NULL;
        }
        objFinder->Hide();
    }
}

evm_multimenu * WaveformFormatSetSheet::create_popup_menu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 3 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( WFS_ROW_NUMBER_MENU, "formatSetListNumMenu", (XtCallbackProc)WaveformFormatSetSheet::do_number_menu);
    menu_control->add_menu( WFS_NAME_MENU, "formatSetListNameMenu", (XtCallbackProc)WaveformFormatSetSheet::do_name_menu);
    menu_control->add_menu( WFS_PINS_MENU, "formatSetListPinsMenu", (XtCallbackProc)WaveformFormatSetSheet::do_pins_menu);

    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmTITLE  );        // 0 Row Operations
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 2 Cut
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 3 Copy
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 4 Paste
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 6 Insert
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 7 Append
    menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON );    // 8 Delete

    menu_control->add_menu_entry( WFS_NAME_MENU, XmTITLE  );        // 0 FormatSet Operations
    menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 3 Examine...
    menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 7 Paste
    menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 9 Insert
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 10 Append
    menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 11 Delete

    menu_control->add_menu_entry( WFS_PINS_MENU, XmTITLE  );        // 0 Pins Operations
    menu_control->add_menu_entry( WFS_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( WFS_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 6 Paste

    return(menu_control);
}

// how many categories do we have?
Boolean WaveformFormatSetSheet::calculate_internals()
{
    return(True);
}

WaveformFormatSetViewData * WaveformFormatSetSheet::getWaveformFormatSetViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return (WaveformFormatSetViewData * )app->GetViewData(EW_WAVEFORM_FORMAT_SET_EDITOR, NULL);}
    return NULL;
}

UNO_WaveformTable * WaveformFormatSetSheet::getWaveformTableObject()
{
    WaveformFormatSetRowContext *waveformFormatSetRowCxt = (WaveformFormatSetRowContext*)getRowContext(0);
    return GetWaveformTableObject(waveformFormatSetRowCxt);
}

const char* WaveformFormatSetSheet::getCellObjectText(int ss_row, int ss_col,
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

Boolean WaveformFormatSetSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WaveformFormatSetSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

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
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "WaveformFormatSetSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "WaveformFormatSetSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    bool bIsMainRow = !!(spare1 & PS_IS_MAIN_ROW);
    bool bIsEmpty = !!(spare1 & PS_IS_EMPTY);
    bool bIsReadOnly = !!(spare1 & PS_IS_READ_ONLY);
    bool bIsNumCol = fromCol == WFS_ROW_NUMBER_COL;

    if(entry_id == COPY_MENU_ID)
    {
        return ( bIsMainRow && (!bIsEmpty || bIsNumCol) );
    }

    if(entry_id == CUT_MENU_ID)
    {
        return ( bIsMainRow && ( (!bIsReadOnly && !bIsEmpty) || bIsNumCol ) );
    }

    if(entry_id == PASTE_MENU_ID)
    {
        return ( !bIsReadOnly || bIsNumCol );
    }

    return False;
}

void WaveformFormatSetSheet::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) {return;}
    if(ss_col != WFS_NAME_COL) {return;}

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) { return; }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    if(spare1 & PS_IS_EMPTY) { return; }

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 

    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    Pixmap fsPixMap = m_icons->get_pm_at(FORMAT_SET_ICON);
    if (getIconDimensions(fsPixMap, (unsigned int *)&width,
                          (unsigned int *)&height))
    {
        width = height = 16;
    }
    // we'll have to draw the icon here
        if (fsPixMap != None) 
    {
        XCopyArea( display, fsPixMap, window,  gc, 0, 0, width, height, left, top );  // do icon
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void WaveformFormatSetSheet::makeCell(int ss_row, int ss_col)
{
    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL) { return; }

    if(m_adapter == NULL) { return; }

    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    bool bHeading = false;
    bool bReadOnly = false;

    shAlignType eAlignType = SH_TOP_ALIGN;

    // is this the heading row?
    if(ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));

        bHeading = true;

        spare_1 |= PS_IS_READ_ONLY | PS_IS_HEADING;
    }
    // look if this is the very last row in which case we need to set all
    // non format name cells to readonly
    else if(ss_row == NRows()-1 && ss_col != WFS_NAME_COL)
    {
        if(ss_col == WFS_ROW_NUMBER_COL)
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
            spare_1 |= PS_IS_READ_ONLY;

            bReadOnly = true;
        }
    }
    else if(ss_row < NRows()-1)
    {
        spare_1 |= PS_IS_MAIN_ROW;

        SharedMemory::lock shmLock;

        if(ss_col == WFS_ROW_NUMBER_COL)
        {
            spare_1 |= PS_IS_READ_ONLY;

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_ROW_HEADING_BEHAVIOR |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_NO_TEXT_EDIT | SH_HEADING_SHADOWS));
            
            bHeading = true;
        }
        else if(ss_col == WFS_NAME_COL)
        {
            int fs_index = m_adapter->SSRowToObj(ss_row);
            const char * fs_name = pWaveformTable->GetFormatSetName(fs_index);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(fs_name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(fs_name)));

            if (fs_name && *fs_name)
            {
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));
                int level = 0;
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + (LEVEL_QUANTA*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }

            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }
        else if(ss_col == WFS_PINS_COL)
        {
            int fs_index = m_adapter->SSRowToObj(ss_row);
            const char * pin_name =  get_value_string((Expr*)pWaveformTable->GetFormatSetPins(fs_index));
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(pin_name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(pin_name)));

            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }
    }

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    if(bHeading)
    {
        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    }
    if(bReadOnly)
    {
        Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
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

void WaveformFormatSetSheet::zapCache()
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }
}

void WaveformFormatSetSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL) { return; }

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if (GetCellLocation(rr, 1, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[WFS_ROW_NUMBER_COL] = 20;
    for(int cc = WFS_NAME_COL; cc < num_cols; cc++)
    {
        int textWidth = PSET_DEFAULT_MIN_COL_WIDTH;// by default I'm not going smaller than this
        if(cc == WFS_NAME_COL)
            textWidth = PSET_DEFAULT_MIN_COL_WIDTH * 5;
        else if(cc == WFS_PINS_COL)
            textWidth = PSET_DEFAULT_MIN_COL_WIDTH * 8;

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
            }
        }
        if(cc == WFS_NAME_MENU) { textWidth += LEVEL_QUANTA; }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int WaveformFormatSetSheet::GetNumOfObjectRows()
{
    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();

    if(pWaveformTable)
    {
        SharedMemory::lock shmLock;
        return pWaveformTable->GetNumFormatSets();
    }

    return 0;
}

int WaveformFormatSetSheet::GetNumOfDisplayRows()
{
    // + 1 (title) + 1 (blank_row)
    return(GetNumOfObjectRows() + 2);
}

// returns the number of columns in the object. returns 0 if no object found;
int WaveformFormatSetSheet::GetNumOfObjectCols()
{
    return WFS_NUM_COLUMNS;
}

int WaveformFormatSetSheet::GetNumOfDisplayCols()
{
    return GetNumOfObjectCols();
}

const char * WaveformFormatSetSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= WFS_ROW_NUMBER_COL && ss_col <= WFS_PINS_COL) {
        return formatset_list_headings[ss_col];
    }

    return NULL;
}

/**
 * Convert spreadsheet row numbers to object main row numbers
 * 
 * @param fromRow   Starting spreadsheet row
 * @param toRow     Ending spreadsheet row
 * @param fromMainRow
 *                  Staring main object row
 * @param toMainRow Ending object main row.
 * 
 * @return False if an invalid row is given or if the result is non sensical.
 */
Boolean WaveformFormatSetSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
    if(getWaveformTableObject() == NULL || m_adapter == NULL) { return False; }

    fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

int WaveformFormatSetSheet::getMaxMainRows()
{
    return GetNumOfObjectRows();
}

int WaveformFormatSetSheet::getMainRow(int ss_row)
{
    if(m_adapter)
    {
        return m_adapter->SSRowToObj(ss_row);
    }
    return -1;
}


void WaveformFormatSetSheet::EntryCellChange(int , int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL) { return; }

    // look for pin finder, if they switch cells, re-map it.
    if (col == WFS_PINS_COL && app->IsPinFinderEnabled())
    {
        invokePinFinder();
    }

    WaveformFormatSetEditor * ed = (WaveformFormatSetEditor*)GetEditor();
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

void WaveformFormatSetSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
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

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a Browser MouseEvent. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean WaveformFormatSetSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) 
    {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) 
                {
                    if(is_double_click(ss_row, ss_col, event->xbutton.time))
                    {
                        // for a double click, we need to pull the name of the row context
                        // and then push it to the browser.
                        if(ss_col == WFS_NAME_COL && ss_row > 0 && ss_row < NRows() - 1)
                        {
                            PSetupToolApp * app = (PSetupToolApp *)GetApplication();
                            const char * name = GetCellText(ss_row, ss_col);
                            UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
                            if(name && app && pWaveformTable)
                            {
                                SharedMemory::lock shmLock;
                                app->BrowseToEditor(name, EW_WAVEFORM_FORMAT_SET_EDITOR, pWaveformTable->GetName());
                            }
                        }
                    }
                }
            }
            break;
    }
    return TRUE;
}

Boolean WaveformFormatSetSheet::storeCellText(int ss_row, int ss_col, const char *text,
                                      Boolean isCellOp, SHUndoEvent * doEvent)
{
    static bool browser_refreshing = false;

    if(browser_refreshing)
    {
        return TRUE;
    }

    bool isSuccess = false;
    bool needsRefresh = false; // to tell if this effects the browser or not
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

    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL || m_adapter == NULL) { return True; }

    int obj_row = m_adapter->SSRowToObj(ss_row);

    SharedMemory::lock shmLock;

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

    if (groupId == 0) { groupId = undoList->GetUndoGroupID(); }

    static char buff[256];

    if(ss_col == WFS_NAME_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_fs_rows = pWaveformTable->GetNumFormatSets();
        Boolean isNewRow = (obj_row >= num_fs_rows);

        EV_String * undoData = serialize(ss_row, obj_row);

        // are we adding or changing?
        if(text && *text != '\0')
        {
            // sbadalya 151085 02-19-2014
            // make sure that the object exists and it is a formatset object
            if(TR_FindSymbol(text, EV_FORMAT_SET) == NULL)
            {
                // if the formatset object doesn't exist, then report the error
                NonExistingObjMsg("FormatSet", text);
            }
            else
            {
                isSuccess = isNewRow ? (pWaveformTable->AddFormatSet(text) != -1) : pWaveformTable->SetFormatSet(obj_row, text);

                if(!isSuccess)
                {
                    EV_String msg;
                    if(isNewRow)
                    {
                        msg.sprintf("Failed to add \"%s\" to the FormatSet list.", text);
                    }
                    else
                    {
                        msg.sprintf("Failed to set \"%s\" in the FormatSet list.", text);
                    }
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, obj_row, -1, undoData, groupId, label));
                    undoData = NULL;

                    if(isNewRow)
                    {
                        InsertRows(1, ss_row, False, -1, NULL, True);
                    }

                    UpdateDisplay();
                    FlushContents();

                    needsRefresh = true;
                }
            } // object exists
        }
        // else we're cutting this...
        else
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (text && *text != '\0')? False: True;
            if(!pWaveformTable->DeleteFormatSet(obj_row))
            {
                if(safe_got)
                {
                    EV_String msg;
                    msg.sprintf("Failed to remove \"%s\" from the FormatSet list.", safe_got);
                    UpdateStatus(msg.getSafeString());
                }
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
                                                   this, obj_row, -1, undoData, groupId, label));
                undoData = NULL;

                DeleteRows(1, ss_row, False, -1, NULL, True); // if I use modifyData I have to use the ss tab delimit data
                
                UpdateDisplay();
                FlushContents();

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
    else if(ss_col == WFS_PINS_COL)
    {
        if(!pWaveformTable->SetFormatSetPins(obj_row, text))
        {
            EV_String msg;
            msg.sprintf("Failed to set Pins to \"%s\"", text);
            UpdateStatus(msg.getSafeString());
        }
        
        m_adapter->ZapCell(ss_row, ss_col);
        RedrawCell(ss_row, ss_col);
    }

    WaveformFormatSetEditor * ed = (WaveformFormatSetEditor*)GetEditor();
    if(ed && needsRefresh)
    {
        browser_refreshing = true;
        ed->RefreshBrowser();
        browser_refreshing = false;
    }

    delete [] safe_got;
    safe_got = NULL;

    return True;
}

void WaveformFormatSetSheet::InsertMainRow(int fs_index)
{
    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL) { return; }

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "WaveformFormatSetSheet::InsertMainRow(%d)", fs_index);   

    pWaveformTable->InsertFormatSet(fs_index);
}

// does not include toRow
void WaveformFormatSetSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL || m_adapter == NULL) { return; }

    psetToolApp->SetWatchCursor(True);


    SharedMemory::lock shmLock;

    int fs_index = m_adapter->SSRowToObj(fromRow);

    if(atEnd) fs_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow; rr++)
    {
        pWaveformTable->InsertFormatSet(fs_index);
    }

    psetToolApp->SetWatchCursor(False);
}

// does not include toRow
void WaveformFormatSetSheet::deleteRows(int fromRow, int toRow)
{
    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL || m_adapter == NULL) { return; }

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;

    bool succeeded = true;
    int fs_index = m_adapter->SSRowToObj(fromRow);

    psetToolApp->SetWatchCursor(True);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = pWaveformTable->DeleteFormatSet(fs_index);
    }

    psetToolApp->SetWatchCursor(False);
}

void WaveformFormatSetSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void WaveformFormatSetSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

PSetXMLEvtHandler * WaveformFormatSetSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new WaveformFormatSetXmlParser(this);
}

EV_String * WaveformFormatSetSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0) { return rtval; }

    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable == NULL) { return rtval; }

    const char * fs_str = pWaveformTable->GetFormatSetName(main_row);
    const char * pins_str =  get_value_string((Expr*)pWaveformTable->GetFormatSetPins(main_row));

    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<FormatSet>";
    output += (fs_str ? fs_str : "");
    output += "</FormatSet>\n<Pins>";
    output += (pins_str ? pins_str : "");
    output += "</Pins>\n";
    output += "</MainRow>\n";

    return(rtval);
}

bool WaveformFormatSetSheet::SetPinsField(int main_row, const char * pin_string)
{
    bool bRetValue = false;

    UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
    if(pWaveformTable)
    {
        SharedMemory::lock shmLock;
        bRetValue = pWaveformTable->SetFormatSetPins(main_row, pin_string);
    }

    return bRetValue;
}

int WaveformFormatSetSheet::columnToWaveformFormatSetMenu(int ss_col)
{
    if(HasSelection() == SH_ROW_SELECTION || ss_col == WFS_ROW_NUMBER_COL)
    {
        return WFS_ROW_NUMBER_MENU;
    }

    if(ss_col == WFS_NAME_COL) { return WFS_NAME_MENU; }
     if(ss_col == WFS_PINS_COL) { return WFS_PINS_MENU; }

    return MULTIMENU_DEFAULT;
}

/// \todo WaveformFormatSetSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo WaveformFormatSetSheet::PostBGMenu for now, menus only work on individual columns
void WaveformFormatSetSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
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
        if(fromCol != WFS_ROW_NUMBER_COL && fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToWaveformFormatSetMenu(mouse_col);
        switch(menu_to_use)
        {
            case WFS_ROW_NUMBER_MENU:
                setupNumMenu(mouse_row, mouse_col);
                break;
            case WFS_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case WFS_PINS_MENU:
                setupPinsMenu(mouse_row, mouse_col);
                break;
            default:
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

void WaveformFormatSetSheet::InsertFormatSetListRows()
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

            WaveformFormatSetEditor * ed = (WaveformFormatSetEditor*)GetEditor();
            if(ed) { ed->RefreshBrowser(); }
        }
    }
}

void WaveformFormatSetSheet::AppendFormatSetListRows()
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
            FlushContents();

            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
            Unselect();

            WaveformFormatSetEditor * ed = (WaveformFormatSetEditor*)GetEditor();
            if(ed) { ed->RefreshBrowser(); }
        }
    }
}

void WaveformFormatSetSheet::DeleteFormatSetListRows()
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

            WaveformFormatSetEditor * ed = (WaveformFormatSetEditor*)GetEditor();
            if(ed) { ed->RefreshBrowser(); }
        }
    }

}

/**
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmTITLE  );     // 0 Row Operations
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( WFS_ROW_NUMBER_MENU, XmPUSHBUTTON ); // 8 Delete
*/
void WaveformFormatSetSheet::do_number_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformFormatSetSheet *page = ( WaveformFormatSetSheet *)evm_get_info_pointer ( widget );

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
             page->InsertFormatSetListRows();
             break;
         case 7: // Append a row
             page->AppendFormatSetListRows();
             break;
         case 8: // Delete a row
             page->DeleteFormatSetListRows();
             break;
    }

    page->Unselect();
}

void WaveformFormatSetSheet::setupNumMenu(int , int )
{
    int menu = WFS_ROW_NUMBER_MENU;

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

    CacheCell * cell = m_adapter->GetCell(fromRow, WFS_NAME_MENU);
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
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmTITLE  );        // 0 Pins Operations
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( WFS_PINS_MENU, XmPUSHBUTTON ); // 6 Paste
*/
void WaveformFormatSetSheet::do_pins_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformFormatSetSheet *page = ( WaveformFormatSetSheet *)evm_get_info_pointer ( widget );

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
         case 2: // Find...
             page->invokePinFinder();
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
    }
}

void WaveformFormatSetSheet::setupPinsMenu(int ss_row, int ss_col)
{
    int menu = WFS_PINS_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // sep
    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep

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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformFormatSetSheet::setupPinsMenu got spare1 %0X", spare1);

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        if( ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
            && !(spare1 & PS_IS_HEADING) && (spare1 & PS_IS_MAIN_ROW || spare1 & PS_IS_EMPTY) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find...
        }

        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu,4); // Cut
            m_popup_menu->enable_menu_entry(menu,5); // Copy
        }

        if((spare1 & PS_IS_EMPTY) || (spare1 & PS_IS_MAIN_ROW))
        {
            m_popup_menu->enable_menu_entry(menu,6); // Paste
        }
    }
}

/**
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmTITLE  );     // 0 FormatSet Operations
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 3 Examine...
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 7 Paste
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 9 Insert
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 10 Append
*     menu_control->add_menu_entry( WFS_NAME_MENU, XmPUSHBUTTON ); // 11 Delete
*/
void WaveformFormatSetSheet::do_name_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    WaveformFormatSetSheet *page = ( WaveformFormatSetSheet *)evm_get_info_pointer ( widget );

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
         case 2: // Find...
             page->invokeFormatSetFinder();
             break;

          case 3: // Examine...
             {
                  PSetupToolApp * app = (PSetupToolApp *)page->GetApplication();
                  const char * name = page->GetCellText(ss_row, ss_col);
                  UNO_WaveformTable *pWaveformTable = page->getWaveformTableObject();
                  if(name && app && pWaveformTable)
                  {
                      SharedMemory::lock shmLock;
                      app->BrowseToEditor(name, EW_WAVEFORM_FORMAT_SET_EDITOR, pWaveformTable->GetName());
                  }
             }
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

         case 9: // Insert a row
             page->InsertFormatSetListRows();
             break;
         case 10: // Append a row
             page->AppendFormatSetListRows();
             break;
         case 11: // Delete a row
             page->DeleteFormatSetListRows();
             break;
    }
}

void WaveformFormatSetSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = WFS_NAME_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Examine...
    m_popup_menu->disable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste
    m_popup_menu->disable_menu_entry(menu,8); // sep
    m_popup_menu->disable_menu_entry(menu,9); // Insert
    m_popup_menu->disable_menu_entry(menu,10); // Append
    m_popup_menu->disable_menu_entry(menu,11); // Delete
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->enable_menu_entry(menu,8); // sep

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

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for Append
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "WaveformFormatSetSheet::setupNameMenu got spare1 %0X", spare1);


    if ( ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) ) 
         && !(spare1 & PS_IS_HEADING))
    {
        if(!(spare1 & PS_IS_EMPTY) )
        {
            m_popup_menu->enable_menu_entry(menu,3); // Examine...
        }
        
        if(spare1 & PS_IS_MAIN_ROW || spare1 & PS_IS_EMPTY)
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find...
        }
    }

    // if you're not empty and our selection doesn't start w/ a readonly
    if(!(spare1 & PS_IS_EMPTY)  && !(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }

    // right now, FormatSet name cells can be empty
    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,11); // Delete
    }

    if(!(spare1 & PS_IS_EMPTY) && (spare1 & PS_IS_MAIN_ROW))
    {
        m_popup_menu->enable_menu_entry(menu,5); // Cut
        m_popup_menu->enable_menu_entry(menu,9); // Insert

        if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,10); // Append
        }
    }

    if((spare1 & PS_IS_EMPTY) || (spare1 & PS_IS_MAIN_ROW))
    {
        m_popup_menu->enable_menu_entry(menu,7); // Paste
    }
}

Boolean WaveformFormatSetSheet::DoCustomCut()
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
    if ( fromCol <= WFS_NAME_COL && toCol >= WFS_NAME_COL)  
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

         UNO_WaveformTable *pWaveformTable = getWaveformTableObject();
         if(pWaveformTable == NULL || m_adapter == NULL) { return True; } // shouldn't even have made it here...

         int fromMainRow = -1, toMainRow = -1;
         if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
         {
             toMainRow++;
             int num_rows = toMainRow - fromMainRow;
             for (int i = 0; i < num_rows; i++)
             {
                 SetCellText(fromRow, WFS_NAME_COL, "", groupId, "Cut" ,True);
             }
         }

         RedrawAll();

         return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

//******************************************************************************
//
//     WaveformFormatSetXmlParser
//
//******************************************************************************
WaveformFormatSetXmlParser::WaveformFormatSetXmlParser(WaveformFormatSetSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_formatset_string(NULL)
{
}

WaveformFormatSetXmlParser::~WaveformFormatSetXmlParser()
{
    _sheet = NULL;
    if(m_formatset_string)
    {
        delete [] m_formatset_string;
        m_formatset_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void WaveformFormatSetXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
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
    else if ( m_element.compare ( "FormatSet" ) ==  0 )  
    {
        if(m_formatset_string)
        {
            delete [] m_formatset_string;
            m_formatset_string = NULL;
        }
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if (m_element.compare("Pins") == 0)
    {
    }
}

/**  
    @param name  element tag name
 */
void WaveformFormatSetXmlParser::OnEndElement(const XML_Char* )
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
    else if ( m_element.compare ( "FormatSet" ) ==  0 )  
    {
        if(m_formatset_string == NULL)
        {
            WaveformFormatSetSheet * sheet = (WaveformFormatSetSheet*)_sheet;

            sheet->SetCellText(m_sheet_row, WFS_NAME_COL, "", m_group_id, m_label);
        }
        nextElement = "MainRow";
    }    
    else if (m_element.compare("Pins") == 0)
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
void WaveformFormatSetXmlParser::OnCharacterData(const XML_Char* data, int len)
{
    int nn = 0;
    char *fs_buff = new char[len+1];
    for ( nn=0; nn<len+1; nn++ ) fs_buff[nn] = '\0';
    strncpy (fs_buff, data, len); // capture the data

    removeWhiteSpace (fs_buff); // remove what we dont need ...

    if (strlen (fs_buff) == 0 ) 
    {
       delete [] fs_buff;
       return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(fs_buff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(fs_buff);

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
    else if ( m_element.compare ( "FormatSet" ) ==  0 )  
    {
        WaveformFormatSetSheet* sheet = (WaveformFormatSetSheet*)_sheet;
        if(m_formatset_string)
        {
            delete [] m_formatset_string;
            m_formatset_string = NULL;
        }
        m_formatset_string = SHStrDup(fs_buff);

        sheet->SetCellText(m_sheet_row, WFS_NAME_COL, fs_buff, m_group_id, m_label);
        psetToolApp->SetWatchCursor(True);

        // reset the entry cell incase SetCellText changes the row numbers
        sheet->ChangeEntryCell(m_sheet_row, WFS_NAME_COL);// reset to the currently active cell
    }    
    else if (m_element.compare("Pins") == 0)
    {
        WaveformFormatSetSheet* sheet = (WaveformFormatSetSheet*)_sheet;
        if(sheet && m_main_row >= 0 && m_formatset_string != NULL)
        {
            sheet->SetPinsField(m_main_row, fs_buff);
        }
    }

    delete [] fs_buff;
    fs_buff = NULL;
}

