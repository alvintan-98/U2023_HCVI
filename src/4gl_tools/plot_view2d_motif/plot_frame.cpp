////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 1995
// Author: Val Greene
// Module: plot_frame.cxx
// Created: Jun 28, 1995
#include <evm_dashboard.hxx>   //86643 the dashboard/status bar assembly

#ifndef PLOT_FRAME_HXX
#include <plot_frame.hxx>
#endif
#include <X11/keysym.h>

extern Gcm *gcm;
extern evm_dashboard *idashboard;
extern Widget twoDGraph;
extern signed int param_check_fails;


double just_get_the_point_value ();   // in enVisionInit.cxx  10-7-95 VG
boolean just_get_param_check();
void build_footer_string();  // 10-18-95 VG
void originalButton_callback(Widget, XtPointer, XtPointer ); // main form button actions
void xaxisButton_callback(Widget, XtPointer, XtPointer );
void yaxisButton_callback(Widget, XtPointer, XtPointer );
void temp_execute_callback(Widget, XtPointer , XtPointer );
void gridButton_callback(Widget, XtPointer, XtPointer );


// ================================================================
//  char_cache for caching a bool plot's data, part of the model
// ================================================================

char_cache::char_cache ( int row, int presize_len ) :
  row_number(row),
  num_entries(presize_len),
  data (NULL)
{
  if ( num_entries > 0 )
    data = new char [num_entries+1];
  Zap ( ' ' );
}

char_cache::~char_cache()
{
  if ( data ) delete [] data;
  data = NULL;
}


void char_cache::Zap ( char zapper ) // zaps all the values to a single state.
{
  if ( data && num_entries > 0 )
    {
      for ( int nn = 0; nn<num_entries; nn++ )
	data[nn] = zapper;
    }
}

int char_cache::set_value ( int ndx, char charx )  // sets stuff in the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
    {
      data[ndx] = charx;
      return 1;
    }
  return 0;
}

char char_cache::get_value ( int ndx )   // get stuff outta the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
   return data[ndx];
  return 0;
}


// ================================================================
//  long_cache for caching a fcm plot's data, part of the model
// ================================================================

long_cache::long_cache ( int row, int presize_len ) :
  row_number(row),
  num_entries(presize_len),
  data (NULL)
{
  if ( num_entries > 0 )
    data = new signed int [num_entries+1];
  Zap ( 0 );
}

long_cache::~long_cache()
{
  if ( data ) delete [] data;
  data = NULL;
}


void long_cache::Zap ( signed int zapper ) // zaps all the values to a single state.
{
  if ( data && num_entries > 0 )
    {
      for ( int nn = 0; nn<num_entries; nn++ )
	data[nn] = zapper;
    }
}

int long_cache::set_value ( int ndx, signed int longx )  // sets stuff in the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
    {
      data[ndx] = longx;
      return 1;
    }
  return 0;
}

signed int long_cache::get_value ( int ndx )   // get stuff outta the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
   return data[ndx];
  return 0;
}


// ================================================================
//  double_cache for caching a value plot's data, part of the model
// ================================================================

double_cache::double_cache ( int row, int presize_len ) :
  row_number(row),
  num_entries(presize_len),
  data (NULL)
{
  if ( num_entries > 0 )
    data = new double [num_entries+1];
  Zap ( ' ' );
}

double_cache::~double_cache()
{
  if ( data ) delete [] data;
  data = NULL;
}


void double_cache::Zap ( double zapper ) // zaps all the values to a single state.
{
  if ( data && num_entries > 0 )
    {
      for ( int nn = 0; nn<num_entries; nn++ )
	data[nn] = zapper;
    }
}

int double_cache::set_value ( int ndx, double doublex )  // sets stuff in the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
    {
      data[ndx] = doublex;
      return 1;
    }
  return 0;
}

double double_cache::get_value ( int ndx )   // get stuff outta the line
{
  if ( data && ndx >= 0 && ndx < num_entries )
   return data[ndx];
  return 0;
}

//========================================================================
// class plot_model : public pointer_base
/// rows go down and would represent height...
/// cols go across and would represent width...
plot_model::plot_model() :
  pointer_base(),
  internal_data_type (TAG_LINE_BOOL),
  internal_num_cols (0),
  internal_dim0_origin( P_ORIGIN_MIN_MAX ),
  internal_dim1_origin( P_ORIGIN_MAX_MIN ),
  hist_num (0),
  hist_type(TAG_LINE_BOOL),
  dhist(NULL),
  dhseeda(TR_NO_FLOAT), dhseedb(TR_NO_FLOAT), // 102502
  lhist(NULL),
  lhseeda(TR_NO_INT), lhseedb(TR_NO_INT), // 102502
  chist(NULL),
  hcount(NULL),
  plot_object(NULL), // the basis of the model
  dim0_value(0),    // dim0 value/index -- is this already done???
  dim1_value(1),    // dim1 value/index
  dim0orig_step(-1),  // orig selected value on an axis
  dim1orig_step(-1),
  string_farm(NULL),  // titles and sundry strings
  dim0_axis(NULL),    // titles and sundry strings
  dim1_axis(NULL),    // titles and sundry strings
  first_fail(NULL),   // in fcm, collect fail locations
  last_fail(NULL),
  param_eq_notest (False),
  unit_string (NULL)  // 104106
{
  string_farm = new char_list ( S_STRING_VARIANCE1, 2048 );
  dim0_axis = new char_list ( 6, 128 );
  dim1_axis = new char_list ( 6, 128 );
  first_fail = new char_list ( 6, 20 ); // for fcm 1st fail counts
  last_fail = new char_list ( 6, 20 );  // for fcm last fail counts
}

plot_model::~plot_model()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  if (string_farm)
    {
      delete string_farm;
      string_farm = NULL;
    }
  if (dim0_axis)
    {
      delete dim0_axis;
      dim0_axis = NULL;
    }
  if (dim1_axis)
    {
      delete dim1_axis;
      dim1_axis = NULL;
    }
  if (first_fail)
    {
      delete first_fail;
      first_fail = NULL;
    }
  if (last_fail)
    {
      delete last_fail;
      last_fail = NULL;
    }
  if (dhist)
    {
      delete [] dhist;
      dhist = NULL;
    }
  if (lhist)
    {
      delete [] lhist;
      lhist = NULL;
    }
  if (chist)
    {
      delete [] chist;
      chist = NULL;
    }
  if (hcount)
    {
      delete [] hcount;
      hcount = NULL;
    }
  if (unit_string)
    {
      delete [] unit_string;
      unit_string = NULL;
    }

}

const char *plot_model::str_title( int ii )  // label access
{
  char *got = NULL;
  if (string_farm)
    got = string_farm->get_entry(ii);
  if (got) return got;
  return "";
}

const char *plot_model::str_dim0( int ii )
{
  int reali = ii;
  if ( dim0_orient() == P_ORIGIN_MAX_MIN )
    reali = num_dim0()-1 - ii;

  char *got = NULL;
  if (dim0_axis )
    got = dim0_axis->get_entry (reali);
  if (got) return got;
  return "";
}

const char *plot_model::str_dim1( int ii  )
{
  int reali = ii;
  if ( dim1_orient() == P_ORIGIN_MAX_MIN )
    reali = num_dim1()-1 - ii;

  char *got = NULL;
  if (dim1_axis)
    got = dim1_axis->get_entry (reali);
  if (got) return got;
  return "";
}

char *plot_model::str_fcf( int ii )
{
  char *got = NULL;
  if (first_fail )
    got = first_fail->get_entry (ii);
  return got;
}

char *plot_model::str_fcl( int ii)
{
  char *got = NULL;
  if (last_fail )
    got = last_fail->get_entry (ii);
  return got;
}

void plot_model::init_data_cache ( int inum_rows, int inum_cols, int idata_type ) // set some storage space
{
  int rx = 0;
  for ( rx=0; rx<void_ptr_length; rx++ ) // clear it out first
    dealloc_node(rx);
  internal_num_cols = inum_cols;
  internal_data_type = idata_type;
  if ( inum_rows > 0 && inum_cols > 0 )
    for ( rx=0; rx<inum_rows; rx++ )
      add_row ( rx, internal_num_cols );

  calculate_internals();
}

char_cache *plot_model::alloc_bool ( int row, int cols ) // create tag_line n, sized m
{
  return ( new char_cache ( row, cols ) );
}

long_cache *plot_model::alloc_fcm ( int row, int cols ) // create tag_line n, sized m
{
  return ( new long_cache ( row, cols ) );
}

double_cache *plot_model::alloc_double ( int row, int cols ) // create tag_line n, sized m
{
  return ( new double_cache ( row, cols ) );
}

void plot_model::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      if ( plot_type() == TAG_LINE_BOOL )
	{
	  char_cache* tempc = ( char_cache*)get_index ( at_index );
	  delete tempc;
	  tempc = NULL;
	}
      if (plot_type() == TAG_LINE_FCM )
	{
	  long_cache* templ = ( long_cache*)get_index ( at_index );
	  delete templ;
	  templ = NULL;
	}
      if (plot_type() == TAG_LINE_DOUBLE )
	{
	  double_cache* tempd = ( double_cache*)get_index ( at_index );
	  delete tempd;
	  tempd = NULL;
	}
      clear_index ( at_index );
    }
}

void plot_model::set_pen( int value ) { param_eq_notest = value; }  // parameter equals notest
int plot_model::get_pen() { return param_eq_notest; } // parameter equals notest
int plot_model::dim0_orient() { return internal_dim0_origin; } //returns origin corner enum
int plot_model::dim1_orient() { return internal_dim1_origin; } //returns origin corner enum

void plot_model::set_dim0_orient ( int value ) // change in origin may flip one axis
{
  internal_dim0_origin = value;
}

void plot_model::set_dim1_orient ( int value ) // change in origin may flip axis
{
  internal_dim1_origin = value;
}

void plot_model::set_dim0( int which )
{
  dim0_value = which;
}

void plot_model::set_dim1( int which )
{
  dim1_value = which;
}

int plot_model::dim0()
{
  return dim0_value;
}

int plot_model::dim1()
{
  return dim1_value;
}

int plot_model::num_dim0()
{
  return get_last()+1;
}

int plot_model::num_dim1()
{
  return internal_num_cols;
}

int plot_model::plot_type()
{
  return internal_data_type;
}

void plot_model::set_dim0_orig(int value)  // original selected value steps
{
  dim0orig_step = value;
}

void plot_model::set_dim1_orig(int value)
{
  dim1orig_step = value;
}

int plot_model::dim0_orig() // original selected value steps
{
  if (dim0orig_step == -1 ) return -1;

  int reali = dim0orig_step;
  if ( dim0_orient() == P_ORIGIN_MAX_MIN )
    reali = num_dim0()-1 - dim0orig_step;

  return reali;
}

int plot_model::dim1_orig()
{
  if (dim1orig_step == -1 ) return -1;

  int reali = dim1orig_step;
  if ( dim1_orient() == P_ORIGIN_MAX_MIN )
    reali = num_dim1()-1 - dim1orig_step;

  return reali;
}

void plot_model::Zap()  // clears the elements
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_node(i);
  internal_num_cols = 0;
  calculate_internals();
}

void plot_model::add_row ( int num, int cols ) // adds new tag_line
{
  if (plot_type() == TAG_LINE_BOOL )
    {
      set_index ( num, (void*)alloc_bool ( num, cols ) );
    }
  if (plot_type() == TAG_LINE_FCM )
    {
      set_index ( num, (void*) alloc_fcm ( num, cols ) );
    }
  if (plot_type() == TAG_LINE_DOUBLE )
    {
      set_index ( num, (void*)alloc_double ( num, cols ) );
    }
}

int plot_model::add_bool ( int row, int col, char idata )   // set some data
{
  if ( plot_type() == TAG_LINE_BOOL )
    {
      char_cache *rowc = (char_cache *) get_index ( row );
      if (rowc)
	{
	  return rowc->set_value ( col, idata );
	}
    }
  return 0;
}

int plot_model::add_fcm ( int row, int col, signed int idata)   // set some data
{
  if (plot_type() == TAG_LINE_FCM )
    {
      long_cache *rowl = (long_cache *) get_index ( row );
      if (rowl)
	{
	  feed_fcm (idata);
	  return rowl->set_value ( col, idata );
	}
    }
  return 0;
}

int plot_model::add_value ( int row, int col, double idata)  // set some data
{
  if (plot_type() == TAG_LINE_DOUBLE )
    {
      double_cache *rowd = (double_cache *) get_index ( row );
      if (rowd)
	{
	  feed_value ( idata);
	  return rowd->set_value ( col, idata );
	}
    }
  return 0;
}

char plot_model::get_bool ( int row, int col, int histogrammed ) //  returns contents of a tag_line
{
  if (plot_type() == TAG_LINE_BOOL )
    {
      int irow = row;
      if ( dim0_orient() == P_ORIGIN_MAX_MIN )
	irow = num_dim0()-1 - row;
      int icol = col;
      if ( dim1_orient() == P_ORIGIN_MAX_MIN )
	icol = num_dim1()-1 - col;

      //       fprintf ( stderr, "plot_model::get_char(%d,%d,%d) i %d,%d, m %d,%d\n",  row, col, histogrammed,
      // 		irow, icol, num_rows(), num_dim1() );

      char_cache *rowc = (char_cache *) get_index ( irow );
      if (rowc)
	{
	  if ( histogrammed > 0 ) // do histogram of data
	    {
	      return (char) fcm_to_value ( rowc->get_value ( icol ) ) + GCM_C_RES01;
	    }
	  else // just return value
	    return rowc->get_value ( icol );
	}
    }
  return '\0';
}

int plot_model::stat_bool( char value ) // add a value to histogram, did ranges change?
{
  // simp implementation, just rerange if necessary, in the non-simp version,
  int adjust_ranges = 0;

  if (hcount)
  {
    if ( value == GCM_C_FAIL ) hcount[MAXHIST_FAIL]++;
    else if ( value == GCM_C_PASS ) hcount [MAXHIST_PASS]++;
    else if ( value == GCM_C_PARAM ) hcount[MAXHIST_PARAM]++;
    else if ( value == GCM_C_NOTEST ) hcount[MAXHIST_NOTEST]++;
  }

  return adjust_ranges; // did this change anything?
}


signed int plot_model::get_fcm ( int row, int col, int histogrammed ) //  returns contents of a tag_line
{
  signed int value = 0;
  if (plot_type() == TAG_LINE_FCM )
    {
      int irow = row;
      if ( dim0_orient() == P_ORIGIN_MAX_MIN )
 	irow = num_dim0()-1 - row;
      int icol = col;
      if ( dim1_orient() == P_ORIGIN_MAX_MIN )
 	icol = num_dim1()-1 - col;

      long_cache *rowl = (long_cache *) get_index ( irow );
      if (rowl)
	{
	  value = rowl->get_value ( icol );
	  if ( histogrammed > 0 ) // do histogram of data
	    {
	      if ( value == TR_NO_INT ) return (GCM_C_NOTEST); //ALWAYS process TR_NO_INT as notest in FCM
	      else if ( value == NO_PARAM_INT ) return (GCM_C_PARAM);
	      else if ( value == NO_RANGE_INT ) return (GCM_C_NORANGE);
	      else if ( value == INT_MAX ) return (GCM_C_PASS);  //ALWAYS process INT_MAX as pass in non FCM
	      else
		return fcm_to_value ( value ) + GCM_C_RES01;
	    }
	  else // just return value
	    return value;
	}
    }
  return value;
}


