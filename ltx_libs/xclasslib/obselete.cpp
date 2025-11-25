// static char *SCCS = "%Z% %G% %I% %M% LTX";

#include <obselete.hxx> 


    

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
//  Module:   simple_list.cxx  -   methods for list processing objects            //
//                                                                                //
//  Created:  Val Greene          Jan  02, 1991                                   //
//                &                                                               //
//            Bala Kulasekaran                                                    //
//                                                                                //
//  Purpose:  methods for simple list mgmt upon objects.                          //
//                                                                                //
//  History:  Rev   Date     Intls   Comments                                     //
//            ---   ------   -----   -------------------------------------------  //
//            1.0   01/02/91 BK, VG  Initial Implementation                       //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// static char *simple_list_cxx_ SCCS = "%Z% %G% %I% %M%";

void   simple_list :: empty_out(void) 
{
  while(!empty())
    delete header_node->get_next();
}

int    simple_list :: empty(void) 
{
  return( header_node->singular() );
}

void simple_list :: assign_node( Bgo* the_bgo )
{
   if ( the_bgo )
   {
      gnode *trace = new gnode;  // create new linked list node ...
      if ( trace )
      {
        trace->bgo = the_bgo;                 // assign to LL
        trace->insert_after(header_node); 
      }
   }
}

void simple_list :: assign_header( Bgo* the_bgo )
{
   if ( the_bgo )
   {
      gnode *trace = header_node;  // create new linked list node ...
      if ( trace )
        trace->bgo = the_bgo;                 // assign to LL
   }
}

void  simple_list::extent_max( int *xmax, int *ymax )  // collect maximums  12/7/90 VG
{
   gnode* temp = header_node->get_next();
   
   if ( temp != NULL )
   {
     while (temp!=header_node)
     {
       if ( temp != NULL )
         if ( temp->bgo != NULL )
         {
           if ( (temp->bgo->xPos() + temp->bgo->xExt()) > *xmax )
               *xmax = temp->bgo->xPos() + temp->bgo->xExt();
           if ( (temp->bgo->yPos() + temp->bgo->yExt()) > *ymax )
              *ymax = temp->bgo->yPos() + temp->bgo->yExt();
         }
       temp = temp->get_next();
     }
   }
}


void simple_list::draw_list( int vpw, int vph, int )                                     // draw entire viewport
{ 
   gnode* temp = header_node->get_next();
   
   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->bgo != NULL )
         temp->bgo->show( 0, 0, vpw, vph );
     temp = temp->get_next();
   }
}


void simple_list::redraw_list( int rect, int recl, int recb, int recr, int ) // redraw after an expose event
{
   gnode* temp = header_node->get_next();
   
   while (temp!=header_node)
   {
     if ( temp != NULL )
       if ( temp->bgo != NULL )
         temp->bgo->show( rect, recl, recb, recr );
     temp = temp->get_next();
   }
}


void* simple_list::find_object(int findx, int findy )     // finds first object that contains findx,findy
{                                                       // reverse direction of search 4/4/90 VG
  gnode* temp = header_node->get_prev();                // now has to search ENTIRE list, but is more intelligent.

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->pt_check( findx,findy ) == 1 )
         return ( temp->bgo ); 

    temp = temp->get_prev();
  }
                                         
  return ( NULL );  // no takers
}


void* simple_list::get_selected_object( int select_level )     // finds first selected object in the list
{                                          // reverse this one too...
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level ) return ( temp->bgo );  // return selected object
    temp = temp->get_prev();
  }

  return (NULL);  // no takers
}

void* simple_list::get_selected_node() // finds first selected "node" in the list -- Used in gfx raise and lower!!!
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) > 0 ) return ( temp );  // return selected node
    temp = temp->get_next();
  }
  return (NULL);  // no takers
}


void* simple_list::get_selected_type( int bgo_object_type, int select_level )  // finds  selected type object in the list
{
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
         if ( temp->bgo->setType(BGO_QUERY) == bgo_object_type )
            return ( temp->bgo );  // return selected object
    temp = temp->get_prev();
  }                        

  return (NULL);  // no takers
}


