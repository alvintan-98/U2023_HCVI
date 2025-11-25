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
// Copyright (C) LTX 2001
 

#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#include <X11/IntrinsicP.h>
#include <X11/keysym.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#include <Xm/DragDrop.h>
#include <Xm/AtomMgr.h>

#include <Xm/CutPaste.h>
  #ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmDrawingArea_h
#include <Xm/DrawingA.h>
#endif
#include <Xm/DrawnB.h>
#include <Xm/ComboBox.h>
#include <Xm/SSpinB.h>
#include <Xm/ScrollBar.h>
#include <Xm/Scale.h>
#include <Xm/TextF.h>
#include <SaUi_Utility.hxx>
#include <spreadsheet.hxx>
#include <globalWid.hxx>
#include <char_list_xt.hxx>
#include <evm_fast_help.hxx>
#include <SciPlot.h>


#define ENUM_DELIMITER '=' // 126603
#define OBJECT_NAME_LENGTH 128
#define NUM_STYLES 50
#define HEADER_ROW  1 
#define LOCAL_STORE 1024

///
/// sorting controls 126497 (from packageTool)
///
#define SORT_NOT    0  // unknown, once youre sorting, youre doomed to forever sort.
#define SORT_NATIVE 1  // a column specific native sort.
#define SORT_STRING 2  // simp strcmp
#define SORT_TOMMIE 3  // a special sort which does alphanumerics better

enum sort_column
{
  controls_name,    // string name of control
  controls_type,    // string
  controls_x,       // int
  controls_y,       // int
  controls_width,   // int
  controls_height,  // int
  controls_simenum, // string
  graphics_type,    // string
  graphics_string,  // string
  graphics_x,       // int
  graphics_y,       // int
  graphics_x2,      // int
  graphics_y2,      // int
  graphics_tag,     // int
  components_name,  // string
  components_x,     // int
  components_y      // int
};


void AddToolTip ( Widget widget, const char* tip ); 
 
// define the attributes for graphics elements

#define SHAPE_SOLID        0
#define SHAPE_DOT          1
#define SHAPE_TRANSPARENT  2

#define FONTFAMILY_DEFAULT      0
#define FONTFAMILY_DECORATIVE   1
#define FONTFAMILY_ROMAN        2
#define FONTFAMILY_SCRIPT       3
#define FONTFAMILY_SWISS        4 
#define FONTFAMILY_MODERN       5
#define FONTFAMILY_TELETYPE     6

//char_list string indexes
#define DIA_INSTRUMENT 0
#define DIA_PINMAP     1
#define DIA_HISTORY    2
#define DIA_REVISION   3

#define CON_TYPE       0
#define CON_ID         1
#define CON_NAME       2 
#define CON_X1         3 
#define CON_Y1         4 
#define CON_X2         5 
#define CON_Y2         6 
#define CON_TOOLTIP    7
#define CON_CWIDTH     9  // combo/choice/spin characters displayed
#define CON_STRINGS    8  // simulate only combo/choice/spin strings
  
#define PIC_NAME       0
#define PIC_OFFX       1
#define PIC_OFFY       2

#define ELM_TYPE       0
#define ELM_VISIBLE    1
#define ELM_COLOR      2
#define ELM_STYLE      3
#define ELM_WIDTH      4
#define ELM_FILL       5
#define ELM_FAMILY     6 
#define ELM_POINTS     7 
#define ELM_STRING     8 
#define ELM_X1         9  
#define ELM_Y1         10
#define ELM_X2         11
#define ELM_Y2         12 
#define ELM_TAG        13
#define ELM_OFFX       14
#define ELM_OFFY       15
 
#define USR_COLORD     0
#define USR_COLOR1     1
#define USR_COLOR2     2
#define USR_COLOR3     3
#define USR_COLOR4     4
#define USR_COLOR5     5

#define EVM_FGSHADE_DEFAULT 0
#define EVM_FGSHADE_UNIFORM 1
#define EVM_FGSHADE_STORED  2

#define EVM_BGSHADE_DEFAULT  0
#define EVM_BGSHADE_USR1     1
#define EVM_BGSHADE_USR2     2
#define EVM_BGSHADE_USR3     3
#define EVM_BGSHADE_USR4     4
#define EVM_BGSHADE_USR5     5 
#define EVM_BGSHADE_READONLY 6
#define EVM_BGSHADE_UNIFORM  7
#define EVM_BGSHADE_APPLY    8
#define EVM_BGSHADE_ERROR    9
#define EVM_BGSHADE_STORED   10 

