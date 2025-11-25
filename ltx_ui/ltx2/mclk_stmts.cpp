/*
**   mclk_stmts.c - Parser for Master Clock statements. 
**
**   This source file is the property of LTX Corporation.
**             Copyright 1998, LTX Corporation
**
**
**  Revision History:
**
**  98-04-28     cheil     Created.
**
*/ 

#include <stdlib.h>
#include "include/ltx2.h"
#include "include/globals.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/symbol.h"
#include "include/mclk_defs.h"
#include "include/mclk_opcodes.h"
#include "include/ltx2_error.h"
#include "include/statement.h"
#include "include/t_stmts_util.h"
#include "include/expr.h"
#include "include/saps.h"
#include "include/mclk_stmts.ph"

/*-h-   VOID mclk_reset_stmts (s) ......................................
 *                                                                     :
 *      STMT *s    - the statement to be parsed                        :
 *                                                                     :
 *      Parses a "reset" statement.                                    :
 *                                                                     :
 *      Syntax:  reset mclk [| source1 |]                              :
 *                           | source2 |]                              :
 *                                                                     :
 *      Action packet : [  MCLK_RESET   ]                              :
 *                      [    Source     ] (word)                       :
 *                                                                     :
 *.....................................................................:
 */

VOID mclk_reset_stmts (STMT *s)
    {

    E_LIST  *source;
    FP_LIST *fp;
    

    /* Check if a source was specified */
    if (found_id ("source1"))
        {
        source = fill_int_elist(ST_WORD, MCLK_SRC1);
        }
    else if (found_id("source2"))
        {
        source = fill_int_elist(ST_WORD, MCLK_SRC2);
        }
    else if (found (L_EOL))
        {
        /* If no source was specified, it means that all sources */
        /* should be reset                                       */
        source = fill_int_elist(ST_WORD, MCLK_ALL_SRCS);
        }
    else
        {
        /* User specified something wrong... */
        p_error(MISSING_TOK, cur_lex_txt (get_tok ()),
                "'source1', 'source2' or 'end of line'");
        }
        

    fp = fill_fp(MCLK_RESET, source);
    
    fill_ap_wrt(s, 3, fp_dev, fp, fp_end);

    return;
    }

/*-h-   VOID mclk_set_stmts (s) ...........................................
 *                                                                        :
 *      STMT *s    - the statement to be parsed                           :
 *                                                                        :
 *      Parses a "set" statement.                                         :
 *                                                                        :
 *      Syntax :                                                          :
 *             * set mclk | source1 |  ...                                :
 *                        | source2 |                                     :
 *                                                                        :
 *               ... | freq[uency] to <double> [times <lword>] | ...      :
 *                   | period to <double> [over <lword>      ] |          :
 *                                                                        :
 *                                                                        :
 *               ...[aws divider to <word>] [source2 divider to <word>]   :
 *                                                                        :
 *               Note : aws divider and source2 divider are valid         :
 *                      options only when source2 is specified.           :
 *                      Default value for times/over is 1. Divider        :
 *                      options have no default and use whatever was      :
 *                      set previously (dividers are set to 1 when        :
 *                      the Master Clock Distribution board is            :
 *                      initialized)                                      :
 *                                                                        :
 *                                                                        :
 *             * set mclk | aws divider     | to <word>                   :
 *                        | source2 divider |                             :
 *                        | pm clk1 divider |                             :
 *                        | pm clk2 divider |                             :
 *                                                                        :
 *                                                                        :
 *      Action packet : [ MCLK_SET_SRC       ]                            :
 *                      [ Options | Source   ] (word)                     :
 *                      [ Frequency / Period ] (double)                   :
 *                      [ Times / Over       ] (lword)                    :
 *                      [ pm divider         ] (word)                     :
 *                      [ aws divider        ] (word)                     :
 *                      [ source2 divider    ] (word)                     :
 *                                                                        :
 *                      Options : bit 0 -> 0 - period specified           :
 *                                         1 - frequency specified        :
 *                                         2 - pm divider specified       :
 *                                         3 - aws divider pecified       :
 *                                         4 - src2 divider specified     :
 *                                                                        :
 *                Note : The action packet above is used by both set      :
 *                       statements described above. If a particular      :
 *                       option is not specified, then its                :
 *                       corresponding field in the action packet         :
 *                       is filled with zeros.                            :
 *                                                                        :
 *                                                                        :
 *               set mclk stored state size to <word>                     :
 *                                                                        :
 *      Action packet : [ MCLK_STATE_SZ ]                                 :
 *                      [ size          ] (word)                          :
 *                                                                        :
 *             * set mclk internal_ltx_use_only sqa mode | on  |          :
 *                                                       | off |          :
 *      Action packet : [ MCLK_SQA_MODE ]                                 :
 *                      [ on (1)/off (0)] (word)                          :
 *                                                                        :
 *             * set mclk internal_ltx_use_only register <word> to <word> :
 *                                                                        :
 *      Action packet : [ MCLK_SET_REGISTER ]                             :
 *                      [ register number   ] (word)                      :
 *                      [ value             ] (word)                      :
 *........................................................................:
 */

