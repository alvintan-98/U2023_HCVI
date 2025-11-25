/* Symbol_defs.h
 *
 *         REVISION HISTORY  : most recent first 
 *
 *  02-06-10    phu     Redefined SYMBOL data type from structure to class def.
 *                      Defined SYMBOL_LL linked list class.
 *  02-04-05    phud    Removed ALIGN_WORD/ALIGN_BYTE macros from struct defs.
 *                      Removed T_SET, LIST, LSTR struct definitions and
 *                      used the ones already defined in gen_ltx2.h instead.
 *  97-08-22    jtao    Moved the declaration from symbol.h to symbol_defs.h.
 *  96-09-09    sherryl SPR 4422 - Added warnings about matching ltx_lib.h defines.
 *  95-07-26    jfs     Made search_tab () public for CCC Status Displays spr 6975.
 *  08-04-94    Ken     +-------------  WARNING ----------------------------------------+
 *                      | There is a file gen_ltx2.h that defines structs that need     |
 *                      | to match identically to the set list & string structs here.   |
 *                      | IF YOU CHANGE THESE, CHECK THAT FILE!                         |
 *                      +---------------------------------------------------------------+
 *  05-20-94   alski    Changed the VALS union such that it can be viewed in gdb.
 *  06-23-92    SKip    Added new compound type ST_UNS for unsigned types, 
 *                          lword or word. For SPR# 306 in SR4.4.
 *  12-18-91    FLB     Changed MAX_STR_LEN from 256 to 255 because it 
 *                          must be stored in a BYTE of Cadence STRING struct's.
 *                      Added MAX_C_STR_LEN to be used where NULL terminated 
 *                          'C' strings are declared and used.
 *  08/22/90    JHP     Added CONF_ONLY to possible tdef->hi values so 
 *                          that a type can match only conformant arrays
 *  05/17/90    JHP     Added support for slices and conformant arrays
 *  10/02/89 NDG+ALEX   Added ST_TMID    
 *  03/14/89    NDG     Added ST_MULTIPLY_RESOLVED  
 *  02/28/89    NDG     Added ST_IFF for for interface function symbols
 *                          ( on_start, etc )
 *  02/20/89    JTM     CHANGED MAX_NUM_LEN to 256 instead of 24
 *  02/08/89    JTM     Added label type which is incompatible with all other
 *                          Cadence types and may only be used in special contexts
 *  07-21-88    JTM     Added flag to indicate that a symbol is a label
 *  06-15-88    JTM     Added multiple declarations on a line causing 
 *                          active_decl to be insufficient
 *  04-19-88    NDG     Add ST_SHORT
 */

/* Note: I believe the structs defined in this file is only used by led(ltx2, etc)
   subsystem, so there's really no need for alignment or pack - yux
*/

#ifndef SYMBOL_DEFS_H 
#define SYMBOL_DEFS_H 

