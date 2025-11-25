/* PAT_FMT.CXX 
 *
 *          Copyright 1988 - 1991, LTX Corporation
 */

/*******************************************************************************
 *  REVISION HISTORY   : most recent first
 *                                      
 *  02-18-94    Leo     Changed include of subs.hxx to include of pat_subs.hxx.
 *  02-14-94    alski   Added some love from Cupid and a few type casts.
 *  08-11-93    alb     at Ken Lanier's request, allow multiple use of 
 *                      format char in same define dp format statement
 *                      for back compatibility 
 *                      added includes: stdio.h, lex.h, edsubs.h, pat_buff.hxx
 *  07-24-93    alb     pat_get_edges, pat_get_drive_fmt: added call to 
 *                      cur_lex_txt to avoid crash on error message
 *  05-18-93    alb     fix setting of HEX_DATA and HEX_DATA2 flags.  Both
 *                      must be set if latter is set.
 *  05-13-93    alb     fix parse problem when cmp preceds drv in definition
 *  05-12-93    alb     improved accuracy of parsing and error handling
 *  10-29-91    JHP     Added PAT_FMT::use_err()
 *  08-21-91    Ken     Removed references to wcm characters [now based on values]
 *  07-01-91    EYM     Implemented PAT_FMT::operator==()
 *  06-30-91    JHP     Changed call to declare_fmt() to pass sts parameter
 *  06-26-91    EYM     Added print() methods to FMT_VAL and FMT_CH_DATA classes
 *  06-04-91    EYM     Reformatted
 *  06-04-91    JHP     Changed use to not declare any formats unless all can 
 *                       be correctly declared (ie none of the formats is already 
 *                       declared)
 *  05-08-91    Ken     Created file from pat_data.cxx reorganization
 *******************************************************************************
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/lex.h"
#include "include/ltx_std.h"
#include "include/ltx2_error.h"
#include "include/patrn_defs.h"
#include "include/max_line_size.h" 
#include "include/edsubs.h"

#include "include/psym.hxx"
#include "include/psym_tbl.hxx"
#include "include/pin_tbl.hxx"
#include "include/fmt_tbl.hxx"
#include "include/pat_data.hxx"
#include "include/pat_info.hxx"
#include "include/pat_util.hxx"
#include "include/pat_subs.hxx"
#include "include/sts.hxx"
#include "include/list.hxx"
#include "include/pat_expr.hxx"
#include "include/pat_buff.hxx"
                            
// if MAX_FMT_CHARS > 4, bit representation (00, 01, 10, 11) breaks down
const INT MAX_FMT_CHARS = 4;

/*-h- VOID PAT_FMT::parse (PAT_STYPE , VOID *&, STS &sts)
 *
 *      PAT_STYPE                 - type of a pattern statement;
 *                                  DEF_FMT_STMT in this case.
 *
 *      STS        &sts           - returned status 
 *
 *      Parse method of PAT_FMT.
 *      Parses 'define dp format' statement.
 *      Collects the format characters and puts them into
 *      FMT_CH_DATA type objects available for each of four 
 *      format characters;
 *      fills out a fmt_val structure of type FMT_VAL
 *      with hardware representation of format.
 *      
 *      The beginning of the statement 
 *      'define dp format' is assummed
 *      to have been already read. 
 *
 *      The syntax of the stetement:
 *
 *      define dp format <chrs> |                                               |
 *                              | <driver_a>  [{and} <driver_b> | <compare_b> ] |
 *                                             { , }
 *                              | <driver_b>  [{and} <driver_a> | <compare_a> ] |
 *                                             { , }
 *                              | <compare_a> [{and} <driver_b> | <compare_b> ] |
 *                                             { , }
 *                              | <compare_b> [{and} <driver_a> | <compare_a> ] |
 *                                             { , }
 *                                            
 *     <driver_a>  => drv_a <drv_fmt> | drv <drv_fmt>
 *     <driver_b>  => drv_b <drv_fmt>
 *     <compare_a> => cmp_a <cmp_fmt>
 *     <compare_b> => cmp_b <cmp_fmt> | cmp <cmp_fmt>
 *                              
 *     <chrs>      => | <char>                                  |
 *                    | [<chr0>][/][<chr1>]                     |
 *                    | <chrh> * <val>                          |
 *                    | [<chr0][/][<chr1>][/][<chr2>][/][<chr3>]|
 *                    
 *                     
 *     <drv_fmt>    => [off][format {to <dfmt>}] [shd_enabled] [[with] marker[s] <tlist> {enabled}] [source <slst>] <tch>
 *				    {  off    }                                          {masked }
 *     <cmp_fmt>    => [masked] [format [masked] to <cfmt>] [shd_enabled] [[with] marker <tlist> {enabled}] [source <slst>] <tch>
 *                                                                                               {masked }
 *     <tlist> is a comma separated list of t1 through t8 
 *              e.g.   t1, t7
 *
 *     <slist> is any one of the following: apg, dpm, cpm, serial,pat,share or share_d, z, shift or lssd
 *     <tch>   is a list  [teach,] [learn,] [tlop]
 *      
 */

VOID PAT_FMT::parse (PAT_STYPE clev, VOID *&, STS &sts)
    {
    LEX_VAL     tk;       
    WORD        wcm_idx = 0xffff, no_pins, cntr, bits = 1; 
    TEXT        c,d;
    INT         num_chars = 0; 
    INT         num_slash = 0; 
    TEXT        redeclared[MAX_FMT_CHARS];
    
       
    if ((clev != PAT_START_STMT) && (clev != PAT_MOD_STMT))
        { 
        sts.error (BAD_STMT_POSITION, "define format not legal in this scope"); 
        return; 
        }  

    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        redeclared[cntr] = 0;

    // Get the format characters 
    for( INT i = 0;  ; i++)
        { 
        if (i == 0) 
            tk = get_fmt_tok (NO);  // ignore blanks before format chars
        else
            tk = get_fmt_tok (YES); // blank terminates format chars

        if (tk == O_SLASH)
            {
            num_slash ++;
            continue;
            }

        else if (tk == L_EOL)
            break; 

        else if (tk == 0)   // whitespace -- terminates format character field
            break;

        else if (tk == L_IDENT)
            { 

            // cannot start with '*'

            if (curval.vals.id[0] == '*')
                {
                sts.error (BAD_FORMAT_PAT, "'*' must be preceded by a format character");
                return;
                } 

            if (++num_chars > MAX_FMT_CHARS)
                {
                sts.error (BAD_FORMAT_PAT, "no more than 4 format characters allowed");
                return;
                }

            // save the character away 

            if (i == MAX_FMT_CHARS)
                break;

            fmt_chs[i].fmt_ch = c = curval.vals.id[0];

//  allow reuse of format char in same format statement but warn
            for (INT j = 0; j < i; j++)
                {
                if ((d = fmt_chs[j].fmt_ch) && d  == c) 
                    { 
                    redeclared[i] = c;
                    redeclared[j] = 0;
                    }
                } 

             
            // if it is a hex description
            if(found(O_TIMES))
                {
                // only the first char can be hex
                if(i > 0)
                    {
                    sts.error(BAD_OPTION, "hex format valid on first character only");
                    return;
                    }
                 
                 no_pins = (COUNT)pat_get_int(32, 2, sts);
                 if(!sts.ok())
                    return;
                 fmt_chs[0].hex_data = no_pins;
                 fmt_chs[0].flags |= HEX_DATA;                                      
                 if (! found (O_COMMA))
                    break;
                 no_pins = (COUNT)pat_get_int(32, 2, sts);
                 if (!sts.ok())
                    return;
                 if (no_pins != fmt_chs[0].hex_data)
                    {
                    sts.error (BAD_FORMAT_PAT, "number of pins for A and B side must be equal");
                    return;
                    }
                 fmt_chs[0].flags |= HEX_DATA2;
                 
                 break;
                }  // end of hex 
                
            }   // tk == L_IDENT
          
    
        if (!found (O_SLASH))
            break;
        else
            num_slash ++;
        }        
    
    if (num_chars == 0)
        {
        sts.error (BAD_FORMAT_PAT, "at least one format character is required");
        return;
        } 

    if (num_slash > MAX_FMT_CHARS - 1)
        {
        sts.error (BAD_FORMAT_PAT, "no more than three slashes are allowed");
        return;
        }

    if (tk == L_EOL)
        return;

    tk = get_tok();

    if (tk != L_IDENT && tk != L_EOL)
        { 
        sts.error (BAD_FORMAT_PAT, 
                   "invalid token following format characters '%s'",
                    cur_lex_txt (tk));
        back_tok (tk);
        return;
        }

    back_tok (tk);
   
    if (num_slash > 1)  
        bits = 2; 

    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        {
        if (redeclared[cntr] != 0)
                    led_print (
"WARNING: multiply defined format character '%c' resolved as %2x in pattern %s\n",
         redeclared[cntr], cntr,  pat_buff->name());
        }


    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        if (fmt_chs[cntr].fmt_ch != 0)
            if (wcm_idx == 0xffff)
                wcm_idx = cntr;

    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        {
        if (fmt_chs[cntr].fmt_ch != 0)
            {
            if (bits == 2)
                fmt_chs[cntr].flags |= DATA_2BIT;
            fmt_chs[cntr].data = cntr;
            }
        } // end of getting format characters

    // define the format 
    BOOL side_a = NO; BOOL side_b = NO; 
    do  {
        
        if( found_id("drv_a") || found_id("drv"))
            {
            if(side_a)
                {
                sts.error(MULTIPLY_DEF,"A side of pin already programmed");
                return;
                }
             side_a = YES;
             fmt_val.pat_get_drive_fmt(fmt_val.fmt_a, FORMAT_A, sts);
             if(!sts.ok())
                return;
            }
        else if(found_id("cmp_a"))
            {
            if(side_a)
                {
                sts.error(MULTIPLY_DEF,"A side of pin already programmed");
                return;
                }
            side_a = YES;
            fmt_val.pat_get_compare_fmt(fmt_val.fmt_a, FORMAT_A, sts);
            if(!sts.ok())
                return;
            }
        else  if (found_id("drv_b"))
            {
            if(side_b)
                 {
                 sts.error(MULTIPLY_DEF,"B side of pin already programmed");
                 return;
                 }
             side_b = YES;
             fmt_val.pat_get_drive_fmt(fmt_val.fmt_b, FORMAT_B, sts);
             if(!sts.ok())
                 return;
             }
        else if ( found_id("cmp_b") || found_id("cmp"))
             {
              if(side_b)
                  {
                  sts.error(MULTIPLY_DEF,"B side of pin already programmed");
                  return;
                  }
              side_b = YES;
              fmt_val.pat_get_compare_fmt(fmt_val.fmt_b, FORMAT_B, sts);
              if(!sts.ok())
                  return;
              }

        else
            {                                                           
            sts.error (BAD_FORMAT_PAT, "invalid token '%s'", 
                       cur_lex_txt (get_tok()));
            return;
            }
    
        } 
    while ( found(K_AND) || found(O_COMMA) );
    
    // set default formats
    if(!side_a)  fmt_val.fmt_a = DR_DEFAULT_FMT;
    if(!side_b)  fmt_val.fmt_b = DR_DEFAULT_FMT;  

    tk = get_tok();
    if (tk != L_EOL)
        sts.error (BAD_FORMAT_PAT, "invalid token '%s'", 
                   cur_lex_txt (tk));
     back_tok (tk);

    } 

        

/*-h-   VOID PAT_FMT::use (VOID *&, STS &sts)
 *
 *      STS        &sts           - returned status 
 *
 *      Use method of PAT_FMT.
 *      Creates entries in the format table of a pattern
 *      for each format character declared in 'define dp format'
 *      statement; assignes the format to the entries.
*/
VOID PAT_FMT::use (VOID *&, STS &sts)
    {                          
    WORD        cntr;
    FMT_DECL   *fmt;
    TEXT        c, d;
    BOOL        redeclared[MAX_FMT_CHARS];  // redeclared in same statement

  //don't make any declarations unless all declarations can be safely made 
    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++) 
        { 
        redeclared[cntr] = NO;
        c = fmt_chs[cntr].fmt_ch;
        for (INT j = 0; j < cntr; j++)
                { 
                if ((d = fmt_chs[j].fmt_ch) && d  == c) 
                    redeclared[cntr] = YES;
                } 

        if ((c != 0) && !redeclared[cntr] && (!pc_info->declare_fmt_ok (c)))
            { 
            pc_info->declare_fmt (c, sts); // make sure we get on list of declaring stmts
            return; 
            }
        }  // for

    // for every format character in PAT_FMT::fmt_chs[] array 
    //     create the declaration in the format table for the pattern

    for(cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        {     
        c = fmt_chs[cntr].fmt_ch;

        if(c != 0)    // there is a format character
            {
            fmt = pc_info->declare_fmt (c, sts);
            if (!sts.ok() && redeclared[cntr])
                sts.clear();

            // assign data and format to the character
            // declared in the table
            // if character is redeclared in same statement, following
            // gets reassigned leaving old values in memory
            fmt->ch_data = fmt_chs[cntr];
            fmt->fmt_val = fmt_val;

            }  // end of if there is a format character
        } // end of format declaration

    }  // end of PAT_FMT::use()

/*-h-   VOID PAT_FMT::use_err (stmt, sts)
 *
 *      PAT_STMT    *stmt       - associated stmt, unused here
 *      STS         &sts        - returned status
 *
 *      Returns the error message from the last use() of this statement
 */

VOID PAT_FMT::use_err (PAT_STMT *, STS &sts)
{
    WORD        cntr;
    TEXT        c;

    for (cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        {
        c = fmt_chs[cntr].fmt_ch;
        if ((c != 0) && (!pc_info->declare_fmt_ok (c)))
            {
            sts.error (MULTIPLY_DEF, "format character %c is multiply defined", c);
            return;
            }
        }

    sts.clear();
}

/*-h- VOID  FMT_CH_DATA::print (STRM &strm , STS & sts)
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status; not used
 *
 *     Print method of PAT_FMT_CH_DATA class;
 *   
*/                                                           
VOID  FMT_CH_DATA::print (STRM &strm , STS &)
    {                    
    strm.printf("\tFormat '%c' -> ",fmt_ch);                                
    strm.printf("Data = %d  ", data);                                                                   
    strm.printf("Flags = %X  ",flags);                                                                                   
    if(flags & HEX_DATA)
        strm.printf(" HEX_DATA = %d", hex_data);
    strm.printf("\n");             
    }
/*-h- VOID  FMT_VAL::print (STRM &strm , STS & sts)
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status; not used
 *
 *     Print method of FMT_VAL class;
 *   
*/                                                           
VOID  FMT_VAL::print (STRM &strm , STS &)
    {                    
    strm.printf("fmt_a = [%X]  fmt_b = [%X] flags = [%X]", fmt_a, fmt_b, flags);
    }

    
/*-h- VOID   PAT_FMT::print (STRM &strm , STS & = sts)  
 *
 *     STRM    & strm  -  stream file for printing
 *     STS     & sts   -  returned status
 *
 *     Print method of PAT_FMT class;
 *     prints out formats defined in 'define dp format' statement.
*/                                                           
VOID PAT_FMT::print (STRM &strm, STS &sts)  
    {
    WORD       cntr;     
    TEXT       c;
    
    strm.printf (" Formats defined: \n");
    for(cntr = 0; cntr < MAX_FMT_CHARS; cntr++)
        if((c =fmt_chs[cntr].fmt_ch) != 0)    // there is a format character
            fmt_chs[cntr].print(strm, sts);

    strm.printf (" Format values: \n\t");        
    fmt_val.print(strm, sts);

    strm.printf ("\n");    
    } // end of print()

/*-h-   PRIVATE WORD pat_get_edges(STS &sts)
 * 
 *   STS &sts -  returned status
 *   
 *   pat_get_edges parses the list of edges to mask or enable
 *
 */ 
PRIVATE WORD pat_get_edges (STS &sts)
    {
 
    WORD    edge = 0;
    do  {
        if (found_id ("t1"))
            edge |= EDGE_1;
        else if (found_id ("t2"))   
            edge |= EDGE_2;
        else if (found_id ("t3"))   
            edge |= EDGE_3;
        else if (found_id ("t4"))   
            edge |= EDGE_4;
        else if (found_id ("t5"))
            edge |= EDGE_5;
        else if (found_id ("t6"))
            edge |= EDGE_6;
        else if (found_id ("t7"))   
            edge |= EDGE_7;
        else if (found_id ("t8"))   
            edge |= EDGE_8; 
        else 
            {
            sts.error (BAD_FORMAT_PAT,"invalid edge specification: %s", 
                                       cur_lex_txt(get_tok()));
            return (edge);
            }
        } while (found (O_COMMA));

    if (found_id ("masked"))
        edge &= EDGE_MSK;
    else if (found_id ("enabled"))
        edge = ~edge & EDGE_MSK;
    else   
        {
        sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"'masked' or 'enabled'"));            
        return(0);
        }
    return (edge);
    }


/*-h-  VOID FMT_VAL::pat_get_drive_fmt(WORD &drv, WORD side, STS &sts)
 * 
 *   WORD &drv  - returned value of a format
 *   WORD  side - which side of the pin the format is for [a or b]
 *   STS  &sts  - returned status
 *   
 *      pat_get_drive_fmt parses the driver format definition of 
 *         the 'define dp format...' statement
 */ 
VOID FMT_VAL::pat_get_drive_fmt(WORD &drv, WORD side, STS & sts)
    { 
    LEX_VAL tk;

    drv = TEACH_DEFAULT | DRIVER_ON;
    if (found_id ("off"))  drv = DR_DEFAULT_FMT;
    if (found_id("format"))
        {
        if (found_id ("off"))  drv = DR_DEFAULT_FMT;
        else if (found (K_TO))
            {
            if (found_id ("no_change"))        drv |= DR_NO_CHG;
            else if (found_id( "ami_change"))  drv |= DR_NO_CHGX;
            else if (found_id ("rz"))          drv |= DR_RZ;
            else if (found_id ("irz"))         drv |= DR_IRZ;
            else if (found_id ("ro"))          drv |= DR_RO;
            else if (found_id ("iro"))         drv |= DR_IRO;
            else if (found_id ("nrz"))         drv |= DR_NRZ;
            else if (found_id ("inrz"))        drv |= DR_INRZ;
            else if (found_id ("sbc"))         drv |= DR_SBC;
            else if (found_id ("isbc"))        drv |= DR_ISBC;
            else if (found_id ("manchester"))  drv |= DR_MNCH;
            else if (found_id ("imanchester")) drv |= DR_IMNCH;
            else if (found_id ("snrz"))        drv |= DR_SNRZ;
            else if (found_id ("isnrz"))       drv |= DR_ISNRZ;
            else if (found_id ("pwm"))         drv |= DR_PWM;
            else if (found_id ("ipwm"))        drv |= DR_IPWM;
            else
                {
                sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"drive format specifier") );            
                return;
                }
            }
        else
            {
            sts.error (BAD_FORMAT_PAT, "invalid token %s",
                                        cur_lex_txt (get_tok()));
            return; 
            }
        }
    if (found_id ("shd_enabled"))
        if (side == FORMAT_A) flags |= A_SHD_ENABLE_MASK;
        else                  flags |= B_SHD_ENABLE_MASK;

    if (found_id ("with"))
        {
        if ((found_id ("markers")) || (found_id ("marker")))
            {
            drv |= pat_get_edges(sts);
            if(!sts.ok())  return;
            }
        else 
            {
            sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"'marker' or 'markers'") );            
            return;
            }
        }
    else if ((found_id ("markers")) || (found_id ("marker")))
        {
        drv |= pat_get_edges(sts);
        if(!sts.ok())  return;
        }
    else drv |= DR_DEF_EDGE;

    if (found_id ("source"))
        {
        if (found_id ("pat"))
            {
            if (side == FORMAT_A) flags |= A_PAT_SOURCE_MASK;
            else                  flags |= B_PAT_SOURCE_MASK;
            }
        else if (found_id("z"))         drv |= DATA_Z;
        else if (found_id ("cpm"))      drv |= DATA_CPM;
        else if (found_id ("share") || found_id("share_d"))
            drv |= DATA_SHARE;
        else if (found_id ("apg"))      drv |= DATA_APG;
        else if (found_id ("lssd") || found_id ("shift"))
            drv |= DATA_LSSD;
        else if (found_id ("dpm"))      drv |= DATA_DPM;
        else if (found_id ("serial"))   drv |= DATA_SER;
        else    
            {
            sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"pattern source specifier") );            
            return;
            }
        }   
    else   
        {
        if (side == FORMAT_A) flags |= A_PAT_SOURCE_MASK;
        else                  flags |= B_PAT_SOURCE_MASK;
        }
           
    if (found_id ("teach"))   drv ^= TEACH;
    if (found_id ("learn"))   drv ^= LEARN;
    if (found_id ("tloop"))   drv ^= TLOOP; 

    tk = get_tok();

    switch (tk)
        {
        case L_EOL:
        case O_COMMA:
        case K_AND: 
            back_tok (tk);
            break;
        default: 
            sts.error (BAD_FORMAT_PAT, "invalid token '%s'", 
                       cur_lex_txt (tk));
            back_tok (tk);
        }
        
    }

/*-h-   VOID FMT_VAL::pat_get_compare_fmt(WORD &cmp, WORD side, STS &sts)
 * 
 *   WORD &cmp  - returned value of a format
 *   WORD  side - which side of the pin the format is for [a or b]
 *   STS  &sts  - returned status
 *   
 *      pat_get_compare_fmt parses the comparator format definition of 
 *         the 'define dp format...' statement
 *
 */ 
VOID FMT_VAL::pat_get_compare_fmt(WORD &cmp, WORD side, STS &sts)
    { 
    // TEXT token[MAX_LINE_SIZE];
    LEX_VAL tk;
                             
    cmp = TEACH_DEFAULT;        

    if (found_id ("masked"))
        cmp |= (CMP_MASKED | CMP_DEFAULT_FMT);

    if (found_id ("format"))
        {
        if (found_id ("masked"))
            cmp |= (CMP_MASKED | CMP_DEFAULT_FMT);
    
        if (found(K_TO))
            {
            if (found_id ("no_fail"))           cmp |= CM_NO_FAIL;
            else if (found (K_FLOAT))           cmp |= CM_FLOAT;
            else if (found_id ("logic"))        cmp |= CM_LOG;
            else if (found_id ("logic_float"))  cmp |= CM_LOG_FLT;
            else if (found_id ("hi"))           cmp |= CM_HI;
            else if (found_id ("lo"))           cmp |= CM_LO;
            else if (found_id ("data"))         cmp |= CM_DATA;
            else if (found_id ("idata"))        cmp |= CM_IDATA;
            else if (found_id ("data_ts"))      cmp |= CM_DATA_TS;
            else if (found_id ("idata_ts"))     cmp |= CM_IDATA_TS;
            else if (found_id ("ts_data"))      cmp |= CM_TS_DATA;
            else if (found_id ("ts_idata"))     cmp |= CM_TS_IDATA;
            else if (found_id ("data_trans"))   cmp |= CM_DATA_X;
            else if (found_id ("idata_trans"))  cmp |= CM_IDATA_X;
            else
                {
                sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"compare format specifier") );            
                return;
                }
            }
        }
       
    if (found_id ("shd_enabled"))
        if (side == FORMAT_A)    flags |= A_SHD_ENABLE_MASK;
        else                     flags |= B_SHD_ENABLE_MASK;

    if (found_id ("with"))
        {
        if ((found_id ("markers")) || (found_id ("marker")))
            {
            cmp |= pat_get_edges(sts);
            if(!sts.ok())    return;
            }
        else 
                {
                sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"'marker' or 'markers'" ));            
                return;
                }
        }
    else if ((found_id ("markers")) || (found_id ("marker")))
        {
        cmp |= pat_get_edges(sts);
        if(!sts.ok())        return;
        }
    else cmp |= CMP_DEF_EDGE;

    if (found_id ("source"))
        {
        if (found_id ("pat"))
            if (side == FORMAT_A) flags |= A_PAT_SOURCE_MASK;
            else                  flags |= B_PAT_SOURCE_MASK;
        else if (found_id("z"))       cmp |= DATA_Z;
        else if (found_id ("cpm"))    cmp |= DATA_CPM;
        else if (found_id ("share") || found_id("share_d")) cmp |= DATA_SHARE;
        else if (found_id ("apg"))    cmp |= DATA_APG;
        else if (found_id ("lssd") || found_id ("shift"))   cmp |= DATA_LSSD;
        else if (found_id ("dpm"))    cmp |= DATA_DPM;
        else if (found_id ("serial")) cmp |= DATA_SER;
        else                           
            {
            sts.error(MISSING_TOK,pat_error_2str (MISSING_TOK, cur_lex_txt(get_tok()),"pattern source specifier") );            
            return;
            }
        }   
    else   
        if (side == FORMAT_A) flags |= A_PAT_SOURCE_MASK;
        else                  flags |= B_PAT_SOURCE_MASK;
       
    if (found_id ("teach"))   cmp ^= TEACH;
    if (found_id ("learn"))   cmp ^= LEARN;
    if (found_id ("tloop"))   cmp ^= TLOOP;  

    tk = get_tok();

    switch (tk)
        {
        case L_EOL:
        case O_COMMA:
        case K_AND: 
            back_tok (tk);
            break;
        default: 
            sts.error (BAD_FORMAT_PAT, "invalid token '%s'", 
                       cur_lex_txt (tk));
            back_tok (tk);
        }

    }

/*-h- BOOL PAT_FMT::operator==(PAT_DATA &pdata)
 *
 *  PAT_DATA &pdata  - the object of PAT_DATA class
 *                     to compare with.
 *                   
 *  The == operator compares this PAT_FMT struncure
 *  and pdata structure of type PAT_DATA. First, it checks to see
 *  that pdata has DEF_FMT_STMT type, then that 
 *  pdata and current pat_fmt have the same value.  They 
 *  are defined to have the same value if there is no reason
 *  to change anything if one is substituted for another. In this
 *  case operator returns 'YES'. In other case it returns 'NO'.
 */
BOOL PAT_FMT::operator==(PAT_DATA &pdata) 
    {
    WORD i;
    PAT_FMT *pd = (PAT_FMT *) &pdata;

    //check the type of pdata
    if(pdata.stype() != DEF_FMT_STMT)
        return(NO);

    //check format data
    for(i = 0; i < MAX_FMT_CHARS; i++)
        if(!(fmt_chs[i] == pd->fmt_chs[i]))
            return(NO);
    
    //check format values
    if(!(fmt_val == pd->fmt_val))
        return(NO);

    return(YES);
    }

