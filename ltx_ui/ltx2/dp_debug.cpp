/*  Debugging functions for Digital Pattern Compiler
 *          Copyright 1988 - 1991, LTX Corporation
 *
 *  REVISION HISTORY   : most recent first
 *  
 *  02-09-94    Leo     Removed the include of patrn.h
 *  01-14-94    Leo     Removed a lot of unused functions
 *  07-20-93    Ken     Fixed muxed/non_muxed message
 *  04-29-93    Ken     Re-enabled calls to print vms & spg stuff
 *  04-07-93    Ken     Re-enabled calls to print ucode for cpm and dpm
 *  03-17-92    Ken     Added d_print_user_hdr for dp_image release
 *  12-13-91    Ken     Changed pe->cpm_or_dpm to use label types instead of bool
 *  11-07-91    judd	ANSI Task Force
 *  10-22-91    JHP     #ifdef out all but d_print_dsp_functions() and the  
 *                      functions it calls.  The remainder are not used in the  
 *                      new pattern compiler.
 *  10-07-91    Ken     Changed title message for pattern dump to indicated muxed or not
 *  09-23-91    JHP     #ifdef out d_print_dsp_fct_code(STMT *s) 
 *  09-11-91    Ken     Removed all references to hdr_list from PM_HEADER
 *                      Removed all references to code sizes from PM_HEADER
 *  04-04-91    Ken     Added Pause and Resume to SPG ucode repetoire
 *  01-23-91    Ken     Fixed dumps of vectors and define functions
 *  01-23-91    Ken     Add support for vms20 define function compilation
 *  11-10-90    EYM     Converted into C++
 *  11-10-90    EYM     Changed <ltx_std.h> to "include/ltx_std.h"
 *  08-09-90    Ken     Add support for vms8 ucode compilation
 *  05-24-90    Ken     Add support DPA Load A or B only
 *  05-02-90    NDG    : Added hex presetation of output blocks 
 *  05-03-90    Ken     Add support for dpag real ucode
 *  04-11-90    Ken     Add support for the sync_flag and sync_in syntax
 *  04-06-90    Ken     UnComment out the spg stuff
 *  03-19-90    Ken     Comment out the spg stuff so a recompile isn't required.
 *  03-07-90    Ken    : Added debug support for SPG ucode.
 *  01/18/90    Ken    : Added 'size_of_dsp_image' to header printout
 *  01/09/90    Ken    : Modified formats for dumping VMS stuff, made conversion to PM_HEADER
 *  05/01/89    JTM    : Changed the format for mapped segment file header display
 *  04/28/89    JTM    : Added dp_pattern.h to the includes
 *  03/09/89    JTM    : Added d_print_dsp_functions
 *  02/21/89    JTM    : Changed coding of decr_ctr2-4
 *  02/09/89    JTM    : Changed labels into pattern # label#
 *  02/06/89    JTM    : Fixed display of conditionals for pm_clock lines
 *  02-Nov-88   JTM    : Changed mapped segment structures (deleted CPR and added
 *                      CPM_LABEL, DPM_LABEL and EXPR files)
 *  01-SEP-88   KPB    : Created by splitting debug.c which was too big.
 */
   
/* EYM #module dp_debug */
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

#include "include/util.h"
#include "include/lex.h"
#include "include/dp_pattern.h"
#include "include/dseg.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/setlib.h"
#include "include/ltx2_debug.h"
#include "include/panic.h"
#include "include/bif.h"
#include "include/cpm_ucode_def.hxx"
#include "include/dpm_ucode_def.hxx"
#include "include/strm.hxx"
#include "include/spg.hxx"
#include "include/dp_debug.h"

/*-h-   TEXT    *d_sequencer( sequencer_opcode )
 *
 *      WORD    sequencer_opcode;
 *
 *      Produces a string from the given sequencer opcode
 *
 * NOTE:                                     
 *      19-Dec-88   JTM     Added sequencer opcodes
 *      02-AUG-88   Created a routine to decode sequencer opcodes
 *
 */

