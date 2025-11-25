////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#include <Xm/Xm.h>
#include <Xm/DialogS.h>
#include <Xm/SelectioB.h>  
#include <Xm/Form.h>
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>

#ifndef PICKERS_HXX
#endif
#include <FormatCellDialog.hxx>

//static int BUTTON_AREA_HEIGHT = 100;


static PICKER_GCM_DEFAULTS FontDefaults[] =
{
    {"-misc-fixed-bold-r-normal--13-100-100-100-c-70-iso8859-1", "cellFormatText4"},
    {"-mnkaname-fixed-bold-r-normal--12-110-75-75-p-120-jisx0208.1983-0", "cellFormatText5"},
    {"-sony-fixed-medium-r-normal--0-0-100-100-c-0-iso8859-1", "cellFormatText6"},
    {"-adobe-helvetica-bold-o-normal--12-120-75-75-p-69-iso10646-1", "cellFormatText7"},
    {"-adobe-courier-bold-o-normal--11-80-100-100-m-60-iso10646-1", "cellFormatText8"},
    {"-adobe-new century schoolbook-medium-i-normal--18-180-75-75-p-104-iso8859-9", "cellFormatText9"},
    {"6x10", "cellFormatText10"}
};

ListSheet::ListSheet( Widget sheet, BasePicker*baseDlog, Gcm * parent_gcm,
                    PICKER_GCM_DEFAULTS *defaults, int num_defaults)                        
: _parent(baseDlog), m_num_defaults(num_defaults), m_defaults(NULL), _gcm(parent_gcm)
{
    if (_parent && m_num_defaults && defaults && _gcm)
    {
        m_defaults = new PICKER_GCM_DEFAULTS[m_num_defaults];
        memset(m_defaults, 0, sizeof(PICKER_GCM_DEFAULTS)*m_num_defaults );
        
        for (int ii = 0; ii < m_num_defaults; ii++)
        {
            if (defaults[ii].m_gcm_string)
            {
                m_defaults[ii].m_gcm_string = SHStrDup(defaults[ii].m_gcm_string);
            }
            if (defaults[ii].m_display_string)
            {
                m_defaults[ii].m_display_string = SHStrDup(defaults[ii].m_display_string);
            }
        }
        
        SetDimensions(m_num_defaults+1, 2);
        SetRowHeading( SH_NO_HEADING );
        SetColHeading( SH_NO_HEADING );  
        
        Widget vsb = _parent->getVerticalScrollBar();
        Widget hsb = _parent->getHorizontalScrollBar();
        
        XtVaSetValues( sheet,  spreadsheetNinterface, this,
                       spreadsheetNhScrollBar, hsb,
                       spreadsheetNvScrollBar, vsb,                       
                       spreadsheetNplainFont, _gcm->get_font (GCM_CELL_FONT),
                       spreadsheetNheadingFont, _gcm->get_font (GCM_CELL_FONT),
                       spreadsheetNboldHeadingFont, _gcm->get_font (GCM_CELL_FONT),
                       NULL);
         
        XtAddEventHandler ( sheet, StructureNotifyMask, False, 
                        (XtEventHandler)list_structure_handler, (XtPointer)this ); 
                        
        adjustColumns(True);         
    }
}


Boolean ListSheet::MouseEvent (int ss_row, int ss_col, XEvent *event)
{
    // do something with the mouse event
    if(ss_col == LIST_INDEX_COL && event && event->type == ButtonPress && event->xbutton.button == 1) 
    {
        _parent->SetSelected(ss_row - 1);
        RedrawAll();
    }
    return True;
}

Boolean ListSheet::StoreCellText(int , int col, const char *str, Boolean, SHUndoEvent*)
{
    if(col == LIST_INDEX_COL)
    {
        _parent->SetSelected(str);
    }
    return True;
}

/*
 * FUNCTION:    format_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something that occurred to it
 */
void ListSheet::list_structure_handler( Widget, XtPointer data, XEvent *event)
{
    ListSheet *sheet = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            sheet = (ListSheet*)data;
            if ( sheet )
            {
                sheet->adjustColumns(False);
            }
            break;
        default:
            break;
    }
}

