/*  ltx2.h
 *  Cadence header file: Defines statement queue data types and constants
 *  Copyright (c) 1982, 1987 by LTX Corporation
 *
 *  REVISION HISTORY  : most recent first 
 *
 *  02-04-22    phud    Removed ALIGN_WORD/ALIGN_BYTE from struct defs.
 *  02-04-12    phud    Reorganized member fields of E_TERM to assure correct
 *                      data alignment.  
 *  02-03-14    phud    Added Component declaration.  
 *  02-03-14    phud    Enclosed class decl's within #ifdef __cplusplus to
 *                      allow this file to be used in both C and C++ worlds.
 *  09-25-96    bobg    Added comments to the definition of STMT.
 *  06-Dec-89   ALEX  : Added new flag for E_LIST called FAST_ADDR_RB, used for
 *                      Reading Fast Data (e.g. LASER).
 *  22-JUN-88   JTM   : Added a linked list of statement pointers to the 
 *                      procedure info structure so that when a parameter 
 *                      list change occurs, statements in error due to 
 *                      declaring a parameter with another storage class 
 *                      can be re-compiled
 *  14-JUN-88   JTM   : Add linked list of declarations into DECL_VAL for 
 *                      value of declaration statements.         
 *  13-JUN-88   JTM   : Add STMT_IS_SET flag to distinguish first token on 
 *                      AP_WRITE test statements
 */

#ifndef LTX2_H 
#define LTX2_H 

#include "include/symbol_defs.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/* 
 *  The following hack lets this file be used in both C and C++ worlds.
 *  Only the C++ world uses pointers to classes that are defined in some 
 *  of the data structures below.
 */   
#ifdef __cplusplus
    class GSYM;        /* defined in gsym.hxx */
    class Component;   /* defined in editor/component.hxx */
#else
    typedef struct gsym_dummy GSYM;
    typedef struct Component_dummy Component;
#endif

/* struct label is used in cad_dp_asm.cxx function cpm_dpm_map 
   via the label field of the SYMBOL struct. */

struct label
    {
    SYMBOL    *label_sym;                     /* CADENCE symbol of the label     */
                                              /*     (contains value)            */
    struct ptrlist *used;                     /* Vectors using this label        */
                                              /* (other types of statements      */
                                              /* using this label are in the     */
                                              /*   symbol->used structure)       */
    WORD    label_number;                     /* Label number (unique/pattern)   */
    WORD    cpm:1  ;                /* CPM label ?                     */
    WORD    pattern_number:15;                /* Pattern number                  */
    };

typedef struct label LABEL;


/* ARG_LIST (argument list)
 *
 *    Singly-linked list that handles the arguments of Cadence routines and 
 *    BIFs.
 *    
 *    Fields of an ARG_LIST:
 *    
 *    is_xpr  - YES for in arguments (passed by value).
 *              NO  for in_out and out arguments (passed by reference).
 *    
 *    flags   - Argument flags, such as ARG_ADDRESS_ONLY and ARG_VP_ACC.
 *              Currently only set for BIFs.
 *              (Search for 'Argument flags' in this file).
 *
 *    sym     - Symbol corresponding to argument.  This symbol comes from the 
 *              Cadence routine definition or the object service definition.
 *              For Cadence routines: sym is set in parse_user_args() to 
 *              point to the corresponding argument symbol defined in 
 *              use_proc_def().  (See "ltx2/proc.cxx")
 *              For object services: sym is set in add_service_arg_info() to 
 *              point to the corresponding argument symbol defined in 
 *              build_service_table().  (See "ltx2/services.cxx")
 *
 *    arg     - Union of the following fields:
 *
 *       xpr  - Used if is_xpr is YES.  Points to E_TERM that represents the
 *              argument.  The type of the argument is given by xpr->typ.
 *
 *       lval - Used if is_xpr is NO.  Points to LVAL that represents the
 *              argument.  The type of the argument is given by lval->typ.
 *
 *    next    - Points to the next member of the ARG_LIST.
 */

struct arg_list
    { 
    BOOL   is_xpr;
    WORD   flags;
    SYMBOL *sym;
    union /* no endian issue */
        { 
        struct e_term *xpr; 
        LVAL          *lval; 
        } arg; 

    struct arg_list *next; 
    };
