////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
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

const char *FSET_TITLE = "FormatSet";

const int FSET_DEFAULT_FREEZE_COL = 1;

const int FSET_FORMAT_NAME_COL = 0;
const int FSET_NUM_DATA_COL = FSET_FORMAT_NAME_COL+1;
const int FSET_AVAILABLE_COL = FSET_NUM_DATA_COL+1;
const int FSET_DIRECTION_COL = FSET_AVAILABLE_COL+1;
const int FSET_ENTRY_STATE_COL = FSET_DIRECTION_COL+1;
const int FSET_EVENTS = FSET_ENTRY_STATE_COL+1;

const int FSET_INITIAL_COLUMNS = 6; // initial value (can increase)

const int FSET_NAME_MENU = 0;
const int FSET_NUM_DATA_MENU = FSET_NAME_MENU + 1;
const int FSET_AVAILABLE_MENU = FSET_NUM_DATA_MENU + 1;
const int FSET_DIRECTION_MENU = FSET_AVAILABLE_MENU + 1;
const int FSET_ENTRY_STATE_MENU = FSET_DIRECTION_MENU + 1;
const int FSET_EVENTS_MENU = FSET_ENTRY_STATE_MENU + 1;

// sub menus
const int FSET_ENTRY_STATES_SUB_MENU = FSET_EVENTS_MENU + 1;
const int FSET_DRV_CMP_STATES_SUB_MENU = FSET_ENTRY_STATES_SUB_MENU + 1;

const char * fset_headings[] =
{
    // sbadalya 151751 11-18-2014
    // change "IO Type" to "Direction"
    "Format Name", "Num Data", "Available", "Direction", "Entry State", "Events"
};

EW_Editor * formatSetBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
	Widget parent = (Widget) toolkit_data;
    // allows the FormatSetEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if(parent && context && context->m_editor_type == EW_FORMAT_SET_EDITOR && molo && gcm)
    {
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {
            return(NULL);
        }

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){
            return(NULL);
        }

        FormatSetEditor * ed = new FormatSetEditor(molo, parent, context, gcm);

        FormatSetSheet * sheet = (FormatSetSheet *)ed->GetDrvSheet();
		sheet->SetUndoList(appTool->GetUndoList());

        sheet = ed->GetCmpSheet();
		sheet->SetUndoList(appTool->GetUndoList());

        // initial display of things, by default we'll update the sheets
        ed->ShowContents();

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
FormatSetViewData::FormatSetViewData(PSetupToolApp *app)
  : EditorViewData(app), m_current_context(NULL), 
    m_cmpSheet_vsb(0), m_cmpSheet_hsb(0), m_cmpSheet_entry_row(-1), 
    m_cmpSheet_entry_col(-1), m_cmpSheet_row_heights(NULL), m_cmpSheet_col_widths(NULL),
    m_page_type(evwft_InvalidFormat)
{
    m_num_sheet_rows = m_num_cmpSheet_rows = 1;
    m_num_sheet_cols = m_num_cmpSheet_cols = 1;
}

FormatSetViewData::~FormatSetViewData()
{
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
}

void  FormatSetViewData::clearView()
{
    m_page_type = evwft_InvalidFormat;

    // scrollbar settings
    m_cmpSheet_vsb = m_cmpSheet_hsb = 0;

    m_num_sheet_rows = m_num_cmpSheet_rows = 1;
    m_num_sheet_cols = m_num_cmpSheet_cols = 1;

    // entry cell settings
    m_cmpSheet_entry_row = m_cmpSheet_entry_col = -1;

    if (m_cmpSheet_row_heights)
    {
        delete [] m_cmpSheet_row_heights;
        m_cmpSheet_row_heights = NULL;
    }
    if (m_cmpSheet_col_widths)
    {
        delete [] m_cmpSheet_col_widths;
        m_cmpSheet_col_widths = NULL;
    }
}

EW_Context * FormatSetViewData::MakeEditorContext() 
{
    return(new FormatSetRowContext(GetContextName(), this));
}

/// helper function to get the pattern setup name from the tree
const char * FormatSetViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return(NULL);
}

// this is the application's browser data source. So we make our own copy
void FormatSetViewData::ContextChanged(const EW_Context * cxt)
{
    SharedMemory::lock shmLock;

    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
    if(cxt) m_current_context = new FormatSetRowContext(cxt->m_name, this);
}

void FormatSetViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_FORMAT_SET_EDITOR) { return; }

	FormatSetEditor * fsetEd = (FormatSetEditor*)ed;

    FormatSetSheet * drv_sheet = (FormatSetSheet*)fsetEd->GetDrvSheet();
    if(drv_sheet == NULL) { return; }

	FormatSetSheet * cmp_sheet = fsetEd->GetCmpSheet();
    if(cmp_sheet == NULL) { return; }

    m_vsb = m_hsb = m_cmpSheet_vsb = m_cmpSheet_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_cmpSheet_entry_row = m_cmpSheet_entry_col = -1;
    m_num_sheet_rows = m_num_cmpSheet_rows = 1;
    m_num_sheet_cols = m_num_cmpSheet_cols = FSET_INITIAL_COLUMNS;
    m_page_type = evwft_InvalidFormat;

	///////////////////// drive //////////////////////////////////
    Widget vsb = fsetEd->GetDrvVSB();
	if(vsb) {
		XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
        if(m_vsb) ++m_vsb;
	}
	Widget hsb = fsetEd->GetDrvHSB();
	if(hsb){
		XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
	}

	drv_sheet->EntryCell(m_current_entry_row, m_current_entry_col);
	m_num_sheet_rows = drv_sheet->NRows();
	if(m_row_heights)
	{
		delete [] m_row_heights;
		m_row_heights = NULL;
	}
	if(m_num_sheet_rows > 0)
	{
		m_row_heights = new int[m_num_sheet_rows + 1];
		memset(m_row_heights, 0, sizeof(int)* m_num_sheet_rows);
		drv_sheet->GetRowHeights(m_row_heights);
	}
	m_num_sheet_cols = drv_sheet->NCols();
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
		drv_sheet->GetColWidths(m_col_widths);
	}

	///////////////////// compare //////////////////////////////////
	vsb = fsetEd->GetCmpVSB();
	if(vsb) { 
		XtVaGetValues(vsb, XmNvalue, &m_cmpSheet_vsb, NULL);
        if(m_cmpSheet_vsb) ++m_cmpSheet_vsb;
	}
	hsb = fsetEd->GetCmpHSB();
	if(hsb) {
		XtVaGetValues(hsb, XmNvalue, &m_cmpSheet_hsb, NULL);
	}
	cmp_sheet->EntryCell(m_cmpSheet_entry_row, m_cmpSheet_entry_col);
	m_num_cmpSheet_rows = cmp_sheet->NRows();
	if(m_cmpSheet_row_heights)
	{
		delete [] m_cmpSheet_row_heights;
		m_cmpSheet_row_heights = NULL;
	}
	if(m_num_cmpSheet_rows > 0)
	{
		m_cmpSheet_row_heights = new int[m_num_cmpSheet_rows + 1];
		memset(m_cmpSheet_row_heights, 0, sizeof(int)* m_num_cmpSheet_rows);
		cmp_sheet->GetRowHeights(m_cmpSheet_row_heights);
	}
	m_num_cmpSheet_cols = cmp_sheet->NCols();
	if(m_cmpSheet_col_widths)
	{
		delete [] m_cmpSheet_col_widths;
		m_cmpSheet_col_widths = NULL;
	}
	// we have to wait for the context to be loaded before
	// we can best guess
    if(m_num_cmpSheet_cols > 0 && !NeedsApply())
	{
		m_cmpSheet_col_widths = new int[m_num_cmpSheet_cols + 1];
		memset(m_cmpSheet_col_widths, 0, sizeof(int)* m_num_cmpSheet_cols);
		cmp_sheet->GetColWidths(m_cmpSheet_col_widths);
	}

	m_page_type = fsetEd->GetSelectedTabType();
}

void FormatSetViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_FORMAT_SET_EDITOR) { return; }

	FormatSetEditor * fsetEd = (FormatSetEditor*)ed;

    FormatSetSheet * drv_sheet = (FormatSetSheet*)fsetEd->GetDrvSheet();
    if(drv_sheet == NULL) { return; }

	FormatSetSheet * cmp_sheet = fsetEd->GetCmpSheet();
    if(cmp_sheet == NULL) { return; }

    unsigned int cntColumnsWidthAdjusted = 0; 

    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    if(m_current_entry_row != -1 && m_current_entry_col != -1)
    {
        //drv_sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col);
    }
    if(m_num_sheet_rows == drv_sheet->NRows() && m_num_sheet_rows > 0 && m_row_heights != NULL)
    {
        drv_sheet->SetRowHeights(m_row_heights, True, 0, m_num_sheet_rows-1, False, True);
    }

    Boolean finishApply = NeedsApply();
    if(!finishApply && m_col_widths  && m_num_sheet_cols == drv_sheet->NCols() && m_num_sheet_cols > 0 )
    {
        drv_sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
    }
    else
    {
        drv_sheet->SetBestGuessColWidths();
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
        if(m_num_sheet_rows != drv_sheet->NRows()) m_vsb = 0; // by default
        drv_sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0)
    {
        if(m_num_sheet_cols != drv_sheet->NCols()) m_hsb = 0; // by default
        drv_sheet->ScrollHorizontally(m_hsb);
    }

    // now update the compare sheet
	// there is a sequencing hidden in here. If you restore the scrollbars
	// before restoring the current entry cell, then you end up loosing their
	// settings when you finally do restore the current entry cell. So restore
	// the entry cell first.
    if(m_cmpSheet_entry_row != -1 && m_cmpSheet_entry_col != -1)
	{
		//cmp_sheet->ChangeEntryCell(m_cmpSheet_entry_row, m_cmpSheet_entry_col);
	}
	if(m_num_cmpSheet_rows == cmp_sheet->NRows() && m_num_cmpSheet_rows > 0
	   && m_cmpSheet_row_heights != NULL)
	{
		cmp_sheet->SetRowHeights(m_cmpSheet_row_heights, True, 0, m_num_cmpSheet_rows-1, False, True);
	}
	if(!finishApply && m_cmpSheet_col_widths && m_num_cmpSheet_cols == cmp_sheet->NCols()
	   && m_num_cmpSheet_cols > 0 )
	{
		cmp_sheet->SetColMinWidths(m_cmpSheet_col_widths, True, 0, m_num_cmpSheet_cols-1, False, True);
	}
	else
	{
		cmp_sheet->SetBestGuessColWidths();
		++cntColumnsWidthAdjusted;

		// clear this out since we didn't use it.
        if (m_cmpSheet_col_widths != NULL)
		{
			delete [] m_cmpSheet_col_widths;
			m_cmpSheet_col_widths = NULL;
		}
	}

	if(m_cmpSheet_vsb >= 0)
	{
        if(m_num_cmpSheet_rows != cmp_sheet->NRows()) m_cmpSheet_vsb = 0; // by default
		cmp_sheet->ScrollVertically(m_cmpSheet_vsb);
	}
	if(m_cmpSheet_hsb >= 0)
	{
        if(m_num_cmpSheet_cols != cmp_sheet->NCols()) m_cmpSheet_hsb = 0; // by default
		cmp_sheet->ScrollHorizontally(m_cmpSheet_hsb);
	}

	if(cntColumnsWidthAdjusted == 2)
        SetNeedsApply(False);

	fsetEd->SetSelectedTabType(m_page_type);
}

//******************************************************************************
//
//     F O R M A T S E T   R O W   C O N T E X T 
//
//******************************************************************************
// this designates the row context for the timing List 
FormatSetRowContext::FormatSetRowContext(const char * pfs_name, FormatSetViewData* sharedFormatSetView)
: EW_Context(pfs_name, EV_FORMAT_SET, EW_FORMAT_SET_EDITOR), _sharedFormatSetView(sharedFormatSetView)
{
}

FormatSetRowContext::~FormatSetRowContext()
{
}

//******************************************************************************
//
//     F O R M A T S E T   S H E E T   A D A P T E R 
//
//******************************************************************************
// sbadalya 151751 11-19-2014
// Remove the "IOInput" selection and "IOOutput" selections
/// remove the heading row (decrement 1) and then each formatset index spans 3 rows
/// returns -1 on error
int FormatSetSheetAdapter::SSRowToObj(int ss_row)
{
    int normalized_row = ss_row-1;

    if(normalized_row >= 0)
    {
        normalized_row = normalized_row / 3;
    }

    return normalized_row;
}

int FormatSetSheetAdapter::SSRowToSubRow(int ss_row)
{
    return ( (ss_row - 1) % 3 ); // sbadalya 151751 11-19-2014
}

//******************************************************************************
//
//      F O R M A T S E T   E D I T O R
//
//******************************************************************************
FormatSetEditor::FormatSetEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_FORMAT_SET_EDITOR), m_tab_manager(NULL), m_drive_sheet(NULL), m_compare_sheet(NULL)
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

    _editorWid = XmCreateForm(parent,(String)"formatSetForm",args, ac);
    XtManageChild(_editorWid);


    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "FormatSetTitle", this);
        SetTitleString(FSET_TITLE);
    }

    if(!HasTitle()&& _titleBarWid)
        XtUnmanageChild(_titleBarWid);

	m_tab_manager = new evm_tab_manager(_editorWid);
	m_tab_manager->set_call_data(this);

    m_drive_sheet = makePage("Drive", evwft_DriveFormat, g_gcm);
    m_compare_sheet = makePage("Compare", evwft_CompareFormat, g_gcm);

	m_tab_manager->add_page_change ( (XtCallbackProc) page_changed_cb );
}

FormatSetEditor::~FormatSetEditor()
{
    if(m_drive_sheet)
    {
        Widget wid = m_drive_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_drive_sheet;
        m_drive_sheet = NULL;
    }

	if(m_compare_sheet)
    {
        Widget wid = m_compare_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_compare_sheet;
        m_compare_sheet = NULL;
    }
}

FormatSetSheet * FormatSetEditor::makePage(const char * name, evWaveformFormatType sheet_type, Gcm *gcm)
{
    Widget managerForm = m_tab_manager->get_manager();

    Cardinal ac = 0;
    Arg      args[256];
    Boolean  argok = False;

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 400); ac++;
    XtSetArg(args[ac], XmNheight, 400); ac++;
    Widget sheetForm = XmCreateForm(managerForm,(String)"formatsSheetForm",args, ac);
    XtManageChild(sheetForm);

	///////////// FormatSetSpreadsheet //////////////////////////////////////////////
	ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;
    Widget scrolledWindow = XmCreateScrolledWindow(sheetForm,(String)"scrolledWindow",args, ac);
    XtManageChild(scrolledWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    Widget spreadsheet = XtCreateManagedWidget("formatSetSpreadsheet", spreadsheetWidgetClass,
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

    FormatSetSheet * formatSetSheet = new FormatSetSheet(this, args, ac, spreadsheet, gcm, sheet_type);

	m_tab_manager->append_tab(name, sheetForm);

	return formatSetSheet;
}

EditorSheet * FormatSetEditor::GetSheet()
{
	FormatSetSheet * pRetValue = NULL;

	switch(GetSelectedTabType())
	{
	case evwft_DriveFormat:
		pRetValue = m_drive_sheet;
		break;
	case evwft_CompareFormat:
		pRetValue = m_compare_sheet;
		break;
	default:
		break;
	};

	return (EditorSheet *) pRetValue;
}

evWaveformFormatType FormatSetEditor::GetSelectedTabType()
{
	if(m_tab_manager)
	{
		switch(m_tab_manager->selected_tab())
		{
			case 0: // drive
				return evwft_DriveFormat;
			case 1: // compare
				return evwft_CompareFormat;
			default:
				break;
		}
	}

	return evwft_InvalidFormat;
}

bool FormatSetEditor::SetSelectedTabType(const evWaveformFormatType type)
{
	if(m_tab_manager)
	{
		int index = -1;

		switch(type)
		{
			case evwft_DriveFormat:
				index = 0; // drive page
				break;
			case evwft_CompareFormat:
				index = 1; // compare page
				break;
			default:
				break;
		}

		if(index >= 0)
		{
			return (index == m_tab_manager->select_tab(index));
		}
	}

	return false;
}

Boolean FormatSetEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();

    if(sheet)
    {
        return sheet->IsAllowed(entry_id);
    }

    return False;
}

void FormatSetEditor::SetEditorMenus(EW_EntryValue * value)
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

void FormatSetEditor::page_changed_cb(Widget, XtPointer clientData, XtPointer calldata)
{
    evm_tab_manager * tabby = (evm_tab_manager*)calldata;
    if(tabby == NULL) { return; }

    FormatSetEditor *editor = (FormatSetEditor *)tabby->get_call_data();
    if (editor == NULL) { return; }

    intptr_t selected = reinterpret_cast<intptr_t>(clientData); // 32_to_64_porting

	FormatSetSheet * sheet = (FormatSetSheet *) editor->GetSheet();
	if(sheet)
	{
		// clear UndoList
		UndoList * ulist = sheet->GetUndoList();
		if (ulist)
		{
			ulist->Clear();
		}

		// update
		sheet->UpdateDisplay();
		sheet->FlushContents();
	}
}