#include "include/lex_defs.h"
#include "include/vti_dseg.h"
#include "mtplib/ev_type.h"
#include "include/gen_ltx2.h"
#include <stdlib.h>

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
#include "include/ll.hxx"
extern "C" {
#endif

typedef struct sym_list  SYM_LIST;
typedef struct stmt_list STMT_LIST;
typedef struct stmt_sym_list STMT_SYM_LIST;
typedef LTX2_SET T_SET;
typedef LTX2_LIST LIST;
typedef LTX2_LSTR LSTR;


/* Forward declaration for SYMBOL data type */
#ifdef _LTX_CXX
    class SYMBOL;     
#else
    typedef struct symbol SYMBOL;
#endif

    
/* Symbol hash table */ 
#define HSIZE        32      /*** HSIZE must always be a power of 2! ***/
typedef SYMBOL *HASHTAB[HSIZE];

/*
+-------------------------  WARNING --------------------------------+
|  The file include/ltx_lib.h, which gets shipped as part of the    |
|  of the LTX OS for use with the tester and dlog access libraries, |
|  has some defines which must match defines in this internal file  |
|  exactly.                                                         |
|                                                                   |
|  If you change one of these defines below, you MUST change the    |
|  corresponding define in ltx_lib.h!                               |
|                                                                   |
|  Here is the list of matches:                                     |
|  in this file(see below)      in ltx_lib.h                        |
|  -----------------------      ----------------------------        |
|  MAX_TC_NAME_LEN              MAX_VARIABLE_NAME_LEN               |
|  MAX_STR_LEN                  MAX_CADENCE_STRING_LEN              |
|                                                                   |
+-------------------------  WARNING --------------------------------+
*/
/* Internal Maximums */
/* Note that MAX_STR_LEN must be stored in a BYTE so 255 is MAX!!! */

#ifdef MAX_TC_NAME_LEN
#undef MAX_TC_NAME_LEN
#endif
#define MAX_TC_NAME_LEN    32

#define MAX_NUM_LEN       256
#define MAX_STR_LEN       255
#define MAX_C_STR_LEN     256
#define MAX_SET_LEN     32767
#define MAX_LIST_LEN    16000


#ifndef MIN_SHORT
#define MIN_SHORT    -32768
#endif
            
#ifndef MAX_SHORT
#define MAX_SHORT    32767
#endif

#ifndef MIN_INT            
#define MIN_INT        -2147483648 
#endif
 
#ifndef MAX_INT      
#define MAX_INT        2147483647 
#endif

#ifndef MIN_WORD
#define MIN_WORD    -65536
#endif
 
#ifndef MAX_WORD
#define MAX_WORD    65535
#endif

#ifndef MIN_LWORD
#define MIN_LWORD    -4294967296.0
#endif
 
#ifndef MAX_LWORD
#define MAX_LWORD    4294967295.0
#endif

/* Forward declare some struct types for pointers */

typedef struct proc          PROC;        /* struct proc defined in "ltx2.h" */
typedef struct e_term        E_TERM;      /* struct e_term defined in "ltx2.h" */
typedef struct func_descr    FUNC_DESCR;  /* struct func_descr defined in "ftab.h" */
typedef struct spec_proc     SPEC_PROC;   /* struct spec_proc defined in "ftab.h" */

/* 
 *  The following hack lets this file be used in both C and C++ worlds.
 *  Only the C++ world uses pointers to classes that are defined in some 
 *  of the data structures below.
 */
#if defined(_LTX_CXX)
    class GSYM;
#else 
    typedef struct gsym_dummy GSYM; 
#endif


#ifdef __cplusplus
    struct STMT;
#else
    typedef struct stmt STMT;
#endif

typedef struct decl_list        DECL_LIST;
typedef struct function_info    FUNCTION_INFO;

/* Type descriptor */

/* The DIM_LIST struct allows for arbitrary array dimensions of
 * any fixed-size data type by treating each dimension of the
 * array as a link in a linked list.
 */
typedef struct dim_list DIM_LIST;
struct dim_list 
    { 
	LCOUNT    hi   ;  /* The max index of this dimension   */
	LCOUNT    size ;  /* The size in bytes of each element */
	DIM_LIST *next ;  /* The next dimension                */
    };
/* Special Values for the limit of dimensions (in dim_list->hi) */ 
#define ANY_HI          0           /* accept any size for this dimension */
#define ANY_DIM         -1          /* accept any size for this and 
                                       subsequent dimensions */ 
#define CONF_ONLY       -2          /* match only a conformant array in this 
                                       dimension */


/**************************************************************************
   Symbol Type structure, TDEF.

   The Base Type, base_typ, was changed for R10 from a WORD to an LWORD to
   make room for the ST_PIN type.  An attempt was made to find all places in
   the system where BASE_TYP was cast to/passed through (etc) a WORD type.
   These occurances were changed to BASE_TYP.
*/
    
typedef LWORD BASE_TYP;
#define NULL_INIT_BASE_TYP 0
    
struct t_tdef
    { 
    BASE_TYP   base_typ; 
    DIM_LIST   *dim;
    union /* no endian issue; it is a fundentmental struct in led */
        {
        GSYM    *gsym;       /* For ST_STRUCT: points to struct's gsym */
        ev_type object_type; /* For ST_OBJECT: object's ev_type (EV_BIN, etc.) */
        };
    };

typedef struct t_tdef TDEF;
#define NULL_INIT_TDEF {NULL_INIT_BASE_TYP, NULL, NULL}
    
/* The following values can be used in a BASE_TYP-type variable.  (Should
 * these be changed to 'const BASE_TYP' instead of using pre-processor
 * macros?)
 */

/* base type flags (flags are necessary because in certain instances 
 * more than one type is valid) 
 *
 * N.B. - the order of flag bits matters! It determines the precedence in
 * which types are coerced (see one_type in include/expr.h)
 */

#define ST_NONE        0x00000000 
#define ST_BOOLEAN     0x00000001
#define ST_INTEGER     0x00000002 
#define ST_LCOUNT      0x00000002   /* Added for symmetry with other types */
#define ST_SHORT       0x00000004
#define ST_WORD        0x00000008
#define ST_LWORD       0x00000010
#define ST_UNSIGNED    0x00000010   /* retained for compatibility */
#define ST_FLOAT       0x00000020
#define ST_DOUBLE      0x00000040
#define ST_STRING      0x00000080
#define ST_SET         0x00000100
#define ST_LIST        0x00000200   /* WORD list ONLY! */
#define ST_GROUP       0x00000400
#define ST_VP_ACC      0x00000800   
#define ST_TYPE_NAME   0x00001000   /* Type name */
#define ST_ENUM        0x00002000   /* Enum */
#define ST_AP          0x00004000   /* AP */
#define ST_TMID        0x00008000   /* TM id constants are defined 
                                       as tmid type */
#define ST_PIN         0x00010000   /* Pin type */
#define ST_PIN_LIST    0x00020000   /* Pin list type */
#define ST_STRUCT      0x00040000   /* Struct */
#define ST_OBJECT      0x00080000   /* Object */
#define ST_IO_FORMAT   0x00100000   /* IO Format */
#define ST_PIN_GROUP   0x00200000   /* Pin group */

/* Put new types before the modifiers */
#define ST_CONST       0x20000000   /* Const (read-only) modifier--can be or'ed
                                       with other types */
#define ST_ARRAY_OF    0x40000000   /* "array of" modifier--can be or'ed
                                       with other types */
#define ST_MULTISITE   0x80000000   /* Multisite modifier--can be or'ed 
                                       with other types */

/* Symbol type combinations */
#define ST_UNS         (ST_WORD | ST_LWORD)     /* Unsigned types */
#define ST_LONG        (ST_INTEGER | ST_LWORD)

#define ST_INT         (ST_INTEGER | ST_LWORD | ST_SHORT | ST_WORD) 
#define ST_REAL        (ST_FLOAT | ST_DOUBLE)
#define ST_NUMERIC     (ST_INT | ST_REAL)

#define ST_LIST_TYPE   (ST_LIST | ST_PIN_LIST)
#define ST_PIN_TYPE    (ST_PIN | ST_PIN_LIST | ST_PIN_GROUP)

#define ST_ALL         (ST_BOOLEAN | ST_NUMERIC | ST_PIN | ST_PIN_GROUP | \
                        ST_STRING | ST_LIST_TYPE | ST_SET | ST_ENUM | \
                        ST_OBJECT | ST_STRUCT)