// this is mainly used to convert values to pixel colors for
// making the plot pixmap.
double plot_model::get_double ( int row, int col, int histogrammed )  // set some data
{
  double value = 0.0;
  if (plot_type() == TAG_LINE_DOUBLE )
    {
      int irow = row;
      if ( dim0_orient() == P_ORIGIN_MAX_MIN )
 	irow = num_dim0()-1 - row;
      int icol = col;
      if ( dim1_orient() == P_ORIGIN_MAX_MIN )
 	icol = num_dim1()-1 - col;

      double_cache *rowd = (double_cache *) get_index ( irow );
      if (rowd)
	{
	  value = rowd->get_value ( icol );
	  if ( histogrammed > 0 ) // do histogram of data, not the actual data
	    {
	      // ALWAYS process TR_NO_FLOAT as notest
	      if ( value == TR_NO_FLOAT ) return (GCM_C_NOTEST);
	      if ( value == NO_PARAM_FLOAT ) return ( GCM_C_PARAM);
	      if ( value == NO_RANGE_FLOAT ) return ( GCM_C_NORANGE);

	      return value_to_value ( value ) + GCM_C_RES01;
	    }
	  else // just return value
	    return value;
	}
    }
  return value;
}

// INT_MAX == pass value, anything less is a fail
// rules are capture the 1st pass to fail transition.
int plot_model::get_fc_left( int col ) // get fail counts for transitions
{
  int fc_left = -1;  // the end game value
  if ( plot_type() == TAG_LINE_FCM )
    {
      int prev_count = 0; // init fcm.
      int curr_count = 0; // init fcm.
      fc_left = INT_MAX;  // the end game value
      int p2f=False;      // did we find it?
      int nn = 0;

      prev_count = get_fcm( nn, col, 0 );
      if ( prev_count == INT_MAX ) // did we fail trivially?
	{
	  for (nn=1; nn<num_dim0(); nn++ )
	    {
	      curr_count = get_fcm( nn, col, 0 );
	      if ( nn > 0 )
		{
		  if (  prev_count == INT_MAX ) // still looking...
		    { // is this the pass to fail transition ?
		      if ( curr_count < TR_NO_INT )
			{
			  fc_left = curr_count; // yeah we found it.
			  return fc_left;
			}
		    }
		}
	      prev_count = curr_count;
	    }
	}
    }
  return fc_left;
}

// INT_MAX == pass value, anything less is a fail
// rules are capture the last fail to pass transition.
int plot_model::get_fc_right( int col )
{
  int fc_right = -1;
  if (plot_type() == TAG_LINE_FCM )
    {
      int prev_count = 0;  // init fcm.
      int curr_count = 0;  // init fcm.
      fc_right = INT_MAX;  // the end game value
      int nn = 0;

      if ( num_dim0() == 0 ) return 42;

      prev_count = get_fcm( num_dim0()-1, col, 0 );
      if ( prev_count == INT_MAX ) // did we fail trivially?
	{
	  for ( nn=num_dim0()-2; nn>-1; nn-- )
	    {
	      curr_count = get_fcm( nn, col, 0 );
	      if ((prev_count == INT_MAX) && ( curr_count < TR_NO_INT )) // collect all f2p's
		{
		  fc_right = curr_count;
		  return fc_right;
		}
	      prev_count = curr_count;
	    }
	}
    }
  return fc_right;
}


// histogram features
//   int hist_num;  // number of histogram buckets
//   int hist_type; // type of histogram buckets
//   double *dhist; // double histogram buckets
//   long *lhist; // long histogram buckets

void plot_model::set_num_histogram ( int inum, int itype )  // set how many ranges, long or double
{
  int nn = 0;
  if (dhist) // remove old data if present
    {
      delete [] dhist;
      dhist = NULL;
      hist_num = 0;
      dhseeda = TR_NO_FLOAT; // 102502 preset range values
      dhseedb = TR_NO_FLOAT;
    }
  if (lhist) // remove old data if present
    {
      delete [] lhist;
      lhist = NULL;
      hist_num = 0;
      lhseeda = TR_NO_INT;
      lhseedb = TR_NO_INT; // 102502
    }
  if (chist) // remove old data if present
    {
      delete [] chist;
      chist = NULL;
      hist_num = 0;
    }
  if (hcount) // remove old data if present
    {
      delete [] hcount;
       hcount = NULL;
      hist_num = 0;
    }


  if ( inum > 0 )
    {
      if ( itype == TAG_LINE_DOUBLE )
	{
	  hist_num = inum;
	  dhist = new double[ inum + MAXHIST_END ];
	  hist_type = TAG_LINE_DOUBLE;
	  for ( nn=0; nn<inum + MAXHIST_END; nn++ ) // initialize values
	    dhist[nn] = 0;
	}
      else if ( itype == TAG_LINE_FCM )
	{
	  hist_num = inum;
	  lhist = new signed int[inum + MAXHIST_END ];
 	  hist_type = TAG_LINE_FCM;
	  for ( nn=0; nn< inum + MAXHIST_END; nn++ )
	      lhist[nn] = nn;
	}
      else if ( itype == TAG_LINE_BOOL ) // special case for bool plots
	{
	  hist_num = inum;
	  chist = new char[ inum + MAXHIST_END];
	  hist_type = TAG_LINE_BOOL;
	  chist[0] = GCM_C_FAIL;
	  chist[1] = GCM_C_PASS;
	  chist[2] = GCM_C_NOTEST;
	}
      hcount = new signed int[ inum + MAXHIST_END]; // bucket it up.
      for (nn=0; nn< inum + MAXHIST_END; nn++ )
	hcount[nn]=0; // signed, sealed, deliverd
    }
}

int plot_model::num_histogram() // returns number of ranges
{
  return hist_num;
}

int plot_model::type_histogram() // returns type of histogram
{
  return hist_type;
}

int plot_model::get_range_count( int num )   // returns count for  bucket value
{
  if ( hcount && num >= 0 && num < hist_num + MAXHIST_END )
    return hcount[num];
  return 0;
}

double plot_model::get_value_range( int num )   // returns double range bucket value
{
  if ( dhist && num >= 0 && num < hist_num )
    return dhist[num];
  return 0.0;
}

void plot_model::set_value_range ( int num, double value ) // for manual adjust of double ranges
{
  if ( dhist && num >= 0 && num < hist_num )
      dhist[num] = value;
}

void plot_model::stat_value( double value )
{
  if (hcount)
  {
    int bucket = value_to_value ( value );
    if ( bucket >= 0 && bucket < hist_num ) hcount[bucket]++;
    else if ( bucket == hist_num + MAXHIST_NOTEST ) hcount[hist_num + MAXHIST_NOTEST]++; // no test
    else if ( bucket == hist_num + MAXHIST_PARAM ) hcount[hist_num + MAXHIST_PARAM]++; // param
    // else if ( bucket == hist_num + MAXHIST_NA )
    else
      hcount[hist_num + MAXHIST_NA]++; // No Range for everything else
  }
}

int plot_model::feed_value( double value ) // add a value to histogram, did ranges change?
{
  // simp implementation, just rerange if necessary, in the non-simp version,
  int adjust_ranges = 0;

  // if you get a TR_NO_FLOAT, dont taint the values with this.
  // should there be other dont taint values too?

  if ( value == TR_NO_FLOAT ) return adjust_ranges;
  if ( value == NO_PARAM_FLOAT ) return adjust_ranges;

  if ( dhseeda == TR_NO_FLOAT )
    { // use value as 1st range seed point
      dhseeda = value;
      dhist[0] = value;
      dhist[hist_num-1] = value + (value/21);
      adjust_ranges = 1;
    }

  if ( ( dhseeda != TR_NO_FLOAT ) && (dhseeda != value ) && ( dhseedb == TR_NO_FLOAT))
    { // use value as 2nd range seed point
      dhseedb = value;
      if ( dhseedb < dhseeda )
	{
	  dhist[0] = dhseedb;
	  dhist[hist_num-1] = dhseeda;
	}
      else
	{
	  dhist[hist_num-1] = dhseedb;
	}
      adjust_ranges = 1;
    }

  if ( value < dhist[0] )
    {
      dhist[0] = value;
      adjust_ranges = 1;
    }

  if ( value > dhist[hist_num-1] )
    {
      dhist[hist_num-1] = value;
      adjust_ranges = 1;
    }

  if ( adjust_ranges ) // equalize steps based on new min or max.
    {
      int step = 0;
      double range = dhist[hist_num-1] - dhist[0];

      for ( step = 1; step < hist_num-1; step++ )
	dhist[step] = ((double)step * (range/(double)hist_num)) + dhist[0];
    }

  return adjust_ranges; // did this change anything?
}

int plot_model::value_to_value ( double value ) // convert value to histogram bucket value
{
  int step = 0;

  if ( value == TR_NO_FLOAT ) return hist_num + MAXHIST_NOTEST; // notest
  else if ( value == NO_PARAM_FLOAT ) return hist_num + MAXHIST_PARAM; //param check
  else if ( value == NO_RANGE_FLOAT ) return hist_num + MAXHIST_NA; // no range it
  else
    {
      for ( step = 0; step < hist_num; step++ )  // check this...
	if ( value <= dhist[step] ) return step;
    }
  return hist_num + MAXHIST_NA; // no range it
}

signed int plot_model::get_fcm_range( int num ) // returns double range bucket value
{
  if ( lhist && num >= 0 && num < hist_num )
    return lhist[num];
  return 0;
}

void plot_model::set_fcm_range ( int num, signed int value ) //manually adjust double ranges
{
  if ( lhist && num >= 0 && num < hist_num )
    lhist[num] = value;
}

void plot_model::stat_fcm ( signed int value )
{
  if (hcount)
  {
    int bucket = fcm_to_value ( value );
    if ( bucket >= 0 && bucket < hist_num ) hcount[bucket]++;
    else if ( bucket == hist_num + MAXHIST_PASS ) hcount[hist_num + MAXHIST_PASS ]++; //pass
    else if ( bucket == hist_num + MAXHIST_NOTEST ) hcount[hist_num + MAXHIST_NOTEST ]++; // NOTEST
    else if ( bucket == hist_num + MAXHIST_PARAM ) hcount[hist_num + MAXHIST_PARAM ]++;  //param check
    else // if ( bucket == hist_num + MAXHIST_NA )
      hcount[hist_num + MAXHIST_NA]++;  // no range
  }
}

int plot_model::feed_fcm( signed int value ) // add a value to histogram, did ranges change?
{
  // simp implementation, just rerange if necessary, in the non-simp version,
  // if you get a TR_NO_FLOAT, make that the max and rerange from max-1 to 0.
  int adjust_ranges = 0;

  if ( value == TR_NO_INT ) return adjust_ranges;
  if ( value == NO_PARAM_INT ) return adjust_ranges; // param check
  if ( value == NO_RANGE_INT ) return adjust_ranges; // no range
  if ( value == INT_MAX ) return adjust_ranges;

  if ( lhist && lhseeda == TR_NO_INT )
    { // use value as 1st range seed point, make an imaginary end point
      lhseeda = value;
      lhist[0] = value;
      lhist[hist_num-1] = value + 21;
      adjust_ranges = 1;
   }

  if ( lhist && (lhseeda != TR_NO_INT) && (lhseeda != value) && (lhseedb == TR_NO_INT))
    { // use value as 2nd range seed point
      lhseedb = value;
      if ( lhseedb < lhseeda )
	{
	  lhist[0] = lhseedb;
	  lhist[hist_num-1] = lhseeda;
	}
      else
	{
	  lhist[hist_num-1] = lhseedb;
	}
      adjust_ranges = 1;
    }

  if ( lhist && value < lhist[0] )
    {
      lhist[0] = value;
      adjust_ranges = 1;
    }

  if ( lhist && value > lhist[hist_num-1] )
    {
      lhist[hist_num-1] = value;
      adjust_ranges = 1;
    }

  if ( lhist && adjust_ranges ) // equalize steps based on new min or max.
    {
      int step = 0;
      signed int range = lhist[hist_num-1] - lhist[0];
      for ( step = 1; step < hist_num-1; step++ )
	{
	  lhist[step] = (step * (range/hist_num)) + lhist[0];
	}
    }
  return adjust_ranges; // did this change anything?
}

int plot_model::fcm_to_value ( signed int value ) // convert value to histogram bucket value
{
  if ( value == TR_NO_INT ) return hist_num + MAXHIST_NOTEST; //  notest
  if ( value == NO_PARAM_INT ) return hist_num + MAXHIST_PARAM; //paramcheck
  if ( value == NO_RANGE_INT ) return hist_num + MAXHIST_NA; // no range
  if ( value == INT_MAX ) return hist_num + MAXHIST_PASS; //   pass

  int step = 0;
  if (lhist )
    for ( step = 0; step < hist_num; step++ )  // check this...
      if ( lhist && (value <= lhist[step]) ) return step;

  return hist_num + MAXHIST_NA; // we didnt fall into a bucket ...
}


void plot_model::set_shmoo_string ( int area, int number, const char *str )
{
  if ( area == AREA_TITLE )
    {
      if ( number < 0 ) string_farm->clear_list(); // wipe out all data
      else
	string_farm->set_entry ( number, str );
    }
  else if ( area == AREA_DIM0 )
    {
      if ( number < 0 ) dim0_axis->clear_list(); // wipe out all data
      else
	 dim0_axis->set_entry ( number, str );
    }
  else if ( area == AREA_DIM1 )
    {
      if ( number < 0 ) dim1_axis->clear_list(); // wipe out all data
      else
	 dim1_axis->set_entry ( number, str );
    }
  else if ( area == AREA_FCF )
    {
      if ( number < 0 ) first_fail->clear_list(); // wipe out all data
      else
	first_fail->set_entry ( number, str );
    }
  else if ( area == AREA_FCL )
    {
      if ( number < 0 ) last_fail->clear_list(); // wipe out all data
      else
	last_fail->set_entry ( number, str );
    }
}

int plot_model::num_labels( int area ) // number of labels in char_list
{
  if ( area == AREA_TITLE )
    {
      if (string_farm)
	return string_farm->list_length();
    }
  else if ( area == AREA_DIM0 )
    {
      return num_dim0();
    }
  else if ( area == AREA_DIM1 )
    {
      return num_dim1();
    }
  else if ( area == AREA_FCF )
    {
      return num_dim1();
    }
  else if ( area == AREA_FCL )
    {
      return num_dim1();
    }
  return 0;
}


