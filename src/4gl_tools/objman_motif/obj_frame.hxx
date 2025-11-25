////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _obj_frame_hxx_
#define _obj_frame_hxx_

#define GROW_BY_SIZE 600
#define OBJX_COLUMNS 6
#define BS_LUT_CACHE_SIZE 55

#define TOOL_MODE_EVA  0
#define TOOL_MODE_OBJECT 1

#define EREF_MODE_NEW  0
#define EREF_MODE_MOVE 1

#define O_MOVE_UP1      0
#define O_MOVE_DOWN1    1
#define O_MOVE_2TOP     2
#define O_MOVE_2BOTTOM  3

#define OBJM_ACTION_MOVE   0
#define OBJM_ACTION_DELETE 1
#define OBJM_ACTION_ADD    2
#define OBJM_ACTION_CREATE 3
#define OBJM_ACTION_CUT    4
#define OBJM_ACTION_PASTE  5

#define OMT_COL_NONE     100
#define OMT_COL_NAME     101
#define OMT_COL_TYPE     102
#define OMT_COL_USAGE    103
#define OMT_COL_LFLAG    104
#define OMT_COL_DIR      105
#define OMT_COL_FILE     106
#define OMT_COL_COMMENT  107
#define OMT_COL_LAST     7

#define TF_TYPE_NA       0x00
#define TF_TYPE_READONLY 0x01
#define TF_TYPE_OBJECT   0x02
#define TF_TYPE_CADENCE  0x03
#define TF_TYPE_PATTERN  0x04
#define TF_TYPE_EXTREF   0x05
#define TF_TYPE_UNKNOWN  0x54

#define TF_SELECT_NO    0x00
#define TF_SELECT_YES   0x01

#include <TestProg.hxx>
#ifndef DLL_METHOD_HXX
#include <dll_method.hxx>
#endif
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>

#include <matrix_frame.hxx>

#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#endif
#ifndef _motif_common_hxx_
#endif
#ifndef _ev_motif_common_hxx_
#endif
#ifndef _POINTER_BASE_
#endif
#include <Xm/Text.h>

class tree_node
{
protected:
  char style_set;       // what kind it is (0-255)
  char node_type;       // is it a folder or leaf
  char folder_state;    // if a folder - open or closed?
  char selection;       // is it known to be selected?
  int level;            // level depth of a folder
  BaseSymbol *data;     // pointer to real data
  tree_node *next;      // pointer to next link
  tree_node *parent;    // pointer to parent
  tree_node *child;     // pointer to 1st child if a folder?
public:
  tree_node( char ntype, BaseSymbol * ndata );
  virtual ~tree_node();
  virtual void set_type( char value ) { node_type = value; }
  virtual void set_state( char value ) { folder_state = value; }
  virtual void set_sel( char value ) {  selection = value; }
  virtual void set_level ( int value ) { level = value; }
  virtual void set_data(  BaseSymbol* value ) {  data = value; }
  virtual void set_next( tree_node* value ) { next = value; }
  virtual void set_parent( tree_node* value ) { parent = value; }
  virtual void set_child( tree_node* value ) { child= value; }
  virtual char get_type() { return node_type; }
  virtual char get_state() { return folder_state; }
  virtual char get_sel() { return selection; }
  virtual int get_level() { return level; }
  virtual BaseSymbol* get_data() { return data; }
  virtual tree_node* get_next() { return next; }
  virtual tree_node* get_child() { return child; }
  virtual tree_node* get_parent() { return parent; }
  virtual void report();
};

class er_node // in a effort to speed this dog up.
{
protected :
  char *name;
  tree_node* node;
  BaseSymbol *object;
public:
  er_node( const char *nam, tree_node* nod, BaseSymbol *objec );
  ~er_node();
  void set_name ( const char*);
  void set_node ( tree_node* );
  void set_object ( BaseSymbol* );
  tree_node* get_node();
  BaseSymbol *get_object();
  int match_node( tree_node* );
};