const char *d_sequencer( WORD sequencer_opcode)
    {       
    if ((sequencer_opcode & SEQ_CLASS_MASK) == SEQ_SPEC_MASK)
        switch (sequencer_opcode)
            {
            case SEQ_SPEC_CONTINUE: return("NOP");
            case SEQ_SPEC_FOR_D:    return("FOR_D  %05d");
            case SEQ_SPEC_DECR:     return("DECR"); 
            case SEQ_SPEC_LOOP:     return("LOOP");
            case SEQ_SPEC_POP:      return("POP");
            case SEQ_SPEC_LOAD_D:   return("LOAD_D %05d");
            case SEQ_SPEC_SET:      return("SET %05d");
            default:                return("UNKNOWN opcode");
            }

    switch( sequencer_opcode & ~(SEQ_CLASS_MASK) )
        {         
        case SEQ_JMPS:
            switch (sequencer_opcode & SEQ_CLASS_MASK)
                {
                case SEQ_COND_MASK:
                    return("    CJMPS TRUE  %05d\t");
                case SEQ_COND_NEG_MASK:
                    return("    CJMPS FALSE %05d\t");
                case SEQ_UNCOND_MASK:
                    return("    JMPS       %05d\t");
                default:
                    return("UNKNOWN opcode");
                }                            
        case SEQ_ENDFOR_D:
            switch (sequencer_opcode & SEQ_CLASS_MASK)
                {
                case SEQ_COND_MASK:
                    return("    CJMP_D TRUE  %05d\t");
                case SEQ_COND_NEG_MASK:
                    return("    CJMP_D FALSE %05d\t");
                case SEQ_UNCOND_MASK:
                    return("    JMP_D        %05d\t");
                default:
                    return("UNKNOWN opcode");
                }                    
        case SEQ_GOTO:
            switch (sequencer_opcode & SEQ_CLASS_MASK)
                {
                case SEQ_COND_MASK:
                    return("    CJMP TRUE  %05d\t");
                case SEQ_COND_NEG_MASK:
                    return("    CJMP FALSE %05d\t");
                case SEQ_UNCOND_MASK:
                    return("    JMP        %05d\t");
                default:
                    return("UNKNOWN opcode");
                }                    
        case SEQ_CALL:
            switch (sequencer_opcode & SEQ_CLASS_MASK)
                {
                case SEQ_COND_MASK:
                    return("    CJSR TRUE  %05d\t");
                case SEQ_COND_NEG_MASK:
                    return("    CJSR FALSE %05d\t");
                case SEQ_UNCOND_MASK:
                    return("    JSR        %05d\t");
                default:
                    return("UNKNOWN opcode");
                }              
        case SEQ_RETURN:
            switch (sequencer_opcode & SEQ_CLASS_MASK)
                {
                case SEQ_COND_MASK:
                    return("    CRET TRUE \t");
                case SEQ_COND_NEG_MASK:
                    return("    CRET FALSE\t");
                case SEQ_UNCOND_MASK:
                    return("    RET       \t");
                default:
                    return("UNKNOWN opcode");
                }              
        }        
    return("UNKNOWN");
    }    

/*-h- TEXT  *d_microcode_mode(code)
 *
 *  WORD    code;
 *
 *  Outputs the string of the mode given
 *
 * NOTE:
 *      03-AUG-88       Added routine to dissasemble control microcode
 *
 */                               
TEXT    *d_microcode_mode(WORD code)

    {
    static char buf[256];            
    char *op;         
                              
    buf[0] ='\0';
    op = buf;

    if (code & DP_MODE_STOP)
        {
        sprintf(op,"stop, ");
        while (*op++);
        op--;
        }
    if (code & DP_MODE_STFAIL)    
        {
        sprintf(op,"stfail %s, ", d_flag_state(code, DP_MODE_STFAIL) );
        while (*op++);
        op--;
        }
    if (code & DP_MODE_IFL)
        {
        sprintf(op,"ifl %s, ",d_flag_state(code,DP_MODE_IFL));
        while (*op++);
        op--;
        }                                                   
    if (code & DP_MODE_SWC)
        {
        sprintf(op,"swc %s, ",d_flag_state(code,DP_MODE_SWC));
        while (*op++);
        op--;
        }                                                   
    if (code & DP_MODE_TCI)
        {
        sprintf(op,"tci %s, ",d_flag_state(code,DP_MODE_TCI));
        while (*op++);
        op--;
        }                                                  
    if (code & DP_MODE_IFL_MATCH)
        {
        sprintf(op,"iflmatch %s, ",d_flag_state(code,DP_MODE_IFL_MATCH));
        while (*op++);
        op--;
        }                                                   
    sprintf(op,")");
    return(buf);
    }

                
/*-h- TEXT  *d_microcode_flag(code)
 *
 *  WORD    code;
 *
 *  Outputs the string of the flag flag given
 *
 * NOTE:                            
 *      16-Jan-89   JTM Added multiple flag cpability
 *      03-AUG-88       Added routine to dissasemble control microcode
 *
 */                                               