enum control_type
{
  ct_pushbutton,   // generic pushbutton
  ct_checkbutton,  // generic checkbox
  ct_choice,       // option menu
  ct_combo,        // combo box
  ct_list,         // listbox
  ct_spinbox,      // spinbox numeric
  ct_spintext,     // spinbox list
  ct_text,         // text 
  ct_custom,       // drawnbutton + graphics
  ct_label,        // label status display
  ct_led,          // boolean LED type status display ?
  ct_plot,  // sciplot plotting display
  ct_table,         // a table (aka spreadsheet)
  ct_last
};

enum dc_elem_type
{
  dc_elem_point = 0,  
  dc_elem_line,
  dc_elem_circle,
  dc_elem_rect,
  dc_elem_text,
  dc_elem_dot,
  dc_elem_last
};

class x11font_list;

// cached Xll font container
class x11font
{
protected :
  int font_family;   // font attributes 
  int font_points;   // to determine which 
  //int font_style;    // font is created
  XFontStruct* actual_font;  // font actual value 
  Display *cached_dp; // needed for font creation
public :
  x11font( Display * );
  ~x11font();
  x11font ( const  x11font & );
  void alloc_font ( int, int );
  XFontStruct* get_font();
  int am_i ( int, int );
};

// expandable array of X11 specific fonts
class x11font_list : public pointer_base  
{
 protected :
  x11font *alloc_node ( Display * );
  void dealloc_node ( int at_index );
  const x11font *get_font ( int ) const;
 public :
  x11font_list();
  x11font_list( const x11font_list & );
  virtual ~x11font_list ();
  void Zap(); 
  x11font *get_font ( int, int );
  XFontStruct* obtain_fontstruct (Display*, int, int );
};

// a graphic primitive for wxWidgets
class dc_elem
{
 protected:
  dc_elem_type elem; // what it is
  int visible;  // draw enable 
  int color;    // element (foreground) color
  int style;    
  int fill;  
  int width;  
  int family; 
  int points;
  int fstyle;
  char *string;    // string to display
  char *tag;       // for grouping, realtime changes
  int x1,y1,x2,y2; // basic coordinates
  int offx, offy;  // group offset 
  void set_tag ( const char *);
  int hider;  // gr support
  int m_selected; // 126497 select support
  
 public:
  dc_elem();
  dc_elem( char_list * );
  ~dc_elem();
  dc_elem ( const dc_elem & ); // copy constructor
  const dc_elem& operator= (const dc_elem &); // assign operator 

  void set_data (char_list *);
  void set_brush ( int, int );
  void set_pen ( int, int, int );
  void set_font ( int, int, int );
  void set_offsets ( int xx, int yy );
  void make_text ( int, int, const char* );
  void make_dot ( int, int );
  void make_point ( int, int );
  void make_line ( int, int, int, int);
  void make_circle ( int, int, int, int);
  void make_rect ( int, int, int, int);
  void render ( Widget, x11font_list* );
  void output_xml ( FILE *, int );
  void set_string ( const char *);
  const char* to_string ( int );
  void from_string ( int, const char* );
  void set_visible ( int );
  int get_visible();
  void set_color ( int );
  int get_color();
  void set_group_tag( const char *);
  const char *get_group_tag();
  void set_attr ( int lwidth, int pfill, int style );
  
  static const char* type_to_str ( dc_elem_type ); // enum type conversion
  static dc_elem_type str_to_type ( const char* );
  static const char* style_to_str ( int ); // graphics style conversions
  static int str_to_style ( const char* );
  static const char* family_to_str ( int ); // font family conversion
  static int str_to_family ( const char* );
  static const char* index_to_str ( int ); // index conversion
  static int str_to_index ( const char* );
  static const char* color_to_str ( int ); // index conversion
  static int str_to_color( const char* );

  int get_x1() { return x1; }  // gr interactive support
  int get_y1() { return y1; }
  int get_x2() { return x2; }
  int get_y2() { return y2; }
  void set_coords( int v1, int v2, int v3, int v4 ) { x1=v1; y1=v2; x2=v3; y2=v4; }
  dc_elem_type get_type() { return elem; } // what it is
  void set_hider ( int value ) { hider = value; }
  int get_hider() { return hider; }
  const char *get_string() { return string; }
  XFontStruct *get_font(Widget);
  void set_fill ( int vv ) { fill=vv; }
  void set_lwidth ( int vv ) { width=vv; }
  void set_family ( int vv ) { family=vv; }
  void set_points ( int vv ) { points=vv; }
  void set_style ( int vv ) { style=vv; }

