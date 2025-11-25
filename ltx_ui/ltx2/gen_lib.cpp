/*  gen_lib.c -- Code generator library functions.
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1984-1991, LTX Corporation
 * 
 *  Revision History:
 * 
 *  97-01-15    bobg    SPR 9741: In g_panic(): Check for cur_stmt == NULL.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.   
 *  08-16-94    Ken     Fixed Sun alignment problem
 *  10-31-91    JHP     changed g_adjust_offsets to accept a (word *) code 
 *                      parameter rather than a (byte *).  All of its 
 *                      callers pass a (word *)
 *  23-may-90   JHP     fixed 'partial member reference' structure errors
 *  22-may-90   JHP     added is_conf_slice()
 *  13-may-88   NDG     add TypeCast Operators
 */


#include "include/ltx_std.h"
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/tp.h"  
#include "include/strlib.h"

#include "include/align.hxx"
#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_lib.h" 
#include "include/dseg.h" 
#include "include/gen_instr.h" 
#include "include/gen_expr.h" 
#include "include/tp.h"
#include "include/gen.h"
#include "include/heap.h" 
#include "include/decs.h" 
#include "include/globals.h" 
#include "include/cedsubs.h"
#include "include/panic.h"
#include "include/saps.h"

/********************************************************************************/

/*-h-   VOID    add_to_off_list (sym, location, index_val)
 *      SYMBOL  *sym        - symbol referenced
 *      LCOUNT  location    - location of sym offset in code
 *      LCOUNT  index_val   - constant array index to add to sym offset
 *
 *  Add_to_off_list adds a new element to the offset list corresponding
 *  to addr_mode.
 */
EXPORT  VOID    add_to_off_list (SYMBOL *sym, LCOUNT  location, LCOUNT  index_val)
    {     
    CODE_BLOCK  *cb;
    OFF_LIST    *new_elem;          

       cb = cur_stmt->code_block;

       new_elem = (OFF_LIST *) calloc (1, sizeof (OFF_LIST));

       new_elem->sym       = sym;
       new_elem->location  = location;
       new_elem->index_val = index_val;

       switch (sym->sym_class)
           {  
           case SC_CONST:
           case SC_GLOBAL:
           case SC_STATIC:   
               new_elem->next      = cb->data_offsets;
               cb->data_offsets    = new_elem; 
               break;
        
           case SC_LOCAL:
               new_elem->next      = cb->lcl_offsets;
               cb->lcl_offsets     = new_elem; 
               break;

           case SC_PARM:
           case SC_REFPARM:
           case SC_TMETHOD_PARM:
           case SC_TMETHOD_REFPARM:
               new_elem->next      = cb->parm_offsets;
               cb->parm_offsets    = new_elem; 
               break;
        
           case SC_QS_FUNC:
           case SC_FUNC:
           case SC_TMETHOD_FUNC:
               new_elem->next      = cb->proc_offsets;
               cb->proc_offsets    = new_elem; 
               break;   
                                                                 
           default:
               break;
           }
    } /* add_to_off_list */


/*-h-   VOID    free_off_list (off_list)
 *      OFF_LIST *off_list   - offset list to free
 *
 *  Free_off_list walks the list and frees all of the elements.
 */
EXPORT  VOID    free_off_list (OFF_LIST *off_list)
    {
    OFF_LIST *o_list;
         
    while (off_list)
        {
        o_list = off_list->next;

        lfree ((TEXT *)off_list);
        
        off_list = o_list;
        }  
    } /* free_off_list */

/*-h-   WORD    *adjust_set_const (setlen, setptr, extend, newlen)
 *      COUNT   setlen  - current length of set in bits
 *      WORD    *setptr - pointer to constant set 
 *      BOOL    extend  - whether to extend set if the new one is bigger
 *      COUNT   newlen  - new length of set in bits
 *
 *  Adjust_set_const returns a new set which is the old set adjusted
 *  to newlen.  The new set is word aligned.
 */
