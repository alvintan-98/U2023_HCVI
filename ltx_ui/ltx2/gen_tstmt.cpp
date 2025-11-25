/*  gen_tstmt.c -- Test statement code generation functions.
 *
 *  This source file is the property of LTX Corporation.
 *  Copyright 1984-1991, LTX Corporation
 *
 *  REVISION HISTORY  : (Most Recent First)
 *
 *  96-11-01    ctucker SPR10736 Changed g_push_read_back_info error on fast read
 *                      back of not special types. is_string flag and test instead
 *                      of calling g_find_vd_flags() which craps out on normal types.
 *  96-11-01    ctucker Changed g_push_read_back_info() to work with the the
 *                       case of passing a string by reference. Added comments to
 *                       function.
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  01/01/95    Ken     Broke up long dereference chain for gnu 94q4 compiler quirk
 *  09-15-92    jfs     Added trap_eol generation to help with ^Q in
 *                          g_ap_read/write ();
 *  11-Jan-90   JHP     Changed g_made_rdd() to not think that the size of an
 *                      array is unknown when the array is conformant but is
 *                      fully indexed.  
 *			For example, the size of 'out float : f[?]'
 *                      is known when 'f[1]' is accessed.  It is only not known
 *                      if 'f' is accessed without dimensions.
 *  19-Jun-90   JHP     Altered g_make_rdd to support conf/slice arrays.  It 
 *                      will use OP_RDD_STK when the size of the array is 
 *                      unknown.  The size will be passed on the stack rather 
 *                      than in the code segment
 *  17-Dec-89   ALEX    Altered routine "g_ap_write()" and introduced routine
 *                      "g_push_read_back_info()" to generate code that will
 *                      pass the size and address of a variable used for reading
 *                      back data. E_LIST flag used is "FAST_ADDR_RB".
 *  01-Aug-89  JFS/ALEX Altered cadence driver code generation to pass
 *                      action packet to dispatcher by reference
 *  26-jun-89   JTM	    Added cadence driver test and code generation
 *  22-Nov-88   JFS     kludge the cookie generation for 2.5.0  THIS IS
 *                      to be removed
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <stdlib.h>
#include "include/symbol.h" 
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/dseg.h" 
#include "include/tp.h"
#include "include/gen.h"
#include "include/saps.h"   
#include "include/bif.h"
#include "include/environment.h"
#include "include/gen_opcodes.h"
#include "include/gen_op_types.h"
#include "include/gen_defines.h"
#include "include/gen_tstmt.h"
#include "include/heap.h" 
#include "include/gen_cadence.h" 
#include "include/gen_lib.h" 
#include "include/gen_expr.h" 
#include "include/dseg.h" 
#include "include/subs.h" 
#include "include/gen_dseg.h"
#include "include/gen_instr.h" 
#include "include/bomb.h" 
#include "include/gen_fct.h"
#include "include/panic.h"
#include "include/ltx2.h"

/*-h-   O_LIST  *add_to_o_list (O_LIST *o_list, LCOUNT offset)
 *      O_LIST  *o_list     - list to add to
 *      LCOUNT  offset      - item to add
 *
 *  Add_to_o_list adds offset to o_list.
 */

EXPORT  O_LIST  *add_to_o_list (O_LIST  *o_list, LCOUNT  offset)
    {     

    O_LIST *new_elem;      
      
    new_elem = (O_LIST *) calloc (1, sizeof (OFF_LIST));
        
    new_elem->offset    = offset;
    new_elem->next      = o_list;
                  
    return (new_elem);
    } /* add_to_o_list */

/*-h-   VOID    free_o_list (O_LIST *o_list)
 *      O_LIST  *o_list   - offset list to free
 *
 *  Free_o_list walks the list and frees all of the elements.
 */

EXPORT  VOID    free_o_list (O_LIST  *o_list)
    {

    O_LIST *temp_list;
         
    while (o_list)
        {
        temp_list = o_list->next;
	lfree ((TEXT *)o_list);
        o_list = temp_list;
        }  
    } /* free_o_list */

/*-h-   VOID    free_vd_list (E_LIST *vd_list)
 *      E_LIST  *vd_list   - offset list to free
 *
 *  Free_vd_list walks the list and frees all of the elements.
 */

EXPORT  VOID    free_vd_list (E_LIST  *vd_list)
    {

    E_LIST *temp_list;
         
    while (vd_list)
        {
        temp_list = vd_list->next;
	lfree ((TEXT *)vd_list);
        vd_list = temp_list;
        }  
    } /* free_vd_list */

/*-h-   STMT    *g_ap_read (STMT *s, LWORD code_size) 
 *      STMT    *s;         - points to a AP statement
 *      LWORD   code_size;   - counts code already generated.
 *
 *  G_ap_read generates code for an AP_READ statement.
 *  Returns a pointer to the next statement in the statement list.
 *  For Cadence drivers, code is generated to simply pop the result
 *  returned by the driver dispatcher routine.
 *
 * Revision History:
 *      09/15/92    JFS     Added trap_eol for ^Q.
 *      08/01/89    JFS     Added code for Cadence drivers.
 *      13-Oct-88   JTM     Added code to track stack usage
 *      
 */     

