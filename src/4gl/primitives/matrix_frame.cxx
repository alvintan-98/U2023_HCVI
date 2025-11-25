////////////////////////////////////////////////////////////////////////////////////
                                                                              // than the displayed window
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
// 4-3-93 VG
// 930823mft added needed constructor and copy operator.
// 9-9-93 VG added basic direction moving abilities, needs constraint checking done.
// 9-15-93 VG enhance selectNextCell() move function and added userCreateBgo() to 
//               provide a central location to create derived bgo_frame classes.
// 1-11-94 VG added drag and drop primitives.
// 8-05-99 JJ LTXun04604: Changed selectNextCell() to wrap around when reaching
//              the end of a row or column.

#define RESIZE_SIZE 5

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

// constructor
matrix_frame::matrix_frame( int inital_cache_length )
  : app_rows( 0 ), // max rows in app
    app_cols( 0 ), // max cols in app
    bgo_cache( NULL ), // array of pointers to Bgo's
    cache_length( 0 ),// maximum of cols
    widths_length( 0 ),
    user_widths( NULL ), // array of widths across each thread col index
    heights_length( 0 ),
    user_heights( NULL ), // array of heights across each thread row index
    selected_row( -1 ),  // currently selected thread row
    selected_col( -1 ),  // currently selected thread col
    scroll_row( 0 ),     // row index at 0,0 in the display matrix
    scroll_col( 0 ),     // column index at 0,0 in the display matrix
    default_width( 100 ),
    default_height( 27 ),
    local_rows( 20 ),
    local_cols( 20 ),
    col0_width( 20 ),
    row0_height( 22 ),
    local_coord( NULL ), // used for bgo_frame creation
    local_gcm( NULL ), // used for bgo_frame creation
    local_icon( 0 ),  // used for bgo_frame creation
    window_width( 0 ),  // width of the drawing area
    window_height( 0 ), // height of the drawing area
    drag_mode( NO_RESIZE_ZONE ),
    old_drag_value( 0 ),
    drag_origin_pixel( 0 ),
    drag_origin_rc( 0 ),
    created_rows( 0 ),
    created_cols( 0 ),
    move_direction( MOVE_DIR_NONE ), 
    dnd_status( 0 ),      // drag and drop status flag 1-11-94 VG
    dnd_source_row( -1 ),  // drag and drop source row
    dnd_source_col( -1 ),  // drag and drop source col
    dnd_source_spare( 0 ),  // drag and drop source spare 
    gcm_move_cursor( 1 ),    // index of drag move cursor in gcm object  1-11-94 VG
    gcm_copy_cursor( 2 ),    // index of drag copy cursor in gcm object
    gcm_vresize_cursor( 3 ),    // index of col resize cursor in gcm object
    gcm_hresize_cursor( 4 ),    // index of row resize cursor in gcm object
    expr_display( 0 ),
    seek_row( 0 ),  //search API current locus
    seek_col( 0 ), 
    seek_pos( 0 ), 
    seek_top( 0 ),  
    seek_bottom( 0 ), 
    seek_left( 0 ), 
    seek_right( 0 ) 
{
    initCache ( inital_cache_length ); // creates/expands bgo pointer array
    setWidth ( local_cols, default_width ); 
    setHeight ( local_rows, default_height );  
}

matrix_frame::matrix_frame( matrix_frame& src)
  : app_rows( 0 ), // max rows in app
    app_cols( 0 ), // max cols in app
    bgo_cache( NULL ), // array of pointers to Bgo's
    cache_length( 0 ),// maximum of cols
    widths_length( 0 ),
    user_widths( NULL ), // array of widths across each thread col index
    heights_length( 0 ),
    user_heights( NULL ), // array of heights across each thread row index
    selected_row( -1 ),  // currently selected thread row
    selected_col( -1 ),  // currently selected thread col
    scroll_row( 0 ),     // row index at 0,0 in the display matrix
    scroll_col( 0 ),     // column index at 0,0 in the display matrix
    default_width( 100 ),
    default_height( 27 ),
    local_rows( 20 ),
    local_cols( 20 ),
    col0_width( 20 ),
    row0_height( 22 ),
    local_coord( NULL ), // used for bgo_frame creation
    local_gcm( NULL ), // used for bgo_frame creation
    local_icon( 0 ),  // used for bgo_frame creation
    window_width( 0 ),  // width of the drawing area
    window_height( 0 ), // height of the drawing area
    drag_mode( NO_RESIZE_ZONE ),
    old_drag_value( 0 ),
    drag_origin_pixel( 0 ),
    drag_origin_rc( 0 ),
    created_rows( 0 ),
    created_cols( 0 ),
    dnd_source_row( -1 ),  // drag and drop source row
    dnd_source_col( -1 ),  // drag and drop source col
    dnd_source_spare( 0 ),  // drag and drop source spare 
    expr_display( 0 ),
    seek_row( 0 ),  //search API current locus
    seek_col( 0 ), 
    seek_pos( 0 ), 
    seek_top( 0 ),  
    seek_bottom( 0 ), 
    seek_left( 0 ), 
    seek_right( 0 ) 
{
    int widthcnt = src.getMaxWidths() - 5; // adjust by 5 because it\'s added back during the set
    int heightcnt = src.getMaxHeights() - 5;
    int defwidth = src.getWidth( widthcnt + 10 ); // returns default_width
    int defheight = src.getHeight( heightcnt + 10 ); // returns the default

    widths_length = heights_length = 0;
    selected_row = selected_col = -1;
    scroll_row = scroll_col = 0;

    setAppRows( src.getAppRows() );
    setAppCols( src.getAppCols() );
    setLocalRows( src.getLocalRows() );
    setLocalCols( src.getLocalCols() );

    col0_width = defwidth;
    row0_height = defheight;
    default_width = defwidth;
    default_height = defheight;
    setHeight( heightcnt, defheight ); // do the hidden malloc only once
    // now deep copy the data across.
    int i = 0;
    for( i=0; i<heightcnt; i++)
	setHeight( i, src.getHeight( i ));
    setWidth( widthcnt, defwidth ); // do the hidden malloc only once
    for( i = 0; i<widthcnt; i++){
	setWidth( i, src.getWidth( i ));
    }

    // now, do the deep copy of the Bgo\'s in the bgo_cache[].

//    cache_length = src.numCacheBgos();
    initCache( src.numCacheBgos() );
    for(int indx=0; indx<cache_length; indx++)
      bgo_cache[indx] = src.getCacheBgo( indx );  // actual copy
}

matrix_frame& matrix_frame::operator=(matrix_frame& src)
{
    int indx = 0;
    if( this != &src ) {  // test that we\'re not doing: X = X;
	if( cache_length ){  // destroy old stuff
	    for(indx=0; indx<cache_length; indx++)
	      delete bgo_cache[indx];
	    cache_length = 0;
            if( bgo_cache ) delete[] bgo_cache;
	    bgo_cache = NULL;
	}
	initCache( src.numCacheBgos() );
	for(indx=0; indx< src.numCacheBgos(); indx++){
	    bgo_cache[ indx ] = new bgo_frame( (bgo_frame &)*src.getCacheBgo( indx ) );
	}
    }
    return *this;
}

