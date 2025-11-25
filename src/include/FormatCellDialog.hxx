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
#define FORMAT_DIALOG_HXX

#include "evm_tab_manager.hxx"
#include "evm_toolbar.hxx"
#include "evm_dashboard.hxx"

#include <CacheTable.hxx>
#include <Pickers.hxx>

enum FORMAT_PAGE {
    FORMAT_NUMBER_PAGE = 0,
    FORMAT_BORDER_PAGE,
    FORMAT_FONT_PAGE,
    FORMAT_BG_PAGE,
    FORMAT_ALIGN_PAGE,
    FORMAT_MAX_PAGE
};

enum FORMAT_DLOG_COLOR {
    PRE_USED_GCM_0 = 0,
    PRE_USED_GCM_1,
    DLOG_CELL_READONLY,
    DLOG_HEADING_COLOR
};

enum FORMAT_COLOR {
    FORMAT_COLOR_0 = 0,
    FORMAT_COLOR_NONE = 0,
    FORMAT_COLOR_1,
    FORMAT_COLOR_2,
    FORMAT_COLOR_3,
    FORMAT_COLOR_4,
    FORMAT_COLOR_5,
    FORMAT_COLOR_6,
    FORMAT_COLOR_7,
    FORMAT_COLOR_8,
    FORMAT_COLOR_9,
    FORMAT_COLOR_10
};

enum FORMAT_VERTICAL_ALIGNMENT {
    FORMAT_VERTICAL_ALIGN_CENTER = 0,
    FORMAT_VERTICAL_ALIGN_TOP,
    FORMAT_VERTICAL_ALIGN_BOTTOM
};
enum FORMAT_HORIZONTAL_ALIGNMENT {
    FORMAT_HORIZONTAL_ALIGN_LEFT = 0,
    FORMAT_HORIZONTAL_ALIGN_CENTER,
    FORMAT_HORIZONTAL_ALIGN_RIGHT
};

class FormatCellDialog;
class CellPropertyCache;

#define GET_GCM_INDEX(x) (x+DLOG_HEADING_COLOR)

const int MIN_PROPERTY_COLS = 2; 
const int DEFAULT_PROPERTY_COL_WIDTH = 120;
const int FORMAT_DLOG_HEIGHT = 275;
const int FORMAT_DLOG_WIDTH = 500;
const int BUTTON_AREA_HEIGHT = 100;
const int FORMAT_PAGE_HEIGHT = FORMAT_DLOG_HEIGHT - BUTTON_AREA_HEIGHT;
const int PICKER_COL_WIDTH = 47;

const int CELL_ICON_WIDTH = 20;
const int CELL_ICON_HEIGHT = 16;

// for the cache
const int PROPERTY_BUILDER = EXPR_BUILDER+1;
const int PROPERTY_CELL = EV_EXPR_CELL+1;
const int PROPERTY_ATTR_CHOICE = ATTR_BEGIN_CUSTOM;

const int PROPERTY_NAME_COL = 0;
const int PROPERTY_VALUE_COL = 1;
const int PROPERTY_PICKER_COL = 2;

const int PROPERTY_HEADING_ROW = 0;

// the min and max for the spin doesn't work here.... 
enum FORMAT_DISPLAY_CHOICES {
    FORMAT_DISPLAY_NONE = 0,// Plain and Toggle
    FORMAT_DISPLAY_COLOR,   // mixed cell pushbutton
    FORMAT_DISPLAY_FONT,    // mixed cell pushbutton
    FORMAT_DISPLAY_VERT,    // combo 
    FORMAT_DISPLAY_HORIZ,   // combo
    FORMAT_DISPLAY_BORDER   // mixed cell pushbutton
};

// defines a row in the format spreadsheet
typedef struct CellPropertyRec
{
   FORMAT_PAGE m_page;
   Boolean m_editable;
   shStyles m_base_style;
 //  int m_display_flags;
   FORMAT_DISPLAY_CHOICES m_display_choices;
   const char * m_property_name;
   const char * m_value_string;
} CellPropertyRec;

class PropertyCacheCell : public CacheCell
{
    protected:    
        FORMAT_DISPLAY_CHOICES m_display_choices;
        
    public:
    PropertyCacheCell(AttributeArray* attrArray);
    virtual ~PropertyCacheCell();
    
