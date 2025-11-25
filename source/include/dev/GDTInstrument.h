/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @cond ENVISION -- This prevents these objects from getting into the doxygen manual.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALL_GDT_PROPERTIES -1
#define ALL_GDT_PINIDS -1

// class definitions
class EVD_GDTInstrument;
class EVD_GDTPinId;
class EVD_GDTProperty;
class EVD_GDTPropertyData;
class EVD_GDTEnumeration;
class EVD_GDTOperation;
class EVD_GDTLink;
class EVD_GDTGraphicTag;

// Table cell attribute bit fields
#define GDT_TCELL_SIGN0     0x0001 ///< sign bit for int - dont use
#define GDT_TCELL_HEADER    0x0002 ///< this cell will appear as a header 
#define GDT_TCELL_READONLY  0x0004 ///< this cell will be grayed and non-editable
#define GDT_TCELL_EMPTY     0x0008 ///< this cell is intentionally empty.
#define GDT_TCELL_ISVALUE   0x0010 ///< to indicate when merged in the GUI to convert the string to a value to determine the range.
#define GDT_TCELL_APPLY     0x0020 ///< to indicate user changed cell data, this will also flag the property as applied.
#define GDT_TCELL_DIRTY     0x0040 ///< for internal use
#define GDT_TCELL_ENUMA     0x0080 ///< 16 enumeration indexes 
#define GDT_TCELL_ENUMB     0x0100
#define GDT_TCELL_ENUMC     0x0200
#define GDT_TCELL_ENUMD     0x0400
#define GDT_TCELL_FGA       0x0800 ///< 16 enumeration indexes  
#define GDT_TCELL_FGB       0x1000  
#define GDT_TCELL_FGC       0x2000
#define GDT_TCELL_FGD       0x4000
#define GDT_TCELL_BGA       0x8000 ///< 16 enumeration indexes  
#define GDT_TCELL_BGB      0x10000  
#define GDT_TCELL_BGC      0x20000 
#define GDT_TCELL_BGD      0x40000 
#define GDT_TCELL_SIGN1    0x80000 ///< other end spare - do not use

// define enums
#define GDTC_ENUMNONE  0
#define GDTC_ENUM0     GDT_TCELL_ENUMA 
#define GDTC_ENUM1     GDT_TCELL_ENUMB
#define GDTC_ENUM2     ( GDT_TCELL_ENUMB | GDT_TCELL_ENUMA )
#define GDTC_ENUM3     GDT_TCELL_ENUMC
#define GDTC_ENUM4     ( GDT_TCELL_ENUMC | GDT_TCELL_ENUMA )
#define GDTC_ENUM5     ( GDT_TCELL_ENUMC | GDT_TCELL_ENUMB )
#define GDTC_ENUM6     ( GDT_TCELL_ENUMC | GDT_TCELL_ENUMB | GDT_TCELL_ENUMA )
#define GDTC_ENUM7     GDT_TCELL_ENUMD
#define GDTC_ENUM8     ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMA ) 
#define GDTC_ENUM9     ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMB )
#define GDTC_ENUM10    ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMB | GDT_TCELL_ENUMA ) 
#define GDTC_ENUM11    ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMC )
#define GDTC_ENUM12    ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMC | GDT_TCELL_ENUMA )
#define GDTC_ENUM13    ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMC | GDT_TCELL_ENUMB )
#define GDTC_ENUM14    ( GDT_TCELL_ENUMD | GDT_TCELL_ENUMC | GDT_TCELL_ENUMB | GDT_TCELL_ENUMA )
// define foreground colors
#define GDTC_FG0  0
#define GDTC_FG1  GDT_TCELL_FGA 
#define GDTC_FG2  GDT_TCELL_FGB
#define GDTC_FG3  ( GDT_TCELL_FGB | GDT_TCELL_FGA )
#define GDTC_FG4  GDT_TCELL_FGC
#define GDTC_FG5  ( GDT_TCELL_FGC | GDT_TCELL_FGA )
#define GDTC_FG6  ( GDT_TCELL_FGC | GDT_TCELL_FGB )
#define GDTC_FG7  ( GDT_TCELL_FGC | GDT_TCELL_FGB | GDT_TCELL_FGA )
#define GDTC_FG8  GDT_TCELL_FGD
#define GDTC_FG9  ( GDT_TCELL_FGD | GDT_TCELL_FGA ) 
#define GDTC_FG10 ( GDT_TCELL_FGD | GDT_TCELL_FGB )
#define GDTC_FG11 ( GDT_TCELL_FGD | GDT_TCELL_FGB | GDT_TCELL_FGA ) 
#define GDTC_FG12 ( GDT_TCELL_FGD | GDT_TCELL_FGC )
#define GDTC_FG13 ( GDT_TCELL_FGD | GDT_TCELL_FGC | GDT_TCELL_FGA )
#define GDTC_FG14 ( GDT_TCELL_FGD | GDT_TCELL_FGC | GDT_TCELL_FGB )
#define GDTC_FG15 ( GDT_TCELL_FGD | GDT_TCELL_FGC | GDT_TCELL_FGB | GDT_TCELL_FGA )
// define background colors
#define GDTC_BG0  0
#define GDTC_BG1  GDT_TCELL_BGA 
#define GDTC_BG2  GDT_TCELL_BGB
#define GDTC_BG3  ( GDT_TCELL_BGB | GDT_TCELL_BGA )
#define GDTC_BG4  GDT_TCELL_BGC
#define GDTC_BG5  ( GDT_TCELL_BGC | GDT_TCELL_BGA )
#define GDTC_BG6  ( GDT_TCELL_BGC | GDT_TCELL_BGB )
#define GDTC_BG7  ( GDT_TCELL_BGC | GDT_TCELL_BGB | GDT_TCELL_BGA )
#define GDTC_BG8  GDT_TCELL_BGD
#define GDTC_BG9  ( GDT_TCELL_BGD | GDT_TCELL_BGA )
#define GDTC_BG10 ( GDT_TCELL_BGD | GDT_TCELL_BGB )
#define GDTC_BG11 ( GDT_TCELL_BGD | GDT_TCELL_BGB | GDT_TCELL_BGA )
#define GDTC_BG12 ( GDT_TCELL_BGD | GDT_TCELL_BGC )
#define GDTC_BG13 ( GDT_TCELL_BGD | GDT_TCELL_BGC | GDT_TCELL_BGA )
#define GDTC_BG14 ( GDT_TCELL_BGD | GDT_TCELL_BGC | GDT_TCELL_BGB )
#define GDTC_BG15 ( GDT_TCELL_BGD | GDT_TCELL_BGC | GDT_TCELL_BGB | GDT_TCELL_BGA )


/** @enum GDT_PROPERTY_TYPE Data types of property */
enum GDT_PROPERTY_TYPE
{
  GDT_PROPERTY_TYPE_NULL = 0,   ///< no data for this type
  GDT_PROPERTY_TYPE_BOOLEAN,    ///< boolean data, (char)
  GDT_PROPERTY_TYPE_CHAR,       ///< char data
  GDT_PROPERTY_TYPE_UCHAR,      ///< unsigned char data
  GDT_PROPERTY_TYPE_SHORT,      ///< short data
  GDT_PROPERTY_TYPE_USHORT,     ///< unsigned short data
  GDT_PROPERTY_TYPE_INT,        ///< integer data
  GDT_PROPERTY_TYPE_UINT,       ///< unsigned data
  GDT_PROPERTY_TYPE_FLOAT,      ///< float data
  GDT_PROPERTY_TYPE_DOUBLE,     ///< double data
  GDT_PROPERTY_TYPE_ENUM,       ///< enumeration data, only enumeration strings are handled.
  GDT_PROPERTY_TYPE_STRING,     ///< string data
  GDT_PROPERTY_TYPE_TABLE       ///< table data  
};

/** @enum GDT_COLORS Enumeration of legal colors for graphic tags */
enum GDT_COLORS 
{ 
  GDT_BLACK, 
  GDT_BEIGE, 
  GDT_YELLOW, 
  GDT_RED, 
  GDT_GREEN, 
  GDT_BLUE 
};

const char* GDTPropertyTypeName( GDT_PROPERTY_TYPE );

/** @enum GDT_BUFFER_TYPE Enumeration to identify data string buffers */ 
enum GDT_BUFFER_TYPE
{
  GDT_BUFFER_PROPERTY,  ///< Property storage area (local)
  GDT_BUFFER_APPLY,     ///< User Apply storage area (remote)
  GDT_BUFFER_STORED     ///< Stored State storage area (remote)
};


enum EVD_GDT_TYPE
{
  EVD_GDT_FIRST_INSTRUMENT = 0, 
  GDT_TM_SYS_GPIB          =1,                   /*- sys_gpib     -*/
  GDT_TM_USER_GPIB         =2,                   /*- gpib         -*/
  GDT_TM_PACEMAKER         =3,                   /*- pm           -*/

  GDT_TM_SYNC_PANEL        =5,                   /*- sync         -*/
  GDT_SBA                  =6,                   /* SBA placeholder */
  GDT_SSBA                 =7,                   /* SSBA placeholder */
  GDT_TM_CBITS             =8,                   /*- cbits        -*/