typedef struct arg_list ARG_LIST;


/* E_TERM (expression tree term)
 *
 *    Defined here as:          "struct e_term" 
 *    typedef in symbol_defs.h: "typedef struct e_term E_TERM"
 *
 *    This is probably the most important data structure for engineers who
 *    wish to extend or optimize Cadence.  It not only handles expressions 
 *    like "i + j * k", but it also handles expressions that arise from 
 *    indexing arrays, lists, sets, and strings, such as: "arr[10]" or "lst[3]".
 *    One way to extend Cadence is to invent new operators, which are given by 
 *    the E_TERM's e_type field.
 *    
 *    An E_TERM is a recursive tree structure that may have left and right
 *    subtrees.  For example, "i + j * k" has both a left subtree for "i"
 *    and a right subtree for "j * k".  Also, "j * k" has a left subtree for
 *    "j" and a right subtree for "k".  Neither "i", "j", nor "k" have 
 *    subtrees.  This subtree structure can be seen by using d_print_tree() 
 *    (see "debug.cxx") to print the "i + j * k" tree:
 *
 *                 integer...+...
 *                         integer variable i
 *                         integer...*...
 *                                 integer variable j
 *                                 integer variable k
 *
 *    While the compiler does its recursive descent work on expressions in
 *    "expr.cxx", it keeps calling tree() to build right and/or left subtrees 
 *    and then to build a tree that includes these subtrees.  The work on
 *    expressions is triggered by a call to get_expr(), which contains the
 *    line:
 *
 *        p = ty_check(reduce_expr(p_expr()));
 *
 *    The p_expr() function is at the top of the recursive descent expression
 *    parsing.  The function reduce_expr() (see "reduce.cxx") simplifies the
 *    E_TERM returned by p_expr.  Some of its simplifications, such as constant
 *    folding, are listed at the top of this function.  Finally, ty_check() is 
 *    called to handle type checking.
 *
 *    E_TERMs are used by g_tree() (see "gen_expr.c") to generate code.
 *    
 *    Fields of an E_TERM:
 *    
 *    ch_pos   - Character position of start of expression.  
 *               Set in "expr.cxx".  Used by error messages.
 *
 *    e_type   - Type of E_TERM.
 *               Variables have type L_IDENT. 
 *               Constants come in the following types: 
 *                   L_ICON    = numerical constant (integer, short, etc.)
 *                   L_FCON    = float constant (float or double)
 *                   L_BCON    = boolean constant
 *                   L_SCON    = string constant
 *                   X_SETCON  = set constant
 *                   X_LISTCON = list constant
 *               Function calls come in two types:
 *                   FUNC_CALL      = built-in function call
 *                   USER_FUNC_CALL = user function call
 *               Operators come in many types:
 *                   CHECK_OP    = array, list, string, and set bounds checking
 *                   ADD_OP      = addition (+)
 *                   MULTIPLY_OP = multiplication (*)
 *                   FLOAT_OP    = convert to float (for example, "float(i)")
 *                   . . . (see switch statement in ty_check() in "expr.cxx"
 *                          for more operators)
 *
 *    typ      - TDEF of E_TERM.  The TDEF struct is defined in "symbol_defs.h"
 *               and consists of a BASE_TYP, such as ST_INTEGER, and a DIM_LIST,
 *               which handles the dimension information for an array. 
 *
 *    value    - Value of E_TERM.  This uses the VAL struct defined in
 *               "symbol_defs.h".  This struct has the fields:
 *                    pos  - Position, can be used by error messages.
 *                    vals - Value, which uses T_VALS union (see "symbol_defs.h").  
 *                           This union gives us the flexibility to provide a 
 *                           value for any type of E_TERM.
 *
 *    left     - Pointer to left subtree.
 *
 *    right    - Pointer to right subtree.
 */

struct e_term
    {
    COUNT          ch_pos;
    LEX_VAL        e_type;
    TDEF           typ;
    VAL            value;
    struct e_term *left;
    struct e_term *right;
    };


/* Code generation and address resolution structures */        

typedef struct lab_ref LABEL_REF;


struct lab_ref
    {
    LABEL_REF *next;
    WORD      reference ;
    WORD      opcode ;
    };


