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

#ifndef SHEET_WORKS_HXX
#define SHEET_WORKS_HXX

#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#endif

//#include <vector>
#include <wx/window.h>
#include <wx/grid.h>
#include <wx/sheet/sheet.h>
#include <wx/dcclient.h>
#include <wx/imaglist.h>
#include <wx/combobox.h>

#define EW_Widget wxWindow *

class CacheCellWx;
	   
/**
   convinence function from spreadsheet
   @param string  is the string to copy, NULL is allowed
   @return returns a copy of the string
*/
extern char *SHStrDup(const char *string);
extern int CalculateCellWidth(CacheCellWx * cell, wxClientDC *dc,int min_column_width, int max_column_width, int current_col_width);


/// tab position defines
#define EVM_TAB_BOTTOM 0 
#define EVM_TAB_TOP    1

/// bring in spreadsheet enums to make the transition easier...

// Built-in cell display styles
const int WX_START_PREDEF = 1000;
const int WX_N_BUILTIN_STYLES = 10;
/// these are wx styles equate to an editor and/or renderer -- think widget
enum wxshStyles { WX_STY_PLAIN=WX_START_PREDEF, 
		  WX_STY_TOGGLE_BUTTON, 
		  WX_STY_COMBO_BOX, 
		  WX_STY_SPIN_BOX,

};

enum wxshDisplayMode {
  WX_TEXT_MODE = 1,
  WX_GRAPHICS_MODE, 
  WX_MIXED_MODE
};

// Style flags
const int WX_READ_ONLY = 1 << 0;
const int WX_NO_SELECT = 1 << 1;
const int WX_NO_TEXT_EDIT = 1 << 2;
const int WX_TRACK_SELECTION = 1 << 3;
const int WX_BLANK_GRAPHICS = 1 << 4;
const int WX_BORDER_MARK = 1 << 5;
const int WX_MARKER_1 = 1 << 6;
const int WX_MARKER_2 = 1 << 7;
const int WX_HEADING_SHADOWS = 1 << 8;
const int WX_ROW_HEADING_BEHAVIOR = 1 << 9;
const int WX_COL_HEADING_BEHAVIOR = 1 << 10;
const int WX_OWNS_PS_FONT = 1 << 11;
const int WX_OWNS_PS_FOREGROUND = 1 << 12;
const int WX_OWNS_PS_BACKGROUND = 1 << 13;
const int WX_OWNS_CHOICE_LIST = 1 << 14;
const int WX_HAS_HYPERLINK = 1<<15;
const int WX_GRID_LINES = 1<<16;

// for sepecifying corner(s) for marker1 markers, ORable. 3-12-03 VG
const int WX_MK1_BOTRIGHT = 0x1;
const int WX_MK1_TOPRIGHT = 0x2;
const int WX_MK1_BOTLEFT = 0x4;
const int WX_MK1_TOPLEFT = 0x8;

// for additional drawing of marker2 markers 3-12-03 VG
// These can now be OR'd 1-19-2009 MEM
const int WX_MK2_UNDERLINE = 0x01;
const int WX_MK2_VBRACE= 0x02; 
const int WX_MK2_HBRACE = 0x04;
const int WX_MK2_LCHBAR = 0x08;
const int WX_MK2_RCHBAR = 0x10;
const int WX_MK2_TOPBAR = 0x20;
const int WX_MK2_BOTBAR = 0x40;
const int WX_MK2_RCHLCHBAR = WX_MK2_RCHBAR | WX_MK2_LCHBAR;
const int WX_MK2_TOPBOTBAR = WX_MK2_TOPBAR | WX_MK2_BOTBAR;
const int WX_MK2_BOX = WX_MK2_TOPBOTBAR | WX_MK2_RCHLCHBAR;
const int WX_MK2_HAS_HYPERLINK = 0x80;

// for defaults, don't use these (or for horizontal or vertical only
// use the built-in wxSheet EnableGridLines...unfortunately we need special cases)
// These still use ATTR_MARKER2_DRAW style marker
const int WX_GRID_TOP = 0x100;
const int WX_GRID_BOTTOM = 0x200;
const int WX_GRID_LEFT = 0x400;
const int WX_GRID_RIGHT = 0x800;


/** A lookup of named colors for use with wxwidgets apps
    0  WHITE
    1  BLACK
    2  AQUAMARINE
    3  BLUE
    4  BLUE VIOLET
    5  BROWN
    6  CADET BLUE
    7  CORAL
    8  CORNFLOWER BLUE
    9  CYAN
    10 DARK GREY
    11 DARK GREEN
    12 DARK OLIVE GREEN
    13 DARK ORCHID
    14 DARK SLATE BLUE
    15 DARK SLATE GREY 
    16 DARK TURQUOISE
    17 DIM GREY
    18 FIREBRICK
    19 FOREST GREEN
    20 GOLD
    21 GOLDENROD
    22 GREY
    23 GREEN
    24 GREEN YELLOW
    25 INDIAN RED
    26 KHAKI
    27 LIGHT BLUE
    28 LIGHT GREY
    29 LIGHT STEEL BLUE
    30 LIME GREEN
    31 MAGENTA
    32 MAROON
    33 MEDIUM AQUAMARINE
    34 MEDIUM BLUE
    35 MEDIUM FOREST GREEN
    36 MEDIUM GOLDENROD
    37 MEDIUM ORCHID
    38 MEDIUM SEA GREEN
    39 MEDIUM SLATE BLUE
    40 MEDIUM SPRING GREEN
    41 MEDIUM TURQUOISE
    42 MEDIUM VIOLET RED
    43 MIDNIGHT BLUE
    44 NAVY
    45 ORANGE
    46 ORANGE RED
    47 ORCHID
    48 PALE GREEN
    49 PINK
    50 PLUM
    51 PURPLE
    52 RED
    53 SALMON
    54 SEA GREEN
    55 SIENNA
    56 SKY BLUE
    57 SLATE BLUE
    58 SPRING GREEN
    59 STEEL BLUE
    60 TAN
    61 THISTLE
    62 TURQUOISE
    63 VIOLET
    64 VIOLET RED
    65 WHEAT
    66 YELLOW
    67 YELLOW GREEN
*/

extern wxColour get_named_wxcolor ( int number ); 
#define EX_WHITE 0
#define EX_BLACK 1

#define EX_LAST_NAMED_COLOR_IDX 67  // this is the last index able named color
#define EX_MAX_NAMED_COLOR_IDX EX_LAST_NAMED_COLOR_IDX+1  // this is the last index able named color

