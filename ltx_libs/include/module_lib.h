/* for module_lib.c
 *  02/15/94    Leo     Removed unused function prototypes. Moved some stuff from
 *                      modules.h, including Alski's change (see below)
 *  01/04/94    Alski   Added the typedef MOD_TIMESTAMP. It is a union of
 *                      a structure that is the same size as the old apollo
 *                      time_$clock_t structure and the new POSIX time_t
 *                      type used by timer. This is done to maintain the
 *                      same size of the module structures. According to
 *                      ALB, the timestamp is not used for anything
 *                      important, and if it is, we can replace its calls
 *                      with POSIX compliant time functions or the Calendar
 *                      class.
 *  02/01/91    Ruth    created for ansi and C++
*/

#ifndef MODULE_LIB_H 
#define MODULE_LIB_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define MOD_SIGNATURE   0xCADEC0DE  /* module file id code */
#define MOD_VERSION     0x0000      /* module structure version */

#include <util/ltx_trans_path.h>
#include <time.h>
		
typedef struct apolloTime
{
	unsigned int uiOld;
	unsigned short usOld;
} APOLLO_TIMESTAMP;
		
typedef union 
{
	APOLLO_TIMESTAMP ap_time;
	time_t time;
} MOD_TIMESTAMP;

/*  Module file header  */
typedef struct mod_file_header
    {
    LWORD           mod_signature;          /* code for module file */
    WORD            mod_version;            /* version of module structure */
    WORD            lang_release;           /* Cadence release which created module */
    WORD            lang_version;           /* Cadence version which created module */
    LWORD           type;                   /* module type */
    MOD_TIMESTAMP   time;                   /* module timestamp */
    LWORD           ulist;                  /* file offset to list of used modules */
    LWORD           text_pos;               /* file offset to start of text section */
    LWORD           code_pos;               /* file offset to code section */
    LWORD           sym_pos;                /* file offset to symbol section */
    LWORD           stmt_pos;               /* file offset to stmt queue section */
    BYTE            pad[256-40];            /* reserved for future use */
    }
    MOD_FILE_HEADER;

/*  Info block for other modules used by this module */
typedef struct mod_use_list
    {                            
    TEXT            mod_path[MAX_PNAME+1];  /* module name */
    LWORD           type;                   /* module type */
    LWORD           flags;                  /* module use flags */
    MOD_TIMESTAMP   time;                   /* module timestamp */
    LWORD           use_stmt;               /* file offset to use statement */
    LWORD           next;                   /* file offset to next used module info block */
    }
    MOD_USE_LIST;

/*  Text section header  */
typedef struct mod_text_header
    {
    WORD        text_head_len;      /* length of header for each line of text */
    LWORD       text_start;         /* file offset to first text record */
    }
    MOD_TEXT_HEADER;

/*  Symbol section header  */
typedef struct mod_sym_header
    {
    LWORD       internal_syms;      /* file offset to internal sym list */
    LWORD       env_pinfo;          /* file offset to global procedure information */
    }
    MOD_SYM_HEADER;

/*  Code section header  */
typedef struct mod_code_header
    {
    LWORD       proc_blocks;        /* file offset to proc block list */
    }
    MOD_CODE_HEADER;

/*  Statement queue section header */
typedef struct mod_stmt_header
    {
    LWORD       tm_env;             /* file offset to tm environment block */
    LWORD       ed_buffs;           /* file offset to edit buffer list */
    }
    MOD_STMT_HEADER;

/*  Extra field prepended to every dynamically allocated data object  */
typedef struct struct_h
    {
    LWORD   offset;                 /* in module file, set to struct type id */
    }                               /* in memory, set to file position during write */
    STRUCT_H;

/*  Special struct for unstructured data   */
typedef struct raw_data
    {
    LWORD   len;                    /* length in bytes of block of data */
    }
    RAW_DATA;

