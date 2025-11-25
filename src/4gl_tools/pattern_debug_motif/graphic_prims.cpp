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
#include <cinttypes> //32_to_64_porting
#ifndef _graphic_prims_hxx_
#include <graphic_prims.hxx>
#endif


//#ifndef PATTERNDEBUG_HXX
#include <PatternDebug.hxx> //AA.
//#endif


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
      delete [] rects;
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

#ifdef DEBUG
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
#endif // DEBUG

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
      temp1->set_clip ( clip > 0 ? clip : 0 );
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

void char_pointer_xyc::set_all ( int position, const char* string, int x_pos, int y_pos, int color, int clip )
{
    if ( get_index(position) != NULL ) dealloc_xyc ( position );
    set_index ( position, (void*)alloc_xyc(string, x_pos, y_pos, color, clip) );
}


const char* char_pointer_xyc::get_string ( int position )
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

const char *char_list_array::get_strings ( int row, int column ) // return a string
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


// header sub column component
// 5/19/03 VG
columnizer::columnizer () :
  string (NULL),
  str_color(-1),
  key(-1),
  is_selected(-1),
  is_bold(-1),
  goffset(0)
{

}

columnizer::~columnizer()
{
  if ( string )
    {
      delete [] string;
      string = NULL;
    }
}

void columnizer::set_string ( const char *strx )
{
  if ( string )
    {
      delete [] string;
      string = NULL;
    }
  if ( strx )
    {
      int len = strlen (strx);
      string = new char [len+1];
      strcpy ( string, strx );
    }
}

void columnizer::set_scolor ( int value) { str_color= value; }
void columnizer::set_key ( int value) { key = value; }
const char *columnizer::get_string() { return string; }
int columnizer::get_scolor() { return str_color; }
int columnizer::get_selected() { return is_selected; }




// this serves as the pseudo header cache of time values
// for the current view, and provides lookups for selection
// inputs, integer values for times and frame lines
// It basically supplies the vertical axis with precomputed
// values.
// define CF_BIT0 0x01
// define CF_BIT1 0x02
// define CF_BIT2 0x04
// define CF_BIT3 0x08
// define CF_BIT4 0x10
// define CF_BIT5 0x20
// define CF_BIT6 0x40
// define CF_BIT7 0x80
// define CF_NONE 0x00
// double time_start; // start time of the view
// double time_end; // end time of the view
// double time_perpixel; // current scale factor
// int text_align; // how the text should be displayed, top|centered|bottom
// int seg_num;  // which segment it belongs to
// int num_counts;  // how many counts do we span?
// double *start_times; // array of pixel start times of counts
// int *count_values; // count value, so we can look up stuff in the model
// int *start_pixels; // array of pixel start times of counts
// int *start_texts; // array of pixels where cycle text is baselined
// char *count_flags; // array of special conditions per seg-count

time_farm::time_farm() : time_start(0), time_end(0),
  time_perpixel(0), text_align(0),seg_num(0),num_counts(0),
  start_times(NULL), count_values(NULL),
  start_pixels(NULL), start_texts(NULL), count_flags(NULL),
  m_max_counts(0), m_max_time(0)
{
}

time_farm::~time_farm()
{
  if (start_times) { delete [] start_times; start_times = NULL; }
  if (count_values) { delete [] count_values; count_values = NULL; }
  if (start_pixels) { delete [] start_pixels; start_pixels = NULL; }
  if (start_texts) { delete [] start_texts; start_texts = NULL; }
  if (count_flags) { delete [] count_flags; count_flags = NULL; }//AA.
  deletePinVectors();
}

void time_farm::declare_times ( int64 start, int64 stop, int64 tpp ) // get the big 3
{
  time_start = start;
  time_end = stop;
  time_perpixel = tpp;
}