void simple_list::delete_selected_objects()  // deletes ALL selected objects in the list
{
  gnode *temp = header_node->get_next();
  gnode *tprev;
  Bgo *tbgo;

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) > 0 )
      {
          tbgo = (Bgo*)temp->bgo; // dump gfx object
          temp->bgo = NULL;       // null out LL reference
          tprev = temp->get_prev();   // hold prev pointer
          delete temp;            // remove LL node ??
          temp = tprev;
          tbgo->EraseALL(); // erase offending object
          if ( tbgo ) delete tbgo;  // call BGO destructor
      }
    temp = temp->get_next();
  }
  draw_list();
}  

void* simple_list::named_object_actions( char *name , int action ) // find, delete, select, based on name, returns obj ptr
{
  gnode *temp = header_node->get_next();
  gnode *tprev;
  Bgo *tbgo;

  if ( !name ) return (NULL);

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
     if ( temp->bgo->getName() ) 
      if ( strcmp ( name, temp->bgo->getName()) == 0 ) // matched, qualified to delete
      {
         switch ( action ) 
         { 
            case 1 : // select
                temp->bgo->setSelect(1);
                return ( temp->bgo );                 
            case 2 : // unselect
                temp->bgo->setSelect(0);
                return ( temp->bgo );                 
            case 3 : // delete
                tbgo = (Bgo*)temp->bgo;   // dump gfx object
                temp->bgo = NULL;         // null out LL reference
                tprev = temp->get_prev(); // hold prev pointer
                delete temp;              // remove LL node ??
                temp = tprev;
                if ( tbgo ) delete tbgo;  // call BGO destructor
                return ( NULL );
            default :  // return objs pointer
                return ( temp->bgo );
          }
      }
    temp = temp->get_next();
  }
  return NULL;
}  


void simple_list::clear_select( int select_level )  // unselects ALL levels of  selected objects in the list
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level )
         temp->bgo->setSelect (0); 
    temp = temp->get_next();
  }     

}  

int simple_list::element_count()  // number of nodes in the list 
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

void* simple_list::get_element( int count )  // number of nodes in the list 
{
  int i = 0;
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
    {
      if ( i == count ) return ( temp->bgo );
      i++;
    }
    temp = temp->get_next();
  }
  return (NULL);
}  


void  simple_list::graphics_raise()   // move selected object to place in list above obscurers
{            
  gnode *trace, *selected;

  trace = header_node->get_prev();  // find last obscurer object
  if ( trace )
  {
    selected = (gnode*)get_selected_node();     // finds first selected object in the list
    if ( selected )
      selected->swap_with ( trace );  
  }
}        


void  simple_list::graphics_lower()   // move selected object to place in list below obscurers
{
  gnode *trace, *selected;

  trace = header_node->get_next();  // find last obscurer object
  if ( trace )
  {
     selected = (gnode*)get_selected_node();     // finds first selected object in the list
     if ( selected ) 
       selected->swap_with ( trace );  
  }
}

void simple_list::set_bgo_int(int, int target_int, int value  ) // globally sets a bgo or derived integer
{
  gnode *trace; 

     trace = header_node->get_next(); 
     while ( trace != header_node ) 
     {            
       if ( trace->bgo != NULL ) 
       switch ( trace->bgo->setType(BGO_QUERY) )
       {
          default : // do base class methods
             switch ( target_int )
             {
                case 0 : trace->bgo->setSelect( value );     break;  // select
                case 1 : trace->bgo->setColors( value, -1 ); break;  // FG color 
                case 2 : trace->bgo->setColors( -1, value ); break;  // BG color 
             }
           break;
       }
       trace = trace->get_next();
     }               
}

void simple_list::select_bgo( int, int, int  ) // globally selects a bgo or derived integer
{
  gnode *trace = header_node->get_next(); 
  while ( trace != header_node ) 
  {            
    if ( trace->bgo != NULL ) 
    switch ( trace->bgo->setType(BGO_QUERY) )
    {   
       default : break;
    }
    trace = trace->get_next();
  }               
}



