/*******************************************************************************
 *  rf3g_stmts.c - Parser for LTX2 RF3G test statements
 *
 *      Copyright 1997, LTX Corporation, Westwood, MA  
 *******************************************************************************
 *
 *
 *******************************************************************************
 *  REVISION HISTORY:   (Most Recent First)
 *
 *  99-06-01    gjr   added comments and SYN: syntax collection
 *  98-04-21    pk    disable 'set rf3g sotred state max' syntax - it's not needed since the driver allocates
 *                1000 stored states at boot time. We can't do a full 2000 stored states because
 *                the SME03 generators only support 1000.
 *  98-04-17    pk    support RESBW_112
 *  98-03-14    pk    - remove yet another RICEism: load / store rf3g state can't have LWORD flags
 *                in the packet!! this violates consistencyt with load / store system state !!!!
 *  98-02-19    pk    - remove 'level' from read wbif path gain into <fexpr>
 *  98-02-13    pk    - add new syntax to support RF3G Cal/Checker programs
 *            - change flag from WORD to LWORD
 *  98-01-29    pk    measure / read rf3g ... statements are supposed to compile as:
 *                ...|  level   | into <variable>
 *                   |  dbmlevel|
 *            , not into | level    |  <variable>
 *                   |  dbmlevel|
 *  98-01-17    pk      clean up various inconsistencies in set rf3g source / aux source
 *                syntax generation:
 *
 *                    - limit the size of float / double arrays that can be
 *                        passed to the driver; Cadence arrays are
 *                        effectively unlimited in size; the driver needs
 *                        at most 2 floats / doubles; passing 1K or greater
 *                        arrays in an action packet can be hazardous to
 *                        system health !!!!!
 *  97-12-11    rice    Add set and read address syntax parsing.
 *  97-09-16    rice    Disconnect [source|measure] ports is now word or set with no list.
 *  97-09-12    rice    Reduced opcodes used on connect/disconnect.
 *  97-09-09    pk      fix opcode set to 0 bug in rf3g_set_stmts()
 *  97-07-28    rice    Created.
 *
 *******************************************************************************
 *
 *******************************************************************************
 *
 *SYN:USR: --  RF3G USER SYNTAX SUMMARY
 *SYN:USR: --  ========================
 *SYN:USR: --  
 *SYN:LTX: --  RF3G LTX-ONLY SYNTAX SUMMARY
 *SYN:LTX: --  ============================
 *SYN:LTX: --  
 *
 * IMPORTANT NOTE:  Please maintain the 'SYN:' prefix.  This lets us generate
 *                  a syntax sheet from the makefile.
 *
 *******************************************************************************
 *
 *******************************************************************************
 *  rf3g_stmts.c - Parser for LTX2 Radio Frequency CS TM
 *                           
 *
 *  EXPORT VOID rf3g_set_stmts (STMT *s)
 *  EXPORT VOID rf3g_connect_stmts (STMT *s)
 *  EXPORT VOID rf3g_disconnect_stmts (STMT *s)
 *  EXPORT VOID rf3g_store_stmts (STMT *s)
 *  EXPORT VOID rf3g_load_stmts (STMT *s)
 *  EXPORT VOID rf3g_measure_stmts (STMT *s)
 *  EXPORT VOID rf3g_reset_stmts (STMT *s)
 *  EXPORT VOID rf3g_read_stmts (STMT *s)
 *  EXPORT VOID rf3g_write_stmts (STMT *s)
 *  
 *******************************************************************************
 *
 *
 */  

#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/rf3g_stmts.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/head_util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/global_opcodes.h"
#include "include/rf3g.h"
#include "include/rf3g_fcttab.h"
#include "include/rf3g_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"
#include "include/tm_bidir.h"
#include "include/saps.h"
#include "include/bif.h"
#include "include/tsc_subs.h"
#include "include/tsc_form_subs.h"
#include "include/t_stmts_util.h" 
#include "include/globals.h"
#include "include/dp_subs.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/statement.h"
#include "include/heap.h"
#include "include/expr.h" 

PRIVATE VOID get_elists_for_gen_gpib ( RF3G_GEN_VALS gen_val,
                                       E_LIST **el_bus, E_LIST **el_adr )
    {
    WORD        bus_num;
    WORD        adr_num;

    if ( RF3G_SRC_GEN_1 == gen_val )
        {
        bus_num = 0;
        adr_num = RF3G_SRC1_ADDR;
        }
    else if ( RF3G_SRC_GEN_2 == gen_val )
        {
        bus_num = 0;
        adr_num = RF3G_SRC2_ADDR;
        }
    else /* RF3G_LO_GEN_1 */
        {
        bus_num = 1;
        adr_num = RF3G_LO1_ADDR;
        }

    *el_bus = fill_int_elist (ST_WORD, bus_num );
    *el_adr = fill_int_elist (ST_WORD, adr_num );
    }

/* PRIVATE FUNCTIONS used to parse calibrate rf3g statement */

/*-h-   PRIVATE VOID send_pm_clk_packet(pm_stmt, pm_el, opcode, op_sys, tm_r, sys_r, src_r)
 *
 *      build, and send an action packet to the PACEMAKER to drive, or release
 *      the pm clk lines specified in a connect / disconnect statement
 *
 */

PRIVATE VOID send_pm_clk_packet(STMT *pm_stmt, E_LIST *pm_el, LCOUNT opcode,
                                LCOUNT op_sys, WORD tm_r, WORD sys_r, WORD src_r)
    {
    FP_LIST *pm_fp;

    pm_el->size = PM_MAX_BIDIR_LINES;

    /* 2nd, set up a STMT for the PM action packet */
    pm_stmt->cont = new_stmt();
    pm_stmt->cont->s_type = AP_WRITE;
    pm_stmt->cont->typ.write_ap.w_ap_flags = 0;
    pm_stmt->cont->typ.write_ap.device = TM_PACEMAKER;

    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD,
                               BIDIR_RULE(tm_r, sys_r, src_r));
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, TM_PVI);
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, op_sys);
    tsc_fill_and_append_int_el(&pm_el, (WORD) ST_WORD, 0);

    pm_fp = tsc_build_fp(opcode, pm_el);
    tsc_build_write_ap(pm_stmt->cont, (E_LIST *)NULL, tsc_build_fp(TM_PACEMAKER, (E_LIST *)NULL),
                       pm_fp, fp_end);
    }


/*-h-   PRIVATE VOID get_level_s (flags)
 *
 *      get_level_s gets a level or dbmlevel token and sets the appropriate flags.
 *
 *      SYNTAX:
 *               | level     | 
 *               | dbmlevel  |
 *               | dbm_level |
 *               | dbm level |
 *
 */

PRIVATE VOID get_level_s (LWORD *flags)
    {
    if (found_id ("dbmlevel"))
        *flags |= DBMLEVEL_OPT;
    else if (found_id ("level"))
        *flags |= LEVEL_OPT;
    else if (found_id ("dbm_level"))
        *flags |= DBMLEVEL_OPT;
    else if (found_id ("dbm"))
        if (found_id ("level"))
            *flags |= DBMLEVEL_OPT;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'level'");
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'level' or 'dbmlevel'");
    }



/*-h-   PRIVATE VOID get_level_el (el_head, typ, type_flags, flags, max, msg)
 *
 *      get_level_el gets a level or dbmlevel expression and appends it to 
 *      end of the linked expression list.
 *
 *      SYNTAX:
 *               | level    | to <type-expr>
 *               | dbmlevel | 
 *
 */

PRIVATE VOID get_level_el (E_LIST  **el_head, TDEF typ, WORD type_flags,
                           LWORD *flags, LCOUNT max, const char *msg)
    {
    E_LIST  *ell        = (E_LIST *)NULL;
    E_LIST  *elll       = (E_LIST *)NULL;
    WORD     level_type = 0;

    if (found_id ("dbmlevel"))
        *flags |= DBMLEVEL_OPT;
    else if (found_id ("level"))
        *flags |= LEVEL_OPT;
    else if (found_id ("dbm_level"))
        *flags |= DBMLEVEL_OPT;
    else if (found_id ("dbm"))
        if (found_id ("level"))
            *flags |= DBMLEVEL_OPT;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'level'");
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), msg);

    /* ... |level   | to <type-expr> ... */
    /*     |dbmlevel|                    */
    need (K_TO);
    ell = tsc_get_el (typ, type_flags);
    if (ell->expr->typ.dim)
        {
        if (num_elements(ell->expr->typ.dim) > max)
            {
            p_error(GENERIC, "Max rf3g level array size exceeded, use slice, or smaller array");
            }
        elll        = (E_LIST *) calloc (1, sizeof (E_LIST));
        elll->expr  = fill_int_expr (ST_WORD, num_elements (ell->expr->typ.dim));
        elll->next  = ell;
        ell->flags  = VD_DATA; /* ell is a float array */
        *flags     |= LEVEL_ARRAY;
        ell         = elll;
        }
    tsc_append_el (el_head, ell);
    }


/*-h-   PRIVATE VOID get_freq_el (el_head, typ, type_flags, flags, max, msg)
 *
 *      get_freq_el gets the freq expression and appends it to 
 *      end of the linked expression list.
 *
 *      SYNTAX:
 *               freq[uency] to <type-expr>
 *
 */

