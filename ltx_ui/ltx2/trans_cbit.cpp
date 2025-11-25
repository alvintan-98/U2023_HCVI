/*
 *  trans_cbit.c - Stubs and implementations of cbit translation routines
 *
 *  Revision History:
 *
 *      05-15-2009    ken     Created
 */
#include "include/trans_cbit.h"

#include <string.h> 
                                             
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"  
#include "include/trans_expr.h"
#include "include/translator.h"
#include "include/translator_defs.h"
#include "include/globals.h"
#include "include/lex.h"
#include "/vobs/testscape/Extm/extm_opcodes.h"
#include "include/trans_extm.h"

BOOL         cbit_dbg_print = FALSE;
BOOL         cbit_dbg_rtn_print = FALSE;
LWORD        cbit_status = 0;   // If error condition is in effect so all output is commented
LWORD        cbit_set_flag = 0;

unsigned long long cbit_extm_common_flag1, cbit_extm_common_flag2;

void xlt_close_cbit__( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    fprintf (prgf, "%s%sCBIT.Close(%s);\n", tm_indent_string, cbit_status ? "//":"",
             extm_digital_chan_txt );
    
    return;
    }

void xlt_open_cbit__( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    fprintf (prgf, "%s%sCBIT.Open(%s);\n", tm_indent_string, cbit_status ? "//":"",
             extm_digital_chan_txt );
    
    return;
    }

void xlt_read_cbit__( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;
    PROC *proc_ptr = 0;
    ARG_LIST *args = 0;
    STMT *continue_s = s->cont;
    char *lval_ptr = 0;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    // The continuation statement had better be an extm read array!
    
    proc_ptr = &continue_s->typ.proc;
    args = proc_ptr->args;
    lval_ptr = translate_single_arg(args);

    fprintf (prgf, "%s%s%s = CBIT.ReadBooleanStatus(%s, UTL_VOID);\n", tm_indent_string, cbit_status ? "//":"",
             lval_ptr, extm_digital_chan_txt );
    
    return;
    }


void xlt_set_cbit_set( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    if(cbit_extm_common_flag2 == 0)
	{
        fprintf (prgf, "%s%sCBIT.Set(%s, %s);\n", tm_indent_string, cbit_status ? "//":"",
                 extm_digital_chan_txt, xlt_fp->elist->next->next->expr_str );


/*         if(fp_set_cbit_set.flags & flag_set_cbit_set_toset) */
/*             { */
/*             if( (size_used + (256*2) + 8) > current_size) */
/*                 { */
/*                 while( (size_used + (256*2) + 8) > current_size) */
/*                     current_size *= 2; */
/*                 if( (global_buff_back.bptr = (char*)realloc(global_buff_back.bptr, current_size)) == NULL) */
/*                     return CBIT_OUT_OF_MEMORY_STS; */
/*                 global_buff.bptr = global_buff_back.bptr + size_used; */
/*                 } */
/*             fp_set_cbit_set.toset= (word *)global_buff.bptr; */
/*             get_set_data(&fp_set_cbit_set.toset_len, fp_set_cbit_set.toset); */
/*             global_buff.bptr += 256*2; */
/*             size_used += 256*2; */
/*             if(size_used & 7) */
/*                 { */
/*                 global_buff.bptr += 8-(size_used & 7); */
/*                 size_used += 8-(size_used & 7); */
/*                 } */
/* #ifdef EXTM_DEBUG */
/*             for(i=0; i<fp_set_cbit_set.toset_len; i++) */
/*                 printf("fp_set_cbit_set.toset[%d] = [%d]\n", i, fp_set_cbit_set.toset[i].GetValue(1)); */
/* #endif */
/*             } */
/* #ifdef EXTM_DEBUG */
/*         printf("\nnum_chans_1 = %d;\n", num_chans_1); */
/*         printf("chan_list_cnt = %d;\n", chan_list_cnt); */
/*         printf("num_chan_per_site = %d;\n", num_chan_per_site); */
/*         printf("num_pins = %d;\n", num_pins); */
/* #endif */
/*         sts = set_cbit_set_s(pgid1, &fp_set_cbit_set); */
/*         // IMPORTANT, pgid cannot be deallocated */
/*         // if(pgid1.Valid ()) */
/*         // { */
/*         // 	if(pgid1.IsGroup ()) */
/*         // 		ev_PG_Deallocate ((int) pgid1); */
/*         // } */
     }        
     return;
    }