  GDT_TM_TH_MATRIX         =10,                  /*- th_matrix    -*/ /* multiple TM */
  GDT_TM_TH_MATRIX_01      =11,                  /*- th_matrix_01 -*/
  GDT_TM_TH_MATRIX_02      =12,                  /*- th_matrix_02 -*/
  GDT_TM_TH_MATRIX_03      =13,                  /*- th_matrix_03 -*/
  GDT_TM_TH_MATRIX_04      =14,                  /*- th_matrix_04 -*/
  GDT_TM_TH_MATRIX_05      =15,                  /*- th_matrix_05 -*/
  GDT_TM_TH_MATRIX_06      =16,                  /*- th_matrix_06 -*/
  GDT_TM_TH_MATRIX_07      =17,                  /*- th_matrix_07 -*/
  GDT_TM_TH_MATRIX_08      =18,                  /*- th_matrix_08 -*/
  GDT_TM_TH_MATRIX_09      =19,                  /*- th_matrix_09 -*/
  GDT_TM_TH_MATRIX_10      =20,                  /*- th_matrix_10 -*/
  GDT_TM_TH_MATRIX_11      =21,                  /*- th_matrix_11 -*/
  GDT_TM_TH_MATRIX_12      =22,                  /*- th_matrix_12 -*/
  GDT_TM_TH_MATRIX_13      =23,                  /*- th_matrix_13 -*/
  GDT_TM_TH_MATRIX_14      =24,                  /*- th_matrix_14 -*/
  GDT_TM_TH_MATRIX_15      =25,                  /*- th_matrix_15 -*/
  GDT_TM_TH_MATRIX_16      =26,                  /*- th_matrix_16 -*/
  GDT_TM_LASER             =27,                  /*- laser        -*/
  GDT_TM_TMUX              =28,                  /*- tmux         -*/
  GDT_TM_AWS               =29,                  /*- aws          -*/
  GDT_TM_SMS_DIST          =30,                  /*- sms_dist     -*/
  GDT_TM_MCLK              =31,                  /*- mclk         -*/
  GDT_TM_AWS_2K            =32,                  /*- aws2000      -*/
  GDT_TM_EXTM_01           =33,                  /*- extm_01      -*/
  GDT_TM_EXTM_02           =34,                  /*- extm_02      -*/ /* awg uses dsp driver shared with dig */
  GDT_TM_EXTM_03           =35,                  /*- extm_03      -*/
  GDT_TM_EXTM_04           =36,                  /*- extm_04      -*/
  GDT_TESTER               =37,                  /*- extm_05 cx tester -*/
  GDT_TM_EXTM_06           =38,                  /*- extm_06      -*/
  GDT_TM_EXTM_07           =39,                  /*- extm_07      -*/ /* dighs hi-speed digitizer) */
  GDT_TM_EXTM_08           =40,                  /*- awghs        -*/
  GDT_TM_EXTM_09           =41,                  /*- hvvi         -*/
  GDT_TM_EXTM_10           =42,                  /*- fcs          -*/
  GDT_TM_EXTM_11           =43,                  /*- vx_gto       -*/
  GDT_TM_EXTM_12           =44,                  /*- dctm         -*/
  GDT_DIGITAL              =45,                  /*- digital      -*/
  GDT_TM_EXTM_14           =46,                  /*- dighr  digitizer      -*/
  GDT_TM_EXTM_15           =47,                  /*- awghr        -*/
  GDT_TM_EXTM_16           =48,                  /*- hss          -*/
  GDT_TM_EXTM_17           =49,                  /*- extm_op1     -*/
  GDT_TM_EXTM_18           =50,                  /*- dpro         -*/
  GDT_TM_EXTM_19           =51,                  /*- fx1          -*/
  GDT_TM_EXTM_20           =52,                  /*- sia          -*/
  GDT_TM_EXTM_21           =53,                  /*- qtmu         -*/
  GDT_TM_EXTM_22           =54,                  /*- pp           -*/
  GDT_TM_EXTM_23           =55,                  /*- ps           -*/
  GDT_TM_EXTM_24           =56,                  /*- gto_m        -*/
  GDT_TM_EXTM_25           =57,                  /*- hcovi        -*/
  GDT_TM_EXTM_26           =58,                  /*- dighsb  digitizer     -*/
  GDT_TM_EXTM_27           =59,                  /*- awghsb       -*/
  GDT_TM_EXTM_28           =60,                  /*- src          -*/
  GDT_TM_EXTM_29           =61,                  /*- msr          -*/
  GDT_TM_EXTM_30           =62,                  /*- fx1_tmu      -*/
  GDT_TM_EXTM_31           =63,                  /*- qfvi       -*/
  GDT_TM_CBITS_MS          =64,                  /*- cbit multisite - for cbit compatiblity driver    -*/
  GDT_TM_EXTM_33           =65,                  /*- hsio TX      -*/
  GDT_TM_EXTM_34           =66,                  /*- hsio RX      -*/
  GDT_TM_EXTM_35           =67,                  /*- available    -*/
  GDT_TM_EXTM_36           =68,                  /*- available    -*/
  GDT_TM_EXTM_37           =69,                  /*- available    -*/
  GDT_TM_EXTM_38           =70,                  /*- available    -*/
  GDT_TM_EXTM_39           =71,                  /*- available    -*/
  GDT_TM_EXTM_40           =72,                  /*- available    -*/
  GDT_TM_EXTM_41           =73,                  /*- available    -*/
  GDT_TM_EXTM_42           =74,                  /*- available    -*/
  GDT_TM_EXTM_43           =75,                  /*- available    -*/
  GDT_TM_EXTM_44           =76,                  /*- available    -*/
  GDT_TM_EXTM_45           =77,                  /*- available    -*/
  GDT_TM_EXTM_46           =78,                  /*- available    -*/
  GDT_TM_EXTM_47           =79,                  /*- available    -*/
  GDT_TM_EXTM_48           =80,                  /*- available    -*/
  GDT_TM_EXTM_49           =81,                  /*- available    -*/
  GDT_TM_EXTM_50           =82,                  /*- available    -*/
  GDT_TM_EXTM_51           =83,                  /*- available    -*/
  GDT_TM_EXTM_52           =84,                  /*- available    -*/
  GDT_TM_EXTM_53           =85,                  /*- available    -*/
  GDT_TM_EXTM_54           =86,                  /*- available    -*/
  GDT_TM_EXTM_55           =87,                  /*- available    -*/
  GDT_TM_EXTM_56           =88,                  /*- available    -*/
  GDT_TM_EXTM_57           =89,                  /*- available    -*/
  GDT_TM_EXTM_58           =90,                  /*- available    -*/
  GDT_TM_EXTM_59           =91,                  /*- available    -*/
  GDT_TM_EXTM_60           =92,                  /*- available    -*/
  GDT_TM_EXTM_61           =93,                  /*- available    -*/
  GDT_TM_EXTM_62           =94,                  /*- available    -*/
  GDT_TM_EXTM_63           =95,                  /*- available    -*/
  GDT_DIG                  =96,                  /*- dig uses dsp driver shared with awg    -*/
  GDT_VI16_TYPE            =97,                  /* synthetic, cohabitates with OVI */
  GDT_DIGITAL_HS           =98,
  GDT_DIGITAL_HV           =99,
  GDT_DIGITAL_FX2          =100,
  EVD_GDT_LAST_INSTRUMENT = 101, 
  EVD_GDT_NONE,         // has no GDT 
  EVD_GDT_EXAMPLE,        // sample instrument
  EVD_GDT_EXAMPLE1          // another sample instrument
};

/** @enum PROPERTY_STATE_FLAG  used to communicate with the user interface */
enum PROPERTY_STATE_FLAGS
{
  PROPERTY_STATE_NONE             = 0x0, ///< Has no state
  PROPERTY_STATE_EDITABLE         = 0x1, ///< property can be edited by the user
  PROPERTY_STATE_VALID            = 0x2, ///< property value is valid/good 
  PROPERTY_STATE_CHECKED          = 0x4, ///< property value needs to be checked by GDT
  PROPERTY_STATE_ALWAYS_READ_ONLY = 0x8  ///< property value is always read only
};

/// Dirty flags - indicates the reason property changed 

/** @enum GDT_DIRTY_FLAGS is used to describe GDTInstrument change sources */
enum GDT_DIRTY_FLAGS
{
  GDT_DIRTY_NONE      = 0x0,   ///< Data is up to date.
  GDT_DIRTY_APPLY     = 0x1,   ///< Property data has been changed by an apply operation
  GDT_DIRTY_GET       = 0x2,   ///< Property data updated from driver, hardware sources
  GDT_DIRTY_CHECK     = 0x4,   ///< Property check function is in progress
  GDT_DIRTY_STRUCTURE = 0x8,   ///< The number of properties has changed.
  GDT_DIRTY_PINS      = 0x10,  ///< The number of pins changed
  GDT_DIRTY_ENUM      = 0x20,  ///< Composition of an property enumeration has changed
  GDT_DIRTY_PROPERTY  = 0x40,  ///< Data in a property has changed.
  GDT_DIRTY_OPERATION = 0x80,  ///< An operation has changed data
  GDT_DIRTY_LINK      = 0x100, ///< A Link has changed data
  GDT_DIRTY_GRAPHIC   = 0x200, ///< a block diagram attribute changed
  GDT_DIRTY_ERROR     = 0x400  ///< an error string has been posted
};