void FormatSetEditor::ShowContents(Boolean suppressUpdates)
{
	if(!suppressUpdates)
	{
		FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();

		if(sheet)
		{
			sheet->UpdateDisplay();
            sheet->FlushContents();
		}
	}
}

void FormatSetEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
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

		FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();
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

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "FormatSetEditor::onMenuSelect got event %d", entry_id);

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

void FormatSetEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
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

        FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();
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

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "FormatSetEditor::onToolbarSelect got event %d", entry_id);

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

void FormatSetEditor::FlushContents(Boolean suppressRedraw)
{
	FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();

	if(sheet)
	{
		sheet->FlushContents(suppressRedraw);	
	}
}

void FormatSetEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);

	FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();

	if(sheet)
	{
		sheet->UpdateDisplay();
	}
}

void FormatSetEditor::Unhide()
{
	if(m_drive_sheet)
	{
		m_drive_sheet->Unhide();
	}

	if(m_compare_sheet)
	{
		m_compare_sheet->Unhide();
	}
}

Widget FormatSetEditor::GetDrvHSB()
{
	Widget hscrollBar = None;

    if (m_drive_sheet && m_drive_sheet->GetWidget())
    {
        XtVaGetValues(m_drive_sheet->GetWidget(), spreadsheetNhScrollBar, &hscrollBar, NULL); 
    }

    return hscrollBar;
}

Widget FormatSetEditor::GetDrvVSB()
{
	Widget vscrollBar = None;

    if (m_drive_sheet && m_drive_sheet->GetWidget())
    {
        XtVaGetValues(m_drive_sheet->GetWidget(), spreadsheetNvScrollBar, &vscrollBar, NULL); 
    }

    return vscrollBar;
}

Widget FormatSetEditor::GetCmpHSB()
{
	Widget hscrollBar = None;

    if (m_compare_sheet && m_compare_sheet->GetWidget())
    {
        XtVaGetValues(m_compare_sheet->GetWidget(), spreadsheetNhScrollBar, &hscrollBar, NULL); 
    }

    return hscrollBar;
}

Widget FormatSetEditor::GetCmpVSB()
{
	Widget vscrollBar = None;

    if (m_compare_sheet && m_compare_sheet->GetWidget())
    {
        XtVaGetValues(m_compare_sheet->GetWidget(), spreadsheetNvScrollBar, &vscrollBar, NULL); 
    }

    return vscrollBar;
}

void FormatSetEditor::ResetInternals(Boolean suppressRedraw)
{
	FormatSetSheet * sheet = (FormatSetSheet *) GetSheet();

	if(sheet)
	{
		sheet->FlushContents(True); // suppress the redraw before the restructure
		sheet->SetObject(suppressRedraw);
	}
}

void FormatSetEditor::AbortDialogs()
{
	if(m_drive_sheet)
	{
		m_drive_sheet->AbortDialogs();
	}

	if(m_compare_sheet)
	{
		m_compare_sheet->AbortDialogs();
	}
}

void FormatSetEditor::DisableDialogs(Boolean enable)
{
	if(m_drive_sheet)
	{
		m_drive_sheet->DisableDialogs(enable);
	}

	if(m_compare_sheet)
	{
		m_compare_sheet->DisableDialogs(enable);
	}
}

//******************************************************************************
//
//      F O R M A T S E T   S H E E T
//
//******************************************************************************
FormatSetSheet::FormatSetSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, evWaveformFormatType type)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, 1, FSET_INITIAL_COLUMNS), m_adapter(NULL), m_type(type), m_HelpDlg(NULL)
{
	m_adapter = new  FormatSetSheetAdapter();

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[FSET_INITIAL_COLUMNS] = 
    {
		80,	// Format Name
        60,	// Num Data
        60,	// Available
        60,	//
        70,	// Entry State 
        60	// Events
	};

    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(FSET_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

FormatSetSheet::~FormatSetSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}

evm_multimenu * FormatSetSheet::create_popup_menu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 8 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( FSET_NAME_MENU, "fSetNameMenu", (XtCallbackProc)FormatSetSheet::do_name_menu);
    menu_control->add_menu( FSET_NUM_DATA_MENU, "fSetNumDataMenu", (XtCallbackProc)FormatSetSheet::do_num_data_menu);
    menu_control->add_menu( FSET_AVAILABLE_MENU, "fSetAvailableMenu", (XtCallbackProc)FormatSetSheet::do_available_menu);
    menu_control->add_menu( FSET_DIRECTION_MENU, "fSetDirectionMenu", (XtCallbackProc)FormatSetSheet::do_direction_menu);
    menu_control->add_menu( FSET_ENTRY_STATE_MENU, "fSetEntryStateMenu", (XtCallbackProc)FormatSetSheet::do_entry_state_menu);
    menu_control->add_menu( FSET_EVENTS_MENU, "fSetEventsMenu", (XtCallbackProc)FormatSetSheet::do_events_menu);

    // submenus
    menu_control->add_menu( FSET_ENTRY_STATES_SUB_MENU, "fsetEntryStatesSubMenu", (XtCallbackProc)FormatSetSheet::do_set_state_menu);
    menu_control->add_menu( FSET_DRV_CMP_STATES_SUB_MENU, "fsetDrvCmpStatesSubMenu", (XtCallbackProc)FormatSetSheet::do_set_state_menu);

    menu_control->add_menu_entry( FSET_NAME_MENU, XmTITLE  );       // 0 Name Operations
    menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 2 Cut
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 3 Copy
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 4 Paste
    menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 6 Insert
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 7 Append
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 8 Delete
    menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 10 Freeze
    menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON );   // 12 Help...

    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmTITLE  );   // 0 Num Data Operations
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON );   // 2 Cut
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON );   // 3 Copy
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON );   // 4 Paste
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON );   // 6 Freeze
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON );   // 8 Help...

    menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmTITLE  );      // 0 Available Operations
    menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmPUSHBUTTON );  // 2 Freeze
    menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmPUSHBUTTON );  // 4 Help...

    menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmTITLE  );        // 0 Direction Operations
    menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmPUSHBUTTON );    // 2 Freeze
    menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmPUSHBUTTON );    // 4 Help...

    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmTITLE  );        // 0 Entry State Operations
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );    // 2 Cut
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );    // 3 Copy
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );    // 4 Paste
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmCASCADEBUTTON,
                                  True, False, FSET_ENTRY_STATES_SUB_MENU, 0, "Entry States" );
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );    // 6 Freeze
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );    // 8 Help...

    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmTITLE  );         // 0 Events Operations
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 2 Cut
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 3 Copy
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 4 Paste
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 6 Insert
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 7 Append
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 8 Delete
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmCASCADEBUTTON,
                                  True, False, FSET_DRV_CMP_STATES_SUB_MENU, 0,
                                  m_type == evwft_DriveFormat ? "Drive States" : "Compare States" );
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );     // 12 Help...

    return(menu_control);
}

// how many categories do we have?
Boolean FormatSetSheet::calculate_internals()
{
    return(True);
}

FormatSetViewData * FormatSetSheet::getFormatSetViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return (FormatSetViewData * )app->GetViewData(EW_FORMAT_SET_EDITOR, NULL);}
    return NULL;
}

UNO_FormatSet * FormatSetSheet::getFormatSetObject()
{
	FormatSetViewData * view = getFormatSetViewData();
    if(view == NULL) { return NULL; }

	// formatset sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    return GetFormatSetObject(rootCxt);
}