void ListSheet::adjustColumns(Boolean suppressRedraw)
{    
    // what should the column sizes be?
    int minWidths[2];
    
    minWidths[LIST_INDEX_COL] = LIST_INDEX_COL_WIDTH;
    
    Dimension width = 0;
    XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);    

    // widget width minus the picker_space if there is one since there are enough 
    // columns for the border to make a differece, subtract them too
    // and finally, subtract the end borders
    // only the PROPERTY_VALUE_COL will have variable width
    int available_width = (int)width - LIST_INDEX_COL_WIDTH - (6) -3 - 10; 

    minWidths[LIST_VALUE_COL] = available_width < LIST_INDEX_COL_WIDTH ? LIST_INDEX_COL_WIDTH : available_width;

    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw);
}

// gives you the fonts and black/white
Gcm * initalize_font_gcm ( Widget dialog, const char * program_name, 
                                      PICKER_GCM_DEFAULTS *fontDefaults, 
                                      int numFontDefaults )  
{
    if ( dialog == NULL ) return NULL;
    if ( fontDefaults == NULL || numFontDefaults <=0) return NULL;
    if (XtDisplay(dialog) == NULL) return NULL;
    if (XtWindow(dialog) == 0) return NULL;
    
    Gcm * gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )
    {
        gcm->set_display(XtDisplay(dialog));
        gcm->set_screen ( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() ));    
    
////////////////////////////  F O N T S  /////////////////////////////////////////////////////////

        gcm->init_tool_fonts((char*)program_name); // automatically sets

        // indexing must be adjust b/c the typical fonts are the first 4
        for (int ff = 0; ff < numFontDefaults; ff++)
        {
            gcm->init_font( FONT2GCM(ff), gcm->get_display(), 
                         (char*)fontDefaults[ff].m_gcm_string, 
                         (char*)fontDefaults[ff].m_display_string, 
                         (char*)program_name );
        }      
////////////////////////////////  C O L O R S   //////////////////////////////////////////////////
        gcm->init_color( PICKER_CELL_READONLY, gcm->get_display(), gcm->get_cmap(),
                         "#B6AEA6", "cellReadOnly", (char*)program_name, GCM_BLACK );
        gcm->init_color( PICKER_HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#C0C0C0", "headingColor", (char*)program_name, GCM_BLACK );
                         
        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else  gcm->mono_init();

        gcm->init_gc ( -1, XtWindow(dialog), GCM_TEXT_FONT, 0 );   // init all GCs
        gcm->scan_Xdefaults ( (char*)program_name );
    }
    return gcm;
}     
    
// gives you the 4 typical tool fonts and the colors 
Gcm * initalize_color_gcm ( Widget dialog, const char * program_name, 
                            PICKER_GCM_DEFAULTS *colorDefaults, int numColorDefaults )  
{
    if ( dialog == NULL ) return NULL;
    if ( colorDefaults == NULL || numColorDefaults <=0) return NULL;
    if (XtDisplay(dialog) == NULL) return NULL;
    if (XtWindow(dialog) == 0) return NULL;
    
    Gcm * gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )
    {
        gcm->set_display(XtDisplay(dialog));
        gcm->set_screen ( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() )); 

////////////////////////////  F O N T S  /////////////////////////////////////////////////////////

        gcm->init_tool_fonts((char*)program_name); // automatically sets the first 4
    
////////////////////////////////  C O L O R S   //////////////////////////////////////////////////

        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else  gcm->mono_init();

        gcm->init_color( PICKER_CELL_READONLY, gcm->get_display(), gcm->get_cmap(),
                         "#B6AEA6", "cellReadOnly", (char*)program_name, GCM_BLACK );
        gcm->init_color( PICKER_HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#C0C0C0", "headingColor", (char*)program_name, GCM_BLACK );

        for (int cc = 0; cc < numColorDefaults; cc++)
        {
            // indexing must be adjust b/c white/black are 0/1 respectively
            gcm->init_color( COLOR2GCM(cc), gcm->get_display(), gcm->get_cmap(),
                         (char*)colorDefaults[cc].m_gcm_string, 
                         (char*)colorDefaults[cc].m_display_string, 
                         (char*)program_name, GCM_BLACK );
        }

        gcm->init_gc ( -1, XtWindow(dialog), GCM_TEXT_FONT, 0 );   // init all GCs
        gcm->scan_Xdefaults ( (char*)program_name );
    }
    return gcm;
} 
                 