  void set_select() { m_selected = true; } // 126497 select supports 
  void set_unselect() { m_selected = false; } // 126497 select supports 
  int get_select() { return m_selected; }
};

// expandable array of dc_elems
class elem_list : public pointer_base  
{
protected :
  int last_add;
  dc_elem *alloc_node ();
  void dealloc_node ( int at_index );
public :
  elem_list();
  elem_list( const elem_list & );
  virtual ~elem_list();
  void Zap(); 
  const dc_elem* get_elem ( int ) const;
  dc_elem* get_elem ( int );
  int append_elem();
  int add_elem (dc_elem *);
  void output_xml ( FILE *, int );
  void remove_elem( int ); 
  void change_group_color ( const char *tag, int color_index );
  void change_group_visible ( const char *tag, int vis );

  int close_to (int, int, int *dx );  // gr interactive support
  void move_rows ( int fromRow, int toRow, int targetRow); // 8-25-06 VG

  void sortit( sort_column sort_type ); // 126497
  void clear_selects(); // 126497 clears select on internal objects
};

// class that is a collection of dc_elems
class dc_picture
{
protected :
  elem_list *igraphics;     // array of dc_elems
  //  x11font_list *fonts;      // expanding list of fonts
  int offsetx, offsety;     // offset for group of dc_elems
  char * name;              // name of the group
  int drawit;               // render control
  int ex,ey;  // extents for bounding box
  int m_selected; // 126497 select support
 public:
  dc_picture( const char *name = NULL );
  dc_picture( char_list * );
  dc_picture( const dc_picture & );
  ~dc_picture();
  const dc_picture& operator= (const dc_picture &); // assign operator 

  int get_offx() { return offsetx; }
  int get_offy() { return offsety; }
  void add_elem( dc_elem *);
  int get_num();
  void set_offsets ( int xx, int yy );
  void render ( Widget );
  const char *get_name();
  void set_name( const char * );
  void set_data (char_list *);
  void output_xml ( FILE *, int );
  void set_draw_enable (int);
  int get_draw_enable();
  dc_elem* get_elem ( int );
  void remove_elem ( int );
  void append_elem( dc_elem *);
  void change_group_color ( const char *tag, int color_index );
  void change_group_visible ( const char *tag, int vis );
  
  static const char* index_to_str ( int ); // index conversion
  static int str_to_index ( const char* );

  elem_list *get_elems() { return igraphics; }  // gr support
  void render_elem ( Widget, int ); 

  int get_ex(); // extents of contained graphics
  int get_ey();
  void set_select(); // 126497 select supports 
  void set_unselect(); // 126497 select supports 
  int get_select() { return m_selected; }
  void clear_selects(); // 126497 clears select on internal elem_list
};

// expandable array of dc_elems
class picture_list : public pointer_base  
{
protected :
  int last_add;
  dc_picture *alloc_node ();
  void dealloc_node ( int at_index );
public :
  picture_list();
  picture_list( const picture_list & );
  virtual ~picture_list();
  void Zap(); 
  dc_picture* get_picture ( int );
  const dc_picture* get_picture ( int ) const;
  int append_picture();
  int add_picture(dc_picture*);
  dc_picture* find_picture ( const char * );
  void output_xml ( FILE *, int );   
  void remove_picture( int );
  void render ( Widget widget, int drawit = True );
  void render_pic_elem ( Widget widget, int pix, int elm );

  int close_to (int, int, int *dx );  // gr interactive support
  void move_rows ( int fromRow, int toRow, int targetRow); // 8-25-06 VG
  void sortit( sort_column sort_type ); // 126497
  void fixit(); // used to find diagram after the sort and move it back to 0.
  void clear_selects(); // 126497 clears select on internal objects
};

 
// wrapper around wxWidget controls for xml loading ( kind of like an evm_shadow_menu )
// and for caching depending on the view type. Different things
// are used for a spreadsheet vs. a block diagram and since the
// views are dynamic, the creation information must be persistant.
class control
{
protected :
  Widget controlx;
  control_type itype;
  char *iname;
  char *ivalue;
  char *itip;
  long iid;
  int ix1,iy1,ix2,iy2;
  picture_list *custom_content;  // for custom controls
  int custom_state; // for custom control
  int shade_fg, shade_bg;  // for status changes
  int cwidth; // for creation, number of chars to display in combo/choice/spin
  char *simstr; // for simulating enum strings
  int m_selected; // 126497 select support
public:
  control();
  control( char_list * );
  control( const control & );
  ~control();
  const control& operator= (const control &); // assign operator 
  void set_data (char_list *);
  void set_control ( Widget );
  Widget get_control();
  void set_type ( control_type );
  control_type get_type();    
  const char *get_type_string();
  void set_name(const char *);
  const char *get_name();
  void set_value(const char *str, int update = 0 );
  const char *get_value();
  void set_tooltip(const char *);
  const char *get_tooltip();
  void set_id( long );
  long get_id();