int plot_model::longest_label( int area )  // longest label in hershey pixels
{
  int nn = 0, pixels = 0;
  char *string = NULL;
  XRectangle rect;

  if ( area == AREA_TITLE )
    {
      return pixels;
    }
  else if ( area == AREA_DIM0 )
    {
      for ( nn=0; nn<num_dim0(); nn++ )
	{
	  string = dim0_axis->get_entry ( nn );
	  if (string)
	    {
	      rect = HStringExtent ( string, SMLR_TEXT, H_DRW_BT );
	      if ( rect.height > pixels )
		pixels = rect.height;
 	    }
	}
      pixels = (int)( (float)pixels * 1.3); // room to breathe -- why isnt this exact????
    }
  else if ( area == AREA_DIM1 )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = dim1_axis->get_entry ( nn );
	  if ( string )
	    {
	      rect = HStringExtent ( string, SMLR_TEXT, H_DRW_LR );
	      if ( rect.width > pixels )
		pixels = rect.width;
 	    }
	}

      pixels = (int)((float)pixels * 1.2); // room to breathe
    }
  else if ( area == AREA_FCF )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = first_fail->get_entry ( nn );
	  if ( string )
	    {
	      rect = HStringExtent ( string, SMLR_TEXT, H_DRW_LR );
	      if ( rect.width > pixels )
		pixels = rect.width;
 	    }
	}
      if ( pixels > 0 ) // is the max string > "Fail Count" ?? if not make it so
	{
	  rect = HStringExtent ( "Fail Count", SMLR_TEXT, H_DRW_LR );
	  if ( rect.width > pixels )
	    pixels = rect.width;
 	}
      pixels = (int)((float) pixels * 1.1); // room to breathe
    }
  else if ( area == AREA_FCL )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = last_fail->get_entry ( nn );
	  if ( string )
	    {
	      rect = HStringExtent ( string, SMLR_TEXT, H_DRW_LR );
	      if ( rect.width > pixels )
		pixels = rect.width;
 	    }
	}
      if ( pixels > 0 ) // is the max string > "Fail Count" ?? if not make it so
	{
	  rect = HStringExtent ( "Fail Count", SMLR_TEXT, H_DRW_LR );
	  if ( rect.width > pixels )
	    pixels = rect.width;
 	}
      pixels = (int)((float)pixels * 1.1); // room to breathe
    }


  return pixels;
}

int plot_model::strlen_label( int area ) // longest label in characters
{
  int nn = 0, chars = 0;
  char *string = NULL;

  if ( area == AREA_TITLE )
    {
      return chars;
    }
  else if ( area == AREA_DIM0 )
    {
      for ( nn=0; nn<num_dim0(); nn++ )
	{
	  string = dim0_axis->get_entry ( nn );
	  if ( string )
	    {
 	      if ( strlen(string) > chars )
		chars = strlen(string);
	    }
	}
    }
  else if ( area == AREA_DIM1 )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = dim1_axis->get_entry ( nn );
	  if ( string )
	    {
 	      if ( strlen(string) > chars )
		chars = strlen(string);
	    }
	}
    }
  else if ( area == AREA_FCF )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = first_fail->get_entry ( nn );
	  if ( string )
	    {
 	      if ( strlen(string) > chars )
		chars = strlen(string);
	    }
	}
    }
  else if ( area == AREA_FCL )
    {
      for ( nn=0; nn<num_dim1(); nn++ )
	{
	  string = last_fail->get_entry ( nn );
	  if ( string )
	    {
 	      if ( strlen(string) > chars )
		chars = strlen(string);
	    }
	}
    }
  return chars;
}

void plot_model::swap_dim0_axis()
{
  int orignow = -1; // get the current orientation
  if ( dim0_orient() == P_ORIGIN_MIN_MAX ) orignow = P_ORIGIN_MAX_MIN;
  else orignow = P_ORIGIN_MIN_MAX;
  set_dim0_orient ( orignow );
  obtain_fc_data();
}

void plot_model::swap_dim1_axis()
{
  int orignow = -1; // get the current orientation
  if ( dim1_orient() == P_ORIGIN_MIN_MAX ) orignow = P_ORIGIN_MAX_MIN;
  else orignow = P_ORIGIN_MIN_MAX;
  set_dim1_orient( orignow );
  obtain_fc_data();
}

void plot_model::original_axis()
{
  set_dim0_orient( P_ORIGIN_MIN_MAX );
  set_dim1_orient( P_ORIGIN_MAX_MIN );
  obtain_fc_data();
}

void plot_model::set_plot ( UNO_Shmoo *px )
{
  plot_object = px;

  original_axis();
}

UNO_Shmoo *plot_model::get_plot()
{
  return plot_object;
}

const char *plot_model::get_unit_string()
{
  if ( unit_string == NULL ) return (const char*)""; // 104106
  return (const char*)unit_string;
}

// fetches new data from UNO_Shmoo from exec called in response to doing a single
// point execution. This is After the execution has taken place, get point of
// data, move it into the cache, and update all that is necessary.
void plot_model::resync_single_point_exec()
{
  if ( plot_object)
    {
      double value = 0.0;
      boolean paramCheck = False;
      EVO_Coord ask_mikey = global_selected;  // get point == global_selected
      SharedMemory::lock shmLock;
      if ( plot_object->Readable() )
	{
	  // tx data
	  value = plot_object->GetValue( ask_mikey ); // get data out as double (always)
	  if ( plot_type() == TAG_LINE_BOOL ) // added for spr 2301, 11-29-95 VG
	    {
	      paramCheck = plot_object->GetCheckParam( ask_mikey );
	      if ( paramCheck )
		{
		  if ( add_bool ( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()),
				  get_pen() ? GCM_C_NOTEST : GCM_C_PARAM ) == 0 ) // param equals notest ?
		    fprintf ( stderr, "resync_single_point_exec   add_bool(%d,%d) failed\n",
			      global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()) );
		}
	      else if ( value < 0.0 )
		{
		  if ( add_bool( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()), GCM_C_NOTEST ) == 0 )
		    fprintf ( stderr, "resync_single_point_exec  add_bool(%d,%d) failed\n",
			      global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1())  );
		}
	      else if ( value == 0.0 )
		{
		  if ( add_bool( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()), GCM_C_FAIL ) == 0 )
		    fprintf ( stderr, "resync_single_point_exec  add_bool(%d,%d) failed\n",
			      global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1())  );
		}
	      else if ( value > 0.0 )
		{
		  if ( add_bool( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()), GCM_C_PASS ) == 0 )
		    fprintf ( stderr, "resync_single_point_exec  add_bool(%d,%d) failed\n",
			      global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()) );
		}
	    }
	  else if ( plot_type() == TAG_LINE_FCM ) // are we fail counting?
	    {
	      paramCheck = plot_object->GetCheckParam( ask_mikey );
	      if ( paramCheck )
		value = get_pen() ? TR_NO_INT : NO_PARAM_INT; // TR_NO_INT; // tag it

	      if ( add_fcm( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()), (int)value ) == 0 )
		fprintf ( stderr, "resync_single_point_exec   add_fcm(%d,%d) failed\n",
			  global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()) );
	    }
	  else // general value plot
	    {
	      paramCheck = plot_object->GetCheckParam( ask_mikey );
	      if ( paramCheck )
		value = get_pen() ? TR_NO_FLOAT : NO_PARAM_FLOAT; // tag it.

	      if ( add_value( global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()), value ) == 0 )
		fprintf ( stderr, "resync_single_point_exec  add_value(%d,%d) failed\n",
			  global_selected.GetCoord(dim0()), global_selected.GetCoord(dim1()) );
	    }
	}
      // mop up
      obtain_fc_data();
      obtain_status_data(); // recomputes histogram statistics
    }
}

void plot_model::obtain_all_data() // new object, or reexec
{
  // clear out old data
  if (unit_string)
    {
      delete [] unit_string;
      unit_string = NULL;
    }
  // variables to initial states
  obtain_axis_data();
  obtain_plot_data();
  obtain_fc_data();
  obtain_status_data(); // recomputes histogram statistics
 // debugDump();
}

void plot_model::obtain_axis_data()
{
  // get plot extent
   // get orig select values
  if (plot_object)
    {
      int nn = 0, initial_step = -1;
      //int readable = False;
      int incrt = False;
      int bool_plot = False;
      int fail_count = False;
      EVP_TestSpaceStatus trex;
      EVP_PlotStatus pstat;
      ExprType plot_type;

      char plot_time[48];
      char line1[2048];
      char plotMode[48];
      double expr_value = 0.0;

      char tb[32];
      time_t now = time((time_t *) 0);
      sprintf( plot_time, "%s", EV_NS(ctime_r((time_t *) &now, tb) ));
      plot_time[strlen(plot_time)-1] = '\0';  // take off <CR>

      SharedMemory::lock shmLock;
      //readable = plot_object->Readable();
      pstat = plot_object->GetStatus();
      trex = plot_object->GetTestSpaceStatus(TESTSPACE_0);
      plot_type = plot_object->GetDataSpace().GetDataType();
      /*if ( pstat.IsBitSet( EVP_PlotStatus::TestMethodExec ) )
	readable = True;*/  // for alt plots
      fail_count = trex.IsBitSet( EVP_TestSpaceStatus::UsePatCntOnFail );
      bool_plot = ( plot_type.GetType() == EXPR_BOOLEAN );

  // get titles
      sprintf( plotMode, "[%s%s%s]",
	       EV_NS((bool_plot)? "B" : ""),
	       EV_NS((fail_count) ? "TFC" : ""),
	       EV_NS( get_unit_string() ) );
      sprintf( line1, "Plot Object: %s  %s  Date: %s",
	       EV_NS(plot_object->GetName()?plot_object->GetName():"" ),
	       EV_NS(plotMode),
	       EV_NS(plot_time));
      set_shmoo_string ( AREA_TITLE, S_STRING_TITLE1, line1 );

      sprintf( line1, "Plot Label: %s", EV_NS( plot_object->GetTitle()? plot_object->GetTitle():"" ));
      set_shmoo_string ( AREA_TITLE, S_STRING_TITLE2, line1 );

      set_shmoo_string ( AREA_TITLE, S_STRING_TITLEX, get_ndimension_title ( dim0()) );
      set_shmoo_string ( AREA_TITLE, S_STRING_TITLEY, get_ndimension_title ( dim1()) );

      // get variance reports
      /// wanted format :
      /// --------------------------------------------------
      /// [XY]Dim n Start= Stop= Select= index, (Value)
      ///
      char tmp0[80], tmp1[80], tmp2[80], tmp3[80], tmp4[80];

       sprintf(tmp0, "X Dimension %2d %s", dim0(), EV_NS(get_ndimension_title ( dim0() )));
       sprintf(tmp1, "Start= %s", EV_NS(get_ndimension_start ( dim0() )));
       sprintf(tmp2, "Stop= %s", EV_NS(get_ndimension_stop ( dim0() )));
       sprintf(tmp3, "Steps= %d", get_ndimension_steps(dim0() ));
       sprintf(tmp4, "Selected= %d %s", global_selected.GetCoord(dim0()),
	       EV_NS(get_ndimension_value_str ( dim0(), global_selected.GetCoord( dim0() ))));
       sprintf (line1, "%-25s %-20s %-20s %-20s %-20s",
		EV_NS(tmp0), EV_NS(tmp1), EV_NS(tmp2), EV_NS(tmp3), EV_NS(tmp4));

       set_shmoo_string ( AREA_TITLE, S_STRING_VARIANCE1, line1 );


       sprintf(tmp0, "Y Dimension %2d %s", dim1(), EV_NS(get_ndimension_title ( dim1() )));
       sprintf(tmp1, "Start= %s", EV_NS(get_ndimension_start ( dim1() ) ));
       sprintf(tmp2, "Stop= %s", EV_NS(get_ndimension_stop ( dim1() )));
       sprintf(tmp3, "Steps= %d", get_ndimension_steps(dim1()));
       sprintf(tmp4, "Selected= %d %s", global_selected.GetCoord(dim1()),
	       EV_NS(get_ndimension_value_str ( dim1(), global_selected.GetCoord(dim1() ))));
       sprintf ( line1, "%-25s %-20s %-20s %-20s %-20s",
		EV_NS(tmp0), EV_NS(tmp1), EV_NS(tmp2), EV_NS(tmp3), EV_NS(tmp4));

       set_shmoo_string ( AREA_TITLE, S_STRING_VARIANCE1+1, line1 );


       for ( nn=0; nn<=get_ndimension_steps(dim0()); nn++) // get label for every step
	 set_shmoo_string (AREA_DIM0, nn, get_ndimension_value_str ( dim0(), nn ));

       expr_value = get_ndimension_initial_value ( dim0() ); // put in init value 'marker'
       if ( expr_value != TR_NO_FLOAT )
	 {
	   if ( expr_value < get_ndimension_value(dim0(), 0)) initial_step = 0;
	   else if ( expr_value > get_ndimension_value( dim0(), get_ndimension_steps(dim0())))
	     initial_step = get_ndimension_steps(dim0());
	   else
	     {
	       for (nn=0; nn<=get_ndimension_steps(dim0()); nn++)
		 {
		   if ( expr_value <= get_ndimension_value(dim0(), nn ))
		     {
		       initial_step = nn;
		       break;
		     }
		 }
	     }
	   set_dim0_orig ( initial_step );
	 }
       else set_dim0_orig ( -1 ); // none


       for ( nn=0; nn<=get_ndimension_steps(dim1()); nn++) // get label for every step
	 set_shmoo_string (AREA_DIM1, nn, get_ndimension_value_str ( dim1(), nn ));

       expr_value = get_ndimension_initial_value ( dim1() ); // put in init value 'marker'
       if ( expr_value != TR_NO_FLOAT )
	 {
	   if ( expr_value < get_ndimension_value(dim1(), 0)) initial_step = 0;
	   else if ( expr_value > get_ndimension_value( dim1(), get_ndimension_steps(dim1())))
	     initial_step = get_ndimension_steps(dim1());
	   else
	     {
	       for (nn=0; nn<=get_ndimension_steps(dim1()); nn++)
		 {
		   if ( expr_value <= get_ndimension_value(dim1(), nn ))
		     {
		       initial_step = nn;
		       break;
		     }
		 }
	     }
	   set_dim1_orig ( initial_step );
	 }
       else set_dim1_orig ( -1 ); // none
    }
  else
    {
      set_shmoo_string ( AREA_TITLE, S_STRING_TITLE1, "" );
      set_shmoo_string ( AREA_TITLE, S_STRING_TITLE2, "" );
    }

}

