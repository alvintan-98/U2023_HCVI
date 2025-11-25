/*      Status Display List Structures
 *
 *      Requirements:
 *            include/lex.h
 *            include/symbol.h
 *            include/ltx2.h
 *            include/screen.h
 *            include/sd_line.h
 *
 *  ------------------------------------------------------------------------
 *             Copyright 1984 - 1994, LTX Corporation, Westwood, MA
 */ 
/*  Revision:
 *  02-05-21   ming  Changed SYMBOL_LIST to use LL. -- ALIGNMENT project
 *  02-05-16   ming  Changed P_LIST to use LL. -- ALIGNMENT project
 *  00-11-01   yam     Added "add/del -tmlocal sms/dpro support" LTXun11457
 *  95-05-01   jfs   Added WHICH_NONE as default initializer type for STA_TYP
 *                      'which' fields structs allocated in add, sd_delete, 
 *                      examine and sd_format. spr6375 UMR from Purify.
 *  03-Aug-94  jfs   Completed type definitions for use with GDB
 *  06-May-94  bsa   Changed copyright date.
 *                     Reformatted so things fit nicely in 80 columns
 *  02/15/94   alski   Renamed the struct head to struct head_t
 *                     since this colides with "head" at other
 *                     scopes and causes problems on some
 *                     compilers.
 *  02/15/91    EYM     Created this file by extracting '#define SET 3'
 *       from statpage.h  . #define SET     3
 *  05/15/89    JRH     Added constant array slices.
 *  05/08/89    JRH     Add graph types for Semicon.
 *  06/20/88    JRH     Add the plotter to status display.
 */

#ifndef STATPAGE_TYPE_H                   
#define STATPAGE_TYPE_H                   

#include "include/sms.h"
#include "include/tc_cmd_structs.h"
#include "include/dpro_var.hxx"
#include "include/ll.hxx"

#define MAX_PG_WIDTH    80
#define MAX_PR_SZ       258 
#define MAX_HW_LEN      75
#define MAX_FORMAT_LEN  40

#define WHICH_NONE  0
#define HWR         1
#define GLBL        2
#define STATIC      3
#define LOCAL       4
#define TYPENAME    5
#define TMLOCAL     6
#define CLASS       7
#define TMETHOD_ARG 8

#define SHRT_FW     0
#define INT_FW      0
#define WRD_FW      0
#define LWRD_FW     0
#define FLT_FW      0
#define BOOL_FW     1
#define STR_FW      12
#define TOK_RVAL    (TOK_INT + TOK_REAL + TOK_QSTRING + TOK_ID)
 
#define ADD     1
#define DELETE  2
   /*#define SET     3  -- If you want this too, include "statpage.h"
    *       instead of this file.
    */
#define EXAMINE 4
#define FORMAT  5

#define SD_UNDEFINED    0
#define SD_PLOT         1
#define SD_TEXT         2
#define SD_HTML         3


/*
    ARRAY_INFO is a package of array information.  Its presence
 or absence, as the case may be, is illustrated by the following 
 chart:
                  
                array_info_ptr            symbol->typ.dim
--------------------------------------------------------------
non array     |   NO                |     NO
              |                     |
--------------------------------------------------------------
entire array  |   NO                |     YES
refs.         |                     |
-------------------------------------------------------------- 
singular arr. |   YES               |     YES get_arr_offset 
refs.         |                     |         returns dim = 0
--------------------------------------------------------------
array vectors |   YES               |     YES get_arr_offset
              |                     |         returns dim = dim->next
-------------------------------------------------------------- 

    NOTE:  it is important to understand when this structure
 is associated with a variable because it is the only way, at
 present, to distinguish between non-array references, entire
 array references, and partial array references (i.e. either
 singular elements or vectors) for the purposes of display or
 requesting bytes from the tc.
*/
/* forward refs. */
typedef struct symbol_list      SYMBOL_LIST;
typedef struct httab            HTTAB;
typedef struct symbol_list_head SYMBOL_LIST_HEAD;
typedef struct active_list      ACTIVE_LIST;

typedef struct TML_attribute    TML_ATTRIBUTE ;
typedef struct TML_atom         TML_ATOM ;
typedef struct TML_symbol       TML_SYMBOL ;
typedef struct TML_list         TML_LIST ;
typedef struct tml_symbol_list_head TML_SYMBOL_LIST_HEAD;

/* Used to convert bytes to an appropriate type */ 

typedef union _types_typ { /* hard to track the code; seems no endian issue */
        FLOAT   flt;
        WORD    shrt;
        LWORD   lng;
        BYTE    byte_arr[8]; 
      } types_typ;

typedef struct _types
    { 
      union _types_typ typ;
    } TYPES;
     
typedef struct array_info 
    {
    TEXT index[100]; /* the string, entire or partial (in the
                                   case of vectors, of the index  */
    } ARRAY_INFO;

typedef struct loc_info LOC_INFO;

