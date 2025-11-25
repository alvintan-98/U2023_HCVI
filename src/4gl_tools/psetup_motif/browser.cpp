////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

#ifndef _BROWSER_HXX_
#include "browser.hxx"
#endif
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

const char *BROWSER_TITLE = "Browser";


/**********************************************************
* *
* *
* *               B R O W S E R  S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

BrowserSheet::BrowserSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                     int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, 1), m_adapter(NULL)
{
    m_adapter = new ViewSheetAdapter();

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    SetColMinWidth(120, True, 0,INT_MAX, False,True);

    // we don't allow the user to resize the columns for the browser
    DisableResizeDragging( True, True );

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

BrowserSheet::~BrowserSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}


void BrowserSheet::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) return;
    Browser * ed = (Browser*)GetEditor();
    if(ed == NULL){return;}

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 

    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if (cell == NULL) return;

    char node_type = getRowNodeType(ss_row);
    EW_TYPE editor_type = getRowEditorType(ss_row);
    char folder_state = getRowFolderState(ss_row);
    int level = getRowNodeLevel(ss_row);
    level = level<0?0:level;

   // fprintf(stderr, "drawcell::string(%d) @ level(%d) = %s\n", 
   //         ss_row,level, EV_NS(cell->FetchCellDisplayStr()));
    TR_DEBUG3 ( PSET_TOOL, BIT_6, 0,"drawcell::string(%d) @ level(%d) = %s", 
            ss_row, level, EV_NS(cell->FetchCellDisplayStr()));

    // erase the current background
    Pixel bg;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL); 

    // set up our line drawing stuff
    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );

    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);

    int v_center_pt = top + LEVEL_QUANTA/2;

    if(node_type == TF_TREE_FOLDER)
    {
        XDrawRectangle( display, window, gc,  
                        from_x, from_y, to_x - from_x, to_y - from_y);

        if(folder_state == TF_TREE_FOLDER_OPENED)
        {
            XDrawString(display, window, gc, 
                        left + 4 + (LEVEL_QUANTA * level), 
                        v_center_pt+3, "-", strlen("-"));      

        }
        else if(folder_state == TF_TREE_FOLDER_CLOSED)
        {
            XDrawString(display, window, gc, 
                        left + 4 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "+", strlen("+"));
        }
    }
    else if(editor_type == EW_WAVEFORM_TABLE_EDITOR)
    {
        // we'll have to draw the icon here

        Pixmap tsPixMap = ed->GetPixmap(WAVEFORM_SET_ICON);

        if (getIconDimensions(tsPixMap, (unsigned int *)&width, 
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (tsPixMap != None) 
        {
            XCopyArea( display, tsPixMap, window,  gc, 0, 0, width, height, 
                   left + ( LEVEL_QUANTA * level ), // dest x
                   top );  // do icon
        }
    }
    else if(editor_type == EW_ALIAS_MAP_EDITOR)
    {
        // we'll have to draw the icon here

        Pixmap amPixMap = ed->GetPixmap(ALIAS_MAP_ICON);

        if (getIconDimensions(amPixMap, (unsigned int *)&width, 
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (amPixMap != None) 
        {
            XCopyArea( display, amPixMap, window,  gc, 0, 0, width, height, 
                   left + ( LEVEL_QUANTA * level ), // dest x
                   top );  // do icon
        }
    }
    else if(editor_type == EW_FORMAT_SET_EDITOR)
    {
        // we'll have to draw the icon here

        Pixmap fsPixMap = ed->GetPixmap(FORMAT_SET_ICON);

        if (getIconDimensions(fsPixMap, (unsigned int *)&width, 
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (fsPixMap != None) 
        {
            XCopyArea( display, fsPixMap, window,  gc, 0, 0, width, height, 
                   left + ( LEVEL_QUANTA * level ), // dest x
                   top );  // do icon
        }
    }
    else if(node_type == TF_TREE_FILE && editor_type != EW_SYNC_REF_EDITOR)
    {
        // we'll have to draw the icon here
        Pixmap tsPixMap = ed->GetPixmap(PSETUP_PATTERN_PIXMAP);

        if (getIconDimensions(tsPixMap, (unsigned int *)&width, 
                              (unsigned int *)&height))
        {
            width = height = 16;
        }
        if (tsPixMap != None) 
        {
            XCopyArea( display, tsPixMap, window,  gc, 0, 0, width, height, 
                   left + ( LEVEL_QUANTA * level ), // dest x
                   top );  // do icon
        }
    }
}
void BrowserSheet::spawnPatternTool(int ss_row, int ss_col)
{
    BaseSymbol * bs = getCellObject(ss_row, ss_col);
    EV_Comm * comm = get_ev_comm(bs);

    SharedMemory::lock shmLock;
    if (comm && bs && bs->GetType() == EV_TI_PATTERN)
    {
        // 101903 07-11-2005 MEM - end
        if ( comm->examine_object ( bs ) )
        {
             psetToolApp->SetWatchCursor(True);
            return;
        }
    }
}
BaseSymbol *BrowserSheet::getCellObject(int ss_row, int ss_col) 
{
    const char * string = getCellObjectText(ss_row, ss_col, ev_ShowValue,False);
    if(string == NULL){return NULL;}
    SharedMemory::lock shmLock;
    return TR_FindSymbol(string);
}

int BrowserSheet::getParentType(int ss_row)
{
    /// Get the context for the visible spreadsheet row
    const EW_Context *cxt =  getRowContext(ss_row);
    if(cxt)
    {
        int type = cxt->m_editor_type;
        if(type == EW_PATTERN_LIST_EDITOR || type == EW_PBURST_LIST_EDITOR ||
           type == EW_PATTERN_BURST_EDITOR ||
           type == EW_CLOCK_EDITOR || type == EW_WAVEFORM_TABLE_EDITOR ||
           type == EW_WAVEFORM_FORMAT_SET_EDITOR || type == EW_WAVEFORM_ALIAS_MAP_EDITOR)
        {
            return type;
        }
    }
    return -1;
}
void BrowserSheet::setParentType(int parent_type, const char *name)
{
    PSetupToolApp * appTool = (PSetupToolApp*)GetApplication();
    if(appTool == NULL){return;}

    BrowserViewData * view = appTool->GetBrowserView();
    int row = view->GoToFolder(parent_type, name);
    ChangeEntryCell(row>=0 && row < NRows()? row : 0, 0);
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a Browser MouseEvent. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean BrowserSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) {

                    int parent_type = getParentType(ss_row);
                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                        {
                            // we have to dump the cache and redraw
                            UpdateDisplay(); // we want to see the new structure
                            FlushContents(); // we need new data in the cache
                            const EW_Context * ctx = getRowContext(ss_row);
                            setParentType(parent_type, ctx ? ctx->m_name : NULL);
                        }
                            break;
                        case WAS_DOUBLE_CLICKED:
                            // find out which pattern is listed and go to it... 
                            spawnPatternTool(ss_row, ss_col);
                            break;
                        case WAS_SELECTED:
                         break;
                        default:
                            break;
    
                    }
                }
            }
            break;
    }
    return TRUE;
}


// zaps the cache NOT the view data. Use FlushContents to get it all
void BrowserSheet::zapCache()
{
    if (m_adapter) m_adapter->Zap();
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int BrowserSheet::GetNumOfObjectRows()
{
    BrowserViewData * viewData = getBrowserViewData();
    if(viewData){ return viewData->GetNumVisible();}
    return(1);
}


// returns the number of columns in the object. returns 0 if no object found;
int BrowserSheet::GetNumOfObjectCols()
{
    return(1);
}

int BrowserSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

// how many categories do we have?
Boolean BrowserSheet::calculate_internals()
{
    return True;
}


void BrowserSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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
void BrowserSheet::PostBGMenu(int row, int col, XEvent *event )
{
    int menu_to_use = MULTIMENU_DEFAULT;
    //row;
    //col;
    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}


evm_multimenu * BrowserSheet::create_popup_menu() 
{
    return NULL; // coded for now like this should fail on Solaris
/*    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 10 ); 
    menu_control->set_info_pointer ( (XtPointer)this );


    return(menu_control);*/
}