TEXT    *d_microcode_flag(WORD code)

    {                     
    static char buf[256];            
    char *op;         

/*
Make sure value is on by turning it off and then turning it on
*/                   
    buf[0] = '\0';     
    op = buf;
    if (code & DP_FLAG_F1)  
        {
        sprintf(op,"f1 %s, ",d_flag_state(code,DP_FLAG_F1));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_F2)  
        {
        sprintf(op,"f2 %s, ",d_flag_state(code,DP_FLAG_F2));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_F3)
        {
        sprintf(op,"f3 %s, ",d_flag_state(code,DP_FLAG_F3));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_APGF)
        {
        sprintf(op,"apgf %s, ",d_flag_state(code,DP_FLAG_APGF));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_CONT)
        {
        sprintf(op,"cont %s, ",d_flag_state(code,DP_FLAG_CONT));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_SPARE)
        {
        sprintf(op,"spare %s, ",d_flag_state(code,DP_FLAG_SPARE));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_PG_FLAG1)
        {
        sprintf(op,"sync_flag %s, ",d_flag_state(code,DP_FLAG_PG_FLAG1));
        while (*op++);
        op--;
        }
    if (code & DP_FLAG_F4_INTRUPT)
        {
        sprintf(op,"sf4 %s, ",d_flag_state(code,DP_FLAG_F4_INTRUPT));
        while (*op++);
        op--;
        }
    *op++ = ')';
    *op++ = '\0';
    return(buf);
    }
                          
/*-h- TEXT  *d_flag_state( code,mask )
 *
 *  WORD    code;
 *
 *  Figures out whether the state of the given flag is zero or one
 *
 * NOTE:        
 *      16-Jan-88   JTM     Updated to accept a mask parameter
 *      04-AUG-88   Created a routine to display the 
 *
 */

TEXT    *d_flag_state( WORD    code, WORD    mask)

    {             
    FAST BOOL swc;  
/* Is the state bit set ? */
         
    swc = (mask == DP_MODE_SWC);
    mask = (mask >>1) & mask;
    if (mask & code)
        return((TEXT *)(swc ? "dpm" : "true"));
    else
        return((TEXT *)(swc ? "cpm" : "false"));
    }

/*-h- TEXT  *d_microcode_condition(code)
 *
 *  WORD    code;
 *
 *  Outputs the string of the condition flag given
 *
 * NOTE:                                              
 *  02/06/89    JTM    : Fixed display of conditionals for pm_clock lines
 *      19-Dec-88   JTM     Added more condition codes for interrupts
 *      03-AUG-88       Added routine to dissasemble control microcode
 *
 */                                               

const char *d_microcode_condition(WORD code)

    {

    switch (code)
        {            
        case 0: return("\tdsjsr\t");
        case DP_COND_NRM_F1: return("\tcond\tf1");
        case DP_COND_NRM_F2: return("\tcond\tf2");
        case DP_COND_NRM_F3: return("\tcond\tf3");
        case DP_COND_NRM_APGF: return("\tcond\tapgf");
        case DP_COND_NRM_CONT: return("\tcond\tcont");
        case DP_COND_NRM_HIGH: return("\tcond\ttrue");
        case DP_COND_NRM_NZC1: return("\tcond\tnzc1");
        case DP_COND_NRM_NZC2: return("\tcond\tnzc2");
        case DP_COND_NRM_NZC3: return("\tcond\tnzc3");
        case DP_COND_NRM_NZC4: return("\tcond\tnzc4");
        case DP_COND_NRM_EVENT: return("\tcond\tevent");
        case DP_COND_NRM_FAIL0: return("\tcond\tfail1");
        case DP_COND_NRM_FAIL1: return("\tcond\tfail2");
        case DP_COND_NRM_FAIL2: return("\tcond\tfail3");
        case DP_COND_NRM_FAIL3: return("\tcond\tfail4");
        case DP_COND_NRM_SMATCH1: return("\tcond\tsmatch1");
        case DP_COND_NRM_SMATCH2: return("\tcond\tsmatch2");
        case DP_COND_NRM_SMATCH3: return("\tcond\tsmatch3");
        case DP_COND_NRM_SMATCH4: return("\tcond\tsmatch4");
        case DP_COND_NRM_PG_COND1: return("\tcond\tpg_cond1");
        case DP_COND_NRM_PG_COND2: return("\tcond\tsync_in");
        case DP_COND_NRM_PG_COND3: return("\tcond\tpg_cond3");
        case DP_COND_NRM_PM_CLOCK1: return("\tcond\tpmclk1");
        case DP_COND_NRM_PM_CLOCK2: return("\tcond\tpmclk2");
        case DP_COND_NRM_PM_CLOCK3: return("\tcond\tpmclk3");
        case DP_COND_NRM_PM_CLOCK4: return("\tcond\tpmclk4");
        case DP_COND_NRM_PLL_LOCK: return("\tcond\tpll_lock");
        case DP_COND_NRM_DPA_BRANCH: return("\tcond\tdpa_branch");
        case DP_COND_NRM_F4_INTRUPT: return("\tcond\tsf4");
        case DP_COND_NRM_LATE_MATCH: return("\tcond\tlate_match");
        case DP_COND_NRM_VIOLATION1: return("\tcond\tspgf1");
        case DP_COND_NRM_VIOLATION2: return("\tcond\tspgf2");
        case DP_COND_INT_F1: return("\tscond\tf1");
        case DP_COND_INT_F2: return("\tscond\tf2");
        case DP_COND_INT_F3: return("\tscond\tf3");
        case DP_COND_INT_APGF: return("\tscond\tapgf");
/*
        case DP_COND_INT_CONT: return("\tscond\tcont");
        case DP_COND_INT_HIGH: return("\tscond\ttrue");
*/
        case DP_COND_INT_NZC1: return("\tscond\tnzc1");
        case DP_COND_INT_NZC2: return("\tscond\tnzc2");
        case DP_COND_INT_NZC3: return("\tscond\tnzc3");
        case DP_COND_INT_NZC4: return("\tscond\tnzc4");
        case DP_COND_INT_EVENT: return("\tscond\tevent");
        case DP_COND_INT_FAIL0: return("\tscond\tfail1");
        case DP_COND_INT_FAIL1: return("\tscond\tfail2");
        case DP_COND_INT_FAIL2: return("\tscond\tfail3");
        case DP_COND_INT_FAIL3: return("\tscond\tfail4");
        case DP_COND_INT_SMATCH1: return("\tscond\tsmatch1");
        case DP_COND_INT_SMATCH2: return("\tscond\tsmatch2");
        case DP_COND_INT_SMATCH3: return("\tscond\tsmatch3");
        case DP_COND_INT_SMATCH4: return("\tscond\tsmatch4");
        case DP_COND_INT_PG_COND1: return("\tscond\tpg_cond1");
        case DP_COND_INT_PG_COND2: return("\tscond\tpg_cond2");
        case DP_COND_INT_PG_COND3: return("tscond\tpg_cond3");
/*
        case DP_COND_INT_PM_CLOCK1: return("\tscond\tpmclk1");
        case DP_COND_INT_PM_CLOCK2: return("\tscond\tpmclk2");
        case DP_COND_INT_PM_CLOCK3: return("\tscond\tpmclk3");
        case DP_COND_INT_PM_CLOCK4: return("\tscond\tpmclk4");
*/
        case DP_COND_INT_PLL_LOCK: return("\tscond\tpll_lock");
        case DP_COND_INT_DPA_BRANCH: return("\tscond\tdpa_branch");
        case DP_COND_INT_F4_INTRUPT: return("\tscond\tsf4");
/* 
        case DP_COND_INT_LATE_MATCH: return("\tscond\tlate_match");
*/
        case DP_COND_INT_VIOLATION1: return("\tscond\tspgf1");
        case DP_COND_INT_VIOLATION2: return("\tscond\tspgf2");
        case DP_COND_INT_ENABLE: return("\tesjsr");
        default: return("UNKNOWN flag");
        }
    }

