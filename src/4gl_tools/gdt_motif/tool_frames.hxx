////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2006 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 2-9-95 VG

#ifndef _tool_frames_hxx_
#define _tool_frames_hxx_

#define XLIMIT 2400 // this sets the width of the displayed GDT panel(SPR115496)
#define YLIMIT 1000

#ifndef _STDIO_H
#include <stdio.h>
#endif
#ifndef _STDLIB_H
#include <stdlib.h>
#include <stdlib.h>
#endif
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif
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
#ifndef _XmComboBox_h
#include <Xm/ComboBox.h>
#endif
#ifndef _SSpinB_h
#include <Xm/SSpinB.h>
#endif
#ifndef _XmTextF_h
#include <Xm/TextF.h>
#endif
#ifndef _XmDButton_h
#include <Xm/DrawnB.h>
#endif
#ifndef _XmScrollBar_h
#include <Xm/ScrollBar.h>
#endif
#ifndef _XmScale_h
#include <Xm/Scale.h>
#endif
#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif
#ifndef EVM_MULTIMENU_HXX
#endif
#ifndef _motif_common_hxx_
#endif
#ifndef _ev_motif_common_hxx_
#endif
#ifndef _POINTER_BASE_
#endif
#ifndef _char_list_hxx_
#include <string.h>
#endif
#ifndef EVM_TOOLBAR_HXX
#endif
#ifndef EVM_FAST_HELP_HXX
#endif
#ifndef Spreadsheet_H
#endif
#ifndef _SCIPLOT_H
#endif
#ifndef XmlParse_INCLUDED
#include "expat.h"
#endif

#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#include <globalWid.hxx>

#ifndef EVM_TAB_MANAGER_HXX
#include <evm_tab_manager.hxx>
#endif

#ifndef EV_TREE_HXX
#endif

#ifndef CACHE_TABLE_HXX
#include <CacheTable.hxx>
#endif

#ifndef _TOOLBARS_HXX_
#include <toolbars.hxx>
#endif

//  #####  ######  #######
// #     # #     #    #
// #       #     #    #
// #  #### #     #    #
// #     # #     #    #
// #     # #     #    #
//  #####  ######     #   gdt panel in hardwareTool 1/31/06 VG

#ifndef EVO_GDT_HXX
#include <EVO_GDT.hxx>
#endif
#include <string>
#include <vector>

class gdt_tree_house;
class generic_instrument;
class utl_instrument;

#define MAX_VISABLE_SITES 32

extern gdt_help *fhelp;
void AddGdtTip ( Widget widget, const char* tip );

#define NUM_STYLES 50
#define LEVEL_QUANTA   16
#define GROW_BY_SIZE 25
#define NUM_ESTYLES 20
#define ENUM_DELIMITER '='  // 126603

// defines for the pin finder's spawning context
#define PIN_FINDER_APPEND 0
#define PIN_FINDER_REPLACE PIN_FINDER_APPEND+1

//=================================================================
// define the attributes for graphics elements
//=================================================================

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

//=================================================================
//char_list string indexes
//=================================================================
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

// to tell the emun cache to use this
// enum for all pins instead of per pin.
#define ALL_COMBO_PINS -2
extern Gcm* gcm;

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

extern Boolean autoGoToDiagram;

class generic_instrument;
class x11font_list;
class cSheet;

//=================================================================
// cached Xll font container
//=================================================================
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
  void alloc_font ( int, int );
  XFontStruct* get_font();
  int am_i ( int, int );
};

//=================================================================
// expandable array of X11 specific fonts
//=================================================================
class x11font_list : public pointer_base
{
protected :
  x11font *alloc_node ( Display * );
  void dealloc_node ( int at_index );
public :
  x11font_list();
  virtual ~x11font_list ();
  x11font *get_font ( int, int );
  XFontStruct* obtain_fontstruct (Display*, int, int );
};

//=================================================================
// a graphic primitive for wxWidgets
//=================================================================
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
  void set_string ( const char *);
  void set_tag ( const char *);

public:
  dc_elem();
  dc_elem( char_list * );
  ~dc_elem();
  dc_elem ( const dc_elem & ); // copy constructor
  void set_offsets ( int xx, int yy );
  void render ( Widget, x11font_list* );
  void output_xml ( FILE *, int );
  void set_visible ( int );
  void set_color ( int );
  const char *get_group_tag();

  static const char* type_to_str ( dc_elem_type ); // enum type conversion
  static dc_elem_type str_to_type ( const char* );
  static const char* style_to_str ( int ); // graphics style conversions
  static int str_to_style ( const char* );
  static int str_to_family ( const char* );

  const char *get_string() { return string; }
  dc_elem_type get_type() { return elem; } // what it is

};