/// Get the applications browser view data
BrowserViewData * BrowserSheet::getBrowserViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return app->GetBrowserView();}
    return NULL;
}


const char * BrowserSheet::getDisplayString(const EW_Context * cxt)
{
    if(cxt == NULL){return "NULL STRING";}

    if(cxt->m_editor_type == EW_PIN_MODES_EDITOR) {return cxt->m_name;}
    if(cxt->m_editor_type == EW_PATTERN_LIST_EDITOR) 
    {
        if(cxt->m_envision_type == EV_TI_PATTERN)
        {
            return cxt->m_name;
        }
        return "Patterns";
    }
    if(cxt->m_editor_type == EW_PBURST_LIST_EDITOR) {return "PatternBurst";}
    // add space for difference between WaveformFormatSet (EW_WAVEFORM_FORMAT_SET_EDITOR)
    if(cxt->m_editor_type == EW_CLOCK_EDITOR) { return "Timing";}

    if(cxt->m_editor_type == EW_SYNC_REF_EDITOR || cxt->m_editor_type == EW_WAVEFORM_TABLE_EDITOR ||
       cxt->m_editor_type == EW_ALIAS_MAP_EDITOR || cxt->m_editor_type == EW_FORMAT_SET_EDITOR ||
       cxt->m_editor_type == EW_PATTERN_BURST_EDITOR)
    {
        return cxt->m_name;
    }

    if(cxt->m_editor_type == EW_WAVEFORM_FORMAT_SET_EDITOR) 
    {
        if(cxt->m_envision_type == EV_FORMAT_SET)
        {
            return cxt->m_name;
        }
        return "FormatSet";
    }
    if(cxt->m_editor_type == EW_WAVEFORM_ALIAS_MAP_EDITOR) 
    {
        if(cxt->m_envision_type == EV_ALIAS_MAP)
        {
            return cxt->m_name;
        }
        return "AliasMap";
    }

    return "Unknown editor type";
}

/// Get whether the item indentation level. returns
/// -1 if error
int BrowserSheet::getRowNodeLevel(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return -1;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowNodeLevel(view_row);}
    return -1;
}
// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void BrowserSheet::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){return;}
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // each row in a browser sheet contains its own context
    const EW_Context * ctx = getRowContext(ss_row);
    if(ctx == NULL){return;}

    const char * name = getDisplayString(ctx);

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

    // folder types draw boxes, timeset will draw icons
    char node_type = getRowNodeType(ss_row);

    // by default, the ss style will be SH_STY_PLAIN. b/c this is a tree, they
    // should all be SH_STY_MIXED
    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));

    // since we've go a tree model, what level is this row at
    int level = getRowNodeLevel(ss_row);
    level = level < 0? 0: level;

    // indentation is mod 16.
    int * rect = new int[4];
    rect[0] = LEVEL_QUANTA + (LEVEL_QUANTA*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
    builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect)); 

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

/// by default suppressRedraw is False
void BrowserSheet::adjustColumns(Boolean suppressRedraw)
{
    // what should the column sizes be?
    Dimension width = 0;
    
    XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);
    int minWidth = width;
    //fprintf( stderr, "BrowserSheet::adjustColumns to %uh  %d\n", width, minWidth);
    TR_DEBUG2 ( PSET_TOOL, BIT_8, 0, "BrowserSheet::adjustColumns to %uh  %d", width, minWidth);

    // resize the columns, but don't override the user
    SetColMinWidth((int)width, True, 0, INT_MAX, suppressRedraw, False);
}
void BrowserSheet::EntryCellChange(int ss_row, int )
{
    //UpdateStatus("");

    if(m_adapter)
    {
        const EW_Context * ctx = getRowContext(ss_row);

        // short circut the row context, if we're looking at a pattern, then,
        // show the pattern list editor or pattern burst editor
        if(ctx && ctx->m_envision_type == EV_TI_PATTERN)
        {
            if(ctx->m_editor_type == EW_PATTERN_LIST_EDITOR)
            {
                ctx = getRowContext(1);
            }
            else if(ctx->m_editor_type == EW_PATTERN_BURST_EDITOR)
            {
                bool bChanged = false;

                // find parent burst editor
                BrowserViewData * viewData = getBrowserViewData();
                if(viewData)
                {
                    context_tree_house *context_datasource = viewData->GetDataSource();
                    if(context_datasource)
                    {
                        tree_node *child = context_datasource->find_object((void *)ctx);
                        if(child)
                        {
                            tree_node *parent = child->get_parent();
                            if(parent && parent->get_data())
                            {
                                ctx = (EW_Context *) parent->get_data();
                                bChanged = true;
                            }
                        }
                    }
                }

                if(!bChanged)
                {
                    // if no found, show burst list editor
                    ctx = getRowContext(2);
                }
            }
        }

        Browser * ed = (Browser*)GetEditor();
        ed->PushContext(ctx);
    }
}

