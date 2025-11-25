/* PAT_UTIL.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  11-16-93    alb    pat_need: handle lexical errors returned by get_tok
 *                     fixed get_mode_name, was producing bad error message
 *  10-29-93    alb    pat_error_2str; if error string begins with '%',
 *                     precede with '\' so sts.error() does not see the
 *                     '%' as a formatting directive
 *  07-20-93    Ken    Moved 'pat_get_dimension' here
 *  11-03-91    EYM    Included streq.h
 *  06-11-91    Ken    Moved get_state, get_flag_name from cpm_vect.cxx
 *  06-06-91    EYM    Added pat_need() and pat_error_2str()
 *  05-03-91    Ken    Added spc_ok argument in get_fmt_tok to fix a bug
 *  03-18-91    Ken    Created file to hold misc pattern compiler routines
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/dp_pattern.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h"
#include "include/ltx2_error.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/wcm.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_stmt.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_util.hxx"
#include "include/sts.hxx"
#include "include/cpm_ucode_def.hxx"
#include "include/streq.h"
#include "include/subs.h"  

/*-h-   LEX_VAL get_fmt_tok(WORD spc_ok)
 * 
 *      Get_format_tok will return L_IDENT, O_SLASH, or O_TIMES depending
 *          on the next token in the line.  L_IDENT will return only if the 
 *          identifier is a single alpha character.
 *
 */ 
 
LEX_VAL get_fmt_tok(WORD spc_ok)

    { 
    TEXT                    c;

    c = spc_ok ? get_char() : get_char_nsp();
    curval.vals.id[0] = c;
    curval.vals.id[1] = '\0';

    if (c == '/')
        return(O_SLASH);
    else if (c == '*')
        return(O_TIMES);
    else if (c == '\n')
        {
        back_tok(L_EOL);
        return(L_EOL);
        }
    else if (c == ' ')
        return(0);

        return (L_IDENT);
    }

/*-h-   BOOL pat_need (LEX_VAL tt, STS &sts)
 *
 *      LEX_VAL    tt  - type of token needed
 *
 *      STS   &sts  - returned status 
 *
 *      Need a token type,  Returns yes or no depending on whether
 *      the token was found.  If the token was not found,
 *      sets up sts.error message.
 */                               

BOOL pat_need(LEX_VAL tt, STS &sts)
    {
    LEX_VAL tx;
    TEXT    txt_buf[MAX_ERR_SIZE];
    extern  TEXT token_error_string[];  // lex.cxx

    if ((tx = get_tok()) == tt)
        return (YES); 

    // Certain lexical errors discovered in routines called by get_tok
    // result in a call to p_error which causes a crash when in a pattern.
    // In these cases, an error message is written to 'token_error_string'
    // and get_tok returns ILLEGAL_PAT_TOK (lex.h)

/* BOBG:
    else if (tx == ILLEGAL_PAT_TOK)
        {
        sts.error (STS_ERROR, "%s", token_error_string);
        return NO;
        }
*/

    else 
        {
        sprintf (txt_buf, "'%s'", lex_txt (tt));
        sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(tx), txt_buf));
        return(NO);
        }
    }

/*-h-   VOID pat_error_2str (errnum, str1, str2)
 *
 *      LCOUNT  errnum       - the number of the error encountered
 *      TEXT    *str1       - first string to be included in  
 *                            the error message 
 *      TEXT    *str2       - second string to be included...
 *
 *      Places the error message in error_text, so that the caller 
 *      can handle it. Returns error_text string.
 */

TEXT *pat_error_2str (LCOUNT  errnum, const char *str1, const char *str2)
    {  
    PRIVATE TEXT error_text[1024];
    TEXT s1[16];

    int str1size = strlen(str1);
    char * strbuf = (char *) malloc((str1size + 1)* sizeof(char)); 

    strncpy(strbuf, str1, str1size);

    if ( str1size  > 200 ) { strbuf[57] = strbuf[58] = strbuf[59] = '.' ; strbuf[60] = EOS;  }

    if (strcmp (strbuf,"%") == 0)
        {
        strcpy (strbuf, "percent");
        }

     sprintf (error_text, err_msg((COUNT)errnum), strbuf, str2);
     free(strbuf);  

     return(error_text);
    }

/*-h- BOOL pat_need_id (id)
 *
 *      TEXT    *id       - type of token needed
 *
 *      Need an id string.  Returns yes or no depending on whether
 *      the id was found.   If the token was not found,
 *      sets up sts.error message.
 */
BOOL pat_need_id(const char *id, STS &sts)
    {
    LEX_VAL tx;
    TEXT    txt_buf[MAX_ERR_SIZE]; 
    extern  TEXT token_error_string[]; // lex.cxx

    if ((tx = get_tok()) == L_IDENT) 
        { 
        if (streq_nc (curval.vals.id, id)) 
            return (YES); 
        } 

    sprintf (txt_buf, "'%s'", id); 

/* BOBG:
    if (tx == ILLEGAL_PAT_TOK)  // see comment in pat_need() above
        sts.error (STS_ERROR, "%s", token_error_string);
    else
        sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(tx), 
                    txt_buf));
*/
    return (NO);
 
    }

/*-h- TEXT *get_new_id(STS &sts)
 * 
 *   STS &sts  - returned status
 *   
 *   get_new_id reads an identifier from a file, 
 *      and returns the name of the id. It sets up an error
 *      in sts.error if the next token is not an identifier
 *      or this id was already declared on the same line
 *      
 */
TEXT *get_new_id(STS &sts)
    {
    if(!pat_need(L_IDENT,sts))        // get the set id
        return('\0');

    // check the multiple declarations in the same stmt
    if( (pc_info->get_temp_syms())->find (curval.vals.id))
        {
        sts.error(MULTIPLY_DEF, "%s is already defined in this statement",curval.vals.id ); 
        return(curval.vals.id);
        }

    return(curval.vals.id);
    }

/*-h-   BOOL get_state(mem, STS &sts)
 * 
 *      BOOL    mem     - Specifies whether CPM/DPM should be state args
 *
 *      Parses the ucode looking for a flag name
 *  Revision History:
 *
 */

BOOL  get_state(BOOL    mem, STS &sts)
    {
    LEX_VAL                 t;


    if (!mem)
        {
        if (found_id ("pos"))
            return (YES);
        else if (found_id ("neg"))
            return (NO);
        else if (found_id ("yes"))
            return (YES);
        else if (found_id ("no"))
            return (NO);
        else if (found_id ("on"))
            return (YES);
        else if (found_id ("off"))
            return (NO);
        }
    else   
        {
        if (found_id ("dpm"))
            return (YES);
        else if (found_id ("cpm"))
            return (NO);
        }   
    
    if ((t = get_tok()) == L_BCON)    /* Handles True and False */
        return(curval.vals.val);
    else 
        {
        back_tok(t);
        if (mem)
            {
            sts.error (MISSING_TOK, "Illegal state name, should be cpm or dpm");
            return(NO);
            }
        else            
            return(YES);
        }
    }                                                                 

/*-f- PRIVATE DEF_TAB flag_tab[]
 */
PRIVATE DEF_TAB flag_tab[] = {
    {"\02f1",           DP_FLAG_F1},
    {"\02f2",           DP_FLAG_F2},
    {"\02f3",           DP_FLAG_F3},     
    {"\03sf4",          DP_FLAG_F4_INTRUPT},
    {"\04apgf",         DP_FLAG_APGF},
    {"\04cont",         DP_FLAG_CONT}, 
    {"\05spare",        DP_FLAG_SPARE},
    {"\10pg_flag1",     DP_FLAG_PG_FLAG1},
    {"\11sync_flag",    DP_FLAG_PG_FLAG1},
    };

#define NDPFLAGS (sizeof(flag_tab)/sizeof(DEF_TAB))

/*-h-   LWORD get_flag_name(STS &sts)
 * 
 *      Parses the ucode looking for a flag name
 *
 */

LWORD get_flag_name(STS &sts)

    {
    LEX_VAL                 t;
    LEX_VAL         flag_name;

    if ((t = get_tok()) != L_IDENT)
        {
        sts.error (MISSING_TOK, "Illegal digital Pin flag name");
        return(0);
        }
    flag_name = scntab( flag_tab, NDPFLAGS, curval.vals.id, strlen(curval.vals.id));
    if (flag_name == 0)
        {
        sts.error (MISSING_TOK, "Illegal digital Pin flag name");
        return(0);
        }
    return(flag_name);
    }


/*-h- PRIVATE DEF_TAB mode_tab[]
 */
PRIVATE DEF_TAB mode_tab[] = {       
    {"\03swc",          DP_MODE_SWC},
    {"\03tci",          DP_MODE_TCI},
    {"\05ifail",        DP_MODE_IFL},
    {"\06stfail",       DP_MODE_STFAIL},
    {"\10iflmatch",     DP_MODE_IFL_MATCH}
    };

#define NDPMODES (sizeof(mode_tab)/sizeof(DEF_TAB))

/*-h-   LWORD get_mode_name(STS &sts)
 * 
 *      Parses the ucode looking for a mode name
 *
 */