WORD    *adjust_set_const (COUNT   setlen, WORD    *setptr, BOOL    extend, COUNT   newlen)
    {       
    WORD    *dst;
    COUNT   new_wsize; 
    WORD    *newset;    
    COUNT   set_wsize;   
    WORD    *src;
    COUNT   to_move;
    
    set_wsize = bit_to_word (setlen);
    new_wsize = bit_to_word (newlen);
                          
    newset = (WORD *) calloc (new_wsize, sizeof (WORD));
                
    if (new_wsize <= set_wsize)
        to_move = new_wsize;   
    else
        to_move = set_wsize;

    dst = newset + (new_wsize - 1); /* src, dst point to last word in set */
    src = setptr + (set_wsize - 1);

    for ( ; to_move; to_move--)
        *dst-- = *src--; 

    if ((new_wsize > set_wsize) && extend)
        {
        for (to_move = new_wsize - set_wsize; to_move; to_move--)
            *dst-- = 0xFFFF;
        }

    return (newset);
    } /* adjust_set_const */

/*-h-   VOID    g_add_lab (stmt, num, addr)
 *      STMT    *stmt   - points to the statement where the label resides
 *      ARG     num     - label number (0 or 1)
 *      ARG     addr    - label value  (offset from start of block
 *
 *  G_add_lab sets up a label in the statement's table for address 
 *  resolution.
 */ 
VOID    g_add_lab (STMT    *stmt, ARG     num, ARG     addr)
    {
    stmt->code_block->lbl[num].value = addr;
    stmt->code_block->lbl[num].refs  = (LABEL_REF *)NULL;
    return;
    } /* g_add_lab */
   
/*-h-   VOID    g_add_lab_ref (stmt, num, addr, opcode)
 *      STMT    *stmt   - points to the statement where the label resides
 *      ARG     num     - label number (0 or 1)
 *      LWORD   addr    - address where the reference is located
 *      WORD    opcode  - opcode going with reference
 *
 *  G_add_lab_ref inserts label reference onto head of list for label 
 *  entry.
 */
VOID    g_add_lab_ref (STMT *stmt, ARG num, LWORD   addr, WORD opcode)
    {                
    LABEL_REF *p, **ph;
    
    p               = (LABEL_REF *) calloc (1, sizeof (LABEL_REF)); 
    p->reference    = (WORD) addr;
    p->opcode       = opcode;
    ph              = &(stmt->code_block->lbl[num].refs);

    if (*ph)  /* already a reference there */
        p->next = *ph;

    *ph = p;
    } /* g_add_lab_ref */

/*-h-   VOID    g_adjust_labels (stmt, adjustment)
 *      STMT    *s      - where to adjust labels
 *      LCOUNT  adjust  - amount to adjust labels by
 *
 *  G_adjust_labels adds adjust to the statement label locations
 *  and statement label references.
 */
VOID    g_adjust_labels (STMT    *s, LCOUNT  adjust)
    { 
    LABEL_REF   *refs;
    LAB_ENTRY   *lbl;

    /* adjust labels locations */

    lbl = s->code_block->lbl;
    if (lbl[0].value != (LWORD) -1) 
        lbl[0].value += adjust; 
 
    if (lbl[1].value != (LWORD) -1) 
        lbl[1].value += adjust;

    /* adjust all of the label references for this stmt */
                         
    for (refs = lbl[0].refs; refs; refs = refs->next)
        refs->reference += (WORD) adjust;

    for (refs = lbl[1].refs; refs; refs = refs->next)
        refs->reference += (WORD) adjust; 
    } /* g_adjust_labels */

/*-h-   VOID    g_adjust_offset_list (offset_list, adjustment)
 *      OFF_LIST    *list   - list to adjust
 *      LCOUNT      adjust  - amount to adjust location by
 *
 *  G_adjust_offset_list walks through the offset list and 
 *  adds adjust to list->location.
 */
VOID        g_adjust_offset_list (OFF_LIST *list, LCOUNT adjust)
    {
    for ( ; list; list = list->next)
        list->location += adjust;
    } /* g_adjust_offset_list */