Boolean BrowserSheet::storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent)
{
    //row; col; text; isCellOp; doEvent;
    return True;
}

const char* BrowserSheet::getCellObjectText(int ss_row, int ss_col, 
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

void Browser::PushContext(const EW_Context *cxt)
{
    PSetupToolApp * app = (PSetupToolApp *) GetApplication();
    if(app == NULL || cxt == NULL){return;}

    app->UpdateEditorView(cxt);
}

/*
 * FUNCTION:    browser_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to 
 */
void Browser::browser_structure_handler ( Widget, XtPointer data, XEvent *event)
{
    Browser *browser = NULL;

    switch ( event->type ) {
    case ConfigureNotify :
        browser = (Browser*)data;
        if (browser) {
            BrowserSheet * sheet = (BrowserSheet*)browser->GetSheet();
            if(sheet)
            {
                sheet->adjustColumns();

                // Temporary solution for redraw problem
                PSetupToolApp * appTool = (PSetupToolApp*) sheet->GetApplication();
                if(appTool)
                {
                    EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
                    if(molo)
                    {
                        molo->CheckConstraints();
                    }
                }
            }
        }
        break;
    default:
        break;
    }
}


Browser::Browser(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_BROWSER_EDITOR)
{
    Cardinal ac = 0;
    Arg      args[256];

    SetTitle(1);
    SetCloseService(True);

    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 173); ac++;
    XtSetArg(args[ac], XmNwidth, 256); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;

    _editorWid = XmCreateForm(parent,(String)"browserForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "BrowserTitle", this);
        SetTitleString(BROWSER_TITLE);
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

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, NULL); ac++;

    m_browser_sheet = new BrowserSheet(this, args, ac, spreadsheet, g_gcm, 1);

    // add a handler to keep the width of the spreadsheet in sync. with the
    // width of the controlling window
    XtAddEventHandler ( spreadsheet, StructureNotifyMask, False, 
                        (XtEventHandler)browser_structure_handler, (XtPointer)this ); 
}

Browser::~Browser()
{
    if(m_browser_sheet)
    {  
        Widget wid = m_browser_sheet->GetWidget();
        if(wid)
        {
            // remove the resize event
            XtRemoveEventHandler(wid, StructureNotifyMask, False, 
                        (XtEventHandler)browser_structure_handler, (XtPointer)this);
            // remove the callbacks that we can
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            // shut off the command text widget's access
            XtUnrealizeWidget(wid);
        }

        delete m_browser_sheet;
        m_browser_sheet = NULL;
    }
}

void Browser::HandleEvent(EW_Event::EW_EVENT_ID eventId, EW_Element * from_element)
{
    if(eventId == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
}

// when we get an event that we registered for, we go and do it
void Browser::HandleEvent(EW_Event * event, EW_Element * from_element )
{
    if(event && event->GetEventId() == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
    if(event && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
       if (event->GetEventId() == EW_Event::EW_MENU_SELECT_ID)
       {
           onMenuSelect(event, from_element);
       }
       else if(event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID)
       {
           onToolbarSelect(event, from_element);
       }
    }
    else if(event && event->GetDataType() == EW_NULL_DATA_TYPE && from_element)
    {
        TR_DEBUG1( PSET_TOOL, BIT_10, 0, "Browser::HandleEvent %d\n", event->GetEventId());
        switch(event->GetEventId())
        {
            case EW_Event::EW_REFRESH_NEEDED:
                onRefreshNeeded(event, from_element);
                break;
       }
    }
}


void Browser::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);

    BrowserSheet * browser = (BrowserSheet *)GetSheet();
    if(browser == NULL){return;}

    browser->UpdateDisplay();
    browser->FlushContents();
}


void Browser::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == (EW_ENTRY_ID)TESTER_REPORT_MENU_ID 
            || value->_entry_id == (EW_ENTRY_ID) VALIDATE_MENU_ID)
    {
        EW_Context *cxt = GetContext();
        EVO_PatSetup *pset = cxt ? GetPSetupObject(cxt) : NULL;
        EVO_SyncReference *sref = cxt ? GetSyncRefObject(cxt) : NULL;
        if (pset || 
            (sref && value->_entry_id == (EW_ENTRY_ID)TESTER_REPORT_MENU_ID))
            value->_sensistive = True;
    }

}
void Browser::onToolbarSelect(EW_Event *event, EW_Element * from_element)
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

        BrowserSheet * browser = (BrowserSheet *)GetSheet();
        if(browser == NULL){return;}

        ViewSheetAdapter * adapter = browser->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "Browser::onToolbarSelect got event %d", entry_id);
           // fprintf(stderr, "Browser::onToolbarSelect got event %d\n", entry_id);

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

void Browser::BrowseToEditor(const char * name, int editor_type, const char * parent_name)
{
    PSetupToolApp * appTool = (PSetupToolApp*)GetApplication();
    if(appTool == NULL){return;}

    BrowserViewData * view = appTool->GetBrowserView();
    BrowserSheet * sheet = (BrowserSheet *)GetSheet();
    int ss_row = view->GoToEditor(name, editor_type, parent_name);
    if (ss_row >= 0)
    {
        sheet->UpdateDisplay();
        sheet->FlushContents();

        sheet->ChangeEntryCell(ss_row, 0);
    }
}

void Browser::BrowseToEditor(int editor_type)
{
    PSetupToolApp * appTool = (PSetupToolApp*)GetApplication();
    if(appTool == NULL){return;}

    BrowserViewData * view = appTool->GetBrowserView();
    BrowserSheet * sheet = (BrowserSheet *)GetSheet();
    int ss_row = view->GoToFolder(editor_type);
    if (ss_row >= 0)
    {
        sheet->UpdateDisplay();
        sheet->FlushContents();

        sheet->ChangeEntryCell(ss_row, 0);
    }
}

// rebuild the browser from the current context, so contained views could have changed
// items added, or removed, or changed.
void Browser::RebuildBrowser()
{
    PSetupToolApp * appTool = (PSetupToolApp*)GetApplication();
    if(appTool == NULL){return;}

    EW_Context * cxt = GetContext();
    BrowserViewData * view = appTool->GetBrowserView();
    BrowserSheet * sheet = (BrowserSheet *)GetSheet();
    if(cxt && view && sheet) 
    {
        view->StoreView(this);
        view->ReBuildViewData(cxt);
        sheet->FlushContents(True);
        sheet->SetObject();
        view->ApplyView(this);
    }    
}