/** @enum PROPERTY_DIRTY_FLAGS is used for Property data change reasons */
enum PROPERTY_DIRTY_FLAGS
{
  PROPERTY_DIRTY_NONE     = 0x0, ///< Data is up to date.
  PROPERTY_DIRTY_APPLY    = 0x1, ///< Property data has been changed by an apply operation
  PROPERTY_DIRTY_GET      = 0x2, ///< Property data updated from driver, hardware sources
  PROPERTY_DIRTY_CHECK    = 0x4  ///< Check Property function
};


/** @enum ENUMERATION_DIRTY_FLAGS  to detect Enumeration composition changes */
enum ENUMERATION_DIRTY_FLAGS
{
  ENUMERATION_DIRTY_NONE   = 0x0, ///< Data is up to date.
  ENUMERATION_DIRTY_CHANGE = 0x1  ///< Enumeration has changed num or name of elements 
};


/**
@class pointer_lite 
pointer_lite is a single file version of pointer_base

This is the base class for an array of pointers to "things". To make it really
useful, it has to be derived, so that a specific type "thing" can be created and
destroyed by the array. This class will contain the "thing" independent services.
It is similar to the stl vector, though not as elegant. 
@note On a positive note, it wont throw exceptions for empty array indexes.
*/
class pointer_lite  // utility dynamic array class
{
 private:
  int last_used;        ///< index of the last non-NULL index
  int number_valid;     ///< number of non-NULL entries
  virtual int grow_array ( int needed_size );  ///< request array resize, all internal statistics are not updated
 protected : 
  void **void_ptr;      ///< array of pointers
  int void_ptr_length;  ///< length of pointer array
  int grow_by;          ///< resize increment
  virtual void calculate_internals(); ///< gen last, and # valid
  virtual void swap_index ( int index1, int index2 );  ///< swap pointers
  virtual void clear_index ( int at_index );  ///< disappears "at_index" and doesnt
  // make any index adjustments. Old contents if not NULL are overwritten.
  virtual void remove_index ( int at_index );  /**< disappears "at_index" and adjusts
              all following entries up one index. */ 
  virtual void set_index ( int at_index, void* pointer = NULL );  /**< replaces 
           "at_index" with the passed pointer, old contents is overwritten (lost)
   It will resize the array only if at_index > length of the array. */
  virtual int contract_array();  /**< get rid of empties at the end of the array
           if possible, returns True if it succeeded. */
  virtual void compress_array();  /**< readjusts indexes so there are no NULLs. 
            will adjust #valid, last used variables, if necessary. */
  virtual int remove_duplicates(); /**< searches array for duplicate pointers
              and removes duplicates if any are found, returns True if it found
              any, then internal stats will be updated. */
  
 public :
  pointer_lite();  ///< constructor
  pointer_lite( int the_increment );  ///< constructor
  virtual ~pointer_lite();  ///< destructor
  virtual void set_grow_size ( int increment = 5 ); ///< sets grow_by sizing
  virtual int get_array_length() const;  ///< returns pointer array size
  virtual int get_last() const; ///< get last non-NULL pointer index
  virtual int get_grow_size() const; ///< returns grow_by 
  virtual int get_non_null() const; ///< returns number of non-null indexes
  virtual void invert_array();  ///< flips valid index smallest to largest.
  virtual int append_array ( pointer_lite *append_array = NULL );  /**< append 
          entire array at the end of the local array.  */
  virtual int merge_array ( pointer_lite *append_array, int start_index, 
          int end_index, int place_at );  ///< more options to merge two arrays
  virtual pointer_lite *sub_array ( int from_index, int to_index ); /**< returns a 
          subsection of the list, copies pointers values only. */
  virtual void *get_index ( int at_index ); /**< returns void pointer for "at_index"
     will not resize array, will return NULL is index outside of the array is
     entered. */
  virtual const void *get_index ( int at_index ) const; /**< returns void pointer for "at_index"
     will not resize array, will return NULL is index outside of the array is
     entered. */
  virtual void insert_index ( int at_index, void* pointer = NULL ); /**< inserts 
     pointer at index with the passed pointer moves following entries down 1
    It may resize the array, if necessary. */ 
  virtual void move_index ( int at_index, int to_index );  /**< takes "at_index" and
     it inserts it at "to_index", then the array is adjusted to fill holes.
     and pushes all entries down by 1. Will resize array if necessary.
     If the_duplicate is given, don't look for the same address in the array */
  virtual void append_tail( void* the_ptr = NULL, int the_duplicate = 0 );
     /**< search the first empty slot and place in that slot, otherwise append
     the tail.  If the_duplicate is given, don't look for same address in
     the array */
  virtual int  insert_at_empty( void* the_ptr = NULL, int the_duplicate = 0 );
     /**< replace the index with the_ptr given.  If the_duplicate is given, don't
     look for same address in the array.  However, if no duplicate, will
     return the found index and ignore the_index given. */
  virtual int  insert_at( int the_index, void* the_ptr = NULL, int the_duplicate = 0 );
     ///< returns the pointer at index and null out that pointer as well.
  virtual void* get_N_null_out_index( int the_index );
     /**< Move all item starting from the_from till the last item in the array,
     and put it in the head of the array.  Ex: Array of 5 items, and the
     from is 2.  Then item 2 is at 0, 3 at 1, 4 at 2, 0 will be at 3, and 1
     will be at 4 -- the from is the index of the array */
  virtual void move_to_head_of_array( int the_from );
  ///< null out the pointer in the index given
  virtual void null_out_index( int the_index );
  virtual int  find_index( const void* the_ptr = NULL ) const;
  virtual void** get_void_ptr( void ) const;
  virtual void DebugDump() const;  // view into internals
  virtual void do_sort ( int (*compar)(const void *, const void *, void*), void* sort ); // 7-10-02 VG
};

/** This template is identical with pointer_lite with one exception -- it will
 call a delete when destructed -- so a new must be called before adding
 Also, no duplicates is allowed in here. */
template<class T> class PointerLite
{
 public:
  /// For DUP_ALLOW, NO_DELETE is imply and can't change the type either.
  enum DelType 
    { 
      NO_DELETE = 0, 
      DELETE_PTR, 
      DELETE_ARY, 
      USING_FREE,
      DUP_ALLOW 
    };
  static const char* DelType_String( const DelType the_delete );
  PointerLite( DelType     the_delete    = DELETE_PTR,
     const char* the_class     = NULL,
     int         the_increment = 50 );
  PointerLite( const char* the_class, int the_increment = 50 );
  ~PointerLite( void );
  
  /** Because no duplication is allowed, before adding any pointer, the
      system will search the whole array for the same pointer address before
      adding.  However, the user can over-write the search is the user knows
      for sure there will be no duplicate pointer. */
  int add_pointer_address( T* the_ptr, bool the_unique = false );
  int insert_pointer_address( int the_index, T* the_ptr, bool the_unique = false );
  int addto_pointer_address( int the_index, T* the_ptr, bool the_unique = false );
  T* get_pointer_address( int the_index );
  T* operator[]( int the_index );
  const T* get_pointer_address( int the_index ) const;
  const T* operator[]( int the_index ) const;
  int locate_pointer_address( const T* the_ptr ) const;
  int remove_pointer_address( int the_index );
  int remove_pointer_address( const T* the_ptr );
  int remove_all_pointers( void );
  int nullout_pointer_address( int the_index );
  int nullout_pointer_address( const T* the_ptr );
  int nullout_all_pointers( void );
  void set_deltype( const DelType the_delete );
  DelType get_deltype( void ) const { return my_delete;}
  const char* deltype_str( void ) const;
  const char* get_class_name( void ) const;
  int  total_pointer_address( void ) const;  ///< total non-null pointers
  int  get_last( void ) const;
  void DebugDump( void ) const;
  const pointer_lite* ptr_keeper( void ) const;
  void pointer_sort ( int (*compar)(const void *, const void *, void*), void* sort );   // 7-10-02 VG
 private:
  int get_allocate_address( void ) const;   ///< get size of allocated array
  int validate_pointer_address( int the_index ) const; ///< check to see if the given index is NULL 
  void remove_index( int the_index ); ///< removes the given index
  void delete_pointer_address( T* the_killed ); ///<finds and removes the inputted pointer
  DelType       my_delete;
  const char*   my_class;     ///< the name of the class
  pointer_lite  my_keeper;    ///< just null out all the pointer.
}; // template class PointerLite



// class definitions
class EVD_GDTPinId; 
class EVD_GDTPinIdArray;
class data_holder;
class EVD_GDTEnumElement;
class EVD_GDTEnumeration; 
class EVD_GDTOperation;
class EVD_GDTLink;
class EVD_GDTGraphicTag;
class EVD_GDTProperty;
class EVD_GDTPropertyData;
class EVD_GDTInstrument;
class GdtTableCell;

/**
@class EVD_GDTPinId
   The pinid contains the enVision pinname, the pgid of the pin, the site number,
   and the adapterboard resource number. The provide information may be used
   directly or may need conversion to native instrument channels.
*/
class EVD_GDTPinId  /// a generic pin identifier
{
private:
  char *name;  ///< pin name
  int lookup1; ///< pgid
  int lookup2; ///< site 
  int lookup3; ///< adapterboard resource
  int lookup4; ///< hardware type index
public:
  EVD_GDTPinId (); ///< Constructor
  EVD_GDTPinId ( const char*, int, int, int, int ); ///< all elements constructor
  virtual ~EVD_GDTPinId();  ///< destructor
  EVD_GDTPinId & operator = (const EVD_GDTPinId &); ///< equals (copy) operator
  void set_ids( const char *, int, int, int, int ); ///< sets all values
  void set_name( const char* iname ); ///< sets pinid name
  int get_pgid() const; ///< returns pgid value
  int get_site() const ; ///< returns site value
  int get_resource() const ; ///< returns adapterboard resource value
  int get_hwtype() const ; ///< returns hardware type
  const char* get_name() const; ///< returns pin name
};