void xlt_set_cbit_list( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    if(cbit_extm_common_flag2 == 0)
	{
        fprintf (prgf, "%s%sCBIT.Set(%s, %s);\n", tm_indent_string, cbit_status ? "//":"",
                 extm_digital_chan_txt, xlt_fp->elist->next->next->next->expr_str );
        }
/* 	if(cbit_extm_common_flag2 == 0) */
/* 	{ */
/* 		if(fp_set_cbit_set.flags & flag_set_cbit_set_toset) */
/* 		{ */
/* 			if( (size_used + (256*2) + 8) > current_size) */
/* 			{ */
/* 				while( (size_used + (256*2) + 8) > current_size) */
/* 					current_size *= 2; */
/* 				if( (global_buff_back.bptr = (char*)realloc(global_buff_back.bptr, current_size)) == NULL) */
/* 					return CBIT_OUT_OF_MEMORY_STS; */
/* 				global_buff.bptr = global_buff_back.bptr + size_used; */
/* 			} */
/* 			fp_set_cbit_set.toset= (word *)global_buff.bptr; */
/* 			get_set_data(&fp_set_cbit_set.toset_len, fp_set_cbit_set.toset); */
/* 			global_buff.bptr += 256*2; */
/* 			size_used += 256*2; */
/* 			if(size_used & 7) */
/* 			{ */
/* 				global_buff.bptr += 8-(size_used & 7); */
/* 				size_used += 8-(size_used & 7); */
/* 			} */
/* #ifdef EXTM_DEBUG */
/* for(i=0; i<fp_set_cbit_set.toset_len; i++) */
/* 	printf("fp_set_cbit_set.toset[%d] = [%d]\n", i, fp_set_cbit_set.toset[i].GetValue(1)); */
/* #endif */
/* 		} */
/* #ifdef EXTM_DEBUG */
/* printf("\nnum_chans_1 = %d;\n", num_chans_1); */
/* printf("chan_list_cnt = %d;\n", chan_list_cnt); */
/* printf("num_chan_per_site = %d;\n", num_chan_per_site); */
/* printf("num_pins = %d;\n", num_pins); */
/* #endif */
/* 		sts = set_cbit_set_s(pgid1, &fp_set_cbit_set); */
/* 		// IMPORTANT, pgid cannot be deallocated */
/* 		// if(pgid1.Valid ()) */
/* 		// { */
/* 		// 	if(pgid1.IsGroup ()) */
/* 		// 		ev_PG_Deallocate ((int) pgid1); */
/* 		// } */
    
     return;
    }

void xlt_set_cbit_pin( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST* xlt_fp )
    {
    XLT_E_LIST  *xel_tmp;

    xel_tmp = xlt_fp->elist;
    cbit_extm_common_flag1 = *(unsigned long long *)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
    cbit_extm_common_flag2 = *(unsigned long long*)(&xel_tmp->expr->value.vals.dn);
    xel_tmp = xel_tmp->next;
        

    if(cbit_extm_common_flag2 == 0)
	{
        fprintf (prgf, "%s%sCBIT.Set(%s, %s);\n", tm_indent_string, cbit_status ? "//":"",
                 extm_digital_chan_txt, extm_digital_chan_txt2 );
        }
    
/* 	if(cbit_extm_common_flag2 == 0) */
/* 	{ */
/* 		if(fp_set_cbit_set.flags & flag_set_cbit_set_toset) */
/* 		{ */
/* 			if( (size_used + (256*2) + 8) > current_size) */
/* 			{ */
/* 				while( (size_used + (256*2) + 8) > current_size) */
/* 					current_size *= 2; */
/* 				if( (global_buff_back.bptr = (char*)realloc(global_buff_back.bptr, current_size)) == NULL) */
/* 					return CBIT_OUT_OF_MEMORY_STS; */
/* 				global_buff.bptr = global_buff_back.bptr + size_used; */
/* 			} */
/* 			fp_set_cbit_set.toset= (word *)global_buff.bptr; */
/* 			get_set_data(&fp_set_cbit_set.toset_len, fp_set_cbit_set.toset); */
/* 			global_buff.bptr += 256*2; */
/* 			size_used += 256*2; */
/* 			if(size_used & 7) */
/* 			{ */
/* 				global_buff.bptr += 8-(size_used & 7); */
/* 				size_used += 8-(size_used & 7); */
/* 			} */
/* #ifdef EXTM_DEBUG */
/* for(i=0; i<fp_set_cbit_set.toset_len; i++) */
/* 	printf("fp_set_cbit_set.toset[%d] = [%d]\n", i, fp_set_cbit_set.toset[i].GetValue(1)); */
/* #endif */
/* 		} */
/* #ifdef EXTM_DEBUG */
/* printf("\nnum_chans_1 = %d;\n", num_chans_1); */
/* printf("chan_list_cnt = %d;\n", chan_list_cnt); */
/* printf("num_chan_per_site = %d;\n", num_chan_per_site); */
/* printf("num_pins = %d;\n", num_pins); */
/* #endif */
/* 		sts = set_cbit_set_s(pgid1, &fp_set_cbit_set); */
/* 		// IMPORTANT, pgid cannot be deallocated */
/* 		// if(pgid1.Valid ()) */
/* 		// { */
/* 		// 	if(pgid1.IsGroup ()) */
/* 		// 		ev_PG_Deallocate ((int) pgid1); */
/* 		// } */
    
     return;
    }





