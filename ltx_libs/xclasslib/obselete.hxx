//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: SjUi_Containers.hxx
// Created: Nov 22, 1995
// Description:
//

#ifndef OBSELETE_HXX
#define OBSELETE_HXX

#ifndef BGO_HXX
#endif

#ifndef  XDEFAULTS_HXX
#include  <xdefaults.hxx> 
#endif
 


//   #####  #     # ####### ######  #######
//  #     # ##    # #     # #     # #
//  #       # #   # #     # #     # #
//  #  #### #  #  # #     # #     # #####
//  #     # #   # # #     # #     # #
//  #     # #    ## #     # #     # #
//   #####  #     # ####### ######  #######
//    
//  Jim Lees linked list "stuff"
// static char *GNODE_HXX_SCCS = "%Z% %G% %I% %M% LTX";

class gnode : public l_node  // the derived class for a linked list
{  
    public :
    Bgo* bgo;
    gnode(){ bgo = NULL; };
    ~gnode() {};
    gnode* get_next() { return ( (gnode*)l_node::get_next()); }
    gnode* get_prev(){ return ( (gnode*)l_node::get_prev()); }    
};


////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1990 by Trillium,            //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
// static char *ctname_SCCS ="@(#) 8/25/93 8.2 ctname.hxx LTX";                     
// example of a derived graphical object -- a DT pin prototype  12/4/89  VG    
// names - X11R4 compiant 4/5/90 VG
// 7/8/91  VG    gcm enhancement project  

#define SPECIAL_COLOR   19

class ctname : public Bgo_matrix 
{ 
    private:
    int disp_mode;        // expr/value
    int fill_color;
    int text_color;
    int border_color;
    int select_color;
    int  top_shadow_color; // index into gcm lut for top shadow color
    int  bottom_shadow_color; // index into gcm lut for bottom shadow color

  public: 
    ctname( COORD *system, Gcm *GCm ) : Bgo_matrix ( system, GCm  ) 
    { 
        setType ( BGO_CTNAME ); 
        disp_mode = 0;
        SetMaxExtents(135,20);
        fill_color = GCM_BLACK;
        text_color = GCM_WHITE;
        border_color = GCM_BLACK;
        select_color = GCM_WHITE;
        top_shadow_color = GCM_WHITE;
        bottom_shadow_color = GCM_BLACK;
        identity[SPECIAL_COLOR] = 0;
    }
    ~ctname() {  }
    virtual void set_top_shadow_color ( int index); // set the gcm_lut index for top shadow
    virtual void set_bottom_shadow_color ( int index); // set the gcm_lut index for bottom shadow
    void display ( int x_entry, int y_entry ); // display actual object 
    int display_mode ( int set_value ); // expr/value, -1 = n.c.
    void SetTextColor (int color_index) { text_color = color_index; }
    void SetFillColor (int color_index) { fill_color = color_index;  }
    void SetBorderColor (int color_index) { border_color = color_index; }
    void SetSelectColor (int color_index) { select_color = color_index; }
};

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//                                                                                //
//          Confidential and Proprietary.  Copyright 1989 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX reserves all rights, title and interest with respect to copying,          //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   simple_list.hxx  -  list processing include file for the            //
//                                 3d plot tool.                                  //
//                                                                                //
//  Created:  Val Greene    Jan 16, 1991                                          //
//                                                                                //
//  Purpose:  include file for the simple Bgo container list.                     //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   01/16/91  VG    Initial Implementation                        //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// *simple_list_hxx_SCCS ="%Z% %G% %I% %M% LTX";

class simple_list 
{
    protected:
    gnode* header_node;