//=================================================================
// expandable array of dc_elems
//=================================================================
class elem_list : public pointer_base
{
protected :
  int last_add;
  void dealloc_node ( int at_index );
public :
  elem_list();
  virtual ~elem_list();
  dc_elem* get_elem ( int );
  void output_xml ( FILE *, int );
  void change_group_color ( const char *tag, int color_index );
  void change_group_visible ( const char *tag, int vis );
};

//=================================================================
// class that is a collection of dc_elems
//=================================================================
class dc_picture
{
protected :
  elem_list *igraphics;     // array of dc_elems
  int offsetx, offsety;     // offset for group of dc_elems
  char * name;              // name of the group
  int drawit;               // render control
  x11font_list *fonts;      // expanding list of fonts
public:
  dc_picture( const char *name = NULL );
  dc_picture( char_list * );
  ~dc_picture();

  void add_elem( dc_elem *);
  int get_num();
  void render ( Widget );
  const char *get_name();
  void set_name( const char * );
  void set_data (char_list *);
  void output_xml ( FILE *, int );
  void change_group_color ( const char *tag, int color_index );
  void change_group_visible ( const char *tag, int vis );


  elem_list *get_elems() { return igraphics; }  // gr support


};

//=================================================================
// expandable array of dc_elems
//=================================================================
class picture_list : public pointer_base
{
protected :
  int last_add;
  void dealloc_node ( int at_index );
public :
  picture_list();
  virtual ~picture_list();
  void Zap();
  dc_picture* get_picture ( int );
  int add_picture(dc_picture*);
  void output_xml ( FILE *, int );

};




//=================================================================
// wrapper around wxWidget controls for xml loading ( kind of like an evm_shadow_menu )
// and for caching depending on the view type. Different things
// are used for a spreadsheet vs. a block diagram and since the
// views are dynamic, the creation information must be persistant.
//=================================================================
class control
{
protected :
  Widget controlx;
  control_type itype;
  char *iname;
  char *ivalue;
  signed int iid;
  int ix1,iy1,ix2,iy2;
  picture_list *custom_content;  // for custom controls
  int custom_state; // for custom control
  int shade_fg, shade_bg;  // for status changes
  char *itip;
  int cwidth; // for creation, number of chars to display in combo/choice/spin
  char *simstr; // 126603 for enum strings

public:
  control();
  control( char_list * );
  ~control();
  void set_data (char_list *);
  void set_control ( Widget );
  Widget get_control();
  control_type get_type();
  void set_name(const char *);
  const char *get_name();
  void set_value(const char *str, int update = 0, int custom_exception = -1 );
  const char *get_value();
  signed int get_id();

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

  static const char* type_to_str ( control_type ); // enum type conversion
  static control_type str_to_type ( const char* );

  void set_tooltip(const char *);
  const char *get_tooltip();
  int get_cwidth();
  void set_simstr(const char *); // 126603 for enum strings
  /// completely rereads the structure and caches the provided property.
  void set_table(gdt_tree_house *gdttree, int index, int propnum, int num_rows, int num_cols);

};

//=================================================================
// expandable array of controls
//=================================================================
class control_list : public pointer_base
{
protected :
  int last_add;
  void dealloc_node ( int at_index );
public :
  control_list();
  virtual ~control_list();
  void Zap();
  control* get_control ( int );
  int add_control(control*);
  control* find_control ( const char * );
  control* find_control ( Widget );
  void output_xml ( FILE *, int );
};

//=================================================================
// custom widget intelligence
//=================================================================
void evm_set_led_value ( Widget, int );
void evm_draw_led ( Widget );
void evm_led_expose ( Widget, XtPointer, XtPointer );
void evm_set_progress_value ( Widget, int );
void evm_draw_progress ( Widget );
void evm_progress_expose ( Widget, XtPointer, XtPointer );
void evm_draw_custom ( Widget widget, control *controlx);
void evm_custom_expose ( Widget, XtPointer, XtPointer );


// added support for the sites toolbar 116394 2007-09-26 MEM
#define EW_SITE_UNKNOWN    0 /// indeterminate state for site
#define EW_SITE_INACTIVE   1 /// inactive site
#define EW_SITE_ACTIVE     2 /// active site

