/* DPM_UCODE.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  96-04-16    Ken     SPR - 8658 - Removed expr stuff from DPM_UCODE get_dp_addr
 *  96-03-14    Ken     Added sts to the convert_lbl_term call
 *  96-01-26    dano    Changed parameter on get_ucode from VOID *& to VOID *
 *  95-11-28    jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766.
 *  03-02-94    Leo     DPM_UCODE::print: fixed to print the correct number of
 *                      words. It used to print 2 words and blank out the third if
 *                      cmf_test. Now prints the first and blanks the second.
 *  04-07-93    Ken     Disallowed expressions in DPM ucode.
 *  03-04-93    Ken     Moved expression table handling to use/unuse instead of parse
 *  01-24-92    Ken     Added support for spg block labels
 *  12-13-91    Ken     Changed pe->cpm_or_dpm to use label types instead of bool
 *                      Changed get_addr to check for integer constant
 *  09-06-91    EYM     Added object_file_mcode() method.
 *  06-27-91    Ken     Used pat_need instead of if !found
 *  06-14-91    Ken     Put if() around print statements... controlled by -dq
 *  06-13-91    Ken     Reorganized so all dpm_ucode methods are in this file
 *  06-12-91    Ken     Renamed to dpm_ucode.cxx from vectors.cxx
 *  06-11-91    Ken     Removed misc print stmts & 'struct' 
 *  06-09-91    JHP     Changed resize_use() to accept the size of the varying 
 *                      data area w/out the use_set.  This is used to correctly 
 *                      copy the old data area to the new one
 *  06-04-91    EYM     Changed ?*UCODE to ?*UCODE_TYP for type definitions
 *  06-04-91    JHP     Changed parse to give an error if there is no pattern
 *                       header
 *                      Added resize_use() method that resizes the use set when
 *                       it needs to grwo
 *  03-15-91    Ken     Created file to hold methods for pattern vectors
 *******************************************************************************
 */

 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/wcm.hxx"
#include "include/dpm_vector.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_stmt.hxx"
#include "include/sts.hxx"
#include "include/list.hxx"
#include "include/pat_expr.hxx"
#include "include/lbl_term.hxx"
#include "include/pat_util.hxx"

IMPORT (lbl_expr)    VOID convert_lbl_term(LBL_TERM  *term, E_REF_LIST &er, struct CPM_VECT_USE_INFO *ui, STS &sts);
IMPORT (lbl_expr)    LBL_TERM    *get_lbl_expr(STS &sts);
IMPORT (lbl_expr)    LBL_TERM    *lbl_tree( LEX_VAL ty, COUNT pos, LBL_TERM *l, LBL_TERM *r, STS &sts);
IMPORT (lbl_expr)    LBL_TERM    *fill_int_lbl_term(INT val, STS &sts);
IMPORT (pat_util)    LEX_VAL      get_fmt_tok(WORD spc_ok);
IMPORT (pat_util)    BOOL         get_state(BOOL    mem, STS &sts);
IMPORT (pat_util)    LWORD        get_flag_name(STS &sts);
IMPORT (pat_util)    LWORD        get_mode_name(STS &sts);
IMPORT (pat_util)    WORD         int_cond_val[];
IMPORT (pat_util)    WORD         normal_cond_val[];
IMPORT (main)        BOOL         debug_sq;
IMPORT (main)        BOOL         cmf_test;


extern "C" {
IMPORT (subs)        BOOL            found(LEX_VAL t);
IMPORT (subs)        COUNT           next_pos();
IMPORT (subs)        BOOL            found_id(const char *id);
IMPORT(expr)         E_TERM         *get_simple_expr(TDEF, WORD );
}

/*-h-VOID DPM_UCODE::get_dp_addr(COUNT offset, STS &sts)
 *
 *      COUNT       offset      - offset from the returned adr
 *      STS         &sts        - status class for errors
 *
 *      Get_addr calls get_lbl_expr to evaluate an expression in the 
 *      burst field of a vector.  The argument offset is used for the
 *      cases where the stored value is offset from the expression value.
 */
