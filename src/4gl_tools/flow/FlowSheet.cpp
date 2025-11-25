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
#include <Xm/MessageB.h>


#ifndef _ResultsSheet_hxx_
#endif

#ifndef _SpreadSheet_hxx_
#include "FlowSheet.hxx"
#endif

#ifndef _motif_common_hxx_
#endif

#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include "tool_frames.hxx"

#include "bfWindow.hxx"

extern bfWindow* graphicsObj;

extern void       AlertStatus(const char* string);
extern ev_type    getFlowNodeExecType(EVO_FlowNode* flownode);
extern char_list *test_semicon, *icon_semicon;  // list of test, icon (ph) names
extern Pixmap     get_icon_for(BaseSymbol*);
extern bfNode*    get_known_flownode();                   // caching mechanism
extern bfNode*    unpackFlowNode(EVO_FlowNode* flownode); //SPR150702 6.11.2013 Lidia

extern EVO_SubFlow* get_selected_subflow();
//SPR150702 6.11.2013 Lidia
extern int  evConnectFlownodes(int from_state, int number, int to_state);
extern void evDisconnectFlownode(int from_state, int port_number);

extern ShapeType getFlownodeShapeType(EVO_FlowNode* flownode, int&, int&);

inline int maxWidth(int a, int b) { return a >= b ? a : b; }

extern void spawn_calname_selector();

extern int text_toggles[ITXT_LAST];  // 19-8-2013 LM

enum SpreadTable
{
    RS_IS_DEFAULT = 0,
    RS_IS_MAIN_ROW = (1 << 0),      // if 0, then it's a sub row unless row 0 (heading row)
    RS_IS_LABEL_ROW = (1 << 1),     // if 0, then it's data
    RS_IS_DRIVE_TYPE = (1 << 2),    // if 0, then it's a compare
    RS_IS_READ_ONLY = (1 << 3),     // if 0, then writable
    RS_IS_EMPTY = (1 << 4),         // row or column headings
    RS_IS_HEADING = (1 << 5),
    RS_IS_EXPR_BASED = (1 << 6),      // if 0, then not a expression based
    RS_IS_INHERITED = (1 << 7)      // if 0, then not a inherited
};

extern int_resource*  ViewState;
extern CalObjectDlog* calSelectionDialog;
extern MajorIdDlog*   majorIdDlog;

extern EV_Comm* ide_comm;
extern EV_Comm* bin_comm;

extern SpreadSheet* spreadsheet;

extern void manage_area(int number);

extern const char* cell_bin_xpm1[];
//x  test_pix 		GCM_BLACK,		GCM_WHITE
extern const char* cell_test_xmp1[];

extern const char* ctest_xpm1[];

const int BIN_ICON = 0;
const int TEST_ICON = BIN_ICON + 1;
const int CTEST_ICON = TEST_ICON + 1;

const int SPREAD_INITIAL_COLUMNS    = 6; // initial value (can increase)
const int SPREAD_DEFAULT_FREEZE_COL = 1;
#define WAS_NOTHING  0
#define EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR + 1)

const int SPREAD_NAME_MENU = 0;

#define ICON_WH 48
#define IOFF 9

const int SPREAD_DEFAULT_MIN_COL_WIDTH = DEFAULT_COLUMN_WIDTH * 3; // minimum column width we start with. Really want some
														       // thing other than the spreadsheet's default. otherwise
															   // you can't set it to something else
                                                               // DEFAULT_COLUMN_WIDTH is defined as 10

const char* spreadsheet_headings[] = {
    "Name", "Type", "Enable", "Sync Point", "Alignment Anchor", "MajorId"};


#define FT_COL_NAME              -1
#define FT_COL_NODE_TYPE         0
#define FT_COL_MAJOR_ID          1
#define FT_COL_CUM_TIME          2
#define FT_COL_EXITED_PORT       3
#define FT_COL_METHOD            4
#define FT_COL_SW_BIN            5
#define FT_COL_HW_BIN            6
#define FT_COL_COUNT             7
#define FT_COL_CAL_MODE          8
#define FT_COL_CAL_STATE         9
#define FT_COL_CAL_FILE          10
#define FT_COL_CAL_ID            11
#define FT_COL_EXIT_PORTS        12
#define FT_COL_SPECS             13
//SPR152088 11.03.2014 Lidia
#define FT_COL_EPORT_SITTCOUNT   14
#define FT_COL_EPORT_INTERVAL    15
#define FT_COL_EPORT_ACTION      16
#define FT_COL_EPORT_LOCAL_RUN   17
#define FT_COL_ENTRY_TYPE        18
#define FT_COL_STATE             19
#define FT_COL_INTERNAL_TIME     20
#define FT_COL_BIN_NAME          21
#define FT_COL_FLOWNODE_NAME     22
#define FT_COL_OBJECT_NAME       23
#define FT_COL_FLOWNODE_EXIT_EXPR  24
#define FT_COL_ENABLE_ID          25
#define FT_COL_SYNC_POINT		 26 // add Sync Point column SPR146034 Lidia 30.10.2013
#define FT_COL_ALIGNMENT_POINT 27

const int SPREAD_NAME_COL = 0;
const int SPREAD_TYPE_COL = SPREAD_NAME_COL + 1;
const int SPREAD_ENABLE_COL          = SPREAD_TYPE_COL + 1;
const int SPREAD_SYNCPOINT_COL       = SPREAD_ENABLE_COL + 1;
const int SPREAD_ALIGNMENT_POINT_COL = SPREAD_SYNCPOINT_COL + 1;
const int SPREAD_MAJORID_COL         = SPREAD_ALIGNMENT_POINT_COL + 1;

extern void edit_copy_cb(Widget, XtPointer, XtPointer);
extern void edit_cut_cb(Widget, XtPointer, XtPointer);
extern void edit_paste_cb(Widget, XtPointer, XtPointer);
extern void edit_clear_cb(Widget, XtPointer, XtPointer);

//******************************************************************************
//
//     SPREAD   S H E E T   A D A P T E R
//
//******************************************************************************

//******************************************************************************
//
//      SPREAD   S H E E T
//
//******************************************************************************

SpreadSheet::SpreadSheet(Widget sheet, Gcm* gcm, Arg args[], Cardinal ac)
    : EditorSSheet(args, ac, sheet, gcm, NULL, 15, SPREAD_INITIAL_COLUMNS)
    , m_adapter(NULL)
    , sort(SPREAD_INITIAL_COLUMNS)
    , expr_display(0)
    , m_content_ports(0, std::vector<const char*>(0))
    , m_row(0)
    , m_col(0)
    , changed(false) //SPR150702 6.11.2013 Lidia
{
	m_adapter = new  SpreadSheetAdapter();

	m_content_provider = new StringList();

	LargestPortCount = 1;
	site_num = 1;
	ViewPort = 0;

	m_icon_bin = new pm_cache(sheet);
    m_icon_bin->load_xpm_data((char**)cell_bin_xpm1, BIN_ICON);

	m_icon_test = new pm_cache(sheet);
    m_icon_test->load_xpm_data((char**)cell_test_xmp1, TEST_ICON);

	m_icon_ctest = new pm_cache(sheet);
    m_icon_ctest->load_xpm_data((char**)ctest_xpm1, CTEST_ICON);

    // to get past the internals of the spreadsheet otherwise you'll never change the
    // column widths
    int minWidths[SPREAD_INITIAL_COLUMNS] = {
		100,	// Test Name
        60,	// MajorId
        80,	// Cal Object Name
		60,	//
        60,
        60	// Global CalId
	};

    SetColMinWidths((const int*)&minWidths, True, 0, INT_MAX, False, True);

    //SPR152132 04.03.2014 Lidia
    SetScrollRow(2); // so that the column drag cursors show up properly
    SetScrollCol(SPREAD_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

	current_view = new header_array();
    init_header();

    m_popup_menu = create_popup_menu();
}

void SpreadSheet::set_site_num(int number) { site_num = number; }

SpreadSheet::~SpreadSheet()
{
    if (m_adapter)
        delete m_adapter;
    m_adapter = NULL;

    if (m_icon_bin)
        delete m_icon_bin;
    m_icon_bin = NULL;

    if (m_content_provider)
        delete m_content_provider;
	m_content_provider = NULL;

    if (m_icon_test)
        delete m_icon_test;
    m_icon_test = NULL;

    if (m_icon_ctest)
        delete m_icon_ctest;
    m_icon_ctest = NULL;
}

evm_multimenu* SpreadSheet::create_popup_menu()
{
    evm_multimenu* menu_control = new evm_multimenu(GetWidget(), FT_MENU_SS_LAST);
    menu_control->set_info_pointer((XtPointer)this);

    menu_control->add_menu(FT_MENU_SS_GENERIC, "sheetGenericMenu", (XtCallbackProc)SpreadSheet::do_sheet_menu);
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmTITLE);
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmSEPARATOR);
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmPUSHBUTTON); // cut
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmPUSHBUTTON); // copy
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmPUSHBUTTON); // paste
    menu_control->add_menu_entry(FT_MENU_SS_GENERIC, XmPUSHBUTTON); // clear

    menu_control->add_menu(FT_MENU_SS_EXAMINE, "sheetExamineMenu", (XtCallbackProc)SpreadSheet::do_name_menu);
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINE, XmPUSHBUTTON); //examine
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINE, XmPUSHBUTTON); //goto

    menu_control->add_menu(FT_MENU_SS_EXAMINEFIND, "sheetExamineFindMenu", (XtCallbackProc)do_port_menu);
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); //examine
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); //goto
                                                                        //SPR150705 15.11.2013 Lidia
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); //find TestGroup
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); //find Bin
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); //find Subflow
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmSEPARATOR);
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); // cut
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); // copy
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); // paste
    menu_control->add_menu_entry(FT_MENU_SS_EXAMINEFIND, XmPUSHBUTTON); // clear
    return (menu_control);
}