PRIVATE VOID get_freq_el (E_LIST  **el_head, TDEF typ, WORD type_flags,
                          LWORD *flags, LCOUNT max, const char *msg)
    {
    E_LIST  *ell        = (E_LIST *)NULL;
    E_LIST  *elll       = (E_LIST *)NULL;

    if (!(found_id ("freq") || found_id ("frequency") || found_id ("frequencies")))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), msg);
    need (K_TO);
    ell = tsc_get_el (typ, type_flags);
    if (ell->expr->typ.dim)
        {
        if (num_elements(ell->expr->typ.dim) > max)
            {
            p_error(GENERIC, "Max rf3g frequency array size exceeded, use slice, or smaller array");
            }
        elll        = (E_LIST *) calloc (1, sizeof (E_LIST));
        elll->expr  = fill_int_expr (ST_WORD, num_elements (ell->expr->typ.dim));
        elll->next  = ell;
        ell->flags  = VD_DATA; /* ell is a float array */
        *flags     |= FREQ_ARRAY;
        ell         = elll;
        }
    tsc_append_el (el_head, ell);
    }


/*-h-   PRIVATE VOID get_maxlevel_el (el_head, typ, type_flags, flags, max, msg, must_have)
 *
 *      get_maxlevel_el gets a level or maxdbmlevel expression and appends it to 
 *      end of the linked expression list.
 *
 *      SYNTAX:
 *               | maxlevel    | to <type-expr>
 *               | maxdbmlevel | 
 *
 */

PRIVATE VOID get_maxlevel_el (E_LIST  **el_head, TDEF typ, WORD type_flags, 
                              LWORD *flags, LCOUNT max, const char *msg, BOOL must_have)
    {
    E_LIST  *ell        = (E_LIST *)NULL;
    E_LIST  *elll       = (E_LIST *)NULL;
    WORD     level_type = 0;

    if (found_id ("maxdbmlevel"))
        *flags |= MAXDBMLEVEL_OPT;
    else if (found_id ("maxlevel"))
        *flags |= MAXLEVEL_OPT;
    else if (found_id ("max_level"))
        *flags |= MAXLEVEL_OPT;
    else if (found_id ("maxdbm_level"))
        *flags |= MAXDBMLEVEL_OPT;
    else if (found_id ("max_dbm_level"))
        *flags |= MAXDBMLEVEL_OPT;
    else if (found_id ("max"))
        if (found_id ("level"))
            *flags |= MAXLEVEL_OPT;
        else if (found_id ("dbmlevel"))
            *flags |= MAXDBMLEVEL_OPT;
        else if (found_id ("dbm"))
            if (found_id ("level"))
                *flags |= MAXDBMLEVEL_OPT;
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'level'");
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), msg);
    else if (must_have)
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), msg);

    /* if maxlevel is an option, we only continue if we find it, otherwise always */
    if (must_have || (*flags & MAXLEVEL_OPT) || (*flags & MAXDBMLEVEL_OPT)) 
        {
        /* ... |maxlevel   | to <type-expr> ... */
        /*     |maxdbmlevel|                    */
        need (K_TO);
        ell = tsc_get_el (typ, type_flags);
        if (ell->expr->typ.dim)
            {
            if (num_elements(ell->expr->typ.dim) > max)
                {
                p_error(GENERIC, "Max rf3g level array size exceeded, use slice, or smaller array");
                }
            elll        = (E_LIST *) calloc (1, sizeof (E_LIST));
            elll->expr  = fill_int_expr (ST_WORD, num_elements (ell->expr->typ.dim));
            elll->next  = ell;
            ell->flags  = VD_DATA; /* ell is a float array */
            *flags     |= MAXLEVEL_ARRAY;
            ell         = elll;
            }
        tsc_append_el (el_head, ell);
        }
    }


/*-h-   PRIVATE VOID get_resbw_and_append_el (el_ptr, res28, res200, res450, res1k, res3125, resbw112)
 *
 *      get_resbw_and_append_el gets the resbw expression value and appends it to the
 *      end of the linked expression list.
 *
 *      SYNTAX:
 *               | resbw_28   |
 *               | resbw_200  | 
 *               | resbw_450  | 
 *               | resbw_1k   | 
 *               | resbw_3125 |
 *         | resbw_112  }
 *
 */