struct P_LIST : public LL_ENTRY
{
    WORD pin_no;
    WORD swch;
    P_LIST() {pin_no=0; swch=0;}
    ~P_LIST() {}
    INT  compare ( const LL_ENTRY *entry )
        {
        if ( pin_no >= ((CAST_OK P_LIST*) entry)->pin_no)
            return 0;
        else
            return 1;
        }
    //aln_rebase -- to get rid of WS6 warnings
    virtual INT compare (INT i)
        {return LL_ENTRY::compare(i);}
    virtual INT     compare (const char *txt)
        {return LL_ENTRY::compare(txt);}
    virtual INT compare (VOID *value, WORD num)
        {return LL_ENTRY::compare(value, num);}

};
DEFINE_LL ( P_LIST );

typedef struct hw_list HW_LIST;
struct hw_list 
    {
    P_LIST_LL  plst;
    WORD master_switch;
    };

typedef union _sta_typ_union /* no endian issue */
   {
   SYMBOL      *sym;       /* ptr to symbol                    */
   HTTAB       *hw;        /* ptr to hardware status info      */
   LOC_INFO    *loc_var;   /* ptr to local variable info       */
   TML_LIST    *tmlocal;   /* ptr to list of tmlocal           */
} STA_TYP_UNION;

typedef struct _sta_typ 
    {
    STA_TYP_UNION typ;
    LEX_VAL base_type;  /* base type for user defined default formats */
    COUNT   which;      /* tells if global or local sym or hwre   */
    WORD command; /* command being executed           */
    HW_LIST hdwr;
    } STA_TYP;
         
struct symbol_list : public LL_ENTRY
{
    /*    SYMBOL_LIST   *next; */        /* pointer to next node in list   */
    STA_TYP *sym_tab_entry;      /* pointer to status type  info   */
    COUNT   field_width;      /* display width for symbol value */
    COUNT   decimal_places;      /* decimal places if real number  */
    COUNT   integer_places;      /* intger field size              */
    COUNT   base;       /* number base                    */
    TEXT    format_buf[MAX_FORMAT_LEN]; /* holds converted ascii number   */
    WORD unit_mod;      /* unit modifier                  */
    WORD flags;         /* formatting flags               */
    ARRAY_INFO *arr_only;     /* filled if an array             */
    LCOUNT  tc_value;      /* offset to value from tc        */
    LWORD   size;       /* size of value (in bytes)       */
    COUNT   graph_num;     /* graph number for plots         */
    WORD graph_type;    /* graph type for plots           */
    COUNT   bit_width;     /* # of bits for patterns         */
    LCOUNT  low_index;     /* start of array slice           */
    LCOUNT  high_index;    /* end of array slice             */
    LWORD   tmod_id;       /* Test Method Id */

    TML_ATTRIBUTE *tmlocal ;   /* Data for TMLocal           */

    symbol_list()
        {
        sym_tab_entry = NULL;
        field_width = 0;
        decimal_places = 0;
        integer_places = 0;
        base = 0;
        format_buf[0] = '\0';
        unit_mod = 0;
        flags = 0;
        arr_only = NULL;
        tc_value = 0;
        size = 0;
        graph_num = 0;
        graph_type = 0;
        bit_width = 0;
        low_index = 0;
        high_index = 0;
        tmlocal = NULL;
        }
    ~symbol_list() {}
} ;

DEFINE_LL (SYMBOL_LIST);

struct loc_info 
    {
    PROC_INFO   *pinfo;    /* ptr. to procedure info. ie. proc num. */
    SYMBOL_LIST_LL   s;      /* ptr. to local var. symbol info        */
    COUNT   no_of_vars; /* no. of vars in procedure              */
    };
                             
struct symbol_list_head
{
    SYMBOL_LIST_LL   head_item;    /* pointer to symbol list         */
    COUNT   max_name_len;     /* maximum name length            */
    COUNT   max_integer_size; /* maximum length integer         */
    COUNT   max_decimal_places;  /* maximum number decimal places  */
    COUNT   no_of_vars;    /* no. of vars. in list           */

    symbol_list_head()
        {
        max_name_len = 0;
        max_integer_size = 0;
        max_decimal_places = 0;
        no_of_vars = 0;
        }
    ~symbol_list_head(){}
        
} ;


struct tml_symbol_list_head 
    {
        TML_LIST   *head_item;          /* pointer to symbol list       */
        COUNT       max_name_len;       /* maximum name length          */
        COUNT       max_integer_size;   /* maximum length integer       */
        COUNT       max_decimal_places; /* maximum number decimal places*/
        COUNT       no_of_vars;         /* no. of vars. in list          */
    } ;

struct active_list 
    {
    ACTIVE_LIST   *next;      /* pointer to next active var.    */
    SYMBOL_LIST   *active_var;   /* active symbol                  */
    };

