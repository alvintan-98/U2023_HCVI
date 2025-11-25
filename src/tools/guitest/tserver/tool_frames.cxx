////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (MEM)
// Module:      tool_frames.cxx
// Created:     12 31, 2004
//
// This file contains the base class handling code for the widget browser.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes
#include <X11/keysymdef.h>
#include <Xm/CutPaste.h>

// C Includes
// Envision Includes
// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#ifndef TOOL_FRAMES_HXX
    #include <tool_frames.hxx>
#endif

extern char msg_subject[];
extern char *perl_subject;
extern char msg_minor[];
extern Browser *widgetBrowser;

extern char  message[];
extern char  msg_pid[];
extern char  msg_attributes[];
extern char  msg_args[];
extern char  msg_major[];
extern MinorList *minorList;
extern ArgsList * argList;

extern int get_command();
extern const char * command_string(int command);
extern void make_message();
extern void edit_find_cb(Widget, XtPointer, XtPointer);

// CONSTANT DECLARATION *******************************************************
Pixel read_only_color = 0;
Pixel selected_color = 0;

void print_indent(int indent)
{
    for ( int ii = 0; ii < indent; ii++ )
    {
        fprintf(stderr, "\t");
    }
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************
             
             B R O W S E R ------------ S t a r t s   H e r e !
             
**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/
// Our friendly bowser column heading
const char * Browser_Heading[] = {"Widget Browser", NULL};

/*
 * FUNCTION:    Browser contructor
 * PURPOSE:     The Browser class requires a single column with a heading and no
 *              row headings. We won't be resizing the rows. We actually associate 
 *              the spreadsheet, horizontal, and veritical scroll bars to the 
 *              browser.
 */
Browser::Browser ( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel, TServerSheet * childSheet)
: TServerSheet(schannel), dependentSheet(childSheet), m_DataSource(NULL)
{

    browserInit(Browser_Heading);

    // first associate the spreadsheet interface (this object) with the sheet
    // widget
    XtVaSetValues ( sheet,
                    spreadsheetNinterface, this,
                    NULL );

    // associate the UI widgets with our TreeEditor
    XtSetValues ( sheet,args, ac);

    XtAddEventHandler ( sheet, StructureNotifyMask, False, 
                        (XtEventHandler)sheet_structure_handler, 
                        (XtPointer)this );
    Dimension width = 50;

    XtVaGetValues(XtParent(sheet), XmNwidth, &width, NULL);
    SetColMinWidth(width, True);


    m_popup_menu = createSheetMenu();
    // we don't allow the user to resize the columns for the browser
    //DisableResizeDragging( True, True );
}
evm_multimenu * Browser::createSheetMenu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 ); 
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "browserMenu", (XtCallbackProc) Browser::menu_1 );

    menu_control->add_menu_entry( 0, XmTITLE, True, False, -1, 0, "Widget Browser");     //  Widget Browser
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, False, -1, 0, "Collapse All" );  // Collapse All 
    menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, False, -1, 0, "Expand All" );  // Expand All 
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, False, -1, 0, "Find..." );  // Find String 

    return (menu_control);
}

/*
 * FUNCTION:   menu_1  
 * PURPOSE:    Handles the browser's menu.
 *
 * menu_control->add_menu_entry( 0, XmTITLE  );       // Row menu title    -0-
 * menu_control->add_menu_entry( 0, XmSEPARATOR );                         -1-
 * menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // Collapse All       2
 * menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // Expand All         3
 * menu_control->add_menu_entry( 0, XmSEPARATOR );
 *  menu_control->add_menu_entry( 0, XmPUSHBUTTON, True, False, -1, 0, "Find..." );  // 5 Find String 
 */
void Browser::menu_1 ( Widget/* widget*/, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int item_no  = (int) client_data;

    switch ( item_no )
    {
        case 2://Collapse
            {
                widgetBrowser->Collapse();
            }
            break;  
        case 3://Expand
            {
                widgetBrowser->Expand();
            }
            break;  
        case 5: // Find
            {
                edit_find_cb( NULL, NULL, NULL );             
            }
            break;
    }
}

void Browser::Expand()
{
    if ( m_DataSource )
    {
        //  fprintf(stderr, "expanding....\n");
        m_DataSource->open_all_folders();
    }
    resync_size();
    RedrawAll();
}
/*
 * FUNCTION:    Collapse
 * PURPOSE:     Collapses (closes) all of the folders
 */
void Browser::Collapse()
{
    if ( m_DataSource )
    {
        //  fprintf(stderr, "collapsing....\n");
        m_DataSource->close_all_folders();
        wd_tree_node * a_node = (wd_tree_node*)m_DataSource->get_root_node();
        if ( a_node )
        {
            a_node = (wd_tree_node*)a_node->get_child();
            if ( a_node && is_folder(a_node) )
            {
                m_DataSource->folder_open(a_node);
            }
        }
    }
    resync_size();
    ChangeEntryCell(1, 0);
    RedrawAll();
}

void Browser::PostBGMenu(int , int , XEvent *event )
{
    // ok, now display the menu....
    m_popup_menu->popup_menu ( 0, (XButtonPressedEvent*)event );
}

/*
 * FUNCTION:    ~Browser
 * PURPOSE:     Typical destructor
 */
Browser::~Browser()
{
    if ( m_DataSource ) delete m_DataSource;
    m_DataSource = NULL;

}


/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a Browser MouseEvent. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean Browser::MouseEvent(int row, int col, XEvent *event)
{
    switch ( event->type )
    {
        case ButtonPress:
            if ( event->xbutton.button == 1 )
            {
                int left = 0, top = 0, right = 0, bottom = 0;
                GetCellLocation(row, col, left, top, right, bottom);
                int didit = toggle_folder_state ( row, left, event );
                resync_size();
                if ( didit >= 0 )
                {

                    // icon was selected we either toggle or spawn  
                    datablob *db = NULL;
                    if ( didit == 1 )
                    {

                        // get the symbol of whatever we're trying to spawn to
                        BrowserTree *ds8 = getDataSource(); 
                        if ( ds8 )
                        {
                            wd_tree_node *tn = NULL, *tnparen = NULL;
                            tn = (wd_tree_node*)ds8->get_visible(row);
                            if ( tn )
                            {
                                widget_data * gb = (widget_data*)tn->get_data();

                            }
                        }
                    }
                }
                RedrawAll();
            }
            break;
    }
    return (TRUE);
}


/*
 * FUNCTION:    FetchCellStyle
 * PURPOSE:     This function overrides the SpreadSheetInterface FetchCellStyle. 
 *              It is responsible reporting the cell's appropriate style. If 
 *              the cell is in an unusable area, it reports the style for 
 *              unusable area.
 */
