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

#ifndef FORMAT_DIALOG_HXX
#include <FormatCellDialog.hxx>
#endif

#ifdef DO_SAUILIB
#include <SaUi_Utility.hxx>
#endif
// X Includes
#include <Xm/Xm.h>
#include <Xm/DialogS.h>
#include <Xm/SelectioB.h>       
#include <Xm/Text.h>
#include <Xm/Frame.h>
#include <Xm/Label.h>



static Gcm* g_format_gcm = NULL;

const char * FORMAT_HEADER_STRINGS[] ={"Property", "Value"};
const char * FORMAT_TAB_STRINGS[] = {"Number", "Border", "Font", "Background", "Alignment"};
const char * FORMAT_VERT_ALIGN_STRINGS[] = {"Center", "Top", "Bottom"};
const char * FORMAT_HORIZ_ALIGN_STRINGS[] = {"Left", "Center", "Right"};

const char * FORMAT_FONT_STRINGS[] =
{ "-misc-fixed-bold-r-normal--13-100-100-100-c-70-iso8859-1",
  "-mnkaname-fixed-bold-r-normal--12-110-75-75-p-120-jisx0208.1983-0", 
  "-sony-fixed-medium-r-normal--0-0-100-100-c-0-iso8859-1", 
  "-adobe-helvetica-bold-o-normal--12-120-75-75-p-69-iso10646-1",
  "-adobe-courier-bold-o-normal--11-80-100-100-m-60-iso10646-1",
  "-adobe-new century schoolbook-medium-i-normal--18-180-75-75-p-104-iso8859-9",
  "6x10"};

static PICKER_GCM_DEFAULTS ColorDefaults[] =
{
    {"#0000EE", "cellFormatColor0"},
    {"#EE0000", "cellFormatColor1"},
    {"#00EE00", "cellFormatColor2"},
    {"#EEEE00", "cellFormatColor3"},
    {"#EE00EE", "cellFormatColor4"},
    {"#0000BB", "cellFormatColor5"},
    {"#BB0000", "cellFormatColor6"},
    {"#00BB00", "cellFormatColor7"},
    {"#BBBBBB", "cellFormatColor8"},
    {"#EE00BB", "cellFormatColor9"},
    {"#EEEEEE", "cellFormatColor10"}
};

Gcm * initalize_format_gcm ( Widget dialog, const char * program_name )  
{
    if ( dialog == NULL ) return NULL;
    Gcm * gcm = new Gcm;   // make a Graphics Context Manager
    if ( gcm )
    {
        gcm->set_display(XtDisplay(dialog));
        gcm->set_screen ( DefaultScreen( gcm->get_display() ));
        gcm->set_planes( XDisplayPlanes ( gcm->get_display(), gcm->get_screen() ));
        gcm->set_cmap( DefaultColormap( gcm->get_display(), gcm->get_screen() )); 

////////////////////////////  F O N T S  /////////////////////////////////////////////////////////

        gcm->init_tool_fonts((char*)program_name);

////////////////////////////////  C O L O R S   //////////////////////////////////////////////////
        if ( gcm->get_planes() > 1 ) gcm->color_init(); // color initialization
        else  gcm->mono_init();
        int numColorDefaults = sizeof(ColorDefaults)/sizeof(PICKER_GCM_DEFAULTS);
        gcm->init_color( PICKER_CELL_READONLY, gcm->get_display(), gcm->get_cmap(),
                         "#B6AEA6", "cellReadOnly", (char*)program_name, GCM_BLACK );
        gcm->init_color( PICKER_HEADING_COLOR, gcm->get_display(), gcm->get_cmap(),
                         "#C0C0C0", "headingColor", (char*)program_name, GCM_BLACK );

        for (int cc = 0; cc < numColorDefaults; cc++)
        {
            // indexing must be adjust b/c white/black are 0/1 respectively
            gcm->init_color( COLOR2GCM(cc), gcm->get_display(), gcm->get_cmap(),
                         (char*)ColorDefaults[cc].m_gcm_string, 
                         (char*)ColorDefaults[cc].m_display_string, 
                         (char*)program_name, GCM_BLACK );
        }

        gcm->init_gc ( -1, XtWindow(dialog), GCM_TEXT_FONT, 0 );   // init all GCs
        gcm->scan_Xdefaults ( (char*)program_name );
    }
    return gcm;
}