PRIVATE VOID get_resbw_and_append_el (E_LIST **el_ptr, WORD res28, WORD res112, WORD res200, WORD res450, WORD res1k, WORD res3125)
    {
    if (res28 && (found_id ("resbw_28") || found_id ("resbw28")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res28);
    else if (res112 && (found_id ("resbw_112") || found_id ("resbw112")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res112);
    else if (res200 && (found_id ("resbw_200") || found_id ("resbw200")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res200);
    else if (res450 && (found_id ("resbw_450") || found_id ("resbw450")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res450);
    else if (res1k && (found_id ("resbw_1k") || found_id ("resbw1k") || found_id ("resbw_1000") || found_id ("resbw1000")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res1k);
    else if (res3125 && (found_id ("resbw_3125") || found_id ("resbw3125")))
        tsc_fill_and_append_int_el (el_ptr, ST_WORD, res3125);
    else
        {
        TEXT msg[80], buff[80];

        *msg = *buff = '\0';
        if (res28) 
            {
            if (*msg != '\0') strcat (msg, ", ");
            strcat (msg, buff);
            strcpy (buff, "'resbw_28'");
            }
        if (res112) 
            {
            if (*msg != '\0') strcat (msg, ", ");
            strcat (msg, buff);
            strcpy (buff, "'resbw_112'");
            }
        if (res200) 
            {
            strcpy (msg, buff);
            strcpy (buff, "'resbw_200'");
            }
        if (res450) 
            {
            if (*msg != '\0') strcat (msg, ", ");
            strcat (msg, buff);
            strcpy (buff, "'resbw_450'");
            }
        if (res1k) 
            {
            if (*msg != '\0') strcat (msg, ", ");
            strcat (msg, buff);
            strcpy (buff, "'resbw_1k'");
            }
        if (res3125) 
            {
            if (*msg != '\0') strcat (msg, ", ");
            strcat (msg, buff);
            strcpy (buff, "'resbw_3125'");
            }
        if (*msg != '\0') strcat (msg, " or ");
        strcat (msg, buff);
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), msg);
        }
    }


/*******************************************************************************
 *  NOTE:   THE ROUTINES USED IN THIS FILE FOR PARSING, AND FORMING
 *          THE EXPRESSION LIST, FUNCTION PACKET LIST, AND ACTION
 *          PACKET ARE IMPORTED IN THE "include/tsc.h".
 *******************************************************************************
 */
 
/*-h- EXPORT VOID rf3g_set_stmts (STMT *s) .....................................
 *
 *  SYNTAX :
 *  
 *SYN:LTX: set rfp w_adr <lexpr> to <wexpr>
 *SYN:LTX: set rfp l_adr <lexpr> to <lexpr>
 *SYN:LTX: set rfp f_adr <lexpr> to <fexpr>
 *SYN:LTX: set rfp d_adr <lexpr> to <dexpr>
 *SYN:LTX:
 *SYN:LTX: set rfp debug flag to <wexpr>
 *SYN:LTX: 
 *SYN:LTX: set rf3g ltx_internal_use_only generator <lexpr> range to | standard |
 *SYN:LTX:                                                           | fast     |
 *SYN:LTX:                                          
 *SYN:LTX: 
 *SYN:LTX: set rf3g ltx_internal_use_only generator <lexpr> | level   | to <fexpr> freq to <dexpr>
 *SYN:LTX:                                                  | dbmlevel|
 *SYN:LTX: 
 *SYN:LTX: --        where generator is 1 of: 1, for source 1,
 *SYN:LTX: --                                 2, for source 2,
 *SYN:LTX: --                                 3, for local oscillator 1
 *SYN:LTX: --        level is restricted to 1 float, and freq is restricted to 1 double
 *SYN:LTX:                                                   
 *SYN:LTX: set rf3g ltx_internal_use_only register <lexpr> to <lexpr> [ with mask of <lexpr> ]  
 *SYN:LTX: 
 *SYN:LTX: --       Register       Reference Number
 *SYN:LTX: --       ========       ================
 *SYN:LTX: --       MEASM_INPUT           1         ( address  0x200 )
 *SYN:LTX: --       FILADC_IN             2         ( address  0x204 )
 *SYN:LTX: --       PM_CLK_FLAG           3         ( address  0x208 )
 *SYN:LTX: --       SRC1CLK               4         ( address  0x300 )
 *SYN:LTX: --       SRC2CLK               5         ( address  0x304 )
 *SYN:LTX: --       MEASMCLK              6         ( address  0x308 )
 *SYN:LTX: --       IFCLK                 7         ( address  0x30C )
 *SYN:LTX: --       DIAGCLK               8         ( address  0x31C )
 *SYN:LTX:
 *SYN:USR: set rf3g source port |<wexpr>   | [twotone] | level    | to | <fexpr>     | ...
 *SYN:USR:                      |<setexpr> |           | dbmlevel |    | <farray[2]> |  
 *SYN:USR:                      |<listexpr>|
 *SYN:USR:
 *SYN:USR:     ... freq to |<dexpr>    | [| maxlevel      to   <fexpr>     |] [|range to  standard |]
 *SYN:USR:                 |<darray[2]>|  | maxdbmlevel   to   <fexpr>     |   |range to  fast     |
 *SYN:USR:                                | maxlevel      to   <farray[2]> |
 *SYN:USR:                                | maxdbmlevel   to   <farray[2]> |
 *SYN:USR:
 *SYN:USR set rf3g source port |<wexpr>   | [twotone] | level    | to | <fexpr>  | ...
 *SYN:USR                      |<setexpr> |           | dbmlevel |    | <farray> |  
 *SYN:USR                      |<listexpr>|
 *SYN:USR
 *SYN:USR     ... freq to | <dexpr>  | [| maxlevel      to   <fexpr>  |] [|range to  standard |]
 *SYN:USR                 | <darray> |  | maxdbmlevel   to   <fexpr>  |   |range to  fast     |
 *SYN:USR                               | maxlevel      to   <farray> |
 *SYN:USR                               | maxdbmlevel   to   <farray> |
 *SYN:USR
 *SYN:USR: set rf3g measure port |<wexpr>  | as aux source | level    | to <fexpr> freq to <dexpr>
 *SYN:USR:                       |<setexpr>|               | dbmlevel |                           
 *SYN:USR:           
 *SYN:USR: set rf3g measure port <wexpr> mode to total rms [for <lexpr>  points] | maxlevel    | to <fexpr> freq to <dexpr> 
 *SYN:USR:                                                                       | maxdbmlevel |
 *SYN:USR:
 *SYN:USR: set rf3g measure port <wexpr> mode to cw with | resbw_28   | | maxlevel    | to <fexpr> freq to <dexpr> 
 *SYN:USR:                                               | resbw_112  | | maxdbmlevel |
 *SYN:USR:                                               | resbw_200  |
 *SYN:USR:                                               | resbw_450  |
 *SYN:USR:                                               | resbw_1k   |
 *SYN:USR:                                               | resbw_3125 |
 *SYN:USR:
 *NO DRIVER SUPPT: set rf3g measure port <wexpr> mode to ratio with | resbw_28   | utp_delay of <wexpr> | maxlevel    | to <fexpr> freq to <dexpr> 
 *NO DRIVER SUPPT:                                                  | resbw_112  |                      | maxdbmlevel |
 *NO DRIVER SUPPT:                                                  | resbw_200  |
 *NO DRIVER SUPPT:                                                  | resbw_450  |
 *NO DRIVER SUPPT:                                                  | resbw_1k   |
 *NO DRIVER SUPPT:                                                  | resbw_3125 |
 *NO DRIVER SUPPT:
 *NO DRIVER SUPPT: set rf3g measure port <wexpr> mode to frequency with | resbw_28   | | maxlevel    | to <fexpr> freq to <dexpr> 
 *NO DRIVER SUPPT:                                                      | resbw_112  | | maxdbmlevel | 
 *NO DRIVER SUPPT:                                                      | resbw_450  |
 *NO DRIVER SUPPT:                                                      | resbw_3125 |
 *NO DRIVER SUPPT:
 *SYN:USR: set rf3g measure port <wexpr> mode to wbif with lo to <dexpr> | maxlevel    | to <fexpr> freq to <dexpr> [path gain into <fvar>] 
 *SYN:USR:                                                               | maxdbmlevel |
 *SYN:USR:
 *SYN:USR: set rf3g measure port <wexpr> mode to noise figure | maxlevel    | to <fexpr> freq to <dexpr>                 
 *SYN:USR:                                                    | maxdbmlevel |
 *SYN:USR:
 *
 *..............................................................................
 */ 
EXPORT VOID rf3g_set_stmts 
(
    STMT *s
    )
    {
    LVAL     lv;
    E_LIST  *el        = (E_LIST *)NULL;
    E_LIST  *ell       = (E_LIST *)NULL;
    E_LIST  *el_prep   = (E_LIST *)NULL;
    FP_LIST *fp_set    = (FP_LIST *)NULL;
    WORD     port_type = 0, opcode = 0;
    LWORD    flags = 0;

    /* ... set rf3g ?*_adr <lwexpr> to <?*expr>..., or
     * ... set rf3g debug flag to on | off | <wexpr>
     */
    if (tsc_form_set_adr(s) || tsc_form_set_debug_flag(s))
        return;

#ifdef EVER_NEEDED    
    /* set rf3g max stored states to <wexpr> */
    if (found_id ("max"))
        {
        need_id ("stored");
        need_id ("states");
        need (K_TO);
        tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_SET_MAX, el), fp_end);
        return;
        }
#endif
    
    /* set rf3g source ... */
    else if (found_id ("source"))      port_type = 1;

    /* set rf3g measure ... */
    else if (found (K_MEASURE))        port_type = 2;

    /* set rf3g internal_use_only | generator |... 
     *                            | register  |... */
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("generator"))    /* ... generator <lwexpr> | level   | to <fexpr> freq to <dexpr>
                                       *                        | dbmlevel|
                                       */
            {
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);
            if ( found_id ("range") )
                {
                need ( K_TO );
                if ( found_id ( "standard" ) )
                    {
                    tsc_append_el (&el, tsc_fill_int_el (ST_LWORD, RF3G_STANDARD_RANGE));
                    }
                else if ( found_id ( "fast" ) )
                    {
                    tsc_append_el (&el, tsc_fill_int_el (ST_LWORD, RF3G_FAST_RANGE));
                    }
                else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'standard' or 'fast'");

                fp_set = tsc_build_fp(RF3G_SET_SRC_RANGE, el);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
                return;
                }
            else
                {
                get_level_el (&el, float_typ, SCALAR, 
                              &flags, 1, "'level' or 'dbmlevel'");
    
                get_freq_el (&el, double_typ, SCALAR, &flags, 1, "'freq'");

                el_prep = tsc_fill_int_el(ST_LWORD, flags);
                tsc_append_el(&el_prep, el);
                fp_set = tsc_build_fp(RF3G_SET_GENERATOR, el_prep);
                tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
                return;
                }
            }
        else if (found_id("register")) /* register <lexpr> to <lexpr> [ with mask of <lexpr> ] */
            {
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register # */
            need(K_TO);
            tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register data */
            if (found_id("with"))
                {
                need(K_MASK);
                need(K_OF);
                flags |= MASK_OPT;
                tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register mask */
                }
            else if (!found(L_EOL))
                {
                p_error(GENERIC, "End of line expected");
                }
    
            el_prep = tsc_fill_int_el(ST_LWORD, flags);
            tsc_append_el(&el_prep, el);
            fp_set = tsc_build_fp(RF3G_SET_REGISTER, el_prep);
            tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end);
            return;
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "'generator' or 'register'");
        }
        
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'source', 'measure' 'ltx_internal_use_only' or 'max'");

    /* set rf3g [source or measure] port ... */
    need_id ("port");

    /* set rf3g source port <set-list-word-expr> ... */
    if (port_type == 1)
        {
        tsc_get_and_append_el (&el, set_list_word_typ, DEFAULT_TC);
        switch (el->expr->typ.base_typ)
            {
            case ST_WORD:
                flags |= PORT_WORD;
                break;

            case ST_SET:
                el->size  = RF_MAX_PORTS;
                flags    |= PORT_SET;
                break;

            case ST_LIST:
                if (el->expr->e_type == X_LISTCON)
                    flags |= PORT_CLIST;

                else
                    {
                    el->flags  = VD_DATA;
                    flags     |= PORT_VLIST;
                    }

                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "word, set or list expression");
                break;
            }

        /* set rf3g source port <set-list-word-expr> twotone ... */
        /* first word here specifies twotone */
        if (found_id ("twotone"))    flags |= TWOTONE_OPT;

        opcode = RF3G_SET_SRC;
            
        /* set rf3g source port <set-list-word-expr> |level   | ... */
        /*                                           |dbmlevel| */
        get_level_el (&el, flt_array_typ, SCALAR + ANY_ARRAY, 
                      &flags, 2, "'twotone', 'level' or 'dbmlevel'");

        /* set rf3g source port <set-list-word-expr> |level   | to |<fexpr> | freq to |<dexpr> | ... */
        /*                                           |dbmlevel|    |<farray>|         |<darray>| */
        get_freq_el (&el, dbl_array_typ, SCALAR + ANY_ARRAY, &flags, 2, "'freq'");

            /* set rf3g source ... [|maxlevel   | to |<fexpr> |] ... */
            /*                      |maxdbmlevel|    |<farray>|      */
        get_maxlevel_el (&el, flt_array_typ, SCALAR + ANY_ARRAY, 
                         &flags, 2, "'maxlevel' or 'maxdbmlevel'", NO);

        if ( found_id ( "range" ) )
            {
            flags |= RANGE_SPECIFIED;
            need ( K_TO );
            if ( found_id ( "standard" ) )
                {
                tsc_append_el (&el, tsc_fill_int_el (ST_LWORD, RF3G_STANDARD_RANGE));
                }
            else if ( found_id ( "fast" ) )
                {
                tsc_append_el (&el, tsc_fill_int_el (ST_LWORD, RF3G_FAST_RANGE));
                }
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'standard' or 'fast'");
            }
        
        if (found (K_AT))
            {
            need_id ("event");
            flags |= AT_EVENT_OPT;
            el_prep = tsc_get_el (word_typ, DEFAULT_TC);
            }
        else if (found (L_EOL))
            el_prep = tsc_fill_int_el (ST_WORD, NO);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'maxlevel', 'maxdbmlevel', 'at event' or 'end of line'");

        /* Place 'at event' first, followed by flags and then the rest */
        tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
        tsc_append_el (&el_prep, el);

        fp_set = tsc_build_fp (opcode, el_prep);
        }

    /* set rf3g measure port ... */
    else if (port_type == 2)
        {
        el = get_elist(set_word_typ);

        /* set rf3g measure port <word-set-expr> as aux source ... */
        if (found_id ("as"))
            {
            /* Always make a set */
            if ( el->expr->typ.base_typ == ST_WORD )
                el->expr  = convert_int_to_set( el->expr );
            else if ( el->expr->typ.base_typ != ST_SET )
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "word or set expression required");
            el->size = RF_MAX_PORTS;

            if (found_id ("aux"))
                need_id ("source");
            else if (!(found_id ("auxsource") || found_id ("aux_source")))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'aux source'");

            /* set rf3g measure port <set-word-expr> as aux source |level   | ... */
            /*                                                     |dbmlevel| */
            get_level_el (&el, float_typ, DEFAULT_TC, &flags, 2, "'level' or 'dbmlevel'");

            /* set rf3g measure port <set-word-expr> as aux source |level   | to |<fexpr> | freq to |<dexpr> | ... */
            /*                                                     |dbmlevel|                                      */
            get_freq_el (&el, double_typ, DEFAULT_TC, &flags, 2, "'freq'");

            if (found (K_AT))
                {
                need_id ("event");
                flags |= AT_EVENT_OPT;
                el_prep = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_prep = tsc_fill_int_el (ST_WORD, NO);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'at event' or 'end of line'");

            /* Place 'at event' first, followed by flags and then the rest */
            tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
            tsc_append_el (&el_prep, el);

            fp_set = tsc_build_fp (RF3G_SET_AUX, el_prep);
            }

        /* set rf3g measure port <wexpr> mode to ... */
        else if (found (K_MODE))
            {
            /* we accepted more than just a <wexpr> above, test to make sure all we have is a <wexpr> */
            if (el->expr->typ.base_typ != ST_WORD)
                p_error_2str ((LCOUNT)BAD_OPTION, "word expression", "set measure port <wexpr> mode");

            need (K_TO);

            /* set rf3g measure port <wexpr> mode to total rms [for <lexpr> points]
             *        maxlevel to <fexpr> freq to <dexpr> 
             */
            if (found_id ("total"))
                {
                need_id ("rms");
                opcode = RF3G_SET_RMS;
                if (found (K_FOR))
                    {
                    flags |= POINTS_OPT;
                    tsc_get_and_append_el (&el, lword_typ, DEFAULT_TC);
                    need_id ("points");
                    }
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                }

            /* set rf3g measure port <wexpr> mode to wbif lo to <dexpr>   */
            /*     maxlevel to <fexpr> freq to <dexpr> [path gain into <fexpr>]  */
            else if (found_id ("wbif"))
                {
                need_id ("with");
                need_id ("lo");
                need (K_TO);
                tsc_get_and_append_el (&el, double_typ, DEFAULT_TC);
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                if (found_id ("path_gain") || (found_id ("path") && found_id ("gain")))
                    {
                    flags |= GAIN_OPT;
                    need_id ("into");
                    get_lval (&float_typ, &lv, DEFAULT_TC);
                    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
                    }
                opcode = RF3G_SET_WBIF;
                }

            /* set rf3g measure port <wexpr> mode to noise figure         */
            /*     maxlevel to <fexpr> freq to <dexpr>  */
            else if (found_id ("noise"))
                {
                need_id ("figure");
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                opcode = RF3G_SET_NOISE;
                }

            /* set rf3g measure port <wexpr> mode to cw with |resbw_28  | */
            /*                                               |resbw_112 | */
            /*                                               |resbw_200 | */
            /*                                               |resbw_450 | */
            /*                                               |resbw_1k  | */
            /*                                               |resbw_3125| */
            /*     maxlevel to <fexpr> freq to <dexpr>  */
            else if (found_id ("cw"))
                {
                need_id ("with");
                get_resbw_and_append_el (&el, RESBW_28, RESBW_112, RESBW_200, RESBW_450, RESBW_1K, RESBW_3125);
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                opcode = RF3G_SET_CW;
                }

            /* set rf3g measure port <wexpr> mode to ratio with |resbw_28  | */
            /*                                                  |resbw_112 | */
            /*                                                  |resbw_200 | */
            /*                                                  |resbw_450 | */
            /*                                                  |resbw_1k  | */
            /*                                                  |resbw_3125| */
            /*     utp delay of <wexpr> maxlevel to <fexpr> freq to <dexpr>  */
            else if (found_id ("ratio"))
                {
                need_id ("with");
                get_resbw_and_append_el (&el, RESBW_28, RESBW_112, RESBW_200, RESBW_450, RESBW_1K, RESBW_3125);
                if (!found_id ("utp_delay"))
                    if (!found_id ("utp"))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'utp delay'");
                    else if (!found_id ("delay"))
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'delay'");
                need (K_OF);
                tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                opcode = RF3G_SET_RATIO;
                }

            /* set rf3g measure port <wexpr> mode to frequency with |resbw_28  | */
            /*                                                      |resbw_112 | */
            /*                                                      |resbw_450 | */
            /*                                                      |resbw_3125| */
            /*     maxlevel to <fexpr> freq to <dexpr>  */
            else if (found_id ("frequency"))
                {
                need_id ("with");
                get_resbw_and_append_el (&el, RESBW_28, RESBW_112, 0, RESBW_450, 0, RESBW_3125);
                get_maxlevel_el (&el, float_typ, SCALAR, &flags, 2,
                                 "'maxlevel' or 'maxdbmlevel'", YES);
                get_freq_el (&el, double_typ, SCALAR, &flags, 2, "'freq'");
                opcode = RF3G_SET_FREQ;
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'cw', 'frequency', 'noise', 'ratio', 'total' or 'wbif'");

            if (found (K_AT))
                {
                need_id ("event");
                flags |= AT_EVENT_OPT;
                el_prep = tsc_get_el (word_typ, DEFAULT_TC);
                }
            else if (found (L_EOL))
                el_prep = tsc_fill_int_el (ST_WORD, NO);
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "'at event' or 'end of line'");

            /* Place 'at event' first, followed by flags and then the rest */
            tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
            tsc_append_el (&el_prep, el);

            fp_set = tsc_build_fp (opcode, el_prep);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'as', or 'mode'");
        }

    /* fill_ap_vd_wrt takes care of all the vd data ordering problems */
    fill_ap_vd_wrt ( s, 3, fp_dev, fp_set, fp_end );
    /* tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, fp_set, fp_end); */
    }
        

