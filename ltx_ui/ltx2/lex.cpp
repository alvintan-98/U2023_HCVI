/*  lex.cxx 
 *  Lexical Analysis for LTX2
 *  Copyright (c) 1983-1991 by LTX Corporation
 *
 *  REVISION HISTORY: (Most Recent First)
 *
 *  02-04-23	duan	Added functions get_tok_extm/found_mul_id for Open Platform
 *  00-07-31    stp     SPR LTXun03911 modified get_id() 
 *  97-08-06    alam    Added macro_component/end_macro_component in the keytab
 *  96-10-22    bobg    SPR 8938: Added lex_txt(tok, str) which contains common
 *                      parts of old lex_txt(tok) and cur_lex_txt(tok).  In new
 *                      lex_txt(tok, str): Check if d_find_name() returns NULL.
 *  96-10-01    tomb    Commented out the unused variable "b_tok_val".
 *  96-02-14    Ken     Added specific search for O_ROUND which isn't in optab
 *  03-03-94    jhp     added cur_line_txt() that will return the line 
 *                      currently being parsed.
 *  08-04-94    Ken     Fixed Sun Compiler incredible garbage bug in scntab()
 *  08-03-94    Ken     Fixed Sun alignment problems with "curval.vals.id = id_space[0];"
 *  07-21-93    jhp     Added support for statements that use multiple lines
 *  04-Jun-92    Ken	 Added '_' as legal ident 1st character
 *  18-May-90    JHP     Added '?' operator for conformant array declarations
 *  12-Dec-89    ALEX    Added new Keyword K_UNLOAD "unload", changed routine
 *                       "d_print_tok()", and <ltx_std.h> to "...".
 *  17-Mar-89    DAW     Added K_EXECUTE for vms20 syntax support.
 *  04-mar-89    NDG     add PRIVATE to the keytab
 *  24-JUL-88    DAW     Added K_DUMP to keytab.
 *  25-JUN-88    JTM     Eliminated (. and .) for [] operators from optab
 *  24-JUN-88    JTM     Fixed bug in LEX for unknown characters being ignored
 *  07-JUN-88    JTM     Added keywords for all storage class block declarations
 *  13-may-88    NDG     Add ROUND to the keytab
 *  19-APR-88    NDG     add SHORT integer  to the keytab
 */


#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <setjmp.h>
#include <math.h>
#include <ctype.h>
#include <errno.h>

#include "mtplib/ev_type.h"                   
#include "include/lex.h"                   
#include "include/mathfct.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/dseg.h"
#include "include/ltx2_error.h"
#include "include/units.h"
#include "include/panic.h"
#include "include/statement.h"      
#include "include/io_subs.h"
#include "include/ltx2_debug.h"
#include "include/max_line_size.h" 
#include "include/cmanag.h"
#include "include/list.hxx"

PRIVATE FILE *in_stream = NULL;     // These two are never changed.  They
PRIVATE FILE *list_stream = NULL;   // could be used for debugging or removed.

/*************************************************************
 * This is the table of keywords.  This means that they
 * are matched unconditionally.
 *************************************************************/