void Browser::FetchCellStyle( int row, int col, SHStyleData *style)
{
    // start by setting the default style
    style->baseStyle = SH_STY_PLAIN;
    if ( m_DataSource )
    {
        int cur_row = -1, cur_col = -1;
        EntryCell(cur_row, cur_col);
        int visible_rows = m_DataSource->num_visible(); // get number of expanded datasource rows 

        // now update the style based upon what region the cell is in
        if ( col == 0 && row > 0 && row < visible_rows )
        { // deal with the tree
            style->baseStyle = SH_STY_PLAIN;
            wd_tree_node *tn = (wd_tree_node*)m_DataSource->get_visible(row);
            if ( tn )
            {
                int level = tn->get_level(); // get level
                style->changeBaseStyle(SH_STY_MIXED);
                style->changeTextLocation(LEVEL_QUANTA + ( LEVEL_QUANTA * level) + 6 /* left */,
                                          0 /* top */, 0 /* right */, 0 /* bottom */);
            }

            if ( row == cur_row )
            {
                style->changeBackground( selected_color );
            }
        }
        else if ( row >= visible_rows )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);   
            style->changeBackground( read_only_color );
        }
    }
}



Pixel name_to_pixel ( const char *name ) 
{
    XColor colorDef, exact;
    XAllocNamedColor( XtDisplay(mainWindow), 
                      DefaultColormapOfScreen(XtScreen(mainWindow)),
                      name,
                      &colorDef, 
                      &exact);
    return (colorDef.pixel);
}

/*
 * FUNCTION:    browserInit
 * PURPOSE:     This function performs the browser initialization
 *              including column 0 and the data structure initialization
 */
void Browser::browserInit(const char ** headings)
{
    int nn = 0;

    // fill out our basic spreadsheet
    SetDimensions( 1, 1 );
    SetRowHeading( SH_NO_HEADING );
    SetColHeading( SH_HEADING_STRING_LIST );   // LTXun24993 021203 MEM do our own column headings
    SetColHeadings(headings);   
    ScrollHorizontally(0);

    m_DataSource = (BrowserTree*)new BrowserTree;  // these are application specific variables.

    m_DataSource->rebuild_visible(); // unravel threads.
    m_DataSource->close_all_folders();    
}

/*
 * FUNCTION:    FetchCellText
 * PURPOSE:     gets the cell's text value
 */
char *Browser::FetchCellText(int row, int col, Boolean /*useValue*/, Boolean /*isCellOp*/)
{
    if ( m_DataSource )
    {
        wd_tree_node *tn=NULL;
        if ( col == 0 )
        {
            if ( row == 0 )
            {
                return(SHStrDup(m_DataSource->get_root_name()));
            }
            else
            {
                tn= (wd_tree_node*)m_DataSource->get_visible(row);
                if ( tn )
                {
                    widget_data * wd = (widget_data*)tn->get_data();
                    if ( wd )
                    {
                        return(wd->FetchString());
                    }
                }
            }
        }
    }
    return( SHStrDup( "" ) );
}
int Browser::is_folder ( tree_node *target )
{
    if ( target )
    {
        if ( target->get_type() != TF_TREE_FILE ) return (True);
    }
    return (False);
}

int Browser::is_folder_open ( tree_node *target )
{
    if ( target )
        if ( target->get_type() == TF_TREE_FOLDER )
            if ( target->get_state() == TF_TREE_FOLDER_OPENED ) return (True);
    return (False);
}

int Browser::is_selected ( tree_node *target )
{
    if ( target )
        if ( target->get_sel() == TF_SELECT_YES ) return (True);
    return (False);
}

/*
 * FUNCTION:    resync_size
 * PURPOSE:     This function synchronizes the sizes of the column.
 */
void Browser::resync_size()
{
    if ( m_DataSource )
    {

        m_DataSource->rebuild_visible();
        int visible_rows = m_DataSource->num_visible(); // get number of expanded datasource rows 
        int ss_rows = NRows() ;                         // get the number of rows currently in the 
                                                        // spreadsheet

        if ( ss_rows <= 0 )
        {
            InsertRows(visible_rows, 0, False);
        }
        else
        {
            if ( visible_rows > ss_rows )
            {
                InsertRows( visible_rows - ss_rows, NRows()-1, 
                            False, 0, NULL, True ); // ad them at the end.
            }
            // we have less visible rows than the number in the spreadsheet, so reduce
            // the number of rows in the spreadsheet
            else if ( ss_rows > visible_rows )
            {
                if ( visible_rows != 0 )
                {
                    DeleteRows(ss_rows - visible_rows, 0, False, 0, NULL, True); // remove them from row 0?
                }
            }
        }
    }
}


/*
 * FUNCTION:    toggle_folder_state
 * PURPOSE:     Toggle the state of the folder if user clicks on it.
 * RETURNS:     -1 if just selected, 0 if toggle, 1 if spawn        
 */
int Browser::toggle_folder_state ( int row, int bgox, XEvent* event )
{
    int what_happened = -1; // we just selected
    int level = -1;
    int xpos = event->xbutton.x;

    if ( m_DataSource )
    {
        tree_node *tn = m_DataSource->get_visible(row);
        if ( tn )
        {
            // get the correct level depending upon whether the instance needs to update the
            // level the item appears 
            level = tn->get_level();

            if ( xpos > ( LEVEL_QUANTA * (level) ) + bgox && xpos < ( LEVEL_QUANTA * (level + 1)) + bgox )
            { // in the box ???
                if ( is_folder(tn) )
                {
                    if ( tn->get_state() == TF_TREE_FOLDER_CLOSED )
                    {
                        tn->set_state (TF_TREE_FOLDER_OPENED );
                    }
                    else
                    {
                        tn->set_state (TF_TREE_FOLDER_CLOSED );
                    }
                    resync_size();
                    what_happened = 0; // we toggled! 
                }
                else
                {
                    // its a 'file', just toggle it if it is not a thread type node
                    // we only spawn the child tools on double click

                    if ( tn->get_sel() == TF_SELECT_YES )
                    {
                        tn->set_sel(TF_SELECT_NO);
                    }
                    else
                    {
                        tn->set_sel(TF_SELECT_YES);
                    }
                    widget_data * gb = (widget_data *)tn->get_data();   // LTXun26320 04-28-03 MEM
                    what_happened = 1; // tell it to spawn!
                }
            }
            else
            { // select toggle
                if ( !is_folder(tn) )
                {
                    what_happened = -1; // so that we will not spawn
                }
                if ( tn->get_sel() == TF_SELECT_YES )
                    tn->set_sel(TF_SELECT_NO);
                else
                    tn->set_sel(TF_SELECT_YES);
            }
        }
    }

    return( what_happened );
}


