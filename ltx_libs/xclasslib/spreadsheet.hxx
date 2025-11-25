//
// Copyright (C) LTX 1998
//               ALL RIGHTS RESERVED
// Description: This file contains the spreadsheet object, and some support objects
//

#ifndef SPREADSHEET_HXX
#define SPREADSHEET_HXX

#include  "xclasslib/bgo_base.hxx" 


#define MOVE_DIR_NONE   4
#define MOVE_DIR_UP     3
#define MOVE_DIR_DOWN   1
#define MOVE_DIR_LEFT   2
#define MOVE_DIR_RIGHT  0

#define EV_DRAG_ROW 0
#define EV_DRAG_COL 1
#define EV_DRAG_SPARE 2

class matrix_frame 
{
    private:

    int dnd_status;        // drag and drop status flag 1-11-94 VG
    int dnd_source_row;    // drag and drop source row
    int dnd_source_col;    // drag and drop source col
    int dnd_source_spare;  // drag and drop source spare 

    protected:

    iCOORD *local_coord;     // used for Bgo creation
    Gcm *local_gcm;          // used for Bgo creation
    Pixmap local_icon;       // used for Bgo creation *** a problem if the matrix has more than 1...
    int app_rows;            // max rows in app object
    int app_cols;            // max cols in app object
    bgo_frame **bgo_cache;   // pointer array of Bgo's
    int cache_length;        // length of bgo cache
    int *user_widths;        // array of widths across each object col index
    int widths_length;       // length of widths array
    int *user_heights;       // array of heights across each object row index
    int heights_length;      // length of heights array
    int selected_row;        // currently selected app-relative row
    int selected_col;        // currently selected app-relative col
    int scroll_row;          // row index at 0,0 in the display matrix
    int scroll_col;          // column index at 0,0 in the display matrix
    int local_rows;          // size of tool visualization rows
    int local_cols;          // size of tool visualization columns
    int col0_width;          // user size of column 0 ( titles )
    int row0_height;         // user size of row 0 ( row numbers )
    int default_width;       // default width in pixels 
    int default_height;      // default height in pixels ( and row 0's height )
    int window_width;        // width of the drawing area
    int window_height;       // height of the drawing area
    int local_bgo_counter;   // used for layout of matrix
    int expr_display;        // flag for expr-value display mode 4-11-93 
    int drag_mode;           // used to detect r/c resize mode operation in progress 6-17-93 VG
    int old_drag_value;      // used for rubberbanding resize lines
    int drag_origin_pixel;   // used for calculating delta at end of resize op
    int drag_origin_rc;      // used for calculating new value at end of resize op
    int created_rows;        // number of rows that are visible on screen
    int created_cols;        // number of cols that are visible on screen 7-18-93 VG
    int move_direction;      // the arrow key direction of movement 9-9-93 VG
    int gcm_move_cursor;     // index of drag move cursor in gcm object  1-11-94 VG
    int gcm_copy_cursor;     // index of drag copy cursor in gcm object
    int gcm_vresize_cursor;  // index of col resize cursor in gcm object
    int gcm_hresize_cursor;  // index of row resize cursor in gcm object
    virtual void initCache ( int count );  // creates/expands bgo pointer array
    virtual void clear_out(void);  // completely removes all nodes
    virtual void setDropStatus( int value ); // for matrix_frame internal use. It updates
    // the status of drag and drop operation. 1-11-94 VG
    virtual void setDragSource ( int source_row, int source_col, int spare=0 );
    // Encodes the row/col/spare coordinate of the drag source for use when a drop
    // or drag cancel occurs. The spare field is for applications which may need to
    // store more context information than a simple r/c.
    virtual int getDragSource ( int element = EV_DRAG_ROW ); // returns the drag site information
    virtual void registerDragDropCursors ( int move_cursor = GCM_CURSOR_1, int copy_cursor = GCM_CURSOR_2 );
    // let the matrix_frame know the location of move and copy drag cursors
    virtual void registerResizeCursors ( int vresize = GCM_CURSOR_3, int hresize = GCM_CURSOR_4 );
    // let the matrix_frame know the location of resize cursors