///
///  new, stupendous, awesum, JL linked list stuff 2/21/90 
///  reversed direction of find_object search 4/4/90 VG
/// 4/6/90 VG added list_coord
/// 4/24/90 VG changed find object - qualifies found object selection intellegence.
// static char *SCCS =  "%Z% %G% %I% %M% LTX";


void   menu_list :: empty_out(void) 
{
  while(!empty())
    delete header_node->get_next();
}

int    menu_list :: empty(void) 
{
  return( header_node->singular() );
}


/////////
/////////  Val/FT program methods 2/22/90 VG
/////////

void menu_list::draw_list( )                                     // draw entire viewport
{
   gnode* temp = header_node->get_next();

   if ( temp != NULL )
   {
    while (temp!=header_node)
    {
      if ( temp != NULL )
        if ( temp->bgo != NULL )
            temp->bgo->show( 0, 0, 32000, 32000 ); 
      temp = temp->get_next();
    }
  }
}


void menu_list::redraw_list( int rect, int recl, int recb, int recr ) // redraw after an expose event
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
      if ( temp != NULL )
        if ( temp->bgo != NULL )
           temp->bgo->show(  rect, recl, recb, recr ); 
    temp = temp->get_next();
  }
}
               

void* menu_list::find_object( int findx, int findy )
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


void* menu_list::get_selected_object( int select_level )     // finds first selected object in the list
{                                          // reverse this one too...
  gnode* temp = header_node->get_prev();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level ) return ( temp->bgo );  // return selected object
    temp = temp->get_prev();
  }
  return (NULL);  // no takers
}

void menu_list::delete_selected_objects()  // deletes ALL selected objects in the list
{
  gnode *temp = header_node->get_next();
  gnode *tprev;
  Bgo *tbgo;

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) > 0 )
      {
          tbgo = (Bgo*)temp->bgo; // dump gfx object
          temp->bgo = NULL;       // null out LL reference
          tprev = temp->get_prev();   // hold prev pointer
          delete temp;            // remove LL node ??
          temp = tprev;
          if ( tbgo ) delete tbgo;  // call BGO destructor
      }
    temp = temp->get_next();
  }
}  

void* menu_list::named_object_actions( char *name , int action ) // find, delete, select, based on name, returns obj ptr
{
  gnode *temp = header_node->get_next();
  gnode *tprev;
  Bgo *tbgo;

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( strcmp ( name, temp->bgo->getName()) == 0 ) // matched, qualified to delete
      {
         switch ( action ) 
         { 
            case 1 : // select
                temp->bgo->setSelect(1);
                return ( temp->bgo );                 
            case 2 : // unselect
                temp->bgo->setSelect(0);
                return ( temp->bgo );                 
            case 3 : // delete
              tbgo = (Bgo*)temp->bgo;   // dump gfx object
              temp->bgo = NULL;         // null out LL reference
              tprev = temp->get_prev(); // hold prev pointer
              delete temp;              // remove LL node ??
              temp = tprev;
              if ( tbgo ) delete tbgo;  // call BGO destructor
             return ( NULL );
          default :  // return objs pointer
            return ( temp->bgo );
        }
      }
    temp = temp->get_next();
  }
  return NULL;
}  


void menu_list::clear_select( int select_level )  // unselects ALL levels of  selected objects in the list
{
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
      if ( temp->bgo->setSelect(BGO_QUERY) == select_level  )
          temp->bgo->setSelect (0); 
    temp = temp->get_next();
  }     
}  

int menu_list::element_count()  // number of nodes in the list 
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


void menu_list::menu_init ( char *menu_contents, int number ) // makes a menu
{
   int i = 0;
   gnode* temp = header_node->get_next();

   while (temp!=header_node)
   {
     if ( temp->bgo != NULL ) 
     {
        temp->bgo->setName ( (char*)menu_contents );    // set name
        temp->bgo->setColors( -1, -1 );   // recolor text = pinName,pinGroup,pinSet
        i++;
        if ( i > number ) return; // stop-gag
     }
     temp = temp->get_next();
   }
}


