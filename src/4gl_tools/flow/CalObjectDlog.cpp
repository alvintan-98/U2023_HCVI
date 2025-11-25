//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: CalObjectDlog.cxx
// Created: May 10, 2006
// Description: Encapsulates the dialog for Calibration Object Selection,
// creation, and composition. Allows for further extentions if so desired
//
#include "CalObjectDlog.hxx"
#include "bfWindow.hxx"
#include "evm_messagebox.hxx"
#ifndef _motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

extern CalObjectDlog * calSelectionDialog;
extern int_resource *ViewState;

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
extern bfNode *get_known_flownode (); // caching mechanism 6-9-95 VG
extern void apply_flownode_text_changes();  // 1-23-95 VG
extern void delete_cal_object(const char * string);
extern void AlertStatus ( const char* string ); //86643 5/12/2004 VG

extern void got_command ( const char *string );
extern const char * get_selected_sheet_cal();
extern EVO_FlowNode * get_selected_sheet_fn();

extern Boolean checkCellSelected();

static int global_delete_cal_row = -1;
//******************************************************************************
//******************************************************************************
//
//****************  C  A  L  O  B  J  E  C  T   S  H  E  E  T   ****************
//
//******************************************************************************
//******************************************************************************
// RefocusPrompt - we use a single Prompt Dialog and we use this funtion to change the
// prompt from Create to Rename etc.
void CalObjectDlog::RefocusPrompt( const char * new_title, EditorSheet * sheet,  const char * string,
                                   XtCallbackProc ok_cb, XtCallbackProc cancel_cb)
{
    Widget parentShell = XtParent(m_prompt_box);
    XStoreName ( DisplayP, XtWindow(parentShell), EV_NS(new_title));

    XtRemoveAllCallbacks(m_prompt_box, XmNokCallback);
    XtRemoveAllCallbacks(m_prompt_box, XmNcancelCallback);

    if (ok_cb) XtAddCallback(m_prompt_box, XmNokCallback, ok_cb, (XtPointer)sheet);
    if (cancel_cb) XtAddCallback(m_prompt_box, XmNcancelCallback, cancel_cb, (XtPointer)sheet);

    Widget textWid = XmSelectionBoxGetChild( m_prompt_box, XmDIALOG_TEXT );
    if (textWid) XmTextSetString(textWid, string?(char*)string:(char*)"");
}

// create_prompt_dlog  - creates the prompt dialog used for Create and Rename etc.
Widget CalObjectDlog::create_prompt_dlog(Widget parent, const char *title,  const char *dlog_name)
{
    Cardinal ac = 0;
    Arg      args[256];
    Cardinal cdc = 0;
    Boolean  argok = False;

    const char * name = dlog_name;
    if (name == NULL || *name == '\0') {
        name = "calibrationNameDialog";
    }

    ac = 0;
    XtSetArg(args[ac], XmNtitle, title); ac++;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNwidth, 253); ac++;
    XtSetArg(args[ac], XmNheight, 139); ac++;
    Widget newShell = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args, ac);

    ac = 0;
    XmString tmp0 = (XmString) BX_CONVERT(newShell, "Calibration Name:",
                XmRXmString, 0, &argok);
    XtSetArg(args[ac], XmNselectionLabelString, tmp0); if (argok) ac++;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNdefaultPosition, True); ac++;
    XtSetArg(args[ac], XmNautoUnmanage, False); ac++;
    XtSetArg(args[ac], XmNuserData, 0); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 253); ac++;
    XtSetArg(args[ac], XmNheight, 183); ac++;
    Widget newBox = XmCreateSelectionBox(newShell, (String)"newBox", args, ac);

    XtUnmanageChild( XmSelectionBoxGetChild( newBox, XmDIALOG_HELP_BUTTON));

    return newBox;
}


// 141922 dont let TestGroups play with Calibration
void CalObjectDlog::EnableDlog()
{
  XtSetSensitive ( m_main_form, true);
}

void CalObjectDlog::DisableDlog()
{
  XtSetSensitive ( m_main_form, false );
}


// create_dlog - creates the main CalObjectDlog dialog
void CalObjectDlog::create_dlog(Widget parent, const char * title, const char * dlog_name)
{
    Cardinal ac = 0;
    Arg      args[256];
    Cardinal cdc = 0;
    Boolean  argok = False;

    const char * name = dlog_name;
    if (name == NULL || *name == '\0')
    {
        name = "calibrationSelectionDialog";
    }

    ac = 0;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNtitle, title); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNwidth, 504); ac++;
    XtSetArg(args[ac], XmNheight, 300); ac++;
    Widget dlog = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args,  ac);

    ac = 0;
    argok = False;
    {
        XmString    tmp0;

        tmp0 = (XmString) BX_CONVERT(dlog, "", XmRXmString, 0, &argok);
        XtSetArg(args[ac], XmNselectionLabelString, tmp0); if (argok) ac++;
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
        XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNwidth, 504); ac++;
        XtSetArg(args[ac], XmNheight, 387); ac++;
        m_dlog_box = XmCreateSelectionBox(dlog, (String)"calSelectionBox", args, ac);

        /*
         * Free any memory allocated for resources.
         */
        XmStringFree((XmString)tmp0);
    }
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_CANCEL_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_APPLY_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_TEXT) );
    XtUnmanageChild( XmSelectionBoxGetChild( m_dlog_box, XmDIALOG_SELECTION_LABEL ));

    XtAddCallback(m_dlog_box, XmNmapCallback, CalObjectDlog::map_calibration, (XtPointer)this);
    XtAddCallback(m_dlog_box, XmNokCallback, CalObjectDlog::change_calibration, (XtPointer)this);

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
    XtSetArg(args[ac], XmNnoResize, False ); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 504); ac++;
    XtSetArg(args[ac], XmNheight, 387); ac++;
    m_main_form = XmCreateForm(m_dlog_box, (String)"calForm", args, ac);
    XtManageChild(m_main_form);

    // heres the final bit of magic, add the resize handler so that when the
    // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
    XtAddEventHandler ( m_dlog_box, StructureNotifyMask, False,
                       (XtEventHandler)resize_handler, (XtPointer)m_main_form );
}
/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
void CalObjectDlog::resize_handler ( Widget, XtPointer client, XEvent *event)
{
    switch( event->type ) {
        case ConfigureNotify :
            {
                Widget main_area = (Widget)client;
                Dimension height = 0;
                if (main_area) {
                    XtVaGetValues(main_area, XmNheight, &height, NULL);
                    // CAL_BUTTON_HEIGHT represents the area that the buttons
                    // use of the entire selection box.
                    height = ((event->xconfigure.height - CAL_BUTTON_HEIGHT) > 0)
                                ? event->xconfigure.height - CAL_BUTTON_HEIGHT
                                : height;
                    XtVaSetValues(main_area, XmNheight, height, NULL);
                }
            }
            break;
        default:
            break;
    }
}