PRIVATE DEF_TAB keytab[] = {
    {"\02at", K_AT},
    {"\02by", K_BY},
    {"\02do", K_DO},
    {"\02if", K_IF},
    {"\02in", K_IN},
    {"\02is", K_IS},
    {"\02of", K_OF},
    {"\02or", K_OR},
    {"\02to", K_TO},
    {"\03and", K_AND},
    {"\03are", K_ARE},
    {"\03end", K_END},
    {"\03for", K_FOR},
    {"\03get", K_GET},
    {"\03map", K_MAP},
    {"\03mod", K_MOD},
    {"\03not", K_NOT},
    {"\03out", K_OUT},
    {"\03set", K_SET},
    {"\03use", K_USE},
    {"\03xor", K_XOR},
    {"\04body", K_BODY},
    {"\04dump", K_DUMP},
    {"\04else", K_ELSE},
    {"\04exor", K_EXOR},
    {"\04gate", K_GATE},
    {"\04goto", K_GOTO},
    {"\04gpib", K_GPIB},
    {"\04halt", K_HALT},
    {"\04list", K_LIST},
    {"\04load", K_LOAD},
    {"\04lock", K_LOCK},
    {"\04mask", K_MASK},
    {"\04mode", K_MODE},
    {"\04move", K_MOVE},
    {"\04next", K_NEXT},
    {"\04null", K_NULL},
    {"\04open", K_OPEN},
    {"\04poll", K_POLL},
    {"\04read", K_READ},
    {"\04send", K_SEND},
    {"\04step", K_STEP},
    {"\04stop", K_STOP},
    {"\04talk", K_TALK},
    {"\04test", K_TEST},
    {"\04then", K_THEN},
    {"\04true", K_TRUE},
    {"\04wait", K_WAIT},
    {"\04word", K_WORD},
    {"\05abort", K_ABORT},
    {"\05array", K_ARRAY},
    {"\05begin", K_BEGIN},
    {"\05break", K_BREAK},
    {"\05clear", K_CLEAR},
    {"\05clock", K_CLOCK},
    {"\05close", K_CLOSE}, 
    {"\05const", K_CONST},
    {"\05endif", K_END_IF},
    {"\05false", K_FALSE},
    {"\05float", K_FLOAT},
    {"\05group", K_GROUP},
    {"\05local", K_LOCAL},
    {"\05lword", K_UNSIGNED},
    {"\05pulse", K_PULSE},
    {"\05queue", K_QUEUE}, 
    {"\05reset", K_RESET}, 
    {"\05round", O_ROUND},
    {"\05short", K_SHORT},             /* short integer */
    {"\05start", K_START},
    {"\05store", K_STORE}, 
    {"\05uflow", K_UFLOW},
    {"\05while", K_WHILE},
    {"\05write", K_WRITE},
    {"\06define", K_DEFINE},
    {"\06double", K_DOUBLE},
    {"\06downto", K_DOWNTO},
    {"\06elseif", K_ELSEIF},
    {"\06enable", K_ENABLE},
    {"\06end_if", K_END_IF},
    {"\06endfor", K_END_FOR},
    {"\06global", K_GLOBAL},
    {"\06in_out", K_IN_OUT},
    {"\06listen", K_LISTEN},
    {"\06module", K_MODULE},
    {"\06return", K_RETURN},
    {"\06static", K_STATIC},
    {"\06string", K_STRING},
    {"\06unload", K_UNLOAD},
    {"\06unmask", K_UNMASK},
    {"\06vp_acc", K_VP_ACC},
    {"\07boolean", K_BOOLEAN},
    {"\07cadence", K_CADENCE},
    {"\07connect", K_CONNECT},
    {"\07disable", K_DISABLE},
    {"\07discard", K_DISCARD},
    {"\07else_if", K_ELSEIF},
    {"\07end_for", K_END_FOR},
    {"\07endbody", K_END_BODY},
    {"\07endenum", K_END_ENUM},
    {"\07endmode", K_END_MODE},
    {"\07endtest", K_END_TEST},
    {"\07execute", K_EXECUTE},
    {"\07integer", K_INTEGER},
    {"\07measure", K_MEASURE},
    {"\07pattern", K_PATTERN},
    {"\07prepare", K_PREPARE},
    {"\07private", K_PRIVATE},
    {"\07upgrade", K_UPGRADE},
    {"\10end_body", K_END_BODY},  
    {"\10end_enum", K_END_ENUM},
    {"\10end_mode", K_END_MODE},
    {"\10end_test", K_END_TEST},
    {"\10endconst", K_END_CONST},
    {"\10endlocal", K_END_LOCAL},
    {"\10endwhile", K_END_WHILE},
    {"\10function", K_FUNCTION},
    {"\10generate", K_GENERATE},
    {"\10prescale", K_PRESCALE},
    {"\10unshared", K_UNSHARED},
    {"\10unsigned", K_UNSIGNED},
    {"\11downgrade", K_DOWNGRADE},  
    {"\11end_const", K_END_CONST},
    {"\11end_local", K_END_LOCAL},
    {"\11end_while", K_END_WHILE},
    {"\11endglobal", K_END_GLOBAL},
    {"\11endstatic", K_END_STATIC},
    {"\11interrupt", K_INTERRUPT},
    {"\11procedure", K_PROCEDURE},
    {"\12disconnect", K_DISCONNECT},
    {"\12end_global", K_END_GLOBAL},
    {"\12end_static", K_END_STATIC},
    {"\12endprivate", K_END_PRIVATE},
    {"\12initialize", K_INITIALIZE}, 
    {"\12queue_safe", K_QUEUE_SAFE}, 
    {"\13end_private", K_END_PRIVATE},
    {"\13endtimeline", K_END_TIMELINE},
    {"\14end_timeline", K_END_TIMELINE},
    {"\17macro_component", K_MACRO_BEGIN},
    {"\22define_pm_timeline", K_DEFINE_PM_TIMELINE},
    {"\23end_macro_component", K_MACRO_END},
    };
#define NKEYS (sizeof (keytab) / sizeof (DEF_TAB))


PRIVATE DEF_TAB optab[] = {
    {"\01!", O_EXCL_POINT},
    {"\01%", O_PERCENT},
    {"\01&", O_AND},    
    {"\01'", O_SQUOTE},
    {"\01(", O_LPAREN},
    {"\01)", O_RPAREN},
    {"\01*", O_TIMES},
    {"\01+", O_PLUS},
    {"\01,", O_COMMA},
    {"\01-", O_MINUS},
    {"\01.", O_DOT},
    {"\01/", O_SLASH},
    {"\01:", O_COLON},
    {"\01;", O_SEMI},
    {"\01<", O_LESS},
    {"\01=", O_GETS},
    {"\01>", O_GREAT},
    {"\01?", O_QUESTION},
    {"\01@", O_PTRTO},
    {"\01[", O_LBRACK},
    {"\01]", O_RBRACK},
    {"\01^", O_UP_HOINK},
    {"\01{", O_LCURLY_BRACE},
    {"\01|", O_BAR},
    {"\01}", O_RCURLY_BRACE},
    {"\01~", O_TILDE},
    {"\02--", O_ADA_COMM},
    {"\02->", O_RDASH_ARROW},
    {"\02..", O_DOTDOT},
    {"\02:>", O_COLON_LESS},
    {"\02<-", O_LDASH_ARROW},
    {"\02<:", O_LESS_COLON}, 
    {"\02<<", O_LESS_LESS},
    {"\02<=", O_LESSEQ},
    {"\02<>", O_NOTEQ},
    {"\02==", O_EQUAL},
    {"\02>=", O_GREATEQ},
    {"\02>>", O_GREAT_GREAT}, 
    };

#define NOPS (sizeof (optab) / sizeof (DEF_TAB))

PRIVATE DEF_TAB special_id_tab[] = {
    {"\03pin", I_PIN},
    {"\04args", I_ARGS},
    // BOBG: Uncomment to add enums: {"\04enum", I_ENUM},
    {"\05class", I_CLASS},
    {"\06object", I_OBJECT},
    {"\06phases", I_PHASES},
    {"\06struct", I_STRUCT},
    {"\07display", I_DISPLAY},
    {"\07endargs", I_END_ARGS},
    {"\07foreach", I_FOR_EACH},
    {"\07runtime", I_RUNTIME},
    {"\10allocate", I_ALLOCATE},
    {"\10end_args", I_END_ARGS},
    {"\10endclass", I_END_CLASS},
    {"\10for_each", I_FOR_EACH},
    {"\10pingroup", I_PIN_GROUP},
    {"\11end_class", I_END_CLASS},
    {"\11endstruct", I_END_STRUCT},
    {"\11multisite", I_MULTISITE},
    {"\11pin_group", I_PIN_GROUP},
    {"\12deallocate", I_DEALLOCATE},
    {"\12end_struct", I_END_STRUCT},
    {"\12testmethod", I_TEST_METHOD},
    {"\13test_method", I_TEST_METHOD},
    };