const char* SpreadSheet::getColumnHeading(int ss_col)
{
    return ((ss_col >= SPREAD_NAME_COL && ss_col <= SPREAD_MAJORID_COL) ? spreadsheet_headings[ss_col] : spreadsheet_headings[SPREAD_MAJORID_COL]);
}

void SpreadSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData* style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
    CacheCell* cell  = m_adapter->GetCell(ss_row, ss_col);
    ;
    if (cell == NULL)
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if (cell)
    {
        const SHStyleData* cell_style = cell->FetchCellStyle();
        if (cell_style)
        {
            *style = *cell_style;
        } // cell_style
    } // cell
}

Boolean SpreadSheet::FetchCellOverlap(int ss_row, int ss_col, int& toRow, int& toCol,
                                      int& obscuringRow, int& obscuringCol)
{
    Boolean hideit = False;

	// row spanning here
    if (ss_row == 0 && ss_col < SPREAD_INITIAL_COLUMNS + LargestPortCount) // SPREAD_NAME_COL || ss_col == SPREAD_TYPE_COL))
	{
		toRow = ss_row + 1;
        toCol = ss_col;
	}
    else if (ss_row == 1 && ss_col < SPREAD_INITIAL_COLUMNS + LargestPortCount)
    { // == SPREAD_NAME_COL || ss_col == SPREAD_TYPE_COL)) {

		hideit = True;
        obscuringRow = ss_row - 1;
        obscuringCol = ss_col;
	}

	//column spanning here
    if (ss_row == 0 && ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
    {
        if (ss_col == SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
			toRow = ss_row;
			toCol = NCols() - 1;
		}
        else
        {
			hideit = True;
            obscuringRow = ss_row;
            obscuringCol = SPREAD_INITIAL_COLUMNS + LargestPortCount;
		}
	}
	return hideit;
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void SpreadSheet::makeCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL)
    {
        return;
    }

    int spare_1 = RS_IS_DEFAULT; // represents the status of the cell for the application

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    bool bTopAlignment = false;
    bool bCenterJustify = false;

    // is this the heading row?
    if (ss_row == 0 || ss_row == 1)
    {
		if (ss_col >= 0 && ss_col < SPREAD_INITIAL_COLUMNS)
		{
            const char* heading = getColumnHeading(ss_col);
			builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
			builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_TRACK_SELECTION | SH_NO_TEXT_EDIT | SH_COL_SELECTION | SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
        }
        else if (ss_row == 0 && ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
            const char* heading = "Port Connections";
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_TRACK_SELECTION | SH_NO_TEXT_EDIT | SH_COL_SELECTION | SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
        }

        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
    }
    // look if this is the very last row in which case we need to set all
    //  non format name cells to readonly
    else
    {
        if (ss_col == SPREAD_NAME_COL || ss_col == SPREAD_TYPE_COL)
        {
			spare_1 |= RS_IS_READ_ONLY;
        }

        if (ss_col == SPREAD_NAME_COL)
        {
            bTopAlignment = true;
            bCenterJustify = true;
            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_MIXED));
			int level = 0;
            int* rect  = new int[4];
            rect[0]    = 16 + (16 * level) + 2;
            rect[1]    = 0;
            rect[2]    = 0;
            rect[3]    = 0;
            builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));

            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }
    }

    if (spare_1 & RS_IS_READ_ONLY && !(spare_1 & RS_IS_HEADING))
    {
        Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));
    }

    if (bTopAlignment)
    {
        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
    }
    if (bCenterJustify)
    {
        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));
    }

    const char* cmd_string = NULL;
    builder.GetStringAttribute(ATTR_CMD_STRING, &cmd_string);
    if (cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= RS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell* cell = builder.MakeCacheCell();
    if (cell)
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

const char* SpreadSheet::getCellObjectText(int ss_row, int ss_col,
												 ev_ExprDisplayMode displayMode,
												 Boolean autoCreateOK)
{
    CacheCell* cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if (cell == NULL)
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if (cell)
    {
        return (cell->FetchCellString(displayMode));
    }
    return (NULL);
}

void SpreadSheet::set_string(int app_row, int app_col, const char* string)
{ // for use with the command line.
    int         reason  = current_view->get_flow_col_reason(app_col);
    int         portnum = current_view->get_flow_col_portnumber(app_col);
    BaseSymbol* bs      = current_view->get_flow_col_basesymbol(app_col);
    m_content_provider->set_flow_row_string(app_row, reason, portnum, string, bs, site_num);
}

Boolean SpreadSheet::storeCellText(int ss_row, int ss_col, const char* text,
                                   Boolean isCellOp, SHUndoEvent* doEvent)
{
	Boolean rval = true; // returning anything but True causes the EntryCell not to advance
                         // this may be the right thing to do, but it confuses users.
    if (m_adapter)
    {

        // what do we have now?
        const char* got = getCellObjectText(ss_row, ss_col, (ev_ExprDisplayMode)getExprDisplay());

        // then turn off or turn on the selection.
        // text is NOT empty and got exists and they are NOT the same

        // tasatrya, SPR154738, 09/30/2014
        if (text && text[0] != '\0' && ss_col >= 0 && ss_col <  SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {  
            set_string(ss_row - 2, ss_col, text);
			fillCache();
			RedrawAll();
        }
        else if ((text && text[0] != '\0') && (got && *got != '\0') && ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
            //SPR150702 6.11.2013 Lidia
            SharedMemory::lock shmLock;
			int from_state = -1;
			int to_state = -1;
			int spare_1 = RS_IS_DEFAULT;
			int node_count = 0;
            EVO_FlowNode*      x2         = NULL;
            EVO_FlowNode*      x1         = m_content_provider->get_row_flownode(ss_row - 2);
            EVO_SubFlow*       sub        = get_selected_subflow();
            if (x1 != NULL)
            {
                from_state = x1->GetState();
                if (sub != NULL)
                {
                    const EVO_FlowNodeArray* fred = sub->GetFlowNodeArray();
                    if (fred != NULL)
                    {
                        node_count = fred->GetSize();
                    }
                    for (int i = 0; i < node_count; i++)
                    {
                        x2 = sub->GetFlowNode(i);
                        if (x2 != NULL && x2->GetExecuteObj() != NULL)
                        {

                            if (strcmp(text, x2->GetExecuteObjName()) == 0)
                            {
                                to_state = i;
                            }
                        }
                    }
                    if (from_state > -1 && to_state > -1)
                    { //check the existing node
					   evDisconnectFlownode(from_state, ss_col - LargestPortCount - SPREAD_INITIAL_COLUMNS);
					   evConnectFlownodes(from_state, ss_col - LargestPortCount - SPREAD_INITIAL_COLUMNS, to_state);
					   //Refresh the Graphics Display
					   changed = true;
                        subflow_holder->object_change_tool_own((BaseSymbol*)sub);
				   }
				}
			}
		}
        // a cut is the same as off
        else if ((text == NULL || *text == '\0')  && (got != NULL && *got != '\0') && ss_col >= 0 && ss_col <  SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
             // then clear out whatever was selected for this node
			set_string(ss_row - 2, ss_col, text);
			fillCache();
			RedrawAll();
        }
        else if ((text == NULL || *text == '\0') && (got != NULL && *got != '\0') && ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
            //SPR150702 6.11.2013 Lidia
			SharedMemory::lock shmLock;
			int from_state = -1;
			int spare_1 = RS_IS_DEFAULT;
            EVO_FlowNode*      x1         = m_content_provider->get_row_flownode(ss_row - 2);
            EVO_SubFlow*       sub        = get_selected_subflow();
            if (x1 != NULL)
            {
                from_state = x1->GetState();
                if (sub != NULL)
                {
                    if (from_state > -1)
                    { //check the existing node
                        evDisconnectFlownode(from_state, ss_col - LargestPortCount - SPREAD_INITIAL_COLUMNS);
                        //Refresh the Graphics Display
                        changed = true;
                        subflow_holder->object_change_tool_own((BaseSymbol*)sub);
                    }
                }
            }
		}
    }
    return rval;
}

int SpreadSheet::GetNumOfDisplayRows()
{
    // number of cal items we found when we filled the list,
    // 1 row for the heading and 1 row for the blank auto add row.

    int num = m_content_provider ? m_content_provider->NumStrings() : 0;
    return num + 2;
}

int SpreadSheet::GetNumOfDisplayCols()
{
	return SPREAD_INITIAL_COLUMNS + LargestPortCount + LargestPortCount;
}

void SpreadSheet::qSort(StringList* sList, int low, int high, int ss_col, std::vector<std::vector<const char*> >& sVector)
{
    int         reason  = current_view->get_flow_col_reason(ss_col);
    int         portnum = current_view->get_flow_col_portnumber(ss_col);
    BaseSymbol* bs      = current_view->get_flow_col_basesymbol(ss_col);
    int         i       = low;
    int         j       = high;
    char*       t1      = NULL;
    char*       t2      = NULL;
    char*       n1      = NULL;
	int n = 0;
	int temp1 = 0;
	int temp2 = 0;
    if (ss_col == 0 || ss_col == 1 || ss_col == 2 || ss_col == 3 || ss_col == 4)
    {
        if (sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num))
        {
            n1 = new char[strlen(sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
            strcpy(n1, sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num));
        }
        else
        {
            n1 = new char[1];
            strcpy(n1, "");
        }
        do
        {
            if (sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num))
            {
                t1 = new char[strlen(sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                strcpy(t1, sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num));
            }
            else
            {
                t1 = new char[1];
                strcpy(t1, "");
            }
            while (strcmp(t1, n1) < 0)
            {
                ++i;
                if (t1)
                {
                    delete[] t1;
                    t1 = NULL;
                }
                if (sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num))
                {
                    t1 = new char[strlen(sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                    strcpy(t1, sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num));
                }
                else
                {
                    t1 = new char[1];
                    strcpy(t1, "");
                }
            }
            if (t1)
            {
                delete[] t1;
                t1 = NULL;
            }
            if (sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num))
            {
                t2 = new char[strlen(sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num)) + 1];
                strcpy(t2, sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num));
            }
            else
            {
                t2 = new char[1];
                strcpy(t2, "");
            }
            while (strcmp(t2, n1) > 0)
            {
                --j;
                if (t2)
                {
                    delete[] t2;
                    t2 = NULL;
                }
                if (sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num))
                {
                    t2 = new char[strlen(sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                    strcpy(t2, sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num));
                }
                else
                {
                    t2 = new char[1];
                    strcpy(t2, "");
                }
            }
            if (t2)
            {
                delete[] t2;
                t2 = NULL;
            }
            if (i <= j)
            {
                sList->swap_flow_rows(i, j);
                for (int k = 0; k < LargestPortCount; ++k)
                {
                    const char* temp = sVector[i][k];
                    sVector[i][k]    = sVector[j][k];
                    sVector[j][k]    = temp;
                }
                i++;
                j--;
            }
        } while (i < j);
        if (n1)
        {
            delete[] n1;
            n1 = NULL;
        }
        if (low < j)
            qSort(sList, low, j, ss_col, sVector);
        if (i < high)
            qSort(sList, i, high, ss_col, sVector);
    }
    else
    {
        if (sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num))
        {
            n1 = new char[strlen(sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
            strcpy(n1, sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num));
			n = atoi(n1);
		}
        else
        {
            n1 = new char[1];
            strcpy(n1, "");
			n = 0;
		}
        do
        {
            if (sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num))
            {
                t1 = new char[strlen(sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                strcpy(t1, sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num));
                temp1 = atoi(t1);
            }
            else
            {
                t1 = new char[1];
                strcpy(t1, "");
                temp1 = 0;
            }
            while (temp1 < n || (temp1 == n && strcmp(t1, "") == 0 && strcmp(n1, "") != 0))
            {
                ++i;
                if (t1)
                {
                    delete[] t1;
                    t1 = NULL;
                }
                if (sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num))
                {
                    t1 = new char[strlen(sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                    strcpy(t1, sList->get_flow_row_string(i, getExprDisplay(), reason, portnum, bs, site_num));
                    temp1 = atoi(t1);
                }
                else
                {
                    t1 = new char[1];
                    strcpy(t1, "");
                    temp1 = 0;
                }
            }
            if (t1)
            {
                delete[] t1;
                t1 = NULL;
            }
            if (sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num))
            {
                t2 = new char[strlen(sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num)) + 1];
                strcpy(t2, sList->get_flow_row_string(j, ev_ShowExpr, reason, portnum, bs, site_num));
                temp2 = atoi(t2);
            }
            else
            {
                t2 = new char[1];
                strcpy(t2, "");
                temp2 = 0;
            }
            while (temp2 > n || (temp2 == n && strcmp(t2, "") != 0 && strcmp(n1, "") == 0))
            {
                --j;
                if (t2)
                {
                    delete[] t2;
                    t2 = NULL;
                }
                if (sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num))
                {
                    t2 = new char[strlen(sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num)) + 1];
                    strcpy(t2, sList->get_flow_row_string(j, getExprDisplay(), reason, portnum, bs, site_num));
                    temp2 = atoi(t2);
                }
                else
                {
                    t2 = new char[1];
                    strcpy(t2, "");
                    temp2 = 0;
                }
            }
            if (t2)
            {
                delete[] t2;
                t2 = NULL;
            }
            if (i <= j)
            {
                sList->swap_flow_rows(i, j);
                for (int k = 0; k < LargestPortCount; ++k)
                {
                    const char* temp = sVector[i][k];
                    sVector[i][k]    = sVector[j][k];
                    sVector[j][k]    = temp;
                }
                i++;
                j--;
            }
        } while (i < j);
        if (n1)
        {
            delete[] n1;
            n1 = NULL;
        }
        if (low < j)
            qSort(sList, low, j, ss_col, sVector);
        if (i < high)
            qSort(sList, i, high, ss_col, sVector);
    }
}