EXPORT  STMT    *g_ap_read (STMT    *s, LWORD   code_size)
    {
    ENV                     *tm;
    E_TERM  *index_expr;
    BOOL    index_on_stack;
    LCOUNT  index_val;
    LVAL    *lval; 
    SYMBOL  *sym;
    WORD    opcode;

    if (!s)
        return (s);

    if (gen_debug)
        {
        printf ("AP READ : %s\n\n", (s->txt ? s->txt : "(null)" )); 
        g_indent++; 
        }
           
    /*  Get environment so the ENV_CADENCE flag can be checked.
     */
    tm = get_ap_tm (s);

    if (tm->flags & ENV_CADENCE)
        {             
        gen_cadence_ap_read (s, code_size);
        }
    else
        {
        /* put destination address on the stack */
    
        if (gen_debug)
            printf ("%sPushing destination address\n", indent_text (g_indent++));
    
        lval        = &s->typ.read_ap.l_value; 
        index_expr  = lval->offset;   
        sym         = lval->sym;
                            
        if (index_expr)   /* offset for array index */ 
            {    
            /* optimize for constant index expression */ 
            if (is_const (index_expr->e_type)) 
                {
                index_on_stack  = NO; 
                index_val       = index_expr->value.vals.val;
                }
            else
                {
                if (gen_debug) 
                    printf ("%sGenerating index expr\n", 
                            indent_text (g_indent++));
    
                code_size      += g_tree (index_expr); 
                index_on_stack  = YES;
                index_val       = 0;  
    
                if (gen_debug)
                    {
                    printf ("\n"); 
                    g_indent--;
                    }
                }
            }
        else 
            {
            index_on_stack  = NO;
            index_val       = 0;
            }

        code_size += g_push_sym_ref (sym, index_on_stack, index_val);

        if (gen_debug)
            {
            printf ("\n"); 
            g_indent--;
            }
        // Add in the endian swap type to use if needed on read
        opcode = s->typ.read_ap.opcode + g_swap_size(lval->sym->typ.base_typ);

        code_size += g_make_rdd (lval, s->typ.read_ap.device, opcode); 

	/*
	 * The address is removed from the stack on an AP read statement
	 */

        decrement_cur_stk(G_STK_ADDR_WSIZE);
        }

    /* JFS - 09/15/92 generate a trap eol after an AP_READ iff there is no 
     * other AP_READ to follow.  This prevents hangups in retrieving data 
     * from tms.
     */

    if ((s->cont == NULL) || (s->cont->s_type != AP_READ))
        code_size += g_make_trap (T_TRP_EOL);
    g_make_code_block (s);
                          
    if (gen_debug)
        {
        printf ("\n"); 
        g_indent--;
        }
            
    return (s->next);
    } /* g_ap_read */

/*-h-   STMT    *g_ap_write (STMT *s, LWORD code_size) 
 *      STMT    *s;          - points to a AP statement
 *      LWORD   code_size;   - counts code already generated.
 *
 *  G_ap_write generates code for an AP_WRITE statement.
 *  Returns a pointer to the next statement in the statement list.
 *
 *  NOTE: A kludge for 2.5.0 has been added to force specific statements
 *        to be enabled for conversions to cookies in addition to the
 *        generic method per TM.
 *
 *  REVISION HISTORY:
 *
 *  17-Dec-89   ALEX    Added code so that if the E_LIST flag is "FAST_ADDR_RB"
 *                      we place in the AP (i.e. the DI record) the size and
 *                      address of a variable used for reading back data.
 *  01-Aug-89   JFS     Modified cadence driver code.
 *
 */     