  void set_geo ( int,int,int,int );
  int get_x1();
  int get_y1();
  int get_x2();
  int get_y2();
  void manifest_control ( Widget parent, XtPointer data, XtCallbackProc callback );
  
  picture_list *get_custom_pictures(); // custom drawing content
  int get_custom_state();
  void set_custom_state ( int );
  void inc_custom_state ();
  
  void output_xml ( FILE *, int );
  void set_shade ( int, int );
  int get_shade( int );
  
  void set_strings ( char_list * ); // for list variants
  void set_strings ( int, const char ** ); // for list variants
  void set_cwidth (int);
  int get_cwidth();
  void set_simstr(const char *);
  const char *get_simstr();

  static const char* type_to_str ( control_type ); // enum type conversion
  static control_type str_to_type ( const char* );
  static const char* index_to_str ( int ); // index conversion
  static int str_to_index ( const char* );

  void set_select() { m_selected = true; } // 126497 select supports 
  void set_unselect() { m_selected = false; } // 126497 select supports 
  int get_select() { return m_selected; }

  void update_simstr(); //126603 make enum changes happen on change 
};

// expandable array of controls
class control_list : public pointer_base  
{
protected :
  int last_add;
  control *alloc_node ();
  void dealloc_node ( int at_index );
public :
  control_list();
  control_list( const control_list & );
  virtual ~control_list();
  void Zap(); 
  void remove_control ( int );
  control* get_control ( int );
  const control* get_control ( int ) const;
  int append_control();
  int add_control(control*);
  control* find_control ( int );
  control* find_control ( const char * ); 
  control* find_control ( Widget ); 
  void output_xml ( FILE *, int );
  void manage_all ( int state );

  int close_to (int, int, int *dx ); // gr interactive support
  void move_rows ( int fromRow, int toRow, int targetRow); // 8-25-06 VG
  void sortit( sort_column sort_type ); // 126497
  void redo_widgets();
  void clear_selects(); // 126497 clears select on internal objects
};

// progress widget intelligence
void evm_set_led_value ( Widget, int ); 
void evm_draw_led ( Widget );
void evm_led_expose ( Widget, XtPointer, XtPointer );
void evm_set_progress_value ( Widget, int ); 
void evm_draw_progress ( Widget );
void evm_progress_expose ( Widget, XtPointer, XtPointer );
void evm_draw_custom ( Widget widget, control *controlx);
void evm_custom_expose ( Widget, XtPointer, XtPointer );

Pixel name_to_pixel ( const char *name );

// block diagram view system
class block_document
{
protected:  
  control_list *controls;
  picture_list *pictures;
  char_list *data;
  Widget canvas;
  x11font_list *fonts;

public:
  
  block_document ( Widget );
  block_document ( const block_document& );
  ~block_document ();
  
  control_list *get_controls();
  picture_list *get_pictures();
  x11font_list *get_fonts(); // lag removal

  void Zap();  // clear out all data and sit there.
  void set_data ( char_list * );
  char_list *get_data();
  Widget get_canvas();
  void set_canvas ( Widget );
  void manifest_controls();
  void output_xml ( FILE *, int );
  void refresh_controls(int check_for_change=False ); // check_for_change for workproc
  static void widget_callback(Widget, XtPointer, XtPointer );

  // library access 

  const control* copy_control ( int ) const;
  const dc_picture* copy_picture ( int ) const;
  void paste_control ( const control & );
  void paste_picture ( const dc_picture & );

  void set_show_controls ( int );
  void set_show_components ( int );
  void set_show_graphics ( int );

  void clear_selects(); // 126497 clears select on internal lists
};


class combodata
{
protected :
  char **combolist;
  int numlist;
public:
  combodata();
  virtual ~combodata();
  void create_list ( int num );
  void set_entry ( int, const char* );
  const char *get_entry ( int );
  const char **get_list();
  int entry_to_index ( const char *);
  int get_length();
  void Dump();
};