typedef struct
    {
    LABEL_REF *refs;
    LWORD      value;
    } LAB_ENTRY;

typedef struct off_list OFF_LIST;
struct off_list
    {
    OFF_LIST    *next;
    SYMBOL      *sym;
    LCOUNT       location;     /* where to find sym offset in code    */
    LCOUNT       index_val;    /* value of constant array index    */ 
    };


struct code_block_t
    {
    LWORD        addr;           /* addr of block in resolved code    */
    WORD        *code ;          /* points to actual array of code    */
    LCOUNT       csize ;         /* length of code in bytes           */
    LWORD        stack_usage ;   /* Max height of statement stack     */
    LAB_ENTRY    lbl[2] ;        /* labels which need resolution      */
    OFF_LIST    *data_offsets ;  /* refs to global, static or constant data  */
    OFF_LIST    *lcl_offsets ;   /* refs to local variables        */
    OFF_LIST    *parm_offsets ;  /* refs to parameters            */
    OFF_LIST    *proc_offsets ;  /* refs to user defined procedures    */
    };

typedef struct code_block_t CODE_BLOCK;

/* Expression list */ 

typedef struct e_list E_LIST;

struct e_list
    { 
    E_LIST  *next ;
    E_TERM  *expr ; 
    LCOUNT  size ;
    WORD    flags ;            /* VD_DATA, PTN_DATA, or BLK_DATA */
    };

 
/* List of items that make up a write AP */ 

typedef struct fp_list FP_LIST;

struct fp_list
    { 
    FP_LIST   *next ;
    LCOUNT    opcode ; 
    E_LIST    *elist ; 
    };


/*  statement terms */


struct write_ap_t
    { 
    WORD    device;
    WORD    length; 
    WORD    w_ap_flags;        /* USE_SAP_F, ALARM_START, ALARM_WNDW   */
    E_LIST  *prep_event;       /* If this is a "prepare at event n to" */
                               /* instr then event number goes here    */
    FP_LIST *fp_list; 
    E_LIST  *elist;            /* contains data block & patterns       */
    PROC    *func;             /* Function to call for cadence         */
                               /* drivers filled in by use ap write    */
    };

typedef struct write_ap_t WRITE_AP;


struct read_ap_t
    { 
    WORD    device;
    WORD    length; 
    WORD    opcode;
    WORD    base_size;         /* values of 2,4 or 8 bytes (Endian)    */
    LVAL    l_value; 
    };

typedef struct read_ap_t READ_AP;


struct gets_val_t
    {
    LVAL    l_value ;
    E_TERM  *gets_expr ;
    };

typedef struct gets_val_t GETS_VAL;


struct if_val_t
    {
    E_TERM    *if_expr ;
    };

typedef struct if_val_t IF_VAL;


struct while_val_t
    {
    E_TERM    *while_expr;
    STMT_LIST *jmp_list;       /* break and next statements in loop */
    };

typedef struct while_val_t WHILE_VAL;


/* Loop types */
typedef enum {
    LOOP_UP,
    LOOP_DOWN,
    LOOP_THRU_LIST,
    LOOP_THRU_SET
} LOOP_TYPE;

struct for_val_t
    {
    SYMBOL    *for_l_value;
    E_TERM    *init_expr;
    E_TERM    *term_expr;
    E_TERM    *step_expr;
    SYMBOL    *term_sym;
    SYMBOL    *step_sym;
    STMT_LIST *jmp_list;       /* break and next statements in loop */
    E_TERM    *list_set_expr;  /* Used by for-each loops            */
    LOOP_TYPE loop_type; 
    };

typedef struct for_val_t FOR_VAL;


struct end_for_val_t
    {
    LWORD    locals[2] ;    /* for code generation */
    };

typedef struct end_for_val_t END_FOR_VAL;


struct proc            /* routine and service call structure */
    {
    TDEF      typ      ;      /* return type (none means procedure)           */
    LWORD     proc_no  ;      /* routine number called: user and bif calls    */
                              /*    use bottom word, service calls uses lword */
    SYMBOL   *proc_def ;      /* symbol of called routine --                  */
                              /*    not valid for built-ins                   */
    SYMBOL   *class_id_sym;   /* class_id symbol (for test method routine calls) */
    ARG_LIST *args     ;      /* arguments (left to right)                    */
    }; 