void time_farm::set_num ( int value ) // how many cycles will we be doing?
{
  num_counts = value;

  // fprintf ( stderr,"  time_farm::set_num (%d)\n", value );

  if (start_times) { delete [] start_times; start_times = NULL; }
  if (count_values) { delete [] count_values; count_values = NULL; }
  if (start_pixels) { delete [] start_pixels; start_pixels = NULL; }
  if (start_texts) { delete [] start_texts; start_texts = NULL; }
  if (count_flags) { delete [] count_flags; count_flags = NULL; }

  if ( num_counts > 0 )
    {
      start_times = new int64 [num_counts]; // create arrays
      count_values = new int[num_counts];
      start_pixels = new int[num_counts];
      start_texts = new int[num_counts];
      count_flags = new char[num_counts];

      int nn = 0;
      for ( nn=0; nn<num_counts; nn++) // give'm really aweful values.
	{
	  start_times[nn] = 0;
	  count_values[nn] = TR_NO_INT;
	  start_pixels[nn] = TR_NO_INT;
	  start_texts[nn] = TR_NO_INT;
	  count_flags[nn] = 0; //TR_NO_INT;
	}
    }
}

void time_farm::initPinVectors ( EVD_PatDebugDataSet *pdds, int SegId )//AA.
{
  //SharedMemory::lock shmLock;
  //std::cout<<"time_farm::initPinVectors"<<std::endl;

  m_pdds = pdds;
  int num_pins = pdds->GetNumPins(SegId);
  if(num_pins < 1)
    return;

  EVD_SegInfo *segInfo = pdds->GetSegInfoPtr(SegId);
  int num_cycles = segInfo->GetNumCycles();
  if(num_cycles < 1)
    return;

  if (p_count_values.size() != num_pins)
  {
    p_count_values.resize(num_pins, 0);
    p_start_times.resize(num_pins, 0);
    p_count_flags.resize(num_pins, 0);
    p_start_pixels.resize(num_pins, 0);
    p_start_texts.resize(num_pins, 0);
  }

  int npins;
  const EV_Pgid *booya = pdds->GetDisplayPinList ( SegId, npins);

  for (int pinN = 0; pinN < npins; ++pinN)
  {
    EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(booya[pinN]);

    // SPR 155421
    int iRatio = 1;
    /*
    if (pin_info != NULL)
    {
      //iRatio = pin_info->GetPinDataRatio();//??
      //cout<<"pinN="<<pinN<<", pin_info->GetRatio()="<<iRatio<<endl;
    }
    */
    //else std::cout<<"pin_info==NULL"<<endl;

    int pin_num_cycles = num_cycles * iRatio;

    if (p_start_times[pinN]) { delete [] p_start_times[pinN]; p_start_times[pinN] = NULL; }
    if (p_count_values[pinN]) { delete [] p_count_values[pinN]; p_count_values[pinN] = NULL; }
    if (p_start_pixels[pinN]) { delete [] p_start_pixels[pinN]; p_start_pixels[pinN] = NULL; }
    if (p_start_texts[pinN]) { delete [] p_start_texts[pinN]; p_start_texts[pinN] = NULL; }
    if (p_count_flags[pinN]) { delete [] p_count_flags[pinN]; p_count_flags[pinN] = NULL; }

    p_start_times[pinN] = new int64 [pin_num_cycles]; // create arrays
    p_count_values[pinN] = new int[pin_num_cycles];
    p_start_pixels[pinN] = new int[pin_num_cycles];
    p_start_texts[pinN] = new int[pin_num_cycles];
    p_count_flags[pinN] = new char[pin_num_cycles];

    int nn = 0;
    for ( nn=0; nn < pin_num_cycles; nn++) // give'm really aweful values.
    {
      p_count_values[pinN][nn] = TR_NO_INT;
      p_start_times[pinN][nn] = 0;
      p_start_pixels[pinN][nn] = TR_NO_INT;
      p_start_texts[pinN][nn] = TR_NO_INT;
      p_count_flags[pinN][nn] = 0; //TR_NO_INT;
    }
  }
}
void time_farm::deletePinVectors()
{
  //std::cout<<"time_farm::deletePinVectors()"<<endl;

  if(m_pdds==0)
    return;

  int SegId=seg_num;

  int num_pins = m_pdds->GetNumPins(SegId);
  if(num_pins < 1)
    return;

  if(p_start_times.size() != num_pins || p_count_values.size() != num_pins ||
     p_start_pixels.size() != num_pins || p_start_texts.size() != num_pins ||
     p_count_flags.size() != num_pins )
    return;


  for (int pinN = 0; pinN < num_pins; ++pinN)
  {
    if (p_start_times[pinN]) { delete [] p_start_times[pinN]; p_start_times[pinN] = NULL; }
    if (p_count_values[pinN]) { delete [] p_count_values[pinN]; p_count_values[pinN] = NULL; }
    if (p_start_pixels[pinN]) { delete [] p_start_pixels[pinN]; p_start_pixels[pinN] = NULL; }
    if (p_start_texts[pinN]) { delete [] p_start_texts[pinN]; p_start_texts[pinN] = NULL; }
    if (p_count_flags[pinN]) { delete [] p_count_flags[pinN]; p_count_flags[pinN] = NULL; }
  }

}