typedef struct head_t HEAD;
struct head_t 
    {
    SYMBOL_LIST_HEAD     *glob_hd_ptr;      /* pointer to  global head ptr     */
    SYMBOL_LIST_HEAD     *loc_hd_ptr;       /* ptr to list of lists for locals */
    SYMBOL_LIST_HEAD     *hw_hd_ptr;        /* pointer to hardware head ptr    */
    TML_SYMBOL_LIST_HEAD *tml_hd_ptr;       /* ptr to list of tmlocals         */
    SYMBOL_LIST_HEAD     *class_hd_ptr;     /* pointer to class head ptr       */
    SYMBOL_LIST_HEAD     *tmethod_hd_ptr;   /* pointer to tmethod arg head ptr */
    };

typedef struct type_list 
    {                  /* union of different types       */
    union { /* hard to track the code; seems no endian issue */
        WORD   booln;
        WORD   wrd;
        COUNT  shrt;
        LCOUNT intgr;
        LWORD  lwrd;
        DOUBLE dbl;
        FLOAT  flt;
        BYTE   byte_arr[8];
        TEXT   str[MAX_PR_SZ];
        } type;
    } TYPE_LIST;
                         
/* A list of integer values for sets */
 
typedef struct int_list
    {
    struct int_list  *next;
    COUNT      val;
    } INT_LIST; 
      
/* associates a symbol table type with a string.
   
   As part of TDEF.base_typ conversion from WORD to
   BASE_TYP (essentially LWORD) the member "typ" needed
   to be converted from COUNT (WORD) to BASE_TYP.
 */
typedef struct _con_typ
    {
    const char    *str;
    BASE_TYP   typ;
    } con_typ;

/* struct for user-defined default formats */
typedef struct _def_format
    {
    COUNT   field_width;   /* display width for symbol value */
    COUNT   decimal_places;   /* decimal places if real number  */
    COUNT   base;    /* number base                    */
    WORD flags;      /* formatting flags               */
    WORD unit_mod;   /* unit modifier                  */
    } DEF_FORMAT;

typedef struct temp_link TEMP_LINK;
struct temp_link 
    {                 /* generic linked list manipulator */
    TEMP_LINK  *next;
    } ;                             

/*
 *     T M   L o c a l    P r o j e c t
 */
#define TML_MAX_LINE_SIZE MAX_STR_LEN + TAG_SIZE

#define TML_TYPE_NULL         0x0001        /* ()       */
#define TML_TYPE_TEXT         0x0002        /* ("atom") */
#define TML_TYPE_LIST         0x0004        /* ( () )   */
#define TML_TYPE_SYM          0x0008        /* ( atom ) */
#define TML_TYPE_TC_VAR_INFO  0x0010        /* ( atom ) */
#define TML_TYPE_DPRO_VAR_INFO 0x0020       //for DPRO variable


/* TML Errors */
#define TML_ERROR       0x0001        /* General Error */

//for DPRO variables, I really should put pin group name into the TML_attribute
//structure
struct TML_attribute 
   {
       WORD               tmid    ;
       TEXT               pingroup[TML_MAX_LINE_SIZE];
       TEXT               modulename[TML_MAX_LINE_SIZE];
       TEXT               varname[TML_MAX_LINE_SIZE];
   } ;


struct TML_list
   {
       TML_ATOM           *fst_atom ;
       TML_ATOM           *lst_atom ;
       TML_ATTRIBUTE      *attribute ;     
       WORD               return_code ;
       // pinname
       TEXT                pinname[MAX_STR_LEN+1];
       LCOUNT              site ;
   } ;


struct TML_symbol
   {
       TML_ATTRIBUTE      *tmlocal   ;               
       SYMBOL_LIST_LL      symlist   ;
} ;

struct TML_TC_VAR_INFO
   {
       TEXT                str[TML_MAX_LINE_SIZE] ; 
       TC_VAR_INFO         varinfo      ;
} ;



//since each atom of DPRO can only be one of these, I should actually make it as
//a union, otherwise it is a waste of memory. DproVars is defined in dpro_var.hxx
struct TML_DPRO_VAR_INFO
{
    char     *pingroup;   //the pin group name
    char     *module;     //the module name
    DproVars variable;    //the variable
};

//please be understanding about this(these) ugly structures: some uses char[],
//some uses char*, some uses pointer, some uses actual struct
typedef union TML_body_union /* no endian issue; type is checked */
   {
       TEXT                str[TML_MAX_LINE_SIZE] ;       /* TML_TYPE_TEXT */
       TML_TC_VAR_INFO     info      ;                //TC var info for SMS
       TML_DPRO_VAR_INFO   dpro;                      //dpro variable info
       TML_LIST            *list              ;       /* TML_TYPE_LIST */
       TML_SYMBOL          *sym                ;       /* TML_TYPE_SYM  */
   } TML_BODY_UNION ;


//for DPRO variables, the atoms will have: pin group, module and variable, the
//current data structure has large waste of memory
struct TML_atom
   {
       TML_ATOM           *next_atom ;
       TML_ATOM           *prev_atom ;
       WORD                return_code ;
       TEXT                pinname[MAX_STR_LEN+1];
       LCOUNT              site ;
       /* ATOM */
       WORD                atom_type ;
       TML_BODY_UNION      atom_body ;
   } ;



#endif /* #ifndef STATPAGE_TYPE_H */







