/* ph_stmts.c - Parser for LTX2 Per Head test statements. 
 */ 
/*  
 *      Copyright 1988-1991, LTX Corporation, Westwood, MA  
 */

/*
 *  REVISION HISTORY:
 *
 *  96-09-24    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9306).
 *  20-May-94   alb     fixed gnu warnings in ph_set_stmts
 *  01-Mar-94   alski   Changed new_lcalloc to calloc.
 *  28-Oct-93   alski   Added 'set ph rs232 repsonse timeout to <float>' syntax
 *                      to ph_set_stmts ().
 *  14-Oct-92   tga     Fixed apk for "set phif to bin sites <set> to <list>" by 
 *                      making ell->flags = VD_DATA conditional.  (spr #3306).
 *  12-Oct-92   tga     Changed PHIF_ REQ_STS_FLAGS | REQ_DIE_COORDS | REQ_SITES |
 *                      SET_GETPOS | CLR_GETPOS to PHIF_FP... . The associated functions
 *                      have been added to the function table; previously they could
 *                      only be invoked from ocs cookies. (spr #3258).
 *  16-Apr-92	wendy	Fixed SPR#2348 "set ph gpib" made TC crash, it now
 *                      gives an error message leading to options available.
 *  05-Nov-91	judd	ANSI Task Force
 *  27-Jun-89   ALEX    Changed syntax from "read phif site coords into <int_expr>"
 *                      to "read phif site coords into <short_expr>", in routine
 *                      "ph_read_stmts()".
 *  22-Nov-88   JFS     TEMPORARILY fixed phif statements to use cookies
 *  25-Oct-88   DAW     Deleted unused IMPORT of fill_proc_call.
 *  24-Aug-88   DAW     Cleaned up code with /user/dave/com/c_filter.
 *  29-Jul-88   DAW     Fixed bug with no error checking in ph_set_stmts.
 *  26-Jul-88   DAW     Deleted 'dev' argument from all statement routines.
 *  13-Jul-88   DAW     Changed all calls of fill_ap_rd () and rd_addr ()
 *                      because the device number is no longer a 
 *                      parameter to be passed to these routines.
 *  12-Jul-88   DAW     Changed ph_read_stmts (dev, s, t) to 
 *                      ph_read_stmts (s, t).
 *  09-Jun-88   DAW     Added file header.
 *                      Changed ph_init_stmts (dev, s) to ph_init_stmts (s).
 *                      Cleaned up code and routine headers.
 */ 

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include "include/ph_stmts.h"

#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/util.h"
#include "include/ltx2_error.h"
#include "include/tm_types.h" 
#include "include/gpib_cmds.h"
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/ipcm.h"
#include "include/saps.h"
#include "include/ph_ops.h"
#include "include/bif.h"

#include "include/heap.h"
#include "include/globals.h"
#include "include/statement.h"
#include "include/cedsubs.h"
#include "include/subs.h"
#include "include/t_stmts_util.h"

/*  Temporary until ph_ops.h includes rs232 stuff
 */
#define  RS_OPEN               17
#define  RS_BAUD_SET           18
#define  RS_BPC_SET            19
#define  RS_PAR_EVEN           20
#define  RS_PAR_ODD            21
#define  RS_PAR_NONE           22
#define  RS_STOP_SET           23
#define  RS_ERASE_SET          24
#define  RS_WRITE              25
#define  RS_READ               26
#define  RS_ON_ECHO            27
#define  RS_OFF_ECHO           28
#define  RS_EOS_SET            29                                                                
#define  RS_STAT               30
#define  RS_DUPLEX_MODE        30  /* Patch */
#define  RS_RTS_CTS_MODE       30  /* Patch */

/*****************************************************************/