VOID mclk_set_stmts (STMT *s)
    {

    BOOL    clk_found;            /* TRUE if clk1 or clk2 found on   */
                                  /* pm divider statement            */
    BOOL    src2_divider_cmd;     /* TRUE if the statement being     */
                                  /* parsed is set source2 divider   */  
    
    BOOL    set_state_size_cmd;   /* TRUE if the statement parsed    */
                                  /* is set store state size         */
    BOOL    set_source_cmd;

    BOOL    set_sqa_mode_cmd;
    BOOL    set_register_cmd;
    
    COUNT   source_selected;      /* TRUE if the statement being     */
                                  /* specified either *source1* or   */
                                  /* *source2*                       */
    
    E_LIST  *option_src;          /* Holds the option/source info    */
    E_LIST  *freq_period;         /* Holds frequency or period       */
    E_LIST  *times_over;          /* Holds times or over info        */
    E_LIST  *pm_divider;          /* Holds pm divider setting        */
    E_LIST  *aws_divider;         /* Holds aws divider setting       */
    E_LIST  *source2_divider;     /* Holds source2 divider setting   */
    E_LIST  *dp_options;          /* Holds options for the dp master */
                                  /* clock                           */
    E_LIST  *state_size;          /* Holds the desired store state   */
                                  /* size                            */

    E_LIST  *sqa_mode;

    E_LIST  *register_number;
    E_LIST  *register_value;
    
    FP_LIST *fp;


    /* Assume no source was selected */
    source_selected = 0;

    /* also assume that this is not a set stored state size statment */
    set_state_size_cmd = FALSE;
    set_source_cmd     = FALSE;
    set_sqa_mode_cmd   = FALSE;
    set_register_cmd   = FALSE;

    /* Build MCLK_SET_SRC action packet, zeroing all fields */
    option_src      = fill_int_elist(ST_WORD, 0);        
    freq_period     = fill_flt_elist(ST_DOUBLE, 0);
    times_over      = fill_int_elist(ST_LWORD, MCLK_DEFAULT_TIMES_OVER);
    pm_divider      = fill_int_elist(ST_WORD, 0);
    aws_divider     = fill_int_elist(ST_WORD, 0);
    source2_divider = fill_int_elist(ST_WORD, 0);
    dp_options      = fill_int_elist(ST_WORD, 0);

    /* Link the all the fields in the appropriate order */
    option_src->next      = freq_period;
    freq_period->next     = times_over;
    times_over->next      = pm_divider;
    pm_divider->next      = aws_divider;
    aws_divider->next     = source2_divider;
    source2_divider->next = dp_options;
    

    /* Check if this statement specifies a source */
    if (found_id("source1"))        
        {
        option_src->expr->value.vals.val = (MCLK_NO_OPTIONS<<8) | MCLK_SRC1;
        source_selected = MCLK_SRC1;
        }
    else if (found_id("source2"))
        {
        option_src->expr->value.vals.val = (MCLK_NO_OPTIONS<<8) | MCLK_SRC2;
        source_selected = MCLK_SRC2;
        }

    if (source_selected)
        {
        /* if a source was specified in the statement, this is either */
        /* a set frequency/period or a set source2 divider statement  */
        set_source_cmd = TRUE;

        /* Assume it's not a source2 divider statement */
        src2_divider_cmd = FALSE;

        /* Check if frequency was specified */
        if (found_id("freq") || found_id("frequency"))
            {
            need(K_TO);
            option_src->expr->value.vals.val |= MCLK_FREQ<<8;
            freq_period->expr = get_expr(double_typ, DEFAULT_TC);
            /* Check if the *times* clause was specified */
            if (found_id("times"))
                {
                times_over->expr = get_expr(lword_typ, DEFAULT_TC);
                }
            }
        /* See if the user specified period */
        else if (found_id("period"))
            {
            need(K_TO);
            option_src->expr->value.vals.val |= MCLK_PERIOD<<8;
            freq_period->expr = get_expr(double_typ, DEFAULT_TC);
            if (found_id("over"))
                {
                times_over->expr = get_expr(lword_typ, DEFAULT_TC);
                }            
            }
        /* We are left only with the source2 divider statment */
        else if (found_id("divider"))
            {
            src2_divider_cmd = TRUE;
            /* Check if the source specified was source2 */
            if (source_selected == MCLK_SRC2)
                {
                need(K_TO);
                option_src->expr->value.vals.val |= MCLK_SRC2_DIV<<8;
                source2_divider->expr = get_expr(word_typ, DEFAULT_TC);
                }
            else
                {
                /* User tried set mclk source1 divider...no, no, no... */
                p_error (GENERIC,"Invalid clock source selected");
                }
            }
        else
            {
            /* If we got here is because we ran out of valid options. */
            /* Issue appropriate error message.                       */
            if (source_selected == MCLK_SRC1)
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'frequency' or 'period'");
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'frequency', 'period' or 'divider'");
                }                
            }
            

        /* If source2 was specified in the statement and the statement */
        /* is not a source2 divider statement...                       */
        if  (source_selected == MCLK_SRC2 && !src2_divider_cmd)
            {
            /* ... it means the statement is set source2 freq/period...  */

            /* Check for the aws divider and source2 divider options */
            /* (which are valid only for source2)                    */
            if (found_id("aws"))
                {
                need_id("divider");
                need(K_TO);
                option_src->expr->value.vals.val |= MCLK_AWS_DIV<<8; 
                aws_divider->expr = get_expr(word_typ, DEFAULT_TC);
                }

            if (found_id("source2"))
                {
                need_id("divider");
                need(K_TO);
                option_src->expr->value.vals.val |= MCLK_SRC2_DIV<<8; 
                source2_divider->expr = get_expr(word_typ, DEFAULT_TC);
                }
            }
        }
    /* source was not specified... check if it is one of the */
    /* set divider statements                                */
    else if (found_id("aws"))
        {
        need_id("divider");
        need(K_TO);

        /* set aws divider to <word> */
        
        set_source_cmd = TRUE;
        /* fill in option & source number */
        option_src->expr->value.vals.val =  (MCLK_AWS_DIV<<8) | MCLK_SRC2;

        /* We now read the value of the aws divider */
        /* and put it into the action packet        */
        aws_divider->expr = get_expr(word_typ, DEFAULT_TC);
        }
    else if (found_id("pm"))
        {

        /* Probably a set mclk pm clk* divider statement */
        set_source_cmd = TRUE;

        /* Find which source this commands refer to */
        clk_found = TRUE;
        if (found_id("clk1"))
            {
            option_src->expr->value.vals.val = (MCLK_PM_DIV<<8) | MCLK_SRC1;
            }
        else if (found_id("clk2"))
            {
            option_src->expr->value.vals.val = (MCLK_PM_DIV<<8) | MCLK_SRC2;
            }
        else
            {
            /* User specified an invalid clock source */
            clk_found = FALSE;
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                     "'clk1' or 'clk2'");
            }
        if (clk_found)
            {
            need_id("divider");
            need(K_TO);
            /* Syntax is correct. Get the pm divider value. */
            pm_divider->expr = get_expr(word_typ, DEFAULT_TC);
            }
        }
    else if (found_id("stored"))
        {
        need_id("state");
        need_id("size");
        need(K_TO);
        state_size      = fill_int_elist(ST_WORD, 0);
        state_size->expr = get_expr(word_typ, DEFAULT_TC);
        set_state_size_cmd = TRUE;
        }
    /* Check if it is one of our "ltx only" statements" */
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("sqa"))
            {
            need(K_MODE);
        
            set_sqa_mode_cmd = TRUE;

            sqa_mode = fill_int_elist(ST_WORD, 0);
          
            if (found_id("on"))               
                {
                sqa_mode->expr->value.vals.val = 1;
                }
            else if (found_id("off"))
                {
                sqa_mode->expr->value.vals.val = 0; 
                }
            else
                p_error(GENERIC,"Invalid option selected");
             }
        else if (found_id("register"))
             {
             register_number = fill_int_elist(ST_WORD, 0);
             register_value  = fill_int_elist(ST_WORD, 0);
             register_number->next = register_value;

             set_register_cmd = TRUE;

             register_number->expr = get_expr(word_typ, DEFAULT_TC);
             need(K_TO);
             register_value->expr = get_expr(word_typ, DEFAULT_TC);
             }
        else             
            p_error(GENERIC, "Invalid option selected");             
        }
        
    else
        {
        /* Well, we've done all we could...Invalid syntax */
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'aws', 'pm', 'source1', 'source2', or 'stored'");
        }

    /* Build the appropriate function packet */
    if (set_source_cmd)
        {
        fp = fill_fp(MCLK_SET_SRC, option_src);
        }
    else if (set_state_size_cmd)
        {
        fp = fill_fp(MCLK_STATE_SZ, state_size);
        }
    else if (set_sqa_mode_cmd)
        {
        fp = fill_fp(MCLK_SQA_MODE, sqa_mode);
        }
    else if (set_register_cmd)
        {
        fp = fill_fp(MCLK_SET_REGISTER, register_number);
        }
        

    /* Finally, build the action packet */
    fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
    
    return;
    }

