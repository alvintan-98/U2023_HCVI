/* CPM_UCODE.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  96-07-15	Ken	Re-enabled the rpt 1 checks
 *  96-03-29    Ken     Disabled the check for rpt 1 until the checkers
 *                           are brought up to date.  [!SPR 5584]
 *                           NOTE: Removed using RPT_1_FIX ifdefs
 *  96-01-25    Ken     Added check for rpt count less than 2 [SPR 5584]
 *                           o If literal or constant check range
 *                           o If expression encode with O_RPT_SUBTRACT
 *  95-11-28    jfs     Changed calls to PSYM_CONST::int_val() to pass sts and handle
 *                         error returns for SPR 6766.
 *  02-17-94    Leo     Added include of subs.h to get access to next_tok. It was
 *                      not needed before because the prototype had been in lex.h.
 *  04-07-93    Ken     Added ssd capability
 *  04-12-93    alb     Circular label problem: store label in get_ucode so it is 
 *                      accessible to lbl_ufactor for comparison. Defined
 *                      get_current_lable (), current_label buffer. 
 *  04-07-93    Ken     Fixed problem where literal rpt value was an expression
 *  04-05-93    Ken     Fixed bug in CPM_UCODE::get_cond_name 
 *  01-24-92    Ken     Added support for spg block labels
 *  12-24-91    JHP     Changed CPM_UCODE::print to print out the expression 
 *                      list itself rather than the list index
 *  12-16-91    JHP     Changed f_strm to strm
 *  09-06-91    EYM     Added object_file_mcode() method.
 *  06-27-91    Ken     Used pat_need instead of if !found
 *  06-14-91    Ken     Put if() around print statements... controlled by -dq
 *  06-13-91    Ken     Reorganized so all cpm_ucode methods are in this file
 *  06-12-91    Ken     Renamed to cpm_ucode.cxx from vectors.cxx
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
#include "include/cpm_vector.hxx"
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
#include "include/subs.h"

IMPORT (lbl_expr)    LBL_TERM    *get_lbl_expr(STS &sts);
IMPORT (lbl_expr)    LBL_TERM    *lbl_tree( LEX_VAL ty, COUNT pos, LBL_TERM *l, LBL_TERM *r, STS &sts);
IMPORT (lbl_expr)    LBL_TERM    *fill_int_lbl_term(INT val, STS &sts);
IMPORT (lbl_term)    VOID         lbl_term_to_eref(LBL_TERM *expr, CPM_UCODE *microcode, struct CPM_VECT_USE_INFO *ui, STS &sts);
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

PRIVATE TEXT current_label[MAX_TC_NAME_LEN + 1];

/*-h- DEF_TAB ccode_tab[]  legal control pattern instructions
 */
DEF_TAB ccode_tab[] = { 
    {"\03dc1",  DP_OP_DC1},
    {"\03dc2",  DP_OP_DC2},
    {"\03dc3",  DP_OP_DC3},
    {"\03dc4",  DP_OP_DC4},
    {"\03jmp",  DP_OP_JMP},
    {"\03jsr",  DP_OP_JSR},
    {"\03laa",  DP_OP_LAA},
    {"\03lc1",  DP_OP_LC1},
    {"\03lc2",  DP_OP_LC2},
    {"\03lc3",  DP_OP_LC3},
    {"\03lc4",  DP_OP_LC4},
    {"\03mda",  DP_OP_MDA},
    {"\03nop",  DP_OP_NOP},
    {"\03pop",  DP_OP_POP},
    {"\03prs",  DP_OP_PRS},
    {"\03ret",  DP_OP_RET},
    {"\03rpt",  DP_OP_RPT},
    {"\03sap",  DP_OP_SAP},
    {"\03sdp",  DP_OP_SDP},    
    {"\03set",  DP_OP_SET},
    {"\03shd",  DP_OP_SHD},
    {"\03sm0",  DP_OP_SM0},
    {"\03sm1",  DP_OP_SM1},
    {"\03sms",  DP_OP_SMS},
    {"\03wcm",  DP_OP_WCM},
    {"\04cjmp", DP_OP_CJMP},
    {"\04cjsr", DP_OP_CJSR},
    {"\04cond", DP_OP_COND},
    {"\04cret", DP_OP_CRET},
    {"\04decr", DP_OP_DECR},
    {"\04flag", DP_OP_FLAG},    
    {"\04jmps", DP_OP_JMPS}, 
    {"\04jsri", DP_OP_JSRI},
    {"\04ldal", DP_OP_LDAL},
    {"\04ldau", DP_OP_LDAU},
    {"\04loop", DP_OP_LOOP},
    {"\04mode", DP_OP_MODE},
    {"\04pxdl", DP_OP_PXDL},
    {"\04pxdu", DP_OP_PXDU},
    {"\04sdpe", DP_OP_SDPE},
    {"\04sloc", DP_OP_SLOC},
    {"\04smpg", DP_OP_SMPG},
    {"\04smsi", DP_OP_SMSI},
    {"\05cjmps",DP_OP_CJMPS},
    {"\05dsjsr",DP_OP_DSJSR},  /* -- Remove ESJSR and DSJSR until they can be checked */
    {"\05esjsr",DP_OP_ESJSR}, 
    {"\05for_d",DP_OP_FOR_D},
    {"\05jmp_d",DP_OP_JMP_D},
    {"\05scond",DP_OP_SCOND},
    {"\06cjmp_d",DP_OP_CJMP_D},
    {"\06load_d",DP_OP_LOAD_D},
    }; 

