///
///  new, stupendous, awesum, JL linked list stuff 2/21/90
///  reversed direction of find_object search 4/4/90 VG
/// 4/6/90 VG added list_coord
/// 4/24/90 VG changed find object - qualifies found object selection intellegence.

#include <stdlib.h>
#include <string.h>
#include "matrix_list.hxx"


void matrix_list :: insert_bot(gnode* a_node_ptr)
{
  a_node_ptr->insert_before(header_node);
}


void   matrix_list :: empty_out(void)
{
  while(!empty())
    delete header_node->get_next();
}


int    matrix_list :: empty(void)
{
  return( header_node->singular() );
}


void matrix_list::draw_list()      // draw entire viewport
{
   gnode* temp = header_node->get_next();

   if ( temp != NULL )
   {
     while (temp!=header_node)
     {
       if ( temp != NULL )
         if ( temp->bgo != NULL )
         {
            Bgo_matrix *t1 = ( Bgo_matrix*)temp->bgo;  // recast
            if ( t1 )
            {
               if (( t1->GetRow() > -1 ) && ( t1->GetRow() < max_row ) &&
                  ( t1->GetCol() > -1 ) && ( t1->GetCol() < max_col ))
                t1->show( 0, 0, 32000, 32000 );  // dont show orphans !!
            }
         }
      temp = temp->get_next();
    }
  }
}


void matrix_list::redraw_list( int rect, int recl, int recb, int recr ) // redraw after an expose event
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
      if ( temp != NULL )
        if ( temp->bgo != NULL )
        {
          Bgo_matrix *t1 = ( Bgo_matrix*)temp->bgo;  // recast
          if ( t1 )
            if (( t1->GetRow() > -1 ) && ( t1->GetRow() < max_row ) &&
                ( t1->GetCol() > -1 ) && ( t1->GetCol() < max_col ))
                   t1->show( rect, recl, recb, recr );
        }
    temp = temp->get_next();
  }
}


void* matrix_list::find_object(int findx, int findy ) // simple find object
{
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->pt_check( findx,findy ) == 1 )
         return ( temp->bgo );

    temp = temp->get_prev();
  }
  return ( NULL );  // no takers
}


void matrix_list::clear_select( int select_level )  // unselects ALL levels of  selected objects in the list
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
      {
          temp->bgo->setSelect (0);
      }
    temp = temp->get_next();
  }
//  draw_list();  -- removed application programmer is now responsible for re-showing
}


int matrix_list::element_count()  // number of nodes in the list
{
  int i = 0;
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL ) i++;
    temp = temp->get_next();
  }
  return (i);
}


void* matrix_list::get_node( int row, int col ) // finds gnode with attached BGO at r,c
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp )
      if ( temp->bgo != NULL )
      {
         Bgo_matrix *ct = (Bgo_matrix*) temp->bgo;  // recast to use methods
         if (( ct->GetRow() == row ) && ( ct->GetCol() == col )) return ( temp );
       }
    temp = temp->get_next();
  }
  return (NULL);  // no takers
}


void* matrix_list::get_cell ( int row, int col )  // returns ctname at x,y
{
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
    {
      Bgo_matrix *ct = (Bgo_matrix*) temp->bgo;  // recast to use methods
      if (( ct->GetRow() == row ) && ( ct->GetCol() == col )) return ( ct );
    }
    temp = temp->get_prev();
  }
  return (NULL);  // no takers
}


int matrix_list :: assign_cell ( int row, int col, Bgo_matrix *bgo_object ) // mates a gnode-bgo_matrix
{
    gnode *temp = (gnode*)get_node ( row, col );
    if ( temp ) // dump bgo, reassign it  !!!
    {
       if ( temp->bgo )
       {
         Bgo_matrix *del_bgo = (Bgo_matrix*)temp->bgo;
         delete del_bgo;
         fprintf ( stderr, "assign_node removing offending obj at %d,%d\n", row, col );
       }
       bgo_object->SetRc ( row, col );  // SET these suckers Just in case ...
       temp->bgo = (Bgo*) bgo_object;
    }
    else
    {
       temp = new gnode;
       if ( temp )
       {
          bgo_object->SetRc ( row, col );  // SET these suckers Just in case ...
          temp->bgo = (Bgo*) bgo_object;
          insert_bot ( temp );
       }
    }
   return (0);
}