const char* FormatSetSheet::getCellObjectText(int ss_row, int ss_col,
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

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void FormatSetSheet::makeCell(int ss_row, int ss_col)
{
    UNO_FormatSet *fset = getFormatSetObject();
    if(fset == NULL) { return; }

    if(m_adapter == NULL) { return; }
    bool bThroughTheme = IsReadOnly(); // included through the Theme interface
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
    bool bCombo = false;

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    shAlignType eAlignType = SH_TOP_ALIGN;
    shJustifyType eJustType = (ss_row == 0 || ss_col == FSET_NUM_DATA_COL) ? SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;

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
           SH_COL_HEADING_BEHAVIOR|SH_HEADING_SHADOWS));

        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        spare_1 |= PS_IS_HEADING | PS_IS_READ_ONLY;
    }
    // look if this is the very last row in which case we need to set all
    //  non format name cells to readonly
    else if(ss_row == NRows()-1 && ss_col != FSET_FORMAT_NAME_COL && !bThroughTheme)
    {
        spare_1 |= PS_IS_READ_ONLY;
    }
    else
    {
        if(bThroughTheme || ss_col == FSET_AVAILABLE_COL || ss_col == FSET_DIRECTION_COL)
        {
            spare_1 |= PS_IS_READ_ONLY;
        }

        SharedMemory::lock shmLock;

        int obj_row = m_adapter->SSRowToObj(ss_row);
        UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, obj_row);

        int sub_row = m_adapter->SSRowToSubRow(ss_row);

        if(fmtPtr)
        {
            if(ss_col == FSET_FORMAT_NAME_COL)
            {
                spare_1 |= PS_IS_MAIN_ROW;
                const char * name = fmtPtr->GetFormatName();
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            }
            else if(ss_col == FSET_NUM_DATA_COL)
            {
                int numData = fmtPtr->GetNumData();
                static char buf[256];
                sprintf(buf, "%d", numData);
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(buf)));
            }
            else if(ss_col == FSET_AVAILABLE_COL)
            {
                const char * name = NULL;
                if(sub_row == 0)
                {
                    name = "";
                }
                else
                {
                    name = fmtPtr->GetAvailability(UNWF_IO_VARIATION(sub_row));
                }

                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            }
            else if(ss_col == FSET_DIRECTION_COL)
            {
                const char *name = UNO_WaveformFormat::GetVariationStringToDisplay(UNWF_IO_VARIATION(sub_row));
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            }
            else if(ss_col >= FSET_ENTRY_STATE_COL) // FSET_EVENTS ...
            {
                int num_events = fmtPtr->GetNumEvents();
                int index = ss_col - FSET_ENTRY_STATE_COL;

                if(index < num_events)
                {
                    const char * name = NULL;

                    if(sub_row == 0)
                    {
                        name = fmtPtr->GetEventName(index);
                        spare_1 |= PS_IS_MAIN_ROW;
                    }
                    else
                    {
                        UTL_StateType type = fmtPtr->GetEvent(index, UNWF_IO_VARIATION(sub_row));
                        name = ( type == UNWF_EMPTY_EVENT ? "" : UTLEventState::StateName(type, false) );

                        bCombo = true;
                        //builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
                    }

                    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
                    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
                }
                else if(index == num_events && sub_row == 0 && !bThroughTheme)
                {
                    spare_1 |= PS_IS_EMPTY;
                }
                else
                {
                    spare_1 |= PS_IS_READ_ONLY;
                }

                if(ss_col == FSET_ENTRY_STATE_COL && sub_row == 0)
                {
                    spare_1 |= PS_IS_READ_ONLY;
                }
            } // ss_col >= FSET_ENTRY_STATE_COL
        } // fmtPtr
    }

    if(spare_1 & PS_IS_READ_ONLY && !(spare_1 & PS_IS_HEADING))
    {
        Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }

    if(bCombo && !(spare_1 & PS_IS_READ_ONLY))
    {
        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
    }

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));
    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));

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

void FormatSetSheet::zapCache()
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }
}

void FormatSetSheet::SetBestGuessColWidths()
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
        if(GetCellLocation(rr, FSET_FORMAT_NAME_COL, left, top, right, bottom))
        {
			first_visible_row = rr;
			break;
		}
	}

	ev_ExprDisplayMode mode = app->GetDisplayMode();

	minWidths[FSET_FORMAT_NAME_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = FSET_FORMAT_NAME_COL; cc < num_cols; cc++  )
    {
		int textWidth = 68;// by default I'm not going smaller than this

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
					if(style.baseStyle == SH_STY_COMBO_BOX)  {
						rowWidth += LEVEL_QUANTA;
					}
				}
				textWidth = maxWidth(rowWidth,textWidth);
			}
		}
		if(cc == FSET_FORMAT_NAME_COL) {
			textWidth += LEVEL_QUANTA;
		}

		minWidths[cc] = textWidth;
	}

	SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

void FormatSetSheet::MoveCursorDown()
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, FSET_FORMAT_NAME_COL, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, FSET_FORMAT_NAME_COL);
        SelectCells(toRow+1, FSET_FORMAT_NAME_COL, toRow+1, FSET_FORMAT_NAME_COL);
    }
}

Boolean FormatSetSheet::IsAllowed(EW_ENTRY_ID entry_id)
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
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "FormatSetSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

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

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "FormatSetSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);
    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "FormatSetSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

	//if(!(spare1 & PS_IS_HEADING))
	{
		if(!(spare1 & PS_IS_EMPTY))
		{
			if(entry_id == COPY_MENU_ID)
			{
				return True;
			}
			if(!(spare1 & PS_IS_EMPTY) && !(spare1 & PS_IS_READ_ONLY) &&
			   entry_id == CUT_MENU_ID)
			{
				return True;
			}
		}

		if(!(spare1 & PS_IS_READ_ONLY) && entry_id == PASTE_MENU_ID)
		{
			return True;
		}
	}
    
    return False;
}

void FormatSetSheet::EntryCellChange(int , int )
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL) { return; }

    FormatSetEditor * ed = (FormatSetEditor*)GetEditor();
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
Boolean FormatSetSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
	if(getFormatSetObject() == NULL || m_adapter == NULL) { return False; }

	fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

int FormatSetSheet::getMaxNumEvents()
{
	int max_value = 0;
	UNO_FormatSet * fset = getFormatSetObject();

	if(fset)
	{
		SharedMemory::lock shmLock;

		int num_formats = fset->GetNumFormats(m_type);
		for(int index = 0; index < num_formats; index++)
		{
			UNO_WaveformFormat * wf = fset->GetFormat(m_type, index);
			if(wf)
			{
				int tmp = wf->GetNumEvents();
				if(tmp > max_value)
				{
					max_value = tmp;
				}
			}
		}
	}

	return max_value;
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int FormatSetSheet::GetNumOfObjectRows()
{
	UNO_FormatSet * fset = getFormatSetObject();

	if(fset)
	{
		SharedMemory::lock shmLock;
        return fset->GetNumFormats(m_type);
	}

    return 0;
}

int FormatSetSheet::GetNumOfDisplayRows()
{
	// + 1 (title) + 1 (blank_row, if not read only)
    return (GetNumOfObjectRows()*3 + 1 + int(!IsReadOnly())); // sbadalya 151751 11-19-2014
}

// returns the number of columns in the object. returns 0 if no object found;
int FormatSetSheet::GetNumOfObjectCols()
{
    // + 1 (blank_col, if not read only)
    return (getMaxNumEvents() + FSET_ENTRY_STATE_COL + int(!IsReadOnly()));
}

int FormatSetSheet::GetNumOfDisplayCols()
{
    int num_obj_col = GetNumOfObjectCols();
    return (num_obj_col < FSET_INITIAL_COLUMNS ? FSET_INITIAL_COLUMNS : num_obj_col);
}

const char * FormatSetSheet::getColumnHeading(int ss_col)
{
    return ( (ss_col >= FSET_FORMAT_NAME_COL && ss_col <= FSET_EVENTS) ?
             fset_headings[ss_col] : fset_headings[FSET_DIRECTION_COL] );
}

void FormatSetSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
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

            if( !(cell_style->flagsToSet & SH_READ_ONLY) && cell_style->baseStyle == SH_STY_COMBO_BOX)
            {
                static std::vector<const char *> states;
                GetFSetStates(ss_row, ss_col, states);

                int size = states.size();
                if(size > 0)
                {
                    ConstCharPtrArray names;
                    int numNames = 0;

                    for(int button = 0; button < size; button++)
                    {
                        const char *optname = states[button];
                        if(optname != NULL && *optname != '\0')
                        {
                            names[numNames++] = optname;
                        }
                    }

                    if(names.GetArray() && names.LargestDefined() > 0)
                    {
                        style->changeChoiceList(names.GetArray(), names.LargestDefined() + 1, True);
                    }
                }
            } // !READ_ONLY
        } // cell_style
    } // cell
}

Boolean FormatSetSheet::IsReadOnly()
{
    UNO_FormatSet * fset = getFormatSetObject();
    if(fset == NULL) { return True; }

    SharedMemory::lock shmLock;
    return fset->IsReadOnly();
}

Boolean FormatSetSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
										 int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;

	// row spanning here
    if ( m_adapter && (ss_col == FSET_FORMAT_NAME_COL || ss_col == FSET_NUM_DATA_COL)
		 && ss_row > 0 && ss_row < NRows() )
    {
		// row 0 - title
		int sub_row = m_adapter->SSRowToSubRow(ss_row);

		if (sub_row == 0)
        {
            toRow = ss_row + 2; // sbadalya 151751 11-19-2014
            toCol = ss_col;
        }
        else
        {
            hideit = True;
            obscuringRow = ss_row - sub_row;
            obscuringCol = ss_col;
        }
    }
	// column spanning here
	else if (ss_row == 0 && ss_col >= FSET_EVENTS && ss_col < NCols())
	{
		if(ss_col == FSET_EVENTS)
		{
			toRow = ss_row;
            toCol = NCols() - 1;
		}
		else
		{
			hideit = True;
            obscuringRow = ss_row;
            obscuringCol = FSET_EVENTS;
		}
	}

    return hideit;
}