EXPORT  STMT    *g_ap_write (STMT *s, LWORD code_size)
    {
    WRITE_AP    *ap;
    ENV         *tm;
    SYMBOL      *sym;        
    SYMBOL       save_sym;        
    FP_LIST     *fp;         
    E_TERM      *e;          
    E_LIST      *el, *new_patt, *new_vd, *patt_list, *vd_list, *vd_tail;    
    E_LIST      *new_rb, *rb_list, *rb_tail;    
    O_LIST      *o_list;     
    BOOL         is_array, is_set, use_sap, proc_based_tm;
    COUNT        offsets, patt_offsets, size;
    WORD         ap_offset;   
    WORD         read_back_addr = NO;

    if (!s)
        return (s);

    if (gen_debug)
        {
        printf ("AP WRITE : %s\n\n", (s->txt ? s->txt : "(null)" )); 
        g_indent++; 
        }

    o_list = (O_LIST *)NULL;
    vd_list = vd_tail = patt_list = (E_LIST *)NULL;
    new_rb = rb_list = rb_tail = (E_LIST *)NULL;

    ap = &s->typ.write_ap;
    tm = get_ap_tm (s);           

    proc_based_tm = (ap->device > MAX_TC_TM) ? YES : NO;
    // Make every action packets to be dual.  This is for dual platforms support for vti files.
    ap->w_ap_flags |= DUAL_AP;

    /* THIS IS THE OLD, CORRECT WAY.  
     * THE 2.5.0 kludge is removed by uncommenting
     *   this section and removing the code between the ******** lines
     */

    /* Check for simple action packet which can be sent as just a cookie */
    /* if ((tm->flags & ENV_COOKIE_OK) && (ap->length == 6) && !ap->w_ap_flags)
     *	code_size += g_make_xck (ap->fp_list->opcode, ap->fp_list->next->opcode);
     */
 
/*****************************************************************/
    if ((tm->flags & ENV_COOKIE_OK) && 
	(ap->length == 6) && 
	((ap->w_ap_flags & 0x8000) == 0x8000))
        code_size += 
	   g_make_xck((WORD)ap->fp_list->opcode, (WORD)ap->fp_list->next->opcode);
/*****************************************************************/

    /* Otherwise, create a data initialization record and get a symbol 
     * for the action packet
     */
    else
        {
         sym = get_write_ap_sym (ap);
         save_sym = *sym ;

	/* Check for and accumulate list of patterns and block data
 	 * List will be backwards from incoming e_list to facilitate stack 
	 * pushing.  If any data found, push onto stack before any action 
	 * packet stuff.
 	 */
        patt_offsets    = 0;

	if (ap->elist)
	    {
	    for (el = ap->elist; el; el = el->next)
		{
		patt_offsets++;
		new_patt        = (E_LIST *) calloc (1, sizeof (E_LIST)); 
		new_patt->expr  = el->expr; 
		new_patt->size  = el->size; 
		new_patt->next  = patt_list;
		patt_list       = new_patt;
		}
            }
    
        if (patt_offsets)
            code_size += g_push_patt_info (patt_list);

	/* Generate code for non-constant expressions.  If need to generate 
 	 * sap instruction, accumulate list of variable data (VDs)
 	 */

        use_sap     = ap->w_ap_flags & USE_SAP_F;
        offsets     = 0;
        ap_offset   = 0;
        ap_offset  += sizeof (WORD);        /* increment offset for ap length */
   
	if (ap->fp_list)
	    { 
	    for (fp = ap->fp_list->next; fp; fp = fp->next)
		{
		if (gen_debug)  
		    {
		    printf ("%sProcessing function packet\n", 
			indent_text (g_indent++));
		    printf ("%s- Opcode at ap offset %d\n", 
			indent_text (g_indent), ap_offset);  
		    }
		ap_offset += sizeof (WORD);     /* increment for opcode */

		if (fp->elist)
		    {
		    for (el = fp->elist; el; el = el->next)
			{               
			e = el->expr;  
			if (is_const (e->e_type) && 
			   ((el->flags & VD_DATA) == NO))
			    {  
			    switch (e->typ.base_typ)
				{
				case ST_STRING:
				    size = walign (e->value.vals.str.slen + 2);
				    break;  

				case ST_SET: 
				    size = (short) 
					((bit_to_word (el->size) * sizeof (WORD)) 
					+ sizeof (WORD));  
				    break;

				case ST_LIST:
				case ST_PIN_LIST:
				    size = (e->value.vals.list.list_len * 
						sizeof (WORD)) + sizeof (WORD);
				    break;

				default:
				    size = g_byte_size (e->typ.base_typ);
				    break;
				}
			    if (gen_debug)
				printf (
"%s- Constant of size %d bytes at ap offset %d\n", 
					indent_text (g_indent), size, ap_offset);
			    ap_offset += size;
			    }

			/* Check if the elist flag is FAST_ADDR_RB indicating 
			 * that the address (LCOUNT) and size (WORD) of a 
			 * read-back variable go into the ap.
			 */

			else if (el->flags & FAST_ADDR_RB)
			    {
                            // ENDIAN_ISSUE - May need to pop into dual act_pkts
			    read_back_addr = YES;
			    new_rb = (E_LIST *) calloc (1, sizeof (E_LIST)); 
			    new_rb->expr   = e; 
			    new_rb->size   = ap_offset;
			    add_list (rb_list, rb_tail, new_rb);
			    if (gen_debug)
				printf ("%s- READ-BACK ADDR at ap offset %d\n", 
					indent_text (g_indent), ap_offset);   
			    ap_offset += (sizeof(LCOUNT) + sizeof(LCOUNT));
			    }
			else if (el->flags & VD_DATA)
			    {
			    o_list = add_to_o_list (o_list, ap_offset);
			    offsets++;
			    new_vd = (E_LIST *) calloc (1, sizeof (E_LIST)); 
			    new_vd->expr    = e; 
			    add_list (vd_list, vd_tail, new_vd);
			    if (gen_debug)
				printf ("%s- VD at ap offset %d\n", 
					indent_text (g_indent), ap_offset);   
			    ap_offset += sizeof (LCOUNT);
			    }
			else
			    {
			    is_set      = is_set_type(e->typ.base_typ);
			    is_array    = (e->typ.dim != NULL);     
			    sym->typ    = e->typ;
			    if (is_set) /* Skip over initialized set length */
				{
				if (gen_debug)
				    printf (
					"%s- Constant setlen at ap offset %d\n", 
					indent_text (g_indent), ap_offset);
				ap_offset += sizeof (WORD);
				}
			    if (gen_debug)
				printf ("%s- Plugging in expr\n", 
			    indent_text (g_indent++));
			    code_size  += g_tree (e);
			    if (is_array)   
				{ 
				g_panic ("Array passed to action packed!!");
				}
			    else if (is_set)    
				{
				/* set size for apkt is in el->size */
				size = (short) (bit_to_word (el->size) * 
					sizeof (WORD));
				sym->value.vals.set.setlen = (short) el->size;
                                // ENDIAN_ISSUE  - make new pop set for dual ??
				code_size += g_pop_set_into_ap (sym, NO, ap_offset, proc_based_tm);
				}
			    else 
				{
				size = (short) b_size_expr (e);
				code_size += g_pop_simple_into_ap (sym, NO, ap_offset, 0, proc_based_tm); 
				}
			    ap_offset += size;
			    if (gen_debug)
				g_indent--;
			    } 
			} /* end_for */  
		    } /* end_if */
		else
		    {
		    /* fp->elist was NULL */
		    }

		if (gen_debug)
		    {
		    printf ("\n"); 
		    g_indent--;
		    }  
		} /* end_for */  
	    } /* end_if */
	else 
	    {
	    /* ap->fp_list was NULL */
	    }

	/* if sap needed, put flags and references or data on the stack
 	 */

        *sym = save_sym ;
            
	/*  NOTE: it is currently assumed that no CADENCE Driver will use SAPs or
 	 *        patterns FOR THE PRESENT.    JFS  08/01/89
 	 */

        if (tm->flags & ENV_CADENCE)         
            gen_cadence_ap_write (s, code_size, ap, tm, sym);
        else 
            {
            if (use_sap)
                {
                code_size += g_push_vd_info (vd_list);
                if (read_back_addr)
                    code_size += g_push_read_back_info (rb_list, sym);
                code_size += g_make_sap ((WORD) s->typ.write_ap.fp_list->opcode, 
			sym, s->typ.write_ap.length, offsets, o_list);
                }
            /*  Case where address & size of read-back variable go in the ap.
             */
            else if (read_back_addr)
                {
                code_size += g_push_read_back_info (rb_list, sym);
                code_size += g_make_xap ((WORD) s->typ.write_ap.fp_list->opcode, 
					sym);
                }
            else
                {
                code_size += g_make_xap ((WORD) s->typ.write_ap.fp_list->opcode, 
			sym );
                }
    
            if (patt_offsets)
                code_size += g_make_xpt_or_xbd (
			(WORD)s->typ.write_ap.fp_list->opcode, 
			s->typ.write_ap.elist);
    
            if (s->typ.write_ap.w_ap_flags & ALARM_START)
                code_size += g_make_glb_ops (OP_WO, 
			(WORD) s->typ.write_ap.fp_list->opcode);
            else if (s->typ.write_ap.w_ap_flags & ALARM_WNDW)
                code_size += g_make_glb_ops (OP_WOC, 
			(WORD) s->typ.write_ap.fp_list->opcode);
            }
        }

    /* JFS - 09/15/92 generate a trap eol after an AP_READ iff there is no other 
     *   AP_READ to follow.  This prevents hangups in retrieving data from tms.
     */

    if ((s->cont == NULL) || (s->cont->s_type != AP_READ))
        code_size += g_make_trap (T_TRP_EOL);

    g_make_code_block (s);
                          
    free_o_list (o_list);
    free_vd_list (vd_list);
    free_vd_list (rb_list);
    free_vd_list (patt_list);

    if (gen_debug) 
        {
        printf ("\n"); 
        g_indent--;
        }

    return (s->next); 
    } /* g_ap_write */