// STC syntax hilight color defines 125804
// this is an odd place for them to end up, but... 
enum 
{
  EX_STCSH_DEF = EX_MAX_NAMED_COLOR_IDX,  // wxSTC_C_DEFAULT,
  EX_STCSH_CMT,  // wxSTC_C_COMMENT, 
  EX_STCSH_CMTL, // wxSTC_C_COMMENTLINE, 
  EX_STCSH_CMTD, // wxSTC_C_COMMENTDOC,
  EX_STCSH_NUM,  // wxSTC_C_NUMBER,
  EX_STCSH_WRD,  // wxSTC_C_WORD,
  EX_STCSH_STR,  // wxSTC_C_STRING,
  EX_STCSH_CHR,  // wxSTC_C_CHARACTER,
  EX_STCSH_UU,   // wxSTC_C_UUID, 
  EX_STCSH_PRE,  // wxSTC_C_PREPROCESSOR,
  EX_STCSH_OP,   // wxSTC_C_OPERATOR,
  EX_STCSH_ID,   // wxSTC_C_IDENTIFIER, 
  EX_STCSH_EOL,  // wxSTC_C_STRINGEOL,
  EX_STCSH_VRB,  // wxSTC_C_VERBATIM,
  EX_STCSH_REG,  // wxSTC_C_REGEX,
  EX_STCSH_CLD,  // wxSTC_C_COMMENTLINEDOC,
  EX_STCSH_WRD2, // wxSTC_C_WORD2,
  EX_STCSH_CDK,  // wxSTC_C_COMMENTDOCKEYWORD, 
  EX_STCSH_CDKE, // wxSTC_C_COMMENTDOCKEYWORDERROR, 
  EX_STCSH_GLBC, // wxSTC_C_GLOBALCLASS, 
  EX_LAST_STCSH_COLOR = EX_STCSH_GLBC,
  EX_MAX_STCSH_COLOR
};

// SV Editor site color defines 125804
// additional sites will rotate these colors.
enum 
{
  EX_SV_COLOR1 = EX_MAX_STCSH_COLOR,
  EX_SV_COLOR2,
  EX_SV_COLOR3,
  EX_SV_COLOR4,
  EX_SV_COLOR5,
  EX_SV_COLOR6,
  EX_SV_COLOR7,
  EX_SV_COLOR8,
  EX_SV_COLOR9,
  EX_SV_COLOR10,
  EX_SV_COLOR11,
  EX_SV_COLOR12,
  EX_SV_COLOR13,
  EX_SV_COLOR14,
  EX_SV_COLOR15,
  EX_SV_COLOR16,
  EX_SV_LAST_COLOR = EX_SV_COLOR16,
  EX_SV_MAX_COLOR
};

// browser colors
enum {
  EX_BWSR_EXT_REF_FG_COLOR = EX_SV_MAX_COLOR,
  EX_BWSR_LAST_COLOR = EX_BWSR_EXT_REF_FG_COLOR,
  EX_BWSR_MAX_COLOR
};

// test editor Bin colors
enum {
  EX_BIN_COLOR_0 = EX_BWSR_MAX_COLOR,
  EX_BIN_COLOR_1,
  EX_BIN_COLOR_2,
  EX_BIN_COLOR_3,
  EX_BIN_COLOR_4,
  EX_BIN_COLOR_5,
  EX_BIN_COLOR_6,
  EX_BIN_COLOR_7,
  EX_BIN_COLOR_8,
  EX_BIN_COLOR_9,
  EX_LAST_BIN_COLOR = EX_BIN_COLOR_9,
  EX_MAX_BIN_COLOR
};


/*

  ObtainString ( "/TestEditor/BinColor/binColor0[COLOR]", 0,"#00FF00" );
  ObtainString ( "/TestEditor/BinColor/binColor1[COLOR]", 0,"#FFFF00" );
  ObtainString ( "/TestEditor/BinColor/binColor2[COLOR]", 0,"#FF0000" );
  ObtainString ( "/TestEditor/BinColor/binColor3[COLOR]", 0,"#0000FF" );
  ObtainString ( "/TestEditor/BinColor/binColor4[COLOR]", 0,"#B9B200" );
  ObtainString ( "/TestEditor/BinColor/binColor5[COLOR]", 0,"#B6273A" );
  ObtainString ( "/TestEditor/BinColor/binColor6[COLOR]", 0,"#1F4987" );
  ObtainString ( "/TestEditor/BinColor/binColor7[COLOR]", 0,"#009300" );
  ObtainString ( "/TestEditor/BinColor/binColor8[COLOR]", 0,"#FF00B6" );
  ObtainString ( "/TestEditor/BinColor/binColor9[COLOR]", 0,"#3A97C1" );
*/
enum {
  EX_OUTPUT_ARG_TEXT_COLOR = EX_MAX_BIN_COLOR,
  EX_EXPR_OUTPUT_REF_COLOR,
  EX_INPUT_ARG_TEST_COLOR,
  EX_IN_OUT_OF_CONTEXT_COLOR,
  EX_OUT_OUT_OF_CONTEXT_COLOR,
  EX_INHERITED_COLOR,
  EX_BLOCK_HEADER_COLOR,
  EX_PARAMETER_DARK_COLOR,
  EX_PARAMETER_LIGHT_COLOR,
  EX_BAD_STATUS_COLOR,
  EX_PORT_SELECT_COLOR,
  EX_WRAP_COLOR,
  EX_NESTED_OBJECT_COLOR,
  EX_LAST_TEST_EDITOR_COLOR = EX_NESTED_OBJECT_COLOR,
  EX_MAX_TEST_EDITOR_COLOR
};


enum {
  EX_RESULT_FAIL_COLOR = EX_MAX_TEST_EDITOR_COLOR,
  EX_RESULT_PASS_COLOR,
  EX_RESULT_DUT_SETUP_FAIL_COLOR,
  EX_RESULT_PARAM_FAIL_COLOR,
  EX_RESULT_SEARCH_FAIL_COLOR,
  EX_RESULT_TIME_OUT_FAIL_COLOR,
  EX_RESULT_NO_TEST_COLOR,
  EX_RESULT_REPAIR_COLOR,
  EX_RESULT_FLOW_SIM_OFF_COLOR,
  EX_LAST_RESULT_COLOR = EX_RESULT_FLOW_SIM_OFF_COLOR,
  EX_MAX_RESULT_COLOR
} ;


/*

  ObtainString ( "/TestEditor/BlockColor/outputArgText[COLOR]", "#008B8B" );
  ObtainString ( "/TestEditor/BlockColor/inputArgText[COLOR]", "#000080" );
  ObtainString ( "/TestEditor/BlockColor/blockEntryExit[COLOR]", "#e5e5e5" );
  ObtainString ( "/TestEditor/BlockColor/blockHeader[COLOR]", "#FFFF99" );
  ObtainString ( "/TestEditor/BlockColor/methodArgHeader[COLOR]", "#B6AEA6" );
  ObtainString ( "/TestEditor/BlockColor/testArgHeader[COLOR]", "#B6AEA6" );
  ObtainString ( "/TestEditor/BlockColor/headingColumnColor[COLOR]","#C0C0C0" );
  ObtainString ( "/TestEditor/BlockColor/badStatusColor[COLOR]",  "#F3AE00" );
*/
enum {
  EX_READ_ONLY_COLOR = EX_MAX_RESULT_COLOR,
  EX_INSENSITIVE_FONT_COLOR,
  EX_ARRAY_OF_COLOR,
  EX_LAST_TOOL_COLOR = EX_ARRAY_OF_COLOR,
  EX_MAX_TOOL_COLOR
};