/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the squares or circles in the cell.
 */
void Browser::DrawCell(int row, int col )
{
    Widget w = GetWidget();
    GC gc = GetGC(row, col);
    Display *dpy = XtDisplay(w);
    Window win = XtWindow(w);

    if ( win == 0 ) return; // added to get rid of the BadWindow error messages -- didn't work

    int width = 0, height = 0;
    int left = 0, top = 0, right = 0, bottom = 0;
    GetCellLocation(row, col, left, top, right, bottom);

    width = right - left;
    height = bottom - top;

    int what = TF_TREE_FOLDER_CLOSED;  // file, open folder, closed folder
    int level = 1; // level folder depth
    int h2 = 3, fd = -1; // font height, decent statistics, should get them somewhere...
    wd_tree_node *tnx = NULL;
    if ( getDataSource() )
    {  // Get the tree node, genius...
        tnx = (wd_tree_node*)getDataSource()->get_visible( row );
        if ( tnx )
        {
            level = tnx->get_level();
            what = tnx->get_state();
        }
    }

    switch ( what )
    { // folder marker selections
        case TF_TREE_FOLDER_NONE :  // ie - FILE
            if ( tnx )
            {
                widget_data * gb = (widget_data*)tnx->get_data();
                if ( gb )
                {
                    XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
                    XDrawString(dpy, win, gc,
                                left + 4 + ( LEVEL_QUANTA * level ), 
                                top + height - fd - 5,
                                "*", strlen("*"));    
                    break;
                }
            }
            XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
            XDrawString(dpy, win, gc,
                        left + 4 + ( LEVEL_QUANTA * level ), 
                        top + height - fd - 5,
                        "?", strlen("?"));    
            break;
        case TF_TREE_FOLDER_CLOSED :  
            XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
            XDrawRectangle( dpy, win, gc,  
                            left + (LEVEL_QUANTA * level) + 1,
                            bottom - LEVEL_QUANTA + h2, 
                            LEVEL_QUANTA-2, 
                            LEVEL_QUANTA-3 );
            XDrawString( dpy, win, gc,
                         left + 4 + (LEVEL_QUANTA * level),
                         top + height - fd - 2,
                         "+", strlen("+")); 
            break;
        case TF_TREE_FOLDER_OPENED :  
            XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
            XDrawRectangle( dpy, win, gc,  
                            left + (LEVEL_QUANTA * level) + 1,
                            bottom - LEVEL_QUANTA + h2,  
                            LEVEL_QUANTA-2, 
                            LEVEL_QUANTA-3 );
            XDrawString( dpy, win, gc,
                         left + 4 + (LEVEL_QUANTA * level),
                         top + height - fd - 2,
                         "-", strlen("-")); 
            break;
        default :
            break;
    }
}









widget_data::widget_data()
: name(NULL), type(NULL), label(NULL), title(NULL)
{
}

widget_data::~widget_data()
{
    if ( name )
    {
        delete [] name;
        name = NULL;
    }
    if ( type )
    {
        delete [] type;
        type = NULL;
    }
    if ( label )
    {
        delete [] label;
        label = NULL;
    }
    if ( title )
    {
        delete [] title;
        title = NULL;
    }
}

void widget_data::SetName(const char * n)
{
    if ( name )
    {
        delete [] name;
        name = NULL;
    }
    name = SHStrDup(n);
}

void widget_data::SetType(const char * t)
{
    if ( type )
    {
        delete [] type;
        type = NULL;
    }
    type = SHStrDup(t);
}

void widget_data::SetLabel(const char *l)
{
    if ( label )
    {
        delete [] label;
        label = NULL;
    }
    label = SHStrDup(l);
}

void widget_data::SetTitle(const char *t)
{
    if ( title )
    {
        delete [] title;
        title = NULL;
    }
    title = SHStrDup(t);
}



// caller must delete returned string
char * widget_data::FetchString()
{
    int string_size = strlen("<widget></widget>\n");
    if ( name )
    {
        string_size += strlen("<name></name>\n");
        string_size += strlen(name);
    }
    if ( title )
    {
        string_size += strlen("<title></title>\n");
        string_size += strlen(title);
    }
    if ( label )
    {
        string_size += strlen("<label></label>\n");
        string_size += strlen(label);
    }
    if ( type )
    {
        string_size += strlen("<type></type>");
        string_size += strlen(type);
    }

    char * string = new char[string_size + 10];
    strcpy(string, "<widget>");

    if ( type )
    {
        strcat(string, "<type>");
        strcat(string, type);
        strcat(string, "</type>\n");
    }
    if ( name )
    {
        strcat(string, "<name>");
        strcat(string, name);
        strcat(string, "</name>\n");
    }
    if ( title )
    {
        strcat(string, "<title>");
        strcat(string, title);
        strcat(string, "</title>\n");
    }

    if ( label )
    {
        strcat(string, "<label>");
        strcat(string, label);
        strcat(string, "</label>\n");
    }

    strcat(string, "</widget>\n");
    return( string );
}
void widget_data::report()
{
    char * string = FetchString();
    fprintf(stderr, "widget_data - %s\n", string?string:"[NO DATA]");
    if ( string )
    {
        delete [] string;
        string = NULL;
    }
}

char * copyValue(const char *xml_str)
{
    char * value = NULL;
    const char * end_tag = strchr(xml_str, '<');
    if ( end_tag )
    {
        int value_size = (int)end_tag - (int)xml_str;
        value = new char[value_size + 10];
        memset(value, 0, value_size+10);
        strncpy(value, xml_str, value_size);
    }
    return (value);
}

// so far the largest string to be replace is
// "&quot;" or 6 characters
#define LARGEST_REPLACE 6

// escape a char string - remove &<>" and replace with escape codes
char *XMLEscape(const char *pstr) 
{
    const char *p = NULL;
    char *buffer = NULL;
    char dummy[2];
    dummy[0] = '\0';
    dummy[1] = '\0';

    if ( pstr && *pstr )
    {
        int pstr_len = strlen(pstr);
        int buff_len = pstr_len*LARGEST_REPLACE; // multiply by the largest 
                                                 // replacement to ensure that
                                                 // we have the buffer space
        buffer = new char[buff_len+10];
        memset(buffer, 0, buff_len+10);

        for ( p = pstr; *p; p++ )
        {
            switch ( *p )
            {
                case '&': strcat( buffer, "&amp;" ); break;
                case '<': strcat( buffer, "&lt;" ); break;
                case '>': strcat( buffer, "&gt;" ); break;
                case '"': strcat( buffer, "&quot;" ); break;
                default: 
                    dummy[0] = *p;
                    strcat( buffer, dummy ); 
                    break;
            }
        }
    }
    return (buffer);
}