void  trans_cbit ( FILE *prgf, FILE *hdrf, FILE *procf, STMT *s, XLT_FP_LIST *xlt_fp)
    {
    XLT_FP_LIST *fp_ptr;
    XLT_E_LIST  *xel_tmp;
    XLT_EXTM_FPTR  fptr;
    int          f_idx = 0, total_chans = 0;
    char        *sys_txt;
    
    cbit_status = 0;  //Starts out OK

    for (fp_ptr = xlt_fp ; fp_ptr; fp_ptr = fp_ptr->next)
        {
        if (cbit_dbg_print)
            fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));

        cbit_set_flag = 0;
    
        // Translate channel and pin expressions
        if ((fp_ptr->opcode < 1000) && (fp_ptr->opcode > TM_MAX_GLOBAL_OP))
            {
            trans_digital_sys(prgf, hdrf, procf, s, fp_ptr, &total_chans);

            // Check for 'on site' phrase
            if (fp_ptr->opcode == 82)
                {
                LWORD chkval = fp_ptr->elist->expr->value.vals.val;
                if ((chkval & 0xfffffffc) == 0xfffffffc)
                    {
                    sprintf (extm_digital_chan_txt, "%s", xlt_fp->elist->next->next->expr_str);
                    cbit_set_flag = chkval;
                    }
                }
            }
    
        switch (fp_ptr->opcode)
            {
            case 32770:  /* close_cbit__ */
                xlt_close_cbit__(prgf, hdrf, procf, s, fp_ptr);
                break;
            case 32769:  /* open_cbit__ */
                xlt_open_cbit__(prgf, hdrf, procf, s, fp_ptr);
                break;
            case 32774:  /* read_cbit__ */
                xlt_read_cbit__(prgf, hdrf, procf, s, fp_ptr);
                break;
            case 32771:  /* set_cbit_set */
                xlt_set_cbit_set(prgf, hdrf, procf, s, fp_ptr);
                break;
            case 32772:  /* set_cbit_list */
                xlt_set_cbit_list(prgf, hdrf, procf, s, fp_ptr);
                break;
            case 32773:  /* set_cbit_pin */
                xlt_set_cbit_pin(prgf, hdrf, procf, s, fp_ptr);
                break;
            }
       if (fp_ptr->opcode == EXTM_EOAP)
            if (cbit_dbg_print)
                fprintf (prgf, "\t\tFP opcode = EXTM_EOAP (end of action packet)\n");
            else
                {
                if (cbit_dbg_print)
                    fprintf (prgf, "\t\tFP opcode = %d\n", int(fp_ptr->opcode));
                for (xel_tmp = fp_ptr->elist; xel_tmp; xel_tmp = xel_tmp->next)
                    if (cbit_dbg_print)
                        fprintf (prgf, "\t\t\t Arg = %s\n", xel_tmp->expr_str);
                }
        if (cbit_dbg_print)
            fprintf (prgf, "\n\n");
        }
    }