/*-h- EXPORT VOID rf3g_connect_stmts (STMT *s) .................................
 *
 *  SYNTAX :
 *
 *NO DRIVER SUPPT: connect rf3g |reference | to drive pm line[s] |<wexpr>  |
 *NO DRIVER SUPPT:              |clock     |                     |<setexpr>| 
 *NO DRIVER SUPPT:              |flag1     |
 *NO DRIVER SUPPT:              |flag2     |
 *NO DRIVER SUPPT:
 *SYN:LTX: connect rf3g ltx_internal_use_only if to |testhead |
 *SYN:LTX:                                          |digitizer|
 *SYN:LTX:                                          |bypass   |
 *SYN:LTX: 
 *..............................................................................
 */

EXPORT VOID rf3g_connect_stmts
(
    STMT *s
    )
    {   
    E_LIST  *el = (E_LIST *)NULL;
    E_LIST  *ell = (E_LIST *)NULL;
    E_LIST  *el_pm = (E_LIST *)NULL;
    WORD    pm_sys = 0;

    /* connect rf3g ltx_internal_use_only if to [testhead | digitizer | bypass] */
    if (found_id ("ltx_internal_use_only"))
        {
        need (K_IF);
        need (K_TO);
        if (found_id ("testhead"))
            el = tsc_fill_int_el (ST_WORD, TESTHEAD_IF);
        else if (found_id ("digitizer"))
            el = tsc_fill_int_el (ST_WORD, DIGITIZER_IF);
        else if (found_id ("bypass"))
            el = tsc_fill_int_el (ST_WORD, BYPASS_IF);
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "'testhead', 'digitizer', or 'bypass'");

        /* send an action packet to the TC based RF3G Driver */
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_CONNECT_IF, el), fp_end);
        return;
        }

    /* connect rf3g [reference | clock | flag1 | flag2] ... */
    if (found_id ("reference"))
        {
        el = tsc_fill_int_el (ST_WORD, REFERENCE_PM);
        pm_sys = RF3G_REFERENCE_SYS;
        }
    else if (found (K_CLOCK))
        {
        el = tsc_fill_int_el (ST_WORD, CLOCK_PM);
        pm_sys = RF3G_CLOCK_SYS;
        }
    else if (found_id ("flag1"))
        {
        el = tsc_fill_int_el (ST_WORD, FLAG1_PM);
        pm_sys = RF3G_FLAG1_SYS;
        }
    else if (found_id ("flag2"))
        {
        el = tsc_fill_int_el (ST_WORD, FLAG2_PM);
        pm_sys = RF3G_FLAG2_SYS;
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'reference', 'clock', 'flag1', or 'flag2'");

    /* connect rf3g [reference | clock | flag1 | flag2] to drive pm line[s] <word-set-expr> */
    need (K_TO);
    need_id ("drive");
    need_id ("pm");
    if (found_id ("line") || found_id ("lines"))
        {
        ell = get_elist(set_word_typ);
        el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
        if ( ell->expr->typ.base_typ == ST_SET )
            {
            el_pm->expr  = ell->expr;
            el_pm->size  = ell->size   = PM_MAX_BIDIR_LINES;
            el_pm->flags = ell->flags;
            }
        else if ( ell->expr->typ.base_typ == ST_WORD )
            {
            el_pm->expr  = convert_int_to_set( ell->expr );
            el_pm->size  = ell->size   = PM_MAX_BIDIR_LINES;
            ell->expr     = el_pm->expr;
            ell->flags    = el_pm->flags;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "word or set expression required");
        tsc_append_el (&el, ell);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line' or 'lines'");

    /* send an action packet to the TC based RF3G Driver */
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_CONNECT_PM, el), fp_end);

    /* send an action packet to the Pacemaker */
    send_pm_clk_packet (s, el_pm, PM_BIDIR_DRIVE, pm_sys,
                        BIDIR_NO_DISCONN, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
    } 


