#ifndef WAV_INCLUDED
#define WAV_INCLUDED
/*
 *  Copyright (c) Tektronix 1985 - 1990
 *  Copyright (c) 1991 Credence Systems Corp.
 *
 *  one dimension/typed version for MST library
 *  CUBIC  structure added v1.1
 *  MATRIX structure added v1.2
 */

/*
 * This file contains the definitions of the waveform data structures used
 * throughout the system.
 *
 * The last part of this file contains the #defines and data structures
 * needed for waveform marker support.
 */

/*
 * input binary data types for df_to_wf()
 */

#include <stdint.h>

#define    W_UNDEF        0
#define    W_SHORT        1
#define    W_LONG         2
#define    W_FLOAT        3
#define    W_DOUBLE       4

/*
 * Cubic definition.  a,b,c, and d are coefficients of a third
 * degree polynomial used for interpolating waveforms
 */

struct cubic {
     double a;
     double b;
     double c;
     double d;
};

typedef struct cubic   CUBIC;

/*
 * Waveform data array flag
 * if the w_flags field has the WF_ARR bit set then the array can be deleted
 * by the waveform utilities
 */

#define WF_ARR 1

/*
 * Waveform description block definition
 */

struct waveform {
    int     w_asize;        /* total number of elements in array    */
    int     w_type;         /* waveform data type RREAL, CREAL, POLAR */
    int     w_flags;        /* waveform status flags */
    void    *w_aptr;        /* pointer to array */
    char    *w_name;         /* waveform name */
    char    *w_xunits;       /* X axis units */
    char    *w_yunits;       /* Y axis units */
    char    *w_phunits;      /* phase units */
    double  w_xscale;        /* X axis scale (sample interval) */
    double  w_xoffset;       /* X axis offset  (in sample intervals) */
    struct  waveform *w_prev;/* ptr to previous header definition    */
    int     w_subcnt;        /* number of subsequent wf's that point    */
                             /* to this as the previous */
};

/******************************************************************************
 *
 * Macros for getting waveform header information
 *
 *    where:
 *        x is a pointer to a WAVEFORM.
 *
 * wave_size(x)      expands to the total number of array elements associated
 *            with waveform x;
 *            use it as an int 
 *
 * point_size(x)     expands to the number of bytes in the data element;
 *            use it as an int 
 *
 * arr_ptr(x)        expands to the pointer to the array associated with
 *            waveform x;
 *            use it as a void*
 *
 * wave_scale(x)    expands to the sampling interval of waveform x
 *            use it as a double
 *
 * wave_offset(x)   expands to the time offset of waveform x
 *            use it as a double
 *
 * wave_name(x)       expands to the pointer to the name string
 *            of waveform x;
 *            use it as a char pointer
 *
 * x_units(x)       expands to the pointer to the X axis units string
 *            of waveform x;
 *            use it as a char pointer
 *
 * y_units(x)       expands to the pointer to the Y axis units string
 *            of waveform x;
 *            use it as a char pointer
 *
 * phase_units(x)   expands to the pointer to the phase units string
 *            of waveform x;
 *            use it as a char pointer
 *
 * wave_flags(x)     expands to the w_flags field of waveform x;
 *
 * wave_type(x)     expands to the point data type of waveform x;
 *
 * wave_prev(x)      expands to the pointer to the previous waveform
 *            description block structure;
 *            use it as a WAVEFORM pointer
 *
 * wave_subcnt(x)    expands to the number of subsequent waveforms which
 *            point to this waveform as the previous waveform;
 *
 *****************************************************************************/

#define wave_size(x)    (x)->w_asize

#define point_size(x)   (((x)->w_type == RRECT || (x)->w_type == RLONG) ? 1 : 2)

#define arr_ptr(x)      ((x)->w_aptr)

#define wave_scale(x)   ((x)->w_xscale)

#define wave_offset(x)  ((x)->w_xoffset)

#define wave_name(x)      ((x)->w_name)

#define x_units(x)      ((x)->w_xunits)

#define y_units(x)      ((x)->w_yunits)

#define phase_units(x)  ((x)->w_phunits)

#define wave_type(x)    (x)->w_type

#define wave_flags(x)    (x)->w_flags

#define wave_prev(x)    (x)->w_prev

#define wave_subcnt(x)  (x)->w_subcnt

/** Data array access macros **/

/*****************************************************************************
 *
 * _getnum -- fetches a number from a double array and returns its equivalent
 *	in double form.
 *
 * inputs:
 *    arr    -- the pointer to array in which the number resides
 *    comp   -- the component (e.g. MAG or PHASE) to access
 *    index  -- the index in doubles for location of number in array
 *
 * returns:
 *    returns the number in double form
 *
 ****************************************************************************/

#define _getnum(arr,comp,index) (((double *) (arr))[((comp) == VALUE ? \
	(index) : ((index) << 1)) + ((comp) & 1)])

/****************************************************************************
 *
 * _putnum -- place num in the comp component of array arr at location index.
 *
 * inputs:
 *    arr    -- the pointer to array in which to store the number
 *    comp   -- the componenrt (e.g. MAG or PHASE) to access
 *    index  -- the index in doubles of the number in the array
 *    num    -- the number to be converted and stored
 *
 * returns:
 *    nothing
 *
 **************************************************************************/

#define _putnum(arr,comp,index,num)  (((double *) (arr))[((comp) == VALUE ? \
	(index) : ((index) << 1)) + ((comp) & 1)]) = (num)

