/*  LBL_TERM class
 *
 *          Copyright 1983 - 1991, LTX Corporation
 */
/*   
 *   REVISION HISTORY : most recent first
 * 
 *  96-03-14    Ken     SPR 5584 - When compiling a rpt ucode expression:
 *                           o If literal or constant check range
 *                           o If expression encode with ER_RPT_SUB
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732. 
 *  95-11-28    jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766.
 *  08-03-94    Ken     Fixed problems with LBL_TERM::vms_int_val().  Sun compiler
 *                          didn't like use of  symbol()->val;... used sym->val
 *  04-27-94    Ken     Fixed label+<val> bug caused by ifdef'd  SPG_IMPLEMENTED 
 *  01-26-94    Ken     ifdef'd  SPG_IMPLEMENTED  SPG blocks
 *  07-20-93    Ken     Added ssd capability
 *  06-15-93    alb     convert_lbl_term: add support for BIT_XOR_OP
 *                       LBL_TERM::print:  add support for BIT_XOR_OP
 *                       EREF_ELEM::print, EREF::print: add support for ER_BXOR 
 *                      added LBL_TERM::vms_int_val()
 *  04-28-93    Ken     Added check that label_refs are CPM and/or DPM labels
 *  04-07-93    Ken     Changed lfree calls to delete for obsolete lbl_terms
 *  03-04-93    Ken     Moved expression table handling to use/unuse instead of parse
 *  01-24-92    Ken     Added support for spg block labels
 *  12-24-91    JHP     Changed E_REF_ELEM::print to print to the specified 
 *                      strm and to correctly dereference the elem argument to 
 *                      get the actual value of elem rather than the pointer.
 *  12-13-91    Ken     Changed pe->cpm_or_dpm to use label types instead of bool
 *  11-22-91    Ken     Added expression list to expr table
 *  10-31-91    EYM     Included heap.h
 *  09-08-91    EYM     Added E_REF::object_file_entry()
 *  06-14-91    Ken     Put if() around print statements... controlled by -dq
 *  06-13-91    Ken     Changed cpm_vect.hxx to cpm_vector.hxx
 *  06-04-91    Ken     Fixed some warnings
 *  05-22-91    Ken     Created
 *
 */
  
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"                        
#include "include/ltx2_error.h"                        
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pat_buff.hxx"
#include "include/pat_info.hxx"
#include "include/cpm_vector.hxx"
#include "include/lbl_term.hxx"
#include "include/e_ref.hxx"
#include "include/sts.hxx"
#include "include/heap.h"
#include "include/statement.h" 
#include "include/cedsubs.h"

IMPORT (main)        BOOL         debug_sq;
IMPORT (main)        BOOL         cmf_test;

VOID print_e_ref_list (E_REF_LIST *el);

// Global used for list creation

E_REF_ELEM  e_ref_elem;



/*-h-   VOID convert_lbl_term(LBL_TERM *term, E_REF_LIST &er, CPM_VECT_USE_INFO *ui , STS &sts)
 *
 *  LBL_TERM  *term;
 *
 *  Converts an expression from CADENCE representation to label representation
 *
 *  Revision History:                                     
 *
 */