void SpreadSheet::Reverse(StringList* sList, int high, std::vector<std::vector<const char*> >& sVector, int ss_col)
{
    int i = 0, j = high;
    for (i = 0; i <= high / 2; i++, j--)
    {
        sList->swap_flow_rows(i, j);
        for (int k = 0; k < LargestPortCount; ++k)
        {
            const char* temp = sVector[i][k];
            sVector[i][k]    = sVector[j][k];
            sVector[j][k]    = temp;
        }
    }
}

void SpreadSheet::qSortPorts(StringList* sList, int low, int high, int ss_col, std::vector<std::vector<const char*> >& sVector)
{
    int         i  = low;
    int         j  = high;
    const char* n1 = sVector[(low + high) / 2][ss_col];
    do
    {
        while (strcmp(sVector[i][ss_col], n1) < 0)
        {
            ++i;
        }
        while (strcmp(sVector[j][ss_col], n1) > 0)
        {
            --j;
        }
        if (i <= j)
        {
            for (int k = 0; k < LargestPortCount; ++k)
            {
                const char* temp = sVector[i][k];
                sVector[i][k]    = sVector[j][k];
                sVector[j][k]    = temp;
            }
            sList->swap_flow_rows(i, j);
            i++;
            j--;
        }
    } while (i < j);
    if (low < j)
        qSortPorts(sList, low, j, ss_col, sVector);
    if (i < high)
        qSortPorts(sList, i, high, ss_col, sVector);
}

void SpreadSheet::ReversePorts(StringList* sList, int high, std::vector<std::vector<const char*> >& sVector, int ss_col)
{
    int i = 0, j = high;
    for (i = 0; i <= high / 2; i++, j--)
    {
        for (int k = 0; k < LargestPortCount; ++k)
        {
            const char* temp = sVector[i][k];
			sVector[i][k] = sVector[j][k];
			sVector[j][k] = temp;
		}
		sList->swap_flow_rows(i, j);
	}
}

