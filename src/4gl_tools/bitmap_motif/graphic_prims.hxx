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

#ifndef _graphic_prims_hxx_
#define _graphic_prims_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#include <char_list.hxx>
#include <string.h>

#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

#define LINE_BANK_LINE 0
#define LINE_BANK_RECT 1

#define DRAW_TO_LEFT 0 // for char_pointer_xyc render alignment hints
#define DRAW_TO_CENTER 1
#define DRAW_TO_RIGHT 2


// this class stores the output lines, rectangles of the waveform pixelization stage.
class line_bank
{
   private :
     XSegment *lines;
     XRectangle *rects;
     int num_lines;
     int num_rects;
     int lines_alloced;
     int rects_alloced;
     int color_ref;
     int dash_ref;

   public :
     line_bank( int color, int dash );
     ~line_bank();
     int get_num( int line_rect = LINE_BANK_LINE );
     int get_alloced ( int line_rect = LINE_BANK_LINE );
     int get_color() { return color_ref; }
     int get_dash() { return dash_ref; }
     int is_bank ( int color, int dash ) { if ( color == color_ref && dash == dash_ref ) return True; else return False; }
     XSegment *get_lines() { return lines; }
     XRectangle *get_rects() { return rects; }
     int add_line ( int x1, int y1, int x2, int y2 );
     int add_rect ( int x1, int y1, int width, int height );
     int add_frect ( int x1, int y1, int x2, int y2 ); // 1-13-97 VG
};

// this class saves and dispatches all the line segments for a cap row.
class bulk_lines : public pointer_base
{
   protected :

    line_bank *alloc_bank ( int color, int dash );
    void dealloc_bank ( int at_index );

   public :

   bulk_lines();
   ~bulk_lines();
   void insert_bank ( int color, int dash );
   line_bank *get_bank ( int color, int dash );
   void set_line ( int color, int dash, int x1, int y1, int x2, int y2 );
   void set_rect ( int color, int dash, int x1, int y1, int width, int height );
   void set_frect ( int color, int dash, int x1, int y1, int width, int height );
   XSegment *get_lines( int color, int dash );
   XRectangle *get_rects ( int color, int dash );
   void compress_positions();

   int n_lines( int index );  // 3-14-94 VG
   int n_rects( int index );
   int n_color ( int index );
   int n_dash ( int index );
   XSegment *i_lines( int index );
   XRectangle *i_rects ( int index );

};

// this class stores the information to rerender text at xy, in color c
class xyc_node
{
   private :
     char *buffer;
     int x_pos;
     int y_pos;
     int x_clip;
     int color;
     int halignment;

   public :
      xyc_node()
         : buffer( NULL ),
           x_pos( 0 ),
           y_pos( 0 ),
           x_clip( 32000 ),
           color( 0 ),
           halignment( 0 )
            {}
     ~xyc_node() { if( buffer )delete[] buffer; buffer = NULL;  }
     void set_buffer ( const char *str )
     {
       if (buffer) delete[] buffer;
       buffer = NULL;
       if ( str )
	 {
	   int i = strlen (str);
	   buffer = new char[i+1];
	   strcpy ( buffer, str );
	 }
     }
     const char *get_buffer() { return buffer; }
     int get_x () { return x_pos; }
     int get_y () { return y_pos; }
     int get_color () { return color; }
     int get_clip () { return x_clip; }
     void set_x ( int value ) { x_pos = value; }
     void set_y ( int value ) { y_pos = value; }
     void set_color ( int value ) { color = value; }
     void set_clip ( int value ) { x_clip = value; }
     void set_align ( int value ) { halignment = value; }
     int get_align() { return halignment; }  // returns how the string should be drawn
};

class char_pointer_xyc : public pointer_base
{
   protected :

    xyc_node *alloc_xyc ( const char* string, int x_pos, int y_pos, int color, int clip );
    void dealloc_xyc ( int at_index );

   public :

   char_pointer_xyc();
   ~char_pointer_xyc();

   void insert_string ( int position, const char* string, int x_pos = 0, int y_pos = 0, int color = 0, int clip = 32000 );
   void set_all ( int position, const char* string, int x_pos = 0, int y_pos = 0, int color = 0, int clip = 32000 );
   const char* get_string ( int position );
   int get_x( int position );
   int get_y( int position );
   int get_color( int position );
   int get_clip( int position );
   void compress_positions();
   void set_align( int position, int value ); // 9-16-98 VG
   int align( int position ); // 9-16-98 VG
};

// an expandable array of char_lists needed for info bgos
// at the head of rows, maybe in the column info

class char_list_array : public pointer_base
{
  private :
      char_list *alloc_rows ();
      void dealloc_rows ( int at_index );
      void set_rows( int position=0 );
      int num_rows;
      int num_cols;
  public :
      char_list_array ( int req_rows, int req_cols );
      ~char_list_array();
      void insert_rows ( int position=0 );
      const char *get_strings ( int row=0, int column=0 );
      int get_rows();
      int get_cols();
};

#endif