void Browser::onRefreshNeeded(EW_Event *event , EW_Element * from_element)
{
	PSetupToolApp * appTool = (PSetupToolApp*)GetApplication();
	if(appTool == NULL){return;}

    if(event && event->GetEventId() == EW_Event::EW_REFRESH_NEEDED 
       && event->GetDataType() == EW_NULL_DATA_TYPE && from_element)
    {
        RebuildBrowser();
	}
}


void Browser::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) {return;}

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        BrowserSheet * browserSheet = (BrowserSheet *)GetSheet();
        if(browserSheet == NULL){return;}


        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && browserSheet)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "Browser::onMenuSelect got event %d", entry_id);
            //fprintf(stderr, "Browser::onMenuSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                // requires editor only handling
                case UNHIDE_MENU_ID:
                    break;
                case EXPAND_ALL_MENU_ID:

                    break;
                case COLLAPSE_ALL_MENU_ID:

                    break;

            }
        }
    }
}


EW_Editor * browserBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;

    // allows the browser editor to have an empty context
    // we cannot create editors until our gcm is available!
    if (parent && context && context->m_editor_type == EW_BROWSER_EDITOR && molo && gcm)
    {         
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {return NULL;}

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){return NULL;}

        Browser * ed = new Browser(molo,parent, context, gcm); 
        BrowserSheet * sheet = (BrowserSheet *)ed->GetSheet();
        sheet->SetUndoList(appTool->GetUndoList());
        sheet->UpdateDisplay();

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


/********************************************************************************
*
*             BrowserViewData
*
********************************************************************************/

BrowserViewData::BrowserViewData(PSetupToolApp * app)
: TreeEditorViewData(app)
{
}

BrowserViewData::~BrowserViewData()
{
}

int BrowserViewData::GoToFolder(int editor_type, const char * name)
{
    int row_count = 0;

    // skip the root
    if(editor_type == EW_PIN_MODES_EDITOR)
    {
        return row_count;
    }

    int num_folders = m_context_datasource->num_folders();
    for(int index = 1; index < num_folders; index++)
    {
        tree_node * node = m_context_datasource->get_folder_node(index);
        // level 1 (Patterns, PatternBurst, FormatSet, Timing)
        if(node && node->get_level() == 1 && node->get_data())
        {
            row_count++;
            EW_Context * folderCxt = (EW_Context*)node->get_data();
            if(folderCxt->m_editor_type == editor_type)
            {   
                return row_count;
            }

            if(node->get_state() == TF_TREE_FOLDER_OPENED)
            {
                // level 2 (subfolders)
                tree_node * node_l2 = node->get_child();
                while (node_l2 && node_l2->get_data())
                {
                    row_count++;
                    EW_Context * cxt_l2 = (EW_Context*)node_l2->get_data();
                    if(cxt_l2 && cxt_l2->m_editor_type == editor_type && cxt_l2->m_name &&
                       name && strcmp(cxt_l2->m_name, name) == 0)
                    {
                        return row_count;
                    }

                    if(node_l2->get_state() == TF_TREE_FOLDER_OPENED)
                    {
                        // level 3 (subfolders/files)
                        tree_node * node_l3 = node_l2->get_child();
                        while (node_l3 && node_l3->get_data())
                        {
                            row_count++;
                            EW_Context * cxt_l3 = (EW_Context*)node_l3->get_data();
                            // Only WFT "FormatSet" and "AliasMap" folders in 3-rd level
                            if(cxt_l3 && cxt_l3->m_editor_type == editor_type && cxt_l3->m_name &&
                               name && strcmp(cxt_l3->m_name, name) == 0)
                            {
                                return row_count;
                            }

                            if(node_l3->get_state() == TF_TREE_FOLDER_OPENED)
                            {
                                // level 4 (files)
                                row_count += m_context_datasource->num_folder_children(node_l3);
                            }

                            node_l3 = node_l3->get_next();
                        }
                    }

                    node_l2 = node_l2->get_next();
                } // while
            } // TF_TREE_FOLDER_OPENED
        } // level 1
    } // for loop

    return -1;
}
#if 0
const char *GetEditorTypeStr(int num)
{
    if(num == EW_BROWSER_EDITOR) return "EW_BROWSER_EDITOR";
    else if(num == EW_WAVEFORM_TABLE_EDITOR) return "EW_WAVEFORM_TABLE_EDITOR";
    else if(num == EW_PATTERN_LIST_EDITOR) return "EW_PATTERN_LIST_EDITOR";
    else if(num == EW_PIN_MODES_EDITOR) return "EW_PIN_MODES_EDITOR";
    else if(num == EW_CLOCK_EDITOR) return "EW_CLOCK_EDITOR";
    else if(num == EW_SYNC_REF_EDITOR) return "EW_SYNC_REF_EDITOR";
    else if(num == EW_ALIAS_MAP_EDITOR) return "EW_ALIAS_MAP_EDITOR";
    else if(num == EW_FORMAT_SET_EDITOR) return "EW_FORMAT_SET_EDITOR";
    else if(num == EW_PBURST_LIST_EDITOR) return "EW_PBURST_LIST_EDITOR";
    else if(num == EW_PATTERN_BURST_EDITOR) return "EW_PATTERN_BURST_EDITOR";
    else if(num == EW_WAVEFORM_FORMAT_SET_EDITOR) return "EW_WAVEFORM_FORMAT_SET_EDITOR";
    else if(num == EW_WAVEFORM_ALIAS_MAP_EDITOR) return "EW_WAVEFORM_ALIAS_MAP_EDITOR";

    return "NULL";
}
#endif
int is_folder ( tree_node *target )
{
    if ( target )
        if ( target->get_type() != TF_TREE_FILE ) return True;
    return False;
}

int is_folder_open ( tree_node *target )
{
    if ( target )
        if ( target->get_type() == TF_TREE_FOLDER )
            if ( target->get_state() == TF_TREE_FOLDER_OPENED ) return True;
    return False;
}

tree_node *findNode(context_tree_house *house, const char *name, int editor_type, const char * parent_name)
{
    int num_folders = house->num_folders();

    // skip the root
    for(int index = 1; index < num_folders; index++)
    {
        context_node * node = (context_node*)house->get_folder_node(index);
        if(node && node->get_data())
        {
            EW_Context * folderCxt = (EW_Context*) node->get_data();
            if(folderCxt->m_editor_type == editor_type && (parent_name == NULL || strcmp(folderCxt->m_name, parent_name) == 0))
            {
                tree_node *child = node->get_child();
                while(child)
                {
                    EW_Context * childCxt = (EW_Context*)child->get_data();
                    if(childCxt && childCxt->m_name && strcmp(childCxt->m_name, name) == 0)
                    {
                        return child;
                    }

                    child = child->get_next();
                }
            }
        }
    }

    return NULL;
}