/*-h-   VOID    g_adjust_offsets (offset_list, code)
 *      OFF_LIST    *list       - list of offsets for this code block
 *      WORD        *code       - where to patch offsets
 *
 *  G_adjust_offsets walks though the offset list and patches
 *  in the offsets into code.  (this is the linker) 
 *  (new_offset = sym->offset + offsets->index_val) 
 *
 *  Note: code is changed to a byte pointer because the location
 *        of the offset is in bytes.
 */
VOID g_adjust_offsets (OFF_LIST *list, WORD *code)
    {
    LWORD  *dst;
    LWORD  offset;
    SYMBOL *left_sym = NULL;
    BYTE   *cp = (BYTE *)code;

    for ( ; list; list = list->next)
        {
        // If list->sym is the symbol of an "id.var" where "id" is a 
        // struct, then left_sym will exist and  we need to update 
        // list->sym->offset with left_sym->offset.
        // This is because left_sym->offset is updated in compress_locals(),
        // but list->sym->offset is not.
        left_sym = list->sym->left_sym;
        if (left_sym) 
            list->sym->offset = left_sym->offset;

        dst = (CAST_OK LWORD *) &cp[list->location];
        offset = list->sym->offset + list->index_val;   
    	alignAssignLong((VOID *)dst, (LWORD)offset);
        }
    } /* g_adjust_offsets */

/*-h-   BOOL    g_alloc_cb (stmt)
 *      STMT    *s   - points to stmt where codeblock goes
 *
 *  G_alloc_cb handles allocation of codeblocks, returning nonzero
 *  if out of memory.
 */ 
EXPORT  BOOL    g_alloc_cb (STMT    *s)
    {
    CODE_BLOCK *cb;

    if ((cb = (CODE_BLOCK *) calloc (1, sizeof (CODE_BLOCK))) == NULL)
        {
        printf ("Out of memory in g_stmt.\n");
        return (YES);
        }  

    s->code_block               = cb;
    s->code_block->lbl[0].value = (unsigned) -1;
    s->code_block->lbl[1].value = (unsigned) -1; 

    return (NO);
    } /* g_alloc_b */

/*-h-   COUNT       g_byte_size (base_typ)
 *      BASE_TYP    base_typ     - the base type of the variable
 *
 *  G_byte_size returns the size (in bytes) indicated by the base type. 
 */
COUNT   g_byte_size (BASE_TYP   base_typ)
    { 
    TEXT msg[80];

    switch (simple_type(base_typ))  
        {
        case ST_SHORT:      return (G_SHORT_BSIZE);
        case ST_BOOLEAN:    return (G_BOOL_BSIZE);
        case ST_INTEGER:    return (G_INTG_BSIZE);
        case ST_UNSIGNED:   return (G_USGN_BSIZE);   
        case ST_OBJECT:     return (G_OBJ_BSIZE);
        case ST_FLOAT:      return (G_FLT_BSIZE);
        case ST_DOUBLE:     return (G_DBL_BSIZE);
        case ST_WORD:       
        case ST_PIN:
        case ST_PIN_GROUP:  return (G_WORD_BSIZE);
        case ST_STRING:
            g_panic ("bad STRING type (g_byte_size)");
            return(0);
        case ST_SET: 
            g_panic ("bad SET type (g_byte_size)"); 
            return (0); 
        case ST_LIST: 
        case ST_PIN_LIST: 
            g_panic ("bad List type (g_byte_size"); 
            return (0);
        default: 
            sprintf (msg, "bad type: %lx (g_byte_size)", base_typ); 
            g_panic (msg);
            return(0);
        }
    } /* g_byte_size */

/*-h-   COUNT       g_find_addr_mode (sym_class)
 *      SYMCLASS    sym_class  - storage class value
 *  
 *  return the address mode from the storage class of a symbol
 */ 
EXPORT COUNT g_find_addr_mode (SYMCLASS sym_class)
    {
    TEXT msg[80];

    switch (sym_class)
        {
        case SC_LOCAL:
        case SC_PARM:
        case SC_REFPARM:   
            return (G_LCL);

        case SC_CONST:
        case SC_GLOBAL:
        case SC_STATIC:
            return (G_GBL);

        case SC_CLASS:   
        case SC_TMETHOD_PARM:
        case SC_TMETHOD_REFPARM:   
            return (G_TMD);

        default:
            sprintf (msg, "bad storage class: %d (g_find_addr_mode)", sym_class);
            g_panic (msg);
            return (-1);
        }
    } /* g_find_addr_mode */

/*-h-   LCOUNT  g_find_offset (symbol) 
 *      SYMBOL  *sym     - points to a symbol structure
 *
 *  G_find_offset returns the offset of a symbol in current tc form.
 */  
LCOUNT  g_find_offset (SYMBOL  *sym)
    {
    if (!sym)
        return (-1);
    
    return (sym->offset);
    } /* g_find_offset */

/*-h-   WORD    g_find_op_fam (op)
 *      LEX_VAL op; -- lexical value of the operator
 *
 *  G_find_op_fam returns opcode families for expression operators.
 */              
WORD    g_find_op_fam (LEX_VAL op)
    {   
    TEXT msg[80];

    switch (op)
        {
        case SHORT_OP:      return (T_TCS);
        case WORD_OP:       return (T_TCW);
        case INTEGER_OP:    return (T_TCI);
        case LWORD_OP:      return (T_TCU);
        case FLOAT_OP:      return (T_TCF);
        case DOUBLE_OP:     return (T_TCD);
        case ROUND_OP:      return (T_TCIR);   

        case ADD_OP:        return (T_ADD);
        case BIT_AND_OP:    return (T_AND);
        case BIT_NOT_OP:    return (T_NOT);
        case BIT_OR_OP:     return (T_OR);
        case BIT_XOR_OP:    return (T_XOR);
        case BOOL_AND_OP:   return (T_AND);
        case BOOL_NOT_OP:   return (T_NOT);
        case BOOL_OR_OP:    return (T_OR);
        case BOOL_XOR_OP:   return (T_XOR);
        case DIVIDE_OP:     return (T_DIV);
        case EQUALITY_OP:   return (T_EQU);
        case GREAT_OP:      return (T_GTR);
        case GREATEQ_OP:    return (T_GEQ);
        case LESS_OP:       return (T_LSS);
        case LESSEQ_OP:     return (T_LEQ);
        case MULTIPLY_OP:   return (T_MUL);
        case MOD_OP:        return (T_MOD);
        case NOTEQ_OP:      return (T_NEQ);
        case NEGATE_OP:     return (T_NEG);
        case SUBTRACT_OP:   return (T_SUB);   

        default: 
            sprintf (msg, "unknown operator: %d (g_find_op_fam)", op);
            g_panic (msg);
            return (0);
        }
    } /* g_find_op_fam */

/*-h-   COUNT   g_find_operand_size (t_def)
 *      TDEF    t_def; - data type information
 *
 *  G_find_operand_size returns the proper operand size (in WORDS) 
 *  for a given data type.
 */ 
COUNT   g_find_operand_size (TDEF    t_def)
    {     
    TEXT msg[80];
       
    switch (simple_type(t_def.base_typ))
        {
        case ST_SHORT:     return (G_SHORT_WSIZE);
        case ST_BOOLEAN:   return (G_BOOL_WSIZE);
        case ST_INTEGER:   return (G_INTG_WSIZE);
        case ST_OBJECT:    return (G_OBJ_WSIZE);
        case ST_WORD:     
        case ST_PIN:
        case ST_PIN_GROUP: return (G_WORD_WSIZE);
        case ST_UNSIGNED:  return (G_USGN_WSIZE);
        case ST_FLOAT:     return (G_FLT_WSIZE);
        case ST_DOUBLE:    return (G_DBL_WSIZE);
        case ST_STRING:    return (G_STR_WSIZE);
        default:
            sprintf (msg, "bad data type: %lx (g_find_operand_size)",
                     t_def.base_typ);
            g_panic (msg);
            return (0);
        }
    } /* g_find_operand_size */

/*-h-   SYMBOL  *g_get_local (s, t_def)
 *      STMT    *s      - statement needing local
 *      TDEF    t_def   - symbol type needed
 *
 *  G_get_local gets a local symbol.  Assumes t_def is not an array.
 */ 
SYMBOL  *g_get_local (STMT    *s, TDEF    t_def)
    {                            
    SYMBOL      *sym; 
                     
    if (pinfo)  /* inside a procedure */ 
        {
        sym = get_internal_local ();
        sym->size = (COUNT) get_size (t_def.base_typ);
        lalloc (pinfo, sym); 
        }
    else
        g_panic ("unexpected local outside procedure (g_get_local)");   
                                                  
    sym->typ.base_typ   = t_def.base_typ;   
    sym->typ.dim        = t_def.dim;  

    if (sym->typ.dim)
        g_panic ("unexpected dim_list (g_get_local)");   
                      
    /* put statement in symbol declared list */

    sym->declared = (STMT_LIST *) calloc (1, sizeof (STMT_LIST));

    sym->declared->s    = s;
    sym->declared->next = (STMT_LIST *)NULL;

    /* put symbol in statement symbol list */

    s->symbols = add_symbol_list (s->symbols, sym);

    return (sym);
    } /* g_get_local */

/*-h-   COUNT   g_get_list_len (sym)
 *      SYMBOL  *sym    - symbol of set
 *
 *  G_get_list_len returns the number of elements in a list.
 */
COUNT   g_get_list_len (SYMBOL *sym)
    {
    return ((sym->size/2) - 1);     /* subtract off length word */
    } /* g_get_list_len */

/*-h-   COUNT   g_get_set_len (sym)
 *      SYMBOL  *sym    - symbol of set
 *
 *  G_get_set_bit_len returns the number of bits in a set.
 */
COUNT   g_get_set_len (SYMBOL  *sym)
    {
    return (sym->value.vals.set.setlen);
    } /* g_get_set_len */

/*-h-   COUNT   g_get_set_wd_size (sym)
 *      SYMBOL  *sym    - symbol of set
 *
 *  G_get_set_wd_size returns the number of words that the set requires.
 *
 *  Note: sym->size is the number of bytes in the set.
 */
COUNT   g_get_set_wd_size (SYMBOL  *sym)
    {
    return (sym->size/2);
    } /* g_get_set_wd_size */

/*-h-   SYMBOL  *g_get_static (s, t_def)
 *      STMT    *s      - statement needing static
 *      TDEF    t_def   - symbol type needed
 *
 *  G_get_static gets a static symbol.  Assumes t_def is not an array.
 */ 
SYMBOL  *g_get_static (STMT    *s, TDEF    t_def)
    {                            
    COUNT       size;
    SYMBOL      *sym; 
                     
    size = (COUNT) get_size (t_def.base_typ);

    sym                 = get_internal_sym (); 
    sym->sym_class          = SC_STATIC;
    sym->flags          = ST_INTERNAL; 
    sym->offset         = dalloc (size, NULL);
    sym->size           = size;
    sym->nsize          = 0; 
    sym->typ.base_typ   = t_def.base_typ;   
    sym->typ.dim        = t_def.dim;  

    if (sym->typ.dim)
        g_panic ("unexpected dim_list (g_get_static)");   
                      
    /* put statement in symbol declared list */

    sym->declared = (STMT_LIST *) calloc (1, sizeof (STMT_LIST));

    sym->declared->s    = s;
    sym->declared->next = (STMT_LIST *)NULL;

    /* put symbol in statement symbol list */

    s->symbols = add_symbol_list (s->symbols, sym);

    return (sym);
    } /* g_get_static */
 
/*-h-   VOID    g_init (array_size) 
 *      LCOUNT  array_size   -  size of the memory array to allocate
 *                             for statement code
 *
 *  G_init Currently allocates the memory array which holds generated 
 *  code before it is copied into the statement itself.
 */
VOID    g_init (LCOUNT  array_size)
    {
    tput = tend = tarr = (LWORD *) calloc ((WORD) array_size, 1);
    } /* g_init */