struct decl_list
    { 
    DECL_LIST *next     ;        /* Pointer to the next declaration (if any)  */
    TDEF       typ      ;        /* Declared type of the identifier           */
    LCOUNT     size     ;        /* Size of the entire identifier's storage   */
    BOOL       init     ;        /* YES if an initializer exists              */
    BASE_TYP   init_typ ;        /* Initializer type                          */
    VAL        init_val ;        /* Initial value                             */
    SYMBOL    *sym      ;        /* Symbol being defined by this ID           */
    TEXT      *ident    ;        /* Text of the ID                            */
    COUNT      pos      ;        /* Position on the line of the ID            */
    };

struct decl_val_t
    { 
    LEX_VAL    s_class     ;       /* storage class                           */
    TDEF       typ         ;       /* declared type                           */
    TEXT      *env_type_modifier;  /* Handles "integer tm_rslt", "string bin" */
    GSYM      *gsym        ;       /* Only used for structs, points to        */
                                   /* <type> in "<type>: ..."                 */
    LCOUNT     size        ;       /* total size of the type in word          */
                                   /* aligned bytes                           */
    COUNT      bsize       ;       /* declared size of a basic element,       */
                                   /* bits for sets, bytes for other types    */
    DECL_LIST *identifiers ;       /* List of identifiers with this           */
                                   /*    storage class and type               */
    DECL_LIST *error_id    ;       /* Pointer to identifier causing error     */
    };
typedef struct decl_val_t DECL_VAL;

/* Identifier List */ 

typedef struct id_list ID_LIST;
struct id_list
    { 
    ID_LIST *next   ; 
    TEXT    *id     ; 
    COUNT    pos    ;
    SYMBOL  *sym    ;
    COUNT    status ;
    };

struct subr_decl_t
    { 
    TEXT    *name       ;        /* name of the subroutine            */
    COUNT    name_pos   ;        /* position in the line of the name  */
    COUNT    status     ;        /* status from declaring the name    */
    ID_LIST *parm_ids   ;        /* list of parameters                */
    TDEF     typ        ;        /* return type of routine -- none    */
    LWORD    q_flags    ;        /* queue_safe flags                  */        
                                 /* indicates a procedure             */
    TEXT    *env_type_modifier;  /* For a return type: Handles        */
                                 /* "word tm_rslt" and "string uflow" */
    SYMBOL  *sym        ;        /* pointer to the subroutine symbol  */ 
    LCOUNT   return_len ;        /* return value length is bytes      */
    BOOL     tmethod_entry_pt;   /* YES if a test method entry point  */ 
    struct mod_buff *tmethod_mod_buff; /* If "dotted routine", points to test      */
                                       /* method module's mod_buff; otherwise NULL */ 
    };
typedef struct subr_decl_t SUBR_DECL;

struct return_val
    { 
    E_TERM   *expr  ;            /* Return value -- NULL is none */ 
    BASE_TYP  btype ;            /* Original base type of expr   */
                                 /*   -- retains value through   */
                                 /*   invocations of use_return  */
    COUNT     pos   ;            /* Position in line of expr     */ 
    };
typedef struct return_val RETURN_VAL;

struct gsym_val_t
    { 
    GSYM *gsym; 
    };
typedef struct gsym_val_t GSYM_VAL;

struct trap_val_t
    {
    COUNT    trap_level ;        /* trap level to generate */ 
    SYMBOL  *proc_sym   ;        /* user procedure which   */
                                 /* would have been called */
    };
typedef struct trap_val_t TRAP_VAL;


struct use_hdwr_val
    { 
    WORD    device ;    /* device used            */ 
    WORD    flags  ;    /* flags for the particular device */ 
    LCOUNT  size   ;    /* size information         */
    };

typedef struct use_hdwr_val USE_HDWR_VAL;


struct use_mod_val
    {
    TEXT            *name     ;        /* module pathname        */
    COUNT            name_pos ;        /* position of name in line    */
    BOOL             unshared ;        /* yes if unshared module    */
    struct mod_buff *mbuff    ;        /* module info buffer        */
    };

typedef struct use_mod_val USE_MOD_VAL;          