VOID convert_lbl_term(LBL_TERM  *term, E_REF_LIST &er, CPM_VECT_USE_INFO *ui, STS &sts)

    {
    E_REF   *pe;
    PSYM_CONST  *p_con;
    PSYM_LABEL  *p_lab;
#ifdef SPG_IMPLEMENTED
    PSYM_SPG_BLK  *p_spg;
#endif
                 
    if (term->left())                       
        {
        convert_lbl_term(term->left(), er, ui, sts);
        if (term->right())
            convert_lbl_term(term->right(), er, ui, sts);
        }
        
    if (term->type() == L_ICON || term->type() == L_IDENT)
        {
        pe = new E_REF;
        pe->push_flag = 1;
        }                                                
    else 
        {
        pe = new E_REF;
        if ( ((EREF_OPCODES)pe->opcode) != ER_PUSH) 
            {
            pe->push_flag = 0;  
            }
        }
            
    switch (term->type())
        {       
        case L_ICON:
            p_con = (PSYM_CONST *)term->symbol()->val;
            pe->opcode = (int) ER_PUSH;
            pe->label_ref = 0;
            pe->cpm_or_dpm = NO_LTYPE;
	    if (p_con->type() != INT_TYPE)
	        {
	         sts.error(GENERIC,"Non integer values are not allowed in a label expression");
	        }
            pe->value = p_con->int_val(sts);
            break;

        case L_IDENT:
#ifdef SPG_IMPLEMENTED
            if (term->symbol()->val->psym_type() == SPG_PTYPE)
                {
                ui->spg_sym = term->symbol();
                p_spg = (PSYM_SPG_BLK *)term->symbol()->val;
                pe->label_ref = 1;
                pe->cpm_or_dpm = p_spg->label_type();
                pe->opcode = (int) ER_PUSH;
                pe->value = p_spg->index() + (p_spg->dev_no() << 16);
                }
            else
                {
                p_lab = (PSYM_LABEL *)term->symbol()->val;
                pe->label_ref = 1;
                pe->cpm_or_dpm = p_lab->label_type();
                pe->opcode = (int) ER_PUSH;
                pe->value = (p_lab->lbl_index() + (p_lab->pat_no() << 16));
                }
            break;
#else
            p_lab = (PSYM_LABEL *)term->symbol()->val;
            pe->label_ref = 1;
            pe->cpm_or_dpm = p_lab->label_type();
            pe->opcode = (int) ER_PUSH;
            pe->value = (p_lab->lbl_index() + (p_lab->pat_no() << 16));
            break;
#endif

        case NEGATE_OP:
            pe->opcode = (int) ER_NEG;
            break;

        case ADD_OP:
            pe->opcode = (int) ER_ADD;
            break;
        
        case SUBTRACT_OP:
            pe->opcode = (int) ER_SUB;
            break;

        case RPT_SUBTRACT_OP:
            pe->opcode = (int) ER_RPT_SUB;
            break;

        case MULTIPLY_OP:
            pe->opcode = (int) ER_MUL;
            break;
    
        case DIVIDE_OP:
            pe->opcode = (int) ER_DIV;
            break;

        case MOD_OP:
            pe->opcode = (int) ER_MOD;
            break; 

        case O_DOT:
            pe->opcode = (int) ER_DOT;
            break;      

        case BIT_XOR_OP:
            pe->opcode = (int) ER_BXOR;
            break;

        default:
            sts.error(GENERIC,"Operator is not allowed in label expression");
            
        }
    delete((TEXT *)term);

    if (debug_sq)
        pe->print();
    er.append(pe);
    return;
    }

/*-h- VOID lbl_term_to_eref( expr, microcode , CPM_VECT_USE_INFO *ui, STS &sts)
 *
 *  LBL_TERM          *expr; 
 *  CPM_UCODE         *microcode;
 *  CPM_VECT_USE_INFO *ui               - use info struct for cpm vectors
 *
 *  Converts the given expression into a label reference and returns 0 if
 *  the expression does not involve any labels, otherwise it returns the offset
 *  into the expression file where the expression is stored
 *
 *  Revision History: 
 *      02/06/89    JTM     Fixed store opcode to not initialize the expression not to push anything
 *      29-Dec-88   JTM     Fixed structure member usage to standard.
 *      04-Nov-88   JTM     Created a routine to convert and expression into a label
 *                          reference style expression
 */

VOID lbl_term_to_eref( LBL_TERM  *expr, struct CPM_UCODE *microcode, CPM_VECT_USE_INFO *ui, STS &sts)

    {
    FAST E_REF     *pe;
    PSYM_CONST     *p_con;
    PSYM_LABEL     *p_lab;
    E_REF_LIST     *el;

    ui->expr = 0;

//    expr = reduce_expr(reduce_non_label(expr));   Not reducing right now.

    if (!expr)
        {
        sts.error (GENERIC, "No expression tree passed\n");
        return;
        }

//  Check for special cases

    //
    // SPECIAL CASE 1: Term is an integer constant - set igdat & return
    //
    if (expr->type() == L_ICON)
        {               
        LCOUNT ival;
        p_con = (PSYM_CONST *)expr->symbol()->val;
        ival = p_con->int_val(sts);
        if (sts.ok())
            {
            if (microcode->ldau)
                microcode->igdat = ival >> 16;
            else
                microcode->igdat = ival;
            }
    
        delete (expr);
        return;
        }

    //
    // SPECIAL CASE 2: Term is a label reference only - set igdat, flag  & return
    //  
    //  This only works with simple labels...  spg & dsp symbols are not allowed,
    //      and it will not work with ldau

    if ((expr->type() == L_IDENT) && (expr->right() == NULL) && (expr->left() == NULL))
        {               
        if ((expr->symbol()->val->psym_type() == LABEL_PTYPE) && !(microcode->ldau))
            {
            p_lab = (PSYM_LABEL *)expr->symbol()->val;
            if ((p_lab->pat_no() == pat_buff->pat_no()) && 
                                                ((p_lab->label_type() == CPM_LTYPE) || 
                                                (p_lab->label_type() == DPM_LTYPE)))
                {
                microcode->igdat = p_lab->lbl_index();
                microcode->label_ref = 1;
                return;
                }
            }
        }

    // If we got this far we're gonna need an E_REF_LIST, so create it

    el = new E_REF_LIST;

    convert_lbl_term(expr, *el, ui, sts);

// The last E_REF is a store the result opcode

    pe = new E_REF;
    pe->push_flag = 0;
    pe->label_ref = 0;
    pe->cpm_or_dpm = NO_LTYPE;
    pe->opcode = (int ) ((microcode->ldau) ? ER_STORE_HOW : ER_STORE);
    pe->value = 0;

    if (debug_sq)
        pe->print();

    el->append(pe);                 // Put it in the list

    ui->expr = el;
    return;
    }


