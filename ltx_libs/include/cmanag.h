/* 
 *  Cmanag.h - Interface file for the backend of the editor 
 *
 *        Revision history : most recent first
 *
 *        02-06-13     ming  ALIGNMENT project: Changed mod_buff to use ..._IT also.
 *        02-06-10     phu   Alignment project: changed MOD_BUFF::internal_syms
 *                           to use SYMBOL_LL linked list class.
 *        02-05-13     ming  ALIGNMENT project: Changed mod_buff to use LL.
 *        97-06-02     bobg  SPR 10363: write_buff() now returns LCOUNT.
 *        97-04-22     bobg  SPR 10203: Added get_line_attributes(), stmt_attr(),
 *                            and line_attributes(). 
 *        97-04-02     bobg  SPR 10197: Added display_current_message().
 *        97-03-05     bobg  SPR 9563: Added #define for MOD_UNLOADING and 
 *                           prototype for unloading_module().
 *        97-02-10     bobg  SPR 9475: Added set_buff_flags().
 *        97-01-14     jtao  SPR 7340 - added buff_info.top_line_num and
 *                           buff_info.window_height.
 *        95-12-27     sherryl SPR 7686 - added passing list of current ed buffs to create_edbuff
 *        09-27-93     alb   spr 4372: added find_module_use_path and
 *                           unique_module_leaf
 */


#ifndef CMANAG_H
#define CMANAG_H

#include <util/ltx_trans_path.h>
#include <stdio.h>

#include "include/ltx_std.h"
#include "include/util.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/editor.h"
#include "include/token.h"     
#include "include/tp.h"     
#include "include/dbg_cmds.h"
#include "include/environment.h"
#include "include/sts.hxx"
#include "include/ll.hxx"


/*  Required for C++ V2.0  */
#if defined(_LTX_CXX)

class Component;
class GSYM_TMETHOD;

extern STMT     *linenum_to_stmt(LCOUNT linenum, BOOL want_first_exec = TRUE,
                                 EDBUFF *buff = NULL);
extern LCOUNT   stmt_to_linenum(const STMT *stmt, EDBUFF *buff = NULL);

extern VOID     add_line (const TEXT *txt, Component *component = NULL);
extern VOID     insert_line (const TEXT *txt, Component *component = NULL);
extern STMT     *get_top_stmt(EDBUFF *ebuff = NULL);
LCOUNT write_buff (FILE *fp, EDBUFF *buff, BOOL bExpand = TRUE);