/*-h-   WORD    g_find_vd_flags (E_TERM *e)
 *      E_TERM  *e;     - expression
 *
 *  Find_vd_flags returns a variable data flag based on the type
 *  of the expression.
 */

WORD    g_find_vd_flags (E_TERM  *e)
    {    
    TEXT msg[80];
    WORD reply = 0;

    if (e->typ.dim)
        {
        reply = VD_ARRAY;
        switch ( simple_type(e->typ.base_typ) ) 
            {
            case ST_BOOLEAN:
            case ST_WORD: 
            case ST_SHORT: 
            case ST_PIN: 
            case ST_PIN_GROUP: 
            //case ST_STRING: // Assume Set and String need not be swapped
            //case ST_SET: 
            case ST_LIST:
            case ST_PIN_LIST:
                return (VD_ARRAY + VD_SWAP_16);
                
            case ST_LWORD:
            case ST_INTEGER:
            case ST_FLOAT: 
                return (VD_ARRAY + VD_SWAP_32);

            case ST_DOUBLE:
                return (VD_ARRAY + VD_SWAP_64);

            default:
                return (VD_ARRAY);
            }
        }
    else 
        {
        switch (e->typ.base_typ) 
            {
            case ST_LIST:
            case ST_PIN_LIST:
                return (VD_LIST);

            case ST_SET: 
                return (VD_SET);

            case ST_STRING:
                return (VD_STRING);

            default:
                sprintf (msg, "bad expression type: %ld (find_vd_flags)",
                         e->typ.base_typ);
                g_panic (msg);
                return (0);
            }
        }
    } /* g_find_vd_flags */