#define EX_MAX_CONFIG_COLOR EX_MAX_TOOL_COLOR

/**
 * This class is intended to provide access to application
 * colors. This is an abstract class so the application MUST
 * derive one of its own.
 */
class LTXConfigAccess
{

public:
  LTXConfigAccess() {}
  virtual ~LTXConfigAccess() {}

  static wxColour get_named_color(int number);
  virtual wxColour GetColor(int number) = 0;
};
class LTXSheetCacheTable;

/** LtxGridRenderer can provide additional graphics
    to (string) cells

    This class is responsible for actually drawing the cell in 
    the grid. You may pass it to the wxGridCellAttr() to change 
    the format of one given cell or to wxGrid::SetDefaultRenderer()
    to change the view of all cells. This is an abstract class, and
    you will normally use one of the predefined derived classes or
    derive your own class from it.
*/
class LtxSheetRendererRefData : public wxSheetCellStringRendererRefData

{
 private :
  wxColour color1;
  wxColour color2;
  wxColour color3;
  wxColour bordercolor;
  int styleflags, draw1, draw2, draw3, shstyle;
  int text_offset;
  int bitmap_offset;
  const char ** _bitmapData;
protected:

  LTXConfigAccess * _configAccess;

  public:
 
  LtxSheetRendererRefData(LTXConfigAccess * configAccess = NULL);
  
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void  Draw(wxSheet& grid, const wxSheetCellAttr& attr,
		     wxDC& dc, const wxRect& rect,
		     const wxSheetCoords& coords,
		     bool isSelected);

  virtual void set_color ( int, int );
  virtual void set_draw ( int, int );
  virtual int get_draw ( int num );

  virtual void set_bitmap( const char ** );
  virtual const char ** get_bitmap( );

  virtual void set_offset( int offset) {text_offset = offset;}
  virtual int get_offset() {return text_offset;}

  virtual void set_bitmap_offset( int offset) {bitmap_offset = offset;}
  virtual int get_bitmap_offset() {return bitmap_offset;}

  bool Copy(const LtxSheetRendererRefData& other) ;

  // Get the preferred size of the cell for its contents
  virtual wxSize GetBestSize(wxSheet& sheet, const wxSheetCellAttr& attr,
                             wxDC& dc, const wxSheetCoords& coords)
  {
     wxSize stringSize = wxSheetCellStringRendererRefData::GetBestSize(sheet, attr, dc, coords);
     if (get_offset() > 0) stringSize.SetWidth(stringSize.GetWidth() + get_offset());
     return stringSize;
  }

  DECLARE_SHEETOBJREFDATA_COPY_CLASS( LtxSheetRendererRefData, wxSheetCellStringRendererRefData)
};

// 130330 02-16-2011 MEM The wxCheckBox really wants to be 20x20 which includes some border-ish
// area around the control. The bitmap I'm using for the rendered toggle is 16x16. Visually, this looks
// correct. But we need every one to think they are the same size or we get flasshing. SO, we're 
// putting the bitmap into a 20x20 rectangle and this is instead of a magic number
#define LTXC_TOGGLE_SIZE 20
#define LTXC_TOGGLE_HORIZONTAL_OFFSET -2 // to adjust for the border-ish thing on the checkbox
#define LTXC_TOGGLE_VERTICAL_OFFSET    2 // to lower the rendered bitmap down a little


// 130330 02-16-2011 MEM The wxSheet supplied boolean renderer doesn't look good
// so do our own. This draws a bitmap from the globably defined g_toggles. In this
// way, I don't need a bunch of copies AND I get a nice looking checkbox.
class LtxSheetBoolRendererRefData : public wxSheetCellBoolRendererRefData
{
 private :
  int styleflags, draw1, draw2;

protected:
  LTXConfigAccess * _configAccess;

  public:
 
  LtxSheetBoolRendererRefData(LTXConfigAccess * configAccess = NULL);

  virtual void set_draw ( int, int );
  virtual int get_draw ( int num );
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void  Draw(wxSheet& grid, const wxSheetCellAttr& attr,
		     wxDC& dc, const wxRect& rect,const wxSheetCoords& coords,
		     bool isSelected);

  // Get the preferred size of the cell for its contents - Calls the Non-Parameterized GetBestSize
  virtual wxSize GetBestSize(wxSheet& WXUNUSED(sheet), const wxSheetCellAttr& WXUNUSED(attr),
                             wxDC& WXUNUSED(dc), const wxSheetCoords& WXUNUSED(coords));

  static wxSize GetBestSize() { return wxSize(LTXC_TOGGLE_SIZE,LTXC_TOGGLE_SIZE);}
  static wxRect GetAdjustedRect(const wxSheetCellAttr& attr, const wxRect& rect, wxSize& size);

  // not much to copy
  bool Copy(const LtxSheetBoolRendererRefData& other) ;

  // x,y is inside the renderer
  virtual bool HitTest(const wxSheetCellAttr& attr, wxRect& cellRect, int x, int y);

  DECLARE_SHEETOBJREFDATA_COPY_CLASS( LtxSheetBoolRendererRefData, LtxSheetRendererRefData)
};


class WXDLLIMPEXP_SHEET LtxSheetCellBoolEditorRefData : public wxSheetCellBoolEditorRefData
{
  // don't like this, but the StartingKey needs it to finish it off.
  wxSheet * _sheet;

public:
    LtxSheetCellBoolEditorRefData() : wxSheetCellBoolEditorRefData(), _sheet(NULL) {}

    virtual void CreateEditor(wxWindow* parent, wxWindowID id,
                              wxEvtHandler* evtHandler, wxSheet* sheet);

    virtual void StartingClick(wxMouseEvent& );
    virtual void StartingKey(wxKeyEvent& event);

    virtual void BeginEdit(const wxSheetCoords& coords, wxSheet* sheet);
    virtual bool EndEdit(const wxSheetCoords& coords, wxSheet* sheet);

    // do our own special brand of sizing to keep down the flashing
    virtual void SetSize(const wxRect& rect, const wxSheetCellAttr &attr);

    DECLARE_SHEETOBJREFDATA_COPY_CLASS(LtxSheetCellBoolEditorRefData,
                                       wxSheetCellBoolEditorRefData)
};

#if 0

class LtxSheetChoiceRendererRefData : public LtxSheetRendererRefData
{
 private :
 protected:

   const int CHOICE_BUTTON_WIDTH;

  public:
 
  LtxSheetChoiceRendererRefData(LTXConfigAccess * configAccess = NULL);
  
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void  Draw(wxSheet& grid, const wxSheetCellAttr& attr,
		     wxDC& dc, const wxRect& rect,
		     const wxSheetCoords& coords,
		     bool isSelected);