#if defined(_LTX_CXX)
    extern "C" {
#endif
    
#endif


/* Structures that define the context of every module */

typedef struct mod_buff MOD_BUFF;
typedef struct mod_list MOD_LIST;

struct mod_buff: public LL_ENTRY
{
    LWORD        flags;              /* module state flags */
    LWORD        type;               /* module type (MT_CADENCE or MT_TMETHOD) */
    TEXT         use_path[MAX_PNAME+1]; /* specified module path */
    TEXT         path[MAX_PNAME+1];  /* actual module path */
    LWORD        time;               /* creation timestamp */
    SYMBOL_LL    *internal_syms;     /* internal symbol list */
    PROC_INFO    *env_pinfo;         /* environment page pinfo pointer where all global variables go */
    ENV_TAB      *tm_env;            /* tm environment info */
    EDBUFF       *ed_buffs;          /* edit buffers */
    MOD_LIST     *users;             /* modules using this module */
    MOD_LIST     *uses;              /* modules used by this module */
    /* The following are used only if type is MT_TMETHOD */
    GSYM_TMETHOD *tmethod_gsym;      /* group symbol that handles tmethod symbols */
    SYMBOL       *tmethod_sym;       /* symbol of test method module                    */
                                     /*    (for file "foo.tmod", symbol name is "!foo") */
    LWORD        tmethod_mod_id;     /* module id of test method */
    INT          tmethod_phases;     /* Max phase # supported */

    mod_buff()
        {
        flags = 0;
        type = 0;
        use_path[0] = '\0';
        path[0] = '\0';
        time = 0;
        internal_syms = NULL;
        env_pinfo = NULL;
        tm_env = NULL;
        ed_buffs = NULL;
        users = NULL;
        uses = NULL;
        tmethod_sym = NULL;
        tmethod_gsym = NULL;
        tmethod_mod_id = 0;
        tmethod_phases = 0;
        }
    ~mod_buff() {}
};

DEFINE_LL (MOD_BUFF);
DEFINE_IT (MOD_BUFF);
    
struct mod_list
    {
    MOD_LIST        *next;              /* next module link */
    MOD_BUFF        *mbuff;             /* module descriptor */
    STMT            *active_use;        /* active use statement for this module */
    STMT_LIST       *other_use;         /* other use statements for this module */
    };

/* Structure that defines every buffer/window */ 
struct buff_info
    { 
    STMT                *top_s;         /* top line in the buffer */
    STMT                *bot_s;         /* bottom line in the buffer */
    STMT                *cur_s;         /* current line */
    LCOUNT              cur_line_num;   /* current line number */
    LCOUNT              top_line_num ;  /* top line number on text widget*/
    INT                 window_height;  /* height of the text widget */
    struct proc_block   *pblk;          /* executable code */
    MOD_BUFF            *mbuff;         /* module containing this buffer */
    };               


/* Module state flag values */
#define MOD_LOADED      0x0001          /* module has been loaded */
#define MOD_UNSHARED    0x0002          /* module is declared unshared */
#define MOD_READONLY    0x0004          /* module cannot currently be edited */
#define MOD_MODIFIED    0x0008          /* module source has been modified */
#define MOD_NOWRITE     0x0010          /* do not have access to save module */
#define MOD_INTERNAL    0x0020          /* internal, invisible module */
#define MOD_BACKEDUP    0x0040          /* text module was already backed up */
#define MOD_UNLOADING   0x0080          /* module is being unloaded */
#define MOD_DYNAMIC     0x0100          /* a dynamically loaded method (not part of the main test program) */

/* Modules types */
#define MT_CADENCE      1               /* Cadence module */
#define MT_TMETHOD      2               /* Test method module */

typedef enum _compile_state
    {
    COMPILE_NOT_STARTED=0,
    IS_COMPILING,
    COMPILE_FINISHED
    } COMPILE_STATE;    


/* globals */
extern BOOL         ripple; 
extern BOOL         error_ripple;
extern INT          compile_state;
extern BOOL         inside_modify_line;

extern MOD_BUFF     *cur_mod;       /* current module context  */
extern MOD_BUFF     *internal_mod;  /* internal module context */
extern MOD_BUFF_LL  mod_buffs;      /* module buffer list      */

extern EDBUFF       *cbuff;         /* current editor buffer   */
 
/* Pointers into the file */ 
extern STMT         *top_s;         /* pointer to first statement */ 
extern STMT         *bot_s;         /* pointer to last statement */ 
extern STMT         *cur_s;         /* pointer to current statement */ 

/* debug variables */
extern BOOL         debug_proc;
extern BOOL         debug_cdec;
extern BOOL         debug_offsets; 
extern BOOL         debug_tcheck; 
extern BOOL         debug_token;
extern TEXT         *help_dir; 
extern BOOL         listing;
extern TEXT         std_module[MAX_PNAME+1]; 
extern BOOL         time_modules;


/*-h-   BOOL s_cont (s) 
 * 
 *      STMT    *s      - statement to consider
 * 
 *      Returns whether or not the specified statement type  
 *      normally has a continue statement 
 */ 
 
#define s_cont(s) ((s)->s_type == K_ELSE || (s)->s_type == K_ELSEIF || (s)->s_type == K_BODY) 

   
extern VOID      beg_of_routine (void);
extern VOID      end_of_routine (void);
extern TEXT     *get_line_attributes(TEXT *buf, LCOUNT start_offset, 
                                     LCOUNT num_lines);
extern TEXT     *line_attributes(TEXT *buf, LCOUNT start_offset, 
                                 LCOUNT num_lines, STS &sts);
extern COUNT     stmt_status (STMT*);
extern LCOUNT    csize (STMT*);
extern EDBUFF   *init_file (TEXT*);
extern COUNT     load_module (MOD_BUFF*, MOD_BUFF*);
extern VOID      unload_module (MOD_BUFF*, MOD_BUFF*);
extern VOID      remove_module (MOD_BUFF*);
extern COUNT     use_mod_use (STMT*);
extern VOID      set_eb_flags (MOD_BUFF*);
extern BOOL      circular_usage (MOD_BUFF*, MOD_BUFF*);
extern MOD_BUFF *find_module_path (const char*);
extern MOD_BUFF *find_module_leaf (const char*);
extern EDBUFF   *find_buff_path (const char*);
extern EDBUFF   *find_buff_global (const char*);
extern MOD_BUFF *find_module_use_path (const char *);
extern BOOL      unique_module_leaf (const char *); 
extern MOD_BUFF *find_module_unique (const char *, BOOL *);
extern TEXT     *module_name (const char*);
extern VOID      init_mod_buff (MOD_BUFF*);
extern VOID      changed_module_declaration (MOD_BUFF*, STMT*);
extern MOD_BUFF *create_mod_buff (const char*);
extern MOD_LIST *add_mod_list (MOD_LIST*, MOD_BUFF*, STMT*);
extern MOD_LIST *find_mod_list (MOD_LIST*, MOD_BUFF*);
extern VOID      set_mod_context (MOD_BUFF*);
extern const char *save_module (MOD_BUFF*, BOOL, TEXT *, BOOL, BOOL *, BOOL *);
extern VOID      d_print_file (void);
extern VOID      d_print2_file (void);
extern VOID      d_print_scope_stmt (STMT*);
extern TEXT     *env_banner (TEXT*);
extern VOID      error_count (TOK_LINE*);
extern LCOUNT    mod_errors (MOD_BUFF*, BOOL);
extern LCOUNT    rtn_errors (EDBUFF*, const char*, BOOL);
extern INT       print_errors (void);
extern INT       print_warnings (void);
extern BOOL      is_var_buff (EDBUFF*);
extern BOOL      is_exec_buff (EDBUFF*);
extern VOID      file_modified_flag_set_to (BOOL);
extern BOOL      unloading_module (MOD_BUFF *);
extern VOID      display_current_message();

extern VOID      find_error_line (TOK_LINE *);  
extern VOID      set_new_disp_line (EDBUFF *buff, STMT *s);
extern TEXT     *locate_module (TEXT *, TEXT *, MOD_BUFF *); 
extern BOOL      only_circular_users (MOD_BUFF *);

extern BOOL     bottom (void);
extern BOOL     top (void);
extern LCOUNT   get_line_num (COUNT type);
extern COUNT    load_file (MOD_BUFF *name);
extern VOID     read_input (FILE *, STMT *);
extern const char *write_file (TOK_LINE *, BOOL *);
extern EDBUFF  *create_edbuff (const char *, const char *, STMT *, STMT *, STMT *, EDBUFF *);
extern VOID     change_edbuff (EDBUFF *edbuff);
extern VOID     init_edbuff (EDBUFF *edbuff);
extern VOID     save_edbuff (EDBUFF *edbuff);
extern VOID     restore_edbuff (EDBUFF *edbuff);
extern VOID     set_buff_flags (EDBUFF *edbuff);
extern STMT    *next_line (void);
extern STMT    *prev_line (void);
extern TEXT    *current_line (void);
extern VOID     mark_line (COUNT id);
extern TEXT    *find_line (COUNT id);
extern VOID     delete_line (void);
extern VOID     modify_line (TEXT *txt);
extern VOID     offline_modify_line (EDBUFF *ebuff, STMT* &s, TEXT *txt);
extern COUNT    check_line (TEXT *msg, COUNT *pos, COUNT *line);
extern BOOL     rippled (BOOL *er);
extern BOOL     empty (void);
extern COUNT    line_status(BOOL &bCollapsedComp, int &count);
extern VOID     ed_panic(const char *s);
extern BOOL     file_modified (void);
extern EDBUFF   *get_prev_edbuff(MOD_BUFF *mbuff, EDBUFF *ebuff);
extern EDBUFF   *get_last_edbuff(MOD_BUFF *mbuff);
extern MOD_BUFF *get_prev_mod_buff(MOD_BUFF *mbuff);
extern MOD_BUFF *get_last_mod_buff();

#ifdef  _LTX_CXX
    }
#endif

#endif  /* CMANAG_H */