ListSheet::~ListSheet()
{
    if (m_defaults)
    {
        for (int ii = 0; ii < m_num_defaults; ii++)
        {
            if (m_defaults[ii].m_gcm_string)
            {
                delete [] m_defaults[ii].m_gcm_string;
                m_defaults[ii].m_gcm_string = NULL;
            }
            if (m_defaults[ii].m_display_string)
            {
                delete [] m_defaults[ii].m_display_string;
                m_defaults[ii].m_display_string = NULL;
            }
        }
        delete [] m_defaults;
        m_defaults = NULL;
    }
}            

char *ListSheet::FetchCellText(int ss_row, int ss_col, Boolean , Boolean)
{
    if (ss_row -1 > m_num_defaults) return SHStrDup("");
    
    if (ss_row == 0)
    {
        if (ss_col == 0)
        {
            return SHStrDup("Index");
        }
        return SHStrDup("Value");
    }
    
    if (ss_col == 0)
    {
        char buff[64];
        sprintf(buff, "%d", ss_row);
        return SHStrDup(buff);
    }
    
    return SHStrDup(m_defaults[ss_row - 1].m_gcm_string);        
}
/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
static void resize_handler ( Widget , XtPointer data , XEvent *event) 
{
    switch( event->type ) {
        case ConfigureNotify : 
            {
                Dimension height = 0;
                //Widget main_area = XmSelectionBoxGetChild(box, XmDIALOG_WORK_AREA);
                Widget boxForm = (Widget)data;
                
                if (boxForm) {
                    XtVaGetValues(boxForm, XmNheight, &height, NULL);
                    // magic number BUTTON_AREA_HEIGHT represents the area that the buttons
                    // use of the entire selection box.
                   // fprintf(stderr, "resize_handler eHeight(%d) currentHeight(%d)\n",
                   //     event->xconfigure.height, height);
                        
                    height = ((event->xconfigure.height - BUTTON_AREA_HEIGHT) > 0) 
                                ? event->xconfigure.height - BUTTON_AREA_HEIGHT
                                : height;
                                
                    // fprintf(stderr, "resize_handler settingHeight(%d)\n", height);                                                   
                    XtVaSetValues(boxForm, XmNheight, height, NULL);
                }
            }
            break;
        default:
            break;
    }
}

ColorListSheet::ColorListSheet( Widget sheet, BasePicker *baseDlog, Gcm * parent_gcm,
                PICKER_GCM_DEFAULTS *defaults, int num_defaults )
: ListSheet(sheet, baseDlog, parent_gcm, defaults, num_defaults)
{
}
    
void ColorListSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
    if (ss_row == 0)
    {
        style->setFlags(SH_TRACK_SELECTION |SH_COL_HEADING_BEHAVIOR |SH_HEADING_SHADOWS);        
        style->changeBackground(_gcm->get_color(PICKER_HEADING_COLOR));
    }
    else
    {
        if (ss_col == LIST_INDEX_COL)
        {
            style->changeDisplayMode(SH_MIXED_MODE);
            style->changeTextLocation(25, 0,0,0);
        }
        else
        {
            style->setFlags(SH_NO_TEXT_EDIT);            
            style->changeBackground(_gcm->get_color(COLOR2GCM(ss_row-1)));
        }
    }
}