/*  Enumeration of all data types which are put into a module  */
typedef enum
    {
    SID_NONE = 0,                   /* used for end of section */
    SID_RAW_DATA,
    SID_TEXT,
    SID_HASHTAB,
    SID_SYMBOL,
    SID_ENV_TAB,
    SID_EDBUFF,
    SID_BUFF_INFO,
    SID_PROC_INFO,
    SID_STMT,
    SID_PTRLIST,
    SID_STMT_LIST,
    SID_SYM_LIST,
    SID_DINIT,
    SID_PROC_BLOCK,
    SID_PROC_DEF,
    SID_PROC,
    SID_CODE_BLOCK,
    SID_OFF_LIST,
    SID_LABEL_REF,
    SID_E_TERM,
    SID_ARG_LIST,
    SID_LVAL,
    SID_DI_LIST,
    SID_DIM_LIST,
    SID_E_LIST,
    SID_FP_LIST,
    SID_ID_LIST,
    SID_DECL_LIST,        /* Added for multiple declarations on a line */
    SID_FMT_TAB,          /* Added for digital format table */
    SID_PIN_TAB,          /* Added for dighial pin table */
    SID_HDR_TAB
    }
    SID;

/*-h-   Macros to convert between pointers and module file offsets,
 *      and to access offset field of data headers.
 */

#define mod_pointer(offset) \
 ((offset) ? (BYTE *) (offset) + (LWORD) mhdr : NULL) 

#define mod_offset(pointer) \
    ((pointer) ? (LWORD) ((BYTE *) (pointer) - (LWORD) mhdr) : 0)

#define ofield(pointer) \
    ((struct_h *) ((BYTE *) (pointer) - sizeof (struct_h)))->offset

#define ofield_val(pointer) \
    ((pointer) ? ofield (pointer) : 0)

extern   BOOL debug_mread;
extern   BOOL debug_mwrite;

extern  VOID print_mod_file_header (MOD_FILE_HEADER *mhdr);
extern  VOID print_mod_text_header (MOD_TEXT_HEADER *mhdr);
extern  VOID print_code_header (MOD_CODE_HEADER *mhdr);
extern  VOID print_sym_header (MOD_SYM_HEADER *mhdr);
extern  VOID print_stmt_header (MOD_STMT_HEADER *mhdr);
extern  VOID print_sid (BYTE *sptr);
extern  VOID print_env_tab (ENV_TAB *et);
extern  VOID print_arg_list (ARG_LIST *al);
extern  VOID print_decl_list (DECL_LIST *id_decl);
extern  VOID print_id_list (ID_LIST *id);
extern  VOID print_di_list (DI_LIST *di);
extern  VOID print_fp_list (FP_LIST *fp);
extern  VOID print_e_list (E_LIST *el);
extern  VOID print_e_term (E_TERM *et);
extern  VOID print_value (VALS *v, LEX_VAL e_type);
extern  VOID print_lval (LVAL *lv);
extern  VOID print_buff_info (BUFF_INFO *bi);
extern  VOID print_proc_block (PROC_BLOCK *pb);
extern  VOID print_proc_info (PROC_INFO *pi);
extern  VOID print_proc (PROC *p);
extern  VOID print_edbuff (EDBUFF *eb);
extern  VOID print_hashtab (HASHTAB ht);
extern  VOID print_sym (SYMBOL *sym);
extern  VOID print_symval (VAL *valp, SYMCLASS c_class, BASE_TYP btyp);
extern  VOID print_sym_list (SYM_LIST *sl);
extern  VOID print_stmt (STMT *s);
extern  VOID print_stmt_val (STMT *s);
extern  VOID print_di (DINIT *di);
extern  VOID print_raw_data (RAW_DATA *rd);
extern  VOID print_code_block (CODE_BLOCK *cb);
extern  VOID print_lab_ref (LABEL_REF *rp);
extern  VOID print_off_list (OFF_LIST *ol);
extern  VOID print_stmt_list (STMT_LIST *sl);
extern  VOID print_tdef (TDEF *typ);
extern  VOID print_dim_list (DIM_LIST *dimp);
extern  const char *class_text(SYMCLASS c_class);
extern  TEXT *flags_text (SYMFLAGS flags);
extern  TEXT *proc_info_flags_text (WORD f);
extern  TEXT *stmt_flags_text (WORD f);
extern  const char *tk_text(LEX_VAL tok);
extern  const char *typ_text(BASE_TYP base_typ);

#ifdef  _LTX_CXX
    }
#endif          

#endif