void matrix_list :: createExtentArrays ( int row, int col ) // mallocs extent arrays
{
   if ( row > 0 )
   {
      if ( mat_rows ) free ((char*) mat_rows );   //free memory
      mat_rows = (int*) malloc ( row * sizeof ( int) ); // get more
      for ( int i = 0; i< row; i++ ) mat_rows[i] = 0; // clear it
   }

   if ( col > 0 )
   {
      if ( mat_cols ) free ((char*) mat_cols );   //free memory
      mat_cols = (int*) malloc ( col * sizeof ( int) ); // get more
      for ( int i = 0; i< col; i++ ) mat_cols[i] = 0; // clear it
   }
}


void  matrix_list :: setRowCol( int row, int col )              // user specified row, col
{
   max_row = row;
   max_col = col;
   createExtentArrays ( max_row, max_col );
}


void matrix_list :: geoManager( int autoconfig ) // creates order out of chaos ...genericly
{
  int row=0, col=0;
  Bgo_matrix *tbgo = NULL;

//   fprintf ( stderr, "geoManager() rows = %d, cols = %d\n", max_row, max_col );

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

   createExtentArrays ( max_row, max_col );
   scanExtentsMax ();  // build max W,H arrays

   if ( mat_rows && mat_cols )
   {
      for ( col = 0; col < max_col; col++ )  // size objects, put in missing objects -- at JWs request
      {
        for ( row = 0; row < max_row; row++ )
        {
           tbgo = (Bgo_matrix*)get_cell ( row, col );
           if ( tbgo ) // its REALLY there ...
           {
              if ( col == 0 )
              {
                tbgo->setSize( mat_cols[col],  -1 ); // set extents of objects
                tbgo->setWCXY( 0, -1 );            // set WC position
              }
              else
              {
                tbgo->setSize( mat_cols[col] - mat_cols[col-1], -1 );
                tbgo->setWCXY( mat_cols[col-1], -1);
              }
              if ( row == 0 )
              {
                tbgo->setSize( -1, mat_rows[row] ) ; // size & set WCXY
                tbgo->setWCXY( -1, 0 );
              }
              else
              {
                tbgo->setSize( -1, mat_rows[row] - mat_rows[row-1] ); // size & set WCXY
                tbgo->setWCXY( -1, mat_rows[row-1] );
              }

           } // end bgo
        }
     }
   }
}


void matrix_list :: scanExtentsMax() // user specified row_max
{
   int current_max=0, row=0, col = 0;

   if ( mat_rows == NULL || mat_cols == NULL ) return;

   for ( row = 0; row < max_row; row++ )
   {
      current_max = 0; // initialize array value
      for ( col = 0; col < max_col; col++ )  // scan matrix for row widths
      {
         Bgo_matrix *temp = (Bgo_matrix*)get_cell ( row, col );
         if ( temp )
          if ( temp->GetMaxHeight() > current_max ) current_max = temp->GetMaxHeight();
      }
      if ( row > 0 ) mat_rows[row] = mat_rows[row-1] + current_max;
         else mat_rows[row] = current_max;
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
      if ( col > 0 ) mat_cols[col] = mat_cols[col-1] + current_max;
       else mat_cols[col] = current_max;
   }
}


int matrix_list :: getRowMax() // returns row_max
{
   return ( max_row );
}


int matrix_list :: getColMax() // returns col_max
{
   return ( max_col );
}


int matrix_list :: scrollRow( int index ) // returns pixel value to scroll coord object viewport
{
    int out_value = 0;

    if ( mat_rows )
    {
 //     for ( int i=0; i<max_row; i ++)
 //       fprintf ( stderr,"mat_rows[%d] = %d\n", i, mat_rows[i] );

     if ( index >= 0 )
      if ( index <= max_row )
        if ( index == 0 ) return (0);
         else return ( mat_rows[index-1] );
    }

    return ( 0 ); // error
}

int matrix_list :: scrollCol( int index ) // returns pixel value to scroll coord object viewport
{
    int out_value = 0;

    if ( mat_cols )
     if ( index >= 0 )
      if ( index <= max_col )
        if ( index == 0 ) return (0);
         else return ( mat_cols[index-1] );

    return ( 0 );
}

void* matrix_list :: find_alpha ( char *str ) // returns matching object
{
  gnode* temp = header_node->get_next();
  Bgo* bgo = NULL;
  int matchlen = strlen ( str );
  int bgolen=0, i=0, matched = 0;
  char *mstr = NULL;

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
    {
       mstr = temp->bgo->getName(); // get string ( if any ... )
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
          if ( matched == 0 ) return ( temp->bgo ); // we found a wiener...
           else matched = 0;
       }
    }
    temp = temp->get_next();
  }
  return (NULL);  // nobody
}