/*-h- EXPORT VOID rf3g_disconnect_stmts (STMT *s) ..............................
 *
 *  SYNTAX :
 *SYN:USR: disconnect rf3g |source | port |<wexpr>  |
 *SYN:USR:                 |measure|      |<setexpr>|
 *SYN:USR:
 *NO DRIVER SUPPT:  disconnect rf3g [|reference| from pm line[s] |<wexpr>  |]
 *NO DRIVER SUPPT:                   |clock    |                 |<setexpr>|
 *NO DRIVER SUPPT:                   |flag1    |
 *NO DRIVER SUPPT:                   |flag2    |
 *NO DRIVER SUPPT:
 *..............................................................................
 */

EXPORT VOID rf3g_disconnect_stmts (STMT *s)
    {   
    E_LIST  *el = (E_LIST *)NULL;
    E_LIST  *ell = (E_LIST *)NULL;
    E_LIST  *el_pm = (E_LIST *)NULL;
    WORD     op_code = 0, pm_sys = 0, port_specified = 0;

    /* disconnect rf3g */
    if (found(L_EOL))
        {
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_DISCONNECT, (E_LIST *)NULL), fp_end);
        return;
        }

    /* disconnect rf3g [source | measure] ... */
    if (found_id ("source"))
        port_specified = 1;
    else if (found (K_MEASURE))
        port_specified = 2;

    if (port_specified)
        {
        need_id ("port");
        el = get_elist(set_word_typ);
        if ( el->expr->typ.base_typ == ST_WORD )
            el->expr  = convert_int_to_set( el->expr );
        else if ( el->expr->typ.base_typ != ST_SET )
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "word or set expression required");
        el->size = RF_MAX_PORTS;
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, 
                           tsc_build_fp((port_specified == 1 ? RF3G_DISCONNECT_SOURCE : RF3G_DISCONNECT_MEASURE), el), fp_end);
        return;
        }

    /* disconnect rf3g [reference | clock | flag1 | flag2] ... */
    if (found_id ("reference"))
        {
        el = tsc_fill_int_el (ST_WORD, REFERENCE_PM);
        pm_sys = RF3G_REFERENCE_SYS;
        }
    else if (found (K_CLOCK))
        {
        el = tsc_fill_int_el (ST_WORD, CLOCK_PM);
        pm_sys = RF3G_CLOCK_SYS;
        }
    else if (found_id ("flag1"))
        {
        el = tsc_fill_int_el (ST_WORD, FLAG1_PM);
        pm_sys = RF3G_FLAG1_SYS;
        }
    else if (found_id ("flag2"))
        {
        el = tsc_fill_int_el (ST_WORD, FLAG2_PM);
        pm_sys = RF3G_FLAG2_SYS;
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'source', 'measure', 'reference', 'clock', 'flag1', or 'flag2'");

    /* disconnect rf3g [reference | clock | flag1 | flag2] from pm line[s] <word-set-expr> */
    need_id ("from");
    need_id ("pm");
    if (found_id ("line") || found_id ("lines"))
        {
        ell = get_elist(set_word_typ);
        el_pm = (E_LIST *)calloc(1, sizeof(E_LIST));
        if ( ell->expr->typ.base_typ == ST_SET )
            {
            el_pm->expr  = ell->expr;
            el_pm->size  = ell->size   = PM_MAX_BIDIR_LINES;
            el_pm->flags = ell->flags;
            }
        else if ( ell->expr->typ.base_typ == ST_WORD )
            {
            el_pm->expr  = convert_int_to_set( ell->expr );
            el_pm->size  = ell->size   = PM_MAX_BIDIR_LINES;
            ell->expr     = el_pm->expr;
            ell->flags    = el_pm->flags;
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                     "word or set expression required");
        tsc_append_el (&el, ell);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'line' or 'lines'");

    /* send an action packet to the TC based RF3G Driver */
    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_DISCONNECT_PM, el), fp_end);

    /* send an action packet to the Pacemaker */
    send_pm_clk_packet (s, el_pm, PM_BIDIR_DRIVE, pm_sys,
                        BIDIR_NO_DISCONN, BIDIR_NO_DISCONN, BIDIR_NO_DISCONN);
    } 


/*-h- EXPORT VOID rf3g_store_stmts (STMT *s) ....................................
 *
 *  SYNTAX:
 *SYN:USR: store rf3g state <wexpr> 
 *SYN:USR:
 *SYN:LTX: -- store rf3g ltx_internal_use_only cal factor |<lexpr> | into <lvar>
 *SYN:LTX: --                                             |<fexpr> |
 *SYN:LTX: --                                             |<dexpr> |
 *SYN:LTX: 
 *SYN:LTX: store rf3g ltx_internal_use_only gen [level lookup] cal factor <fexpr> into <lvar>
 *SYN:LTX: 
 *..............................................................................
 */

EXPORT VOID rf3g_store_stmts
(
    STMT *s
    )
    {
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *el_prep    = (E_LIST *) NULL;
    WORD     opcode = 0;
    LWORD    flags = 0;

    if (found_id ("state"))
        {
        opcode = RF3G_STORE_STATE;
        el = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, 0);    /* system stored state compatibility */
        }

    else if (found_id ("ltx_internal_use_only"))
        {
        if ( found_id ("gen") )
            {
            if ( found_id ("level") ) 
                {
                need_id ("lookup");
                flags |= GEN_LEVEL_VAL;
                }
            else  flags |= GEN_LEVEL_CAL_VAL;
            }

        if (found_id ("cal")) need_id ("factor");
        else need_id ("cal_factor");
   
        opcode = RF3G_STORE_CAL;
        el = tsc_get_el (all_typ, DEFAULT_TC);
        switch (el->expr->typ.base_typ)
            {
            case ST_LONG:      /* fallthrough */
            case ST_UNSIGNED:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) )
                    {
                    p_error (GENERIC, "Need type 'float' for gen calfactor");
                    }
                flags |= LWORD_VAL;
                break;

            case ST_FLOAT:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) ); /* Do nothing */
                else flags |= FLOAT_VAL;
                break;

            case ST_DOUBLE:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) )
                    {
                    p_error (GENERIC, "Need type 'float' for gen calfactor");
                    }
                flags |= DOUBLE_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "bad cal factor type");
                break;
            }
        need_id ("into");
        tsc_get_and_append_el (&el, lword_typ, DEFAULT_TC);
        }

    else if (!found (L_EOL))
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");

    if (opcode == RF3G_STORE_STATE)
        {
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
        }
    else
        {
        el_prep = tsc_fill_int_el(ST_LWORD, flags);
        tsc_append_el(&el_prep, el);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_prep), fp_end);
        }
    }


/*-h- EXPORT VOID rf3g_load_stmts (STMT *s) ....................................
 *
 *  SYNTAX:
 *SYN:USR: load rf3g state <wexpr> 
 *SYN:USR:
 *SYN:LTX: load rf3g ltx_internal_use_only [nominal] cal factors
 *SYN:LTX: 
 *SYN:LTX: --  load rf3g processor memory for <lexpr> points [hold] at <lexpr> with <array>
 *SYN:LTX: 
 *..............................................................................
 */

EXPORT VOID rf3g_load_stmts
(
    STMT *s
    )
    {
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *el_prep = (E_LIST *)NULL;
    WORD     opcode = 0;
    LWORD     flags = 0;

    if (found_id ("state"))
        {
        opcode = RF3G_LOAD_STATE;
        el = tsc_get_el (word_typ, DEFAULT_TC);
        tsc_fill_and_append_int_el(&el, (WORD) ST_WORD, 0);    /* system stored state compatibility */
        if (found (K_AT))
            {
            need_id ("event");
            flags |= AT_EVENT_OPT;
            }
        }

    else if (found_id ("ltx_internal_use_only"))
        {
        if (found_id ("nominal"))
            flags |= NOMINAL_OPT;

        if (!found_id ("cal_factors"))
            if (found_id ("cal"))
                {
                if (!found_id ("factors"))
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'factors'");
                }
            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nominal' or 'cal'");
    
        opcode = RF3G_LOAD_CAL;
        }
    else if (tsc_form_load_proc_mem(s))
        return;

    if (flags & AT_EVENT_OPT)
        el_prep = tsc_get_el (word_typ, DEFAULT_TC);
    else if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");

    if (opcode == RF3G_LOAD_STATE)
        {
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
        }
    else
        {
        /* Place 'at event' first, followed by flags and then the rest */
        tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
        tsc_append_el (&el_prep, el);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_prep), fp_end);
        }
    }
                                                              