// wrapper to cause BOTH sheets to re-fill their cache
void CalObjectDlog::FillCache()
{
    m_calSelectionSheet->fillCache(m_content_provider);
}

// wrapper to cause BOTH sheets to recalculate their dimensions
void CalObjectDlog::ReDimension(Boolean suppressRedraw)
{
    if (XtIsManaged(m_dlog_box))
    {
        m_calSelectionSheet->ReDimension(suppressRedraw);
    }
}
// wrapper to cause BOTH sheets to redraw everything
void CalObjectDlog::RedrawAll()
{
    m_calSelectionSheet->RedrawAll();
}

void CalObjectDlog::Sort()
{
    if (m_content_provider)
    {
        m_content_provider->ZapStringList();
        RefreshAll();
    }
}

// wrapper to cause BOTH sheets to re-fill their cache,
// recalculate their dimensions, and then redraw everything
void CalObjectDlog::RefreshAll()
{
  //  TR_DEBUG0( FLOW_TOOL,BIT_12,0,"CalObjectDlog::RefreshAll()");
    if (XtIsManaged(m_dlog_box))
    {
      // 10-03-2012 144665 MEM - removed the check for selected flownode. We don't really care at this point.

      TR_DEBUG0( FLOW_TOOL,BIT_12,0,"CalObjectDlog::RefreshAll() managed " );

      fill_list();

        // dump and reread the data
      FillCache();

      // resize based upon the size of the tables
      ReDimension(True);

      // redraw all of the cells in the tables
      RedrawAll();
    }
}

// map callback
void CalObjectDlog::map_calibration( Widget , XtPointer client_data, XtPointer )
{
    CalObjectDlog * this_dlog = (CalObjectDlog*)client_data;
    if (this_dlog)
    {
        this_dlog->RefreshAll();
    }
}


void CalObjectDlog::change_calibration( Widget , XtPointer client_data, XtPointer )
{
    CalObjectDlog * this_dlog = (CalObjectDlog*)client_data;
    if (this_dlog)
    {
        // get it ready to appropriately sort upon comming up
        StringList * list = this_dlog->GetContentProvider();
        if (list)
        {
            list->ZapStringList();
        }
    }
}


// creates the selection page of the dialog
void CalObjectDlog::add_selection_page(int page_num, const char * tab_name, Widget manager)
{
    Cardinal ac = 0;
    Arg      args[256];
    Cardinal cdc = 0;
    Boolean  argok = False;

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;
    XtSetArg(args[ac], XmNnoResize, False ); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNwidth, 504); ac++;
    XtSetArg(args[ac], XmNheight, 387); ac++;
    Widget page = XmCreateForm(manager, (String)"selectionPageForm", args, ac);
    XtManageChild(page);

    Widget scrolledWindow = XtVaCreateManagedWidget("selScrolledWindow",
                                    xmScrolledWindowWidgetClass, page,
                                    XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                    XmNrefigureMode, False, XmNallowResize, False,
                                    XmNtopAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNbottomAttachment, XmATTACH_FORM,
                                    NULL );
    Widget hscrollBar = XtVaCreateManagedWidget ("selHScroll",
                                    xmScrollBarWidgetClass, scrolledWindow,
                                    XmNorientation, XmHORIZONTAL,
                                    XmNheight, 16,
                                    NULL );
    Widget vscrollBar  = XtVaCreateManagedWidget ("selVScroll",
                                    xmScrollBarWidgetClass, scrolledWindow,
                                    XmNorientation, XmVERTICAL,
                                    XmNwidth, 16,
                                    NULL );
    Widget spreadsheet = XtVaCreateManagedWidget("selSSWidget",
                                    spreadsheetWidgetClass, scrolledWindow,
                                    NULL);

    XmScrolledWindowSetAreas( scrolledWindow, hscrollBar, vscrollBar, spreadsheet );

    m_calSelectionSheet = new CalSelectionSheet(m_global_gcm, this, spreadsheet, hscrollBar, vscrollBar);

    XtAddEventHandler ( spreadsheet, StructureNotifyMask, False,
                        (XtEventHandler)CalSelectionSheet::sheet_structure_handler,
                        (XtPointer)m_calSelectionSheet );

    XtAddCallback ( spreadsheet, XmNlosingFocusCallback, (XtCallbackProc)EditorSheet::focus_cb, m_calSelectionSheet );

    m_tab_mgr->insert_tab( page_num, tab_name, page ); // insert a new tab name, child
}

// pass the parent for the dlog. Probably going to be a main_window variation
CalObjectDlog::CalObjectDlog(Widget parent, Gcm * global_gcm, const char * dlog_name)
:m_global_gcm(global_gcm), m_dlog_box(NULL), m_tab_mgr(NULL), m_prompt_box(NULL), m_cal_finder_box(NULL),
m_calSelectionSheet(NULL),  m_content_provider(NULL)
{
    // create the basic dialog
    create_dlog(parent, "FlowNode Calibration", dlog_name);

    // create the tab manager and place it into the dialog
    m_tab_mgr = new evm_tab_manager ( m_main_form, EVM_TAB_TOP, 7 );

    Widget manager = m_tab_mgr->get_manager();  // the widget that contains this assembly, use
                                                // this widget to parent user tab children
    // create our empty content provide here
    m_content_provider = new StringList();

    // add the Calibration Table Page to the tab manager widget
    add_selection_page(0, "Calibration Table", manager);

    // now we can create the new boxes with the appropriate call backs
    m_prompt_box = create_prompt_dlog(m_dlog_box, "Calibration Name", "calNameBox");

}