struct dp_ch_stmt_t
    { 
    E_TERM    *term ;
    };

typedef struct dp_ch_stmt_t DP_CH_STMT;


/*  User Procedure descriptors
 * 
 *  PROC_INFO contains all of the internal information necessary 
 *  for the routine.  The symbol table entry contains all of the 
 *  information necessary to call the routine.  The is basically 
 *  the routine name, type, and parameters. 
 */ 

struct PROC_INFO_T
    { 
    /* This header information is common to both procedures and patterns, 
     * the rest is variant depending on the type of the current declaration 
     * in this section.  The correct variant is determined by checking the 
     * symbol pointer if it is not NULL, then the storage class indicates 
     * which variant to use as follows:
     * SC_QS_FUNC    for all user defined queue_safe CADENCE procedures and functions
     * SC_FUNC       for all user defined CADENCE procedures and functions
     */                           

    STMT      *decl;         /* Statement that currently declares procedure */
    SYMBOL    *sym;          /* Symbol table reference for the routine      */
    WORD      flags;         /* Procedure and pattern related flags --      */
                             /*   defined below.                            */
    STMT_LIST *declared;     /* Contains pointers to other procedures       */
                             /*   declared in the same edit buffer so that  */
                             /*   when a procedure declaration statement    */
                             /*   is removed, other procedure declaration   */
                             /*   statements in the buffer can be found     */
                             /*   and used.                                 */
    LWORD     proc_num;      /* Procedure or pattern number                 */
    BOOL      tmethod_entry_pt; /* Test method entry point                  */
    struct mod_buff *mbuff;  /* Module buffer that procedure belongs to     */

    struct {
        SYM_LIST    *parms;          /* List of all in, out, and in_out     */
                                     /*   declarations                      */
        SYM_LIST    *locals;         /* List of all locals in the           */
                                     /*   subroutine                        */
        SYM_LIST    *local_statics;  /* List of all locals whose sym_class  */
                                     /*   is SC_STATIC & SC_GLOBAL in the   */
                                     /*   subroutine (i.e proc_num = 0)     */
        STMT_LIST   *not_parms;      /* List of all declaration statements  */
                                     /*   with the NOT_PARM error           */
        LWORD        last_pnum;      /* Procedure number the last time this */
                                     /*   procedure was loaded into the TC  */
        HASHTAB      hashtab;        /* Hash table for the routine          */
        LCOUNT       loffset;        /* Current offset into the             */
                                     /*   local segment                     */
        LWORD        lwaste;         /* Amount of space unused in the       */
                                     /*   local segment                     */
        TBOOL        parm_change;    /* YES if parm offsets have changed    */
        TBOOL        lcl_change;     /* YES if local offsets have changed   */
        LWORD        di_size;        /* Size of the di list in bytes        */
        DI_LIST      *dil;           /* List of data initialization records */
        STMT_LIST    *returns;       /* All statements with returns for     */
                                     /*   this proc                         */
        LWORD        csize;          /* Code size for routine (in bytes)    */
        STMT_LIST    *jmp_list;      /* List of jumps (breaks and nexts)    */
                                     /*   that are not in any loops         */
        struct symbol_list_head *loc_hd_ptr;  /* Ptr to status display      */
                                              /*   local vars               */
        STMT        *stack_hwm;      /* High stack usage statement for      */
                                     /*   this procedure                    */
        } proc;
    };
typedef struct PROC_INFO_T PROC_INFO;

union STMT_TYP_T /* seems on endian issue */
    {
    IF_VAL         if_val;
    WHILE_VAL      while_val;
    FOR_VAL        for_val;
    END_FOR_VAL    end_for_val;
    GETS_VAL       gets_val;
    WRITE_AP       write_ap; 
    READ_AP        read_ap;
    PROC           proc;
    DECL_VAL       decl;
    SUBR_DECL      subr;    
    PROC_INFO      *pinfo;
    RETURN_VAL     rval;
    TRAP_VAL       trap_val;
    USE_HDWR_VAL   use_hdwr;
    USE_MOD_VAL    use_mod;
    ID_LIST        list;
    LSTR           str_val;
    GSYM_VAL       gsym_val;
    };