void time_farm::setPinVectors ( int32 *counts, int64 *times, char flag ) //AA.
{
  //cout<<"time_farm::setPinVectors"<<endl;

  int num_pins = m_pdds->GetNumPins(seg_num);
  if(num_pins < 1)
    return;

  if(p_start_times.size() != num_pins || p_count_values.size() != num_pins ||
     p_count_flags.size() != num_pins )
    return;


  EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
  int num_cycles = segInfo->GetNumCycles();
  if(num_cycles < 1)
    return;

  int npins;
  const EV_Pgid *booya = m_pdds->GetDisplayPinList ( seg_num, npins);

  for (int pinN = 0; pinN < num_pins; ++pinN)
  {
    EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(pinN);
    // SPR 155421
    int iRatio = 1;
    /*
    if (pin_info != NULL)
    {
      //iRatio = pin_info->GetPinDataRatio();//??
      //cout<<"pinN="<<pinN<<", pin_info->GetRatio()="<<iRatio<<endl;
    }//else std::cout<<"pin_info == NULL"<<endl;
    */
    int64 time_step = 0;
    if(num_counts==1)
      time_step = times[0]/iRatio;
    else
      time_step = (times[1]-times[0])/iRatio;//??

    for ( int indCycle = 0; indCycle < num_counts; ++indCycle )
    {
      int count = counts[indCycle];
      int64 t1 = times[indCycle];

      int ind_start = indCycle*iRatio;
      for ( int iR = 0; iR < iRatio; ++iR)
        {
          int nInd = ind_start + iR;
          p_count_values[pinN][nInd] = (count-1)*iRatio+iR+1;
          p_start_times[pinN][nInd] = t1+iR*time_step;
          p_count_flags[pinN][nInd] = flag;
        }
    }
  }
}
#define LOCAL_TEXT_DOWN 12
#define LOCAL_TEXT_UP 4