/*-h-   COUNT   g_make_glb_ops (WORD sub_op, WORD device)
 *      WORD    sub_op;     - op_code within Global family
 *      WORD    device;     - device code for receiver 
 * 
 *  G_make_glb_ops generates code for a Global Operation for all TMs.
 *  (e.g., opening and closing alarm windows)
 *  Returns size of code generated in BYTEs.
 */ 

COUNT   g_make_glb_ops (LWORD    sub_op, WORD    device)
    {
    FAST LWORD   instr; 
    TEXT        msg[80];
    COUNT code_size = 0; 

    if (gen_debug)
        printf ("%sMaking: GLB\n", indent_text (g_indent));

    switch (sub_op)
        {
        case OP_WO:
        case OP_WOC:
            instr = sub_op;   
            break;
           
        default:
            sprintf (msg, "bad global sub op: %d (g_make_glb_ops)", (INT)sub_op);
            g_panic (msg);
            return (0); 
        }
        
    code_size += g_put_opcode (instr);
    code_size += g_put_operands (1, &device);

    if (gen_debug)
        printf ("\n");

    return (code_size);   
    } /* g_make_glb_ops */

/*-h-   COUNT   g_make_rdd (LVAL *lval, WORD device, WORD flags)
 *
 *      LVAL    *lval       - destination lval 
 *      WORD    device      - device code for receiver 
 *      WORD    flags       - flags to tc describing data
 * 
 *  G_make_rdd generates code for an read data from tm.  
 *  Returns size of code generates in BYTEs.
 * 
 *  RDD   <device> <flags> <size>
 *      or
 *  RDD_STK <device> <flags> 
 *      where the size is passed on the stack.
 */ 

COUNT   g_make_rdd (LVAL    *lval, WORD    device, WORD    flags)
{               
    LWORD   size;
    BOOL    size_bool;
    BOOL    dim_bool;
    BOOL    flag_bool;
    WORD    flag_val;
    SYMBOL  *sym_ptr;
    COUNT   code_size = 0; 

    size_bool = (lval->size != 0);
    dim_bool = (lval->typ.dim != 0);
    sym_ptr =  lval->sym;
    flag_val =  sym_ptr->flags;
    flag_bool =  ((flag_val & ST_CONF_ARR) != 0);

  /*if the size of an array is unknown*/
    if (size_bool || (dim_bool && (flag_bool)))
/*    if (lval->size || (lval->typ.dim && (lval->sym->flags & ST_CONF_ARR))) */
        { 
        if (gen_debug) 
            printf ("%sMaking: RDD_STK\n", indent_text (g_indent)); 
 
        code_size += push_arr_size (lval, NO);

        code_size += g_put_opcode (OP_RDD_STK); 
        code_size += g_put_operands (1, &device); 
        code_size += g_put_operands (1, &flags); 

        if (gen_debug) 
            printf ("\n"); 
 
        return (code_size); 
        } 
    else /* size is known */ 
        { 
        if (gen_debug)
            printf ("%sMaking: RDD\n", indent_text (g_indent));

        code_size += g_put_opcode (OP_RDD);
        code_size += g_put_operands (1, &device);
        code_size += g_put_operands (1, &flags);
        size       = b_size_lval (lval);
        code_size += g_put_operands (2, &size);

        if (gen_debug)
            printf ("\n");

        return (code_size);   
        }

} /* g_make_rdd */

/*-h-   COUNT   g_make_sap (WORD device, SYMBOL *sym, WORD ap_len, COUNT vds, 
 *				O_LIST *o_list)
 *      WORD    device      - device code for receiver 
 *      SYMBOL  *sym        - symbol of ap to hold the offset of ap in data_segment
 *      WORD    ap_len      - length of action packet <unused?>
 *      COUNT   vds         - number of variable datas
 *      O_LIST  *o_list     - list of ap offsets for each vd
 * 
 *  G_make_sap generates code for a send action packet instruction.  
 *  For now it ignores ap_len.  An ap offset is generated for each VD.
 *  Returns size of code generated in BYTEs.
 *
 *  SAP <device> <offset> <# VD> <ap_offset1> ... <ap_offsetn>
 *   (SAP is always global)
 *
 *  Revision History:
 *      17-Oct-88   JTM     Added code to maintain stack usage calculation
 */ 