CalObjectDlog::~CalObjectDlog()
{
    // delete at least the tab manager
    if (m_tab_mgr)
    {
        delete m_tab_mgr;
        m_tab_mgr = NULL;
    }
    if (m_calSelectionSheet)
    {
        delete m_calSelectionSheet;
        m_calSelectionSheet = NULL;
    }
    if (m_content_provider)
    {
        delete m_content_provider;
        m_content_provider = NULL;
    }
}


void CalObjectDlog::fill_list()
{
    char_list_xt * tmp = new char_list_xt(0, OBJECT_NAME_LENGTH );

    if (m_content_provider && tmp)
    {
        SharedMemory::lock shmLock;

        // get the list of calibration objects
        int num = TR_GetNumOfNames ( EV_CALIBRATION );
        if ( num > 0 )
        {
            tmp->grow_list ( num );
            char **list_ptr = tmp->get_list();
            TR_GetDisplayNameList ( &list_ptr[0], num, OBJECT_NAME_LENGTH, EV_CALIBRATION );

            tmp->sort_list();

            // now go through the list and and dump it into the main list
            for (int ll = 0; ll < num; ll++)
            {
                char * string = tmp->get_entry(ll);
                m_content_provider->AppendString(string); // by default won't allow dups
            }

            // now we have to remove things in the content provider that are no longer
            // there.
            num = m_content_provider->NumStrings();
            int last = num -1;
            for (int ss = 0; ss < num; ss++)
            {
                const char * string = m_content_provider->GetString(ss);
                if (flowTool_get_cal_object(string) == NULL)
                {
                    m_content_provider->DeleteString(ss, ss == last);
                }
            }
            m_content_provider->CompressStringList();
        }
        else
        {
            m_content_provider->ZapStringList();
        }
       
    }
     delete tmp;
}

Boolean flowTool_isSelected(const char * selected_cal, const char * other_cal)
{
    Boolean isSelected = False;
    if (selected_cal && other_cal)
    {
        isSelected = strcmp(selected_cal, other_cal) == 0;
    }

    return isSelected;
}

EVO_Calibration * flowTool_get_cal_object(const char * string)
{
    SharedMemory::lock shmLock;
    EVO_Calibration * calobj = NULL;
    if (string )
    {
        calobj = (EVO_Calibration *)TR_FindSymbol ( string, EV_CALIBRATION );
    }
    return calobj;
}

void flowTool_set_seleted_cal(const char * string)
{
    EVO_FlowNode *fn = NULL;

    SharedMemory::lock shmLock;
    if ( ViewState->GetValue() == CALIBRATION_FRAME )
    {
        got_command ( string );
    }
    else if (ViewState->GetValue() == GRAPHICS_FRAME)
    {
        bfNode *bn = get_known_flownode(); // returns single selected flownode 2-9-95 VG
        if (bn) fn = bn->flownode(); // returns single selected flownode 2-9-95 VG
        if ( fn )
        {
            EVO_Calibration *calobj = flowTool_get_cal_object(string);
            if ( calobj ) // found it, insert it
            {
                fn->PutCalObj( calobj );
            }
            else if (string == NULL || *string == '\0')
            {
                fn->PutCalObj( NULL );
            }
            apply_flownode_text_changes();  // 1-23-95 VG
        }
    }
}
void CalObjectDlog::Show()
{
    // if already managed, then trun to page 0
    if (m_dlog_box && !XtIsManaged(m_dlog_box) && XtIsRealized(m_dlog_box))
    {
        m_tab_mgr->select_tab(0);
        m_content_provider->ZapStringList();
    }
    // manage the dlog
    XtManageChild(m_dlog_box);
}

void CalObjectDlog::Hide()
{
    // unmanage the dlog
    XtUnmanageChild(m_dlog_box);
}

EVO_FlowNode * CalObjectDlog::get_selected_flownode()
{
  SharedMemory::lock shmLock;

  if ( ViewState->GetValue() == CALIBRATION_FRAME )
    {
      EVO_FlowNode *myfn = get_selected_sheet_fn();
      if ( myfn && myfn->IsTestGroup() )
	{
	  EnableDlog(); // 141922
	  return myfn;
	}
    }
  else if ( ViewState->GetValue() == GRAPHICS_FRAME )
    {
      bfNode *bn = get_known_flownode(); // returns single selected flownode 2-9-95 VG
      set_view_bfn ( FT_CALS, bn );
      if (bn && bn->flownode() && bn->flownode()->IsTestGroup() )
	{
	  EnableDlog(); // 141922
	  return bn->flownode();
	}
    }
  DisableDlog(); // 141922
  return NULL;
}
// note how we check what our view is... if you don't, this tool will crash
const char * CalObjectDlog::get_selected_cal()
{
    SharedMemory::lock shmLock;

    if ( ViewState->GetValue() == CALIBRATION_FRAME )
    {
        return get_selected_sheet_cal();
    }
    else if ( ViewState->GetValue() == GRAPHICS_FRAME )
    {
        bfNode *bn = get_known_flownode(); // returns single selected flownode 2-9-95 VG
        if (bn && bn->flownode() )
        {
            EVO_FlowNode *fn = bn->flownode(); // returns single selected flownode 2-9-95 VG
            if (fn)
            {
                EVO_Calibration *calobj = fn->GetCalObj();
                if (calobj) return calobj->GetDisplayName();
            }
        }
    }
    return NULL;
}



//******************************************************************************
//******************************************************************************
//
//***************        E  D   I   T   O   R  S   H   E   E   T   *************
//
//******************************************************************************
//******************************************************************************