/*-h-   VOID ph_set_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "set ph ..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_set_stmts (STMT    *s)
    { 
    LEX_VAL      tk;
    FP_LIST     *fp;
    E_LIST      *el;
    E_LIST      *ell;
    WORD         fpcode, flag;
    FP_LIST     *wmfp[10];
    WORD         wmfp_no;

    wmfp_no         = 0;
    wmfp[wmfp_no++] = fp_dev; 

    if (found (K_GPIB))
        {
        if (found_id ("remote"))
            {
            need (K_ENABLE);
            if (found_id ("on"))
                fp = fill_fp (PHG_REN, (E_LIST *)NULL);

            else if (found_id ("off"))   
                fp = fill_fp (PHG_RDIS, (E_LIST *)NULL);

            else   
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'on' or 'off'");

            fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
            }

        else if (found_id ("timeout"))
            {
            need (K_TO);
            el  = get_elist (float_typ);
            fp  = fill_fp (PHG_TIMEOUT, el);
            fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                    "'remote' or 'timeout'");

        }

    else if (found_id ("rs232"))  
        {
        if (found_id ("delete"))
            {
            need_id ("char");
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_ERASE_SET, el), fp_end);
            }

		else if (found_id ("response"))
			{
				need_id ("timeout");
				need (K_TO);
				el = get_elist (float_typ);
				fill_ap_wrt (s, 3, fp_dev, fill_fp (PHRS_SET_TIMEOUT, el), fp_end);
			}
		
		else if (found (K_MODE))
            {
            need (K_TO);               
            if (found_id ("full"))
                {
                need_id ("duplex");
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_DUPLEX_MODE, (E_LIST *)NULL), fp_end);
                }

            else if (found_id ("rts_cts"))
                {
                need_id ("control");
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_RTS_CTS_MODE, (E_LIST *)NULL), fp_end);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'full duplex' or 'rts_cts control'");
            }

        else if (found_id ("parity"))
            {
            need (K_TO);               
            if (found_id ("even"))
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_PAR_EVEN, (E_LIST *)NULL), fp_end);

            else if (found_id ("odd"))
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_PAR_ODD, (E_LIST *)NULL), fp_end);

            else if (found_id ("none"))
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_PAR_NONE, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'even', 'odd', or 'none'");
            }

        else if (found_id ("default"))   
            {
            need_id ("record");
            need_id ("terminator");
            need (K_TO);               
            el = get_elist (long_typ);    
            fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_EOS_SET, el), fp_end);
            }

        else if (found_id ("speed"))
            {
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_BAUD_SET, el), fp_end);
            }

        else if (found_id ("bpc"))   
            {
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_BPC_SET, el), fp_end);
            }

        else if (found (K_STOP))   
            {
            need_id ("bit");
            need_id ("length");
            need (K_TO);               
            el = get_elist (word_typ);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_STOP_SET, el), fp_end);
            }

        else if (found_id ("echo"))
            {
            if (found_id ("off"))
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_OFF_ECHO, (E_LIST *)NULL), fp_end);

            else if (found_id ("on"))
                fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_ON_ECHO, (E_LIST *)NULL), fp_end);

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'off' or 'on'");
            }

        else 
            p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set ph rs232...");
        }

    else if (found_id ("protocol"))
        {
        need (K_TO);
        if (found_id ("ieee849"))
            fill_ap_wrt (s, 3, fp_dev, fill_wd_fp (PHIF_SET_PROTOCOL, PHIF_IEEE849), fp_end);

        else if (found_id ("fast849"))
            fill_ap_wrt (s, 3, fp_dev, fill_wd_fp (PHIF_SET_PROTOCOL, PHIF_FAST849), fp_end);

        else if (found_id ("parallel"))
            fill_ap_wrt (s, 3, fp_dev, fill_wd_fp (PHIF_SET_PROTOCOL, PHIF_PARALLEL), fp_end);

        else if (found (K_GPIB))
            fill_ap_wrt (s, 3, fp_dev, fill_wd_fp (PHIF_SET_PROTOCOL, PHIF_GPIB), fp_end);

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'ieee849', 'fast849', 'parallel' or 'gpib'");

        }

    else if (found_id ("ieee849"))
        {
        need_id ("response");
        need_id ("timeout");
        need (K_TO);
        el = get_elist (float_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_SET_849_U_TOUT, el)  , fp_end);
        }
        
    else if (found_id ("parallel"))
        {
        need_id ("port");
        do
            {
            if (found_id ("active"))
                {
                need (K_MASK);
                need (K_TO);
                wmfp[wmfp_no++] = fill_fp (PHIF_SET_ACTIVE_MASK, get_elist (long_typ)); 
                }

            else if (found_id ("ignore"))
                {
                need (K_MASK);
                need (K_TO);
                wmfp[wmfp_no++] = fill_fp (PHIF_SET_DONTCARE_MASK, get_elist (long_typ)); 
                }

            else if (found (K_START))
                {
                need (K_MASK);
                need (K_TO);
                wmfp[wmfp_no++] = fill_fp (PHIF_SET_START_MASK, get_elist (long_typ)); 
                }

            else if (found_id ("error"))
                {
                need (K_MASK);
                need (K_TO);
                wmfp[wmfp_no++] = fill_fp (PHIF_SET_ERROR_MASK, get_elist (long_typ)); 
                }

            else if (found (K_BREAK))
                {
                need (K_MASK);
                need (K_TO);
                wmfp[wmfp_no++] = fill_fp (PHIF_SET_BREAK_MASK, get_elist (long_typ)); 
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'active', 'ignore', 'start', 'error' or 'break'");

            } while ((tk = get_tok ()) == O_COMMA);

        back_tok (tk);   
        wmfp[wmfp_no++] = fp_end;
        filla_ap_wrt (s, wmfp_no, wmfp);
        }

    else if (found (K_TO))
        { // gnu wants (WORD), not (unsigned)
        flag = (WORD) -1;

        if (found_id ("bin"))
            {
            if (found_id ("device"))
                {
                need (K_TO);
                fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_BIN_ONE, get_elist (word_typ)), fp_end);
                }

            else    
                {
                need_id ("sites");
                el = get_elist (set_typ);
                need (K_TO);
                ell = get_elist (list_typ);
                if (ell->expr->e_type == L_IDENT)
                    ell->flags = VD_DATA;
                el->next = ell;
                fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_BIN_MULT, el), fp_end);
                }
            }

        else if (found_id ("ignore"))
            {
            need_id("empty");
            need_id("sites");
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_DIS_EMPTY_SITE_START, (E_LIST *)NULL), fp_end);
            }

        else if (found_id ("recognize"))
            {
            need_id("empty");
            need_id("sites");
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_ENA_EMPTY_SITE_START, (E_LIST *)NULL), fp_end);
            }

        else if (found (K_DISABLE))
            flag = 0;

        else if (found (K_ENABLE))
            flag = 1;

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'disable', 'enable', 'ignore' or 'recognize'");
        // gnu wants cast - warns comparison always true
        if (flag != (WORD) -1)
            {
            if (found_id ("multisite"))
                {
                need_id ("testing");
                fpcode = flag ? PHIF_SET_MULTISITE : PHIF_CLR_MULTISITE;
/* NOTE: This is a temporary fix for sr2.5.0 and should be removed.  JFSiii
                s->w_ap_flags |= 0x8000;           
 */
                fill_ap_wrt (s, 3, fp_dev, fill_fp (fpcode, (E_LIST *)NULL), fp_end);
                }

            else if (found_id ("automatic"))
                {
                need_id ("position");
                need_id ("request");
                fpcode = flag ? PHIF_FP_SET_GETPOS : PHIF_FP_CLR_GETPOS;
/* NOTE: This is a temporary fix for sr2.5.0 and should be removed.  JFSiii
                s->w_ap_flags |= 0x8000;           
 */
                fill_ap_wrt (s, 3, fp_dev, fill_fp (fpcode, (E_LIST *)NULL), fp_end);
                }

            else
                p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'multisite' or 'automatic'");
            }
        }

    else if (found_id ("l_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);
        el->next = get_elist (long_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TM_SET_LWORD, el), fp_end);
        }

    else if (found_id ("w_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);
        el->next = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TM_SET_WORD, el), fp_end);
        }

    else if (found_id ("f_adr"))   
        {
        el = get_elist (long_typ);
        need (K_TO);
        el->next = get_elist (float_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (TM_SET_FLOAT, el), fp_end);
        }

    else
        p_error (BAD_OPTION, cur_lex_txt (get_tok ()), "set ph...");

    return;
    }