void SpreadSheet::SelectionChange()
{
	int ss_col = 0;
	int ss_row = 0;
    if (HasSelection() == SH_COL_SELECTION)
    {
		EntryCell(ss_row, ss_col);
        if (m_content_provider && ss_col >= 0 && ss_col < SPREAD_INITIAL_COLUMNS + LargestPortCount)
		{
            if (sort[ss_col] == 0)
            {
				qSort(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col, m_content_ports);
				fillCache();
				RedrawAll();
				sort[ss_col] = 1;
			}
			else
			{
				qSort(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col, m_content_ports);
				Reverse(m_content_provider, m_content_provider->NumStrings() - 1, m_content_ports, ss_col);
				fillCache();
				RedrawAll();
				sort[ss_col] = 0;
			}
		}
        else if (m_content_provider && ss_col >= 0 && ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
        {
            if (sort[ss_col] == 0)
            {
				qSortPorts(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col - SPREAD_INITIAL_COLUMNS - LargestPortCount, m_content_ports);
				fillCache();
				RedrawAll();
				sort[ss_col] = 1;
			}
			else
			{
				qSortPorts(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col - SPREAD_INITIAL_COLUMNS - LargestPortCount, m_content_ports);
				ReversePorts(m_content_provider, m_content_provider->NumStrings() - 1, m_content_ports, ss_col - SPREAD_INITIAL_COLUMNS - LargestPortCount);
				fillCache();
				RedrawAll();
				sort[ss_col] = 0;
			}
		}
	}
}

void SpreadSheet::set_flow(PrivacyWrapper<EVO_SubFlow> floptr)
{
    local_flow = floptr;

    SharedMemory::lock shmLock;
    if (local_flow && local_flow->IsDisplayAccessAllowed())
    {
        int count = 0;
        int nports = 0;
        EVO_FlowNode*            x1     = NULL;
        const EVO_FlowNodeArray* fred = local_flow->GetFlowNodeArray();
		m_content_ports.clear();
        int node_count = (fred ? fred->GetSize() : 0);
        TR_DEBUG3(FLOW_TOOL, BIT_1, 0, "SpreadSheet::set_flow (0x%X), nodes = %d, lpt = %d",
                  (BaseSymbol*)local_flow->GetBasePointer(), node_count, LargestPortCount);
        //SPR150702 6.11.2013 Lidia
        if (!changed)
        {
			LargestPortCount = 0;
			m_content_provider->clear_array();

			// tasatrya, SPR158342, 05/27/2015
			// reset number_valid in pointer_base which could have incorrect value left from previous subflow
			if (node_count == 0)
			{
				m_content_provider->null_out_index(node_count);
			}
            for (int i = 0; i < node_count; i++)
			{
				x1 = local_flow->GetFlowNode(i);
                TR_DEBUG2(FLOW_TOOL, BIT_1, 0, "SpreadSheet::set_flow(), node[%d] = 0x%X", i, (EVO_FlowNode*)x1);
                if (x1)
				{
					nports = x1->NumOfChildren();
                    m_content_provider->set_flow_row(count++, (EVO_FlowNode*)x1);
                    if (nports > LargestPortCount)
						LargestPortCount = nports;   // collect these stats
                    TR_DEBUG4(FLOW_TOOL, BIT_1, 0, "SpreadSheet::set_flow(), node[%d] = 0x%X, nports = %d, lpt = %d",
                              i, (EVO_FlowNode*)x1, nports, LargestPortCount);
				}
			}
		}
        for (int i = 0; i < m_content_provider->NumStrings(); i++)
        {
            x1 = m_content_provider->get_row_flownode(i); //SPR150702 6.11.2013 Lidia
            TR_DEBUG2(FLOW_TOOL, BIT_1, 0, "SpreadSheet::set_flow(), node[%d] = 0x%X", i, (EVO_FlowNode*)x1);
            if (x1)
            {
				PortConnections(x1, i);
			}
		}
		init_header();
    }
    else
    {
        LargestPortCount = 0;
        m_content_provider->clear_array();
        m_content_provider->null_out_index(0);
    }
}

void SpreadSheet::PortConnections(EVO_FlowNode* x1, int row)
{
    //SharedMemory::lock shmLock;
    std::vector<const char*> temp;
    for (int i = 0; i < LargestPortCount; ++i)
    {
        int next_state = x1->GetNextStateByPort(i);
			// now we need to find the bfNode associated with next_state;
			// we use the indexTable in the graphicsObj that we already built.
		bfNode* next_node = NULL;
        if (next_state >= 0)
			next_node = graphicsObj->getNodeFromIndex(next_state);

		if (next_node && next_node->flownode()->GetExecuteObj())
			temp.push_back(next_node->flownode()->GetExecuteObjName());
        else
        {
			//const char * buffer = "";
			temp.push_back("");
		}
	}
	m_content_ports.push_back(temp);
}

void SpreadSheet::fillPortConnections(int row)
{
	int spare_1 = RS_IS_DEFAULT;
    for (int i = 0; i < LargestPortCount; ++i)
    {
	    CacheCellBuilder builder;
		spare_1 = RS_IS_DEFAULT;
		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
		builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(m_content_ports[row][i])));
		builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(m_content_ports[row][i])));

        const char* cmd_string = NULL;
        builder.GetStringAttribute(ATTR_CMD_STRING, &cmd_string);
        if (cmd_string == NULL || *cmd_string == '\0')
		{
			spare_1 |= RS_IS_EMPTY;
		}

        if (spare_1 & RS_IS_EMPTY)
            spare_1 |= RS_IS_READ_ONLY;

        if (spare_1 & RS_IS_READ_ONLY)
        {
            Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
            builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));
            builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));
        }

        builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

        CacheCell* cell = builder.MakeCacheCell();
        if (cell)
        {
            m_adapter->SetCell(cell, row + 2, SPREAD_INITIAL_COLUMNS + LargestPortCount + i);
		}
	}
}

void SpreadSheet::fillCache()
{
	int reason, portnum, count = 0;
    BaseSymbol*   bs                = NULL;
    const char*   name              = NULL;
    EVO_FlowNode* x1                = NULL;
    bool          isSyncPoint       = false;
    bool          isAlignmentAnchor = false;

    int spare_1 = RS_IS_DEFAULT; // represents the status of the cell for the application

    const char* nextNodeName = NULL;

    if (m_content_provider == NULL)
        return; // should never happen

    int num_calItems = m_content_provider->NumStrings();

    bool bTopAlignment = false;
    bool bCenterJustify = false;

	if (sort.size() == SPREAD_INITIAL_COLUMNS)
		for (int i = 0; i < 2 * LargestPortCount; ++i)
			sort.push_back(0);

	char buffer[40];  // need a way to find the max number of ports in THIS flow...
	for (int i = 0; i < LargestPortCount; ++i)
    {
	    CacheCellBuilder builder;
		spare_1 = RS_IS_DEFAULT;
		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
        sprintf(buffer, "Port %d", i);
		builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buffer)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buffer)));
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_TRACK_SELECTION | SH_NO_TEXT_EDIT | SH_COL_SELECTION | SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
        builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

        CacheCell* cell = builder.MakeCacheCell();
        if (cell)
			m_adapter->SetCell(cell, 0, SPREAD_INITIAL_COLUMNS + i);
	}

    {
        CacheCellBuilder builder;
        const char*      heading = "Port Connections";
		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_TRACK_SELECTION | SH_NO_TEXT_EDIT | SH_COL_SELECTION | SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
        builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

        CacheCell* cell = builder.MakeCacheCell();
        if (cell)
            m_adapter->SetCell(cell, 0, SPREAD_INITIAL_COLUMNS + LargestPortCount);
    }

	for (int i = 0; i < LargestPortCount; ++i)
    {
        CacheCellBuilder builder;
		spare_1 = RS_IS_DEFAULT;
		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
        sprintf(buffer, "Port %d", i);
		builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buffer)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buffer)));
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_TRACK_SELECTION | SH_NO_TEXT_EDIT | SH_COL_SELECTION | SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
        builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

        CacheCell* cell = builder.MakeCacheCell();
        if (cell)
			m_adapter->SetCell(cell, 1, SPREAD_INITIAL_COLUMNS + LargestPortCount + i);
	}

    for (int rr = 0; rr < num_calItems; rr++)
    {
		EVO_FlowNode* pEVO_FlowNode = m_content_provider->get_row_flownode(rr);
		if (pEVO_FlowNode)
        {
            isSyncPoint = pEVO_FlowNode->IsSyncPoint(); // check select Sync Point column SPR146034
            isAlignmentAnchor = pEVO_FlowNode->IsAlignmentAnchor();
        }

		for (int col = 0; col < SPREAD_INITIAL_COLUMNS + LargestPortCount; ++col)
        {
            CacheCellBuilder builder;
            if (col ==  SPREAD_SYNCPOINT_COL || col == SPREAD_ALIGNMENT_POINT_COL)
            {
				builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
				builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
                if (m_content_provider->get_row_flownode(rr))
                {
                    builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
                    if ((isSyncPoint && col == SPREAD_SYNCPOINT_COL) || (isAlignmentAnchor && col == SPREAD_ALIGNMENT_POINT_COL))
					{
						// turn on the toggle
						builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("on")));
						builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("on")));

						// use the same color as the category selection's color for showing the selected
                        builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(_gcm->get_color(GCM_CELL_SELECT)));
					}
					else
					{
						// turn on the toggle
						builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("off")));
						builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("off")));
					}
				}
				// else, use the same color as the category selection's color for showing the selected
				else
                    builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(_gcm->get_color(GCM_CELL_SELECT)));

                CacheCell* cell = builder.MakeCacheCell();
                if (cell)
                    m_adapter->SetCell(cell, rr + 2, col);
            }
            else
            {
                spare_1 = RS_IS_DEFAULT;
                reason  = current_view->get_flow_col_reason(col);
                portnum = current_view->get_flow_col_portnumber(col);
                bs      = current_view->get_flow_col_basesymbol(col);
                name    = m_content_provider->get_flow_row_string(rr, getExprDisplay(), reason, portnum, bs, site_num);

                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

                if (col == SPREAD_NAME_COL || col == SPREAD_TYPE_COL || (col >= SPREAD_INITIAL_COLUMNS && col < SPREAD_INITIAL_COLUMNS + LargestPortCount))
                    spare_1 |= RS_IS_READ_ONLY;

                if (col == SPREAD_NAME_COL)
				{
					bTopAlignment = true;
					bCenterJustify = true;
					if (name && *name)
					{
                        builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_MIXED));
						int level = 0;
                        int* rect  = new int[4];
                        rect[0]    = 16 + (16 * level) + 2;
                        rect[1]    = 0;
                        rect[2]    = 0;
                        rect[3]    = 0;
						builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
					}
				}

				builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
				builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

                if (spare_1 & RS_IS_READ_ONLY && !(spare_1 & RS_IS_HEADING))
				{
					Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
                    builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));
                    builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));
				}

                if (bTopAlignment)
					builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));

                if (bCenterJustify)
                    builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(SH_CENTER_JUSTIFY));

                const char* cmd_string = NULL;
                builder.GetStringAttribute(ATTR_CMD_STRING, &cmd_string);
                if (cmd_string == NULL || *cmd_string == '\0')
                    spare_1 |= RS_IS_EMPTY;

                builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

                CacheCell* cell = builder.MakeCacheCell();
                if (cell)
                    m_adapter->SetCell(cell, rr + 2, col);
			}
		}
		fillPortConnections(rr);
	}
    adjustColumns(True);
}