/*-h- TEXT  *d_microcode(microcode)
 *
 *  CPM_UCODE_ENTRY *microcode;
 *
 *  Outputs the string of the control microcode
 *
 * NOTE:           
 *      16-Jan-88   JTM     changed call to d_microcode_flag to print out 
 *                          multiple flag names and states
 *      03-AUG-88       Added routine to dissasemble control microcode
 *
 */

TEXT *d_microcode( FAST CPM_UCODE_ENTRY *microcode)

    {
    PRIVATE TEXT    buf[128];

    buf[0] = '\0';

    if (microcode->load_intr) 
        strcat(buf,"\tSLOC %06d\t");
    if (microcode->burst)       
        strcat(buf,"\tRPT  %06d\t");
    if (microcode->ldau)
        strcat(buf,"\tLDAU %06d\t");
    if (microcode->ldal)
        strcat(buf,"\tLDAL %06d\t");
    if (microcode->laa)
        strcat(buf,"\tLAA  %06d\t");
    switch (microcode->sdp)
        {
        case SDP_NOP:
            break;
        case SDP_SHD:
            strcat(buf,"\tSHD  %06d\t");
            break;
        case SDP_SDP:
            strcat(buf,"\tSDP      \t");
            break;
        case SDP_SDPE:
            strcat(buf,"\tSDPE     \t");
            break;
        }
    if (microcode->wcm)
        strcat(buf,"\tWCM  %06d\t");
    if (microcode->load_ctr1)
        strcat(buf,"\tLC1  %06d\t"); 
    if (!microcode->load_ctr2_active_low)
        strcat(buf,"\tLC2  %06d\t");
    if (!microcode->load_ctr3_active_low)
        strcat(buf,"\tLC3  %06d\t");
    if (!microcode->load_ctr4_active_low)
        strcat(buf,"\tLC4  %06d\t");
    if (!microcode->decr_ctr1_active_low)
        strcat(buf,"\tDC1      \t");
    if (microcode->decr_ctr2)
        strcat(buf,"\tDC2      \t");
    if (microcode->decr_ctr3)
        strcat(buf,"\tDC3      \t");
    if (microcode->decr_ctr4)
        strcat(buf,"\tDC4      \t");
        
    if (microcode->sap)            
        strcat(buf,"\tSAP\t");
    if (microcode->sel_cond)
        {
        strcat(buf,d_microcode_condition(microcode->igdat));
        strcat(buf,"\t");
        }         
    if (microcode->flag)
        {
        strcat(buf,"\tFLAG\t(");
        strcat(buf,d_microcode_flag(microcode->igdat));
        strcat(buf,"\t");
        } 
    switch (microcode->tss)
        {
        case 0: strcat(buf,"\tPRS\t1\t");break;
        case 1: strcat(buf,"\tPRS\t2\t");break;
        case 2: strcat(buf,"\tPRS\t3\t");break;
        case 3: strcat(buf,"\tPRS\t4\t");break;
        }
    switch (microcode->shift)
        {
        case SHIFT_LOAD0:   strcat(buf,"\tSM0\t");break;
        case SHIFT_POS:     strcat(buf,"\tSMS\t");break;
        case SHIFT_LOAD1:   strcat(buf,"\tSM1\t");break;
        case SHIFT_NEG:     strcat(buf,"\tSMSI\t");break;
        case SHIFT_NOP:     break;
        default:        strcat(buf,"\tUNKNOWN SHIFT opcode\t");
        }
    if (microcode->mode)
        {
        strcat(buf,"\tMODE\t(");
        strcat(buf,d_microcode_mode( microcode->igdat));
        strcat(buf,"\t");
        }
    if (microcode->pe_dpa)
        strcat(buf,"\tMDA\t");               
    if (!microcode->smpg)
        strcat(buf,"\tSMPG\t%6d\t");
    if (microcode->loop_start)
        strcat(buf,"\tJSRI\t");
    return(buf);
    }