tree_node *findNodePos ( tree_node *parent, tree_node *node, int &row )
 {
   tree_node *walk = NULL, *park = NULL, *parkChild = NULL;
   
   if ( parent == NULL || node == NULL ) return NULL; 
   
   if (is_folder_open(parent))
   {
       walk = parent->get_child();
       while ( walk )
       {
           row++;
           if(walk == node)
           {
               return (walk);
           }

           park = walk->get_child(); // does the child have children??
           if (park) {  // yes there is atleast one child
               parkChild = findNodePos(walk, node, row);
               if (parkChild) {
                   return parkChild;
               }
           }
           walk = walk->get_next();
       }
   }

   return NULL;
}

int BrowserViewData::GoToEditor(const char *name, int editor_type, const char * parent_name)
{
    tree_node *node = findNode(m_context_datasource, name, editor_type, parent_name);

    if(node == NULL)
    {
        return -1; // not found
    }

    tree_node *parent = node->get_parent();
    if(parent && is_folder(parent) && !is_folder_open(parent))
    {
        m_context_datasource->folder_open(parent);
        m_context_datasource->rebuild_visible();
    }

    int row_count = 0;

    tree_node *root_node = m_context_datasource->get_root_node();
    if(root_node && root_node != node)
    {
        if(!findNodePos(root_node, node, row_count))
        {
            row_count = -1;
        }
    }

    return row_count;
}

EW_Context * BrowserViewData::MakeEditorContext() 
{
    const EW_Context * cxt = GetRootContext();
    const char * name = cxt?cxt->m_name:"";
    ev_type obj_type = cxt?cxt->m_envision_type:EV_NOTHING;
    return new BrowserContext(name, obj_type, this);
}

extern "C" {
static int sort_browser_nodes ( const void *tx1, const void *tx2 )
{
    sort_node *t1 = (sort_node *)tx1;
    sort_node *t2 = (sort_node *)tx2;
    if ( t1 == NULL ) return -1;
    if ( t2 == NULL ) return  1;

    EW_Context * cxt1 = (EW_Context *)t1->get_d();
    EW_Context * cxt2 = (EW_Context *)t2->get_d();
 
  if ( cxt1 == NULL || cxt1->m_name == NULL ) return -1;
  if ( cxt2 == NULL ||cxt2->m_name == NULL ) return  1;
  return strcmp ( cxt1->m_name, cxt2->m_name );
}
}

//#define REPORT_SORT_PROGRESS 1

#ifdef REPORT_SORT_PROGRESS
void report_sort_progress(int numchildren, sort_node *bunch, bool b_before)
{
    EW_Context * ewCxt = NULL;
    int nn = 0;
    for ( nn=0; nn<numchildren; nn++) {
        ewCxt = (EW_Context *)bunch[nn].get_d();
        const char * name = ewCxt?ewCxt->m_name:"blank";
        fprintf(stderr, "sn %s[%2d]  = %s\n",
                b_before ? "before" : "after", nn,
                name ? name : "blank");
    }
}
#endif

bool isUnique(tree_node *folder, const char* name)
{
    if(name == NULL || *name == '\0' || folder == NULL || folder->get_type() != TF_TREE_FOLDER)
    {
        return false;
    }

    tree_node  *walk = folder->get_child();
    while ( walk )
    {
        EW_Context *ewCxt = (EW_Context *) walk->get_data();
        if(ewCxt && ewCxt->m_name && strcmp(ewCxt->m_name, name) == 0)
        {
            return false; // already present
        }
        walk = walk->get_next();
    }

    return true;
}

void sort_folder(context_tree_house * ds, tree_node * folder)
{
    if(ds == NULL || folder == NULL)
    {
        return;
    }

    int numchildren = ds->num_folder_children(folder); // returns 0!!!
    sort_node *bunch = ds->get_folder_children(folder); // grab children in flat array

#ifdef REPORT_SORT_PROGRESS
    report_sort_progress(numchildren, bunch, true);
#endif

    qsort ( (void*)bunch, numchildren, sizeof(sort_node), sort_browser_nodes );  // sort by time 2-9-94 VG

#ifdef REPORT_SORT_PROGRESS
    report_sort_progress(numchildren, bunch, false);
#endif

    ds->post_sort ( folder, numchildren, bunch );
}