///*
// * FUNCTION:    MouseEvent
// * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so
// *              that we can do the appropriate thing for a Browser MouseEvent.
// *              That is, do we need to simply expand the tree or do we need to
// *              change editors?
// */
//Boolean FormatSetSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
//{
//    switch ( event->type )
//    {
//        case ButtonPress:
//            {
//                if ( event->xbutton.button == 1 )
//                {
//                }
//            }
//            break;
//    }
//    return TRUE;
//}

void FormatSetSheet::SelectionChange()
{
	if(HasSelection() == SH_COL_SELECTION)
    {
		int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;

        if (SelectedCells(fromRow, fromCol, toRow, toCol))
        {
			if(fromCol == FSET_EVENTS)
			{
				toCol = NCols() -1;
			}

			SelectCols(fromCol, toCol);
		}
	}
}

Boolean FormatSetSheet::storeCellText(int ss_row, int ss_col, const char *text,
									  Boolean isCellOp, SHUndoEvent * doEvent)
{
	Boolean bRedraw = False;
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

	UNO_FormatSet * fset = getFormatSetObject();
    if(fset == NULL || m_adapter == NULL) { return True; }

	int obj_row = m_adapter->SSRowToObj(ss_row);
	int sub_row = m_adapter->SSRowToSubRow(ss_row);

	SharedMemory::lock shmLock;

	UNO_WaveformFormat * formatPtr = fset->GetFormat(m_type, obj_row);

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

	if(ss_col == FSET_FORMAT_NAME_COL)
	{
        psetToolApp->SetWatchCursor(True);

		bool isSuccess = false;

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_fs_rows = fset->GetNumFormats(m_type);
        Boolean isNewRow = (obj_row >= num_fs_rows);

		EV_String * undoData = serialize(ss_row, obj_row);

		// are we adding or changing?
		if(text && *text != '\0')
		{
			if(isNewRow)
			{
				InsertRows(3, ss_row, False, -1, NULL, True); // sbadalya 151751 11-19-2014
				insertRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data
											  // which doesn't account for the 3 ss rows for each 1 data row
			}

			UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, obj_row);
			if(fmtPtr)
			{
				isSuccess = fmtPtr->SetFormatName(text);
			}
			else
			{
				isSuccess = false;
			}

			if(!isSuccess)
			{
				EV_String msg;
				if(isNewRow)
				{
					msg.sprintf("Failed to add \"%s\" to the format set.", text);
				}
				else
				{
					msg.sprintf("Failed to set \"%s\" in the format set.", text);
				}
				UpdateStatus(msg.getSafeString());

				if(isNewRow)
				{
					deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                    DeleteRows(3, ss_row, False, -1, NULL, True); // sbadalya 151751 11-19-2014
				}
			}
			else 
			{
				// undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, obj_row, -1, undoData, groupId, label));
				undoData = NULL;

				//zapCache();
				//SetObject();
				UpdateDisplay();
				FlushContents();
			}
		}
		// else we're cutting this...
        else
		{
			// in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (text && *text != '\0')? False: True;
			if(!fset->RemoveFormat(m_type, obj_row))
			{
				if(safe_got)
				{
					EV_String msg;
					msg.sprintf("Failed to remove \"%s\" from the format set.", safe_got);
					UpdateStatus(msg.getSafeString());
				}
			}
			else
			{
				// undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
												   this, obj_row, -1, undoData, groupId, label));
				undoData = NULL;

                // sbadalya 151751 11-19-2014
				DeleteRows(3, ss_row, False, -1, NULL, True); // if I use modifyData I have to use the ss tab delimit data
				
				//zapCache();
				//SetObject();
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
	else if(ss_col == FSET_NUM_DATA_COL && formatPtr)
    {
		bRedraw = formatPtr->SetNumData(text);
	}
	else if(ss_col >= FSET_ENTRY_STATE_COL && formatPtr)
	{
		int num_events = formatPtr->GetNumEvents();
		int index = ss_col - FSET_ENTRY_STATE_COL;

		if(sub_row == 0)
		{
			bool bNewEvent = ( index == num_events );

			if(bNewEvent)
			{
				bool bSuccess = formatPtr->InsertEventAndName(index);
				if(bSuccess)
				{
					if(formatPtr->SetEventName(index, text))
					{
						if (doEvent)
						{
							doEvent->SetDone(True);
						}

						UndoList * ulist = getUndoList();
						if (ulist) ulist->Clear();

						bool bIsNewCol = (ss_col == (NCols() - 1));

						UpdateDisplay();
						FlushContents();

						// set new col width
						if(bIsNewCol)
						{
							int col_width[] = {60};
							SetColMinWidths((const int*)col_width, True, NCols() - 1, NCols() - 1, False, True);
						}
					}
					else
					{
						formatPtr->DeleteEventAndName(index);
						sprintf(buff, "Failed to set Event Name to \"%s\"", text);
						UpdateStatus(buff);
					}
				}
				else
				{
					sprintf(buff, "Failed to add new Event.");
					UpdateStatus(buff);
				}
			}
			else
			{
				bRedraw = formatPtr->SetEventName(index, text);

				if(!bRedraw)
				{
					sprintf(buff, "Failed to set Event Name to \"%s\"", text);
					UpdateStatus(buff);
				}
			}
		}
		else
		{
			bRedraw = formatPtr->SetEvent(index, UNWF_IO_VARIATION(sub_row), text);
		}
	}

	if(bRedraw)
    {
        // update cell
        m_adapter->ZapCell(ss_row, ss_col);
        RedrawCell(ss_row, ss_col);

        // Always update 'Available' column
        // BSB. Should be changed to:
        // m_adapter->ZapColl(FSET_AVAILABLE_COL); 
        // RedrawCells(1, FSET_AVAILABLE_COL, NRows() -1, FSET_AVAILABLE_COL); 
        UpdateDisplay();
        FlushContents();
    }

    delete [] safe_got;
    safe_got = NULL;

	return True;
}

void FormatSetSheet::InsertMainRow(int fs_index)
{
    UNO_FormatSet *fset = getFormatSetObject();
	if(fset == NULL) { return; }

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "FormatSetSheet::InsertMainRow(%d)", fs_index);   
    fset->AddFormat(NULL, m_type, fs_index);
}

// does not include toRow
void FormatSetSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    UNO_FormatSet *fset = getFormatSetObject();
	if(fset == NULL) { return; }

    psetToolApp->SetWatchCursor(True);


    SharedMemory::lock shmLock;
    bool succeeded = true;
    int fs_index = m_adapter->SSRowToObj(fromRow);
    if(atEnd) fs_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = fset->AddFormat(NULL, m_type, fs_index);
    }

    psetToolApp->SetWatchCursor(False);
}

// does not include toRow
void FormatSetSheet::deleteRows(int fromRow, int toRow)
{
    UNO_FormatSet *fset = getFormatSetObject();
	if(fset == NULL || m_adapter == NULL) { return; }

    psetToolApp->SetWatchCursor(True);

	SharedMemory::lock shmLock;

	bool succeeded = true;
    int fs_index = m_adapter->SSRowToObj(fromRow);

    psetToolApp->SetWatchCursor(True);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
		succeeded = fset->RemoveFormat(m_type, fs_index);
    }

    psetToolApp->SetWatchCursor(False);
}

void FormatSetSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void FormatSetSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

PSetXMLEvtHandler * FormatSetSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new FormatSetXmlParser(this);
}

EV_String * FormatSetSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0) { return rtval; }

    UNO_FormatSet *fset = getFormatSetObject();
    if(fset == NULL) { return rtval; }

    UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, main_row);

    const char * fsString = fmtPtr ? fmtPtr->GetFormatName() : "";
    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<FSet>";
    output += fsString;
    output += "</FSet>\n";

    if(fmtPtr)
    {
        output += "<NumData>";
        sprintf(buff, "%d", fmtPtr->GetNumData());
        output += buff;
        output += "</NumData>\n";

        char col_id[32];
        int num_events = fmtPtr->GetNumEvents();
        for(int event_index = 0; event_index < num_events; event_index++)
        {
            for(int sub_row = 0; sub_row < 3; sub_row++) // sbadalya 151751 11-19-2014
            {
                const char * cell_string = NULL;

                cell_string = (sub_row == 0) ? fmtPtr->GetEventName(event_index) :
                    UTLEventState::StateName(fmtPtr->GetEvent(event_index, UNWF_IO_VARIATION(sub_row)));

                if(cell_string)
                {
                    sprintf(col_id, "<Event_%d_%d>", event_index, sub_row);
                    output += col_id;
                    output += cell_string;
                    sprintf(col_id, "</Event_%d_%d>\n", event_index, sub_row);
                    output += col_id;
                }
            }
        }
    }

    output += "</MainRow>\n";

    //fprintf(stderr, "%s", rtval->getSafeString());

    return(rtval);
}