void SpreadSheet::init_header() //sets or restores original flow header
{
	current_view->clear_array(); // take out the trash ...
    current_view->set_flow_col(SPREAD_NAME_COL, FT_COL_NAME, "Name");
    current_view->set_flow_col(SPREAD_TYPE_COL, FT_COL_NODE_TYPE, "Type");
    current_view->set_flow_col(SPREAD_ENABLE_COL, FT_COL_ENABLE_ID, "Enable");
    current_view->set_flow_col(SPREAD_SYNCPOINT_COL, FT_COL_SYNC_POINT, "SyncPoint");
    current_view->set_flow_col(SPREAD_ALIGNMENT_POINT_COL, FT_COL_ALIGNMENT_POINT, "AlignmentAnchor");
    current_view->set_flow_col(SPREAD_MAJORID_COL, FT_COL_MAJOR_ID, "MajorId");
    {
		char buffer[40];  // need a way to find the max number of ports in THIS flow... ( Val )
        for (int i = 0; i < LargestPortCount; i++) // fill the screen, feel the joy.
        {
            sprintf(buffer, "Port %d", i);
            current_view->set_flow_col(6 + i, get_port_view_selection(), buffer, i);
        }
    }
    current_view->select_flow_col(0, 1); // tag as RO
    current_view->select_flow_col(1, 1); // tag as RO
}