#define EW_SOLO_OFF       -1   /// normal viewable toggle operation (no one is soloing)
#define EW_IS_SOLO_SITE    1   /// this site is soloing
#define EW_NOT_SOLO_SITE   2   /// some site is soloing, but it's not this one.
#if 0
class siteToggle
{
 private:
  int m_site_number; ///< the ev_SiteNumber for this SiteInfo
  Widget m_widget;   ///< the motif widget
  int m_active;      ///< the site active state ( or not)
  int m_solo;        ///< the solo state - one button to rule them all
  int m_viewable;    ///< viewable toggle state for the control (viewable or not)
  int m_maxstates;   ///< maximum number of states (1=bool toggle)
  char * m_label;    ///< string to display

 protected:

 public:
  siteToggle(int siteNumber, Widget widget, char * label, int signal, int value); /// Default constructor.
  ~siteToggle(); /// Destructor, destroying the toggle.

  int GetSite() const { return m_site_number; }

  /**
   *       @return returns the displayed string
   */
  const char * GetLabel() {return m_label;}
  /**
   *   for a true toggle there are only two states, but this can support
   *   n states, and have a graphic per state
   *   Gets the state of the viewable toggle : TRUE means
   *   depressed.
   */
  int GetViewableValue() const;

  /**
   *   Sets the toggle to the given state : TRUE means depressed and
   *   calls GetViewableSites.AddSite or .RemoveSite
   */
  void SetViewableValue(const int state, Boolean suppressRedraw = False);

  /**
   * Gets the cached state of the site status.
   */
  int GetActive() const;

  /**
   *   caches the site to the given state -- in other words it
   *   doesn't try and set the enVision state, it just sets it's
   *   internal flag
   */
  void CacheActive(const int state, Boolean suppressRedraw = False);

  /**
   * solo is an exclusive site setting
   */
  void SetSolo(int, Boolean suppressRedraw = False);
  int GetSolo() const;

  /**
   * overrided standard events handled differently for this control
   */
  virtual void OnPaint();

  /**
   * Holds the rules for what is allowed to be done with an M1 event.
   *
   * @param event
   */
  virtual void OnLeftClick(XEvent *event);


  /**
   * Rereads the signal state and the viewable state from enVision.
   *
   * @param suppressRedraw
   *               By default, Refresh will repaint the widget.
   */
  virtual void Refresh(Boolean suppressRedraw = False);

};

#endif

/// tool specific class to control memory leaks for unique
/// block diagram requirements, so it will cache a set of
/// tab children and reuse them rather than create/destroy them.
class gdt_tab_manager : public evm_tab_manager
{
 public :
  gdt_tab_manager ( Widget parent, int orientation=EVM_TAB_BOTTOM, int slope=8 );
  virtual ~gdt_tab_manager();
  int delete_tab( int atpos ); // tool specific delete behavior
  int insert_tab( int atpos, const char *name, Widget child , EW_Editor *ed=NULL); // insert a new tab name, child.
};


//=================================================================
// combodata captures an enumeration for a cell.
//=================================================================
class combodata
{
protected :
  char **m_combolist;      // strings for enumeration elements
  int m_num;               // number of strings
  EVD_GDT_TYPE m_gdttype;  // dimension 1 gdt context
  guid m_guid;             // dimension 1 pin
  int m_property_number;   // dimension 2 property context
 public:
  combodata();
  virtual ~combodata();
  void create_combodata ( int num, EVD_GDT_TYPE ngdt, int nproperty, guid npin );
  void set_entry ( int, const char* );
  const char *get_entry ( int );
  const char **get_list() { return (const char **)m_combolist; }
  int get_length() { return m_num; }
  void Dump();
  EVD_GDT_TYPE get_gdttype() { return m_gdttype; }
  int get_property_number() { return m_property_number; }
  guid get_guid() { return m_guid; }
  int am_i ( EVD_GDT_TYPE ngdt, int nproperty, guid npin );
};

//=================================================================
// expandable array of combodatas
//=================================================================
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
  void create_list ( int index, int nentries, EVD_GDT_TYPE ngdt, int nproperty, guid npin );  // convience routines
  int get_length (int);
  void set_entry ( int, int, const char* );
  const char* get_entry ( int , int );
  const char **get_list (int index );
  int get_next();  // get next handle
  int get_gdtprop_index ( EVD_GDT_TYPE ngdt, int nproperty, guid npin );
};