void ColorListSheet::DrawCell(int ss_row, int ss_col)
{
    if (ss_col != LIST_INDEX_COL) return;
    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, False); 
    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
    if (!GetCellClipping(ss_row, ss_col, left, top, right, bottom)) return;
    
    Pixel bg,ctlTop,ctlBottom;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg, 
                    spreadsheetNcontrolTopShadowColor, &ctlTop,
                    spreadsheetNcontrolBottomShadowColor, &ctlBottom,                  
                    NULL);    
   
    // erase what's there
    XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter ); 
    XSetForeground(display, gc, bg);
    XFillRectangle(display, window, gc, left, top, (right-left), (bottom-top));

    // we add an extra 1 here b/c the ss_row and the gcm color index are not
    // both the same indexing
    int selected = _parent->GetSelected()+1;

    Boolean is_set = selected == ss_row;
    int start = 35;
    int end = 170; 
    int radius = 7;
    
    // Drawing circles means to start at the top left corner.
    // so that we can be at the middle vertically, find the middle point
    // of the cell and then put the subtract radius of the circle so that
    // the middle of our circle will be at the middle of the cell.
    int adjusted_top = top + (bottom-top)/2 - radius;
    adjusted_top = adjusted_top < top ? top : adjusted_top;
        
     if (is_set)
     {
        XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);
        
        XSetForeground (display, gc, ctlTop ); // draw the full bottom
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 , 
                    adjusted_top,  radius*2, radius*2,  0, 360 * 64 );
        
        XSetForeground (display, gc, ctlBottom ); // draw the upper hilite
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 , 
                    adjusted_top,  radius*2, radius*2, start* 64, end * 64 );
        
        XSetForeground (display, gc, bg ); // draw the inner portion
        XFillArc ( display, window, gc,  left + (right-left)/2 - 7, 
                    adjusted_top+1,  11, 11,  0, 360 * 64 );
   
        XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) ); // draw dot
        XFillArc ( display, window, gc,  left + (right-left)/2-5, 
                    adjusted_top+3,  8, 8,  0, 360 * 64 );
    }
    else 
    {
        XSetLineAttributes( display, gc, 3, LineSolid, CapButt, JoinMiter);
        XSetForeground (display, gc, ctlBottom ); // draw color
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8 , 
                    adjusted_top, radius*2, radius*2,  0, 360 * 64 );
        
        XSetForeground (display, gc, ctlTop ); // draw outline             
        XFillArc ( display, window, gc,  left + (right-left)/2 - 8, 
                adjusted_top,  radius*2, radius*2, start* 64, end * 64 );
        
        XSetForeground (display, gc, bg ); // draw outline
        XFillArc ( display, window, gc,  left + (right-left)/2 - 7, 
                adjusted_top+1,  11, 11,  0, 360 * 64 );
    }
}



FontListSheet::FontListSheet( Widget sheet, BasePicker*baseDlog, Gcm * parent_gcm,
                    PICKER_GCM_DEFAULTS *defaults, int num_defaults )
: ListSheet(sheet, baseDlog, parent_gcm, defaults, num_defaults)
{
}
    
void FontListSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
    if (ss_row == 0)
    {
        style->setFlags(SH_TRACK_SELECTION |SH_COL_HEADING_BEHAVIOR |SH_HEADING_SHADOWS);        
        style->changeBackground(_gcm->get_color(PICKER_HEADING_COLOR));
    }
    else
    {
        if (ss_col == LIST_INDEX_COL)
        {
            style->changeBackground(_gcm->get_color(PICKER_HEADING_COLOR));
            style->setFlags(SH_TRACK_SELECTION |SH_ROW_HEADING_BEHAVIOR | SH_NO_TEXT_EDIT);
        }
        else
        {
            style->setFlags(SH_NO_TEXT_EDIT);            
        }
    }
}

    
BorderSheet::BorderSheet(Widget sheet, BorderPicker*baseDlog)
: _parent(baseDlog)
{
    SetDimensions(4,4);
    SetRowHeading( SH_NO_HEADING );
    SetColHeading( SH_NO_HEADING );    

    XtVaSetValues( sheet,  spreadsheetNinterface, this,
 //                  spreadsheetNplainFont, g_color_gcm->get_font (GCM_CELL_FONT),
 //                  spreadsheetNheadingFont, g_color_gcm->get_font (GCM_CELL_FONT),
 //                  spreadsheetNboldHeadingFont, g_color_gcm->get_font (GCM_CELL_FONT),
                   NULL);
    
   SetColMinWidth(BORDER_COL_WIDTH, True, 0, INT_MAX, False); 
   SetRowHeight(BORDER_COL_HEIGHT, True, 0, INT_MAX, False);
}