/*-h- VOID   LBL_TERM::print()
 *
 *  Print the address, type, and symbol value (if any) of the LBL_TERM and also the  
 *      addresses of the left and right terms.
 *
 */

VOID   LBL_TERM::print()

    {
    PSYM_LABEL  *plab;
    PSYM_CONST  *pcon;
    STS          sts;
    LCOUNT       ival;
    
    printf("LBL_TERM: Adr: %08X ", (unsigned int)this);
                                        
    switch (typ)
        {
        case L_ICON:
            pcon = (PSYM_CONST *)sym->val;
            ival = pcon->int_val(sts);
            if (!sts.ok())
                printf ("ERROR: %s ", sts.msg());
            else if (sym->name()) 
                printf ("CONSTANT %s=%d ",sym->name(), (int)ival); 
            else
                printf ("Value L_ICON %d ", (int)ival); 
            break;

        case L_IDENT:
            plab = (PSYM_LABEL *)sym->val;
            switch (plab->label_type())
                {
                case NO_LTYPE:
                    printf ("NO TYPE: %s index %d ", sym->name(), plab->lbl_index());
                    break;
                case CPM_LTYPE:
                    printf ("CPM LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                case DPM_LTYPE:
                    printf ("DPM LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                case CYCLE_LTYPE:
                    printf ("COUNT LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                case SPGS_LTYPE:
                    printf ("SPGS LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                case SPGR_LTYPE:
                    printf ("SPGR LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                case SSD_LTYPE:
                    printf ("SSD LABEL: %s index %d ", sym->name(), plab->lbl_index());
                    break;

                default:
                    printf ("UNKNOWN LABEL TYPE: %s ", sym->name());
                    break;
                }   
            break;
       
        case O_DOT:
            printf ("DOT Operator ");
            break;

        case NEGATE_OP:
            printf ("NEGATE Operator ");
            break;

        case MULTIPLY_OP:
            printf ("MULTIPLY Operator ");
            break;
       
        case DIVIDE_OP:
            printf ("DIVIDE Operator ");
            break;

        case MOD_OP:
            printf ("MODULO Operator ");
            break;

        case ADD_OP:
            printf ("ADDITION Operator ");
            break;

        case SUBTRACT_OP:
            printf ("SUBTRACTION Operator ");
            break;

        case RPT_SUBTRACT_OP:
            printf ("RPT SUBTRACTION Operator ");
            break;

        case BIT_XOR_OP:
            printf ("BITWISE XOR Operator ");
            break;

        default:
            printf ("UNKNOWN LBL_TERM typ ");
            break;
            
        }
    if (l)   
        printf ("LEFT: %08X ", (unsigned int)l);
    else   
        printf ("LEFT: none ");

    if (r)   
        printf ("RIGHT: %08X \n", (unsigned int)r);
    else   
        printf ("RIGHT: none \n");
    }   

/*-h-   VOID LBL_TERM::print_tree (COUNT indent)
 *
 *      COUNT       indent  - number of tab stops currently
 *                            indented
 *
 *      print an label expression tree on stdout, indented nicely
 */

VOID LBL_TERM::print_tree(COUNT  indent)

    {

    FAST COUNT  i;

    for (i = 0; i < indent; ++i)
        debug_pf("\t");

    print();

    if (l)
        l->print_tree(indent + 1);
    if (r)   
        r->print_tree(indent + 1);
    }

/*-h-   VOID E_REF_ELEM::print(VOID *elem, STRM &strm)
 *
 *      print an E_REF 
 */

VOID E_REF_ELEM::print(VOID *elem, STRM &strm)

    {
    E_REF *er;

    er = *(E_REF **)elem;

    if (er->label_ref)
        {
        if (er->cpm_or_dpm == DPM_LTYPE)
            strm.printf ("DPM LABEL: ");
        else if (er->cpm_or_dpm == CPM_LTYPE) 
            strm.printf ("CPM LABEL: ");
        else if (er->cpm_or_dpm == CYCLE_LTYPE) 
            strm.printf ("DPM COUNT LABEL: ");
        else if (er->cpm_or_dpm == SPGS_LTYPE) 
            strm.printf ("SPGS LABEL: ");
        else if (er->cpm_or_dpm == SPGR_LTYPE) 
            strm.printf ("SPGR LABEL: ");
        else if (er->cpm_or_dpm == SSD_LTYPE) 
            strm.printf ("SSD LABEL: ");
        else 
            strm.printf ("NO LABEL TYPE: ");
        }
    else   
        strm.printf ("CONSTANT:  ");

    if (er->push_flag)
        strm.printf ("PUSH    ");
    else   
        strm.printf ("        ");

    switch (er->opcode)
        {
        case ER_PUSH:
            strm.printf ("PUSH      ");
            break;

        case ER_STORE:
            strm.printf ("STORE     ");
            break;

        case ER_STORE_HOW:
            strm.printf ("STORE_HOW ");
            break;

        case ER_ADD:
            strm.printf ("ADD       ");
            break;

        case ER_SUB:
            strm.printf ("SUB       ");
            break;

        case ER_RPT_SUB:
            strm.printf ("RPT_SUB   ");
            break;

        case ER_MUL:
            strm.printf ("MUL       ");
            break;

        case ER_DIV:
            strm.printf ("DIV       ");
            break;

        case ER_NEG:
            strm.printf ("NEG       ");
            break;

        case ER_MOD:
            strm.printf ("MOD       ");
            break;

        case ER_DOT:
            strm.printf ("DOT       ");
            break;

        case ER_BXOR:
            printf ("XOR       ");
            break;

        default:
            strm.printf ("UNKNOWN   ");
           
        }
    if ((er->cpm_or_dpm == DPM_LTYPE) || (er->cpm_or_dpm == CPM_LTYPE))
        strm.printf ("Pat #: %d  Offset: %d\n", cmf_test ? 0 : (er->value >>16) , er->value & 0xFFFF);
    else
        strm.printf ("Val: %d\n", er->value);

    }
/*-h-   VOID E_REF::print()
 *
 *      print an E_REF 
 */

VOID E_REF::print()

    {
    if (label_ref)
        {
        if (cpm_or_dpm == DPM_LTYPE)
            printf ("DPM LABEL: ");
        else if (cpm_or_dpm == CPM_LTYPE) 
            printf ("CPM LABEL: ");
        else if (cpm_or_dpm == CYCLE_LTYPE) 
            printf ("DPM COUNT LABEL: ");
        else if (cpm_or_dpm == SPGS_LTYPE) 
            printf ("SPGS LABEL: ");
        else if (cpm_or_dpm == SPGR_LTYPE) 
            printf ("SPGR LABEL: ");
        else if (cpm_or_dpm == SSD_LTYPE) 
            printf ("SSD LABEL: ");
        else 
            printf ("NO LABEL TYPE: ");
        }
    else   
        printf ("CONSTANT:  ");

    if (push_flag)
        printf ("PUSH    ");
       
    switch (opcode)
        {
        case ER_PUSH:
            printf ("PUSH     ");
            break;

        case ER_STORE:
            printf ("STORE    ");
            break;

        case ER_STORE_HOW:
            printf ("STORE_HOW");
            break;

        case ER_ADD:
            printf ("ADD      ");
            break;

        case ER_SUB:
            printf ("SUB      ");
            break;

        case ER_RPT_SUB:
            printf ("RPT_SUB  ");
            break;

        case ER_MUL:
            printf ("MUL      ");
            break;

        case ER_DIV:
            printf ("DIV      ");
            break;

        case ER_NEG:
            printf ("NEG      ");
            break;

        case ER_MOD:
            printf ("MOD      ");
            break;

        case ER_DOT:
            printf ("DOT       ");
            break;

        case ER_BXOR:
            printf ("XOR       ");
            break;

        default:
            printf ("UNKNOWN  ");
           
        }
    if ((cpm_or_dpm == DPM_LTYPE) ||  (cpm_or_dpm == CPM_LTYPE))
        printf ("Pat #: %d  Offset: %d\n", cmf_test ? 0 : (int)(value >>16) , (int)value & 0xFFFF);
    else
        printf ("Val: %d\n", (int)value);

    }

/*-h-   VOID print_e_ref_list (E_REF_LIST *el)
 *
 *      print an E_REF_LIST 
 */

VOID print_e_ref_list (E_REF_LIST *el)

    {
    LCOUNT  size;
    LCOUNT  idx;

    size = el->len();
    printf ("E_REF_LIST printout, %d elements \n", (int)size);
    for (idx = 0; idx < size; idx++)
        {
        el[idx].print();
        }
    }

/*-h- LCOUNT E_REF::object_file_entry (STRM & obj, STS &sts)
 *
 *  STRM       & obj      - file to write into
 *  STS        & sts      - returned status
 *  
 *  Writes expression element into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT E_REF::object_file_entry (STRM &obj, STS &sts)
    {
    obj.write(&label_ref, sizeof(EXPR_OBJ_ENTRY) , sts);
    if(!sts.ok())
        return(0);

    return(sizeof(EXPR_OBJ_ENTRY));
    }



/*-h-   INT vms_int_val(STS &sts)
 *
 *  Returns the value of an expression tree while imposing restrictions
 *  peculiar to vms ucode fields:
 *      o   operands restricted to literal or symbolic integer constants
 *      o   operators restricted to +, -, *, /, mod, xor
 *  Returns 0 and an error in sts if a restriction is violated, if / or mod
 *  and zero-divide, or if the expression is in some way incomplete.
 */

WORD LBL_TERM::vms_int_val (STS &sts)
    {
    PSYM_DATA *sval;
    PSYM_CONST *value;
    LBL_TERM *lft  =  left();
    LBL_TERM *rt =  right();
    WORD intval, leftval, rightval; 
    LEX_VAL lex_typ = type();

    if (sym)
        {
        sval = sym->val;
        if (!sval)
            {
            sts.error (STS_ERROR, "Malformed expression");
            return 0;
            } 
        if (sval->psym_type() != CONST_PTYPE)
            {
            sts.error (STS_ERROR, "'%s' is not a constant",
                        sym->name());
            return 0;
            }

        value = (PSYM_CONST *)sval; 

        if (value->type() != INT_TYPE)
            {
            sts.error (STS_ERROR, "'%s is not an integer constant",
                        sym->name());
            return 0;
            }

        intval = (WORD)value->int_val(sts);
        if (!sts.ok()) return 0;
        
        }

    switch (lex_typ)
        {
        case L_ICON:
            return intval;
        case ADD_OP:
        case SUBTRACT_OP:
        case RPT_SUBTRACT_OP:
        case MULTIPLY_OP:
        case DIVIDE_OP:
        case MOD_OP:
        case BIT_XOR_OP:
            if (!lft || !rt)
                {
                sts.error (STS_ERROR, "Malformed expression");
                return 0;
                }
        leftval = lft->vms_int_val (sts);
        if (!sts.ok())
            return 0;
        rightval = rt->vms_int_val (sts);
        if (!sts.ok())
            return 0;
        if (lex_typ == ADD_OP)
            return leftval + rightval;
        if (lex_typ == SUBTRACT_OP)
            return leftval - rightval;
        if (lex_typ == RPT_SUBTRACT_OP)
            return leftval - rightval;
        if (lex_typ == MULTIPLY_OP)
            return leftval * rightval;
        if (lex_typ == DIVIDE_OP || lex_typ == MOD_OP)
            {
            if (rightval == 0)
                {
                sts.error (STS_ERROR, "Divide by 0");
                return 0;
                }
            if (lex_typ == DIVIDE_OP)
                return leftval / rightval;
            else
                return leftval % rightval;
            }
        if (lex_typ == BIT_XOR_OP)
            return leftval ^ rightval;
        default:
            if (sym)
                sts.error (STS_ERROR, "Invalid operand '%s'", cur_lex_txt (lex_typ));
            else
                sts.error (STS_ERROR, "Invalid operator '%s'", cur_lex_txt(lex_typ));
            return 0;
        } // switch
    }



