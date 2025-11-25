/******************************************************************
 *
 * This is include file that can be used with Cadence Calling C
 * library to evaluate input paramaters and generate error
 * codes. Look at apps wiki page for instructions on it's use.
 *
 */

#ifndef CCC_CODES_H
#define CCC_CODES_H

#include "c_library.h"

// Codes for testing flag field of LTX_CADENCE_C_STRUCT (see c_library.h)

#define IS_BOOLEAN_ARRAY      (LTX_IS_ARRAY+LTX_IS_BOOLEAN)
#define IS_INTEGER_ARRAY      (LTX_IS_ARRAY+LTX_IS_INTEGER)
#define IS_SHORT_ARRAY        (LTX_IS_ARRAY+LTX_IS_SHORT)
#define IS_WORD_ARRAY         (LTX_IS_ARRAY+LTX_IS_WORD)
#define IS_UNSIGNED_ARRAY     (LTX_IS_ARRAY+LTX_IS_UNSIGNED)
#define IS_FLOAT_ARRAY        (LTX_IS_ARRAY+LTX_IS_FLOAT)
#define IS_DOUBLE_ARRAY       (LTX_IS_ARRAY+LTX_IS_DOUBLE)

#define IS_BOOLEAN_POINTER    (LTX_IS_POINTER+LTX_IS_BOOLEAN)
#define IS_INTEGER_POINTER    (LTX_IS_POINTER+LTX_IS_INTEGER)
#define IS_SHORT_POINTER      (LTX_IS_POINTER+LTX_IS_SHORT)
#define IS_WORD_POINTER       (LTX_IS_POINTER+LTX_IS_WORD)
#define IS_UNSIGNED_POINTER   (LTX_IS_POINTER+LTX_IS_UNSIGNED)
#define IS_FLOAT_POINTER      (LTX_IS_POINTER+LTX_IS_FLOAT)
#define IS_DOUBLE_POINTER     (LTX_IS_POINTER+LTX_IS_DOUBLE)

#define SCALAR_MASK_BITS      (LTX_IS_POINTER+LTX_IS_ARRAY)

#define BOOLEAN_SCALAR_MASK   (SCALAR_MASK_BITS+LTX_IS_BOOLEAN)
#define INTEGER_SCALAR_MASK   (SCALAR_MASK_BITS+LTX_IS_INTEGER)
#define SHORT_SCALAR_MASK     (SCALAR_MASK_BITS+LTX_IS_SHORT)
#define WORD_SCALAR_MASK      (SCALAR_MASK_BITS+LTX_IS_WORD)
#define UNSIGNED_SCALAR_MASK  (SCALAR_MASK_BITS+LTX_IS_UNSIGNED)
#define FLOAT_SCALAR_MASK     (SCALAR_MASK_BITS+LTX_IS_FLOAT)
#define DOUBLE_SCALAR_MASK    (SCALAR_MASK_BITS+LTX_IS_DOUBLE)

#define IS_BOOLEAN_SCALAR     (LTX_IS_BOOLEAN)
#define IS_INTEGER_SCALAR     (LTX_IS_INTEGER)
#define IS_SHORT_SCALAR       (LTX_IS_SHORT)
#define IS_WORD_SCALAR        (LTX_IS_WORD)
#define IS_UNSIGNED_SCALAR    (LTX_IS_UNSIGNED)
#define IS_FLOAT_SCALAR       (LTX_IS_FLOAT)
#define IS_DOUBLE_SCALAR      (LTX_IS_DOUBLE)

#define STRING_MASK           (LTX_IS_VALUE+LTX_IS_STRING+LTX_IS_ARRAY)
#define IS_STRING_CONSTANT    (LTX_IS_VALUE+LTX_IS_STRING)
#define IS_STRING_VARIABLE    (LTX_IS_STRING)
#define IS_ANY_STRING         (LTX_IS_STRING)

//Codes to index into param array of LTX_CADENCE_C_STRUCT

#define PAR1         0
#define PAR2         1
#define PAR3         2
#define PAR4         3
#define PAR5         4
#define PAR6         5
#define PAR7         6
#define PAR8         7
#define PAR9         8
#define PAR10        9
#define PAR11       10
#define PAR12       11
#define PAR13       12
#define PAR14       13
#define PAR15       14
#define PAR16       15
#define PAR17       16
#define PAR18       17
#define PAR19       18
#define PAR20       19

// Typical err or codes that may be returned by library function
// You should add to or customize this enum for the error codes your 
// library may return.
enum
{
    STS_OK=0,
    SOCKET_ERROR=1,
    SETSOCKOPT_ERROR=2,
    BIND_ERROR=3,
    ACCEPT_ERROR=4,
    MALLOC_FAILED=5,
    DEBUG_LOG_ERROR=6,
    DEBUG_ALREADY_OPEN=7,
    INVALID_STRING=8,
    ARRAY_SIZE_NOT_VALID=9,
    LAST_ERROR_CODE=25
};

// Codes to be returned to indicate which paramater is bad. 100 is 1st paramater, 2000 is 20th parameter
// Typically added to Parameter fault codes below to indicate what error.
// For example 
//      return PAR1E+NOTinteger_array 

#define PAR1E      100
#define PAR2E      200
#define PAR3E      300
#define PAR4E      400
#define PAR5E      500
#define PAR6E      600
#define PAR7E      700
#define PAR8E      800
#define PAR9E      900
#define PAR10E    1000
#define PAR11E    1100
#define PAR12E    1200
#define PAR13E    1300
#define PAR14E    1400
#define PAR15E    1500
#define PAR16E    1600
#define PAR17E    1700
#define PAR18E    1800
#define PAR19E    1900
#define PAR20E    2000

//Paramater fault codes
#define NOTboolean_array      00
#define NOTinteger_array      01
#define NOTshort_array        02
#define NOTword_array         03
#define NOTunsigned_array     04
#define NOTfloat_array        05
#define NOTdouble_array       06
//Leave space to expand codes

#define NOTboolean_scalar     20
#define NOTinteger_scalar     21
#define NOTshort_scalar       22
#define NOTword_scalar        23
#define NOTunsigned_scalar    24
#define NOTfloat_scalar       25
#define NOTdouble_scalar      26
//Leave space to expand codes

#define NOTboolean_ptr        40
#define NOTinteger_ptr        41
#define NOTshort_ptr          42
#define NOTword_ptr           43
#define NOTunsigned_ptr       44
#define NOTfloat_ptr          45
#define NOTdouble_ptr         46
//Leave space to expand codes

#define NOTstring             97
#define NOTstring_variable    98
#define NOTcorrect_array_size 99 //Last code

#define LAST_PARM_ERROR_CODE  (PAR20E+NOTcorrect_array_size)

#endif //ERR_CODES_H