/**
EVD_GDTPinIdArray is an array of PinIds
*/
class EVD_GDTPinIdArray : pointer_lite
{
 private:
  EVD_GDTPinId *alloc_node ( const char*, int, int, int, int ); ///< allocator method
  void dealloc_node ( int ); ///< deallocator method
 public:
  EVD_GDTPinIdArray(); ///< constructor
  virtual ~EVD_GDTPinIdArray(); ///< destructor
  int get_num() const; ///< returns the number of pinids in the array
  void add_pin( const char*, int, int, int, int );  ///< adds all values of a pinid
  EVD_GDTPinId * get_pin(int); ///< returns a pin id object
  const EVD_GDTPinId *get_pin(int) const; ///< returns a const pin id object
};


/**
   @class data_holder
   data_holder is a "manual" template data container.
*/
class data_holder
{
 protected :
  union datau
  {
    char charv;
    unsigned char ucharv;
    short shortv;
    unsigned short ushortv;
    int intv;
    unsigned uintv;
    float floatv;
    double doublev;
    char* strv;
  };
  datau data;
  GDT_PROPERTY_TYPE type; ///< what type data it is
  
 public:
  data_holder();
  virtual ~data_holder();
  GDT_PROPERTY_TYPE get_type() { return type; } ///< returns type of data
  void set_type( GDT_PROPERTY_TYPE value ) { type = value; }///< sets the type of data
  data_holder( char nn ) { data.charv = nn; type = GDT_PROPERTY_TYPE_CHAR; } ///< constructor for CHAR
  data_holder( unsigned char nn ) { data.ucharv = nn; type = GDT_PROPERTY_TYPE_UCHAR; }///< constructor for UCHAR
  data_holder( short nn ) { data.shortv = nn; type = GDT_PROPERTY_TYPE_SHORT; }///< constructor for SHORT
  data_holder( unsigned short nn ) { data.ushortv = nn; type = GDT_PROPERTY_TYPE_USHORT; }///< constructor for USHORT
  data_holder( int nn ) { data.intv = nn;  type = GDT_PROPERTY_TYPE_INT; }///< constructor for INT
  data_holder( unsigned int nn ) { data.uintv = nn; type = GDT_PROPERTY_TYPE_UINT; }///< constructor for UINT
  data_holder( float nn ) { data.floatv = nn; type = GDT_PROPERTY_TYPE_FLOAT; }///< constructor for FLOAT
  data_holder( double nn ) { data.doublev = nn; type = GDT_PROPERTY_TYPE_DOUBLE; }///< constructor for DOUBLE
  data_holder( const char* nn ) { data.strv = strdup(nn); type = GDT_PROPERTY_TYPE_STRING; }///< constructor for STRING
  void set_boolean ( char nn ){ data.charv = nn; type = GDT_PROPERTY_TYPE_BOOLEAN; } ///< set BOOLEAN data
  void set_char ( char nn ){ data.charv = nn; type = GDT_PROPERTY_TYPE_CHAR; }///< set CHAR data
  void set_uchar ( unsigned char nn ) { data.ucharv = nn; type = GDT_PROPERTY_TYPE_UCHAR; }///< set UCHAR data
  void set_short ( short nn ){ data.shortv = nn; type = GDT_PROPERTY_TYPE_SHORT; }///< set SHORT data
  void set_ushort ( unsigned short nn ) { data.ushortv = nn; type = GDT_PROPERTY_TYPE_USHORT; }///< set USHORT data
  void set_int ( int nn ) { data.intv = nn; type = GDT_PROPERTY_TYPE_INT; }///< set INT data
  void set_uint ( unsigned int nn ) { data.uintv = nn; type = GDT_PROPERTY_TYPE_UINT; }///< set UINT data
  void set_float ( float nn ) { data.floatv = nn; type = GDT_PROPERTY_TYPE_FLOAT; }///< set FLOAT data
  void set_double ( double nn ) { data.doublev = nn; type = GDT_PROPERTY_TYPE_DOUBLE; }///< set DOUBLE data
  void set_str ( const char* nn );
  char get_boolean() const { return data.charv; }
  char get_char() const { return data.charv; }
  unsigned char get_uchar() const { return data.ucharv; }
  short get_short() const { return data.shortv; }
  unsigned short get_ushort() const { return data.ushortv; }
  int get_int() const { return data.intv; }
  unsigned int get_uint() const { return data.uintv; }
  float get_float() const  { return data.floatv; }
  double get_double() const  { return data.doublev; }
  const char* get_str() const { return data.strv; }
  void free_string();
};


/**
   @class EVD_GDTEnumElement
   An element in an enumeration which encodes the
   string name of the element and its value. The value
   is typed the same as the property data. In typical 
   cases the element values will be a simple integer,
   but it can be used for bit encoding or other 
   exotic formats.
*/
class EVD_GDTEnumElement 
{
 private:
  char *name; ///< name of the element
  data_holder data; ///< typed data for the element 
 public:
  EVD_GDTEnumElement(); ///< element constructor
  virtual ~EVD_GDTEnumElement(); ///< destructor
  void set_name ( const char* ); ///< sets the name of the element
  const char *get_name() const; // returns the name of the element
  GDT_PROPERTY_TYPE get_type();   ///< returns the type of the element value
  void set_int ( const char* str, int nn ); ///< sets a element type specific value and name

  int get_int() const; ///< returns an element type specific value
};

  
/**
   @class EVD_GDTEnumeration 
   enumeration class to use for a property. If a property type is 
   enumeration, It can contain an array of these objects, though
   the typical case will be a single enumeration object. The 
   object contains an expandable list of elements, each of which
   can have a name and a typed value. There are methods to initialze,
   clear and modify elements during use.
*/
class EVD_GDTEnumeration 
{
 private:
  char *name; ///< name of the enumeration
  ENUMERATION_DIRTY_FLAGS dirty; ///< change status of the enumeration
  PointerLite<EVD_GDTEnumElement> elements; ///< array of element objects.
 public:
  EVD_GDTEnumeration(); ///< enumeration constructor
  EVD_GDTEnumeration( const char *);  ///< enumeration constructor with name
  virtual ~EVD_GDTEnumeration(); ///< enumeration destructor
  void set_name ( const char* ); ///< sets the name of the enumeration
  const char *get_name() const; ///< returns the name of the enumeration
  EVD_GDTEnumElement *obtain_element ( int indx ); ///< returns always valid element
  const EVD_GDTEnumElement *read_element ( int indx ) const; ///< returns read-only element
  void set_status ( ENUMERATION_DIRTY_FLAGS );  ///< sets the enumeration dirty status value
  void clear_status(); ///< clears the enumeration dirty status. 
  void Zap(); ///< removes all the elements in the enumeration
  unsigned get_num() const; ///< returns the number of elements in the enumeration
  GDT_PROPERTY_TYPE get_type();   ///< returns the type of value used by the elements
  const char *get_element_name(int) const; ///< returns the requested element name

  void set_element_int (int, const char* str, int nn ); ///< sets an elements name and typed value
  int get_element_int(int) const;  ///< returns type specific value for an element
  int element_to_index ( const char *ename ) const; ///< converts element name into it index in the enum

};


/**
   @class EVD_GDTOperation
   Operations are objects that have a name and are used to 
   associate that name to an executable function in the GDT.
   The position of the name in the operation array is used  
   as the index for the execution function. The developer 
   function DoOperation (described below) is where the lookup 
   mechanism is programmed. The operation is activated by a
   pushbutton control that is placed in the block diagram. 
   Pressing the button will lookup the name in the operation 
   array, then cause the execution function to be called.
*/
class EVD_GDTOperation /// a function call into the GDTInstrument
{
 private:
  char *name;  ///< name of the operation
  EVD_GDTInstrument *IParent; ///< pointer to the parent EVD_GDTInstrument
 public:
  EVD_GDTOperation(); ///< constructor
  EVD_GDTOperation(const char *); ///< constructor with name
  virtual ~EVD_GDTOperation();   ///< destructor
  void set_name ( const char* ); ///< sets the name of the operation
  const char *get_name() const; ///< returns the name of the operation 
  void set_parent (EVD_GDTInstrument *); ///< sets the parent EVD_GDTInstrument
};