void CellPropertyList::PushList(CellPropertyRec* properties, int num)
{
    if (properties && num > 0)
    {
        int item = 0;
        for (int prop = 0; prop < num; prop++)
        {
            if (SetProperty(&properties[prop], item))
            {
                item++;
            }
        } 
    }                               
}

CellPropertyList::CellPropertyList(FORMAT_PAGE pg)
: m_page(pg)
{
    // since we won't be growing this very wide, then keep the
    // increment small... see if this works ok
    set_grow_size(PTR_BASE_GROW);
}

int CellPropertyList::NumProperties()
{
     return get_non_null();
}

Boolean CellPropertyList::SetProperty(const char * value_string, int item)
{
    Boolean success = False;
    CellPropertyRec*  it = GetProperty(item);
    if(it && value_string && *value_string != '\0')
    {
        if (it->m_value_string)
        {
            delete [] it->m_value_string;
            it->m_value_string = NULL;
        }
        it->m_value_string = SHStrDup(value_string); 
        success = True;
    }
    return success;
}


// If prop is real, then create the CellPropertyRec if it doesn't already
// exist. If CellPropertyRec exists, then set the cell into it. 
Boolean CellPropertyList::SetProperty(CellPropertyRec* prop, int item)
{
    Boolean success = False;
    if (prop && prop->m_page == m_page)
    {        
        CellPropertyRec*  it = GetProperty(item);
        if (it == NULL && prop)
        {
            it = new CellPropertyRec();
            it->m_base_style = prop->m_base_style;
            it->m_display_choices = prop->m_display_choices;
            it->m_editable = prop->m_editable;
            it->m_page = prop->m_page;
            if (it->m_property_name)
            {
                delete [] it->m_property_name;
                it->m_property_name = NULL;
            }
            it->m_property_name = SHStrDup(prop->m_property_name);    

            if (it->m_value_string)
            {
                delete [] it->m_value_string;
                it->m_value_string = NULL;
            }
            it->m_value_string = SHStrDup(prop->m_value_string);              
                   
            // create the new row/column here
            set_index( item, (void*)it );
            calculate_internals();
            success = True;               
        }
        // now set the cell into the item
        else if (it)
        {
            if (prop)
            {  
                it->m_base_style = prop->m_base_style;
                it->m_display_choices = prop->m_display_choices;
                it->m_editable = prop->m_editable;
                it->m_page = prop->m_page;
                if (it->m_property_name)
                {
                    delete [] it->m_property_name;
                    it->m_property_name = NULL;
                }
                it->m_property_name = SHStrDup(prop->m_property_name);
                
                if (it->m_value_string)
                {
                    delete [] it->m_value_string;
                    it->m_value_string = NULL;
                }
                it->m_value_string = SHStrDup(prop->m_value_string); 
            }
            else 
            {
                dealloc_prop( item );
            }
            
            calculate_internals();
            success = True;     
        }    
        // this leaves trying to null out a non-existent property
        // as a failure
    }  
    return success;
}
// wrapper for the pointer_base get_index for maintainability
CellPropertyRec * CellPropertyList::GetProperty(int item)
{
    return (CellPropertyRec*)get_index(item);
}

CellPropertyList::~CellPropertyList()
{
    Zap();
}
void CellPropertyList::dealloc_prop( int item )
{
    CellPropertyRec * prop = GetProperty(item);
    if ( prop )
    {
        if (prop->m_property_name)
        {
            delete [] prop->m_property_name;
            prop->m_property_name = NULL;
        }
        if (prop->m_value_string)
        {
            delete [] prop->m_value_string;
            prop->m_value_string = NULL;
        }        

        delete prop;
        clear_index(item);
    }
    // you might want to call calculate_internals();
}
void CellPropertyList::Zap()
{
    int last = get_array_length();
    for ( int ii = 0; ii < last; ii++ )
    {
        dealloc_prop(ii);
    }
    calculate_internals();
}

/**
*CellPropertyCache - constructor creates a CellPropertyList for
*each format page. The list of property records provided to the
*constructor is pushed in these new CellPropertyLists which pick
*out the ones that belong to its page
*
**/
CellPropertyCache::CellPropertyCache(CellPropertyRec* properties, int num)
{
    for (int pg = 0; pg < FORMAT_MAX_PAGE; pg++)
    {
        m_properties[pg] = new CellPropertyList((FORMAT_PAGE)pg);
        m_properties[pg]->PushList(properties, num);
    }
}