#define NCCODE (sizeof (ccode_tab) / sizeof (DEF_TAB))

/*-h- DEF_TAB cond_tab[]  CPM ucode conditions
 */

DEF_TAB cond_tab[] = {
    {"\02f1",       DP_COND_F1},
    {"\02f2",       DP_COND_F2},
    {"\02f3",       DP_COND_F3},
    {"\03sf4",      DP_COND_F4_INTRUPT},
    {"\04apgf",     DP_COND_APGF},
    {"\04cont",     DP_COND_CONT},
	{"\04jsri",		DP_COND_JSRI},
    {"\04nzc1",     DP_COND_NZC1},
    {"\04nzc2",     DP_COND_NZC2},
    {"\04nzc3",     DP_COND_NZC3},
    {"\04nzc4",     DP_COND_NZC4},
    {"\05event",    DP_COND_EVENT},
    {"\05fail1",    DP_COND_FAIL0},
    {"\05fail2",    DP_COND_FAIL1},
    {"\05fail3",    DP_COND_FAIL2},
    {"\05fail4",    DP_COND_FAIL3},
    {"\05spgf1",    DP_COND_VIOLATION1},
    {"\05spgf2",    DP_COND_VIOLATION2},
    {"\06pmclk1",   DP_COND_PM_CLOCK1},
    {"\06pmclk2",   DP_COND_PM_CLOCK2},
    {"\06pmclk3",   DP_COND_PM_CLOCK3},
    {"\06pmclk4",   DP_COND_PM_CLOCK4},
    {"\07smatch1",  DP_COND_SMATCH1},
    {"\07smatch2",  DP_COND_SMATCH2},
    {"\07smatch3",  DP_COND_SMATCH3},
    {"\07smatch4",  DP_COND_SMATCH4},
    {"\07sync_in",  DP_COND_PG_COND2},
    {"\10pg_cond1", DP_COND_PG_COND1},
    {"\10pg_cond2", DP_COND_PG_COND2},
    {"\10pg_cond3", DP_COND_PG_COND3},   
    {"\10pll_lock", DP_COND_PLL_LOCK},  
    {"\11sync_flag",DP_COND_PG_COND1},
    {"\12dpa_branch",DP_COND_DPA_BRANCH},
    {"\12late_match",DP_COND_LATE_MATCH},
    };

#define NDPCONDS (sizeof(cond_tab) / sizeof(DEF_TAB)) 

/*-h-   TEXT *get_current_label (VOID)
 *
 *      Returns the string stored in PRIVATE buffer current_label
 *      declared above.
 */

TEXT *get_current_label (VOID)
    { 
    if (! *current_label)
        return NULL;
    else
        return current_label;
    }


/*-h-VOID CPM_UCODE::get_addr(COUNT offset, CPM_VECT_USE_INFO *ui, STS &sts)
 *
 *      COUNT             offset      - offset from the returned adr
 *      STS               &sts        - status class for errors
 *      CPM_VECT_USE_INFO *ui         - use info structure for cpm vectors
 *
 *      Get_addr calls get_lbl_expr to evaluate an expression in the 
 *      address field of a vector.  The argument offset is used for the
 *      cases where the stored value is offset from the expression value.
 *      For example, the load counter instructions require that the actual
 *      code contain the expression value minus one, so the offset value
 *      would be -1.
 *
 *      NOTE: Need to move print_tree to some other place.  
 *
 */