// expandable array of combodatas
class combo_list : public pointer_base  
{
protected :
  combodata *alloc_node ();
  void dealloc_node ( int at_index );
public :
  combo_list();
  virtual ~combo_list();
  void Zap(); 
  combodata* get_combodata ( int );
  int set_combodata(int, combodata*);

  void create_list ( int, int );  // convience routines
  int get_length (int);
  void set_entry ( int, int, const char* );
  const char* get_entry ( int , int );
  const char **get_list (int);
  int entry_to_index ( int, const char*);
};

// doesn't do much, just something to stick into the widget
class BareInterface : public SpreadsheetInterface
{
public:
    BareInterface();
    ~BareInterface(){}

    Boolean StoreCellText(int, int, const char*, char, SHUndoEvent*){return True;}
    char *FetchCellText(int, int, Boolean, Boolean){return SHStrDup("");}
    void FetchCellStyle(int, int, SHStyleData *){return;}
};


// define an element to put in the selection list

#define SEL_NONE  0
#define SEL_CEDIT 1
#define SEL_GEDIT 2
#define SEL_PEDIT 3

class SelEntry // 126497 
{
protected :
  int m_tab; // origin spreadsheet
  int m_elem_handle; // item in sheet
public:
  SelEntry ( int tab, int handle ) : m_tab (tab), m_elem_handle(handle) { }
  virtual ~SelEntry() { m_tab = SEL_NONE; m_elem_handle = -1; }
  void SetEntry ( int tab, int handle ){ m_tab=tab; m_elem_handle=handle; }
  void SetTab ( int tab ) {  m_tab = tab; }
  int GetTab () { return m_tab; }
  void SetHandle ( int handle ) { m_elem_handle = handle; }
  int GetHandle() { return m_elem_handle; }
};



// column defs
#define CEDIT_NAME   0
#define CEDIT_TYPE   1
#define CEDIT_VALUE  2
#define CEDIT_X      3
#define CEDIT_Y      4
#define CEDIT_WIDTH  5
#define CEDIT_HEIGHT 6
#define CEDIT_CSTATE 7
#define CEDIT_TOOLTIP 8
#define CEDIT_CWIDTH  9
#define CEDIT_SIMSTR 10

// edit controls view 
class ceditSheet : public SpreadsheetInterface
{
protected:
  UndoList sheetUndoList;
public:
  ceditSheet();
  ~ceditSheet();
  // sheet i/o
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent*);
  char *FetchCellText(int row, int col, Boolean useValue=True, Boolean isCellOp=True);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void clear_undo_list();
  void set_instrument ();
  void move_selected_rows ( int xdir, int ydir );
  void align_selected_rows ( int adir );
  void delete_selected_rows();
  shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow); //8-25-06 VG

  void SelectionChange(); // 126497 
  void sort_selected_col(); // 126497 
  void resync_size();
};


// edit controls view 
class geditSheet : public SpreadsheetInterface
{
protected:
  UndoList sheetUndoList;
public:
  geditSheet();
  ~geditSheet();
  // sheet i/o
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent*);
  char *FetchCellText(int row, int col, Boolean useValue=True, Boolean isCellOp=True);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void clear_undo_list();
  void set_instrument ( );
  void move_selected_rows ( int xdir, int ydir );
  void align_selected_rows ( int adir );
  void delete_selected_rows ();
  void append_graphic ( const char * );
  shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow); //8-25-06 VG

  void SelectionChange(); // 126497 
  void update_graphics(); 
  void sort_selected_col(); // 126497 
  void EntryCellChange( int row, int col ); // 126497 
  void resync_size();

};

// edit picture view 
class peditSheet : public SpreadsheetInterface
{
protected:
  UndoList sheetUndoList;
public:
  peditSheet();
  ~peditSheet();
  // sheet i/o
  Boolean StoreCellText(int, int, const char*, char, SHUndoEvent*);
  char *FetchCellText(int row, int col, Boolean useValue=True, Boolean isCellOp=True);
  void FetchCellStyle(int row, int col, SHStyleData *style);
  void clear_undo_list();
  void set_instrument ();
  void move_selected_rows ( int xdir, int ydir );
  void align_selected_rows ( int adir );
  void delete_selected_rows ();
  void append_pictures ( const char * );
  shDragResult ProcessRowDrag(int fromRow, int toRow, int targetRow); //8-25-06 VG

  void SelectionChange(); // 126497 
  void sort_selected_col(); // 126497 
  void resync_size();
};

#endif