/**
   @class EVD_GDTLink
   Links are named objects that are used to change the block diagram 
   of a GDT to a sub panel block diagram. The data that the link 
   contains is the name of the xml file for the block diagram. This 
   filename is used by the graphicalDebugTool and is looked up from 
   a specific directory location in a release. The first link defined 
   should give the name of the default  block diagram for the GDT 
   type. They also use a pushbutton in the block diagram to operate, 
   but pressing a pushbutton matching a link name, only loads in the 
   named block diagram file. Links can also be used to load a different 
   GDT, in  the case where a pin can support more than 1 GDT (for example, 
   a generic and instrument specific GDT). To make an object behave in
   this manner, the string for a link must be the name of the GDT 
   Type you want to load. 
   
   115248 tab name usage: for the 1st link (the main diagram page)
   the tab displayed in the graphicalDebugTool is composed of the
   Pinname:site + resourcename (supplied by the tool) and the 
   EVD_GDTLink::tab_string. For subsequent tabs, only the 
   EVD_GDTLink::tab_string is used.
*/
class EVD_GDTLink /// names of block diagrams and other GDTs to use
{
 private:
  char* name; ///< name of the link
  char* link_string; ///< name of the link file
  char* tab_string; ///< name of the link tab in the graphicalDebugTool 115248
  EVD_GDTInstrument *IParent; ///< pointer to the parent EVD_GDTInstrument
  int m_hwtype; //126603 
 public:
  EVD_GDTLink(const char *, const char *, const char *tab = NULL, int hwtype=-1 ); ///< constructor with name and link filename and optional tab name
  EVD_GDTLink(); ///< constructor
  virtual ~EVD_GDTLink(); ///< destructor
  void set_name ( const char* ); ///< sets the name of the link
  const char *get_name() const; ///< returns the name of the link
  void set_link ( const char* ); ///< sets the name of the link filename
  const char *get_link() const; ///< returns the the name of the link filename
  void set_tab ( const char* ); ///< sets the name of the link tab 115248
  const char *get_tab() const; ///< returns the the name of the link tab 115248
  void set_parent (EVD_GDTInstrument *); ///< set the parent EVD_GDTInstrument
  int get_hwtype(); //126603 
};

/**
   @class EVD_GDTGraphicTag  
   This class enables the control block diagram graphics attributes from the GDT. 
   The graphic elements can be recolored and made hidden/visible, based on the 
   tag name given to the element. The GDT a list of these objects which send these
   directives to the graphicalDebugTool block diagram.
*/ 
class EVD_GDTGraphicTag  /// 111565 block diagrams graphic tag support
{
 private:
  char* name;   ///< tag name (group name)
  int visible;  ///< visible attribute
  int color;    ///< color attribute
  EVD_GDTInstrument *IParent; ///< pointer to the parent EVD_GDTInstrument
 public:
  EVD_GDTGraphicTag(const char *, int, int );  ///< constructor 
  EVD_GDTGraphicTag(); ///< constructor
  virtual ~EVD_GDTGraphicTag(); ///< destructor
  void set_name ( const char* ); ///< sets the name of the tag
  const char *get_name() const; ///< returns the name of the tag
  void set_visible ( int ); ///< sets the visible attrible for graphics
  int get_visible() const; ///< returns the visible attribute
  void set_color ( int ); ///< set the color attrible for graphics 
  int get_color() const; ///< returns the color attribute.
  void set_parent (EVD_GDTInstrument *); ///< set the parent EVD_GDTInstrument
};

// 126603 support class for property exists function 
class EVD_HwExist
{
private:
  int m_hwtype;
  int m_exists;
public :
  EVD_HwExist( int v1=-1, int v2=-1) : m_hwtype(v1), m_exists(v2) { }
  ~EVD_HwExist() { }
  void SetHwtype ( int v1 ) { m_hwtype=v1; }
  void SetExist ( int v1 ) { m_exists=v1; }
  int GetHwtype() { return m_hwtype; }
  int GetExist() { return m_exists; }
};


/**
   @class EVD_GDTProperty 
   
   A property represents a value of an instrument. The property is 
   the communication mechanism from the instrument drivers to the
   core software. The values are fed to driver call or system 
   software to make the instrument perform some action, or retrieve 
   values and status. The property attributes are:
   
   - Name  This name will be visible in the spreadsheet view of 
   the tool, and in some controls of the block diagram. The name
   also serves a very important purpose as the lookup mechanism 
   for controls in the block diagrams. 
   
   - Data Type  it supports the basic data types: boolean, char, 
   unsigned char, short, unsigned short, int, unsigned int, float,
   double, strings and enumerations. The same data type should be
   retained for the life of the Property. Each entry can be a 
   single value or an auto-sizing array of the given type.

   - Editable  a flag to make the property editable in the tool or read only. 

   - Valid  a flag to indicate when the property has an inconsistent or error value. 

   - Unit String  This affects the display of float and double values. 
   For all other data types it is ignored and may be set to NULL.

   - Tooltip string  Used in the user interface to display helpful 
   information about the property. The tooltip string may also be 
   programmed into the block diagram, but the property can override the string.

   The property enumeration type has the feature to create a string 
   and data type value for each element. This makes it possible to 
   encode bit field values or use internal enumeration values in the 
   settings. The data types available are the same as in the property. 
   The enumeration element type does not have to be declared; it will 
   use the data type of the 1st element defined.

   Properties are added to the GDT, there is an array built into it to contain 
   them. The developer is not required to manage the array. There are arrays 
   for the operations and links too.

   The properties are displayed in the spreadsheet view of the 
   graphicalDebugTool in the order they are created.

   All data exchange between the properties and core software is 
   initiated and performed by the core software. 
*/
class EVD_GDTProperty  
{
 private:
  char *name;  ///< name of the property
  char *tooltip; ///< tool tip displayed in GUI
  char *unit_string;  ///< string units for display
  GDT_PROPERTY_TYPE type; ///< declaration of data type
  PROPERTY_STATE_FLAGS state; ///< property attributes, (EDITABLE,VALID,CHECKED)
  PROPERTY_DIRTY_FLAGS dirty; ///< why data has changed
  //  EVD_GDTEnumeration *enumeration;  ///< for enumerated types, create enumeration
  PointerLite<EVD_GDTPropertyData>property_data; ///< data storage per pin  
  PointerLite<EVD_GDTEnumeration>enumeration_cache; ///< cache of enumerations
  EVD_GDTInstrument *IParent; ///< pointer to the parent EVD_GDTInstrument
  PointerLite<EVD_HwExist>m_hwtype;   ///< 126603 what hardware type  

 protected:

 public:

  EVD_GDTProperty();
  EVD_GDTProperty(const char*);
  EVD_GDTProperty(const char *nme, 
      GDT_PROPERTY_TYPE typ,
      const char *unitstr,
      int editable,
      const char *tip = NULL,
      int propchk = 0 );

  virtual ~EVD_GDTProperty(); 
  
  void set_name ( const char* );          ///< name of the property
  const char *get_name() const;           ///< return property name
  void set_parent (EVD_GDTInstrument *);  ///< set the parent EVD_GDTInstrument
  void set_type ( GDT_PROPERTY_TYPE );    ///< data type of the property
  GDT_PROPERTY_TYPE get_type() const;     ///< return data type
  void set_tooltip ( const char* );       ///< set the tooltip string that is shown in the GUI
  const char *get_tooltip() const;        ///< returns tool ip string
  void set_unit_string ( const char* );   ///< the unit type for the native data
  const char *get_unit_string();          ///< returns the unit string 
  void set_status ( PROPERTY_DIRTY_FLAGS );   ///< flags to show what changed data values (dirty)
  void reset_status ( PROPERTY_DIRTY_FLAGS ); ///< reset flags (dirty)
  PROPERTY_DIRTY_FLAGS get_status () const;   ///< returns dirty flags
  void clear_status();                        ///< clears dirty flag
  void set_state (PROPERTY_STATE_FLAGS );     ///< set property state/attribute flags
  void reset_state ( PROPERTY_STATE_FLAGS );  ///< unset property state/attribute flags
  PROPERTY_STATE_FLAGS get_state() const;     ///< returns  property state flags
  int num_pinids() const; ///< returns the number of pinids there are in the property (gdt actually)
  int has_new_values(int which = ALL_GDT_PINIDS ) const; ///< data has been changed from an APPLY operation.
  const EVD_GDTPropertyData *read_property_data ( int ) const; ///< returns a read-only data object for a pinid
  EVD_GDTPropertyData *get_property_data ( int ); ///< returns a read-write pinid data container
  EVD_GDTPropertyData *obtain_property_data ( int nn ); ///< returns writable pinid data container 
  void set_valid ( int );
  int get_valid() const;
  void set_editable ( int );              ///< legacy interface, use the per-pin interface
  int get_editable() const;         ///< legacy interface, use the per-pin interface
  void set_read_only( int );
  void set_check ( int );
  int get_check() const;
  void set_apply ( int );
  int get_apply() const;


  int get_property_num ( int pinindex ) const;
  /// returns a string form of any datatype.
  const char* get_any_string ( int pinindex, int arrayindex=0, int colindex=0 ) const;

  int change_property_boolean ( int pinindex, char value, int arrayindex=0 );
  int change_property_char ( int pinindex, char value, int arrayindex=0 );
  int change_property_uchar ( int pinindex, unsigned char value, int arrayindex=0 );
  int change_property_short ( int pinindex, short value, int arrayindex=0 );
  int change_property_ushort ( int pinindex, unsigned short value, int arrayindex=0 );
  int change_property_int ( int pinindex, int value, int arrayindex=0 );
  int change_property_uint ( int pinindex, unsigned int value, int arrayindex=0 );
  int change_property_float ( int pinindex, float value, int arrayindex=0 );
  int change_property_double ( int pinindex, double value, int arrayindex=0 );
  int change_property_string ( int pinindex, const char* value, int arrayindex=0 );
  int change_property_enum ( int pinindex, const char* value, int arrayindex=0 );  
  int change_property_tableall ( int pinindex, const char* value, int attr, int row=0, int col=0 );  
  int change_property_tablestr ( int pinindex, const char* value, int row=0, int col=0 );  
  int change_property_tableattr ( int pinindex, int value, int row=0, int col=0 );  
  int change_property_applied ( int pinindex, int value );
  int change_property_editable ( int pinindex, int value );