int matrix_frame::getDragMode() { return (drag_mode); }  // moved to base class 6-24-93 VG
void matrix_frame::setExprDisplay ( int display_mode ) { expr_display = display_mode; } // 4-11-93 flag for expr-value mode
int matrix_frame::getExprDisplay () { return (expr_display); } // 9-9-93 return flag for expr-value mode
void matrix_frame::setAppRows( int rows ) { app_rows = rows; }  // sets number of app-object rows
void matrix_frame::setAppCols( int columns ) { app_cols = columns; } // sets number of app-object columns
void matrix_frame::addLocalRow() { local_rows++; }  // adds a (pseudo)column to the matrix
void matrix_frame::addLocalCol() { local_cols++; }  // adds a (pseudo)column to the matrix
int matrix_frame::getLocalRows() { return ( local_rows );  }  // for better SB sizing 4-12-93 VG
int matrix_frame::getLocalCols() { return ( local_cols ); }  // for better SB sizing 4-12-93 VG
int matrix_frame::numCacheBgos() { return ( cache_length ); }  // returns length of BGO cache 6-14-93
int matrix_frame::getSelectRow() { return selected_row; } // returns app-relative row selected
int matrix_frame::getSelectCol() { return selected_col; } // returns app-relative column selected
int matrix_frame::getAppRows() { return app_rows; }  // returns number of thread rows
int matrix_frame::getAppCols() { return app_cols; }  // returns number of thread columns
void matrix_frame::setScrollRow( int row_index ) { scroll_row = row_index;  } // sets row scroll offset
int matrix_frame::getScrollRow() { return scroll_row; } // returns col scroll offset
void matrix_frame::setScrollCol( int col_index ) { scroll_col = col_index; } // sets col scroll offset
int matrix_frame::getScrollCol() { return scroll_col; } // returns row scroll offset
// set the size of the users view of the matrix size ( i.e. Add Column )
void matrix_frame::setLocalRows ( int rows ) { local_rows = rows; } // sets the number of local ( vs app ) rows
void matrix_frame::setLocalCols ( int cols ) { local_cols = cols; } // sets the number of local ( vs app ) cols
int matrix_frame::getMaxHeights() { return ( heights_length );  }  // returns length of heights array
int matrix_frame::getMaxWidths() { return ( widths_length );  }  // returns length of widths array
int matrix_frame::getCreatedRows() { return ( created_rows );  } // 7-18-93 VG
int matrix_frame::getCreatedCols() { return ( created_cols );  }  // 7-18-93 VG
void matrix_frame::setDefaultWidth ( int value ) { default_width = value; } // change default width  1-11-94 VG
void matrix_frame::setDefaultHeight ( int value ) { default_height = value; } // change default height 
int matrix_frame::getMoveDirection (){  return (move_direction); } // returns direction declared by the arrow button setting 
void matrix_frame::setMoveDirection ( int move_direct ) { move_direction = move_direct; } // sets direction from arrow button callback 

int matrix_frame::selectNextCell( int do_update )  // performs function to move the selected cell 9-9-93 VG
{
  int move_return = False;
  if ( move_direction != MOVE_DIR_NONE ) // invoke cursor movement if its suppose to be moving
  {
    int new_row = -1;
    int new_col = -1;
    int row = getSelectRow();  // returns select obj row
    int col = getSelectCol();  // returns select obj col

      //visually clear old selected cell
    bgo_frame *lastTh = getSelectedBgo(); // get pointer to last selected BGO
    if ( lastTh )
      {
	lastTh->setSelect(0);
	lastTh->show();
      }
 
    if ( move_direction == MOVE_DIR_RIGHT ) // move right
    {  
       new_row = row;
       new_col = col+1;
       new_col = col_traverse_check ( new_col );
    }
    else if ( move_direction == MOVE_DIR_DOWN  ) // move down
    {
       new_row = row+1;
       new_row = row_traverse_check ( new_row );
       new_col = col;
    }
    else if ( move_direction == MOVE_DIR_LEFT  ) // move left
    {
       new_row = row;
       new_col = col-1;
       new_col = col_traverse_check ( new_col );
    }
    else if ( move_direction == MOVE_DIR_UP ) // move up
    {
       new_row = row-1;
       new_row = row_traverse_check ( new_row );
       new_col = col;
    }
    setAppSelect( new_row, new_col );
      lastTh = get_sbgo ( new_row, new_col ); // do the select visuals
      if ( lastTh )    // faster than an update, draw_list
	{
	  lastTh->setSelect(1);
	  lastTh->show();
	}
    move_return = True;
  }
  if ( do_update == True )
  {
    update();
    draw_list();
  }
  return ( move_return ); 
}

// simplified call to update screen with most current information.
void matrix_frame::update()
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0, "ENTER matrix_frame::update() " );
   layoutMatrix(); // layout bgos
   simpleConnect();
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0, "EXIT matrix_frame::update()" );
}

void matrix_frame::flush_bgo_cache()   // needed to clear cache to install new colors/fonts?  9-17-93 VG
{                                      // obliterate cache, it will get regenerated thru
    if( cache_length > 0 )             // "normal" operations, and get built with the current gcm
    {         // destroy old stuff         selections, so it probably should be done when an Xdefault
	for(int indx=0; indx<cache_length; indx++) // changes ? Im not too sure, but here it is. 
        {
	   delete bgo_cache[indx];
           bgo_cache[indx] = NULL;
        }
	cache_length = 0;
        delete[] bgo_cache;
        bgo_cache = NULL;
    }
}
 
// destructor
matrix_frame::~matrix_frame() 
{
   clear_out(); // destroy bgos
   if( bgo_cache ) delete[] bgo_cache;
   bgo_cache = NULL;
   if( user_widths ) delete[] user_widths;
   user_widths = NULL;
   if( user_heights ) delete[] user_heights;
   user_heights = NULL;
   local_coord = NULL; 
   local_gcm = NULL;
   local_icon = 0; 
   app_rows = 0; 
   app_cols = 0; 
   cache_length = 0;
   widths_length = 0;
   heights_length = 0;
   selected_row = -1;
   selected_col = -1;
   scroll_row = 0;
   scroll_col = 0;
}

int matrix_frame::getWindowWidth() { return (window_width); } // returns screen extents 7-8-93 VG
int matrix_frame::getWindowHeight() { return (window_height); }
void matrix_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"matrix_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93 
   window_width = width;
   window_height = height;
}


// tag a location as selected
void matrix_frame::setAppSelect( int row, int col )
{
   selected_row = row;
   selected_col = col;
}