COUNT   g_make_sap (WORD device, SYMBOL *sym, WORD , COUNT vds, O_LIST *o_list)
    {               
    COUNT       code_size = 0;
    
    if (gen_debug)
        printf ("%sMaking: SAP\n", indent_text (g_indent));

    code_size += g_put_opcode (OP_SAP);
    code_size += g_put_operands (G_WORD_WSIZE, &device);
    code_size += g_put_sym_offset (sym , 0 );
    code_size += g_put_operands (G_WORD_WSIZE, &vds);

    for ( ; vds; vds--, o_list = o_list->next)
        {
        code_size += g_put_offset (o_list->offset);   
        }
    /* The address of the action packet and */                                                    
    /* a word size are pushed on the stack	*/
    decrement_cur_stk(G_STK_ADDR_WSIZE + G_STK_WORD_WSIZE);

    if (gen_debug)
        printf ("\n");

    return (code_size);   
    } /* g_make_sap */

/*-h-   COUNT   g_make_xpt_or_xbd (WORD device, E_LIST *patt_list)
 *      WORD    device      - device code for receiver 
 *      E_LIST  *patt_list  - list of patterns or block data
 * 
 *  G_make_xpt_or_xbd generates code for a send pattern or send block
 *  data instruction for each item in patt_list.  It looks at the flag
 *  in the patt_list element and generates an XPT or and XBD accordingly.
 *  Returns size of code generated in BYTEs.
 *
 *  XPT <device>
 *  XBD <device>
 *
 *  Revision History:
 *      15-Oct-88   JTM     Added code to compute stack usage
 */ 

COUNT   g_make_xpt_or_xbd (WORD device, E_LIST *patt_list)
    {               
    COUNT       code_size = 0;
    FAST LWORD   instr;
    E_LIST      *patt;

    for (patt = patt_list; patt; patt = patt->next)
        {
        instr = 0;

        if (patt->flags & PTN_DATA)
            {
            instr = OP_XPT;
            if (gen_debug)
                printf ("%sMaking: XPT\n", indent_text (g_indent));
            }
        else /* (patt->flags & BLK_DATA) */
            {
            instr = OP_XBD;
            if (gen_debug)
                printf ("%sMaking: XBD\n", indent_text (g_indent));
            decrement_cur_stk(4);      /* Remove an address and a size from the stack */
            }

        code_size += g_put_opcode (instr);
        code_size += g_put_operands (G_WORD_WSIZE, &device);
        }

    if (gen_debug)
        printf ("\n");

    return (code_size);   
    } /* g_make_xpt_or_xbd */

/*-h-   COUNT   g_make_xap (device, sym)
 *      WORD    device          - device code for receiver 
 *      SYMBOL  *sym;           - sym of ap that holds the offset of ap in the data_segment
 * 
 *  G_make_xap generates code for a transmit action packet
 *  instruction.
 * 
 *  XAP <device> <sym->offset>
 */ 

COUNT   g_make_xap (WORD    device, SYMBOL  *sym)

    {               
    COUNT code_size = 0; 
    
    if (gen_debug)
        printf ("%sMaking: XAP\n", indent_text (g_indent));

    code_size += g_put_opcode (OP_XAP);
    code_size += g_put_operands (1, &device);
    code_size += g_put_sym_offset (sym, 0);

    if (gen_debug)
        printf ("\n");

    return (code_size);   
    } /* g_make_xap */

/*-h-   COUNT   g_make_xck (device, cookie)
 *      WORD    device          - device code for receiver 
 *      WORD    cookie          - cookie code
 * 
 *  G_make_xck generates code for a transmit cookie
 *  instruction.
 * 
 *  XCK <device> <cookie>
 */ 

COUNT   g_make_xck (WORD    device, WORD    cookie)

    {               
    COUNT code_size = 0; 
        
    if (gen_debug)
        printf ("%sMaking: XCK\n", indent_text (g_indent));

    code_size += g_put_opcode (OP_XCK);
    code_size += g_put_operands (1, &device);
    code_size += g_put_operands (1, &cookie);

    if (gen_debug)
        printf ("\n");

    return (code_size);   
    } /* g_make_xck */

/*-h-   COUNT   g_push_patt_info (patt_list)
 *      E_LIST  *patt_list    - list of patterns or block data to push
 *
 *  G_push_patt_info walks patt_list and pushes information about each
 *  pattern or block data on the stack.  If the data is an expression,
 *  it is pushed by value (g_tree).  If not, it is pushed by reference.
 *  In either case, a word of flags is pushed to tell about the type of
 *  data pushed and whether it is by_value or not.
 *  Returns the size of code generated in BYTEs.
 */

COUNT   g_push_patt_info (E_LIST  *patt_list)

    {
    COUNT   code_size;
    E_TERM  *index_expr;
    BOOL    index_on_stack;
    LCOUNT  index_val;
    BOOL    is_expr;
    SYMBOL  *sym;
    E_LIST  *patt;
                      
    code_size = 0;
 
    for (patt = patt_list; patt; patt = patt->next)
        {
        if (gen_debug)
            printf ("%sPushing Pattern or Block information \n",
                       indent_text (g_indent++));

         /* if expression, pass by value */   
        is_expr = !((patt->expr->e_type == L_IDENT) ||
                        is_const (patt->expr->e_type));

        if (is_expr)
            {
            code_size  += g_tree (patt->expr);
            }  

        else if (patt->expr->e_type == L_IDENT)
            {
            sym         = patt->expr->value.vals.lval.sym;
            index_expr  = patt->expr->value.vals.lval.offset; 

            if (index_expr)   /* offset for array index */ 
                {    
                /* optomize for constant index expression */ 
                if (is_const (index_expr->e_type)) 
                    {
                    index_on_stack  = NO; 
                    index_val       = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug) 
                        {
                        printf ("%sGenerating index expr\n",
                                indent_text (g_indent));
                        g_indent++;
                        }

                    code_size      += g_tree (index_expr); 
                    index_on_stack  = YES;
                    index_val       = 0;  

                    if (gen_debug)
                        {
                        printf ("\n"); 
                        g_indent--;
                        }
                    }
                }
            else 
                {
                index_on_stack  = NO;
                index_val       = 0;
                }

            code_size += g_push_array (&(patt->expr->value.vals.lval),
                                       index_on_stack, index_val);
            }
        else
            {
            g_panic ("constant pattern passed by ref (g_push_patt_info)");
            bomb ();
            }  

        if (gen_debug)
            {
            printf ("\n");
            g_indent--; 
            }    

        } /* end_for */  
    
    return (code_size);
    } /* g_push_patt_info */

/*-h-   COUNT   g_push_vd_info (vd_list)
 *      E_LIST  *vd_list    - list of variable data to push
 *
 *  G_push_vd_info walks vd_list and pushes information about
 *  each vd on the stack.  If the data is an expression, it is pushed
 *  by value (g_tree).  If not, it is pushed by reference.  In either
 *  case, a word of flags is pushed to tell about the type of data
 *  pushed and whether it is by_value or not.  Returns the size of
 *  code generated in BYTEs.
 */
                      
COUNT   g_push_vd_info (E_LIST  *vd_list)

    {
    COUNT   code_size;
    WORD    flags, orig_flags;
    E_TERM  *index_expr;
    BOOL    index_on_stack;
    LCOUNT  index_val;
    BOOL    is_expr;
    SYMBOL  *sym;
    E_LIST  *vd;
                      
    code_size = 0;
 
    for (vd = vd_list; vd; vd = vd->next)
        {
        if (gen_debug)
            printf ("%sPushing VD information \n",
                       indent_text (g_indent++));

         /* if expression, pass by value */   
        is_expr = !((vd->expr->e_type == L_IDENT) ||
                        is_const (vd->expr->e_type));

        orig_flags = g_find_vd_flags (vd->expr);

        if (is_expr)
            {
            code_size  += g_tree (vd->expr);
            orig_flags += VD_BY_VALUE;
            flags = orig_flags & ~VD_BASE_MASK; // remove base size info
                                                                     
            switch (flags)
                {
                case (VD_BY_VALUE + VD_ARRAY): 
                    /* get actual array on the stack,  */
                    code_size += g_gen_bif (F_FIX_SAP_STK_ARRAY);
                    break; 

                case (VD_BY_VALUE + VD_LIST):
                    /* list is on the stack as needed */
                    break;
                            
                case (VD_BY_VALUE + VD_SET):
                    /* set is on the stack as needed */
                    break;

                case (VD_BY_VALUE + VD_STRING):
                    /* get rid of by_reference bool on the stack */
                    code_size += g_make_clr (G_WORD_WSIZE);
                    break;   
                }
  
            code_size += g_make_psh_imm (G_WORD_WSIZE, &orig_flags, ST_WORD);
            }  

        else if (vd->expr->e_type == L_IDENT)
            {
            flags = orig_flags & ~VD_BASE_MASK; // remove base size info
            sym         = vd->expr->value.vals.lval.sym;
            index_expr  = vd->expr->value.vals.lval.offset; 

            if (index_expr)   /* offset for array index */ 
                {    
                /* optimize for constant index expression */ 
                if (is_const (index_expr->e_type)) 
                    {
                    index_on_stack  = NO; 
                    index_val       = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug) 
                        {
                        printf ("%sGenerating index expr\n",
                                indent_text (g_indent));
                        g_indent++;
                        }

                    code_size      += g_tree (index_expr); 
                    index_on_stack  = YES;
                    index_val       = 0;  

                    if (gen_debug)
                        {
                        printf ("\n"); 
                        g_indent--;
                        }
                    }
                }
            else 
                {
                index_on_stack  = NO;
                index_val       = 0;
                }

            switch (flags)
                {  
                case VD_ARRAY:
                    code_size += g_push_array (&(vd->expr->value.vals.lval), 
                                               index_on_stack, index_val);
                    break; 

                case VD_STRING:
                    code_size += g_push_string_ref (sym, index_on_stack,
                                                    index_val);  
                    break;

                case VD_LIST:  
                    code_size += g_push_list (sym, index_on_stack, index_val);
                    break;

                case VD_SET:
                    panic ("bad VD_SET type (g_ap_write)");
                    bomb ();
                }   
  

            code_size += g_make_psh_imm (G_WORD_WSIZE, &orig_flags, ST_WORD);
            }
        else
            {
            g_panic ("constant string passed by ref (g_ap_write)");
            bomb ();
            }  

        if (gen_debug)
            {
            printf ("\n");
            g_indent--; 
            }    

        } /* end_for */  
    
    return (code_size);
    } /* g_push_vd_info */    