  // Get the preferred size of the cell for its contents
  virtual wxSize GetBestSize(wxSheet& sheet, const wxSheetCellAttr& attr,
                             wxDC& dc, const wxSheetCoords& coords);


  DECLARE_SHEETOBJREFDATA_COPY_CLASS( LtxSheetChoiceRendererRefData, LtxSheetRendererRefData)
};

#include <wx/combo.h>
#include <wx/listctrl.h>


class LTXSheetComboCtrl : public wxListView,
                          public wxComboPopup
{

public:
    LTXSheetComboCtrl() {};

    virtual ~LTXSheetComboCtrl(){};

    virtual void Init()
    {
        m_value = -1;
        m_itemHere = -1; // hot item in list
    }

    // Create the popup child control.
    // Return true for success.
    virtual bool Create( wxWindow* parent )
    {
        return wxListView::Create(parent,1,
                                  wxPoint(0,0),wxDefaultSize,
                                  wxLC_REPORT|wxLC_SINGLE_SEL|wxLC_NO_HEADER|
                                  wxLC_SORT_ASCENDING|wxSIMPLE_BORDER);
    }
    // We must have an associated control which is subclassed by the combobox.
    virtual wxWindow *GetControl() {return this;}

    // Called just prior to displaying popup.
    virtual void SetStringValue( const wxString& s )
    {
        int n = wxListView::FindItem(-1,s);
        if ( n >= 0 && n < GetItemCount() )
            wxListView::Select(n);
    }

    virtual int FindString( const wxString& s)
    {
      return wxListView::FindItem(-1, s);
    }

    virtual wxString GetStringValue() const
    {
        if ( m_value >= 0 )
            return wxListView::GetItemText(m_value);
        return wxEmptyString;
    }
    // Mouse hot-tracking
    void OnMouseMove(wxMouseEvent& event)
    {
      // Move selection to cursor if it is inside the popup

      int resFlags;
      int itemHere = HitTest(event.GetPosition(),resFlags);
      if ( itemHere >= 0 )
      {
          wxListView::Select(itemHere,true);
          m_itemHere = itemHere;
      }
      event.Skip();
    }

    void OnMouseClick(wxMouseEvent& WXUNUSED(event))
    {
      m_value = m_itemHere;

      // @todo send event as well

      Dismiss();
    }

    void AddSelection( const wxString& selstr )
    {
        wxListView::InsertItem(GetItemCount(),selstr);
    }


protected:
  int             m_value; // current item index
  int             m_itemHere; // hot item in popup

private:
    DECLARE_EVENT_TABLE();
};


class LTXCellComboControl : public wxGenericComboCtrl
{
public:

  bool from_starting_click;

LTXCellComboControl(wxWindow *parent, wxWindowID id,
         const wxString& value,
         const wxPoint& pos,
         const wxSize& size,
         const wxArrayString& choices,
         long style = 0,
           const wxValidator& validator = wxDefaultValidator,
           const wxString& name = wxComboBoxNameStr);


LTXCellComboControl(){}
LTXCellComboControl(wxWindow *parent, wxWindowID id,
           const wxString& value = wxEmptyString,
           const wxPoint& pos = wxDefaultPosition,
           const wxSize& size = wxDefaultSize,
           int n = 0, const wxString choices[] = (const wxString *) NULL,
           long style = 0,
           const wxValidator& validator = wxDefaultValidator,
           const wxString& name = wxComboBoxNameStr)
    {
    }

 ~LTXCellComboControl() {}

 virtual void SetChoices(const wxArrayString& choices);

//void OnMouseClick(wxMouseEvent& event);

private:
    DECLARE_DYNAMIC_CLASS_NO_COPY(LTXCellComboControl)
    DECLARE_EVENT_TABLE()

};

class WXDLLIMPEXP_SHEET LtxSheetCellChoiceEditorRefData : public wxSheetCellChoiceEditorRefData
{
public:
    // if !allowOthers, user can't type a string not in choices array
    LtxSheetCellChoiceEditorRefData() : wxSheetCellChoiceEditorRefData(){}
    virtual void StartingClick(wxMouseEvent& event);

    virtual void BeginEdit(const wxSheetCoords& coords, wxSheet* sheet);
    virtual bool EndEdit(const wxSheetCoords& coords, wxSheet* sheet);


    virtual void CreateEditor(wxWindow* parent, wxWindowID id,
                              wxEvtHandler* evtHandler, wxSheet* sheet);
    void SetSize(const wxRect& r, const wxSheetCellAttr &attr);

    wxComboBox *GetComboBox() const { return NULL; }
    LTXCellComboControl * GetComboControl() const { return (LTXCellComboControl *)GetControl(); }
};
#endif

/** LtxGridRenderer can provide additional graphics
    to (string) cells

    This class is responsible for actually drawing the cell in 
    the grid. You may pass it to the wxGridCellAttr() to change 
    the format of one given cell or to wxGrid::SetDefaultRenderer()
    to change the view of all cells. This is an abstract class, and
    you will normally use one of the predefined derived classes or
    derive your own class from it.
*/
class LtxGridRenderer : public wxGridCellStringRenderer
{
 private :
  wxColour color1;
  wxColour color2;
  wxColour color3;
  wxColour bordercolor;
  int styleflags, draw1, draw2, draw3, shstyle;
protected:
  LTXConfigAccess * _configAccess;

 public:
 
  LtxGridRenderer(LTXConfigAccess * configAccess = NULL);
  
  /** Draw the given cell on the provided DC inside the given
      rectangle using the style specified by the attribute and 
      the default or selected state corresponding to the
      isSelected value.
      This pure virtual function has a default implementation 
      which will prepare the DC using the given attribute: it 
      will draw the rectangle with the background colour from 
      attr and set the text colour and font. */
      
  virtual void Draw(wxGrid& grid,
		    wxGridCellAttr& attr,
		    wxDC& dc,
		    const wxRect& rect,
		    int row, int col,
		    bool isSelected);

  virtual wxGridCellRenderer *Clone() const { return new LtxGridRenderer; }
  virtual void set_color ( int, int );
  virtual void set_draw ( int, int );
};

/**
   11-11-05 VG
   =========================================================
   this is a renderer that depending on the string that
   is entered in the cell will attempt to visualise a waveform
   based on the characters in the cell. Characters with
   meaning are :
   - h  hi level
   - l  Low level
   - x  Tristate
   - v  valid levels ( hi and low )
   - All other chars ignored
   =========================================================
*/
#define T_H  11   // tag for h level
#define T_X  22   // tag for tri level
#define T_L  33   // tag for low level
#define T_V  44   // tag for valis level
#define T_N  55   // tag for no level

#define WOFF 3    // offset for waveform drawing from edge of cell

class WaveformCellRenderer : public wxGridCellStringRenderer
{
 protected:
  wxString GetString(wxGrid& grid, int row, int col);
  