void matrix_frame::setAppSelectRow ( int value )  // set app select row value  1-14-94 VG
{
   selected_row = value;
}

void matrix_frame::setAppSelectCol ( int value )  // set app select column value  1-14-94 VG
{
   selected_col = value;
}

// configuration so that this objcet can create bgos internally
void matrix_frame::setBgoPointers ( iCOORD *coord_pointer, Gcm *gcm_pointer, Pixmap pixmap_pointer )
{
  TR_DEBUG3 ( UI_SUPPORT, BIT_20, 0,"matrix_frame::setBgoPointers( 0x%X, 0x%X, 0x%X)",
      coord_pointer, gcm_pointer, pixmap_pointer );
  local_coord = coord_pointer; // used for bgo_frame creation
  local_gcm = gcm_pointer; // used for bgo_frame creation
  local_icon = pixmap_pointer;
}

// This method is forwhen a bgo_frame is derived, and needs a new
// constructor to get the new class into the matrix frame bgo cache.
// it is used in getBgo(), which used to be derived under this situation.
// this method provides better isolation.  9-15-93 VG
bgo_frame* matrix_frame::userCreateBgo()  
{
   bgo_frame *return_bgo =  new bgo_frame ( local_coord, local_gcm );  // default bgo_frame  
          // constructor, when a new type bgo_frame is used, put it's constructor here.
   return_bgo->setPixmap ( local_icon ); // perform additional initialization here also.
   return ( return_bgo );   // send it back to matrix_frame::getBgo()
}

//  returns bgo_frame at x, y, creates it if necessary
bgo_frame* matrix_frame::getBgo ( int at_index )
{         
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getBgo( %d )", at_index );
   if ( at_index < 0 ) return ( NULL );
   if ( at_index >= cache_length ) 
      initCache ( at_index + RESIZE_SIZE ); // expand array
   if ( bgo_cache[at_index] == NULL )  // theres nothing there, create the bgo
       bgo_cache[at_index] = userCreateBgo(); // user custom bgo creation 9-15-93 VG
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::getBgo(%d) = 0x%X",
     at_index, bgo_cache[at_index] );
   return ( bgo_cache[at_index] );
}

bgo_frame* matrix_frame::getCacheBgo( int at_index )  // get bgo from cache 6-14-93
{         
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getCacheBgo( %d )", at_index );
   if ( at_index < 0 || at_index > cache_length ) return ( NULL );
   return ( bgo_cache[at_index] );
}

// (re)sizes the screen matrix of bgos
void matrix_frame::initCache ( int count ) 
{  
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0, "ENTER matrix_frame::initCache ( %d)", count );
   bgo_frame **temp_bgo_cache = NULL;
   int number = 0;

   if ( bgo_cache == NULL )  // no matrix exists, create one
   {
      bgo_cache = new bgo_frame *[count]; 
      cache_length = count;
      for ( number = 0; number < cache_length; number++ )
         bgo_cache[number] = NULL;

   }
   else  // bgo_cache matrix is alive, create new matrix, copy old contents into new matrix
   {     // free the old matrix, and assign the new matrix to bgo_cache.
      temp_bgo_cache = new bgo_frame *[count]; 
      for ( number = 0; number < count; number++ )
      {
          if ( number < cache_length )          
             temp_bgo_cache[number] = bgo_cache[number];
          else 
             temp_bgo_cache[number] = NULL;
      }
      delete[] bgo_cache;
      bgo_cache = temp_bgo_cache;
      cache_length = count;
   } 
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::initBgo_Cache()");
}

int matrix_frame::getHeight ( int row ) 
{ 
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getHeight ( row = %d)", row );
   if ( row < 0 ) return ( row0_height); // get title row height
     else if ( row >= heights_length ) return ( default_height ); // 4-20-93 VG
       else return ( user_heights[row] );
}

// sets an entry in the height array, it will expand ( never contracts ) if
// there isnt room for it in the current array.
void matrix_frame::setHeight ( int row, int height ) 
{ 
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::setHeight ( row = %d, height = %d)", row, height);
   int number=0, *temp_array = NULL;

   if ( row < 0 ) // set title row height
   { 
      row0_height = height;
      return;
   }

   if ( heights_length == 0 )
   {
      if( user_heights ) delete[] user_heights;
      user_heights = new int[row+RESIZE_SIZE];  // make new array
      heights_length = row + RESIZE_SIZE;  // report new length
      for ( number = 0; number < heights_length; number ++ )  // initialize
         user_heights[number] = default_height;
   }  // added >= below to fix spr2468, 1-19-96 VG
   else if ( row >= heights_length )  // need to expand height array
   {
      temp_array = new int[row+RESIZE_SIZE];  // make new array
      for ( number = 0; number < row+RESIZE_SIZE; number ++ ) 
        if ( number < heights_length )
          temp_array[number] = user_heights[number]; // copy in old
         else 
          temp_array[number] = default_height;  // initialize
      delete[] user_heights;   // dump old array
      user_heights = temp_array;  // assign new array
      heights_length = row + RESIZE_SIZE; // report new length
   }
   // otherwise its fine
   user_heights[row] = height;  // set value
  TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT matrix_frame::setHeight()");
}

int matrix_frame::getWidth ( int col ) 
{ 
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getWidth ( col = %d )", col );
   if (  col < 0 ) return ( col0_width );
   if (  col >= widths_length ) return ( default_width ); // 4-20-93 VG
   return ( user_widths ? user_widths[col] : default_width );
}

// sets an entry in the width array, it will expand ( never contracts ) if
// there isnt room for it in the current array.
void matrix_frame::setWidth ( int col, int width )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::setWidth (col = %d, width = %d)", col, width);
   int number = 0, *temp_array = NULL;

   if ( col < 0 ) // set vcfname col width
   { 
      if (width +(drag_origin_pixel - getWidth(col)) >= getWindowWidth()
                   && getWindowWidth() > 0) // Then the column is bigger than the displayed width
          width =  width -(width +(drag_origin_pixel - getWidth(col)) - getWindowWidth() + 6);
      col0_width = width;
      return;
   }
   if ( widths_length == 0 )
   {
      if( user_widths ) delete[] user_widths;
      user_widths = new int[col+RESIZE_SIZE];  // make new array
      widths_length = col + RESIZE_SIZE;         // report new length
      for ( number = 0; number < widths_length; number ++ )  // initialize
         user_widths[number] = default_width;
   }  // added >= below to fix spr2468, 1-19-96 VG
   else if ( col >= widths_length )  // need to expand height array
   {
      temp_array = new int[col+RESIZE_SIZE];  // make new array
      for ( number = 0; number < ( col + RESIZE_SIZE ); number ++ )
        if ( number < widths_length )
            temp_array[number] = user_widths[number];  // copy in old
         else
           temp_array[number] = default_width; // initialize
      delete[] user_widths;   // dump old array
      user_widths = temp_array;  // assign new array
      widths_length = col + RESIZE_SIZE; // report new length
   }
   // otherwise its fine
   if (width +(drag_origin_pixel - getWidth(col)) >= getWindowWidth()
                   && getWindowWidth() > 0) // Then the column is bigger than the displayed width
      width =  width -(width +(drag_origin_pixel - getWidth(col)) - getWindowWidth() + 6);
   user_widths[col] = width;  // set value
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::setWidth()");
} 