/*-h- EXPORT VOID rf3g_measure_stmts (STMT *s) .................................
 *    
 *  SYNTAX:
 *SYN:USR: measure rf3g |cw       | |level   | into <fvar>
 *SYN:USR:              |total rms| |dbmlevel|
 *NO DRIVER SUPPT:               |frequency|
 *SYN:USR: 
 *SYN:USR: measure rf3g |spectrum    | into <farray> [points into <lvar>]
 *SYN:USR:              |time domain |
 *SYN:USR: 
 *SYN:USR: measure rf3g mag | spectrum    | into <farray> [points into <lvar>]
 *SYN:USR:                  | dbmspectrum |
 *SYN:USR:
 *NO DRIVER SUPPT:  measure rf3g ratio |level   | into <farray>
 *NO DRIVER SUPPT:                     |dbmlevel|
 *NO DRIVER SUPPT:  
 *NO DRIVER SUPPT:  measure rf3g noise figure with gain of <fexpr> |level   | into <fvar>
 *NO DRIVER SUPPT:                                                 |dbmlevel|
 *NO DRIVER SUPPT: 
 *NO DRIVER SUPPT: measure rf3g raw into local <wvar> 
 *NO DRIVER SUPPT:  
 *SYN:LTX: measure rf3g ltx_internal_use_only raw into |<larray>| [points into <lvar>]
 *SYN:LTX:                                             |<warray>|
 *SYN:LTX: 
 *..............................................................................
 */