    public:

    /////////  creation, deletion methods
    matrix_frame ( int inital_cache_length = 55 );  // constructor
    virtual ~matrix_frame();  // destructor
    matrix_frame( matrix_frame& src); // initializing constructor
    matrix_frame& operator=(matrix_frame& src); // deep copy operator
    virtual void setBgoPointers ( iCOORD *coord_pointer, Gcm *gcm_pointer, Pixmap pixmap_pointer ); 
    // This method assigns objects REQUIRED internally to the matrix frame. The COORD is 
    // used for bgo creation and anywhere a window id is needed. The Gcm is used for 
    // bgo creation. The Pixmap is for use with bgos if a pixmap is required, otherwise
    // it may be set to None.
    virtual void setWindowExtents ( int width, int height, int update_on_shrink = True ); // lets the 
    // matrix know the size of the graphics area, this is used internally for building the 
    // screen in ::layout() and in other places. update_on_shrink gets around a motif.1.1.x
    // bug that doesnt generate an expose event on shrinking windows, only growing.
    virtual int getWindowWidth();  // returns screen extents 7-8-93 VG
    virtual int getWindowHeight();

    /////////  row, column size methods
    virtual void setAppRows( int rows );  // This value is intended to record the number of "rows"
    // the examined 4gl data source contains. It may be used for determining matrix size
    // and scroll bar scaling, though this is an application specific decision.
    virtual int  getAppRows();  // returns number of app-object rows
    virtual void setAppCols( int columns ); // This value  records the number of "columns"
    // the examined 4gl data source contains. It may be used for determining matrix size
    // and scroll bar scaling, though this is an application specific decision.
    virtual int  getAppCols();  // returns number of app-object columns
    virtual void setLocalRows ( int rows );  // can be used to set an artificial size of the matrix, 
    // relative to the actual number of items represented by the actual data source 
    // ( app_rows ). layoutMatrix() uses this value as the max extent of rows.
    virtual void setLocalCols ( int cols ); // can be used to set an artificial size of the matrix, 
    // relative to the actual number of items represented by the actual data source 
    // ( app_rows ). layoutMatrix() uses this value as the max extent of cols.
    virtual int  getLocalRows(); // returns number of local ( vs app ) rows for better SB sizing
    virtual int  getLocalCols(); // for better SB sizing 4-12-93 VG
    virtual void addLocalRow(); // increments local_row count by 1
    virtual void addLocalCol(); // increments local_col count by 1

    ////////  scroll position methods
    virtual void setScrollRow( int row_index );  // sets row scroll offset, which defines the starting
    // point for building the display in ::layoutMatrix()
    virtual int  getScrollRow();  // returns scroll row index
    virtual void setScrollCol( int col_index );  // sets col scroll offset,  which defines the starting
    // point for building the display in ::layoutMatrix()
    virtual int getScrollCol();  // returns scroll col index

    ////////  selected item methods
    virtual void setAppSelect( int row, int col );  // sets selected row, col which is relative to the
    // app row/column ( 4gl data source ) NOT the screen. 
    virtual int  getSelectRow();  // returns select obj row
    virtual int  getSelectCol();  // returns select obj col
    virtual void setAppSelectRow ( int value );  // set app select row value  1-14-94 VG
    virtual void setAppSelectCol ( int value );  // set app select column value 

    ////////  bgo (internal) methods
    virtual void setBgo( int at_index, bgo_frame *bgo_object ); // inserts bgo into the internal bgo
    // cache. 
    virtual bgo_frame* getBgo( int at_index );  // gets a bgo from the internal bgo cache, if there are 
    // no more avaliable, the cache is expanded and more bgos are created to return.
    virtual void deleteBgo( int at_index ); // deletes inputted bgo objects ?