void BrowserViewData::defolder(context_tree_house * ds, tree_node *parent, EVO_PatSetup *psetup)
{
    // psetup rows look like:
    //  object name ===> pin mode editor  (this is our root for a psetup
    //      "Patterns" ===> Pattern List Editor
    //      "PatternBurst" ===> PatternBurst List Editor
    //      "FormatSet" ===> FormatSet List Editor
    //      "Timing" ===> Clocking Editor
    //            time sets  ===> each points to a timeset
     if(psetup && parent && ds)
     {
         BaseSymbol * bs;

         SharedMemory::lock shmLock;

         // Patterns
         tree_node * base_folder = ds->create_node ( TF_TREE_FOLDER, (void*)new EW_Context(psetup->GetName(), 
                                                     psetup->GetType(), EW_PATTERN_LIST_EDITOR) );
         base_folder->set_level(1);// gets changed when visible is recalculated
         ds->into_folder_last( base_folder, parent );

         int num_patter_rows = psetup->GetNumPatternListRows();
         for(int row_index = 0; row_index < num_patter_rows; row_index++)
         {
             const char * name = psetup->GetPatternListRowObjectName(row_index);
             bs = (BaseSymbol *)TR_FindSymbol(name/*, EV_TI_PATTERN*/);

             if(bs && isUnique(base_folder, name))
             {
                 tree_node * patItemFile = ds->create_node ( TF_TREE_FILE, (void*)new EW_Context(name,
                                                             EV_TI_PATTERN, EW_PATTERN_LIST_EDITOR ));
                 patItemFile->set_level(1);// gets changed when visible is recalculated
                 ds->into_folder_last( patItemFile, base_folder );
             }
         }
#if 0
         EV_BaseSymbolList *patternList = new EV_BaseSymbolList;  // make a list
         int num_items = psetup->FillBaseSymbols ( *patternList ); // allow the pattern setup to fill it up
         patternList->Optimize (); // removes holes (NULLs) AND dups from the BaseSymbolArray
         num_items = patternList->GetNumObjects(); // now get the real count

         for ( int patItem = 0; patItem <num_items; patItem++ ) 
         {
             bs = (*patternList)[patItem];
             if ( bs && bs->GetType() == EV_TI_PATTERN  ) 
             {
                 const char * name = patternList->GetObjectName(patItem);
                 if(name)
                 {
                     tree_node * patItemFile = ds->create_node ( TF_TREE_FILE, (void*)new EW_Context(name, 
                                                      patternList->GetObjectType(patItem), EW_PATTERN_LIST_EDITOR ));
                     patItemFile->set_level(1);// gets changed when visible is recalculated
                     ds->into_folder_last( patItemFile, base_folder );
                 }
             }
         }
#endif
         sort_folder(ds, base_folder);

         // Pattern Burst
         base_folder = ds->create_node ( TF_TREE_FOLDER, (void*)new EW_Context(psetup->GetName(), 
                                          psetup->GetType(), EW_PBURST_LIST_EDITOR ));
         base_folder->set_level(1);// gets changed when visible is recalculated
         ds->into_folder_last( base_folder, parent );  

         int num_pattern_bursts = psetup->GetNumPatternBursts();
         for (int burst_idx = 0; burst_idx < num_pattern_bursts; burst_idx++)
         {
             const char * name = psetup->GetPatternBurstName(burst_idx);
             if(isUnique(base_folder, name))
             {
                 EW_Context * new_cxt = new EW_Context(name, EV_THREAD, EW_PATTERN_BURST_EDITOR );

                 // add EVO_PatSetup name
                 TaggedAttr * tagged = new TaggedAttr(PATTERN_SETUP_NAME, new StringAData(SHStrDup(psetup->GetName())));
                 new_cxt->AddSessionData( tagged );

                 tree_node* folder = ds->create_node ( TF_TREE_FOLDER, (void*) new_cxt);
                 folder->set_level(base_folder->get_level() + 1);
                 ds->into_folder_last( folder, base_folder );

                 int num_pburst_rows = psetup->GetPatternBurstNumRows(burst_idx);
                 for (int burst_row_idx = 0; burst_row_idx < num_pburst_rows; burst_row_idx++)
                 {
                     defolder(ds, folder, psetup->GetPatternBurstRowPatternName(burst_idx, burst_row_idx),
                              EV_TI_PATTERN, EW_PATTERN_BURST_EDITOR);
                 }

                 sort_folder(ds, folder);
             }
         }

         sort_folder(ds, base_folder);

         // Timing
         base_folder = ds->create_node ( TF_TREE_FOLDER, (void*)new EW_Context(psetup->GetName(),
                                          psetup->GetType(), EW_CLOCK_EDITOR ));
         base_folder->set_level(1);// gets changed when visible is recalculated
         ds->into_folder_last( base_folder, parent );  

         std::vector<std::string> waveformTableList = psetup->GetUniqueWaveformTables();
         int num_waveform_tables = waveformTableList.size();
         for (int ws_index = 0; ws_index < num_waveform_tables; ws_index++)
         {
             UNO_WaveformTable *wft = (UNO_WaveformTable *)TR_FindSymbol(waveformTableList[ws_index].c_str(), EV_UWAVEFORM_TABLE);
             if(wft)
             {
                 // wft->GetType() => EV_UWAVEFORM_TABLE
                 EW_Context * new_cxt = new EW_Context(wft->GetName(), wft->GetType(), EW_WAVEFORM_TABLE_EDITOR );

                 // add EVO_PatSetup name (for UNO_WaveformTable::GetWaveform)
                 TaggedAttr * tagged = new TaggedAttr(PATTERN_SETUP_NAME, new StringAData(SHStrDup(psetup->GetName())));
                 new_cxt->AddSessionData( tagged );

                 tree_node* folder = ds->create_node ( TF_TREE_FOLDER, (void*) new_cxt);
                 folder->set_level(base_folder->get_level() + 1);
                 ds->into_folder_last( folder, base_folder );

                 defolder(ds, folder, wft);
             }
         }

         sort_folder(ds, base_folder);
     }
}

void BrowserViewData::defolder(context_tree_house * ds, tree_node *parent, UNO_WaveformTable *wft)
{
    // WF FormatSet
    EW_Context * fs_cxt = new EW_Context(wft->GetName(), wft->GetType(), EW_WAVEFORM_FORMAT_SET_EDITOR );
    tree_node* fs_folder = ds->create_node ( TF_TREE_FOLDER, (void*) fs_cxt);
    fs_folder->set_level(parent->get_level() + 1);
    ds->into_folder_last( fs_folder, parent );

    // DefaultFormatSet
    defolder(ds, fs_folder, wft->GetDefaultFormatSetName(), EV_FORMAT_SET, EW_FORMAT_SET_EDITOR);
    // FormatSets
    int num_fsets = wft->GetNumFormatSets();
    for (int index = 0; index < num_fsets; index++)
    {
        defolder(ds, fs_folder, wft->GetFormatSetName(index), EV_FORMAT_SET, EW_FORMAT_SET_EDITOR);
    }
    sort_folder(ds, fs_folder);

    // WF AliasMap
    EW_Context * am_cxt = new EW_Context(wft->GetName(), wft->GetType(), EW_WAVEFORM_ALIAS_MAP_EDITOR );
    tree_node* am_folder = ds->create_node ( TF_TREE_FOLDER, (void*) am_cxt);
    am_folder->set_level(parent->get_level() + 1);
    ds->into_folder_last( am_folder, parent );

    // DefaultAliasMap
    defolder(ds, am_folder, wft->GetDefaultAliasMapName(), EV_ALIAS_MAP, EW_ALIAS_MAP_EDITOR);
    // AliasMaps
    int num_amaps = wft->GetNumAliasMaps();
    for (int index = 0; index < num_amaps; index++)
    {
        defolder(ds, am_folder, wft->GetAliasMapName(index), EV_ALIAS_MAP, EW_ALIAS_MAP_EDITOR);
    }
    sort_folder(ds, am_folder);
}

void BrowserViewData::defolder(context_tree_house * ds,tree_node *base_folder,
                               const char * name, ev_type type, int editor_type)
{
     if(ds)
     {
         SharedMemory::lock shmLock;

         if(isUnique(base_folder, name))
         {
             tree_node* file = ds->create_node ( TF_TREE_FILE, (void*)new EW_Context(name, type, editor_type) );

             // if this is contained in a psetup, then we need to indent farther.
             // if this is the tool's context, then we are at the 0th level.
             //int level = (base_folder->get_level() == 1)? 2: 0;
             //file->set_level(level); // gets changed when visible is recalculated
             file->set_level(base_folder->get_level() + 1); // BSB

             ds->into_folder_last( file, base_folder );
         }
     }
}

