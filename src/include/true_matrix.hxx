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

#ifndef TRUE_MATRIX_HXX
#define TRUE_MATRIX_HXX

#ifndef _bgo_matrix_hxx_
#include <bgo_matrix.hxx>
#endif

#define AUTOCONFIG_MATRIX 1
#define USERCONFIG_MATRIX 0
       
class true_matrix {

  protected :
    Bgo_matrix  **mosaic;         // array of pointers to Bgo's
    int         max_col;          // maximum of cols
    int         max_row;          // maximum of rows
    int         *ext_width;       // array of widths across each col for scroll viewports
    int         *ext_height;      // array of heights across each row for scroll viewports
    int         current_row;      // currently accessed row
    int         current_col;      // currently accessed col
    int         x_origin_off;     // x origin offset for the entire matrix
    int         y_origin_off;     // y origin offset for the entire matrix

    void initMosaic (int row, int col); 
                        // mallocs mosaic array 
    void clear_out(void); 
                        // completely removes all nodes 
    void scanExtentsMax();       
                        // user specified row_max

  public :
   true_matrix( int rows = 0, int columns = 0 )  // constructor 
   {
      mosaic       = NULL;  
      ext_width    = NULL;
      ext_height   = NULL;
      x_origin_off = 0;
      y_origin_off = 0; 
      initMosaic (rows, columns);
   }

   virtual ~true_matrix(void)              // destructor
   {
       empty_out();
       clear_out();
       if ( ext_width ) delete  ext_width ;
       if ( ext_height ) delete ext_height ;
       if ( mosaic ) delete mosaic ;
   }

   void  empty_out(void); 
                      // completely removes all bgos

   int   element_count();   
                      // number of filled nodes in matrix

   virtual void  draw_list();           
                      // draw entire viewport

   virtual void  redraw_list( int rect, int recl, int recb, int recr ); 
                      // redraw after an expose event

   virtual void* find_object(int findx, int findy );     
                      // finds first object in list at findx,findy

   virtual void  clear_select( int select_level = 1 );  
                      // unselects ALL selected objects in the list
   virtual void  delete_object( Bgo_matrix* del_obj );        
                      // deletes inputted bgo  objects

   // **NOTE** named_object_actions() and get_node have been removed                                 
   virtual int   getRowMax();            
                      // returns row_max

   virtual int   getColMax();            
                      // returns col_max

   virtual int   scrollRow( int index ); 
                      // returns pixel value to scroll coord object viewport

   virtual int   scrollCol( int index ); 
                      // returns pixel value to scroll coord object viewport

   virtual int   assign_cell ( int row, int col, Bgo_matrix *bgo_object ); 
                      // inserts bgo into matrix     

   virtual void* get_cell ( int row, int col );                            
                      // returns bgo_matrix at x,y 

   virtual void  setRowCol( int row, int col );                            
                      // user specified row, col

   virtual void  geoManager( int autoconfig = USERCONFIG_MATRIX );         
                      // (can) creates order out of chaos 

   // new methods not in matrix_list
   virtual int   get_cur_row ();     
                      // returns current_row

   virtual int   get_cur_col ();     
                      // returns current_col

   virtual void  collectDefaultExtents ();
                      // collects default extents

   virtual int   setRowHeight ( int row, int height );
                      // set the height of each row

   virtual int   setColWidth ( int col, int width );
                      // set the width of each col

   virtual void* find_alpha ( char *str );
                      // finds the cell with matching str
};

#endif