/* Types that have their lengths passed as a 'hidden' parameter 
 * when they are passed by reference 
 */
#define ST_HIDDEN_LEN   (ST_LIST_TYPE | ST_SET)
#define HIDDEN_LEN_SIZE 4                   /* number of bytes in len */

/* Modifiers */
#define ST_MODIFIERS (ST_ARRAY_OF | ST_CONST | ST_MULTISITE)  /* Or-in new modifiers here */

/* Macro for getting rid of modifiers */
#define simple_type(typ)         ((typ) & ~ST_MODIFIERS)

/* Macros for identifying various types */
#define is_array_of_type(typ)    (((typ) & ST_ARRAY_OF) != 0) 
#define is_const_type(typ)       (((typ) & ST_CONST) != 0) 
#define is_enum_type(typ)        (((typ) & ST_ENUM) != 0) 
#define is_list_type(typ)        (((typ) & ST_LIST_TYPE) != 0)
#define is_multisite_type(typ)   (((typ) & ST_MULTISITE) != 0) 
#define is_object_type(typ)      (((typ) & ST_OBJECT) != 0) 
#define is_set_type(typ)         (((typ) & ST_SET) != 0) 
#define is_string_type(typ)      (((typ) & ST_STRING) != 0) 
#define is_struct_type(typ)      (((typ) & ST_STRUCT) != 0) 
#define is_type_name(typ)        (((typ) & ST_TYPE_NAME) != 0)
#define is_ap_type(typ)          (((typ) & ST_AP) != 0)
#define is_io_type(typ)          (((typ) & ST_IO) != 0)
    