VOID CPM_UCODE::get_addr (COUNT offset, CPM_VECT_USE_INFO *ui, STS &sts)
    {
    LBL_TERM      *term; 
    COUNT       pos;                               
    INT         abs_offset;
    PSYM_CONST     *p_con;

    abs_offset = ((offset) < 0 ? -(offset) : (offset));
    pos = next_pos();

    term = get_lbl_expr(sts);                               
    if (!sts.ok())  return;  //------------------ ERROR EXIT -------------->

    //===================================================================================
    // SPECIAL CASE: Term is an integer constant - set igdat & return
    //===================================================================================
    if (term->type() == L_ICON)
        {               
        LCOUNT ival;
        
        p_con = (PSYM_CONST *)term->symbol()->val;
        ival = p_con->int_val(sts);
        if ((offset == RPT_OFFSET) && (ival < 2))
            sts.error(BAD_VCTR_FMT,"A repeat value of less than 2 is not allowed");

        else if (sts.ok())
            {
            if (ldau)
                igdat = (ival + offset) >> 16;
            else
                igdat = ival + offset;
            }
        
        delete(term);

        return;
        }

    //===================================================================================
    //  Not a special..... Just a mundane kind of case , make the offset tree if needed
    //===================================================================================
    if (offset)
        {
        if (offset == RPT_OFFSET)
            term = lbl_tree( O_RPT_SUBTRACT, 0, term, fill_int_lbl_term(abs_offset, sts), sts);
        else if (offset > 0)
            term = lbl_tree( O_PLUS, 0, term, fill_int_lbl_term(offset, sts), sts);
        else
            term = lbl_tree( O_MINUS, 0, term, fill_int_lbl_term(abs_offset, sts), sts);
        }
    if (debug_sq)
        term->print_tree(1);

    lbl_term_to_eref( term, this, ui, sts );
    }

/*-h- VOID CPM_UCODE::get_cond_name(BOOL scond, STS &sts)
 *
 *      BOOL        scond       - flag for special conditions
 *      STS         &sts        - status class for errors
 * 
 *      Parses the ucode looking for a cond name.  It gets a value
 *      for the condition name, and looks up the actual codes in one
 *      of two tables selected by the BOOL scond.
 */

VOID CPM_UCODE::get_cond_name(BOOL scond, STS &sts)
    {
    LEX_VAL                 t;
    LEX_VAL                 condname; 

    if ((t = get_tok()) == L_BCON && curval.vals.val)
        condname = DP_COND_HIGH;
    else
        {
        if (t != L_IDENT)
            {
            sts.error(MISSING_TOK, "Illegal digital Pin conditional name");
            return;
            }              
        condname = scntab (cond_tab, NDPCONDS, curval.vals.id, strlen(curval.vals.id));
        if (condname == 0)
            {
            sts.error(MISSING_TOK, "Illegal digital Pin conditional name");
            return;
            }
        }           
    igdat = scond ? int_cond_val[condname] : normal_cond_val[condname];
    }

/*-h-   VOID CPM_UCODE::get_modes(STS &sts)
 *
 *      STS         &sts        - status class for errors
 *
 *      Get the modes that the user wishes to set with this command
 *      it is a parenthesized, comma seperated list.
 *
 */                                                                   
VOID CPM_UCODE::get_modes(STS &sts)
    {
    LWORD mode_value;
                                                                  
    if (!pat_need (O_LPAREN, sts))
        return;
    do
        {                  
        mode_value = get_mode_name(sts);
        if (mode_value != DP_MODE_STOP)
            if (!get_state(mode_value == DP_MODE_SWC, sts))
                mode_value &= ~(mode_value >> 1);
        igdat |= mode_value;
        }
    while (found (O_COMMA));

    if (!pat_need (O_RPAREN, sts))
        return;
    }

/*-h-  VOID CPM_UCODE::get_flags(STS &sts)
 *
 *      STS         &sts        - status class for errors
 *
 *      Get the flags that the user wishes to set with this command
 *      it is a parenthesized, comma seperated list.
 *
 */

VOID CPM_UCODE::get_flags(STS &sts)
    {
    LWORD flag_value;
                                                                  
    if (!pat_need (O_LPAREN, sts))
        return;
    do
        {                  
        flag_value = get_flag_name(sts);
        if (!get_state(NO, sts))
            flag_value &= ~(flag_value >> 1);
        igdat |= flag_value;
        }
    while (found (O_COMMA));
    if (!pat_need (O_RPAREN, sts))
        return;
    }