void time_farm::computePinValues()  //AA.
{
  //std::cout<<"time_farm::computePinValues"<<std::endl;
    SharedMemory::lock shmLock;

  // we know some things, compute the rest
  int num_pins = m_pdds->GetNumPins(seg_num);
  if(num_pins < 1)
    return;

  if(p_start_times.size() != num_pins ||
     p_start_pixels.size() != num_pins || p_start_texts.size() != num_pins )
    return;

  EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
  int num_cycles = segInfo->GetNumCycles();
  if(num_cycles < 1)
    return;

  int npins;
  const EV_Pgid *booya = m_pdds->GetDisplayPinList ( seg_num, npins);

  for (int pinN = 0; pinN < num_pins; ++pinN)
  {
    EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(booya[pinN]);
    // SPR 155421
    int iRatio = 1;
    /*
    if (pin_info != NULL)
    {
      //iRatio = pin_info->GetPinDataRatio();//??
      //cout<<"pin_info->GetRatio()="<<iRatio<<endl;
    }//else std::cout<<"pin_info == NULL"<<endl;
    */
    int pin_num_cycles = num_cycles * iRatio;

    for ( int nn=0; nn< pin_num_cycles; nn++)
    {
      // compute start time pixels
      p_start_pixels[pinN][nn] = (int) (( p_start_times[pinN][nn] - time_start ) / time_perpixel );

      // compute text baselines
      if ( text_align == 0 ) // top
        p_start_texts[pinN][nn] = get_start_pin_pix(pinN, nn, iRatio) + LOCAL_TEXT_DOWN;
      else if ( text_align == 1 ) // middle
        p_start_texts[pinN][nn] = get_stop_pin_pix(pinN, nn, iRatio) - LOCAL_TEXT_UP;
      else if ( text_align == 2 ) // bottom
        p_start_texts[pinN][nn] = get_stop_pin_pix(pinN, nn, iRatio) - LOCAL_TEXT_UP;
    }

    p_start_texts[pinN][pin_num_cycles-1] = p_start_pixels[pinN][pin_num_cycles-1]+16;
  }
}
int time_farm::get_pin_count ( int pinN, int indx ) //AA. // retrieve count for sub-row at the index
{
  //std::cout<<"time_farm::get_pin_count"<<std::endl;
  int npins;
  const EV_Pgid *booya = m_pdds->GetDisplayPinList ( seg_num, npins);
  EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
  EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(booya[pinN]);

  // SPR 155421
  int iRatio = 1;
  //if(pin_info != NULL)
  //  iRatio = pin_info->GetPinDataRatio();

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_count_values.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles )
    return p_count_values[pinN][indx];
  return TR_NO_INT;
}

// GEO
// int iRatio is added
int time_farm::get_start_pin_pix ( int pinN, int indx, int iRatio)//AA. // return start pixel at the index
{
  //std::cout<<"time_farm::get_start_pin_pix"<<std::endl;
  int pin_num_cycles = num_counts * iRatio;

  bool bPinInRange = pinN >= 0 && pinN < p_start_pixels.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles )
    return p_start_pixels[pinN][indx];
  return 32000;
}

// GEO
// int iRatio is added
int time_farm::get_stop_pin_pix ( int pinN,int indx, int iRatio)//AA. // return stop pixel at the index
{
  //std::cout<<"time_farm::get_stop_pin_pix"<<std::endl;

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_start_pixels.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles-1 )
    return p_start_pixels[pinN][indx+1];
  return 32000;
}

// GEO
// int iRatio is added
int time_farm::get_text_pin_pix( int pinN, int indx, int iRatio)//AA.
{
  //std::cout<<"time_farm::get_text_pin_pix"<<std::endl;

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_start_texts.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles )
    return p_start_texts[pinN][indx];
  return 32000;
}

// GEO
// int iRatio is added
char time_farm::get_pin_flag ( int pinN, int indx, int iRatio) // return flag for the count at the index
{
  //std::cout<<"time_farm::get_pin_flag"<<std::endl;

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_count_flags.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles )
    return p_count_flags[pinN][indx];
   return 0;
}

int64 time_farm::get_raw_pin_start_time( int pinN, int indx ) //AA.// return start time at the index
{
  //std::cout<<"time_farm::get_raw_pin_start_time"<<std::endl;

  int npins;
  const EV_Pgid *booya = m_pdds->GetDisplayPinList ( seg_num, npins);
  EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
  EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(booya[pinN]);

  // SPR 155421
  int iRatio = 1;
  //if(pin_info != NULL)
  //  iRatio = pin_info->GetPinDataRatio();

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_start_times.size();

  if ( bPinInRange && indx >= 0 && indx < pin_num_cycles )
    return p_start_times[pinN][indx];
  return 0;
}


