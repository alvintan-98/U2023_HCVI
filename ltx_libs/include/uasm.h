/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  Header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              Skip    16-Aug-90       Increased MAX_LABELS and MAX_REFS to 384 to allow
 *                                      more labels and external references.
 *              10-Aug-87   Ross Created
 */

#define TRUE    1
#define FALSE   0      

#define FINISHED 1

#define DEFAULT 1

#define DOT_CHAR          '.'
#define COMMENT_CHAR      ';'     
#define CONTINUATION_CHAR '\\'  /* Single back slash char */
#define EXPRESSION_CHAR   '#'   /* In assembler means evaluate */
#define RADIX             '#'
#define LLIST_CHAR        '{'
#define RLIST_CHAR        '}'
#define OPTIONAL_CHAR     '|'
#define L_AOF_CHAR        '['
#define R_AOF_CHAR        ']'
#define AOF_CHAR          '?'

#define MAXLEN_AOF_LIST 20      /* Assumes max 20 tkns in AOF list */

#define LIST_LINE_SPACING 5

#define MAX_MACHINE_SIZES 4
#define MAX_$_NAMES       15
#define MAX_DOLLAR_NAMES 15 /* this is a hack to deal with compile problems in
                               referencing MAX_$_NAMES */
#define MAX_LABELS       384 
#define MAX_REFS         384

#define MAX_LENGTH  255
#define BUF_SIZ  	256

#define MAXLEN_SYMBOL_NAME 17  /* 17 chars and \0 */

#define HEADER 			1
#define END_OF_PROGRAM  -1

#define MAX_REPT      4
#define MAX_MAC       12 

#define NUM_MAC_ARGS_PASSED_CHAR  'M'

#define BLANK   	' '
#define COLON   	':'
#define COMMA   	','    
#define STOP_CHAR   '_'

#define ARGS_OUT_OF_SEQ -1

#define MAXLEN_EXP 		40   

#define MAXLEN_REPL_BUFFER 33

#define MAX_SUB_PARAMS  20    /* maximum number of subst params for macro */
#define ABOVE_ASCII  		255
#define LABEL        		ABOVE_ASCII + 1
#define EXPR         		LABEL + 1

/* LABEL TYPES */

#define EXPT         -1
#define IMPT         -2
#define LOCAL         0


#define INCOMPLETE          -1

/**** different types    *******/
#define PROG_TOKEN          200
#define END_OF_PROG         PROG_TOKEN + 1
#define CMMD                PROG_TOKEN + 2     
#define DOT_CMMD            PROG_TOKEN + 3
#define COMMENT             PROG_TOKEN + 4
#define MAC                 PROG_TOKEN + 5
#define SPEC_CONSTANT       PROG_TOKEN + 6


/* directive for ftell */
#define BEGINNING   0
#define FROM_END    2

#define ZERO_OFFSET 0

/**** Files ******/

#define SOURCE        1
#define OBJ_FILE      2
#define NAME_FILE   102
#define SPEC_FILE     3
#define EXP_FILE      4     /* expanded file used by 2nd pass */
#define LIST_FILE     5
#define MAC_FILE      6
#define INCLUDE_FILE  7
#define TEMP_MAC_FILE 8     /* file that contains expanded macro */
#define XREF_FILE     9     

#define SYM_TABLE_SIZE   2003 /* size of symbol table */  

#define MAJOR_INDEX 0

typedef struct 
    {
    TEXT   name[MAXLEN_SYMBOL_NAME+1];
    COUNT  type;
    COUNT  uasm_class;
    LCOUNT value;
    }  SYM_TABLE, *SYM_PTR;
                                                    
typedef struct 
    {
    TEXT   name[MAXLEN_SYMBOL_NAME+1];
    LCOUNT value;
    }  HASH_TABLE, *HASH_PTR;

typedef struct 
    {
    TEXT  param[MAXLEN_EXP];
    }  PARAM, *PARAM_PTR;

typedef struct
    {
    COUNT max_tokens;
    COUNT source_index;
    COUNT tokens_used;
    TEXT *eq;
    TEXT *default_eq;
    } LIST,*LIST_PTR;

typedef struct
    {
    COUNT count;
    LCOUNT offset;
    COUNT line_no;
    } REP, *REP_PTR;    

typedef struct
    {
    LCOUNT *value;
    COUNT  *uasm_class;
    TEXT  **sym_name;
    } LINE, *LINE_PTR;          


typedef struct 
    {
   SYM_PTR sym_ptr;
   WORD    addr;
   } REF ,*REF_PTR;

