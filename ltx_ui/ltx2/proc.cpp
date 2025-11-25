/* 
 *  Proc.c  -  Parses procedure and function definitions and calls
 *
 *          Copyright 1988 - 1991, LTX Corporation
 *
 *       REVISION HISTORY : most recent first
 * 
 *       99-10-21   wbm     Remove BLTIN_CONFLICT as an error condition
 *       96-09-24   tomb    Resolve compilation messages reported by insight of
 *                          insure++ 3.0 (SPR 9306).
 *       04-mar-89   NDG  :  set the ST_PRIVATE flag for private function symbols     
 *                           ( in use_proc_def )
 *       01-mar-89   NDG  :  set the ST_IFF flag for interface function symbols ( i.e. on_start )    
 *                           ( in use_proc_def )
 *       16-JUN-88   JTM  : changed handling in check_proc_parms of lines defining parameters
 *                          that have other declarations that are not declared
 *       18-may-88   NDG  : allow SET,LIST, STRING
 *                          to be the return type of a function
 */

#include <ctype.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "include/ltx_std.h"
#include "include/proc.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/globals.h"
#include "include/util.h" 
#include "include/expr.h"
#include "include/gen.h"
#include "include/proc_num.h"
#include "include/tp.h"
#include "include/dbg_cmds.h"  
#include "include/internal.h"
#include "include/gsym.hxx"
#include "include/heap.h"
#include "include/panic.h"
#include "include/subs.h"
#include "include/strlib.h"
#include "include/statement.h"
#include "include/ltx2_debug.h"
#include "include/decs.h"
#include "include/reduce.h"
#include "include/cedsubs.h"
#include "include/t_stmts_util.h"
#include "include/edsym.h"
#include "include/tc_tmethod.h"
#include "include/bif.h"     
#include "include/sbif.h"     
#include "mtplib/mtp_proc_info.hxx"
#include "include/cmanag.h"

extern int parse_error_num;  // Defined in subs.cxx
//#define DEBUG_BGC

PRIVATE ARG_LIST *parse_bif_args(PARM *p, TDEF *rtyp);
PRIVATE ARG_LIST *parse_user_args(SYMBOL *sym, LWORD q_flag);
PRIVATE BOOL     valid_routine_name(LEX_VAL tok);

PRIVATE SUBR_LIST *free_subr_nums = NULL;


/*-h-   VOID parse_routine_def(LEX_VAL stmt_type, STMT *s, LWORD q_flag)
 * 
 *      LEX_VAL stmt_type   - type of statement (K_FUNCTION or K_PROCEDURE)
 *      STMT    *s          - current statement
 *      BOOL    q_flag      - statement was preceded by queue_safe token
 * 
 *      Parses a function or procedure definition.
 */ 

VOID parse_routine_def(LEX_VAL stmt_type, STMT *s, LWORD q_flag)
    { 
    SUBR_DECL *subr;
    LEX_VAL   t;
    ID_LIST   *cparm, *last; 
    LCOUNT    bsize, size;
    DIM_LIST  *dim, *d;
    TDEF      typ;   
    INT       conf_count;
    INT       err = 0;

    s->s_type = stmt_type;
    subr = &(s->typ.subr);
    subr->q_flags = q_flag;
#ifdef DEBUG_BGC
    if (subr->q_flags & IS_Q_SAFE)
        printws6f("parsing a queue_safe routine definition\n");
#endif
    // Get routine name 
    t = get_tok();
    if (!valid_routine_name(t))
        p_error(MISSING_TOK, cur_lex_txt(t), lex_txt(L_IDENT)); 
    subr->name_pos = curval.pos;
    subr->name = strmake(curval.vals.id);

    // Initialize tmethod variables
    subr->tmethod_mod_buff = NULL;
    subr->tmethod_entry_pt = NO;

    if (cur_mod->tmethod_sym)  // In a test method module
        {
        // Inside Cadence, all methods in tmethod module are treated as private.
        // This is important because otherwise the entry points "Param_Check",
        // "Initialize", etc. would be viewed as multiply-defined by modules
        // using them.  However, in "editor/mtp_proc_msg.cxx" entry points are 
        // exported to enVision since the entry points are called by enVision.
        s->flags |= STMT_PRIVATE; 

        MethodName method = string_to_method_enum(subr->name);
        if (method != NOT_AN_ENTRY_POINT)
            subr->tmethod_entry_pt = YES;

        // Add routine's symbol to test method module's list of routines
        set_proc_symtab(NULL);                // use global table 
        subr->sym = declare_sym(subr->name, s);    
        cur_mod->tmethod_gsym->add_proc_sym(subr->sym);
        
        if (!cur_mod->tmethod_sym)       // Must be in a test method module (can't
            err = BAD_TMETHOD_DECL_POS;  // use scope check since its type is X_PROC).
                                         // Set err and keep parsing because we want
                                         // an EDBUFF to be set up.

        subr->tmethod_mod_buff = cur_mod;
        }

    // Handle parameter list.  Test method entry points can't have one. 
    subr->parm_ids = (ID_LIST *)NULL;
    if (subr->tmethod_entry_pt)
        {
        if (found(O_LPAREN)) 
            need(O_RPAREN);
        }
    else
        {
        if (found(O_LPAREN)) 
            {
            last = (ID_LIST *)NULL;
            do // Gather parameters
                {
                need(L_IDENT);
                cparm = (ID_LIST *)calloc(1, sizeof(ID_LIST)); 
                cparm->id = strmake(curval.vals.id);
                cparm->pos = curval.pos;
                add_list(subr->parm_ids, last, cparm); 
                }
            while (found(O_COMMA));
            need(O_RPAREN);
            } 
        }

    // If parsing a procedure: Check next token (should be end-of-line),
    // zero out return type to indicate a procedure, and return.
    if (stmt_type == K_PROCEDURE)
        {
        t = get_tok(); 
        if (t != L_EOL)  // Print LPAREN error, makes most sense (e.g. procedure foo[a])
            p_error(MISSING_TOK, cur_lex_txt(t), lex_txt(O_LPAREN)); 
        back_tok(t);
        subr->typ.base_typ = 0;
        subr->typ.dim = (DIM_LIST *)NULL;
        if (err)
            p_error(err);
        return;
        }

    // Otherwise, parsing a function, so parse return value 
    need(O_COLON);
    
    memset(&typ, 0, sizeof(TDEF));

    SYMBOL *type_sym;
    size = parse_typ(&typ, s, &subr->env_type_modifier, &bsize, NO, &type_sym);
    subr->typ = typ;

    if ((subr->q_flags & IS_Q_SAFE) && is_multisite_type(typ.base_typ))
        p_error_pos (MULTI_RET_IN_Q_SAFE, curval.pos);

    typ.dim = parse_dims(typ, bsize);
    if (typ.dim)
        {
        if (subr->typ.dim)
            dim = subr->typ.dim = merge_dims(typ.dim, subr->typ.dim);
        else                                                          
            dim = subr->typ.dim = typ.dim;
        }
    else
        dim = subr->typ.dim;

    if (dim)
        {
        size = dim->hi * dim->size;     
        if (is_conf_arr(dim)) 
            { 
            conf_count = 0;
            for (d = dim; d; d = d->next) 
                {
                if (d->hi == ANY_HI) 
                    conf_count++;
                }
            if (conf_count > 1) 
                p_error_pos(ONE_CONF_DIM_ONLY, curval.pos); 
            } 
        }

    // Negative size is an error.  Zero size means size unknown--let push_dummy() 
    // calculate the smallest possible element.
    if (size < 0)
        p_error_pos(NEG_SIZE_RETURN_VAL, curval.pos, size); 
    else if ((subr->typ.base_typ & (ST_SET + ST_LIST_TYPE + ST_STRING)) && !size)  
        subr->return_len = 0; 
    else
        {
         // For sets, return_len is number of bits.
         // For other types, number of bytes.
         if (subr->typ.base_typ & ST_SET)  
             subr->return_len = bsize;   
         else
             subr->return_len = size;
        }

    if (err)
        p_error(err);
    }  


/*-h-   COUNT use_proc_def (pinfo_arg, s) 
 * 
 *      PROC_INFO   *pinfo_arg      - current internal procedure information
 *      STMT        *s          - statement containing a parsed procedure  
 *                                declaration 
 * 
 *      Use_proc_def takes a parsed procedure declaration and 
 *      inserts all the correct information in the symbol table 
 *      for the procedure.  If any errors are encountered, they 
 *      are returned and error_text and error_pos are set accordingly.
 * 
 * NOTE: 
 *      JTM     21-JUN-88   Do not compute any procedural parameter offsets if
 *                          the procedure is in error (multiply-defined, etc)
 */ 