/*-h-   VOID ph_open_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "open..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_open_stmts (STMT    *s)
    { 


    if (found_id ("rs232"))
        fill_ap_wrt (s, 3, fp_dev, fill_fp (RS_OPEN, (E_LIST *)NULL), fp_end);

    return;
    }

/*-h-   VOID ph_enb_stmts (s) ..................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "enable ..." test statement and returns it                    :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_enb_stmts (STMT    *s)
    { 
    WORD         code;
    E_LIST      *el;
    FP_LIST     *fp;


    need (K_GPIB);
    need_id ("service");
    need_id ("request");

    if (found_id ("from"))
        {
        need_id ("adr");
        el = get_list ();

/*        if (el->expr->e_type != X_LISTCON)
            {
            el->flags = VD_DATA;
            fp = fill_fp (PHG_EN_SRQ, el);
            }

        else                  TEMPORARY */
            fp = fill_fp (PHG_C_EN_SRQ, el);
        }

    else
        fp = fill_fp (PHG_ALL_SRQ, (E_LIST *)NULL);

    need (K_INTERRUPT);
    need (K_FOR);

    if (found_id ("immediate"))
        {
        need (K_HALT);
        code = PHG_IMM_HLT;
        }

    else if (found (K_HALT))   
        {
        need_id ("after");
        need_id ("tip");
        code = PHG_HLT_TIP;
        }

    fill_ap_wrt (s, 4, fp_dev, fp, fill_fp (code, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID ph_disabl_stmts (s) ...............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 : 
 *                                                                             :
 *      Parses a "disabl..." test statement and returns it                     :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_disabl_stmts (STMT    *s)
    { 


    need (K_GPIB);
    need_id ("service");
    need_id ("request");
    need (K_INTERRUPT);

    fill_ap_wrt (s, 3, fp_dev, fill_fp (PHG_DIS_SRQ, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID ph_init_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "initialize ..." test statement and returns it                :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_init_stmts (STMT    *s)
    { 


    need (K_GPIB);
    fill_ap_wrt (s, 3, fp_dev, fill_fp (PHG_ENABLE, (E_LIST *)NULL), fp_end);
    return;
    }

/*-h-   VOID ph_read_stmts (s, t) ..............................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *      LEX_VAL     t           - token for device id (ws or wm)               :
 *                                                                             :
 *      Parses a "read..." test statement and returns it                       :
 *                                                                             :
 *  REVISION HISTORY:                                                          :
 *                                                                             :
 *  27-Jun-89   ALEX    Changed syntax of "phif site coords into <int_expr>"   :
 *                      to "phif site coords into <short_expr>", in routine    :
 *                      call "get_lval (&short_array_typ, &lval, DEFAULT_TC);" :
 *.............................................................................:
 */
VOID ph_read_stmts (STMT    *s, LEX_VAL t)
    { 
    WORD        code;
    LVAL        lval; 
    FP_LIST     *fp1;
    E_LIST      *el;
    WORD         ph_id;

    back_tok (t);

    if (found_id ("socket_adapter"))
        ph_id = 0;

    else if (found_id ("swap_block"))
        ph_id = 1;

    else if (found_id ("phif"))
        ph_id = 3;

    else if (found_id ("ph"))
        ph_id = 2;
    
    if (ph_id == 0)
        {
        need_id ("eeprom");
        if (found_id ("part"))
            {
            need_id ("number");
            el = fill_int_elist (ST_WORD, PHEE_PART_NUM);
            need_id ("into");   

            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("variation"))   
            {
            el = fill_int_elist (ST_WORD, PHEE_VAR);
            need_id ("into");   

            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("serial"))
            {
            need_id ("number");
            el = fill_int_elist (ST_WORD, PHEE_SNUM);
            need_id ("into");   

            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("rev"))
            {
            el = fill_int_elist (ST_WORD, PHEE_REV);
            need_id ("into");   
            get_lval (&string_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_STRING, 4, &lval);
            }
    
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHEE_RD_SOCKET_ADAP, el), fp_end);
        }

    else if (ph_id == 1)   
        {
        need_id ("eeprom");
        if (found_id ("part"))
            {
            need_id ("number");
            el = fill_int_elist (ST_WORD, PHEE_PART_NUM);
            need_id ("into");   

            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("variation"))   
            {
            el = fill_int_elist (ST_WORD, PHEE_VAR);
            need_id ("into");   
            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("serial"))
            {
            need_id ("number");
            el = fill_int_elist (ST_WORD, PHEE_SNUM);
            need_id ("into");   

            get_lval (&long_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }

        else if (found_id ("rev"))
            {
            el = fill_int_elist (ST_WORD, PHEE_REV);
            need_id ("into");   

            get_lval (&string_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            }
    
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHEE_RD_SWAP_BLOCK, el), fp_end);
        }

    else if (ph_id == 3)   
        {
        if (found_id ("status"))
            {
            need_id ("flags");
            need_id ("into");

            get_lval (&word_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();

            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
/* NOTE: This is a temporary fix for sr2.5.0 and should be removed.  JFSiii
            s->w_ap_flags |= 0x8000;           
 */
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_FP_REQ_STS_FLAGS, (E_LIST *)NULL), fp_end);
            }

        else if (found_id ("active"))
            {
            need_id ("sites");
            need_id ("into");

            get_lval (&set_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();

/* NOTE: This is a temporary fix for sr2.5.0 and should be removed.  JFSiii
            s->w_ap_flags |= 0x8000;           
 */
            fill_ap_rd (s->cont, RD_SET, 4, &lval);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_FP_REQ_SITES, (E_LIST *)NULL), fp_end);
            }

        else if (found_id ("site"))
            {
            need_id ("coords");
            need_id ("into");

            get_lval (&short_array_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
 
/* NOTE: This is a temporary fix for sr2.5.0 and should be removed.  JFSiii
            s->w_ap_flags |= 0x8000;           
 */
            fill_ap_rd (s->cont, RD_PACKED_ARRAY, 4, &lval);
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHIF_FP_REQ_DIE_COORDS, (E_LIST *)NULL), fp_end);
            }

        else
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'active', 'status', or 'sites'");

        }

    else   
        {
        if (found (K_GPIB))
            {
            need_id ("service");
            need_id ("request");
            need_id ("from");
            need_id ("adr");
            el = get_list ();

/*          if (el->expr->e_type != X_LISTCON)
                {
                el->flags = VD_DATA;
                fp1 = fill_fp (PHG_SRQ, el);
                }

            else       temporary*/
                fp1 = fill_fp (PHG_C_SRQ, el);

            need_id ("into");   
            get_lval (&word_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();

            fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            fill_ap_wrt (s, 3, fp_dev, fp1, fp_end);
            }

        else if (found_id ("rs232"))  
            {
            if (found_id ("until"))
                {
                need_id ("char");
                fp1 = fill_fp (EOS_CHARACTER, get_elist (word_typ));
                }

            else if (found (K_FOR))   
                {
                el = get_elist (word_typ);
                if ((found_id ("bytes")) || (found_id ("byte")))
                    fp1 = fill_fp (COUNT_BYTES, el);

                else
                    p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'byte' or 'bytes'");
                }

            else   
                fp1 = fill_fp (DEFAULT, (E_LIST *)NULL);
               
            need_id ("into"); 
            get_lval (&string_typ, &lval, DEFAULT_TC);
            s->cont = new_stmt();
            fill_ap_rd (s->cont, RD_STRING, 4, &lval);
            fill_ap_wrt (s, 4, fp_dev, fill_fp (RS_READ, (E_LIST *)NULL), fp1, fp_end);
            }

        else
            code = rd_addr (TM_READ_LWORD, TM_READ_WORD, TM_READ_FLOAT, s);
        }
    
    return;
    }

/*-h-   VOID ph_write_stmts (s) ................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "write..." test statement and returns it                      :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_write_stmts (STMT    *s)
    { 
    E_LIST      *el;
    E_LIST      *elstr;
    FP_LIST     *fp;
    FP_LIST     *fp2;


/* #define PHG_DEF_END  0 */

    fp_dev  = fill_fp (TM_PH_CONTROL, (E_LIST *)NULL);

    if (found_id ("socket_adapter"))
        {
        s->typ.write_ap.device = TM_PH_CONTROL;   
        need_id ("eeprom");
        need_id ("adr");

        el = get_elist (long_typ);
        need_id ("with"); 

        el->next = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHEE_WR_SOCKET_ADAP, el), fp_end);
        }

    else if (found_id ("swap_block"))
        {
        s->typ.write_ap.device = TM_PH_CONTROL;   
        need_id ("eeprom");
        need_id ("adr");

        el = get_elist (long_typ);
        need_id ("with"); 

        el->next = get_elist (word_typ);
        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHEE_WR_SWAP_BLOCK, el), fp_end);
        }

    else if (found_id ("parallel"))
        {
        need_id ("port");
        s->typ.write_ap.device = TM_PH_CONTROL;   

        need_id ("with"); 
        el = get_elist (long_typ);

        fill_ap_wrt (s, 3, fp_dev, fill_fp (PHP_WRITE, el), fp_end);
        }

    else if (found_id ("ph"))
        {
        need_id ("rs232");

        s->typ.write_ap.device  = TM_PH_CONTROL;   
        fp2                     = fill_fp (RS_WRITE, (E_LIST *)NULL);

        need_id ("from"); 
        elstr = get_elist (string_typ);    

        if (elstr->expr->e_type != L_SCON)
            {
            elstr->flags    = VD_DATA;
            fp              = fill_fp (REFERENCE, elstr);
            }

        else   
            fp = fill_fp (IMMEDIATE, elstr);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else
        p_error_2str (BAD_DEVICE, curval.vals.id, "write"); 

    return;
    }

/*-h-   VOID ph_send_stmts (s) .................................................
 *                                                                             :
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "send..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_send_stmts (STMT    *s)
    { 

    LCOUNT  bval;
    E_LIST  *el;
    E_LIST  *el1;
    FP_LIST *fp;
    LVAL    lval;
    LVAL    lval1;
    WORD    opcode;
             

    if (found (K_GPIB))
        {
        if (found_id ("device"))
            {
            need (K_CLEAR);
            if (found (K_TO))
                {
                need_id ("adr");
                el = get_list ();

/*                if (el->expr->e_type != X_LISTCON)
                    {
                    el->flags = VD_DATA;
                    fp = fill_fp (PHG_SDCL, el);
                    }

                else    ******TEMPORARY ********/   
                    fp = fill_fp (PHG_C_SDCL, el);

                fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
                }

            else   
                fill_ap_wrt (s, 3, fp_dev, fill_fp (PHG_DCL, (E_LIST *)NULL), fp_end);
            }
   
        else if (found_id ("trigger"))
            {
            need (K_TO);
            need_id ("adr");
            el = get_list ();

/*            if (el->expr->e_type != X_LISTCON)
                {
                el->flags = VD_DATA;
                fp = fill_fp (PHG_TRIGGER, el);
                }

            else     ******TEMPORARY ********/  
                fp = fill_fp (PHG_C_TRIGGER, el);

            fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
            }

        else if (found_id ("untalk"))
            {
            need_id ("unlisten");
            fill_ap_wrt (s, 3, fp_dev, fill_fp (PHG_UNT_UNL, (E_LIST *)NULL), fp_end);
            }

        else   
            p_error (MISSING_TOK, cur_lex_txt (get_tok ()), 
                      "'device', 'trigger' or 'untalk'");
        }

    else if (found_id ("ieee849"))
        {
        need_id ("command");
        el1 = get_elist (string_typ);        

        need_id ("status");
        need_id ("into");

        get_lval (&long_typ, &lval, DEFAULT_TC);
        s->cont = new_stmt(); 
        fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
            
        if (found (O_COMMA))
            {                                         
            need_id ("response");
            opcode = PHIF_849_CMD_RSP;
            need_id ("into");

            get_lval (&string_typ, &lval1, DEFAULT_TC);
            s->cont->cont = new_stmt();
            fill_ap_rd (s->cont->cont, RD_STRING, 4, &lval1);
            }    

        else
            opcode = PHIF_849_CMD;
        
        bval = (el1->expr->e_type == L_SCON ? 1 : 0);

        if (bval == 0)
            el1->flags = VD_DATA;

        el = fill_int_elist (ST_WORD, bval);

        el->next    = el1;
        fp          = fill_fp (opcode, el);

        fill_ap_wrt (s, 3, fp_dev, fp, fp_end);
        }

    else                                                                       
        p_error (MISSING_TOK, cur_lex_txt (get_tok ()), "'ieee849' or 'gpib'");

    return;
    }

/*-h-   VOID ph_poll_stmts (s) .................................................
 *                                                                             : 
 *      STMT        *s          - the statement that is parsed                 :
 *                                                                             :
 *      Parses a "poll..." test statement and returns it                       :
 *                                                                             :
 *.............................................................................:
 */
VOID ph_poll_stmts (STMT    *s)
    { 
    E_LIST      *el;
    FP_LIST     *fp;
    LVAL        lval;


    need (K_GPIB);
    need_id ("adr");
    el = get_list ();

/*    if (el->expr->e_type != X_LISTCON)
        {
        el->flags = VD_DATA;
        fp = fill_fp (PHG_POLL, el);
        }

    else     ******TEMPORARY ********/  
        fp = fill_fp (PHG_C_POLL, el);

    need_id ("into");
    get_lval (&word_typ, &lval, DEFAULT_TC);
    s->cont = new_stmt();

    fill_ap_rd (s->cont, RD_SINGLE_VAL, 4, &lval);
    fill_ap_wrt (s, 3, fp_dev, fp, fp_end);

    return;
    }