    ////////  bgo management, operation methods
    virtual bgo_frame* userCreateBgo();  // method to derive for custom bgo_frame creation,
    //  used in getBgo() 9-15-93 VG
    virtual bgo_frame* findBgo( int findx, int findy );  // For use in xevent callback to determine 
    // what bgo was clicked upon. The raw xevent.xbutton.x/y are passed in.
    virtual bgo_frame* getSelectedBgo( int level = 1 );  // gets the 1st bgo in the bgo cache which
    // is flagged as selected.
    virtual void clearSelect( int select_level = 1 ); // scans down bgo cache, any bgos found to be
    // be selected are unselected and the selected r/c is reset.
    virtual int  numCacheBgos(); // returns length of BGO cache 6-14-93
    virtual bgo_frame* getCacheBgo( int at_index ); // get bgo from cache, will not create bgos as
    // the getBgo() method will. This methods main purpose is for transaction count based
    // screen updating that is common with tools that display expressions.
    virtual void flush_bgo_cache();   // needed to clear cache to install new colors/fonts?  9-17-93 VG

    ////////  operation methods
    virtual void draw_list(); // scans down bgo cache, draws all bgos that are "safe"
    virtual void redraw_list( int rect, int recl, int recb, int recr );  // same operation as
    // draw_list(), except bgos are checked to see if they lie within the expose rectangle.
    virtual void update(); // safe call to get the latest from the object into the screen, all it
    // does is call layoutMatrix(), then simpleConnect() 
    virtual void simpleConnect(); // example data generator for the base class. This method will be 
    // always be derived. It is where the 4gl data source is associated with the bgos that
    // have been created and dispalyed by layoutMatrix(). Bgos get text filled out or
    // whatever else is necessary ( icons, graphics ) in order to represent the data source
    // cell. The cache is scanned, the app r/c is found, then the correct data is retrieved 
    // from the data source and put into the bgo.
    virtual void layoutMatrix();   // call that finds the scroll r/c origin, then retrieves bgos from
    // the cache, laying them out in a grid, examining the rowHeight and columnWidth arrays
    // to determine the bgo x,y,w,h. This method is ALWAYS followed by a simpleConnect().
    virtual int getCreatedRows();  // returns the number of rows that are displayed from the last 
    // layout-simple_connect action. Useful for scrollbar scaling.
    virtual int getCreatedCols();  // returns the number of cols that are displayed from the last 
    // layout-simple_connect action. Useful for scrollbar scaling. 7-18-93 VG

    //////// Row-Column Resize methods
       virtual int getDragMode();  // returns what phase of rc/ resizing the matrix thinks its in.
    virtual void startDragArea( int at_x, int at_y, int modifier_key = 0 );  // to be used in the 
    // xevent callback when a mouse 2 button press is detected. 6-16-93 VG
    virtual void motionDragArea( int current_x, int current_y ); // to be used in the xevent 
    // callback when a mouse 2 motion event is detected.
    virtual void stopDragArea( int current_x, int current_y, int modifier_key = 0 ); // to be used in 
    // the xevent callback when a mouse 2 button release is detected. Then the delta is 
    // calculated, and setHeight(n) or setWidth(n) is adjusted and the screen is updated.
    virtual int setDragCursor(int current_x, int current_y);
    // Sets the appropriate drag cursor and returns 1, when the passed-in position is close to
    // a line; otherwise sets the default cursor and returns 0.

    //////// Drag and Drop methods
    virtual int DragStart ( int xpos, int ypos, int modifier_key = 0 ); // used to 
    // start a drag operation. The Application must qualify the bgo as draggable and
    // if successful, return True or return False and attempt column resize activities.
    virtual void DropSiteUpdate ( int xpos, int ypos, int modifier_key = 0 ); // used
    // when a drop occurs, the application queries the bgo ( if any ) the drow occured
    // in, and if the bgo has compatible data, so it can accept the drop or ignore it.
    virtual int getDropStatus(); // returns status of drag and drop operation. 1-11-94 VG
    virtual void DragCancel(); // aborts drag operation, cleans up. 1-11-94 VG