 public:
  virtual void Draw(wxGrid& grid,
		    wxGridCellAttr& attr,
		    wxDC& dc,
		    const wxRect& rect,
		    int row, int col,
		    bool isSelected);
};


enum WX_BUILDER_ID {
  WX_META_BUILDER = 0,
  WX_OBJECT_BUILDER,
  WX_EXPR_BUILDER
};

enum WX_CACHE_ORIENTATION {
  WX_ROW_ORIENTATION = 0,
  WX_COL_ORIENTATION
};

enum WX_CACHE_CELL_TYPE {
  WX_META_CELL = 0,
  WX_OBJECT_CELL,
  WX_EXPR_CELL
};

enum WX_CELL_TECHNOLOGY {
  WX_NONE = 0,
  WX_GRID,
  WX_SHEET 
};
   

// wc cachecell work 116488

class wxBuilder {
  protected:
      LTXConfigAccess * _configAccess; // you don't own this library!
      AttributeArray * m_attributes;

  public:
    wxBuilder(LTXConfigAccess * configAccess = NULL);
    virtual ~wxBuilder();

    // WARNING: the wxBuilder will have undefined behavior is there are duplicates. However,
    // to speed up the use of this class, the allowDuplicates flag can be set to true. 
    virtual AData* SetAttribute( int id, AData* attribute, bool allowDuplicates=false);
    virtual AData* DeleteAData(AData* attrData);    // delete what blobs we know how to
    virtual TaggedAttr* GetAttribute( int id );     // get the attribute matching the given id
    virtual TaggedAttr* GetAttributeAt( int at );   // get the attribute at the given index
    virtual int MatchAttribute( int id );           // get the index of the attribute that 
                                                    // matches the given id returns -1 if !found
                                                    
    virtual LTXConfigAccess * GetConfigAccess() {return _configAccess;}
    virtual void SetConfigAccess(LTXConfigAccess *configAccess) {_configAccess = configAccess;}
    
    virtual int GetIntAttribute(int id, int *i_attr);
    virtual int GetBoolAttribute(int id, int *b_attr);
    virtual int GetStringAttribute(int id, const char ** str_attr);
    virtual int GetRectAttribute(int id, int** rect_attr);
    //    virtual int GetPixelAttribute(int id, Pixel *pix_attr);  
    virtual int GetColorAttribute(int id, int *i_attr );  
    
    virtual void DebugDump();
};    




// wc cachecell work 116488


class CacheCellWx;

// the builder takes in an attribute array and walks th
typedef  CacheCellWx* (*WX_CACHE_BUILDER_FUNC)(AttributeArray*, LTXConfigAccess*);


class wxCacheCellWorker {
 public:
  WX_CACHE_BUILDER_FUNC m_build_function;
  wxCacheCellWorker(WX_CACHE_BUILDER_FUNC funcptr);
  ~wxCacheCellWorker() {};

  CacheCellWx * run(AttributeArray * attrs, LTXConfigAccess* access);
};                                            

#ifdef UNUSED_IDE_LIB_CODE
class wxGridCellBuilder : public wxBuilder {
  
  int m_num_builders; 
  wxCacheCellWorker ** m_builder_array;
  

 public:
  wxGridCellBuilder(LTXConfigAccess * access = NULL);
  wxGridCellBuilder(int num_builders, WX_CACHE_BUILDER_FUNC* builder_list, LTXConfigAccess * access = NULL); // allocate the number of builder types
  virtual ~wxGridCellBuilder();

  void AddBuilder(wxCacheCellWorker *);

  virtual CacheCellWx * MakeCacheCell(); // iterates through the builders    

  // standard Cell builders
  static CacheCellWx * metaBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );
  static CacheCellWx * objectBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );
  static CacheCellWx * exprBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );


  virtual void DebugDump();
}; 
#endif // UNUSED_IDE_LIB_CODE

   
class wxSheetCellBuilder : public wxBuilder {
  
  int m_num_builders; 
  wxCacheCellWorker **m_builder_array;
  
 protected:
 
 public:
  wxSheetCellBuilder(LTXConfigAccess * access = NULL);
#ifdef UNUSED_IDE_LIB_CODE
  wxSheetCellBuilder(int num_builders, WX_CACHE_BUILDER_FUNC* builder_list, LTXConfigAccess * access = NULL ); // allocate the number of builder types
#endif // UNUSED_IDE_LIB_CODE
  virtual ~wxSheetCellBuilder();

  void AddBuilder(wxCacheCellWorker *);

  virtual CacheCellWx * MakeCacheCell(); // iterates through the builders    
    
  // standard Cell builders
  static CacheCellWx * metaBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );
  static CacheCellWx * objectBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );
  static CacheCellWx * exprBuilder( AttributeArray * attrArray, LTXConfigAccess * configAccess );

#ifndef DO_SAUILIB
  virtual void FishExpr(Expr * ee, const ExprType &etype, ev_ExprDisplayMode mode, ev_SiteNumber);
#endif
  virtual void DebugDump();
}; 


/** base class for wxGrid and wxSheet cells. This class is
 *  the base class for thetechnology specific information to be
 *  used in a wxGrid or wxSheet
*/                                          
class BaseTechCell
{
  int m_technology; // grid or sheet

public:
  BaseTechCell(int tech) {m_technology = tech;}
  virtual ~BaseTechCell() {}

  virtual bool IsTechnology(int tech) {return tech == m_technology;}
  virtual int GetTechnology() {return m_technology;}
  virtual void Zap(){}
  virtual void DebugDump();
};

/*** For use in a wxGrid
*/
class GridTechCell : public BaseTechCell
{
 protected:
  wxGridCellAttr *m_gridattr;  // a xwgrid cell description

 public:

  /// constructors/ destructors to make a grid
  GridTechCell() : BaseTechCell(WX_GRID){m_gridattr = new wxGridCellAttr;}
  virtual ~GridTechCell(){Zap();}

  /// get the grid attribute to be sent where ever needed (uses ref count)
  virtual wxGridCellAttr *FetchCellAttr();

  /// this is a special call b/c grid cell attrs are based on ref count.
  /// use this ONLY for direct access by LTX code. Beware the refcount == 0 death
  wxGridCellAttr *FetchCellAttrPointer() {return m_gridattr;}

  /// release the attribute. if decrements the ref count and sets m_gridattr to NULL.
  virtual void Zap();

  /// massive printf
  virtual void DebugDump();
};

/*** For use in a wxSheet
*/
class SheetTechCell : public BaseTechCell
{
 protected:
  wxSheetCellAttr m_sheetattr;  // a xwsheet cell description 

 public:
   // constructors/ destructors to make a sheet
  SheetTechCell();
  SheetTechCell(SheetTechCell& other);

  virtual ~SheetTechCell();

  virtual wxSheetCellAttr FetchCellAttr();
  wxSheetCellAttr *FetchCellAttrPointer() {return &m_sheetattr;}