typedef union STMT_TYP_T STMT_TYP;

    
/* struct STMT (statement queue element):
 *
 *    s_type   - Type of stmt: K_BODY, K_FOR, K_IF, etc. (see lex_defs.h).
 *
 *    flags    - Statement flags: STMT_BP, STMT_BRKPOINT, etc.
 *               (search for 'Statement flags' in this file).
 *
 *    next     - Next stmt in queue.
 *
 *    prev     - Previous stmt in queue except for cont stmts whose prev
 *               points to the stmt that it is continuing.
 *
 *    cont     - Continuation stmt: This is not a continuation stmt in the 
 *               sense of the pattern compiler where stmts can be on more than
 *               one line.  In the cadence compiler, the cont stmt is needed
 *               for if-elseif-else-endif chains and procedure-body-endbody
 *               chains.  To traverse these chains, cont stmts are needed 
 *               for the middle members of the chains.  An if-chain's middle 
 *               members are the elseif and else stmts; a procedure-chain's 
 *               middle member is the body stmt.  Details on traversing 
 *               if-chains are given below.
 *               Continuation stmts are also used in code generation and
 *               breakpoint setting:  In g_elseif() (see "ltx2/gen_stmt.cxx"),
 *               part of the elseif code is generated on the stmt's code_block
 *               and part on the cont stmt's code_block.  In step_prog() 
 *               (see "editor/debugger.cxx"), the breakpoint for an elseif 
 *               is set on its cont stmt.
 *               IMPORTANT: If the cont field is ever used with statements 
 *                          other than else, elseif, and body stmts, the
 *                          macro s_cont() in cmanag.h must be updated.
 *
 *    scope    - Points to stmt whose scope this stmt is in.  
 *               Examples:
 *                   1) In a while-loop: All stmts in the loop excluding the
 *                      while but including the endwhile are in while's scope.
 *                      The scope ptr of the while points outside the loop to 
 *                      the stmt whose scope the loop is in.
 *                      Since an unclosed endwhile (closed == NO) never points
 *                      to a while stmt, check the endwhile's closed field 
 *                      before using its scope pointer to locate the matching 
 *                      while.
 *                   2) In an if-chain: The scope ptr of all chain members
 *                      except the endif (that is: the if, elseif, and else
 *                      stmts) point to the same stmt, namely, the stmt whose
 *                      scope the chain is in.
 *                      The scope of the endif points to the preceding member
 *                      of the chain (which can be an if, elseif, or else).
 *                      The scope of the cont stmt of closed elseif and else
 *                      stmts point to the preceding member of the chain.
 *
 *    end      - Only used in multi-line stmts (if-chains, while-loops, etc.).
 *               Examples:
 *                   1) In a while-loop: The while stmt's end ptr points to the
 *                      endwhile stmt.  If there is no endwhile, the while
 *                      stmt is unclosed (closed == NO) and the while stmt's 
 *                      end pointer points to itself.  This pointing to oneself
 *                      appears to happen whenever the first stmt of a 
 *                      multi-line stmt is unclosed (have checked: if, for, 
 *                      and while stmts).
 *                   2) In an if-chain: If the next member of the chain is an
 *                      elseif or else, end points to the next member's cont 
 *                      stmt.  If the next chain member is an endif, end 
 *                      points to it.  If there is no next chain member, this
 *                      section of the if-chain is unclosed (closed == NO) and 
 *                      end is not used. 
 *
 *    typ      - A union whose structure is decided by the stmt's s_type.
 *               See STMT_TYP_T in this file for the members of the union.
 *
 *    symbols  - Points to the list of symbols used by this stmt.
 *
 *    txt      - Text of the stmt except for cont stmts.  For cont stmts
 *               of elseif and else stmts, txt is NULL.  For cont stmt of
 *               body stmt, txt is "continuation from previous stmt".
 *
 *    status   - Equals NO_ERROR (0) if no error on stmt.  Otherwise, stmt 
 *               is in error (see ltx2_error.h for error list).
 *
 *    closed   - YES for closed stmts and closed multi-line stmts.  
 *               Before using a while stmt's end pointer to find the matching
 *               endwhile (or the endwhile stmt's scope pointer to find 
 *               the matching while), first check to see that the while
 *               (or endwhile) stmt is closed.  Do the same with for and
 *               endfor stmts.  If-chains are discussed below.
 *
 *    brk_point  - YES if this stmt has a breakpoint on it.
 *
 *    brk_attr   - Symbol used to print breakpoint attribute (in attributes
 *                 column of editor).  For simple breakpoints, it is 'b'.  
 *                 It is set in set_breakpoint() in "editor/debugger.cxx".
 *
 *    indent     - Only used for debug (see d_print_scope_stmt() in 
 *                 editor/cmanag.cxx).
 *
 *    code_block - Contains the code generated by this stmt along with the
 *                 information needed to generate VTI code for this stmt.
 *                 See 'struct code_block_t' in this file for the data 
 *                 structure.  See ltx2/gen.c to see code_block in action.
 *
 *
 *    Traversing an if-chain:
 *        To go down the chain:
 *            If stmt on chain has closed == YES, use its end pointer to locate 
 *            either the endif stmt or the cont stmt of the next chain member.  
 *            After locating this stmt, check its s_type.  If s_type == K_ENDIF,
 *            this stmt is the endif and we are at bottom of chain.  Otherwise,
 *            we are at the cont stmt of the next chain member, so we must use
 *            the cont stmt's prev pointer to obtain the chain member.  
 *            (If our original stmt has closed == NO, chain is in error because
 *            there is no next chain member.)  
 *            See d_print_stmts() in ltx2/debug.cxx or find_end_if() in 
 *            editor/debugger.cxx for downward traversal code.
 *
 *        To go up the chain: 
 *            1) For endif stmt: If endif stmt has closed == YES, use scope
 *               pointer to locate previous chain member.  (If closed == NO, 
 *               chain is in error because there is no previous chain member.)
 *            2) For elseif and else stmts: First use cont pointer to get cont
 *               stmt.  If cont stmt has closed == YES, use its scope pointer to
 *               locate previous chain member.  (If closed == NO, chain is 
 *               in error because there is no previous chain member.)
 *            See d_print_stmts() in ltx2/debug.cxx or 
 *            make_if_chain_terminal_jumps() in editor/debugger.cxx for 
 *            upward traversal code.
 */