    public: 
    simple_list(void) { header_node = new gnode;  }
    virtual ~simple_list(void) 
    { 
        empty_out(); 
        delete header_node; 
    }
    void   empty_out(void);
    int    empty(void);
    virtual void  assign_node( Bgo* the_bgo );
    virtual void  assign_header( Bgo* the_bgo );
    virtual void  draw_list ( int vpw = 32000, int vph = 32000, int hints = 0 ); // draw entire viewport
    virtual void  redraw_list( int rect, int recl, int recb, int recr, int hints = 0  ); // redraw after an expose event
    virtual void  graphics_raise(); // move selected object to place in list above obscurers
    virtual void  graphics_lower(); // move selected object to place in list below obscurers
    virtual void* find_object( int findx, int findy );  // finds first object in list at findx,findy
    virtual int   element_count(); // number of nodes in list
    virtual void* get_element( int count ); // get node # count from list
    virtual void* get_selected_object( int level = 1 ); // gets first selected object in the list
    virtual void* get_selected_type( int bgo_object_type, int select_level = 1 ); // finds selected type object in the list
    virtual void* get_selected_node(); // gets first selected node/bgo in the list
    virtual void  select_bgo(int bgo_object_type, int target_int, int value ); //globally selects a bgo or derived integer
    virtual void  clear_select( int select_level = 1 ); // unselects ALL selected objects in the list
    virtual void  delete_selected_objects(); // deletes ALL selected objects in the list
    virtual void  set_bgo_int( int bgo_object_type, int target_int, int value ); // globally sets a bgo or derived integer
    virtual void* named_object_actions( char *name , int action ); // find, delete, select, based on name, returns obj ptr
    virtual void  extent_max( int *xmax, int *ymax );  // collect maximums
};


//
//  Jim Lees linked list "stuff"
//
// static char *SCCS_MENU_LIST =  "%Z% %G% %I% %M% LTX";

class menu_list
{
  protected:
    gnode* header_node;

    public:
    
    menu_list(void) 
    {
        header_node = new gnode; 
    }
    
    virtual ~menu_list(void) 
    {
        empty_out();
        delete header_node;
    }
    int    empty(void);
    virtual void  empty_out(void);
    
    // generics
    virtual void  draw_list();                // draw entire viewport
    virtual int   element_count();             // number of nodes in list
    virtual void  redraw_list( int rect, int recl, int recb, int recr ); // redraw after an expose event
    virtual void* find_object(int findx, int findy);     // finds first object in list at findx,findy
    virtual void* get_selected_object(int level = 1 );   // gets first selected object in the list
    virtual void  clear_select( int select_level = 1 );  // unselects ALL selected objects in the list
    virtual void  delete_selected_objects();   // deletes ALL selected objects in the list
    virtual void  menu_init ( char *menu_contents, int number ); // makes a menu
    virtual void  menu_positions
    ( int width, int width_origin, int height, int height_origin ); // position LL bgos for a menu
    virtual void* named_object_actions( char *name , int action ); // find, delete, select, based on name, returns obj ptr
};


//
// the geoMgr version 6-7-90 VG
//
// static char *MATRIX_LIST_HXX_SCCS = "%Z% %G% %I% %M% LTX";
//

#define AUTOCONFIG_MATRIX 1
#define USERCONFIG_MATRIX 0

class matrix_list {

    protected:
    gnode* header_node;
    int max_col; // current maximuim of rows/cols
    int max_row;
    int *mat_cols; // arrays of col widths and row heights
    int *mat_rows; // used to scroll viewports
    int    empty(void);
    void   insert_bot(gnode* a_node_ptr);
    void scanExtentsMax();       // user specified row_max
    void createExtentArrays ( int row, int col ); // mallocs extent arrays 

    public:

