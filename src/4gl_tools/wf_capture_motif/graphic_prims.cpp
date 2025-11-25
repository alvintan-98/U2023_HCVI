////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1994 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// 3-15-94 VG

#ifndef _graphic_prims_hxx_
#include <graphic_prims.hxx>
#endif


// #          #    #    #  ######          #####     ##    #    #  #    #
// #          #    ##   #  #               #    #   #  #   ##   #  #   #
// #          #    # #  #  #####           #####   #    #  # #  #  ####
// #          #    #  # #  #               #    #  ######  #  # #  #  #
// #          #    #   ##  #               #    #  #    #  #   ##  #   #
// ######     #    #    #  ###### #######  #####   #    #  #    #  #    #

line_bank::line_bank( int color, int dash )
{
   color_ref = color;
   dash_ref = dash;
   lines = new XSegment[5];    memset( lines, 0, sizeof( XSegment[5] ));
   num_lines = 0;
   lines_alloced = 5; 
   rects = new XRectangle [5]; memset( rects, 0, sizeof( XRectangle[5] ));
   num_rects = 0;
   rects_alloced = 5;
}

line_bank::~line_bank()
{
   if( lines ) delete[] lines;
   lines = NULL;
   if( rects ) delete[] rects;
   rects = NULL;
}

int line_bank::get_num( int line_rect )
{
   if ( line_rect == LINE_BANK_LINE ) return ( num_lines );
     else return ( num_rects );
}

int line_bank::add_line ( int x1, int y1, int x2, int y2 )
{
//   fprintf ( stderr, "0x%X %d line_bank::add_line ( %d, %d, %d, %d )\n", this, num_lines, x1, y1, x2, y2 );
   if ( num_lines >= lines_alloced ) // expand
   {
      XSegment *new_lines = new XSegment[ num_lines + 20 ];
      memset( new_lines, 0, ( sizeof( XSegment ) * ( num_lines + 20 )));
      for ( int i=0; i<num_lines; i++ )
      {
          new_lines[i].x1 = lines[i].x1;
          new_lines[i].y1 = lines[i].y1;
          new_lines[i].x2 = lines[i].x2;
          new_lines[i].y2 = lines[i].y2;
      }
      lines_alloced = num_lines + 20;
      delete[] lines;
      lines = new_lines;
   }
   lines[num_lines].x1 = x1;  
   lines[num_lines].y1 = y1;  
   lines[num_lines].x2 = x2;  
   lines[num_lines].y2 = y2;  
   num_lines++;
   return (0);
}

int line_bank::add_rect ( int x1, int y1, int width, int height )
{
   if ( num_rects >= rects_alloced ) // expand
   {
      XRectangle *new_rects = new XRectangle[ num_rects + 20 ];
      memset( new_rects, 0, ( sizeof( XRectangle ) * (  num_rects + 20 )));
      for ( int i=0; i<num_rects; i++ )
      {
          new_rects[i].x = rects[i].x;
          new_rects[i].y = rects[i].y;
          new_rects[i].width = rects[i].width;
          new_rects[i].height = rects[i].height;
      }
      rects_alloced = num_rects + 20;
      delete[] rects;
      rects = new_rects;
   }
   rects[num_rects].x = (short)x1;  
   rects[num_rects].y = (short)y1;  
   rects[num_rects].width = (unsigned short)width;  
   rects[num_rects].height = (unsigned short)height;  
   num_rects++;
   return (0);
}

int line_bank::add_frect ( int x1, int y1, int x2, int y2 )
{
   if ( num_rects >= rects_alloced ) // expand
   {
      XRectangle *new_rects = new XRectangle[ num_rects + 20 ];
      for ( int i=0; i<num_rects; i++ )
      {
          new_rects[i].x = rects[i].x;
          new_rects[i].y = rects[i].y;
          new_rects[i].width = rects[i].width;
          new_rects[i].height = rects[i].height;
      }
      rects_alloced = num_rects + 20;
      delete rects;
      rects = new_rects;
   }
   // calc rect stats from line-like interface 1-13-97 VG 
   rects[num_rects].x = (short)x1;  
   rects[num_rects].y = (short)y1;  
   rects[num_rects].width = (unsigned short)x2-x1;  
   rects[num_rects].height = (unsigned short)y2-y1;  
   num_rects++;
   return (0);
}

void line_bank::DebugDump()
{
   int i = 0;
   fprintf ( stderr,"line_bank::DebugDump() color = %d, dash = %d\n", color_ref, dash_ref );
   fprintf ( stderr,"lines %d, %d alloced\n", num_lines, lines_alloced );
   for ( i=0; i<num_lines; i++)
     fprintf ( stderr,"\tline %d = %d, %d, %d, %d\n", i,
         lines[i].x1,  lines[i].y1,  lines[i].x2,  lines[i].y2 );
   fprintf ( stderr,"rects %d, %d alloced\n", num_rects, rects_alloced );
   for ( i=0; i<num_rects; i++)
     fprintf ( stderr,"\trect %d = %d, %d, %d, %d\n", i,
         rects[i].x, rects[i].y, rects[i].width, rects[i].height );
   fprintf ( stderr,"\n" );
}