  int has_checked_values(int which = ALL_GDT_PINIDS ) const; ///< data has been changed from an APPLY operation.


  char get_property_boolean ( int pinindex, int arrayindex=0 ) const;
  char get_property_char ( int pinindex, int arrayindex=0 ) const;
  unsigned char get_property_uchar ( int pinindex, int arrayindex=0 ) const;
  short get_property_short ( int pinindex, int arrayindex=0 ) const;
  unsigned short get_property_ushort ( int pinindex, int arrayindex=0 ) const;
  int get_property_int ( int pinindex, int arrayindex=0 ) const;
  unsigned int get_property_uint ( int pinindex, int arrayindex=0 ) const;
  float get_property_float ( int pinindex, int arrayindex=0 ) const;
  double get_property_double ( int pinindex, int arrayindex=0 ) const;
  const char* get_property_string ( int pinindex, int arrayindex=0 ) const;
  const char* get_property_enum ( int pinindex, int arrayindex=0 ) const;
  const char* get_property_tablestr ( int pinindex, int row=0, int col=0 ) const;
  int num_property_table_rows(int pinindex ) const;
  const GdtTableCell *get_property_tablecell( int pinindex, int row=0, int col=0 ) const;
  int get_property_applied ( int pinindex ) const;
  int get_property_editable ( int pinindex ) const;

  /// enumeration interface
  void enum_zap();
  unsigned get_enum_num() const;
  GDT_PROPERTY_TYPE get_enum_type();
  void change_enum_int (int, const char* str, int nn );
  const char *get_enum_name(int);
  int get_enum_int(int) const;
  /// multiple Enumeration interface
  int num_enums() const;  ///< number of enumerations in the property
  int change_pin_enumeration ( int pinindex, int enumeration_index=0 );
  int get_pin_enumeration ( int pinindex ) const;

  EVD_GDTEnumeration *get_enumeration( int num=0 );
  EVD_GDTEnumeration *obtain_enumeration(const char* name = NULL );
  const EVD_GDTEnumeration *read_enumeration( int num=0 ) const;

  void set_property_exists ( int hwtype, int state ); // 126603 set for a hwtype
  int get_property_exists ( int hwtype ); // 126603 retrieve exists state 
  int num_property_exists ();  // 126603 how many hwtypes are encoded
  int get_exists_hwtype ( int indx ); // 126603 retrieve exists hwtype 
};


/// table cell class 117084
class GdtTableCell
{  
 private :
  int bits;          // attributes of the table cell
  char *String;      // string for the table cell
 public:
  GdtTableCell ();
  GdtTableCell ( int );
  GdtTableCell (const char *, int );
  GdtTableCell (const GdtTableCell & );
  ~GdtTableCell ();
  void Zap();             // clears string and attributes
  int GetBits() const;    // for using the bit field values
  void SetBits ( int );   // for using the bit field values
  void SetHeader ( bool value );      // set cell header style
  void SetReadOnly ( bool value );    // set cell readonly style
  void SetEnumIndex ( int value );    // set enum index [None, 0..14]
  void SetForeground ( int value );   // set fg color index [0..15]
  void SetBackground ( int value );   // set bg color index [0..15]
  void SetString ( const char *str ); // sets cell string
  bool GetHeader() const;             // returns header state
  bool GetReadOnly() const;           // returns RO state
  bool GetEmpty() const;              // returns Empty state
  bool GetApplied () const;           // returns apply state
  int GetEnumIndex() const;           // returns enum index or None
  int GetForeground() const;          // returns fg color
  int GetBackground() const;          // returns bg color
  const char *GetString() const { return String; } // returns cell string
  void Dump() const;                  // prints a string representation of a cell.  
};

// TableItem represents a single set of cells. Depending 
// upon table orientation, those cells are either a row 
//of cells going across in columns
class GdtTableItem : public pointer_lite 
{
 protected:
  virtual void dealloc_cell ( int item );
 public:
  GdtTableItem();
  ~GdtTableItem();
  virtual GdtTableCell * GetCell(int item);
  virtual void SetCell( GdtTableCell *cell, int item); // cell==NULL deletes current cell, it owns cell now    
  virtual void ZapItem(); // deletes all cells in the item 
};


/// property data for a PinId 
class EVD_GDTPropertyData : pointer_lite
{
 private:
  GDT_PROPERTY_TYPE type; ///< what type data it is
  PROPERTY_DIRTY_FLAGS dirty; ///< why data has changed  
  void *alloc_char ( char ); ///< type specific allocators
  void *alloc_uchar ( unsigned char );  
  void *alloc_short ( short );
  void *alloc_ushort ( unsigned short );
  void *alloc_int (int );
  void *alloc_uint (unsigned int );
  void *alloc_float (float );
  void *alloc_double ( double );
  void *alloc_string ( const char* );
  void dealloc_node ( int ); 
  int enumIndex; ///< support for multiple enumerations in a property
  int applied; ///< 111931 per pin/channel apply state 
  int editable;///< per pin/channel editable state
  // table 117084
  int presizeRow, presizeCol;
  virtual const GdtTableItem * get_tablerow(int item) const; 
  virtual GdtTableItem * get_tablerow(int item); 
  virtual void dealloc_tablerow( int item );  
  virtual void SetCell( GdtTableCell* cell, int ss_row, int ss_col);
  virtual void ZapCell(int ss_row, int ss_col);
  
 public:
  EVD_GDTPropertyData (); 
  EVD_GDTPropertyData ( GDT_PROPERTY_TYPE ); 
  ~EVD_GDTPropertyData (); 
  void Zap();
  void set_type ( GDT_PROPERTY_TYPE );
  GDT_PROPERTY_TYPE get_type() const;
  void set_status ( PROPERTY_DIRTY_FLAGS );
  PROPERTY_DIRTY_FLAGS get_status () const;
  void clear_status();
  int get_num() const;
  
  /// returns 0 for success, 1 = failure ( type mismatch )
  int change_boolean ( char value, int arrayindex=0 );
  int change_char ( char value, int arrayindex=0 );
  int change_uchar ( unsigned char value, int arrayindex=0 );
  int change_short ( short value, int arrayindex=0 );
  int change_ushort (unsigned short  value, int arrayindex=0 );
  int change_int ( int value, int arrayindex=0 );
  int change_uint ( unsigned int value, int arrayindex=0 );
  int change_float ( float value, int arrayindex=0 );
  int change_double ( double value, int arrayindex=0 );
  int change_str ( const char* value, int arrayindex=0 );
  int change_enum ( const char* value, int arrayindex=0 );
  int change_enumindex ( int eindex=0 );
  int change_applied ( int );
  int change_editable ( int );
  
  char get_boolean ( int arrayindex=0 ) const;
  char get_char ( int arrayindex=0 ) const;
  unsigned char get_uchar ( int arrayindex=0 ) const;
  short get_short ( int arrayindex=0 ) const;
  unsigned short get_ushort ( int arrayindex=0 ) const;
  int get_int ( int arrayindex=0 ) const;
  unsigned int get_uint ( int arrayindex=0 ) const;
  float get_float ( int arrayindex=0 ) const;
  double get_double ( int arrayindex=0 ) const;
  const char* get_str ( int arrayindex=0 ) const; 
  const char* get_enum ( int arrayindex=0 ) const; 
  int get_enumindex () const; ///< support for multiple enumerations in a property
  int get_applied () const;
  int get_editable () const;

  // table 117084
  virtual int change_tableall  ( const char* value, int attr, int row=0, int col=0 );
  virtual int change_tablestr ( const char* value, int row=0, int col=0 );
  virtual int change_tableattr ( int value, int row=0, int col=0 );
  virtual const char* get_tablestr ( int row=0, int col=0 ) const; 
  virtual int get_tableattr ( int row=0, int col=0 ) const;
  int num_table_rows() const;
  int num_table_cols() const;
  virtual const GdtTableCell *GetCell(int ss_row, int ss_col) const;
  virtual GdtTableCell *GetCell(int ss_row, int ss_col);
};
 

 
 
/**
 The EVD_GDTInstrument is a data collection module. For the GDT (EVD_GDTInstrument) 
 developer, it is an interface where instrument values (via driver calls or 
 other means) are stored and also where new values from the user are sent 
 and processed.

 The GraphicalDebugTool uses the GDT modules as data sources for pins it has 
 selected to debug. In the simplest case, there is a single pin selected which
 will utilize one GDT. In the case of many pins, multiple types of GDTs may 
 be used at one time, The user then presented with a spreadsheet containing 
 all the pins and properties sorted by GDT type, which are editable in this 
 form, and there is a control to select which pin entry will supply the block 
 diagram, when switched to that view.
*/
class EVD_GDTInstrument /// Base class for a GDT
{
private:
  /// data containers
  PointerLite<EVD_GDTProperty> gdt_properties; ///< properties of the instrument
  PointerLite<EVD_GDTOperation> gdt_operations; ///< operations
  PointerLite<EVD_GDTLink> gdt_links; ///< links
  PointerLite<EVD_GDTGraphicTag> gdt_gtags; ///< graphictags 
  GDT_DIRTY_FLAGS dirty; ///< declare areas of change in the instrument
  char *error_string;  ///< to move local error messages
  timeval last_write;  ///< record the time of the last write to the instrument
  int property_check_index; ///< index in the pin array that cause the property check 114358
  
protected:
  /// raw data access to fill the arrays
  void insert_property ( int, EVD_GDTProperty* ); ///< insert a property into the instrument
  void insert_operation ( int, EVD_GDTOperation* ); ///< insert a property into the instrument
  void insert_link ( int, EVD_GDTLink* ); ///< insert a link into the instrument
  void insert_graphictag ( int, EVD_GDTGraphicTag* );  ///< insert a graphictag into the instrument
  /// diagnostic support
  void report_changes(const EVD_GDTPinIdArray &pins, const char* isString = NULL);
  void op_dump_pins  (const EVD_GDTPinIdArray &pins, const char* isString = NULL);
  void op_dump_values(const EVD_GDTPinIdArray &pins, const char* isString = NULL);