EXPORT VOID rf3g_measure_stmts
(
    STMT *s
    )
    {   
    E_LIST  *el       = (E_LIST *)NULL;
    E_LIST  *elll     = (E_LIST *)NULL;
    E_LIST  *el_prep  = (E_LIST *)NULL;
    WORD     opcode   = 0;
    LWORD    flags = 0;
    LVAL     lv, rawlv;

    /* determine opcode of measure statement */
    if (found_id ("cw"))
        opcode = RF3G_MEASURE_CW;
    else if (found_id ("total"))
        {
        need_id ("rms");
        opcode = RF3G_MEASURE_RMS;
        }
    else if (found_id ("total_rms"))
        opcode = RF3G_MEASURE_RMS;
    else if (found_id ("frequency"))
        opcode = RF3G_MEASURE_FREQ;
    else if (found_id ("mag"))
        {
        opcode = RF3G_MEASURE_MAG;
        }
    else if (found_id ("spectrum"))
        {
        opcode = RF3G_MEASURE_COMPLEX;
        }
    else if (found_id ("time"))
        {
        need_id ("domain");
        opcode = RF3G_MEASURE_DOMAIN;
        }
    else if (found_id ("time_domain"))
        opcode = RF3G_MEASURE_DOMAIN;
    else if (found_id ("ratio"))
        opcode = RF3G_MEASURE_RATIO;
    else if (found_id ("noise"))
        {
        need_id ("figure");
        opcode = RF3G_MEASURE_NOISE;
        }
    else if (found_id ("noise_figure"))
        opcode = RF3G_MEASURE_NOISE;
    else if (found_id ("raw"))
        {
        opcode = RF3G_MEASURE_RAW_LOCAL;
        }
    else if (found_id ("ltx_internal_use_only"))
        {
        if (found_id("raw"))
            opcode = RF3G_MEASURE_RAW;
        }
    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'cw', 'total', 'frequency', 'mag', 'spectrum', 'time', 'ratio', 'noise' or 'raw'");


    /* Handle RF3G_MEASURE_CW now */
    if (opcode == RF3G_MEASURE_CW)
        {
        get_level_s (&flags);
        need_id ("into");
        get_lval (&flt_array_typ, &lv, SCALAR);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    /* Handle RF3G_MEASURE_RMS and RF3G_MEASURE_FREQ now */
    else if ((opcode == RF3G_MEASURE_RMS) || (opcode == RF3G_MEASURE_FREQ))
        {
        get_level_s (&flags);
        need_id ("into");
        get_lval (&float_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    /* Handle RF3G_MEASURE_MAG now */
    else if (opcode == RF3G_MEASURE_MAG)
        {
        if (found_id("spectrum"))
            {
            flags |= LEVEL_OPT;
            }
        else if (found_id("dbmspectrum"))
            {
            flags |= DBMLEVEL_OPT;
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'spectrum' or 'dbmspectrum'");
            }
        
        need_id ("into");
        get_lval(&flt_array_typ, &lv, DEFAULT_TC);
    
        /* Look for [points into <wexpr>] option; except for ratio */
        if (found_id ("points"))
            {
            need_id ("into");
            flags |= POINTS_OPT;
            get_lval (&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
        }

    /* Handle RF3G_MEASURE_COMPLEX, RF3G_MEASURE_DOMAIN now */
    else if ((opcode == RF3G_MEASURE_COMPLEX) || 
             (opcode == RF3G_MEASURE_DOMAIN))
        {
        need_id ("into");
        get_lval(&flt_array_typ, &lv, DEFAULT_TC);
    
        /* Look for [points into <wexpr>] option; except for ratio */
        if (found_id ("points"))
            {
            need_id ("into");
            flags |= POINTS_OPT;
            get_lval (&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
        }

    /* Handle RF3G_MEASURE_RATIO now */
    else if (opcode == RF3G_MEASURE_RATIO)
        {
        get_level_s (&flags);
        need_id ("into");
        get_lval(&flt_array_typ, &lv, DEFAULT_TC);
    
        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
        }

    else if (opcode == RF3G_MEASURE_NOISE)
        {
        need_id ("with");
        need_id ("gain");
        need (K_OF);
        tsc_get_and_append_el (&el, float_typ, DEFAULT_TC);
        get_level_s (&flags);
        need_id ("into");
        get_lval (&float_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    else if (opcode == RF3G_MEASURE_RAW_LOCAL)
        {
        need_id ("into");
        need (K_LOCAL);
        opcode = RF3G_MEASURE_RAW_LOCAL;
        tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
        if (found (K_AT))
            {
            need_id ("event");
            flags |= AT_EVENT_OPT;
            }
        }
    else if (opcode == RF3G_MEASURE_RAW) 
        {
        need_id ("into");
        get_lval(&wd_lwd_array_typ, &rawlv, SCALAR);
        switch (rawlv.typ.base_typ)
            {
            case  ST_WORD:
                flags |= WORD_VAL;
                break;
            
            case  ST_LWORD:
                flags |= LWORD_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'word array' or 'lword array'");
                break;
            }

        /* Look for [points into <lexpr>] option */
        if (found_id ("points"))
            {
            need_id ("into");
            flags |= POINTS_OPT;
            get_lval (&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &rawlv);
        }

    if (flags & AT_EVENT_OPT)
        el_prep = tsc_get_el (word_typ, DEFAULT_TC);
    else if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");

    /* Place 'at event' first, followed by flags and then the rest */
    tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
    tsc_append_el (&el_prep, el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_prep), fp_end);
    }


/*-h- EXPORT VOID rf3g_reset_stmts (STMT *s) ....................................
 *SYN:USR: reset rf3g
 *SYN:USR:
 *..............................................................................
 */

EXPORT VOID rf3g_reset_stmts( STMT *s )
    {   
    E_LIST *p, *pp;

    /* reset rf3g */
    if (found(L_EOL))
        {
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_RESET, (E_LIST *)NULL), fp_end);

        /* Now, send an action packet to the PM, telling it to disconnect all RF3G connections */
        p = tsc_fill_int_el((WORD) ST_WORD, 1);
        pp = (E_LIST *)calloc(1, sizeof(E_LIST));
        pp->expr = convert_int_to_set(p->expr);

        send_pm_clk_packet(s, pp, PM_BIDIR_RELEASE, 0,
                           BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL, BIDIR_DISCONN_ALL);
        }
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'end of line'");
    }


/*-h- EXPORT VOID rf3g_read_stmts (STMT *s) .................................
 *    
 *  SYNTAX:
 *SYN:LTX: read rf3g w_adr <lexpr> into <wvar>
 *SYN:LTX: read rf3g l_adr <lexpr> into <lvar>
 *SYN:LTX: read rf3g f_adr <lexpr> into <fvar>
 *SYN:LTX: read rf3g d_adr <lexpr> into <dvar>
 *SYN:LTX: 
 *SYN:LTX: --  read rf3g processor memory for <lexpr> points [hold] at |w_adr| with <array>
 *SYN:LTX: --                                                          |l_adr|
 *SYN:LTX: --                                                          |f_adr|
 *SYN:LTX: --                                                          |d_adr|
 *SYN:LTX:
 *SYN:USR: read rf3g wbif path gain into <fvar>
 *SYN:USR: 
 *NO DRIVER SUPPT: read rf3g |cw       | from local <wexpr> |level   | into <fvar>
 *NO DRIVER SUPPT:           |total rms|                    |dbmlevel|
 *NO DRIVER SUPPT:           |frequency|
 *NO DRIVER SUPPT: 
 *NO DRIVER SUPPT: read rf3g |mag spectrum    | from local <wexpr> |level   | into <farray> [points into <lvar>]
 *NO DRIVER SUPPT:           |complex spectrum|                    |dbmlevel|
 *NO DRIVER SUPPT:           |time domain     |
 *NO DRIVER SUPPT: 
 *NO DRIVER SUPPT: read rf3g ratio from local <wexpr> |level   | into <farray>
 *NO DRIVER SUPPT:                                    |dbmlevel|
 *NO DRIVER SUPPT: 
 *NO DRIVER SUPPT: read rf3g noise figure from local <wexpr> with gain of <fexpr> |level   | into <fvar>
 *NO DRIVER SUPPT:                                                                |dbmlevel|
 *NO DRIVER SUPPT: 
 *NO DRIVER SUPPT: read rf3g ltx_internal_use_only raw from local <wexpr> into <larray> [points into <lvar>]
 *NO DRIVER SUPPT: 
 *SYN:LTX: read rf3g ltx_internal_use_only register <lexpr> into <lvar>
 *SYN:LTX: 
 *SYN:LTX:--       (See 'set rf3g ltx... register ...') for register info)
 *SYN:LTX: 
 *SYN:LTX: read rf3g ltx_internal_use_only cal factor <lexpr> into |<lvar> |
 *SYN:LTX:                                                         |<fvar> | 
 *SYN:LTX:                                                         |<dvar> |
 *SYN:LTX: 
 *SYN:LTX: read rf3g ltx_internal_use_only gen [level lookup] cal factor <lexpr> into <fvar>
 *SYN:LTX: 
 *SYN:LTX: -- read rf3g ltx_internal_use_only meas[ure] buffers [|raw into <warray>|] ... 
 *SYN:LTX: --                                                    |raw into <larray>|
 *SYN:LTX:                                                                                    
 *SYN:LTX:     ... [|converted   level     into <farray>|] [points into <lvar> ]
 *SYN:LTX:          |converted   dbmlevel  into <farray>|
 *SYN:LTX: 
 *..............................................................................
 */
EXPORT VOID rf3g_read_stmts(STMT *s)
    {   
    E_LIST  *el      = (E_LIST *)NULL;
    E_LIST  *elll    = (E_LIST *)NULL;
    E_LIST  *el_prep = (E_LIST *)NULL;
    WORD     opcode  = 0;
    LWORD    flags = 0;
    LVAL     lv, cvtlv, rawlv;

    /* ... read rf3g ?*_adr <lwexpr> into <?*expr>... */
    if (tsc_form_read_adr(s))
        return;

    /* determine opcode of read statement */
    if (found_id ("cw"))
        opcode = RF3G_READ_CW;
    else if (found_id ("total"))
        {
        need_id ("rms");
        opcode = RF3G_READ_RMS;
        }
    else if (found_id ("total_rms"))
        opcode = RF3G_READ_RMS;
    else if (found_id ("frequency"))
        opcode = RF3G_READ_FREQ;
    else if (found_id ("mag"))
        {
        need_id ("spectrum");
        opcode = RF3G_READ_MAG;
        }
    else if (found_id ("mag_spectrum"))
        opcode = RF3G_READ_MAG;
    else if (found_id ("complex"))
        {
        need_id ("spectrum");
        opcode = RF3G_READ_COMPLEX;
        }
    else if (found_id ("complex_spectrum"))
        opcode = RF3G_READ_COMPLEX;
    else if (found_id ("time"))
        {
        need_id ("domain");
        opcode = RF3G_READ_DOMAIN;
        }
    else if (found_id ("time_domain"))
        opcode = RF3G_READ_DOMAIN;
    else if (found_id ("ratio"))
        opcode = RF3G_READ_RATIO;
    else if (found_id ("noise"))
        {
        need_id ("figure");
        opcode = RF3G_READ_NOISE;
        }
    else if (found_id ("noise_figure"))
        opcode = RF3G_READ_NOISE;
    else if (found_id ("wbif"))
        opcode = RF3G_READ_WBIF;
    else if (found_id ("ltx_internal_use_only"))
        {
        if (found_id ("raw"))
            {
            opcode = RF3G_READ_RAW;
            }
        else if (found_id("register"))
            opcode = RF3G_READ_REGISTER;
        
        else if ( found_id ("gen") )
            {
            opcode = RF3G_READ_CAL;
            
            if ( found_id ("level") ) 
                {
                need_id ("lookup");
                flags |= GEN_LEVEL_VAL;
                }
            else  flags |= GEN_LEVEL_CAL_VAL;

            if (found_id ("cal"))  need_id ("factor");
            else need_id ( "cal_factor");
            }
        else if (found_id ("cal_factor"))
            opcode = RF3G_READ_CAL;
        else if (found_id ("cal"))
            {
            need_id ("factor");
            opcode = RF3G_READ_CAL;
            }

        else if (found_id("meas") || found(K_MEASURE))
            {
            need_id("buffers");
            if (found_id("raw"))
                {
                need_id("into");
                get_lval(&wd_lwd_array_typ, &rawlv, SCALAR);
                switch (rawlv.typ.base_typ)
                    {
                    case  ST_WORD:
                        flags |= WORD_VAL;
                        break;
            
                    case  ST_LWORD:
                        flags |= LWORD_VAL;
                        break;

                    default:
                        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                                 "'word array' or 'lword array'");
                        break;
                    }
                opcode = RF3G_READ_SAVE_RAW;
                }
            if (found_id("converted"))
                {
                get_level_s (&flags);
                need_id("into");
                get_lval(&flt_array_typ, &cvtlv, SCALAR);
                flags |= FLOAT_VAL;
                if (opcode != RF3G_READ_SAVE_RAW)
                    opcode = RF3G_READ_SAVE_CONV;
                else
                    opcode = RF3G_READ_SAVE_ALL;
                }
            if (found_id ("points"))
                {
                need_id ("into");
                flags |= POINTS_OPT;
                get_lval (&lword_typ, &lv, DEFAULT_TC);
                if (opcode == 0)
                    opcode = RF3G_READ_SAVE_POINTS;
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
                }
            }
        }
    /* ... READ RF3G PROCESSOR MEMORY FOR <LEXPR> POINTS [HOLD] AT
     *          W_ADR/L_ADR/F_ADR/D_ADR WITH <ARRAY>
     */
    else if (tsc_form_read_proc_mem(s))
        return;
    else 
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'cw', 'total', 'frequency', 'mag', 'complex', 'time', 'ratio', 'noise' or 'wbif'");

    /* - read rf3g wbif path gain into <fexpr> */
    if (opcode == RF3G_READ_WBIF)
        {
        if (!found_id ("path_gain"))
            if (!found_id ("path"))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'path'");
            else if (!found_id ("gain"))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'gain'");
        need_id ("into");
        get_lval (&float_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    /* - read rf3g cal factor [gen[offset]] <lexpr> into <lword-float-double-expr> */
    else if (opcode == RF3G_READ_CAL)
        {
        tsc_get_and_append_el (&el, lword_typ, DEFAULT_TC);
        need_id ("into");
        get_lval (&all_typ, &lv, DEFAULT_TC);
        switch (lv.typ.base_typ)
            {
            case ST_LONG:     /* fallthrough */
            case ST_UNSIGNED:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) )
                    {
                    p_error (GENERIC, "Need type 'float' for gen calfactor");
                    }
               flags |= LWORD_VAL;
                break;

            case ST_FLOAT:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) ); /* Do nothing */
                else flags |= FLOAT_VAL;
                break;

            case ST_DOUBLE:
                if ( (flags & GEN_LEVEL_CAL_VAL) || (flags & GEN_LEVEL_VAL) )
                    {
                    p_error (GENERIC, "Need type 'float' for gen calfactor");
                    }
                flags |= DOUBLE_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                         "bad cal factor type");
                break;
            }

        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }
    else if ((opcode == RF3G_READ_SAVE_ALL) ||
             (opcode == RF3G_READ_SAVE_RAW) ||
             (opcode == RF3G_READ_SAVE_CONV) ||
             (opcode == RF3G_READ_SAVE_POINTS))
        {
        if (opcode == RF3G_READ_SAVE_ALL)
            {
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &rawlv);
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &cvtlv);
            }
        else if (opcode == RF3G_READ_SAVE_RAW)
            {
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &rawlv);
            }
        else if (opcode == RF3G_READ_SAVE_CONV)
            {
            tsc_build_and_append_read_ap (s, RD_PACKED_ARRAY, &cvtlv);
            }
        }

    else if (opcode == RF3G_READ_REGISTER)
        {
        tsc_get_and_append_el(&el, lword_typ, DEFAULT_TC);    /* register # */
        need_id("into");
        get_lval(&lword_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap(s, RD_SINGLE_VAL, &lv);
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el), fp_end);
        return;
        }

    /* Get the local variable # */
    /* All the other read's use a local variable */
    else
        {
        need_id ("from");
        need (K_LOCAL);
        tsc_get_and_append_el (&el, word_typ, DEFAULT_TC);
        }

    /* Handle RF3G_READ_CW, RF3G_READ_RMS and RF3G_READ_FREQ now */
    if ((opcode == RF3G_READ_CW) || (opcode == RF3G_READ_RMS) || (opcode == RF3G_READ_FREQ))
        {
        get_level_s (&flags);
        need_id ("into");
        get_lval (&float_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    /* Handle RF3G_READ_MAG, RF3G_READ_COMPLEX, RF3G_READ_DOMAIN and RF3G_READ_RATIO now */
    else if ((opcode == RF3G_READ_MAG) || (opcode == RF3G_READ_COMPLEX) || 
             (opcode == RF3G_READ_DOMAIN) || (opcode == RF3G_READ_RATIO))
        {
        get_level_s (&flags);
        need_id ("into");
        get_lval(&flt_array_typ, &lv, DEFAULT_TC);
    
        /* Look for [points into <lwexpr>] option; except for ratio */
        if (opcode != RF3G_READ_RATIO)
            if (found_id ("points"))
                {
                need_id ("into");
                flags |= POINTS_OPT;
                get_lval (&lword_typ, &lv, DEFAULT_TC);
                tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
                }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &lv);
        }

    else if (opcode == RF3G_READ_NOISE)
        {
        need_id ("with");
        need_id ("gain");
        need (K_OF);
        tsc_get_and_append_el (&el, float_typ, DEFAULT_TC);
        get_level_s (&flags);
        need_id ("into");
        get_lval (&float_typ, &lv, DEFAULT_TC);
        tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
        }

    else if (opcode == RF3G_READ_RAW)
        {
        need_id ("into");
        get_lval(&wd_lwd_array_typ, &rawlv, SCALAR);
        switch (rawlv.typ.base_typ)
            {
            case  ST_WORD:
                flags |= WORD_VAL;
                break;
        
            case  ST_LWORD:
                flags |= LWORD_VAL;
                break;

            default:
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'word array' or 'lword array'");
                break;
            }

        /* Look for [points into <lexpr>] option */
        if (found_id ("points"))
            {
            need_id ("into");
            flags |= POINTS_OPT;
            get_lval (&lword_typ, &lv, DEFAULT_TC);
            tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lv);
            }

        /* Now read back the array */
        tsc_build_and_append_read_ap(s, RD_PACKED_ARRAY, &rawlv);
        }
    if (found (L_EOL))
        el_prep = tsc_fill_int_el (ST_WORD, NO);
    else
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");

    /* Place 'at event' first, followed by flags and then the rest */
    tsc_append_el (&el_prep, tsc_fill_int_el (ST_LWORD, flags));
    tsc_append_el (&el_prep, el);
    tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_prep), fp_end);
    }