COUNT use_proc_def (PROC_INFO *pinfo_arg, STMT *s)
    { 
    SYMBOL      *sym;
    SUBR_DECL   *subr;
    ID_LIST     *cid;
    SYM_LIST    *last; 
    SYM_LIST    *cparm;
    IFF_DESCR   *ifd;
    COUNT       status;

    pinfo_arg->flags &= ~(PI_PROCEDURE | PI_FUNCTION);
    pinfo_arg->flags |= ( (s->s_type == K_FUNCTION) ? PI_FUNCTION : PI_PROCEDURE );
    subr = & (s->typ.subr);
    s->status = status = NO_ERROR;

#ifdef DEBUG_BGC
    printf ("In use_proc_def, subr->q_flags = %08hX, pinfo_flags = %08hX \n",
            subr->q_flags, pinfo_arg->flags);
    printf ("STMT: %s\n", s->txt);
#endif
    
    // If the proc def is changing state of queue_safe, in either direction
    if ((pinfo_arg->flags & PI_INITED_Q_STATE_CHANGE) &&
         (((subr->q_flags & IS_Q_SAFE) && !(pinfo_arg->flags & PI_QUEUE_SAFE)) ||
         (!(subr->q_flags & IS_Q_SAFE) && (pinfo_arg->flags & PI_QUEUE_SAFE))))
        {
        subr->q_flags |= Q_STATE_CHANGE;
        }

    // Q_STATE_CHANGE is now properly initialized (to 0 the first time thru)
    pinfo_arg->flags |= PI_INITED_Q_STATE_CHANGE;

    if (subr->q_flags & IS_Q_SAFE)
        pinfo_arg->flags |= PI_QUEUE_SAFE;
    else
        pinfo_arg->flags &= ~PI_QUEUE_SAFE;

    /*get interface function descriptor, if there is one*/
    ifd = dummy_subr_descr (subr->name);
    if (ifd && !(s->flags & STMT_INTERNAL)) /* interface function */
            s->flags |= STMT_IFF;

  /*check for internal procedures*/ 
    if (s->flags & STMT_INTERNAL) 
        {
        pinfo_arg->proc_num = ifd->pnum;
        s->flags &= ~STMT_USERR; 
        return (status);
        }        

  /*get the procedure name and look it up*/
    set_proc_symtab (NULL);     /* forces global table */
    subr->sym = pinfo_arg->sym = sym = declare_sym (subr->name, s);    
    status = s->status; 
    pinfo_arg->tmethod_entry_pt = subr->tmethod_entry_pt;

    if ((sym->flags & ST_DEFINED) && !(sym->flags & ST_IMPORTED))
        {
        status = subr->status =
            setup_error_info (MULTIPLY_DEF, subr->name_pos, subr->name);
        }        
    
  /*fill up the symbol table values*/
    if (!subr->status) 
        {
        sym->active_decl = s;

        if (subr->q_flags & IS_Q_SAFE)
            sym->sym_class = SC_QS_FUNC;
        else if (subr->tmethod_entry_pt != 0)
            sym->sym_class = SC_TMETHOD_FUNC;
        else 
            sym->sym_class = SC_FUNC;

        sym->flags &= 
            ~(ST_EXTERNAL | ST_IMPORTED | ST_RESOLVED | ST_IFF | ST_PRIVATE);
        sym->flags |= ST_DEFINED;  
        if (s->flags & STMT_IFF) 
            sym->flags |= ST_IFF;  
        if (s->flags & STMT_PRIVATE) 
            sym->flags |= ST_PRIVATE;  
        sym->typ = subr->typ; 
        pinfo_arg->proc_num = next_proc_num();
        sym->offset = pinfo_arg->proc_num;
        sym->value.vals.func_def = (PROC_DEF *) calloc (1, sizeof (PROC_DEF));
        }

  /*check for proper declaration of interface function*/
    if (s->flags & STMT_IFF) /* interface function */
        {
        if (ifd->result.base_typ)   /* must be a function */
            {
            if (!subr->typ.base_typ)    /* declared as a procedure */
                status = subr->status = 
                    setup_error_info (NOT_A_PROCEDURE, subr->name_pos, subr->name);
            else if (!typ_eq (subr->typ, ifd->result))   /* wrong type */
                status = subr->status = 
                    setup_error_info (BAD_FUNC_TYPE, subr->name_pos, subr->name,
                                      d_find_type (ifd->result.base_typ));
            }
        else if (subr->typ.base_typ) /* must be procedure */
            status = subr->status = setup_error_info (NOT_A_FUNCTION, subr->name_pos, subr->name);
        }
 
  /*get the list of parameters*/
    set_proc_symtab (pinfo_arg);    

    /* The following are invalid for all return types (2004-10-26 jhj, spr 91445)
     * - "array of"
     * - structs
     * - integer enum arrays (excluding multisite)
     * - string objects
     */
    BOOL is_array = subr->typ.dim && (subr->typ.dim->next || !is_multisite_type(subr->typ.base_typ));
    if (is_array_of_type(subr->typ.base_typ))
	status = subr->status = setup_error_info (ARRAY_OF_ONLY_FOR_ARGS, subr->name_pos);
    else if (is_struct_type(subr->typ.base_typ))
	status = subr->status = setup_error_info (TEST_STRUCT_MUST_BE_IN_OUT, subr->name_pos);
    else if (is_array && subr->env_type_modifier && (subr->typ.base_typ & ST_INTEGER))
        status = subr->status = setup_error_info (BAD_ARRAY_TYPE, subr->name_pos, "integer enumeration");
    else if (subr->env_type_modifier && (subr->typ.base_typ & ST_STRING))
        status = subr->status = setup_error_info (BAD_RETURN_TYPE, subr->name_pos, "string object");

    /* The following are invalid for test method entrypoint return types (2004-10-26 jhj, spr 91445)
     * - boolean arrays (excluding multisite)
     * - short & word arrays (excluding multisite)
     * - string arrays (excluding multisite)
     * - pin, pin list, & pingroup arrays (excluding multisite)
     * - sets, word lists, & groups
     */
    else if (subr->tmethod_entry_pt)
        {
        if (is_array && (subr->typ.base_typ & (ST_BOOLEAN | ST_SHORT | ST_WORD | ST_STRING | ST_PIN | ST_PIN_LIST | ST_PIN_GROUP)))
            status = subr->status =
                setup_error_info(TMETHOD_BAD_ARRAY_TYPE, subr->name_pos, d_find_simple_type(subr->typ.base_typ));
        else if (subr->typ.base_typ & (ST_LIST | ST_SET | ST_GROUP))
            status = subr->status =
                setup_error_info(TMETHOD_BAD_TYPE, subr->name_pos, d_find_simple_type(subr->typ.base_typ));
        }

    /* The following are invalid for queue_safe function return types (ken_bgc)
     * - multisite variables
     */
    if (subr->q_flags & IS_Q_SAFE)
        {
        if (is_multisite_type (subr->typ.base_typ))
            status = subr->status = setup_error_info(MULTI_RET_IN_Q_SAFE, subr->name_pos);
        }

    
    if (!subr->status) 
        {
        PROC_DEF *proc = sym->value.vals.func_def;
        if (subr->tmethod_entry_pt)
            {
            proc->parms = last = NULL;
            for (STMT_SYM_LIST *ssl = subr->tmethod_mod_buff->tmethod_gsym->get_tmethod_args();
                 ssl; ssl = ssl->next)
                {
                cparm = (SYM_LIST *) calloc (1, sizeof(SYM_LIST)); 
                cparm->sym = ssl->sym; 
                add_list (proc->parms, last, cparm); 
                }
            }
        else  // Cadence routine
            {
            proc->parms = last = NULL;
            subr->q_flags &= ~Q_REF_ARGS;      /* We're testing for it again next, so clear it */
            
            for (cid = subr->parm_ids; cid; cid = cid->next)
                { 
                cid->sym = sym = declare_sym (cid->id, s); 
                if (s->status)
                    status = s->status;

                if (sym->flags & ST_DECLARED) 
                    status = cid->status = setup_error_info (MULTIPLE_PARMS, cid->pos, cid->id);
                else
                    {
                    sym->flags |= ST_DECLARED;
                    cparm = (SYM_LIST *) calloc (1, sizeof(SYM_LIST)); 
                    cparm->sym = sym; 
                    add_list (proc->parms, last, cparm); 
                    }
                if ((is_ref_arg (sym->sym_class)) && ((sym->typ.base_typ & ST_STRUCT) != ST_STRUCT))
                    subr->q_flags |= Q_REF_ARGS;
                }

                if (debug_offsets)
                    printf("parm_offsets\n");
                parm_offsets_and_size(proc->parms, 0);
            }
        pinfo_arg->proc.parm_change = YES;
        }

#ifdef DEBUG_BGC
    if (subr->q_flags & IS_Q_SAFE)
        printf("Use_proc_def %s queue_safe routine %s definition\n",
                   (subr->q_flags & Q_REF_ARGS)? "IMMEDIATE":"BUFFERED",  subr->name);
#endif

    if (status) 
        s->flags |= STMT_USERR;
    else 
        s->flags &= ~STMT_USERR;

    return (s->status = status);
    } 