/*-h-   VOID    d_print_bdata_image( info, adr, size, header)
 *                                              
 *  WORD      *info;
 *  LWORD      adr;
 *  WORD       size;
 *  TEXT      *header;
 *
 *  Prints out either the header text, or a list of word sized values and addresses
 *  with [size] entries from the pattern image file.
 * 
 */  

VOID d_print_bdata_image(BYTE  *info, LWORD  adr, WORD  size, const char *header)

    {
    BYTE    *ptr;
    WORD    cntr;
/*    LWORD   adr_cnt;*/

    if (header)
        debug_pf ("\n%s\n", header);
    else   
        {
        debug_pf("\t[%6d] - ", adr);
        for (cntr = size, ptr = info; cntr; cntr--, ptr++)
            {
            debug_pf("%02X ", *ptr);
            }
        debug_pf ("\n");   
        }
    }

/*-h-   VOID    d_print_wdata_image( info, adr, size, header)
 *                                              
 *  WORD      *info;
 *  LWORD      adr;
 *  WORD       size;
 *  TEXT      *header;
 *
 *  Prints out either the header text, or a list of word sized values and addresses
 *  with [size] entries from the pattern image file.
 * 
 */  

VOID d_print_wdata_image(WORD  *info, LWORD adr, WORD  size, /* Still # of bytes, ANDed to insure even;*/ const char *header)

    {
    WORD    *ptr;
    WORD    cntr;
/*    LWORD   adr_cnt;*/

    if (header)
        debug_pf ("\n%s\n", header);
    else   
        {
        debug_pf("\t[%6d] - ", adr);
        for (cntr = (size & 0xFFFE), ptr = info; cntr; ptr++)
            {
            debug_pf("%04X ", *ptr);
            cntr -= 2;
            }
        debug_pf ("\n");   
        }
    }   


/*-h-   VOID    d_print_image_hdr( hdr)
 *                                              
 *   *hdr;
 *
 *  Prints out the information contained in the header portion of a pattern image file.
 * 
 */  

VOID d_print_image_hdr (PM_HEADER       *hdr)

    {
    WORD    cntr, pins;
/*    LWORD   adr_cnt;*/

    pins = hdr->data_pins[0];

    if (hdr->flags & PMGR_MUXED_IMAGE)
        debug_pf ("\n\n****** HEADER FOR MUXED PATTERN %s of size %d bytes ******\n\n",
                                      hdr->pattern_name, hdr->header_size);
    else
        debug_pf ("\n\n****** HEADER FOR PATTERN %s of size %d bytes ******\n\n",
                                      hdr->pattern_name, hdr->header_size);
    debug_pf ("Channels:  There are %d channels defined in the pattern\n", hdr->data_pins[0]);                                 
    debug_pf ("\tData Order -> ");
    for (cntr = 1; cntr <= pins; cntr++)
        {
        debug_pf("%2d ", hdr->data_pins[cntr]);
        }
    debug_pf("\n\tWCM Order  -> ");   
    for (cntr = 1; cntr <= pins; cntr++)
        {
        debug_pf("%2d ", hdr->wcm_pins[cntr]);
        }
    debug_pf("\n");

    if (!hdr->vms8_pins[0])
        {
        debug_pf ("\tNO VMS8 pins defined\n");
        }
    else   
        {
        debug_pf("\tVMS8 Pins   -> ");   
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->vms8_pins[cntr]);
            }
        debug_pf("\n");
        }
    if (!hdr->vms20_pins[0])
        {
        debug_pf ("\tNO VMS20 pins defined\n");
        }
    else   
        {
        debug_pf("\tVMS20 Pins   -> ");   
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->vms20_pins[cntr]);
            }
        debug_pf("\n");
        }

    if (!hdr->spgs_pins[0])
        {
        debug_pf ("\tNO SPG send pins defined\n");
        }
    else   
        {
        debug_pf("\tSPG Send Pins   -> ");   
        for (cntr = 1; cntr <= hdr->spgs_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->spgs_pins[cntr]);
            }
        debug_pf("\n");
        }
    if (!hdr->spgr_pins[0])
        {
        debug_pf ("\tNO SPG recv pins defined\n");
        }
    else   
        {
        debug_pf("\tSPG Recv Pins   -> ");   
        for (cntr = 1; cntr <= hdr->spgr_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->spgr_pins[cntr]);
            }
        debug_pf("\n");
        }

    debug_pf("Formatter board order -> ");
    for (cntr = 1; cntr <= hdr->formatter_boards[0]; cntr++)
        debug_pf("%2d ",hdr->formatter_boards[cntr]);

    debug_pf("\nCODE and DATA sizes.\n");   
    if (hdr->vms8_pins[0])
        {
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            pins = hdr->vms8_pins[cntr];
            debug_pf("\tVMS8 %d Input blocks loaded  at %8d (%4X)\n", pins, hdr->vms8_in_adr[pins-1],hdr->vms8_in_adr[pins-1]);
            debug_pf("\t\tPin %d size %8d \n", pins,hdr->vms8_input_size[pins-1]);
            }
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            pins = hdr->vms8_pins[cntr];
            debug_pf("\tVMS8 %d Output blocks loaded at %8d (%4X)\n", pins, hdr->vms8_out_adr[pins-1],hdr->vms8_out_adr[pins-1]);
            }
        }
    if (hdr->vms20_pins[0])
        {
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            pins = hdr->vms20_pins[cntr];
            debug_pf("\tVMS20 %d Input blocks loaded at  %8d (%4X)\n", pins, hdr->vms20_in_adr[pins-1],hdr->vms20_in_adr[pins-1]);
            debug_pf("\t\tPin %d size %8d \n", pins,hdr->vms20_input_size[pins-1]);
            }
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            pins = hdr->vms20_pins[cntr];
            debug_pf("\tVMS20 %d Output blocks loaded at %8d (%4X)\n", pins, hdr->vms20_out_adr[pins-1],hdr->vms20_out_adr[pins-1]);
            }
          }

    debug_pf("\tDSP56000 code size = %d\n",hdr->size_of_dsp_image_file );
    }
 
/*-h-   VOID    d_print_user_hdr( hdr)
 *                                              
 *   *hdr;
 *
 *  Prints out the information contained in the header portion of a pattern image file.
 *  in user understandable terms
 */  

