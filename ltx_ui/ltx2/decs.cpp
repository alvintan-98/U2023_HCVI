/* 
 *  Decs.c  -  Parses declaration statements for LTX2 
 *          Copyright 1988 - 1991, LTX Corporation
 */ 

/*  REVISION HISTORY  : most recent first
 *
 *  02-04-25    ming    ALIGNMENT project: Removed MODEV related stuff.
 *  02-03-11    phud    Used dynamic_cast to downcast a based class pointer to
 *                      another derived class pointer (in parm_offsets()).
 *  02-03-11    phud    Added CAST_OK to pointer casts
 *  99-10-21    wbm     Removed error conditions resulting from BLTIN_CONFLICT
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  95-10-11    jfs     Fixed SPR 7590 - limit list size to MAX_LIST_LEN in parse_typ.
 *  09-14-93    Ken     Limited Set sizes to 32767
 *  04-29-92    FLB     Modified routine get_size to support ST_TMID so that lists
 *                          can now be of that type.
 *       19-May-90   JHP  :  Changed structure references to remove warnings 
 *                           caused by 'partial member references'
 *       18-May-90   JHP  :  Added conformant array (?) declarations
 *       16-mar-89   NDG  :  added bad_use_decl because of the following declaration
 *                           integer x = x or integer  y = x , x where x is an imported symbol
 *                           ( in p_decl, p_const, decl_error )
 *       15-mar-89   NDG  : clear ST_MULTIPLY_RESOLVED ( in use_decl, p_const )                                          
 *       14-SEP-88   NDG   : keep track of all statics declared locally to a procedure
 *                           ( in use_decl ) 
 *       19-apr-88   NDG   : Add logic for K_SHORT 
 */


#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <setjmp.h>

#include "mtplib/ev_type.h"
#include "include/ltx_std.h"
#include "include/gen_ltx2.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/util.h"
#include "include/ptrlist.h"
#include "include/tp.h"
#include "include/dbg_cmds.h"
#include "include/globals.h"
#include "include/decs.h"
#include "include/statement.h"
#include "include/panic.h"
#include "include/subs.h"
#include "include/strlib.h"
#include "include/gsym.hxx"
#include "include/expr.h"
#include "include/reduce.h"
#include "include/cedsubs.h"
#include "include/ltx2_debug.h"
#include "include/edsym.h"
#include "include/gen.h"
#include "include/gdmp_lib.h"

#define CONFORMANT_FIELD -4  // Conformant field of a struct.  
                             // Using -4 so aligning won't change value.

PRIVATE void count_dims(DIM_LIST *dim, INT& ndims, INT& n_conf_dims);

extern int parse_error_num;  // Defined in subs.cxx


/*-h- PRIVATE StructNum sym_to_struct_num(SYMBOL *sym)
 *
 *    SYMBOL *sym - symbol of base_typ ST_STRUCT
 *
 *    Returns StructNum.
 */

PRIVATE StructNum sym_to_struct_num(SYMBOL *sym)
{
    if (!sym || 
        !sym->gsym || 
        !sym->gsym->get_sym())
        {
        return STRUCT_NO_NUM;
        }

    TEXT *name = sym->gsym->get_sym()->name;
    if (!name)
        return STRUCT_NO_NUM;

    if ((strcasecmp(name, "float_test") == 0) ||
        (strcasecmp(name, "floattest") == 0))
        return STRUCT_PARAM_TEST_FLOAT;
    else if ((strcasecmp(name, "integer_test") == 0) ||
             (strcasecmp(name, "integertest") == 0))
        return STRUCT_PARAM_TEST_INT;
    else if ((strcasecmp(name, "boolean_test") == 0) ||
             (strcasecmp(name, "booleantest") == 0))
        return STRUCT_FUNC_TEST;
    else 
        return STRUCT_NO_NUM;
}

/*-h-   BOOL valid_position_for_modifier(STMT *s)
 *
 *      STMT  *s - statement to check
 *
 *      enVision modifiers can only appear in test method args or struct fields.
 */

PRIVATE BOOL valid_position_for_modifier(STMT *s)
{
    // For predeclared_syms (see init_sym() in "symbol.cxx")
    if (!cur_mod)
        return YES;
    
    // Allow modifiers for return types of methods and auxiliary routines 
    // in test method modules
    if (cur_mod->tmethod_sym && s && s->s_type == K_FUNCTION)
        return YES;

    // Allow modifiers in test method args and struct fields
    while (s)
        {
        if (s->s_type == BEGIN_TMETHOD_ARGS || s->s_type == BEGIN_STRUCT)
            return YES;
        s = s->scope;
        }
    return NO;
}

/*-h-   BASE_TYP dt_map (tok)
 *
 *      LEX_VAL     tok       - the lexical value of the type keyword
 *
 *      Map token into data type bits
 */

PRIVATE BASE_TYP dt_map(LEX_VAL tok)
    {
    BASE_TYP ret;
    
    switch (tok)
        {
    case K_WORD:
        ret = ST_WORD;  
        break;
    case K_INTEGER:
        ret = ST_INTEGER;  
        break;        
    case K_SHORT:
        ret = ST_SHORT;
        break;
    case K_UNSIGNED:
        ret = ST_UNSIGNED;  
        break;
    case K_FLOAT:
        ret = ST_FLOAT;  
        break;
    case K_DOUBLE:
        ret = ST_DOUBLE;  
        break;
    case K_STRING:
        ret = ST_STRING;  
        break;
    case K_BOOLEAN: 
        ret = ST_BOOLEAN; 
        break;
    case K_SET: 
        ret = ST_SET; 
        break;
    case K_LIST: 
        ret = ST_LIST; 
        break;
    case K_GROUP: 
        ret = ST_GROUP; 
        break;
    case I_PIN:
        ret = ST_PIN;  
        break;
    case I_PIN_GROUP:
        ret = ST_PIN_GROUP;  
        break;
    default:
        p_error_str (BAD_DATA_TYPE, cur_lex_txt(tok));
    }
    return (ret);
    }

/*-h-   LWORD get_size (typ)
 *
 *      BASE_TYP        typ     - the base type of the variable
 *
 *      Returns the size (in bytes) indicated by the type 
 */

LWORD get_size(BASE_TYP typ)
    {

    switch (simple_type(typ))  
      {
      case ST_BOOLEAN: 
      case ST_SHORT:
      case ST_WORD:
      case ST_PIN:
      case ST_PIN_GROUP:
      case ST_TMID:
        return(2);

      case ST_INTEGER:
      case ST_UNSIGNED:
      case ST_ENUM:
      case ST_OBJECT:
      case ST_FLOAT:
        return(4);

      case ST_DOUBLE:
        return(8);

      case ST_STRING:
        panic("STRING type in get_size.");
        return(0);

      case ST_SET: 
        panic ("SET type in get_size."); 
        return (0); 

      case ST_LIST: 
        panic ("List type in get_size."); 
        return (0);

      case ST_PIN_LIST: 
        panic ("Pin list type in get_size."); 
        return (0);

      case ST_GROUP: 
        panic ("Group type in get_size."); 
        return (0);

      default: 
        panic("Unknown type in get_size.");
        return(0);
      }
    }

/*-h-   SYMCLASS ts_map(t, scope) 
 * 
 *      LEX_VAL     t       - lexical type of the storage class 
 *      LEX_VAL     scope   - lexical type of the scope
 * 
 *      returns the symbol class value that corresponds to the 
 *      lexical storage class 
 */ 
 
PRIVATE SYMCLASS ts_map(LEX_VAL t, LEX_VAL scope) 
    { 
    switch (t)  
        {                
        case BEGIN_CONST:
        case K_CONST:   
            return SC_CONST; 

        case BEGIN_GLOBAL:
        case K_GLOBAL:  
            return SC_GLOBAL; 

        case BEGIN_LOCAL:
        case K_LOCAL:   
            return SC_LOCAL; 

        case BEGIN_STATIC:
        case K_STATIC:  
        case BEGIN_MODE:
        case K_MODE:    
            return SC_STATIC;

        case BEGIN_CLASS:  
            return SC_CLASS;

        case BEGIN_ENUM:  
            return SC_ENUM;

        case BEGIN_STRUCT: 
            return SC_STRUCT;

        case K_IN:      
            if (scope == BEGIN_TMETHOD_ARGS)
                return SC_TMETHOD_PARM; 
            else
                return SC_PARM; 

        case K_OUT:
        case K_IN_OUT:
            if (scope == BEGIN_TMETHOD_ARGS)
                return SC_TMETHOD_REFPARM; 
            else
                return SC_REFPARM; 

        case CONST_STRUCT_FIELD:
            return SC_STRUCT;

        default: 
            panic("unknown type in ts_map: type = %d", t); 
        }

    return (SC_CONST);  // eliminate SUN compiler warning           
    }


/*-h-   STMT *p_decl (s, clev, ty)
 *
 *      STMT        *s      - statement to be filled
 *      LEX_VAL     clev    - the type of the enclosing statement level
 *      LEX_VAL     ty      - lexical type of the declaration
 *
 *      Parse a declaration statement. 
 *
 * NOTE:                                     
 *      JTM     20-JUN-88       Do not call merge_dims when second dimension is NULL
 *      JTM     15-JUN-88       Added multiple declarations on a line
 *      JTM     08-JUN-88       If a declaration is a VARIABLE_DECLARATION (i.e. without a storage
 *                              class), use the storage class of the surrounding block from clev
 */

STMT *p_decl (STMT *s, LEX_VAL clev, LEX_VAL ty)
    {
    TDEF      typ;   
    LCOUNT    bsize; 
    BASE_TYP  base_typ;   
    DECL_VAL  *decl; 
    DECL_LIST *id_decl;
    DIM_LIST  *dim;  
    COUNT     pos;   
    BOOL      check_size;   
    BOOL      is_array_of, struct_field, tmethod_arg;   
    BOOL      q_safe_arg;
    SYMBOL    *type_sym;
    LCOUNT    tmp_size;
    LEX_VAL   t;
    TEXT      buf[MAX_TC_NAME_LEN + 2];

    s->s_type = ty; 
    decl = &(s->typ.decl);

    struct_field = (s->scope && s->scope->s_type == BEGIN_STRUCT);
    tmethod_arg = (s->scope && s->scope->s_type == BEGIN_TMETHOD_ARGS);
    q_safe_arg = in_q_safe_scope(s); 

    if (tmethod_arg && ty == VARIABLE_DECLARATION)
        p_error_pos(TMETHOD_ARG_BAD_SC, curval.pos);

    if (ty == VARIABLE_DECLARATION)
        ty = clev;

    // Determine the type of the declaration
    pos = next_pos();
    memset(&typ, 0, sizeof(TDEF));
    decl->env_type_modifier = NULL;
    check_size = (ty != K_IN_OUT && ty != K_OUT);  /* No size check for reference parms */
    tmp_size = parse_typ(&typ, s, &decl->env_type_modifier, &bsize, check_size, 
                         &type_sym);
    decl->size = lwalign(tmp_size); // Round up to lword size for alignment
    decl->bsize = (COUNT)bsize;
    decl->typ = typ;
    decl->s_class = ty;
    is_array_of = is_array_of_type(typ.base_typ);
    base_typ = typ.base_typ;

    if (struct_field && ty == CONST_STRUCT_FIELD)
        decl->typ.base_typ |= ST_CONST;

    if (is_string_type(typ.base_typ) && decl->env_type_modifier)
        decl->typ.base_typ |= ST_CONST;

    // Currently, do not allow sets to be fields in structs 
    if (struct_field && !(base_typ & (ST_ALL & ~ST_SET)))
        p_error_pos(STRUCT_FIELD_BAD_TYPE, pos);

    // Do not allow multisite declarations in queue_safe procs
    if (q_safe_arg  && is_multisite_type(base_typ))
        p_error_pos(GEN_ERR_IN_Q_SAFE, pos, "Multisite arguments");

    // If enum or struct, check it and set decl->gsym
    if (is_enum_type(base_typ))
        {
        if (!(type_sym->flags & ST_DEFINED))
            p_error(UNDEF_MUST_BE, type_sym->name, "enum");
        if (type_sym->sym_class != SC_ENUM_NAME)
            p_error(BAD_DATA_TYPE, type_sym->name);
        decl->gsym = type_sym->gsym;
        }
    else if (is_struct_type(base_typ))
        {
        if (!(type_sym->flags & ST_DEFINED))
            p_error(UNDEF_MUST_BE, type_sym->name, "struct");
        if (type_sym->sym_class != SC_STRUCT)
            p_error(BAD_DATA_TYPE, type_sym->name);
        decl->gsym = type_sym->gsym;

        // Conformant struct parameters only implemented for in_out and out
        // For test structs, we want them to only be in_out
        if (is_conformant_struct(type_sym) && ty != K_IN_OUT)
            p_error_pos(TEST_STRUCT_MUST_BE_IN_OUT, pos);
        }

    // Is storage class correct for pin variables?
    if ((base_typ & ST_PIN_TYPE) &&
        (ty == K_MODE || ty == K_CONST || ty == BEGIN_MODE || ty == BEGIN_CONST))
        p_error_pos (BAD_PIN_SC, pos);

    // Is storage class correct for object variables?
    if (is_object_type(base_typ) &&
        (ty == K_MODE || ty == K_CONST || ty == BEGIN_MODE || ty == BEGIN_CONST))
        p_error_pos (BAD_OBJECT_SC, pos);

    // Only parameters can be "array of"
    if (ty != K_IN && ty != K_OUT && ty != K_IN_OUT && is_array_of)
        p_error_pos (ARRAY_OF_ONLY_FOR_ARGS, pos);

    // Conformant fields must be within a struct.
    // For example, prevents "in string[?]: str" and "out word list[?]: lst".
    if (decl->size == CONFORMANT_FIELD && !struct_field)
        {
        if (ty == K_IN_OUT || ty == K_OUT)
            p_error(SIZE_ILLEGAL); 
        else
            p_error(POSITIVE_SIZE_REQUIRED, d_find_simple_type(base_typ));
        }

  /*get the variable name and fill up decl*/ 
    id_decl = NULL;
    need (O_COLON);                                            
    do
        {
        if (id_decl)  // 2nd or later id
            {
            if (tmethod_arg)
                p_error_pos(TMETHOD_ARG_ONE_PER_LINE, curval.pos);
            id_decl->next = (DECL_LIST *) calloc(1, sizeof(DECL_LIST));
            id_decl = id_decl->next;
            }
        else         // 1st id
            id_decl = decl->identifiers = (DECL_LIST *) calloc(1, sizeof(DECL_LIST)); 

        id_decl->next = NULL;
        id_decl->typ = decl->typ;

        t = get_tok();
        if (t == L_IDENT)
            {
            id_decl->ident = strmake(curval.vals.id);
            id_decl->pos = curval.pos;
            }
        else if (t == O_EXCL_POINT && (s->flags & STMT_INTERNAL))  // Internal declarations can start with "!"
            {
            need(L_IDENT);                        
            sprintf(buf, "!%s", curval.vals.id);
            id_decl->ident = strmake(buf);
            id_decl->pos = curval.pos;
            }
        else 
            {
            back_tok(t);
            need(L_IDENT);                        
            }

        // Get array dimensions (if any) that are declared with the identifier
        pos = next_pos();
        dim = id_decl->typ.dim = parse_dims(typ, bsize);

        // Only parameters can be conformant arrays
        if (ty != K_IN && ty != K_OUT && ty != K_IN_OUT && is_conf_arr(dim)) 
            p_error_pos(CONF_PARAMS_ONLY, pos);

        // Structures cannot be declared as "normal" arrays
        if (is_struct_type(decl->typ.base_typ) && dim)
            p_error_pos(TEST_STRUCT_NO_ARRAY_BRACKET, pos); 

        // Do not allow non-conformant input arrays in queue_safe procs
        if (q_safe_arg  && ty == K_IN && dim && !(is_conf_arr(dim)))
            p_error_pos(CONF_REQ_IN_Q_SAFE, pos);

        if (decl->typ.dim)           
            {
            if (id_decl->typ.dim)
                {
                if (is_array_of)
                    dim = id_decl->typ.dim = merge_dims(decl->typ.dim, id_decl->typ.dim);
                else
                    dim = id_decl->typ.dim = merge_dims(id_decl->typ.dim, decl->typ.dim);
                }
            else
                dim = id_decl->typ.dim = decl->typ.dim;
            }

        if (dim)                                          
            id_decl->size = dim->hi * dim->size;

        // To calculate "normal" array dimensions:
        // subtract off dimensions that deal with "array of" and "multisite".
        INT ndims, n_conf_dims;
        count_dims(dim, ndims, n_conf_dims);
        if (is_array_of)
            {
            ndims--;
            n_conf_dims--;
            }
        if (is_multisite_type(base_typ))
            ndims--;

        // The following are invalid for all arguments (2004-10-26 jhj, spr 91445)
        // - an "array of" a "normal" array that's not an integer, lword, float, or double
        // - integer enum arrays (excluding "array of" and multisite)
        // - string object arrays (excluding "array of" and multisite)
        base_typ = simple_type(base_typ);
        if (is_array_of && (ndims > 0) && ((base_typ & (ST_REAL|ST_LONG)) == 0))
            p_error_pos(ARRAY_OF_BAD_ARRAY_TYPE, id_decl->pos, d_find_simple_type(base_typ));
        if ((ndims > 0) && decl->env_type_modifier)
            {
            if (base_typ & ST_INTEGER)
                p_error_pos(BAD_ARRAY_TYPE, id_decl->pos, "integer enumeration");
            if (base_typ & ST_STRING)
                p_error_pos(BAD_ARRAY_TYPE, id_decl->pos, "string object");
            }

        // The following are invalid for test method arguments (2004-10-26 jhj, spr 91445)
        // - boolean arrays (excluding "array of" and multisite)
        // - short & word arrays (excluding "array of" and multisite)
        // - string arrays (excluding "array of" and multisite)
        // - pin, pin list, & pingroup arrays (excluding "array of" and multisite)
        // - sets, word lists, & groups
        // - output conformant arrays
        if (tmethod_arg)
            { 
            if ((ndims > 0) && (base_typ & (ST_BOOLEAN | ST_SHORT | ST_WORD | ST_STRING | ST_PIN | ST_PIN_LIST | ST_PIN_GROUP)))
                p_error_pos(TMETHOD_BAD_ARRAY_TYPE, id_decl->pos, d_find_simple_type(base_typ));
            if (base_typ & (ST_LIST | ST_SET | ST_GROUP))
                p_error_pos(TMETHOD_BAD_TYPE, id_decl->pos, d_find_simple_type(base_typ));
            if (ty == K_OUT && n_conf_dims > 0)
                p_error_pos(TMETHOD_ARG_NO_OUT_CONF_ARRAY, id_decl->pos);
            }

        // Parse initializer (if any)
        LWORD parse_flags = 0;
        if (is_array_of)
            parse_flags |= PARSE_ARRAY_OF;
        if (tmethod_arg)
            parse_flags |= PARSE_TMETHOD_ARG;
        parse_init(parse_flags, decl, id_decl);

        // Check reference parms: Non-arrays of sets, strings, and lists cannot have a size
        if (ty == K_IN_OUT || ty == K_OUT)
            { 
            if ((typ.base_typ & (ST_SET | ST_LIST_TYPE | ST_STRING)) && bsize && !dim) 
                p_error_pos (SIZE_ILLEGAL, pos); 
            else if (bsize <= 0 && dim) 
                p_error_pos(POSITIVE_SIZE_REQUIRED, pos, d_find_simple_type(typ.base_typ));
            } 
        }
    while (found(O_COMMA));

    return (s);
    }                 


/*-h-   DIM_LIST *merge_dims(d1, d2)
 *
 *      DIM_LIST  *d1;
 *      DIM_LIST  *d2;
 *                      
 *      merge_dims takes a declaration of the form:
 *         global array[10] of integer : x[10], y 
 *      and corrects the dimensions of each id as it is declared.
 */

DIM_LIST *merge_dims(DIM_LIST *d1, DIM_LIST *d2)
    {
    DIM_LIST *return_val;
    DIM_LIST *new_dim;
          
    if (!d1)
        return(d2);
                                       
    return_val = merge_dims (d1->next, d2);
    
    new_dim = (DIM_LIST *) calloc(1, sizeof(DIM_LIST));
    new_dim->hi = d1->hi;
    new_dim->size = return_val->size * return_val->hi;
    new_dim->next = return_val;
    return( new_dim );
    }


/*-h-   VOID parse_init(parse_flags, decl, id_decl)
 *                            
 *      LWORD     parse_flags - Flags are: PARSE_ARRAY_OF,
 *                              PARSE_SERVICE_ARG, PARSE_TMETHOD_ARG
 *      DECL_VAL  *decl       - line declaration info
 *      DECL_LIST *id_decl    - declaration info for this id
 * 
 *      Parse_init parses the initializer (if any) for the specified 
 *      declaration and fills in the appropriate information. 
 */

VOID parse_init(LWORD parse_flags, DECL_VAL *decl, DECL_LIST *id_decl)
    {
    LEX_VAL t;
    TDEF    typ;
    WORD    sc;
    WORD    pos;
    E_TERM  *init;
    VAL     val;

    sc = decl->s_class;

  /*assume no initializer*/ 
    id_decl->init = NO;

  /*check for no initializer*/ 
    t = get_tok();
    if (t == L_EOL || t == O_COMMA || 
        ((parse_flags & PARSE_SERVICE_ARG) && t == O_RPAREN))
        { 
        back_tok(t); 
        return; 
        }    
    else
        back_tok(t);

  /*get the initializing value*/ 
    need (ASSIGNMENT_OP);

    // Check for various default and init errors
    if (sc == K_OUT)
        p_error (CANT_DEFAULT_OUTS);

    parse_error_num = (sc == K_IN || sc == K_IN_OUT);

    if ((sc == K_IN || sc == K_IN_OUT) &&
        (is_list_type(id_decl->typ.base_typ) || is_set_type(id_decl->typ.base_typ)))
        p_error (CANT_DEFAULT_LISTS_OR_SETS);

    if (id_decl->typ.base_typ & ST_PIN_TYPE)
        p_error (CANT_INIT_PINS);

    if (is_object_type(id_decl->typ.base_typ))
        p_error (CANT_INIT_OBJECTS);

    if (is_struct_type(id_decl->typ.base_typ)) 
        p_error (CANT_INIT_TEST_STRUCTS);

    if (id_decl->typ.dim && !(parse_flags & PARSE_ARRAY_OF))
        p_error (CANT_INIT_ARRAYS);

    // Get init expression
    pos = next_pos();
    if (parse_flags & PARSE_TMETHOD_ARG)
        {
        if (parse_flags & PARSE_ARRAY_OF)  // Initializer must be non-array of correct base_typ
            {
            typ.base_typ = id_decl->typ.base_typ;
            typ.dim = NULL;
            init = get_expr(typ, DEFAULT_TC | ENVISION_INIT_EXPR); 
            }
        else
            {
            init = get_expr(id_decl->typ, DEFAULT_TC | ENVISION_INIT_EXPR); 
            }
        }
    else
        init = get_expr(id_decl->typ, DEFAULT_TC); 

    if (!const_typ (init->e_type)) 
        p_error_pos (BAD_CONST, pos);
    val = init->value;

  /*size the initializers correctly*/ 
    if (id_decl->typ.base_typ & ST_SET) 
        size_set ( (LTX2_SET *)( &(val.vals.set) ), decl->bsize); 
    else if (id_decl->typ.base_typ & ST_LIST_TYPE)
        truncate_list (&val.vals.list, decl->bsize); 
    else if (id_decl->typ.base_typ & ST_STRING) 
        {
        truncate_str (&val.vals.str, decl->bsize);
        //BOBG: Following causes problems for "led -batch sys_diag/ck_skeleton.tp"
        //      (shortened to ~/bug.tp):
        //val.vals.str.sptr[decl->bsize] = '\0';   // Needed for Cadence test methods
        }

  /*fill in the declaration information*/ 
    id_decl->init = YES; 
    id_decl->init_typ = init->typ.base_typ;
    id_decl->init_val = val;
    }


PRIVATE TEXT *get_env_type_modifier()
    {
    LEX_VAL t; 
 
    t = get_tok();
    if (t == L_IDENT)
        {
        if (strcasecmp("multisite", curval.vals.id) == 0)
            p_error_pos(MULTISITE_WRONG_POSITION, curval.pos, curval.vals.id);
        if (!valid_position_for_modifier(cur_stmt))
            p_error_pos(MODIFIER_WRONG_LOCATION, curval.pos);
        return strdup(curval.vals.id);
        }
    else
        {
        back_tok(t);
        return NULL;
        }
    }


PRIVATE TEXT *get_env_float_modifier()
    {
    TEXT    str[MAX_TC_NAME_LEN+2];  // Need space for '%' and '\0'
    LEX_VAL t; 
 
    t = get_tok();
    if (t == L_IDENT)
        {
        back_tok(t);
        return get_env_type_modifier();
        }
    else if (t == O_PERCENT)
        {
        if (!valid_position_for_modifier(cur_stmt))
            p_error_pos(MODIFIER_WRONG_LOCATION, curval.pos);
        str[0] = '%';
        str[1] = '\0';
        if (next_char_is_letter())
            {
            get_tok();
            strncpy(&str[1], curval.vals.id, MAX_TC_NAME_LEN);
            str[MAX_TC_NAME_LEN + 1] = '\0';
            }
        return strdup(str);
        }
    else
        {
        back_tok(t);
        return NULL;
        }
    }


/*-h-   LCOUNT parse_typ (typ, s, env_type_modifier, bsize, check_size, type_sym) 
 * 
 *      TDEF    *typ         - type definition 
 *      STMT    *s           - statement being parsed
 *      TEXT    **env_type_modifier - enVision type modifier, such as
 *                                    "tm_rslt" in "integer tm_rslt" and
 *                                    "levels" in "string levels" 
 *      LCOUNT  *bsize       - the declared size of the type (ret)
 *                             in bits for sets, bytes for everything else
 *      BOOL    check_size   - If YES, then print error message if string, set, 
 *                             or list size is negative.
 *                             Is NO when an in or in_out is being parsed.
 *                             In this case: p_decl(), the caller, will later 
 *                             generate either the SIZE_ILLEGAL or 
 *                             POSITIVE_SIZE_REQUIRED error message.
 *      SYMBOL  **type_sym -   For enums and structs only: symbol for enum or struct.
 * 
 *      Parses a type declaration that starts with the next 
 *      token.  Sets typ to the appropriate type and returns 
 *      the TOTAL size (word aligned bytes) of the object.    
 * NOTE:            
 *      02/22/89    JTM     Changed to disallow non-positive dimensions
 *      JTM     29-Nov-88   Call get_expression for set, list and string sizing constants
 *      JTM     20-JUN-88   Call cast_expression with the expression used in the array definition
 *      JTM     24-MAY-88   Fixed parse_typ to accept constant expressions as array bound descriptors
 *                          of the same variety as p_const for constant declarations
 */ 
 
LCOUNT parse_typ (TDEF *typ, STMT *s, TEXT **env_type_modifier, LCOUNT *bsize, 
                  BOOL check_size, SYMBOL **type_sym)
    { 
    LEX_VAL     t, special_id; 
    LCOUNT      size;
    DIM_LIST    *dims, *t_dim;
    COUNT       pos;             
    COUNT       epos;
    E_TERM      *term;
    char        *str;
    BASE_TYP    dt_type;
    ev_type     object_type;
 
    *bsize = 0;
    *type_sym = NULL;

    epos = next_pos();
    t = get_tok(); 

    switch (t) 
        {
        case K_ARRAY:
            dims = (DIM_LIST *)NULL;
            t = get_tok();
            if (t == K_OF)
                {
                if (is_multisite_type(typ->base_typ))
                    p_error_pos(GENERIC, epos, "'array of' must come before 'multisite'");
                t_dim = (DIM_LIST *) calloc(1, sizeof(DIM_LIST)); 
                t_dim->hi = ANY_HI;  // "array of" adds a conformant dim
                t_dim->next = dims;  // in front of other dims
                dims = t_dim;
                typ->base_typ |= ST_ARRAY_OF;
                }
            else if (t == O_LBRACK)
                {
                do {           
                    epos = next_pos();
                    t_dim = (DIM_LIST *) calloc (1, sizeof(DIM_LIST)); 
                    if (found (CONF_ARR_OP)) 
                        t_dim->hi = ANY_HI; 
                    else /* should be constant expression */ 
                        {
                        term = cast_expression(integer_typ, get_expr(int_typ, DEFAULT_TC),
                                               CAST_NUMERIC);
                        if (term->e_type != L_ICON)
                            p_error_pos(BAD_CONST, epos);
                        if (term->value.vals.val < 1)
                            p_error_pos(BAD_ARRAY_SIZE, epos);
                        t_dim->hi = term->value.vals.val;
                        }
                    t_dim->next = dims; 
                    dims = t_dim;
                    } 
                while ((t = get_tok()) == O_COMMA)
                    ;
                back_tok (t); 
                need (O_RBRACK);            
                need (K_OF); 
                }
            else  // Output need(O_LBRACK) error
                {
                back_tok(t); 
                need(O_LBRACK);                                                        
                }

            size = parse_typ (typ, s, env_type_modifier, bsize, check_size, type_sym);
            while (dims)  
                { 
                t_dim = dims; 
                dims = dims->next; 
                t_dim->size = size; 
                size = size * t_dim->hi;
                t_dim->next = typ->dim; 
                typ->dim = t_dim;            
                }
            if ((typ->base_typ & ST_ARRAY_OF) == 0)
                size = lwalign(size);
            break;

        case K_STRING:
            typ->base_typ |= ST_STRING;
            if (found (O_LBRACK))
                {
                epos = next_pos();
                if ((t = get_tok()) == O_QUESTION)
                    {
                    need(O_RBRACK);
                    str = get_env_type_modifier();  // Handles "string[?] bin"
                    if (str)  
                        {
                        if (is_multisite_type(typ->base_typ))
                            p_error_pos(OBJECTS_CANT_BE_MULTISITE, curval.pos);
                        object_type = string_to_object_type(str);
                        if (object_type == EV_NOTHING)
                            p_error_pos(INVALID_TMETHOD_ARG_OBJECT, curval.pos, str);
                        *env_type_modifier = str;
                        }
                    return CONFORMANT_FIELD;
                    }
                else
                    back_tok(t);
                term = cast_expression(integer_typ, get_expr(int_typ, DEFAULT_TC),
                                       CAST_NUMERIC);
                if (term->e_type != L_ICON)
                    p_error_pos(BAD_CONST, epos);
                *bsize = (term->value.vals.val > 255 ? 255 : term->value.vals.val);
                /* SPR 95369 - size must always be at least word aligned */
                size = walign(*bsize + 2); // Add 2 for len 
                if ((typ->base_typ & ST_ARRAY_OF) == 0)
                    size = lwalign(size);
                need (O_RBRACK); 
                }
            else /* no size specified */ 
                size = *bsize = 0;

            if (*bsize <= 0 && check_size)
                p_error_pos(POSITIVE_SIZE_REQUIRED, epos, d_find_simple_type(typ->base_typ));

            str = get_env_type_modifier();  // Handles "string[5] bin" and "string bin"
            if (str)  
                {
                if (is_multisite_type(typ->base_typ))
                    p_error_pos(OBJECTS_CANT_BE_MULTISITE, curval.pos);
                object_type = string_to_object_type(str);
                if (object_type == EV_NOTHING)
                    p_error_pos(INVALID_TMETHOD_ARG_OBJECT, curval.pos, str);
                *env_type_modifier = str;
                }
            break;

        case K_SET:
            typ->base_typ |= ST_SET; 
            if (found (O_LBRACK))
                {
                epos = next_pos();
                term = cast_expression(integer_typ, get_expr(int_typ, DEFAULT_TC), CAST_NUMERIC);
                if (term->e_type != L_ICON)
                    p_error_pos(BAD_CONST, epos);
                if (term->value.vals.val > MAX_SET_LEN)  /* Limit set sizes to MAX_SET_LEN  */
                    term->value.vals.val = MAX_SET_LEN;
                *bsize = term->value.vals.val;
                size = (*bsize + 7) / 8;
                if ((typ->base_typ & ST_ARRAY_OF) == 0)
                    size = lwalign(size);
                need (O_RBRACK); 
                } 
            else /* no size specified */ 
                size = *bsize = 0; 

            if (*bsize <= 0 && check_size)
                p_error_pos(POSITIVE_SIZE_REQUIRED, epos, d_find_simple_type(typ->base_typ));
            break; 
 
        case K_LIST:
            p_error (NO_LIST_TYPE);
            break; 
 
        case K_GROUP: 
            p_error (NO_GROUP_TYPE);         
            break;

        case L_IDENT:
            // Acceptable identifiers are: 
            //     "multisite" - a multisite variable. Or-in ST_MULTISITE 
            //         to base_typ and recursively call parse_typ() to 
            //         finish the parsing.
            //     "pin" - a variable of type pin.  Change LEX_VAL 't' 
            //         to I_PIN so it can be handled like other type keywords.
            //     "pingroup" - a variable of type pingroup.  Change LEX_VAL 't' 
            //         to I_PIN_GROUP so it can be handled like other type keywords.
            //     "<object_type_name> object" - a variable of type object.  Use
            //         <object_type_name> to look up ev_type and set typ.object_type.
            //     "<struct_name>" - look up structure with name <struct_name>.
            //         If none, then call a p_error function.
            //     "enum <enum_var>" - look up enum with name <enum_name>.
            //         If none, then call a p_error function.
            special_id = special_id_tok(curval.vals.id);
            switch (special_id)
                {
                case I_MULTISITE:
                    if (is_multisite_type(typ->base_typ))
                        p_error_pos(MULTIPLE_MULTISITES, next_pos());
                    typ->base_typ |= ST_MULTISITE;
                    return parse_typ(typ, s, env_type_modifier, bsize, check_size, type_sym);

                case I_PIN_GROUP:
                case I_PIN:
                    if (is_multisite_type(typ->base_typ))
                        p_error_pos(PINS_CANT_BE_MULTISITE, curval.pos);
                    t = special_id;        // Finish processing in case below
                    break;                 // to handle a possible "pin list"

                case I_ENUM:
                    need(L_IDENT); 
                    *type_sym = lookup(curval.vals.id);
                    if ((*type_sym)->sym_class != SC_ENUM_NAME)
                        p_error_str(BAD_DATA_TYPE, cur_lex_txt(t));
                    typ->base_typ = ST_ENUM;
                    typ->gsym = (*type_sym)->gsym;
                    size = *bsize = get_size(ST_INTEGER);
                    return(size);

                default: 
                    // First handle "<object_type_name> object"
                    if (next_token_is_identifier("object"))
                        {
                        object_type = string_to_object_type(curval.vals.id);
                        if (object_type == EV_NOTHING)
                            p_error_str(BAD_OBJECT_NAME, curval.vals.id);
                        else if (object_type == EV_RUNTIME && !(s->flags & STMT_INTERNAL))
                            p_error(GENERIC, "User-defined runtime objects are not allowed: Use system-defined static variable 'runtime'");
                        typ->base_typ |= ST_OBJECT;
                        typ->object_type = object_type;
                        get_tok();  // By if-condition, get_tok gets "object"
                        size = *bsize = get_size(ST_OBJECT);
                        return(size);
                        }

                    *type_sym = lookup(curval.vals.id);
                    if ((*type_sym)->sym_class != SC_STRUCT)
                        p_error_str(BAD_DATA_TYPE, cur_lex_txt(t));
                    if ((typ->base_typ & ST_MULTISITE) &&
                        (s->scope && s->scope->s_type == BEGIN_TMETHOD_ARGS))
                        {                                   // Test method args cannot be
                        p_error(TEST_STRUCT_NO_MULTISITE);  // multisite test value structs 
                        }                                       
                    typ->base_typ |= ST_STRUCT;
                    typ->gsym = (*type_sym)->gsym;
                    size = *bsize = (*type_sym)->gsym->get_size();
                    str = get_env_float_modifier();   // Handles "float_test V"
                    if (str && strcmp("float_test", (*type_sym)->name) != 0)
                        p_error_pos(MODIFIER_WRONG_TYPE, curval.pos);
                    *env_type_modifier = str;
                    if ((typ->base_typ & ST_ARRAY_OF) == 0)
                        size = lwalign(size);
                    return(size);
                }

        case K_BOOLEAN: 
        case K_INTEGER: 
        case K_WORD: 
        case K_UNSIGNED: 
        case K_FLOAT: 
        case K_DOUBLE:             
        case K_SHORT:
            pos = curval.pos;
            if (found (K_LIST)) 
                { 
                if (t == K_WORD)                // WORD list...
                    typ->base_typ |= ST_LIST; 
                else if (t == I_PIN)            // Pin list...
                    typ->base_typ |= ST_PIN_LIST; 
                else                            // Wrong list...
                    p_error_pos (BAD_LIST_TYPE, pos, lex_txt(t));

                // Look for '[' to indicate list size...
                if (found (O_LBRACK))
                    {
                    epos = next_pos();
                    if ((t = get_tok()) == O_QUESTION)
                        {
                        need(O_RBRACK);
                        return CONFORMANT_FIELD;
                        }
                    else
                        back_tok(t);
                 
                    term = cast_expression(integer_typ, get_expr(int_typ, DEFAULT_TC),
                                           CAST_NUMERIC);
                    if (term->e_type != L_ICON)
                        p_error_pos(BAD_CONST, epos);

                    /* Limit list variables to MAX_LIST_LEN for SPR 7590 */
                    if (term->value.vals.val > MAX_LIST_LEN)
                        {
                        TEXT tbuf[64];
                        sprintf (tbuf, "Lists must be shorter than %d elements", 
                                 MAX_LIST_LEN);
                        p_error_pos(GENERIC, epos, tbuf);
                        }
                    
                    *bsize = term->value.vals.val;
                    size = (*bsize * 2) + 2;  /* List needs 2 bytes for current size */

                    if ((typ->base_typ & ST_ARRAY_OF) == 0)
                        size = lwalign(size);
                    
                    need (O_RBRACK); 
                    } 
                else /* no size specified */ 
                    size = *bsize = 0; 

                if (*bsize <= 0 && check_size)
                    p_error_pos(POSITIVE_SIZE_REQUIRED, epos, d_find_simple_type(typ->base_typ));
                } 
            else if (found (K_GROUP)) 
                { 
                if (t != K_INTEGER) 
                    p_error_pos (BAD_GROUP_TYPE, pos, lex_txt(t)); 
                typ->base_typ |= ST_GROUP; 
                size = *bsize = 4;  /* irrelevent as long as not 0 */
                }
            else /* simple variable */
                {
                dt_type = dt_map(t);
                size = *bsize = get_size(dt_type);

                /* Only lwalign if its not array of <type> */
                if ((typ->base_typ & ST_ARRAY_OF) == 0)
                    size = lwalign(*bsize);

                typ->base_typ |= dt_type;

                // Handle declarations with enVision modifiers,
                // such as: "float V", "double mA", and "integer tm_rlst"
                if (t == K_FLOAT || t == K_DOUBLE)
                    str = get_env_float_modifier();  
                else
                    str = get_env_type_modifier();  
                if (!str)
                    break;
                if (t == K_FLOAT || t == K_DOUBLE || t == K_INTEGER)
                    *env_type_modifier = str;
                else 
                    p_error_pos(MODIFIER_WRONG_TYPE, curval.pos);
                }
            break;

        default:
            p_error_str (UNKNOWN_TYPE, cur_lex_txt(t)); 
        }
 
    return (size);
    }

 
/*-h-   DIM_LIST *parse_dims (typ, bsize) 
 * 
 *      TDEF     typ        - type definition 
 *      LCOUNT   bsize      - base size of the type 
 *
 *      Parse dim returns a dim list that describes the dimensions 
 *      (if any) of a declaration.  If the next token is not a 
 *      left bracket, it is assumed that there is no dim list. 
 *      Handles multisite types by putting a dimension with hi of 16
 *      at front of dim list.
 * NOTE:
 *      05/18/90    JHP     allow conformant array declarations
 */ 
 
DIM_LIST *parse_dims (TDEF typ, LCOUNT bsize)
    { 
    DIM_LIST    *dims;
    DIM_LIST    *tdim; 
    DIM_LIST    *d;
    E_TERM      *term;
    COUNT       epos;

    bsize = get_real_size(typ, bsize);

    /* Check for multisite type */
    if (is_multisite_type(typ.base_typ))
        {
        dims = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
        dims->hi = MAX_SITES;
        dims->size = bsize;    // Must set here so "no dimensions declared" return works properly
        dims->next = NULL;
        }
    else
        dims = (DIM_LIST *)NULL; 

    /* Return if no dimensions declared */
    if (!found (O_LBRACK))  
        return (dims);

    /*get all of the dimensions*/
    do {             
        epos = next_pos();
        tdim = (DIM_LIST *) calloc (1, sizeof (DIM_LIST));
        if (found (CONF_ARR_OP)) 
            tdim->hi = ANY_HI; 
        else /* should be constant expression */                        
            {
            term = cast_expression(integer_typ, get_expr(int_typ, DEFAULT_TC), 
                                   CAST_NUMERIC);
            if (term->e_type != L_ICON)
                p_error_pos(BAD_CONST, epos);
            if (term->value.vals.val < 1)
                p_error_pos(BAD_ARRAY_SIZE, epos);
            tdim->hi = term->value.vals.val; 
            }
        tdim->next = dims; 
        dims = tdim; 
        } 
    while (found (O_COMMA)); 
    need (O_RBRACK);

    /*re-order the dimensions and fill in the size field*/ 
    d = (DIM_LIST *)NULL;
    while (dims)
        {
        tdim = dims; 
        dims = dims->next; 
        tdim->size = bsize; 
        bsize *= tdim->hi; 
        tdim->next = d; 
        d = tdim;                
        } 
 
    return (d); 
    }


/*-h-   VOID p_const (s, clev)
 *
 *      STMT        *s      - statement to be filled
 *      LEX_VAL     clev    - the type of the enclosing statement level
 *
 *      Parse a constant declaration statement.  Constant declarations
 *      are only legal on the main level
 * NOTE:     
 *       16-mar-89   NDG  :  added bad_use_decl because of the following declaration
 *                           const x = x  x where x is an imported const
 *      15-mar-89   NDG  :      clear ST_MULTIPLY_RESOLVED flag
 *      15-mar-89   NDG  :      set ST_PRIVATE  flag
 *      JTM     13-JUL-88       Added id_decl = NULL after last constant is defined this causes the error
 *                              correction code to correct the last identifier when a syntax error occurs
 *      JTM     22-JUN-88       Added setjmp to this routine so that identifiers
 *                              can be undeclared if a syntax error occurs
 *******************************************************************************
 *                              WARNING: This code is not portable and NOT      
 *                              guaranteed to work with any C compiler
 *******************************************************************************
 *      JTM     20-JUN-88       Fixed place where identifiers are getting checked for multiple declarations to
 *                              after the entire line is parsxed so that identifiers will not be erroneously
 *                              left defined
 *      JTM     16-JUN-88       must undefine identifiers prior to error position when error is encountered             
 *                              also disallow declaration of ID's declared as constants
 *      JTM     16-JUN-88       Added error_id to multiple declarations on a line
 *      JTM     14-JUN-88       Added multiple declarations on a line to the constant
 *                              declaration syntax
 */                                        

VOID p_const (STMT *s, LEX_VAL clev)
    {
    jmp_buf                 temp_jmp;
    SETJMP_SAFE_TYPE(DECL_VAL*)   decl;
    SETJMP_SAFE_TYPE(DECL_LIST*)  id_decl;
    SETJMP_SAFE_TYPE(DECL_LIST*)  fix_decl;
    SYMBOL                  *sym;    
    COUNT                   epos;    
    LEX_VAL                 t;       
    E_TERM                  *term;   
    COUNT                   status;
    SYM_LIST                *sll;
                                      
    decl = (DECL_VAL *)NULL;
    id_decl = (DECL_LIST *)NULL;    
/*
Set up the jump for errors occuring during the parsing of constants as they are declared
*/
    memcpy (temp_jmp, parse_jmp, sizeof(temp_jmp));
    if ((status = setjmp(parse_jmp)))
        {
/* Clean up the identifiers declared thus far */

        for (fix_decl = decl->identifiers; fix_decl != id_decl ; fix_decl = fix_decl->next)
            {
            fix_decl->sym->active_decl = (STMT *)NULL;
            fix_decl->sym->active_id_decl = (DECL_LIST *)NULL;
            fix_decl->sym->flags &= (~ST_DEFINED);      
            }    
/* And return to parse_line to contine clean up */

/*
Copy the saved jmp_buf back into the global jmp_buf
*/
        memcpy (parse_jmp, temp_jmp, sizeof(parse_jmp));
        longjmp(parse_jmp, status);
        }


    decl = & (s->typ.decl);
    decl->identifiers = NULL;
                    
    if (clev == BEGIN_CONST)
        decl->s_class = clev;
    else
        decl->s_class = K_CONST;
 
  /*get the constant name*/  
    id_decl = NULL;
    do 
        {       

/* Allocate stuff about the first identifier */

        if (id_decl)                                     
            {
            id_decl->next = (DECL_LIST *) calloc(1, sizeof(DECL_LIST));
            id_decl = id_decl->next;
            id_decl->next = NULL;
            }
        else
            {
            decl->identifiers = id_decl = (DECL_LIST *) calloc(1, sizeof(DECL_LIST)); 
            id_decl->next = NULL;
            }

        need (L_IDENT); 
        id_decl->ident = strmake (curval.vals.id);
        id_decl->pos = curval.pos;

  /*get the value of the constant*/
        need (O_GETS); 
        epos = next_pos();
        term = get_expr (no_typ, NO_CHECK);    
        if (!const_typ (term->e_type)) 
            p_error_pos (BAD_CONST, epos);

        id_decl->sym = sym = declare_sym ( id_decl->ident, s );  

/* 
Things declared in a parameter list are not allowed to be constants
*/
        if (sym->flags & ST_DECLARED)
            {
            decl->error_id = id_decl;
            pinfo->proc.not_parms = add_stmt_list(pinfo->proc.not_parms, s); 
            p_error_pos(NOT_PARM, id_decl->pos, id_decl->ident, lex_txt(K_CONST));
            }

/* donot allow the following declaration
 *         const x = x 
 */
        if ( syms_used )
           for (sll = syms_used; sll ; sll = sll->next)  
               if ( sll->sym == sym )   
                  {                                 
                   decl->error_id = id_decl;
                   s->flags |= STMT_USERR;
                   p_error_pos ( BAD_USE_DECL, id_decl->pos, id_decl->ident); 
                  }     
/*
Make sure that the constant was not already defined
*/
        if ((sym->flags & ST_DEFINED) && !(sym->flags & ST_IMPORTED))
            {                                 
            decl->error_id = id_decl;
            s->flags |= STMT_USERR;
            p_error_pos ( MULTIPLY_DEF, id_decl->pos, id_decl->ident); 
            }     


        sym->flags |= ST_DEFINED;
 
  /*fill in the symbol values*/
        sym->sym_class = SC_CONST;
        sym->flags &= ~(ST_MULTIPLY_RESOLVED | ST_EXTERNAL | ST_IMPORTED | ST_RESOLVED | ST_PRIVATE );

        if (s->flags & STMT_PRIVATE)
             sym->flags |= ST_PRIVATE ;

        sym->typ = term->typ; 
        sym->con_typ = term->e_type;
        sym->value = term->value; 
        sym->active_decl = s;
        sym->active_id_decl = id_decl;
        }
    while (found(O_COMMA));                                   
    
    id_decl = (DECL_LIST *)NULL;
/*
Make sure that parse_line does not report an error for this line because symbols will end up erroneously
defined two times
*/

    if ((t = get_tok()) != L_EOL)
        p_error_2str (MISSING_TOK, cur_lex_txt(t), lex_txt(L_EOL));
    else
        back_tok(t);
                 
/*
Copy the saved jmp_buf back into the global jmp_buf
*/
    memcpy (parse_jmp, temp_jmp, sizeof(parse_jmp));
    }


/*-h-  VOID p_enum_entry(STMT *s)
 *
 *     STMT *s  - declaration statement
 *
 *    Parses an enum entry declaration statement.  
 */

VOID p_enum_entry(STMT *s)
    {
    DECL_VAL  *decl;
    DECL_LIST *id_decl;
    SYMBOL    *sym;    

    decl = &(s->typ.decl);
    decl->identifiers = NULL;
                    
    need(L_IDENT); 
    TEXT *name = strdup(curval.vals.id);

    id_decl = decl->identifiers = (DECL_LIST *) calloc(1, sizeof(DECL_LIST)); 
    sym = id_decl->sym = declare_sym(name, s);  
    id_decl->ident = name;
    id_decl->pos = curval.pos;
    id_decl->next = NULL;

    // Get value of enum_entry if specified
    E_TERM *expr = NULL;
    LEX_VAL t = get_tok();
    if (t == O_GETS)
        {
        expr = need_constant_expr(int_typ, DEFAULT_TC);
        }
    else if (t != L_EOL)
        {
        if (name)
            free(name);
        p_error_pos(BAD_ENUM_ENTRY, curval.pos);
        }

    // Is enum_entry already defined?
    if ((sym->flags & ST_DEFINED) && !(sym->flags & ST_IMPORTED))
        {                                 
        decl->error_id = id_decl;
        s->flags |= STMT_USERR;
        p_error_pos (MULTIPLY_DEF, id_decl->pos, id_decl->ident); 
        }     

    s->s_type = ENUM_ENTRY;

    // If not defined, then setup sym
    sym->flags &= ~ST_ENUM_VALUE_SET;
    sym->flags |= ST_DEFINED;
    sym->sym_class = SC_CONST;
    sym->active_decl = s;
    sym->active_id_decl = id_decl;
    sym->typ.base_typ = ST_ENUM;
    sym->con_typ = L_ECON;
    sym->typ.gsym = s->scope->typ.gsym_val.gsym;
    if (expr)
        {
        sym->flags |= ST_ENUM_VALUE_SET;
        sym->value = expr->value; 
        }

    // Add enum_entry to GSYM_ENUM of scope
    s->scope->typ.gsym_val.gsym->add_entry(s);
}


/*-h-   PRIVATE VOID parm_offsets (VOID *parms, LWORD initial_offset)
 * 
 *      VOID  *parms             - list of parameters 
 *      LWORD initial_offset     - initial offset
 * 
 *      Parm_offsets calculates the correct offsets (in bytes) for each  
 *      of the parameters.  It gives up at the first parameter that is 
 *      not defined. 
 * 
 *      Parameters are pushed on the stack from left to right, so 
 *      their offsets (from the frame pointer) grow from right to 
 *      left (because the last parameter to be pushed is closest 
 *      to the frame pointer).  Parm_offsets recursively calls itself
 *      in order to easily calculate the offsets from the end of 
 *      the argument list toward the beginning
 * 
 *      Sets and lists passed by reference must have their maximum 
 *      lengths available in the called procedure.  The length is 
 *      passed as a hidden parameter directly after the actual 
 *      (set or list) parameter.  It can be accessed in the called 
 *      procedure as actual_offset - HIDDEN_LEN_SIZE.  Parm_offsets 
 *      leaves space for these parameters.
 * NOTE:                                  
 *      JHP     18-May-90   Added support for conformant arrays
 *      JTM     17-Nov-88   reduce dependancy on TC frame by using TC header and accessing the sizeof a frame
 *      JTM     14-JUN-88   added a call to changed_sym_offsets when the offset of a parameter changes during a
 *                          modification of procedural parameters.
 */
                       
PRIVATE VOID parm_offsets (VOID *parms, LWORD initial_offset)
    { 
    LCOUNT  old_offset; 
    SYMBOL  *next_sym;

    if (!parms) 
        return;

    /*
     * parm_offsets() is a private function.
     * parms argument can be either a SYM_LIST or STMT_SYM_LIST
     * (symbol_defs.h).
     */
    SYM_LIST *p = (CAST_OK SYM_LIST *)parms;
    old_offset = p->sym->offset;
    if (!p->next)
        { 
        p->sym->offset = sizeof(FRAME) + initial_offset; 
        }
    else /* not last parameter */ 
        { 
        parm_offsets ((VOID *)(p->next), initial_offset); 
        next_sym = p->next->sym;
        if (next_sym->flags & ST_DEFINED)
            {
          /*note that all conformant arrays and structs (even in) are called by reference*/
            p->sym->offset = next_sym->offset +  
                ((is_ref_arg(next_sym->sym_class) || (next_sym->flags & ST_CONF_ARR) ||
                  is_conformant_struct(next_sym)) 
                  ? 4 : lwalign(b_size_sym (next_sym))); // Align to lword
            }
        } 

  /*leave space for the maximum length of sets and lists on the stack*/
    if ((p->sym->typ.base_typ & ST_HIDDEN_LEN) && is_ref_arg(p->sym->sym_class))
        p->sym->offset += HIDDEN_LEN_SIZE;
                                      
  /* For conformant structs and arrays: Leave space for conformant descriptors on stack */
    if (is_conformant_struct(p->sym))
        {
        p->sym->offset += cstruct_array_descriptor_size((GSYM_STRUCT *)p->sym->gsym,
                                                        p->sym->typ.dim);
        }
    else if (p->sym->flags & ST_CONF_ARR) 
        {
        p->sym->offset += conf_descriptor_size(p->sym->typ.dim);
        }

/* 
If the parameter is defined, and the offset has changed, then the code for the statements referencing this symbol
must be re-generated, but that is all.  A call to changed declaration would also do a whole lot of unecessary
checking.
NOTE:
    It is assumed that all parameters on this list are declared by definition.
*/        
    if ((p->sym->flags & ST_DEFINED) && (p->sym->offset != old_offset) && (p->sym->used))
        changed_sym_offset(p->sym);

    if (debug_offsets)
        printf("   %20.20s: flags=%x, offset  %4lx -> %4lx\n", p->sym->name, p->sym->flags, old_offset, p->sym->offset);
    }                                                   


/*-h-   PRIVATE parm_offsets_and_size(VOID *parms, LWORD initial_offset)
 * 
 *      VOID  *parms         - list of parameters 
 *      LWORD initial_offset     - initial offset
 * 
 *      Calls parm_offsets() to compute offsets. Then computes and returns size.
 */

LWORD parm_offsets_and_size(VOID *parms, LWORD initial_offset)
{
    parm_offsets(parms, initial_offset);
    if (!parms)
        return (sizeof(FRAME) + initial_offset);
    else
    {
        /*
         * parms argument can be either a SYM_LIST or STMT_SYM_LIST
         * (symbol_defs.h).
         */
        SYM_LIST *p = (CAST_OK SYM_LIST *)parms;
        return ((LWORD)p->sym->offset + 
                is_ref_arg(p->sym->sym_class) ? 4 : lwalign(b_size_sym(p->sym))); 
    }
}


/*-h-   VOID changed_sym_offset(sym)
 *          
 *      SYMBOL  *sym;
 *
 *      The offset of the given symbol has changed, so the code for all referencing 
 *      statements must be re-generated.  This is slightly more than what needs
 *      to be done, but is much less than a call to changed_declaration. 
 */
 
VOID changed_sym_offset(SYMBOL  *sym)
    {
    STMT    *s;
    PL_INFO pli;

    /* Cast OK: added by add_ptrlist. -- ALIGNMENT project */
    for (s = ( (CAST_OK STMT *)init_pl_traversal( &pli, sym->used) ); s; s= ((CAST_OK STMT *)next_pl_ptr(&pli) )  )
        gcode_stmt(s);
    }


/*-h-   VOID compress_locals (pinfo) 
 * 
 *      PROC_INFO   *pinfo      - procedure to compress 
 * 
 *      Compress_locals compresses the local segment by recalculating
 *      all of the local offsets.  Its sets the flags in pinfo 
 *      accordingly. 
 */ 
 
VOID compress_locals (PROC_INFO *l_pinfo)
    { 
    LCOUNT      offset; 
    SYMBOL      *sym;
    SYM_LIST    *local;

    if (!l_pinfo->proc.lwaste) 
        return; 
 
    offset = 0;
    for (local = l_pinfo->proc.locals; local; local = local->next)
        { 
        sym = local->sym;
        if (sym->flags & ST_DEFINED)
            {
            sym->offset = offset -= lwalign(b_size_sym (sym));
            if (sym->dinit)
                sym->dinit->address = offset; 
            }
        else /* undefined symbol in local lists are unexpected */ 
            panic ("Undefined symbol in %s's local list: %s", 
                   d_pinfo_name (l_pinfo), d_sym_descr (sym));
        }

    l_pinfo->proc.lwaste = 0; 
    l_pinfo->proc.loffset = offset; 
    l_pinfo->proc.lcl_change = YES;
    }


/*-h-   COUNT use_decl (l_pinfo, s) 
 * 
 *      PROC_INFO   *l_pinfo  - internal information about the current
 *                            procedure
 *      STMT        *s      - statement whose declarations are to be 
 *                            declared 
 * 
 *      Use_decl defines any symbols declared in s in the 
 *      symbol table.  If an error is encountered, error_text and 
 *      error_pos are set accordingly and the error number is 
 *      returned.  If all goes well, NO_ERROR is returned. 
 * NOTE:       
 * 
 *       18-May-90   JHP  :  Set ST_CONF_ARR flag when decl is conformant array
 *       16-mar-89   NDG  :  added bad_use_decl because of the following declaration
 *                           integer x = x or integer  y = x , x where x is an imported symbol
 *       15-mar-89   NDG  :  clear ST_MULTIPLY_RESOLVED flag
 *       04-mar-89   NDG  :  set the ST_PRIVATE flag for private  symbols     
 *      NDG     14-SEP-88       keep track of all statics declared locally to a procedure
 *      JTM     22-JUN-88       Remember to undefine all of the ID's when
 *                              a parameter occurs in another storage class
 *                              declaration
 *      JTM     16-JUN-88       Check for one line declaring the same ID twice
 *      JTM     15-JUN-88       Fixed multiple declarations not to define symbols until entire line is checked for
 *                              bad identifiers.
 *      JTM     14-JUN-88       Added multiple declarations on a line.  This involved changes to the data structures
 *                              involved with the DECL_VAL portion of the statement.
 *      JTM     26-MAY-88       Added the rest of the set up for the symbol into the part that gets done no matter
 *                              what.  This is a false optimization that cannot happen for robust declarations. 
 *                              more of this could be left out and put into changed_declaration, but the savings
 *                              would be minimal because the code for a statement is removed before a new
 *                              declaration is put in place.
 *      JTM     25-MAY-88       Changed use_decl to allocate space for all variables being passed through
 *                              and to set initializers again.  This is due to the fact that if you change
 *                              a constant in use on this line it will change either the array bounds
 *                              declaration or the initializer.  IF space is ever managed on the stack, the space
 *                              for these objects must be re-claimed by changed_declaration before calling
 *                              itself with objects changing array bounds or initializers due to constant
 *                              propogation
 */ 
 
COUNT use_decl (PROC_INFO *l_pinfo, STMT *s)
    { 
    DECL_VAL    *decl; 
    DECL_LIST   *id_decl;
    DECL_LIST   *fix_decl;
    BOOL        mul_def;
    BOOL        bad_use_decl;
    BOOL        not_parm;
    SYMBOL      *p;
    LEX_VAL     sc;
    SYM_LIST    *sll;
    TEXT        id[2*MAX_TC_NAME_LEN+2];  // Need space for id.var

    LEX_VAL scope_type = (s->scope ? s->scope->s_type : 0);

    s->status = NO_ERROR;
    decl = &(s->typ.decl);
    sc = decl->s_class;

  /*lookup the symbol in the symbol table*/
    for (id_decl = decl->identifiers; id_decl; id_decl = id_decl->next)
        {             
        if (scope_type == BEGIN_ENUM || scope_type == BEGIN_STRUCT)
            {
            GSYM *gsym = s->scope->typ.gsym_val.gsym;
            sprintf(id, "!%s.%s", gsym->get_sym()->name, id_decl->ident);
            set_proc_symtab(NULL);     // use global table 
            p = id_decl->sym = declare_sym(id, s); 
            p->left_sym = gsym->get_sym();
            }
        else if (scope_type == BEGIN_TMETHOD_ARGS || scope_type == BEGIN_CLASS)
            {
            if (cur_mod->tmethod_sym)
                {
                set_proc_symtab(NULL);     // use global table 
                p = id_decl->sym = declare_sym(id_decl->ident, s); 
                }
            else
                {
                INT errno = (scope_type == BEGIN_TMETHOD_ARGS ? 
                             TMETHOD_ARG_BAD_DECL : CLASS_VAR_BAD_DECL);
                decl->error_id = id_decl;   
                return setup_error_info(errno, id_decl->pos); 
                }
            }
        else
            p = id_decl->sym = declare_sym (id_decl->ident, s); 

/* Check for MULTIPLY DEFINED identifiers in the ID  */
            
        mul_def = NO;
        not_parm = NO;
        bad_use_decl = NO;

        if (id_decl != p->active_id_decl) 
            {
             mul_def =  ( (p->flags & ST_DEFINED) && !(p->flags & ST_IMPORTED) )  ;

/* donot allow the following declaration
 *         integer x = x or integer x = y , y
 */
             if (!mul_def )
                for (sll = s->symbols; sll; sll = sll->next)  
                   if ( sll->sym == p )   bad_use_decl = YES;

            }

        not_parm = (!(sc == K_IN || sc == K_OUT || sc == K_IN_OUT) &&
                    (p->flags & ST_DECLARED));

        if (not_parm || mul_def || bad_use_decl )
            {

/* Make any declarations appearing prior to this one on the line not defined
   because of the error on the line.  This cost is taken only when there is an
   error, as opposed to checking the list a second time for defining the symbol
   twice on one line.
*/
            for (fix_decl = decl->identifiers; fix_decl != id_decl; fix_decl = fix_decl->next)
                {    
                p = fix_decl->sym;
                p->flags &= (~ST_DEFINED);
                p->active_decl = (STMT *)NULL;
                p->active_id_decl = (DECL_LIST *)NULL;
                }
                                  
            p = id_decl->sym;
            decl->error_id = id_decl;   
 
            if (mul_def)
                return setup_error_info(MULTIPLY_DEF, id_decl->pos, id_decl->ident); 
            else if ( bad_use_decl )
                return setup_error_info(BAD_USE_DECL, id_decl->pos, id_decl->ident); 
            else
                {
                l_pinfo->proc.not_parms = add_stmt_list(l_pinfo->proc.not_parms, s);
                return setup_error_info(NOT_PARM, id_decl->pos, id_decl->ident, lex_txt(sc)); 
                }
            }

/* Also, any time a declaration is USED, it becomes defined regardless of whether or not it has been previously
   re-compiled.
*/

        p->flags |= ST_DEFINED;
    
    /*set the active declaration to point to this statement*/ 
        p->active_decl = s;
        p->active_id_decl = id_decl;
        }

/* Only need to do the remainder of the work if the entire line is OK as far as we can tell. */
    
    for (id_decl = decl->identifiers; id_decl; id_decl = id_decl->next)
        {
        p = id_decl->sym;

   /*set all the values in the symbol table entry*/
        p->sym_class = ts_map(sc, scope_type);
        p->flags &= ~(ST_MULTIPLY_RESOLVED | ST_EXTERNAL  
                      | ST_IMPORTED | ST_RESOLVED | ST_PRIVATE | ST_CONF_ARR);
        if (s->flags & STMT_PRIVATE) 
            p->flags |= ST_PRIVATE;  
        if (is_conf_arr(id_decl->typ.dim) || is_conformant_struct(p))  // Needed for proper code generation
            p->flags |= ST_CONF_ARR;                                   // Grep for 'by_ref.*=' in gen_expr.c
        p->typ = id_decl->typ;
        p->size = (COUNT) get_real_size (p->typ, decl->bsize);
        if (p->typ.base_typ & ST_SET)
            p->value.vals.set.setlen = decl->bsize;       

        p->gsym = decl->gsym;
        if (p->gsym && is_struct_type(p->typ.base_typ))
            p->gsym->set_struct_num(sym_to_struct_num(p));

        // Make tmethod args and class vars private since they don't make sense
        // unless you specify the instance, which you can't do in Cadence
        if (scope_type == BEGIN_TMETHOD_ARGS || scope_type == BEGIN_CLASS)
            {
            p->flags |= ST_PRIVATE;  
            p->tmethod_sym = cur_mod->tmethod_sym;
            }

        // Handle initialization, including space allocation for global,
        // static, class, and local variables.
        switch (p->sym_class)
            {
            case SC_GLOBAL:
            case SC_STATIC:
                p->dinit = make_dinit (p, id_decl->init, id_decl->init_val);
                p->offset = dalloc (b_size_sym(p), p->dinit);
                /* keep track of statics declared locally to a procedure */
                if (l_pinfo && l_pinfo->proc_num != 0)
                    {
                    l_pinfo->proc.local_statics  
                        = add_symbol_list (l_pinfo->proc.local_statics, p);
                    }
                break;

            case SC_LOCAL:
                p->dinit = make_dinit (p, id_decl->init, id_decl->init_val);
                p->offset = 0;  // initialize offset to zero 
                lalloc (l_pinfo, p); 
                break;

            case SC_CLASS:
                p->dinit = make_dinit (p, id_decl->init, id_decl->init_val);
                cur_mod->tmethod_gsym->add_class_decl(s);
                break;

            default:
                break;
            }

    /*keep track of all the parameters for this procedure*/
        if (parameter_decl (sc))
            l_pinfo->proc.parms = add_symbol_list (l_pinfo->proc.parms, p);
        }     

    // Add test method arg and struct field symbols to gsym.
    if (scope_type == BEGIN_TMETHOD_ARGS)
        cur_mod->tmethod_gsym->add_tmethod_arg(s);
    else if (scope_type == BEGIN_STRUCT)
        {
        set_error_pos (0);
        s->scope->typ.gsym_val.gsym->add_entry(s);
        }

/* This check must come after all identifiers are defined in order for 
   procedural parameter checking to work as it should.
*/
    for (id_decl = decl->identifiers; id_decl; id_decl = id_decl->next)
        {             
        p = id_decl->sym;

/*
Check for parameter declarations that are not in the parameter list
*/
        if (parameter_decl(sc) && s->scope->s_type != BEGIN_TMETHOD_ARGS)
            {                      
            decl->error_id = id_decl;
            if (!(p->flags & ST_DECLARED)) 
                return (setup_error_info (UNDECLARED_PARM, id_decl->pos, id_decl->ident));
            } 
        }

    return (s->status);
    }
 