  int read_link_data ( int ); 

public:
  EVD_GDTInstrument(); ///< constructor
  virtual ~EVD_GDTInstrument(); ///< destructor
  EVD_GDTInstrument( const EVD_GDTInstrument& ); ///< copy constructor
 
  /// const reading access methods
  const EVD_GDTProperty *read_property ( int ) const;
  const EVD_GDTGraphicTag *read_graphictag ( int ) const;
  const EVD_GDTPropertyData *read_property_data ( int, int ) const;

  /// read-write data access methods
  EVD_GDTProperty *get_property ( const char* );
  EVD_GDTProperty *get_property ( int );
  EVD_GDTOperation *get_operation ( int );
  EVD_GDTLink *get_link ( int );
  EVD_GDTGraphicTag *get_graphictag ( int );
  EVD_GDTGraphicTag *get_graphictag ( const char* );

  /// number of created items
  int num_properties() const;
  int num_operations() const;
  int num_links() const;
  int num_graphictags() const;

  /// lookup named object indexes in storage arrays
  int find_property ( const char* );
  int find_graphictags( const char* );

  /// status of the gdt
  int is_property_checked() const;  ///< property check function is in progress
  void set_status (GDT_DIRTY_FLAGS);  ///< set status - ORs the status bit
  GDT_DIRTY_FLAGS get_status() const; ///< returns the current status
  void clear_status(); ///< clears all status values in the properties and data
  void set_error_string ( const char* );
  const char *get_error_string() const;

  timeval get_tnow(); ///< returns evtc relative current time.
  void set_last_write( timeval ); ///< sets the time of the last write in the instrument
  int get_property_check_index(); ///< property check api 
  void set_property_check_index(int);

  /**
     OnLoad() is a service that allows the developer to perform a GDT
     specific action before a test program is loaded. By default, no action
     is defined.
     @return true is returned for a successful operation. false if
     there was a failure
  */
  virtual int OnLoad(); ///< GDT Specific on test program load behavior

  /**
     OnUnload() is a service that allows the developer to perform a GDT
     specific action while the test program is being unloaded. By default,
     no action is defined.
     @return true is returned for a successful operation. false if
     there was a failure
  */
  virtual int OnUnload(); ///< GDT Specific on test program unload behavior


  // these methods are required to be implement in the derived classes 

  /**
     This method is used by the system software to determine if a PinId is
     usable by this GDT. The input to this method is the tester channel 
     resource as defined by the active adapterboard. 
     @param resource  is the resource number as defined by the adapterboard
     @return  true if the pin is usable, 0 if it is not.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int IsPinIdValid ( int resource ) = 0; ///< report if PinId resolves to a usable instrument

  /** 
      This method is used to create the properties, operations, and links 
      for the GDT. This method is called by the system software after it 
      creates an instance of the GDT. Do not put this method in the 
      constructor for the GDT. 
     @return  1 is returned for a successful operation.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int Initialize() = 0;   ///< create properties, operations, links 

  /**
     This method presents an image of the properties back to the GDT. 
     This is usually in response to the user changing property values 
     in the graphicalDebugTool and then pressing Apply. The effected 
     pins are passed in thru the EVD_GDTPinIdArray object.
     Flags can be interrogated to detect the changed property values. 
     Changed values require processing into driver calls to affect the 
     instrument.  
     @param pins  is an array of pins requiring action. 
     @return  1 is returned for a successful operation.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int ApplyProperties( const EVD_GDTPinIdArray &pins ) = 0; ///< Properties have been updated with new data, do required actions

  /**
     This method requires that the state of the instrument values be 
     determined by driver calls or other means, and set into the properties.
     @param pins  is an array of pins requiring action. 
     @return  1 is returned for a successful operation.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int GetProperties(const EVD_GDTPinIdArray &pins) = 0; ///< capture the current state of the instrument

  /**
     This method performs an action requested by the user that is 
     defined in the GDT, such as take a measurement.  This method is 
     called only for the GDT which is showing in the block diagram.
     
     The const EVD_GDTPinIdArray & passed into the functions is an array 
     of pinids that relate to the GDT. The pinids may need to be translated 
     into a form that the drivers of the instrument can use, and this 
     translation service must be provided by the GDT or drivers. 
     @param pins  is the pin that invoked the operation action . 
     @return  1 is returned for a successful operation.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int DoOperation(int, const EVD_GDTPinIdArray &pins) = 0;  ///< legacy, for compatability
  virtual int DoOperation(int, const EVD_GDTPinIdArray &pins, int pinIdx);  ///< perform requested operation

  /**
     Property check is a service that allows the developer to interactively
     change settings in the GDT. 
     @param pins  is the pin that invoked the property check action. 
     @return  1 is returned for a successful operation.
     @note This method is required to be implemented in a derived class. 
  */
  virtual int PropertyCheck ( const EVD_GDTPinIdArray &pins) = 0; ///< to evaluate apply settings are correct 

};

/** this specialization is to get arround the problem of PointerLite trying to
 delete T* which for the case of BaseSymbol is protected -you can't do that.
 so we specialize this template for BaseSymbol and make sure we don't instantiate
 any code for delete   -Brune 5/2004 */
class BaseSymbol;
template < >
inline void PointerLite<BaseSymbol>::delete_pointer_address( BaseSymbol* )
{
}


// INLINE FUNCTION DEFINITIONS *************************************************

/**
 @return the string corresponding to the DelType given.
 @param the_delete the type of delete to be converted
*/
template<class T>
inline const char* PointerLite<T>::DelType_String( const DelType the_delete )
{
  switch( the_delete )
    {
    case NO_DELETE:  return "No deletion";
    case DELETE_PTR: return "Delete pointer";
    case DELETE_ARY: return "Delete array of pointer";
    case USING_FREE: return "Free pointer";
    case DUP_ALLOW:  return "Duplication, No deletion";
    }
  return "Unknown";
} // PointerLite::DelType_String 

//------------------------------------------------------------------------------
/**
 @brief constructing the pointer keeper
 @param the_delete  the type of delete so the class can do an  appropriate delete
 @param the_class - a name of the string, easier when doing a debug dump
 @param the_increment - size of the grow step for the array
*/
template<class T>
inline PointerLite<T>::PointerLite( DelType      the_delete,
                                        const char*  the_class,
                                        int          the_increment )
  : my_delete( the_delete ),
    my_class( the_class ),
    my_keeper( the_increment )
{} // PointerLite::PointerLite */

//------------------------------------------------------------------------------
/**
 @brief constructing the pointer keeper
 @param the_class - a name of the string, easier when doing a debug dump
 @param the_increment - size of the grow step for the array
*/
template<class T>
inline PointerLite<T>::PointerLite( const char*  the_class,
                                        int          the_increment )
  : my_delete( DELETE_PTR ),
    my_class( the_class ),
    my_keeper( the_increment )
{} // PointerLite::PointerLite 

//------------------------------------------------------------------------------
/**
 @return non-zero if the index given is within the range
 @param the_index - the integer indicating the position in the array
*/
template<class T>
inline int PointerLite<T>::validate_pointer_address( int the_index ) const
{
  return(( 0 <= the_index ) && ( the_index <= get_last() ));
} // PointerLite::validate_pointer_address 

//------------------------------------------------------------------------------
/** 
@return object at the index given
@param the_index - the integer indicating the position in the array
*/
template<class T>
inline T* PointerLite<T>::get_pointer_address( int the_index )
{
  return(( T* )my_keeper.get_index( the_index ));
} // PointerLite::get_pointer_address 

//------------------------------------------------------------------------------
/** 
@return object at the index given
@param  the_index - the integer indicating the position in the array
*/
template<class T>
inline T* PointerLite<T>::operator[]( int the_index )
{
  return get_pointer_address( the_index );
} // PointerLite::operator[] 

//------------------------------------------------------------------------------
/** 
@param compar pointer to sorting function - uses qsort.
*/
template<class T>
inline void PointerLite<T>::pointer_sort( int (*compar)(const void *, const void *, void*), void* sort  )  
{
  my_keeper.do_sort( compar, sort );
} // PointerLite::get_pointer_address 

//------------------------------------------------------------------------------
/** 
@return object at the index given
@param the_index - the integer indicating the position in the array
*/
template<class T>
inline const T* PointerLite<T>::get_pointer_address( int the_index ) const
{
  return(( const T* )my_keeper.get_index( the_index ));
} // PointerLite::get_pointer_address  

//------------------------------------------------------------------------------
/** 
@return object at the index given
@param the_index - the integer indicating the position in the array
*/
template<class T>
inline const T* PointerLite<T>::operator[]( int the_index ) const
{
  return get_pointer_address( the_index );
} // PointerLite::operator[] 