//=================================================================
// a guid_cacherow is a lookuptable to index into the cachetable
// which has all, but unordered, strings cached. this is so
// the cache will not need to be rebuild for sheet rotation.
// note that guid INVALID_GUID will represent the header for the
// gdttype.
//=================================================================
class guid_cacherow
{
 private:
  EVD_GDT_TYPE m_gdttype;  // gdt context
  guid m_guid;             // guid
  int m_combo_handle;      // index of combodata (if required)
 public:
  guid_cacherow (EVD_GDT_TYPE gtype, guid gpin, int gcombo = -1 )
    :m_gdttype(gtype), m_guid(gpin), m_combo_handle(gcombo) { }
    ~guid_cacherow() { }
  void set_combo (int value) {  m_combo_handle = value; }
  int get_combo() { return m_combo_handle; }
  void set_gdttype ( EVD_GDT_TYPE gdtn ) { m_gdttype = gdtn; }
  EVD_GDT_TYPE get_gdttype() { return m_gdttype; }
  void set_guid ( guid pinn ) { m_guid = pinn; }
  guid get_guid() { return m_guid; }
};

//=================================================================
// list of guid_cacherows, the big lut for the cachetable "pin"
// dimension.
//=================================================================
class guidrow_list : public pointer_base
{
 protected :
  void dealloc_node ( int at_index );
 public:
  guidrow_list() { }
  virtual ~guidrow_list();
};

class gdt_tree_node;

//=================================================================
// derived ev_tree container
// keeps two representations of the gdt data ...
// 1. super tree form, folds individual gdt group/pin/psr + header
//    into a main tree with the gdt object name as the root.
// 2. flattened (indexed) form, an array of "actionable" tree nodes
//    which are easier to search, increment thru.
//=================================================================
//
class gdt_tree_house : public tree_house
{
 protected:
  EVO_GDT *m_gdt; ///< pointer to the gdt object
  int m_propertymax; ///< max property index number for all the contained cores.
  combo_list *m_combostrings; ///< cache for enum strings
  dr_list *prev_folders; ///< array of previous folders, used to restore folder states
  gdt_tree_node **indexed_list; ///< flat array of nodes - used for the indexing.
  int indexed_length, indexed_last; ///< lengths of the index_list.
  generic_instrument *m_parent; // 126603 make it know MORE

  virtual void append_indexed ( gdt_tree_node *what ); // appends a file|folder to list of viewables
  virtual void grow_indexed ( int limit ); ///< internal method to grow indexed array length
  virtual void index_node ( gdt_tree_node *what ); ///< walks the tree data structure

  // gdt -> tree building
  virtual gdt_tree_node *add_core_header ( EV_GDTCore *corex ); ///< add a leaf for a core header
  virtual gdt_tree_node *add_row_instrument ( int row, EV_GDTCore *corex, int handlex ); ///< add leaf for an instrument
  virtual gdt_tree_node *add_row_pingroup ( int row, EV_GDTCore *corex, int handlex ); // add folder for a pingroup
  virtual gdt_tree_node *add_row_pin ( int row, EV_GDTCore *corex, int handlex ); ///<add folder for a pingroup
  virtual gdt_tree_node *add_PSR ( gdt_tree_node *, int hand ); ///< add leaf for a PSR
  virtual gdt_tree_node *add_pin ( gdt_tree_node *, int hand ); ///< add folder for a pin

 public:

  gdt_tree_house( generic_instrument *);
  virtual ~gdt_tree_house();
  virtual void Zap();
  virtual tree_node *create_root ( const char *name ); ///< creates the top level folder.
  //  virtual tree_node *create_node ( char ntype, void* ndata );
  // virtual void report_node(tree_node *what);
  virtual void unreport(tree_node *what);
  virtual const EVO_GDT *get_object() const;
  virtual EVO_GDT *get_object();
  virtual void set_object (EVO_GDT *, generic_instrument* );
  virtual void recache_gdt( generic_instrument *); ///< clear all rows, rebuild the list
  virtual void extract_folders(gdt_tree_node *what, dr_list *storage ); ///< fetch folders, capture state into a dr_list
  virtual void resync_folders(gdt_tree_node *what, dr_list *storage ); ///< use dr_list to restore folder states
  virtual void restate_folders(gdt_tree_node *what, int wanted_state );  ///< for expand/collapse

  virtual int get_max_properties() const; ///< returns max contained property index
  virtual combo_list *get_combolist() const; ///< returns combo cache

  //  virtual gdt_tree_node *find_core_element ( EV_GDTCore *, int ); ///< finds tree node
  virtual gdt_tree_node *find_core_row ( EV_GDTCore *corex, int row ); ///< finds tree node for core row
  virtual gdt_tree_node *find_core_header ( EV_GDTCore *corex ); ///< finds tree node for core row
  virtual gdt_tree_node *find_guid ( gdt_tree_node *, guid handle ); ///< finds guid from starting locale