    //////// Row - Column geometry methods
    virtual void setHeight( int row, int height );  // set user defined height of row
    virtual int  getHeight( int row );  // get user defined height of row
    virtual void setWidth( int col, int width );  // set the width of col
    virtual int  getWidth( int col );  // get the width of col
    virtual int getMaxHeights(); // returns length of heights array
    virtual int getMaxWidths(); // returns length of widths array
    virtual void setDefaultWidth ( int value );  // change default width  1-11-94 VG
    virtual void setDefaultHeight ( int value ); // change default height  1-11-94 VG
    virtual int getPixelAtRow ( int row_index ); // returns origin pixel for row index 6-24-93 VG
    virtual int getPixelAtCol ( int col_index ); // returns origin pixel for col index
    virtual int getMaxRowPixel (); // returns total width in pixels
    virtual int getMaxColPixel (); // returns total height in pixels

    ////////  Expression Display support methods
    virtual void setExprDisplay ( int display_mode ); // for use with bgos which display expressions, 
    // since the bgos are created internally, this flag is passd on into the ::simpleConnect()
    // method to make the value-expr display mode do the right thing 4-11-93 VG
    virtual int getExprDisplay (); // returns expression value-expr display mode 

    ////////  Matrix Navigation methods
    virtual int getMoveDirection ();  // returns direction declared by the arrow button setting 
    virtual void setMoveDirection ( int move_direct ); // sets direction from arrow button callback 
    virtual int selectNextCell( int do_update = True ); // performs function to move the selected cell
    // returns True if movement was sucessful. Returns False if move_dir == None 9-9-93 VG
    virtual void DebugDump();  // for easier debugging of units. 9-20-93 VG
};

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started 9-17-93 VG
// sccs = "@(#) 9/22/93 8.1 pointer_base.hxx LTX"
// This is the base class for an array of pointers to "things". To make it really
// useful, it has to be derived, so that a specific type "thing" can be created and
// destroyed by the array. This class will contain the "thing" independent services.
// 

#include <stdio.h>
#include <stdlib.h>
#include <string>

class pointer_base
{
  protected : 

    void **void_ptr;      // array of pointers
    int void_ptr_length;  // length of pointer array
    int last_used;        // index of the last non-NULL index
    int number_valid;     // number of non-NULL entries
    int grow_by;          // resize increment

    virtual void calculate_internals(); // gen last, and # valid

    virtual void swap_index ( int index1, int index2 );  // swap pointers

    virtual int grow_array ( int needed_size );  // request array resize, all
        // internal statistics are updated if resize does happen and returns True

    virtual void clear_index ( int at_index );  // disappears "at_index" and doesnt
          // make any index adjustments. Old contents if not NULL are overwritten.

    virtual void remove_index ( int at_index );  // disappears "at_index" and adjusts
          // all following entries up one index. 

    virtual void set_index ( int at_index, void* pointer = NULL );  // replaces 
          // "at_index" with the passed pointer, old contents is overwritten (lost)
          // It will resize the array only if at_index > length of the array.

    virtual int contract_array();  // get rid of empties at the end of the array
        // if possible, returns True if it succeeded.
 
    virtual void compress_array();  // readjusts indexes so there are no NULLs. 
        // will adjust #valid, last used variables, if necessary.

    virtual int remove_duplicates(); // searches array for duplicate pointers
        // and removes duplicates if any are found, returns True if it found
        // any, then internal stats will be updated.

  public :

    pointer_base();  // constructor
    virtual ~pointer_base();  // destructor

    virtual void set_grow_size ( int increment = 5 ); // sets grow_by sizing

    virtual int get_array_length();  // returns pointer array size

    virtual int get_last();   // get last non-NULL pointer index

    virtual int get_grow_size();  // returns grow_by 

    virtual int get_non_null();   // returns number of non-null indexes

    virtual void invert_array();  // flips valid index smallest to largest.