//------------------------------------------------------------------------------
/** 
@brief set the delete type so the class can do an appropriate delete
@param the_delete - the type of delete to be set
*/
template<class T>
inline void PointerLite<T>::set_deltype( const DelType the_delete )
{
  if( get_deltype() != DUP_ALLOW ) my_delete = the_delete;
} // PointerLite::set_deltype */

/*MK

//------------------------------------------------------------------------------
// RETURNS: the type of delete currently employed
template<class T>
inline PointerLite<T>::DelType PointerLite<T>::get_deltype( void ) const
{
return my_delete;
} // PointerLite::get_deltype 

*/

 //------------------------------------------------------------------------------
/**  
@return the string corresponding to the type of delete currently employed
*/
template<class T>
inline const char* PointerLite<T>::deltype_str( void ) const
{
  return DelType_String( get_deltype() );
} // PointerLite::deltype_str 

//------------------------------------------------------------------------------
/**  
@return the class name
*/
template<class T>
inline const char* PointerLite<T>::get_class_name( void ) const
{
  return( my_class ? my_class : "" );
} // PointerLite::get_class_name 

//------------------------------------------------------------------------------
/**  
@return doing an appropriate delete on the pointer given.
@param the_killed - the pointer to be destroyed
@post the pointer will be deleted or freed, and set to NULL.
*/
template<class T>
inline void PointerLite<T>::delete_pointer_address( T* the_killed )
{
  if( the_killed && ( get_deltype() != NO_DELETE ))
    switch( get_deltype() )
      {
      case DELETE_PTR: delete the_killed;            break;
      case DELETE_ARY: delete[] the_killed;          break;
      case USING_FREE: free( the_killed );           break;
      case DUP_ALLOW: ///< do nothing
      case NO_DELETE: ///< do nothing
  break;
      } // switch
  the_killed = NULL;
} // PointerLite::delete_pointer_address 

//------------------------------------------------------------------------------
/**  
@return the total array size allocated for storage.
*/
template<class T>
inline int PointerLite<T>::get_allocate_address( void ) const
{
  return( my_keeper.get_array_length());
} // PointerLite::get_allocate_address  

//------------------------------------------------------------------------------
/**  
@brief destructing this class.
@note  will do an appropriate delete on the object depending on the delete
          type employed.
*/
template<class T>
inline PointerLite<T>::~PointerLite( void )
{
  my_class = NULL;
  for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
    delete_pointer_address( get_pointer_address( ii ) );

  my_delete = NO_DELETE;
} // PointerLite::~PointerLite 

//------------------------------------------------------------------------------
/**
@return the position of the pointer given
@param the_ptr - the object pointer to be searched
*/
template<class T>
inline int PointerLite<T>::locate_pointer_address( const T* the_ptr ) const
{
  return my_keeper.find_index( the_ptr );
} // PointerLite::locate_pointer_address  

//------------------------------------------------------------------------------
/**
@return the position of the pointer being added
@param the_ptr    - the object pointer to be added to the array
@param the_unique - pointer given is unique, no need to check for dup
*/
template<class T>
inline int PointerLite<T>::add_pointer_address( T*   the_ptr,
                                                  bool the_unique )
{
  return my_keeper.insert_at_empty( the_ptr,
            ( the_unique ||
              ( get_deltype() == DUP_ALLOW )));
} // PointerLite::add_pointer_address 

//------------------------------------------------------------------------------
/**
   @return the position of the pointer being inserted at the_index given
   @param the_index - the position where the pointer is to be placed
   @param the_ptr   - the object pointer to be inserted to the array
   @param the_unique - pointer given is unique, no need to check for dup
   @note   If the pointer is found in the array, it will return that position
   and ignore the given index.  Also, the pointer in the given index
   will be replaced by this pointer, if this pointer is not found
   @warning This will not delete the pointer that is already there, so there
   might be a problem with memory leaks.
*/
template<class T>
inline int PointerLite<T>::insert_pointer_address( int the_index, T* the_ptr,
                                                     bool the_unique )
{
  return my_keeper.insert_at( the_index, the_ptr,
            ( the_unique ||
        ( get_deltype() == DUP_ALLOW )));
} // PointerLite::insert_pointer_address  

//------------------------------------------------------------------------------
/**
   @return the position of the pointer being inserted at the index given
   @param the_index - the position where the pointer is to be added to
   @param the_ptr   - the object pointer to be inserted to the array
   @param the_unique - pointer given is unique, no need to check for dup
   @note   If the pointer is found in the array, it will return that position
   and ignore the given index.  If not found, it will shift other
   pointers down one, so this can be inserted into the index given
*/
template<class T>
inline int PointerLite<T>::addto_pointer_address( int the_index, T* the_ptr,
                                                    bool the_unique )
{
  int pos = ( the_unique || ( get_deltype() == DUP_ALLOW )
        ? -1 : locate_pointer_address( the_ptr ));
  if( pos < 0 ) my_keeper.insert_index( the_index, the_ptr );
  return(( pos >= 0 ) ? pos : the_index );
} // PointerLite::addto_pointer_address  

//------------------------------------------------------------------------------
/**
@brief to null out at the pointer at the index given
@param the_index - the integer indicating the position in the array
*/
template<class T>
inline void PointerLite<T>::remove_index( int the_index )
{
  my_keeper.null_out_index( the_index );
} // PointerLite::remove_index  

//------------------------------------------------------------------------------
/**
@return non-zero if successfully remove the pointer from the array
@param the_index - the integer indicating the position in the array
@post The pointer being removed will be deleted according to the delete
          type employed
*/
template<class T>
inline int PointerLite<T>::remove_pointer_address( int the_index )
{
  T*  killed  = get_pointer_address( the_index );
  int success = 0;
  if( killed )
    {
      delete_pointer_address( killed );
      remove_index( the_index );
      success = 1;
    }
  return success;
} // PointerLite::remove_pointer_address  

//------------------------------------------------------------------------------
/**
@return non-zero if successfully remove the pointer from the array
@param the_ptr - the pointer to be search in the array
@post  The pointer being removed will be deleted according to the delete
          type employed
*/
template<class T>
inline int PointerLite<T>::remove_pointer_address( const T* the_ptr )
{
  return remove_pointer_address( locate_pointer_address( the_ptr ));
} // PointerLite::remove_pointer_address 

//------------------------------------------------------------------------------
/**
@return non-zero if successfully remove all the pointer from the array
@post The pointer being removed will be deleted according to the delete
         type employed
*/
template<class T>
inline int PointerLite<T>::remove_all_pointers( void )
{
  for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
    remove_pointer_address( ii );
  return 1;
} // PointerLite::remove_all_pointers 

//------------------------------------------------------------------------------
/**
@return non-zero if successfully null out the pointer from the array
@param the_index - the integer indicating the position in the array
@post The pointer being removed will NOT be deleted according to the
          delete type employed.
*/
template<class T>
inline int PointerLite<T>::nullout_pointer_address( int the_index )
{
  int success = 0;
  if( get_pointer_address( the_index ))
    {
      remove_index( the_index );
      success = 1;
    }
  return success;
} // PointerLite::nullout_pointer_address 

//------------------------------------------------------------------------------
/**
@return non-zero if successfully null out the pointer from the array
@param the_ptr - the pointer to be search in the array
@post The pointer being removed will NOT be deleted according to the
          delete type employed
*/
template<class T>
inline int PointerLite<T>::nullout_pointer_address( const T* the_ptr )
{
  return nullout_pointer_address( locate_pointer_address( the_ptr ));
} // PointerLite::nullout_pointer_address 

//------------------------------------------------------------------------------
/**
@return non-zero if successfully remove all the pointer from the array
@post The pointer being removed will NOT be deleted according to the
          delete type employed
*/
template<class T>
inline int PointerLite<T>::nullout_all_pointers( void )
{
  for( int ii = get_allocate_address() - 1; ii >= 0; ii-- )
    nullout_pointer_address( ii );
  return 1;
} // PointerLite::nullout_all_pointers 

//------------------------------------------------------------------------------
/**
@return total non-null pointer currently in the array
*/
template<class T>
inline int PointerLite<T>::total_pointer_address( void ) const
{
  return ( my_keeper.get_non_null() );
} // PointerLite::total_pointer_address 

//------------------------------------------------------------------------------
/**
@return last position of the pointers in the array.
@note  get_last() + 1 will be total elements in the array including null
           pointer.
*/
template<class T>
inline int PointerLite<T>::get_last( void ) const
{
  return(( total_pointer_address() > 0 ) ? my_keeper.get_last() : -1 );
} // PointerLite::get_last 

//------------------------------------------------------------------------------
template<class T>
inline void PointerLite<T>::DebugDump( void ) const
{
  fprintf( stderr, "PointerLite::DebugDump(), class name: %s\n",
     ( my_class ? my_class : "" ));
  fprintf( stderr, "PointerLite::DebugDump(), Delete? = %s\n",
     DelType_String( get_deltype() ));
  my_keeper.DebugDump();
} // PointerLite::DebugDump  

//------------------------------------------------------------------------------
/**
@return returns a pointer_lite pointer
*/
template<class T>
inline const pointer_lite* PointerLite<T>::ptr_keeper( void ) const
{
  return &my_keeper;
} // PointerLite::ptr_keeper  

/// @endcond