void plot_model::obtain_plot_data()
{
  if (plot_object)
    {
      Zap(); // is there an old cache ? if so, dump it.

      // find the extents of the new plot
      int dim0steps = get_ndimension_steps(dim0());
      int dim1steps = get_ndimension_steps(dim1());

////fprintf ( stderr, "obtain_plot_data() start steps dim0 = %d, dim1 = %d\n", dim0steps, dim1steps );

//       if (dim1steps == 0 ) // a 1d shmoo
// 	dim1steps = 1; // we still need an axis step defined to realize this - or do we? no.

      // find the type of the new plot
      SharedMemory::lock shmLock;

      //int is_readable = plot_object->Readable();
      EVP_PlotStatus pstat = plot_object->GetStatus();
      EVP_TestSpaceStatus trex = plot_object->GetTestSpaceStatus(TESTSPACE_0);
      ExprType ds_plot_type = plot_object->GetDataSpace().GetDataType();

      /*if ( pstat.IsBitSet( EVP_PlotStatus::TestMethodExec ) )
	is_readable = True;*/  // for alt plots

      int fail_count_mode = trex.IsBitSet( EVP_TestSpaceStatus::UsePatCntOnFail );
      int bool_mode = ( ds_plot_type.GetType() == EXPR_BOOLEAN );

//// fprintf ( stderr, "obtain_plot_data() fcm=%s, bool=%s\n",
//// 	  fail_count_mode?"True":"False",
//// 	  bool_mode ?"True":"False" );

      // D. Snitily, 8/98 - updated this to so units will be printed for all
      // the new types. Note that PrintUnit returns "" when there are no units.
      // sprintf ( unit_string, "%s", EV_NS(ds_plot_type.PrintUnit()) );
      if (unit_string)
	{
	  delete [] unit_string;
	  unit_string = NULL;
	}
      if (ds_plot_type.PrintAnyUnit() != NULL )
	{
	  int uslen = strlen ( ds_plot_type.PrintAnyUnit() );
	  if ( uslen> 0 )
	    {
	      unit_string = new char [uslen+1];
	      strncpy ( unit_string, ds_plot_type.PrintAnyUnit(), uslen );
	      unit_string[uslen] = '\0';
	    }
	  }

      // init container, add one to the ndimensional steps here, no, really. Only.
      if (fail_count_mode)
	init_data_cache ( dim0steps+1, dim1steps+1, TAG_LINE_FCM ); // fail count mode
      else if (bool_mode )
	init_data_cache (dim0steps+1, dim1steps+1, TAG_LINE_BOOL ); // boolean plot mode
      else
	init_data_cache (dim0steps+1, dim1steps+1, TAG_LINE_DOUBLE ); // values mode

      // if the plot has been executed, fetch data.

      WNQueue ralph; // to stop the flood of client messages 2-13-94 VG
      int axa = 0, axb = 0;
      double value = 0.0;
      boolean paramCheck = False;
      EVO_Coord ask_mikey = global_selected; // 2009-03-30 MEM 124957 so that the other dimensions come into play

      param_check_fails = 0; // clear this, just in case.

      // find out what kind of plot this is, and make the appropraite histo...
      if ( bool_mode ) // bool
	set_num_histogram( 1, TAG_LINE_BOOL ); // install special bool legend.
      else if ( fail_count_mode ) // fcm == longs
	set_num_histogram (10, TAG_LINE_FCM );
      else  //a value histogram. should be doubles....
	set_num_histogram ( 10, TAG_LINE_DOUBLE );

      for ( axa = 0; axa<=dim0steps; axa++) // scan data for pass-fail counts to make datasets
	{
	  for ( axb = 0; axb<=dim1steps; axb++ ) // read the plot, feel the joy.
	    {
	      ask_mikey.SetCoord ( dim0(), axa );
	      ask_mikey.SetCoord ( dim1(), axb );
	      value = plot_object->GetValue( ask_mikey ); // get data out as double (always)

	      if ( bool_mode ) // added for spr 2301, 11-29-95 VG
		{
		  paramCheck = plot_object->GetCheckParam( ask_mikey );
		  if ( paramCheck )
		    {
		      if ( add_bool ( axa, axb, get_pen() ? GCM_C_NOTEST : GCM_C_PARAM ) == 0 )
			fprintf ( stderr, "obtain_plot_data  add_bool(%d,%d) failed\n", axa, axb );
		    }
		  else if ( value < 0 )
		    {
		      if ( add_bool( axa, axb, GCM_C_NOTEST ) == 0 )
			fprintf ( stderr, "obtain_plot_data add_bool(%d,%d) failed\n", axa, axb );
		    }
		  else if ( value == 0.0 )
		    {
		      if ( add_bool( axa, axb, GCM_C_FAIL ) == 0 )
			fprintf ( stderr, "obtain_plot_data add_bool(%d,%d) failed\n", axa, axb );
		    }
		  else if ( value > 0.0 )
		    {
		      if ( add_bool( axa, axb, GCM_C_PASS ) == 0 )
			fprintf ( stderr, "obtain_plot_data add_bool(%d,%d) failed\n", axa, axb );
		    }
		}
	      else if ( fail_count_mode ) // are we fail counting?
		{
		  paramCheck = plot_object->GetCheckParam( ask_mikey );
		  if ( paramCheck )
		    {
 		      value = get_pen() ? TR_NO_INT : NO_PARAM_INT; // tag if different
		    }

		  if ( add_fcm( axa, axb, (int)value ) == 0 )
		    fprintf ( stderr, "obtain_plot_data  add_fcm(%d,%d) failed\n", axa, axb );
		}
	      else // general value plot
		{
		  paramCheck = plot_object->GetCheckParam( ask_mikey );
		  if ( paramCheck )
		    {
 		      value = get_pen() ? TR_NO_FLOAT : NO_PARAM_FLOAT;
		    }

		  if ( add_value( axa, axb, value ) == 0 )
		    fprintf ( stderr, "obtain_plot_data  add_value(%d,%d) failed\n", axa, axb );
		}
	    }
	}
    }
}

void plot_model::obtain_fc_data()
{
  char message[80];
  signed int axb = 0, gfcm = 0;
  if ( plot_type() == TAG_LINE_FCM ) // fcm == longs
    for ( axb = 0; axb<=num_dim1(); axb++) // do fcm
      {
	gfcm = get_fc_left( axb ); // get fail counts for transitions
	if ( gfcm > -1 && gfcm < TR_NO_INT )
	  {
	    sprintf ( message, "%d", gfcm );
	    set_shmoo_string( AREA_FCF, axb, message);
	  }
	else set_shmoo_string( AREA_FCF, axb, "");

	gfcm = get_fc_right( axb );
	if ( gfcm > -1 && gfcm < TR_NO_INT )
	  {
	    sprintf ( message, "%d", gfcm );
	    set_shmoo_string( AREA_FCL, axb, message);
	  }
	else set_shmoo_string( AREA_FCL, axb, "");
      }
}

// recomputes histogram statistics, it will do the
// histogram counts after legend bucket changes, operates
// only on the cached data.
void plot_model::obtain_status_data()
{
  int axa = 0, axb = 0, nn = 0;

  if (hcount)
    for ( nn=0; nn<num_histogram()+ MAXHIST_END; nn++ ) hcount[nn] = 0;  // clear it

  for ( axa = 0; axa<num_dim0(); axa++) // recount ballots
    {
      for ( axb = 0; axb<num_dim1(); axb++ )
	{
	  if ( plot_type() == TAG_LINE_BOOL )
	    {
	      stat_bool ( get_bool( axa, axb, 0 ) );
	    }
	  if ( plot_type() == TAG_LINE_FCM )
	    {
	      stat_fcm ( get_fcm( axa, axb, 0 ) );
	    }
	  if ( plot_type() == TAG_LINE_DOUBLE )
	    {
	      stat_value ( get_double( axa, axb, 0 ) );
	    }
	}
    }
}

int plot_model::get_ndimension_steps ( int dimension_number )
{
  SharedMemory::lock shmLock;
  if ( plot_object )
    {
      EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
      if ( axis_ptr )
        {
	  return ( axis_ptr->GetNumberOfSteps() );
        }
    }
  return ( 0 );
}


const char *plot_model::get_ndimension_start ( int dimension_number )
{
    SharedMemory::lock shmLock;
    if ( plot_object )
    {
        Expr *expr_ptr = NULL;
        EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
        if ( axis_ptr )
        {
            EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
            if ( var0 )
                return ( var0->GetStart() );
        }
    }
    return ( NULL );
}

const char *plot_model::get_ndimension_stop ( int dimension_number )
{
    SharedMemory::lock shmLock;
    if ( plot_object )
    {
        Expr *expr_ptr = NULL;
        EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
        if ( axis_ptr )
        {
            EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
            if ( var0 )
                return ( var0->GetStop() );
        }
    }
    return ( NULL );
}

const char *plot_model::get_ndimension_value_str ( int dimension_number, int step )  // 10-12-95 VG
{
    SharedMemory::lock shmLock;
    if ( plot_object )
    {
        EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
        if ( axis_ptr )
        {
            EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
            if ( var0 )
                return ( var0->GetStep( step, ev_ShowValue ) );
        }
    }
    return ( NULL );
}

double plot_model::get_ndimension_initial_value ( int dimension_number  )  // 10-18-95 VG
{
    SharedMemory::lock shmLock;
    if ( plot_object )
    {
        EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
        if ( axis_ptr )
        {
            EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
            if ( var0 )
            {
                const EVO_Parameter *param = var0->GetVariable();
                if ( param )
                {
                    Expr *expr = param->GetMaskedExpr();
                    if ( expr )
                        return ( expr->GetValue() );
                }
            }
        }
    }
    return (TR_NO_FLOAT );
}

double plot_model::get_ndimension_value ( int dimension_number, int step )  // 10-12-95 VG
{
    SharedMemory::lock shmLock;
    char *name=NULL;
    double result_value = TR_NO_FLOAT;

    if ( plot_object )
    {
        EVO_Axis *axis_ptr = plot_object->GetAxis ( dimension_number );
        if ( axis_ptr )
        {
            EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
            if ( var0 )
            {
                name =  (char *)var0->GetStep( step, ev_ShowValue );
                InstantExpr( (const char *)name, EXPR_ANY, result_value );
            }
        }
    }
    return ( result_value );
}


// very hard coded !!! always looks at the 0th elements !!!
// make it more robust, later. 6-28-95 VG
const char *plot_model::get_ndimension_title ( int dimension_number )
{
   SharedMemory::lock shmLock;
   EVO_Axis *axis_ptr = NULL;

   axis_ptr = plot_object->GetAxis (dimension_number);
   if ( axis_ptr )
   {
       EVO_Variance *var0 = axis_ptr->GetVariance( VARIANCE_0 );
       if ( var0 )
       {
           if ( var0->GetType() == EVO_Variance::PARAMETER )
           {
                return (  var0->GetVariableName() );
           }
           else if ( var0->GetType() == EVO_Variance::EXPRESSION )
           {
               return (  var0->GetVariableName() );
           }
           else if ( var0->GetType() == EVO_Variance::RELATIVE )
           {
               return (  var0->GetVariableName() );
           }
           else if ( var0->GetType() == EVO_Variance::SPEC )
           {
               static char buffer[127];
               EVO_SpecVariance *spv = var0->CastToSpecVariance();
               buffer[0] = '\0';
               EVO_ExprContext* context = spv->GetStartContext();
               if (context != NULL)
                   sprintf(buffer, "from %s", EV_NS(context->GetFullName()));
               else
                   sprintf(buffer, "from current conditions");

               context = spv->GetStopContext();
               if (context != NULL)
               {
                   char temp[127];
                   sprintf(temp, " to %s.", EV_NS(context->GetFullName()));
                   strcat(buffer, temp);
               }
               else
                   strcat ( buffer, "to current conditions." );

               return ( buffer );  // return spec cat1->cat2
           }
       }
   }
   return ( NULL );
}

char *plot_model::get_ndimension_footer ( int dimension_number ) // 10-18-95
{
   char tmp0[80], tmp1[80], tmp2[80], tmp3[80], tmp4[80];
   static char footer_report [1024];
   /// wanted format :
   /// --------------------------------------------------
   /// [XY]Dim n Start= Stop= Select= index, (Value)
   ///
   memset( footer_report, 0, sizeof( footer_report ));

   if ( dimension_number == dim0() )
       sprintf(tmp0, "X Dimension %2d %s",  dimension_number, EV_NS(get_ndimension_title ( dimension_number )));
   else if ( dimension_number == dim1() )
       sprintf(tmp0, "Y Dimension %2d %s",  dimension_number, EV_NS(get_ndimension_title ( dimension_number )));
   else
       sprintf(tmp0, "  Dimension %2d %s",  dimension_number, EV_NS(get_ndimension_title ( dimension_number )));
   sprintf(tmp1, "Start= %s", EV_NS(get_ndimension_start ( dimension_number ) ));
   sprintf(tmp2, "Stop= %s", EV_NS(get_ndimension_stop ( dimension_number )));
   sprintf(tmp3, "Steps= %d", get_ndimension_steps(dimension_number));
   sprintf(tmp4, "Selected= %d %s", global_selected.GetCoord(dimension_number),
      EV_NS(get_ndimension_value_str ( dimension_number, global_selected.GetCoord(dimension_number))));
   sprintf (footer_report, "%-25s %-20s %-20s %-20s %-20s",
                 EV_NS(tmp0), EV_NS(tmp1), EV_NS(tmp2), EV_NS(tmp3), EV_NS(tmp4));
   return ( footer_report );
}


//  #####   #        ####    #####          #####      #    #    #  #    #    ##
//  #    #  #       #    #     #            #    #     #     #  #   ##  ##   #  #
//  #    #  #       #    #     #            #    #     #      ##    # ## #  #    #
//  #####   #       #    #     #            #####      #      ##    #    #  ######
//  #       #       #    #     #            #          #     #  #   #    #  #    #
//  #       ######   ####      #   #######  #          #    #    #  #    #  #    #

// class plot_pixmap::
// {
// protected:
//   Pixmap plotter_pixmap; // pixmap
//   int r_width;     // real width of alloced pixmap
//   int r_height;    // real height of alloced pixmap
//   int pel_size;    // assuming square pels, how wide/tall it is.
//   int v_width;     // width of virtual area when pel > 1
//   int v_height;    // height of  virtual area when pel > 1
//   int v_origin;    // origin point for virtual space
//   XPoint current;  // current select point in real pixels
//   XPoint anchor;   // anchor point for area select, in real pixels
// public:
/// height go down and would represent rows...
/// width go across and would represent cols...
plot_pixmap::plot_pixmap () :
  plotter_pixmap(None),
  r_width(0),
  r_height(0),
  pel_size(16),
  v_width(0),
  v_height(0),
  line_flag(1)
{
  current.x = -1;
  current.y = -1;
  anchor.x = -1;
  anchor.y = -1;
}

plot_pixmap::~plot_pixmap()
{
  if ( gcm->get_display() )
    if ( plotter_pixmap != None )
      XFreePixmap( gcm->get_display(), plotter_pixmap );
}

// real pixmap ops
Pixmap plot_pixmap::pixmap() { return plotter_pixmap; } // returns pixmap
int plot_pixmap::width() { return r_width; } // returns real width (cols)
int plot_pixmap::height() { return r_height; } //returns real height (rows)
int plot_pixmap::resize ( int height, int width ) // real size request (rows, cols), returns success
{
  if ( width != r_width || height != r_height ) // is it the right size???
    {
      //fprintf ( stderr, " plot_pixmap::resize (col %d,row %d)\n", width, height );
      int depth = 0;
      XtVaGetValues ( twoDGraph, XtNdepth, &depth, NULL );
      if ( plotter_pixmap != None )
	{
	  XFreePixmap( gcm->get_display(), plotter_pixmap );
	  plotter_pixmap = None;
	  r_width = 0;
	  r_height= 0;
	}

      if ( XtWindow(twoDGraph) > 0 && width > 0 && height > 0 )
	{
	  r_width = width;
	  r_height= height;
	  plotter_pixmap = XCreatePixmap( gcm->get_display(), XtWindow(twoDGraph), width, height, depth );
	  clear (GCM_BLACK);
	}
      else
	{
	}
    }
  return 0;
}

void plot_pixmap::clear ( int color ) // assumes gcm colormap
{
  if ( gcm && plotter_pixmap != None )
    {
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_3), gcm->get_color( color ) );
      XFillRectangle( gcm->get_display(), plotter_pixmap, (GC)gcm->get_GC(GCM_3), 0, 0, r_width, r_height );
      clear_current();
    }
}

// virtualized pixmap ops
int plot_pixmap::get_vwidth() { return (int)(r_width/pel_size); } // get width in pels
int plot_pixmap::get_vheight() { return (int)(r_height/pel_size); } // get height in pels
int plot_pixmap::get_pel() { return pel_size; }   // returns the width (or height) of a pel
void plot_pixmap::set_pel ( int value ) { pel_size = value; } // sets the size of a pel.
int plot_pixmap::row_r2v ( int value ) { return ( value * pel_size ); } // convert pixel value to a pel coordinate.
int plot_pixmap::col_r2v ( int value ) { return ( value * pel_size ); } // convert pixel value to a pel coord.
int plot_pixmap::row_v2r ( int value ) { return ( value / pel_size ); } // convert virtual row to real pixel.
int plot_pixmap::col_v2r ( int value ) { return ( value / pel_size ); } // convert virtual col to real pixel.
int plot_pixmap::set_value ( int v_x, int v_y, int color )  // plot a virtual point, returns success
{
  if ( gcm && plotter_pixmap != None && v_x >= 0 && v_y >= 0 && v_x < get_vwidth() && v_y < get_vheight() )
    {
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_3), gcm->get_color( color ) );
      if ( get_pel() > 1 )
	XFillRectangle( gcm->get_display(), plotter_pixmap, (GC)gcm->get_GC(GCM_3),
			v_x * get_pel(), v_y * get_pel(),
			get_pel(), get_pel() );
      else // faster for 1 case
	XDrawPoint ( gcm->get_display(), plotter_pixmap, (GC)gcm->get_GC(GCM_3), v_x, v_y );
      return 0;
    }
  return 1;
}