// we'll create a brand new house and load the object into that.
// when we've got the new house, we'll compare to the old house's visible list and open/close
// folders based on that.
void BrowserViewData::ReBuildViewData(const EW_Context* context)
{
    if(context == NULL) { return; }

    context_tree_house * new_datasource = new context_tree_house();
    new_datasource->rebuild_visible(); // unravel threads.
    new_datasource->close_all_folders(); 

    // replace the current tree house with a new one
    context_tree_house *  old_datasource = GetDataSource();
    SetDataSource(new_datasource);
    new_datasource->Zap();

    SharedMemory::lock shmLock;

    BaseSymbol * psetup = GetPSetupObject(context);
    BaseSymbol * sref = GetSyncRefObject(context);
    BaseSymbol * amap = GetAliasMapObject(context);
    BaseSymbol * fset = GetFormatSetObject(context);
    BaseSymbol * wft = GetWaveformTableObject(context);

    BaseSymbol *pBase = psetup ? psetup : (sref ? sref : (amap ? amap : (fset ? fset : (wft ? wft : NULL))));
    if (pBase)
    {
        EW_Context * cxt = new EW_Context(pBase->GetName(), pBase->GetType(), DefaultEditor(pBase->GetType()));
        buildView(new_datasource, cxt);
        delete cxt;
    }

    if(old_datasource == NULL)
    {
        // this is the default
        new_datasource->close_all_folders(); 
        // make sure our object is opened it also does the rebuild
        OpenFolder(1);
    }
    else
    {
        // set it to s a known state
        new_datasource->close_all_folders(); 
        OpenFolder(1);

        int old_num = old_datasource->num_folders();
        int new_num = new_datasource->num_folders(); // how many folders are in internal cache

        if (old_num > 0 && new_num > 0) 
        {
            for(int ii = 0; ii < new_num ; ii++)
            {
                tree_node * new_folder = new_datasource->get_folder_node( ii ); // returns a folder from internal cache
                if(new_folder)
                {
                    EW_Context * cxt = (EW_Context*)new_folder->get_data();
                    if(cxt  == NULL)continue;
                    const char * new_browserRowStr = BrowserSheet::getDisplayString(cxt);
                    if(new_browserRowStr  == NULL)continue;

                    for(int jj = 0; jj < old_num; jj++)
                    {
                        tree_node * old_folder = old_datasource->get_folder_node( jj ); // returns a folder from internal cache
                        if(old_folder)
                        {
                             EW_Context * old_cxt = (EW_Context*)old_folder->get_data();
                             if(old_cxt  == NULL)continue;

                             const char * old_browserRowStr = BrowserSheet::getDisplayString(old_cxt);
                             if(old_browserRowStr  == NULL)continue;


                             if( strcmp(new_browserRowStr, old_browserRowStr) == 0 )
                             {
                                 // for WaveformFormatSet and WaveformAliasMap editors we should check parent name too
                                 // because we always have "FormatSet" or "AliasMap" for new_browserRowStr/old_browserRowStr
                                 if(old_cxt->m_editor_type == EW_WAVEFORM_FORMAT_SET_EDITOR ||
                                    old_cxt->m_editor_type == EW_WAVEFORM_ALIAS_MAP_EDITOR )
                                 {
                                     tree_node * old_parent = old_folder->get_parent();
                                     tree_node * new_parent = new_folder->get_parent();
                                     if(old_parent == NULL || new_parent == NULL)
                                     {
                                         continue;
                                     }

                                     EW_Context * old_parent_cxt = (EW_Context*)old_parent->get_data();
                                     EW_Context * new_parent_cxt = (EW_Context*)new_parent->get_data();

                                     if(old_parent_cxt == NULL || new_parent_cxt == NULL ||
                                        old_parent_cxt->m_name == NULL || new_parent_cxt->m_name == NULL ||
                                        strcmp(old_parent_cxt->m_name, new_parent_cxt->m_name) != 0)
                                     {
                                         continue;
                                     }
                                 }

                                 new_folder->set_state(old_folder->get_state());
                                 break; // done w/ this pattern row
                             }
                        }
                    }
                }
            }
        }
        new_datasource->rebuild_visible();

        delete old_datasource;
        old_datasource = NULL;
    }
}

void BrowserViewData::EvRegister(const EW_Context* context)
{
    EVO_PatSetup * psetup = GetPSetupObject(context);
    UNO_WaveformTable * wft = GetWaveformTableObject(context);
    EVO_SyncReference * sref = GetSyncRefObject(context);
    UNO_AliasMap * amap = GetAliasMapObject(context);
    UNO_FormatSet * fset = GetFormatSetObject(context);
    SharedMemory::lock shmLock;

    if(psetup)
    {
        // determine the contents of the pattern setup object.
        // we now have to register w/ all of it's timeset objects.

        EV_BaseSymbolList *psetupChildren = new EV_BaseSymbolList;  // make a list
        int num_items = psetup->FillBaseSymbols ( *psetupChildren ); // allow the pattern setup to fill it up
        psetupChildren->Optimize (); // removes holes (NULLs) AND dups from the BaseSymbolArray
        num_items = psetupChildren->GetNumObjects(); // now get the real count

        for(int child = 0; child < num_items; child++)
        {
            BaseSymbol * bs = (*psetupChildren)[child];
            if ( bs && bs->GetType() == EV_UWAVEFORM_TABLE  ) 
            {
                if (!bs->AmIRegistered())
                {
                    bs->Register();
                }
            }
        }
        psetup->Register();
    }
    else if(wft)
    {
        wft->Register();
    }
    else if(sref)
     {
         sref->Register();
     }
    else if(amap)
     {
         amap->Register();
     }
    else if(fset)
     {
         fset->Register();
     }
}