    virtual int append_array ( pointer_base *append_array = NULL );  // append 
          // entire array at the end of the local array. 

    virtual int merge_array ( pointer_base *append_array, int start_index, 
       int end_index, int place_at );  // more options to merge two arrays

    virtual pointer_base *sub_array ( int from_index, int to_index ); // returns a 
         // subsection of the list, copies pointers values only.

    virtual void *get_index ( int at_index ); // returns void pointer for "at_index"
          // will not resize array, will return NULL is index outside of the array is
          // entered.

    virtual const void *get_index ( int at_index ) const; // returns void pointer for "at_index"
          // will not resize array, will return NULL is index outside of the array is
          // entered.
	  
    virtual void insert_index ( int at_index, void* pointer = NULL ); // inserts 
          // pointer at index with the passed pointer moves following entries down 1
          // It may resize the array, if necessary. 

    virtual void move_index ( int at_index, int to_index );  // takes "at_index" and
          // it inserts it at "to_index", then the array is adjusted to fill holes.
          // and pushes all entries down by 1. Will resize array if necessary.

    virtual void DebugDump();  // view into internals

};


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
// sccs = "@(#) 10/21/93 8.1 char_pointer.hxx LTX"

class char_pointer : public pointer_base
{
   protected :
 
    char *alloc_string ( char* string );
    void dealloc_string ( int at_index );

   public :

   char_pointer();
   ~char_pointer();

   void insert_string ( int position, char* string );
   void set_string ( int position, char* string );
   char* get_string ( int position ) const;
   void DebugDump();

   char* print();   // for PinGroupEditor application 
   void compress_pins();

};


//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: data_storage.hxx
// Created: Mar 13, 1998
// Description: this is a container class that will cache data for a 
// spreadsheet, so it does not have to constantly fetch data.
//

#define CDN_EMPTY  -1         // node has not been filled yet
#define CDN_OK      0         // the node is fine, leave it alone
#define CDN_STRING_CHANGE 1   // the string was changed from the UI
#define CDN_INT_CHANGE    2   // the int was changed from the UI
#define CDN_USER_CHANGE   4   // the user changed data somehow
#define CDN_OUT_OF_DATA   8   // the data needs to be re-got from the real data source
#define CDN_BAD          16   // bad, recreate everything.

#include "char_list.hxx"
#include <string.h>
#include <X11/Intrinsic.h>

// this class will represent the a single element of the target data source.
// it contains state information so that the spreadsheet can mark the data
// as changed, and the data source can also update information behind the 
// spreadsheet.
class cache_data_node       // a data element at a 2d intersection
{
private:
  int dirty_flag;              // was data changed, what should be done...
  int string_cache_index;      // where the string representation of this node is stored
  int data_int;                // if data is not string form
  int data_select;             // meta-select information
  char_list *string_container; // where the strings are kept, passed in from above

public:
  cache_data_node( char_list* list );
  ~cache_data_node();
  char *get_string();
  void DebugDump();  
};

// this class is a row for the 2 dimensional array of
// data nodes.
class ui_data_row : public pointer_base
{
private:
  char_list *string_container;

protected :

  void dealloc_cdn( int at_index );
  
public : 
  ui_data_row( char_list* list );
  virtual ~ui_data_row();
  void DebugDump();
};

// this is the total package. To use, you derive a class from
// this, then change the get/set methods to talk to a specific
// set of functions in the evx libraries
class ui_data_cache : public pointer_base 
{
private:
  char_list *string_container;

protected:
  void dealloc_udr( int at_index );

public:
  ui_data_cache();
  virtual ~ui_data_cache();
  void DebugDump();

  // backend data source access
  virtual void set_data_string ( int row, int column, char *string );
  virtual void set_data_int ( int row, int column, int number );
  virtual void set_data_dirty ( int row, int column, int number );
  virtual char *get_data_string ( int row, int column );
  virtual int get_data_int ( int row, int column );
  virtual int get_data_dirty ( int row, int column );

};


#endif