LWORD  get_mode_name(STS &sts)
    {
/*    E_LIST                  *el;*/
    LEX_VAL                 t;
    LEX_VAL         mode_name;

    if ((t = get_tok()) != L_IDENT && t != K_STOP)
        {    
        sts.error (MISSING_TOK, "Invalid digital Pin mode name" );
        return(MISSING_TOK);
        }                                        
    if (t == K_STOP)
        mode_name = DP_MODE_STOP;
    else
        mode_name = scntab( mode_tab, NDPMODES, curval.vals.id, strlen(curval.vals.id));

    if (mode_name == 0)
        sts.error (MISSING_TOK, "Invalid digital pin mode name" );
    return(mode_name);

    }        

/*-h- LCOUNT pat_get_dimension(STS &sts)
 *
 *  STS &sts  - returned status
 *  
 *  Returns the optional value of a dimension. If the dimension option
 *      is not there it returns 0.
*/
LCOUNT pat_get_dimension(STS &sts)
    {
    LCOUNT dim;

    if(!found(O_LBRACK))
        return(0);
    dim = pat_get_int(MAX_INT,1,sts);
    if (!sts.ok())
        return(0);         

    if(!pat_need(O_RBRACK,sts))
        return(0);

    return(dim);
    }



/*-h- WORD normal_cond_val[]  --initialization--
 */
WORD normal_cond_val[] = {  
        0,                              /* No zero values are allowed hence this placeholder */
        DP_COND_NRM_NZC1,               /* 1 */
        DP_COND_NRM_NZC2,
        DP_COND_NRM_NZC3,
        DP_COND_NRM_NZC4,  
        DP_COND_NRM_F1,
        DP_COND_NRM_F2,                 /* 6 */
        DP_COND_NRM_F3,
        DP_COND_NRM_F4_INTRUPT,
        DP_COND_NRM_FAIL0,
        DP_COND_NRM_FAIL1, 
        DP_COND_NRM_FAIL2,              /* 11 */
        DP_COND_NRM_FAIL3,
        DP_COND_NRM_VIOLATION1,
        DP_COND_NRM_VIOLATION2,      
        DP_COND_NRM_APGF,
        DP_COND_NRM_DPA_BRANCH,         /* 16 */
        DP_COND_NRM_EVENT,             
        DP_COND_NRM_PG_COND1,
        DP_COND_NRM_PG_COND2,
        DP_COND_NRM_PG_COND3,
        DP_COND_NRM_SMATCH1,            /* 21 */
        DP_COND_NRM_SMATCH2,
        DP_COND_NRM_SMATCH3,
        DP_COND_NRM_SMATCH4,
        DP_COND_NRM_PM_CLOCK1,
        DP_COND_NRM_PM_CLOCK2,          /* 26 */
        DP_COND_NRM_PM_CLOCK3,
        DP_COND_NRM_PM_CLOCK4,
        DP_COND_NRM_PLL_LOCK,
        DP_COND_NRM_LATE_MATCH,
        DP_COND_NRM_HIGH,               /* 31 */
        DP_COND_NRM_CONT,         
		DP_COND_NRM_JSRI,      
        };

/*-h- WORD int_cond_val[]  --initialization--
 */
WORD int_cond_val[] = {
        0,                              /* No zero values are allowed hence this placeholder */
        DP_COND_INT_NZC1,               /* 1 */
        DP_COND_INT_NZC2,
        DP_COND_INT_NZC3,
        DP_COND_INT_NZC4,  
        DP_COND_INT_F1,
        DP_COND_INT_F2,                 /* 6 */
        DP_COND_INT_F3,
        DP_COND_INT_F4_INTRUPT,
        DP_COND_INT_FAIL0,
        DP_COND_INT_FAIL1, 
        DP_COND_INT_FAIL2,              /* 11 */
        DP_COND_INT_FAIL3,
        DP_COND_INT_VIOLATION1,
        DP_COND_INT_VIOLATION2,      
        DP_COND_INT_APGF,
        DP_COND_INT_DPA_BRANCH,         /* 16 */
        DP_COND_INT_EVENT,             
        DP_COND_INT_PG_COND1,
        DP_COND_INT_PG_COND2,
        DP_COND_INT_PG_COND3,
        DP_COND_INT_SMATCH1,            /* 21 */
        DP_COND_INT_SMATCH2,
        DP_COND_INT_SMATCH3,
        DP_COND_INT_SMATCH4,
        DP_COND_INT_PM_CLOCK1,
        DP_COND_INT_PM_CLOCK2,          /* 26 */
        DP_COND_INT_PM_CLOCK3,
        DP_COND_INT_PM_CLOCK4,
        DP_COND_INT_PLL_LOCK,
        DP_COND_INT_LATE_MATCH,
        DP_COND_INT_HIGH,               /* 31 */
        DP_COND_INT_CONT,
		DP_COND_INT_JSRI,               
        } ;