int matrix_frame::getPixelAtRow ( int row_index ) // returns origin pixel for row index 6-24-93 VG
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getPixelAtRow ( row_index = %d)", row_index );
   int cumm_height = 0;
   if ( row_index == -1 ) return ( cumm_height );
   cumm_height += row0_height;
   for ( int row = 0; row < row_index; row++ )
     cumm_height += getHeight(row);
   return ( cumm_height );
}

int matrix_frame::getPixelAtCol ( int col_index ) // returns origin pixel for col index
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getPixelAtCol( col_index = %d)", col_index );
   int cumm_width = 0;
   if ( col_index == -1 ) return ( cumm_width );
   cumm_width += col0_width;
   for ( int col = 0; col < col_index; col++ )
     cumm_width += getWidth(col);
   return ( cumm_width );
}

int matrix_frame::getMaxRowPixel () // returns total width in pixels
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getMaxRowPixel ()" );
   int cumm_height = 0;
   for ( int row = -1; row < heights_length; row++ )
     cumm_height += getHeight(row);
   return ( cumm_height );
}

int matrix_frame::getMaxColPixel () // returns total height in pixels
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::getMalColPixel ()" );
   int cumm_width = 0;
   for ( int col = -1; col <widths_length ; col++ )
     cumm_width += getWidth(col);
   return ( cumm_width );
}

/* ******************************************************************** */
/*                          clear_out                                   */
/*  Purpose: completely removes all nodes                               */
/* ******************************************************************** */
void matrix_frame::clear_out (void) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::clear_out()");
   if ( bgo_cache ) 
   { 
      for ( int row=0; row < cache_length; row++ )
      {                
         bgo_frame *del_obj = bgo_cache[row];
         if ( del_obj ) delete ( del_obj );
         bgo_cache [row] = NULL;
      }

      delete[] bgo_cache;
   }
   bgo_cache = NULL;
  TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::clear_out()");
}                      

/* ******************************************************************** */
/*                          draw_list                                   */
/*  Purpose: draw entire viewport                                       */
/* ******************************************************************** */
void  matrix_frame::draw_list() 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::draw_list()");
   int tempX = 0, largestX = 0;  // code to clear area where nothing is
   int tempY =0, largestY = 0;  // displayed... 8-2-93 VG
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if (bgo_cache[row]->getSafe() == True ) 
         {
           bgo_cache[row]->show( 0,0,32000,32000 );  
           tempX = bgo_cache[row]->xPos() + bgo_cache[row]->xExt();
           tempY = bgo_cache[row]->yPos() + bgo_cache[row]->yExt();
           if ( tempX > largestX ) largestX = tempX;
           if ( tempY > largestY ) largestY = tempY;
         }
   }
   if ( largestX < getWindowWidth() ) 
      XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
           largestX+1, 0, 0, 0, False );
   if ( largestY < getWindowHeight() ) 
      XClearArea ( local_gcm->get_display(), local_coord->getSwid(),
         0, largestY+1, 0, 0, False );
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::draw_list()");
}

/* ******************************************************************** */
/*                          redraw_list                                 */
/*  Purpose: redraw after an expose event                               */
/* ******************************************************************** */
void  matrix_frame::redraw_list( int rect, int recl, int recb, int recr ) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::redraw_list()");
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if (bgo_cache[row]->getSafe() == True ) 
           bgo_cache[row]->show(rect, recl,  recb,  recr );  
   }
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::redraw_list()");
}    

/* ******************************************************************** */
/*                          find_object                                 */
/*  Purpose: finds first object in list at findx, findy                 */
/* ******************************************************************** */
bgo_frame* matrix_frame::findBgo( int findx, int findy )
{                  
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::findBgo (findx = %d, findy = %d)", findx, findy);
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if ( bgo_cache[row]->getSafe() == True ) 
           if ( bgo_cache[row]->pt_check( findx, findy ) == 1  ) 
             return ( bgo_cache[row] );
   }
   return ( NULL );
}                                 

/* ******************************************************************** */
/*                          clear_select                                */
/*  Purpose:  unselects ALL selected objects in the list.               */
/* ******************************************************************** */
void matrix_frame::clearSelect( int select_level  )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::clear_select()");
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
        if ( bgo_cache[row]->setSelect(BGO_QUERY) == select_level ) 
           bgo_cache[row]->setSelect(0);
   }
   selected_row = -1; // swat well known selects
   selected_col = -1;
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::clear_select()");
}

/* ******************************************************************** */
/*                          get_selected_object                         */
/*  Purpose:  gets first selected object in the list.                   */
/* ******************************************************************** */
bgo_frame* matrix_frame::getSelectedBgo( int level ) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::get_selected_object()");
   for ( int row=0; row < cache_length; row++ )
   {
      if ( bgo_cache[row] != NULL )
         if ( bgo_cache[row]->getSafe() == True ) 
           if ( bgo_cache[row]->setSelect(BGO_QUERY) == level ) 
             return ( bgo_cache[row] );
   }
   return (NULL); // if no selects found.......
}

/* ******************************************************************** */
/*                          delete_object                               */
/*  Purpose:  deletes inputted bgo  objects.                            */
/* ******************************************************************** */
void matrix_frame::deleteBgo( int at_index )
{                   
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"ENTER matrix_frame::delete_object()");
   if ( at_index >= 0 && at_index < cache_length ) return;
   bgo_frame *del_obj = bgo_cache[at_index];
   delete ( del_obj );
   bgo_cache[at_index] = NULL;
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::delete_object()");
}

/* ******************************************************************** */
/*                         setBgo                                       */
/*  Purpose:  inserts bgo into matrix.                                  */ 
/*  return codes :  0= inserted, 1 = deleted, -1 = error                */
/* ******************************************************************** */
void matrix_frame::setBgo ( int at_index, bgo_frame *bgo_object )
{       
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,
      "ENTER matrix_frame::setBgo ( %d, 0x%X )",  at_index, bgo_object);
   bgo_frame *del_obj = NULL;
   if ( at_index < 0 && at_index >= cache_length )
   {
      TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,
         "matrix_frame::setBgo ( %d, 0x%X )FAILS. Not within matrix!",
            at_index, bgo_object );
      return;
   }
   if ( bgo_cache[at_index] != NULL )  // roll away the stone
   {    
      del_obj = bgo_cache[at_index];
      delete ( del_obj ); 
      bgo_cache[at_index] = NULL;
   }
   if ( bgo_object == NULL )
      bgo_cache [at_index] = NULL; 
   else
      bgo_cache [at_index] = bgo_object; // assign it
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT  matrix_frame::setBgo()");
}