void SpreadSheet::DrawCell(int ss_row, int ss_col)
{
    EVO_FlowNode* x1 = NULL;

	Pixmap pm;
    if (m_adapter == NULL)
    {
        return;
    }
    if (ss_col != SPREAD_NAME_COL)
    {
        return;
    }

    CacheCell* cell = m_adapter->GetCell(ss_row, ss_col);
    if (cell == NULL)
    {
        return;
    }
    int spare1 = RS_IS_EMPTY;
    if (cell)
    {
        spare1 = cell->GetSpare1();
    }
    if (spare1 & RS_IS_EMPTY)
    {
        return;
    }

    Widget wid = GetWidget();
    Display* display = XtDisplay(wid);
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True);


    x1 = m_content_provider->get_row_flownode(ss_row - 2);
    if (getFlowNodeExecType(x1) == EV_BIN)
	{
		pm = m_icon_bin->get_pm_at(BIN_ICON);
		int width = 0, height = 0;
        int left = 0, top = 0, right = 0, bottom = 0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
        if (getIconDimensions(pm, (unsigned int*)&width,
                              (unsigned int*)&height))
		{
			width = height = 16;
		}
			// we'll have to draw the icon here
		if (pm != None)
		{
            XCopyArea(display, pm, window, gc, 0, 0, width, height, left, top); // do icon
		}
	}
	else if (EVT_IS_TEST(getFlowNodeExecType(x1)))
	{
		pm = m_icon_test->get_pm_at(TEST_ICON);
		int width = 0, height = 0;
        int left = 0, top = 0, right = 0, bottom = 0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
        if (getIconDimensions(pm, (unsigned int*)&width,
                              (unsigned int*)&height))
		{
			width = height = 16;
		}
			// we'll have to draw the icon here
		if (pm != None)
		{
            XCopyArea(display, pm, window, gc, 0, 0, width, height, left, top); // do icon
		}
	}

    else if (getFlowNodeExecType(x1) == EV_CTEST)
	{
		pm = m_icon_ctest->get_pm_at(CTEST_ICON);
		int width = 0, height = 0;
        int left = 0, top = 0, right = 0, bottom = 0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
        if (getIconDimensions(pm, (unsigned int*)&width,
                              (unsigned int*)&height))
		{
			width = height = 16;
		}
		// we'll have to draw the icon here
		if (pm != None)
		{
            XCopyArea(display, pm, window, gc, 0, 0, width, height, left, top); // do icon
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
Boolean SpreadSheet::MouseEvent(int ss_row, int ss_col, XEvent* event)
{
    switch (event->type)
    {
    case ButtonPress: {
        if (event->xbutton.button == 1)
        {
            if (is_double_click(ss_row, ss_col, event->xbutton.time))
                    {
						spawnTool(ss_row, ss_col);
					}
                }
            }
            break;
    }
    return TRUE;
}

EVO_FlowNode* SpreadSheet::get_subflow_flownode(int xindex)
{
    if (local_flow) // load in pointers into array
        return (m_content_provider->get_row_flownode(xindex));
    return NULL;
}

void SpreadSheet::spawnTool(int ss_row, int ss_col)
{
    EVO_FlowNode*      x1 = NULL;
    SharedMemory::lock shmLock;
    x1 = get_subflow_flownode(ss_row - 2);
    if (x1)
	{
	//SPR150702 6.11.2013 Lidia
        BaseSymbol* object = x1->GetExecuteObj();
		ev_type xtype = EV_BEGIN_TYPES;
        if (object) // has one
           xtype = object->GetType();
        if (xtype == EV_UTEST || xtype == EV_CTEST)
        {
            if (ide_comm->examine_object(x1))
                _gcm->change_window_cursor(XtWindow(main_window), GCM_CURSOR_0);
        }
        else if (xtype == EV_BIN)
        {
            EVO_Bin* binn = (EVO_Bin*)x1->GetExecuteObj();
            if (bin_comm->examine_object(binn))
            {
                _gcm->change_window_cursor(XtWindow(main_window), GCM_CURSOR_0);
            }
        }
    }
}
void SpreadSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent* event)
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

    if ((mouse_row >= 0 || mouse_col > 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        setupMenus(mouse_row, mouse_col);
    }

	m_row = mouse_row;
	m_col = mouse_col;

    if (m_row == 0 || m_row == 1)
    { //SPR150702 6.11.2013 Lidia
        return;
    }
    else if (mouse_col == SPREAD_NAME_COL && m_row > 1)
    { //SPR150702 6.11.2013 Lidia
        if (m_popup_menu)
            m_popup_menu->popup_menu(FT_MENU_SS_EXAMINE, (XButtonPressedEvent*)event);
    }
    else if (mouse_col == SPREAD_ENABLE_COL || mouse_col == SPREAD_MAJORID_COL)
    {
        if (m_popup_menu)
            m_popup_menu->popup_menu(FT_MENU_SS_GENERIC, (XButtonPressedEvent*)event);
    }
    else if (m_row > 1 && mouse_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount && strcmp("", m_content_ports[mouse_row - 2][mouse_col - SPREAD_INITIAL_COLUMNS - LargestPortCount]) != 0)
    {
        if (m_popup_menu)
            m_popup_menu->popup_menu(FT_MENU_SS_EXAMINEFIND, (XButtonPressedEvent*)event);
    }
    else if (m_row == 1 && mouse_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount)
    {
        return;
    }
    else
    {
        if (m_popup_menu)
            m_popup_menu->popup_menu(MULTIMENU_DEFAULT, (XButtonPressedEvent*)event);
    }
}

Boolean SpreadSheet::DoCustomCut()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if (!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if (!EntryCell(fromRow, fromCol))
        {
            return False; // we'll not do anything w/ this
        }
        toRow = fromRow;
        toCol = fromCol;
    }
	toRow++;
    toCol++;


    if (fromCol == SPREAD_NAME_COL)
    {
		edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name.
		SetCellText(fromRow, fromCol, "");
		return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

void SpreadSheet::GoTo()
{
	int row = m_row, col = m_col, tr = 0, tc = 0;
	SharedMemory::lock shmLock;
	//EVO_FlowNode *x1 = NULL;
	int reason, portnum, count = 0;
    BaseSymbol* bs     = NULL;
    const char* name   = NULL;
    bfNode*     bn     = NULL;
	auto canvas = graphicsObj->canvas();
	//x1 = m_content_provider->get_row_flownode(row - 2);
    reason  = current_view->get_flow_col_reason(0);
    portnum = current_view->get_flow_col_portnumber(0);
    bs      = current_view->get_flow_col_basesymbol(0);
    name    = m_content_provider->get_flow_row_string(row - 2, getExprDisplay(), reason, portnum, bs, site_num);
    for (int i = 0; i < local_flow->GetFlowNodeArray()->GetSize(); ++i)
    {
        if (graphicsObj->getNodeFromIndex(i) != NULL && graphicsObj->getNodeFromIndex(i)->flownode()->GetExecuteObj() != NULL)
        {
            if (name != NULL && strncmp(name, graphicsObj->getNodeFromIndex(i)->flownode()->GetExecuteObjName(), strlen(name)) == 0)
            { //SPR150702 6.11.2013 Lidia
                bn = graphicsObj->getNodeFromIndex(i);
            }
        }
    }
    int old_mode = ViewState->GetValue();
    ViewState->SetValue(GRAPHICS_FRAME);
    XtSetSensitive(countMenu, False);
    XtSetSensitive(displayMenu, False);
    manage_area(0);
    EVM_set_option(viewingMenu, ViewState->GetValue());

    if (old_mode != ViewState->GetValue() && calSelectionDialog)
    {
        // won't do anything if we've closed the dlog
        calSelectionDialog->RefreshAll();
        majorIdDlog->RefreshAll();
    }

    if (bn)
    {
        bn->updateText(&text_toggles[0]);
        canvas->delSelectGroup();
        canvas->selectObj(bn->group(), false);
        reason  = current_view->get_flow_col_reason(col);
        portnum = current_view->get_flow_col_portnumber(col);
        bs      = current_view->get_flow_col_basesymbol(col);
        name    = m_content_provider->get_flow_row_string(row - 2, getExprDisplay(), reason, portnum, bs, site_num);
        XmTextSetString(commandText, (char*)EV_NS(name));
	}
}

void SpreadSheet::GoTo1()
{
	int row = 0, col = 0, tr = 0, tc = 0;
    EVO_FlowNode*            x1 = NULL;
    SharedMemory::lock shmLock;
	const EVO_FlowNodeArray* fred = local_flow->GetFlowNodeArray();
    int node_count = fred->GetSize();
	int reason, portnum, count = 0;
    BaseSymbol*              bs     = NULL;
    const char*              name   = NULL;
    bfNode*                  bn     = NULL;
	auto canvas = graphicsObj->canvas();
    for (int i = 0; i < node_count; i++)
    {
        x1 = local_flow->GetFlowNode(i);
        if (SelectedCells(row, col, tr, tc))
        {
            if (x1 != NULL && x1->GetExecuteObj() != NULL)
            {
                if (strcmp(x1->GetExecuteObjName(), m_content_ports[row - 2][col - SPREAD_INITIAL_COLUMNS - LargestPortCount]) == 0)
                {
                    int old_mode = ViewState->GetValue();
                    for (int i = 0; i < node_count; ++i)
                    {
                        if (graphicsObj->getNodeFromIndex(i) != NULL && graphicsObj->getNodeFromIndex(i)->flownode()->GetExecuteObj() != NULL)
                        {
							if (strcmp(m_content_ports[row - 2][col - SPREAD_INITIAL_COLUMNS - LargestPortCount],
                                       graphicsObj->getNodeFromIndex(i)->flownode()->GetExecuteObjName())
                                == 0)
                            {
                                bn = graphicsObj->getNodeFromIndex(i);
                            }
                        }
                    }
                    ViewState->SetValue(GRAPHICS_FRAME);
                    XtSetSensitive(countMenu, False);
                    XtSetSensitive(displayMenu, False);
                    manage_area(0);
                    EVM_set_option(viewingMenu, ViewState->GetValue());

                    if (old_mode != ViewState->GetValue() && calSelectionDialog)
                    {
                        // won't do anything if we've closed the dlog
                        calSelectionDialog->RefreshAll();
                        majorIdDlog->RefreshAll();
                    }
                    if (bn)
                    {
                        bn->updateText(&text_toggles[0]);
                        canvas->delSelectGroup();
                        canvas->selectObj(bn->group(), false);
                        XmTextSetString(commandText, (char*)EV_NS(m_content_ports[row - 2][col - SPREAD_INITIAL_COLUMNS - LargestPortCount]));
                    }
                    break;
                }
            }
        }
    }
}

void SpreadSheet::do_name_menu(Widget widget, XtPointer client_data, XtPointer)
{
    int           row = 0, col = 0, tr = 0, tc = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    EVO_FlowNode* x1     = NULL;
    SpreadSheet*  page   = (SpreadSheet*)evm_get_info_pointer(widget);

    if (page == NULL)
    {
        return;
    }
    if (!page->SelectedCells(row, col, tr, tc))
    {
        // no one is selected... try to select the entry cell
        if (page->EntryCell(row, col))
        {
            page->SelectCells(row, col, row, col);
        }
        // otherwise nothing is selected
    }

    switch (number)
    {
    case 0: /*Examine*/
         {
			page->spawnTool(page->getRow(), page->getCol());
         }
         break;
	  case 1: /*Go To*/
		  {
			page->GoTo();
		  }
		  break;
     default:
       break;
   }
}

void SpreadSheet::spawnTool1(int ss_row, int ss_col)
{
    EVO_FlowNode*            x1 = NULL;
    SharedMemory::lock shmLock;
	const EVO_FlowNodeArray* fred = local_flow->GetFlowNodeArray();
    int node_count = fred->GetSize();
    const char*              cmd_string = NULL;
    for (int i = 0; i < node_count; i++)
    {
		x1 = local_flow->GetFlowNode(i);
        if (x1 != NULL && x1->GetExecuteObj() != NULL)
        {
            if (strcmp(x1->GetExecuteObjName(), m_content_ports[ss_row - 2][ss_col - SPREAD_INITIAL_COLUMNS - LargestPortCount]) == 0)
            {
                //SPR150702 6.11.2013 Lidia
                BaseSymbol* object = x1->GetExecuteObj();
                ev_type     xtype  = EV_BEGIN_TYPES;
                if (object) // has one
                {
                    xtype = object->GetType();
                    if (xtype == EV_UTEST || xtype == EV_CTEST)
                    {
                        if (ide_comm->examine_object(x1))
                            _gcm->change_window_cursor(XtWindow(main_window), GCM_CURSOR_0);
                    }
                    else if (xtype == EV_BIN)
                    {
                        EVO_Bin* binn = (EVO_Bin*)x1->GetExecuteObj();
                        if (bin_comm->examine_object(binn))
                        {
                            _gcm->change_window_cursor(XtWindow(main_window), GCM_CURSOR_0);
                        }
                    }
                }
                break;
            }
        }
    }
}

void SpreadSheet::ReplacePorts(char* string)
{
	int row = -1, col = -1, tr = -1, tc = -1;
	SharedMemory::lock shmLock;
	if (SelectedCells(row, col, tr, tc))
    {
        if (EntryCell(row, col))
	   {
		   //SPR150702 6.11.2013 Lidia
            if (string == NULL or strcmp(string, "") == 0)
            {
                return;
            }
            EVO_FlowNode* x1         = m_content_provider->get_row_flownode(row - 2);
            EVO_SubFlow*  sub        = get_selected_subflow();
            int           node_count = 0;
            int           from_state = -1;
            int           to_state   = -1;
            EVO_FlowNode* x2         = NULL;
            if (x1 != NULL)
            {

                from_state = x1->GetState();

                if (sub != NULL)
                {
                    const EVO_FlowNodeArray* fred = sub->GetFlowNodeArray();
                    if (fred != NULL)
                    {
                        node_count = fred->GetSize();
                    }
                    for (int i = 0; i < node_count; i++)
                    {
                        x2 = sub->GetFlowNode(i);
                        if (x2 != NULL && x2->GetExecuteObj() != NULL)
                        {
                            if (strcmp(string, x2->GetExecuteObjName()) == 0)
                            {
                                to_state = i;
                            }
                        }
                    }
                    if (from_state > -1 && to_state > -1)
                    { //check the existing node
					   evDisconnectFlownode(from_state, col - LargestPortCount - SPREAD_INITIAL_COLUMNS);
					   evConnectFlownodes(from_state, col - LargestPortCount - SPREAD_INITIAL_COLUMNS, to_state);
					   //Refresh the Graphics Display
					   changed = true;
                        subflow_holder->object_change_tool_own((BaseSymbol*)sub);
				   }
			   }
		   }
	   }
	}
}

// replace/create bin object in existing flownode
void ReplacePortsCallback(Widget wid, XtPointer client, XtPointer acs)
{
    XmSelectionBoxCallbackStruct* callback_data = (XmSelectionBoxCallbackStruct*)acs;
    char*                         string        = NULL;
	XmStringGetLtoR(callback_data->value, XmSTRING_DEFAULT_CHARSET, &string);
	XtUnmanageChild(wid);
	spreadsheet->ReplacePorts(string);
	XtFree(string);
}


//Filter TestGroups, Bins, Subflows
//SPR150705 15.11.2013 Lidia
void FilterCallback(Widget wid, XtPointer call_data, XtPointer)
{
	std::intptr_t n = reinterpret_cast<std::intptr_t>(call_data);
	SharedMemory::lock shmLock;     // get semaphore
    int num = 0;                 // number of objects found in symbol table
    char_list_xt*            Items        = NULL; // char list object for converting char** list to motif
    Widget object_names = None;  // Widget ID in selection box dialog
    int count, actual = 0;
    char*                    string = NULL;
    std::vector<const char*> temp;
	int node_count = 0;
    EVO_FlowNode*            x2         = NULL;
    BaseSymbol*              object     = NULL;
	ev_type xtype;

    EVO_SubFlow* sub = get_selected_subflow();
    object_names     = XmSelectionBoxGetChild(wid, XmDIALOG_LIST);
    XmListDeleteAllItems(object_names); // just clear it out, no items
    if (n == 2)
    {
        if (sub != NULL)
        {
            const EVO_FlowNodeArray* fred = sub->GetFlowNodeArray();
            if (fred != NULL)
            {
                node_count = fred->GetSize();
            }
            for (int i = 0; i < node_count; i++)
            {
                x2 = sub->GetFlowNode(i);
                if (x2 != NULL)
                {
                    object = x2->GetExecuteObj();
                    if (object)
                    {
                        xtype = object->GetType();
                        if (xtype == EV_UTEST || xtype == EV_CTEST)
                        {
                            temp.push_back(x2->GetExecuteObjName());
                            ++num;
                        }
                    }
                }
            }
            if (num > 0) // lets fill it up, its got contents
            {
                Items = new char_list_xt(num, OBJECT_NAME_LENGTH);
                for (count = 0; count < num; count++) // scan cal table names
                {
                    Items->set_entry(actual, temp[count]);
                    actual++;
                }
                XmListAddItems(object_names, Items->create_string_table(), actual, 0);
                delete Items; // destroy transport data structures
            }
        }
    }
    else if (n == 3)
    {
        if (sub != NULL)
        {
            const EVO_FlowNodeArray* fred = sub->GetFlowNodeArray();
            if (fred != NULL)
            {
                node_count = fred->GetSize();
            }
            for (int i = 0; i < node_count; i++)
            {
                x2 = sub->GetFlowNode(i);
                if (x2 != NULL)
                {
                    object = x2->GetExecuteObj();
                    if (object)
                    {
                        xtype = object->GetType();
                        if (xtype == EV_BIN)
                        {
                            temp.push_back(x2->GetExecuteObjName());
                            ++num;
                        }
                    }
                }
            }
            if (num > 0) // lets fill it up, its got contents
            {
                Items = new char_list_xt(num, OBJECT_NAME_LENGTH);
                for (count = 0; count < num; count++) // scan cal table names
                {
                    Items->set_entry(actual, temp[count]);
                    actual++;
                }
                XmListAddItems(object_names, Items->create_string_table(), actual, 0);
                delete Items; // destroy transport data structures
            }
        }
    }
    else if (n == 4)
    {
        if (sub != NULL)
        {
            const EVO_FlowNodeArray* fred = sub->GetFlowNodeArray();
            if (fred != NULL)
            {
                node_count = fred->GetSize();
            }
            for (int i = 0; i < node_count; i++)
            {
                x2 = sub->GetFlowNode(i);
                if (x2 != NULL)
                {
                    object = x2->GetExecuteObj();
                    if (object)
                    {
                        xtype = object->GetType();
                        if (xtype == EV_SUBFLOW || xtype == EV_SHARED_SUBFLOW)
                        {
                            temp.push_back(x2->GetExecuteObjName());
                            ++num;
                        }
                    }
                }
            }
            if (num > 0) // lets fill it up, its got contents
            {
                Items = new char_list_xt(num, OBJECT_NAME_LENGTH);
                for (count = 0; count < num; count++) // scan cal table names
                {
                    Items->set_entry(actual, temp[count]);
                    actual++;
                }
                XmListAddItems(object_names, Items->create_string_table(), actual, 0);
                delete Items; // destroy transport data structures
            }
        }
    }
}

void SpreadSheet::do_port_menu(Widget widget, XtPointer client_data, XtPointer)
{
    int           row = 0, col = 0, tr = 0, tc = 0;
    std::intptr_t number     = reinterpret_cast<std::intptr_t>(client_data);
    EVO_FlowNode* x1         = NULL;
   Widget testGroups = NULL;
    SpreadSheet*  page       = (SpreadSheet*)evm_get_info_pointer(widget);

    if (page == NULL)
    {
        return;
    }
    if (!page->SelectedCells(row, col, tr, tc))
    {
        // no one is selected... try to select the entry cell
        if (page->EntryCell(row, col))
        {
            page->SelectCells(row, col, row, col);
        }
        // otherwise nothing is selected
    }

    switch (number)
    {
    case 0: /*Examine*/
    {
        if (page->SelectedCells(row, col, tr, tc))
			 {
				page->spawnTool1(row, col);
			 }
         }
         break;
	  case 1: /*Go To*/
		  {
        if (page->SelectedCells(row, col, tr, tc))
			 {
				page->GoTo1();
			 }
		  }
		  break;
	  case 2:
		  //SPR150705 15.11.2013 Lidia
        if (testGroups == NULL)
		  {
            char* name = new char[strlen("Test_enVisionObjectDialog") + 1];
			  strcpy(name, "Test_enVisionObjectDialog");
            testGroups = XmCreateSelectionDialog(main_window, name, NULL, 0);
            XtAddCallback(testGroups, XmNokCallback, (XtCallbackProc)ReplacePortsCallback, NULL);
            XtAddCallback(testGroups, XmNmapCallback, (XtCallbackProc)FilterCallback, (XtPointer)2);
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_HELP_BUTTON));
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_APPLY_BUTTON));
            XtManageChild(testGroups); // make the selection dialog box show up.
        }
        else if (XtIsManaged(testGroups))
            XtCallCallbacks(testGroups, XmNmapCallback, NULL); // call map callback
        else
            XtManageChild(testGroups);

	 	  break;
	  case 3:
        if (testGroups == NULL)
		  {
            char* name = new char[strlen("Bin_enVisionObjectDialog") + 1];
			  strcpy(name, "Bin_enVisionObjectDialog");
            testGroups = XmCreateSelectionDialog(main_window, name, NULL, 0);
            XtAddCallback(testGroups, XmNokCallback, (XtCallbackProc)ReplacePortsCallback, NULL);
            XtAddCallback(testGroups, XmNmapCallback, (XtCallbackProc)FilterCallback, (XtPointer)3);
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_HELP_BUTTON));
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_APPLY_BUTTON));
            XtManageChild(testGroups); // make the selection dialog box show up.
        }
        else if (XtIsManaged(testGroups))
            XtCallCallbacks(testGroups, XmNmapCallback, NULL); // call map callback
        else
            XtManageChild(testGroups);

	 	  break;
	  case 4:
        if (testGroups == NULL)
		  {
            char* name = new char[strlen("SubFlow2_enVisionObjectDialog") + 1];
			  strcpy(name, "SubFlow2_enVisionObjectDialog");
            testGroups = XmCreateSelectionDialog(main_window, name, NULL, 0);
            XtAddCallback(testGroups, XmNokCallback, (XtCallbackProc)ReplacePortsCallback, NULL);
            XtAddCallback(testGroups, XmNmapCallback, (XtCallbackProc)FilterCallback, (XtPointer)4);
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_HELP_BUTTON));
            XtUnmanageChild(XmSelectionBoxGetChild(testGroups, XmDIALOG_APPLY_BUTTON));
            XtManageChild(testGroups); // make the selection dialog box show up.
        }
        else if (XtIsManaged(testGroups))
            XtCallCallbacks(testGroups, XmNmapCallback, NULL); // call map callback
        else
            XtManageChild(testGroups);

        break;
    case 6: /* cut */ //SPR150705 15.11.2013 Lidia
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_cut_cb(NULL, NULL, NULL);
    }
    break;
    case 7: /* copy */ //SPR150705 15.11.2013 Lidia
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_copy_cb(NULL, NULL, NULL);
        break;
    }
    break;
    case 8: /* paste */ //SPR150705 15.11.2013 Lidia
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_paste_cb(NULL, NULL, NULL);
        break;
    }
    break;
    case 9: /* clear */ //SPR150705 15.11.2013 Lidia
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_clear_cb(NULL, NULL, NULL);
    }
    break;
    default:
        break;
    }
}