char* XMLUnEscape(const char *pstr) 
{
    const char *p = NULL;
    char *buffer = NULL;
    char dummy[2];
    dummy[0] = '\0';
    dummy[1] = '\0';

    if ( pstr && *pstr )
    {
        int pstr_len = strlen(pstr);
        buffer = new char[pstr_len+10];
        memset(buffer, 0, pstr_len+10);

        for ( p = pstr; *p; p++ )
        {
            if ( *p != '&' )
            {
                dummy[0] = *p;
                strcat( buffer, dummy ); 
            }
            else
            {
                if ( strncmp(p+1, "amp;", 4) == 0 )
                {
                    strcat( buffer, "&");
                    p+=4;
                }
                else if ( strncmp(p+1, "lt;", 3) == 0 )
                {
                    strcat( buffer, "<");
                    p+=3;
                }
                else if ( strncmp(p+1, "gt;", 3) == 0 )
                {
                    strcat( buffer, ">" );
                    p+=3;
                }
                else if ( strncmp(p+1, "quot;", 5) == 0 )
                {
                    strcat( buffer, "\"");
                    p+=5;
                }
            }

        }
    }
    return(buffer);
}

void Browser::FillTree(BrowserTree *ds, char * the_str)
{
    wd_tree_node * this_node = NULL;
    char * xml_str = the_str;

    if ( ds && xml_str )
    {
        char * type = NULL;
        char * name = NULL;
        char * label = NULL;
        char * title = NULL;
        wd_tree_node * parent = (wd_tree_node*)ds->get_root_node();

        // advance to the first widget
        xml_str = strstr(xml_str, "<widget>");

        while ( xml_str && *xml_str )
        {
            if ( strncmp(xml_str, "</read>", strlen("</read>")) == 0 )
            {
                break;
            }
            if ( strncmp(xml_str, "<widget>", strlen("<widget>") )== 0 )
            {
                xml_str += strlen("<widget>");
                do
                {
                    if ( strncmp(xml_str, "<type>", strlen("<type>") )== 0 )
                    {
                        xml_str += strlen("<type>");
                        type = copyValue(xml_str);
                        xml_str += (type?strlen(type):0) + strlen("</type>");
                    }

                    if ( strncmp(xml_str, "<name>", strlen("<name>") )== 0 )
                    {
                        xml_str += strlen("<name>");
                        name = copyValue(xml_str);
                        xml_str += (name?strlen(name):0) + strlen("</name>");
                    }

                    if ( strncmp(xml_str, "<label>", strlen("<label>")) == 0 )
                    {
                        xml_str += strlen("<label>");
                        label = copyValue(xml_str);
                        xml_str += (label?strlen(label):0) + strlen("</label>");
                    }
                    if ( strncmp(xml_str, "<title>", strlen("<title>")) == 0 )
                    {
                        xml_str += strlen("<title>");
                        title = copyValue(xml_str);
                        xml_str += (title?strlen(title):0) + strlen("</title>");
                    }

                    // break out of the widget definition by finding the end tag 
                    // for the widget or the start tag for the beginning of the
                    // children widgets
                } while ( strncmp(xml_str, "</widget>", strlen("</widget>")) != 0 
                          && strncmp(xml_str, "<children>", strlen("<children>")) != 0 );


                // create the currently defined widget
                widget_data * wd = new widget_data();
                if ( name )
                {
                    wd->SetName(name);
                    delete [] name;
                    name = NULL;
                }
                if ( type )
                {
                    wd->SetType(type);
                    delete [] type;
                    type = NULL;
                }

                if ( label )
                {
                    wd->SetLabel(label);
                    delete [] label;
                    label = NULL;
                }
                if ( title )
                {
                    wd->SetTitle(title);
                    delete [] title;
                    title = NULL;
                }
                // create the tree node
                int is_leaf = 1;
                if ( strncmp(xml_str, "<children>", strlen("<children>")) == 0 )
                {
                    // this is a folder node
                    is_leaf = 0;
                }
                this_node = new wd_tree_node( is_leaf?TF_TREE_FILE:TF_TREE_FOLDER, (void*)wd);


                // now place the tree node.
                ds->into_folder_last(this_node, parent);                
                if ( !is_leaf ) ds->add_folder(this_node);
            }

            // now, we're either sitting at </widget>, <children> or </children>
            // what to do....we MUST advance the xml string

            if ( strncmp(xml_str, "</widget>", strlen("</widget>")) == 0 )
            {
                xml_str += strlen("</widget>");
            }

            if ( strncmp(xml_str, "</children>", strlen("</children>")) == 0 )
            {
                xml_str += strlen("</children>");
                if ( parent )
                {
                    this_node = parent; // set current node to parent
                    parent = (wd_tree_node*)parent->get_parent();
                }
                else
                {
                    parent = (wd_tree_node*)ds->get_root_node();
                }
            }
            else if ( strncmp(xml_str, "<children>", strlen("<children>")) == 0 )
            {
                xml_str += strlen("<children>");
                parent = this_node;
            }
        }

    }
}
void Browser::DebugDump()
{
    if ( m_DataSource )
    {
        m_DataSource->report();
    }
}
void Browser::UpdateDisplay(int pid, const char *app_name)
{
    // trash what was there
    if ( m_DataSource )
    {
        delete m_DataSource;
        m_DataSource = NULL;
    }
    m_DataSource = new BrowserTree;
    m_DataSource->create_root(app_name);

    if ( pid >0 )
    {
        // talk with the target process
        int pid_socket = m_channel->getPidSocket(pid);
        const char * query = "<query>\n<command>utility</command>\n<minor>GetWidgetTree</minor>\n</query>";
        char * response = NULL;
        struct timeval local_timeout;
        local_timeout.tv_sec = default_timeout.tv_sec;
        local_timeout.tv_usec = default_timeout.tv_usec;

        int num_bytes = m_channel->send_query(pid_socket, query, &response,&local_timeout);
        if ( response )
        {
            //  fprintf(stderr, "Browser::UpdateDisplay received %s\n", response);
        }
        else
        {
            //  fprintf(stderr, "failed to get a GetWidgetTree response\n");
            if (num_bytes == 0)
            {
                // peer disconnected
                m_channel->disconnect(pid_socket);
            }
        }
        // fill in the tree
        FillTree(m_DataSource, response);
    }
    // display results
    resync_size();
    // DebugDump();
    ScrollHorizontally(0);
    ScrollVertically(0);
    ExpandColToFitData(0);
    if ( !ChangeEntryCell(0,0) )
    {
        // if we're already on this cell then the entry cell change
        // doesn't do anything
        EntryCellChange(0,0);
    }
    RedrawAll();
}

