/*  gen_dseg.c    - data segment routines specific to the back end
 *
 *  This source file is the property of LTX Corporation.
 *	     Copyright 1985-1994, LTX Corporation
 *
 *  REVISION HISTORY: most recent first
 *  
 *  02-06-11    ming    Changed DINIT terminator from WORD to LWORD.
 *                        -- ALIGNMENT project
 *  02-04-09    phud    Fixed DOUBLE* pointer conversions.
 *  09-26-95    dano    Purify change to init_new_dr().
 *  01-23-95    jhp     changed get_write_ap_sym() to zero out the odd byte that
 *                      occurs after strings of odd length in action packets.  This
 *                      makes it easier to diff .vti files because there are no longer
 *                      random values in these bytes.
 *  08-23-94    Ken     Changed alignAssignLong to alignAssignFloat for floats
 *  08-16-94    Ken     Fixed Sun alignment problem
 *  19-May-94   alski   Converted usages of *(LWORD *) to use alignCopyLword
 *                      to guarantee proper alignment on the Sun.
 *  18-Apr-94   scott	Made the code a bit more defensive when dereferencing
 *			pointers.  Fixed up some of the headers.  Fixed the
 *			indenting where necessary.
 *  15-Dec-89    ALEX   Added code for case of (el->flags & FAST_ADDR_RB)
 *		      in routine 'get_write_ap_sym()'.
 *  13-sep-89   NDG     add ST_SHORT logic 
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include <stdio.h>
#include <stdlib.h>
#include "mtplib/bswap.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/util.h" 
#include "include/ptrlist.h"
#include "include/gen_dseg.h"
#include "include/heap.h"  
#include "include/tp.h"
#include "include/gen.h"
#include "include/cedsubs.h" 
#include "include/gen_lib.h" 
#include "include/subs.h"
#include "include/align.hxx"
#include "include/gdmp_lib.h"


/*-h- WORD *init_new_dr (DINIT *di, DR_OFFSET **dr, WORD **addr, WORD offset)
 *
 *      DINIT       *di     - current data initialization record
 *      DR_OFFSET   **dr    - new data record pointer to init 
 *      WORD	*addr   - address in di for new dr
 *      WORD	offset  - offset for dr
 *
 *      Init_new_dr initializes a new offset - data record in the current
 *      data initialization record.  Returns the pointer to the data
 *      section of new record.
 */

PRIVATE WORD *init_new_dr (DINIT *di, DR_OFFSET **dr, WORD *addr, WORD  offset)
    {  
    DR_OFFSET   *temp_dr;

    temp_dr = *dr   = (CAST_OK DR_OFFSET *) addr;

    temp_dr->offset = 0; /* help Purify */
    temp_dr->offset = DI_OFFSET | offset;
    temp_dr->len    = 0;
    di->len += sizeof (DR_OFFSET_H);

    return (temp_dr->data);
    }

/*-h- SYMBOL *get_list_sym (WORD *list, WORD list_len)
 *
 *      WORD    *list       - constant list 
 *      WORD    list_len    - length of list
 *
 *      Get_list_sym gets a symbol for the constant list by
 *      calling init_internal_const with a data initialization record.
 *      Adds symbol to stmt symbols list and adds stmt to symbol used list.  
 *      Returns the symbol.
 */

SYMBOL *get_list_sym (WORD    *list, WORD    list_len)
    {
    COUNT       byte_len;
    DINIT       *di;
    COUNT       di_len;
    DR_OFFSET   *dr; 
    WORD	*dst; 
    SYMBOL      *sym;
    COUNT       dr_len = 0;

/* build data initialization record */

    byte_len    = (list_len * sizeof(WORD)) + sizeof(WORD);
    //make the size multiple of LWORD size
    if (byte_len & (sizeof(LWORD) - 1))
        dr_len = byte_len + (sizeof(LWORD) - (byte_len & (sizeof(LWORD) - 1)));
    else
        dr_len = byte_len;
    
    di_len      = sizeof (DR_OFFSET_H) + dr_len
        + sizeof (LWORD); // record terminator
    di	  = (CAST_OK DINIT *) calloc (1, sizeof (DINIT_H) + di_len);

    di->typ = DI_CONST;
    di->len = di_len;
    di->elem_type = ST_LIST;

    dr = (CAST_OK DR_OFFSET *) di->data;

    dr->offset  = DI_OFFSET | 0;
    dr->len     = byte_len;    

    dst = (WORD *) dr->data;

    *dst++ = list_len;

    memcpy (dst, list, (LWORD)list_len * sizeof(WORD));

    /*LWORD record terminator*/
    di->data[btow(di->len-2*sizeof(WORD))] = 0;
    di->data[btow(di->len-sizeof(WORD))] = 0;
		    
    /* get symbol for constant string and add it to stmt symbols list and
     * add stmt to symbol's used list
     */

    sym		 = init_internal_const (byte_len, di);
    cur_stmt->symbols   = add_symbol_list (cur_stmt->symbols, sym);
    sym->used  = add_ptrlist (sym->used, (BYTE *)cur_stmt);
    return (sym);
    }
  

/*-h- SYMBOL *get_string_sym (TEXT *str, BYTE str_len)
 *
 *      TEXT    *str	- constant string text 
 *      BYTE    str_len     - length of string
 *
 *      Get_string_sym gets a symbol for the constant string str by
 *      calling init_internal_const with a data initialization record
 *      for str.  Adds symbol to stmt symbols list and adds stmt to symbol
 *      "used" list.
 *      Returns the symbol.
 */

SYMBOL  *get_string_sym (TEXT *str, BYTE str_len)
    {
    DINIT       *di;
    COUNT       di_len;
    DR_OFFSET   *dr; 
    TEXT	*dst; 
    COUNT       ltx2_len;
    SYMBOL      *sym;
    COUNT       dr_len = 0;

/* build data initialization record */

    ltx2_len    = str_len + sizeof(WORD);
    //make this length LWORD size
    if (ltx2_len & (sizeof(LWORD) - 1))
        dr_len = ltx2_len + (sizeof(LWORD) - (ltx2_len & (sizeof(LWORD) - 1)));
    else
        dr_len = ltx2_len;
    
    di_len      = sizeof (DR_OFFSET_H) + dr_len
        + sizeof (LWORD); // record terminator.
    di	  = (CAST_OK DINIT *) calloc (1, sizeof (DINIT_H) + di_len);

    di->typ = DI_CONST;
    di->len = di_len;
    di->elem_type = ST_STRING;

    dr = (CAST_OK DR_OFFSET *) di->data;

    dr->offset  = DI_OFFSET | 0;
    dr->len     = ltx2_len;    

    dst = (TEXT *) dr->data;

    //two bytes with the same value
    *dst++ = str_len;
    *dst++ = str_len; 

    memcpy ((BYTE *)dst, (BYTE *)str, str_len);

    /* LWORD record terminator */
    di->data[btow(di->len-2*sizeof(WORD))] = 0;
    di->data[btow(di->len-sizeof(WORD))] = 0;
		    
    /* get symbol for constant string and add it to stmt symbols list;
     * add stmt to symbol's used list
     */
    sym		 = init_internal_const (ltx2_len, di);
    cur_stmt->symbols   = add_symbol_list (cur_stmt->symbols, sym);
    sym->used = add_ptrlist (sym->used, (BYTE *)cur_stmt);
    return (sym);
    }
  

/*-h- SYMBOL *get_write_ap_sym (WRITE_AP *ap)
 *
 *      WRITE_AP    *ap     - action packet 
 *
 *      Get_write_ap_sym gets a symbol for ap by calling init_internal_const 
 *      with a data initialization record for ap.  Adds symbol to stmt symbols 
 *      list and adds stmt to symbol "used" list. Returns the symbol.
 *
 *  REVISION HISTORY:
 *
 *  15-Dec-89    ALEX   Added code for case of (el->flags & FAST_ADDR_RB).
 */

