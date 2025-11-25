/*
 * ltx_lib.h - include file defining data types and macros common to LTX libraries
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *   OS        date      
 *  rev.   (yy-mm-dd)   engineer    comments
 *  5.4     96-04-02    sherryl     Created.  Based on typedefs and structures 
 *                                  originally in dlog_access.h .
 */

#ifndef LTX_LIB_H
#define LTX_LIB_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

/* Define TRUE and FALSE if they are not already known */ 
#ifndef TRUE 
#define TRUE 1 
#endif 
#ifndef FALSE 
#define FALSE 0 
#endif

typedef unsigned int LTX_STAT; /* standard return status */

/* Maximum lengths.  Don't forget to add 1 for the terminating
 * null byte when declaring variables! 
 */
#define MAX_CADENCE_STRING_LEN  255
#define MAX_LINE_LEN            1024
#define MAX_PATH_LEN            1024
#define MAX_ENV_LEN             1019  /* C shell limits the maximum length of an environment/global variable is 1019 characters. */
#define MAX_TESTER_LEN          256
#define MAX_VARIABLE_NAME_LEN   32

/* List the standard data type for the entire system. */
enum _LTX_VAL_TYP  
    {  
    BLAH_NO_TYPE,
    LTX_WORD,                        /*  word                */
    LTX_LWORD,                       /*  long word           */
    LTX_INTEGER,                     /*  integer             */
    LTX_SHORT,                       /*  short               */
    LTX_SET,                         /*  set                 */
    LTX_LIST,                        /*  list                */
    LTX_FLOAT,                       /*  float               */
    LTX_DOUBLE,                      /*  double              */
    LTX_STRING,                      /*  string              */
    LTX_BOOLEAN,                     /*  boolean             */
    LTX_CONSTR,                      /*  constant string     */
    LTX_WORD_ARR,                    /*  array of words      */
    LTX_LWORD_ARR,                   /*  array of long words */
    LTX_INT_ARR,                     /*  array of integers   */
    LTX_SHORT_ARR,                   /*  array of shorts     */
    LTX_FLT_ARR,                     /*  array of floats     */
    LTX_DBL_ARR,                     /*  array of doubles    */
    LTX_SET_ARR,                     /*  array of sets       */
    LTX_LIST_ARR,                    /*  array of lists      */
    LTX_BOOL_ARR,                    /*  array of booleans   */
    LTX_STR_ARR                     /*  array of strings    */   
    }; 

typedef enum _LTX_VAL_TYP LTX_VAL_TYP;

 /* value of a set */ 
typedef struct struct_LTX_SET_TYP { 
    unsigned short  len;    /* length of the set (bits)                   */
    unsigned short  val[1]; /* first word of bits in the set, the         */ 
                            /* number of words present is (len + 15) / 16 */
    } LTX_SET_TYP; 

/* value of a list */
typedef struct struct_LTX_LIST_TYP { 
    unsigned short  len;    /* length of the list in words        */
    unsigned short  val[1]; /* first word in the list, there will */
                            /* be len words in the list           */
    } LTX_LIST_TYP;

/* value of a string (lstring) */
typedef struct struct_LTX_STR_TYP { 
    unsigned char   maxlen; /* maximum length of string in characters  */
    unsigned char   len;    /* actual length of string in characters   */ 
    char            val[2]; /* First two bytes in the string, there    */
                            /* are len actual characters in the string.*/ 
                            /* Strings are always padded so that they  */
                            /* are word aligned and null terminated    */    
    } LTX_STR_TYP;   
/*
 * Generic  data value
 */
typedef struct struct_LTX_VAL { 
    union { /* seems no endian issue */
        unsigned short  bool_val;       /* boolean      */
        short           short_val;      /* short        */
        unsigned short  word_val;       /* word         */
        signed int            int_val;        /* integer      */
        unsigned int   long_val;       /* long word    */
        float           float_val;      /* float        */
        double          double_val;     /* double       */
        LTX_SET_TYP     *set;           /* set          */
        LTX_STR_TYP     *string;        /* string       */
        LTX_LIST_TYP    *list;          /* word list    */
        void            *array;         /* all arrays   */
        } value;
    LTX_VAL_TYP type;      /* value type                           */
    signed int        size;      /* size of array in bytes, (otherwise 0)*/
    signed int        elem_size; /* size of each elem (arrays only)      */
    } LTX_VAL;                                        

#ifdef  _LTX_CXX
    }
#endif

#endif