Boolean FormatSetSheet::DoCustomCut()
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
    if ( fromCol <= FSET_FORMAT_NAME_COL && toCol >= FSET_FORMAT_NAME_COL)  
    {
		edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

         UNO_FormatSet *fset = getFormatSetObject();
		 if(fset == NULL || m_adapter == NULL) { return True; } // shouldn't even have made it here...

		 int fromMainRow = -1, toMainRow = -1;
		 if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
		 {
			 toMainRow++;
			 int num_rows = toMainRow - fromMainRow;
			 for (int i = 0; i < num_rows; i++)
			 {
				 SetCellText(fromRow, FSET_FORMAT_NAME_COL, "", groupId, "Cut" ,True);
			 }
		 }

		 RedrawAll();

		 return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

void FormatSetSheet::GetFSetStates(int ss_row, int ss_col, std::vector<const char *> &states)
{
    states.clear();

    if(ss_row <= 0 || ss_row >= NRows() || ss_col < FSET_ENTRY_STATE_COL || ss_col >= NCols() || m_adapter == NULL)
    {
        return;
    }

    UNO_FormatSet *fset = getFormatSetObject();
    SharedMemory::lock shmLock;

    if(fset == NULL || fset->IsReadOnly())
    {
        return;
    }

    UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, m_adapter->SSRowToObj(ss_row));
    if(fmtPtr == NULL)
    {
        return;
    }

    int numData = fmtPtr->GetNumData();

    if(ss_col == FSET_ENTRY_STATE_COL)
    {
        UTLEventState::GetEntryStates(states, false, numData);
    }
    else if(m_type == evwft_DriveFormat)
    {
        UTLEventState::GetDriveStates(states, false, numData);
    }
    else if(m_type == evwft_CompareFormat)
    {
        UTLEventState::GetCompareStates(states, false, numData);
    }
}

void FormatSetSheet::RebuildFSetStatesSubMenu(int ss_row, int ss_col)
{
    if(m_popup_menu == NULL) { return; }

    // ss_col == FSET_ENTRY_STATE_COL
    int menu = FSET_ENTRY_STATES_SUB_MENU;
    const char * menuName = "fsetEntryStatesSubMenu";

    if(ss_col > FSET_ENTRY_STATE_COL)
    {
        menu = FSET_DRV_CMP_STATES_SUB_MENU;
        menuName = "fsetDrvCmpStatesSubMenu";
    }
    else if(ss_col < FSET_ENTRY_STATE_COL)
    {
        return;
    }

    m_popup_menu->remove_menu(menu);
    m_popup_menu->add_menu(menu, menuName, (XtCallbackProc) FormatSetSheet::do_set_state_menu);

    static std::vector<const char *> states;
    GetFSetStates(ss_row, ss_col, states);

    int size = states.size();

    if(size > 0)
    {
        for(int button = 0; button < size; button++)
        {
            const char *optname = states[button];
            if(optname != NULL && *optname != '\0')
            {
                m_popup_menu->add_menu_entry( menu, XmPUSHBUTTON, True, False, -1, 0, optname );
            }
        }
    }
}

void FormatSetSheet::SetNumDataFiled(int obj_row, const char * data_string)
{
	TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "FormatSetSheet::SetNumDataFiled = (%d, %s)",
				obj_row, data_string);

	UNO_FormatSet *fset = getFormatSetObject();
	if(fset)
	{
		SharedMemory::lock shmLock;
		UNO_WaveformFormat * formatPtr = fset->GetFormat(m_type, obj_row);
		{
			formatPtr->SetNumData(data_string);
		}
	}
}

bool FormatSetSheet::SetEventField(int obj_row, int sub_row, int event_index,
								   const char * event_string)
{
	bool bRetValue = false;

	TR_DEBUG4(SPEC_TOOL,BIT_15 ,0,  "FormatSetSheet::SetEvent = (%d, %d, %d, %s)",
			  obj_row, sub_row, event_index, event_string);

	UNO_FormatSet *fset = getFormatSetObject();
	if(fset && m_adapter)
	{
		SharedMemory::lock shmLock;
		UNO_WaveformFormat * formatPtr = fset->GetFormat(m_type, obj_row);
		if(formatPtr)
		{
			if(event_index == formatPtr->GetNumEvents())
			{
				if(!formatPtr->InsertEventAndName(event_index))
				{
					return false;
				}
				else
				{
					SetObject(True);
				}
			}

			if(sub_row == 0)
			{
				bRetValue = (Boolean)formatPtr->SetEventName(event_index, event_string);
			}
			else
			{
				UTL_StateType state = UTL_NameToState((char*)event_string);
				if(state != UTL_LAST_STATE)
				{
					bRetValue = formatPtr->SetEvent(event_index,
													UNWF_IO_VARIATION(sub_row),
													state);
				}
			}
		}
	}

	return bRetValue;
}

int FormatSetSheet::getMaxMainRows()
{
	UNO_FormatSet *fset = getFormatSetObject();
	if(fset)
	{
		SharedMemory::lock shmLock;
		//if we're on an empty row, then we'll append
		return fset->GetNumFormats(m_type);
	}

	//don't report, this would be a programming error
	return -1;
}

int FormatSetSheet::getMainRow(int ss_row)
{
	if(m_adapter)
    {
        return m_adapter->SSRowToObj(ss_row);
    }
    return -1;
}

/**
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmTITLE  );     // 0 Format Name Operations
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NAME_MENU, XmPUSHBUTTON ); // 12 Help...
*/
void FormatSetSheet::do_name_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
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

        case 6: // Insert Format
            page->InsertFormatSetRows();
            break;

        case 7: // Append Format
            page->AppendFormatSetRows();
            break;

        case 8: // Delete Format
            page->DeleteFormatSetRows();
            break;

        case 10: // Freeze
            page->Freeze(FSET_FORMAT_NAME_COL);
            break;

        case 12: // Help...
            page->showHelpDlg(FSET_FORMAT_NAME_COL);
            break;
    }
}

/**
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmTITLE  );     // 0 Num Data Operations
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON ); // 6 Freeze
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_NUM_DATA_MENU, XmPUSHBUTTON ); // 8 Help...
*/
void FormatSetSheet::do_num_data_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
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

        case 6: // Freeze
            page->Freeze(FSET_NUM_DATA_COL);
            break;

        case 8: // Help...
            page->showHelpDlg(FSET_NUM_DATA_COL);
            break;
    }
}

/**
*     menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmTITLE  );     // 0 Available Operations
*     menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmPUSHBUTTON ); // 2 Freeze
*     menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_AVAILABLE_MENU, XmPUSHBUTTON ); // 4 Help...
*/
void FormatSetSheet::do_available_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Freeze
            page->Freeze(FSET_AVAILABLE_COL);
            break;

        case 4: // Help...
            page->showHelpDlg(FSET_AVAILABLE_COL);
            break;
    }
}

/**
*     menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmTITLE  );     // 0 Direction Operations
*     menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmPUSHBUTTON ); // 2 Freeze
*     menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_DIRECTION_MENU, XmPUSHBUTTON ); // 4 Help...
*/
void FormatSetSheet::do_direction_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Freeze
            page->Freeze(FSET_DIRECTION_COL);
            break;

        case 4: // Help...
            page->showHelpDlg(FSET_DIRECTION_COL);
            break;
    }
}


/**
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmTITLE  );      // 0 Entry State Operations
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );  // 2 Cut
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );  // 3 Copy
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );  // 4 Paste
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );  // 8 Freeze
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_ENTRY_STATE_MENU, XmPUSHBUTTON );  // 10 Help...
*/
void FormatSetSheet::do_entry_state_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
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

        case 8: // Freeze
            page->Freeze(FSET_ENTRY_STATE_COL);
            break;

        case 10: // Help...
            page->showHelpDlg(FSET_ENTRY_STATE_COL);
            break;
    }
}

/**
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmTITLE  );       // 0 Format Name Operations
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 2 Cut
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 3 Copy
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 4 Paste
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 6 Insert
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 7 Append
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 8 Delete
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmCASCADEBUTTON );// 10 Set State (sub menu)
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( FSET_EVENTS_MENU, XmPUSHBUTTON );   // 12 Help...
*/
void FormatSetSheet::do_events_menu(Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( widget );

    if(page == NULL) { return; }
    page->UpdateStatus("");

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // Cut Selected or Entry Cell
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

        case 6: // Insert Event
            page->InsertEventCols();
            break;

        case 7: // Append Event
            page->InsertEventCols(True);
            break;

        case 8: // Delete Event
            page->DeleteEventCols();
            break;

        case 12: // Help...
            page->showHelpDlg(FSET_EVENTS);
            break;
    }
}