Boolean chop_line(char * line, char **ptype, char**pname, char**plabel)
{
    Boolean chopped = False;
    char * end_tag = NULL;
    char * start_tag = NULL;
    start_tag = strstr(line, "<widget>");
    if ( start_tag )
    {
        line += strlen("<widget>");
    }
    if ( line )
    {
        start_tag = strstr(line, "<");
        if ( start_tag != NULL )
        {
            *ptype = strstr( start_tag,">" );
            if ( *ptype )
            {
                **ptype = '\0';
                *ptype = *ptype+1; // advance to the data
                end_tag = strstr(*ptype,"</");
                if ( end_tag )
                {
                    *end_tag = '\0';
                    end_tag = end_tag+1; // advance to the data

                    start_tag = strstr(end_tag,"<");
                    if ( start_tag && strstr(start_tag, "<name>") )
                    {
                        *pname = strstr(start_tag, ">");
                        if ( *pname )
                        {
                            **pname= '\0';
                            *pname = *pname+1;
                            end_tag = strstr(*pname, "</");
                            if ( end_tag )
                            {
                                *end_tag = '\0';
                                end_tag = end_tag+1; // advance to the data
                            }
                        }
                    }

                    start_tag = strstr(end_tag,"<");
                    if ( start_tag && strstr(start_tag, "<label>") )
                    {
                        *plabel = strstr(start_tag, ">");
                        if ( *plabel )
                        {
                            **plabel= '\0';
                            *plabel = *plabel+1;
                            end_tag = strstr(*plabel, "</");
                            if ( end_tag )
                            {
                                *end_tag = '\0';
                                end_tag = end_tag+1; // advance to the data
                            }
                        }
                    }
                    chopped = (*pname != NULL) || (*plabel != NULL);
                }
            }
        }
    }
    return (chopped);
}

char * Browser::get_perl_subject_string(int row)
{
    char * subject = NULL;
    int subject_size = 0;

    if ( row > 0 && m_DataSource )
    {
        wd_tree_node * tn = (wd_tree_node*)m_DataSource->get_visible(row);
        if ( tn )
        {
            // determine how big of a buffer we need
            wd_tree_node * tmp = tn;
            int num_levels = tn->get_level();

            char ** widget_array = new char*[num_levels];
            memset(widget_array, 0, sizeof(char*)*num_levels);

            for ( int last = num_levels-1; 
                last>= 0 && tmp && tmp != m_DataSource->get_root_node(); 
                last-- )
            {
                widget_data * wd = (widget_data*)tmp->get_data();
                if ( wd )
                {
                    widget_array[last] = wd->FetchString();
                    if ( widget_array[last] )
                    {
                        subject_size += strlen(widget_array[last]);
                    }
                }
                tmp = (wd_tree_node*)tmp->get_parent();
            }

            if ( subject_size )
            {

                subject_size += (num_levels*strlen("{TYPE=>\"\",NAME=>\"\",LABEL=>\"\"},\n"))
                                + strlen("@subject=();");

                subject = new char[subject_size + 10];
                memset(subject, 0, subject_size+10);

                strcat(subject, "@subject=(");
                for ( int next = 0; next < num_levels; next++ )
                {
                    if ( widget_array[next] )
                    {
                        char * type = NULL;
                        char * name = NULL;
                        char * label = NULL;

                        if ( chop_line(widget_array[next], &type, 
                                       &name, &label) )
                        {
                            if ( type )
                            {
                                if ( next )
                                {
                                    strcat(subject, ",\n");
                                }
                                strcat(subject, "{TYPE=>\"");
                                strcat(subject, type);
                                strcat(subject, "\"");
                                if ( name )
                                {
                                    strcat(subject, ",NAME=>\"");
                                    strcat(subject, name);
                                    strcat(subject, "\"");
                                }
                                if ( label )
                                {
                                    strcat(subject, ",LABEL=>\"");
                                    strcat(subject, label);
                                    strcat(subject, "\"");
                                }

                                strcat(subject, "}");
                            }
                        }
                        delete [] widget_array[next];
                        widget_array[next] = NULL;
                    }
                }
                strcat(subject, ");");
            }
        }
    }
    return (subject);
}

char * Browser::get_xml_subject_string(int row)
{
    char * subject = NULL;
    int subject_size = 0;

    if ( row > 0 && m_DataSource )
    {
        wd_tree_node * tn = (wd_tree_node*)m_DataSource->get_visible(row);
        if ( tn )
        {
            // determine how big of a buffer we need
            wd_tree_node * tmp = tn;
            int num_levels = tn->get_level();

            char ** widget_array = new char*[num_levels];
            memset(widget_array, 0, sizeof(char*)*num_levels);

            for ( int last = num_levels-1; 
                last>= 0 && tmp && tmp != m_DataSource->get_root_node(); 
                last-- )
            {
                widget_data * wd = (widget_data*)tmp->get_data();
                if ( wd )
                {
                    widget_array[last] = wd->FetchString();
                    if ( widget_array[last] )
                    {
                        subject_size += strlen(widget_array[last]);
                    }
                }
                tmp = (wd_tree_node*)tmp->get_parent();
            }

            if ( subject_size )
            {
                subject_size += strlen("<subject></subject>\n");
                subject = new char[subject_size + 10];
                memset(subject, 0, subject_size+10);

                strcat(subject, "<subject>");
                for ( int next = 0; next < num_levels; next++ )
                {
                    if ( widget_array[next] )
                    {
                        strcat(subject, widget_array[next]);
                        delete [] widget_array[next];
                        widget_array[next] = NULL;
                    }
                }
                strcat(subject, "</subject>\n");

            }
        }
    }
    return (subject);
}

// selection of the widget changed
void Browser::EntryCellChange(int row, int)
{
    char * subject = get_xml_subject_string(row);
    char * psubject = get_perl_subject_string(row);

    msg_subject[0] = '\0';
    if ( perl_subject )
    {
        delete [] perl_subject;
        perl_subject = NULL;
    }
    perl_subject = psubject;

    if ( subject && msg_pid && *msg_pid )
    {
        // update the subject widget 
        sprintf(msg_subject, "%s", subject);
        delete [] subject;

        // no change to the pid
        int pid = atoi(msg_pid);

        // update the list of defined arguments available 
        if ( dependentSheet )
        {
            dependentSheet->UpdateDisplay(pid);
        }
    }
    else
    {
        // not likely....
        argList->UpdateDisplay();
    }
    make_message();
}