/*****************************************************************************
 *
 * _getnumLong -- fetches a number from a double array and returns its
 *	equivalent in int  form.
 *
 * inputs:
 *    arr  -- the pointer to array in which the number resides
 *    idx  -- the index in int s for location of number in array
 *
 * returns:
 *    returns the number in int  form
 *
 ****************************************************************************/

#define _getnumLong(arr,idx) (((int  *) (arr)) [idx])

/****************************************************************************
 *
 * _putnumLong -- place num in the VALUE component of array arr at location
 *	idx.
 *
 * inputs:
 *    arr  -- the pointer to array in which to store the number
 *    idx  -- the index in int s of the number in the array
 *    num  -- the number to be converted and stored
 *
 * returns:
 *    nothing
 *
 **************************************************************************/

#define _putnumLong(arr,idx,num)  (((int  *) (arr)) [idx] = (num))

/*****************************************************************************
 *
 * _getdbl -- fetches a number from a double array and returns its equivalent
 *	in double form.  This macro is used only with temporary arrays.
 *
 * inputs:
 *    arr    -- the pointer to array in which the number resides
 *    comp   -- the componenrt (e.g. MAG or PHASE) to access
 *    index  -- the index in doubles for location of number in array
 *
 * returns:
 *    returns the number in double form
 *
 ****************************************************************************/

#define _getdbl(arr, index) (arr)[(index)]

/****************************************************************************
 *
 * _putdbl -- place num in the comp component of array arr at location index.
 *	This macro is used only with temporary arrays.
 *
 * inputs:
 *    arr    -- the pointer to array in which to store the number
 *    index  -- the index in doubles of the number in the array
 *    num    -- the number to be converted and stored
 *
 * returns:
 *    nothing
 *
 **************************************************************************/

#define _putdbl(arr, index, num)  (arr)[(index)] = (num)

/*
 * Matrix description block definition
 */

struct matrix {
    int     m_rows;         /* number of rows in array    */
    int     m_cols;         /* number of cols in array    */
    int     m_type;         /* matrix data type RREAL, CREAL, POLAR */
    int     m_flags;
    double  *m_aptr;        /* pointer to array */
};

typedef    struct matrix    MATRIX;

/******************************************************************************
 *
 * Macros for getting matrix header information
 *
 *    where:
 *        x is a pointer to a MATRIX.
 *
 * mat_rows(x)      expands to the total number of rows associated
 *            with matrix x;
 *            use it as an int 
 *
 * mat_cols(x)      expands to the total number of columns associated
 *            with matrix x;
 *            use it as an int 
 *
 * mat_size(x)     expands to the total number of elements
 *            use it as an int 
 *
 * mat_ptr(x)        expands to the pointer to the array associated with
 *            matrix x;
 *            use it as a double*
 *
 * mat_type(x)     expands to the element data type of matrix x;
 *
 * mat_flags(x)     expands to the flags of matrix x;
 *
 *****************************************************************************/

#define mat_rows(x)    (x)->m_rows

#define mat_cols(x)    (x)->m_cols

#define mat_size(x)   ((x)->m_rows * (x)->m_cols)

#define mat_ptr(x)      (x)->m_aptr

#define mat_type(x)    (x)->m_type

#define mat_flags(x)    (x)->m_flags

/** Data array access macros **/

/*****************************************************************************
 *
 * gmatnum -- fetches a number from a double array and
 *    returns its equivalent in double form
 *
 * inputs:
 *    x      -- pointer to the matrix in which the number resides
 *    comp   --  the component (e.g. MAG or PHASE) to access
 *    row    -- row for location of number in array
 *    col    -- column for location of number in array
 *
 * returns:
 *    returns the number in double form
 *
 ****************************************************************************/

#define _gmatnum(x, comp, row, col) ( ((x)->m_aptr)[(row) * ((x)->m_type==RRECT?1:2) * (x)->m_cols\
				    + ((comp)==VALUE?(col):((col)*2)) + ((comp)&1)])

/****************************************************************************
 *
 * pmatnum -- place num in the comp component of array arr at location index.
 *
 * inputs:
 *    x      -- the pointer to matrix in which to store the number
 *    comp   -- the component (e.g. MAG or PHASE) to access
 *    row    -- row of the number in the array
 *    col    -- column of number in the array
 *    num    -- the number to be converted and stored
 *
 * returns:
 *    nothing
 *
 **************************************************************************/

#define _pmatnum(x, comp, row, col, num)  ( ((x)->m_aptr)[(row) * ((x)->m_type==RRECT?1:2) * (x)->m_cols \
					  + ((comp)==VALUE?(col):((col)*2)) + ((comp)&1)]) = (num)

/*-----------------------------------------------------------------------------
 * The following #defines and data structure are needed for waveform marker
 * support.
 *-----------------------------------------------------------------------------
 */

/*
 * Marker data node types:
 */
#define MK_TEXT_DATA	1
#define MK_INT_DATA	2
#define MK_DBL_DATA	3

typedef union
  {
  double   mk_dbl;
  int      mk_int;
  char   * mk_text;
  } mk_data;

typedef struct mk_data_node
  {
  int                   type;
  mk_data               data;
  struct mk_data_node * next;
  char                * label;
  } mk_data_node;

typedef struct mk_node
  {
  double           xCoord;
  double           yCoord;
  struct mk_node * prev;
  struct mk_node * next;
  mk_data_node   * data;
  char           * label;
  int type;
  } mk_node;

typedef struct mk_list
  {
  mk_node  * root;
  mk_node  * curr;
  char    ** type;
  int        maxSize;
  int        currSize;
  } mk_list;

typedef struct mk_data_def
  {
  mk_data   data;
  char    * label;
  int       type;
  } mk_data_def;

#endif