BorderSheet::~BorderSheet()
{
}

#define BORDER2BITS(r, c) (( r*4 ) + c)

void BorderSheet::FetchCellStyle( int, int, SHStyleData *style)
{
    if ( style )
    {
        style->baseStyle = SH_STY_GRAPHIC; // start by setting the default style
    }
}
char *BorderSheet::FetchCellText(int, int, Boolean, Boolean)
{
    return SHStrDup("");
}
void BorderSheet::DrawCell(int ss_row, int ss_col)
{
    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 
    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
    if (!GetCellClipping(ss_row, ss_col, left, top, right, bottom)) return;

    XSetForeground(display, gc, WhitePixelOfScreen(DefaultScreenOfDisplay(display)));
    XFillRectangle(display, window, gc, left, top, (right-left), (bottom-top));

    if (ss_row == 0 && ss_col == 0)
    {
         XSetForeground(display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)));
         XDrawString(display, window, gc, left+2, top + (bottom-top) - 1, "None", strlen("None"));          
    }
    else
    {
        XSetForeground(display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)));
        XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );  
        
        if (BORDER2BITS(ss_row, ss_col) & LEFT_BORDER_BIT)
        {
            XDrawLine ( display, window, gc, left+4, top+4, left+4, bottom-4 ); 
        }
        if (BORDER2BITS(ss_row, ss_col) & TOP_BORDER_BIT)
        {
            XDrawLine ( display, window, gc, left+4, top+4, right-4, top+4 ); 
        }            
        if (BORDER2BITS(ss_row, ss_col) & RIGHT_BORDER_BIT)
        {
            XDrawLine ( display, window, gc, right-4, top+4, right-4, bottom-4 ); 
        }       
        if (BORDER2BITS(ss_row, ss_col) & BOTTOM_BORDER_BIT)
        {
            XDrawLine ( display, window, gc, left+4, bottom-4, right-4, bottom-4 ); 
        }  
    }   
}



void BasePicker::SetSelected(const char * str)
{

    if(str && *str != '\0')
    {
        int index = atoi(str);
        SetSelected(index);
    }
}

/// Set sets the attached sheet's EntryCell to this value
void BasePicker::Set()
{
    if(m_attached_sheet)
    {
        m_attached_sheet->Set(m_selected);
    }
}

// this is the static callback used to connect the OK and Apply buttons to
// the picker
void BasePicker::OkCallback(Widget , XtPointer call_data, XtPointer)
{
    BasePicker *picker = (BasePicker*)call_data;
    if(picker)
    {
        picker->Set();
    }
}
// Creates the specified dialog. The dialog box is returned.
// but is left unmanaged for further processing is desired.
Widget BasePicker::createDialog( Widget parent, const char * title, const char * name,
                                     int dlog_height, int dlog_width)                               
{
    Arg args[52];
    Cardinal ac = 0;    
    Widget boxDlog = NULL;
    
    ac = 0;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; 
    XtSetArg(args[ac], XmNnoResize, False); ac++;            
    XtSetArg( args[ac], XmNtitle, title); ac++;
    XtSetArg( args[ac], XmNminHeight, dlog_height); ac++;    
    XtSetArg( args[ac], XmNheight, dlog_height); ac++;    
    XtSetArg( args[ac], XmNwidth, dlog_width); ac++;
    Widget dlogShell = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args,  ac);
    
    ac = 0;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL); ac++;    
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM   
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    XtSetArg(args[ac], XmNminimizeButtons, True);        
    XtSetArg( args[ac], XmNminHeight, dlog_height-BUTTON_AREA_HEIGHT); ac++;         
    XtSetArg( args[ac], XmNheight, dlog_height-BUTTON_AREA_HEIGHT); ac++;    
    XtSetArg( args[ac], XmNwidth, dlog_width); ac++;    
    boxDlog = XmCreateSelectionBox(dlogShell, (char*)name, args, ac);

    if (boxDlog)
    {
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_SELECTION_LABEL)); 
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_TEXT)); 
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_TEXT));
        XtManageChild  ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_APPLY_BUTTON ));

        XtAddCallback(boxDlog, XmNapplyCallback, OkCallback, this);
        XtAddCallback(boxDlog, XmNokCallback, OkCallback, this);
    }
    
    return boxDlog;
}