class er_list : public pointer_base
{
protected :
  int last_add;
  er_node *alloc_node ( const char *nn, tree_node* ww, BaseSymbol *bb );
  void dealloc_node ( int at_index );
public :
  er_list();
  ~er_list();
  void Zap(); // removes contents ( bs_nodes ) in the list
  void housekeep_list();    // cleanup, recalc list stats
  tree_node* get_widget ( int );
  BaseSymbol * get_bs ( tree_node* );
  void add_er ( const char *n1, tree_node* w1, BaseSymbol *b1 );
  void remove_widget( tree_node* );

};

class tree_house
{
protected:
  tree_node *head;
  tree_node **vis_list;  // flat array of viewable nodes
  int vis_length;        // length of the array.
  int vis_last;          // length of the array.
  er_list *elist;        // array of external refs/ folders
  char *root_name;       // string on the root node, it doesnt have one otherwise
  tree_node *builder;    // for object mode quick building of the list
  tree_node *blut[BS_LUT_CACHE_SIZE]; // to speed up find_object() change to array of pointers
  int oldest_bs_lut;         // to manage the lut insertion point
public:
  tree_house();
  virtual ~tree_house();

  tree_node *create_root ( const char *name );
  tree_node *get_root_node() { return head; }
  char *get_root_name() { return root_name; }
  tree_node *create_node ( char ntype, BaseSymbol* ndata );
  void clear_bs_cache();

  // composition
  void disconnect_links ( tree_node *); // remove prev, next links, dont lose it!
  void set_before ( tree_node *mover, tree_node *target ); // general thread positioning
  void set_after ( tree_node *mover, tree_node *target );
  void into_folder_first ( tree_node *mover, tree_node *folder );  // folder positioning
  void into_folder_last ( tree_node *mover, tree_node *folder );
  void into_folder_stack ( tree_node *mover );
  tree_node *get_parent_folder ( tree_node *target );
  tree_node *get_previous_link ( tree_node *target );
  tree_node *get_next_link ( tree_node *target );
  tree_node *find_object ( BaseSymbol *pointer ); // access thru folder list
  int check_parent ( tree_node *mover, tree_node *target );

  // actions
  void open_all_folders();
  void close_all_folders();
  void folder_open ( tree_node *target );
  void folder_close ( tree_node *target );
  int clear_all_selects();
  void all_selects();
  int num_selected();
  int get_all_selected ( tree_node **buffer );

  // visualization array actions
  int num_visible();
  void append_visible ( tree_node *what );
  tree_node *get_visible( int num );
  void rebuild_visible();
  void grow_visible ( int limit );
  void zap_visible();
  void unravel ( tree_node *what );

  // folder list actions
  void add_folder( tree_node *target );
  void remove_folder( tree_node *target );

  void Zap();
};

class obj_frame : public matrix_frame
{
protected :
  evm_multimenu *local_menu; // popup menu object
  Gcm *local_gcm; // pointer to colors, fonts
  int col_type, col_usage, col_load, col_dir, col_file, col_comment; // flags for column display
  int tool_disp;
  char_list *cut_paste;
  int scolumns[OMT_COL_LAST];  // column scrambler
  Widget vScroll;              // id of vertical scrollbar widget
  Widget hScroll;              // id of horizontal scrollbar widget
  Widget dArea;                // id of drawing area widget
  Widget cmd;                  // id of drawing area widget
  tree_house *DataSource;      // pointer to tree data structure
  char *cut_string;            // paste buffer
  XtWorkProcId scroll_wpid;    // autoscroll work proc id

public :