void FormatSetSheet::do_set_state_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    FormatSetSheet *page = ( FormatSetSheet *)evm_get_info_pointer ( w );
    if(page == NULL){return;}
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    //fprintf(stderr, "%s\n", XtName (w));
    page->setState( XtName(w) );
}

void FormatSetSheet::setState(const char *stateStr)
{
    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
    }

    if(stateStr)
    {
        SetCellText(ss_row, ss_col, stateStr);
        UpdateDisplay();
    }
}

int FormatSetSheet::columnToFSetMenu(int ss_col)
{
    if(ss_col == FSET_FORMAT_NAME_COL) { return FSET_NAME_MENU; }
    if(ss_col == FSET_NUM_DATA_COL) { return FSET_NUM_DATA_MENU; }
    if(ss_col == FSET_AVAILABLE_COL) { return FSET_AVAILABLE_MENU; }
    if(ss_col == FSET_DIRECTION_COL) { return FSET_DIRECTION_MENU; }
    if(ss_col == FSET_ENTRY_STATE_COL) { return FSET_ENTRY_STATE_MENU; }
    if(ss_col >= FSET_EVENTS && ss_col < NCols()) { return FSET_EVENTS_MENU; }

    return MULTIMENU_DEFAULT;
}

void FormatSetSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = FSET_NAME_MENU;
    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,5); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete
                                               //
    m_popup_menu->disable_menu_entry(menu,9); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,10); // Freeze

    //m_popup_menu->disable_menu_entry(menu,11); // sep
    //m_popup_menu->disable_menu_entry(menu,12); // Help...

    if(ss_row == 0) // title
    {
        m_popup_menu->show_menu_entry(menu, 11); // sep
        m_popup_menu->show_menu_entry(menu, 12); // Help...
    }
    else
    {
        m_popup_menu->hide_menu_entry(menu, 11); // sep
        m_popup_menu->hide_menu_entry(menu, 12); // Help...
    }

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep
    m_popup_menu->enable_menu_entry(menu,10); // Freeze
    //m_popup_menu->enable_menu_entry(menu,11); // sep
    //m_popup_menu->enable_menu_entry(menu,12); // Help...

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "FormatSetSheet::setupNameMenu got spare1 %0X", spare1);

    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        if(!(spare1 & PS_IS_READ_ONLY))
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }

    if(spare1 & PS_IS_MAIN_ROW)
    {
        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu,6); // Insert

            if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
            {
                m_popup_menu->enable_menu_entry(menu,7); // Append
            }
        }

        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }
}

void FormatSetSheet::setupNumDataMenu(int ss_row, int ss_col)
{
    int menu = FSET_NUM_DATA_MENU;
    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,5); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,6); // Freeze

    //m_popup_menu->disable_menu_entry(menu,7); // sep
    //m_popup_menu->disable_menu_entry(menu,8); // Help...

    if(ss_row == 0) // title
    {
        m_popup_menu->show_menu_entry(menu, 7); // sep
        m_popup_menu->show_menu_entry(menu, 8); // Help...
    }
    else
    {
        m_popup_menu->hide_menu_entry(menu, 7); // sep
        m_popup_menu->hide_menu_entry(menu, 8); // Help...
    }

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,6); // Freeze
    //m_popup_menu->enable_menu_entry(menu,7); // sep
    //m_popup_menu->enable_menu_entry(menu,8); // Help...

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "FormatSetSheet::setupNumDataMenu got spare1 %0X", spare1);

    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        if(!(spare1 & PS_IS_READ_ONLY))
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }
}

void FormatSetSheet::setupEntryStateMenu(int ss_row, int ss_col)
{
    int menu = FSET_ENTRY_STATE_MENU;
    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep
    m_popup_menu->disable_menu_entry(menu,6); // Entry States
    m_popup_menu->disable_menu_entry(menu,7); // sep
    m_popup_menu->disable_menu_entry(menu,8); // Freeze
    //m_popup_menu->disable_menu_entry(menu,9); // sep
    //m_popup_menu->disable_menu_entry(menu,10); // Help...

    if(ss_row == 0) // title
    {
        m_popup_menu->show_menu_entry(menu, 9); // sep
        m_popup_menu->show_menu_entry(menu, 10); // Help...
    }
    else
    {
        m_popup_menu->hide_menu_entry(menu, 9); // sep
        m_popup_menu->hide_menu_entry(menu, 10); // Help...
    }

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep
    m_popup_menu->enable_menu_entry(menu,8); // Freeze
    //m_popup_menu->enable_menu_entry(menu,9); // sep
    //m_popup_menu->enable_menu_entry(menu,10); // Help...

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "FormatSetSheet::setupEntryStateMenu got spare1 %0X", spare1);

    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        if(!(spare1 & PS_IS_READ_ONLY))
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste

        if(m_adapter->SSRowToSubRow(ss_row) != 0)
        {
            RebuildFSetStatesSubMenu(ss_row, ss_col);
            m_popup_menu->enable_menu_entry(menu,6); // Entry States
        }
    }
}

void FormatSetSheet::setupEventsMenu(int ss_row, int ss_col)
{
    int menu = FSET_EVENTS_MENU;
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
    m_popup_menu->disable_menu_entry(menu,10); // submenu
    //m_popup_menu->disable_menu_entry(menu,11); // sep
    //m_popup_menu->disable_menu_entry(menu,12); // Help...

    if(ss_row == 0) // title
    {
        m_popup_menu->show_menu_entry(menu, 11); // sep
        m_popup_menu->show_menu_entry(menu, 12); // Help...
    }
    else
    {
        m_popup_menu->hide_menu_entry(menu, 11); // sep
        m_popup_menu->hide_menu_entry(menu, 12); // Help...
    }

    if(ss_row < 0 || ss_col < 0 || ss_row >= NRows() || ss_col >= NCols())
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep
    //m_popup_menu->enable_menu_entry(menu,11); // sep
    //m_popup_menu->enable_menu_entry(menu,12); // Help...

    // Included through the Theme interface (always readonly)
    if(IsReadOnly()) { return; }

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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "FormatSetSheet::setupNameMenu got spare1 %0X", spare1);

    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy

        if(!(spare1 & PS_IS_READ_ONLY))
        {
            m_popup_menu->enable_menu_entry(menu,2); // Cut
        }
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste

        if(m_adapter->SSRowToSubRow(ss_row) != 0)
        {
            RebuildFSetStatesSubMenu(ss_row, ss_col);
            m_popup_menu->enable_menu_entry(menu,10); // submenu
        }
    }

    if(spare1 & PS_IS_MAIN_ROW && ss_col >= FSET_EVENTS)
    {
        if(!(spare1 & PS_IS_EMPTY))
        {
            m_popup_menu->enable_menu_entry(menu,6); // Insert
            m_popup_menu->enable_menu_entry(menu,7); // Append
        }

        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }
}

/// \todo FormatSetSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo FormatSetSheet::PostBGMenu for now, menus only work on individual columns
void FormatSetSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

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
        else if (mouse_row == 0) // heading row
        {
            //m_curRowSel = mouse_row;
            //m_curColSel = mouse_col;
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
        //if(fromCol != toCol) { mouse_col = -1; }

        menu_to_use = columnToFSetMenu(mouse_col);
        switch(menu_to_use)
        {
            case FSET_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case FSET_NUM_DATA_MENU:
                setupNumDataMenu(mouse_row, mouse_col);
                break;
            case FSET_ENTRY_STATE_MENU:
                setupEntryStateMenu(mouse_row, mouse_col);
                break;
            case FSET_EVENTS_MENU:
                setupEventsMenu(mouse_row, mouse_col);
                break;
            default:
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

void FormatSetSheet::InsertFormatSetRows()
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
        }
    }
}

void FormatSetSheet::AppendFormatSetRows()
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
            int num_rows = toMainRow - fromMainRow; // there are 3 ss rows for each data row.

            InsertRows(toRow - fromRow, NRows()-1, False, -1, NULL,True);
            insertRows(fromRow, fromRow+num_rows, True);

            UpdateDisplay();
            FlushContents();

			UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
			Unselect();
        }
    }
}

void FormatSetSheet::DeleteFormatSetRows()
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
        }
    }

}