/*-h- EXPORT VOID rf3g_write_stmts (STMT *s) .................................
 *    
 *SYN:LTX: write rf3g ltx_internal_use_only cal factors
 *SYN:LTX:
 *
 *..............................................................................
 */

EXPORT VOID rf3g_write_stmts(    STMT *s    )
    {   
    need_id ("ltx_internal_use_only");
    if (!found_id ("cal_factors"))
        if (found_id ("cal"))
            {
            if (!found_id ("factors"))
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'factors'");
            }
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'cal'");

    tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, tsc_build_fp(RF3G_WRITE_CAL, (E_LIST *)NULL), fp_end);
    }

/*-h- EXPORT VOID rf3g_wait_stmts (STMT *s) 
 * 
 *SYN:USR: wait for rf3g to settle status into <lvar>
 *SYN:USR: 
 */
EXPORT VOID rf3g_wait_stmts (STMT *s)
    {
    LVAL lval_read;
    need (K_TO);
    need_id ( "settle" );
    need_id("status");
    need_id("into");
    
    get_lval (&lword_typ, &lval_read, DEFAULT_TC);
    tsc_build_and_append_read_ap (s, RD_SINGLE_VAL, &lval_read);
    
    if (found(L_EOL))
        {
        tsc_build_write_ap(s, (E_LIST *)NULL, fp_dev, 
                              tsc_build_fp(RF3G_WAIT, (E_LIST *)NULL), fp_end);
        }
    else  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'end of line'");
    }

/*-h- EXPORT VOID rf3g_send_stmts (STMT *s) 
 * 
 *SYN:USR:  send rf3g nop
 *SYN:USR:
 *SYN:LTX:  send rf3g gpib <wexpr> device clear [to adr <wexpr>]
 *SYN:LTX:
 *SYN:LTX:  send rf3g gpib <wexpr> untalk unlisten
 *SYN:LTX:
 *SYN:LTX:  send rf3g gpib <wexpr> timeout of <fexpr>
 *SYN:LTX:
 *SYN:LTX:  send rf3g gpib <wexpr> remote enable | on  |
 *SYN:LTX:                                       | off |
 *SYN:LTX:
 */
EXPORT VOID rf3g_send_stmts (STMT *s)
    {
    E_LIST      *el_gpib;
    WORD        opcode  = 0;
    LWORD       flags = 0;
    const char        *gpib_str = "'device, untalk, timeout, or remote'";
    
    if ( found_id ("nop") )
        {
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (RF3G_NO_OP, NULL), fp_end);
        }
    else if ( found ( K_GPIB ) )
        {
        el_gpib        = get_elist (word_typ); /* Get which GPIB channel */
        if ( found_id ( "untalk" ) )
            {
            need_id ("unlisten");
            opcode = RF3G_GP_UNTALK_UNL;
            }
        else if ( found_id ("remote") )
            {
            need ( K_ENABLE );
            opcode = RF3G_GP_REMOTE_ENABLE;
            if      (found_id ("on") ) el_gpib->next = fill_int_elist (ST_WORD,(WORD)YES);
            else if (found_id ("off")) el_gpib->next = fill_int_elist (ST_WORD,(WORD)NO);
            else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on or off'");
            }
        else if ( found_id ("timeout") )
            {
            opcode = RF3G_GP_TIMEOUT;
            need ( K_OF );
            el_gpib->next = get_elist (float_typ);
            }
        else if ( found_id ("device") )
            {
            opcode = RF3G_GP_DEV_CLR ;
            need ( K_CLEAR );

            /* optional [to adr <wexpr>] */
            if ( found ( K_TO ) )
                {
                need_id ( "adr" );
                el_gpib->next = fill_int_elist (ST_WORD,(WORD)YES);
                el_gpib->next->next = get_elist (word_typ);
                }
            else el_gpib->next = fill_int_elist (ST_WORD,(WORD)NO);
            }
        else
            {
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), gpib_str );
            }
        tsc_build_write_ap (s, (E_LIST *)NULL, fp_dev, tsc_build_fp (opcode, el_gpib), fp_end);
        }
    else p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'nop or gpib'");
    return;
    }

/*-h-   VOID rf3g_talk_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "talk..." test statement and returns it                       :
 *                                                                             :
 *SYN:LTX:  talk to rf3g gpib <wexpr> adr <wexpr> with <strexpr> [end]  
 *SYN:LTX:
 *SYN:USR:  talk to rf3g | rf1 | with <strexpr> [end]                   
 *SYN:USR:               | rf2 |
 *SYN:USR:               | lo  | 
 *SYN:USR:               
 *.............................................................................:
*/
VOID rf3g_talk_stmts (STMT    *s)
    { 
    FP_LIST     *fp;
    E_LIST      *el_gpib;
    E_LIST      *el_adr;
    E_LIST      *el_flag;
    E_LIST      *el_str;
    E_LIST      *el_end;
    
    if ( found (K_GPIB) )
        {
        el_gpib        = get_elist (word_typ); /* Get which GPIB channel */

        need_id ("adr");
        el_adr = get_elist (word_typ);
        }
    else if ( found_id ( "rf1" ) ) get_elists_for_gen_gpib ( RF3G_SRC_GEN_1, &el_gpib, &el_adr );
    else if ( found_id ( "rf2" ) ) get_elists_for_gen_gpib ( RF3G_SRC_GEN_2, &el_gpib, &el_adr );
    else if ( found_id ( "lo"  ) ) get_elists_for_gen_gpib ( RF3G_LO_GEN_1 , &el_gpib, &el_adr );
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'rf1', 'rf2', 'lo', or 'gpib'" );
        }

    el_gpib->next = el_adr;
    
    need_id ("with");
    el_str = get_elist (string_typ);    

    if (el_str->expr->e_type != L_SCON)
        {
        el_flag             = fill_int_elist (ST_WORD, YES); 
        el_str->flags    = VD_DATA;
        }
    else el_flag = fill_int_elist (ST_WORD, NO);    

    el_adr->next  = el_flag; 
    el_flag->next = el_str;
  
    if (found (K_END)) el_end = fill_int_elist (ST_WORD, YES);
    else               el_end = fill_int_elist (ST_WORD, NO);

    el_str->next = el_end;

    fp       = fill_fp (RF3G_GP_TALK, el_gpib);
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }

/*-h-   VOID rf3g_lstn_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *SYN:LTX: listen to rf3g gpib <wexpr> adr <wexpr> into <strvar> for <wexpr> bytes
 *SYN:LTX:
 *SYN:USR: listen to rf3g | rf1 | into <strvar> for <wexpr> bytes
 *SYN:USR:                | rf2 |
 *SYN:USR:                | lo  | 
 *SYN:USR:               
 *                                                                             :
 *.............................................................................:
*/
#define DEFAULT 0
#define EOI_FLAG 0
#define EOS_CHARACTER 0
#define COUNT_BYTES 0
VOID rf3g_lstn_stmts (STMT    *s)
    { 
    LVAL        lval;
    FP_LIST     *fp;
    E_LIST      *el;
    E_LIST      *ell;
    E_LIST      *el_gpib;

    if ( found (K_GPIB) )
        {
        el_gpib        = get_elist (word_typ); /* Get which GPIB channel */

        need_id ("adr");

        el  = get_elist (word_typ);
        }
    else if ( found_id ( "rf1" ) ) get_elists_for_gen_gpib ( RF3G_SRC_GEN_1, &el_gpib, &el );
    else if ( found_id ( "rf2" ) ) get_elists_for_gen_gpib ( RF3G_SRC_GEN_2, &el_gpib, &el );
    else if ( found_id ( "lo"  ) ) get_elists_for_gen_gpib ( RF3G_LO_GEN_1 , &el_gpib, &el );
    else
        {
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()),
                 "'rf1', 'rf2', 'lo', or 'gpib'" );
        }

    el_gpib->next = el;
    need_id ("into");
    get_lval (&string_typ, &lval, DEFAULT_TC);

    if (found (K_FOR))   
        {
        ell = get_elist (word_typ);
        if ((found_id ("bytes")) || (found_id ("byte")))
            el->next = ell;
        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
        }
    else  p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'for <word> bytes'");

    fp  = tsc_build_fp (RF3G_GP_LISTEN, el_gpib);

    tsc_build_and_append_read_ap (s, RD_STRING, &lval);
    fill_ap_vd_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }
