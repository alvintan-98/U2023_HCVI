/*
 *  Debugging functions for LTX2
 *  copyright (c) 1984 by LTX Corporation
 *
 *  REVISION HISTORY   : most recent first
 *
 *  08-04-94    Ken     Fixed Sun Compiler incredible garbage bug in d_find_name()
 *  08-07-91   Sherryl Changed d_print_set to check for 0 length sets before trying
 *                     to print.
 *  02-27-91   FLB     Modified routine d_print_stmt to indicate the required
 *                     expression result size for members of AP_WRITE function
 *                     packet terms.
 *  08-22-90    JHP    change d_find_types to handle conf_only flag in dim->hi
 *  05-30-90    JHP    added support for debug_exec_only flag
 *  15-Dec-89    ALEX  Added printing of "READ-BACK ADDR PASSED IN AP" in
 *                     case of (el->flags & FAST_ADDR_RB) in 'd_print_stmt()'.
 *  16-JUN-88   JTM    Changed declaration of sym->name to be an array [1] for
 *                     debugging purposes
 *  03-Mar-84   msm -- origional coding
 */
   
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <mtplib/evx_utils.hxx>

#include "include/ltx_std.h"
#include "include/sts.hxx"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/util.h"
#include "include/ltx2_debug.h" 
#include "include/cedsubs.h"
#include "include/gdmp_lib.h"
#include "include/bif.h"
#include "include/panic.h"
#include "include/globals.h"
#include "include/internal.h"
#include "include/cmanag.h"
#include "include/teststmts.h"
#include "include/gsym.hxx"
#include "include/expr.h"
#include "include/reduce.h"

BOOL debug_exec_only = NO;

PRIVATE VOID d_print_status (STMT *s);

/*-h-   TEXT *d_find_name (tok, tbl, size)
 *
 *      LEX_VAL     tok     - the token to look up
 *      DEF_TAB     *tbl    - pointer to the table
 *      COUNT       size    - size of the table
 *
 *      d_find_name looks up a token in a table and returns
 *      the corresponding text, NULL if not found
 */

TEXT *d_find_name(LEX_VAL tok, DEF_TAB *tbl, COUNT size)
    {
    COUNT i, j, n;
    TEXT *p;
    PRIVATE TEXT buf[MAX_TC_NAME_LEN + 1];
    
    for (i = 0; i < size; ++i)
        if (tbl[i].type == tok)
            {
            p = (char *) tbl[i].name;
            n = *p++;

            if (n == 118)    /***** THIS INCREDIBLE JUNK IS BECAUSE THE SUN COMPILER */
                n = 11;            /***** I'M USING CAN'T INITIALIZE RIGHT                 */

            for (j = 0; j < n; ++j)
                buf[j] = *p++;
            buf[n] = '\0';
            return (buf);
            }
    return (NULL);
    }

/*-h-   TEXT *d_find_s_name (p)
 *      
 *       SYMBOL     *p      - pointer to the symbol table entry
 *
 *      Return the name of a symbol as a string
 */

const char *d_find_s_name(SYMBOL *p)
    {
    COUNT i;
    TEXT  *s;
    PRIVATE TEXT tmpn[128];

    if (!p)
        return ("NULL NAME");

    for (i = 0, s = p->name; i < p->nsize; ++i)
        tmpn[i] = *s++;
    tmpn[i] = '\0';

    return (tmpn);
    }


/*-h-   TEXT *d_find_op (op)
 *
 *      LEX_VAL     op      - the expression operator
 *
 *      Return printable versions of expression operators
 */

const char *d_find_op( LEX_VAL op)
    {                           
    switch (op)
        {
        case SHORT_OP   :       return ("SHORT"); 
        case WORD_OP    :       return ("WORD"); 
        case INTEGER_OP :       return ("INTEGER"); 
        case LWORD_OP   :       return ("LWORD"); 
        case FLOAT_OP   :       return ("FLOAT"); 
        case DOUBLE_OP  :       return ("DOUBLE"); 
        case ROUND_OP   :       return ("ROUND");         
        case CHECK_OP   :       return( "CHECK");
        case BOOL_AND_OP:       return ("AND"); 
        case BOOL_OR_OP:        return ("OR"); 
        case BOOL_NOT_OP:       return ("NOT"); 
        case BOOL_XOR_OP:       return ("XOR");
        case BIT_AND_OP:        return ("&"); 
        case BIT_OR_OP:         return ("|"); 
        case BIT_NOT_OP:        return ("~");
        case BIT_XOR_OP:        return ("%"); 
        case BIT_LSHIFT_OP:     return ("<<"); 
        case BIT_RSHIFT_OP:     return (">>"); 
        case BIT_LROTATE_OP:    return ("<-"); 
        case BIT_RROTATE_OP:    return ("->");
        case ADD_OP:            return ("+");
        case SUBTRACT_OP:       return ("-");
        case MULTIPLY_OP:       return ("*"); 
        case DIVIDE_OP:         return ("/"); 
        case MOD_OP:            return ("MOD"); 
        case NEGATE_OP:         return ("-"); 
        case POWER_OP:          return ("^");        
        case EQUALITY_OP:       return ("=");
        case NOTEQ_OP:          return ("<>");
        case LESS_OP:           return ("<");
        case LESSEQ_OP:         return ("<=");
        case GREAT_OP:          return (">");
        case GREATEQ_OP:        return (">=");
        case INCLUSION_OP:      return ("IN");
        default: debug_pf("error token = %d ", op); return ("UNKNOWN OPERATOR");
        }
    }

/*-h-   TEXT *d_find_simple_type(BASE_TYP ty)
 *
 *      BASE_TYP   ty      - base type
 *
 *      returns text of the simple type (type without multisite modifier)
 */

const char *d_find_simple_type(BASE_TYP ty)
    {
    switch (simple_type(ty))
        {
        case ST_BOOLEAN:     return ("boolean");
        case ST_INTEGER:     return ("integer");
        case ST_SHORT:       return ("short");
        case ST_WORD:        return ("word");
        case ST_LWORD:       return ("lword");
        case ST_FLOAT:       return ("float");
        case ST_DOUBLE:      return ("double");
        case ST_STRING:      return ("string");
        case ST_SET:         return ("set"); 
        case ST_LIST:        return ("word list");
        case ST_GROUP:       return ("group");
        case ST_VP_ACC:      return ("vector processor accumulator");
        case ST_TYPE_NAME:   return ("type name");
        case ST_TMID:        return ("tmid");
        case ST_PIN:         return ("pin");
        case ST_PIN_LIST:    return ("pin list");
        case ST_PIN_GROUP:   return ("pingroup");
        case ST_STRUCT:      return ("struct");
        case ST_OBJECT:      return ("object");
        case ST_ENUM:        return ("enum");
        default: debug_pf("error type = 0x%x ", ty); return ("UNKNOWN TYPE");
        }
    }

/*-h-   TEXT *d_find_const_type (ty)
 *
 *      BASE_TYP   ty      - symbol table flags 
 *
 *      Returns text for a constant symbol type
 */

PRIVATE TEXT *d_find_const_type(BASE_TYP ty)
    {
    static TEXT text[32];

    strcpy(text, is_multisite_type(ty) ? "multisite " : "");
    if (ty == ST_INT)
        strcat(text, "ST_INT");
    else if (ty == ST_REAL)
        strcat(text, "ST_REAL");
    else
        strcat(text, d_find_simple_type(ty));
    return (text);
    }


/*-h-   TEXT *d_find_type (ty)
 *
 *      BASE_TYP   ty      - symbol table flags 
 *
 *      returns the text for each symbol type
 */

TEXT *d_find_type(BASE_TYP ty)
    {
    static TEXT text[32];

    strcpy(text, is_multisite_type(ty) ? "multisite " : "");
    strcat(text, d_find_simple_type(ty));
    return (text);
    }


/*-h-   TEXT *d_find_sym_flags (flags) 
 * 
 *      SYMFLAGS    flags           - symbol table flags 
 * 
 *      Returns a string describing the symbol table flags that are set 
 */ 
 
TEXT *d_find_sym_flags (SYMFLAGS flags)
    { 
    PRIVATE TEXT  descr[128];

    *descr = '\0';
    if (ST_INTERNAL & flags) 
        strcat (descr, "internal ");
    if (ST_DEFINED & flags) 
        strcat (descr, "defined ");
    if (ST_DECLARED & flags) 
        strcat (descr, "declared "); 
    if (ST_GLBTAB & flags)
        strcat (descr, "glbtab ");
    if (ST_HIDDEN & flags)
        strcat (descr, "hidden ");
    if (ST_BLTINTAB & flags)
        strcat (descr,"built-in ");
    if (ST_EXTERNAL & flags)
        strcat (descr,"external ");
    if (ST_IMPORTED & flags)
        strcat (descr,"imported ");
    if (ST_RESOLVED & flags)
        strcat (descr,"resolved ");
    if (ST_PRIVATE & flags)
        strcat (descr, "PRIVATE ");
    if (ST_EXTREF & flags)
        strcat (descr, "externally-referenced ");
    if (ST_IFF & flags)
        strcat (descr, "interface_function ");
    if (ST_MULTIPLY_RESOLVED & flags)
        strcat (descr, "multiply-resolved ");
    if (ST_CONF_ARR & flags)
        strcat (descr, "conformant");

    return (descr); 
    }

/*-h-   TEXT    *d_find_sym_class(sym_class)
 *
 *      SYMCLASS   sym_class    - class value
 *
 *      Returns a string describing the symbol class value
 */

const char *d_find_sym_class( SYMCLASS    sym_class)
    {
    switch (sym_class)
        {
        case SC_CONST:        return ("constant"); 
        case SC_GLOBAL:       return ("global"); 
        case SC_LOCAL:        return ("local"); 
        case SC_STATIC:       return ("static"); 
        case SC_PARM:         return ("parameter"); 
        case SC_REFPARM:      return ("reference parameter"); 
        case SC_QS_FUNC:      return ("queue_safe function"); 
        case SC_FUNC:         return ("function"); 
        case SC_BIF:          return ("bif");
        case SC_SBIF:         return ("sbif");    
        case SC_ENUM:         return ("enum"); 
        case SC_ENUM_NAME:    return ("enum name"); 
        case SC_STRUCT:       return ("struct name"); 
        case SC_CLASS:        return ("class data"); 
        case SC_TMETHOD_NAME: return ("test_method module name");
        case SC_TMETHOD_FUNC: return ("test_method entry point"); 
        case SC_TMETHOD_PARM: return ("test_method parameter"); 
        case SC_TMETHOD_REFPARM: return ("test_method reference parameter"); 
        case SC_SERVICE:      return ("enVision object service"); 
        default:              debug_pf ("error class = 0x%x ", sym_class);
                              return ("UNKNOWN CLASS");
        }
    }

/*-h-   TEXT *d_find_stmt_flags (flags) 
 * 
 *      WORD    flags       - statement flags
 * 
 *      D_find_stmt_flags returns text for whatever statement 
 *      flags are turned on 
 */ 
 
TEXT *d_find_stmt_flags (WORD flags)
    { 
    PRIVATE TEXT    txt[100];
 
    *txt = '\0'; 
 
    if (STMT_BP & flags) 
        strcat (txt, "Bad Position "); 
    if (STMT_BRKPOINT & flags) 
        strcat (txt, "Breakpoint "); 
    if (STMT_USERR & flags) 
        strcat (txt, "Use Error "); 
    if (STMT_CALL & flags) 
        strcat (txt, "On call chain ");
    if (STMT_INTERNAL & flags)
        strcat (txt, "Internal ");
    if (STMT_IFF & flags)
        strcat (txt, "Interface ");
    if (STMT_IS_SET & flags)
        strcat (txt, "Using SET keyword ");
    if (STMT_PRIVATE & flags)
        strcat (txt, "Private ");
    if (STMT_NO_CHECK_OBJ & flags)
        strcat (txt, "No check object type ");

    return (txt);

    }

/*-h-   TEXT *d_find_pinfo_flags (flags) 
 * 
 *      WORD        flags           - pinfo flags 
 * 
 *      D_find_pinfo_flags returns text for whatever pinfo flags 
 *      are turned on. 
 */ 
 
TEXT *d_find_pinfo_flags (WORD flags)
    { 
    PRIVATE TEXT    txt[256]; 
 
    *txt = '\0'; 
 
    if (PI_FUNCTION & flags) 
        strcat (txt, "Function "); 
    if (PI_PROCEDURE & flags) 
        strcat (txt, "Procedure "); 
    if (PI_VARS & flags) 
        strcat (txt, "Common Data "); 
    if (PI_CODE_CHNG & flags) 
        strcat (txt, "Code Changed "); 
    if (PI_ON_STACK & flags) 
        strcat (txt, "On Stack "); 
    if (PI_CURRENT & flags) 
        strcat (txt, "Current "); 
    if (PI_PBLK_CHNG & flags) 
        strcat (txt, "Proc Block Changed ");
    return (txt); 
    }

/*-h-   TEXT *d_find_types (typ) 
 * 
 *      TDEF    typ     - type definition 
 * 
 *      Returns a string containing the type(s) described by typ 
 */ 
 
const char *d_find_types(TDEF typ)
    { 
    PRIVATE TEXT    str[256]; 
    BASE_TYP        types[20];
    COUNT           num; 
    COUNT           i;
    DIM_LIST        *dim, *first_dim;
 
    *str = '\0';

    first_dim = typ.dim;
    if (is_array_of_type(typ.base_typ) && first_dim)
        {
        strcpy (str, "array of ");
        first_dim = first_dim->next;
        } 

    if (is_multisite_type(typ.base_typ) && first_dim)
        first_dim = first_dim->next;

    if (first_dim)  
        { 
        strcpy (str, "array [");
        if (first_dim->hi == ANY_DIM) 
            strcat (str, "*..."); 
        else if (first_dim->hi == ANY_HI) 
            strcat (str, "*");
        else if (first_dim->hi == CONF_ONLY) 
            strcat (str, "?");
        else
            sprintf (&str[strlen(str)], "%d", (int)first_dim->hi); 
        for (dim = first_dim->next; dim; dim = dim->next) 
            { 
            if (dim->hi)
                sprintf (&str[strlen(str)], ",%d", (int)dim->hi); 
            else 
                strcat (str, ",*");
            } 
        strcat (str, "] of ");                        
        } 

    if (is_multisite_type(typ.base_typ))
        strcat (str, "multisite ");

    num = 0; 
    if (ST_BOOLEAN & typ.base_typ)    types[num++] = ST_BOOLEAN; 
    if (ST_INTEGER & typ.base_typ)    types[num++] = ST_INTEGER; 
    if (ST_SHORT  & typ.base_typ)     types[num++] = ST_SHORT; 
    if (ST_WORD & typ.base_typ)       types[num++] = ST_WORD; 
    if (ST_LWORD & typ.base_typ)      types[num++] = ST_LWORD; 
    if (ST_FLOAT & typ.base_typ)      types[num++] = ST_FLOAT; 
    if (ST_DOUBLE & typ.base_typ)     types[num++] = ST_DOUBLE;
    if (ST_STRING & typ.base_typ)     types[num++] = ST_STRING; 
    if (ST_SET & typ.base_typ)        types[num++] = ST_SET; 
    if (ST_LIST & typ.base_typ)       types[num++] = ST_LIST;
    if (ST_GROUP & typ.base_typ)      types[num++] = ST_GROUP;
    if (ST_VP_ACC & typ.base_typ)     types[num++] = ST_VP_ACC;
    if (ST_TMID & typ.base_typ)       types[num++] = ST_TMID; 
    if (ST_PIN & typ.base_typ)        types[num++] = ST_PIN;
    if (ST_PIN_LIST & typ.base_typ)   types[num++] = ST_PIN_LIST;
    if (ST_PIN_GROUP & typ.base_typ)  types[num++] = ST_PIN_GROUP;
 
    // Handle enums, enum names, objects, and structs
    if (num == 0)
        {
        switch (typ.base_typ)
            {
            case ST_TYPE_NAME:
                strcat(str, "type name '");
                strcat(str, get_type_name(typ));
                strcat(str, "'");
                return str;

            case ST_ENUM:
                strcat(str, "enum '");
                strcat(str, get_type_name(typ));
                strcat(str, "'");
                return str;
        
            case ST_STRUCT:
                strcat(str, "struct '");
                strcat(str, get_type_name(typ));
                strcat(str, "'");
                return str;

            case ST_OBJECT:
                if (typ.object_type == EV_NOTHING)  // Object type not known at compile time
                    strcat(str, "object");
                else
                    {
                    strcat(str, object_type_to_string(typ.object_type));
                    strcat(str, " object");
                    }
                return str;

            default:
                return "No Type";
            }
        }

    // Handle other data types
    for (i = 0; i < num - 1; i++) 
        { 
        if (i > 0) 
            strcat (str, ", "); 
        strcat (str, d_find_simple_type(types[i]));    
        } 
    if (num > 1) 
        strcat (str, " or "); 
    strcat (str, d_find_simple_type(types[num-1]));

    return (str); 
    }

/*-h- VOID d_print_code_block (pcb)
 *        CODE_BLOCK *pcb;  -- points at code block to be printed
 *
 *    Prints out the code block, size, and labels and references
 */
VOID d_print_code_block (CODE_BLOCK *pcb)
    {
    COUNT       i;     
    BYTE        *p;

    if (!pcb)
       return;  

    debug_pf ("\tCode start: %8X\n", pcb->addr);
    debug_pf ("\tCode size = %8d bytes.\n", pcb->csize);
    for (i = 0, p = (BYTE *)pcb->code; i < pcb->csize; i++)
        {
        if ((i % 16) == 0)
            debug_pf ("\n\t");
        debug_pf ("%02X", *p++);
        if (i % 2)
            debug_pf (" ");
        }     
    if (pcb->csize)
        debug_pf ("\n\n");    

    gdmp_code (pcb->code, pcb->csize, 0, YES);
    
    return;
    } 

/*-h-   VOID d_print_labels (pcb)
 *
 *        CODE_BLOCK *pcb;  -- points at code block with label info
 *
 *    Prints out the labels used by for loops etc.
 */
VOID d_print_labels (CODE_BLOCK *pcb)
    {
    COUNT       i;     
    LABEL_REF   *pr;

    if (!pcb) 
        return;

    for (i = 0; i < 2; i++)         
        {
        debug_pf ("\tL%d: %08X,", i, pcb->lbl[i].value);
        for (pr = pcb->lbl[i].refs; pr; pr = pr->next)
            {
            debug_pf ("\t\tRef at %04X\n", pr->reference);
            debug_pf ("\t\t\topcode: %04X\n", pr->opcode);
            }
        }
    }

/*-h-   VOID d_print_name (sym)
 *
 *      SYMBOL      *sym    - symbol
 *
 *      Print name of symbol.
 */

VOID d_print_name(SYMBOL *sym)
    {
    debug_pf("%s\n", d_find_s_name(sym));
    }

/*-h-   VOID d_print_stmt_txt(s)
 *
 *      STMT    *s      - statement
 *
 *      Print statement text.  
 *      Print "<null stmt>"  or "<null txt>" if stmt or text is NULL.
 * 
 */

VOID d_print_stmt_txt(STMT *s)
    {
    if (!s)
        debug_pf("%s\n", "<null stmt>");
    else if (!s->txt)
        debug_pf("%s\n", "<null txt>");
    else
        debug_pf("%s\n", s->txt);
    }

/*-h-   VOID d_print_stmt (p)
 *
 *      STMT    *p      - pointer to a statement record
 *
 *      print readable statement   
 *
 *  REVISION HISTORY:
 *  02-Dec-88    JTM    changed call to d_print_status        
 *  12-Oct-88    JTM    Added stack usage printout
 *  14-JUN-88    JTM    Added multiple declarations on a line
 *  10-JUN-88    JTM    Added block storage class declarations
 */

VOID d_print_stmt(STMT *p)
    {
    TEXT      info[200];
    FP_LIST   *fp; 
    E_LIST    *el;                                                 
    DECL_LIST *id_decl;
    SYMBOL    *sym;
                                                       
    if (p->code_block)
        sprintf(info,"(Stack Use (%d) words)",(int)p->code_block->stack_usage);
    else
        *info = '\0';

    if (p->brk_point) 
        strcat (info, "Break point set "); 

    strcat (info, d_find_stmt_flags (p->flags));

    debug_pf("\n");
    d_print_stmt_txt(p);

    switch (p->s_type)
        {
    case K_FOR:
        debug_pf("+++++++++\nFOR STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("%s l_value = ", d_find_types(p->typ.for_val.for_l_value->typ));         
        d_print_name(p->typ.for_val.for_l_value);
        debug_pf("init expr = \n");
        d_print_tree(p->typ.for_val.init_expr);
        debug_pf("term expr = \n");               
        d_print_tree(p->typ.for_val.term_expr);
        debug_pf("step expr = \n");
        d_print_tree(p->typ.for_val.step_expr);
        debug_pf("loop_type = %s\n", 
                 (p->typ.for_val.loop_type == LOOP_DOWN ? "down" :
                 (p->typ.for_val.loop_type == LOOP_UP   ? "up"   : "for-in")));
        debug_pf ("jump statements = "); 
        d_print_stmt_list (p->typ.for_val.jmp_list); 
        debug_pf ("\n");
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        if (p->typ.for_val.term_sym && p->typ.for_val.step_sym)
            debug_pf ("\t\t\tLocal references\n\t\tTerm: %08X Step: %08X\n", 
                    p->typ.for_val.term_sym->offset, 
                    p->typ.for_val.step_sym->offset);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);  
        break;
    case K_WHILE:
        debug_pf("+++++++++\nWHILE STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("expr = \n");
        d_print_tree(p->typ.while_val.while_expr);
        debug_pf ("jump statements = "); 
        d_print_stmt_list (p->typ.while_val.jmp_list); 
        debug_pf ("\n");
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_BREAK: 
        debug_pf("+++++++++\nBREAK STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("\n");
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_NEXT:        
        debug_pf("+++++++++\nNEXT STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("\n");
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_IF:
        debug_pf("+++++++++\nIF STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("expr = \n");
        d_print_tree(p->typ.if_val.if_expr);
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        debug_pf("\nTHEN SEQ\n");
        break; 
    case K_ELSE: 
        debug_pf ("++++++++\nELSE STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        debug_pf("\nELSE SEQ\n");
        break;
    case K_ELSEIF:
        debug_pf("+++++++++\nELSEIF STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("expr = \n");
        d_print_tree(p->typ.if_val.if_expr);
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        debug_pf("\nTHEN SEQ\n");
        break;
    case K_END_IF: 
        debug_pf ("\nEND_IF\n"); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break; 
    case K_END_WHILE: 
        debug_pf ("\nEND_WHILE\n"); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break; 
    case K_END_FOR: 
        debug_pf ("\nEND_FOR\n"); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("\t\t\t\tLabels\n");
        d_print_labels (p->code_block);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case O_GETS:
        debug_pf("+++++++++\nASSIGNMENT STMT  %s\n", info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("%s l_value = ", d_find_types(p->typ.gets_val.l_value.typ));
        d_print_name(p->typ.gets_val.l_value.sym);
        if (p->typ.gets_val.l_value.offset) 
            { 
            debug_pf ("    offset = \n"); 
            d_print_tree (p->typ.gets_val.l_value.offset); 
            }
        if (p->typ.gets_val.l_value.size) 
            {
            debug_pf ("    size = \n"); 
            d_print_tree (p->typ.gets_val.l_value.size); 
            }
        debug_pf("expr = \n");
        d_print_tree(p->typ.gets_val.gets_expr);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case AP_WRITE: 
        debug_pf ("+++++++\nWRITE ACTION PACKET   %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("length = %d\n", p->typ.write_ap.length); 
        debug_pf ("device = %s\n", d_find_device ((WORD) p->typ.write_ap.fp_list->opcode));
        debug_pf ("Use SAP: %s\n", (p->typ.write_ap.w_ap_flags & USE_SAP_F) ? "YES" : "NO");
        if (p->typ.write_ap.w_ap_flags & ALARM_START)
            debug_pf ("Open alarm window [no wait]\n");
        if (p->typ.write_ap.w_ap_flags & ALARM_WNDW)
            debug_pf ("Open alarm window [handshake for close]\n");
        for (fp = p->typ.write_ap.fp_list->next; fp; fp = fp->next) 
            { 
            debug_pf ("\tfunction packet opcode = %d\n", fp->opcode); 
            for (el = fp->elist; el; el = el->next) 
                { 
                debug_pf ("\t\tE_Size: %d\n", el->size);
                if (el->flags & FAST_ADDR_RB)
                    {
                    debug_pf ("\t\tREAD-BACK ADDR PASSED IN AP\n");
                    d_print_tree (el->expr, 2); 
                    }
                else
                    {
                    debug_pf ("\t\tUse VD: %s\n", (el->flags & VD_DATA) ? "YES" : "NO");
                    d_print_tree (el->expr, 2);
                    }
                }
            }
        if (p->typ.write_ap.elist)
            {
            debug_pf("\tPattern/Data Block used...\n");
            for (el = p->typ.write_ap.elist; el; el = el->next) 
                { 
                if (el->flags & PTN_DATA)
                    debug_pf ("\t\tPattern sent:\n");
                if (el->flags & BLK_DATA)
                    debug_pf ("\t\tBlock sent:\n");
                d_print_tree (el->expr, 2); 
                }
            }
        d_print_internal_sym_di (p->symbols);
        d_print_code_block (p->code_block);
        break;        

    case AP_READ: 
        debug_pf ("++++++++\nREAD ACTION PACKET  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("device = %s\n", d_find_device (p->typ.read_ap.device));
        debug_pf ("opcode = %d\n", p->typ.read_ap.opcode); 
        debug_pf ("%s l_value = ", d_find_types (p->typ.read_ap.l_value.typ)); 
        d_print_name (p->typ.read_ap.l_value.sym); 
        d_print_internal_sym_di (p->symbols);
        d_print_code_block (p->code_block);
        break;
 
    case USE_HDWR: 
        debug_pf ("+++++++\nHARDWARE USE STATEMENT   %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("device = %s\n", d_find_device (p->typ.use_hdwr.device)); 
        debug_pf ("size   = %d\n", p->typ.use_hdwr.size); 
        debug_pf ("flags  = %04X\n", p->typ.use_hdwr.flags); 
        break;
         
    case USE_MODULE:
        debug_pf ("+++++++\nMODULE USE STATEMENT   %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("name = \"%s\"\n", p->typ.use_mod.name);
        break;

    case K_TEST: 
        debug_pf ("+++++++\nBEGIN TEST BLOCK    %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("built-in procedure = %s\n", bif_text(p->typ.proc.proc_no)); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_internal_sym_di (p->symbols);
        d_print_code_block (p->code_block);
        break;

    case K_END_TEST: 
        debug_pf ("+++++++\nEND TEST BLOCK    %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("built-in procedure = %s\n", bif_text(p->typ.proc.proc_no)); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_internal_sym_di (p->symbols);
        d_print_code_block (p->code_block);
        break;

    case PROC_CALL: 
        debug_pf ("+++++++\nBUILT IN PROCEDURE CALL  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("built-in procedure = %s\n", bif_text(p->typ.proc.proc_no)); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_internal_sym_di (p->symbols);
        d_print_code_block (p->code_block);
        break;

    case SERVICE_PROC_CALL: 
        debug_pf ("+++++++\nSERVICE PROC CALL  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("procedure number = %x\n", p->typ.proc.proc_no); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case USER_QUEUE_CALL: 
        debug_pf ("+++++++\nQUEUE PROCEDURE CALL  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("procedure number = %d\n", p->typ.proc.proc_no); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case USER_PROC_CALL: 
        debug_pf ("+++++++\nPROCEDURE CALL  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("procedure number = %d\n", p->typ.proc.proc_no); 
        d_print_arg_list (p->typ.proc.args, 0); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case L_EOL: 
        debug_pf ("+++++++\nBLANK LINE  %s\n", info); 
        break; 
    case L_EOF: 
        debug_pf ("+++++++\nEND OF FILE  %s\n", info); 
        debug_pf ("\t\t\t\tCode_block\n"); 
        d_print_code_block (p->code_block); 
        break;
    case K_PROCEDURE: 
        debug_pf ("+++++++\nPROCEDURE DEFINITION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("\tprocedure name = %s\n", p->typ.subr.name);
        if (!(p->flags & STMT_INTERNAL)) 
            {
            debug_pf ("\tparameters = "); 
            d_print_parms (p->typ.subr.sym->value.vals.func_def->parms);
            }
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;        
    case K_FUNCTION:
        debug_pf ("+++++++\nFUNCTION DEFINITION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("\tfunction name = %s\n", p->typ.subr.name);
        debug_pf ("\tparameters = "); 
        d_print_parms (p->typ.subr.sym->value.vals.func_def->parms);
        debug_pf ("\treturn type = %s\n", d_find_types (p->typ.subr.typ));        
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;        
    case K_RETURN: 
        debug_pf ("+++++++\nRETURN STATEMENT  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf("return value = \n");
        if (p->typ.rval.expr) 
            d_print_tree(p->typ.rval.expr);
        else 
            debug_pf ("None\n");
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case BEGIN_PRIVATE:
        debug_pf ("+++++++\nPRIVATE STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;
    case K_END_PRIVATE:
        debug_pf("+++++++\nEND STATIC STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case BEGIN_STATIC:
        debug_pf ("+++++++\nSTATIC STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;
    case K_END_STATIC:
        debug_pf("+++++++\nEND STATIC STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case BEGIN_GLOBAL:
        debug_pf ("+++++++\nGLOBAL STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;
    case K_END_GLOBAL:
        debug_pf("+++++++\nEND GLOBAL STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case BEGIN_CONST:
        debug_pf ("+++++++\nCONST STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;
    case K_END_CONST:
        debug_pf("+++++++\nEND CONST STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case BEGIN_MODE:
        debug_pf ("+++++++\nMODE STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;
    case K_END_MODE:
        debug_pf("+++++++\nEND MODE STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case BEGIN_LOCAL:
        debug_pf ("+++++++\nLOCAL STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;        
    case K_END_LOCAL:
        debug_pf("+++++++\nEND LOCAL STORAGE CLASS DECLARATION BLOCK %s\n",info);
        break;

    case K_BODY: 
        debug_pf ("+++++++\nPROCEDURE BODY  %s\n", info); 
        break; 
    case K_END_BODY: 
        debug_pf ("+++++++\nEND PROCEDURE BODY  %s\n", info); 
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_MAIN: 
        debug_pf ("+++++++\nMAIN BLOCK  %s\n", info); 
        debug_pf ("Routine Num  = %d\n", p->typ.pinfo->proc_num);
        debug_pf ("Code Size    = %d\n", p->typ.pinfo->proc.csize);
        debug_pf ("Flags        = %s\n", d_find_pinfo_flags (p->typ.pinfo->flags));
        break;
    case X_PROC: 
        debug_pf ("+++++++\nPROCEDURE BLOCK  %s\n", info); 
        debug_pf ("Declared Parameters: \n"); 
        d_print_sym_list (p->typ.pinfo->proc.parms); 
        debug_pf ("Local Variables:\n"); 
        d_print_sym_list (p->typ.pinfo->proc.locals); 
        d_print_sym_list (p->typ.pinfo->proc.local_statics); 
        debug_pf ("Routine Num  = %d\n", p->typ.pinfo->proc_num);
        debug_pf ("Local Offset = %d\n", p->typ.pinfo->proc.loffset); 
        debug_pf ("Local Waste  = %d\n", p->typ.pinfo->proc.lwaste); 
        debug_pf ("Param Offset = %d\n", p->typ.pinfo->proc.loffset); 
        debug_pf ("Param Change = %d\n", p->typ.pinfo->proc.parm_change); 
        debug_pf ("Local Change = %d\n", p->typ.pinfo->proc.lcl_change); 
        debug_pf ("Code Size    = %d\n", p->typ.pinfo->proc.csize);
        if (editor)
            debug_pf ("Active decl  = %x\n", p->typ.pinfo->decl);
        debug_pf ("Flags        = %s\n", d_find_pinfo_flags (p->typ.pinfo->flags));
        debug_pf ("DI size      = %d\n", p->typ.pinfo->proc.di_size); 
        debug_pf ("Local Data Initialization Records:\n"); 
        dump_dilist (p->typ.pinfo->proc.dil);
        break;
    case X_END_PROC: 
        debug_pf ("+++++++\nEND PROCEDURE BLOCK  %s\n", info); 
        break;
    case K_IN: 
    case K_OUT: 
    case K_IN_OUT: 
        debug_pf ("+++++++\n%s PARAMETER DECLARATION  %s\n", lex_txt (p->s_type), info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        d_print_decl (&p->typ.decl);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case VARIABLE_DECLARATION:
        debug_pf ("+++++++\nMEMBER OF BLOCK VARIABLE DECLARATION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        if (p->typ.decl.s_class != K_CONST && p->typ.decl.s_class != BEGIN_CONST)
            d_print_decl (&p->typ.decl);
        else
            {
            for (id_decl = p->typ.decl.identifiers; id_decl; id_decl = id_decl->next)
                {
                sym = id_decl->sym;
                debug_pf ("\t%s = ", sym->name);
                switch (sym->con_typ) 
                    { 
                    case L_ICON: 
                    case L_WCON: 
                    case L_UCON: 
                        debug_pf ("integer constant %d\n", sym->value.vals.val); 
                        break;
                    case L_ECON: 
                        debug_pf ("enum constant %d\n", sym->value.vals.val);
                        break; 
                    case L_BCON: 
                        debug_pf ("boolean constant %d\n", sym->value.vals.val);
                        break;
                    case L_FCON: 
                    case L_DCON: 
                        debug_pf ("floating point constant %.15g\n", sym->value.vals.dn);
                        break;
                    case L_SCON: 
                        debug_pf ("String constant '%s'\n", sym->value.vals.str.sptr);
                        break; 
                    case X_SETCON: 
                        debug_pf ("Set constant "); 
                        d_print_set (&sym->value.vals.set); 
                        break; 
                    case X_LISTCON: 
                        debug_pf ("List constant "); 
                        d_print_list (&sym->value.vals.list); 
                        break; 
                    default: 
                        debug_pf ("unknown constant type %s\n", lex_txt (sym->con_typ));
                        break; 
                    }
                }     
            }
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_STATIC:
        debug_pf ("+++++++\nSTATIC VARIABLE DECLARATION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        d_print_decl (&p->typ.decl);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_MODE:
        debug_pf ("+++++++\nMODE VARIABLE DECLARATION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        d_print_decl (&p->typ.decl);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_LOCAL: 
        debug_pf ("+++++++\nLOCAL VARIABLE DECLARATION %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        d_print_decl (&p->typ.decl);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_GLOBAL:
        debug_pf ("+++++++\nGLOBAL VARIABLE DECLARATION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        d_print_decl (&p->typ.decl);
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;
    case K_CONST:
        debug_pf ("+++++++\nCONSTANT DECLARATION  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        for (id_decl = p->typ.decl.identifiers; id_decl; id_decl = id_decl->next)
            {
            sym = id_decl->sym;
            debug_pf ("\t%s = ", sym->name);
            switch (sym->con_typ) 
                { 
                case L_ICON: 
                case L_WCON: 
                case L_UCON: 
                    debug_pf ("integer constant %d\n", sym->value.vals.val); 
                    break;
                case L_ECON: 
                    debug_pf ("enum constant %d\n", sym->value.vals.val);
                    break; 
                case L_BCON: 
                    debug_pf ("boolean constant %d\n", sym->value.vals.val);
                    break;
                case L_FCON: 
                case L_DCON: 
                    debug_pf ("floating point constant %.15g\n", sym->value.vals.dn);
                    break;
                case L_SCON: 
                    debug_pf ("String constant '%s'\n", sym->value.vals.str.sptr);
                    break; 
                case X_SETCON: 
                    debug_pf ("Set constant "); 
                    d_print_set (&sym->value.vals.set); 
                    break; 
                case X_LISTCON: 
                    debug_pf ("List constant "); 
                    d_print_list (&sym->value.vals.list); 
                    break; 
                default: 
                    debug_pf ("unknown constant type %s\n", lex_txt (sym->con_typ));
                    break; 
                }
            }     
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case GENERATE_TRAP: 
        debug_pf ("+++++++\nGENERATE TRAP  %s\n", info); 
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        debug_pf ("Trap Level = %s\n", trap_text (p->typ.trap_val.trap_level));
        debug_pf("\t\t\t\tCode_block\n");
        d_print_code_block (p->code_block);
        break;

    case MTP_CALL: 
        debug_pf ("+++++++\nMTP CALL %s\n", info); 
        break;

    default:
        debug_pf("+++++++++\nUNKNOWN STMT s_type = %d,  %s\n", p->s_type, info);
        if (p->status) 
            { 
            d_print_status (p); 
            break; 
            }
        break;
        }
 
    if (p->cont) d_print_stmt (p->cont);
    }

/*-f-   VOID d_print_status (s)
 *
 *      COUNT   status - statement status code
 *
 *      Displays the statement status code.
 *
 *  Revision History:
 *      02-Dec-88   JTM     Added a call to check_line to display the error
 *                          message
 */

PRIVATE VOID d_print_status (STMT *s)

    {                              
    STMT    *tmp_s;
    COUNT   pos, line;
    TEXT    buffer[MAX_ERR_SIZE];
            
    tmp_s = cur_s;
    cur_s = s;
    if (check_line(buffer,&pos, &line))
        debug_pf ("         ERROR: %s\n", buffer); 
    else
        panic("statement erroneously in error");

    cur_s = tmp_s;
    }


/*-h-   VOID d_print_arg_list (args, indent) 
 * 
 *      ARG_LIST    *args       - argument list to be printed 
 *      INT         indent      - number of spaces to begin indent
 * 
 *      Prints an argument list to standard out 
 */ 
 
VOID d_print_arg_list (ARG_LIST *args, INT indent)
{
    while (args)  
        {
        tab(indent);
        if (args->is_xpr)
            debug_pf("arg (expr) = %x, next = %x\n", args, args->next); 
        else
            debug_pf("arg (lval) = %x, next = %x\n", args, args->next); 

        if (args->sym)
            {
            tab(indent + 4);
            debug_pf("parameter sym = %s\n", d_find_s_name(args->sym));
            d_print_typ(args->sym->typ, indent + 8); 
            }

        if (args->is_xpr)  
            {
            d_print_typ(args->arg.xpr->typ, indent + 8); 
            tab(indent + 4);
            debug_pf("xpr->value:\n");
            d_print_tree(args->arg.xpr, indent + 8); 
            }
        else  // lvalue 
            {
            tab(indent + 4);
            debug_pf("lval->sym     = %s (%x)\n", 
                     d_find_s_name(args->arg.lval->sym), args->arg.lval->sym);
            d_print_typ(args->arg.lval->typ, indent + 8); 
            if (args->arg.lval->offset) 
                {
                tab(indent + 4);
                debug_pf("lval->offset:\n");
                d_print_tree(args->arg.lval->offset, indent + 8); 
                }
            if (args->arg.lval->size) 
                {
                tab(indent + 4);
                debug_pf("lval->size:\n");
                d_print_tree(args->arg.lval->size, indent + 8); 
                }
            }

        args = args->next;
        }                
}

/*-h-   VOID d_print_stmt_q (q, internal)
 *
 *      STMT      *q        - pointer to a statement queue
 *      BOOL       internal - flag to include internal statements
 *
 *      print a readable statement queue
 */

VOID d_print_stmt_q(STMT *q, BOOL  internal)
    {
    for (q = q->next; q; q = q->next)
        if (internal || !(q->flags & STMT_INTERNAL))
            if (debug_exec_only)  
                {
                if (q->s_type == O_GETS)
                    d_print_stmt(q);    
                } 
            else /* print all stmts */ 
                d_print_stmt(q);
    }


/*-h-   VOID d_print_decl (decl) 
 * 
 *      DECL_VAL *decl  - declaration info 
 *
 *      Prints out info for a declarations, such as:
 *  
 *          local word list[5]: wlist[6, 7]
 */ 
 
VOID d_print_decl (DECL_VAL *decl)
    { 
    debug_pf("class = %s\n", lex_txt(decl->s_class));
    debug_pf("bsize = %d\n", decl->bsize);
    d_print_decl_list(decl->identifiers, NO, 0);
    }


/*-h-   VOID d_print_decl_list (decl, service_args, indent) 
 * 
 *      DECL_LIST *id_decl     - declaration info 
 *      BOOL      service_args - YES if printing service_args
 *      INT       indent       - number of spaces to indent
 *
 *      Prints out info for a declarations, such as:
 *  
 *          local word list[5]: wlist[6, 7]
 */ 
 
VOID d_print_decl_list (DECL_LIST *id_decl, BOOL service_args, INT indent)
    { 
    for (int argno = 1; id_decl; id_decl = id_decl->next, argno++)
        {
        if (service_args)
            {
            tab(indent > 4 ? indent - 4 : indent);
            debug_pf("arg #%d\n", argno);
            }

        if (id_decl->ident)
            {
            tab(indent);
            debug_pf("ident = '%s'\n", id_decl->ident);
            }

        tab(indent);
        debug_pf("typ:\n");
        d_print_typ(id_decl->typ, indent + 4);
        if (id_decl->init) 
            {
            TDEF typ;
            typ.dim = NULL;
            typ.base_typ = id_decl->init_typ;
            tab(indent);
            debug_pf("init_typ: %x (%s)\n", id_decl->init_typ, d_find_types(typ));
            tab(indent);
            if (id_decl->init_typ & ST_INT)
                debug_pf ("init_val = %d\n", id_decl->init_val.vals.val);
            else if (id_decl->init_typ & ST_REAL)
                debug_pf ("init_val = %g\n", id_decl->init_val.vals.dn);
            else if (id_decl->init_typ & ST_STRING)
                debug_pf ("init_val = \"%s\"\n", id_decl->init_val.vals.str.sptr);
            else
                debug_pf ("init_val: ERROR: BAD init_typ = %x!!\n", id_decl->init_typ);
            }

        if (id_decl->sym) 
            {
            tab(indent);
            debug_pf("symbol = ");
            d_print_symbol(id_decl->sym, indent + 4); 
            }
        else if (!service_args)  // Always NULL for service_args -- don't print
            {
            tab(indent);
            debug_pf("symbol = NULL\n"); 
            }
        }
    }


/*-h-   BOOL declaration_stmt(STMT *s)
 * 
 *      STMT    *s - stmt
 * 
 *      Returns YES if s is a declaration statement.
 *      Otherwise, returns NO.
 */ 
 
PRIVATE BOOL declaration_stmt(STMT *s)
{
    LEX_VAL t = s->s_type;
    return (t == VARIABLE_DECLARATION || t == K_CONST || t == K_LOCAL || 
            t == K_GLOBAL || t == K_STATIC || t == K_MODE || 
            t == TMETHOD_MOD_DECL);
}


/*-h-   VOID d_print_stmt_symbols (STMT *s) 
 * 
 *      STMT    *s - stmt
 * 
 *      Prints out the symbols that s uses.
 */ 
 
VOID d_print_stmt_symbols (STMT *s)
    { 
    if (declaration_stmt(s))
        { 
        d_print_decl(&s->typ.decl);
        } 
    else
        { 
        if (!s->symbols)
            debug_pf("   No symbols used\n");
        for (SYM_LIST *sl = s->symbols; sl; sl = sl->next)
            d_print_symbol(sl->sym); 
        } 
    }


/*-h-   VOID d_print_sym_list (sl, indent) 
 * 
 *      SYM_LIST    *sl         - symbol list to print 
 *      INT         indent      - number of spaces to indent each symbol
 * 
 *      D_print_sym_list prints each element of a symbol list 
 *      to standard out 
 */ 
 
VOID d_print_sym_list (SYM_LIST *sl, INT indent)
    { 
    while (sl) 
        { 
        tab(indent);
        d_print_symbol (sl->sym); 
        sl = sl->next; 
        } 
    }        


/*-h-   VOID d_print_symbol (p, indent)
 *
 *      SYMBOL      *p      - pointer to symbol table record
 *      INT         indent  - number of spaces 
 *
 *      Print a symbol on stdout
 */

VOID d_print_symbol(SYMBOL *p, INT indent)
    {
    PRIVATE TEXT tmpn[128];

    if (!p)
       {
       debug_pf("Symbol is NULL\n"); 
       return;
       }

    strncpy (tmpn, p->name, p->nsize);
    tmpn[p->nsize] = '\0';

    tab(indent);
    debug_pf("'%s' (%x) offset = %lx\n", tmpn, p, p->offset);

    tab(indent);
    debug_pf("class = %s\n", d_find_sym_class(p->sym_class));

    tab(indent);
    debug_pf("type = '%s'\n", d_find_types(p->typ));

    tab(indent);
    debug_pf("flags = '%s'\n", d_find_sym_flags(p->flags));

    if (p->typ.dim)
        {
        INT dim_num = 0;
        tab(indent);
        for (DIM_LIST *dl = p->typ.dim; dl; dl = dl->next)
            debug_pf("dim %2d: hi = %d, size = %d\n", ++dim_num, dl->hi, dl->size);
        }

    if (p->dinit)
        {
        debug_pf ("DI record: \n");
        dump_dinit (p->dinit);
        }
    }


/*-h-   VOID d_print_lval (p, indent)
 *
 *      LVAL   *p      - pointer to lval
 *      INT    indent  - number of spaces to indent
 *
 *      Print an lval on stdout
 */

VOID d_print_lval(LVAL *p, INT indent)
{
    tab(indent);
    debug_pf("sym:\n");
    d_print_symbol(p->sym, indent + 4);

    tab(indent);
    debug_pf("typ:\n");
    d_print_typ(p->typ, indent + 4);

    tab(indent);
    debug_pf("offset:\n");
    d_print_tree(p->offset, indent + 4);

    tab(indent);
    debug_pf("size:\n");
    d_print_tree(p->size, indent + 4);
}

/*-h-   VOID d_print_typ (typ)
 *
 *      TDEF  typ     - TDEF structure
 *      INT   indent  - number of spaces to indent
 *
 *      Prints typ on stdout.
 */

VOID d_print_typ(TDEF typ, INT indent)
{
    tab(indent);
    debug_pf("type: %x (%s)\n", typ.base_typ, d_find_types(typ));
    if (typ.dim)
        {
        DIM_LIST *dl;
        INT      n;
        for (dl = typ.dim, n = 1; dl; dl = dl->next, n++) 
            {
            tab(indent + 4);
            debug_pf("dim %2d: hi = %d, size = %d\n", n, dl->hi, dl->size);
            }
        }
}

/*-h-   TEXT *d_pinfo_name (pinfo)
 *
 *      PROC_INFO       *pinfo      - pinfo whose name is desired
 *
 *      D_pinfo_name returns the routine name associated with
 *      the pinfo.  If there is no name, unknown is returned.
 */

const char *d_pinfo_name(PROC_INFO *l_pinfo)
    {
    if (l_pinfo->sym)
        return (l_pinfo->sym->name);
    else
        return ("unknown");
    }


/*-h-   TEXT *d_sym_descr (sym)
 *
 *      SYMBOL      *sym        - symbol to describe
 *
 *      D_sym_descr returns a text string that describes the
 *      symbol.  The description includes the symbol flags, type
 *      and name
 */

const char *d_sym_descr(SYMBOL *sym)
    {
    PRIVATE TEXT    descr[256];

    if (!sym)
        return ("no symbol pointer");

    sprintf (descr, "%s %s %s: %s", d_find_sym_class (sym->sym_class), 
                                    d_find_sym_flags (sym->flags),
                                    d_find_types (sym->typ), sym->name);

    return (descr);
    }


/*-h-   VOID d_print_eterm (p, indent)
 *
 *      E_TERM      *p      - pointer to E_TERM
 *      INT         indent  - number of spaces currently indented
 *
 *      Print an E_TERM on stdout, indented nicely.
 */

VOID d_print_eterm(E_TERM *p, INT indent)
    {
    if (!p)
        return;

    tab(indent);
    printf("E_TERM: '%s' e_type=%d, ch_pos=%d, typ:", 
           d_find_s_name(p->value.vals.lval.sym), p->e_type, p->ch_pos);
    d_print_typ(p->typ);
    d_print_tree(p, indent);
    }


/*-h-   VOID d_print_tree (p, indent)
 *
 *      E_TERM      *p      - pointer to the expression tree
 *      INT         indent  - number of spaces currently indented
 *
 *      Print an expression tree on stdout, indented nicely.
 */

VOID d_print_tree(E_TERM *p, INT indent)
    {
    INT  i;
    TEXT *p1;

    if (!p)
        return;

    tab(indent);
    if (p->e_type == L_IDENT)
        {
        debug_pf("%s variable: %s\n", d_find_types(p->typ), 
                 d_find_s_name(p->value.vals.lval.sym));
        if (p->value.vals.lval.offset) 
            {
            tab(indent);
            debug_pf ("offset = \n"); 
            d_print_tree (p->value.vals.lval.offset, indent + 4); 
            }
        if (p->value.vals.lval.size) 
            {
            tab(indent);
            debug_pf ("size = \n"); 
            d_print_tree (p->value.vals.lval.size, indent + 4); 
            } 
        }
    else if  (p->e_type == L_TMID) 
        { 
        debug_pf ("%s tm_identifier: %d (%Xh)\n", d_find_type (p->typ.base_typ),
                p->value.vals.val, p->value.vals.val);
        }
    else if (p->e_type == FUNC_CALL)  
        { 
        debug_pf ("%s built-in function: %s\n", d_find_types(p->typ), 
                 bif_text (p->value.vals.func->proc_no)); 
        d_print_arg_list (p->value.vals.func->args, indent + 4); 
        }        
    else if (p->e_type == USER_FUNC_CALL)  
        { 
        debug_pf ("%s function: %s\n", d_find_types(p->typ), 
                 d_find_s_name(p->value.vals.func->proc_def)); 
        d_print_arg_list (p->value.vals.func->args, indent + 4); 
        }        
    else if (p->e_type == SERVICE_FUNC_CALL)  
        { 
        debug_pf ("%s service: %s\n", d_find_types(p->typ), 
                  d_find_s_name(p->value.vals.func->proc_def)); 
        d_print_arg_list (p->value.vals.func->args, indent + 4); 
        }        
    else if  (p->e_type == L_ICON) 
        { 
        debug_pf ("%s constant: %d (%Xh)\n", d_find_const_type (p->typ.base_typ),  
                  p->value.vals.val, p->value.vals.val);
        }
    else if  (p->e_type == L_ECON) 
        { 
        debug_pf ("%s constant: %d (%Xh)\n", d_find_const_type (p->typ.base_typ),  
                  p->value.vals.val, p->value.vals.val);
        }
    else if (p->e_type == L_FCON) 
        { 
        debug_pf ("%s constant: %g\n", d_find_const_type (p->typ.base_typ), 
                  p->value.vals.dn); 
        }
    else if (p->e_type == L_BCON) 
        { 
        debug_pf ("boolean constant: %d\n", p->value.vals.val);
        }
    else if (p->e_type == L_SCON)
        {
        debug_pf("string constant %d characters: \"", p->value.vals.str.slen);
        for (i = p->value.vals.str.slen, p1 = p->value.vals.str.sptr; 0 <= --i; )
            debug_pf("%c", *p1++);
        debug_pf("\"\n");
        }
    else if (p->e_type == X_SETCON) 
        { 
        debug_pf ("set constant (%d words): ", bit_to_word(p->value.vals.set.setlen));
        if (p->value.vals.set.extend)
            debug_pf ("extend 1s");
        d_print_set (&(p->value.vals.set));
        }
    else if (p->e_type == X_LISTCON) 
        { 
        debug_pf ("list constant (%d words): ", p->value.vals.list.list_len);
        d_print_list (&p->value.vals.list);
        }   
    else if (p->e_type == CHECK_OP)
        {
        debug_pf ("%s...%s... (Bounds against %d)\n", d_find_types(p->typ),
            d_find_op(p->e_type), p->value.vals.val );
        d_print_tree(p->left, indent + 4);
        d_print_tree(p->right,indent + 4);
        }
    else
        {
        debug_pf("%s...%s...\n", d_find_types(p->typ), d_find_op(p->e_type));
        d_print_tree(p->left, indent + 4);
        d_print_tree(p->right, indent + 4);
        }
    }

/*-h-   VOID d_print_parms (s) 
 * 
 *      SYM_LIST    *s           - parameter list 
 * 
 *      D_print_parms prints out the parameter list for a user procedure 
 */ 
 
VOID d_print_parms (SYM_LIST *s)
    { 
    while (s) 
        { 
        debug_pf ("%s", d_find_s_name (s->sym)); 
        s = s->next; 
        if (s) debug_pf (", ");
        } 
    debug_pf ("\n");
    }

/*-h-   VOID d_print_stmt_list (sl) 
 * 
 *      STMT_LIST       *sl         - statement list to print 
 * 
 *      D_print_stmt_list prints out the addresses of each  
 *      statement in the list 
 */ 
 
VOID d_print_stmt_list (STMT_LIST *sl)
    { 
    while (sl) 
        { 
        debug_pf ("%x", sl->s); 
        sl = sl->next; 
        if (sl) 
            debug_pf (", "); 
        } 
    }


/*-h-   VOID d_print_internal_sym_di (sl) 
 * 
 *      SYM_LIST        *sl     - symbol list 
 * 
 *      D_print_internal_sym_di prints out the DI record (if any) 
 *      for each internal symbol in the list 
 */ 
 
VOID d_print_internal_sym_di (SYM_LIST *sl)
    { 
    while (sl) 
        { 
        if (sl->sym->flags & ST_INTERNAL) 
            if (sl->sym->dinit) 
                { 
                debug_pf ("\nInternal DI record: \n");
                dump_dinit (sl->sym->dinit);
                }
        sl = sl->next; 
        } 
 
    }

/*-h-   VOID d_print_set (set) 
 * 
 *      SET_TYPE     *set        - set to print out 
 * 
 *      D_print_set prints out a set constant 
 */ 
 
VOID d_print_set (T_SET *set)
    { 
    COUNT   j;
    LCOUNT  elem;
    WORD    mask; 
    WORD    *cw;
    BOOL    first;

    debug_pf ("["); 
    first = YES;
    elem = 1;
  /* Make sure that the set has a non-zero length before trying to print it. */
    if ( set->setlen )
        {
        for (cw = &set->setptr[bit_to_word(set->setlen)-1]; cw >= set->setptr; cw--) 
            for (j = 0; j <= 15; j++) 
                {                 
                mask = 1 << j; 
                if (*cw & mask) 
                    { 
                    if (!first)                                    
                        debug_pf (", "); 
                    debug_pf ("%d", elem); 
                    first = NO; 
                    } 
                elem++; 
                }
        } /* end if */

    debug_pf ("]\n"); 
 
    }

/*-h-   VOID d_print_list (list) 
 * 
 *      LIST        *list       - list to print 
 * 
 *      D_print_list prints a list to standard output 
 */ 
 
VOID d_print_list (LIST *list)

    { 
    COUNT i;

    debug_pf ("<:");
    for (i = 0; i < list->list_len; i++) 
        {
        if (i > 0) 
            debug_pf (", ");
        debug_pf ("%d", list->listptr[i]);
        }
    debug_pf (":>\n"); 
    } 

/*-h- VOID d_print_sht_sq (s_q)
 *
 *      STMT *s_q   - pointer to a statement queue
 *
 *      D_print_sht_sq prints a short version of the statement queue for
 *      the expanded listing output.
 */

VOID d_print_sht_sq (STMT *s_queue)
    { 
    LCOUNT l_pc;

    for (s_queue = s_queue->next, l_pc = 0; s_queue; s_queue = s_queue->next)
        l_pc = d_print_sht_stmt (s_queue, l_pc);    
    } 

/*-h- LCOUNT d_print_sht_stmt (s, pc)
 *
 *      STMT    *s - pointer to statement
 *      LCOUNT  pc - current pc value
 *
 *      D_print_sht_stmt prints a short version of the statement queue for
 *      the expanded listing output.  Returns the pc returned by gdmp_code.
 */ 

LCOUNT d_print_sht_stmt (STMT    *s, LCOUNT  l_pc)
    {
    if (s->s_type == L_EOL)
        return(l_pc);

    debug_pf ("\n %s\n\n", s->txt);
           
    if (s->code_block)
        l_pc = gdmp_code (s->code_block->code, s->code_block->csize, l_pc, YES);

    if (s->cont)
        l_pc = d_print_sht_stmt (s->cont, l_pc);

    return (l_pc);
    }


/*-h- BOOL end_of_chain(STMT *s)
 *
 *      STMT *s - statement 
 *
 *      Returns YES if s is the end of a statement chain.
 */

PRIVATE BOOL end_of_chain(STMT *s)
{
    LEX_VAL t = s->s_type; 
    if (t == K_END_FOR || t == K_END_IF || t == K_END_WHILE || t == K_END_BODY)
        return YES;
    return NO;
}


/*-h- VOID d_print_single_stmt(TEXT *header, STMT *s, BOOL print_null)
 *
 *      STMT *s - pointer to first statement to be printed
 *
 *      d_print_single_stmt prints most of the STMT struct for the statements in a
 *      queue.  It's most useful for debugging incremental compiling.
 */

VOID d_print_single_stmt(const char *header, STMT *s, BOOL print_null)
{
    if (!s)
        {
        if (print_null)
            {
            printf("%s 000000\n", header);
            return;
            }
        else
            return;
        }

    if (s->txt)
        printf("%s %p: %s\n", header, s, s->txt);
    else
        printf("%s %p\n", header, s);
}


/*-h- VOID d_print_stmts(STMT *s)
 *
 *      STMT *s - pointer to first statement to be printed
 *
 *      d_print_stmts prints most of the fields in STMT for the statements
 *      in a queue.  It's most useful for debugging incremental compiling.
 */

VOID d_print_stmts(STMT *s)
{
    printf("\n");
    for ( ; s; s = s->next)
        {
        d_print_single_stmt("stmt:        ", s, YES);
        d_print_single_stmt("    prev:        ", s->prev, YES);
        d_print_single_stmt("    next:        ", s->next, YES);
        d_print_single_stmt("    scope:       ", s->scope, YES);
        if (s->cont)
            d_print_single_stmt("    cont:        ", s->cont, YES);
        if (s->end)
            d_print_single_stmt("    end:         ", s->end, YES);

        if (end_of_chain(s))
            {
            printf("\n    UP:   closed:          %s\n", (s->closed ? "YES" : "NO"));
            if (s->closed)
                d_print_single_stmt("          s->scope:       ", s->scope, YES);
            }
        else if (s->cont)
            {
            printf("\n    UP:   s->cont->closed: %s\n", (s->cont->closed ? "YES" : "NO"));
            if (s->cont->closed)
                d_print_single_stmt("          s->cont->scope: ", s->cont->scope, YES);
            }

        if (s->end)
            {
            printf("\n    DOWN: closed:          %s\n", (s->closed ? "YES" : "NO"));
            if (s->closed)
                {
                if (end_of_chain(s->end)) 
                    d_print_single_stmt("          end:            ", s->end, YES);
                else
                    d_print_single_stmt("          end->prev:      ", s->end->prev, YES);
                }
            }

        printf("\n");
        }

    printf("\n");
}


/*-h-   VOID d_print_const_and_value(STMT *s)
 *
 *      STMT    *s      - statement
 *
 *      Print statement and either VTI code or the offsets of 
 *      declarations depending on the s_type of statement s.
 */

PRIVATE VOID d_print_const_and_value(STMT *s)
{
    DECL_LIST *id_decl = s->typ.decl.identifiers;

    if (id_decl)
        {
        //debug_pf("\n");
        for ( ; id_decl; id_decl = id_decl->next)
            {
            SYMBOL *sym = id_decl->sym;

            if (sym && const_typ(sym->con_typ)) 
                {
                INT  i, len, n_bytes;
                BYTE *p;
                WORD *pword;

                debug_pf("       %-15s ", sym->name);

                switch (sym->con_typ)
                    {
                    case L_ICON:
                    case L_ECON: 
                    case L_WCON: 
                    case L_UCON: 
                        debug_pf("%08X\n", sym->value.vals.val);
                        break;

                    case L_BCON: 
                        debug_pf("%s\n", 
                                 (sym->value.vals.val == 1 ? "true" : "false"));
                        break;

                    case L_DCON: 
                    case L_FCON:
                        {
                        // Print constant as DOUBLE
                        pword = (WORD *) &sym->value.vals.dn;
                        for (i = 0; i < sizeof(DOUBLE) / 2; i++, pword++)
                            debug_pf("%04X ", *pword);
                        debug_pf(" (double)\n");

                        // Print constant as FLOAT
                        debug_pf("                       ", sym->name);
                        FLOAT f = sym->value.vals.dn;
                        pword = (WORD *) &f;
                        for (i = 0; i < sizeof(FLOAT) / 2; i++, pword++)
                            debug_pf("%04X ", *pword);
                        debug_pf("           (float)\n");
                        break;
                        }

                    case L_SCON:
                        len = sym->value.vals.str.slen;
                        debug_pf("%02X %02X ", len, len);
                        n_bytes = len + len % 2;
                        p = (BYTE *) sym->value.vals.str.sptr;
                        for (i = 0; i < n_bytes; i++, p++)
                            debug_pf("%02X ", *p);
                        debug_pf("\n");
                        break;

                    case X_LISTCON:
                        p = (BYTE *) &sym->value.vals.list.list_len;
                        for (i = 0; i < 2; i++, p++)
                            debug_pf("%02X ", *p);
                        p = (BYTE *) sym->value.vals.list.listptr;
                        n_bytes = 2 * sym->value.vals.list.list_len;
                        for (i = 0; i < n_bytes; i++, p++)
                            debug_pf("%02X ", *p);
                        debug_pf("\n");
                        break;

                    case X_SETCON:
                        len = bit_to_word(sym->value.vals.set.setlen);
                        if (len >= 3)  // Mimic way that constant appears in gdmp
                            {
                            debug_pf("%08X ", len);
                            pword = (WORD *) sym->value.vals.set.setptr;
                            for (i = 0; i < len; i++, pword++)
                                debug_pf("%04X ", *pword);
                            debug_pf("\n");
                            }
                        else if (len == 2)
                            {
                            LWORD *plong = (LWORD *) sym->value.vals.set.setptr;
                            debug_pf("%08X\n", *plong);
                            }
                        else if (len == 1)
                            {
                            pword = (WORD *) sym->value.vals.set.setptr;
                            debug_pf("%04X\n", *pword);
                            }
                        else if (len == 0)
                            {
                            debug_pf("0\n");
                            }
                        break;

                    default:
                        break;
                    }

                //debug_pf("\n");
                }
            }
        }
}


/*-h-   VOID d_print_stmt_and_code(STMT *s, LCOUNT &pc)
 *
 *      STMT    *s      - statement
 *      LCOUNT  pc      - program counter
 *
 *      1) Print statement.  
 *      2) For a variable declaration:  Print offset of variable.  
 *      3) For a statement with a code_block:  Print code.
 */

PRIVATE VOID d_print_stmt_and_code(STMT *s, LCOUNT &pc)
{
    CODE_BLOCK *code_block = s->code_block;
    BOOL has_code = (code_block && code_block->csize > 0);

    debug_pf ("%s\n", s->txt ? s->txt : "d_print_stmt_and_code: s->txt = NULL");

    switch (s->s_type)
        {
        case VARIABLE_DECLARATION:
            if (s->scope && s->scope->s_type == BEGIN_CONST)
                {
                d_print_const_and_value(s);
                break;
                }
            // Fall thru

        case K_GLOBAL:
        case K_LOCAL: 
        case K_MODE:
        case K_STATIC:
        case K_IN:
        case K_IN_OUT:
        case K_OUT:
            {
            DECL_LIST *id_decl = s->typ.decl.identifiers;
            if (id_decl)
                {
                for ( ; id_decl; id_decl = id_decl->next)
                    {
                    SYMBOL *sym = id_decl->sym;
                    if (sym) 
                        debug_pf("       %-15s <%08X>\n", sym->name, sym->offset);
                    }
                if (!has_code)        // Only declarations in error have code:  In g_stmt_immed, 
                    debug_pf("\n");   // g_trap is called, which causes 2 TRP_BAD_STMTs to be generated.
                }
            break;
            }

        case K_CONST:
            d_print_const_and_value(s);
            break;
        }

    // Dump code for s.  Also, dump code for s->cont, if any.  
    // For example, K_ELSEIF stmts have code for s->cont.
    if (has_code)
        {
        pc = gdmp_code(code_block->code, code_block->csize, pc, YES);
        if (s->cont && (code_block = s->cont->code_block) && code_block->csize > 0)
            pc = gdmp_code(code_block->code, code_block->csize, pc, YES);
        debug_pf("\n");
        }
}


/*-h-   VOID d_print_edbuff_stmt_code(EDBUFF *ebuff)
 *
 *      EDBUFF *ebuff  -  EDBUFF containing Cadence code
 *
 *      Print statements and code for ebuff.
 */

VOID d_print_edbuff_stmt_code(EDBUFF *ebuff)
{
    BUFF_INFO *binfo = ebuff->binfo;
    if (binfo && binfo->top_s)
        {
        LCOUNT pc = 0;
        for (STMT *s = binfo->top_s->next; s && s != binfo->bot_s; s = s->next)
            d_print_stmt_and_code(s, pc);
        }
}