//  #####   #    #  #       #    #          #          #    #    #  ######   ####
//  #    #  #    #  #       #   #           #          #    ##   #  #       #
//  #####   #    #  #       ####            #          #    # #  #  #####    ####
//  #    #  #    #  #       #  #            #          #    #  # #  #            #
//  #    #  #    #  #       #   #           #          #    #   ##  #       #    #
//  #####    ####   ######  #    # #######  ######     #    #    #  ######   ####

line_bank *bulk_lines::alloc_bank ( int color, int dash )
{
   line_bank *bank = new line_bank ( color, dash );
   return ( bank );
}

void bulk_lines::dealloc_bank ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
       line_bank *bank = (line_bank *)get_index ( at_index );
       if( bank ) delete bank;
       clear_index ( at_index );
    }
}

bulk_lines::bulk_lines()
{
}

bulk_lines::~bulk_lines()
{
   for ( int i=0; i<void_ptr_length; i++ )
      dealloc_bank(i);
   void_ptr_length = 0;
}

line_bank *bulk_lines::get_bank ( int color, int dash )
{
   line_bank *bank = NULL;
   for ( int i=0; i<void_ptr_length; i++ )
   {
       bank = (line_bank*)get_index ( i );
       if ( bank )
          if ( bank->is_bank ( color, dash ) )
             return ( bank );
   }
   return ( NULL );
}

void bulk_lines::set_line ( int color, int dash, int x1, int y1, int x2, int y2 )
{
   line_bank *bank = get_bank ( color, dash );
   if ( bank == NULL ) // create it anyway
   {
      bank = alloc_bank ( color, dash );
//      fprintf ( stderr, "bulk_lines::set_line() bank = 0x%X\n", bank );
      insert_index ( 0, (void*)bank );
   }
//   fprintf ( stderr, "0x%X bulk_lines::set_line ( %d, %d, %d, %d, %d, %d )\n", bank, color, dash, x1, y1, x2, y2 );
   bank->add_line ( x1, y1, x2, y2 );
}

void  bulk_lines::set_rect( int color, int dash, int x1, int y1, int width, int height )
{
   line_bank *bank = get_bank ( color, dash );
   if ( bank == NULL ) // create it anyway
   {
      bank = alloc_bank ( color, dash );
//      fprintf ( stderr, "bulk_lines::set_rect() bank = 0x%X\n", bank );
      insert_index ( 0, (void*)bank );
   }
   bank->add_rect ( x1, y1, width, height );
}

void  bulk_lines::set_frect( int color, int dash, int x1, int y1, int x2, int y2 )
{
   line_bank *bank = get_bank ( color, dash );
   if ( bank == NULL ) // create it anyway
   {
      bank = alloc_bank ( color, dash );
//      fprintf ( stderr, "bulk_lines::set_frect() bank = 0x%X\n", bank );
      insert_index ( 0, (void*)bank );
   }
   bank->add_frect ( x1, y1, x2, y2 );
}


int bulk_lines::n_color( int index ) // 3-14-94 VG
{ 
   line_bank *bank =  (line_bank*)get_index ( index );
   if ( bank )
      return ( bank->get_color() );
   return -1; 
}

int bulk_lines::n_dash( int index ) // 3-14-94 VG
{ 
   line_bank *bank = (line_bank*)get_index ( index );
   if ( bank )
     return ( bank->get_dash() );
   return False; 
}

int bulk_lines::n_lines( int index ) // 3-14-94 VG
{ 
   line_bank *bank = (line_bank*)get_index ( index );
   if ( bank )
      return ( bank->get_num(LINE_BANK_LINE) );
   return 0; 
}

int bulk_lines::n_rects( int index ) // 3-14-94 VG
{
   line_bank *bank =(line_bank*)get_index ( index );
   if ( bank )
      return ( bank->get_num(LINE_BANK_RECT) );
   return 0; 
}

XSegment *bulk_lines::i_lines( int index ) // 3-14-94 VG
{
   line_bank *bank = (line_bank*)get_index ( index );
   if ( bank )
      return ( bank->get_lines() );
   return NULL; 
}

XRectangle *bulk_lines::i_rects ( int index ) // 3-14-94 VG
{ 
   line_bank *bank = (line_bank*)get_index ( index );
   if ( bank )
      return ( bank->get_rects() );
   return NULL; 
}


//  #    #   ####    #   #          #          #     ####    #####
//   #  #   #    #    # #           #          #    #          #
//    ##    #          #            #          #     ####      #
//    ##    #          #            #          #         #     #
//   #  #   #    #     #            #          #    #    #     #
//  #    #   ####      #   #######  ######     #     ####      #

char_pointer_xyc::char_pointer_xyc() : pointer_base ()
{
}

char_pointer_xyc::~char_pointer_xyc()
{
   for ( int i=0; i<void_ptr_length; i++ )
      dealloc_xyc(i);
}