/* Macros for multisite and is_array_of agreement: True if both have the
 * proper bit set. */
#define array_of_agree(t1, t2)   ((((t1) ^ (t2)) & ST_ARRAY_OF) == 0)
#define multisite_agree(t1, t2)  ((((t1) ^ (t2)) & ST_MULTISITE) == 0)


/*-h-   BOOL mtypes(typ) 
 * 
 *      BASE_TYP    typ     - flags that indicate the basic types 
 *   
 *      Returns true if more than one type flag is turned on, 
 *      false if typ indicates exactly one type.  The value of 
 *      the BASE_TYP modifiers is ignored.
 */ 
 
#define mtypes(typ)  ( ~(~(typ) + 1) & ((typ) & ~ST_MODIFIERS) ) 


/*-h-   BASE_TYP one_type(typ) 
 * 
 *      BASE_TYP    typ     - flags that indicate the basic types 
 * 
 *      Returns the typ with the first flag set and with the same
 *      BASE_TYP modifier values.  one_typ() makes the order of the 
 *      flags in ltx2.h important.  When there is a choice, the lower 
 *      valued flag will be picked.
 */ 
 
#define one_type(typ)  ( ((~(typ) + 1) & (typ)) | ((typ) & ST_MODIFIERS) )


/*-h-   BOOL m_arg_types(p) 
 * 
 *      E_TERM      *p      - expression term 
 * 
 *      Returns whether or not p is a function call with arguments 
 *      that determine the function's type that are not a single 
 *      type 
 */ 
 
#define m_arg_types(p)  ( (p)->e_type == FUNC_CALL &&  \
                          (p)->value.vals.func->args && \
                          (p)->value.vals.func->args->is_xpr && \
                          mtypes((p)->value.vals.func->args->arg.xpr->typ.base_typ) )
                   

/* LVAL (lvalue) 
 *
 *    This struct represents an lvalue, which is anything that can appear on
 *    the left side of an assignment statement or as an in or in_out argument
 *    to a Cadence routine or BIF.
 *    
 *    Fields of an LVAL:
 *    
 *    sym     - Symbol associated with lval.  Examples: 
 *              (1) For "n = 7", where n is an integer, sym is the symbol
 *                  representing n.
 *              (2) For "int_arr[n]", where int_arr is an integer array of 5, 
 *                  sym is the symbol representing int_arr. 
 *    
 *    typ     - Type of lval (which may differ from type of sym->typ).  
 *              Examples:
 *              (1) For an lval representing integer n [see comment (1)
 *                  for sym field above]: Both the lval's typ and the 
 *                  lval's sym->typ are "integer".
 *              (2) For an lval representing int_arr[n] [see comment (2)
 *                  for sym field above]: The lval's typ is "integer" 
 *                  while the lval's sym->typ is "array[5] of integer".
 *    
 *    offset  - E_TERM used to calculate the offset of the lval from the
 *              start of an array or a struct (such as, integer_test).  In
 *              an array slice, this includes the lower index of the slice.
 *
 *    size    - E_TERM used to calculate the size of a slice.  This E_TERM
 *              consists of "<number of elems> * <elem_size>", which means
 *              that the E_TERM's e_type is MULTIPLY_OP, its right subtree
 *              is <number of elems> and its left subtree is <elem_size>.
 *              So the number of elements is given by size->right.
 */