    matrix_list( int rows = 0, int columns = 0 ) 
    {
        header_node = new gnode; 
        max_col = columns;
        max_row = rows;
        mat_cols = NULL;
        mat_rows = NULL;
        createExtentArrays( max_row, max_col );
    }
    virtual ~matrix_list(void) 
    {
        empty_out();
        if ( mat_rows ) free ( mat_rows );
        if ( mat_cols ) free ( mat_cols ); // free arrays
        delete header_node;
    }
    void  empty_out(void); // completely destroys list except for header node 
    int   element_count(); // number of nodes in list
    // generic services
    virtual void  draw_list(); // draw entire viewport
    virtual void  redraw_list( int rect, int recl, int recb, int recr ); // redraw after an expose event
    virtual void* find_object(int findx, int findy); // finds first object in list at findx,findy
    virtual void  clear_select( int select_level = 1 );  // unselects ALL selected objects in the list
    void* get_node( int row, int col ); // gets first selected node/bgo in the list
    // geo methods 
    virtual int   getRowMax(); // returns row_max
    virtual int   getColMax(); // returns col_max
    virtual int   scrollRow( int index ); // returns pixel value to scroll coord object viewport
    virtual int   scrollCol( int index ); // returns pixel value to scroll coord object viewport
    virtual int   assign_cell ( int row, int col, Bgo_matrix *bgo_object ); // inserts bgo into matrix     
    virtual void* get_cell ( int row, int col ); // returns bgo_matrix at x,y 
    virtual void  setRowCol( int row, int col ); // user specified row, col
    virtual void  geoManager( int autoconfig = USERCONFIG_MATRIX ); // (can) creates order out of chaos 
    virtual void* find_alpha ( char *str );
};

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1990 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//      ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ******            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//  Module:   true_matrix.hxx   -  an array oriented matrix object header file.   //
//                                                                                //
//  Created:  Val Greene   July 27, 1990                                          //
//                                                                                //
//  Purpose:  This is the header file for the array oriented matrix object that   //
//            stores bgo objects.                                                 //
//                                                                                //
//  TR_DEBUG:                                                                     //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   07/27/90  VG    Initial Implementation                        //
//            1.1   01/22/91  BK    Augmented to handle arbitrary size matrix.    //
//            2.0   02/15/91  VG    loose ends handled                            //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
       
class true_matrix {

    protected:
    Bgo_matrix  **mosaic;         // array of pointers to Bgo's
    int         max_col;          // maximum of cols
    int         max_row;          // maximum of rows
    int         *ext_width;       // array of widths across each col for scroll viewports
    int         *ext_height;      // array of heights across each row for scroll viewports
    int         current_row;      // currently accessed row
    int         current_col;      // currently accessed col
    int         x_origin_off;     // x origin offset for the entire matrix
    int         y_origin_off;     // y origin offset for the entire matrix
    void initMosaic (int row, int col); // mallocs mosaic array 
    void clear_out(void); // completely removes all nodes 
    void scanExtentsMax(); // user specified row_max

    public:
    true_matrix( int rows = 0, int columns = 0 )  // constructor 
    {
        mosaic       = NULL;  
        ext_width    = NULL;
        ext_height   = NULL;
        x_origin_off = 0;
        y_origin_off = 0; 
        initMosaic (rows, columns);
    }
    virtual ~true_matrix(void) // destructor
    {
        empty_out();
        clear_out();
        if ( ext_width ) delete  ext_width ;
        if ( ext_height ) delete ext_height ;
        if ( mosaic ) delete mosaic ;
    }
    void  empty_out(void); // completely removes all bgos
    int   element_count(); // number of filled nodes in matrix
    virtual void  draw_list(); // draw entire viewport
    virtual void  redraw_list( int rect, int recl, int recb, int recr ); // redraw after an expose event
    virtual void* find_object(int findx, int findy ); // finds first object in list at findx,findy
    virtual void  clear_select( int select_level = 1 ); // unselects ALL selected objects in the list
    virtual void  delete_object( Bgo_matrix* del_obj ); // deletes inputted bgo  objects
    // **NOTE** named_object_actions() and get_node have been removed                                 
    virtual int   getRowMax(); // returns row_max
    virtual int   getColMax(); // returns col_max
    virtual int   scrollRow( int index ); // returns pixel value to scroll coord object viewport
    virtual int   scrollCol( int index ); // returns pixel value to scroll coord object viewport
    virtual int   assign_cell ( int row, int col, Bgo_matrix *bgo_object );     // inserts bgo into matrix     
    virtual void* get_cell ( int row, int col ); // returns bgo_matrix at x,y 
    virtual void  setRowCol( int row, int col ); // user specified row, col
    virtual void  geoManager( int autoconfig = USERCONFIG_MATRIX ); // (can) creates order out of chaos 
    // new methods not in matrix_list
    virtual int   get_cur_row (); // returns current_row
    virtual int   get_cur_col (); // returns current_col
    virtual void  collectDefaultExtents (); // collects default extents
    virtual int   setRowHeight ( int row, int height ); // set the height of each row
    virtual int   setColWidth ( int col, int width );    // set the width of each col
    virtual void* find_alpha ( char *str ); // finds the cell with matching str
};


#endif