void matrix_frame::layoutMatrix()
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_20, 0,"ENTER vcfMatrix::layoutMatrix() matrix is %d x %d",
        local_rows, local_cols );
   int row=0, column=0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   for ( count=0; count < cache_length; count++ ) // safe the bgo_cache
      if ( bgo_cache[count] != NULL ) bgo_cache[count]->resetSafe();
   local_bgo_counter = 0; // reset bgo_counter
   TR_DEBUG1 ( UI_SUPPORT, BIT_20, 0,"vcfMatrix::layoutMatrix() cleared cache, length = %d",
      cache_length);

   row = column = -1;    // just do it (tm)
   cumm_width = cumm_height = 0;
   temp = getBgo( local_bgo_counter );
   if ( temp )
   {
      temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
      temp->setAppCoord ( row, column );
      temp->setSafe();
      if ( row == selected_row && column == selected_col )
	  temp->setSelect(1);
      local_bgo_counter++;
   }
   created_rows = 1;  // init these 7-18-93 VG
   created_cols = 1;
   cumm_width += getWidth ( column );
   for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
   {
      temp = getBgo( local_bgo_counter ); // just do it (tm)
      if ( temp )
      {
         temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
         temp->setAppCoord ( row, column );
         temp->setSafe();
	 if ( row == selected_row && column == selected_col )
	     temp->setSelect(1);
         local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      created_cols++;  // increment col count 
      if ( cumm_width > window_width ) break;  // bail after we reach window edge
   }
   cumm_height += getHeight( row );
   for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
   {
      column = -1; 
      cumm_width = 0;
      temp = getBgo( local_bgo_counter );
      if ( temp )
      {
         temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
         temp->setAppCoord ( row, column );
         temp->setSafe();
	 if ( row == selected_row && column == selected_col )
	     temp->setSelect(1);
         local_bgo_counter++;
      }
      cumm_width += getWidth ( column );
      for ( column = scroll_col; column < local_cols; column++ ) // scan across columns
      {
         temp = getBgo( local_bgo_counter );
         if ( temp )
         {
            temp->configureBgo ( cumm_width, cumm_height, getWidth(column), getHeight(row) );
            temp->setAppCoord ( row, column );
            temp->setSafe();
            if ( row == selected_row && column == selected_col )
                temp->setSelect(1);
            local_bgo_counter++;
         }
         cumm_width += getWidth ( column );
         if ( cumm_width > window_width ) break; // bail when whe reach window edge
      }
      cumm_width = 0;
      cumm_height += getHeight( row );
      created_rows++;  // increment row count 
      if ( cumm_height > window_height ) break; // bail when whe reach window bottom
   }
   TR_DEBUG0 ( UI_SUPPORT, BIT_20, 0,"EXIT matrix_frame ::layoutMatrix()");
}

void matrix_frame::simpleConnect()
{
   int arow = -1 , acol = -1, count = 0;
   char string[132];

   for ( count=0; count<cache_length; count++ )
   {
      if ( bgo_cache[count] != NULL )
         if ( bgo_cache[count]->getSafe() == True )
         {
            arow = bgo_cache[count]->getAppRow();
            acol = bgo_cache[count]->getAppCol();
            if ( arow < 0 || acol < 0 )
            {
                bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
            }
            if ( arow == -1 && acol == -1 )  // make label
               bgo_cache[count]->labelString ( "#" );
            else if ( arow == -1 ) // make labels
            {
                sprintf ( string, "Column%d", acol );
                bgo_cache[count]->labelString (string);
            }
            else if ( acol == -1 ) // install counts
            {
                 sprintf ( string, "%d", arow );
                 bgo_cache[count]->labelString ( string );
            }
              else // get road-rubber interface
              {
                bgo_cache[count]->labelString (" " );  
              }
         }
   }
}

/*   ROW and COLUMN resize functionality 6-17-93 VG

   Zone layout in a "cell", the capture width of the left and right zones
    is 10 pixels presently, and the division of the top and bottom zones
    is set at 50% of the current height of the cell. There is also a 
    minimum size of 6 pixels. Bottom and right zones get higher selection
    priority for minimum size considerations. There is a built in error
    of at the most 12 pixels where the ending line will be dropped 
    because the offset from the starting point is not subtracted from
    whatevere edge it was closest to ( sorry ).

       -----------------------------------------------------
      |         |              T                  |         | 
      |         |                                 |         | 
      |    L    |---------------------------------|    R    | 
      |         |                                 |         | 
      |         |              B                  |         | 
       -----------------------------------------------------

  Operations 

      M2 + LeftZone = NOP
      M2 + TopZone = NOP
      M2 + RightZone = adjusts width of the initially selected cell.
      M2 + BottomZone = adjusts height of the initially selected cell.
      M2 + Shift + LeftZone = changes the widths of the target cell and its
                    neighbor cell to the left. The cummulative width of both
                    cells does not change unless the line is pulled past the
                    furthest edge of the heighbor cell.
      M2 + Shift + TopZone =  changes the heights of the target cell and its
                                neighbor cell above it.
      M2 + Shift + RightZone =  changes the widths of the target cell and its
                                neighbor cell to the right.
      M2 + Shift + BottomZone = changes the heights of the target cell and its
                                neighbor cell below it. 
*/      

void matrix_frame::startDragArea( int at_x, int at_y, int modifier_key ) // for resizing r/c 6-16-93 VG
{
   //int peter_paul = False;
   drag_mode = NO_RESIZE_ZONE;
   bgo_frame *target = findBgo( at_x, at_y );  // look for the bgo under the cursor
   if ( target )
   {
      drag_mode = target->reportResizeZone( at_x, at_y );  // find orientation

      //if ( modifier_key & ShiftMask ) peter_paul = True;

/* I don't get this??? LEFT and TOP MATCHES ALWAYS FAIL ??  -BB 3/98 LTXtr15506
      if (  peter_paul == False && ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == TOP_RESIZE_ZONE ) )
      {
         drag_mode = NO_RESIZE_ZONE;  // reset mode 
         return; // only has operations in other mode.
      }
--------*/
      if ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == RIGHT_RESIZE_ZONE )
      {
        local_gcm->change_window_cursor ( local_coord->swid, gcm_hresize_cursor ); // 1-11-94 VG
        old_drag_value = at_x;
        drag_origin_pixel = at_x;
        drag_origin_rc = target->getAppCol(); 
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
              at_x, 0, at_x, window_height );  // draw 1st drag line
      }
      else // where going up and down...
      {
        local_gcm->change_window_cursor ( local_coord->swid, gcm_vresize_cursor ); // 1-11-94 VG
        old_drag_value = at_y;
        drag_origin_pixel = at_y;
        drag_origin_rc = target->getAppRow(); 
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
               0, at_y, window_width, at_y  );  // draw 1st drag line
      }
  }
}