BasePicker::BasePicker(Widget parent, const char * title, const char * name,
                                     int dlog_height, int dlog_width )
: _parent(parent), m_dlog(NULL), m_hscrollBar(NULL), m_vscrollBar(NULL),  m_attached_sheet(NULL)                                   
{
    if (_parent)
    {
        m_dlog = createDialog(_parent, title, name, dlog_height, dlog_width);
    }
}
BasePicker::~BasePicker()
{
}
Boolean BasePicker::IsVisible()
{
    return m_dlog && XtIsManaged(m_dlog);
}
void BasePicker::Show(FormatCellSheet * sheet, int selected_index)
{
    if (m_dlog)
    {
        XtManageChild(m_dlog);
        SetSelected(selected_index);
        m_attached_sheet = sheet;
    }
}
void BasePicker::Hide()
{
    if (m_dlog)
    {
        XtUnmanageChild(m_dlog);
    }    
}
/**
 * ColorPicker is a class used to model our Property Dialog
 */
Widget  ColorPicker::createBoxContent()
{
    Arg args[52];
    Cardinal ac = 0; 
    Widget colorSheetWid = NULL;
    
    if (m_dlog)
    {
        // this is the whole page
        Widget boxForm = XtVaCreateManagedWidget( "ColorPickerForm", xmFormWidgetClass, m_dlog,
                                               XmNheight, COLOR_DLOG_HEIGHT-BUTTON_AREA_HEIGHT,
                                               XmNwidth, COLOR_DLOG_WIDTH,
                                               XmNresizePolicy, XmRESIZE_ANY,
                                               XmNallowResize, True, XmNresizeHeight,
                                               True, XmNresizable, False, NULL );
        ac = 0;
        XtSetArg(args[ac], XmNwidth, COLOR_DLOG_WIDTH); ac++;
        XtSetArg(args[ac], XmNheight, COLOR_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++; 
        colorSheetWid = XtCreateManagedWidget("colorSheetWid",spreadsheetWidgetClass,
                                                    boxForm,args, ac);
    }
    return colorSheetWid;                                                     
}


Widget  BasePicker::makeBoxList(const char * box_name)
{
    Arg args[52];
    Cardinal ac = 0; 
    Widget listSheetWid = NULL;
    
    if (m_dlog)
    {
        ac = 0;
        XtSetArg(args[ac], XmNwidth, LIST_DLOG_WIDTH); ac++;
        XtSetArg(args[ac], XmNheight, LIST_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
        XtSetArg(args[ac], XmNallowResize, True); ac++;
        XtSetArg(args[ac], XmNresizeHeight, True); ac++;
        XtSetArg(args[ac], XmNresizable, True); ac++; 
                                                          
        Widget boxForm = XmCreateScrolledWindow(m_dlog, (char*)box_name, args, ac);
        XtManageChild(boxForm);

        // heres the final bit of magic, add the resize handler so that when the 
        // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
        XtAddEventHandler ( m_dlog, StructureNotifyMask, False, 
                      (XtEventHandler)resize_handler, (XtPointer)boxForm ); 
                          
        ac = 0;
        m_vscrollBar = XmCreateScrollBar(boxForm, (char*)"vscrollBar", args, ac);
        XtManageChild(m_vscrollBar);
    
        ac = 0;
        XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
        m_hscrollBar = XmCreateScrollBar(boxForm, (char*)"hscrollBar",args, ac);
        XtManageChild(m_hscrollBar);                                                  

        ac = 0;
        XtSetArg(args[ac], XmNverticalScrollBar, m_vscrollBar); ac++;
        XtSetArg(args[ac], XmNhorizontalScrollBar, m_hscrollBar); ac++;
        XtSetValues(boxForm, args, ac);
                                                      
        ac = 0;
        XtSetArg(args[ac], XmNwidth, LIST_DLOG_WIDTH); ac++;
        XtSetArg(args[ac], XmNheight, LIST_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++; 
        listSheetWid = XtCreateManagedWidget("listSheetWid",spreadsheetWidgetClass,
                                              boxForm,args, ac);
    }
    return listSheetWid;                                                     
}
  
ColorPicker::ColorPicker(Widget parent, const char * name, PICKER_GCM_DEFAULTS * color_defaults, int num_defaults )
: BasePicker(parent, "Color...", name, LIST_DLOG_HEIGHT, LIST_DLOG_WIDTH),
m_color_sheet(NULL), m_gcm(NULL)
{
    if (_parent && m_dlog)
    {
        Widget colorSheetWid = makeBoxList("ColorListBox");
     //   Widget colorSheetWid = createBoxContent();
        
        m_gcm = initalize_color_gcm ( _parent, name, color_defaults, num_defaults);

        m_color_sheet = new ColorListSheet(colorSheetWid, this, m_gcm, color_defaults,num_defaults);
    }
}

ColorPicker::~ColorPicker()
{
    if (m_color_sheet)
    {
        delete m_color_sheet;
        m_color_sheet = NULL;
    }
}

FontPicker::FontPicker(Widget parent, const char * name )
: BasePicker(parent, "Font...", name, LIST_DLOG_HEIGHT, LIST_DLOG_WIDTH),
m_font_sheet(NULL), m_gcm(NULL)
{
    if (_parent && m_dlog)
    {
        Widget fontSheetWid = makeBoxList("FontListBox");
     //   Widget colorSheetWid = createBoxContent();
        
        m_gcm = initalize_font_gcm ( _parent, name, FontDefaults, 
                                      sizeof(FontDefaults)/sizeof(PICKER_GCM_DEFAULTS));

        m_font_sheet = new FontListSheet(fontSheetWid, this, m_gcm, FontDefaults, 
                                    sizeof(FontDefaults)/sizeof(PICKER_GCM_DEFAULTS));
    }
}

FontPicker::~FontPicker()
{
    if (m_font_sheet)
    {
        delete m_font_sheet;
        m_font_sheet = NULL;
    }
}

/**
 * BorderPicker is a class used to model our Property Dialog
 */   
Widget  BorderPicker::createBoxContent()
{
    Arg args[52];
    Cardinal ac = 0; 
    Widget borderSheetWid = NULL;
    
    if (m_dlog)
    {
        // this is the whole page
        Widget boxForm = XtVaCreateManagedWidget( "BorderPickerForm", xmFormWidgetClass, m_dlog,
                                               XmNheight, BORDER_DLOG_HEIGHT-BUTTON_AREA_HEIGHT,
                                               XmNwidth, BORDER_DLOG_WIDTH,
                                               XmNresizePolicy, XmRESIZE_ANY,
                                               XmNallowResize, True, XmNresizeHeight,
                                               True, XmNresizable, False, NULL );
        ac = 0;
        XtSetArg(args[ac], XmNwidth, BORDER_DLOG_WIDTH); ac++;
        XtSetArg(args[ac], XmNheight, BORDER_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++; 
        borderSheetWid = XtCreateManagedWidget("borderSheetWid",spreadsheetWidgetClass,
                                                    boxForm,args, ac);
    }
    return borderSheetWid;                                                
}
  
BorderPicker::BorderPicker(Widget parent, const char * name )
: BasePicker(parent, "Border...", name, BORDER_DLOG_HEIGHT, BORDER_DLOG_WIDTH),m_border_sheet(NULL)
{
    if (_parent && m_dlog)
    {
        Widget borderSheetWid = createBoxContent();
        m_border_sheet = new BorderSheet(borderSheetWid, this);
    }
}

BorderPicker::~BorderPicker()
{
    if (m_border_sheet)
    {
        delete m_border_sheet;
        m_border_sheet = NULL;
    }
}

