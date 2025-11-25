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

#ifndef EVX_TYPEDEFS_HXX
#include <mtplib/evx_typedefs.hxx>
#endif



#define LINE_BANK_LINE 0
#define LINE_BANK_RECT 1

#include <vector>
class EVD_PatDebugDataSet;//AA.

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
     int get_color() { return color_ref; }
     int get_dash() { return dash_ref; }
     int is_bank ( int color, int dash ) { if ( color == color_ref && dash == dash_ref ) return True; else return False; }
     XSegment *get_lines() { return lines; }
     XRectangle *get_rects() { return rects; }
     int add_line ( int x1, int y1, int x2, int y2 );
     int add_rect ( int x1, int y1, int width, int height );
     int add_frect ( int x1, int y1, int x2, int y2 ); // 1-13-97 VG
     #ifdef DEBUG
    void DebugDump();
     #endif // DEBUG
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
   line_bank *get_bank ( int color, int dash );
   void set_line ( int color, int dash, int x1, int y1, int x2, int y2 );
   void set_rect ( int color, int dash, int x1, int y1, int width, int height );
   void set_frect ( int color, int dash, int x1, int y1, int width, int height );
  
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
   public :
     xyc_node() { buffer = NULL; x_pos=0; y_pos=0; color=0; x_clip=32000; }
     ~xyc_node() { if (buffer) delete [] buffer; buffer = NULL;  }
     void set_buffer ( const char *str ) 
     { delete buffer; buffer = NULL; if ( str ) {
         int i = strlen (str); buffer = new char[i+1];
         strcpy ( buffer, str ); } }
     const char *get_buffer() { return buffer; }
     int get_x () { return x_pos; }
     int get_y () { return y_pos; }
     int get_color () { return color; }
     int get_clip () { return x_clip; }
     void set_x ( int value ) { x_pos = value; }
     void set_y ( int value ) { y_pos = value; }
     void set_color ( int value ) { color = value; }
     void set_clip ( int value ) { x_clip = value; }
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
      int row_colors[1024]; // coughhackhackcough
  public :
      char_list_array ( int req_rows, int req_cols );
      ~char_list_array();
      const char *get_strings ( int row=0, int column=0 );
      void set_strings ( int row=0, int column=0, const char *string = NULL, int color = -1 );
      int get_rows();
      int get_row_color( int row );
      int get_cols();
};


// header sub column component
// 5/19/03 VG
class columnizer  
{
protected:
  char* string;    // text to display
  int str_color;   // text color
  int is_selected; // background color
  int is_bold;     // bold the text
  int key;         // key value into datasource
  int goffset;     // graphics crap.
public:
  columnizer ();
  ~columnizer();
  void set_string ( const char* );
  void set_scolor ( int );
  void set_key ( int );
  const char *get_string();
  int get_scolor();
  int get_selected();
};


// this serves as the pseudo header cache of time values
// for the current view, and provides lookups for selection
// inputs, integer values for times and frame lines
// It basically supplies the vertical axis with precomputed
// values.

#define CF_BIT0 0x01  
#define CF_BIT1 0x02
#define CF_BIT2 0x04
#define CF_BIT3 0x08
#define CF_BIT4 0x10
#define CF_BIT5 0x20
#define CF_BIT6 0x40
#define CF_BIT7 0x80
#define CF_NONE 0x00

#define VECTOR_PIX_HEIGHT 16 

class time_farm
{
protected:
  int64 time_start; // start time of the view
  int64 time_end; // end time of the view
  int64 time_perpixel; // current scale factor
  int text_align; // how the text should be displayed, top|centered|bottom
  int seg_num;  // which segment it belongs to
  int num_counts;  // how many counts do we span?
  int64  *start_times; // array of pixel start times of counts
  int *count_values; // count value, so we can look up stuff in the model
  int *start_pixels; // array of pixel start times of counts
  int *start_texts; // array of pixels where cycle text is baselined
  char *count_flags; // array of special conditions per seg-count
  int m_max_counts; // maximum number of counts 121194
  int64 m_max_time; // maximum time 121194
                    // 
  std::vector<int*> p_count_values; // for every pin in segment keep array of count values//AA.
  std::vector<int64*> p_start_times; //for every pin in segment kepp array of start times of counts//AA.
  std::vector<char*> p_count_flags; // array of special conditions per seg-count//AA.
  std::vector<int*> p_start_pixels; // array of pixel start times of counts//AA.
  std::vector<int*> p_start_texts; // array of pixels where cycle text is baselined//AA.

  int** temp;

  EVD_PatDebugDataSet *m_pdds;//AA.
               

public:
  time_farm();
  ~time_farm();
  void declare_times ( int64 start, int64 stop, int64 tpp ); // get the big 3
  void set_seg ( int ); // how many cycles will we be doing?
  void set_num ( int ); // how many cycles will we be doing?
  void set_count ( int indx, int count, int64 t1, char flag ); // get raw data
  void compute_values();  // compute integer values
  int get_count ( int indx ); // retrieve count for sub-row at the index
  int get_start_pix ( int indx); // return start pixel at the index
  int get_stop_pix ( int indx); // return stop pixel at the index
  int get_text_pix( int indx); // return text baseline pixel at the index
  char get_flag ( int indx); // return flag for the count at the index
  int64 get_raw_start_time( int indx ); // return start time at the index
  int64 get_raw_stop_time( int indx ); // return stop time at the index
  int in_subcell ( int pixel ); // finds out the index a giev pixel is in

  void or_flag ( int num, char value );
  int64 get_t1 ();
  int64 get_t2 ();
  int64 get_t3 ();
  int get_num();
  int get_align();
  int get_seg();
  void DebugDump();

  // 121194 starting pixel for count base adapter for std::vector display
  int get_count_start_pix ( int indx ); // return start pixel at the count
  int get_count_stop_pix ( int indx ); // return stop pixel at the index ( start pixel + fixed size )
  int get_count_text_pix( int indx ); // return text baseline pixel at the index ( start pixel + fixed size )
  int get_max_counts() const;
  void set_max_counts ( int );
  int64 get_max_time() const;
  void set_max_time ( int64 );

  void initPinVectors ( EVD_PatDebugDataSet *pdds, int SegId );//AA.
  void initPinVectors1 ( EVD_PatDebugDataSet *pdds, int SegId );//AA.
  void setPinVectors ( int32 *counts, int64 *times, char flag ); //AA.
  void computePinValues();  //AA.
 
  int get_start_pin_pix ( int pinN, int indx, int iRatio);//AA
  int get_stop_pin_pix  ( int pinN, int indx, int iRatio);//AA
  int get_text_pin_pix  ( int pinN, int indx, int iRatio); // return text baseline pixel at the index
  
  int get_pin_count ( int pinN, int indx );//AA
  
  char get_pin_flag ( int pinN, int indx, int iRatio) ;//AA.
  
  int64 get_raw_pin_start_time( int pinN, int indx ); //AA
  int in_pin_subcell ( int pinN, int pixel_x  );//AA.
  void deletePinVectors();//AA.

};





#endif