CellPropertyCache::~CellPropertyCache()
{
    for (int pg = 0; pg < FORMAT_MAX_PAGE; pg++)
    {
        if (m_properties[pg])
        {
            delete m_properties[pg];
            m_properties[pg] = NULL;
        }
    }  
    
    // m_properties[] is not allocated don't delete it
}

CellPropertyList * CellPropertyCache::GetProperties(FORMAT_PAGE page)
{
    if (page >= 0 && page < FORMAT_MAX_PAGE)
    {
        return m_properties[(int)page];
    }
    return NULL;
}
Boolean FormatCellSheet::SetProperty(const char * value_string, int ss_row)
{
    CellPropertyList * prop_list = NULL;
    CellPropertyCache * prop_cache = _parent->getProperties();
    if (prop_cache)
    {
        prop_list = prop_cache->GetProperties(m_page);
    }
    if (prop_list)
    {
        int item = SSToProperty(ss_row);
        return prop_list->SetProperty(value_string, item);
    }
    return False;
}


const char * FormatCellSheet::GetPropertyName(int item)
{
    CellPropertyRec * prop = GetProperty(item);
    if (prop)
    {
        return prop->m_property_name;
    }
    return NULL;
}

CellPropertyRec * FormatCellSheet::GetProperty(int ss_row)
{
    CellPropertyList * prop_list = NULL;
    CellPropertyCache * prop_cache = _parent->getProperties();
    if (prop_cache)
    {
        prop_list = prop_cache->GetProperties(m_page);
    }
    if (prop_list)
    {
        int item = SSToProperty(ss_row);
        return prop_list->GetProperty(item);
    }
    return NULL;
}
FormatCellSheet::FormatCellSheet( Widget sheet, FORMAT_PAGE page_num, FormatCellDialog* formatCellDlog) 
: m_page(page_num), _parent(formatCellDlog), m_bpicker(NULL), m_cpicker(NULL), m_num_columns(2)
{
    m_cacheTable = new CacheTable(ROW_ORIENTATION);
    
    int numProperties = 2;
    CellPropertyList* propList = _parent->GetProperties(m_page);
    if (propList)
    {
        numProperties = propList->NumProperties();
    }
    SetDimensions(numProperties +1, m_num_columns);
    
    SetRowHeading( SH_NO_HEADING );
    SetColHeading( SH_NO_HEADING );    

    XtVaSetValues( sheet,  spreadsheetNinterface, this,
                   spreadsheetNplainFont, g_format_gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNheadingFont, g_format_gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNboldHeadingFont, g_format_gcm->get_font (GCM_CELL_FONT),
                   NULL);
    
    XtAddEventHandler ( sheet, StructureNotifyMask, False, 
                        (XtEventHandler)format_structure_handler, (XtPointer)this ); 
                        
    adjustColumns(True);           
    DisableResizeDragging(); // we don't allow resizing the columns or rows
}

/*
 * FUNCTION:    format_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something that occurred to it
 */
void FormatCellSheet::format_structure_handler( Widget, XtPointer data, XEvent *event)
{
    FormatCellSheet *sheet = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            sheet = (FormatCellSheet*)data;
            if ( sheet )
            {
                sheet->adjustColumns(False);
            }
            break;
        default:
            break;
    }
}
Boolean FormatCellSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;
    
    // only the first row contains overlaps
    if ( m_num_columns != MIN_PROPERTY_COLS && ss_row == PROPERTY_HEADING_ROW )
    {
        if (ss_col == PROPERTY_VALUE_COL)
        {
            toRow = ss_row;
            toCol = PROPERTY_PICKER_COL;
        }
        else if (ss_col == PROPERTY_PICKER_COL)
        {
            hideit = True;
            obscuringRow = ss_row;
            obscuringCol = PROPERTY_VALUE_COL;
        }
    }
    return hideit;
}

void FormatCellSheet::adjustColumns(Boolean suppressRedraw)
{
    int picker_space = 0; // for sheets with pickers
    
    // how many columns
    int num_ss_cols = NCols();
    if (num_ss_cols != m_num_columns) { return; }
    
    // what should the column sizes be?
    int *minWidths = new int [num_ss_cols];

    // column == 0 is the property name and column == 1 is the property value 
    // column == 2 is the optional picker column
    for (int witer = 0; witer < num_ss_cols; witer++)
    {
        minWidths[witer] = DEFAULT_PROPERTY_COL_WIDTH;
    }
    
    if ( m_num_columns > MIN_PROPERTY_COLS)
    {
        picker_space = PICKER_COL_WIDTH;
        minWidths[PROPERTY_VALUE_COL] = picker_space;
    }
    
    Dimension width = 0;
    XtVaGetValues(GetWidget(), XmNwidth, &width, NULL);    

    // widget width minus the picker_space if there is one since there are enough 
    // columns for the border to make a differece, subtract them too
    // and finally, subtract the end borders
    // only the PROPERTY_VALUE_COL will have variable width
    int available_width = (int)width - DEFAULT_PROPERTY_COL_WIDTH - picker_space - 
                            (3*num_ss_cols) -3 - 10; 

    minWidths[PROPERTY_VALUE_COL] = available_width < PICKER_COL_WIDTH ? PICKER_COL_WIDTH : available_width;

    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw);
    delete [] minWidths;
    minWidths = NULL;
}

CacheCell * propertyBuilder(AttributeArray * attrArray)
{
    PropertyCacheCell * cell = NULL;
    int builder_id = -1;
    int cell_id = -1;
    if (attrArray && attrArray->GetIntAttribute(ATTR_BUILDER_ID, &builder_id)
        && attrArray->GetIntAttribute(ATTR_CACHE_CELL, &cell_id))
    {        
        if (builder_id == PROPERTY_BUILDER && cell_id == PROPERTY_CELL)
        {
            cell = new PropertyCacheCell(attrArray);            
        }
    }
    return (CacheCell*)cell;
}

PropertyCacheCell::PropertyCacheCell(AttributeArray* attrArray)
: CacheCell(attrArray), m_display_choices(FORMAT_DISPLAY_NONE)
{
    m_cell_type = PROPERTY_CELL;
    if (attrArray)
    {
        if (attrArray->GetIntAttribute(PROPERTY_ATTR_CHOICE, (int*)&m_display_choices))
        {
            switch (m_display_choices)
            {
                case FORMAT_DISPLAY_VERT:    // combo 
                    m_style->changeChoiceList(FORMAT_VERT_ALIGN_STRINGS, sizeof(FORMAT_VERT_ALIGN_STRINGS)/sizeof(char*));
                    break;                 
                case FORMAT_DISPLAY_HORIZ:   // combo
                    m_style->changeChoiceList(FORMAT_HORIZ_ALIGN_STRINGS, sizeof(FORMAT_HORIZ_ALIGN_STRINGS)/sizeof(char*));
                    break;            
                case FORMAT_DISPLAY_COLOR:   // mixed cell pushbutton
                case FORMAT_DISPLAY_FONT:    // mixed cell pushbutton
                case FORMAT_DISPLAY_BORDER:   // mixed cell pushbutton
                default:
                break;
            }
        }
    }
}
PropertyCacheCell::~PropertyCacheCell()
{
    zap();
}   
void  PropertyCacheCell::zap()
{
    zap_cache_cell();
}
 void  PropertyCacheCell::zap_cache_cell()
{
    CacheCell::zap_cache_cell();
}
// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular.
void FormatCellSheet::makeCell(int ss_row, int ss_col)
{
    int width = 0, height=0;
    
    if ( m_cacheTable )
    {
        CACHE_BUILDER_FUNC func_array[] = {&CacheCellBuilder::metaBuilder, 
                                            &propertyBuilder};
        CacheCellBuilder builder(2, func_array);        
        
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

        if (ss_row == PROPERTY_HEADING_ROW)
        {
            // this is a heading cell
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(FORMAT_HEADER_STRINGS[ss_col])));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(FORMAT_HEADER_STRINGS[ss_col])));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION
                                                                |SH_COL_HEADING_BEHAVIOR
                                                                |SH_HEADING_SHADOWS));  
                                                                                                         
            Pixel bg = g_format_gcm->get_color(DLOG_HEADING_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg)); 
        }
        else 
        {
            if (ss_col == PROPERTY_NAME_COL)
            {
                // this is a property name cell
                const char * propName = GetPropertyName(ss_row);
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(propName)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(propName)));
                
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT)); 
                                            
                Pixel bg = g_format_gcm->get_color(DLOG_CELL_READONLY);
                builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));             
            }
            else if (ss_col == PROPERTY_VALUE_COL)
            {
                // change to the property builder so we can pick up our custom
                // attributes
                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(PROPERTY_BUILDER));
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(PROPERTY_CELL));  
        
                // this is a value cell 
                CellPropertyRec * prop = GetProperty(ss_row);
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(prop->m_base_style)); 
                builder.SetAttribute(PROPERTY_ATTR_CHOICE,new IntAData(prop->m_display_choices)); 
                const char * valueString = prop->m_value_string;
                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(valueString)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(valueString)));  

                // if we are one of the button type cells, then leave room for the
                // button
                if (prop->m_display_choices == FORMAT_DISPLAY_COLOR
                    || prop->m_display_choices == FORMAT_DISPLAY_BORDER
                    || prop->m_display_choices == FORMAT_DISPLAY_FONT)
                {
                    int * rect = new int[4];
                    rect[0] = CELL_ICON_WIDTH+5; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                                                                        
                    builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect)); 
                }
            }
        }
            
        CacheCell * cell = builder.MakeCacheCell();
        if ( cell )
        {
             m_cacheTable->SetCell(cell, ss_row, ss_col);
        }        
    } 
    adjustColumns(True);
}