VOID d_print_user_hdr (PM_HEADER       *hdr)

    {
    WORD    cntr, pins;
    LWORD   adr;

    pins = hdr->data_pins[0];

    if (hdr->flags & PMGR_MUXED_IMAGE)
        debug_pf ("\n\n****** HEADER FOR MUXED PATTERN %s of size %d bytes ******\n\n",
                                      hdr->pattern_name, hdr->header_size);
    else
        debug_pf ("\n\n****** HEADER FOR PATTERN %s of size %d bytes ******\n\n",
                                      hdr->pattern_name, hdr->header_size);

    debug_pf ("Channels:  There are %d channels defined in the pattern\n", hdr->data_pins[0]);                                 
    debug_pf ("\tData Order -> ");
    for (cntr = 1; cntr <= pins; cntr++)
        {
        debug_pf("%2d ", hdr->data_pins[cntr]);
        }
    debug_pf("\n");

    if (!hdr->vms8_pins[0])
        debug_pf ("\tNO VMS8 pins defined\n");
    else   
        {
        debug_pf("\tVMS8 Pins   -> ");   
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->vms8_pins[cntr]);
            }
        debug_pf("\n");
        }

    if (!hdr->vms20_pins[0])
        debug_pf ("\tNO VMS20 pins defined\n");
    else   
        {
        debug_pf("\tVMS20 Pins   -> ");   
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->vms20_pins[cntr]);
            }
        debug_pf("\n");
        }

    if (!hdr->spgs_pins[0])
        debug_pf ("\tNO SPG send pins defined\n");
    else   
        {
        debug_pf("\tSPG Send Pins   -> ");   
        for (cntr = 1; cntr <= hdr->spgs_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->spgs_pins[cntr]);
            }
        debug_pf("\n");
        }

    if (!hdr->spgr_pins[0])
        debug_pf ("\tNO SPG recv pins defined\n");
    else   
        {
        debug_pf("\tSPG Recv Pins   -> ");   
        for (cntr = 1; cntr <= hdr->spgr_pins[0]; cntr++)
            {
            debug_pf("%2d ", hdr->spgr_pins[cntr]);
            }
        debug_pf("\n");
        }
    adr = hdr->cpm_load_adr;
    debug_pf("\tCPM: %8d vectors loaded at %8d [0x%04X] through %8d [0x%04X]\n", 
                hdr->cpm_required, adr, adr, adr + hdr->cpm_required - 1, adr + hdr->cpm_required - 1);
    adr = hdr->dpm_load_adr;
    debug_pf("\tDPM: %8d vectors loaded at %8d [0x%04X] through %8d [0x%04X]\n", 
                hdr->dpm_required, adr, adr, adr + hdr->dpm_required - 1, adr + hdr->dpm_required - 1);
    adr = hdr->wcm_load_adr;
    debug_pf("\tWCM: %8d entries loaded at %8d [0x%04X] through %8d [0x%04X]\n", 
                hdr->number_wcm_entries, adr, adr, adr + hdr->number_wcm_entries - 1,
                adr + hdr->number_wcm_entries - 1);

    if (hdr->vms8_pins[0])
        {
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            pins = hdr->vms8_pins[cntr];
            debug_pf("\tVMS8 %d Input blocks loaded  at %8d [0x%4X]\n", pins, hdr->vms8_in_adr[pins-1],hdr->vms8_in_adr[pins-1]);
            debug_pf("\t\tPin %d size %8d \n", pins,hdr->vms8_input_size[pins-1]);
            }
        for (cntr = 1; cntr <= hdr->vms8_pins[0]; cntr++)
            {
            pins = hdr->vms8_pins[cntr];
            debug_pf("\tVMS8 %d Output blocks loaded at %8d [0x%4X]\n", pins, hdr->vms8_out_adr[pins-1],hdr->vms8_out_adr[pins-1]);
            }
        }
    if (hdr->vms20_pins[0])
        {
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            pins = hdr->vms20_pins[cntr];
            debug_pf("\tVMS20 %d Input blocks loaded at  %8d [0x%4X]\n", pins, hdr->vms20_in_adr[pins-1],hdr->vms20_in_adr[pins-1]);
            debug_pf("\t\tPin %d size %8d \n", pins,hdr->vms20_input_size[pins-1]);
            }
        for (cntr = 1; cntr <= hdr->vms20_pins[0]; cntr++)
            {
            pins = hdr->vms20_pins[cntr];
            debug_pf("\tVMS20 %d Output blocks loaded at %8d [0x%4X]\n", pins, hdr->vms20_out_adr[pins-1],hdr->vms20_out_adr[pins-1]);
            }
        }
    }

/*-h-   VOID    d_print_ccode_image(code)
 *                                              
 *  CONTROL_MICROCODE    *code;
 *  
 *  Prints out the control pattern microcode.
 * 
 */  

VOID d_print_ccode_image (CPM_UCODE_ENTRY  *code)
    {
    if (!code)
        debug_pf ("\nControl Pattern Microcode Listing\n");
    else   
        {
        debug_pf(d_sequencer( code->igins_seq ), code->igdat );
        debug_pf(d_microcode( code ), code->igdat,code->igdat,code->igdat);
        debug_pf("\tWaveform offset = %06d\n", (code->wca_cpa));
        }
    }


/*-h-   VOID    d_print_dcode_image(code)
 *                                              
 *  DATA_MICROCODE    *code;
 *  
 *  Prints out the data pattern microcode.
 * 
 */  

VOID d_print_dcode_image (DPM_UCODE_ENTRY  *code)
    {
    WORD    *code_words;               


    if (!code)
        debug_pf ("\nData Pattern Microcode Listing\n");
    else   
        {
        code_words = (WORD *)code;
        debug_pf("\tData microcode = %04x %04x", code_words[0], code_words[1]);
        if (code->burst)
            debug_pf(" RPT %4d",((code->burst_count + 3) & 0xFF));
        else
            debug_pf("         ");
    
        debug_pf(" Waveform offset = %06d\n", code_words[1]);
        }
    }

/*-h- VOID d_print_spgr_syntax (spg,  wd )
 *
 *      SPG_UCODE_ENTRY    *spg   - pointer to code
 *               
 *      D_print_spg_code prints out the spg microcode for a control pattern
 */ 