void menu_list::menu_positions ( int width, int width_origin, int height, int height_origin ) // position LL bgos for a menu
{
  int i = 0;  // node counter
  gnode* temp = header_node->get_next();

  while (temp!=header_node)
  {
    if ( temp->bgo != NULL )
    {
       temp->bgo->setSize( width, height ); // set object size
       temp->bgo->setWCXY( width_origin,  (i * height) + height_origin ); // maps objects world coord position
       i++;
    }
    temp = temp->get_next();
  }
}




///
///  new, stupendous, awesum, JL linked list stuff 2/21/90 
///  reversed direction of find_object search 4/4/90 VG
/// 4/6/90 VG added list_coord
/// 4/24/90 VG changed find object - qualifies found object selection intellegence.
/// static char *SCCS ="%Z% %G% %I% %M% LTX";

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
      if ( mat_rows ) free ( mat_rows );   //free memory
      mat_rows = (int*) malloc ( row * sizeof ( int) ); // get more
      for ( int i = 0; i< row; i++ ) mat_rows[i] = 0; // clear it
   }

   if ( col > 0 )
   {
      if ( mat_cols ) free ( mat_cols );   //free memory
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
  int row,col;
  Bgo_matrix *tbgo;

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
   int current_max, row, col;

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
  //    int out_value = 0;

    if ( mat_rows )
    {
 //     for ( int i=0; i<max_row; i ++)
 //       fprintf ( stderr,"mat_rows[%d] = %d\n", i, mat_rows[i] );

     if ( index >= 0 ){
      if ( index <= max_row ) {
        if ( index == 0 ) {return (0);}
         else {return ( mat_rows[index-1] );}
	}
	}
    


} 

    return ( 0 ); // error
}

int matrix_list :: scrollCol( int index ) // returns pixel value to scroll coord object viewport
{
  //    int out_value = 0;

    if ( mat_cols )
     if ( index >= 0 ){
      if ( index <= max_col ){
        if ( index == 0 ) {return (0);  }
         else {return ( mat_cols[index-1] );}
}}
    return ( 0 );
}

void* matrix_list :: find_alpha ( char *str ) // returns matching object
{         
  gnode* temp = header_node->get_next(); 
  //  Bgo* bgo = NULL;
  int matchlen = strlen ( str );
  int bgolen, i, matched = 0;
  char *mstr;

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
//  // TR_DEBUG: BIT_9                                                               //
//                                                                                //
//  History:  Rev   Date     Intls  Comments                                      //
//            ---   ------   -----  --------------------------------------------  //
//            1.0   07/27/90  VG    Initial Implementation                        //
//            1.1   01/22/91  BK    Augmented to handle arbitrary size matrix.    //
//            1.1   01/24/91  BK    Added // TR_DEBUG.                               //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// static char *TRUE_MATRIX_CXX_SCCS =   "%Z% %G% %I% %M% LTX";
 
/* ******************************************************************** */
/*                          initMosaic                                  */
/*  Purpose: mallocs mosaic ext_width and ex_height arrays              */
/* ******************************************************************** */
void true_matrix :: initMosaic (int row, int col) 
{  
 
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
    //  "ENTER true_matrix::initMosaic (row = %d, col =%d)", row, col);
   Bgo_matrix  **temp_mosaic = NULL;

   if ( mosaic == NULL )  // no matrix exists, create one
   {
      mosaic = (Bgo_matrix **) calloc ( row * col, (sizeof (Bgo_matrix *) ) ); 
   }
   else  // mosaic matrix is alive, create new matrix, copy old contents into new matrix
   {     // free the old matrix, and assign the new matrix to mosaic.
      temp_mosaic = (Bgo_matrix **) calloc ( row * col, (sizeof (Bgo_matrix *) ) );
      for ( int irow = 0; irow < row; irow++ )
      {
         for ( int icol = 0; icol < col ; icol++ )
         {
            if ( ( icol < max_col ) && ( irow < max_row ) )
            {
              // TR_DEBUG6 ( UI_SUPPORT, BIT_23, 0,
               // "ENTER true_matrix::initMosaic(), coping %d,%d(%d)  to %d,%d(%d)",
               //  irow, icol, irow, icol,
               //  ( irow * col + icol ), (irow * max_col + icol ));
               temp_mosaic [irow * col + icol] = mosaic [irow * max_col + icol];
            }
            else 
            {
              // TR_DEBUG3 ( UI_SUPPORT, BIT_23, 0,
              //  "ENTER true_matrix::initMosaic(), setting %d,%d(%d) to NULL",
              //    irow, icol,
              //   ( irow * col + icol ));
               temp_mosaic [irow * col + icol] = NULL;
            }
         }
      }
      free ( mosaic );
      mosaic = temp_mosaic;
   } 

   if ( ext_width )  // deallocate this array if it exists
   {
     free ( ext_width );
     ext_width = NULL; 
   } 
   ext_width = (int *) calloc ( col, (sizeof (int) ) );  

   if ( ext_height )  // deallocate this array if it exists
   { 
      free ( ext_height ); 
      ext_height = NULL; 
   }
   ext_height = (int *) calloc ( row, (sizeof (int) ) ); 

   max_col = col;
   max_row = row;

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::initMosaic()");
}

/* ******************************************************************** */
/*                          empty_out                                   */
/*  Purpose: completely removes all nodes                               */
/* ******************************************************************** */
void  true_matrix::empty_out (void) 
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::empty_out()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                
          Bgo_matrix *del = (Bgo_matrix*) mosaic [row*max_col + col];
          if ( del ) delete ( del );
          mosaic [row*max_col + col] = NULL;
      }

   if ( mosaic ) { free ( mosaic );  mosaic = NULL;  }
   if ( ext_width ) { free ( ext_width ); ext_width = NULL;  } 
   if ( ext_height ) { free ( ext_height ); ext_height = NULL;  }
   max_col = 0;
   max_row = 0;
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::empty_out()");
}                      