SYMBOL *get_write_ap_sym (WRITE_AP  *ap)
    {
    //this big chunk of memory is used to build of the real dinit record
    BYTE*	temp_dinit = NULL; //[MAX_DINIT_SIZE];
    WORD	ap_offset;
    WORD	*d_ptr = NULL, *str_ptr;
    DINIT       *di;
    DINIT       *real_di;
    DR_OFFSET   *dr;
    E_TERM      *e;
    E_LIST      *el;
    FP_LIST     *fp;      
    BOOL	is_set;
    COUNT       list_wd_len;
    TEXT	msg[80];
    BOOL	new_drec, need_dual; 

    COUNT       set_bit_len;
    COUNT       wd_len;
    WORD	*setptr, *listptr, *wd_str_ptr;
    COUNT       size;
    TEXT        *str;
    BYTE	str_len;
    WORD        wd_str_len, cntr;
    SYMBOL      *sym;

    WORD        loop_cnt, num_aps;
    DOUBLE      dval;
    FLOAT       fval;
    LWORD       lwval;

    /* make data initialization record in a temporary array on the stack
     * because we don't know what size it will be until it's done
     */

    if (gen_debug)
	printf ("%sCreating DI Record\n", indent_text (g_indent++));

    // Check for dual aps and initialize offsets
    // Note: As of R14.x.x, every AP has dual templates to support cross platform compatibility of vti files
    // num_aps = (ap->w_ap_flags & DUAL_AP) ? 2 : 1;
    num_aps = 2;

    //use dynamic memory allocation instead of static to ensure that temp_dinit
    //will be at a good memory location
    temp_dinit = (BYTE *)calloc(MAX_DINIT_SIZE, 1);
    //memset(temp_dinit, 0, MAX_DINIT_SIZE);

    di = (CAST_OK DINIT *) temp_dinit;
    di->typ = DI_CONST;
    di->len = 0;
    di->elem_type = ST_AP;
    di->option = (LWORD)ap->device; // save the tmid for this AP

    // Initialize d_ptr
    d_ptr = &(di->data[0]);
    
    for (loop_cnt = 0; loop_cnt < num_aps; loop_cnt++)
        {
        ap_offset = 0;
	if (gen_debug)
            printf ("%s- Creating AP template # %d\n",indent_text (g_indent), loop_cnt + 1);

	/* first thing in data init record is length of ap */

        //the return from init_new_dr will always ensure that the return pointer
        //is aligned on LWORD, so if we manipulate this pointer later, we need
        //to make sure it will always be aligned on LWORD
        d_ptr       = init_new_dr (di, &dr, d_ptr, ap_offset); 
        new_drec    = NO;
        
        //WORD pointer increase, now it's not aligned on LWORD
        if (!loop_cnt)
            *d_ptr++    = ap->length/2;  /* tms need length in words */
        else 
            *d_ptr++    = AP_SWAPS(ap->length/2);  /* tms need length in words */
        
        if (gen_debug)
            printf ("%s- Initializing ap length %d at ap offset %d\n",
                    indent_text (g_indent), ap->length, ap_offset);
        
        ap_offset  += sizeof (WORD);
        //update is to increase the length
        update_di_dr (di, dr, sizeof (WORD));
        
        /* now walk through the rest of the function packets in the ap */
        
        if (ap->fp_list)
            {
            for (fp = ap->fp_list->next; fp; fp = fp->next)
                {
                /* put in opcode */
                
                if (new_drec)
                    {
                    //create a new data record, if d_ptr is not aligned on LWORD, make it aligned;
                    //by doing this, we need to increase di->len
                    if (((LWORD)d_ptr) & (sizeof(LWORD) - 1))
                        {
                        di->len += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1));
                        d_ptr += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1)) >> 1;
                        }

    		    // Create a new dr_offset record
		    // The dr_offset header contains data in native endian format
		    // The data portion on the second template will be swapped in oppposite endian format
                    d_ptr       = init_new_dr (di, &dr, d_ptr, ap_offset);
                    new_drec    = NO;
                    }   
                
                if (gen_debug)
                    printf ("%s- Initializing opcode %d at ap offset %d\n",
                            indent_text (g_indent), (int)fp->opcode, ap_offset);
                
                if (!loop_cnt)  // Swap endian on 2nd loop
                    *d_ptr++    = (WORD) fp->opcode;
                else
                    *d_ptr++    = AP_SWAPS((WORD) fp->opcode);
                
                ap_offset  += sizeof (WORD);
                update_di_dr (di, dr, sizeof (WORD));
                
                /* walk through expression list and put in any constant expressions
                 * provided el->flags <> VD_DATA (front end could pass strings by ref)
                 */
                
                if (fp->elist)
                    {
                    for (el = fp->elist; el; el = el->next)
                        {
                        e = el->expr;
                        if (is_const (e->e_type) && ((el->flags & VD_DATA) == NO))
                            {
                            if (new_drec)
                                {
                                //create a new data record, if d_ptr is not aligned on LWORD, make it aligned;
                                //by doing this, we need to increase di->len
                                if (((LWORD)d_ptr) & (sizeof(LWORD) - 1))
                                    {
                                    di->len += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1));
                                    d_ptr += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1)) >> 1;
                                    }

			        // Create a new dr_offset record  
				// The dr_offset header contains data in native endian format
				// The data portion on the second template will be swapped in oppposite endian format
                                d_ptr       = init_new_dr (di, &dr, d_ptr, ap_offset);
                                new_drec    = NO;
                                }

                            switch (simple_type(e->typ.base_typ))
                                {
                                case ST_BOOLEAN:
                                case ST_WORD: 
                                case ST_SHORT: 
                                case ST_PIN: 
                                case ST_PIN_GROUP: 
                                    if (!loop_cnt)  // Swap endian on 2nd loop
                                        *d_ptr++ = (WORD) e->value.vals.val;
                                    else 
                                        *d_ptr++ = AP_SWAPS((WORD) e->value.vals.val);
                                    size = sizeof (WORD);
                                    break;
                                    
                                case ST_LWORD:
                                case ST_INTEGER:
                                    if (!loop_cnt)  // Swap endian on 2nd loop
                                        alignAssignLong ((VOID *)d_ptr, (LWORD)e->value.vals.val);
                                    else
                                        alignAssignLong ((VOID *)d_ptr, AP_SWAPL((LWORD)e->value.vals.val));

                                    d_ptr += (sizeof(LWORD)/sizeof(WORD));
                                    size   = sizeof (LWORD);
                                    break;
                                    
                                case ST_FLOAT: 
                                    if (!loop_cnt)  // Swap endian on 2nd loop
                                        alignAssignFloat((VOID *)d_ptr, (FLOAT)e->value.vals.dn);
                                    else
                                        {
                                        fval = ((FLOAT)e->value.vals.dn);
                                        fval = AP_SWAPF(fval);
                                        alignAssignFloat((VOID *)d_ptr, fval);
                                        }
                                        
                                    d_ptr += (sizeof(FLOAT)/sizeof(WORD)); 
                                    size   = sizeof (FLOAT);
				break;
                                
                                case ST_DOUBLE:
                                    if (!loop_cnt)  // Swap endian on 2nd loop
                                        alignAssignDouble((VOID *)d_ptr, (DOUBLE)e->value.vals.dn);
                                    else
                                        {
                                        dval = ((DOUBLE)e->value.vals.dn);
                                        dval = AP_SWAPD(dval);
                                        alignAssignDouble((VOID *)d_ptr, dval);
                                        }
                                    
                                    d_ptr += (sizeof(DOUBLE)/sizeof(WORD));
                                    size   = sizeof (DOUBLE);
                                    break; 

                                case ST_STRING:
                                    str_len = e->value.vals.str.slen;
				    wd_len = walign(str_len) / sizeof(WORD);
                                    wd_str_ptr = (WORD*)e->value.vals.str.sptr;
                                    wd_str_len = (str_len << 8) + str_len;

				    *d_ptr++ = wd_str_len;

				    if( !loop_cnt ) {  // Swap endian on 2nd loop
					for (cntr = 0; cntr < wd_len; cntr++)
					    {    	   
					    *d_ptr++ = *wd_str_ptr++;
					    }

					if (str_len < walign (str_len))  // set last byte of odd len strings to 0
					    {
					    str = (TEXT *)d_ptr - 1; // point to the last byte
					    *str = 0;
					    }
				    } else {
					for (cntr = 0; cntr < wd_len; cntr++)
					    {    	   
					    *d_ptr++ = AP_SWAPSTR( *wd_str_ptr++ );
					    }

					if (str_len < walign (str_len))  // set last byte of odd len strings to 0
					    {
					    str = (TEXT *)d_ptr - 2; // point to the last byte (after byte swapping)
					    *str = 0;
					    }
				    }

				    // Update the d_ptr and size
                                    size = sizeof(WORD) + walign(str_len);
                                    break; 
                                    
                                case ST_SET:
                                    set_bit_len = (COUNT) el->size;   
                                    /* size action pkt needs */
                                    wd_len  = bit_to_word (set_bit_len); 
                                    setptr = adjust_set_const(
					e->value.vals.set.setlen,
					e->value.vals.set.setptr,
				        e->value.vals.set.extend,
					set_bit_len);

                                    if (e->value.vals.set.extend)
                                        set_bit_len += 0x8000;
                                    
				    //fprintf(stderr, "Debug: %s::%s: swapping the set len (%d)\n", __FILE__, __FUNCTION__, set_bit_len);
				    if (!loop_cnt)  // Swap endian on 2nd loop
                                        *d_ptr++ = set_bit_len;
                                    else
                                        *d_ptr++ = AP_SWAPS(set_bit_len);
                                        
                                    for (cntr = 0; cntr < wd_len; cntr++)
                                        {	
					// ENDIAN_ISSUE: do we need to swap SET which is represented as an array of BYTEs
					if (!loop_cnt)
					    *d_ptr++ = *setptr++;
					else
					    {
					    *d_ptr++ = AP_SWAPS(*setptr);
					    setptr++;
					    }
                                        }
                                        
                                    size = (wd_len * sizeof (WORD))
                                        + sizeof (set_bit_len);
                                    break;

                                case ST_LIST: 
                                case ST_PIN_LIST: 
                                    list_wd_len = e->value.vals.list.list_len;  
                                    listptr = e->value.vals.list.listptr;

                                    if (!loop_cnt)  // Swap endian on 2nd loop
                                        *d_ptr++ = list_wd_len;
                                    else
                                        *d_ptr++ = AP_SWAPS(list_wd_len);
                                        
                                    for (cntr = 0; cntr < list_wd_len; cntr++)
                                        {
                                        if (!loop_cnt)  // Swap endian on 2nd loop
                                            *d_ptr++ = *listptr++;
                                        else 
                                            *d_ptr++ = AP_SWAPS(*listptr++);
                                        }
                                    size = (list_wd_len * sizeof (WORD)) 
					+ sizeof (list_wd_len);
                                    break;
                                    
                                default: 
                                    sprintf (msg, 
                                             "bad constant: %ld (get_write_ap_sym)",
                                             e->typ.base_typ);
                                    g_panic (msg);
                                    break;
                                }
                            
                            if (gen_debug)
                                printf ("%s- Initializing %d bytes for a constant of base type %d at ap offset %d\n",
                                        indent_text (g_indent), size, (int)simple_type(e->typ.base_typ), ap_offset);
                            ap_offset  += size;
                            update_di_dr (di, dr, size);
                            }
                        else if (el->flags & FAST_ADDR_RB) 
                            { 
                            size = 2 * sizeof (LCOUNT);  /* for size and address */
                            if (gen_debug)
                                printf (
                                    "%s- Skipping %d bytes for read-back addr at ap offset %d\n",
                                    indent_text (g_indent), size, ap_offset);
                            ap_offset  += size;
                            new_drec    = YES; 
                            }
                        else if (el->flags & VD_DATA) 
                            { 
                            size = sizeof (LCOUNT);
                            if (gen_debug)
                                printf (
                                    "%s- Skipping %d bytes for VD at ap offset %d\n",
                                    indent_text (g_indent), size, ap_offset);
                            ap_offset  += size;
                            new_drec    = YES; 
                            }
                        else  /* set, array, or simple */
                            {  
                            is_set = is_set_type(e->typ.base_typ);
                            if (is_set)
                                {  
                                set_bit_len = (COUNT) el->size; 
                                /* size action pkt needs */
                                if (!loop_cnt)  // Swap endian on 2nd loop
                                    *d_ptr++    = set_bit_len;
                                else
                                    *d_ptr++    = AP_SWAPS(set_bit_len);

                                size	= sizeof (WORD);
                                if (gen_debug)
                                    printf (
                                        "%s- Init %d bytes for setlen at ap offset %d\n",
                                        indent_text (g_indent), size, ap_offset);
                                ap_offset += size;
                                update_di_dr (di, dr, size);
                                size = bit_to_word (set_bit_len) * sizeof (WORD);
                                if (gen_debug)
                                    printf (
                                        "%s- Skipping %d bytes for set at offset %d\n",
					indent_text (g_indent), size, ap_offset);
                                }
                            else
                                {
                                size = (COUNT) b_size_expr (e);
                                if (gen_debug)
                                    printf (
                                        "%s- Skipping %d bytes for expr at offset %d\n",
					indent_text (g_indent), size, ap_offset); 
                                }
                            ap_offset  += size;
                            new_drec    = YES;
                            }
                        } /* end_for */
                    } /* end_if fp->elist */
                else
                    {
                    /* The fp->elist pointer was NULL */
                    }
                } /* end_for */ 
            } /* end_if ap->fp_list */
        else
            {
            /* The ap->fp_list pointer was NULL */
            }
        
        // To this point, every Offset/Data pair should start on LWORD boundaries;
        // Pad the last pair if needed.
        if (((LWORD)d_ptr) & (sizeof(LWORD) - 1))
            {
            di->len += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1));
            d_ptr += (sizeof(LWORD) - ((LWORD)d_ptr) & (sizeof(LWORD) - 1)) >> 1;
            }
	    
	//this is equivalent to dr->data[btow[dr->len)] = 0;
	//Note: This record terminator is very important. It signals the end of the DINIT record.
	//evtc/tc relies on this record terminator when processing DINIT record
	*( (CAST_OK LWORD*)&di->data[btow (di->len)] ) = 0;	/* record terminator*/
	di->len += sizeof (LWORD);
	d_ptr += sizeof(LWORD)/sizeof(WORD); // point to the next template to be filled out
        }

    /* make sure we didn't overflow our dinit space */

    if (di->len > MAX_DINIT_SIZE)
	{
	sprintf (msg, "dinit size of %d too large (get_write_ap_sym)", (int)di->len);
	g_panic (msg);
	}

    if (gen_debug)
	dump_dinit(di);

    /* get symbol for action packet and add it to stmt symbols list;
     * add stmt to symbol's used list.
     */

    real_di = (CAST_OK DINIT *) calloc (1, sizeof (DINIT_H) + di->len);
    memcpy ((BYTE *)real_di, (BYTE *)di, sizeof (DINIT_H) + (WORD) di->len);

    sym		 = init_internal_const ((ap->length * num_aps), real_di);
    cur_stmt->symbols   = add_symbol_list (cur_stmt->symbols, sym);
    sym->used = add_ptrlist (sym->used, (BYTE *)cur_stmt);

    if (gen_debug)
	printf ("%s- New symbol offset: %d (%xH)\n",indent_text (g_indent), 
		(int)sym->offset, (unsigned int)sym->offset);

    if (gen_debug)  
	{
	printf ("\n");
	g_indent--;
	}

    //free memory
    free(temp_dinit);
    return (sym); 
    }

/*-h- VOID update_di_dr (DINIT *di, DR_OFFSET *dr, WORD increment, BOOL swap)
 *
 *      DINIT       *di     - current data initialization record
 *      DR_OFFSET   *dr     - data record 
 *      WORD	inc     - amount to increment lengths by
 *
 *      Update_di_dr addes increment to di->len and dr->len.
 */

VOID update_di_dr (DINIT *di, DR_OFFSET *dr, WORD inc)
    {
    di->len += inc;
    dr->len += inc;
    }