void matrix_frame::motionDragArea( int current_x, int current_y )
{
    if ( drag_mode == LEFT_RESIZE_ZONE || drag_mode == RIGHT_RESIZE_ZONE )
    {
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
        old_drag_value = current_x;
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
             old_drag_value, 0, old_drag_value, window_height );  // draw new drag line
    }
    else if ( drag_mode == TOP_RESIZE_ZONE || drag_mode == BOTTOM_RESIZE_ZONE ) 
    {
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
        old_drag_value =  current_y;
        XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
               0, old_drag_value, window_width, old_drag_value  );  // draw new drag line
    }
}

void matrix_frame::stopDragArea( int current_x, int current_y, int modifier_key )
{
    int target_size = 0, neighbor_size = 0;
    int peter_paul = False;

    if (  modifier_key & ShiftMask ) peter_paul = True;

    XUndefineCursor( local_gcm->get_display(), local_coord->swid ); // 1-11-94 VG
    XFlush( local_gcm->get_display() );

    if ( drag_mode == LEFT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
           {    
               neighbor_size = getWidth( drag_origin_rc - 1 ) + (current_x - drag_origin_pixel);
               setWidth ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getWidth( drag_origin_rc ) - (current_x - drag_origin_pixel);  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setWidth ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink left column, grow origin column
           {
                neighbor_size = getWidth( drag_origin_rc - 1 ) - (drag_origin_pixel - current_x);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getWidth( drag_origin_rc ) + (drag_origin_pixel - current_x);
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setWidth ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == RIGHT_RESIZE_ZONE )
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
             old_drag_value, 0, old_drag_value, window_height );  // draw old drag line
         if ( current_x > drag_origin_pixel ) //  shrink origin column, grow left column
         { 
             if ( peter_paul == True )
             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) - (current_x - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setWidth ( drag_origin_rc+ 1, neighbor_size );  // change size
             } 
             target_size = getWidth( drag_origin_rc ) + (current_x - drag_origin_pixel);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth()) 
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
             else if (current_x >=  getWindowWidth()) 
                  target_size = getWindowWidth() - 6; //don't allow the column to be bigger 
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getWidth( drag_origin_rc + 1 ) + (drag_origin_pixel - current_x);
                setWidth ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getWidth( drag_origin_rc ) - (drag_origin_pixel - current_x);  // get current col size
             if (target_size + drag_origin_pixel - getWidth( drag_origin_rc) >= getWindowWidth()) 
             target_size = getWidth( drag_origin_rc ) + (getWindowWidth() - drag_origin_pixel - 6);  // get current col size
             else if (current_x >= getWindowWidth()) 
                  target_size = getWindowWidth() - 6; //don't allow the column to be bigger 
                                                      // than the displayed window
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setWidth ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();   // change screen
    }
    else if ( drag_mode == TOP_RESIZE_ZONE ) 
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line
         if ( peter_paul == True )
         {
           if ( current_y > drag_origin_pixel ) //  shrink origin column, grow upper column
           { 
               neighbor_size = getHeight( drag_origin_rc - 1 ) + ( current_y - drag_origin_pixel );
               setHeight ( drag_origin_rc-1, neighbor_size );  // change size
               target_size = getHeight( drag_origin_rc ) - ( current_y - drag_origin_pixel );  // get current col size
               if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
               setHeight ( drag_origin_rc, target_size );  // change size
           }
           else  //  shrink upper column, grow origin column
           {
                neighbor_size = getHeight( drag_origin_rc - 1 ) - (drag_origin_pixel - current_y );
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc - 1, neighbor_size );  // change size
                target_size = getHeight( drag_origin_rc ) + (drag_origin_pixel - current_y );
                if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
                setHeight ( drag_origin_rc, target_size );  // change size
            }
            update();
            draw_list();   // change screen
         }
    }
    else if ( drag_mode == BOTTOM_RESIZE_ZONE ) 
    {
         XDrawLine ( local_gcm->get_display(), local_coord->swid, (GC)local_gcm->get_GC(GCM_5), 
               0, old_drag_value, window_width, old_drag_value  );  // draw old drag line

         if ( current_y > drag_origin_pixel ) //  shrink origin column, grow left column
         { 
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) - (current_y - drag_origin_pixel);
                if ( neighbor_size< 6 ) neighbor_size = 6;
                setHeight ( drag_origin_rc+ 1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) + (current_y - drag_origin_pixel);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         else  //  shrink left column, grow origin column
         {
             if ( peter_paul == True )
             {
                neighbor_size = getHeight( drag_origin_rc + 1 ) + (drag_origin_pixel - current_y);
                setHeight ( drag_origin_rc+1, neighbor_size );  // change size
             }
             target_size = getHeight( drag_origin_rc ) - (drag_origin_pixel - current_y);  // get current col size
             if ( target_size < 6 ) target_size = 6;   // do min size check, no max !
             setHeight ( drag_origin_rc, target_size );  // change size
         }
         update();
         draw_list();  // change screen
    }
   drag_mode = NO_RESIZE_ZONE;
   old_drag_value = 0;
   drag_origin_pixel = 0;
   drag_origin_rc = 0;
}

