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
//  Module:   true_matrix.cxx   -  an array oriented matrix object methods file.  //
//                                                                                //
//  Created:  Val Greene   July 27, 1990                                          //
//                                                                                //
//  Purpose:  This is the methods file for the array oriented matrix object that  //
//            stores bgo objects.                                                 //
//                                                                                //
//  TR_DEBUG: BIT_9                                                               //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   07/27/90  VG    Initial Implementation                        //
//            1.1   01/22/91  BK    Augmented to handle arbitrary size matrix.    //
//            1.1   01/24/91  BK    Added TR_DEBUG.                               //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////


#ifndef TRUE_MATRIX_HXX
#include "true_matrix.hxx"
#endif

/* ******************************************************************** */
/*                          initMosaic                                  */
/*  Purpose: mallocs mosaic ext_width and ex_height arrays              */
/* ******************************************************************** */
void true_matrix :: initMosaic (int row, int col) 
{  
 
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::initMosaic (row = %d, col =%d)", row, col);

   Bgo_matrix  **temp_mosaic = NULL;

   if ( mosaic == NULL )  // no matrix exists, create one
   {
      mosaic = (Bgo_matrix **) calloc ( row * col, (sizeof (Bgo_matrix *) ) ); 
      memset( mosaic, 0, sizeof( Bgo_matrix* ) * ( row * col ));
   }
   else  // mosaic matrix is alive, create new matrix, copy old contents into new matrix
   {     // free the old matrix, and assign the new matrix to mosaic.
      temp_mosaic = (Bgo_matrix **) calloc ( row * col, (sizeof (Bgo_matrix *) ) );
      memset( temp_mosaic, 0, sizeof( Bgo_matrix* ) * ( row * col ));
      for ( int irow = 0; irow < max_row; irow++ )
      {
         for ( int icol = 0; icol < max_col ; icol++ )
         {
              TR_DEBUG6 ( UI_SUPPORT, BIT_23, 0,
                "ENTER true_matrix::initMosaic(), coping %d,%d(%d)  to %d,%d(%d)",
                 irow, icol, irow, icol,
                 ( irow * col + icol ), (irow * max_col + icol ));
               temp_mosaic [irow * col + icol] = mosaic [irow * max_col + icol];
         }
      }
      free ((char*) mosaic );
      mosaic = temp_mosaic;
   } 

   if ( ext_width )  // deallocate this array if it exists
   {
     free ((char*) ext_width );
     ext_width = NULL; 
   } 
   ext_width = (int *) calloc ( col, (sizeof (int) ) );  

   if ( ext_height )  // deallocate this array if it exists
   { 
      free ((char*) ext_height ); 
      ext_height = NULL; 
   }
   ext_height = (int *) calloc ( row, (sizeof (int) ) ); 

   max_col = col;
   max_row = row;

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::initMosaic()");
}

/* ******************************************************************** */
/*                          empty_out                                   */
/*  Purpose: completely removes all nodes                               */
/* ******************************************************************** */
void  true_matrix::empty_out (void) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::empty_out()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                
          Bgo_matrix *del = (Bgo_matrix*) mosaic [row*max_col + col];
          if ( del ) delete ( del );
          mosaic [row*max_col + col] = NULL;
      }

   if ( mosaic ) { free ((char*) mosaic );  mosaic = NULL;  }
   if ( ext_width ) { free ((char*) ext_width ); ext_width = NULL;  } 
   if ( ext_height ) { free ((char*) ext_height ); ext_height = NULL;  }
   max_col = 0;
   max_row = 0;
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::empty_out()");
}                      

/* ******************************************************************** */
/*                          clear_out                                   */
/*  Purpose: completely removes all nodes                               */
/* ******************************************************************** */
void  true_matrix::clear_out (void) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::clear_out()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                
          Bgo_matrix *del = (Bgo_matrix*) mosaic[row*max_col + col];
          if ( del ) delete ( del );      // dump BGO
          mosaic [row*max_col + col] = NULL;
      }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::clear_out()");
}                      

/* ******************************************************************** */
/*                          element_count                               */
/*  Purpose:  number of filled nodes in matrix.                         */
/* ******************************************************************** */
int true_matrix::element_count()   
{  
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::element_count()");

   static int count = 0;

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
         if ( mosaic[row*max_col + col] != NULL ) count++;
   return ( count );                                                 

   // The following statment is taken out becuase it's not reachable according to WorkShop6 compiler 
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::element_count()");
} 