#ifdef __cplusplus
    struct STMT
#else
    struct stmt
#endif
    {
    LEX_VAL  s_type;
    LWORD    flags;
    STMT     *next;
    STMT     *prev;
    STMT     *cont;
    STMT     *scope;
    STMT     *end;
    STMT_TYP typ;
    SYM_LIST *symbols;              
    TEXT     *txt;
    INT      status; 
    TBOOL    closed;
    TBOOL    brk_point;
    TEXT     brk_attr;
    INT      indent;        /* for debug purposes only */
    CODE_BLOCK *code_block;   
    Component  *macro_component;
    TEXT     *warn;
    };

/* Statement list */ 

struct stmt_list
    { 
    STMT             *s; 
    struct stmt_list *next; 
    };
                                       

/* Statement flags */ 

#define STMT_BP           0x0001   /* Statement is out of place */ 
#define STMT_BRKPOINT     0x0002   /* Statement has a breakpoint */
#define STMT_USERR        0x0004   /* Statement error is not in parsing,
                                      but when statement is "used" */
#define STMT_CALL         0x0008   /* Statement is part of current call chain */
#define STMT_INTERNAL     0x0010   /* Internal statement */ 
#define STMT_IFF          0x0020   /* Interface function (on_start, etc.) */
#define STMT_IS_SET       0x0040   /* Statement begins with K_SET keyword */
#define STMT_static      0x0080   /* Private statement */ 
#define STMT_NO_CHECK_OBJ 0x0100   /* Don't check type of object */ 


/* Procedure Information flags */ 

#define PI_CODE_CHNG    0x0001      /* the code has changed for this proc 
                                       since it was last resolved */
#define PI_ON_STACK     0x0002      /* this procedure is currently 'in use', 
                                       ie it has a frame on the stack */
#define PI_CURRENT      0x0004      /* this procedure is the current proc, 
                                       ie execution stopped in this proc */
#define PI_FUNCTION     0x0008      /* routine is a function */ 
#define PI_PROCEDURE    0x0010      /* routine is a procedure */    
#define PI_VARS         0x0020      /* variable declaration area */
#define PI_PBLK_CHNG    0x0040      /* the proc block for this proc 
                                       has changed since it was last
                                       loaded into the TC */