ListNode::ListNode(char * src)
{
    str = SHStrDup(src);
}

ListNode::~ListNode()
{
    if ( str )
    {
        delete [] str;
        str = NULL;
    }
}

ListNode * ListBase::alloc_node( char * src )
{
    return (new ListNode(src));
}

void ListBase::dealloc_node( int at_index )
{
    ListNode * node = (ListNode*)get_index(at_index);
    if ( node )
    {
        delete node;
        clear_index(at_index);
    }
}

//extern "C" 
//{
static int sort_compare ( const void *n1, const void *n2, void* )
{
    if ( n1 && n2 )
    {
        ListNode * mn1 = *(ListNode**)n1;
        ListNode * mn2 = *(ListNode**)n2;

        if ( mn1 && mn2 )
        {
            const char *s1 = ( mn1->FetchString() != NULL ? mn1->FetchString() : "" );
            const char *s2 = ( mn2->FetchString() != NULL ? mn2->FetchString() : "" );
            // fprintf(stderr, "s1 = %s and s2 = %s\n", s1, s2);
            return( strcmp ( s1, s2 ) );
        }
        else if ( mn1 )
        {
            return (1);
        }
    }
    return (-1);
}
//} // end etern C
void ListBase::sort_list()
{
    this->do_sort(sort_compare, NULL);
}


ListBase::~ListBase()
{
    int last_index = get_last();

    for ( int ii = 0; ii <= last_index; ii++ )
    {
        dealloc_node(ii);
    }
}

void ListBase::Insert( char * src )
{
    Insert(alloc_node(src));
}

void ListBase::Insert( ListNode * node )
{
    if ( node )
    {
//        append_tail((void*)node);
        int last = get_non_null();
        insert_index(last, (void*)node);
    }
}
const char * minors_Heading[] = {"Available Minor Commands", NULL};
const char * args_Heading[] = {"Defined Command Arguments", NULL};

SimpleList::SimpleList( Arg args[], Cardinal ac, Widget sheet, 
                        TestServer * schannel, const char* headings[], TServerSheet * childSheet)
: TServerSheet(schannel), dependentSheet(childSheet), base(NULL), columnHeadings(headings)
{
    simpleListInit(columnHeadings);

    // first associate the spreadsheet interface (this object) with the sheet
    // widget
    XtVaSetValues ( sheet,
                    spreadsheetNinterface, this,
                    NULL );

    // associate the UI widgets with our TreeEditor
    XtSetValues ( sheet,args, ac);

    XtAddEventHandler ( sheet, StructureNotifyMask, False, 
                        (XtEventHandler)sheet_structure_handler, 
                        (XtPointer)this );
    Dimension width = 50;

    XtVaGetValues(XtParent(sheet), XmNwidth, &width, NULL);
    SetColMinWidth(width, True);

    // we don't allow the user to resize the columns for the browser
    //DisableResizeDragging( True, True );
}


SimpleList::~SimpleList()
{
    if ( base )
    {
        delete [] base;
        base = NULL;
    }
}

void SimpleList::simpleListInit( const char ** headings)
{
    base = new ListBase();

    // fill out our basic spreadsheet
    SetDimensions( 1, 1 );
    SetRowHeading( SH_NO_HEADING );
    SetColHeading( SH_HEADING_STRING_LIST );   // LTXun24993 021203 MEM do our own column headings
    SetColHeadings(headings);   
    ScrollHorizontally(0);
}

void SimpleList::resync_size()
{
    if ( base )
    {

        int visible_rows = base->get_last()+1; // get number of expanded datasource rows 
        int ss_rows = NRows() ;                         // get the number of rows currently in the 
                                                        // spreadsheet

        if ( ss_rows <= 0 )
        {
            InsertRows(visible_rows, 0, False);
        }
        else
        {
            if ( visible_rows > ss_rows )
            {
                InsertRows( visible_rows - ss_rows, NRows()-1, 
                            False, 0, NULL, True ); // ad them at the end.
            }
            // we have less visible rows than the number in the spreadsheet, so reduce
            // the number of rows in the spreadsheet
            else if ( ss_rows > visible_rows )
            {
                if ( visible_rows != 0 )
                {
                    DeleteRows(ss_rows - visible_rows, 0, False, 0, NULL, True); // remove them from row 0?
                }
            }
        }
    }
}

void SimpleList::FetchCellStyle( int row, int, SHStyleData *style)
{
    // start by setting the default style
    style->baseStyle = SH_STY_PLAIN;
    if ( base )
    {
        int visible_rows = base->get_last() +1;
        // now update the style based upon what region the cell is in
        if ( row >= visible_rows )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);   
            style->changeBackground( read_only_color );
        }
    }
}

char *SimpleList::FetchCellText(int row, int, Boolean /*useValue*/, Boolean /*isCellOp*/)
{
    // start by setting the default style
    if ( base && row >= 0 )
    {
        ListNode * mn = (ListNode*)base->get_index(row);
        if ( mn )
        {
            return(SHStrDup(mn->FetchString()));
        }
    }
    return(SHStrDup(""));
}


MinorList::MinorList( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel,
                      const char * headings[], TServerSheet *childSheet) 
: SimpleList (args, ac, sheet, schannel, headings, childSheet)
{
}

void MinorList::UpdateDisplay(int pid, const char * command)
{
    // trash what was there
    if ( base )
    {
        delete base;
        base = NULL;
    }
    base = new ListBase;

    // arglist requires a subject
    if ( pid >0 && m_channel )
    {
        // talk with the target process
        int pid_socket = m_channel->getPidSocket(pid);
        char * query = get_query_string(command);
        char * response = NULL;
        if ( query )
        {
            struct timeval local_timeout;
            local_timeout.tv_sec = default_timeout.tv_sec;
            local_timeout.tv_usec = default_timeout.tv_usec;

            int num_bytes = m_channel->send_query(pid_socket, query, &response, &local_timeout);           
            if ( response )
            {
                //  fprintf(stderr, "MinorList::UpdateDisplay received %s\n", response);
            }
            else
            {
                //  fprintf( stderr, "MinorList::UpdateDisplay failed to get a %s response\n", 
                //          query?query:"INTERNAL FAILURE: no query string");
                if (num_bytes == 0)
                {
                    // peer disconnected
                    m_channel->disconnect(pid_socket);
                }
            }
            delete [] query;
            query = NULL;
        }
        else
        {
            // if response is not from tool....
            response = get_alt_response_string(command);
        }

        // fill in the tree
        if ( response )
        {
            fill_base(response);
            delete [] response;
            response = NULL;
        }
    }
    // display results
    resync_size();

    // some things effect the MinorList, so go ahead and scroll
    ExpandColToFitData(0);
    //RedrawAll();

    ScrollHorizontally(0);
    ScrollVertically(0);
    if ( !ChangeEntryCell(0,0) )
    {
        // if we're already on this cell then the entry cell change
        // doesn't do anything
        EntryCellChange(0,0);
    }
    RedrawAll();
}