/* ******************************************************************** */
/*                          draw_list                                   */
/*  Purpose: draw entire viewport                                       */
/* ******************************************************************** */
void  true_matrix::draw_list() 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::draw_list()");

   TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0,
      "ENTER true_matrix::draw_list(), rows = %d, cols = %d", max_row, max_col);

   for ( int row=0; row < max_row; row++ )
   {
      for ( int col=0; col < max_col; col++ )
      {                                         
         if ( mosaic[row*max_col + col] != NULL )
         {
           TR_DEBUG3 ( UI_SUPPORT, BIT_21, 0,
              "ENTER true_matrix::draw_list(), bgo at %d, %d = %s",
                 row, col, mosaic[row*max_col + col]->getName() );
           mosaic[row*max_col + col]->show( 0,0,32000,32000 );  
         } 
         else
            TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0,
               "ENTER true_matrix::draw_list(), bgo at %d, %d = NULL", row, col);
      }
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::draw_list()");
}

/* ******************************************************************** */
/*                          redraw_list                                 */
/*  Purpose: redraw after an expose event                               */
/* ******************************************************************** */
void  true_matrix::redraw_list( int rect, int recl, int recb, int recr ) 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::redraw_list()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                                            // brute force method....
          if ( mosaic[row*max_col + col] != NULL )
             mosaic[row*max_col + col]->show(rect, recl,  recb,  recr );  
      }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::redraw_list()");
}    

/* ******************************************************************** */
/*                          find_object                                 */
/*  Purpose: finds first object in list at findx, findy                 */
/* ******************************************************************** */
void* true_matrix::find_object(int findx, int findy )
{                  
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::find_object (findx = %d, findy = %d)", findx, findy);

   for ( int row=0; row < max_row; row++ )
   {
      for ( int col=0; col < max_col; col++ )
      {                                          // brute force method....
         if ( mosaic[row*max_col + col] != NULL )
            if ( mosaic[row*max_col + col]->pt_check( findx, findy ) == 1  ) 
            {
               current_row = row;
               current_col = col;
               return ( mosaic[row*max_col + col] );
            }
      }      
   }
   current_row = 0;   /// a faster, kinder find object
   current_col = 0;                                      
   return ( NULL );

   // The following statment is taken out becuase it's not reachable according to WorkShop6 compiler 
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::find_object()");
}                                 

/* ******************************************************************** */
/*                          clear_select                                */
/*  Purpose:  unselects ALL selected objects in the list.               */
/* ******************************************************************** */
void  true_matrix::clear_select( int select_level  )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::clear_select()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {
         if ( mosaic[row*max_col + col] != NULL )
            if ( mosaic[row*max_col + col]->setSelect(BGO_QUERY) == select_level ) 
               mosaic[row*max_col + col]->setSelect(0);
      }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::clear_select()");
}
/* ******************************************************************** */
/*                          delete_object                               */
/*  Purpose:  deletes inputted bgo  objects.                            */
/* ******************************************************************** */
void  true_matrix::delete_object( Bgo_matrix* del_obj )
{                   
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::delete_object()");

   if ( del_obj == NULL ) return;
   bool is_deleted = false;

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {
         if ( mosaic[row*max_col + col] != NULL )
            if ( mosaic[row*max_col + col] == del_obj ) 
            {
                if ( is_deleted == false )
                {
                    delete ( del_obj );
                    is_deleted = true;
                }
                mosaic[row*max_col + col] = NULL;
            }
      }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::delete_object()");
}

/* ******************************************************************** */
/*                          scanExtentsMax                              */
/*  Purpose: scans the extents max in col and row directions.           */
/* ******************************************************************** */
void true_matrix :: scanExtentsMax() 
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::scanExtentsMax()");

   int current_max = 0, row = 0, col = 0;

   for ( row = 0; row < max_row; row++ ) 
   { 
      current_max = 0; // initialize array value 
      for ( col = 0; col < max_col; col++ )  // scan matrix for row widths
      {
         Bgo_matrix *temp = (Bgo_matrix*)get_cell ( row, col );
         if ( temp )
            if ( temp->GetMaxHeight() > current_max ) current_max = temp->GetMaxHeight();
      } 
      if ( row > 0 ) ext_height[row] = ext_height[row-1] + current_max;
         else ext_height[row] = current_max;
   }
   for ( col = 0; col < max_col; col++ ) 
   { 
      current_max = 0;
      for ( row = 0; row < max_row; row++ )  // scan matrix for col widths
      {
         Bgo_matrix *temp = (Bgo_matrix*)get_cell ( row, col );
         if ( temp ) 
            if ( temp->GetMaxWidth() > current_max ) current_max = temp->GetMaxWidth();
      } 
      if ( col > 0 ) 
         ext_width[col] = ext_width[col-1] + current_max;
      else 
         ext_width[col] = current_max;
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scanExtentsMax()");
}

   
/* ******************************************************************** */
/*                          getRowMax                                   */
/*  Purpose:  returns row_max.                                          */
/* ******************************************************************** */
int   true_matrix :: getRowMax() 
{ 
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::getRowMax()");

    return ( max_row );

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::getRowMax()");
}

/* ******************************************************************** */
/*                          getColMax                                   */
/*  Purpose: returns col_max.                                           */
/* ******************************************************************** */
int   true_matrix :: getColMax() 
{ 
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::getColMax()");

    return ( max_col );
   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::getColMax()");
}

/* ******************************************************************** */
/*                          scrollRow                                   */
/*  Purpose: returns pixel value to scroll coord object viewport.       */
/* ******************************************************************** */
int true_matrix :: scrollRow ( int index ) 
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::scrollRow (index = %d)", index);

    int out_value = 0;

    if ( index >= 0 )
       if ( index <= max_row ) 
          if ( index == 0 ) return (0);
          else return ( ext_height[index-1] );
    return ( 0 ); // error

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scrollRow()");
}

/* ******************************************************************** */
/*                          scrollCol                                   */
/*  Purpose: returns pixel value to scroll coord object viewport.       */
/* ******************************************************************** */
int true_matrix :: scrollCol( int index ) 
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::scrollCol (index = %d)", index);

    int out_value = 0;

    if ( index >= 0 )
       if ( index <= max_col )
          if ( index == 0 ) return (0);  
          else return ( ext_width[index-1] );

    return ( 0 );

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scrollCol()");
}

/* ******************************************************************** */
/*                          assign_cell                                 */
/*  Purpose:  inserts bgo into matrix.                                  */ 
/*  return codes :  0= inserted, 1 = deleted, -1 = error                */
/* ******************************************************************** */
int   true_matrix :: assign_cell ( int row, int col, Bgo_matrix *bgo_object )
{       
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::assign_cell (row = %d, col = %d)", row, col);

   Bgo_matrix *del = NULL;
   int        rval = 0;

   if ( ( row > max_row ) || ( col > max_col ) )
   {
      TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
         "true_matrix::assign_cell (row = %d, col = %d) FAILS. Not within matrix!",
             row, col);
      return (-1);
   }

   if ( bgo_object == NULL )
   { 
      del = (Bgo_matrix*) mosaic [row*max_col + col];
      if ( del ) delete ( del ); // will remove current object
      mosaic [row*max_col + col] = NULL; 
      rval = 1;
   }
   else
   {
      mosaic [row*max_col + col] = bgo_object;    // assign it
      mosaic [row*max_col + col]->SetRc ( row, col );  
      rval = 0;
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::assign_cell()");
   return (rval);
}

/* ******************************************************************** */
/*                          get_cell                                    */
/*  Purpose: returns bgo_matrix at x, y.                                */
/* ******************************************************************** */
void * true_matrix :: get_cell ( int row, int col )
{         
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::get_cell (row = %d, col = %d)", row, col);

   if((( 0 <= row ) && ( row < max_row )) &&
      (( 0 <= col ) && ( col < max_col )))
   {
      current_row = row;
      current_col = col;
      return ( mosaic[row*max_col + col] );
   }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cell()");
   return NULL;
}

/* ******************************************************************** */
/*                          setRowCol                                   */
/*  Purpose: user specified row, col with dynamic resizing.             */
/* ******************************************************************** */
void  true_matrix :: setRowCol( int row, int col ) 
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::setRowCol (row = %d, col = %d)", row, col);

   initMosaic ( row, col );

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setRowCol()");
}            

/* ******************************************************************** */
/*                          setRowHeight                                */
/*  Purpose: sets the row Height.                                       */
/* ******************************************************************** */
int true_matrix :: setRowHeight ( int row, int height ) 
{ 
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::setRowHeight (row = %d, height = %d)", row, height);

   if ( height != -1 ) ext_height[row] = height;
   return ( ext_height[row] );

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setRowHeight()");
}

/* ******************************************************************** */
/*                          setColWidth                                 */
/*  Purpose: sets the col width.                                        */
/* ******************************************************************** */
int true_matrix :: setColWidth ( int col, int width )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::setColWidth (col = %d, width = %d)", col, width);

   if ( width != -1 ) ext_width[col] = width;
   return ( ext_width[col] );

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setColWidth()");
} 
                   