#define NSPECIAL_IDS (sizeof (special_id_tab) / sizeof (DEF_TAB))

PRIVATE DEF_TAB object_tab[] = {
    {"\03bin", EV_BIN},
    {"\03log", EV_LOG},
    {"\04axis", EV_AXIS},
    {"\04plot", EV_PLOT},
    {"\04spec", EV_SPEC},
    {"\05etest", EV_ETEST},
    {"\05param", EV_PARAM},
    {"\06levels", EV_LEVELS},
    {"\06search", EV_SEARCH},
    {"\06thread", EV_THREAD},
    {"\07pattern", EV_TI_PATTERN},
    {"\07runtime", EV_RUNTIME},
    {"\11microflow", EV_MICRO_FLOW},
    {"\13calibration", EV_CALIBRATION},
    {"\14memorybitmap", EV_MEMORY_BITMAP},
    {"\15memory_bitmap", EV_MEMORY_BITMAP},
    };

#define NOBJECTS (sizeof (object_tab) / sizeof (DEF_TAB))

EXPORT COUNT lno = {0};

/* Valid range of bases 
 */ 
#define MAX_BASE    36 
#define MIN_BASE    2 

TEXT token_error_string[MAX_LINE_SIZE];

/*
 *  The list of lines that make up the current input statement.  Since lines
 *  can be continued (with the use of the + character in the first character
 *  of the line) multiple lines can make up a single statement.  Lines that
 *  are not continued still use the old interface (set_line()), while lines
 *  that are continued are placed into this list (by the caller).  
 *
 *  A continuation line is always code, you can't continue a comment.  The
 *  list makes it easy to implement this (// is still a comment to the end
 *  of the current line
 */

// list of lines that make up the current statement
EXPORT TEXTP_LIST  lex_lines;       

// current line
PRIVATE TEXT *line;
PRIVATE INT cur_line;  // index into lex_lines

// current position in the current line
PRIVATE INT char_pos;      
PRIVATE INT eol_cnt;  // number of times we've read eol

// buffer used for set_line()
PRIVATE TEXT internal_line[MAX_LINE_SIZE+1] = {0};


/* Space for strings to be stored so that pointers 
 * can be returned without allocating space for each 
 * one. 
 */ 
 
#define MAX_ST 5
PRIVATE TEXT storage[MAX_ST][MAX_LINE_SIZE + 1];
PRIVATE COUNT cst = 0;


/*  a push back area for tokens
 */
PRIVATE LEX_VAL b_tok_tok = {0};
PRIVATE TEXT id_space[2] [MAX_TC_NAME_LEN+1];
PRIVATE COUNT idc = 0;

EXPORT EXTM_TOK_BACK extm_tok;

PRIVATE const char *lex_txt (LEX_VAL tok, TEXT *str);


/*-h-  TEXT lex_get_char ()
 *
 *      Get a char (possibly put back)
 */
inline TEXT lex_get_char()
    {
    TEXT c;

    c = line[char_pos++];
    if (!c)
        {
        cur_line++;
        if (cur_line >= lex_lines.len())
            {
            cur_line--;
            c = '\n';
            char_pos--;
            eol_cnt++;
            }
        else
            {
            line = lex_lines[cur_line];
            char_pos = 1;
            c = ' ';  /* make the line break look like a space */
            }
        }
    return (c);        
    }     

/*-h-  TEXT get_char ()
 *
 *      Get a char (possibly put back) (interface to world outside of lex)
 */
TEXT get_char()
    {
    return (lex_get_char());
    }


/*-h-  BOOL next_token_is_single_dot()
 *
 *      Looks ahead and returns YES if next token is O_DOT.  Does this 
 *      by first checking the token queue for a O_DOT (if queue is non-empty).  
 *      If queue is empty, checks that next non-whitespace char on line is '.' 
 *      and that following char is not '.'.  This function supports 
 *      parsing "struct.field".  For correct parsing of non-dotted
 *      identifiers, we cannot handle "struct.field" by using get_tok() 
 *      to look for O_DOT followed by back_tok() (if no O_DOT is there).
 *      This is because we sometimes have to do a back_tok() on a non-dotted 
 *      identifier.  If we have already done a back_tok() after an O_DOT check,
 *      then we need two back_tok()'s, which is not supported.
 */
BOOL next_token_is_single_dot()
    {
    TEXT c;

    if (b_tok_tok)
        return (b_tok_tok == O_DOT);

    INT n = char_pos;
    do {
       c = line[n++];
    } while (c != '\n' && isspace(c) && c != '.' && c != '\0');

    return (c == '.' && line[n] != '.');
    }


/*-h-  BOOL next_char_is_letter()
 *
 *      Looks ahead and returns YES if next char is a letter.  Currently, only
 *      used in get_env_float_modifier() where it handles "%FS".
 *
 *      IMPORTANT: Must only be used after a get_tok() and before a back_tok()
 *                 since code assumes that b_tok_bok == 0.  This is because a
 *                 get_tok() and back_tok() only care about tokens; they don't
 *                 keep track of whether there is empty space between tokens.
 * 
 */
BOOL next_char_is_letter()
    {
    if (b_tok_tok != 0)
        panic("INTERNAL ERROR: Improper use of next_char_is_letter()\n");

    return isalpha(line[char_pos]);
    }


/*-h-  BOOL next_token_is_identifier(TEXT *str)
 *
 *      Looks ahead on line and returns YES if next token is the identifier str. 
 *      Useful in situations that would otherwise lead to two back_tok() calls.
 *      Currently used by next_tokens_are_identifiers().
 */
BOOL next_token_is_identifier(const char *str)
    {
    TEXT c, id[MAX_TC_NAME_LEN + 1];

    INT n = char_pos;
    do {
       c = id[0] = line[n++];
    } while (c != '\n' && isspace(c) && !isalpha(c) && c != '\0');

    if (!isalpha(id[0]))
        return NO;

    INT i = 1;
    do {
       c = id[i++] = line[n++];
    } while (isalnum(c) && i < MAX_TC_NAME_LEN && c != '\n' && c != '\0');

    if (!isalnum(c))
        id[--i] = '\0';
    else
        id[i] = '\0';

    return (strcasecmp(id, str) == 0);
    }


/*-h-  BOOL next_tokens_are_identifiers(TEXT *str)
 *
 *     Looks ahead on line and returns YES if the next identifiers are those
 *     in str.  str must be a string of identifiers each separated by a space,
 *     and there must be no space before the first id or after the last id.  
 *     For example, in test_statements() in "teststmts.c", there is the 
 *     call:  next_tokens_are_identifiers("stored state ids").
 */
BOOL next_tokens_are_identifiers(TEXT *str)
    {
    TEXT *p, *q;
    TEXT str1[MAX_STR_LEN + 1];

    INT orig_char_pos = char_pos;
    strcpy(str1, str);
    p = str1;
    for (;;)
        {
        q = strchr(p, ' ');  
        if (q)
            *q = '\0';
        if (!next_token_is_identifier(p))
            {
            char_pos = orig_char_pos;
            return NO;
            }
        if (!q)
            break;
        char_pos += q + 1 - p;
        p = q + 1;
        }

    char_pos = orig_char_pos;
    return YES;
    }


/*-h-   VOID back_char ()
 *
 *      Put back an input char 
 */
VOID back_char()
    {
    if ((char_pos <= 0) || ((cur_line > 0) && (char_pos == 1)))
        {
        if (cur_line == 0)
             panic ("push back too many characters in lex");
        else
            {
            cur_line--;
            line = lex_lines[cur_line];
            char_pos = strlen (line);
            }
        }
    else
        {
        if (eol_cnt)
            eol_cnt--;
        else
            char_pos--;
        }
    }

/*-h-   VOID back_tok (tt)
 *
 *      LEX_VAL     tt       - token to put back
 *
 *      Put back a token
 */
VOID back_tok(LEX_VAL tt)
    {
    if (b_tok_tok)              /* should be 0 or pushing back too much */
        panic("token pushback overflow");
    if (L_IDENT <= (b_tok_tok = tt))
        {/* ! note order sensitivity in ltx2.h */
        }
    else
        {
        // b_tok_val.pos = curval.pos;
        }
    }       

/*-h-   TEXT *get_line ()
 *
 *      get_line initializes another line from the input file for input
 *      by the parser.  It returns no when end of file is encountered
 */   
TEXT *get_line ()
    {
    INT   c;
    TEXT  *l;

    l = line = internal_line;
    while (((c = getc(in_stream)) != EOF) && (c != '\n')) 
        *l++ = (TEXT) c;
    while (*l) 
        *l++ = '\0';

    lno++;
    char_pos = 0;

    // Make sure token queue is cleared out
    b_tok_tok = 0; 

    if (debug_token)
        printf ("line %3d:  %s\n", lno, line);
    
    if (listing) 
        fprintf (list_stream, "%5d  %s\n", lno, line); 

    if (l == line && c == EOF) 
        return (NO);
    else 
        return (line);
    }


/*-h-   TEXT *cur_line_txt()
 *
 *      Returns a pointer to the text of the current line being parsed.
 *      This can be used in debug messages to print out the contents of the
 *      current line.
 */

TEXT *cur_line_txt()
{
    return (line);
}

/*-h-  VOID set_line (ln) 
 * 
 *      const char    *ln     - next line to serve as input 
 * 
 *      Sets up ln as the input for the parser 
 */ 
VOID set_line (const char *ln)
    { 
    TEXT *l;

    lex_lines.clear();
    cur_line = 0;

    l = line = internal_line;
    while ((*l++ = *ln++))
        ;
    while (*l) 
        *l++ = '\0';
    char_pos = 0; 
    eol_cnt = 0;
    b_tok_tok = 0;
 
    }

/*-h-   VOID use_lex_lines ()
 *
 *      Sets up the tokenizer to use the lines specified in our global line
 *      list lex_lines.  A global is used so that the list does not have to 
 *      be created for each parse.
 */
VOID use_lex_lines ()
    {
    eol_cnt = 0;
    char_pos = 0;
    b_tok_tok = 0;
    line = lex_lines[0];
    cur_line = 0;
    }

/*-h-  TEXT get_char_nsp ()
 *
 *      Get a non-whitespace char (possibly put back)
 */
TEXT get_char_nsp()
    {
    TEXT c;

    c = lex_get_char();
    while ((c != '\n') && isspace (c))
        c = lex_get_char();

/*
    curval.pos.line = cur_line;
    curval.pos.ch_pos = char_pos;
*/
    curval.pos = (cur_line << 10) | char_pos;
    return (c);        
    }     

/*-h-  COUNT  skip_char_nsp (TEXT* tline, WORD n)
 *
 *      Get a non-whitespace char (possibly put back)
 */
COUNT skip_char_nsp(TEXT* tline, WORD n)
    {
    COUNT c_cntr;
    WORD cntr;
    TEXT c;

    if (!(c = tline[0])) 
        return(0);

    c_cntr = 0;

    for (cntr = n; cntr ; cntr--)
        {
        c = tline[c_cntr++];
        while (c != '\n' && isspace(c))
            if (!(c = tline[c_cntr++])) 
                return(0);
        }
    return(c_cntr);        
    }     

/*-h-  VOID del_char_nsp (TEXT *tline, COUNT pos, WORD n)
 *
 *      DELETE n non_space chararcters starting at tline[pos]
 */
VOID del_char_nsp(TEXT *tline, COUNT pos, WORD    n)
    {
    COUNT   start;
    COUNT   end;
    WORD cntr;
    TEXT c;

    if (!(c = tline[pos])) 
        return;
    end = start = pos;

    for (cntr = n; cntr ; cntr--)
        {
        c = tline[end++];
        while (c != '\n' && isspace(c))
            if (!(c = tline[end++])) 
                return;
        }

    while (tline[end])
        tline[start++] = tline[end++];    /* shift the tline left */

    while (start < end)
        tline[start++] = '\0';
    }     


/*-h-   COUNT get_ch_pos () 
 * 
 *      Get_ch_pos returns the current character position in 
 *      the line 
 */ 
COUNT get_ch_pos () 
    { 
    return (char_pos); 
    }


/*-h-   LEX_VAL get_id (c)
 *
 *      TEXT    c        - first character of the identifier or key word
 *
 *      Accumulate an identifier,  Returns the type of the token (id or
 *      the specific keyword).  
 */
LEX_VAL get_id(TEXT c)
    {
    INT        i;
    LEX_VAL    tok;

    curval.vals.id[0] = c;
    for (i = 1; isalnum(c = lex_get_char()) || c == '_' || c == '$'; )
        {
        if (i < MAX_TC_NAME_LEN)
            curval.vals.id[i++] = c;
        }
    back_char();
    curval.vals.id[i] = '\0';

    if ((tok = key_tok (curval.vals.id)))
        { 
        if (tok == K_TRUE || tok == K_FALSE) 
            { 
            curval.vals.val = (tok == K_TRUE) ? 1 : 0; 
            tok = L_BCON; 
            } 
        return (tok);
        }
    else
        {
        while (i <= MAX_TC_NAME_LEN)
            curval.vals.id[i++] = '\0';
        return (L_IDENT);
        }
    }


/*-h-   LEX_VAL get_num (c)
 *
 *      TEXT       c       - first character of the number
 *
 *      Gathers up a number and returns its value in curval.  
 *      Scales number properly for any following unit specifier.
 *      Returns either L_ICON or L_FCON 
 *
 *    NOTE 
 *        25-JUN-88    JTM     fix for U_NONE code returned from
 *                             get_unit not to call unit_scale
 *                             this is to detect problems
 *                             with 1.0 scale factors better
 */
LEX_VAL get_num(TEXT c)
    {
    TEXT            tnum[MAX_NUM_LEN+1];
    INT             i;
    LEX_VAL         typ;
    COUNT           base;
    DOUBLE          scale;
    BOOL            error;
    TEXT            nc;
    BOOL            overflow ;
    BOOL            scaled_number;
    COUNT           scale_tok;

    typ = L_ICON;
    base = 10;

    error = NO;
    overflow = NO;

    nc = get_char(); 
    if (c == '0' && (nc == 'x' || nc == 'X'))
        {
        base = 16;
        c = get_char(); 
        for (i = 0; isxdigit(c) || c == '_'; c = get_char())
            if (i < MAX_NUM_LEN && c != '_')  
                tnum[i++] = c;
        }
    else
        {
        back_char();
        for (i = 0; isdigit(c) || c == '_'; c = get_char())
            if (i < MAX_NUM_LEN && c != '_')  
                tnum[i++] = c;
        }

    nc = get_char();
    back_char();

    if (c == '#') 
        {
        tnum[i] = '\0';
        base = atoi (tnum); 
        if ((base > MAX_BASE) || (base < MIN_BASE)) 
            p_error (NASTY_BASE, tnum);

        for (c = get_char(), i = 0; 
                (base > 10 ? isalnum(c) : isdigit(c)) || c == '_';
                     c = get_char())
            if (i < MAX_NUM_LEN && c != '_')  
                tnum[i++] = c; 

        nc = get_char();
        back_char();

        if ((c == '.') && (nc != '.')) 
            p_error (REAL_BASE); 

        if (i == 0)
            {
            tnum[0] = c; tnum[1] = '\0';
            p_error (MISSING_TOK, tnum, "number");
            }
        }
    else if ((c == '.') && (nc != '.'))
        {
        typ = L_FCON;
        do  
            {
            if (i < MAX_NUM_LEN && c != '_') tnum[i++] = c;
            c = get_char ();
            } while (isdigit(c) || c == '_');

        if ((isupper(c) ? tolower (c) : c) == 'e')
            {
            if (i < MAX_NUM_LEN) tnum[i++] = c;
            c = get_char();

            if (c == '+' || c == '-')              
                {
                if (i < MAX_NUM_LEN) tnum[i++] = c;
                c = get_char();
                }

            if (!isdigit (c) && c != '_')
                {
                tnum[0] = c;
                tnum[1] = '\0';
                p_error (MISSING_TOK, tnum, "exponent");
                }

            do
                {
                if (i < MAX_NUM_LEN && c != '_') tnum[i++] = c;
                c = get_char ();
                } while (isdigit(c) || c == '_');
            }
        }

    back_char();
    tnum[i] = '\0';
    scale = 1.0;

    if ((scaled_number = ( (scale_tok = get_unit()) != U_NONE ))) {
          scale = unit_scale (scale_tok); 
     }
                         
/*  11-05-91    jfs     Altered from using strtod with its error handling
 *                      to the BSD4.3 equivalent, requiring errno to discover
 *                      errors.
 */
    if (typ == L_FCON)  
        {
        errno = 0;
        curval.vals.dn = atof (tnum);
        if (errno)
            p_error (BAD_NUMBER, tnum);
        else    
            curval.vals.dn *= scale;
        }
    else     
        {
        curval.vals.val = strint_sts (tnum, base, &error, &overflow); 
        if (overflow)
            p_error (UNSIGNED_GT_MAX_INT, tnum);
        else if (error)
            p_error (BAD_NUMBER, tnum);
        }
                
    if (typ == L_ICON && scaled_number)
        {
        typ = L_FCON;
        curval.vals.dn = ((DOUBLE) curval.vals.val) * scale;
        }

    return (typ);
    }

/*-h-   UNIT_VAL get_unit ()
 *
 *      Looks to see if the next token is a unit specifier. If so, it 
 *      returns the unit id value, otherwise it puts back the token
 *      and returns the special value U_NONE.
 */
UNIT_VAL get_unit ()
    {
    COUNT           old_pos;
    INT             i;
    TEXT            buff[MAX_TC_NAME_LEN+1]; 
    TEXT            c;
    UNIT_VAL        unit_val;

    old_pos = char_pos;     /* save in case not a unit */

    while ((c = get_char()) != '\n' && isspace (c))
        ; /* skip whitespace */
    
    if (isalpha (c))
        {
        buff[0] = c;
        for (i = 1; isalnum(c = get_char()) || c == '_' || c == '$'; )
            if (i < MAX_TC_NAME_LEN)
                buff[i++] = c;

        back_char();
        buff[i] = '\0';

        if ((unit_val = unit_code (buff)) != U_NONE)
            return (unit_val);
        }

    char_pos = old_pos;     /* put back text */
    return (U_NONE);
    }


/*-h-   LEX_VAL get_string ()
 *
 *      Get string assembles a string value and places the result in
 *      curval (with quotes stripped). Double quotes are converted to
 *      a single quote, and escaped characters (@x) are converted.
 */

LEX_VAL get_string()
    {
    PRIVATE TEXT    tbuf[MAX_STR_LEN+1];
    TEXT            ebuf[3];
    INT             i;
    TEXT            c;
    BOOL            error;     
    BOOL            ovflow;

    ebuf[1] = ebuf[2] = '\0';
    i = 0;

    while (i < MAX_STR_LEN)
        {
        if ((c = get_char()) == '"')
            {
            if ((c = get_char()) != '"')    /* end of string */
                {
                back_char();
                c = '"';        /* flags legal termination */
                break;
                }
            }
        else if (c == '@')      /* escaped char */
            {
            c = get_char();

            if (isxdigit (c))
                {
                ebuf[0] = c;
                c = get_char();
                if (!isxdigit (c))
                    p_error (BAD_ESC_FORMAT);
                else
                    ebuf[1] = c;
                c = (TEXT)strint_sts (ebuf, 16, &error,&ovflow);
                }
            else switch ( (isupper(c) ? tolower (c) : c))
                {
                case 'n': c = '\n'; break;
                case 'p': c = '\f'; break;
                case 't': c = '\t'; break;
                case '$': c = '\033'; break;    /* escape */
                }
            }
        else if (c == '\n')     /* unclosed string */
            {
            back_char(); 
            p_error (MISSING_TOK, "end of line", "\"");
            break;
            }

        tbuf[i++] = c;
        }

    if (i == MAX_STR_LEN  &&  c != '"') 
        p_error (STRING_TOO_LONG);

    tbuf[i] = '\0';
    curval.vals.str.slen = i;
    curval.vals.str.sptr = (TEXT *) calloc (1, i+1);
    strcpy (curval.vals.str.sptr, tbuf);
    return (L_SCON);
    }


/*-h-   LEX_VAL get_tok ()
 *
 *      gathers a token and returns the type of token gathered.  Applicable
 *      values are stored in curval                                                 
 */

LEX_VAL get_tok()
    {
    TEXT     c;
    LEX_VAL  tok;
    TEXT     buf[2];

    if (b_tok_tok)              /* if a token was put back, return it */
        {
        tok = b_tok_tok;
        b_tok_tok = 0;
        return (tok);
        }
    curval.vals.id = id_space[idc];
    FOREVER                     /* else build a new one */
        {
        c = get_char();
        while (c != '\n' && isspace(c))
            c = get_char(); 
/*
        curval.pos.line = cur_line;
        curval.pos.ch_pos = char_pos;
*/
        curval.pos = (cur_line << 10) | char_pos;
        if (isalpha(c))
            return (get_id(c));
        else if (isdigit(c))
            return (get_num(c));
        else {
             switch (c)
                {
                case '\n':
                    return (L_EOL);
                case '"':
                    return (get_string());
                case '<':
                case '>':
                case '.':
                case '=':
                case '(':
                case '-':
                case ':':
                    buf[0] = c;
                    buf[1] = get_char();
                    if ((tok = scntab(optab, NOPS, buf, 2)) == O_ADA_COMM)
                        {
                      /*if this is the last line, the stmt is finished*/
                        cur_line++;
                        if (cur_line >= lex_lines.len())
                            {
                            cur_line--;
                            return (L_EOL);
                            }
                        else
                            {
                            line = lex_lines[cur_line];
                            char_pos = 1;
                            break;
                            }
                        }
                    else if (tok)
                        return (tok);
                    else
                        {
                        back_char();
                        return (scntab(optab, NOPS, buf, 1));
                        }
                case '_':
                    return (get_id(c));
                case '!':
                case '%':
                case '&':
                case '^':
                case '[':
                case ']':
                case ';':
                case '/':
                case ',':
                case '+':
                case '*':
                case ')':
                case '{': 
                case '}':
                case '|':
                case '~':
                case '\'':
                case '#':
                case '?':  
                    {
                    buf[0] = c;
                    return (scntab(optab, NOPS, buf, 1));
                    }

             /*If the character is not recognized */
                default:   
                    buf[0] = c;
                    buf[1] = '\0';
                    return(O_ILLEGAL_CHAR);
                }
             }
        }
    }

/*-h-   LEX_VAL key_tok (str)
 *
 *      TEXT    *str     - token to be searched for (null terminated)
 *
 *      key_tok converts the token to lower case and calls a routine
 *      that searches a table for that token. It returns the
 *      the lexical value if found or null (NO) if not found.
 *
 *      If the value passed in is greater than MAX_NAME_LEN, we return 0.
 */
LEX_VAL key_tok (TEXT *str)
    {
    TEXT *p, *q;
    TEXT temp_buff[MAX_TC_NAME_LEN + 1];

    // Skip the check if we know that the input is bad!
    if(strlen(str) > MAX_TC_NAME_LEN)
      return(NO);

    for (p = temp_buff, q = str; *q != '\0'; p++, q++)
        {
        if (islower(*q))
            *p = *q;
        else
            *p = tolower(*q);
        }
    *p = '\0';

    return scntab(keytab, NKEYS, temp_buff, p - temp_buff);
    }

/*-h-   LEX_VAL special_id_tok (str)
 *
 *      TEXT    *str     - token to be searched for (null terminated)
 *
 *      special_id_tok converts the token to lower case and calls a routine
 *      that searches a table for that token. It returns the
 *      the lexical value if found or null (NO) if not found.
 *
 */
LEX_VAL special_id_tok (TEXT *str)
    {
    TEXT *p, *q;
    TEXT temp_buff[2 * MAX_TC_NAME_LEN + 2];   // Called using "struct.name" in inform() in "led_menu.c".
   
    for (p = temp_buff, q = str; *q != '\0'; p++, q++)
        {
        if (islower(*q))
            *p = *q;
        else
            *p = tolower(*q);
        }
    *p = '\0';

    return scntab(special_id_tab, NSPECIAL_IDS, temp_buff, p - temp_buff);
    }

/*-h-   ev_type string_to_object_type(str)
 *
 *      TEXT    *str     - token to be searched for (null terminated)
 *
 *      string_to_object_type() converts the token to lower case and calls 
 *      a function to search the object_tab table for the input string arg. 
 *      Returns object type (if there is one) that corresponds to string str;
 *      otherwise, returns EV_NOTHING.
 *      IMPORTANT: This function only accepts object types that are
 *                 allowed to be arguments in Cadence test methods.
 */
ev_type string_to_object_type(TEXT *str)
    {
    TEXT *p, *q;
    TEXT temp_buff[MAX_TC_NAME_LEN + 1];
    LEX_VAL val;

    for (p = temp_buff, q = str; *q != '\0'; p++, q++)
        {
        if (islower(*q))
            *p = *q;
        else
            *p = tolower(*q);
        }
    *p = '\0';

    val = scntab(object_tab, NOBJECTS, temp_buff, p - temp_buff);

    if (val)
        return (ev_type) (short) val;   // (short) handles negative ev_types
    else
        return EV_NOTHING;
    }


/*-h-   LEX_VAL scntab (tab, hi, s, size)
 *
 *      DEF_TAB     *tab        - the ordered list of values to match
 *      int         hi          - maximum item in tab
 *      TEXT        *s          - pointer to string to be looked up
 *      int         size        - number of characters in s
 *
 *      Scan an ordered list for a match.  Return the lexical type of
 *      the item found or null (NO) if nothing found
 */
LEX_VAL scntab(DEF_TAB *tab, int hi, TEXT *s, int size)
    {
    int  j;
    TEXT *q;
    const char *r;
    int  diff, mid, lo;

    for (lo = 0; lo < hi; )
        {
        mid = (hi + lo) >> 1;
        r = tab[mid].name;

        j = (WORD)*r++;  /********************************************************/
        if (j == 118)    /***** THIS INCREDIBLE JUNK IS BECAUSE THE SUN COMPILER */
            j = 11;      /***** I'M USING CAN'T INITIALIZE RIGHT                 */

        if (!(diff = j - size))
            for (j = 0, q = s; j < size; ++j)
                if ((diff = (*r++ - *q++)))
                    break;
        if (diff < 0)
            lo = mid + 1; 
        else if (!diff)
            return (tab[mid].type);
        else
            hi = mid;
        }
    return (NO);
    }

/*-h-   TEXT *lex_txt (tok) 
 * 
 *      LEX_VAL     tok     - the lexical value  
 * 
 *      Returns the text that corresponds to a particular lexical 
 *      value.  Does not assume that curval contains relevant information.
 */ 
const char *lex_txt (LEX_VAL tok)
    { 
    TEXT   *str; 

    str = storage[cst++]; 
    if (cst >= MAX_ST)
        cst = 0;                                    
    
    switch (tok)
        { 
        case L_ICON:   return ("integer constant"); 
        case L_UCON:   return ("unsigned constant"); 
        case L_WCON:   return ("word constant"); 
        case L_BCON:   return ("boolean constant"); 
        case L_ECON:   return ("enum constant"); 
        case L_FCON:   return ("float constant"); 
        case L_DCON:   return ("double constant"); 
        case L_IDENT:  return ("identifier"); 
        case L_SCON:   return ("string constant");
        default:
            return lex_txt(tok, str);
        }
    }
 

/*-h-   const char  *cur_lex_txt (tok) 
 * 
 *      LEX_VAL     tok     - the lexical value  
 * 
 *      Returns the text that corresponds to a particular lexical 
 *      value.  Assumes that curval contains relevant information.
 */ 
const char *cur_lex_txt (LEX_VAL tok)
    { 
    TEXT   *str; 

    str = storage[cst++]; 
    if (cst >= MAX_ST)
        cst = 0;
                
    switch (tok) 
        { 
        case L_ICON:
        case L_ECON:
        case L_UCON:
        case L_WCON:
            sprintf (str, "%d", (int)curval.vals.val);
            return (str);
        case L_BCON:
            if (curval.vals.val) return ("true");
            else return ("false");
        case L_FCON:
        case L_DCON:
            sprintf (str, "%f", curval.vals.dn);
            return (str);
        case L_IDENT:
            return (curval.vals.id);
        case L_SCON:
            strncpy (str, curval.vals.str.sptr, curval.vals.str.slen);
            str[curval.vals.str.slen] = '\0'; 
            return (str);
        default:
            return lex_txt(tok, str);
        }
    }

/*-h-   PRIVATE const char *lex_txt (tok, str) 
 * 
 *      LEX_VAL     tok     - the lexical value  
 *      TEXT        *str    - string that can be used to pass data back
 * 
 *      Returns the text that corresponds to a particular lexical value.  
 *      Tokens that depend on curval are handled by lex_txt(tok) and 
 *      cur_lex_txt(tok) before calling this function.
 */ 

PRIVATE const char *lex_txt (LEX_VAL tok, TEXT *str)
    {
    TEXT *name;
    const char *errmsg = "INTERNAL SOFTWARE ERROR: d_find_name returned NULL";
    
    if (tok == O_ILLEGAL_CHAR)
        return("Illegal character");
    else if (tok == K_MAIN) 
        return ("main"); 
    else if (tok == K_ERROR) 
        return ("error");
    else if (tok <= LAST_K) {
        name = d_find_name(tok, keytab, NKEYS); 
        if (name == NULL)
            return (errmsg);
        else
            return (strcpy(str, name));
    }
    else if (tok == O_ROUND) // Round is an operator NOT in optab
        return ("round");
    else if (tok <= LAST_O) {
        name = d_find_name(tok, optab, NOPS); 
        if (name == NULL)
            return (errmsg);
        else
            return (strcpy(str, name));
    }
    else
        {  
        switch (tok) 
            { 
            case L_EOL:            return ("end of line");
            case L_EOF:            return ("end of file");
            case X_SETCON:         return ("set constant"); 
            case X_LISTCON:        return ("list constant");
            case AP_WRITE:         return ("write action packet"); 
            case AP_READ:          return ("read action packet"); 
            case PROC_CALL:        return ("built-in procedure call"); 
            case FUNC_CALL:        return ("built-in function call");
            case X_PROC:           return ("procedure header"); 
            case X_END_PROC:       return ("end procedure");
            case USER_QUEUE_CALL:  return ("user queue procedure call"); 
            case USER_PROC_CALL:   return ("user procedure call"); 
            case USER_FUNC_CALL:   return ("user function call");
            case CAD_MOD_DECL:     return ("Cadence module type declaration");
            case TMETHOD_MOD_DECL: return ("test_method module type declaration");
            case BEGIN_STATIC:     return ("static");  
            case BEGIN_GLOBAL:     return ("global");
            case BEGIN_CONST:      return ("constant");
            case BEGIN_MODE:       return ("mode");
            case BEGIN_LOCAL:      return ("local");
            case BEGIN_TMETHOD_ARGS:   return ("test method args");
            case BEGIN_CLASS:      return ("class");
            case BEGIN_ENUM:       return ("enum");
            case BEGIN_STRUCT:     return ("struct");
            case VARIABLE_DECLARATION: return ("variable declaration");
            case BEGIN_PRIVATE:    return ("private");
            case GENERATE_TRAP:    return ("trap");
            case USE_HDWR:         return ("hardware use");
            case USE_MODULE:       return ("module use");
            case NON_EXEC_STMT:    return ("non-executable statement"); 
            case MTP_CALL:         return ("mtp call");
            case I_PIN_GROUP:      return ("pingroup");
            default:        
                sprintf (str, "unknown lexical value (%d)", tok);
                return (str);
            } 
        } 
    }


/*-h-   BOOL get_tok_extm(TEXT *id)
 *	
 *	id	-	current found string
 *
 *	New function used for EXTM to get the next token name
 *
 */

BOOL get_tok_extm(TEXT *id)
{
    LEX_VAL     j, tok;

    tok = get_tok();
    back_tok(tok);
    if(tok != L_EOL)
    {
        // return found string
        j = char_pos;
        while(line[j-1] != ' ')
            j--;
        strncpy(id, &line[j], char_pos-j);
        id[char_pos-j] = '\0';
        return YES;
    }
    return NO;
}

/*-h-   VOID back_tok_extm(EXTM_TOK_BACK& t)
 *
 *      t        -        extm data structure to store related information
 *
 *      EXTM function for restoring previous token and position
 *
 */

VOID back_tok_extm(EXTM_TOK_BACK& t)
{
    b_tok_tok = 0;
    back_tok (t.extm_back_b_tok_tok);
    strcpy(id_space[idc], t.extm_back_id);
    if(t.extm_back_b_tok_tok == L_IDENT)
        curval.vals.id = id_space[idc];
    char_pos = t.extm_oldpos;
    eol_cnt = 0;
}

/*-h-   VOID set_tok_extm(EXTM_TOK_BACK& t)
 *
 *      t        -        extm data structure to store related information
 *
 *      EXTM function for setting current token and position
 *
 */

VOID set_tok_extm(EXTM_TOK_BACK& t)
{
    t.extm_oldpos = char_pos;
    t.extm_back_b_tok_tok = b_tok_tok;

    strcpy(t.extm_back_id, id_space[idc]);
}

/*-h-   INT get_tok_pos_extm()
 *
 *      Return current token position
 *
 */

INT get_tok_pos_extm()
{
    return char_pos;
}

/*-h-   BOOL found_mul_id (const char  *clause_string, LEX_VAL num, TEXT *found_ids, LEX_VAL &pos)
 *
 *	clause_string	-	clause text of an EXTM clause
 *	num		-	number of tokens
 *	found_ids	-	string to store found tokens
 *	pos     	-	current position
 *
 *      EXTM function for parsing multiple tokens
 *
 */

BOOL found_mul_id (const char  *clause_string, LEX_VAL num, TEXT *found_ids, LEX_VAL &pos)
{
    LEX_VAL tx, i, j;

    set_tok_extm(extm_tok);
    for(i=0; i<num; i++)
    {
	tx = get_tok();

/* 
    some token being also a keyword in lex_defs.h, such as to, is possibly a legal part of tokens,
    hence tx may not be L_IDENT, but the value of K_TO for to.
*/
        if( tx == L_IDENT || tx <= K_UNLOAD )
        {
            if( i == 0 )
	    {
	        if( tx == L_IDENT )
                    strcpy(found_ids, curval.vals.id);
		else
		    strcpy(found_ids, d_find_name(tx, keytab, NKEYS));
	    }
            else
            {
                strcat(found_ids, " ");
                if( tx == L_IDENT )
                    strcat(found_ids, curval.vals.id);
		else
		    strcat(found_ids, d_find_name(tx, keytab, NKEYS));
            }

	    if(strncmp(clause_string, found_ids, strlen(found_ids)))
	    {
                pos = char_pos;
                back_tok_extm(extm_tok);
                return (NO);
            }
        }
        else
        {
	    if(tx != L_EOL)
	    {
	        // return found string
	        j = char_pos;
	        while(line[j-1] != ' ')
		    j--;
	        strncpy(found_ids, &line[j], char_pos-j);
		found_ids[char_pos-j] = '\0';
	    }
            pos = char_pos;
            back_tok_extm(extm_tok);

            return (NO);
        }
    }

    pos = char_pos;
    if(strcmp(clause_string, found_ids) == 0)
	return YES;

    back_tok_extm(extm_tok);

    return (NO);
}