/*-h-   COUNT decl_error (pinfo, s) 
 * 
 *      PROC_INFO   *pinfo  - internal information about the current
 *                            procedure
 *      STMT        *s      - statement whose declarations are to be 
 *                            declared 
 * 
 *      decl_error sets error_text and error_pos for the error that 
 *      is in s->status;  If there is no error, NO_ERROR is returned
 */ 
 
COUNT decl_error (PROC_INFO *, STMT *s)
    { 
    DECL_VAL  *decl;                           
    DECL_LIST *id_decl;
    LEX_VAL   ty;

    decl = &(s->typ.decl);
    id_decl = decl->error_id;

    if (s->status != NO_ERROR && !id_decl)                                                        {
        panic("Position of declaration error not able to be determined using first ID");
        if (! (id_decl = decl->identifiers))
            panic(" No identifiers on a declaration error");
        }

    switch (s->status) 
        {                            
        case MULTIPLY_DEF:  // Which other parameter errors should be done this way?
            ty = s->s_type;
            if (ty == K_IN || ty == K_OUT || ty == K_IN_OUT || ty == K_LOCAL || ty == K_CONST ||
                ty == ENUM_ENTRY || s->scope->s_type == BEGIN_CONST)
                {
                return setup_error_info(s->status, id_decl->pos, id_decl->ident, lex_txt(decl->s_class)); 
                }
            else if (s->scope->s_type == BEGIN_STRUCT)
                {
                return setup_error_info(STRUCT_FIELD_DUP, id_decl->pos, id_decl->ident); 
                }
            // Fall thru

        case MULTIPLY_RESOLVED:
        case BAD_USE_DECL: 
        case MULTIPLY_DEF_EXT:
        case UNDECLARED_PARM: 
        case NOT_PARM:
            return setup_error_info(NOT_PARM, id_decl->pos, id_decl->ident, lex_txt(decl->s_class)); 

        case NO_ERROR:
            return (NO_ERROR); 

        case TMETHOD_ARG_BAD_DECL: 
            return setup_error_info(TMETHOD_ARG_BAD_DECL, id_decl->pos, id_decl->ident, lex_txt(decl->s_class)); 

        case CLASS_VAR_BAD_DECL: 
            return setup_error_info(TMETHOD_ARG_BAD_DECL, id_decl->pos, id_decl->ident, lex_txt(decl->s_class)); 
 
        default: 
            panic ("Bad error in decl_error = %d\n", s->status); 
            break; 
        }

    return (NO_ERROR); 
    }


/*-h-   LCOUNT lalloc (l_pinfo, sym) 
 * 
 *      PROC_INFO  *l_pinfo   - current routine 
 *      SYMBOL     *sym     - symbol to allocate space for
 * 
 *      Lalloc allocates space in the local segment for the variable 
 *      and returns the offset to it. 
 */ 
 
LCOUNT lalloc (PROC_INFO *l_pinfo, SYMBOL *sym)
    { 
    LCOUNT  offset; 
    DI_LIST *dil; 
    LWORD   size;
    DINIT   *dinit;
 
  /*add the symbol into list of local symbols for this routine*/
    l_pinfo->proc.locals = add_symbol_list (l_pinfo->proc.locals, sym);

  /*allocate the symbol, then store initialization record (if any)*/

    /* make sure size if a multiple of 4 bytes; this is to make data
       all local data align on lword boundary */
	size = lwalign(b_size_sym (sym));
 
    l_pinfo->proc.loffset -= size; 
    sym->offset = offset = l_pinfo->proc.loffset; 
    if ((dinit = sym->dinit))
        {
        dinit->address = offset;
        dil = (DI_LIST *) calloc (1, sizeof (DI_LIST)); 
        dil->dinit = dinit; 
        dil->next = l_pinfo->proc.dil; 
        l_pinfo->proc.dil = dil; 
        l_pinfo->proc.di_size += dinit_size (dinit);
        }
    return (offset);
    }    
 

/*-h-   LCOUNT get_real_size (typ, bsize) 
 * 
 *      TDEF        typ         - type of item 
 *      LCOUNT      bsize       - declared size 
 * 
 *      Get_real_size returns the actual size of a scalar 
 *      type given its declared size.  The size is only  
 *      different for strings, sets and lists (nothing else 
 *      has a declared size).
 */

LCOUNT get_real_size (TDEF typ, LCOUNT bsize)
    {
    if (bsize <= 0)    /* User error--caller does error msg */
        return (bsize);
    else if (typ.base_typ & ST_SET)
        return (walign ((bsize + 7) / 8)); 
    else if (typ.base_typ & ST_STRING) 
        return (walign (bsize + 2));
    else if (typ.base_typ & ST_LIST_TYPE)
        return ((bsize * 2) + 2);
    else /* bsize is correct */ 
        return (bsize); 
    }

/*-h-   INT cstruct_descriptor_size (gsym) 
 * 
 *      GSYM_STRUCT *gsym        - gsym of conformant struct 
 * 
 *      cstruct_descriptor_size returns the size (in bytes) of the 
 *      conformant struct descriptor.  The format of this descriptor
 *      is given in the comments for push_cstruct_descr() in file
 *      "gen_fct.c"
 */ 
 
INT cstruct_descriptor_size (GSYM_STRUCT *gsym) 
{ 
    
    return (gsym->num_conformant_fields() * 2 + 1) * sizeof(LWORD);
}


/*-h-   INT cstruct_array_descriptor_size (gsym, dim) 
 * 
 *      GSYM_STRUCT *gsym        - gsym of conformant struct 
 *      DIM_LIST    *dim         - dimlist (can be NULL)
 * 
 *      cstruct_array_descriptor_size returns the size (in bytes) of 
 *      both the conformant struct descriptor and the conformant array
 *      descriptor.  The format of these descriptors are given in the 
 *      comments for push_cstruct_descr() and for push_conf_array_descr()
 *      in file "gen_fct.c"
 * 
 *      IMPORTANT: For non-conformant arrays of structs, leave space for
 *                 a 1-D conformant array since routine passing protocol 
 *                 requires that a conformant struct must also have a 
 *                 conformant array descriptor.
 */ 
 
INT cstruct_array_descriptor_size (GSYM_STRUCT *gsym, DIM_LIST *dim) 
{ 
    INT size = (dim ? conf_descriptor_size(dim) : CONF_DESCR_SIZE_1D_ARRAY);
    return (size + cstruct_descriptor_size(gsym));
}


/*-h-   INT conf_descriptor_size (dim) 
 * 
 *      DIM_LIST    *dim        - dimlist of conformant array 
 * 
 *      conf_descriptor_size returns the size (in bytes) of the conformant 
 *      array descriptor necessary for an array of the specified dimensions. 
 *      The descriptor consists of the following: 
 * 
 *          LWORD   size            -- total size in bytes  
 *          LWORD   elem_size       -- size of each element (in bytes) 
 *          LWORD   num_dim         -- number of dimensions in the array 
 *          LWORD   dim1_size       -- number of elements in dimension 1 
 *          LWORD   dim2_size       -- number of elements in dimension 2 
 *            :        :                            : 
 *          LWORD   dimN_size       -- number of elements in dimension N 
 * 
 *      The size is thus 3 * sizeof (LWORD) + num_dim * sizeof (LWORD) 
 */ 
 
INT conf_descriptor_size (DIM_LIST *dim)
{ 
    INT num_dims; 
 
    for (num_dims = 0; dim; dim = dim->next) 
        num_dims++; 
 
    return (3 * sizeof (LWORD) + num_dims * sizeof (LWORD)); 
} 


/*-h-   INT conf_descriptor_dim_loc (dim, dim_num) 
 * 
 *      DIM_LIST    *dim        - dimlist of conformant array 
 *      INT         dim_num     - dimension number whose offset is desired
 * 
 *      conf_descriptor_dim_loc returns the offset (in bytes) from the  
 *      array itself to the specified dimension in the conformant descriptor. 
 *      The descriptor is as described in conf_descriptor_size above.
 * 
 *      The offset is (num_dim - dim_num + 1) * sizeof (LWORD)
 */ 
 
INT conf_descriptor_dim_loc (DIM_LIST *dim, INT dim_num)
{ 
    INT num_dims; 
 
    for (num_dims = 0; dim; dim = dim->next) 
        num_dims++; 
 
    return ((num_dims - dim_num + 1) * sizeof (LWORD));
} 
 

/*-h-   BOOL is_conf_arr (dim) 
 * 
 *      DIM_LIST    *dim        - dimlist of possibly conformant array 
 * 
 *      is_conf_arr examines the dimension list and returns TRUE if any 
 *      of the dimensions is of unknown size, FALSE otherwise 
 */ 
 
BOOL is_conf_arr (DIM_LIST *dim)
{ 
    while (dim) 
        { 
        if (dim->hi == ANY_HI) 
            return (TRUE);
        dim = dim->next; 
        } 
    return (FALSE); 
}


/*-h- void count_dims(DIM_LIST *dim, INT& ndims, INT& n_conf_dims)
 * 
 *    DIM_LIST  *dim         - DIM_LIST of variable 
 *    INT&      ndims        - number of dimensions 
 *    INT&      n_conf_dims  - number of conformant dimensions
 * 
 *    Count number of dimensions and conformant dimensions of a variable
 *    (which might not be an array) and return these counts in reference 
 *    variables.
 */ 
 
PRIVATE void count_dims(DIM_LIST *dim, INT& ndims, INT& n_conf_dims)
{ 
    ndims = 0;
    n_conf_dims = 0;

    for ( ; dim; dim = dim->next) 
        {
        ndims++; 
        if (dim->hi == ANY_HI) 
            n_conf_dims++;
        }
}