int time_farm::in_pin_subcell ( int pinN, int pixel_x  ) // finds out the index a giev pixel is in
{
  //std::cout<<"time_farm::in_pin_subcell"<<std::endl;
  int npins;
  const EV_Pgid *booya = m_pdds->GetDisplayPinList ( seg_num, npins);
  EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
  EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(booya[pinN]);

  // SPR 155421
  int iRatio = 1;
  //if(pin_info != NULL)
  //  iRatio = pin_info->GetPinDataRatio();

  int pin_num_cycles = num_counts * iRatio;
  bool bPinInRange = pinN >= 0 && pinN < p_start_pixels.size();
  if(!bPinInRange)
    return 0;

  int nn = 0;
  for ( nn=0; nn< pin_num_cycles; nn++) // compute start time pixels
  {
    if ( pixel_x >= get_start_pin_pix(pinN, nn, iRatio) &&
         pixel_x < get_stop_pin_pix(pinN, nn, iRatio) )
	return nn;
  }
  return 0;
}



void time_farm::set_count ( int indx, int count, int64 t1, char flag ) // get raw data
{
  if ( indx >= 0 && indx < num_counts )
    {
      count_values[indx] = count;
      start_times[indx] = t1;
      count_flags[indx] = flag;
    }
}


void time_farm::compute_values()  // compute integer values
{
  // we know some things, compute the rest
  int nn = 0;
  for ( nn=0; nn< num_counts; nn++) // compute start time pixels
    {
      start_pixels[nn] = (int) (( start_times[nn] - time_start ) / time_perpixel );
    }

  for ( nn=0; nn<num_counts; nn++) // compute text baselines
    {
      if ( text_align == 0 ) // top
       start_texts[nn] = get_start_pix(nn) + LOCAL_TEXT_DOWN;
      else if ( text_align == 1 ) // middle
	start_texts[nn] = get_stop_pix(nn) - LOCAL_TEXT_UP;
      else if ( text_align == 2 ) // bottom
	start_texts[nn] = get_stop_pix(nn) - LOCAL_TEXT_UP;
    }

 start_texts[num_counts-1] = start_pixels[num_counts-1]+16;
}

int time_farm::get_count ( int indx ) // retrieve count for sub-row at the index
{
  if ( indx >= 0 && indx < num_counts )
    return count_values[indx];
  return TR_NO_INT;
}

int time_farm::get_start_pix ( int indx) // return start pixel at the index
{
  if ( indx >= 0 && indx < num_counts )
    return start_pixels[indx];
  return 32000;
}

int time_farm::get_stop_pix ( int indx) // return stop pixel at the index
{
  if ( indx >= 0 && indx < num_counts-1 )
    return start_pixels[indx+1];
  return 32000;
}

int time_farm::get_text_pix( int indx) // return text baseline pixel at the index
{
  if ( indx >= 0 && indx < num_counts )
    return start_texts[indx];
  return 32000;
}

char time_farm::get_flag ( int indx) // return flag for the count at the index
{
  if ( indx >= 0 && indx < num_counts )
    return count_flags[indx];
   return 0;
}

int64 time_farm::get_raw_start_time( int indx ) // return start time at the index
{
  if ( indx >= 0 && indx < num_counts )
    return start_times[indx];
  return 0;
}

int64 time_farm::get_raw_stop_time( int indx ) // return stop time at the index
{
  if ( indx >= 0 && indx < num_counts-1 )
    return start_times[indx+1];
  return 0;
}

int time_farm::in_subcell ( int pixel_x  ) // finds out the index a giev pixel is in
{
  int nn = 0;
  for ( nn=0; nn< num_counts; nn++) // compute start time pixels
    {
      if ( pixel_x >= get_start_pix(nn) && pixel_x < get_stop_pix(nn) )
	return nn;
    }
  return 0;
}


void time_farm::set_seg ( int value )
{
  seg_num = value;
}


void time_farm::or_flag ( int num, char value )
{
    if ( num >= 0 && num < num_counts )
    {
        count_flags[num] |= value;
        // GEO
        // SPR 151223
        // Headline: U5.0.X: Pattern Debug Tool does not highlight failing vectors red
        // Fix: p_count_flags should be updated too.
        // In case of MTD maybe the fix should be updated:
        //     if pd_model::decompose_fails() will pass over MTD's WFCs
        //     pin ratio getting is unnecessary.

        EVD_SegInfo *segInfo = m_pdds->GetSegInfoPtr(seg_num);
        int num_pins = m_pdds->GetNumPins(seg_num);
        for( int pinN = 0; pinN < num_pins; ++pinN)
        {
            EVD_PinInfo* pin_info = segInfo->GetPinInfoPtr(pinN);
            // SPR 155421
            int iRatio = 1;

            //if (pin_info != NULL)
            //{
              //iRatio = pin_info->GetPinDataRatio();
            //}

            for (int j = num*iRatio; j < (num + 1)*iRatio; ++j)
            {
                p_count_flags[pinN][j] |= value;
            }
        }
    }
}