void FormatCellSheet::Set(int selection)
{
    int ss_row = 0, ss_col = 0;
    if(EntryCell(ss_row, ss_col))
    {
        char str[32];
        sprintf(str, "%d", selection+1);
        SetCellText(ss_row, ss_col, str);
    }
}

Boolean FormatCellSheet::MouseEvent (int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type )  {

        case ButtonPress:
            if (event->xbutton.button == 1)
            // && is_double_click(ss_row, ss_col, event->xbutton.time))
            {
                CacheCell * cell = m_cacheTable->GetCell(ss_row, ss_col);
                if (cell == NULL) return True;
    
                if (cell->FetchCellCacheType() == PROPERTY_CELL)
                {
                    PropertyCacheCell * pCell = (PropertyCacheCell*)cell;
                    FORMAT_DISPLAY_CHOICES which = pCell->FetchDisplayChoice();
                    switch(which)
                    {
                        case FORMAT_DISPLAY_COLOR:
                             {
                                 int cc = 1;
                                  const char * color_string = pCell->FetchCellDisplayStr();
                                  if (color_string && *color_string != '\0')
                                  {
                                      cc = atoi(color_string);
                                  }
                                  if (m_cpicker == NULL) 
                                  {
                                      m_cpicker = new ColorPicker(GetWidget(), "ColorPicker", ColorDefaults, 
                                           sizeof(ColorDefaults)/sizeof(PICKER_GCM_DEFAULTS) );
                                  }
                                  m_cpicker->Show(this, cc-1);   
                             }
                            break;
                        case FORMAT_DISPLAY_BORDER:                    
                            if (m_bpicker == NULL)
                            {
                                m_bpicker = new BorderPicker(GetWidget(), "BorderPicker" );
                            }
                            m_bpicker->Show(); 
                            break;
                       case FORMAT_DISPLAY_FONT:
                            if (m_fpicker == NULL)
                            {
                                m_fpicker = new FontPicker(GetWidget(), "FontPicker");
                            }
                            m_fpicker->Show();
                            break;
                    }  
                }
            }
            else if ( event->xbutton.button == 3 )
            {
              //  PostBGMenu(ss_row, ss_col, event );
            }
            break;
        default:
            break;
   }
  return True;
}

Boolean FormatCellSheet::StoreCellText(int ss_row, int ss_col, const char *str, Boolean, SHUndoEvent*)
{
    if(ss_col > 0 && ss_row > 0)
    {
        SetProperty(str, ss_row);
        m_cacheTable->Zap();
        RedrawAll();
    }
    return True;
}