void FormatSetSheet::InsertEventCols(bool atEnd)
{
	int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No cols are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toCol++;

    if(toCol > fromCol)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
        {
			toMainRow++;
			int num_cols = toCol - fromCol;

			UNO_FormatSet *fset = getFormatSetObject();
			if(fset == NULL) { return; }

			SharedMemory::lock shmLock;

			for(int index = fromMainRow; index < toMainRow; index++)
			{
				UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, index);
				if(fmtPtr)
				{
					// (fromCol - FSET_EVENTS + 1) +1 because array starts from FSET_ENTRY_STATE_COL
					int event_index = atEnd ? fmtPtr->GetNumEvents() : (fromCol - FSET_EVENTS + 1);

					for(int rr = fromCol; rr < toCol; rr++)
					{
						fmtPtr->InsertEventAndName(event_index);
					}
				}
			}

            UpdateDisplay();
			FlushContents();

			UndoList * ulist = getUndoList();
			if (ulist) ulist->Clear();
			Unselect();
        }
    }
}

void FormatSetSheet::DeleteEventCols()
{
	int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No cols are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toCol++;

    if(toCol > fromCol)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
        {
			toMainRow++;
			int num_cols = toCol - fromCol;

			UNO_FormatSet *fset = getFormatSetObject();
			if(fset == NULL) { return; }

			SharedMemory::lock shmLock;

			for(int index = fromMainRow; index < toMainRow; index++)
			{
				UNO_WaveformFormat * fmtPtr = fset->GetFormat(m_type, index);
				if(fmtPtr)
				{
					// (fromCol - FSET_EVENTS + 1) +1 because array starts from FSET_ENTRY_STATE_COL
					int event_index = fromCol - FSET_EVENTS + 1;

					for(int rr = fromCol; rr < toCol; rr++)
					{
						fmtPtr->DeleteEventAndName(event_index);
					}
				}
			}

            UpdateDisplay();
			FlushContents();

			UndoList * ulist = getUndoList();
			if (ulist) ulist->Clear();
			Unselect();
        }
    }
}

void FormatSetSheet::AbortDialogs()
{
    if(m_HelpDlg)
    {
        XtUnmanageChild(m_HelpDlg);
    }
}

void FormatSetSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

void FormatSetSheet::DisableDialogs(Boolean enable)
{
    if(m_HelpDlg)
    {
        //Widget wid = XmSelectionBoxGetChild ( m_HelpDlg, XmDIALOG_OK_BUTTON );
        //if(wid && XtIsManaged(wid))
        //{
        //    XtSetSensitive(wid, enable);
        //}
    }
}

void FormatSetSheet::showHelpDlg(int ss_col)
{
    extern void dlg_hide_cb( Widget, XtPointer client_data, XtPointer );

    static Widget text = NULL, createShell = NULL;

    if(ss_col >= NCols() || ss_col < 0) { return; }

    if(m_HelpDlg == NULL)
    {
        Widget okButton;
        Cardinal ac = 0;
        Arg args[256];

        ac = 0;
        XtSetArg(args[ac], XmNsensitive, True); ac++;
        XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
        XtSetArg(args[ac], XmNminWidth, 500); ac++;
        XtSetArg(args[ac], XmNminHeight, 340); ac++;
        createShell = XtCreatePopupShell("formatSetHelpShell",
                                         xmDialogShellWidgetClass,
                                         main_window, args, ac);

        XtSetArg(args[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL); ac++;
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNdefaultPosition, True); ac++;
        XtSetArg(args[ac], XmNautoUnmanage, False); ac++;
        XtSetArg(args[ac], XmNchildPlacement, XmPLACE_BELOW_SELECTION); ac++;
        XtSetArg(args[ac], XmNuserData, 0); ac++;

        m_HelpDlg = XmCreateForm(createShell,(String)"formatSetHelpForm",args, ac);

        ac = 0;
        XmString btn_txt = XmStringCreateLocalized((char*)"OK");
        XtSetArg(args[ac], XmNlabelString, btn_txt); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_NONE); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftOffset, 220); ac++;
        XtSetArg(args[ac], XmNrightOffset, 220); ac++;
        okButton = XmCreatePushButton(m_HelpDlg, (char*)"formatSetHelpOKButton", args, ac);
        XmStringFree(btn_txt);
        XtAddCallback(okButton, XmNactivateCallback, dlg_hide_cb, (XtPointer)m_HelpDlg);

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
        text = XmCreateText (m_HelpDlg, (char*)"formatSetHelpText", args, ac);

        XtManageChild (text);
        XtManageChild (okButton);
    }

    if(createShell)
    {
        std::string title = std::string("Help: ") + getColumnHeading(ss_col);
        XtVaSetValues(createShell, XmNtitle, title.c_str(), NULL );
    }

    if(text)
    {
        UNWF_PARAM_TYPE type = (ss_col > FSET_ENTRY_STATE_COL ?
                                UNWF_PARAM_TYPE_EVENTS : UNWF_PARAM_TYPE(ss_col + 1));
        XmTextSetString( text, (char*)UNO_WaveformFormat::GetParameterHelpInfo(type) );
    }

    XtManageChild(m_HelpDlg);
}
//******************************************************************************
//
//     FormatSetXmlParser
//
//******************************************************************************
FormatSetXmlParser::FormatSetXmlParser(FormatSetSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_fset_string(NULL)
{
}

FormatSetXmlParser::~FormatSetXmlParser()
{
    _sheet = NULL;
    if(m_fset_string)
    {
        delete [] m_fset_string;
        m_fset_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void FormatSetXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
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
    else if ( m_element.compare ( "FSet" ) ==  0 )  
    {
        if(m_fset_string)
        {
            delete [] m_fset_string;
            m_fset_string = NULL;
        }
    }    
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if (m_element.compare("NumData") == 0)
    {
    }
    else if (m_element.compareNChar("Event_", 6)  ==  0)
    {
    }
}

/**  
    @param name  element tag name
 */
void FormatSetXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        m_sub_row = -1;
        if (m_main_row >= 0) m_main_row++;
        nextElement = "Rows";

        // prepare for the next main row
        FormatSetSheet * fsheet = (FormatSetSheet*)_sheet;
        if (m_mode == 1) fsheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "FSet" ) ==  0 )  
    {
        if(m_fset_string == NULL)
        {
            FormatSetSheet * fsheet = (FormatSetSheet*)_sheet;

            fsheet->SetCellText(m_sheet_row, FSET_FORMAT_NAME_COL, "", m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);
        }
        nextElement = "MainRow";
    }    
    else if (m_element.compare("NumData") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compareNChar("Event_", 6)  ==  0)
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
void FormatSetXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *fbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) fbuff[nn] = '\0';
  strncpy (fbuff, data, len); // capture the data


  removeWhiteSpace (fbuff); // remove what we dont need ...

  if (strlen (fbuff) == 0 ) 
  {
      delete [] fbuff;
      return;
  }

  // if there is anything left, process it.
  if ( m_element.compare ( "Mode" ) ==  0 )
  {
      m_mode = atoi(fbuff); // insert a row??
  }
  else if ( m_element.compare ( "SheetRow" ) ==  0 )
  {
      m_sheet_row = atoi(fbuff);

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
  else if ( m_element.compare ( "FSet" ) ==  0 )
  {
      FormatSetSheet* fSheet = (FormatSetSheet*)_sheet;
      if(m_fset_string)
      {
          delete [] m_fset_string;
          m_fset_string = NULL;
      }
      m_fset_string = SHStrDup(fbuff);

      fSheet->SetCellText(m_sheet_row, FSET_FORMAT_NAME_COL, fbuff, m_group_id, m_label);
      psetToolApp->SetWatchCursor(True);

      // reset the entry cell incase SetCellText changes the row numbers
      fSheet->ChangeEntryCell(m_sheet_row, FSET_FORMAT_NAME_COL);// reset to the currently active cell
  }
  else if (m_element.compare("NumData") == 0)
  {
      FormatSetSheet* fSheet = (FormatSetSheet*)_sheet;
      if (m_main_row >= 0 && m_fset_string != NULL && *m_fset_string != '\0')
      {
          fSheet->SetNumDataFiled(m_main_row, fbuff);
      }
  }
  else if (m_element.compareNChar("Event_", 6)  ==  0)
  {
      // Event_index(0..n)_subrow(0..2) // sbadalya 151751 11-19-2014
      EV_String str = m_element;

      // event index
      str.removeHead(6);
      str.removeTail(2);
      int event_index = atoi(str.getSafeString());

      str = m_element;
      // sub_row
      str.removeSection(0, str.length() - 1);
      int sub_row = atoi(str.getSafeString());

      //fprintf(stderr, "OnCharacterData: main_row: %d, sub_row: %d, event_index: %d, value:%s\n",
                //m_main_row, sub_row, event_index, fbuff);

      FormatSetSheet* fSheet = (FormatSetSheet*)_sheet;
      if(fSheet && m_main_row >= 0 && m_fset_string != NULL && *m_fset_string != '\0')
      {
          fSheet->SetEventField(m_main_row, sub_row, event_index, fbuff);
      }
  }

  delete [] fbuff;
  fbuff = NULL;
}