/*-h-  VOID CPM_UCODE::print (STRM &strm, STS &sts)
 *
 *      STRM        &strm       - stream to dump to 
 *      STS         &sts        - status class for errors
 *
 *      Print the contents of the CPM ucode.  
 *
 *      NOTE: Eventually this should back compile the code.
 *
 */

VOID CPM_UCODE::print (STRM &strm, STS &)
    {
    WORD        *w_code       = (WORD *)this;
    WORD        i;
                                                      
    strm.printf(".......................... C P M   M I C R O C O D E .................\n");
    strm.printf("\t\t");
  
  //print out the igdat field
    if (expr) 
        { 
        strm.printf ("igdat expr = \n"); 
        pc_info->e_ref (igdat)->print (strm); 
        } 
    else 
        strm.printf ("igdat = %04X\n", igdat); 
    strm.printf ("\t\t");

    for (i = 1; i < 4; i++)
        strm.printf(" %04x", w_code[i]);
    if (!cmf_test)
        strm.printf(" %04x", w_code[4]);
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


/*-h-VOID CPM_UCODE::get_ucode(CPM_VECT_USE_INFO *ui, STS &sts)
 *
 *      CPM_VECT_USE_INFO *ui   - general purpose temporary storage for the 'use'
 *                                  section of the compilation
 *      STS         &sts        - status class for errors
 *
 *      Get_ucode parses the CPM ucode section of a vector.  It fills in the 
 *      microcode bits, and stores addtional [non-vector] information in the
 *      use_info structure.  The name & type of defined labels goes in this
 *      area.
 */
VOID CPM_UCODE::get_ucode(CPM_VECT_USE_INFO *ui, STS &sts)
    {
    BOOL         type1          = NO;
    BOOL         first          = YES;
    BOOL         shift_group    = NO;
    BOOL         sdp_group      = NO;
    BOOL         tss_group      = NO;
    BOOL         seq_group      = NO;
    WORD        *w_code         = (WORD *)this;;                                
    BOOL         flab;
    LBL_TERM    *term;
    COUNT       pos;       
    PSYM        *sym;
    PSYM_CONST  *value;
    LEX_VAL      t;
    LEX_VAL      ccode;
    LCOUNT       ival;
    
    ui->type = NO_LTYPE;    // Preset to no label
    ui->spg_sym = 0;        // Preset to no SPG reference

    do          // Loop for a label and while we're getting comma's
        { 
        if (first)
            current_label[0] = '\0';
        flab = NO;
        if ((t = get_tok()) == L_IDENT)
            {
            ccode = scntab (ccode_tab, NCCODE, curval.vals.id, strlen(curval.vals.id));
            if ((first) && (next_tok() == O_COLON))
                {  
                first = NO;
                strcpy (ui->cpm_vect_label, curval.vals.id);
                // save for comparison to determine if circular label
                // reference exists (in lbl_expr.cxx:lbl_ufactor() 
                strcpy (current_label, curval.vals.id);
                ui->type = CPM_LTYPE;
                flab = YES;
                t = get_tok();  // Swallow the O_COLON token
                }
            else
                {
                first = NO;
                if (ccode == 0)
                    {
                    sts.error (BAD_VCTR_FMT,"invalid microcode instruction");
                    return;
                    }
                else
                    {
                    switch (ccode)
                        {                
                        case DP_OP_LOOP:
                            if (type1)
                                {
multi_1_error:                  sts.error(BAD_VCTR_FMT, "Multiple type 1 microcode instructions"); 
                                return;
                                }
                            type1 = YES;
                            igins_seq = SEQ_SPEC_LOOP;
                            break;

                        case DP_OP_CJMPS: 
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_JMPS | (get_state(NO, sts) ? SEQ_COND_MASK : SEQ_COND_NEG_MASK));
                            break;

                        case DP_OP_JMPS:
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_JMPS | SEQ_UNCOND_MASK);
                            break;

                        case DP_OP_CJMP_D: 
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_ENDFOR_D | (get_state(NO, sts) ? SEQ_COND_MASK : SEQ_COND_NEG_MASK));
                            break;

                        case DP_OP_JMP_D:
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_ENDFOR_D | SEQ_UNCOND_MASK);
                            break;

                        case DP_OP_NOP: 
                            CHECK_1
                            igins_seq = SEQ_SPEC_CONTINUE;
                            break;
                                           
                        case DP_OP_SCOND:
                            CHECK_1
                            sel_cond = YES;
                            get_cond_name(YES, sts);
                            break;
                           
                        case DP_OP_ESJSR:
                            CHECK_1
                            sel_cond = YES;
                            igdat = DP_COND_INT_ENABLE;
                            break;

                        case DP_OP_DSJSR:
                            CHECK_1
                            sel_cond = YES;
                            igdat = 0;
                            break;

                        case DP_OP_JSRI:
                            CHECK_1
                            loop_start = YES;
                            break;

                        case DP_OP_COND:
                            CHECK_1
                            sel_cond = YES;
                            get_cond_name(NO, sts);
                            break;

                        case DP_OP_CJSR:
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_CALL | (get_state(NO, sts) ? SEQ_COND_MASK : SEQ_COND_NEG_MASK));
                            break;

                        case DP_OP_CJMP:
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_GOTO | (get_state(NO, sts) ? SEQ_COND_MASK : SEQ_COND_NEG_MASK));
                            break;

                        case DP_OP_JSR:
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_CALL | SEQ_UNCOND_MASK);
                            break;

                        case DP_OP_JMP: 
                            CHECK_1
                            get_addr(0, ui, sts);
                            igins_seq = (SEQ_GOTO | SEQ_UNCOND_MASK);
                            break;
                                       