int plot_pixmap::set_current ( int x1, int y1 )  // sets the current point
{
  current.x = x1;
  current.y = y1;
  return 0;
}


void plot_pixmap::clear_current() // resets the current XPoint to ?
{
  current.x = -1;
  current.y = -1;
  anchor.x = -1;
  anchor.y = -1;
}

void plot_pixmap::make_lines() // adds grid lines
{
  int ranrow = 22, dir = 1;
  int row=0, col=0;

  if( get_pel() > 2 && line_flag > 0 ) // pel lines
    {
      XSetForeground ( gcm->get_display(), (GC)gcm->get_GC(GCM_6), gcm->get_color( GCM_C_FORE ));
      if ( get_pel() > 8 ) // dont do the dotted until it looks good. at small values its a mess.
	XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(6), 0, LineOnOffDash, CapProjecting, JoinMiter );
      else
	XSetLineAttributes ( gcm->get_display(), (GC)gcm->get_GC(6), 0, LineSolid, CapProjecting, JoinMiter );

      for ( col=0; col<get_vwidth()+1; col++ )
	XDrawLine( gcm->get_display(), plotter_pixmap, (GC)gcm->get_GC(GCM_6),
		   col * get_pel(), 0,
		   col * get_pel(), r_height );

      for ( row=0; row <get_vheight()+1; row++ )
	XDrawLine( gcm->get_display(), plotter_pixmap, (GC)gcm->get_GC(GCM_6),
		   0, row * get_pel(),
		   r_width, row * get_pel() );
    }
}


void plot_pixmap::render_data ( plot_model *data )  // render a plot from the data container
{
  if ( data )
    {
      // remake plot pixmap according to specs from the container w/h based on orientation
      int col = 0, cols = data->num_dim1();
      int row = 0, rows = data->num_dim0();

      // resize, clear pix
      resize ( cols * get_pel(), rows * get_pel() ); // resize ( rows * get_pel(), cols * get_pel() );

//       fprintf ( stderr, " plot_pixmap::render_data() rows %d, cols %d, pel %d as %d,%d origin = %d\n",
// 		rows, cols, get_pel(), rows * get_pel(), cols * get_pel(),  data->get_origin() );

      // transfer data
      for ( row=0; row<rows; row++ )
	{
	  for ( col=0; col<cols; col++ )
	    {
	      if (data->plot_type() == TAG_LINE_BOOL )
		{
		  if ( set_value ( row, col, (int) data->get_bool(row,col, 0 ) ) == 1 )
		      fprintf ( stderr, "plot_pixmap::render_data() b-location %d,%d failed\n", row, col );
		}
	      else if (data->plot_type() == TAG_LINE_FCM )
		{
		  if ( set_value ( row, col, (int) data->get_fcm(row,col, data->num_histogram()) ) == 1 )
		     fprintf ( stderr, "plot_pixmap::render_data() l-location %d,%d failed\n", row, col );
		}
	      else if (data->plot_type() == TAG_LINE_DOUBLE )
		{
		  if ( set_value ( row, col, (int) data->get_double(row,col, data->num_histogram()) ) == 1 )
		    fprintf ( stderr, "plot_pixmap::render_data() d-location %d,%d failed\n", row, col );
		}
	    }
	}
      // and draw lines, maybe
      make_lines();
    }
}

void plot_pixmap::set_lines( int value ) { line_flag = value; }

//========================================================================
//   ####   #    #  #    #   ####    ####   ######  ######
//  #       #    #  ##  ##  #    #  #    #      #   #
//   ####   ######  # ## #  #    #  #    #     #    #####
//       #  #    #  #    #  #    #  #    #    #     #
//  #    #  #    #  #    #  #    #  #    #   #      #
//   ####   #    #  #    #   ####    ####   ######  ######


shmooze::shmooze() :
  sb1(NULL),             // widgets
  sb2(NULL),
  iwidget(NULL),
  buffer (1),            // double buffer enable
  blaster_pixmap (None), // double buffer pixmap
  wpid(0),               // plot loader work proc id
  wprow(0),              // phased loading variables
  wpcol(0),
  wpcount(0),
  scr_x(0), scr_y(0),    // plot scroll values
  pw(0), ph(0),          // last known window w,h
  model(NULL),           // plot data model
  plotpixmap(),          // actual plot object
  view_title(S_TITLE_TOP),  // viewables - plot is always viewable
  view_variances (S_VARIANCE_BOTTOM), // S_VARIANCE_TOP
  view_legend (S_LEGEND_RIGHT),
  view_lines (True),
  vis_rows(0), vis_cols(0),    // how many steps are visible - scrolling indicator
  bigger(0),   // user controlled option to make the plot "bigger" (or smaller)
  can_plot (False)
{
  int nn = 0;
  for ( nn=0; nn<NUM_S_AREAS; nn++ )
    {
      floorplan[nn].x=0;
      floorplan[nn].y=0;
      floorplan[nn].width=0;
      floorplan[nn].height=0;
    }
  for ( nn=0; nn< KX_END; nn++ )
    {
      x_keypoints[nn] = 0;
    }
  for ( nn=0; nn< KY_END; nn++ )
    {
      y_keypoints[nn] = 0;
    }
}

shmooze::~shmooze()
{
  if (iwidget)
    if ( blaster_pixmap != None )
      {
	XFreePixmap( XtDisplay(iwidget), blaster_pixmap );
	blaster_pixmap = None;
      }

  if (model)
      model = NULL;
}

int shmooze::get_vis_rows() { return vis_rows; } // how many row steps are visible
int shmooze::get_vis_cols() { return vis_cols; } // how many col steps are visible
void shmooze::set_title_display ( int value ) { view_title = value; }
void shmooze::set_variance_display ( int value ) { view_variances = value; }
void shmooze::set_legend_display ( int value ) { view_legend = value; }
void shmooze::set_line_display ( int value ) { view_lines = value; }
int shmooze::get_title_display () { return view_title; }
int shmooze::get_variance_display () { return view_variances; }
int shmooze::get_legend_display (){ return view_legend; }
int shmooze::get_line_display (){ return view_lines; }
void shmooze::set_can_plot ( int value ) { can_plot = value; }
int shmooze::get_can_plot() { return  can_plot; }
void shmooze::set_model ( plot_model *dbxx ) { model = dbxx; }


void shmooze::set_widgets ( Widget wd, Widget sbn, Widget sbm )
{
  iwidget = wd;
  XtAddEventHandler (wd, // catch events OD style
		     ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
		     | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
		     | EnterWindowMask | LeaveWindowMask | KeyPressMask,
		     False, // handle non-maskable events
		     (XtEventHandler) x_events,
		     (XtPointer)this );
  sb1 = sbn;
  if (sb1)
    {
      XtAddCallback ( sb1, XmNvalueChangedCallback,  // hook up cb too!
		      (XtCallbackProc) shmooze::scroll_vert, (XtPointer)this );
      XtAddCallback ( sb1, XmNdragCallback,
		      (XtCallbackProc) shmooze::scroll_vert, (XtPointer)this );
      XtManageChild(sb1);
     }
  sb2 = sbm;
  if (sb2)
    {
      XtAddCallback ( sb2, XmNvalueChangedCallback,  // hook up cb too!
		      (XtCallbackProc) shmooze::scroll_horiz, (XtPointer)this );
      XtAddCallback ( sb2, XmNdragCallback,
		      (XtCallbackProc) shmooze::scroll_horiz, (XtPointer)this );
      XtManageChild(sb2);
    }

  Dimension width = 0, height = 0;   // window extents
  int depth = 0;
  XtVaGetValues ( iwidget, XmNwidth, &width, XmNheight, &height, XtNdepth, &depth, NULL ); // get info out of widget
  pw = width;
  ph = height;

  if ( XtWindow(iwidget) > 0 && buffer == 1 )
    {
      blaster_pixmap = XCreatePixmap( XtDisplay(iwidget), XtWindow(iwidget), pw, ph, depth );
      XSetForeground ( XtDisplay(iwidget), (GC)gcm->get_GC(GCM_3), gcm->get_color (GCM_C_BACK) );
      XFillRectangle( XtDisplay(iwidget), blaster_pixmap, (GC)gcm->get_GC(GCM_3), 0, 0, pw, ph  );
    }
  //  new_floorplan();
  fix_sbs();
}

Widget shmooze::get_sb1() { return sb1; }
Widget shmooze::get_sb2() { return sb2; }

void shmooze::fix_sbs ()
{
  // get max width by looking at the user setup and
  // adding up all the visible columns.
  // void EVM_configure_scrollbar ( Widget scrollbar, int maximum, int slider_size, int step_size, int page_size
  if (get_sb2())
    EVM_configure_scrollbar ( get_sb2(),
			      plotpixmap.width()>0?plotpixmap.width():1,  // max
			      get_vis_rows() * plotpixmap.get_pel(),  //slider
			      plotpixmap.get_pel(),  //step size
			      floorplan[S_PLOT].height/16>0?floorplan[S_PLOT].height/16 :1 // page size
			      );
  if (get_sb1())
    EVM_configure_scrollbar ( get_sb1(),
			      plotpixmap.height()>0?plotpixmap.height():1,
			      get_vis_cols() * plotpixmap.get_pel(),
			      plotpixmap.get_pel(),
			      floorplan[S_PLOT].width/16>0?floorplan[S_PLOT].width/16 :1
			      );
}


// #define COLORIZED 1

void shmooze::RedrawAll()
{
  if ( XtWindow(iwidget) != 0 )
    {
      Dimension width = 0, height = 0;   // window extents
      XtVaGetValues ( iwidget, XmNwidth, &width, XmNheight, &height, NULL ); // get info out of widget
      Display *dpy = XtDisplay(iwidget);
      Window win = XtWindow(iwidget);
      int fontnum = 0; // gcm->get_font_from_gc (GCM_4);
      int nn = 0, ii= 0;
      char buf[1024];

      if ( blaster_pixmap != None && buffer == 1) // double buffer if we can
	win = blaster_pixmap;

//       XRectangle Rall[1]; // affix the clipping rectangle to the current plotting area.
//       Rall[0].x = floorplan[S_PLOT].x+x_keypoints[KX_PLOT];
//       Rall[0].y = floorplan[S_PLOT].y+y_keypoints[KY_PLOT];
//       Rall[0].width = x_keypoints[KX_EPLOT]- x_keypoints[KX_PLOT];
//       Rall[0].height = y_keypoints[KY_XTIC] - y_keypoints[KY_PLOT];
//       XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(3), 0, 0, Rall, 1, Unsorted );

      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_3),gcm->get_color (GCM_C_BACK) );
      XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_3), 0, 0, width, height );

      if ( get_can_plot() == False ) // conditions are not right, can not display a
	{                             // plot in the current settings, inform the user.
	  if (model && model->get_plot() )
	    {
	      gcm->change_font_in_gc ( GCM_FONT_3, GCM_4 );
	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
	      strcpy ( buf, "Not enough room to draw the plot." );
	      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   24,
			   24,
			   buf, strlen(buf) );
	    }
	  if ( blaster_pixmap != None) // double buffer if we can
	    XCopyArea( dpy,                // display
		       blaster_pixmap,     // src
		       XtWindow(iwidget),  // dest
		       (GC)gcm->get_GC(GCM_3), //gc
		       0,  0,              // src
		       width,  height,     // extents
		       0, 0 );             // dest
	  return;
	}

      for ( nn=0; nn< NUM_S_AREAS; nn++ )
	{
#ifdef COLORIZED
	  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color( (nn%12) + GCM_C_RES01 ) );
	  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x,
			  floorplan[nn].y,
			  floorplan[nn].width,
			  floorplan[nn].height );