/*-h-   COUNT proc_error (pinfo_arg, s) 
 * 
 *      PROC_INFO   *pinfo_arg      - current internal procedure information
 *      STMT        *s          - statement containing a parsed procedure  
 *                                declaration 
 * 
 *      Proc_error recreates the error message for an error that 
 *      was detected in Use_proc_def or check_proc_parms.  It returns 
 *      the error number and sets error_text and error_pos accordingly.
 */ 
COUNT proc_error (PROC_INFO *pinfo_arg, STMT *s)
    { 
    SUBR_DECL   *subr;
    ID_LIST     *cid;
    IFF_DESCR   *ifd;
    PARM        *p;

    subr = & (s->typ.subr);
    if (s->flags & STMT_IFF)    /* interface function */
        ifd = dummy_subr_descr (subr->name);

    switch (s->status) 
        { 
        case MULTIPLY_DEF:
            if (pinfo_arg->decl != s)
                return(setup_error_info(s->status,1,"Another procedure in this buffer "));
        case MULTIPLY_RESOLVED:
        case MULTIPLY_DEF_EXT:
        case NOT_A_PROCEDURE:
        case NOT_A_FUNCTION:
            return (setup_error_info (s->status, subr->name_pos, subr->name));

        case BAD_FUNC_TYPE:
            return (setup_error_info (BAD_FUNC_TYPE, subr->name_pos, subr->name,
                    d_find_type (ifd->result.base_typ)));

        case MULTIPLE_PARMS: 
        case UNDEF_VAR:
        case TOO_MANY_PARAMS:
            for (cid = subr->parm_ids; cid; cid = cid->next) 
                if (cid->status) 
                    return (setup_error_info (cid->status, cid->pos, cid->id));
            break;
 
        case BAD_PARAM_TYPE:
            for (cid = subr->parm_ids, p = ifd->parms; cid; cid = cid->next, p++)
                if (cid->status)
                    return (setup_error_info (BAD_PARAM_TYPE, cid->pos, cid->id,
                            d_find_types (p->typ)));
            break;

        case MISSING_PARAM:
            for (cid = subr->parm_ids, p = ifd->parms; cid; cid = cid->next, p++)
                ;
            return (setup_error_info (MISSING_PARAM, subr->name_pos,
                                      d_find_type (p->typ.base_typ)));
 
        case BAD_PARAM_SC: 
            for (cid = subr->parm_ids, p = ifd->parms; cid; cid = cid->next, p++)
                if (cid->status)
                    {
                    if (p->flags & IFF_REF)
                        return (setup_error_info (BAD_PARAM_SC, cid->pos, cid->id,
                                "out or in_out"));
                    else
                        return (setup_error_info (BAD_PARAM_SC, cid->pos, cid->id,
                                "in"));
                    }
            break;
            
        case BAD_TMETHOD_DECL_POS:
            sprintf(error_text, err_msg((COUNT)s->status));
            return s->status;

        case ARRAY_OF_ONLY_FOR_ARGS:
        case TEST_STRUCT_MUST_BE_IN_OUT:
            return (setup_error_info (s->status, subr->name_pos));

        case BAD_ARRAY_TYPE:
            return (setup_error_info (s->status, subr->name_pos, "integer enumeration"));

        case BAD_RETURN_TYPE:
            return (setup_error_info (s->status, subr->name_pos, "string object"));

        case TMETHOD_BAD_ARRAY_TYPE:
        case TMETHOD_BAD_TYPE:
            return (setup_error_info (s->status, subr->name_pos, d_find_simple_type(subr->typ.base_typ)));

        case MULTI_IN_Q_SAFE: 
            return (setup_error_info (s->status, subr->name_pos, "Multisite declarations are not allowed in queue_safe functions"));

        case MULTI_RET_IN_Q_SAFE:
            return (setup_error_info (s->status, subr->name_pos, "Multisite return types are not allowed in queue_safe functions"));

        case NO_ERROR: 
            return (NO_ERROR); 
 
        default: 
            panic ("Unexpected error number in proc_error"); 
            return (NO_ERROR); 
        }
    return(NO_ERROR);
    } 


/*-h-   COUNT check_proc_parms (pproc) 
 * 
 *      STMT    *pproc       - procedure definition statement 
 * 
 *      Check_proc_parms checks each of the parameters in a  
 *      procedure definition to insure that it has been defined 
 *      If any are not defined, the status is set accordingly.
 *      If the procedure is one of the special interface functions
 *      (on_start, etc.), the parameter declarations are checked against
 *      what is required.
 *
 *      The userr flag is also set if an error is encountered
 * NOTE:      
 *      JTM     22-JUN088   Do not actually undeclare the parameters, only report that they are not declared
 *                          so that errors will be reported if parameters are declared with another storage
 *                          class
 *      JTM     20-JUN-88   Fixed check_proc parms for multiple declarations on a line
 *      JTM     16-JUN-88       Fixed handling of parameter declaration lines that define
 *                              other identifiers that are not parameters
 *      JTM     26-MAY-88       The statement flags were being left as incorrect in the parameter 
 *                              fixing code for a correct parameter declaration.  Also must declare parameters
 *                              again becuase procedure declaration is no longer in error.  Added re-codegen
 *                              of declarations now not in erorr.
 *      JTM     24-MAY-88       The cid->status field was not being set up correctly by this routine,
 *                              as well as the new stipulation that an incomplete parameter definition
 *                              list causes all parameters to become undeclared.
 */ 
COUNT check_proc_parms (STMT *pproc)
    { 
    COUNT       stat;                        
    STMT        *s;
    ID_LIST     *cid; 
    IFF_DESCR   *ifd;
    PARM        *p;
    SUBR_DECL   *subr;
    DECL_LIST   *id_decl;                                       

    subr = &(pproc->typ.subr);

    if (pproc->flags & STMT_IFF) /* interface function */
        {
        ifd = dummy_subr_descr (subr->name);
        p = ifd->parms;
        }
    else    /* normal user function */
        p = (PARM *)NULL;

    for (cid = subr->parm_ids; cid; cid = cid->next)
        {                                                                       
        cid->status = 0;
        if (cid->sym && (!(cid->sym->flags & ST_DEFINED) || !is_arg(cid->sym->sym_class)))
            {
            pproc->status = cid->status = setup_error_info (UNDEF_VAR, cid->pos, cid->id);
            }

        if (p && p->typ.base_typ)  /* check required parameters for interface function */
            {
            if (!typ_eq (cid->sym->typ, p->typ))
                {
                pproc->status = cid->status = 
                    setup_error_info (BAD_PARAM_TYPE, cid->pos, cid->id,
                                      d_find_types (p->typ));
                }
            else if (p->flags & IFF_REF) 
                { 
                if (cid->sym && !is_ref_arg(cid->sym->sym_class)) 
                    pproc->status = cid->status  
                        = setup_error_info (BAD_PARAM_SC, cid->pos, cid->id, "out or in_out");
                } 
            else if (p->flags & IFF_VAL) 
                { 
                if (cid->sym && cid->sym->sym_class != SC_PARM && cid->sym->sym_class != SC_TMETHOD_PARM)
                    pproc->status = cid->status 
                        = setup_error_info (BAD_PARAM_SC, cid->pos, cid->id, "in"); 
                }
            p++;    /* next required parameter */
            }
        else if (p) /* do not expect a parameter */
            pproc->status = cid->status =
                setup_error_info (TOO_MANY_PARAMS, cid->pos, cid->id);
        }

    if (p && p->typ.base_typ)   /* missing required parameters */
        {
        pproc->status = 
            setup_error_info (MISSING_PARAM, subr->name_pos, d_find_type (p->typ.base_typ));
        }

    if (pproc->status)
        pproc->flags |= STMT_USERR;

/* All parameters of this procedure become undeclared if any of them are undefined or otherwise messed up.
 * This will cause an error to be shown for all parameter lines until the declaration is complete.
 * If the function declaration line is OK, all of the parameter declarations must be OK except for
 * the procedure declaration line itself being out of whack so fix the status of the various declarations
 */                       
    if (pproc->status)
        {
        for (cid = subr->parm_ids; cid; cid = cid->next)
            {      
            if (!cid->sym)
                continue;

            s = cid->sym->active_decl;
            if (s && !s->status)                                          
                {                              
                s->typ.decl.error_id = cid->sym->active_id_decl;
                s->status =  setup_error_info( UNDECLARED_PARM, cid->pos, cid->id);
                s->flags |= STMT_USERR;
                gcode_stmt(s);
                }
            }
        }
    else                                                                 
        {
        for (cid = subr->parm_ids; cid; cid = cid->next)
            {
            if (!cid->sym)
                continue;

            s = cid->sym->active_decl;
            if (s)
                {
                stat = s->status;
                s->status = 0;
                s->flags &= (~STMT_USERR);

/* Check to make sure that lines defining parameters for this procedure or function do
 * not contain any extra identifiers
 */
                for (id_decl = s->typ.decl.identifiers; id_decl; id_decl = id_decl->next)
                    {
                    if ( !((id_decl->sym = declare_sym( id_decl->ident, s ))->flags & ST_DECLARED) )
                        {     
                        s->typ.decl.error_id = id_decl;             
                        s->status = setup_error_info( UNDECLARED_PARM, id_decl->pos, id_decl->ident);
                        s->flags |= STMT_USERR;
                        break;  /* Only flag the first extraneous ID found */
                        }
                    }
/* Must re-set the statement use error because parameter declaration is now OK. 
 * AND must declare the symbol now that the procedure line no longer contains errors regarding the parameters 
 */
                if (stat != s->status)
                    gcode_stmt(s);
                }
            }
        }

    return (pproc->status); 
    }