void SpreadSheet::do_sheet_menu(Widget widget, XtPointer client_data, XtPointer)
{
    int           row = 0, col = 0, tr = 0, tc = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    EVO_FlowNode* x1     = NULL;
    SpreadSheet*  page   = (SpreadSheet*)evm_get_info_pointer(widget);

    if (page == NULL)
    {
        return;
    }
    if (!page->SelectedCells(row, col, tr, tc))
    {
        // no one is selected... try to select the entry cell
        if (page->EntryCell(row, col))
        {
            page->SelectCells(row, col, row, col);
        }
        // otherwise nothing is selected
    }

    switch (number)
    {
    case 2: /* cut */
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_cut_cb(NULL, NULL, NULL);
    }
    break;
    case 3: /* copy */
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_copy_cb(NULL, NULL, NULL);
        break;
    }
    break;
    case 4: /* paste */
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
        edit_paste_cb(NULL, NULL, NULL);
        break;
    }
    break;
    case 5: /* clear */
    {
        XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_clear_cb(NULL, NULL, NULL);
         }
         break;
     default:
       break;
   }
}

void SpreadSheet::setupMenus(int ss_row, int ss_col)
{
    SharedMemory::lock shmLock;
    int menu = 5;
    EVO_FlowNode*      x1   = m_content_provider->get_row_flownode(ss_row - 2);
    m_popup_menu->disable_menu_entry(menu, 0);
    m_popup_menu->disable_menu_entry(menu, 1);

    // nothing if the heading row or if not in the cal name column
    if (ss_row > 0 && ss_col == 0)
    {
        //SPR150702 6.11.2013 Lidia
        BaseSymbol* object = x1->GetExecuteObj();
		ev_type xtype = EV_BEGIN_TYPES;
        if (object)
            xtype = object->GetType();
        if (xtype == EV_UTEST
            || xtype == EV_CTEST
            || xtype == EV_BIN)
        {
            m_popup_menu->enable_menu_entry(menu, 0);
            m_popup_menu->show_menu_entry(menu, 0);
        }
        else
        {
            m_popup_menu->hide_menu_entry(menu, 0);
        }
        m_popup_menu->enable_menu_entry(menu, 1);
        return;
    }

	menu = 0;
    m_popup_menu->disable_menu_entry(menu, 2);
    m_popup_menu->disable_menu_entry(menu, 3);
    m_popup_menu->disable_menu_entry(menu, 4);
    m_popup_menu->disable_menu_entry(menu, 5);

    if (ss_row > 0 && (ss_col == 2 || ss_col == 4))
    {
        m_popup_menu->enable_menu_entry(menu, 2);
        m_popup_menu->enable_menu_entry(menu, 3);
        m_popup_menu->enable_menu_entry(menu, 4);
        m_popup_menu->enable_menu_entry(menu, 5);
        return;
    }

	menu = 6;
    m_popup_menu->disable_menu_entry(menu, 0);
    m_popup_menu->disable_menu_entry(menu, 1);
    m_popup_menu->disable_menu_entry(menu, 2);
    m_popup_menu->disable_menu_entry(menu, 4);
    m_popup_menu->disable_menu_entry(menu, 5);
    m_popup_menu->disable_menu_entry(menu, 6);
    m_popup_menu->disable_menu_entry(menu, 7);
    m_popup_menu->disable_menu_entry(menu, 8);

    if (ss_row > 1 && (ss_col >= SPREAD_INITIAL_COLUMNS + LargestPortCount))
    {
        //SPR150702 6.11.2013 Lidia
        int     next_state = x1->GetNextStateByPort(ss_col - LargestPortCount - SPREAD_INITIAL_COLUMNS);
        bfNode* next_node  = NULL;
        if (next_state >= 0)
            next_node = graphicsObj->getNodeFromIndex(next_state);
        if (next_node)
        {
            BaseSymbol* object = next_node->flownode()->GetExecuteObj();
            ev_type     xtype  = EV_BEGIN_TYPES;
            if (object)
                xtype = object->GetType();
            if (xtype == EV_UTEST
                || xtype == EV_CTEST
                || xtype == EV_BIN)
            {
                m_popup_menu->enable_menu_entry(menu, 0);
                m_popup_menu->show_menu_entry(menu, 0);
            }
            else
            {
                m_popup_menu->hide_menu_entry(menu, 0);
            }
        }
        m_popup_menu->enable_menu_entry(menu, 1);
        m_popup_menu->enable_menu_entry(menu, 2);
        m_popup_menu->enable_menu_entry(menu, 4);
        m_popup_menu->enable_menu_entry(menu, 5);
        m_popup_menu->enable_menu_entry(menu, 6);
        m_popup_menu->enable_menu_entry(menu, 7);
        m_popup_menu->enable_menu_entry(menu, 8);
        return;
    }
}