  virtual void Zap();
  virtual void DebugDump();
};



/** This class is the base class for the actual data to be shown
 *  in the cell This is almost equivalent to the motif CachCell
*/                                          
class CacheCellWx 
{
  BaseTechCell * m_techHandler;
  LTXConfigAccess * _configAccess; // don't delete, you don't own this

 protected:
  int m_cell_type; // Meta, ev Object, expr 
  wxshStyles m_style;  // only needs style type, not the object
  char *m_display_string;
  char *m_cmd_string;
  int m_style_flags;
  int m_bg_color;
  int m_fg_color;
  int m_fg_font;
  int m_text_location[4];
  int m_alignment;
  int m_justification;
  int m_marker_corner, m_marker2_draw, m_marker3_draw;
  int m_marker1_color, m_marker2_color, m_marker3_color;
  int m_control_color, m_border_mark_color;
  int m_top_shadow_color, m_bottom_shadow_color;
  int m_time_stamp; // placeholder for aging of cache.    
  int m_spare_1, m_spare_2, m_spare_3, m_spare_4;
  char * m_spare_str1;
  char * m_spare_str2;
  int m_display_mode; // text, mixed, graphics only by default is text mode. others will create LtxSheetRendererRefData

  bool m_is_complete;

  // I did not make these virtual so as to guarantee a method to properly parse
  // the base attributes. 
  void parseAttributes(AttributeArray *attrArray);
  void applyAttributes();

  virtual void applyToGridTech();
  virtual void applyToSheetTech();

  virtual LTXConfigAccess * GetConfigAccess() {return _configAccess;}

 public:
  CacheCellWx(BaseTechCell * techHandler, LTXConfigAccess * colorLibrary, int cell_type = WX_META_CELL);
  virtual ~CacheCellWx();

  // each derived class is expected to write its own. I didn't make this
  // pure b/c the base class is used for meta cells
  virtual void Create(AttributeArray *attrArray);
  virtual bool IsComplete() {return m_is_complete;}

  virtual BaseTechCell * GetTechHandler() { return m_techHandler;}
  virtual bool IsTechnology(int tech) ;
  virtual SheetTechCell * GetSheetTechHandler();
  virtual GridTechCell * GetGridTechHandler() ;

  virtual int FetchCellCacheType() {return m_cell_type;} 
  virtual const char * FetchCellDisplayStr() { return m_display_string;}
  virtual const char * FetchCellCmdStr() { return m_cmd_string; }
  virtual const char * FetchCellString( ev_ExprDisplayMode mode);
  virtual int FetchCellDisplayMode() {return m_display_mode;}

  virtual void StoreCellDisplayStr( const char * str );// makes copy of string
  virtual void StoreCellCmdStr( const char * str );// makes copy of string

  virtual const wxshStyles FetchCellStyle();

  virtual char* GetSpareString1() {return m_spare_str1;}
  virtual char* GetSpareString2() {return m_spare_str2;}

  virtual int GetSpare1() {return m_spare_1;}
  virtual int GetSpare2() {return m_spare_2;}
  virtual int GetSpare3() {return m_spare_3;}

  // deprecating this function and making two new functions that are named more appropriately
  // virtual int GetSpare4() {return m_spare_4;}
  virtual int GetBlockId()
  {
      return m_spare_4;
  }

  virtual int GetGroupId()
  {
      return m_spare_4;
  }


  virtual void SetSpare1(int val) { m_spare_1 = val;}
  virtual void SetSpare2(int val) { m_spare_2 = val;}
  virtual void SetSpare3(int val) { m_spare_3 = val;}
  virtual void SetSpare4(int val) { m_spare_4 = val;}

  virtual void zap_cache_cell();
  virtual void zap(); 

  virtual LtxSheetRendererRefData * SheetRendererFactory();
  virtual LtxSheetBoolRendererRefData * SheetBoolRendererFactory();

  virtual wxColour GetColor(int number);
  virtual void DebugDump();
};




class ObjectCacheCellWx : public CacheCellWx
{
 protected:    
  int m_obj_type;
  int m_obj_exists;

  void parseObjAttributes(AttributeArray *attrArray);

  
 public:
  ObjectCacheCellWx(BaseTechCell * techHandler, LTXConfigAccess * colorLibrary);
  virtual ~ObjectCacheCellWx();

  // each derived class is expected to write its own. I didn't make this
  // pure b/c the base class is used for meta cells
  virtual void Create(AttributeArray *attrArray);

  virtual int FetchEvObjType() {return m_obj_type;}
  virtual int FetchObjectExists() {return m_obj_exists;}
};

#ifndef DO_SAUILIB
class ExprCacheCellWx : public CacheCellWx
{
    protected:  

	ExprFundementalType m_fundemental;
	char * m_val_string;
	Boolean m_expr_exists;
	Boolean m_attr_set;
	Boolean m_is_param;
  int m_expr_attr; // 147308 so expression's are associated with matrix attributes

  int m_obj_type; // EXPR_OBJECT_REF needs to know the object type
  int m_enum_index;  // if this is an enum, then this is its index
	TransCounter64 m_tc;

	void parseExprAttributes(AttributeArray *attrArray);
	void applyExprAttributes();

	virtual void applyExprToGridTech();
	virtual void applyExprToSheetTech();

    public:

    ExprCacheCellWx(BaseTechCell * techHandler, LTXConfigAccess * colorLibrary);
    virtual ~ExprCacheCellWx();

	// each derived class is expected to write its own. I didn't make this
	 // pure b/c the base class is used for meta cells
	 virtual void Create(AttributeArray *attrArray);
    
    virtual ExprFundementalType FetchCellExprFund() { return m_fundemental;}
    virtual Boolean FetchCellIsParam() { return m_is_param; } 
   
    virtual Boolean FetchCellExprExists() {return m_expr_exists;}
    virtual void StoreCellExprExists(Boolean exists) { m_expr_exists = exists;}
    
    virtual Boolean FetchCellAttrSet() {return m_attr_set;}
    virtual void StoreCellAttrSet(Boolean set) { m_attr_set = set;}
 
    virtual TransCounter64 FetchCellTC() {return m_tc;}
    virtual void StoreCellTC( int64 tc ) { m_tc = TransCounter64(tc);}
    
    virtual const char * FetchCellValueString() {return m_val_string;}
    virtual void StoreCellValueString(const char * string); // makes copy of string

    virtual int FetchEvObjType() {return m_obj_type;}
    virtual void StoreEvObjType(int obj_type) {m_obj_type = obj_type;}

    virtual int FetchEnumIndex() {return m_enum_index;}
    virtual void StoreEnumIndex(int enum_index) {m_enum_index = enum_index;}

    // 147308 so expression's are associated with matrix attributes
    virtual int FetchExprAttribute() {return m_expr_attr;}
    virtual void StoreExprAttribute(int attr) {m_expr_attr = attr;}