/*-h-   VOID parse_proc(sym, s, q_flag) 
 * 
 *      SYMBOL  *sym        - symbol of the procedure name
 *      STMT    *s          - statement to parse procedure into
 *      LWORD    q_flag     - queue_safe flags
 * 
 *      Parses a procedure call.  Should be positioned immediately  
 *      after the procedure name.
 */ 

VOID parse_proc(SYMBOL *sym, STMT *s, LWORD q_inst_flag)
    {
    FUNC_DESCR  *pdescr;
    TDEF        typ;
    TDEF        rtyp;
    BOOL        queued = (q_inst_flag & IS_Q_SAFE);
    
    s->s_type = PROC_CALL;
    memset(&rtyp, 0, sizeof(TDEF));
 
    switch (sym->sym_class)
        {
        case SC_BIF:   // Built-in: Use func_tab.cxx tables to parse
            pdescr = sym->value.vals.bif;
            if (in_q_safe_scope(s) && !pdescr->bg_safe)
                p_error_str(NOT_BG_FUNCTION, sym->name); 
            s->typ.proc.args = parse_bif_args(pdescr->parms, &rtyp);
            s->typ.proc.proc_no = get_fnum(pdescr, rtyp, &typ);
            s->typ.proc.typ = typ;
            s->typ.proc.proc_def = sym;
            break;
        
        case SC_SBIF:  // Special built-in: Call associated routine to parse
            if (in_q_safe_scope(s) && !sym->value.vals.sproc->bg_safe)
                p_error_str(NOT_BG_FUNCTION, sym->name); 
            need(O_LPAREN);
            sym->value.vals.sproc->func(NO, s);
            break;

        case SC_QS_FUNC:        // Queue routine call
        case SC_FUNC:           // User routine call
        case SC_TMETHOD_FUNC:   // User tmethod entry point call (within same tmethod module) 
            if (queued && (sym->sym_class != SC_QS_FUNC))
                p_error_str(PROC_NOT_Q_SAFE, curval.vals.id);
            if (queued && (sym->typ.base_typ != ST_NONE))  //Is it a function?
                p_error_str(GENERIC, "A function cannot be used with the queue instruction");

            s->s_type = (queued) ? USER_QUEUE_CALL : USER_PROC_CALL;
            s->typ.proc.args = parse_user_args(sym, (queued) ? IS_Q_SAFE : NULL);
            s->typ.proc.proc_def = sym;
            s->typ.proc.proc_no = (COUNT)sym->offset;
            s->typ.proc.typ = sym->typ;
            break;

        default: 
            p_error_str(NOT_PROC, curval.vals.id);
        } 
    }

 
/*-h-   E_TERM *parse_func(sym, pos) 
 * 
 *      SYMBOL  *sym        - symbol associated with the function
 *      COUNT   pos         - position of function name on the line
 * 
 *      Parses a function.  Should be positioned immediately 
 *      following the function name. 
 */