/*-h-   VOID mclk_read_stmts (s) ......................................
 *                                                                     :
 *      STMT *s    - the statement to be parsed                        :
 *                                                                     :
 *      Parses a "read" statement.                                     :
 *                                                                     :
 *      Syntax : read mclk | source1 | | frequency | into <double>     :
 *                         | source2 | | period    |                   :
 *                                                                     :
 *               read mclk | aws divider     | into <word>             :
 *                         | source2 divider |                         :
 *                         | pm clk1 divider |                         :
 *                         | pm clk2 divider |                         :
 *                                                                     :
 *      Action packet : [ MCLK_READ_SRC      ]                         :
 *                      [ Options | Source   ] (word)                  :
 *                                                                     :
 *                      Options : bit 0 - frequency requested          :
 *                                    1 - period requested             :
 *                                    2 - pm divider requested         :
 *                                    3 - aws divider requested        :
 *                                    4 - source2 requested            :
 *.....................................................................:
 */

VOID mclk_read_stmts (STMT *s)
    {
    BOOL    clk_found;            /* TRUE if clk1 or clk2 found on */
                                  /* pm divider statement          */
    BOOL    src2_divider_cmd;     /* TRUE if the statement being   */
                                  /* parsed is read source2 divider*/

    BOOL    read_register_cmd;
    
    COUNT   source_selected;      /* TRUE if the statement being   */
                                  /* specified either *source1* or */
                                  /* *source2*                     */
    
    E_LIST  *option_src;          /* Holds the option/source info  */
    E_LIST  *register_number;

    LVAL    lval;
    
    FP_LIST *fp;


    /* Assume no source was selected */
    source_selected = 0;

    option_src      = fill_int_elist(ST_WORD, 0);

    read_register_cmd = FALSE;
    
    /* Check if this statement specifies a source */
    if (found_id("source1"))        
        {
        option_src->expr->value.vals.val = (MCLK_NO_OPTIONS<<8) | MCLK_SRC1;
        source_selected = MCLK_SRC1;
        }
    else if (found_id("source2"))
        {
        option_src->expr->value.vals.val = (MCLK_NO_OPTIONS<<8) | MCLK_SRC2;
        source_selected = MCLK_SRC2;
        }

    if (source_selected)
        {
        /* if a source was specified in the statement, this is either  */
        /* a read frequency/period or a read source2 divider statement */

        /* Assume it's not a source2 divider statement */
        src2_divider_cmd = FALSE;

        /* Check if frequency was specified */
        if (found_id("freq") || found_id("frequency"))
            {
            need_id("into");
            option_src->expr->value.vals.val |= MCLK_FREQ<<8;
            get_lval(&double_typ, &lval, DEFAULT_TC);
            }
        /* See if the user specified period */
        else if (found_id("period"))
            {
            need_id("into");
            option_src->expr->value.vals.val |= MCLK_PERIOD<<8;
            get_lval(&double_typ, &lval, DEFAULT_TC);
            }
        /* We are left only with the source2 divider statment */
        else if (found_id("divider"))
            {
            src2_divider_cmd = TRUE;
            /* Check if the source specified was source2 */
            if (source_selected == MCLK_SRC2)
                {
                need_id("into");
                option_src->expr->value.vals.val |= MCLK_SRC2_DIV<<8;
                get_lval(&word_typ, &lval, DEFAULT_TC);
                }
            else
                {
                /* User tried read mclk source1 divider...no, no, no... */
                p_error (GENERIC,"Invalid clock source selected");
                }
            }
        else
            {
            /* If we got here is because we ran out of valid options. */
            /* Issue appropriate error message.                       */
            if (source_selected == MCLK_SRC1)
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'frequency' or 'period'");
                }
            else
                {
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                         "'frequency', 'period' or 'divider'");
                }                
            }
        }
    /* source was not specified... check if it is one of the */
    /* set divider statements                                */
    else if (found_id("aws"))
        {
        need_id("divider");
        need_id("into");

        /* fill in option & source number */
        option_src->expr->value.vals.val =  (MCLK_AWS_DIV<<8) | MCLK_SRC2;

        get_lval(&word_typ, &lval, DEFAULT_TC);
        }
    else if (found_id("pm"))
        {

        /* Probably a read mclk pm clk* divider statement */

        /* Find which source this commands refer to */
        clk_found = TRUE;
        if (found_id("clk1"))
            {
            option_src->expr->value.vals.val = (MCLK_PM_DIV<<8) | MCLK_SRC1;
            }
        else if (found_id("clk2"))
            {
            option_src->expr->value.vals.val = (MCLK_PM_DIV<<8) | MCLK_SRC2;            
            }
        else
            {
            /* User specified an invalid clock source */
            clk_found = FALSE;
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                     "'clk1' or 'clk2'");
            }
        if (clk_found)
            {
            need_id("divider");
            need_id("into");
            get_lval(&word_typ, &lval, DEFAULT_TC);
            }
        }
    else if (found_id("ltx_internal_use_only"))
        {
        if (found_id("register"))
            {
            read_register_cmd = TRUE;
            register_number = fill_int_elist(ST_WORD, 0);            
            register_number->expr = get_expr(word_typ, DEFAULT_TC);
            need_id("into");
            get_lval(&word_typ, &lval, DEFAULT_TC);            
            }
        else
            p_error(MISSING_TOK, cur_lex_txt(get_tok()),
                    "Invalid option selected");
        }                         
    else
        {
        /* Well, we've done all we could...Invalid syntax */
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'aws', 'pm', 'source1' or 'source2'");
        }

    s->cont = new_stmt();
    fill_ap_rd(s->cont, RD_SINGLE_VAL, 4, &lval);

    if (read_register_cmd)
        fp = fill_fp(MCLK_READ_REGISTER, register_number);
    else
        fp = fill_fp(MCLK_READ_SRC, option_src);
    
    /* Finally, build the action packet */
    fill_ap_wrt(s, 3, fp_dev, fp, fp_end);
    
    return;
    }