VOID DPM_UCODE::get_dp_addr (COUNT offset, STS &sts)
    {
    PSYM_CONST     *p_con;
    LBL_TERM      *expr; 
    COUNT       pos;                               
    INT         abs_offset;
    LCOUNT          ival;

    abs_offset = ((offset) < 0 ? -(offset) : (offset));
    pos = next_pos();

    expr = get_lbl_expr(sts);                               
    if (!sts.ok())  return;  //------------------ ERROR EXIT -------------->

//  Check for special cases

    //
    // SPECIAL CASE 1: Term is an integer constant - set burst_count & return
    //
    if (expr->type() == L_ICON)
        {               
        p_con = (PSYM_CONST *)expr->symbol()->val;
        ival = p_con->int_val(sts);
        if (!sts.ok ()) return; //-------- ERROR EXIT -------->
        if (ival > 255 || ival < 2)
            {
            sts.error(BAD_VCTR_FMT,"Can only rpt for a count of 2-255");
            return;
            }
        burst_count = ival + offset;   
        expr = 0;
        return;
        }

    else
        {
        sts.error (BAD_VCTR_FMT, "Expressions are NOT allowed in DPM vectors\n");
        return;
        }
    }

/*-h-  VOID DPM_UCODE::print (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print the contents of the DPM ucode.  
 *
 *      NOTE: Eventually this should back compile the code.
 *
 */

VOID DPM_UCODE::print (STRM &strm, STS &)
    {
    WORD        *w_code       = (WORD *)this;
                                                      
    strm.printf(".......................... D P M   M I C R O C O D E .................\n");
    strm.printf("\t\t");
    strm.printf(" %04x", w_code[0]);
    if (!cmf_test)
        strm.printf(" %04x", w_code[1]);
    else   
        strm.printf(" ****");
    strm.printf("\n\n");
    }

/*-h- UCODE PROCESSING MACROS
 *
 *  Used to condense the listing of the ucode parsing.  90% of the 
 *  opcodes use this macro.
 */
#define CHECK_1                     \
    if (type1)                      \
        goto multi_1_error;         \
    type1 = YES;                    


/*-h-VOID DPM_UCODE::get_ucode(VOID *use_info, STS &sts)
 *
 *      VOID       *use_info   - general purpose temporary storage for the 'use'
 *                                  section of the compilation
 *      STS         &sts        - status class for errors
 *
 *      Get_ucode parses the DPM ucode section of a vector.  It fills in the 
 *      microcode bits, and stores addtional [non-vector] information in the
 *      use_info structure.  The name & type of defined labels goes in this
 *      area.
 */
VOID DPM_UCODE::get_ucode(VOID *use_info, STS &sts)
    {
    BOOL    burst_seen;
    BOOL    first;
    WORD    *debug_code;
    LWORD   value = 0;
    debug_code = (WORD *)this;
    burst_seen = NO;      
    first = YES;
    DPM_VECT_USE_INFO *ui = (DPM_VECT_USE_INFO *)use_info;

    ui->type = NO_LTYPE;  // Preset to no label
    ui->spg_sym = 0;      // Should never be an spg symbol here
    do 
        {                           
data_ucode:
        if (found_id("rpt"))
            {                 
            first = NO;
            if (burst_seen)
                sts.error (BAD_VCTR_FMT, "Only one rpt instruction on a line allowed\n");
            burst_seen = YES;
            get_dp_addr(-3, sts);
            if (!sts.ok())  return;  //------------------ ERROR EXIT -------------->
            burst = YES;
            }                                                         
        else if (found_id("nop"))
            {
            first = NO;
            }
        else if (first && found(L_IDENT))
            {             
            first = NO;    
/* BOBG: Commented out O_COUNT_LABEL so other compiler code will compile.
            if (found(O_COUNT_LABEL))
                ui->type = CYCLE_LTYPE;
            else
                {
                if (!pat_need(O_COLON, sts))
                    return;
                ui->type = DPM_LTYPE;
                }
*/
            strcpy (ui->label, curval.vals.id);
            goto data_ucode;
            }        
        }
    while (found(O_COMMA));
              
    if (debug_sq)   
        printf("final data microcode = %04x %04x\n",debug_code[0],debug_code[1]);

    } 

/*-h- LCOUNT DPM_UCODE::object_file_mcode (STRM &obj, STS & sts)
 *
 *  STRM     & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes dpm vector microcode into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT DPM_UCODE::object_file_mcode (STRM &obj, STS & sts)
    {            
    obj.write(this, sizeof(DPM_UCODE_ENTRY) , sts);
    if(!sts.ok())
        return(0);

    return(sizeof(DPM_UCODE_ENTRY));
    }