void FormatCellSheet::DrawCell(int ss_row, int ss_col)
{    
    if (m_cacheTable == NULL) return;
    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 
    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellClipping(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_cacheTable->GetCell(ss_row, ss_col);
    if (cell == NULL) return;
    
    if (cell->FetchCellCacheType() == PROPERTY_CELL)
    {
        PropertyCacheCell * pCell = (PropertyCacheCell*)cell;
        FORMAT_DISPLAY_CHOICES which = pCell->FetchDisplayChoice();
        Pixel bg = 0;
        XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL); 
         
        switch(which)
        {
             case FORMAT_DISPLAY_COLOR:   // mixed cell pushbutton
                {
                    XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );
                    char * color_string = FetchCellText(ss_row, ss_col, False, False);
                    if (color_string && *color_string != '\0')
                    {
                        int cc = atoi(color_string);
                        Pixel color = g_format_gcm->get_color(UICOLOR2GCM(cc));
                        XSetForeground (display, gc, color ); 
                        XFillRectangle ( display, window, gc, left, top+1, CELL_ICON_WIDTH, (bottom-top)-1);
                        
                    }
                    if (color_string)
                    {
                        delete [] color_string;
                        color_string = NULL;
                    }
                                        
                    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );
                    XDrawLine ( display, window, gc, left, top+1, left+CELL_ICON_WIDTH, top+1);
                    XDrawLine ( display, window, gc, left, top+1, left, bottom-1);
                    XDrawLine ( display, window, gc, left, bottom-1, left+CELL_ICON_WIDTH, bottom-1);
                    XDrawLine ( display, window, gc, left+CELL_ICON_WIDTH, top+1, left+CELL_ICON_WIDTH, bottom-1);   
                }
               break;
                          
             case FORMAT_DISPLAY_BORDER:   // mixed cell pushbutton   
                {
                    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
                    XSetForeground (display, gc, WhitePixelOfScreen(DefaultScreenOfDisplay(display) )); 
                    XFillRectangle ( display, window, gc, left, top, CELL_ICON_WIDTH, (bottom-top)-1);
                                        
                    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );
                    XDrawLine ( display, window, gc, left, top+1, left+CELL_ICON_WIDTH, top+1);
                    XDrawLine ( display, window, gc, left, top+1, left, bottom-1);
                    XDrawLine ( display, window, gc, left, bottom-1, left+CELL_ICON_WIDTH, bottom-1);
                    XDrawLine ( display, window, gc, left+CELL_ICON_WIDTH, top+1, left+CELL_ICON_WIDTH, bottom-1);   

                    int half_width = CELL_ICON_WIDTH/2;
                    XSetLineAttributes ( display, gc, 2, LineSolid, CapProjecting, JoinMiter );
                    XDrawLine ( display, window, gc, left+half_width, top+3, left+half_width, bottom-3);                    
                    XDrawLine ( display, window, gc, left+half_width - 4, bottom-3, left+half_width + 4, bottom-3);
                    XDrawLine ( display, window, gc, left+half_width - 4, top+3, left +half_width + 4, top+3);                      
                }
                break;
        }
    }        
}

char *FormatCellSheet::FetchCellText(int ss_row, int ss_col, Boolean, Boolean )
{
    if (m_cacheTable)
    {
        CacheCell * cell = m_cacheTable->GetCell(ss_row, ss_col);
        if (cell == NULL)
        {
            // make cell here since we're doing lazy caching
            makeCell(ss_row, ss_col);
            
            // see if we can get it now
            cell = m_cacheTable->GetCell(ss_row, ss_col);
        }
        if (cell)
        {
            return SHStrDup(cell->FetchCellString(ev_ShowValue));
        }
    }
    return SHStrDup(NULL);
}


void FormatCellSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{   
    if ( style && m_cacheTable)
    {
        style->baseStyle = SH_STY_PLAIN; // start by setting the default style
        
        CacheCell * cell = m_cacheTable->GetCell(ss_row, ss_col);
        if (cell == NULL)
        {
            // make cell here since we're doing lazy caching
            makeCell(ss_row, ss_col);
            
            // see if we can get it now
            cell = m_cacheTable->GetCell(ss_row, ss_col);
        }
        if (cell)
        {
            const SHStyleData * cell_style = cell->FetchCellStyle();
            if (cell_style)
            {
                *style = *cell_style;     
            }
        }
    }
}

FormatCellSheet::~FormatCellSheet()
{
    if (m_cacheTable) delete m_cacheTable;
    m_cacheTable = NULL;
    
    if (m_cpicker) 
    {
        delete m_cpicker;
        m_cpicker=NULL;
    }
    if (m_bpicker)
    {
        delete m_bpicker;
        m_bpicker = NULL;
    }
}   

FormatCellPage::FormatCellPage(evm_tab_manager* tabManager, FORMAT_PAGE page_num, 
                                const char * tab_string, FormatCellDialog* formatCellDlog)