/*-h-   COUNT   g_push_read_back_info (rb_list, ap_sym) ........................
 *      E_LIST  *rb_list    - list of addresses and sizes to push into the ap.
 *      SYMBOL  *ap_sym     - the symbol imported here is the DI RECORD.
 *..............................................................................
 *      This function gets called for statements with the FAST_ADDR_RB flag
 *      set.  It pushes the size and addr of an array and the pops them into
 *      an action packet to pe transmited by XAP.
 */

COUNT    g_push_read_back_info (E_LIST  *rb_list, SYMBOL  *ap_sym )
    {
    LCOUNT   size, index_val;
    COUNT    code_size = NO;
    BOOL     index_on_stack, is_array, is_string;
    E_TERM  *index_expr;
    E_LIST  *rb;
    SYMBOL  *sym;
    SYMBOL   save_sym;
    save_sym = *ap_sym;

    for (rb = rb_list; rb; rb = rb->next)
        {
        if (gen_debug)
            printf ("%sPushing READ-BACK information\n",
                       indent_text (g_indent++));

        if (rb->expr->e_type == L_IDENT)
            {
            sym        = rb->expr->value.vals.lval.sym;
            index_expr = rb->expr->value.vals.lval.offset;
            is_array   = (rb->expr->typ.dim != NULL);
            is_string  = is_string_type(rb->expr->typ.base_typ);

            /* Offset for array index, optimizing for constant index expression. 
           */
            if (index_expr)
                {
                if (is_const (index_expr->e_type))
                    {
                    index_on_stack = NO;
                    index_val      = index_expr->value.vals.val;
                    }
                else
                    {
                    if (gen_debug)
                        printf ("%sGenerating index expr\n",
                                     indent_text (g_indent++));

                    code_size     += g_tree (index_expr);
                    index_on_stack = YES;
                    index_val      = 0;

                    if (gen_debug)
                        {
                        printf ("\n");
                        g_indent--;
                        }
                    }
                }
            else
                {
                index_on_stack = NO;
                index_val      = 0;
                }

            if (is_array)
                {
                code_size  += g_push_array (&(rb->expr->value.vals.lval), 
                                           index_on_stack, index_val);

				
                ap_sym->typ = sym->typ;

                code_size  += g_make_pop_into_ap (ap_sym, rb->size, g_word_size (ST_INTEGER), NO);

                rb->size   += sizeof (LCOUNT);    

                code_size  += g_make_pop_into_ap (ap_sym, rb->size, g_word_size (ST_INTEGER), NO);
                }
	    else if(is_string)
	        {
		code_size += g_push_string_ref (sym, index_on_stack, index_val);  
                ap_sym->typ = sym->typ;
				
                code_size  += g_make_pop_into_ap (ap_sym, rb->size, g_word_size (ST_INTEGER), NO);
	        }
            else 
                {
                ap_sym->typ = sym->typ;

                size        = b_size_expr (rb->expr);
                code_size  += g_make_psh_imm (G_INTG_WSIZE, &size, ST_INTEGER);     
                code_size  += g_make_pop_into_ap (ap_sym, rb->size, g_word_size (ST_INTEGER), NO);

                rb->size   += sizeof (LCOUNT);        

                code_size  += g_push_sym_ref (sym, index_on_stack, index_val);
                code_size  += g_make_pop_into_ap (ap_sym, rb->size, g_word_size (ST_INTEGER), NO);
                }
            } /* END "if L_IDENT" */
        else
            {
            g_panic ("Read-Back MUST be an identifier (g_push_read_back_info)");
            bomb ();
            }

        /* add code to pop into dinit offset like ap read
         */
        if (gen_debug)
            {
            printf ("\n");
            g_indent--;
            }
        } /* end_for */

    *ap_sym = save_sym;
 
    return (code_size);
    } /* g_push_read_back_info */