int64 time_farm::get_t1 () { return time_start; }
int64 time_farm::get_t2 ()  { return time_end; }
int64 time_farm::get_t3 ()  { return time_perpixel; }
int time_farm::get_num()  { return num_counts; }
int time_farm::get_align()  { return text_align; }
int time_farm::get_seg()  { return seg_num; }

void time_farm::DebugDump()
{
  fprintf ( stderr, "time_farm 0x%tX\n", (uintptr_t)this );// 32_to_64 porting
  fprintf ( stderr, "start = %" __PRI64_PREFIX "d, ", get_t1() );//32_to_64_porting
  fprintf ( stderr, "stop = %" __PRI64_PREFIX "d, ", get_t2() );//32_to_64_porting
  fprintf ( stderr, "tpp = %" __PRI64_PREFIX "d\n", get_t3() );//32_to_64_porting
  fprintf ( stderr, "seg = %d, ", get_seg() );
  fprintf ( stderr, "align = %d, ", get_align() );
  fprintf ( stderr, "num = %d\n", get_num() );
  int nn = 0;

  for ( nn=0; nn<get_num(); nn++)
    {
      fprintf ( stderr, "  [%2d] ", nn );
      fprintf ( stderr, "cnt %7d, ", get_count (nn)); // retrieve count for sub-row at the index
      fprintf ( stderr, "st pix %4d, ", get_start_pix (nn) ); // return start pixel at the index
      fprintf ( stderr, "nd pix %4d, ", get_stop_pix ( nn)); // return stop pixel at the index
      fprintf ( stderr, "tx pix %4d, ", get_text_pix(nn)); // return text baseline pixel at the index
      fprintf ( stderr, "flg %2x, ", get_flag (nn)); // return flag for the count at the index
      fprintf ( stderr, "st %" __PRI64_PREFIX "d, ", get_raw_start_time(nn)); // return start time at the index //32_to_64_porting
      fprintf ( stderr, "\tet %" __PRI64_PREFIX "d ", get_raw_stop_time( nn)); // return stop time at the index //32_to_64_porting
      fprintf ( stderr, "\n" );
    }
}


// 121194 starting pixel for count base adapter for vector display

int time_farm::get_count_start_pix ( int indx ) // return start pixel at the count
{
  if ( indx >= 0 )
    return indx * VECTOR_PIX_HEIGHT;
  return 32000;
}

int time_farm::get_count_stop_pix ( int indx ) // return stop pixel at the index ( start pixel + fixed size )
{
  if ( indx >= 0 )
    return (indx+1) * VECTOR_PIX_HEIGHT;
  return 32000;
}

int time_farm::get_count_text_pix( int indx ) // return text baseline pixel at the index ( start pixel + fixed size )
{
  if ( indx >= 0 )
    return (indx * VECTOR_PIX_HEIGHT) + LOCAL_TEXT_DOWN;
  return 32000;
}

int time_farm::get_max_counts() const
{
  return m_max_counts;  // maximum number of counts 121194
}

// please not that the xmScrollBar max value is an int,
// so really big patterns could potentially overflow it.
// and that is not handled here.
void time_farm::set_max_counts ( int value )
{
  if ( value >= 0 ) // overflow, underflow
    m_max_counts = value;
  else
    m_max_counts = 1;
}

int64 time_farm::get_max_time() const
{
  return m_max_time;  // maximum time ina segment 121194
}

void time_farm::set_max_time ( int64 value )
{
  m_max_time = value;
}