: _parent(formatCellDlog)                                
{
    Arg args[52];
    Cardinal ac = 0;
    
    if (tabManager && tab_string)
    {
        Widget manager = tabManager->get_manager();  // the widget that contains this assembly, use
                                                      // this widget to parent user tab children                                                                                                            
        // this is the whole page
        Widget page = XtVaCreateManagedWidget( tab_string, xmFormWidgetClass, manager,
                                               XmNheight, FORMAT_PAGE_HEIGHT,
                                               XmNresizePolicy, XmRESIZE_ANY,
                                               XmNallowResize, True, XmNresizeHeight,
                                               True, XmNresizable, True, NULL );
        ac = 0;
        XtSetArg(args[ac], XmNwidth, DEFAULT_PROPERTY_COL_WIDTH*2); ac++;
        XtSetArg(args[ac], XmNheight, FORMAT_PAGE_HEIGHT); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++; 
        Widget propSheetWid = XtCreateManagedWidget("propSheetWid",spreadsheetWidgetClass,
                                                    page,args, ac);

         // link up the spreadsheet with the scrollbars and text widget
        m_controller = new FormatCellSheet(propSheetWid, page_num, _parent);
                
        tabManager->insert_tab( page_num, tab_string, page ); // insert a new tab name, child   
    }       
}

FormatCellPage::~FormatCellPage()
{
}