/* ******************************************************************** */
/*                          clear_out                                   */
/*  Purpose: completely removes all nodes                               */
/* ******************************************************************** */
void  true_matrix::clear_out (void) 
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::clear_out()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                
          Bgo_matrix *del = (Bgo_matrix*) mosaic[row*max_col + col];
          if ( del ) delete ( del );      // dump BGO
          mosaic [row*max_col + col] = NULL;
      }

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::clear_out()");
}                      

/* ******************************************************************** */
/*                          element_count                               */
/*  Purpose:  number of filled nodes in matrix.                         */
/* ******************************************************************** */
int true_matrix::element_count()   
{  
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::element_count()");

   static int count = 0;

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
         if ( mosaic[row*max_col + col] != NULL ) count++;
   return ( count );                                                 

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::element_count()");
} 

/* ******************************************************************** */
/*                          draw_list                                   */
/*  Purpose: draw entire viewport                                       */
/* ******************************************************************** */
void  true_matrix::draw_list() 
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::draw_list()");

   // TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0,
    //  "ENTER true_matrix::draw_list(), rows = %d, cols = %d", max_row, max_col);

   for ( int row=0; row < max_row; row++ )
   {
      for ( int col=0; col < max_col; col++ )
      {                                         
         if ( mosaic[row*max_col + col] != NULL )
         {
           // TR_DEBUG3 ( UI_SUPPORT, BIT_21, 0,
           //   "ENTER true_matrix::draw_list(), bgo at %d, %d = %s",
            //     row, col, mosaic[row*max_col + col]->getName() );
           mosaic[row*max_col + col]->show( 0,0,32000,32000 );  
         } 
        // else
            // TR_DEBUG2 ( UI_SUPPORT, BIT_21, 0,
             //  "ENTER true_matrix::draw_list(), bgo at %d, %d = NULL", row, col);
      }
   }

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::draw_list()");
}

/* ******************************************************************** */
/*                          redraw_list                                 */
/*  Purpose: redraw after an expose event                               */
/* ******************************************************************** */
void  true_matrix::redraw_list( int rect, int recl, int recb, int recr ) 
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::redraw_list()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {                                            // brute force method....
          if ( mosaic[row*max_col + col] != NULL )
             mosaic[row*max_col + col]->show(rect, recl,  recb,  recr );  
      }

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::redraw_list()");
}    