typedef struct t_lval LVAL;
struct t_lval
    { 
    SYMBOL    *sym;
    TDEF       typ;
    E_TERM    *offset;
    E_TERM    *size;
    };


/* Symbol list and stmt symbol list. 
 * IMPORTANT: Because of code in parm_offsets_and_size() (see "ltx2/decs.cxx"),
 *            the first two fields ("next" and "sym") must always come first
 *            and must always stay in the same order.
 */

struct sym_list 
    { 
    SYM_LIST *next;       
    SYMBOL   *sym; 
    };

struct stmt_sym_list
    { 
    STMT_SYM_LIST *next;
    SYMBOL        *sym;
    STMT          *stmt;
    STMT_SYM_LIST *prev;
    };


/* User function descriptor */

typedef struct 
    { 
    SYM_LIST *parms;     /* list of declared parameters for the routine */
    } PROC_DEF;


/* Used by symbols representing enVision services */
typedef struct
    { 
    LWORD    call_no;            /* High word = object_type, low word = service_no */
    INT      n_args;             /* Number of args                           */
    INT      n_default_args;     /* Number of default args                   */
    SYM_LIST *args;              /* List of args -- has typ and default info */
    TDEF     return_typ;         /* base_typ == ST_NONE if not a function    */
    TEXT     *service_prototype; /* Prototype is used in error msgs          */
    } SERVICE_INFO;

union T_VALS /* no endian issue */
    {
    LVAL         lval;           /* lvalue description                     */
    PROC         *func;          /* pointer to built in func call          */ 
    PROC_DEF     *func_def;      /* pointer to user func description       */
    FUNC_DESCR   *bif;           /* pointer to built in func descr         */
    SPEC_PROC    *sproc;         /* pointer to special proc table entry    */
    TEXT         *id;            /* pointer to the actual text of the id   */
    DOUBLE       dn;             /* value for all floating types           */
    LCOUNT       val;            /* value for all int types                */
    LSTR         str;            /* length and address for strings         */
    T_SET        set;            /* value for constant sets                */
    LIST         list;           /* value for constant lists               */
    TDEF         vp_acc_typ;     /* type of a vector processor accumulator */
    };
typedef union T_VALS VALS;

struct T_VAL
    {
    COUNT    pos;        /* position in line of token */ 
    VALS    vals;        /* actual value of the symbol or token */
    };
typedef struct T_VAL VAL;

/* Storage class types */

typedef enum
    {
    SC_CONST = 1,        /* symbolic constant */
    SC_GLOBAL,           /* global data */
    SC_LOCAL,            /* local data */
    SC_STATIC,           /* static data */
    SC_NETWORK,          /* network variable */
    SC_PARM,             /* parameter passed by value */
    SC_REFPARM,          /* parameter passed by reference */
    SC_FUNC,             /* user-defined routine */
    SC_BIF,              /* built-in procedure */
    SC_SBIF,             /* special built-in procedure */
    SC_CLASS,            /* class data */
    SC_ENUM,             /* enum */
    SC_ENUM_NAME,        /* enum name */
    SC_STRUCT,           /* struct symbol */
    SC_TMETHOD_PARM,     /* test method parameter passed by value */
    SC_TMETHOD_REFPARM,  /* test method parameter passed by reference */
    SC_TMETHOD_NAME,     /* test method name */
    SC_TMETHOD_FUNC,     /* test method routine */
    SC_CONST_STRUCT_FIELD, /* const struct field symbol */
    SC_SERVICE,          /* service of an enVision++ object */
    SC_QS_FUNC,          /* queue_safe routine */
    SC_UNDEFINED         /* not yet defined */
    } SYMCLASS;