void MinorList::fill_base(char * xml_str)
{
    if ( xml_str && *xml_str )
    {
        char * the_str = strstr(xml_str, "<elem>");
        char * value = NULL;
        if ( the_str )
        {
            while ( the_str && *the_str )
            {
                the_str += strlen("<elem>");
                value = copyValue(the_str);
                if ( value )
                {
                    base->Insert(value);
                    delete [] value;
                    value = NULL; 
                }
                the_str = strstr(the_str, "<elem>");
            }
        }
        base->sort_list();
    }
}
void MinorList::EntryCellChange(int row, int)
{
    char * minor_string = get_xml_string(row);
    msg_minor[0] = '\0';
    if ( minor_string )
    {
        sprintf(msg_minor, "%s", minor_string);
        delete [] minor_string;
    }
    if ( dependentSheet )
    {
        dependentSheet->UpdateDisplay(atoi(msg_pid));
    }
    make_message();
}
char * MinorList::get_xml_string(int row)
{
    char * minor_string = NULL;
    int string_size = 0;

    if ( row >= 0 && base )
    {
        ListNode * mn = (ListNode*)base->get_index(row);
        if ( mn )
        {
            const char * string = mn->FetchString();
            if ( string )
            {
                string_size += strlen(string);
            }

            if ( string_size )
            {
                minor_string = new char[string_size +10];
                memset(minor_string, 0, string_size + 10);
                sprintf(minor_string, "%s", string);
            }
        }
    }
    return (minor_string);
}


char * MinorList::get_alt_response_string(const char * command)
{
    char * response = NULL;
    if ( strcmp(command, "resource") == 0 )
    {
        response = SHStrDup("<elem>GetValue</elem>");
    }
    return (response);
}

char * MinorList::get_query_string(const char * command)
{
    char * query = NULL;
    int query_size = strlen(msg_subject);
    if ( strcmp(command, "utility") == 0 )
    {
        query_size += strlen("<query>\n<command>utility</command>\n<minor>GetUtilityList</minor>\n</query>");
        query = new char[query_size+10];
        memset(query, 0, query_size+10);
        sprintf(query, 
                "<query>\n<command>utility</command>\n<minor>GetUtilityList</minor>\n%s</query>",
                msg_subject);
    }
    else if ( strcmp(command, "spreadsheet") == 0 )
    {
        query_size += strlen("<query>\n<command>utility</command>\n<minor>GetSheetList</minor>\n</query>");
        query = new char[query_size+10];
        memset(query, 0, query_size+10);
        sprintf(query, 
                "<query>\n<command>utility</command>\n<minor>GetSheetList</minor>\n%s</query>",
                msg_subject);
    }
    else if ( strcmp(command, "tool") == 0 )
    {
        query_size += strlen("<query>\n<command>utility</command>\n<minor>GetToolList</minor>\n</query>");
        query = new char[query_size+10];
        memset(query, 0, query_size+10);
        sprintf(query, 
                "<query>\n<command>utility</command>\n<minor>GetToolList</minor>\n%s</query>",
                msg_subject);
    }
    else if ( strcmp(command, "resource") == 0 )
    {
        query_size += strlen("<query>\n<command>resource</command>\n<minor>GetResourceList</minor>\n</query>");
        query = new char[query_size+10];
        memset(query, 0, query_size+10);
        sprintf(query, 
                "<query>\n<command>resource</command>\n<minor>GetResourceList</minor>\n%s</query>",
                msg_subject);
    }
    else
    {
        // don't do anything
    }
    return (query);
}

ArgsList::ArgsList( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel,
                    const char * headings[], TServerSheet * childSheet) 
:   SimpleList (args, ac, sheet, schannel, headings, childSheet), 
browserSheet(NULL),commandSheet(NULL)
{
}

void ArgsList::fill_base(char * xml_str)
{
    if ( xml_str && *xml_str )
    {
        char * the_str = strstr(xml_str, "<elem>");
        char * value = NULL;
        if ( the_str )
        {
            while ( the_str && *the_str )
            {
                the_str += strlen("<elem>");
                value = copyValue(the_str);
                if ( value )
                {
                    base->Insert(value);
                    delete [] value;
                    value = NULL; 
                }
                the_str = strstr(the_str, "<elem>");
            }
        }
        base->sort_list();
    }
}
char * ArgsList::get_alt_response_string(const char * )
{
    char * response = NULL;
    return (response);
}

char * ArgsList::get_query_string(const char * command)
{
    char * query = NULL;
    if ( command )
    {
        int query_size = strlen(msg_subject);
        if ( (strcmp(command, "XGetResourceList") == 0)||
             (strcmp(command, "getvalue") == 0) )
        {
            query_size += strlen("<query>\n<command>utility</command>\n<minor>XGetResourceList</minor>\n</query>");
            query = new char[query_size+10];
            memset(query, 0, query_size+10);
            sprintf(query, 
                    "<query>\n<command>utility</command>\n<minor>XGetResourceList</minor>\n%s</query>",
                    msg_subject);
        }
    }
    return (query);
}

void ArgsList::EntryCellChange(int row, int)
{
    char * arg_string = get_xml_string(row);
    msg_args[0] = '\0';
    if ( arg_string )
    {
        sprintf(msg_args, "%s", arg_string);
        delete [] arg_string;
    }
    make_message();
}

char * ArgsList::get_xml_string(int row)
{
    char * arg_string = NULL;
    int string_size = 0;

    if ( row >= 0 && base )
    {
        ListNode * mn = (ListNode*)base->get_index(row);
        if ( mn )
        {
            const char * string = mn->FetchString();
            if ( string )
            {
                string_size += strlen(string);
            }

            if ( string_size )
            {
                string_size += strlen("<arg></arg\n");
                arg_string = new char[string_size +10];
                memset(arg_string, 0, string_size + 10);
                sprintf(arg_string, "<arg>%s</arg>\n", string);
            }
        }
    }
    return (arg_string);
}

