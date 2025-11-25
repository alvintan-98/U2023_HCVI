#ifdef CLASS_DOC 

NAME
    DLC_VAL   - generic value class

BASE CLASS 
    None  

SYNOPSIS 
    DLC_VAL ()
    VOID convert (BOOL &,   STS & = sts_die)
    VOID convert (LCOUNT &, STS & = sts_die)
    VOID convert (FLOAT &,  STS & = sts_die)              
    VOID convert (DOUBLE &, STS & = sts_die)
    VOID convert (TEXT  *, STS & = sts_die)  
    VOID convert_fmt (TEXT  *,VOID *, STS & = sts_die)  

DATA TYPES
    DL_VAL      - generic value structure,defining data types that are 
                  related to Cadence and their values

    DL_VAL_TYP  - generic value types

    DL_SET_TYP  - internal representation of sets in the TC

    DL_STR_TYP  - internal representation of strings in the TC

    DL_LIST_TYP - internal representation of lists in the TC   

DESCRIPTION
    DLC_VAL class is used to implement conversions of the data types defined 
    by DL_VAL to strings and whenever possible to BOOL,LCOUNT,FLOAT,DOUBLE.
   
METHODS 
  
    DLC_VAL () 

        creates an empty DLC_VAL

    VOID convert (BOOL &,   STS & = sts_die)  

        sets value to TRUE if DL_VAL refers to TRUE value,
        FALSE otherwise. TRUE values are TRUE booleans and non_zero
        numeric values. Returns bad status if non_boolean ,non-numeric
        or not predefined type.

    VOID convert (LCOUNT &, STS & = sts_die)

        sets value as an LCOUNT,converts all integer types to LCOUNT.
        Returns bad status if not an integer type.
   
    VOID convert (FLOAT &,  STS & = sts_die) 

        sets val as a FLOAT,converts all numeric types to FLOAT.
        Returns bad status if not a numeric type.
   

    VOID convert (DOUBLE &, STS & = sts_die)  

        sets value as a DOUBLE,converts all numeric types to DOUBLE.
        Returns bad status if not a numeric type.

    VOID convert (TEXT  *, STS & = sts_die)
  
        sets value as a string,if type is not a string it is formatted to 
        create a string.Default format is used.Leading and trailing blanks are always stripped.
        Returns bad status if type of the value is not a predefined type.  


    VOID convert_fmt (TEXT  *,VOID *fmt, STS & = sts_die)
  
        sets value as a string,if type is not a string it is formatted to 
        create a string.
        Returns bad status if type of the value is not a predefined type.  

        
REVISION HISTORY 
    96-02-15    sherryl SPR 6991 (purify dlog_main) added initialization of elem_size
                            to all constructors, added default copy constructor
    18-Dec-91   sherryl removed include of math.hxx
    03-05-91    Alla    Added convert_fmt()      
    02-14-91    Alla    Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef DLC_VALHXX 
#define DLC_VALHXX 

#include <util/ltx_trans_path.h>
#include "include/fmt.hxx"
#include "include/dlog_access.h"

#define MAX_INTNL_BUF   1024     //bufsize for string conversions
//
// Forward declaration of fmt_rec
//
class FMT_REC;
class FMT_CSREC;
//
// Default format values
//

#define DEF_BASE      10          //base for integer formats
#define DEF_PREC      -1          //precision for floating point formats

// maximum value of a string 
 
typedef struct {
    BYTE    maxlen;         // maximum length of string 
    BYTE    len;            // current length of string  
    TEXT    val[258];       // maximum len is 256 + terminating NULL character 
    } DL_MAX_STR_TYP;    

// constant string

typedef struct {
    WORD flags;             //format specifiers
    WORD key;               //key number
    WORD len;               //len in bytes  
    TEXT str [256];         //actual string  

    } IO_CSREC_FMT;

//
// DLC_VAL   
//  
 
class DLC_VAL  : public DL_VAL {
public:
    DLC_VAL ()  
                    {type = BLAH_NO_TYPE; size = 0; elem_size = 0; value.double_val = 0;}
    DLC_VAL (DLC_VAL &val_in)  
                    {type = val_in.type; size = val_in.size; elem_size = val_in.elem_size; value.double_val = val_in.value.double_val;}
    DLC_VAL (BOOL val) 
                    {type = DL_BOOLEAN; size = 0; elem_size = 0; value.bool_val = val; }
    DLC_VAL (WORD val) 
                    { type = DL_WORD; size = 0; elem_size = 0; value.word_val = val; } 
    DLC_VAL (COUNT val) 
                    { type = DL_SHORT; size = 0; elem_size = 0; value.short_val = val; } 
    DLC_VAL (LWORD val) 
                    { type = DL_LWORD; size = 0; elem_size = 0; value.long_val = val; } 
    DLC_VAL (LCOUNT val) 
                    { type = DL_INTEGER; size = 0; elem_size = 0; value.int_val = val; } 
    DLC_VAL (FLOAT val) 
                    { type = DL_FLOAT; size = 0; elem_size = 0; value.float_val = val; } 
    DLC_VAL (DOUBLE val) 
                    { type = DL_DOUBLE; size = 0; elem_size = 0; value.double_val = val; } 
    DLC_VAL (DL_SET_TYP *val) 
                    { type = DL_SET; size = 0; elem_size = 0; value.set = val; } 
    DLC_VAL (DL_STR_TYP *val) 
                    { type = DL_STRING; size = 0; elem_size = 0; value.string = val; } 
    DLC_VAL (DL_LIST_TYP *val) 
                    { type = DL_LIST; size = 0; elem_size = 0; value.list = val; } 
    DLC_VAL (DL_VAL_TYP t, LCOUNT esize, VOID *arr) 
                    { type = t; elem_size = esize; size = *(LWORD *)arr; value.array = arr; }
    VOID convert (BOOL &val,   STS & = sts_die);
    VOID convert (LCOUNT &val, STS & = sts_die);
    VOID convert (FLOAT &val,  STS & = sts_die);              
    VOID convert (DOUBLE &val, STS & = sts_die);
    VOID convert (TEXT  *val, STS & = sts_die);  
    VOID convert_fmt (TEXT  *val,  FMT_REC *fmt, STS & = sts_die);  
    } ; 
 
#endif
