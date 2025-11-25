/*  token_file.cxx
 *
 *  Copyright 1990-1991, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  96-10-09    bobg    SPR 9062: In tkf_error() and tkf_warning(): Replaced
 *                         call to vsprintf() by call to vfprintf().
 *  21-Jun-94   alb     Added support for reporting line number of errors,
 *                      declared tkf_error and tkf_warning
 *  94-Mar15    judd    Constructor returns status of 1 when configuration
 *                      file is not found.
 *  91-Nov-01   judd	Deleted extern "C" stuff due to creation of ansified
 *			util.a.
 *  91-Sep-06	judd	Prevented last line of file from losing characters
 *			when the line was terminated by EOF and not directly
 *			by \n.  Also added some debug code.
 *  91-???-??   judd	Created.
 *
 */

#include <string.h>
#include <setjmp.h>
// #include <libc.h>
#include <stdarg.h>

#include "include/token_file.hxx"
#include "include/debug.hxx"
#include "include/tkn.h"
#include "include/strlib.h"


// This variable is set in constructor and used by error functions below
// the only reason this works is because you can have only one TOKEN_FILE
// object at a time.   This is because TOKEN_FILE uses tkn which is not
// reentrant.

static TOKEN_FILE *tkf;

/*-h-*/
void TOKEN_FILE::flush_tokens ()
{
    TRACE trace = "void TOKEN_FILE::flush_tokens ()";
    TEXT token[1024];
    while (get_token (token, NO) != 1)
        printf ("Warning: Flushing token <%s>\n", token);
}

/*-h-*/
TOKEN_FILE::TOKEN_FILE(TEXT *file_name1, const char *comment, STS &status)
{
    TRACE trace = "TOKEN_FILE::TOKEN_FILE (TEXT * file_name1, TEXT * comment)";

    tkn_set_comment (comment); // may have to explicitly pass "#"

    strcpy (this->file_name = new TEXT[strlen(file_name1)+1], file_name1);
    this->file = fopen (file_name1, "r");
    if (this->file == 0)
        {
        status.error (1, "Fatal Error: Couldn't open interface configuration file '%s'.", file_name);
        return;
        };

    fgets (this->line, 1024, file);
    this->line[strlen(line)-1] = '\0';
    tkn_set_line (this->line);
    line_number = 1;
    tkf = this;
};

/*-h-*/
TOKEN_FILE::~TOKEN_FILE ()
{
    TRACE trace = "TOKEN_FILE::~TOKEN_FILE ()";
    delete [] this->file_name;
    fclose (this->file);
};

/*-h-*/
int TOKEN_FILE::get_token (TEXT * token, BOOL span_lines)

/*  Semantics:

    Returns: 0   when token returned is normal token
             1   when token returned is EOL
             EOF when token returned is EOF
 */
{
    //TRACE trace = "TOKEN_FILE::get_token (TEXT * token, BOOL span_lines)";

    COUNT token_type = tkn_get ();
    if (span_lines)
        {
        while (token_type == TKN_EOL)
            {
            if (fgets (line, 1024, file) == NULL)
		{
		ltx_debug ("token", "Token: <%s>\n", token);
		ltx_debug ("token", "Returning EOF\n");
                return EOF;
		}
	    ltx_debug ("token", "New line length = %d\n", strlen(line));
            if (line[strlen(line)-1] == '\n') // Don't do this when last line not \n-terminated!
		line[strlen(line)-1] = '\0';
            ltx_debug ("token", "New line: <%s>\n", line);
            tkn_set_line (line);
            token_type = tkn_get ();
            line_number ++;
            }
        }
    else /* not spanning lines */
        if (token_type == TKN_EOL)
            {
            strcpy (token, "");
            return 1;
            }

    if (token_type == TKN_QSTRING)
        strcpy (token, remove_quotes(tkn_cur_tok.str, tkn_cur_tok.str[0]));
    else
        strcpy (token, tkn_cur_tok.str);

    ltx_debug ("token", "Token: <%s>\n", token);

    return 0;
};