void ArgsList::UpdateDisplay(int pid, const char *)
{
    // trash what was there
    if ( base )
    {
        delete base;
        base = NULL;
    }
    base = new ListBase;

    // arglist requires a subject
    if ( pid >0 && msg_subject && *msg_subject && m_channel )
    {
        // talk with the target process
        int pid_socket = m_channel->getPidSocket(pid);
        char * minor_command = NULL;
        if ( commandSheet )
        {
            minor_command = commandSheet->GetEntryCellText();
        }
        char * query = get_query_string(minor_command);
        char * response = NULL;
        if ( query )
        {
            struct timeval local_timeout;
            local_timeout.tv_sec = default_timeout.tv_sec;
            local_timeout.tv_usec = default_timeout.tv_usec;

            int num_bytes = m_channel->send_query(pid_socket, query, &response,&local_timeout);           
            if ( response )
            {
                //fprintf(stderr, "ArgsList::UpdateDisplay received %s\n", response);
            }
            else
            {
                //fprintf( stderr, "ArgsList::UpdateDisplay failed to get a %s response\n", 
                //         query?query:"INTERNAL FAILURE: no query string");
                if (num_bytes == 0)
                {
                    // peer disconnected
                    m_channel->disconnect(pid_socket);
                }
            }
            delete [] query;
            query = NULL;
        }
        else
        {
            // if response is not from tool....
            response = get_alt_response_string(minor_command);
        }

        if ( minor_command )
        {
            delete [] minor_command;
            minor_command = NULL;
        }
        // fill in the tree
        if ( response )
        {
            fill_base(response);
            delete [] response;
            response = NULL;
        }
    }

    // display results
    resync_size();
    // most things effect the arglist, so go ahead and scroll
    ExpandColToFitData(0);
    ScrollHorizontally(0);
    ScrollVertically(0);
    if ( !ChangeEntryCell(0,0) )
    {
        // if we're already on this cell then the entry cell change
        // doesn't do anything
        EntryCellChange(0,0);
    }
    RedrawAll();
}

TServerSheet::TServerSheet( TestServer * schannel)
: m_channel(schannel)
{
}

/*
 * FUNCTION:    sheet_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to 
 */
void TServerSheet::sheet_structure_handler( Widget, XtPointer data, XEvent *event)
{
    TServerSheet *sheet = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            sheet = (TServerSheet*)data;
            if ( sheet )
            {
                int width = event->xconfigure.width - VTREE_BORDER;
                sheet->SetColMinWidth(width, True);
            }
            break;
        default:
            break;
    }
}
/*
 * FUNCTION:    wd_tree_node
 * PURPOSE:     provides means to delete the contents of the tree node properly
 */
wd_tree_node::wd_tree_node( char ntype, void* ndata )
: tree_node( ntype, ndata )
{
}

/*
 * FUNCTION:    ~wd_tree_node
 * PURPOSE:     provides means to delete the contents of the tree node properly
 *              without this
 */
wd_tree_node::~wd_tree_node()
{
    level = 0;
    folder_state = TF_TREE_FOLDER_NONE;
    selection=TF_SELECT_NO;
    style_set = 0;
    if ( data ) delete (widget_data*)data;data = NULL;
    data = NULL;
    child = NULL;
    next = NULL;
    parent = NULL;
}

tree_node *BrowserTree::create_node ( char ntype, void* ndata ) // hide the contained data
{
  wd_tree_node *tn = new wd_tree_node ( ntype, ndata );
  add_folder ( tn ); // add it to the pile.
  return (tree_node*)tn;
}

void BrowserTree::Zap()
{  
  zap_visible(); //just dref nodes, they are copies of what's in the tree
  builder = NULL;
  int nn, nmax = elist->get_array_length();
  wd_tree_node *tn = NULL, *next = NULL;

  for ( nn=0; nn<nmax; nn++ )
    {
      tn = (wd_tree_node*)elist->get_widget (nn);
      if ( tn )
	  {
	  	tn = (wd_tree_node*)tn->get_child();
         }
         while ( tn != NULL )
	 {
             next = (wd_tree_node*)tn->get_next();
             if ( tn->get_type() == TF_TREE_FILE ) 
	     {
                 delete tn; 
                 tn = NULL; 
	    } // folders will be dumped after
	    tn = next;
	}
    }
  
  for ( nn=0; nn<nmax; nn++ )
    {
      tn = (wd_tree_node*)elist->get_widget (nn);
      if ( tn ) 
	{
	  delete tn;
	  tn = NULL; 
	} // folder will be dumped now
    }
  
  clear_bs_cache();
  elist->Zap();
  //  if ( head ) delete head;
  head = NULL; 
  if ( root_name) delete root_name;
  root_name = NULL;
}

BrowserTree::~BrowserTree()
{
   // have the tree clean out everything using the proper destructors
   Zap();
}
void BrowserTree::report_node( tree_node *what )
{
    // yes, I'd like to have the node report itself, but I'm not going to write a whole new class
    // just so I can print the stupid node out!
    if ( what )
    {
        print_indent(what->get_level());
        fprintf(stderr, "node level = %d  address = 0x%0X parent = 0x%0X\n", 
                what->get_level(), what, what->get_parent());
        widget_data * wd = (widget_data*)what->get_data();
        if ( wd )
        {
            print_indent(what->get_level());
            wd->report();
        }
        else
        {
            print_indent(what->get_level());
            fprintf(stderr, "no widget data was found\n");
        }
        fprintf(stderr, "\n");
    }
}
void BrowserTree::unreport( tree_node *what )
{
    tree_node *paren = get_parent_folder (what);
    while ( what != NULL )
    {
        report_node(what);
        if ( what->get_type() == TF_TREE_FOLDER ) // walk into children 
        {
            tree_node *ch = what->get_child();
            if ( ch != NULL ) unreport ( ch );
        }
        what = what->get_next();
    }
}

/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search 
 *              direction. This function interacts with NextSeekPosition to 
 *              properly skip multiple finds in a single cell.
 */
void Browser::AdvanceSeekCell(int dir)
{
    if ( seek_right != INT_MAX )
    {
        if ( !dir )
        {
            seek_pos = SEARCH_CELL_END;
        }
        else
        {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void Browser::ResetSeekPosition ()
{
    EntryCell(seek_row, seek_col);
    seek_pos=0;    // seed current locus
    seek_top=0;    // limit range top
    seek_bottom = INT_MAX; // limit range bottom
    seek_left=0;   // limit range left side
    seek_right= INT_MAX;   // limit range right side
}