/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
static void resize_handler ( Widget, XtPointer data , XEvent *event) 
{
    switch( event->type ) {
        case ConfigureNotify : 
            {
                Dimension height = 0;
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

FormatCellPage* FormatCellDialog::createPage(FORMAT_PAGE pg, const char* tab_string)
{
    FormatCellPage * fmt = NULL;
    
    if (getManager())
    {
        switch(pg)
        {
            case FORMAT_NUMBER_PAGE:
            case FORMAT_BORDER_PAGE:
            case FORMAT_FONT_PAGE:
            case FORMAT_BG_PAGE:
            case FORMAT_ALIGN_PAGE:
                fmt = new FormatCellPage(getManager(), pg, tab_string, this);
            break;
            default:
            break;
        }
    }
    return fmt;
}

void FormatCellDialog::createBoxContent()
{
    if (m_dlog && g_format_gcm)
    {
        Arg args[52];
        Cardinal ac = 0;

        // this is the main form which contains everything in the selection box
        Widget boxForm = XtVaCreateManagedWidget("boxForm", xmFormWidgetClass, m_dlog,
                                                XmNtopAttachment, XmATTACH_FORM, XmNrightAttachment, XmATTACH_FORM,
                                                XmNleftAttachment, XmATTACH_FORM, XmNbottomAttachment, XmATTACH_FORM,
                                                // resources required for the resize
                                                XmNresizePolicy, XmRESIZE_ANY,  XmNnoResize, False,                         
                                                NULL );                     
        // heres the final bit of magic, add the resize handler so that when the 
        // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
        XtAddEventHandler ( m_dlog, StructureNotifyMask, False, 
                      (XtEventHandler)resize_handler, (XtPointer)boxForm );                                                                  
                                        
        Widget managerForm = XtVaCreateManagedWidget("managerArea", xmFormWidgetClass, boxForm,
                                                      XmNresizePolicy, XmRESIZE_NONE, 
                                                      XmNnoResize, False,
                                                      XmNbottomAttachment, XmATTACH_FORM, 
                                                      XmNrightAttachment, XmATTACH_FORM,
                                                      XmNleftAttachment, XmATTACH_FORM, 
                                                      XmNtopAttachment, XmATTACH_FORM,
                                                      XmNtopOffset, 5, XmNbottomOffset, 60,
                                                      // resources required for the resize
                                                      XmNresizable, True,                     
                                                      NULL );    
                                             
        if (managerForm)
        {
            m_manager = new evm_tab_manager(managerForm, EVM_TAB_TOP);
            
            m_pages = new FormatCellPage*[FORMAT_MAX_PAGE];
            memset(m_pages, 0, sizeof(FormatCellPage*)*FORMAT_MAX_PAGE);  
            for (int pg = 0; pg < FORMAT_MAX_PAGE; pg++)
            {
                m_pages[pg] = createPage((FORMAT_PAGE)pg, FORMAT_TAB_STRINGS[pg]);
            }
        }
        ac = 0;
        XtSetArg(args[ac], XmNeditable, False); ac++;
        XtSetArg(args[ac], XmNwordWrap, True); ac++;
        XtSetArg(args[ac], XmNscrollHorizontal, False); ac++;
        XtSetArg(args[ac], XmNresizeHeight, True); ac++;
        XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
        XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
        XtSetArg(args[ac], XmNtopWidget, managerForm);ac++;
        XtSetArg(args[ac], XmNleftOffset, 5);ac++;
        XtSetArg(args[ac], XmNheight, 60); ac++;
        XtSetArg(args[ac], XmNshadowThickness, 0); ac++;
        XtSetArg(args[ac], XmNtraversalOn, False ); ac++;
        XtSetArg(args[ac], XmNautoShowCursorPosition, False); ac++;
        XtSetArg(args[ac], XmNcursorPositionVisible, False); ac++;
        // resources required for the resize
        XtSetArg(args[ac], XmNresizable, True); ac++;
        m_context_text = XmCreateText(boxForm, (char*)"contextText", args, ac);
        XtManageChild(m_context_text);                     
                     
        Pixel bg;
        XtVaGetValues( boxForm, XmNbackground, &bg, NULL);
        XtVaSetValues( m_context_text, XmNbackground, bg, NULL);  

        SetContextText(" FIX This here!!" );
    }
}
/**
 * FormatCellDialog is a class used to encapsulate our Format Cell Dialog
 */
FormatCellDialog::FormatCellDialog(Widget parent, const char * name, CellPropertyCache * properties, int mode)
: _parent(NULL), m_manager(NULL), m_dlog(NULL), m_pages(NULL), m_properties(properties)
{
    if (parent && name)
    {
        Widget managerForm = NULL;
        Widget boxForm = NULL;
                
        _parent = parent;          
      
        m_dlog = createDialog(_parent, name, mode);
        if(m_dlog){
            // we have to initialize this at least or when the tab manager creates the
            // cursor, we'll bet bad windows.
            XtRealizeWidget(m_dlog);
        }
        g_format_gcm = initalize_format_gcm(_parent, "*FormatCellDialog");
        createBoxContent();        
    }
}

void  FormatCellDialog::SetContextText(const char* msg)
{
    if (m_context_text) XmTextSetString( m_context_text, msg?(char*)msg:(char*)"");
}


FormatCellDialog::~FormatCellDialog()
{
    if (m_manager)
    {
        delete m_manager;
        m_manager = NULL;
    }
    if (m_pages)
    {
        for (int pg = 0; pg < FORMAT_MAX_PAGE; pg++)
        {
            if (m_pages[pg]) delete m_pages[pg];
            m_pages[pg] = NULL;
        }
        delete [] m_pages;
        m_pages = NULL;
    }
}

// Creates the specified dialog. The dialog box is returned.
// but is left unmanaged for further processing is desired.
Widget FormatCellDialog::createDialog(Widget parent, const char * name, int mode)
{
    Arg args[52];
    Cardinal ac = 0;    
    Widget boxDlog = NULL;
    
    ac = 0;
    XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
    XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
    XtSetArg( args[ac], XmNtitle, "Format Cells..."); ac++;
    XtSetArg( args[ac], XmNminHeight, FORMAT_DLOG_HEIGHT); ac++;    
    XtSetArg( args[ac], XmNmaxHeight, FORMAT_DLOG_HEIGHT); ac++;    
    XtSetArg( args[ac], XmNminWidth, FORMAT_DLOG_WIDTH); ac++;    
    XtSetArg( args[ac], XmNmaxWidth, FORMAT_DLOG_WIDTH); ac++;    
    XtSetArg( args[ac], XmNheight, FORMAT_DLOG_HEIGHT); ac++;    
    XtSetArg( args[ac], XmNwidth, FORMAT_DLOG_WIDTH); ac++;
    Widget dlogShell = XtCreatePopupShell(name, xmDialogShellWidgetClass, parent, args,  ac);
    
    ac = 0;
    {
        XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
        XtSetArg(args[ac], XmNdialogStyle, mode); ac++;    
        XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++; // 95700 03-05-2005 MEM
        XtSetArg(args[ac], XmNnoResize, False); ac++;             // 95700 03-05-2005 MEM
        XtSetArg(args[ac], XmNx, 0); ac++;
        XtSetArg(args[ac], XmNy, 0); ac++;
        XtSetArg(args[ac], XmNminimizeButtons, True);        
        XtSetArg( args[ac], XmNminHeight, FORMAT_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;         
        XtSetArg( args[ac], XmNheight, FORMAT_DLOG_HEIGHT-BUTTON_AREA_HEIGHT); ac++;    
        XtSetArg( args[ac], XmNwidth, FORMAT_DLOG_WIDTH); ac++;    
        boxDlog = XmCreateSelectionBox(dlogShell, (char*)name, args, ac);
    }
    if (boxDlog)
    {
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_SELECTION_LABEL)); 
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_TEXT)); 
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_TEXT));
        XtManageChild  ( XmSelectionBoxGetChild ( boxDlog, XmDIALOG_APPLY_BUTTON ));
    }
    
    return boxDlog;
}