/* Macros for SYMCLASS */
#define is_arg(sym_class)         ((sym_class) == SC_PARM || (sym_class) == SC_REFPARM || \
                                   (sym_class) == SC_TMETHOD_PARM || (sym_class) == SC_TMETHOD_REFPARM)
#define is_global(sym_class)      ((sym_class) == SC_GLOBAL || (sym_class) == SC_STATIC || (sym_class) == SC_CONST)
#define is_local(sym_class)       ((sym_class) == SC_LOCAL || (sym_class) == SC_PARM || (sym_class) == SC_REFPARM)
#define is_ref_arg(sym_class)     ((sym_class) == SC_REFPARM || (sym_class) == SC_TMETHOD_REFPARM)
#define is_tmethod_arg(sym_class) ((sym_class) == SC_TMETHOD_PARM || (sym_class) == SC_TMETHOD_REFPARM)
#define is_user_proc(sym_class)   ((sym_class) == SC_FUNC || (sym_class) == SC_TMETHOD_FUNC || (sym_class) == SC_QS_FUNC)


typedef WORD SYMFLAGS;              /* symbol flags type */


/* Symbol table record */
#ifdef _LTX_CXX
    
    class SYMBOL : public LL_ENTRY
    {
      public:
        SYMCLASS  sym_class;         /* storage class */
        SYMFLAGS  flags;             /* symbol descriptor (see below) */
        TDEF      typ;               /* symbol type */
        DIM_LIST *conf_dim;          /* dim list for conformant arrays -- used 
                                        ONLY by status page */
        LEX_VAL   con_typ;           /* lexical type for constants */
        VAL       value;             /* symbol value (valid for routines and 
                                        constants */
        LCOUNT    offset;            /* for labels=>codespace, others according 
                                        to flags */
        LCOUNT    field_offset;      /* For ref parm structs, need both field_offset
                                        and struct offset to generate indirect-indexing */
        COUNT     size;              /* size of the basic element (bytes 
                                        in the data segment) */
        STMT     *active_decl;       /* statement that declares the symbol */
        DECL_LIST *active_id_decl;   /* This is the ID of the symbol points 
                                        to its entry in the list of declared IDs */
        struct ptrlist *used;        /* statements that use the symbol */
        struct stmt_list *declared;  /* other statements that declare the symbol */
        DINIT    *dinit;             /* dinit record for symbol (if any) */
        struct label *label;         /* Label definition (if any) */
        SYMBOL   *left_sym;          /* Left symbol.
                                        Used by "id.var" symbols, points to
                                        the "id" symbol. */
        SYMBOL   *tmethod_sym;       /* Test method symbol. 
                                        Used by tmethod ids, procs, and vars:
                                        Points to symbol defining test method. */
        GSYM     *gsym;              /* Group symbol (see "gsym.hxx").
                                        Handles groups of symbols, such as, tmethod
                                        args. Each tmethod arg symbol belongs to 
                                        same gsym. Currently, also have tmethod_name
                                        symbol's gsym point to tmethod args' gsym.*/
        SERVICE_INFO *service_info;  /* Service info.  Used by symbols 
                                        representing enVision services. */
        TINY      nsize;             /* length of the name (bytes) */
        TEXT      *name;             /* name of the symbol */

        /* constructor */
        SYMBOL() : LL_ENTRY()
            {
                sym_class      = SC_UNDEFINED;
                flags          = 0;
                typ.base_typ   = 0;
                typ.dim        = NULL;
                typ.gsym       = NULL; 
                conf_dim       = NULL;
                con_typ        = 0;
                memset(&value, 0, sizeof(value)); 
                offset         = 0;
                field_offset   = 0;
                size           = 0;
                active_decl    = NULL;
                active_id_decl = NULL;
                used           = NULL;
                declared       = NULL;
                dinit          = NULL;
                label          = NULL;
                left_sym       = NULL; 
                tmethod_sym    = NULL; 
                gsym           = NULL; 
                service_info   = NULL; 
                nsize          = 0; 
                name           = NULL;
            }

        /* destructor */
        ~SYMBOL()
            {
                if (name)
                    free (name);
                name = NULL; 
            }

        SYMBOL *next ()
            { return (CAST_OK SYMBOL *) nxt; }
                
    };


    /* define SYMBOL_LL linked list class */
    DEFINE_LL(SYMBOL);