void matrix_frame::DebugDump()
{
   fprintf ( stderr, "matrix_frame::DebugDump() size = %lu bytes, address = 0x%p\n", sizeof (matrix_frame), this );
   fprintf ( stderr, "local_rows = %d, local_cols = %d, app_rows = %d, app_cols = %d\n", local_rows, local_cols, app_rows, app_cols );
   fprintf ( stderr, "selected_row = %d, selected_col = %d, scroll_row = %d, scroll_col = %d\n",selected_row,selected_col,scroll_row, scroll_col);
   fprintf ( stderr, "window_width = %d, window_height = %d, expr_display = %d, move_dir = %d\n", window_width, window_height, expr_display, move_direction );
   fprintf ( stderr, "default_width = %d, default_height = %d, col0_width = %d, row0_height =%d\n", default_width, default_height, col0_width, row0_height);
   fprintf ( stderr, " created_rows = %d, created_cols = %d, drag_mode = %d dnd_mode = %d\n", created_rows, created_cols, drag_mode, dnd_status );
   fprintf ( stderr, "local_gcm = 0x%tX, local_coord = 0x%tX ", (uintptr_t)local_gcm, (uintptr_t)local_coord ); // 32_to_64_porting
   if ( local_coord ) local_coord->DebugDump();
     else fprintf ( stderr, "\n");
   fprintf ( stderr, "bgo_cache = 0x%tX, bgos = %d \n", (uintptr_t)bgo_cache, cache_length  ); // 32_to_64_porting
   for ( int i=0; i<cache_length; i++ )
   {
      if ( bgo_cache[i] != NULL )
      {
          fprintf ( stderr, "    BGO %3d = ", i );
          bgo_cache[i]->DebugDump();
      } else
         fprintf ( stderr, "    BGO %3d 0x%tX\n", i, (uintptr_t)bgo_cache[i] ); // 32_to_64_porting
   }
   fprintf ( stderr, " user_widths =0x%tX, widths_length = %d\n", (uintptr_t)user_widths, widths_length ); // 32_to_64_porting
   if ( user_widths )
   {
      for ( int uw=0; uw<widths_length; uw++)
      {
         fprintf ( stderr, "%d  ", user_widths[uw]);
         if ( uw % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   } 
   fprintf ( stderr, " user_heights =0x%tX, heights_length = %d\n", (uintptr_t)user_heights, heights_length ); // 32_to_64_porting
   if ( user_heights )
   {
      for ( int uh=0; uh<heights_length; uh++)
      {
         fprintf ( stderr, "%d  ", user_heights[uh]);
         if ( uh % 8 == 0 ) fprintf ( stderr,"\n   " );
       }
       fprintf ( stderr,"\n" );
   } 
}


/* 
     ROW and COLUMN drag and drop zone added to bgo_frame->qualifyDragSelection()
             -----------------------------------------------------
            |         |              T                  |         | 
            |         |---------------------------------|         | 
            |    L    |       NO_RESIZE (DnD Zone)      |    R    | 
            |         |---------------------------------|         | 
            |         |              B                  |         | 
             -----------------------------------------------------
*/      

// Used to start a drag operation. The Application must qualify the bgo as draggable and
// if successful, return True or return False and attempt column resize activities.
int matrix_frame::DragStart ( int xpos, int ypos, int modifier_key  ) 
{
    setDropStatus( False );
    bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
    if ( selectedBgo )
    {
       if ( selectedBgo-> qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
       {
          if (  modifier_key & ShiftMask )
          local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-11-94 VG
          else local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-11-94 VG
          setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
          setDropStatus( True );
       }
   }
   return ( getDropStatus() );
}

// Used when a drop occurs, the application queries the bgo ( if any ) the drow occured
// in, and if the bgo has compatible data, so it can accept the drop or ignore it.
void matrix_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key  )
{
   int mode = modifier_key;
   if ( getDropStatus() == True )
   {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      bgo_frame *selectedBgo = (bgo_frame*)findBgo ( xpos, ypos );
      if ( selectedBgo )
      {
         int row = selectedBgo->getAppRow();
         int col = selectedBgo->getAppCol();

            // do compatibility data checks here

         setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
         setDropStatus ( False );
         update();
         draw_list();  
      }
   }
}

void matrix_frame::DragCancel() // aborts drag operation. 1-11-94 VG
{
   if ( getDropStatus() == True )
   {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
   }
}

// returns status of drag and drop operation. 1-11-94 VG
int matrix_frame::getDropStatus() 
{
    return dnd_status;
}

// for matrix_frame internal use. It updates the status of drag and drop operation. 1-11-94 VG
void matrix_frame::setDropStatus( int value )
{
   dnd_status = value;
}
 
// Encodes the row/col/spare coordinate of the drag source for use when a drop
// or drag cancel occurs. The spare field is for applications which may need to
// store more context information than a simple r/c.
void matrix_frame::setDragSource ( int source_row, int source_col, int spare )
{
    dnd_source_row = source_row;  // drag and drop source row
    dnd_source_col = source_col;  // drag and drop source col
    dnd_source_spare = spare;  // drag and drop source spare 
}

// returns the drag site information
int matrix_frame::getDragSource ( int element )
{
  if ( element == EV_DRAG_ROW ) return ( dnd_source_row );
    else if ( element == EV_DRAG_COL ) return ( dnd_source_col );
     else if ( element == EV_DRAG_SPARE ) return ( dnd_source_spare );
       else return ( dnd_source_row );
}

// let the matrix_frame know the location of move and copy drag cursors
void matrix_frame::registerDragDropCursors ( int move_cursor, int copy_cursor )
{
    gcm_move_cursor = move_cursor;    // index of drag move cursor in gcm object  1-11-94 VG
    gcm_copy_cursor = copy_cursor;    // index of drag copy cursor in gcm object
}

// let the matrix_frame know the location of resize cursors
void matrix_frame::registerResizeCursors ( int vresize, int hresize )
{
   gcm_vresize_cursor = vresize;    // index of col resize cursor in gcm object
   gcm_hresize_cursor = hresize;    // index of row resize cursor in gcm object
}



int matrix_frame::row_traverse_check( int wanted_cell )
{
  if ( wanted_cell>= getLocalRows() ) return 0;
  if ( wanted_cell < 0 ) return getLocalRows()-1;
  return wanted_cell;
}

int matrix_frame::col_traverse_check( int wanted_cell )
{
  if ( wanted_cell>= getLocalCols() ) return 0;
  if ( wanted_cell < -1 ) return getLocalCols()-1;
  return wanted_cell;
}

bgo_frame *matrix_frame::get_sbgo ( int row, int col )
{
  int count = 0;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  if (  bgo_cache[count]->getAppRow() == row && bgo_cache[count]->getAppCol() == col )
	    return bgo_cache[count];
    }
  return NULL;
}

void matrix_frame::ResetSeekPosition ()
{
  seek_row=0;    // seed current locus
  seek_col=0;    // seed current locus
  seek_pos=0;    // seed current locus
  seek_top=0;     // limit range top
  seek_bottom = INT_MAX; // limit range bottom
  seek_left=0;    // limit range left side
  seek_right= INT_MAX;   // limit range right side
}

void matrix_frame::GetSeekPosition (int *irow, int *icol, int *ipos )
{
  *irow = seek_row;
  *icol = seek_col;
  *ipos = seek_pos;
}

// this method depends on the current search to set the location
// of the from string. It will check this and return 1 if it is
// unable to do this action. Otherwise it will return 0 on success

//// NOTE - You will HAVE to derive this method because there is no
//// generic get/set string method in the base matrix_frame.

int matrix_frame::ReplaceCellSubstring ( int row, int col, int position, char *from_str, char* to_str  )
{
  int fslen = 0, tslen = 0, clen = 0;
  if ( from_str == NULL ) return 1; // duh, where's the from string
  if ( position == SEARCH_CELL_END ) return 1; 
  fslen = strlen (from_str);
  if (to_str) tslen =strlen (to_str); // its possible to send in a NULL for the to string.

  //////  ******* Here is the place you need to change the method ******
  char *cell_string = NULL; ///// get_sheet_text ( row, col, 0, 1 ); // get the cell string - sheet specific! 

  if ( cell_string ) // has one, continue
    {
      clen = strlen ( cell_string );
      
      /// make sure the expect substring is in the target string - the user may
      // have already replaced the str does it matter if were case sensitive or not ???
      if ( strncasecmp( &cell_string[position], from_str, fslen ) != 0 ) return 1;    
      
      char *new_value = NULL; // make a new string
      int nn = 0, nlen = clen + tslen + 1;
      new_value = new char[nlen];   // make a new string composition
      for ( nn=0; nn<nlen; nn++ ) new_value[nn] = '\0'; // clear!
      
      for ( nn=0; nn< position; nn++ ) // copy 
	new_value[nn] = cell_string [nn];
      strcat ( new_value, to_str ); // append replace str
      for ( nn=position; nn<clen; nn++ ) // append remaining old text
	new_value[nn+tslen] = cell_string[nn+fslen];
      
      //////  ******* Here is the other place you need to change the method ******
      //// set_sheet_text ( row, col, (const char *)new_value );  // send it back - sheet specific

      bgo_frame *cell = get_sbgo ( row, col ); // returns a bgo from the cache
      if (cell) cell->show( 0,0,32000,32000 ); 
      delete [] new_value;
      new_value = NULL;
      return 0;
    }
  return 1;
}

// find where we are, and where we should go next...
// eeek.
int matrix_frame::NextSeekPosition ( int *irow, int *icol, int *ipos, int dir ) 
{
  // the 'pos' value is a little triki, because we dont know how
  // long the string in the cell is here ( though we could look it
  // up I suppose, burn some more time ). When do we like overflow
  // into the next cell ? Assign it MAX_INT to seek_pos when were 
  // done scanning ++ and 0 when were scanning -- ?
  
  if ( !dir ) // going downwards
    {
      if ( seek_pos == SEARCH_CELL_END ) // go to the next cell
	{
	  seek_pos = SEARCH_CELL_BEGIN; // next!
	  seek_col++; // inc col count
	  if ( seek_col > seek_right ) // hit the right wall
	    {
	      seek_col = seek_left; // make it the left wall
	      seek_row++; // and inc the row count
	      if ( seek_row > seek_bottom ) // weve reached bottom
		{
		  *irow = seek_row;
		  *icol = seek_col;
		  *ipos = seek_pos;
		  return 0; // start to dig. were done
		}
	    }
	}
      else  // go to the next pos in the current cell.
	seek_pos++;
      
      *irow = seek_row;
      *icol = seek_col;
      *ipos = seek_pos;
      return 1; // we can keep on working.
    }
  else // up, up and away.
    {
      
      if ( seek_pos == SEARCH_CELL_BEGIN ) // go to the next cell
	{
	  seek_pos = SEARCH_CELL_END; // next!
	  seek_col--; // inc col count
	  if ( seek_col < seek_left ) // hit the left wall
	    {
	      seek_col = seek_right; // make it the left wall
	      seek_row--; // and inc the row count
	      if ( seek_row < seek_top ) // weve reached topside
		{
		  *irow = seek_row;
		  *icol = seek_col;
		  *ipos = seek_pos;
		  return 0; // were done
		}
	    }
	}
      else  // go to the prev pos in the current cell.
	seek_pos--; 
      
      *irow = seek_row;
      *icol = seek_col;
      *ipos = seek_pos;
      return 1; // keep on working.
    }

// The following code is unreachable
//  *irow = -1;
//  *icol = -1;
//  *ipos = -1;
//  return 0; // were lost.
}


// find string - workhorse that makes the magic happen.

//// NOTE - You will HAVE to derive this method because there is no
//// generic get/set string method in the base matrix_frame.

int matrix_frame::FindString ( char *search_string, int csen, int dir, Boolean useValue ) 
{
  //useValue;   // LTXun21745 03-04-03 MEM added useValue to be consistent with 
              // the new spreadsheet findstring. This allows an app to specify 
              // what value/expression display mode to use.
  if ( search_string == NULL ) return False;
  int ival = False; 
  int row = 0, col = 0, pos = 0, slen = 0, clen = 0;
  int search_result = False;
  char *cell_string = NULL;
  bgo_frame *lastTh =  NULL;

  seek_top = 0; // set up default seek range to be the entire sheet.
  seek_bottom = getAppRows(); // might need getLocalRows() - sheet specific
  seek_left=0;
  seek_right = getAppCols(); //  might need getLocalCols() - sheet specific
  
  slen = strlen ( search_string );
  if ( slen == 0 ) return False;
  
  while ( NextSeekPosition ( &row, &col, &pos, dir ) != 0 )
    { 
      //////  ******* Here is the place you need to change the method ******
      cell_string = NULL; //// get_sheet_text ( row, col, 0, 1 );  // get string - derived class specific

      if ( cell_string && (strlen (cell_string) > 0)  ) // has one, continue
	{
	  clen = strlen ( cell_string );
	  if ( !dir ) // go thataway >
	    {
	      if ( clen >= slen && clen > 0 && pos < clen ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // fish on!
		    {
		      // move the entry cell to where the match is
		      lastTh = getSelectedBgo(); // get pointer to last selected BGO
		      if ( lastTh )
			{
			  lastTh->setSelect(0);
			  lastTh->show();
			}
		      setAppSelect( row, col );
		      lastTh = get_sbgo ( row,  col ); // do the select visuals
		      if ( lastTh )    // faster than an update, draw_list
			{
			  lastTh->setSelect(1);
			  lastTh->show();
			}
		      
		      seek_row=row;    // current locus
		      seek_col=col;    // current locus
		      seek_pos=pos;    // current locus
		      
 		      // replace all function can be coded here
		      
		      return True; // we've matched therefor we be.
		    }
		}
	      else seek_pos = SEARCH_CELL_END; // did you signal?
	    }
	  else // rev search, make 7 up yours.
	    {
	      if ( pos == SEARCH_CELL_END )  { pos = clen; seek_pos = clen; }
	      if ( clen >= slen && clen > 0 && pos >= 0 ) // we can compare it
		{
		  if ( !csen ) search_result = strncasecmp(&cell_string[pos], search_string, slen );
		  else search_result = strncmp( &cell_string[pos], search_string, slen ); // 3-21-95 VG
		  if ( search_result == 0 ) // matched
		    {
		      // move the entry cell to where the match is
		      lastTh = getSelectedBgo(); // get pointer to last selected BGO
		      if ( lastTh )
			{
			  lastTh->setSelect(0);
			  lastTh->show();
			}
		      setAppSelect( row, col );
		      lastTh = get_sbgo ( row,  col ); // do the select visuals
		      if ( lastTh )    // faster than an update, draw_list
			{
			  lastTh->setSelect(1);
			  lastTh->show();
			}
		      
		      seek_row=row;    // current locus
		      seek_col=col;    // current locus
		      seek_pos=pos;    // current locus
		      
 		      // replace all function can be coded here

 		      return True; 
		    }
		}
	      else seek_pos = 0; // did you signal?
	    }
	}
      else // null or empty string, tag it and keep lookin
	{
	  if (!dir) seek_pos = SEARCH_CELL_END;
	  else seek_pos = 0; // did you signal?
	}
    }
  return False; // it doesnt exist
}