  ///< enum support
  virtual void extract_combo(gdt_tree_node *what); ///< fetch combo,1d array information
  virtual void zap_combolists();
  virtual void fetch_combolists();
  virtual int get_comboindex ( EVD_GDT_TYPE gtype, int propn, guid gpin );
  virtual const char **get_combolist( int indec );
  virtual const char *get_comboentry( int index, int entryn );
  virtual int num_combolist( int index );
  virtual void Dump();

  ///< delegate for sheet
  virtual void rebuild_visible(); ///< changes have been made, folders opened/closed, rebuild what is visible.

  // indexed array for diagram walking
  virtual gdt_tree_node *get_indexed( int num ); ///< returns a node in indexed array
  virtual void rebuild_indexed(); ///< rebuild the indexed array.
  virtual void zap_indexed(); ///< clears the indexed list.
  virtual int num_indexed(); ///< number of nodes in indexed list.
  virtual int find_indexed(EV_GDTCore *corex, int handle ); ///< find index for core+handle in indexed list.
  virtual int first_indexed (EV_GDTCore *corex); ///< returns the 1st geographical guid in a core

  /// gdt object proxy interface
  /// pcol has property indexes 0..max, the diagram select col == -1, the pin col is == -2
  /// iindex is the indexed_array relative index and will resolve to a guid.

  ///< special case for entering information?
  virtual int write_strings ( VIntArray tguids, int corenum, int pcol, const char *str, int rr=0, int cc=0 ); ///< write string to array of guids

  virtual int write_string ( int iindex, int pcol, const char *str, int rr=0, int cc=0 ); ///< write string to a tree index
  virtual const char *read_string ( int iindex, int pcol, int rr=0, int cc=0 );  ///< read string from tree index
  virtual const char *read_string ( gdt_tree_node *, int pcol, int rr=0, int cc=0 );  ///< read string from tree index
  virtual int read_attr ( int iindex, int pcol, int rr=0, int cc=0 );  ///< read table attrs from tree index
  virtual GDTPropertyRef *read_property( int iindex, int pcol );  ///< read property from tree index
  virtual EV_GDTCore *read_core( int iindex );  ///< read core from tree index
  virtual GDTPinId *read_pinid( int iindex );  ///< read pinid from tree index
  virtual int iindex_to_guid( int iiindex ); ///< convert iindex to a guid
  virtual int guid_to_iindex ( int guidx, EV_GDTCore *corex ); ///< convert guid,core to an iindex (guids may be present in muliple cores)

  virtual const char* to_sheet_check ( const char* ); // converts "0","1", other strings to "on", "off" (tri?)
};

/// derived tree node
class gdt_tree_node : public tree_node
{
 protected :
  EV_GDTCore *m_core; ///< pointer to core
  int m_handle;       ///< handle to core guid, (0==header?)
  int m_row;          ///< core row number, -1 if its not a row
  int m_parentrow;    ///< cache the parent node (if any) row number, to establish node uniqueness

 public:
  gdt_tree_node( char ntype, void* ndata );
  gdt_tree_node( char ntype, EV_GDTCore *corex, int handlex, int row =-1, int paren_row = -1 );
  gdt_tree_node& operator = (const gdt_tree_node &); // for elist copy

  virtual ~gdt_tree_node();
  virtual void set_core( EV_GDTCore * );
  virtual void set_handle( EV_GDTCore *, int );
  virtual void set( EV_GDTCore *, int,  int row = -1, int paren_row = -1 );
  virtual void set_row( int );
  virtual EVD_GDT_TYPE get_gdttype() const;
  virtual int get_handle() const;
  virtual int get_row() const;
  virtual const EV_GDTCore *get_core() const;
  virtual EV_GDTCore *get_core();
  virtual const GDTPinId *get_pinid() const;
  virtual GDTPinId *get_pinid();
  virtual void report();
  virtual const char* tostring();

  virtual void set_parent_row_number( int);
  virtual int get_parent_row_number() const;

  virtual int is_match ( EV_GDTCore *corex, int handlex ); // matching method
  virtual int is_clickable(); // is it a psr or instrument?
};


// derived cache table?

//=================================================================
/// SpreadsheetInterface for the new tree, rotate-able!
//=================================================================
class cSheet : public SpreadsheetInterface
{
 protected:
  generic_instrument *instrument;
  UndoList sheetUndoList;
  int m_orientation;   // are we row or column oriented ?
  int *m_column_view;  // 112615 (112919) col width resize to defaults
  int *m_row_view;     // add cache for rotated view
  int num_column_view;
  CacheTable *m_cache_table;  // flat table of guid++ vs property cell definitions
  guidrow_list *m_cache_pins;  // wrapper to abstract pin/group/psr/instrument/headers into a lut.
  evm_multimenu *m_popup_menu;
  int m_treeindex; // shortcut to keep track of diagram selection