VOID d_print_spgr_syntax(SPG_UCODE_ENTRY *spg, WORD )  
    {
    FAST WORD   code;

    code = spg->code;
    if ((code & SPG_OP_MASK) == SPGR_PAUSE)
        debug_pf("\tpse");
    else if ((code & SPG_OP_MASK) == SPGR_RESUME)
        debug_pf("\tres");
    else  
        {
        if (code & SPGR_LAL)
            debug_pf("\tlal");

        if (code & SPGR_LAU)
            debug_pf("\tlau");

        if (code & SPGR_STEP)
            debug_pf("\tsp");

        if (code & SPGR_MOVE_ADR)
            debug_pf("\tma");
        }
    if (code & SPGR_TBIT)
        debug_pf("\ttb");

    if (code & SPGR_TWORD)
        debug_pf("\ttw");

    debug_pf("\n");
    }

/*-h- VOID d_print_spgs_syntax (spg,  wd)
 *
 *      DSPG_UCODE_ENTRY    *dsp   - pointer to code
 *               
 *      D_print_spg_code prints out the spg microcode for a control pattern
 */ 
VOID d_print_spgs_syntax(SPG_UCODE_ENTRY *spg, WORD )                 
    {
    FAST WORD   code;

    code = spg->code;

    if ((code & SPG_OP_MASK) == SPGS_PAUSE)
        debug_pf("\tpse");
    else if ((code & SPG_OP_MASK) == SPGS_RESUME)
        debug_pf("\tres");
    else 
        {
        if (code & SPGS_LAL)
            debug_pf("\tlal");

        if (code & SPGS_LAU)
            debug_pf("\tlau");

        if (code & SPGS_STEP)
            debug_pf("\tsp");

        if (code & SPGS_MOVE_ADR)
            debug_pf("\tma");
        }
    debug_pf("\n");
    }

/*-h-   VOID    d_print_spgscode_image(pin_no, code)
 *                                              
 *  SPG_UCODE_ENTRY    *code;
 *  
 *  Prints out the spg send microcode.
 * 
 */  
VOID d_print_spgscode_image (WORD  pin_no, SPG_UCODE_ENTRY    *code)
    {
    WORD    *code_words;               
    if (!code)
        debug_pf ("\nSPG Send Microcode Listing for Pin %d\n", pin_no);
    else   
        {
        code_words = (WORD *)code;
        debug_pf("\tSPGS microcode = %02x", code_words[0]);
        d_print_spgs_syntax(code,pin_no);
        }
    }                                
/*-h-   VOID    d_print_spgrcode_image(pin_no, code)
 *                                              
 *  SPG_UCODE_ENTRY    *code;
 *  
 *  Prints out the spg send microcode.
 * 
 */  

VOID d_print_spgrcode_image (WORD   pin_no, SPG_UCODE_ENTRY    *code)

    {
    WORD    *code_words;               

    if (!code)
        debug_pf ("\nSPG Recv Microcode Listing for Pin %d\n", pin_no);
    else   
        {
        code_words = (WORD *)code;
        debug_pf("\tSPGR microcode = %02x", code_words[0]);
        d_print_spgr_syntax( (SPG_UCODE_ENTRY *)code, pin_no);
        }
    }                                
/*-h-   VOID    d_print_dspcode_image(pin_no, code)
 *                                              
 *  VMS20_UCODE_ENTRY    *code;
 *  
 *  Prints out the data pattern microcode.
 * 
 */  

VOID d_print_dspcode_image (WORD  pin_no, VMS20_UCODE_ENTRY *code )

    {
    WORD    *code_words;               


    if (!code)
        debug_pf ("\nVMS20 Microcode Listing for Pin %d\n", pin_no);
    else   
        {
        code_words = (WORD *)code;
        debug_pf("\tDSP microcode = %04x %04x\n", code_words[0], code_words[1]);

//        d_print_dsp_syntax(code,NO);
        }
    }                                
/*-h-   VOID    d_print_vms8code_image(pin_no, code)
 *                                              
 *  VMS8_UCODE_ENTRY    *code;
 *  
 *  Prints out the data pattern microcode.
 * 
 */  

VOID d_print_vms8code_image (WORD  pin_no, VMS8_UCODE_ENTRY *code )

    {
    WORD    *code_words;               
    LWORD   *code_lwords;

    if (!code)
        debug_pf ("\nVMS8 Microcode Listing for Pin %d\n", pin_no);
    else   
        {
        code_words = (WORD *)code;
        code_lwords = (LWORD *)code;

        debug_pf("\tVMS8 Freq = %08x Phase = %04x Chroma = %04x Luma = %04x MCB = %04x\n", 
           code_lwords[0], code_words[2], code_words[3], code_words[4], code_words[5]);

//        d_print_dsp_syntax(code,NO);
        }
    }                                
