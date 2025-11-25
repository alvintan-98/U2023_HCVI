/* 
 *  Token.c     -   Generic tokenizing package 
 *
 *  Revision History:
 *  
 *  96-03-25    shm     Fixed cygnus 95q4 compiler on solaris 2.4  warning,  
 *                      search for "95q4 warning" comment.
 *  09-16-94    jfs     Added SUN_specific, GNUC++94Q1-specific junk to tok_search 
 *                        to avoid a Compiler string initialization bug.
 *  09-09-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *  01-31-90    ajb     changed <ltx_std.h> to "include/ltx_std.h"
 *  08-02-88    Dale    Modified tok_str to handle +- for INTEGER and . for REAL.
 */

/*#module token*/

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "include/token.h"
#include "include/ch_sets.h"

/*-h-   COUNT  tok_str (line, def, val) 
 * 
 *      TOK_LINE    *line        - line to tokenize 
 *      TOK_DEF     *def         - token definition information 
 *      TOK_VAL     *val         - returned token 
 * 
 *      Tok_str tokenizes the line starting at line.pos.  It returns
 *      the next token to be encountered.  Delimiters are returned 
 *      as seperate tokens, white space is ignored.  Quoted strings 
 *      are returned including their quote characters.  Unterminated
 *      quoted strings are returned without an error.
 * 
 *      The type of token encountered is returned as the value of 
 *      the function
 */ 
 


COUNT tok_str 
    (
    TOK_LINE *line, 
    TOK_DEF *def, 
    TOK_VAL *val 
    )
    {
    FAST COUNT  typ; 
    FAST TEXT   *c;
    TEXT        *v;
    const char *comm; 
    TEXT        *sc;
    BOOL        done; 
    BOOL        delims; 
    BOOL        white_space;

    /*init val*/
    memset(val, 0, sizeof(TOK_VAL));
 
    typ = TOK_EOL; 
    c = line->pos; 
    v = val->str; 
    done = NO;
 
    while (*c && !done) 
        { 
        if (def->comment && *(def->comment) && (typ != TOK_QSTRING))
            { 
            for (comm = def->comment, sc = c; (*comm && (*comm == *sc)); comm++, sc++) 
                ; 
            if (!*comm) 
                break;
            }

        delims = in_chset (*c, def->delims); 
        white_space = in_chset (*c, def->white_space);

        switch (typ) 
            { 

            case TOK_ID: 
                if (delims || white_space) 
                    done = YES;
                else
                    *v++ = *c++; 
                break; 
            
            case TOK_INT: 
                if (*c == '.' && *(c+1) != '.') 
                    { 
                    typ = TOK_REAL; 
                    *v++ = *c++; 
                    } 
                else if (delims || white_space) 
                    done = YES; 
                else if (!isdigit(*c)) 
                    { 
                    typ = TOK_ID; 
                    *v++ = *c++; 
                    } 
                else 
                    *v++ = *c++; 
                break; 
 
            case TOK_REAL: 
                if (delims || white_space) 
                    done = YES; 
                else 
                    {
                    if (!isdigit(*c)) 
                        typ = TOK_ID;
                    *v++ = *c++; 
                    } 
                break; 
 
            case TOK_QSTRING: 
                if (*c == val->str[0])  
				{
                    if (*(c+1) == val->str[0])
                        *v++ = *c++;
                    else
                        done = YES;
				}
                *v++ = *c++; 
                break;
 
            default: 
                if (white_space) 
                    c++; 
                else 
                    {
                    if (delims) 
                        { 
                        done = YES; 
                        typ = TOK_DELIM;
                        } 

                    else if (isdigit (*c) || (*c == '-') || (*c == '+')) 
                        typ = TOK_INT; 

                    else if (*c == '.') 
                        typ = TOK_REAL; 

                    else if (in_chset(*c, def->quote_chars)) 
                        typ = TOK_QSTRING; 

                    else 
                        typ = TOK_ID;

                    *v++ = *c++;
                    } 
                break;        
            } 
        }
            
    *v              = '\0'; 
    val->typ        = typ;
    line->last_pos  = line->pos;
    line->pos       = c;
 
    if (typ == TOK_INT) 
        val->vals.intval = atoi (val->str); 
    else if (typ == TOK_REAL) 
        val->vals.realval = atof (val->str); 
 
    return (typ);
    }


/*-h-   VOID tok_set_line (line, tok_line) 
 * 
 *      TEXT        *line           - line to set up 
 *      TOK_LINE    *tok_line       - structure to initialize
 * 
 *      Tok_set_line sets up the tok_line structure for the 
 *      indicated line.  
 */ 
 


VOID tok_set_line 
    (
    const char *line, 
    TOK_LINE *tok_line 
    )
    {
    /*init tok_line to zero in case it is not initialized*/
    if (line && tok_line)
        {
        memset(tok_line, 0, sizeof(TOK_LINE));
        strcpy (tok_line->str, line); 
        tok_line->pos = tok_line->last_pos = tok_line->str;
        }
    } 