  evm_multimenu * createSheetMenu();

  virtual void free_table();
  virtual CacheTable * make_table();
  virtual CacheTable * zap_table(); // free then make the cache table
  virtual void makeCell( int, int ); // create cells on demand guid++,propnum

  virtual int ss2ds( int ss_row );   // convert from ss row to datasource row numbering // MO
  virtual int ds2ss( int ds_row );   // convert from datasource row to ss row numbering // MO

 public:
  cSheet(); // Widget spreadsheet, Widget hscrollBar, Widget vscrollBar);
  virtual ~cSheet();

  virtual void set_orientation (int);
  virtual int get_orientation();

  virtual int GetNumOfDisplayCols();
  virtual int GetNumOfDisplayRows();

  static void do_menu1( Widget w, XtPointer client_data, XmAnyCallbackStruct * );
  static void do_menu2( Widget w, XtPointer client_data, XmAnyCallbackStruct * );
  static void do_menu3( Widget w, XtPointer client_data, XmAnyCallbackStruct * );

  virtual Boolean StoreCellText(int row, int col, const char*, char, SHUndoEvent*); // MO
  virtual char *FetchCellText(int row, int col, Boolean useValue=True, Boolean isCellOp=True); // MO
  virtual void FetchCellStyle(int row, int col, SHStyleData *style);   // MO
  virtual void PostBGMenu(int row, int col, XEvent *event );   // MO
  virtual void clear_undo_list();
  virtual void Zap();
  virtual void DrawCell(int, int); // radio button support // MO
  virtual Boolean MouseEvent(int, int, XEvent *); // radio button, tree support // MO
  virtual void set_instrument ( generic_instrument *);
  virtual generic_instrument *get_instrument() { return instrument; }

  virtual Boolean export_html ( const char *new_filename );  //112919 export methods
  virtual Boolean export_csv ( const char *new_filename );
  virtual void capture_view();  // 112919 manage column view, orientation sensitive
  virtual void replay_view();
  virtual void go_to_diagram(int result_index, gdt_tree_node * node,  evm_tab_manager *nbook1); // 144015 MEM
  virtual int next_diagram(); // 112919 returns 0 if not at end, 1 if at end
  virtual int prev_diagram(); // returns 0 if not at end, 1 if at end
  virtual int next_block(); // 115135 returns 0 if not at end, 1 if at end
  virtual int prev_block(); // returns 0 if not at end, 1 if at end

  virtual int toggle_folder_state( int row, int bgox, XEvent* event ); // select, open/close // MO
  virtual int get_nodeLevel(tree_node * tn) { return tn->get_level(); }
  virtual void resync_size();
  virtual int is_folder ( tree_node *target );
  virtual int is_folder_open ( tree_node *target );
  virtual int is_selected ( tree_node *target );
  virtual gdt_tree_node * get_currently_set(); // 144015 MEM

  virtual int get_scrolled_row(); // return row scroll position // MO
  virtual int get_guid_row ( guid ); // returns a row that contains the offending guid

  //  const char* to_sheet_check ( const char* ); // converts "0","1", other strings to "on", "off"
  virtual void fix_tab_names ( evm_tab_manager *, EV_GDTCore * );
  virtual int updating_diagram_view ( int, gdt_tree_node *, evm_tab_manager * );

  static void scroll_updater( Widget, XtPointer, XtPointer );
  virtual void add_row0_updater();

};


//=================================================================
// block diagram view system
//=================================================================
class block_document
{
protected:
  control_list *controls;  ///< widgets in the block diagram
  picture_list *pictures;  ///< graphics in the block diagram
  char_list *data;         ///< xml loading area
  Widget canvas;           ///< the widget the block diagram live in
  generic_instrument *instrument;  ///< pointer to the object interface
  int link_number;         ///< which link (page) of an instrument this is
  int m_diagram_gdt_type;  ///< what type of gdt is being displayed
  char *m_filename;        ///< file name of the diagram being displayed 7-16-08 VG
  int m_hwtype;            // hardware type of panel 126603

public:

  block_document ( Widget );
  virtual ~block_document();