/* ******************************************************************** */
/*                          find_object                                 */
/*  Purpose: finds first object in list at findx, findy                 */
/* ******************************************************************** */
void* true_matrix::find_object(int findx, int findy )
{                  
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
    //  "ENTER true_matrix::find_object (findx = %d, findy = %d)", findx, findy);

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

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::find_object()");
}                                 

/* ******************************************************************** */
/*                          clear_select                                */
/*  Purpose:  unselects ALL selected objects in the list.               */
/* ******************************************************************** */
void  true_matrix::clear_select( int select_level  )
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::clear_select()");

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {
         if ( mosaic[row*max_col + col] != NULL )
            if ( mosaic[row*max_col + col]->setSelect(BGO_QUERY) == select_level ) 
               mosaic[row*max_col + col]->setSelect(0);
      }

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::clear_select()");
}

/* ******************************************************************** */
/*                          delete_object                               */
/*  Purpose:  deletes inputted bgo  objects.                            */
/* ******************************************************************** */
void  true_matrix::delete_object( Bgo_matrix* del_obj )
{                   
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::delete_object()");

   if ( del_obj == NULL ) return;
   bool is_deleted = false;

   for ( int row=0; row < max_row; row++ )
      for ( int col=0; col < max_col; col++ )
      {
         if ( mosaic[row*max_col + col] != NULL )
            if ( mosaic[row*max_col + col] == del_obj ) 
            {
                if( is_deleted == false )
                {
                    delete ( del_obj );
                    is_deleted = true;
                }
                mosaic[row*max_col + col] = NULL;
            }
      }

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::delete_object()");
}

/* ******************************************************************** */
/*                          scanExtentsMax                              */
/*  Purpose: scans the extents max in col and row directions.           */
/* ******************************************************************** */
void true_matrix :: scanExtentsMax() 
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::scanExtentsMax()");

   int current_max, row, col;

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

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scanExtentsMax()");
}

   
/* ******************************************************************** */
/*                          getRowMax                                   */
/*  Purpose:  returns row_max.                                          */
/* ******************************************************************** */
int   true_matrix :: getRowMax() 
{ 
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::getRowMax()");

    return ( max_row );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::getRowMax()");
}

/* ******************************************************************** */
/*                          getColMax                                   */
/*  Purpose: returns col_max.                                           */
/* ******************************************************************** */
int   true_matrix :: getColMax() 
{ 
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::getColMax()");

    return ( max_col );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::getColMax()");
}

/* ******************************************************************** */
/*                          scrollRow                                   */
/*  Purpose: returns pixel value to scroll coord object viewport.       */
/* ******************************************************************** */
int true_matrix :: scrollRow ( int index ) 
{
   // TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::scrollRow (index = %d)", index);

  //    int out_value = 0;

    if ( index >= 0 )
       if ( index <= max_row ) {
          if ( index == 0 ) {return (0);}
          else {return ( ext_height[index-1] );}
}
    return ( 0 ); // error

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scrollRow()");
}

/* ******************************************************************** */
/*                          scrollCol                                   */
/*  Purpose: returns pixel value to scroll coord object viewport.       */
/* ******************************************************************** */
int true_matrix :: scrollCol( int index ) 
{
   // TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
    //  "ENTER true_matrix::scrollCol (index = %d)", index);

  //    int out_value = 0;

    if ( index >= 0 )
       if ( index <= max_col ){
          if ( index == 0 ) {return (0);  }
          else {return ( ext_width[index-1] );}
}
    return ( 0 );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::scrollCol()");
}