#endif
	  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
	  gcm->change_font_in_gc ( GCM_FONT_2, GCM_4 );
	  if ( nn == S_TITLE && floorplan[nn].width > 0 && floorplan[nn].height > 0 )
	    {
	      int tw = 0, toff = 0;
	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
	      sprintf ( buf, "%s", EV_NS(model->str_title (S_STRING_TITLE1)) );
	      tw = XTextWidth ( gcm->get_font(GCM_FONT_2), buf, strlen(buf) );
	      if ( tw > floorplan[nn].width ) toff = 0; // not enough room, just draw it.
	        else toff=(floorplan[nn].width/2)-(tw/2); // center it!
 	      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+toff,
			   floorplan[nn].y+(floorplan[nn].height/2)-4, //16,
			   buf, strlen(buf) );
	      sprintf ( buf, "%s", EV_NS(model->str_title (S_STRING_TITLE2)) );
	      tw = XTextWidth ( gcm->get_font(GCM_FONT_2), buf, strlen(buf) );
	      if ( tw > floorplan[nn].width ) toff = 0;
	        else toff=(floorplan[nn].width/2)-(tw/2); // center it!
 	      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+toff,
			   floorplan[nn].y + floorplan[nn].height-4,
			   buf, strlen(buf) );
	    }
	  else if ( nn == S_VARIANCE && floorplan[nn].width > 0 && floorplan[nn].height > 0)
	    {
	      gcm->change_font_in_gc ( GCM_FONT_3, GCM_4 );
	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
	      sprintf ( buf, "%s", EV_NS(model->str_title (S_STRING_VARIANCE1)) );
 	      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+24,
			   floorplan[nn].y+(floorplan[nn].height/2)-4,
			   buf, strlen(buf) );
	      sprintf ( buf, "%s", EV_NS( model->str_title (S_STRING_VARIANCE1+1)) );
 	      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+24,
			   floorplan[nn].y + floorplan[nn].height-8,
			   buf, strlen(buf) );
	    }
	  else if ( nn == S_LEGEND && floorplan[nn].width > 0 && floorplan[nn].height > 0 )
	    {
	      gcm->change_font_in_gc ( GCM_FONT_0, GCM_4 );
	      if ( model )
		{
		  int step=0;
		  if ( model->num_histogram() > 0 )
		    {
		      int th = (model->num_histogram() + 3 ) * 18;
		      int down = 10; // so whats the starting offset then?

		      if ( th > floorplan[nn].height ) down = 10; // not enough room, just draw it.
		      else down = (floorplan[nn].height/2)-(th/2); // center it!

		      if ( model->type_histogram() == TAG_LINE_BOOL ) // special case
			{
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FAIL) );
			  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+4,
					  floorplan[S_LEGEND].y+(18*step)+ down, 16, 16 );
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			  XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+26,
				       floorplan[S_LEGEND].y+(18 *(step+1))-5 + down,
				       FAIL_STR, strlen(FAIL_STR) );
			  step++;

			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_PASS ) );
			  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+4,
					  floorplan[S_LEGEND].y+(18*step)+ down,  16, 16 );
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			  XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+26,
				       floorplan[S_LEGEND].y+(18 *(step+1))-5 + down,
				       PASS_STR, strlen(PASS_STR) );
			  step++;

			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_NOTEST) );
			  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+4,
					  floorplan[S_LEGEND].y+(18*step)+ down,  16, 16 );
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			  XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
				       floorplan[S_LEGEND].y+(18 *(step+1))-5 + down,
				       NOTEST_STR, strlen(NOTEST_STR) );
			  step++;

			  if ( model->get_pen() == False ) // parameter check
			    {
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_PARAM) );
			      XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+4,
					      floorplan[S_LEGEND].y+(18*step)+ down, 16, 16 );
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
					   floorplan[S_LEGEND].y+(18 *(step+1))-5 + down,
					   PARAM_STR, strlen(PARAM_STR) );
			    }
			}
		      else // regular value histogram
			{
			  for ( step=0; step<model->num_histogram(); step++)
			    {
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color( step + GCM_C_RES01 ) );
			      XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),
					      floorplan[S_LEGEND].x+4,
					      floorplan[S_LEGEND].y+(18*step)+ down,
					      16, //floorplan[S_LEGEND].width - 8,
					      16 );
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE) );
			      if (model->type_histogram() == TAG_LINE_FCM )
				sprintf ( buf, "%d", model->get_fcm_range(step) );  // 32_to_64_porting
			      else if (model->type_histogram() == TAG_LINE_DOUBLE )
			        sprintf ( buf, "%s", feng( model->get_value_range(step),7 ) );
			      else sprintf ( buf, "step %d",step );
			      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
					   floorplan[S_LEGEND].x+26,
					   floorplan[S_LEGEND].y+(18 *(step+1))-5 + down,
					   buf, strlen(buf) );
			    }

			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_NOTEST) );
			  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+4,
					  floorplan[S_LEGEND].y+(18*(step+1))+ down,  16, 16 );
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			  XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
				       floorplan[S_LEGEND].y+(18 *(step+1+1))-5 + down,
				       NOTEST_STR, strlen(NOTEST_STR) );
			  step++;
			  if ( model->plot_type() == TAG_LINE_FCM )
			    {
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_PASS) );
			      XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+4,
					      floorplan[S_LEGEND].y+(18*(step+1))+ down,  16, 16 );
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
					   floorplan[S_LEGEND].y+(18 *(step+1+1))-5 + down,
					   PASS_STR, strlen(PASS_STR) );
			      step++;
 			    }
			  if ( model->get_pen() == False ) // parameter check
			    {
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_PARAM) );
			      XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4),  floorplan[S_LEGEND].x+4,
					      floorplan[S_LEGEND].y+(18*(step+1))+ down,  16, 16 );
			      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			      XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
					   floorplan[S_LEGEND].y+(18 *(step+1+1))-5 + down,
					   PARAM_STR, strlen(PARAM_STR) );
			      step++;
			    }
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_NORANGE) );
			  XFillRectangle( dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+4,
					  floorplan[S_LEGEND].y+(18*(step+1))+ down,  16, 16 );
			  XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE));
			  XDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[S_LEGEND].x+26,
				       floorplan[S_LEGEND].y+(18 *(step+1+1))-5 + down,
				       NORANGE_STR, strlen(NORANGE_STR) );
			}
		    }
		}
	    }
	  else if ( nn == S_PLOT && floorplan[nn].width > 0 && floorplan[nn].height > 0 && model )
	    {
	      ///
	      /// XAXIS_TITLE
	      ///
	      sprintf ( buf, "%s", EV_NS(model->str_title(S_STRING_TITLEX )) );
	      XRectangle huh2 = HStringExtent ( buf, MED_TEXT, H_DRW_LR );
	      HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
 floorplan[nn].x + x_keypoints[KX_PLOT] + (x_keypoints[KX_EPLOT] - x_keypoints[KX_PLOT])/2 - huh2.width/2,
			   floorplan[nn].y + y_keypoints[KY_XTITLE]- 13,
			   buf, gcm->get_color(GCM_C_FORE), MED_TEXT, H_DRW_LR );

	      ///
	      /// YAXIS TITLE
	      ///
	      sprintf ( buf, "%s",  EV_NS( model->str_title (S_STRING_TITLEY )) );
	      //  XPoint huh = HDrawStringExtent ( buf, MED_TEXT, H_DRW_BT );
	      XRectangle huh = HStringExtent ( buf, MED_TEXT, H_DRW_BT );
	      HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x + x_keypoints[KX_YTITLE] - 13,
 floorplan[nn].y + y_keypoints[KY_XTIC] - y_keypoints[KY_XTIC]/2 + huh.height/2,
			   buf, gcm->get_color(GCM_C_FORE), MED_TEXT, H_DRW_BT );

	      // sprintf ( buf, "%s", EV_NS(string_farm->get_entry (S_STRING_TITLEY1)) );
	      // HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
	      //  floorplan[nn].x,
	      //  floorplan[nn].y-20,
	      //  buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_LR );
	      // sprintf ( buf, "%s", EV_NS(string_farm->get_entry (S_STRING_TITLEY2)) );
	      // HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
	      //  floorplan[nn].x,
	      //  floorplan[nn].y-20,
	      //  buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_LR );

#ifdef COLORIZED
	      // temp == draw keypoint lines
	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_RES01) );
	      for ( ii=0; ii<KX_END; ii++ )
	        XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+x_keypoints[ii],
			   floorplan[nn].y+0,
			   floorplan[nn].x+x_keypoints[ii],
			   floorplan[nn].y+floorplan[nn].height );

	      for ( ii=0; ii<KY_END; ii++ )
	        XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4),
			   floorplan[nn].x+0,
			   floorplan[nn].y+y_keypoints[ii],
			   floorplan[nn].x+floorplan[nn].width,
			   floorplan[nn].y+y_keypoints[ii] );
#endif

	      ////
	      //// X TICs
	      ////
	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_4), gcm->get_color(GCM_C_FORE) );
	      // target lines
	      int step = plotpixmap.get_pel(); // the size of 1 step
	      int halfstep = step/2;           // the size of half a step
	      int num_steps = 10;   // how many steps
	      if ( model )
		{
		  // num_steps = model->num_dim0();
		  num_steps = get_vis_rows()-1;
		}
	      int third = num_steps/3;

	      int small_set = False; // do test to see if we put in all labels or just 4 ...

	      if (step < 11 ) // a simp compare to pel vs known font width?
		small_set = True;

	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // min line
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(0*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_PLOT]-8,
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(0*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_XLABEL] );
	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // 1/3 line
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(third*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_PLOT]-8,
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(third*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_XLABEL]);

	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // 2/3rd line
			 floorplan[nn].x+x_keypoints[KX_PLOT]+((num_steps-third)*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_PLOT]-8,
			 floorplan[nn].x+x_keypoints[KX_PLOT]+((num_steps-third)*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_XLABEL]);

	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // max line
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(num_steps*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_PLOT]-8,
			 floorplan[nn].x+x_keypoints[KX_PLOT]+(num_steps*step)+halfstep,
			 floorplan[nn].y+y_keypoints[KY_XLABEL]);

	      if ( small_set )
		{
		  sprintf ( buf, "%s", EV_NS( model->str_dim0(0)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_PLOT]+(0*step)+halfstep-3,
			       floorplan[nn].y+y_keypoints[KY_XLABEL],
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_TB );
		  sprintf ( buf, "%s", EV_NS( model->str_dim0(third)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_PLOT]+(third*step)+halfstep-3,
			       floorplan[nn].y+y_keypoints[KY_XLABEL],
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_TB );
		  sprintf ( buf, "%s", EV_NS( model->str_dim0(num_steps-third)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_PLOT]+((num_steps-third)*step)+halfstep-3,
			       floorplan[nn].y+y_keypoints[KY_XLABEL],
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_TB );
		  sprintf ( buf, "%s", EV_NS( model->str_dim0(num_steps)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_PLOT]+(num_steps*step)+halfstep-3,
			       floorplan[nn].y+y_keypoints[KY_XLABEL],
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_TB );
		}

	      for ( third=0; third<= num_steps; third++ )
		{
		  if (!small_set )
		    {
		      sprintf ( buf, "%s", EV_NS(model->str_dim0(third)));
		      HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
				   floorplan[nn].x+x_keypoints[KX_PLOT]+(third*step)+halfstep-3,
				   floorplan[nn].y+y_keypoints[KY_XLABEL],
				   buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, H_DRW_TB );
		    }

		  //if fail count mode
		  // always put in the full counts ?
		}


	      ////
	      //// Y TICs
	      ////
	      step = plotpixmap.get_pel(); // the size of 1 step
	      halfstep = step/2;           // the size of half a step
	      num_steps = 10;   // how many steps
	      if ( model )
		{
		  //num_steps = model->num_dim1();
		  num_steps = get_vis_cols()-1;
		}
	      third = num_steps/3;

	      if (step < 10 ) small_set = True;
	      else  small_set = False; // do test to see if we put in all labels or just 4 ...

	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), //min line
			 floorplan[nn].x+x_keypoints[KX_YTIC],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(0*step)+halfstep,
			 floorplan[nn].x+x_keypoints[KX_YTIC2],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(0*step)+halfstep );
	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // 1/3 line
			 floorplan[nn].x+x_keypoints[KX_YTIC],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep,
			 floorplan[nn].x+x_keypoints[KX_YTIC2],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep );
	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // 2/3 line
			 floorplan[nn].x+x_keypoints[KX_YTIC],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+((num_steps-third)*step)+halfstep,
			 floorplan[nn].x+x_keypoints[KX_YTIC2],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+((num_steps-third)*step)+halfstep );
	      XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_4), // max line
			 floorplan[nn].x+x_keypoints[KX_YTIC],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(num_steps*step)+halfstep,
			 floorplan[nn].x+x_keypoints[KX_YTIC2],
			 floorplan[nn].y+y_keypoints[KY_PLOT]+(num_steps*step)+halfstep);

	      if ( model->plot_type() == TAG_LINE_FCM ) // draw fcs
		{
		  if ( model->strlen_label(AREA_FCF) > 0 )
		    HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
				 floorplan[nn].y+y_keypoints[KY_PLOT]-step-halfstep,
				 (const char*)"Fail Count", gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );

		  if ( model->strlen_label(AREA_FCL) > 0 )
		    HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
				 floorplan[nn].y+y_keypoints[KY_PLOT]-step-halfstep,
				 (const char*)"Fail Count", gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		}

	      if (small_set)
		{
		  sprintf ( buf, "%s", EV_NS(model->str_dim1(0)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_YLABEL],
			       floorplan[nn].y+y_keypoints[KY_PLOT]+(0*step)+ halfstep-13,
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		  sprintf ( buf, "%s", EV_NS( model->str_dim1(third)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_YLABEL],
			       floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep-13,
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		  sprintf ( buf, "%s", EV_NS( model->str_dim1(num_steps-third)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_YLABEL],
			       floorplan[nn].y+y_keypoints[KY_PLOT]+((num_steps-third)*step)+halfstep-13,
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		  sprintf ( buf, "%s", EV_NS( model->str_dim1(num_steps)));
		  HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
			       floorplan[nn].x+x_keypoints[KX_YLABEL],
			       floorplan[nn].y+y_keypoints[KY_PLOT]+(num_steps*step)+halfstep-13,
			       buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );


		  if (  model->plot_type() == TAG_LINE_FCM ) // draw fcs
		    {
		      if (model->str_fcf(0) )
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(0*step)+ halfstep-13,
				      model->str_fcf(0), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcf( third ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep-13,
				     model->str_fcf(third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcf( num_steps-third ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
				     floorplan[nn].y+y_keypoints[KY_PLOT]+((num_steps-third)*step)+halfstep-13,
				     model->str_fcf(num_steps-third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcf( num_steps ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(num_steps*step)+halfstep-13,
				     model->str_fcf(num_steps), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );


		      if ( model->str_fcl(0) )
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(0*step)+ halfstep-13,
				     model->str_fcl(0), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcl( third ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep-13,
				     model->str_fcl(third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcl( num_steps-third ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
				     floorplan[nn].y+y_keypoints[KY_PLOT]+((num_steps-third)*step)+halfstep-13,
				     model->str_fcl(num_steps-third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		      if ( model->str_fcl( num_steps ))
			HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
				     floorplan[nn].y+y_keypoints[KY_PLOT]+(num_steps*step)+halfstep-13,
				     model->str_fcl(num_steps), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
		    }

		}

	      for ( third=0; third<= num_steps; third++ )
		{
		  if ( !small_set)
		    {
		      sprintf ( buf, "%s", EV_NS(model->str_dim1(third)));
		      HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4),
				   floorplan[nn].x+x_keypoints[KX_YLABEL],
				   floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep-13,
				   buf, gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );

		      if ( model->plot_type() == TAG_LINE_FCM ) // draw fcs
			{
			  if ( model->str_fcf(third) )
			    HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_Y2LABEL],
					 floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+ halfstep-13,
					 model->str_fcf(third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
			  if ( model->str_fcl( third ))
			    HDrawString (dpy, win, (GC)gcm->get_GC(GCM_4), floorplan[nn].x+x_keypoints[KX_EPLOT]+8,
					 floorplan[nn].y+y_keypoints[KY_PLOT]+(third*step)+halfstep-13,
					 model->str_fcl(third), gcm->get_color(GCM_C_FORE), SMLR_TEXT, 0.0 );
			}
		    }
		}


	      ////
	      //// actual plot
	      ////
 	      if ( plotpixmap.pixmap() != None )
		{
		  // setup clipping rect
		  XRectangle Rc[1]; // affix the clipping rectangle to the current plotting area.
		  Rc[0].x = floorplan[nn].x+x_keypoints[KX_PLOT];
		  Rc[0].y = floorplan[nn].y+y_keypoints[KY_PLOT];
		  Rc[0].width = x_keypoints[KX_EPLOT]-x_keypoints[KX_PLOT];
		  Rc[0].height = y_keypoints[KY_XTIC] - y_keypoints[KY_PLOT];
		  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(3), 0, 0, Rc, 1, Unsorted );

		  XCopyArea( dpy,                     // display
			     plotpixmap.pixmap(),     // src
			     win,                     // dest
			     (GC)gcm->get_GC(GCM_3),  //gc
			     scr_x,                   // src_x
			     scr_y,                   // src_y
			     Rc[0].width,             // width
			     Rc[0].height,            // height
			     Rc[0].x ,                // dest_x
			     Rc[0].y );               // dest_y

		  Rc[0].x = 0;
		  Rc[0].y = 0;
		  Rc[0].width = 32000;
		  Rc[0].height =32000;
		  XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(3), 0, 0, Rc, 1, Unsorted );

		}

	      XSetForeground ( dpy, (GC)gcm->get_GC(GCM_5),gcm->get_color (2) );

	      if ( model->dim0_orig() > -1 ) // show selected axis step
		{
		  XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_5), // GCM_4selected dim0 line
			     floorplan[nn].x+x_keypoints[KX_PLOT]+(  model->dim0_orig()*step)+halfstep,
			     floorplan[nn].y+y_keypoints[KY_PLOT]-8,
			     floorplan[nn].x+x_keypoints[KX_PLOT]+( model->dim0_orig()*step)+halfstep,
			     floorplan[nn].y+y_keypoints[KY_XLABEL]);
		}
 	      if (  model->dim1_orig() > -1 ) // show selected axis step
		{
		  XDrawLine( dpy, win, (GC)gcm->get_GC(GCM_5), // max dim1 line
			     floorplan[nn].x+x_keypoints[KX_YTIC],
			     floorplan[nn].y+y_keypoints[KY_PLOT]+( model->dim1_orig()*step)+halfstep,
			     floorplan[nn].x+x_keypoints[KX_YTIC2], // floorplan[nn].x+floorplan[nn].width-1,
			     floorplan[nn].y+y_keypoints[KY_PLOT]+( model->dim1_orig()*step)+halfstep);
		}

	    }
	}

      if ( blaster_pixmap != None) // double buffer if we can
	XCopyArea( dpy,                // display
		   blaster_pixmap,     // src
		   XtWindow(iwidget),  // dest
		   (GC)gcm->get_GC(GCM_3), //gc
		   0,  0,              // src
		   width,  height,     // extents
		   0, 0 );             // dest
    }
}