/*
                        case DP_OP_INTL:
                            CHECK_1
                            load_intr = 1;
                            get_addr(0, ui, sts);
                            break;
*/
    
                        case DP_OP_RPT: 
                            CHECK_1
                            burst = YES;
                            get_addr(RPT_OFFSET, ui, sts);
                            break;
    
                        case DP_OP_LDAU:
                            CHECK_1
                            ldau = YES;    
                            get_addr(0, ui, sts);
                            break;
    
                        case DP_OP_LDAL:
                            CHECK_1
                            ldal = YES;
                            pe_dpa = YES;
                            get_addr(0, ui, sts);
                            break;

                        case DP_OP_PXDU:
                            CHECK_1
                            ldau = YES;    
                            get_addr(0, ui, sts);
                            ldau = NO;    

                            break;
    
                        case DP_OP_PXDL:
                            CHECK_1
                            get_addr(0, ui, sts);
                            break;

                        case DP_OP_LAA: 
                            CHECK_1
                            laa = YES;
                            get_addr(0, ui, sts);
                            break;

                        case DP_OP_SHD:
                            if (sdp_group)
                                goto multi_1_error;
                            sdp_group = YES;
                            sdp = SDP_SHD;
                            CHECK_1
                            get_addr(0, ui, sts);
                            break;
    
                        case DP_OP_WCM: 
                            wcm = YES;
                            CHECK_1
                            get_addr(0, ui, sts);
                            break;
    
                        case DP_OP_FLAG:
                            CHECK_1
                            flag = YES;
                            get_flags(sts);
                            break;
    
                        case DP_OP_LC1: 
                            CHECK_1
                            load_ctr1 = YES;
                            load_ctr1_active_low = NO;
                            get_addr(0, ui, sts);
                            break;
    
                        case DP_OP_LC2: 
                            CHECK_1
                            load_ctr2_active_low = NO;
                            get_addr(LC_OFFSET, ui, sts);
                            break;  
    
                        case DP_OP_LC3: 
                            CHECK_1
                            load_ctr3_active_low = NO;
                            get_addr(LC_OFFSET, ui, sts);
                            break;  

                        case DP_OP_LC4: 
                            CHECK_1
                            load_ctr4_active_low = NO;
                            get_addr(LC_OFFSET, ui, sts);
                            break;  
                       
                        case DP_OP_RET: 
                            CHECK_1
                            igins_seq = (SEQ_RETURN | SEQ_UNCOND_MASK);
                            break;
    
                        case DP_OP_FOR_D:
                            CHECK_1
                            igins_seq = SEQ_SPEC_FOR_D;
                            get_addr(0, ui, sts);
                            break;

                        case DP_OP_DECR:
                            CHECK_1
                            igins_seq = SEQ_SPEC_DECR;
                            break;

                        case DP_OP_LOAD_D:
                            CHECK_1
                            igins_seq = SEQ_SPEC_LOAD_D;
                            get_addr(0, ui, sts);
                            break;

                        case DP_OP_POP: 
                            CHECK_1
                            igins_seq = SEQ_SPEC_POP;
                            break;
    
                        case DP_OP_CRET:
                            CHECK_1
                            igins_seq = (SEQ_RETURN | (get_state(NO, sts) ? SEQ_COND_MASK : SEQ_COND_NEG_MASK));
                            break;
                           
                        case DP_OP_DC1: 
                            decr_ctr1_active_low = NO;
                            break;
    
                        case DP_OP_DC2: 
                            decr_ctr2 = YES;
                            break;
    
                        case DP_OP_DC3: 
                            decr_ctr3 = YES;
                            break;
    
                        case DP_OP_DC4: 
                            decr_ctr4 = YES;
                            break;
    
                        case DP_OP_PRS:                                                            
                            if (tss_group)
                                {
                                sts.error (BAD_VCTR_FMT, "Multiple tss group microcode instructions");
                                return;
                                }
                            tss_group = YES;
                            pos = next_pos();
                            term = get_lbl_expr(sts);
                            if (term->type() != L_ICON)
                                {
                                sts.error(BAD_CONST, "TSS argument must be a literal."); 
                                return;
                                }
                            if (!sts.ok())  return;  //------------------ ERROR EXIT -------------->

                            sym = term->symbol();
                            value = (PSYM_CONST *)sym->val;
                            ival = value->int_val(sts);
                            if (!sts.ok ()) return; //-------- ERROR EXIT -------->
                            
                            if (ival < 1 || ival >4)
                                {
                                sts.error( BAD_VCTR_FMT,"Microcode instruction TSS must specify a value from 1 to 4" );
                                return;
                                }
                            tss = ival - 1;
                            break;  
                           
                        case DP_OP_SDP:                          
                            if (sdp_group)
                                {
                                sts.error (BAD_VCTR_FMT, "Multiple sdp group microcode instructions");
                                return;
                                }
                            sdp_group = YES;
                            sdp = SDP_SDP;
                            break;
    
                        case DP_OP_SDPE:
                            if (sdp_group)
                                {
                                sts.error (BAD_VCTR_FMT, "Multiple sdp group microcode instructions");
                                return;
                                }
                            sdp_group = YES;
                            sdp = SDP_SDPE;
                            break;
    
                        case DP_OP_SAP: 
                            sap = YES;
                            break;
    
                        case DP_OP_MDA:  
                            pe_dpa = YES;
                            break;
                                        