/* ******************************************************************** */
/*                          assign_cell                                 */
/*  Purpose:  inserts bgo into matrix.                                  */ 
/*  return codes :  0= inserted, 1 = deleted, -1 = error                */
/* ******************************************************************** */
int   true_matrix :: assign_cell ( int row, int col, Bgo_matrix *bgo_object )
{       
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
    //  "ENTER true_matrix::assign_cell (row = %d, col = %d)", row, col);

   Bgo_matrix *del;
   int        rval;

   if ( ( row > max_row ) || ( col > max_col ) )
   {
      // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
      //   "true_matrix::assign_cell (row = %d, col = %d) FAILS. Not within matrix!",
       //      row, col);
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

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::assign_cell()");
   return (rval);
}

/* ******************************************************************** */
/*                          get_cell                                    */
/*  Purpose: returns bgo_matrix at x, y.                                */
/* ******************************************************************** */
void * true_matrix :: get_cell ( int row, int col )
{         
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::get_cell (row = %d, col = %d)", row, col);

   if (( row < 0 ) || ( col < 0 )
      || ( row >  max_row  ) || ( col > max_col )) return ( NULL );
   current_row = row;
   current_col = col;
   return ( mosaic[row*max_col + col] );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cell()");
}

/* ******************************************************************** */
/*                          setRowCol                                   */
/*  Purpose: user specified row, col with dynamic resizing.             */
/* ******************************************************************** */
void  true_matrix :: setRowCol( int row, int col ) 
{
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
    //  "ENTER true_matrix::setRowCol (row = %d, col = %d)", row, col);

   initMosaic ( row, col );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setRowCol()");
}            

/* ******************************************************************** */
/*                          setRowHeight                                */
/*  Purpose: sets the row Height.                                       */
/* ******************************************************************** */
int true_matrix :: setRowHeight ( int row, int height ) 
{ 
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::setRowHeight (row = %d, height = %d)", row, height);

   if ( height != -1 ) ext_height[row] = height;
   return ( ext_height[row] );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setRowHeight()");
}

/* ******************************************************************** */
/*                          setColWidth                                 */
/*  Purpose: sets the col width.                                        */
/* ******************************************************************** */
int true_matrix :: setColWidth ( int col, int width )
{
   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::setColWidth (col = %d, width = %d)", col, width);

   if ( width != -1 ) ext_width[col] = width;
   return ( ext_width[col] );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::setColWidth()");
} 
                   
/* ******************************************************************** */
/*                          geoManager                                  */
/*  Purpose: creates order out of chaos ...genericly.                   */
/* ******************************************************************** */
void true_matrix :: geoManager( int autoconfig ) 
{
  int row, col;
  Bgo_matrix *tbgo;

   // TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::geoManager (autoconfig = %d)", autoconfig);

   // TR_DEBUG2 ( UI_SUPPORT, BIT_9, 0,
    //  "\tgeoManager() max_row = %d, max_col = %d", max_row, max_col );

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

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::geoManager()");
}


/* ******************************************************************** */
/*                          get_cur_row                                 */
/*  Purpose: returns current_row.                                       */
/* ******************************************************************** */
int   true_matrix :: get_cur_row ()
{ 
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::get_cur_row()");

   return ( current_row );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cur_row()");
}

/* ******************************************************************** */
/*                          get_cur_col                                 */
/*  Purpose: returns current_col.                                       */
/* ******************************************************************** */
int   true_matrix :: get_cur_col ()
{ 
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::get_cur_col()");

   return ( current_col );

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::get_cur_col()");
}

/* ******************************************************************** */
/*                          collectDefaultExtents                       */
/*  Purpose: collects default extents.                                  */
/* ******************************************************************** */
void  true_matrix :: collectDefaultExtents ()
{
   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"ENTER true_matrix::collectDefaultExtents()");


   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::collectDefaultExtents()");
}

/* ******************************************************************** */
/*                          find_alpha                                  */
/*  Purpose: returns matching object.                                   */
/* ******************************************************************** */
void* true_matrix :: find_alpha ( char *str ) 
{                              
   int matchlen = strlen ( str );
   int bgolen, i, matched = 0;
   char *mstr;

   // TR_DEBUG1 ( UI_SUPPORT, BIT_9, 0,
   //   "ENTER true_matrix::find_alpha (str = %s)", str);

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

   // TR_DEBUG0 ( UI_SUPPORT, BIT_9, 0,"EXIT  true_matrix::find_alpha()");
   return (NULL); // if no selects found.......
}