/*-h-   VOID    g_make_code_block (stmt)
 *      STMT    *s   - points to the statement which the code block
 *                     represents 
 *
 *  G_make_code_block reads the current contents of the temporary
 *  array into a freshly allocated block of memory and sets the
 *  statement's code_block.code pointer to point to it.
 */  
EXPORT  VOID    g_make_code_block (STMT    *s)
    {
    LWORD    *code_ptr;                                               
    LCOUNT  len;    
    LWORD    *t;                                               
                              
    len = (tput - tarr); /* Number of LWORDS to copy */

    if (len)
        {
        code_ptr = (LWORD *) calloc (sizeof(LWORD), (WORD) len);
        s->code_block->code = (WORD *)code_ptr;

        for (t = tarr; t < tend; )
            *code_ptr++ = *t++;
        }
                   
    s->code_block->csize = len * sizeof(LWORD);
    return;
    } /* g_make_code_block */

/*-h-   VOID    g_panic (s)
 *      const char    *s  - message to print
 *
 *  G_panic calls panic with str prefixing it with the text for the 
 *  current stmt.
 *     NOTE:
 *       Oct-19-94 jfs Fixed to prevent NULL pointer problems on SUN
 */
EXPORT  VOID    g_panic (const char *s)
    {
    TEXT msg[MAX_ERR_SIZE];
    const char *p;

    if (cur_stmt == NULL)
        p = "Statement is NULL";
    else if (cur_stmt->txt == NULL)
        p = "Statement has no text";
    else
        p = strip (cur_stmt->txt, ' ', ' ');

    sprintf (msg, "%s - %s", p, s);

    panic (msg);
    } /* g_panic */

/*-h-   VOID        g_put_code (cb) 
 *      CODE_BLOCK  *cb - points to code_block where code resides
 *
 *  G_put_code takes the code from cb and puts it in the proc
 *  block at (start of code + cb->addr) and updates the proc_pc for
 *  the next instruction.
 */
EXPORT  VOID        g_put_code (CODE_BLOCK  *cb)
    {
    WORD    *dst;
    LCOUNT  len;
    WORD    *src;

    dst = (WORD *) ((LCOUNT) proc_code + cb->addr);                                                         

    len = cb->csize / 2;

    for (src = cb->code; len; len--)
        *dst++ = *src++;
     
    proc_pc = cb->addr + cb->csize;         
    } /* g_put_code */

/*-h-   LWORD   g_stk_word_size (base_typ)
 *      BASE_TYP    base_typ    - the base type of the variable
 *
 *  G_word_size returns the size (in words) of the variable on the
 *  stack.
 *
 */
EXPORT  COUNT   g_stk_word_size (BASE_TYP  base_typ)
    { 
    TEXT msg[80];

    switch (simple_type(base_typ))  
        {
        case ST_BOOLEAN:    return (G_STK_BOOL_WSIZE);
        case ST_SHORT:      return (G_STK_SHORT_WSIZE);
        case ST_UNSIGNED:   return (G_STK_USGN_WSIZE);
        case ST_FLOAT:      return (G_STK_FLT_WSIZE);
        case ST_DOUBLE:     return (G_STK_DBL_WSIZE);
        case ST_OBJECT:     return (G_STK_OBJ_WSIZE);
        case ST_STRING:     return(4);

        case ST_WORD:
        case ST_PIN:
        case ST_PIN_GROUP:  return (G_STK_WORD_WSIZE);

        case ST_ENUM:
        case ST_INTEGER:    return (G_STK_INTG_WSIZE);

        case ST_SET:        
        case ST_PIN_LIST:       
        case ST_LIST:       return(4);     
            
        default: 
            sprintf (msg, "bad type: %lx (g_stk_word_size)", base_typ); 
            g_panic (msg);
            return(0);
        }
    }

/*-h-   LWORD   g_word_size (base_typ)
 *      BASE_TYP    base_typ    - the base type of the variable
 *
 *  G_word_size returns the size (in words) indicated by the base type 
 *
 *  Revision History
 *      13-Oct-88   JTM     Modified to return "Default" expression type sizes for STRING,
 *                          LIST and SET operands
 */