EditorSheet::~EditorSheet()
{
    if (m_popup_menu)
    {
        delete m_popup_menu;
        m_popup_menu = NULL;
    }

    if (m_paste_handler)
    {
        delete m_paste_handler;
        m_paste_handler = NULL;
    }

    if (m_default_style)
    {
        delete m_default_style;
        m_default_style = NULL;
    }

    free_table();
}


EditorSheet::EditorSheet( Gcm * global_gcm, CalObjectDlog *parent, int numRows, int numCols )
:  m_global_gcm(global_gcm),m_lastClick(0), m_clickRow(-1), m_clickCol(-1), m_parent_dlog(parent),
m_popup_menu(NULL), m_paste_handler(NULL), m_cache_table(NULL), m_max_composite_cols(0),
m_default_style(NULL), m_delete_cal_ok(NULL)
{
    SetDimensions(numRows, numCols);
    ScrollHorizontally(0);
    SetColHeading( SH_NO_HEADING );
    SetRowHeading( SH_NO_HEADING );

    m_default_style = new SHStyleData(SH_STY_PLAIN, SH_READ_ONLY);
    m_default_style->changeBackground(m_global_gcm->get_color(GCM_CELL_READONLY));

    m_paste_handler = new SHPasteHandler(this);
    SetPasteHandler(m_paste_handler);
}

void EditorSheet::focus_cb ( Widget , XtPointer client, XtPointer call_data )
{
    XmAnyCallbackStruct *acs=(XmAnyCallbackStruct*)call_data;
    EditorSheet * sheet = (EditorSheet*)client;
    if (sheet && acs && acs->reason == FocusOut)
    {
        sheet->CompleteCurrentEntry();
    }
}

int EditorSheet::GetNumOfDisplayRows()
{
    // number of cal items we found when we filled the list,
    // 1 row for the heading and 1 row for the blank auto add row.
    StringList * calItems = m_parent_dlog->GetContentProvider();
    int num = calItems?calItems->NumStrings():0;
    return num + 1 + 1;
}

Boolean EditorSheet::isReadOnly(int ss_row, int ss_col)
{
    SHStyleData cellstyle;

    memset(reinterpret_cast<void*>(&cellstyle), 0, sizeof(SHStyleData));
    cellstyle.baseStyle = SH_STY_PLAIN;
    FetchCellStyle( ss_row, ss_col, &cellstyle);

    return cellstyle.baseStyle == SH_STY_READ_ONLY;
}

void EditorSheet::ReDimension(Boolean suppressRedraw)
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
        nDeletedRows -= (num_obj == 0)?1:0;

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
        nDeletedCols -= (num_obj == 0)?1:0;

        if (nDeletedCols > 0)
        {
            // delete from the end so that we don't lose the columnwidths
            DeleteCols(nDeletedCols, 0, num_ss-nDeletedCols, 0, NULL, False);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet

    // allow the derived classes to make updates to their
    // column widths if desired.
    adjustColumns(suppressRedraw);
}

Boolean flowTool_isAComposite(const char * cal_name)
{
    if (cal_name && *cal_name)
    {
        SharedMemory::lock shmLock;
        EVO_Calibration * calobj = flowTool_get_cal_object( cal_name );
        if (calobj )
        {
            return calobj->IsaComposite();
        }
    }
    return False;
}

Boolean flowTool_AllowedToUseCompCal(EVO_FlowNode * flowNode)
{
    if (flowNode)
    {
        SharedMemory::lock shmLock;

        if (flowNode->AllowedToUseCompCal())
        {
            return True;
        }
    }
    return False;
}


CacheCell *EditorSheet::MakeSelectCell(const char * cal_name, const char * /*selected_cal*/, EVO_FlowNode * selected_fn,
                                       Boolean isSelected )
{
    if (cal_name)
    {
        CacheCellBuilder builder;

        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

        if (selected_fn && (!flowTool_isAComposite(cal_name) || flowTool_AllowedToUseCompCal(selected_fn)))
        {
            builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_TOGGLE_BUTTON));

            if (isSelected)
            {
                // turn on the toggle
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("on")));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("on")));

                // use the same color as the category selection's color for showing the selected
                builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(m_global_gcm->get_color( GCM_CELL_SELECT )));
            }
            else
            {
                // turn on the toggle
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("off")));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("off")));
            }
        }
        else
        {
            // use the same color as the category selection's color for showing the selected
            builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(m_global_gcm->get_color( GCM_CELL_SELECT )));
        }

        return builder.MakeCacheCell();
    }
    return NULL;
}
const char * EditorSheet::GetCalName(int ss_row)
{
    int ss_col = -1;
    if (ss_row >= 0 || EntryCell(ss_row, ss_col))
    {
        return getCellText(ss_row, CAL_NAME_COL);
    }
    return NULL;
}



CacheCell *EditorSheet::MakeNameCell(const char * cal_name, const char * selected_cal)
{
    if (cal_name)
    {
        CacheCellBuilder builder;

        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

        EVO_Calibration *cal_obj = flowTool_get_cal_object(cal_name);

        if (selected_cal && strcmp(selected_cal, cal_name) == 0)
        {
            // use the same color as the category selection's color for showing the selected
            builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(m_global_gcm->get_color(GCM_CELL_SELECT )));
        }
        else
        {
            // see if this cal is editable.
             if (cal_obj && cal_obj->IsaStandardCal(false))
             {
                // use the same color as the category selection's color for showing the selected
                builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(m_global_gcm->get_color(GCM_CELL_SELECT )));
             }
        }
        if (cal_obj && cal_obj->IsaStandardCal(false))
        {
            // set the read only flag here
            builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_READ_ONLY));
        }
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cal_name)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(cal_name)));
        return builder.MakeCacheCell();
    }
    return NULL;
}

const char * EditorSheet::getCellText( int ss_row, int ss_col )
{
     if ( m_cache_table)
    {
        CacheCell * cell = m_cache_table->GetCell(ss_row, ss_col);
        if (cell)
        {
            return cell->FetchCellString(ev_ShowValue);
        }
    }
    return NULL;
}

char *EditorSheet::FetchCellText( int ss_row, int ss_col, Boolean , Boolean )
{
    return SHStrDup(getCellText(ss_row, ss_col));
}

void EditorSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    if (m_cache_table)
    {
        const SHStyleData * cell_style = NULL;
        CacheCell * cell = m_cache_table->GetCell(ss_row, ss_col);
        if (cell)
        {
            cell_style = cell->FetchCellStyle();
            if (cell_style)
            {
                *style = *cell_style;
            }
        }

        // if we haven't supplied a style, use the default ... except if this is
        // the name column we leave this available for them to auto add
        if (cell_style == NULL && m_default_style && ss_col != CAL_NAME_COL)
        {
            *style = *m_default_style;
        }
    }
}
void EditorSheet::free_table()
{
    if (m_cache_table)
    {
        delete m_cache_table;
        m_cache_table = NULL;
    }
}
CacheTable * EditorSheet::make_table()
{
    free_table();
    return new CacheTable(ROW_ORIENTATION);
}
CacheTable * EditorSheet::zap_table()
{
    free_table();
    return make_table();
}

void EditorSheet::SetCalName(int ss_row, const char *text)
{
    if (m_cache_table)
    {
        // what do we have now?
        const char * got = getCellText(ss_row, CAL_NAME_COL);

        // text is empty and got is NOT empty
        if ((text == NULL || *text == '\0')  && (got != NULL && *got != '\0'))
        {
            // this is the same function that the M3->Delete Calibration... calls
            // which means we inform the user with a dlog pop-up and follow their
            // OK/Cancel selection. Eventually, works off the spreadsheet's
            // EntryCell.
            start_delete_calibration(ss_row);
        }
        // text is NOT empty and got exists and they are NOT the same
        else if (text && *text != '\0' && got && *got != '\0' )
        {
            if ( strcmp(text, got) != 0)  // protect against unwanted spreadsheet events
            {
               // then this is a rename
               SharedMemory::lock shmLock;     // get semaphore
               TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, " SetCalName() %s", got );
               char * safe_got = SHStrDup(got); // copy this b/c it's going away and we need it for the
                                                // content providers string replacemnt

               EVO_Calibration *cal_boy = flowTool_get_cal_object(got);
               if ( cal_boy )
               {
                    if ( cal_boy->Rename(text) )
                    {
                        UpdateStatus("Renamed selected calibration object.");

                        // replace the string in our string list
                        StringList * list = m_parent_dlog->GetContentProvider();
                        if (list)
                        {
                            list->ReplaceString(safe_got, text);
                        }
                        // just refresh everything for now. This should keep things in sync
                        m_parent_dlog->RefreshAll();
                    }
                    else AlertStatus( "Failed to rename selected calibration object.");
                }
                else  AlertStatus( "Calibration object not found.");

                delete [] safe_got;
            }
        }
        // text is NOT empty but got doesn't exist, create it
        else if (text && *text && !TR_SymbolExists( text ))
        {
            // then this is a create
            SharedMemory::lock shmLock;     // get semaphore

            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            EVO_Calibration * calobj = new(BASE_SHMINFO) EVO_Calibration( text );

            XFlush(gcm->get_display());            // now flush that message out quickly
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                // Note that we're sort of hacking this but, we don't want the flow tool
                                                                // to do any further processing when this message is recieved

            if (calobj == NULL)
            {
                AlertStatus( "Failed to create calibration object.");
            }
            else
            {
                // just refresh everything for now. This should keep things in sync
                m_parent_dlog->RefreshAll();
            }
        }
        else
        {
            // do nothing
        }
    }
}

// either a flow node or cell is selected, then return True else return False
Boolean EditorSheet::checkNodeSelected()
{
    Boolean isNode = False;

    if (ViewState->GetValue() == CALIBRATION_FRAME)
    {
        isNode = checkCellSelected();
        if (isNode == False)
        {
            AlertStatus("No flow node is selected.");
        }
    }
    else if (ViewState->GetValue() == GRAPHICS_FRAME)
    {
        bfNode *bn = get_known_flownode();
        if (bn && bn->flownode())
        {
            isNode = True;
        }
        else
        {
            AlertStatus("No flow node is selected.");
        }
    }

    return isNode;
}

void  EditorSheet::SetCalSelection(int ss_row, const char * text)
{
    if (m_cache_table)
    {
        if ( !checkNodeSelected())
        {
            // checkNodeSelected presents the alertstatus message
            // as appropriate
            return;
        }

        // what do we have now?
        const char * got = getCellText(ss_row, CAL_SELECTION_COL);

        // then turn off or turn on the selection.
        // text is NOT empty and got exists and they are NOT the same
        if (text && *text != '\0' && got && *got != '\0' && strcmp(text, got) != 0)
        {
            if (strcmp(text, "on") == 0)
            {
                // then find what name was selected and then set the cal
                const char * cal_name = getCellText(ss_row, CAL_NAME_COL);
                flowTool_set_seleted_cal(cal_name);

                // the other selection toggles will need to be updated as well
                // as this one. so reread everything
                m_parent_dlog->RefreshAll();
            }
            else if (strcmp(text, "off") == 0)
            {
                // then clear out whatever was selected for this node
                flowTool_set_seleted_cal(NULL);

                // although only this one will need to be refreshed, do this for
                // now so we get both spreadsheets.
                m_parent_dlog->RefreshAll();
            }

            // else this isn't wax "on" or wax "off"
        }
        // a cut is the same as off
        else if ((text == NULL || *text == '\0')  && (got != NULL && *got != '\0'))
        {
             // then clear out whatever was selected for this node
            flowTool_set_seleted_cal(NULL);

            // although only this one will need to be refreshed, do this for
            // now so we get both spreadsheets.
            m_parent_dlog->RefreshAll();
        }
    }
}

void EditorSheet::do_rename_ok( Widget , XtPointer client, XtPointer)
{
    EditorSheet * sheet = (EditorSheet *)client;
    if (sheet)
    {
        int ss_row = -1, ss_col = -1;
        if (sheet->EntryCell(ss_row, ss_col))
        {
            const char * cal_name = sheet->getCellText(ss_row, CAL_NAME_COL);
            Widget textWid = calSelectionDialog->BoxGetChild( XmDIALOG_TEXT );
            char * selectedText = NULL;
            if (textWid)
            {
               selectedText = XmTextGetString(textWid);
            }
            if ( selectedText && *selectedText && cal_name && *cal_name)
            {
                sheet->SetCellText(ss_row, CAL_NAME_COL, selectedText);
            }
            if (selectedText) XtFree(selectedText);
        }
    }
   calSelectionDialog->HidePrompt();
}

void EditorSheet::cancelPromptcb( Widget, XtPointer, XtPointer)
{
   calSelectionDialog->HidePrompt();
}

void EditorSheet::start_rename_calibration()
{
    // make sure we've got something to rename
    int ss_row = -1, ss_col = -1;
    if (EntryCell(ss_row, ss_col))
    {
        const char * cal_name = getCellText(ss_row, CAL_NAME_COL);
        if (cal_name && *cal_name)
        {
            m_parent_dlog->RefocusPrompt( "Rename Calibration", this,  cal_name, do_rename_ok,
                                                cancelPromptcb);
            m_parent_dlog->ShowPrompt();
        }
    }
}

void EditorSheet::do_create_ok( Widget, XtPointer client, XtPointer)
{
    EditorSheet * sheet = (EditorSheet *)client;
    if (sheet)
    {
        int ss_row = sheet->NRows()-1;
        Widget textWid = calSelectionDialog->BoxGetChild( XmDIALOG_TEXT );

        if (textWid)
        {
           char * selectedText = XmTextGetString(textWid);
           if ( selectedText && *selectedText)
           {
               sheet->SetCellText(ss_row, CAL_NAME_COL, selectedText);
           }
           if (selectedText) XtFree(selectedText);
        }
    }
   calSelectionDialog->HidePrompt();
}

void EditorSheet::start_create_calibration()
{
    // make sure we've got something to rename
    int ss_row = -1, ss_col = -1;
    if (EntryCell(ss_row, ss_col))
    {
        m_parent_dlog->RefocusPrompt( "Create New Calibration", this,  NULL, do_create_ok,
                                       cancelPromptcb);
        m_parent_dlog->ShowPrompt();
    }
}

// which means we inform the user with a dlog pop-up and follow their
// OK/Cancel selection. m_delete_cal_ok works off the spreadsheet's EntryCell.
void EditorSheet::start_delete_calibration(int ss_row)
{
    const char * cal_name = getCellText(ss_row, CAL_NAME_COL);
    if (cal_name && *cal_name && m_delete_cal_ok)
    {
        // set up the proper delete
        global_delete_cal_row = ss_row;

        int len = strlen(cal_name);
        char * message = new char [len + 128];
        memset(message, 0, len+128);

        sprintf(message, "  OK to permanently delete \"%s\"?  ", cal_name);

        EV_MessageBox( calSelectionDialog->GetDlog(), EV_MB_WARNING, EV_MB_YES_NO_STYLE, "Warning",
                       message, m_delete_cal_ok,  NULL);
        delete [] message;
    }

}
//******************************************************************************
//******************************************************************************
//
//*******************   C A L S E L E C T I O N  S H E E T   *******************
//
//******************************************************************************
//******************************************************************************
CalSelectionSheet::CalSelectionSheet( Gcm *global_gcm, CalObjectDlog *parent, Widget spreadsheet,
                                      Widget hscrollBar, Widget vscrollBar)
: EditorSheet(global_gcm, parent, 4, 2)
{
      XtVaSetValues ( spreadsheet, spreadsheetNinterface, this,
                      spreadsheetNhScrollBar, hscrollBar,
                      spreadsheetNvScrollBar, vscrollBar,
                      spreadsheetNplainFont, global_gcm->get_font (GCM_CELL_FONT),
                      spreadsheetNheadingFont, global_gcm->get_font (GCM_CELL_FONT),
                      spreadsheetNboldHeadingFont, global_gcm->get_font (GCM_CELL_FONT),
                      NULL);

      m_popup_menu = createSheetMenu();

      // hook up our specialty callbacks
      m_delete_cal_ok = deleteCalCallback;
}

CalSelectionSheet::~CalSelectionSheet()
{
}

void CalSelectionSheet::deleteCalCallback( Widget, XtPointer, XtPointer)
{
    int ss_row = global_delete_cal_row, ss_col = CAL_NAME_COL;

    CalSelectionSheet * sheet = (CalSelectionSheet*)calSelectionDialog->GetSelectionSheet();
    if ( sheet && ss_row > 0 )
    {
        const char * cal_name = sheet->getCellText(ss_row, CAL_NAME_COL);
        if (cal_name && *cal_name)
        {
            delete_cal_object(cal_name); // don't use cal_name after this --- it's a gonner

            // just refresh everything for now. This should keep things in sync
            calSelectionDialog->RefreshAll();
        }
    }
}
Boolean CalSelectionSheet::StoreCellText(int ss_row, int ss_col, const char *text, Boolean, SHUndoEvent* )
{
    Boolean rval = True; // returning anything but True causes the EntryCell not to advance
                         // this may be the right thing to do, but it confuses users.
    if (m_cache_table)
    {
        // selection has 2 columns....
        switch(ss_col)
        {
            case CAL_SELECTION_COL:
            {
                SetCalSelection(ss_row, text);
            }
            break;
            case  CAL_NAME_COL:
            {
                // we are editing the cal object column
                SetCalName(ss_row, text);
            }
            break;
        }
    }
    return rval;
}

const char * CAL_SELECTION_HEADING[] = {"Selection", "Calibration Object"};

CacheCell *CalSelectionSheet::MakeHeadingCell(int column)
{
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(CAL_SELECTION_HEADING[column])));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(CAL_SELECTION_HEADING[column])));

    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_READ_ONLY));
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_SELECT
                                                        |SH_NO_TEXT_EDIT
                                                        |SH_TRACK_SELECTION
                                                        |SH_COL_HEADING_BEHAVIOR
                                                        |SH_HEADING_SHADOWS));

    Pixel bg = m_global_gcm->get_color( GCM_CELL_HEADER );
    builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));

    return builder.MakeCacheCell();
}
int CalSelectionSheet::GetNumOfDisplayCols()
{
    // 1 col for selection, 1 col for cal object
    return 2;
}
void CalSelectionSheet::PostBGMenu(int ss_row, int ss_col, XEvent * event)
{
    int menu_to_use = MULTIMENU_DEFAULT;

    setup_menu_0(ss_row, ss_col);

    m_popup_menu->popup_menu(0, (XButtonPressedEvent*)event);
}

void CalSelectionSheet::adjustColumns(Boolean suppressRedraw)
{
    // how many columns
    int num_ss_cols = NCols();
    if (num_ss_cols != 2) {  return; }

    // what should the column sizes be?
    int minWidths [2];
    Dimension width = 0;

    XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);

    // column == 0 is the selection toggle
    minWidths[0] = CAL_SELECTION_WIDTH;
    minWidths[1] = width - CAL_SELECTION_WIDTH - SHEET_SCROLLBAR_WIDTH; // widget width minus toggle and scrollbar widths

    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw,False);
}

void CalSelectionSheet::fillCache(StringList *calItems)
{
    if (calItems == NULL) return; // should never happen
    m_cache_table = zap_table();

    int num_calItems = calItems->NumStrings();

    // because this is a list model, we don't do a lazy fill.
    // fill up all of the cells in this sheet's cache table

    CacheCell *head = MakeHeadingCell(0);
    m_cache_table->SetCell(head, 0, 0);

    head = MakeHeadingCell(1);
    m_cache_table->SetCell(head, 0,1);

    SharedMemory::lock shmLock;
    const char * selected_cal_name = m_parent_dlog->get_selected_cal();
    EVO_FlowNode * selected_fn = m_parent_dlog->get_selected_flownode();

    for (int rr = 0; rr < num_calItems; rr++)
    {
        Boolean isSelected = flowTool_isSelected(selected_cal_name, calItems->GetString(rr));

        CacheCell *sel_cell = MakeSelectCell(calItems->GetString(rr), selected_cal_name, selected_fn, isSelected);
        m_cache_table->SetCell(sel_cell, rr+1, 0);

        CacheCell *name_cell = MakeNameCell(calItems->GetString(rr), selected_cal_name);
        m_cache_table->SetCell(name_cell, rr+1, 1);
    }
    adjustColumns(True);
}


void CalSelectionSheet::do_selection_menu( Widget w, XtPointer client_data, XmAnyCallbackStruct * )
{
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    CalSelectionSheet *sheet = ( CalSelectionSheet *)evm_get_info_pointer ( w );

    if (sheet == NULL) return;

    switch ( number )
    {
        case 2 :
        // 2 Create Calibration...
            {
                sheet->start_create_calibration();
            }
        break;
        case 3:
         // 3 Rename Calibration...
            {
                sheet->start_rename_calibration();
            }
        break;
        case 4:
         // 4 Delete Calibration...
            {
                 // you MUST have an entry cell selected
                int ss_row = -1, ss_col = -1;
                if (!sheet->EntryCell(ss_row, ss_col))
                {
                    AlertStatus("No calibration is selected");
                    return;
                }
                sheet->start_delete_calibration(ss_row);
            }
        break;
        case 5:
         // 5 Sort
            {
                calSelectionDialog->Sort();
            }
        break;
        case 7:
         // 7 copy
            {
                 int ss_row = -1, ss_col = -1, tr = -1, tc = -1;
                 XmProcessTraversal( sheet->GetWidget(), XmTRAVERSE_CURRENT);
                 // the spreadsheet's ccp works off of the selected cells
                 if ( !sheet->SelectedCells( ss_row, ss_col, tr, tc ) )
                 {
                    // no one is selected... try to select the entry cell
                    if ( sheet->EntryCell ( ss_row, ss_col ) )
                    {
                        sheet->SelectCells( ss_row, ss_col, ss_row, ss_col );
                    }
                    // otherwise nothing is selected
                }
                // now do the copy
                evm_copy(calSelectionDialog->GetDlog());
            }
        break;
    }
}

void CalSelectionSheet::setup_menu_0(int ss_row, int ss_col)
{
    int menu = 0;
    m_popup_menu->disable_menu_entry(menu, 2 );// Create Calibration...
    m_popup_menu->disable_menu_entry(menu, 3 );// Rename Calibration...
    m_popup_menu->disable_menu_entry(menu, 4 );// Delete Calibration...
    m_popup_menu->disable_menu_entry(menu, 5 );// Sort
    m_popup_menu->disable_menu_entry(menu, 7 );// Copy

    // nothing if the heading row or if not in the cal name column
    if (ss_row > 0 && ss_col == CAL_NAME_COL)
    {
        m_popup_menu->enable_menu_entry(menu, 2 );// Create Calibration...
        m_popup_menu->enable_menu_entry(menu, 5 );// Sort

        // can't do these things if there ain't nothing to do it with
        if (ss_row != NRows() -1  && !isReadOnly(ss_row, ss_col))
        {
            m_popup_menu->enable_menu_entry(menu, 3 );// Rename Calibration...
            m_popup_menu->enable_menu_entry(menu, 4 );// Delete Calibration...
            m_popup_menu->enable_menu_entry(menu, 7 );// Copy
        }
        return;
    }
}

evm_multimenu * CalSelectionSheet::createSheetMenu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "calSelection", (XtCallbackProc)do_selection_menu);

    menu_control->add_menu_entry( 0, XmTITLE  ); // 0 Selection Heading
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 2 Create Calibration...
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 3 Rename Calibration...
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 4 Delete Calibration...
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 5 Sort
    menu_control->add_menu_entry( 0, XmSEPARATOR ); // 6
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // 7 Copy
    return menu_control;
}

void CalSelectionSheet::sheet_structure_handler( Widget, XtPointer data, XEvent *)
{
    CalSelectionSheet * sheet = (CalSelectionSheet *)data;
    if (sheet) sheet->adjustColumns(False);
}