/* ******************************************************************** */
/*                          geoManager                                  */
/*  Purpose: creates order out of chaos ...genericly.                   */
/* ******************************************************************** */
void true_matrix :: geoManager( int autoconfig ) 
{
  int row=0, col=0;
  Bgo_matrix *tbgo = NULL;

   TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::geoManager (autoconfig = %d)", autoconfig);

   TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      "\tgeoManager() max_row = %d, max_col = %d", max_row, max_col );

   if ( autoconfig > 0 ) // find extents of the matrix and set max_row,col
   {
      int max_far = element_count(); // how many are in the list TOTAL!
      max_row = 0;
      max_col = 0;  
      for ( col = 0; col < max_far; col++ )  // scan matrix for row widths
      { 
        for ( row = 0; row < max_far; row++ ) 
        {
          tbgo = (Bgo_matrix*) get_cell ( row, col );
          if ( tbgo )
          {
	     if ( row > max_row ) max_row = row;
	     if ( col > max_col ) max_col = col;
          }
        } 
      }
      max_row++;  // fix maxes ....
      max_col++; 
   }  // end autoconfig 

   scanExtentsMax ();  // build max W,H arrays 

   for ( col = 0; col < max_col; col++ )  // size objects
   { 
     for ( row = 0; row < max_row; row++ ) 
     {
        tbgo = (Bgo_matrix*)get_cell ( row, col );
        if ( tbgo ) // its REALLY there ...
        {
           if ( col == 0 )
           { 
             tbgo->setSize( ext_width[col],  -1 ); // set extents of objects
             tbgo->setWCXY( x_origin_off, -1 );            // set WC position 
           } 
           else
           { 
             tbgo->setSize( ext_width[col] - ext_width[col-1], -1 );
             tbgo->setWCXY( x_origin_off + ext_width[col-1], -1);
           }    
           if ( row == 0 )
           { 
             tbgo->setSize( -1, ext_height[row] ) ; // size & set WCXY  
             tbgo->setWCXY( -1, y_origin_off );
           } 
           else
           { 
             tbgo->setSize( -1, ext_height[row] - ext_height[row-1] ); // size & set WCXY  
             tbgo->setWCXY( -1, y_origin_off + ext_height[row-1] );
           } 

        } // end bgo
     } 
  } 

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::geoManager()");
}


/* ******************************************************************** */
/*                          get_cur_row                                 */
/*  Purpose: returns current_row.                                       */
/* ******************************************************************** */
int   true_matrix :: get_cur_row ()
{ 
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::get_cur_row()");

   return ( current_row );

   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cur_row()");
}

/* ******************************************************************** */
/*                          get_cur_col                                 */
/*  Purpose: returns current_col.                                       */
/* ******************************************************************** */
int   true_matrix :: get_cur_col ()
{ 
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::get_cur_col()");

   return ( current_col );
   
   //The following statment is taken out becuase according to WorkShop 6 compile it's unreachable
   //TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cur_col()");
}
/* ******************************************************************** */
/*                          collectDefaultExtents                       */
/*  Purpose: collects default extents.                                  */
/* ******************************************************************** */
void  true_matrix :: collectDefaultExtents ()
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::collectDefaultExtents()");


   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::collectDefaultExtents()");
}

/* ******************************************************************** */
/*                          find_alpha                                  */
/*  Purpose: returns matching object.                                   */
/* ******************************************************************** */
void* true_matrix :: find_alpha ( char *str ) 
{                              
   int matchlen = strlen ( str );
   int bgolen=0, i=0, matched = 0;
   char *mstr = NULL;

   TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
      "ENTER true_matrix::find_alpha (str = %s)", str);

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {
         if ( mosaic[row*max_col + col] != NULL )
         {  
             mstr = mosaic[row*max_col + col]->getName(); // get string ( if any ... ) 
             if ( mstr != NULL )
             {
                bgolen = strlen ( mstr );
                for ( i=0; i<matchlen; i++ )
                {
                   if ( bgolen > i )         // continue
                      if ( str[i] != '?' )   // ignore this char
                         if ( str[i] != mstr[i] )
                            matched = 1;      // disqualify
                }
                if ( matched == 0 ) return ( mosaic[row*max_col + col] ); // found 
                else matched = 0;
             }
          }
       }

   TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::find_alpha()");
   return (NULL); // if no selects found.......
}