/*-h-   VOID mclk_load_store_stmts (s, opcode) .........................
 *                                                                     :
 *      STMT *s       - the statement to be parsed                     :
 *      LCOUNT opcode - either MCLK_LD_STATE or MCLK_ST_STATE          :
 *                                                                     :
 *      Parses a "load" or "store" statement.                          :
 *                                                                     :
 *      Syntax : | load  | mclk state <word> [for | source1 |]         :
 *               | store |                        | source2 |          :
 *                                                                     :
 *      Action packet : [ MCLK_LD_STATE / MCLK_ST_STATE ]              :
 *                      [ state_number                  ] (word)       :
 *                      [ source                        ] (word)       :
 *                                                                     :
 *.....................................................................:
 */

VOID mclk_load_store_stmts (STMT *s, LCOUNT opcode)
    {

    E_LIST *state_number;
    E_LIST *source;

    FP_LIST *fp;
    
    need_id("state");

    state_number = fill_int_elist(ST_WORD, 0);
    source       = fill_int_elist(ST_WORD, 0);        

    state_number->next = source;

    state_number->expr = get_expr(word_typ, DEFAULT_TC);

    
    /* Check if this statement specifies a source */
    if (found(K_FOR))
        {
        if (found_id("source1"))        
            {
            source->expr->value.vals.val = MCLK_SRC1;
            }
        else if (found_id("source2"))
            {
            source->expr->value.vals.val = MCLK_SRC2;
            }
        else
            {
            /* Invalid syntax */
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                     "'source1', 'source2' or end of line");
            }
        }    
    else if (found (L_EOL))
        {
        source->expr->value.vals.val = 0;
        }
    else
        {
        /* Invalid syntax */
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                 "'for' or end of line");
        }
        
    fp = fill_fp(opcode, state_number);

    /* Build the action packet */
    fill_ap_wrt(s, 3, fp_dev, fp, fp_end);        
    
    return;
    }