//******************************************************************************
//******************************************************************************
//
//**************************   S T R I N G L I S T   ***************************
//
//******************************************************************************
//******************************************************************************

StringList::StringList()
{
    // since we won't be growing this very deep, then keep the
    // increment small... see if this works ok
    set_grow_size(PTR_BASE_GROW);
}
StringList::~StringList()
{
     ZapStringList();
}
void StringList::CompressStringList()
{
    compress_array();
}
void StringList::DeleteString(int at, Boolean compressIt)
{
    char * string = (char*)get_index(at);
    if ( string )
    {
        delete [] string;
        clearString(at);
    }
    if (compressIt)
    {
        CompressStringList();
    }
}
const char * StringList::GetString(int at)
{
    if (at > -1 )
    {
        return  (const char*)get_index(at);
    }
    return NULL;
}

int  StringList::find_index( const void* the_ptr) const
{
    if (( the_ptr == NULL ) || ( void_ptr == NULL )) return -1;
    return FindString((const char*) the_ptr);
}

// blanks don't match
int StringList::FindString( const char* the_ptr) const
{
   if (( the_ptr == NULL ) || ( void_ptr == NULL )) return -1;
   int last_index = get_last();
   for( int ii = 0; ii <= last_index; ii++ )
   {
      const char* ch_ptr = (const char*)void_ptr[ii];

      if( ch_ptr)
      {
        if ( the_ptr == ch_ptr ) return ii;
        if (*ch_ptr && *the_ptr && strcmp(ch_ptr, the_ptr) == 0) return ii;
      }
   }
   return -1;
}
void StringList::AppendString(char * string, Boolean allowDuplicate)
{
    append_tail((void*)SHStrDup(string), allowDuplicate);
}

void StringList::ReplaceString(const char *was, const char *is)
{
    if (was && *was)
    {
        // done if the match
        if (is && strcmp(was, is) == 0) return;

        int num = NumStrings();
        int loc = FindString(was);
        for ( int ii = 0; (ii < num) && (loc >= 0); ii++)
        {
            // smokey the bear says - only you can stop memory leaks
            char * old_str = (char*)get_index(loc);
            if (old_str)
            {
                delete [] old_str;
            }
            // fill in that dangling participal
            set_index(loc, (void*)SHStrDup(is));

            // any more?
            loc = FindString(was);
        }
        // set_index doesn't recalc
        calculate_internals(); // fix other stats
    }
}
int StringList::NumStrings()
{
    return get_non_null();
}
void StringList::clearString(int at)
{
    clear_index(at);
}
void StringList::SortStringList()
{

}

void StringList::ZapStringList()
{
    int num = get_array_length();
    for ( int ii = 0; ii < num; ii++ )
    {
        DeleteString(ii);
    }
    CompressStringList();
}

//SPR 143463 LM 27.08.2013

//Alloc FlowNode
flow_row *StringList::alloc_flow_row( EVO_FlowNode *xfn )
{
   flow_row *temp = new flow_row ( xfn );
   return ( temp );
}

//insert FlowNode to StringList
void StringList::set_flow_row ( int position, EVO_FlowNode *zfn  )
{
   insert_index(position, (void*)alloc_flow_row(zfn));
}

//swap FlowNode1 and FlowNode2 in StringList
void StringList::swap_flow_rows(int position1, int position2)
{
	swap_index(position1, position2);
}

//get string
const char* StringList::get_flow_row_string ( int position, int expr_value, int column, int portnumber, BaseSymbol* basesym, int site_number )
{
    if ( get_index ( position ) != NULL )
    {
       flow_row* temp = (flow_row*)get_index (position);
       return ( temp->get_node_string ( column, expr_value, portnumber, basesym, site_number ) );
    } else return NULL;
}

//set string
void StringList::set_flow_row_string (int position, int column, int portnumber, const char* string, BaseSymbol* basesym, int site_number)
{
    if ( get_index ( position ) != NULL )
    {
       flow_row* temp = (flow_row*)get_index (position);
       temp->set_node_string ( column, portnumber, string, basesym, site_number );
    }
}

//dealoloc FlowNode
void StringList::dealloc_flow_row ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       flow_row* temp = (flow_row*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}

//clear StringList
void StringList::clear_array()
{
   for ( int i=0; i<void_ptr_length; i++ )
      dealloc_flow_row(i);
}

//get FlowNode from StringList
EVO_FlowNode *StringList::get_row_flownode( int position ) // 2-1-95 VG
{
      flow_row* temp = (flow_row*)get_index (position);
      if ( temp )
      {
         return ( temp->get_node() );
      }
      return NULL;
}

//SPR143462, tasatrya, 02/24/2014
bool StringList::CheckForSubFlow(EVO_FlowNode* pFlowNode)
{
	assert(pFlowNode);

    SharedMemory::lock shmLock;
    ev_type xtype = EV_NOTHING;
    BaseSymbol *object = pFlowNode->GetExecuteObj();
    if ( object )
        xtype = object->GetType();

	if (xtype == EV_SHARED_SUBFLOW || xtype == EV_SUBFLOW)
	{
		return true;
	}
	return false;
}

bool StringList::CheckForTestGroup(EVO_FlowNode* pFlowNode)
{
	assert(pFlowNode);

    SharedMemory::lock shmLock;
    ev_type xtype = EV_NOTHING;
    BaseSymbol *object = pFlowNode->GetExecuteObj();
    if ( object )
        xtype = object->GetType();

    if (xtype == EV_UTEST || xtype == EV_CTEST || xtype == EV_ETEST )
	{
		return true;
	}
	return false;
}

const char* StringList::GetName(EVO_FlowNode* pFlowNode)
{
	bool subFlow = CheckForSubFlow(pFlowNode);
	bool testGroup = CheckForTestGroup(pFlowNode);
	const char* name = NULL;
	if (subFlow)
	{
		name = pFlowNode->GetExecuteObjName();
	}
	else if (testGroup)
	{
		name = pFlowNode->GetDisplayName();
	}
	return name;
}