void shmooze::window_resize ( int wnu, int hnu )
{
  if ( wnu == pw && hnu == ph ) return; // no change
  pw = wnu;
  ph = hnu;

  if ( buffer == 1 )  // double buffer enabled
    {
      int depth = 0;
      XtVaGetValues ( iwidget, XtNdepth, &depth, NULL );
      if (blaster_pixmap != None )
	{
	  XFreePixmap( XtDisplay(iwidget), blaster_pixmap );
	  blaster_pixmap = None;
	}
      if ( XtWindow(iwidget) > 0 )
	{
	  blaster_pixmap = XCreatePixmap( XtDisplay(iwidget), XtWindow(iwidget), pw, ph, depth );
	  XSetForeground ( XtDisplay(iwidget), (GC)gcm->get_GC(GCM_3), gcm->get_color(GCM_C_BACK) );
	  XFillRectangle( XtDisplay(iwidget), blaster_pixmap, (GC)gcm->get_GC(GCM_3), 0, 0, pw, ph );
	}
    }

  if ( model ) // remake display
    {
      int rows = model->num_dim0();
      int cols = model->num_dim1();
      int real_pel = new_floorplan ( cols, rows );
      if ( real_pel > 0 )
	{
	  plotpixmap.set_lines ( get_line_display());
	  plotpixmap.set_pel ( real_pel );
	  plotpixmap.render_data ( model );
	}
    }
  // else fprintf ( stderr, "shmooze::window_resize() model == NULL\n" );

  fix_sbs ();
  RedrawAll();
}

#define DRAG_TOL 8 // how many pixels to move to decide were doing a drag operation
#define DRAG_DISARMED  -1
#define DRAG_ARMED      0
#define DRAG_INPROGRESS 1

// this function will draw an xor box relative to the anchor point 2-5-03 VG
void draw_funky_box ( Window win, int anchorx, int anchory, int movex, int movey )
{
  XRectangle Rc[1];
  //   Rc[0].x = Rc[0].y = 0; Rc[0].width = Rc[0].height = 32000; // allow drawing everywhere
  //   XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );

  Rc[0].x = anchorx;
  if ( movex < anchorx ) Rc[0].x = movex;  // find the lowest value for origin of X rectangle
  Rc[0].y = anchory;
  if ( movey < anchory ) Rc[0].y = movey;// find the lowest value for origin of X rectangle
  Rc[0].width = abs (movex - anchorx);  // find abs sizes
  Rc[0].height = abs (movey - anchory);
  XFillRectangles( gcm->get_display(), win, (GC)gcm->get_GC(5), Rc, 1 ); // do it.
}

void shmooze::x_events ( Widget dav, XtPointer xframe, XEvent *event )   // x event handler
{
  static int done_expose = 0;
  static int an_x = 0, an_y = 0, la_x = 0, la_y = 0, dragon = 0; // for drag ops
  shmooze *frame = (shmooze*)xframe;
  switch ( event->type )
    {
    case Expose :
      do  // to compress the expose events in the queue
        {
	  if ( done_expose == 0 )
	    {
 	      done_expose = 1;
	    }
        }
      while ( XCheckWindowEvent( XtDisplay(dav), XtWindow(dav), ExposureMask, event) );
      frame->RedrawAll();
      break;
    case ConfigureNotify : // happend when the window is resized
      //  frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height, True );
      frame->window_resize ( event->xconfigure.width, event->xconfigure.height );
      frame->fix_sbs();
      break;
    case ButtonPress :
      if ( event->xbutton.button == 1 )
	{
	  if ( frame->mouse_in_plot ( event->xbutton.x, event->xbutton.y ) )
	    {
	      frame->select_point ( event->xbutton.x, event->xbutton.y );
	    }
	}
      if ( event->xbutton.button == 2 )
	{
	  if ( frame->mouse_in_plot ( event->xbutton.x, event->xbutton.y ) )
	    {
	      an_x = event->xbutton.x;  // cache anchor point, etc
	      an_y = event->xbutton.y;
	      la_x = event->xbutton.x;
	      la_y = event->xbutton.y;
	      dragon = DRAG_ARMED; // armed for action on drag...
	    }
	  else
	    dragon = DRAG_DISARMED; // disarm drag feature on unmodified M1 click.
	}
      if ( event->xbutton.button == 3 )
	{
	  //  frame->click_at ( event->xbutton.x, event->xbutton.y );
	  // frame->load_object();
	}
      break;
    case ButtonRelease :
      if ( event->xbutton.button == 2 )
	{
	  if ( dragon == DRAG_INPROGRESS ) // a drag operation was in progress, stop it
	    {
	      draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y ); // undraw last
	      an_x = 0;
	      an_y= 0;
	      la_x= 0;
	      la_y= 0; // reset all values
	      dragon = DRAG_DISARMED;
	    }
	}
      break;

    case MotionNotify:

      if ( event->xmotion.state & Button2Mask )  // see if we got the right button
	{
	  if ( dragon == DRAG_ARMED ) // check to see if we move more than tolerence
	    {
	      if ( abs ( an_x - event->xmotion.x ) > DRAG_TOL || abs ( an_y - event->xmotion.y ) > DRAG_TOL )
		{
		  dragon = DRAG_INPROGRESS; // we triggered it!
		  draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
		  draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, event->xmotion.y );
		  la_x = event->xmotion.x;
		  la_y = event->xmotion.y;
		}
	    }
	  else if (dragon == DRAG_INPROGRESS )  // were in a drag situation, update it
	    {
	      if ( la_x != event->xmotion.x || la_y != event->xmotion.y ) // do it on deltas.
		{
		  draw_funky_box ( XtWindow(dav), an_x, an_y, la_x, la_y );
		  draw_funky_box ( XtWindow(dav), an_x, an_y, event->xmotion.x, event->xmotion.y );
		  la_x = event->xmotion.x;
		  la_y = event->xmotion.y;
		}
	    }
	}
      break;

    case KeyPress :
      {
        KeySym keysym; // key;
	// XComposeStatus cstatus;
	int len, ii;
	char xkey[21];

	len = XLookupString( (XKeyEvent *)event, xkey, sizeof(xkey) - 1, &keysym, NULL );
	if ( len > 0 ) /* process printable chars */
	  {
	    for (ii = 0; ii < len; ii++) /* process normal ( accii printable ) keys */
              {
		if ( xkey[ii] == '+' || xkey[ii] == '=')
		  {
		    frame->inc_bigger();
		    frame->load_object();
		    frame->RedrawAll();
		  }
		else if ( xkey[ii] == '-' || xkey[ii] == '_' )
		  {
		    frame->dec_bigger();
		    frame->load_object();
		    frame->RedrawAll();
		  }
		else if ( xkey[ii] == 'r' ||  xkey[ii] == 'q' ||  xkey[ii] == '0' )
		  {
		    frame->reset_bigger();
		    frame->load_object();
 		    frame->RedrawAll();
		  }
		else if ( xkey[ii] == 'o' ||  xkey[ii] == 'O'  ) //original
		  {
		    originalButton_callback(NULL,NULL,NULL);
		  }
		else if ( xkey[ii] == 'd' ||  xkey[ii] == 'D'  ) //dimensions
		  {
		    temp_execute_callback(NULL,NULL,NULL);
		  }
		else if ( xkey[ii] == 'x' ||  xkey[ii] == 'X'  ) //x-axis
		  {
		    xaxisButton_callback(NULL,NULL,NULL);
		  }
		else if ( xkey[ii] == 'y' ||  xkey[ii] == 'Y'  ) //y-axis
		  {
		    yaxisButton_callback(NULL,NULL,NULL);
		  }
		else if ( xkey[ii] == 'g' ||  xkey[ii] == 'G'  ) //grid
		  {
		    gridButton_callback (NULL,NULL,NULL);
		  }
 	      }
	  }
	else /* process raw key codes */
	  {
	    switch (keysym)
	      {
	      case XK_Left:
	      case XK_Right:
	      case XK_Up:
	      case XK_Down:
	      case XK_F29: case XK_Prior:
	      case XK_F35: case XK_Next:
	      case XK_F27: case XK_Home:
	      case XK_Begin:
	      case XK_F33: case XK_End:
	      case XK_F11:  fprintf (stderr, "Leave the keyboard alone.\n" ); break;
	      case XK_Select: fprintf (stderr, "no action for XK_Select\n" ); break;
	      case XK_Print: fprintf (stderr, "no action for XK_Print\n" ); break;
	      case XK_Execute: fprintf (stderr, "no action for XK_Execute\n" ); break;
	      case XK_Insert: fprintf (stderr, "no action for XK_Insert\n" ); break;
	      case XK_Undo: fprintf (stderr, "no action for XK_Undo\n" ); break;
	      case XK_Redo: fprintf (stderr, "no action for XK_Redo\n" ); break;
	      case XK_Menu: fprintf (stderr, "no action for XK_Menu\n" ); break;
	      case XK_Find: fprintf (stderr, "no action for XK_Find\n" ); break;
	      case XK_Cancel: fprintf (stderr, "no action for XK_Cancel\n" ); break;
	      case XK_Help: fprintf (stderr, "no action for XK_Help\n" ); break;
	      case XK_Break: fprintf (stderr, "no action for XK_Break\n" ); break;
	      default :  fprintf (stderr, "no action for Keysym %s 0x%X\n",
				  XKeysymToString(keysym), (unsigned int)keysym ); // 32_to_64_porting
	      break;
	      }
	  }
      }
    break;

    case KeyRelease  :
      {
      }
    break;
    }
}

void shmooze::set_start_x ( int value ) // tell the shmoo about scrolling
{
  scr_x = value;
}

void shmooze::set_start_y ( int value ) // tell the shmoo about scrolling
{
  scr_y = value;
}

void shmooze::scroll_vert( Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  shmooze *sfx = (shmooze*)xptb;
  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
    case XmCR_DRAG:
      sfx->set_start_x ( call->value );
      ///setup_2d_labels(); // 10-15-95 VG in axis_extraction.cxx
      sfx->RedrawAll();
      break;
    default :
      break;
    }
}

void shmooze::scroll_horiz( Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
  shmooze *sfx = (shmooze*)xptb;
  switch ( call->reason )
    {
    case XmCR_VALUE_CHANGED:
    case XmCR_DRAG:
      sfx->set_start_y( call->value );
      ///setup_2d_labels(); // 10-15-95 VG in axis_extraction.cxx
      sfx->RedrawAll();
      break;
    default :
      break;
    }
}


void shmooze::load_object()
{
//   fprintf ( stderr, "shmooze::load_object()\n" );
  scr_x = 0; // reset scroll positions
  scr_y = 0;
  if (get_sb2())
    EVM_position_scrollbar ( get_sb2(), 0, False );
  if (get_sb1())
    EVM_position_scrollbar ( get_sb1(), 0, False );

  if ( model )
    {
      XRectangle Rc[1]; // affix the clipping rectangle to the current plotting area.
      Rc[0].x= 0;
      Rc[0].y = 0;
      Rc[0].width = 32000;
      Rc[0].height = 32000;
      XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(3), 0, 0, Rc, 1, Unsorted );
      XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(4), 0, 0, Rc, 1, Unsorted );
      XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );

      // reset_bigger();

      int rows = model->num_dim0();
      int cols = model->num_dim1();
      int real_pel = new_floorplan ( cols, rows );
      if (real_pel)
	{
	  plotpixmap.set_lines ( get_line_display());
	  plotpixmap.set_pel ( real_pel );
	  plotpixmap.render_data ( model );
	}
    }
  // else fprintf ( stderr, "shmooze::load_object(), model == NULL\n" );

  fix_sbs ();
  RedrawAll();
  // load_plot_phased();
}