  virtual control_list *get_controls();
  virtual picture_list *get_pictures();
  virtual void redraw_graphics();
  virtual void Zap();  // clear out all data and sit there.
  virtual void set_data ( char_list * );
  virtual char_list *get_data();
  virtual Widget get_canvas();
  virtual void set_canvas ( Widget );
  virtual void manifest_controls();
  virtual void output_xml ( FILE *, int );
  virtual void refresh_controls(int check_for_change=False ); // check_for_change for workproc
  virtual void set_instrument ( generic_instrument *, int link_page, int hwtype );
  virtual generic_instrument *get_instrument();
  virtual int get_link();
  static void widget_callback(Widget, XtPointer, XtPointer );
  virtual void load_diagram ( EV_GDTCore *core, int linkpage, int hwtype );
  virtual int get_gdt_type();
  virtual void set_filename ( const char *); // 7-16-08 VG
  virtual int compare_name ( const char *); // 7-16-08 VG
  virtual int get_hwtype () const; // 126603
  bool has_property ( const char * ); // 126603
  int am_i ( int gdttype, int hwtype, int linknum );
  const char *to_string();
  int num_controls(); // 126603
  int num_pictures(); // 126603

};

#define MAX_DIAGRAMS 16

//=================================================================
// generic instrument wrapper, has major services and
// gui references.
//=================================================================
class generic_instrument
{
protected:
  gdt_tree_house *gdtobject; // container for heirarchical view of gdt object
  cSheet *spreadsheet_view;  // the spreadsheet view container
  Widget formula_view;       // the formulabar ofr the spreadsheet
  //  block_document *diagram_view[MAX_DIAGRAMS];  // the block diagram container
  int apply_immediate;       // the apply immediate state
  int all_pins;              // the apply to all pins state
  int all_sites;             // the apply to all sites state
  int view_site;             // the current displayable site
  char *error_str;           // current error str
  int error_dirty;           // current error str state
  int apply_interlock;       // dont allow apply presses to walk on each other
  gdt_tab_manager *nbook;    // gdt notebook support (was evm_tab_manager)

  SiteBarMotif * _sitebar;

  //siteToggle *site_toggle_array[ev_MaxSite+2];  // 116394 viewable sites
  int solo_index;   ///< which site_toggle_array index instigated the solo
  int m_view_core;  ///< what diagram the generic instrument is currently viewing
  int m_view_guid;  ///< what diagram the generic instrument is currently viewing
  int m_view_tab;   ///< what tab the generic instrument is currently viewing
  int m_last_core;  ///< last valid view diagram
  int m_last_guid;  ///< last valid view guid
  int m_frozen;     ///< 123169 is the gdt object frozen
  //  combo_farm m_combofarm; // 126603 move combo database.
  std::vector <block_document*> m_diagrams; ///< 126603 refactor diagrams database
  int m_format_num; ///< 127039 add global format string

  virtual block_document *DiagramFactory( Widget parent, int gdttype, int hwtype, int lnknum );

 public:
  generic_instrument ();  ///< ctor
  virtual ~generic_instrument ();  ///< dtor
  virtual void create_notebook( Widget Parent ); ///< moved here for pingroup support
  virtual void set_sheet_view ( cSheet * );  ///< sets the sheet view
  virtual cSheet *get_sheet_view(); ///< returns sheet view
  virtual void set_sheet_formula ( Widget );  ///< sets the sheet view
  virtual Widget get_sheet_formula(); ///< returns sheet view
  //  combo_farm *get_combos(); // 126603

  //  virtual gdt_proxy_data *get_gdtobject();  ///< get flattened gdt object container
  virtual gdt_tree_house *get_gdtobject(); ///< get flattened gdt object container
  virtual EVO_GDT *get_gdt(); ///< returns the currently loaded EVO_GDT
  virtual const char* get_object_name(); ///< returns the name of the loaded EVO_GDT

  virtual void install_diagrams( EV_GDTCore * ); ///< sets the diagram view
  virtual void set_diagram_view ( int, block_document * ); ///< sets the diagram view
  virtual block_document *get_diagram_view(int=0);  ///< returns diagram view
  virtual void refresh_diagrams( int visible_only = False );

  // general operations
  virtual void reset_gui();
  virtual void update_gdt_display( int reload_inst = True );  // 10-16-06 VG
  virtual int get_apply_interlock(); ///< 10/19/06 VG

  // write modes
  virtual void set_apply_immediate ( int );  ///< immediate mode
  virtual int get_apply_immediate ();
  virtual void set_all_pins ( int );  ///< all pins mode
  virtual int get_all_pins ();
  virtual void set_all_sites ( int ); ///< all sites mode
  virtual int get_all_sites ();

  // operations
  virtual void do_reference();
  virtual void do_recall();
  virtual void do_apply();
  virtual void do_refresh();
  virtual int do_pushbutton ( const char *, int coren ); // do operation or link
  virtual void do_propertycheck ( int row, int col );  // property check