    void zap_cache_cell();
    virtual void zap(); 
	virtual LtxSheetRendererRefData * SheetRendererFactory();
};
#endif

/** wxCacheItem represents a single set of cells. Depending upon
    table orientation, those cells are either a row of cells 
    going across in columns
*/
class wxCacheItem : public pointer_base
{
  wxshStyles m_item_style;
  int      m_item_style_index;
  
  virtual void dealloc_cell ( int item );
  
  virtual void init(); // default initializer. All fields must be initialized to safe values.
 public:
  
  wxCacheItem();
  virtual ~wxCacheItem();
  
  virtual CacheCellWx * GetCell(int item);
  virtual void SetCell(CacheCellWx * cell, int item); // cell==NULL deletes current cell, it owns cell now    
  virtual void ZapItem();     // deletes all cells in the item 
  
  virtual void SetItemStyleIndex(int style_index) {m_item_style_index = style_index;}
  virtual int GetItemStyleIndex( ) { return m_item_style_index; }
  virtual const wxshStyles GetItemStyle() { return m_item_style; }
  virtual void SetItemStyle(const wxshStyles style);
};


/** CacheTableWx represents either a row oriented or column 
    oriented table of cache cells.  That is it is an array of
    rows or columns. All accesses should use the spreadsheet's
    row and columns. Based upon the orientation, the table will
    convert to element and item where item is either the row 
    of cells or column of cells. Element specifies the particular
    cell in the item.  -- thanks eclipse. Note that the cells
    are lazily filled meaning not until asked for it.
*/
class CacheTableWx : public pointer_base
{
  WX_CACHE_ORIENTATION m_orientation;
    
  virtual wxCacheItem * get_item(int item);
  virtual void dealloc_item( int item );
    
  virtual int SSToElement(int ss_row, int ss_col); // get the element number based on orientation
  virtual int SSToItem(int ss_row, int ss_col); // get the item number based on orientation
    
 public:
        
  CacheTableWx(WX_CACHE_ORIENTATION orientation = WX_ROW_ORIENTATION);
  virtual ~CacheTableWx();
    
  virtual WX_CACHE_ORIENTATION GetOrientation() { return m_orientation;} // not sure why you would need this
  // publicly know,but in case        
  virtual CacheCellWx * GetCell(int ss_row, int ss_col);
  virtual void SetCell(CacheCellWx * cell, int ss_row, int ss_col);
    
  // These functions require knowledge of what the orientation of your table is. The 
  // set of cells represented by the CacheItem can have a style or style index which
  // can be stored and fetched as your application sees fit
  virtual void SetItemStyleIndex(int style_index, int item);
  virtual int GetItemStyleIndex( int item ); // -1 if not found
  
  virtual void SetItemStyle( wxshStyles style, int item);
  virtual const wxshStyles GetItemStyle( int item ); // NULL if not found
    
  virtual void Zap(); // zap everything
  virtual void ZapCell(int ss_row, int ss_col) { SetCell(NULL, ss_row, ss_col);}
  virtual void ZapRows(int from_row, int to_row);
};

// one to one mapping to the cachetable    
class SheetAdapterWx
{
  LTXSheetCacheTable * _sheetTable;
     
 public:
    
  SheetAdapterWx();        
  virtual ~SheetAdapterWx();

  virtual LTXSheetCacheTable * GetSheetTable() {return _sheetTable;}
  virtual void SetSheetTable(LTXSheetCacheTable *tbl) { _sheetTable = tbl;}

  virtual int SSRowToCache(int ss_row)
  { return ss_row;}
  virtual int SSColToCache(int ss_col)
  { return ss_col;}

  // converts both the spreadsheet row and column to the appropriate cache row and column
  // return true if both cache_row and cache_col are NOT -1. Returns false otherwise.
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

};




 
/// base class for a sheet table that supports a 
/// cache table too.
class LTXSheetCacheTable : public wxSheetTable
{
 protected:
  CacheTableWx *_cacheTable;  // ltx cachetable 
  SheetAdapterWx *_sheetAdapter; // table doesn't own the adapter
  LTXConfigAccess *_configAccess; // table doesn't own the access

  // this is used to tell the normal table's GetValue to actually return the expression string.
  bool m_in_copy_mode;

  wxSheetCoords		m_edit_coords;
  
  wxArrayInt _UserWidths; // stores the user's manual changes to the columns
#if 0
  wxArrayString _DefaultChoices; // empty array of strings
#endif

 public:
  LTXSheetCacheTable();
  virtual ~LTXSheetCacheTable();
  virtual int GetNumberRows();
  virtual int GetNumberCols();

/**
 * Support for the formula bar buffering
 */
  void SetEditMode(const wxSheetCoords& coords) {m_edit_coords = coords;}
  bool IsEditMode(const wxSheetCoords& coords) {return m_edit_coords == coords;}

/** 
 * Support for tool kit CCP
 */
  void BeginCopy() {m_in_copy_mode = true;}
  void EndCopy() {m_in_copy_mode = false;}
  bool InCopyMode() {return m_in_copy_mode;}

/**
 * Support for the user's column width changes
 */
  
  wxArrayInt& GetUserColumnWidths() {return _UserWidths;}
  // fills the _userwidths array with -1 if new_size > old size or truncates if old_size > new_size
  virtual void ResizeUserColumnWidths(int new_size);
  /// default does nothing. It is up to the derived class to act appropriately
  virtual void UserChangedColumnWidth() {}
  /// calls UserChangedColumnWidth after recording the change
  virtual void SetUserColumnWidth(int col, int new_size); 
  /// empties the UserWidths wxArrayInt
  virtual void ClearUserColumnWidths() {_UserWidths.Empty();}

  virtual LTXConfigAccess * GetConfigAccess() {return _configAccess;}
  virtual void SetConfigAccess(LTXConfigAccess* configAccess) {_configAccess = configAccess;}

#if 0
  /// derived table should have its own function to return the coords filtered choice list
  virtual wxArrayString& GetCellChoices(const wxSheetCoords& coords) {return _DefaultChoices;}
#endif 
  virtual bool CanSetValueAs( const wxSheetCoords& , const wxString& typeName )
  {return typeName == wxSHEET_VALUE_STRING;}

/**
* Needed to support the formula's bar editing and the cell
* showing the changes Remember that the editing occurs in the
* text control and therefore the cell doesn't have an editor so
* I can't verify that the cell is in edit mode via checking it's
* attribute.
*/
  

  virtual SheetAdapterWx * GetSheetAdapter() {return _sheetAdapter;}
  virtual void SetSheetAdapter(SheetAdapterWx * adapter) { _sheetAdapter = adapter;}

  virtual void SetValue( const wxSheetCoords&, const wxString& ); 
  virtual void SetValue( const wxSheetBlock&, const wxArrayString & );
  
  /// returns the display string...
  virtual wxString GetValue( const wxSheetCoords& coords );