// did we click in the plot ??
int shmooze::mouse_in_plot ( int x1, int y1 )
{
  if ( get_can_plot() == False ) return False; // give them the bad news...

  if ( x1 >= floorplan[S_PLOT].x + x_keypoints[KX_PLOT]          // left bounds
       && x1 < floorplan[S_PLOT].x + floorplan[S_PLOT].width - 8  // right bounds
       && y1 >= floorplan[S_PLOT].y + y_keypoints[KY_PLOT]        // upper bounds
       && y1 <  floorplan[S_PLOT].y +  y_keypoints[KY_XTIC]  )  // lower bounds
    {
      XRectangle Rc[1]; // affix the clipping rectangle to the current plotting area.
      Rc[0].x = floorplan[S_PLOT].x + x_keypoints[KX_PLOT];
      Rc[0].y = floorplan[S_PLOT].y + y_keypoints[KY_PLOT];
      Rc[0].width = x_keypoints[KX_EPLOT] - x_keypoints[KX_PLOT];
      Rc[0].height = y_keypoints[KY_XTIC] - y_keypoints[KY_PLOT];
      XSetClipRectangles( gcm->get_display(), (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted );
      return True;
    }
  return False;
}

int shmooze::select_point ( int x1, int y1 )  // get real data point in plot
{
  if ( get_can_plot() == False ) return -1; // give them the bad news...

  // subtract off plot floorplan offset, keypoint offset in floorplan
  int x2 = x1 - floorplan[S_PLOT].x - x_keypoints[KX_PLOT];
  int y2 = y1 - floorplan[S_PLOT].y - y_keypoints[KY_PLOT];

  char select_msg[8192], select_value[4096];
  double select_point = TR_NO_FLOAT;

  // add in any scroll offsets - or should they be subtracted...
  x2 += scr_x;
  y2 += scr_y;

  // pel-itize it
  x2 = plotpixmap.row_v2r(x2);
  y2 = plotpixmap.col_v2r(y2);
  plotpixmap.set_current ( x2, y2 );

  int x3=-1, y3=-1; // fix the coords for orientation

  if ( model->dim0_orient() == P_ORIGIN_MIN_MAX ) x3=x2; // fix for orientation
  else x3 = ( get_vis_rows()-1) - x2;

  if ( model->dim1_orient() == P_ORIGIN_MIN_MAX ) y3=y2;
  else y3 = (get_vis_cols()-1) - y2;

  // model->update_global_select ( x3, y3 ); // utility function 10-8-95 VG
  model->global_selected.SetCoord( model->dim0(), x3 );
  model->global_selected.SetCoord( model->dim1(), y3 );

  build_footer_string();  // 10-18-95 VG

  boolean paramCheck = just_get_param_check();
  select_point = just_get_the_point_value();   // in enVisionInit.cxx  10-7-95 VG
  if ( paramCheck )
    {
      snprintf ( select_value, sizeof(select_value), "%s", model->get_pen() ? EV_NS(NOTEST_STR) : EV_NS(PARAM_STR) );
    }
  else if ( model->plot_type() == TAG_LINE_BOOL )  // 7-14-94 VG
    {
      snprintf ( select_value, sizeof(select_value), "%s", EV_NS(( select_point == 0.0 ) ? FAIL_STR : PASS_STR ));
    }
  else if (  model->plot_type() == TAG_LINE_FCM )
    {
      //       double double_max = (double)ZoneMaximum;
      //// fake reading of real plot object and just read our cache...

      if (model)
	select_point = model->get_fcm ( x2,y2, 0 );

      //// fake reading of real plot object and just read our cache...

      if ( select_point == TR_NO_INT ) snprintf ( select_value, sizeof(select_value), "%s", NOTEST_STR );
      else if ( select_point == NO_PARAM_INT ) snprintf ( select_value, sizeof(select_value), "%s", PARAM_STR );
      else if ( select_point == NO_RANGE_INT  ) snprintf ( select_value, sizeof(select_value), "%s", NORANGE_STR );
      else if ( select_point == INT_MAX ) snprintf ( select_value, sizeof(select_value), "%s", PASS_STR );
      else snprintf ( select_value, sizeof(select_value), "%d", int(select_point) );
    }
  else // TAG_LINE_DOUBLE
    {
      snprintf ( select_value, sizeof(select_value), "%s%s", EV_NS(feng ( select_point )), EV_NS(model->get_unit_string() ));
    }

  snprintf ( select_msg, sizeof(select_msg), "Selected data point %d,%d = %s", x2, y2, EV_NS(select_value ));
  if (idashboard)
    idashboard->SetMessage ( select_msg );

  RedrawAll(); // to update the footer

    // xor draw offending location
  draw_funky_box ( XtWindow(iwidget),
		   plotpixmap.row_r2v(x2) + (floorplan[S_PLOT].x+ x_keypoints[KX_PLOT]) - scr_x,
		   plotpixmap.col_r2v(y2) + (floorplan[S_PLOT].y+ y_keypoints[KY_PLOT]) - scr_y,
		   plotpixmap.row_r2v(x2) + (floorplan[S_PLOT].x+ x_keypoints[KX_PLOT]) + plotpixmap.get_pel() - scr_x,
		   plotpixmap.col_r2v(y2) + (floorplan[S_PLOT].y+ y_keypoints[KY_PLOT]) + plotpixmap.get_pel() - scr_y );
  return 0;
}


///#define FLOOPLAN 1

// figure out whats what and make some rectangles....
// note pw and ph are the assumed window dimensions
int shmooze::new_floorplan ( int col_steps, int row_steps )
{
#ifdef FLOOPLAN
  fprintf ( stderr, "shmooze::new_floorplan (%d,%d) for window sized %d,%d\n", col_steps, row_steps, pw,ph );
#endif

  if ( model == NULL )
    {
      set_can_plot(False);
      return 0;
    }
  if ( col_steps == 0 && row_steps )
    {
      set_can_plot(False);
      return 0;
    }

  int toffset = 0;
  int voffset = 0;
  int wpel = 0;       // largest width pel size
  int hpel = 0;       // largest height pel size
  int mpel = 1;       // maximum "square" pel size
  int raw_plotw = 0;  // initial plot size estimates
  int raw_ploth = 0;  // may be used if plot dimensions exceed available space

  // figure out widths first...
  int atitle = 20;     // (vertial) y axis title
  int labelw = model->longest_label(AREA_DIM1);  //   6 * 10; // room for 10ish characters
  int labelh = model->longest_label(AREA_DIM0);  //   6 * 10; // room for 10ish characters
  int label2 = 0; //8 * 10; // not present
  int tics = 8;        // tics next to plot
  int plot = 0;        // plot width, dont know yet, need to experiment
  int legend = 60;     // for histogrammed plots
  int totalw = 0;
  int totalh = 0;
  int fudgew1 = 0;
  int fudgew2 = 0;
  int fudgeh1 = 0;   // do calculations for the height now
  int fudgeh2 = 0;   // ( and redo the width calcs too )
  int ptitle = 20;
  int pmargin = 0;
  int footer = 30;

  if ( model->plot_type() == TAG_LINE_FCM )
    {
      label2 = model->longest_label(AREA_FCF); // 60; // make room for fail counts
    }

  if ( get_title_display() == S_TITLE_TOP ) // top titles
    {
      floorplan[S_TITLE].x = 0;
      floorplan[S_TITLE].y = 0;
      floorplan[S_TITLE].width = pw;
      floorplan[S_TITLE].height= 40; // room for 2 strings...
    }
  else if ( get_title_display() == S_TITLE_BOTTOM ) // bottom titles
    {
      floorplan[S_TITLE].x = 0;
      floorplan[S_TITLE].y = ph-40;
      floorplan[S_TITLE].width = pw;
      floorplan[S_TITLE].height = 40; // room for 2 strings...
    }
  else if ( get_title_display() == S_TITLE_OFF ) // no titles
    {
      floorplan[S_TITLE].x = 0;
      floorplan[S_TITLE].y = 0;
      floorplan[S_TITLE].width = 0;
      floorplan[S_TITLE].height= 0;
    }

  if ( get_variance_display() == S_VARIANCE_BOTTOM ) // bottom - new traditional
    {
      if ( get_title_display() == S_TITLE_BOTTOM ) toffset = 40; // title on bottom too
      floorplan[S_VARIANCE].x=0;
      floorplan[S_VARIANCE].y=ph-toffset-40;
      floorplan[S_VARIANCE].width=pw;
      floorplan[S_VARIANCE].height=40; // room for 2 strings...
    }
  else if ( get_variance_display() == S_VARIANCE_TOP ) // top - old traditional
    {
      if ( get_title_display() == S_TITLE_TOP ) toffset = 40;
      floorplan[S_VARIANCE].x=0;
      floorplan[S_VARIANCE].y=toffset;
      floorplan[S_VARIANCE].width=pw;
      floorplan[S_VARIANCE].height=40; // room for 2 strings...
    }
    else if ( get_variance_display() == S_VARIANCE_OFF ) // off
    {
      floorplan[S_VARIANCE].x=0;
      floorplan[S_VARIANCE].y=0;
      floorplan[S_VARIANCE].width=0;
      floorplan[S_VARIANCE].height=0;
    }

  if ( get_title_display() == S_TITLE_TOP ) toffset = 41;
  else toffset = 0;
  if ( get_variance_display() == S_VARIANCE_TOP ) voffset = 41;
  else voffset = 0;

  if ( get_legend_display() == S_LEGEND_LEFT )
    {
      floorplan[S_LEGEND].x=0;
      floorplan[S_LEGEND].y=toffset+voffset;
      floorplan[S_LEGEND].width=100;
      floorplan[S_LEGEND].height= ph - (floorplan[S_TITLE].height + floorplan[S_VARIANCE].height);
    }
  else if ( get_legend_display() == S_LEGEND_RIGHT )
    {
      floorplan[S_LEGEND].x=pw-100;
      floorplan[S_LEGEND].y=toffset+voffset;
      floorplan[S_LEGEND].width=100;
      floorplan[S_LEGEND].height= ph - (floorplan[S_TITLE].height + floorplan[S_VARIANCE].height);
    }
  else if ( get_legend_display() == S_LEGEND_OFF )
    {
      floorplan[S_LEGEND].x=0;
      floorplan[S_LEGEND].y=0;
      floorplan[S_LEGEND].width=0;
      floorplan[S_LEGEND].height=0;
    }

  // now we know the remaining area is for the plot.
  if (floorplan[S_LEGEND].x == 0) // legend is on left side
    floorplan[S_PLOT].x = floorplan[S_LEGEND].width;
  else floorplan[S_PLOT].x = 0; // legend is on right side or not shown
  floorplan[S_PLOT].y = toffset+voffset;
  floorplan[S_PLOT].width = pw - floorplan[S_LEGEND].width;
  floorplan[S_PLOT].height= ph - (floorplan[S_TITLE].height + floorplan[S_VARIANCE].height);

  // figure out what size the plot can be
  raw_plotw = floorplan[S_PLOT].width - (atitle+labelw+(label2*2)+(tics*3));
  raw_ploth = floorplan[S_PLOT].height - (labelh+atitle+tics+tics);

  if ( col_steps > 0 && row_steps > 0 ) // we have actual data...
    { // find out initial plot width, based on: square pels,
      //  minimum size == 1 amount of room for labels and stuff
#ifdef FLOOPLAN
      fprintf ( stderr, "raw plot area =w %d/%d/%d/%d, h %d/%d/%d/%d\n",
		pw, floorplan[S_PLOT].width,  raw_plotw, (atitle+labelw+(label2*2)+(tics*3)),
		ph, floorplan[S_PLOT].height, raw_ploth, (labelh+atitle+tics+tics) );
#endif
      if ( col_steps > raw_plotw || row_steps > raw_ploth ) // MUST SCROLL
	{
	  mpel = 1;
#ifdef FLOOPLAN
	  fprintf ( stderr, "raw plot area = w %d>%d %c or h %d>%d %c, we have to scroll.\n",
		    col_steps,raw_plotw,
		    col_steps>raw_plotw? 'y' : 'n',
		    row_steps,raw_ploth,
		    row_steps>raw_ploth?'y' : 'n' );
#endif
	}
      else
	{
	  double sizer = (double)raw_plotw;
	   if ( raw_ploth < raw_plotw )// if (raw_ploth >  raw_plotw )
	    sizer = (double)raw_ploth;
	  double divr = (double)row_steps;
	  if (col_steps>row_steps )
	    divr=(double)col_steps;

	  mpel =(int)(sizer/divr);
	  if ( mpel == 0 ) mpel = 1; // fix divisions
#ifdef FLOOPLAN
	      fprintf ( stderr, "did %d : w %d <= %d, h %d <= %d\n",
		mpel, raw_plotw, col_steps * mpel, raw_ploth, row_steps * mpel );
#endif
	}
    }
#ifdef FLOOPLAN
  fprintf ( stderr, "plot size = w %d, h %d\n", col_steps * mpel, row_steps * mpel );
#endif

  //
  // bigger implementation
  //
  mpel += bigger;

  // and do a low cap... may have to move it up to 2.
  if ( mpel < 1 ) mpel = 1;

  set_can_plot(True);

  // totalw and totalw are reversed at this point...

  if ( mpel == 1 ) // use original settings
    {
      totalh = raw_ploth;
      totalw = raw_plotw;
      if ( raw_ploth > col_steps ) vis_cols = col_steps;
        else vis_cols = totalh;
      if (raw_plotw > row_steps ) vis_rows = row_steps;
        else vis_rows = totalw;
    }
  else
    {
      plot = col_steps * mpel; // plot width, integer version
      if ( plot > raw_ploth )  // ack! wont fit! need to do something
	{  // technically, this should only happen in 1:1 situations
#ifdef FLOOPLAN
	  fprintf ( stderr, "forced ploth from %d to %d, swatting drawing\n", plot, raw_ploth );
#endif
	  totalh = raw_ploth;
	  set_can_plot(False);
	}
      else totalh = plot;
      vis_rows = row_steps;

      plot = row_steps * mpel; // plot height, integer version
      if ( plot > raw_plotw )  // ack! wont fit! need to do something
	{  // technically, this should only happen in 1:1 situations
#ifdef FLOOPLAN
	  fprintf ( stderr, "forced plotw from %d to %d, swatting drawing\n", plot, raw_plotw );
#endif
	  totalw = raw_plotw;
	  set_can_plot (False);
	}
      else totalw = plot;
      vis_cols = col_steps;
    }
#ifdef FLOOPLAN
  fprintf ( stderr, "real plot size = w %d, h %d, visr %d, visc %d mpel %d\n", totalw, totalh, vis_rows, vis_cols, mpel );
#endif


  if ( ( totalw > (col_steps * mpel)) && (totalh > (row_steps * mpel)))
    {
       set_can_plot(False);

#ifdef FLOOPLAN
       fprintf ( stderr, "swatting drawing...\n"  );
#endif
    }


  // compute S_PLOT relative keypoints.
  x_keypoints[KX_YTITLE]  = tics;
  x_keypoints[KX_YLABEL]  = x_keypoints[KX_YTITLE] + atitle;
  x_keypoints[KX_Y2LABEL] = x_keypoints[KX_YLABEL] + labelw;
  x_keypoints[KX_YTIC]    = x_keypoints[KX_Y2LABEL] + label2;
  x_keypoints[KX_PLOT]    = x_keypoints[KX_YTIC] + tics;
  x_keypoints[KX_EPLOT]   = x_keypoints[KX_PLOT] + totalw;
  x_keypoints[KX_YTIC2]    = x_keypoints[KX_EPLOT] + tics;
  x_keypoints[KX_Y2LABEL2] = x_keypoints[KX_YTIC2] + label2;

  y_keypoints[KY_PLOT]    = tics;
  y_keypoints[KY_XTIC]    = y_keypoints[KY_PLOT] + totalh;
  y_keypoints[KY_XLABEL]  = y_keypoints[KY_XTIC] + tics;
  y_keypoints[KY_XTITLE]  = y_keypoints[KY_XLABEL] + labelh;

  // readjust real if necessary
  if ( floorplan[S_PLOT].width > x_keypoints[KX_Y2LABEL2] )
    floorplan[S_PLOT].width = x_keypoints[KX_Y2LABEL2];
  if ( floorplan[S_PLOT].height > y_keypoints[KY_XTITLE] + atitle )
    floorplan[S_PLOT].height = y_keypoints[KY_XTITLE] + atitle;

  // fix the origin too, genius.
  int orx = 0;
  if (floorplan[S_LEGEND].x == 0) // legend is on left side
    orx = floorplan[S_LEGEND].width;
  else floorplan[S_PLOT].x = 0; // legend is on right side or not shown
  int ory = toffset+voffset;

  int origw = pw - floorplan[S_LEGEND].width;
  int origh = ph - (floorplan[S_TITLE].height + floorplan[S_VARIANCE].height);

  floorplan[S_PLOT].x = orx + (origw - floorplan[S_PLOT].width) / 2;
  floorplan[S_PLOT].y = ory + (origh - floorplan[S_PLOT].height) / 2;

#ifdef FLOOPLAN
  fprintf ( stderr, "x_keypoints " );
  for ( fudgew1=0; fudgew1<KX_END; fudgew1++ )
    fprintf ( stderr, "%d, ", x_keypoints[fudgew1] );
  fprintf ( stderr, "pw=%d\n",pw );
  fprintf ( stderr, "y_keypoints ");
  for ( fudgeh1=0; fudgeh1<KY_END; fudgeh1++ )
    fprintf ( stderr, "%d, ",  y_keypoints[fudgeh1] );
  fprintf ( stderr, "ph=%d\n",ph);
#endif

  return mpel;
}


void shmooze::inc_bigger() // the user controlled "bigger" interface.
{
  bigger++;
  if ( bigger > 20 ) // cap it
    bigger = 20;
}
void shmooze::dec_bigger()
{
  bigger--;
  if ( bigger < -20 ) // cap it
    bigger = -20;
}
void shmooze::reset_bigger() { bigger = 0; }

void shmooze::updateView()   //redraw cached infromation
{
  // redraw with information from model....
  if ( model ) // remake display
    {
      int rows = model->num_dim0();
      int cols = model->num_dim1();

      // is plotpixmap already setup?

      int real_pel = new_floorplan ( cols, rows );
      if ( real_pel > 0 )
	{
	  plotpixmap.set_lines ( get_line_display());
	  plotpixmap.set_pel ( real_pel );
	  plotpixmap.render_data ( model );
	}
    }
  RedrawAll();
}