  // loading components
  virtual int set_pingroup(const char*, int core = GDT_ANY_CORE, int row = GDT_ANY_ROW); // sets the pingroup
  /// given the index (ss row), get the core index and the row index for this row.
  virtual int get_position(int index, int &core, int& row);

  virtual const char* get_pingroup(); // returns the pingroup string
  virtual Expr* get_pingroupexpr();  // returns the pingroup expression
  virtual int set_instruments(const char*); // sets the instruments string
  virtual const char* get_instruments(); // returns the instruments string

  // change displayable/operatable site
  virtual void set_site_view ( int );
  virtual int get_site_view();

 // load in main GDT object
  virtual void set_gdt ( EVO_GDT * );
  virtual void set_gdt ( const char * );

  // error processing
  virtual void set_error_str ( const char *); // change error str
  virtual const char *get_error_str(); //return error str
  virtual int get_error_state(); //return error state
  virtual void clear_error_state(); // clear error state
  virtual void check_instrument_errors(); // 111930 check for pending objects

  // load scenerio
  virtual int load_instrument(); // instrument and resource select is complete
  virtual evm_tab_manager *get_notebook() { return nbook; }
  virtual int get_active_page(); // returns active notebook page
  virtual int diagrams_changed(); // determine if the diagram names in the core match the shown diagrams 7-16-08 VG
  static void page_change_callback(Widget, XtPointer, XtPointer );
  static void page_delete_callback(Widget, XtPointer, XtPointer );

  /// 116394 viewable sites methods
  // 148063 2014-01-29 MEM Removed get_site_toggle
  //virtual SiteInfo *get_site_toggle ( int index ); ///< returns viewable site structs
//  virtual void init_site_toggle ( int index, SiteInfo * ); // /< initialize the viewable site structs
  virtual void init_site_toggle ( SiteBarMotif * ); // /< initialize the viewable site structs
  virtual Boolean is_site_shown ( int sitenum );  ///< returns site shown status, respects solo setting.
  // 148063 2014-01-29 MEM Removed reset_solo since there is no concept of a solo in the Site Control
  virtual void sync_active_sites(Boolean suppressRedraw = true ); ///< transfer active site state into SiteInfo structs

  // diagram state caching
  virtual int get_view_core(); // what core/diagram the generic instrument is currently viewing
  virtual int get_view_guid(); // what guid/diagram the generic instrument is currently viewing
  virtual int get_view_tab();  // what tab the generic instrument is currently viewing
  virtual int get_last_core(); // last valid core viewed
  virtual int get_last_guid(); // last valid guid viewed
  virtual void reset_last_viewed(); // clears last valid viewed
  virtual void set_view_core(int); // returns core number for current diagram view
  virtual void set_view_guid(int); // returns guid for current diagram view
  virtual void set_view_tab(int);  // returns tab for current view
  virtual void set_view_row ( int, int ); // sets gdt->set_diagram_row and housekeeping.

  virtual void set_frozen (int);     ///< 123169 is the gdt object frozen
  virtual int get_frozen ();         ///< 123169 is the gdt object frozen
  virtual int unfreeze_attampt();    ///< 123169 try to thaw a gdt object frozen

  virtual void add_diagram ( block_document *); // 126603 refactor diagrams database
  virtual block_document *get_diagram (int); // by index
  virtual block_document *get_diagram (int, int, int); // gdttype, hwtype, linknum
  virtual block_document *get_diagram (Widget); // by tab widget
  virtual int num_diagrams() const; // num of

  virtual void set_fmtnum( int ); // 127039 add global format string
  virtual int get_fmtnum(); // 127039 add global format string

protected:
  virtual void hide_unused_cols(); // 163915 add this function to hide all columns which not used from any loaded pins
};




//=================================================================
// generic instrument wrapper, has major services and
// gui references.
//=================================================================
class utl_instrument : public generic_instrument
{

 public:
  utl_instrument();  ///< ctor
  virtual ~utl_instrument();  ///< dtor

  // load scenerio
  virtual int load_instrument(); // instrument and resource select is complete
  virtual void install_diagrams( EV_GDTCore *core );
  virtual void set_view_row ( int, int ); // sets gdt->set_diagram_row and housekeeping.
  virtual void create_notebook( Widget Parent ); ///< moved here for pingroup support

};

// unison sheet overrides

class uSheet : public cSheet
{
 public:
  uSheet();
  virtual ~uSheet();
  virtual void fix_tab_names ( evm_tab_manager *, EV_GDTCore * );
  virtual void FetchCellStyle(int row, int col, SHStyleData *style);
};







#endif
