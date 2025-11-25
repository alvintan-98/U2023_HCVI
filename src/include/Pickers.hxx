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

#ifndef PICKERS_HXX
#define PICKERS_HXX

#include <spreadsheet.hxx>
#ifdef DO_SAUILIB
#endif

#include <gcm_enh.hxx>

#include <Xm/Form.h>

#define COLOR2GCM(x) (x+4)
// users are indexed from 1 not from 0
#define UICOLOR2GCM(x) (x+3)
#define FONT2GCM(x) (x+4)

class FormatCellSheet;

const int PICKER_CELL_READONLY = 2;
const int PICKER_HEADING_COLOR = 3;

enum PICKER_COLOR {
    PICKER_COLOR_0 = 0,
    PICKER_COLOR_NONE = 0,
    PICKER_COLOR_1,
    PICKER_COLOR_2,
    PICKER_COLOR_3,
    PICKER_COLOR_4,
    PICKER_COLOR_5,
    PICKER_COLOR_6,
    PICKER_COLOR_7,
    PICKER_COLOR_8,
    PICKER_COLOR_9,
    PICKER_COLOR_10
};

enum PICKER_FONT {
    PICKER_FONT_0 = 0,
    PICKER_FONT_NONE = 0,
    PICKER_FONT_1,
    PICKER_FONT_2,
    PICKER_FONT_3,
    PICKER_FONT_4,
    PICKER_FONT_5,
    PICKER_FONT_6,
    PICKER_FONT_7,
    PICKER_FONT_8,
    PICKER_FONT_9,
    PICKER_FONT_10
};

enum GCM_TYPE {
    FONT_GCM = 0,
    COLOR_GCM
};

const int COLOR_COL_WIDTH = 35;
const int BORDER_COL_WIDTH = 45;
const int BORDER_COL_HEIGHT = 30;

const int COLOR_DLOG_HEIGHT = 146;
const int COLOR_DLOG_WIDTH = 228;

const int LIST_INDEX_COL = 0;
const int LIST_VALUE_COL = 1;
const int LIST_DLOG_HEIGHT = 300;
const int LIST_DLOG_WIDTH = 350;
const int LIST_INDEX_COL_WIDTH = 35;

const int BORDER_DLOG_HEIGHT = 245;
const int BORDER_DLOG_WIDTH = 228;

const unsigned int LEFT_BORDER_BIT = 1;
const unsigned int TOP_BORDER_BIT = 2;
const unsigned int RIGHT_BORDER_BIT = 4;
const unsigned int BOTTOM_BORDER_BIT = 8;

class ColorPicker;
class BorderPicker;
class BasePicker;

typedef struct PICKER_GCM_DEFAULTS {
    const char * m_gcm_string;
    const char * m_display_string;
} PICKER_GCM_DEFAULTS;

class ListSheet : public SpreadsheetInterface
{
  protected:
     BasePicker          *_parent; // we don't own this so don't delete it
     Gcm            *_gcm; // we don't own this
        
    // we own these, so clean them up
    int                  m_num_defaults;
    PICKER_GCM_DEFAULTS  *m_defaults;
    
    
    virtual void adjustColumns(Boolean suppressRedraw); 
    
  public:
    
    ListSheet(Widget sheet, BasePicker*baseDlog, Gcm * parent_gcm,
                    PICKER_GCM_DEFAULTS *, int num_defaults);
    ~ListSheet();  
    
    virtual char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);  
    virtual Boolean StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent*);
    virtual Boolean MouseEvent (int ss_row, int ss_col, XEvent *event);

    static void list_structure_handler( Widget, XtPointer data, XEvent *event);  
};

class ColorListSheet : public ListSheet
{        
    // we own these, so clean them up
    
  protected:
        
  public:
    
    ColorListSheet(Widget sheet, BasePicker*baseDlog, Gcm * parent_gcm,
                    PICKER_GCM_DEFAULTS *, int num_defaults);
    ~ColorListSheet(){};      

    virtual void DrawCell(int ss_row, int ss_col);

    virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
};

class FontListSheet : public ListSheet
{        
    // we own these, so clean them up
    
  protected:
        
  public:
    
    FontListSheet(Widget sheet, BasePicker*baseDlog, Gcm * parent_gcm,
                    PICKER_GCM_DEFAULTS *, int num_defaults);
    ~FontListSheet(){};      
    
    virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
};

class BorderSheet : public SpreadsheetInterface
{
    BorderPicker * _parent; // we don't own this so don't delete it
  
  protected:
      
  public:
    
    BorderSheet(Widget sheet, BorderPicker*baseDlog);
    ~BorderSheet();      
    
    virtual void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
    virtual char *FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
    virtual void DrawCell(int row, int col);
};

/**
 * BasePicker is a class used to implement a simple picker
 */
class BasePicker {  

    protected:

        // references we don't own
         Widget _parent; // parent widget to attach this dialog
         FormatCellSheet * m_attached_sheet;

         /// which list item is selected.
         int m_selected;

         // things we own
         Widget             m_dlog;       // our dialog box
         Widget             m_hscrollBar; // ss's scrollbar
         Widget             m_vscrollBar; // ss's vertical scrollbar
                
        // Creates the specified dialog. The dialog box is returned.
        // but is left unmanaged for further processing is desired.
        virtual Widget createDialog( Widget parent, const char * title, const char * name,
                                     int dlog_height, int dlog_width);  
        virtual Widget  makeBoxList(const char * box_name); // sets the scrollbars w/o returning them.
                                     
        virtual Widget getVerticalScrollBar() { return m_vscrollBar;}
        virtual Widget getHorizontalScrollBar() { return m_hscrollBar;}   
             
    public:
  
        BasePicker(Widget parent, const char * title, const char * name,
                   int dlog_height, int dlog_width );
        ~BasePicker();

        virtual void Set();
        virtual Boolean IsVisible();
        virtual void Show(FormatCellSheet * sheet = NULL, int selected_index = 0);
        virtual void Hide();

        virtual int GetSelected() {return m_selected;}
        virtual void SetSelected(int selected_index) {m_selected = selected_index;}
        virtual void SetSelected(const char * str);

        static void OkCallback(Widget, XtPointer, XtPointer);
        friend class ListSheet;
};

/**
 * ColorPicker is a class used to model our Property Dialog
 */
class ColorPicker : public BasePicker {
    ColorListSheet  *m_color_sheet;    
    Gcm             *m_gcm;
    
    protected:
             
        virtual Widget createBoxContent();
     
    public:
  
        ColorPicker(Widget parent, const char * name, PICKER_GCM_DEFAULTS *color_defaults, int num_defaults);

        ~ColorPicker();
        
    friend class ColorListSheet;
};

/**
 * FontPicker is a class used to model our Property Dialog
 */
class FontPicker : public BasePicker {
    FontListSheet  *m_font_sheet;    
    Gcm             *m_gcm;
    
    protected:
             
     
    public:
  
        FontPicker(Widget parent, const char * name );
        ~FontPicker();
        
    friend class FontListSheet;
};

/**
 * BorderPicker is a class used to model our Property Dialog
 */
class BorderPicker : public BasePicker {
    BorderSheet * m_border_sheet;    

    protected:
             
        virtual Widget createBoxContent();

        
    public:
  
        BorderPicker(Widget parent, const char * name );
        ~BorderPicker();
        
    friend class BorderSheet;
};

#endif //PICKERS_HXX