#define PI_QUEUE_SAFE   0x0080      /* The routine is declared queue_safe */   
#define PI_INITED_Q_STATE_CHANGE  0x0100  /* Routine's Q_STATE_CHANGE has
                                             been initialized */

// gap: 0x0100 is available

#define PI_PING_PONG    0x0200      /* Procedure is on stack below a ping-pong
                                       to enVision */

/* Values for the flags field of the E_LIST structure */                           

#define VD_DATA         0x0001      /* Used to indicate variable data [saps]  */
#define PTN_DATA        0x0002      /* Pattern data               */
#define BLK_DATA        0x0004      /* Block data                 */
#define FAST_ADDR_RB    0x0008      /* Used to indicate that in the action
                                       packet we should place the address of
                                       a variable where the result is to go.
                                       It combines write & read action packet */

/* Values for the flags field of the WRITE_AP structure */

#define USE_SAP_F       0x0001      /* Used to indicate variable data [saps]  */
#define ALARM_START     0x0002      /* Start alarm window but don't wait for
                                       completion                 */    
#define ALARM_WNDW      0x0004      /* Start & wait for complete alarm window */
#define PREPARE_TO      0x0008      /* Indicates prepare on event statement   */
#define DUAL_AP         0x0010      /* Indicates that 2 action packets are
                                     * needed for LINTEL endian issues        */
                                     

/* get_expr() flags for defining what sort of type checking should be performed
 * on the result (internal type checking cannot be modified)
 */ 
#define SCALAR          0x0001      /* allow scalars to substitute for arrays*/ 
#define FORCE_TYP       0x0002      /* force the expression to one type */ 
#define NO_CHECK        0x0004      /* do no type checking on resulting expression */
#define ANY_ARRAY       0x0008      /* don't check for matching array bounds */ 
#define CAST_NUMERIC    0x0010      /* cast any mismatched numeric to the 
                                       expected numeric type */ 
#define CAST_WIDER_NUM  0x0020      /* cast any smaller mismatched numeric 
                                       to the expected numeric type */
#define CAST_STRING     0x0040      /* cast numeric types to strings */
#define NO_MULTISITE    0x0080      /* Forbid multisite expressions */
#define MULTISITE_AGREE 0x0100      /* Both must be multisite or not multisite */
#define ENVISION_INIT_EXPR 0x0200   /* enVision initializer (can use string to init) */
#define ARRAY_MUST_BE_LVAL 0x0400   /* Array must be an lval */
#define MULTIHACK       0x0800      /* Allow a 1-D multisite array to be 
                                       matched with a regular 1-D array */
#define ARRAY_OF_AGREE  0x1000      /* Both must be "array of" or not "array of" */
#define NO_CHECK_OBJECT_TYPE 0x2000 /* Don't check object type agreement */
#define QUEUE_ARG       0x4000      /* Argument to a queue call.  Allow multisite
                                       use for any single site arg. */
#define DEFAULT_TC      FORCE_TYP   /* default type checking */

/* check_dims() flags (also uses MULTIHACK flag from above) */
#define NO_ERROR_PRINT  0x0001      /* Don't print error info */


/* Argument flags -- currently only set for bifs */

#define ARG_ADDRESS_ONLY 0x0001     /* forces only an address to be 
                                       pushed on the stack for this 
                                       argument.  Normally, bifs are
                                       passed a more complex structure */ 
#define ARG_VP_ACC    0x0002        /* this argument refers to the 
                                       vector processor accumulator - 
                                       the special vp_acc flag should 
                                       be pushed */ 

    /*****************************************************************************/
    /*   Queue safe flag definition                                              */
    /*****************************************************************************/
#define IS_Q_SAFE       0x0001
#define Q_REF_ARGS      0x0002       /* one or more args are out or in_out */
#define Q_STATE_CHANGE  0x0004       /* State of queue_safe changed        */
         
 
/* Misc Defines */ 

#define MAX_ERR_SIZE    1025    /* maximum size of error message */

#ifdef  _LTX_CXX
    }
#endif

#endif /* LTX2_H */
