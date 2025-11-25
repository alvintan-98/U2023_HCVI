/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  tc_bif_structs.h   --   Structs and constants all bifs can use
 *
 *  REVISION HISTORY:
 *
 *  02-10-02    phu     Alignment proj: fixing TC_STACK_* types
 *  00-03-17    pssm    SPR LTXun09978 - created DATA_TYPE_FLAG
 *  97-04-01    gjr     Aligned structs
 *  96-11-13    gjr     Changed TC_STACK_ARRAY to TC_STACK_WORD_ARRAY.
 *                      Also added some documentation.
 *  96-08-20    gjr     Created file to deal with inventory bifs
 */

#ifndef TC_BIF_STRUCTS_H
#define TC_BIF_STRUCTS_H

#include "include/ltx_std.h"

#define IMMED  0x80000000    /* The flag indicating pass by value or reference */
#define DATA_TYPE_FLAG 0x40000000 /* The flag indicates that a LCOUNT with the data type is coming in AP */

#define MAX_BD_NAME_LEN 32   /* The maximum name length of any board            */
#define REV_STRING_LEN   3   /* The length of a revision string (null included) */
#define SERIAL_NO_LEN   10   /* The length of the board serial number strings   */
#define YMD_NO_LEN   	10   /* The length of the board time stamp strings   */

/* Constants for the eeprom functions */

#define EE_WORDS        16      /* Number of words in an eeprom */
#define EE_PART_IND	    0
#define EE_REV_IND	    1
#define EE_SERIAL_IND   2
#define EE_VAR_IND      4
#define EE_ALP_IND      6
#define EE_YMD_IND      8       /* year, month, day */


/* These are generic structures which can be used for holding items
 * from the TC stack.  Note that the 'stack_formats' man page should
 * be consulted before using these structs.
 */

/**/
typedef struct
    {
    WORD set_size  /*ALIGN_WORD*/; /* The number of bits in the set plus the extend bit */
    WORD *set_data /*ALIGN_WORD*/; /* 16 bits per each element of the array */
    }
TC_STACK_SET;
#define INIT_NULL_SET  {0,NULL}

typedef struct
    {
    WORD list_size  /*ALIGN_WORD*/;    /* The number of WORDS in the list */
    WORD *list_data /*ALIGN_WORD*/;    /* The array of list data */
    }                            
TC_STACK_LIST;                   
#define INIT_NULL_LIST  {0,NULL}
                                 
typedef struct                   
    {                            
    WORD array_size  /*ALIGN_WORD*/;   /* The number of WORDS in the array */
    WORD *array_data /*ALIGN_WORD*/;   /* The array that holds the data */
    }
TC_STACK_WORD_ARRAY;
#define INIT_NULL_WORD_ARRAY  {0,NULL}

typedef struct
    {
    LWORD  list_size  /*ALIGN_WORD*/;    /* The number of LCOUNTS in the list */
    LCOUNT *list_data /*ALIGN_WORD*/;    /* The array of list data */
    }                            
TC_STACK_LCOUNT_LIST;                   
#define INIT_NULL_LCOUNT_LIST  {0,NULL}
                                 
typedef struct                   
    {                            
    LWORD  array_size  /*ALIGN_WORD*/;   /* The number of LCOUNTS in the array */
    LCOUNT *array_data /*ALIGN_WORD*/;   /* The array that holds the data */
    }
TC_STACK_LCOUNT_ARRAY;
#define INIT_NULL_LCOUNT_ARRAY  {0,NULL}

/**/


#endif /* TC_BIF_STRUCTS_H */



