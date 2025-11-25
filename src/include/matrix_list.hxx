// the geoMgr version 6-7-90 VG
//

#ifndef _mat_list2_HXX_
#define _mat_list2_HXX_

#ifndef _GNODE_HXX_
#include <gnode.hxx>
#endif

#ifndef _bgo_matrix_hxx_
#include <bgo_matrix.hxx>
#endif

#define AUTOCONFIG_MATRIX 1
#define USERCONFIG_MATRIX 0

class matrix_list {

  protected :

    gnode* header_node;
    int max_col; // current maximuim of rows/cols
    int max_row;
    int *mat_cols; // arrays of col widths and row heights
    int *mat_rows; // used to scroll viewports

    gnode* get_top(void);
    int    empty(void);
    void   insert_top(gnode* a_node_ptr);
    void   insert_bot(gnode* a_node_ptr);
    void scanExtentsMax();       // user specified row_max
    void createExtentArrays ( int row, int col ); // mallocs extent arrays

  public :

    matrix_list( int rows = 0, int columns = 0 )
    {
        header_node = new gnode;
        max_col = columns;
        max_row = rows;
        mat_cols = NULL;
        mat_rows = NULL;
        createExtentArrays( max_row, max_col );
    }

    ~matrix_list(void)
    {
       empty_out();
       if ( mat_rows ) free ((char*) mat_rows );
       if ( mat_cols ) free ((char*) mat_cols ); // free arrays
       delete header_node;
     }

   void  empty_out(void); // completely destroys list except for header node
   int   element_count();             // number of nodes in list

 // generic services

   virtual void  draw_list();                // draw entire viewport
   virtual void  redraw_list( int rect, int recl, int recb, int recr ); // redraw after an expose event
   virtual void* find_object(int findx, int findy);     // finds first object in list at findx,findy
   virtual void  clear_select( int select_level = 1 );  // unselects ALL selected objects in the list
   void* get_node( int row, int col );         // gets first selected node/bgo in the list

 // geo methods

   virtual int   getRowMax();            // returns row_max
   virtual int   getColMax();            // returns col_max
   virtual int   scrollRow( int index ); // returns pixel value to scroll coord object viewport
   virtual int   scrollCol( int index ); // returns pixel value to scroll coord object viewport
   virtual int   assign_cell ( int row, int col, Bgo_matrix *bgo_object ); // inserts bgo into matrix
   virtual void* get_cell ( int row, int col );                            // returns bgo_matrix at x,y
   virtual void  setRowCol( int row, int col );                            // user specified row, col
   virtual void  geoManager( int autoconfig = USERCONFIG_MATRIX );         // (can) creates order out of chaos

   virtual void* find_alpha ( char *str );

};

#endif