const char* SpreadSheet::get_string(int app_row, int app_col, int ExprMode)
{ // for use with the command line.
    if (app_row == -1)
        return (current_view->get_flow_col_title(app_col));
    int         reason  = current_view->get_flow_col_reason(app_col);
    int         portnum = current_view->get_flow_col_portnumber(app_col);
    BaseSymbol* bs      = current_view->get_flow_col_basesymbol(app_col);
    return (m_content_provider->get_flow_row_string(app_row, ExprMode, reason, portnum, bs, site_num)); // exprdisplay
}

void SpreadSheet::adjustColumns(Boolean suppressRedraw)
{
    int num_rows = NRows();
    int num_cols = NCols();

    int* minWidths = new int[num_cols + 1];
    memset(minWidths, 0, sizeof(int) * (num_cols + 1));

    int first_visible_row = -1;
    int rr = 0;
    for (rr = 0; rr < num_rows; rr++)
    {
        int left = 0, top = 0, right = 0, bottom = 0;
        if (GetCellLocation(rr, SPREAD_NAME_COL, left, top, right, bottom))
        {
			first_visible_row = rr;
			break;
		}
	}


    minWidths[SPREAD_NAME_COL] = SPREAD_DEFAULT_MIN_COL_WIDTH;
    for (int cc = SPREAD_NAME_COL; cc < num_cols; cc++)
    {
        int textWidth = 68; // by default I'm not going smaller than this

		Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set
        // everything to the default
        if (first_visible_row >= 0)
		{
            for (rr = first_visible_row; rr < num_rows; rr++)
			{
				int rowWidth = -1;
                int left = 0, top = 0, right = 0, bottom = 0;
                if (!GetCellLocation(rr, cc, left, top, right, bottom))
				{
                    if (last_chance)
					{
						break; // stop when we get to non visible
                    }
					last_chance = True;
				}

				last_chance = False;
				SHStyleData style;
				style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc, &style);

				const char* text = getCellObjectText(rr, cc, (ev_ExprDisplayMode)getExprDisplay());
                if (text)
				{
					rowWidth = XTextWidth(style.font, text, strlen(text));
				}
                textWidth = maxWidth(rowWidth, textWidth);
			}
		}
        if (cc == SPREAD_NAME_COL)
        {
			textWidth += 80;
		}

		minWidths[cc] = textWidth;
	}

    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw, False);
    // SPR 161384 Klocwork memory leak
    delete[] minWidths;
}

void SpreadSheet::ReDimension(Boolean suppressRedraw)
{
    int num_obj = GetNumOfDisplayRows(); // number of rows in the cache
    int num_ss = NRows();

    if (num_obj > num_ss)
    {
        // we must grow by adding rows at the end
        int nInsertedRows = num_obj - num_ss;
        InsertRows(nInsertedRows, num_ss, False, 0, NULL, False);
    }
    else if (num_obj < num_ss)
    {
        // we must shrink
        int nDeletedRows = num_ss - num_obj;

        // be sure to leave at LEAST 1 row:
        nDeletedRows -= (num_obj == 0) ? 1 : 0;

        if (nDeletedRows > 0)
        {
            DeleteRows(nDeletedRows, 0, False, 0, NULL, False);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet
    num_obj = GetNumOfDisplayCols();
    num_ss = NCols();

    if (num_obj > num_ss)
    {
        // we must grow by adding cols at the end
        int nInsertedCols = num_obj - num_ss;
        InsertCols(nInsertedCols, num_ss, False, 0, NULL, False);
    }
    else if (num_obj < num_ss)
    {
        // we must shrink
        int nDeletedCols = num_ss - num_obj;

        // be sure to leave at LEAST 1 col:
        nDeletedCols -= (num_obj == 0) ? 1 : 0;

        if (nDeletedCols > 0)
        {
            // delete from the end so that we don't lose the columnwidths
            DeleteCols(nDeletedCols, 0, num_ss - nDeletedCols, 0, NULL, False);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet

    // allow the derived classes to make updates to their
    // column widths if desired.
    adjustColumns(suppressRedraw);
}

// wrapper to cause BOTH sheets to re-fill their cache,
// recalculate their dimensions, and then redraw everything
void SpreadSheet::RefreshAll(PrivacyWrapper<EVO_SubFlow> floptr)
{
      int ss_row = -1, ss_col = -1, tr = -1, tc = -1;
      // Removed the check for selected flownode. We don't really care at this point.

    TR_DEBUG0(FLOW_TOOL, BIT_12, 0, "SpreadSheet::RefreshAll() managed ");

      set_flow(floptr);

	  // resize based upon the size of the tables
      ReDimension(True);

        // dump and reread the data
      fillCache();

      // redraw all of the cells in the tables
      RedrawAll();

      //SPR150702 6.11.2013 Lidia
    if (EntryCell(ss_row, ss_col))
    {
        XmTextSetString(commandText, (char*)EV_NS(GetCellText(ss_row, ss_col)));
	  }
}

// how many categories do we have?
Boolean SpreadSheet::calculate_internals()
{
    return (True);
}

void SpreadSheet::set_port_view(int view)
{
    ViewPort = view;
    RedrawAll();
    EVO_SubFlow* ptr = get_selected_subflow();
    RefreshAll(PrivacyWrapper<EVO_SubFlow>(static_cast<EVO_SubFlow*>(ptr))); //tasatrya, SPR152033
}

int SpreadSheet::get_port_view_selection()
{
    switch (ViewPort)
    {
      //SPR152088 11.03.2014 Lidia
      case 0: return (FT_COL_EPORT_SITECOUNT);
      case 2: return (FT_COL_EPORT_INTERVAL);
      case 3: return (FT_COL_EPORT_ACTION);
      case 4: return (FT_COL_EPORT_LOCAL_RUN);
    default: return (FT_COL_EPORT_SITECOUNT);
    }
}