void BrowserViewData::EvUnregister(const EW_Context* context)
{
    EVO_PatSetup * psetup = GetPSetupObject(context);
    UNO_WaveformTable * wft = GetWaveformTableObject(context);
    EVO_SyncReference * sref = GetSyncRefObject(context);
    UNO_AliasMap * amap = GetAliasMapObject(context);
    UNO_FormatSet * fset = GetFormatSetObject(context);
    SharedMemory::lock shmLock;
    
    if(psetup && psetup->AmIRegistered())
    {
        EV_BaseSymbolList *psetupChildren = new EV_BaseSymbolList;  // make a list
        int num_items = psetup->FillBaseSymbols ( *psetupChildren ); // allow the pattern setup to fill it up
        psetupChildren->Optimize (); // removes holes (NULLs) AND dups from the BaseSymbolArray
        num_items = psetupChildren->GetNumObjects(); // now get the real count

        for(int child = 0; child < num_items; child++)
        {
            BaseSymbol * bs = (*psetupChildren)[child];
            if ( bs && bs->GetType() == EV_UWAVEFORM_TABLE  ) 
            {
                if (!bs->AmIRegistered())
                {
                    bs->Register();
                }
            }
        }

        psetup->UnRegister();
    }
    else if(wft && wft->AmIRegistered())
    {
     wft->UnRegister();
    }
    else if(sref)
    {
        sref->UnRegister();
    }
    else if(amap)
    {
        amap->UnRegister();
    }
    else if(fset)
    {
        fset->UnRegister();
    }
}    

void BrowserViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_BROWSER_EDITOR){return;}
    Browser * browser = (Browser*)ed;

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = 0;

    Widget vsb = browser->GetVSB();
    if(vsb)
    {
        XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
    }
    Widget hsb = browser->GetHSB();
    if(hsb)
    {
        XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
    }

    BrowserSheet * sheet = (BrowserSheet *)browser->GetSheet();
    if(sheet)
    {
        sheet->EntryCell(m_current_entry_row, m_current_entry_col);
    }
}

void BrowserViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_BROWSER_EDITOR){return;}
    Browser * browser = (Browser*)ed;

    BrowserSheet * sheet = (BrowserSheet *)browser->GetSheet();
    if(sheet == NULL){return;}

    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    // BSB
    //m_current_entry_row = (m_current_entry_row == -1)? 0: m_current_entry_row;
    //m_current_entry_col = (m_current_entry_col == -1)? 0: m_current_entry_col;
    if(m_current_entry_row >= sheet->NRows() || m_current_entry_row == -1)
    {
        m_current_entry_row = 0;
    }
    if(m_current_entry_col >= sheet->NCols() || m_current_entry_col == -1)
    {
        m_current_entry_col = 0;
    }

    if (!sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col))
    {
        // reset the current cell, it we were already on it, then the sheet doesn't
        // call our EntryCellChange for us... recall it
        sheet->EntryCellChange(m_current_entry_row, m_current_entry_col);
    }
    if(m_vsb >= 0){
        sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0){
         sheet->ScrollHorizontally(m_hsb);
     }
}
void BrowserViewData::buildView(context_tree_house * ds, const EW_Context *cxt)
{
    if(ds == NULL || cxt == NULL) {return;}

    const char * name = cxt?cxt->m_name:"";
    tree_node * parent = ds->create_root (name?name:"");

    // create a node for our top object... is it a psetup or timeset
    if(cxt)
    {
        EVO_PatSetup * psetup = GetPSetupObject(cxt);
        UNO_WaveformTable * wft = GetWaveformTableObject(cxt);
        EVO_SyncReference *syncRef = GetSyncRefObject(cxt);
        UNO_AliasMap *aliasMap = GetAliasMapObject(cxt);
        UNO_FormatSet *formatSet = GetFormatSetObject(cxt);

        if(psetup)
        {
            SharedMemory::lock shmLock;
            parent->set_data ( (void*)new EW_Context(psetup->GetName(),
                                                     psetup->GetType(),
                                                     EW_PIN_MODES_EDITOR) );

            defolder(ds, parent, psetup);
        }
        else if(wft)
        {
            SharedMemory::lock shmLock;
            parent->set_data ( (void*)new EW_Context(wft->GetName(),
                                                     wft->GetType(),
                                                     EW_WAVEFORM_TABLE_EDITOR) );
            parent->set_type(TF_TREE_FOLDER);

            defolder(ds, parent, wft);
        }
        else if(syncRef)
        {
            SharedMemory::lock shmLock;
             parent->set_data ( (void*)new EW_Context(syncRef->GetName(),
                                                      syncRef->GetType(),
                                                      EW_SYNC_REF_EDITOR) );
             parent->set_type(TF_TREE_FILE);
             parent->set_state(TF_TREE_FOLDER_NONE);
        }
        else if(aliasMap)
        {
            SharedMemory::lock shmLock;
             parent->set_data ( (void*)new EW_Context(aliasMap->GetName(), 
                                                      aliasMap->GetType(), 
                                                      EW_ALIAS_MAP_EDITOR) );
             parent->set_type(TF_TREE_FILE);
             parent->set_state(TF_TREE_FOLDER_NONE);
        }
        else if(formatSet)
        {
            SharedMemory::lock shmLock;
             parent->set_data ( (void*)new EW_Context(formatSet->GetName(), 
                                                      formatSet->GetType(), 
                                                      EW_FORMAT_SET_EDITOR) );
             parent->set_type(TF_TREE_FILE);
             parent->set_state(TF_TREE_FOLDER_NONE);
        }
    }
    ds->rebuild_visible(); // unravel threads.
    ds->close_all_folders(); 

    // make sure root is open 
    ds->folder_open(parent);
}

// this is the application's browser data source. So we update the
// data and then tell the browser
void BrowserViewData::ContextChanged(const EW_Context * cxt)
{
    if(m_context_datasource == NULL) {return; }
    const EW_Context * current_context = GetRowContext(0);
    EvUnregister(current_context);

    m_context_datasource->Zap();

	buildView(m_context_datasource, cxt);

    // make sure our object is opened
    OpenFolder(0);

    EW_MotifToolbarManager * toolbarManager = (EW_MotifToolbarManager*)_appTool->GetToolbarManager();
    if(toolbarManager)
    {
		const char * name = cxt?cxt->m_name:"";
        toolbarManager->SetEntry(EW_OBJECT_BAR, OBJECT_TEXT_ID, name?name:"");
        UpdatePrivacyLabel(toolbarManager, const_cast<EW_Context*>(cxt)->GetEnvisionObject());
    }

    /// \todo FIXME probably need to find the right place to add a register to everything we are viewing.
    EvRegister(cxt);
}

/**********************************************************
* *
* *
* *               B R O W S E R  C O N T E X T
* *
* *
**********************************************************/
// this designates the context that the tool is being viewed
BrowserContext::BrowserContext(const char * name, ev_type obj_type, BrowserViewData * sharedBrowserView)
: EW_Context(name, obj_type, EW_BROWSER_EDITOR)
{
    _sharedBrowserView = sharedBrowserView;

}

BrowserContext::~BrowserContext()
{
    // we were only loaned this pointer, so don't delete it
    _sharedBrowserView = NULL;
}