/*
                         case DP_OP_SEQ:
                            if (seq_group)
                                {
                                sts.error (BAD_VCTR_FMT, "Multiple sequence match group microcode instructions");
                                return;
                                }
                            seq_group = YES;
                            shift = get_seq_match();
                            break;
*/

                        case DP_OP_SMPG:
                            CHECK_1
                            smpg = NO;
                            get_addr(SM_OFFSET, ui, sts);
                            break;  

                        case DP_OP_SLOC:
                            CHECK_1
                            load_intr = YES;
                            get_addr(0, ui, sts);
                            break;  

                        case DP_OP_SM0:
                            shift = SHIFT_LOAD0;
mult_seq:                   if (seq_group)
                                {
                                sts.error (BAD_VCTR_FMT, "Multiple sequence match group microcode instructions");
                                return;
                                }
                            seq_group = YES;
                            break;

                        case DP_OP_SM1:
                            shift = SHIFT_LOAD1;
                            goto mult_seq;

                        case DP_OP_SMS:
                            shift = SHIFT_POS;
                            goto mult_seq;

                        case DP_OP_SMSI:
                            shift = SHIFT_NEG;
                            goto mult_seq;
                             
                        default:
                                {
                                sts.error (BAD_VCTR_FMT, "Unrecognized Opcode");
                                return;
                                }
    
                        }
                    }
                if (!sts.ok())
                    return;
                }
            }
        else if (t == K_MODE)
            {                    
            CHECK_1
            mode = YES;
            get_modes(sts);
            }
        else if (t == K_SET)
            {
            CHECK_1
            igins_seq = SEQ_SPEC_SET;   
            get_addr(0, ui, sts);
            break;
            }
        else
            {
            back_tok(t);
            break;
            }
        } while (flab || found (O_COMMA));
    } 

/*-h- LCOUNT CPM_UCODE::object_file_mcode (STRM &obj, STS & sts)
 *
 *  STRM     & obj      - file to write into
 *  STS      & sts      - returned status
 *  
 *  Writes cpm vector microcode into stream file 'obj'.
 *  Returns the number of bytes written
 */
LCOUNT CPM_UCODE::object_file_mcode (STRM &obj, STS & sts)
    {            
    obj.write(this, sizeof(CPM_UCODE_ENTRY) , sts);
    if(!sts.ok())
        return(0);

    return(sizeof(CPM_UCODE_ENTRY));
    }