E_TERM *parse_func(SYMBOL *sym, COUNT pos)
    { 
    FUNC_DESCR  *fdescr;
    SPEC_PROC   *sp;
    ARG_LIST    *args;
    BOOL        reduce;
    E_TERM      *term;
    TDEF        rtyp;
    LWORD       q_func = 0;
 
    memset(&rtyp, 0, sizeof(TDEF));
    
    switch (sym->sym_class)
        {
        case SC_BIF:   // Built-in: Use func_tab.cxx tables to parse
            // Initialize term and make sure function returns something
            term = tree(FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
            fdescr = sym->value.vals.bif;
            if (!fdescr->result.base_typ)  
                p_error_str(NOT_A_FUNCTION, sym->name);
 
            // If we're in a background procedure, and this function is not allowed 
            // inside a background procedure, it's an error.
            if (inside_queue_safe_scope && !fdescr->bg_safe)
                p_error_str(NOT_BG_FUNCTION, sym->name); 

            // Parse arguments
            args = parse_bif_args(fdescr->parms, &rtyp); 
    
            // Try to reduce function. If no reduce, fill in func descriptor.
            reduce = reduce_func(term, fdescr, args);
            if (!reduce) 
                {
                term->value.vals.func = (PROC *) calloc(1, sizeof(PROC));        
                term->value.vals.func->args = args;
                term->value.vals.func->proc_no = get_fnum(fdescr, rtyp, &term->typ);
                term->value.vals.func->proc_def = sym;
                term->value.vals.func->typ = term->typ;
                }
            break;
        
        case SC_SBIF:  // Special built-in: Call associated routine to parse
            sp = sym->value.vals.sproc;
            term = tree(FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
            need(O_LPAREN);

            // If we're in a background procedure, and this function is not allowed 
            // inside a background procedure, it's an error.
            if (inside_queue_safe_scope && !sp->bg_safe)
                p_error_str(NOT_BG_FUNCTION, sym->name); 

            term->value.vals.func = (PROC *) calloc(1, sizeof(PROC)); 
            term->value.vals.func->proc_def = sym;
            sp->func(YES, term);
            break;

        case SC_QS_FUNC:        // Queue routine call
            q_func = IS_Q_SAFE;
        case SC_FUNC:           // User routine call
        case SC_TMETHOD_FUNC:   // User tmethod entry point call (within same tmethod module) 
            term = tree(USER_FUNC_CALL, pos, (E_TERM *)NULL, (E_TERM *)NULL);
            term->value.vals.func = (PROC *) calloc(1, sizeof(PROC));        
            term->value.vals.func->args = parse_user_args(sym, q_func);
            term->value.vals.func->proc_def = sym;
            term->value.vals.func->proc_no = (COUNT)sym->offset;
            term->typ = term->value.vals.func->typ = sym->typ;
            break;

        default: 
            p_error_str(UNDEF_FUNC, sym->name); 
        } 

    return (term);
    }


/*-h-   PRIVATE ARG_LIST *parse_bif_args (p, rtyp) 
 * 
 *      PARM        *p          - array that describes the possible 
 *                                parameters for this funciton 
 *      TDEF        *rtyp       - type of the argument that determines 
 *                                the result type and/or function 
 *                                number of the bif (returned)
 * 
 *      Parses the arguments to a procedure or function.  Returns 
 *      a pointer to the argument list 
 */ 
PRIVATE ARG_LIST *parse_bif_args (PARM *p, TDEF *rtyp)
    {
    ARG_LIST    *arg, *larg, *farg;
    PARM        *fparm;
    E_TERM      *term;
    TDEF        typ;
    TDEF        ftyp;
    TDEF        ctyp;
    COUNT       pos;

    ftyp.base_typ  = 0;
    ftyp.dim       = (DIM_LIST *)NULL;

  /*assume no result type information*/ 
    rtyp->base_typ = 0; 
    rtyp->dim = (DIM_LIST *)NULL;

  /*check for no parameters*/ 
    if (!p->typ.base_typ) 
        { 
        if (found (O_LPAREN)) 
            need (O_RPAREN);
        return (NULL);
        }

    larg = farg = (ARG_LIST *)NULL;
    fparm = p;
    need (O_LPAREN);
    pos = next_pos();
 
  /*while there are parameters defined*/
    while (p->typ.base_typ)  
        {
        arg = (ARG_LIST *) calloc (1, sizeof(ARG_LIST));

      /*determine the desired type of the argument*/ 
        if (p->flags & FT_XFER_TYP)
            {
            typ = ftyp; 
            if (p->flags & FT_VP_ACC) 
                typ.base_typ |= ST_VP_ACC;
            }
        else if (p->flags & FT_XFER_SCLR) 
            { 
            typ.base_typ = ftyp.base_typ; 
            typ.dim = p->typ.dim; 
            if (p->flags & FT_VP_ACC) 
                typ.base_typ |= ST_VP_ACC;
            } 
        else if (p->flags & FT_XFER_ARR)
            { 
            typ.dim = ftyp.dim; 
            typ.base_typ = p->typ.base_typ; 
            } 
        else if (p->flags & FT_XFER_BASE_TYP) 
            { 
            typ.base_typ = ftyp.base_typ; 
            if (ftyp.base_typ & ST_LIST)
                typ.base_typ = ST_WORD; 
            else if (ftyp.base_typ & ST_PIN_LIST)
                typ.base_typ = ST_PIN; 
            else if (ftyp.base_typ & ST_GROUP) 
                typ.base_typ = ST_INTEGER; 
            else if (ftyp.base_typ & ST_SET) 
                typ.base_typ = ST_INTEGER; 
            else /* normal type */ 
                typ.base_typ = ftyp.base_typ;
            typ.dim = p->typ.dim;
            }
        else /* type is specified in descriptor */ 
            typ = p->typ;

      /*get the argument*/ 
        if (p->typ.base_typ == ST_TMID)
            {
             arg->arg.xpr = term = get_tmid ();    
             ctyp = arg->arg.xpr->typ;
             arg->is_xpr = YES;
            }  
        else if (p->flags & FT_EXPR)  
            {
            arg->arg.xpr = term = get_expr (typ, DEFAULT_TC); 
            if (p->rtyp.base_typ && !(p->rtyp.base_typ & term->typ.base_typ))
                arg->arg.xpr = cast_expression (p->rtyp, term, CAST_NUMERIC);
            ctyp = arg->arg.xpr->typ;
            arg->is_xpr = YES;
            } 
        else  
            { 
            arg->arg.lval = (LVAL *) calloc (1, sizeof(LVAL));
            need_lval (&typ, arg->arg.lval); 
            if ((p->flags & FT_VP_ACC) && (arg->arg.lval->typ.base_typ & ST_VP_ACC)) 
                { 
                ctyp = arg->arg.lval->typ; 
                ctyp.base_typ &= ~ST_VP_ACC;
                arg->is_xpr = YES; 
                arg->arg.xpr = fill_flt_expr (ST_DOUBLE, 0.0); 
                arg->flags |= ARG_VP_ACC;
                }
            else
                {
                ctyp = arg->arg.lval->typ;
                arg->is_xpr = NO;
                }
            }
 
        if (p == fparm) 
            ftyp = ctyp;

      /*make sure ftyp doesn't keep multiple types*/ 
        if (p->flags & (FT_XFER_TYP | FT_XFER_SCLR))
            ftyp.base_typ &= ctyp.base_typ;

      /*add the argument to the end of the list*/     
        add_list (farg, larg, arg);

      /*point to next parameter description*/
        p++;
 
      /*get the next delimiter*/
        if (p->typ.base_typ)  
            need (O_COMMA);
        else  
            need (O_RPAREN);
        }
 
  /*insure that vp_acc type is fully specified*/ 
    if (mtypes (ftyp.base_typ)) 
        if (farg->flags & ARG_VP_ACC) 
            p_error_pos (BAD_VP_ACC, pos, d_find_types (fparm->typ)); 
        else /* this shouldn't happen */ 
            p_error_pos (MULTIPLE_TYPES, pos, d_find_types (ftyp));

    *rtyp = ftyp;
    return (farg);
    } 


/*-h-   PRIVATE ARG_LIST *parse_user_args(SYMBOL *routine_sym, LWORD parse_q_flag) 
 * 
 *      SYMBOL   *routine_sym      - symbol of routine 
 *      BOOL      parse_q_flag     - statement was preceded by queue_safe token
 * 
 *      Runs through the arguments for a routine call building an arg list and
 *      comparing the args to the declared parameters for routine "routine_sym".
 *      Returns arg list.
 */

PRIVATE ARG_LIST *parse_user_args(SYMBOL *routine_sym, LWORD parse_q_flag)
    {
    // Handle tmethod entry points -- they never have args
    if (routine_sym->sym_class == SC_TMETHOD_FUNC)
        { 
        if (found(O_LPAREN) && get_tok() != O_RPAREN)
            p_error(TMETHOD_CALL_PARMS);
        return NULL;
        } 
    
    // Handle user routines without parameters
    SYM_LIST *parms = routine_sym->value.vals.func_def->parms;
    if (!parms)  // If no parameters, return NULL
        { 
        if (found(O_LPAREN)) 
            need(O_RPAREN);
        return NULL;
        } 

    // Handle user routines with parameters
    ARG_LIST *farg = NULL;
    ARG_LIST *larg = NULL; 
    need(O_LPAREN);

    while (parms)  // Loop thru parms and get corresponding args from routine call
        { 
        SYMBOL *parm_sym = parms->sym;
        ARG_LIST *arg = (ARG_LIST *) calloc(1, sizeof(ARG_LIST));
        arg->sym = parm_sym;
        if (!(parm_sym->flags & ST_DEFINED))
            p_error(PARM_NOT_DECL, parm_sym->name, routine_sym->name);
        parse_error_num = parm_sym->typ.base_typ;  // Used by err_msg()

        if (is_ref_arg(parm_sym->sym_class))  // Pass by reference
            { 
            WORD xpr_flag = (DEFAULT_TC | ARRAY_OF_AGREE);

            if (parse_q_flag & IS_Q_SAFE)
                xpr_flag |= QUEUE_ARG;  // Allow multisite for single site

            arg->is_xpr = NO;
            arg->arg.lval = (LVAL *) calloc(1, sizeof(LVAL)); 
            need_lval(&parm_sym->typ, arg->arg.lval, xpr_flag); 

            SYMBOL *lval_sym = arg->arg.lval->sym;

            if (lval_sym->sym_class == SC_PARM && in_q_safe_scope(cur_stmt))
                p_error(Q_SAFE_PROC_IN_ARG_PASSED_REF, lval_sym->name);

            if (lval_sym->typ.base_typ & ST_CONST)  // ST_CONST variables can't be passed by ref
                {
                SYMBOL *field_sym;
                SYMBOL *struct_sym;
                TEXT   *field_name = NULL;
                TEXT   *struct_name = NULL;

                get_struct_syms(lval_sym->name, &struct_sym, &field_sym);
                if (field_sym)
                    {
                    field_name = strrchr(field_sym->name, '.');
                    field_name++;
                    }

                if (struct_sym)
                    struct_name = struct_sym->gsym->get_sym()->name;

                // Can't pass const struct fields by ref
                if (field_name && struct_name)
                    p_error(CONST_FLD_CANT_BE_REFPARM, field_name, struct_name);

                // Can't pass strings that represent objects (and are declared
                // by: "in_out string <object_name>: . . .") by reference
                if (is_string_type(lval_sym->typ.base_typ))
                    p_error(OBJECT_CANT_BE_REFPARM, lval_sym->name);
                } 
            } 

        else  // Pass by value -- accept expressions 
            {
            WORD xpr_flag = (DEFAULT_TC | ARRAY_OF_AGREE);

            if (parse_q_flag & IS_Q_SAFE)
                xpr_flag |= QUEUE_ARG;  // Allow multisite for single site

            arg->is_xpr = YES;
            arg->arg.xpr = get_expr(parm_sym->typ, xpr_flag);
            } 

        add_list(farg, larg, arg);
        parms = parms->next; 
        if (parms) 
            need(O_COMMA); 
        }                
    need(O_RPAREN);

    return farg;
    }


/*-h-   VOID parse_return (s) 
 * 
 *      STMT    *s      - statement to fill with parsed return 
 * 
 *      Parse_return parses a return statement.  It does not check 
 *      for a matching return type -- that is done by use_return(). 
 *      If the expression in return is NULL it indicates a return 
 *      w/o a value to return (ie for a procedure). 
 */ 
VOID parse_return (STMT *s)
    { 
    LEX_VAL     t;
    RETURN_VAL  *rval;

    rval = &(s->typ.rval);
    t = get_tok();
    rval->pos = curval.pos;
    
    if (t == O_LPAREN)
        { 
        rval->expr = get_expr (no_typ, NO_CHECK);
        rval->btype = rval->expr->typ.base_typ;
        need (O_RPAREN); 
        } 
    else /* no return value */ 
        {
        back_tok (t);
        rval->expr = (E_TERM *)NULL;
        rval->btype = 0;
        } 
 
    }


/*-h-   COUNT use_return (pinfo_arg, s) 
 * 
 *      PROC_INFO       *pinfo_arg      - current internal routine information
 *      STMT            *s          - statement containing a parsed 
 *                                    return statement 
 * 
 *      Use_return checks the return statement versus the pinfo 
 *      to insure that the return value is of the correct type. 
 *      It returns the associated status and sets error_text and  
 *      error_pos accordingly. 
 * 
 *      Note that parse_return stores the original base type of the 
 *      return expression in rval.btype.  This allows the expression
 *      type to be modified to match the current function type 
 *      repeatedly (in the editor)
 */ 
COUNT use_return (PROC_INFO *pinfo_arg, STMT *s)
    { 
    STMT        *decl; 
    TDEF        typ; 
    TEXT        typ_text[255];
    RETURN_VAL  *rval;
 
  /*assume no error*/
    s->flags &= ~STMT_USERR;
    s->status = NO_ERROR;

  /*add this stmt onto the list of return statements in the pinfo*/ 
    pinfo_arg->proc.returns = add_stmt_list (pinfo_arg->proc.returns, s);

  /*If routine is not declared, assume ok*/
    if (!(decl = pinfo_arg->decl)) 
        return (NO_ERROR);

    typ = decl->typ.subr.typ; 
    rval = &(s->typ.rval); 

    if (typ.base_typ) 
        {
        if (!rval->expr) 
            s->status = setup_error_info (WRONG_TYPE, rval->pos, "No", d_find_types (typ));
        else  
            { 
            rval->expr->typ.base_typ = rval->btype;
            if (typ_compat(typ, rval->expr->typ)) 
                {
                rval->expr->typ.base_typ &= typ.base_typ;
                }
            else /* not type compatible */
                {
                strcpy (typ_text, d_find_types (typ));
                s->status = setup_error_info (WRONG_TYPE, rval->pos, 
                            d_find_types (rval->expr->typ), typ_text);
                }
            }
        }
    else /* no typ indicates a procedure */ 
        if (rval->expr) 
            s->status = setup_error_info (WRONG_TYPE, rval->pos,  
                        d_find_types (rval->expr->typ), "no"); 
 
    if (s->status) 
        s->flags |= STMT_USERR; 
    return (s->status);
    }


/*-h-   FUNC_DESCR *sptab (tab, hi, s, size)
 *
 *      FUNC_DESCR  *tab        - the ordered list of function and 
 *                                procedure names to match
 *      COUNT       hi          - maximum item in tab
 *      TEXT        *s          - pointer to string to be looked up
 *      COUNT       size        - number of characters in s
 *
 *      Scan an ordered list for a match.  Return a pointer to the 
 *      element found or NULL if nothing found 
 */
FUNC_DESCR *sptab(FUNC_DESCR  *tab, COUNT  hi, TEXT *s, COUNT  size)
    {
    int    j;
    TEXT   *q;
    const char *r;
    int    diff, mid, lo;

    for (lo = 0; lo < hi; )
        {
        mid = (hi + lo) >> 1;
        r = tab[mid].name;

        j = (WORD)*r++;  /********************************************************/
        if (j == 118)    /***** THIS INCREDIBLE JUNK IS BECAUSE THE SUN COMPILER */
            j = 11;      /***** I'M USING CAN'T INITIALIZE RIGHT                 */

        if (!(diff = j - size))
            for (j = 0, q = s; j < size; ++j)
                if ( (diff = (*r++ - *q++)) )
                    break;
        if (diff < 0)
            lo = mid + 1; 
        else if (!diff)
            return (&tab[mid]);
        else
            hi = mid;
        }
    return (NULL);

    }
 
/*-h-   LWORD next_proc_num () 
 *
 *      Next_proc_num returns the next routine number to use 
 *      for a new routine.   
 */ 
LWORD next_proc_num ()
    { 
    LWORD       pnum;
    SUBR_LIST   *temp;

    if (free_subr_nums) 
        { 
        pnum = free_subr_nums->subr; 
        temp = free_subr_nums; 
        free_subr_nums = free_subr_nums->next;
        lfree ( (TEXT *)temp); 
        return (pnum); 
        } 
    else
        return (proc_num++); 
    }

/*-h-   VOID free_subr_num (num) 
 * 
 *      LWORD       *num        - subroutine number no longer used 
 * 
 *      Free_subr_num frees up the subroutine number so that it 
 *      can be used again 
 */ 
VOID free_subr_num (LWORD num)
    { 
    SUBR_LIST   *s;
 
  /*Don't put special proc numbers in the free list*/
    if (num < FIRST_USER_PROC) 
        return;

    s = (SUBR_LIST *) calloc (1, sizeof (SUBR_LIST)); 
    s->subr = num; 
 
    s->next = free_subr_nums; 
    free_subr_nums = s; 
    }


/*-h-   BOOL valid_routine_name(LEX_VAL tok)
 *
 *      LEX_VAL   tok  -  token
 *
 *      Returns true if token is a valid routine name -- that is, the token
 *      is an identifier, "Execute", or "Initialize".  The last two are 
 *      test method entry points.  The tmethod entry point "Param_check"
 *      is parsed as an identifier.
 */

BOOL valid_routine_name(LEX_VAL tok)
{
    return (tok == L_IDENT || tok == K_EXECUTE || tok == K_INITIALIZE);
}

/************************** CONTROL FLOW ANALYSIS ****************************/

/* #define FLOW_DEBUG  // Uncomment for debugging printf's */

typedef struct 
{
    STMT *stmt;
    BOOL returns;
} FLOW_ITEM;

typedef struct 
{
    PROC_INFO *pinfo;
    STMT      *start_s;
    STMT      *end_s;
    BOOL      has_else;
} WARNING_INFO;

#define UNREACHABLE_MAX 20

WARNING_INFO needs_return;
WARNING_INFO unreachable_list[UNREACHABLE_MAX];

INT unreachable_index = -1;

extern void print_warning_header(MOD_BUFF *mbuff);   // From "cmanag.cxx"


/* void dump_flow_stack(FLOW_ITEM *stack, INT top)
 *
 *      FLOW_ITEM  *stack  -  stack to dump
 *      INT        top     -  start dump using this top
 *
 *   Dump flow stack starting at "top".
 */

PRIVATE void dump_flow_stack(FLOW_ITEM *stack, INT top)
{
    printf("\nFLOW STACK:\n");
    printf("  Level   Returns    Stmt\n");
    for (int i = top; i >= 0; i--)
        {
        printf("   %4d         %d    '%s'\n", 
               i, stack[i].returns, stack[i].stmt->txt);
        }
}


/* void save_needs_return(PROC_INFO *lcl_pinfo, STMT *start_s, STMT *end_s, BOOL has_else) 
 *
 *      PROC_INFO  *pinfo    -  procedure info for routine
 *      STMT       *start_s  -  if non-NULL, starting stmt of an
 *                              if-...-endif chain that will solve "needs
 *                              return" with a return in an else clause
 *                              (see print_needs_return()).
 *      STMT       *end_s    -  if non-NULL, ending stmt of an
 *                              if-...-endif chain that will solve "needs
 *                              return" with a return in an else clause.
 *      BOOL       has_else  -  YES if there's an else-clause, NO otherwise.
 *
 *   Called by analyze_flow() to save information needed to print out 
 *   "needs return" warnings.  These warnings are only printed in batch 
 *   mode and they are printed after program is compiled.
 */

PRIVATE void save_needs_return(PROC_INFO *lcl_pinfo, STMT *start_s, STMT *end_s, INT has_else)
{
    // Only save for functions
    if (!lcl_pinfo->decl || lcl_pinfo->decl->s_type != K_FUNCTION)
        return;

#ifdef FLOW_DEBUG
    printf("\n");
    printf("save_needs_return: lcl_pinfo= '%s'\n", lcl_pinfo->sym->name);
    printf("                   start_s  = '%s'\n", (start_s ? start_s->txt : "(null)"));
    printf("                   end_s    = '%s'\n", (end_s ? end_s->txt : "(null)"));
    printf("                   has_else = %d'\n", has_else);
#endif

    // Only save one per function.  Can get:
    //   1) Multiple calls from case ENDIF in analyze_flow().  In this case,
    //      only save last -- print_needs_return() will suggest to user that
    //      they can add a return to an else clause.  This should be last else-
    //      clause in function since otherwise there would be unreachable code.
    //      So only last of these is saved -- handled below by overwriting 
    //      needs_return with new info when start_s is non-NULL.
    //
    //   2) One call from case K_RETURN in analyze_flow().  Info from this call
    //      is used only if there is no info from a previous ENDIF case.  
    //      Handled by checking needs_return.pinfo since it's NULL if no
    //      info has been saved yet.

    if (start_s || needs_return.pinfo == NULL)
        {
        needs_return.pinfo = lcl_pinfo;
        needs_return.start_s = start_s;
        needs_return.end_s = end_s;
        needs_return.has_else = has_else;
        }
}


/* void remove_needs_return() 
 *
 *   Called by analyze_flow() when the function has enough returns.  Needed 
 *   because earlier analyze_flow() could have called save_needs_return() 
 *   whenever it sees an if-...-endif chain that can be used to fix a missing 
 *   return problem.
 */

PRIVATE void remove_needs_return()
{
#ifdef FLOW_DEBUG
    printf("\nremove_needs_return\n");
#endif

    needs_return.pinfo = NULL;
}


/* void print_needs_return()
 *
 *   Print "needs return" warnings.
 */

PRIVATE void print_needs_return()
{
    PROC_INFO *lcl_pinfo   = needs_return.pinfo;
    if (!lcl_pinfo)
        return;

    STMT     *start_s = needs_return.start_s;
    STMT     *end_s   = needs_return.end_s;
    MOD_BUFF *mbuff   = lcl_pinfo->mbuff;

    debug_pf("WARNING: Missing return in function \"%s/%s\":\n",
             leafname(mbuff->path), lcl_pinfo->sym->name);
    debug_pf("   Suggested repair: Put a return (or halt or stop) before endbody\n");

    if (start_s)
        {
        if (needs_return.has_else)
            {
            debug_pf("   or add a return (or halt or stop) to the last else-clause in the code:\n\n");
            }
        else
            debug_pf("   or end the following code with an else-clause containing a return (or halt or stop):\n\n");
        end_s = end_s->next;
        for (STMT *s = start_s; s && s != end_s; s = s->next)
            debug_pf("%s\n", (s->txt ? s->txt : "LED INTERNAL ERROR"));
        }

    debug_pf("\n");
}


/* void save_unreachable_code(PROC_INFO *lcl_pinfo, STMT *start_s, STMT *end_s) 
 *
 *      PROC_INFO  *lcl_pinfo-  procedure info for routine
 *      STMT       *start_s  -  "return", "halt", "stop", or "break"
 *                              that causes stmts up to stmt preceding
 *                              end_s to be unreachable.
 *      STMT       *end_s    -  Unreachable code ends at stmt preceding
 *                              this stmt.
 *
 *   Called by analyze_flow() to save information needed to print out 
 *   "unreachable code" warnings.  
 */

PRIVATE void save_unreachable_code(PROC_INFO *lcl_pinfo, STMT *start_s, STMT *end_s)
{
    // Skip initial blank lines and comments, except if first comment starts:
    // 0 or more blanks, "--", 0 or more blanks, "debug" (case-insensitive).
    BOOL seen_comment = NO;
    STMT *s = start_s->next;
    while (s && s != end_s && !csize(s))
        {
        TEXT *p;
        // If first comment after return starts with "debug" (check is not
        // case-sensitive), then user has debug code after return.  So this
        // code will not generate a unreachable code warning.
        if (!seen_comment && s->txt && (p = strstr(s->txt, "--")))    // 
            {
            seen_comment = YES;
            p += 2;                                   
            while (*p && *p != '\n' && isspace(*p))  // Skip empty space
                p++;
            if (strncasecmp(p, "debug", 5) == 0)
                return;
            }
        s = s->next;
        }

    if (!s || s == end_s || s->s_type == K_END_BODY)   // Nothing to save
        return;

#ifdef FLOW_DEBUG
    printf("\n");
    printf("save_unreachable_code: lcl_pinfo= '%s'\n", lcl_pinfo->sym->name);
    printf("                       start_s  = '%s'\n", (start_s ? start_s->txt : "(null)"));
    printf("                       end_s    = '%s'\n", (end_s ? end_s->txt : "(null)"));
#endif

    unreachable_index++;
    if (unreachable_index >= UNREACHABLE_MAX)   // Have enough to report back!
        return;

    unreachable_list[unreachable_index].pinfo = lcl_pinfo;
    unreachable_list[unreachable_index].start_s = start_s;
    unreachable_list[unreachable_index].end_s = end_s;
}


/* void print_unreachable_code()
 *
 *   Prints all "unreachable code" warnings -- that is, warnings of the form 
 *   "code following <stmt> is never executed".
 *   Returns number of warnings.
 */

PRIVATE void print_unreachable_code()
{
    for (INT n = 0; n <= unreachable_index; n++)
        {
        PROC_INFO *lcl_pinfo = unreachable_list[n].pinfo;
        STMT      *start_s   = unreachable_list[n].start_s;
        STMT      *end_s     = unreachable_list[n].end_s;
        MOD_BUFF  *mbuff     = lcl_pinfo->mbuff;

        // Print heading and up to "limit" lines of unreachable code.
        // Unreachable code starts at just after start_s (which is either
        // "return", "halt", "stop", or "break") and ends at the stmt 
        // preceding end_s.
        INT  i;
        STMT *s;
 
        INT limit = 12;
        for (i = 0, s = start_s; 
             i < limit && s && s != end_s && s->s_type != K_END_BODY && s->txt; 
             i++, s = s->next)
            {
            if (i == 0)
                {
                TEXT instr[16];
                memset(instr, 0, 16);

                TEXT *p = s->txt;
                while (*p && isspace(*p))  // Skip empty space
                    p++;
    
                switch (*p)  // Get instruction
                   { 
                   case 'r':    // Handles "return"
                   case 'R': 
                       strncpy(instr, p, 6);  // If user writes "RETURN", so do we
                       break;

                   case 'h':    // Handles "halt"
                   case 'H':
                       strncpy(instr, p, 4);
                       break;

                   case 's':    // Handles "stop"
                   case 'S':  
                       strncpy(instr, p, 4);
                       break;

                   case 'b':    // Handle "break"
                   case 'B':  
                       strncpy(instr, p, 5);
                       break;

                   case 'e':    // Handle "endif" and "end_if"  
                   case 'E':
                       strncpy(instr, p, 6);
                       if (instr[4] == 'f' || instr[4] == 'F')
                            instr[5] = '\0';
                       break;

                   default:              
                       strcpy(instr, "INTERNAL ERROR"); 
                       break;
                   }
    
                debug_pf("WARNING: In \"%s/%s\",\n", leafname(mbuff->path), lcl_pinfo->sym->name);
                debug_pf("         code following \"%s\" is never executed:\n\n", instr);
                }
    
            debug_pf("%s\n", s->txt);
            }
    
        if (s && s != end_s && s->s_type != K_END_BODY && s->txt)  // Printed enough
            debug_pf(". . .\n\n");
        else
            debug_pf("\n");
    }
}


/*-h-   void analyze_flow(STMT *body_stmt, PROC_INFO *lcl_pinfo)
 * 
 *      STMT       *body_stmt  -  body stmt in routine to be analyzed
 *      PROC_INFO  *lcl_pinfo  -  procedure info for routine
 *
 *      Algorithm (control flow analysis using a stack):
 * 
 *      Goes thru stmts pushing BODY and control stmts (IF, ELSEIF, ELSE,
 *      FOR, WHILE) on stack.  Because they have a condition for entering, 
 *      FOR-ENDFOR and WHILE-ENDWHILE behave the same as an IF-ENDIF that 
 *      has no ELSEIF or ELSE stmts.  So FOR-ENDFOR and WHILE-ENDWHILE are 
 *      only analyzed for unreachable code since they cannot guarantee routine
 *      termination without data flow analysis.  Using control flow analysis, 
 *      there are two ways to guarantee termination of a Cadence routine:
 *   
 *      (1) Finding a return outside of all IF-ENDIF, FOR-ENDFOR, and 
 *          WHILE-ENDWHILE constructs.
 *   
 *      (2) Finding returns in every IF, ELSEIF, and ELSE clauses of an 
 *          IF-ENDIF sequence.  This search for returns is implemented
 *          recursively since, for example, the IF clause may itself
 *          contain an IF-ENDIF sequence that must be searched for
 *          returns.
 *
 *      This algorithm also detects unreachable code.      
 */
  
PRIVATE void analyze_flow(STMT *body_stmt, PROC_INFO *lcl_pinfo)
{
    STMT       *next_in_chain;
    BOOL       returns, else_returns, has_else;
    INT        endif_top;
    INT        s_type;
    INT        stack_size;
    INT        val;
    ARG_LIST   *arg;
    E_TERM     *expr;
    FLOW_ITEM  local_stack[128];    // If enough, no calloc's

    FLOW_ITEM  *stack           = local_stack;
    INT        stack_max        = 128;
    INT        top              = 0;
    INT        in_loop          = 0;
    BOOL       unreachable_code = NO;
    BOOL       done             = NO;

    stack[0].stmt = body_stmt;
    stack[0].returns = NO;

    for (STMT *stmt = body_stmt->next; stmt; stmt = stmt->next)
        {
//printf("\nloop top: stmt= '%s', stmt->closed= %d\n", stmt->txt, stmt->closed);
        switch (stmt->s_type)
            {
            case K_FOR:
            case K_WHILE:
                in_loop++;
                // Fall thru

            case K_IF:
            case K_ELSEIF:
            case K_ELSE:
                if (!stmt->closed)     // Warning comes later--see print_warnings() 
                    goto end_analyze;  // and check_line() in "cmanag.cxx"

                // If, elseif, else, for, and while stmts go on stack
                top++;
                if (top >= stack_max)
                    {
                    // bobg (07/08/03): While testing, I found that 
                    // "sms_hs_ctrl.mod/UdateDCTestMuxStatus" in sys_diag 
                    // top reaches 81.  It does this with a long sequence 
                    // of else_if's.  For complex if-endif nesting, see
                    // "ck_tools.mod/Test_dlog" in sys_verify.  The 
                    // nesting is complex and its top reaches 38.
                    stack_max += 128;
                    stack_size = stack_max * sizeof(FLOW_ITEM);
                    if (stack == local_stack)
                        {
                        stack = (FLOW_ITEM *) calloc(1, stack_size);
                        memcpy(stack, local_stack, stack_size);
                        }
                    else
                        stack = (FLOW_ITEM *) realloc(stack, stack_size);

                    if (!stack)
                        p_error(GENERIC, "proc.cxx/analyze_flow: Out of memory");
                    }
                stack[top].stmt = stmt;
                stack[top].returns = NO;            
                break;

            case K_END_IF:
                // Compute "returns" for if-endif chain.
                // Only an ELSE produces an if-endif chain which returns.
                endif_top = top;
                if (stack[top].stmt->s_type == K_ELSE)
                    {
                    has_else = YES;
                    else_returns = stack[top].returns;
                    top--;
                    }
                else
                    {
                    else_returns = NO;
                    has_else = NO;
                    }

                // Go thru if-endif chain computing "returns"
                returns = YES;
                for ( ; top >= 1; top--)
                    {
                    s_type = stack[top].stmt->s_type;
                    if (s_type == K_ELSEIF)
                        returns = returns && stack[top].returns;
                    else if (s_type == K_IF)
                        {
                        returns = returns && stack[top].returns;
                        break;
                        }
                    else
                        {
                        debug_pf("INTERNAL ERROR: analyze_flow (K_END_IF)\n");
                        goto end_analyze;
                        }
                    }
               
                // If in an outermost (top == 1) if-...-endif chain where
                // else_returns == NO, then advise user that there are two
                // ways to repair function: 
                //   (1) Put a return (or halt or stop) before endbody or
                //   (2) Add an else clause containing a return (or halt or 
                //       stop) to the chain we are currently in.
                // NOTE: Other conditions needed for (2) are that other members
                //       of chain do return, we are not in a loop, and chain
                //       has at least one elseif.  So suggestion (2) is not made
                //       for chains with only an if -- this is a bit arbitrary
                //       and will be changed if users don't like it.
                if (top == 1 && !else_returns && returns && in_loop == 0 &&
                    endif_top > top)
                    {
                    save_needs_return(lcl_pinfo, stack[top].stmt, stmt, has_else);
                    }

                // Pop stack and set "stack[top].returns".  
                // If set to YES, then have unreachable code.  
                // NOTE: "if (top >= 1)" prevents crash occurring when an 
                //       erroneous endif is at top level.  Simplest example is
                //       a Cadence procedure whose only stmt is endif.  In this
                //       case, user receives an "unmatched multi-line statement"
                //       warning.
                if (top >= 1)
                    {
                    top--;
                    stack[top].returns = else_returns && returns;
                    if (stack[top].returns)
                        unreachable_code = YES;
                    }
                break;

            case K_END_FOR:
                if (stack[top].stmt->s_type != K_FOR)    // Ignore "endfor" since "for" is missing.  User will
                    continue;                            // receive "unmatched multi-line statement" warning.
                top--;
                in_loop--;
                break;

            case K_END_WHILE:
                if (stack[top].stmt->s_type != K_WHILE)  // Ignore "endwhile" since "while" is missing.  User will
                    continue;                            // receive "unmatched multi-line statement" warning.
                top--;
                in_loop--;
                break;

            case K_BREAK:  // Only for unreachable code since loops are entered
                           // conditionally and are similar to an "if" without
                           // an "else".
                if (in_loop > 0)
                    unreachable_code = YES;
                break;

            case PROC_CALL:  // Handle "halt" and "stop".  The condition comes
                             // from exec_proc() in "statement.cxx".
                if ( ! (stmt->typ.proc.proc_no == F_EXEC_PROC &&
                       (arg = stmt->typ.proc.args) && arg && arg->is_xpr &&
                       (expr = arg->arg.xpr) && expr->e_type == L_ICON &&
                       (val = expr->value.vals.val) && 
                       (val == ON_HALT || val == ON_STOP)) )
                    {
                    break;
                    }
                // Fall thru

            case K_RETURN:
                unreachable_code = YES;
                if (top == 0)  // Outside if-...-endif chains and loops, so this
                    {          // return, halt, or stop guarantees leaving function
                    remove_needs_return();
                    done = YES;
                    }
                else
                    stack[top].returns = YES; 
                break;

            case K_END_BODY:
                if (stack[0].returns)
                    remove_needs_return();
                else
                    save_needs_return(lcl_pinfo, NULL, NULL, NO);
                done = YES;
                break;
         
            default:
                break;
        }

    // Handle unreachable code
    if (unreachable_code)
        {
        next_in_chain = stack[top].stmt->end;
        if (next_in_chain)
            {
            if (next_in_chain->s_type == K_ELSEIF || next_in_chain->s_type == K_ELSE) 
                next_in_chain = next_in_chain->prev;
            if (stmt->next != next_in_chain)
                {
                save_unreachable_code(lcl_pinfo, stmt, next_in_chain);
                stmt = next_in_chain->prev;
                }
            }
        unreachable_code = NO;
        }

#ifdef FLOW_DEBUG
        dump_flow_stack(stack, top);
        if (top > 35)
            {
            printf("*** top = %d, routine:\"%s/%s\"\n", top, 
                   leafname(lcl_pinfo->mbuff->path), lcl_pinfo->sym->name); 
            }
#endif

     if (done)
         break; 
    }

end_analyze: 
    // Free stack before returning
    if (stack != local_stack)
        free(stack);
}              


/*-h-   INT analyze_routine_flow(PROC_INFO *lcl_pinfo, BOOL& printed_warning_header)
 * 
 *      PROC_INFO *pinfo                 -  procedure info for routine
 *      BOOL&     printed_warning_header -  ref arg that tells whether the
 *                                          warning header has been printed
 * 
 *      Analyzes flow of control through routine and prints warnings for:
 *        (1) Functions without returns;
 *        (2) Functions and procedures with unreachable code.
 */ 

INT analyze_routine_flow(PROC_INFO *lcl_pinfo, BOOL& printed_warning_header)
{
    if (!lcl_pinfo || !lcl_pinfo->sym || !lcl_pinfo->decl->closed)
        return 0;

    needs_return.pinfo = NULL;
    unreachable_index  = -1;

    STMT *body_stmt = lcl_pinfo->decl->end->prev;
    if (body_stmt->s_type != K_BODY)
        return 0;

    analyze_flow(body_stmt, lcl_pinfo);

    INT warnings = (needs_return.pinfo ? 1 : 0)  // "needs return" warnings
                   + (unreachable_index + 1);    // "unreachable" warnings

    if (warnings > 0 && !printed_warning_header)
        {
        print_warning_header(lcl_pinfo->mbuff);
        printed_warning_header = YES;
        }

    // Print warnings
    print_needs_return();
    print_unreachable_code();

    return warnings;
}