#else  /* not _LTX_CXX */

    typedef struct symbol_ll_dumpie SYMBOL_LL;

#endif /* #ifdef _LTX_CXX */


    

/*  symbol table flag values */
/*--------------------------------------------------------------
  Don't let the 16-bit representation of ST_... fool you!
  As a result of altering TDEF.base_typ's definition
  from WORD to BASE_TYP -- an LWORD -- all ST_xxxx constants can
  now go to 32 bits ie up to  0xFFFFFFFE 

  A later caution (bobg): However, SYMFLAGS is only a WORD so 
  the "flags" field in "struct symbol" above can only see 16 bits
  worth of flags.  If you add more ST_... values below, change
  SYMFLAGS to be an LWORD and go through the code to make sure
  that no function is passing it as a WORD.
---------------------------------------------------------------*/
#define ST_DEFINED           0x8000  /* defined with a type */
#define ST_DECLARED          0x4000  /* listed in a parameter list */
/* gap: 0x2000 is available */
#define ST_INTERNAL          0x1000  /* internal variable/constant */
#define ST_GLBTAB            0x0800  /* in the global symbol table */
#define ST_BLTINTAB          0x0400  /* in the built-in symbol table */
#define ST_HIDDEN            0x0200  /* invisible symbol; it was removed */
#define ST_EXTERNAL          0x0100  /* symbol defined externally */
#define ST_IMPORTED          0x0080  /* symbol used from a module */
#define ST_RESOLVED          0x0040  /* external symbol is resolved */
#define ST_static           0x0020  /* cannot be exported */
#define ST_EXTREF            0x0010  /* referenced by a used module */
#define ST_ENUM_VALUE_SET    0x0008  /* enum entry value set in declaration */
#define ST_IFF               0x0004  /* interface function symbol 
                                        (on_start, etc.) */
#define ST_MULTIPLY_RESOLVED 0x0002  /* multiply defined symbol */
#define ST_CONF_ARR          0x0001  /* symbol is a conformant array parameter 
                                        or a function that returns a conformant */

/* info flags needed by MTP_PROC_INFO (Move to "mtplib/mtp_proc_info.hxx" after changing "ST_" prefix??) */
#define ST_ENV_TYPE_MODIFIER 0x0001  /* has type modifier (like "tm_rlst" in "integer tm_rlst")*/
#define ST_DEFAULT_TYPE      0x0002  /* has default type */
#define ST_DISPLAY_EXPR      0x0004  /* has display expression (only for test methods) */
#define ST_ARG_COMMENT       0x0008  /* has arg comment (only for test methods) */
#define ST_METHOD_PATH       0x0010  /* has method path (only for test methods) */
#define ST_OBJECT_TYPE       0x0020  /* has object ev_type (for example: EV_BIN for "string bin")*/
#define ST_DYN_METHOD        0x0040  /* a dynamically loaded method (not part of the main test program) */
#define ST_CCT_PHASES        0x0080  /* Concurrent test phase information */


#ifdef  _LTX_CXX
	   }
#endif
    
#endif