EXPORT  COUNT   g_word_size (BASE_TYP  base_typ)
    { 
    TEXT msg[80];

    switch (simple_type(base_typ))  
        {
        case ST_BOOLEAN:    return (G_BOOL_WSIZE);
        case ST_SHORT:      return (G_SHORT_WSIZE);
        case ST_UNSIGNED:   return (G_USGN_WSIZE);
        case ST_FLOAT:      return (G_FLT_WSIZE);
        case ST_DOUBLE:     return (G_DBL_WSIZE);
        case ST_OBJECT:     return (G_OBJ_WSIZE);
        case ST_STRING:     return(3);

        case ST_WORD:
        case ST_PIN:
        case ST_PIN_GROUP:  return (G_WORD_WSIZE);

        case ST_ENUM:
        case ST_INTEGER:    return (G_INTG_WSIZE);

        case ST_SET:        
        case ST_PIN_LIST:       
        case ST_LIST:       return(2);     
            
        default: 
            sprintf (msg, "bad type: %lx (g_word_size)", base_typ); 
            g_panic (msg);
            return(0);
        }
    } /* g_word_size */


/*-h-   LWORD   g_swap_size (base_typ)
 *      BASE_TYP    base_typ    - the base type of the variable
 *
 *  G_word_size returns the size to be used in swap operations for endian
 *  issues.  The values are the flag values for RDD and VD flags
 *
 */
EXPORT  WORD    g_swap_size(BASE_TYP base_typ)
    { 
    TEXT msg[80];

    switch (simple_type(base_typ))  
        {
        case ST_BOOLEAN: 
        case ST_SHORT:
        case ST_WORD:
        case ST_PIN:
        case ST_PIN_GROUP:
        case ST_ENUM:
        case ST_PIN_LIST:       
        case ST_LIST:
            return (VD_SWAP_16);
            
        case ST_UNSIGNED:
        case ST_INTEGER:
        case ST_FLOAT:
            return (VD_SWAP_32);
            
        case ST_DOUBLE:
            return (VD_SWAP_64);

        case ST_STRING:
        case ST_SET:        
        case ST_OBJECT:
        default: 
            return(WORD(0));
        }
    }

/*-h-   TEXT    *indent_text (indent)
 *      COUNT   indent      - number of tab stops to indent
 *
 *  Indent_text returns a string with 4 spaces for every indent.
 */
EXPORT  TEXT    *indent_text (COUNT   indent)
    {                  
    PRIVATE TEXT str[256];
        
    *str = EOS;

    while (indent--)
        cpy_str (str, 256, str, "    ", NULL);

    return (str);
    } /* indent_text */

/*-h-   BOOL    is_const (e_type)
 *      WORD    e_type   - type of expression
 *
 *  Is_const returns yes if base_type is one of the constant types.
 */
EXPORT  BOOL    is_const (WORD    e_type)
    {
    switch (e_type)
        {
        case L_BCON:
        case L_ECON:
        case L_WCON:
        case L_UCON:
        case L_ICON:
        case L_FCON:
        case L_DCON:
        case L_SCON:
        case X_SETCON:
        case X_LISTCON:
            return (YES);

        default:
            return (NO);
        }
    } /* is_const */ 
 
/*-h-   BOOL is_conf_slice (e) 
 * 
 *      E_TERM      *e      - expression to examine 
 * 
 *      is_conf_slice returns TRUE if 'e' is a conf/slice array expression, 
 *      FALSE otherwise 
 */ 
BOOL is_conf_slice (E_TERM *e)
    { 
    DIM_LIST    *dim; 
 
    if (!e) 
        return (FALSE);

    dim = e->typ.dim; 
    if (dim) 
        {
        if (dim->hi * dim->size) 
            return (FALSE); 
        else /* zero size => conf/slice array */
            return (TRUE); 
        } 
    else /* no dimension */ 
        return (FALSE); 
    }