  /// returns the command line string... this is the string that they should edit
  virtual wxString GetString( const wxSheetCoords& coords );
  /// Set the stored buffer string
  virtual void SetString(const wxSheetCoords&, const wxString&);
  virtual void ResetString(){}

  virtual bool IsEmptyCell( const wxSheetCoords& );
  virtual void SetCacheTablePtr ( CacheTableWx * );  
  virtual CacheTableWx *GetCacheTablePtr() { return _cacheTable; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual void makeCell( int  , int   ) { }
  virtual CacheCellWx * makeCacheCell( int  , int   ) { return NULL;}

protected:

    DECLARE_ABSTRACT_CLASS(LTXSheetCacheTable);
    DECLARE_NO_COPY_CLASS(LTXSheetCacheTable)

};

class LTXSheetAttrProvider : public wxSheetCellAttrProvider 
{
 protected:
  LTXSheetCacheTable  *_gridtable;  // pointer to the data table to call MakeCell()
								 
 public:
  LTXSheetAttrProvider();
  virtual ~LTXSheetAttrProvider();

  virtual void SetGridTablePtr ( LTXSheetCacheTable *gtptr ) { _gridtable = gtptr; }

  virtual CacheTableWx * GetCacheTablePtr(); // reaches into _gridtable to get the cachetable
  virtual LTXSheetCacheTable* GetGridTablePtr ( ) { return _gridtable; }
  virtual SheetAdapterWx * GetSheetAdapter(); // reaches into _gridtable to get the adapter

  virtual wxSheetCellAttr GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind);
};


class CacheDisplayRow
{
  int m_cache_row;
  int m_start_cache_col;
  int m_end_cache_col;

public:
  	CacheDisplayRow(int cache_row, int start, int end);
	  virtual ~CacheDisplayRow(){};

    int GetCacheRow() {return m_cache_row;}
    int GetCacheCol(int ss_col);

	void DebugDump(int group_row);
};

WX_DECLARE_OBJARRAY( CacheDisplayRow*, CacheRowArray ); 

/// This doesn't store groups. Rather, it stores landmarks of the groups 
/// contained in the in focus test object
class CacheDisplayGroup 
{
  int m_ss_row_start; // know where the ss rows start
  int m_ss_row_end;   // convenience variable so we can determine if a ss_row is in this group

  int m_starting_row; // where the first cache row is for this group
  int m_ending_row;   // where the last cache row is for this group - inclusive

  int m_last_col_index; // this is the last column handled for this group (inclusive)
  int m_group_id;     // block heading rows have group id = -1
  bool m_block_heading;

  bool m_state;       // true if the group is open, false if closed
  bool m_wrapped;     // true if the group belongs to a wrapped block false otherwise
  CacheRowArray m_row_array;  // this is our calculated display rows
  wxArrayInt m_column_heights; // array of column heights corresponding to the cache columns NOT display columns

  void releaseDisplayRows();  // empty the display row array
  bool hasEntry(int col, int num_cols, int row);

public:
  CacheDisplayGroup(int id, int start_cache_row, bool setIt) 
        : m_block_heading(setIt), m_group_id(id), m_starting_row(start_cache_row), 
          m_ending_row(-1),m_ss_row_start(-1), m_ss_row_end(-1), m_last_col_index(0), m_wrapped(false),
          m_state(false) {}
  virtual ~CacheDisplayGroup(){releaseDisplayRows();}

  void AddDisplayRow(int cache_row, int cache_start_col, int cache_end_col);
  void IncDisplayColumnHeight(int cache_col);
  bool HasGroupHeight();
  void SetGroupHeight(const wxArrayInt& groupHeight);

  int GetDisplayRowCount();
#ifdef UNUSED_IDE_LIB_CODE
  int GetDisplayColCount();
#endif // UNUSED_IDE_LIB_CODE
  int CalculateDisplayRows(int starting_ss_row);

  int GroupId() const  {return m_group_id;}

  bool IsBlockHeading() const {return m_block_heading;}
  void SetBlockHeading(bool blockHeading) {m_block_heading = blockHeading;}

  bool IsOpen() const {return m_state;}
  void SetState(bool state) { m_state = state;}

  bool IsWrapped() const {return m_wrapped;}
  void SetWrapped(bool wrapIt) {m_wrapped = wrapIt;}

  void SetMaxColumn(int max_group_column) {m_last_col_index = max_group_column;}
  void SetEnding(int cache_row) {m_ending_row = cache_row;}

  ///< returns the number of cache rows that are handled by this group
  int GetNumCacheRows() { return m_ending_row - m_starting_row + 1;}
  ///< returns the number of cache columns that are handled by this group
  int GetNumCacheCols() {return m_column_heights.GetCount();}

  bool Contains(int ss_row);

/**
 * CacheDisplayGroup::SSCoordsToCacheCoords converts the given row and column to where the cache
 * table coordinates. 
 * 
 * @param ss_row    Sheet or Tree row
 * @param ss_col    Sheet or Tree column
 * @param cache_row reference to the cache_row. On return, this is set to the row coordinate of the cache cell.
 * @param cache_col reference to the cache_col. On return, this is set to the col coordinate of the cache cell.However, if the column is beyond what is handled by this diplay row, then it returns -1.
 * 
 * @return bool True if both cache_row and cache_col are > -1.
 */
  bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  CacheDisplayRow * GetDisplayRowByIndex(int index);

  void DebugDump();
};

WX_DECLARE_OBJARRAY( CacheDisplayGroup*, CacheDisplayGroupArray ); 



/**
 * This represents the object's blocks as key landmarks. this
 * helps us in building the wrapping map and the spanning
 * blocks. It provides landmarks to the groups and the parameter
 * banks.
 * It contains all of the landmarks in a test object regardless
 * to the blocks. block headings are treated as groups.
 */
class CacheDisplayWrapper
{
  CacheDisplayGroupArray m_group_array;
  int m_num_rows;
  int m_num_cols; // max width for the whole display

public:
  CacheDisplayWrapper(): m_num_rows(0), m_num_cols(0){}
  virtual ~CacheDisplayWrapper(){Flush();};

  virtual void Flush();
  virtual void AddGroup(CacheDisplayGroup *pg) {m_group_array.Add(pg);}
  virtual int GetNumDisplayRows() {return m_num_rows;}
  virtual int GetNumDisplayCols() {return m_num_cols;}


  /**
   * returns the number of groups in the group array.
   * 
   * @return 
   */
  virtual int GetNumGroups() { return m_group_array.GetCount();}
  /**
   * GetDisplayGroup gets the display group at the given index. It returns NULL if group is out of bounds.
   * 
   * @param group  index for the group to get.
   * 
   * @return Ptr to display group or NULL
   */
  virtual CacheDisplayGroup* GetDisplayGroup(int group);

  virtual void CalculateDisplay(int max_ss_col);
  virtual bool SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col);

  virtual void DebugDump();
};

#endif // SHEET_WORKS_HXX