  obj_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget ccmd );
  ~obj_frame ();  // destructor
  Widget getVsb() { return vScroll; }       // these things are needed for user requested
  Widget getHsb() { return hScroll; }       // geometry related changes, such as resizing
  Widget getDa()  { return dArea; }         // the tool...
  Widget getCmd() { return cmd; }           // you wont need to edit these.
  evm_multimenu *get_menu() { return local_menu; }  // return menu object
  Gcm *get_gcm() { return local_gcm; } // return gcm
  iCOORD *get_coord() { return (local_coord); }
  void set_col_flag ( int column, int flag ); // turn columns on/off
  int get_col_flag ( int column );
  void set_tool_mode ( int );
  int get_tool_mode();
  void seed_list (BaseSymbol **obj, int number ); // symbol table view of objects
  void eva_order(); // major display mode based on order in eva.
  void column_eval(); // blast tree contents ( except or column header
  void create_a_leaf ( BaseSymbol*, tree_node* parent );
  void append_a_leaf ( BaseSymbol* );
  void unpack_extref (  BaseSymbol* );
  void create_root ( const char *name );  // create the root node folder
  const char* get_load_flag( const BaseSymbol* the_symbol );
  const char* get_directory( BaseSymbol* the_symbol,  int display_mode );
  const char* get_filename( BaseSymbol* the_symbol, int display_mode );
  const char *get_string( BaseSymbol *xx, int entry, int display_mode ); // return string for column
  int is_extref ( BaseSymbol *xx );    // convience
  int is_readonly ( BaseSymbol *xx );  // convience
  int is_cadence ( BaseSymbol *xx );  // convience
  int is_pattern ( BaseSymbol *xx );  // convience
  int read_only_comment( BaseSymbol *xx );  // convience
  int classify_symbol ( BaseSymbol *xx );  // convience

  static void menu_tree ( Widget, XtPointer, XtPointer ); // popup menu function
  static void menu_load ( Widget, XtPointer, XtPointer ); // popup menu function
  static void menu_dfc ( Widget, XtPointer, XtPointer ); // popup menu function

  tree_node* find_in_tree ( String label_str ); // find node in tree
  void selectall_in_tree ( int value );  // do tree operations
  void folderall_in_tree ( int value );  // do tree operations
  void move_selected_nodes ( int where );
  void show_selected_objects();
  void show_dependent_objects();
  BaseSymbol *find_object_named ( const char *);
  BaseSymbol *find_object_parent ( const char *);
  int move_from_valid (BaseSymbol *paren );  // pseudo validate
  int move_to_valid (BaseSymbol *paren );  // pseudo validate
  void delete_selected_nodes();
  void find_and_view ( char* seek_node );
  void cut_selected_objects();
  void paste_cut_objects();
  void pre_cut_objects();
  void pre_delete_objects();
  int get_scolumn_type ( int );
  void spawnTool(Window, int );

  // from prototype

  static void scroll_vert( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void scroll_horz( Widget, XtPointer, XmScrollBarCallbackStruct * );
  static void x_events ( Widget , XtPointer, XEvent * );  // x event handler
  static void change_text(Widget, XtPointer, XtPointer); // command line

  bgo_frame* get_frame_bgo( int row, int col ); // walks the displayable cells find the requested one
  bgo_frame* userCreateBgo();   // for "internal" use, if you need a different looking cell.
  void simpleConnect();
  const char *get_string( int row, int col );
  void set_string( int row, int col, const char * );
  void resync_size();
  int DragStart ( int xpos, int ypos, int modifier_key );  // drag and drop
  void DropSiteUpdate ( int xpos, int ypos, int modifier_key );
  void DragCancel();
  int toggle_folder_state ( int row, int bgox, int xpos, int level ); // select, open/close folders
  int select_number();
  int get_selected_items ( tree_node **buffer );
  void select_clear();
  void make_eref_from_selected( const char *, const char *, int );
  void range_select_from_row( int );

  //// replacement xrt meths

  tree_node* get_root();

  // node information
  int is_folder ( tree_node *target );
  int is_folder_open ( tree_node *target );
  int is_selected ( tree_node *target );

  // dont allow row height resize
  void startDragArea( int at_x, int at_y, int modifier_key = 0 );
  void motionDragArea( int current_x, int current_y );
  void stopDragArea( int current_x, int current_y, int modifier_key = 0 );

  void set_in_paste (const char *); // general cut-copy-paste access.
  const char *get_from_paste ();
  int ui_col ( int real_col ); // for popup menu selection

  Boolean static autoscroll_up ( XtPointer client_data );      // work procs for autoscrolling
  Boolean static autoscroll_down ( XtPointer client_data );
  XtWorkProcId get_wpid() { return scroll_wpid; }  // autoscroll work proc id
  void set_wpid ( XtWorkProcId wpid ) { scroll_wpid = wpid; }  // autoscroll work proc id
  int is_extref_row ( int row ); // for menu graying LTXun16179


};

#endif