    virtual FORMAT_DISPLAY_CHOICES FetchDisplayChoice() {return m_display_choices;}
    void zap_cache_cell();
    virtual void zap(); 
};
// per page list of properties
class CellPropertyList : public pointer_base
{   
        FORMAT_PAGE m_page;
        void dealloc_prop( int item );
        
    protected:
        void Zap();

    public:
        CellPropertyList(FORMAT_PAGE pg);
        ~CellPropertyList(); 
        
        // cycle through and get what you want
        void PushList( CellPropertyRec* properties, int num );   

        Boolean SetProperty(const char * value_string, int item);

        Boolean SetProperty(CellPropertyRec* prop, int item);                
        CellPropertyRec* GetProperty(int item);        
        int NumProperties();

        friend class CellPropertyCache;        
};

// contains all pages
class CellPropertyCache    
{
    CellPropertyList* m_properties[FORMAT_MAX_PAGE];
    
    public:
        CellPropertyCache(CellPropertyRec* properties, int num);
        ~CellPropertyCache(); 
                
        CellPropertyList * GetProperties(FORMAT_PAGE page);
};    

class FormatCellSheet : public SpreadsheetInterface
{
    FormatCellDialog * _parent; // we don't own this so don't delete it
    
    int              m_num_columns;
    
    CacheTable*      m_cacheTable;
    FORMAT_PAGE      m_page;
    ColorPicker      *m_cpicker;
    BorderPicker     *m_bpicker; 
    FontPicker       *m_fpicker; 
    
  protected:
  
    void makeCell(int ss_row, int ss_col);
    void adjustColumns(Boolean suppressRedraw);
    const char * GetPropertyName(int ss_row);
    CellPropertyRec * GetProperty(int ss_row);
    Boolean SetProperty(const char * value_string, int ss_row);

    int getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height);
  public:
    
    FormatCellSheet(Widget sheet, FORMAT_PAGE m_page, FormatCellDialog* formatCellDlog);
    ~FormatCellSheet();      
    
    virtual int SSToProperty( int ss_row) { return ss_row - 1; }
    virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
    virtual char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    virtual Boolean StoreCellText(int row, int col, const char *str, Boolean isCellOp, SHUndoEvent*);
    virtual void DrawCell(int row, int col);
    virtual Boolean MouseEvent (int ss_row, int ss_col, XEvent *event);
    virtual Boolean FetchCellOverlap(int row, int col, int &toRow, int &toCol,
            int &obscuringRow, int &obscuringCol);
    virtual void Set(int selected);

    static void format_structure_handler( Widget, XtPointer data, XEvent *event);
};

class FormatCellPage {
    FormatCellSheet* m_controller;
    FormatCellDialog* _parent;
        
  protected:
    
  public:
    FormatCellPage(evm_tab_manager* tabManager, FORMAT_PAGE m_page, 
                    const char * tab_string, FormatCellDialog* formatCellDlog);
    ~FormatCellPage();      
};

/**
 * FormatCellDialog is a class used to model our Property Dialog
 */
class FormatCellDialog {
    
    // references we don't own
     Widget _parent; // parent widget to attach this dialog
      
     // things we own
     evm_tab_manager    *m_manager;   // our tab manager which holds our pages
     FormatCellPage     **m_pages;
     Widget             m_dlog;       // our dialog box
     Widget             m_context_text; // our context text widget
     CellPropertyCache  *m_properties;
                        
    protected:
    
        evm_tab_manager * getManager() { return m_manager; }
        
        // Creates the specified dialog. The dialog box is returned.
        // but is left unmanaged for further processing is desired.
        virtual Widget createDialog(Widget parent, const char * name, int mode);  
        virtual void  createBoxContent();
        virtual FormatCellPage * createPage(FORMAT_PAGE pg, const char* tab_string);      
        virtual CellPropertyCache* getProperties() { return m_properties;}
        
    public:
  
        FormatCellDialog(Widget parent, const char * name, CellPropertyCache *properties, int mode );
        ~FormatCellDialog();
        
        CellPropertyList* GetProperties(FORMAT_PAGE pg) { return m_properties?m_properties->GetProperties(pg):NULL;}
        void  SetContextText(const char* msg);
        
    friend class FormatCellSheet;
};

#endif //FORMAT_DIALOG_HXX
