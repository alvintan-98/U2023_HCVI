/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  Header file for loader
 *
 *  Revision:                
 *              RTP     95-05-11    SPR 6717 Changed MAX_GLB_SYM and MAX_SEG_REF from 2048 to 3072
 *              RTP     91-Oct-18   Changed MAX_OBJ_FILE to 100 from 75
 *              SKIP    01-May-91   Changed MAX_SYM_REF from 2048 to 4096
 *              Ross    04-May-90   Changed MAX_OBJ_FILE to 75 from 50
 *              JEZ     12-Mar-88   Created.
 */

#define TRUE    1
#define FALSE   0      

#define MAX_GLB_SYM      3072
#define MAX_SYM_REF      4096
#define MAX_SEG_REF      3072


#define MAXLEN_SYMBOL_NAME 17       /*  20 chars and \0 */
#define MAXLEN_FILE_NAME  256       /* 255 chars and \0 */ 


/*** loader type ****/

#define FAST_SEQ    1
#define SMART_SEQ   2
#define PPP_SEQ     3


/****** Files *******/

#define START           0
#define END             2

#define MAX_OBJ_FILE    100   /* 50 */

#define OBJECT      1
#define OUTPUT      2
#define TEMP_OUTPUT 3
#define XREF        4
#define INDEX       5
#define TEMP_INDEX  6
#define CADENCE     7
#define PRINT_SYM   8  
#define SMART_OBJ   9

/***** Errors ******/

#define NO_OBJECT_FILES         1
#define OPEN_OBJECT_FILE        2
#define NO_OUTPUT_FILE          3
#define OPEN_TEMP_OUTPUT_FILE   4
#define OPEN_OUTPUT_FILE        5
#define UNDEFINED_SYMBOL        6
#define MULTIPLY_DEFINED_SYMBOL 7
#define NO_LOADER_TYPE          8
#define OPEN_XREF_FILE          9
#define OPEN_TEMP_INDEX_FILE   10
#define OPEN_INDEX_FILE        11
#define OPEN_CADENCE_FILE      12
#define OPEN_PRINT_SYM_FILE    13
#define OPEN_SMART_OBJ_FILE    14
#define PRINT_SYM_SMART        15
#define PRINT_SYM_INDEX        16
#define BAD_OBJECT_FORMAT      17
#define SMART_OBJ_FAST         18

/****** Math operations on global symbols ***********/

#define ADDITION        1
#define SUBTRACTION     2


/**** Structures *****/

typedef struct 
    {
    TEXT            name[MAXLEN_SYMBOL_NAME+1];
    WORD            value;
    BOOL            defined;
    } GLB_SYM, *GLB_SYM_PTR;
 
typedef struct
    {
    WORD            index;
    WORD            address;
    } SYM_REF; 