xyc_node *char_pointer_xyc::alloc_xyc ( const char* string, int x_pos, int y_pos, int color, int clip )
{
   xyc_node *temp1 = new xyc_node();
   if ( temp1 )
   {
      temp1->set_buffer( string );
      temp1->set_x( x_pos );
      temp1->set_y( y_pos );
      temp1->set_color( color );
      temp1->set_clip ( clip );
//      fprintf ( stderr, "char_pointer_xyc::alloc_xyc ( %s, %d, %d, %d, %d) at 0x%X\n",
//          string, x_pos, y_pos, color, clip, temp1 );
      return ( temp1 );
   }
   else return NULL;
}

void char_pointer_xyc::dealloc_xyc ( int at_index )
{
    xyc_node *temp = (xyc_node*)get_index ( at_index );
    if ( temp != NULL )
    {
       delete temp;
       clear_index ( at_index );
    }
}

void char_pointer_xyc::insert_string ( int position, const char* string, int x_pos, int y_pos, int color, int clip )
{
   xyc_node *node = alloc_xyc(string, x_pos, y_pos, color, clip);
//   fprintf ( stderr, "char_pointer_xyc::insert_string ( %s ) 0x%X \n", string, node );
   if ( position == -1 ) // seek the next free one...
   {
      insert_index ( get_last(), (void*)node );
   }
   else insert_index ( position, (void*)node );
}


char* char_pointer_xyc::get_string ( int position )
{
    xyc_node *temp = (xyc_node*)get_index ( position );
    if ( temp ) // it there, just change it
        return ( temp->get_buffer() );
    return ( NULL );
}

int char_pointer_xyc::get_x( int position )
{
    xyc_node *temp = (xyc_node*)get_index ( position );
    if ( temp ) // it there, just change it
        return ( temp->get_x() );
    return ( -1 );
}

int char_pointer_xyc::get_y( int position )
{
    xyc_node *temp = (xyc_node*)get_index ( position );
    if ( temp ) // it there, just change it
        return ( temp->get_y() );
    return ( -1 );
}

int char_pointer_xyc::get_color( int position )
{
    xyc_node *temp = (xyc_node*)get_index ( position );
    if ( temp ) // it there, just change it
        return ( temp->get_color() );
    return ( -1 );
}

int char_pointer_xyc::get_clip( int position )
{
    xyc_node *temp = (xyc_node*)get_index ( position );
    if ( temp ) // it there, just change it
        return ( temp->get_clip() );
    return ( -1 );
}


//  #####          #                  #
// #     #         #                 # #    #####   #####     ##     #   #
// #               #                #   #   #    #  #    #   #  #     # #
// #               #               #     #  #    #  #    #  #    #     #
// #               #               #######  #####   #####   ######     #
// #     #         #               #     #  #   #   #   #   #    #     #
//  #####          #######         #     #  #    #  #    #  #    #     #

// an expandable array of char_lists needed for info bgos
// at the head of rows, maybe in the column info
// int num_rows;
// int num_cols;
char_list_array::char_list_array( int req_rows, int req_cols ) // constructor 
{
  int ii =0;
   num_rows = req_rows;
   num_cols = req_cols;
   for ( ii = 0; ii< req_rows; ii++ )
      set_index ( ii, ( void*)alloc_rows() );
   for ( ii = 0; ii< 1024; ii++ )
     row_colors[ii] = -1; // default = no color
}

char_list_array::~char_list_array() // destructor 
{
   for ( int i=0; i<void_ptr_length; i++ )
      dealloc_rows(i);
}

char_list *char_list_array::alloc_rows () // create a char_list
{
   char_list *temp = new char_list ( num_cols, 32 ); 
   return ( temp ); 
}

void char_list_array::dealloc_rows ( int at_index )  // dump a char_list
{
    if ( get_index ( at_index ) != NULL )
    {
       char_list *temp = (char_list*)get_index ( at_index );
       delete temp;
       clear_index ( at_index );
    }
}

void char_list_array::set_rows( int position ) // blast in a char_list at position
{
    if ( get_index(position) != NULL ) dealloc_rows ( position );
    set_index ( position, (void*)alloc_rows() );
}

char *char_list_array::get_strings ( int row, int column ) // return a string 
{
    char_list *temp = (char_list*)get_index(row);
    if ( temp )
        return ( temp->get_entry ( column ) );
      else return ( NULL );
}

void char_list_array::set_strings ( int row, int column, const char *string, int color ) // set a string
{
    char_list *temp = (char_list*)get_index(row);
    if ( temp == NULL ) // nada there, heres a thought, why dont we create it!
      {
	set_rows(row);
	temp = (char_list*)get_index(row);
      }
    if ( temp ) temp->set_entry ( column, string );

    if ( row >= 0 && row < 1024 )// hack that works as log as you set rows...
      row_colors[row] = color;
}

int char_list_array::get_rows()  // how many rows
{
   return ( num_rows );
}

int char_list_array::get_row_color (int row)  // how many rows
{
  if ( row >= 0 && row < 1024 ) // hack that works as log as you set rows...
    return ( row_colors[row] );
  else return -1;
}

int char_list_array::get_cols()  // how many cols
{
   return ( num_cols );
}

