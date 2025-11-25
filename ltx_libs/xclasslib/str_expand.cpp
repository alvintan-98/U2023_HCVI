// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
// 
// str_expand.cc
//
// Copyright 1994 LTX Corporation, Westwood, MA
//
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
 * REVISION HISTORY:
 *
 *  99-09-30    yux     Fix FMM error by using free instead of XtFree
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 * 23-Jun-94    alb     Generalized and rewrote str_expand_from_env, 
 *                      defined expand_match_char_variables
 * 20-Jun-94    alb     Return original variable with $ and % if can't be
 *                      expanded.  Improve handling of multiple variables in
 *                      same command.
 * 10-May-94    alski   Made the expansion function return the variable
 *                      when the variable is not defined.
 * 06-May-94    alski   Made str_expand_from_env() use STS and also work
 *                      with consecuitive markers. Added in test case.
 * 04-Apr-94	bsa	    Put some casts in to make the Sun happy
 * 03-Apr-94	bsa     Created
 *
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

#if TESTING
#include <stdio.h>
#endif

#include <stdlib.h>
#include <ctype.h>
#include "include/context.hxx"
#include "include/str_expand.hxx"


#define	SUBSTITUTE_SHELL_MARKER	'$'	// These are the defaults
#define	SUBSTITUTE_X_MARKER	'%'

// These values can be changed by the programmer:

static	TEXT	substitute_shell_marker	= SUBSTITUTE_SHELL_MARKER;
static	TEXT	substitute_x_marker	= SUBSTITUTE_X_MARKER; 
static  TEXT str_expand_delimiters[] = {
                                        SUBSTITUTE_SHELL_MARKER,
                                        SUBSTITUTE_X_MARKER,
                                        '\0'
                                        };

/*-h- VOID translate_X_mapped_name(TEXT *envname, TEXT *translated_str)
 * PURPOSE:
 *	This routine will take the string in "envname" and find it in
 *	the X world.  Once found, the value for that string is returned
 *	in the parameter "translated_str".
 *
 *	If we do not find a matching name, we return a NULL string.
 *
 *	WARNING: You cannot expand wildcard names like "*Font"
 *
 * PARAMETERS:
 * IN	envname			The name within the X space to use.  We
 *				look up this name with an X call, extract
 *				the value, and copy that value back into 
 *				the parameter "translated_str" (below).
 *
 * OUT	translated_str		Receives the value of the X variable "envname".
 *                          If the variable does not exist, the variable name
 *                          is stuffed in.
 *
 * RETURNS:
 *	squat
 */
static
VOID	translate_X_mapped_name(TEXT *envname, TEXT *translated_str)
{
    CONTEXT	current_context(NULL, 0);
    TEXT	*resulting_string;


//BEGIN

    // First, be sure that there is a context to search.  If there is
    //	no valid context, things get ugly when you reference it.
    //	So, you all be careful.

    if (!current_context.get_display())
	{
	*translated_str = '\0';
	return;
	}

    // Given the name, have the X property located.  This call
    // 	will actually look up the name, allocate space for the
    //	definition, and return to us that allocated string (which
    //	we must free when we are done [using XtFree]).

    resulting_string = NULL;
    current_context.get_property(envname, &resulting_string);

    // If we got an answer, assume that it contains something meaningful
    //	and return that thing to the user.  Otherwise, just give the user
    //	back a NULL string for the substitution.

    if (resulting_string)
	{
	strcpy((char *)translated_str, (char *)resulting_string);
	free((char *)resulting_string);
	return;
	}
    else			// We were returned a NULL pointer so punt
	{
	*translated_str = '\0';
	return;
	}
}

/*-h- VOID translate_shell_mapped_name(TEXT *envname, TEXT *translated_str)
 * PURPOSE:
 *	This routine will take the string in "envname" and find it in
 *	the shell environment space.  Once found, the value for that string 
 *	is returned in the parameter "translated_str".
 *
 *	If we do not find a matching name, we return a NULL string.
 *
 * PARAMETERS:
 * IN	envname			The name within the shell world to use.  We
 *				look up this name with an system call, extract
 *				the value, and copy that value back into 
 *				the parameter "translated_str" (below).
 *
 * OUT	translated_str		Receives the value of the environment 
 *				variable "envname". If the environment variable does not
 *              exist, returns the null string.
 *
 * RETURNS:
 *	squat
 *
 */
static
VOID	translate_shell_mapped_name(TEXT *envname, TEXT *translated_str)
{
    char *s;			// The resultant string from the shell's
				// environment
//BEGIN
    s = getenv((char *)envname);// Locate the environment variable
    if (s)
	    strcpy((char *)translated_str, (char *)s);// We found it, copy it.
    else
        *translated_str = '\0';
}  

/*-h-   const char  *expand_matched_char_variables (syntax, output, delims, 
 *                                           lookup_value, sts)
 *      TEXT *syntax                -- original string 
 *      TEXT *output                -- converted string
 *      TEXT *delims                -- delimiters for variables
 *      VariableLookupFunction      -- function for looking up variable values 
 *      XtPointer client_date       -- passed to lookup_value routine 
 *      STS &sts                    -- error object
 *
 *  Parses the input syntax string and returns into output a converted
 *  string with variable references expanded.  Variables will
 *  be expanded under the following conditions:
 *  1.  Their names begin and end with matched characters from the
 *      characters passed in 'delims;
 *  2.  They are defined.
 *  3.  They have a value.
 *
 *  In all other cases, the variable name with delimiters is retained 
 *  exactly as is.  If the beginning character is doubled, the variable
 *  name is escaped and is retained as is including delimiters.
 *  Values are lookup up with the lookup_value function of type
 *  TEXT *()(TEXT *string, TEXT match_char, XtPointer data) where
 *  string is the variable name without delimiters, match_char is the
 *  delimiter, and XtPointer is anything desired.  The function is expected
 *  to return the address of the variable value if the variable is defined
 *  and set, or NULL if not.
 *
 *  If $ is a delimiter, then the following strings are retained without
 *  change in the converted string: $ $$ $$$ $var $$var $$var$ $var% .
 *  $var$ is retained as is if 'var' is undefined or unset.
 */


const char* expand_matched_char_variables(const char* syntax, char* output, const char *delims,
                                    VariableLookupFunction lookup_value,
                                    XtPointer client_data, STS &sts)
    {
    TEXT var[256];                  // variable name
    const char *begin;              // start of variable reference
    const char *end;                // end of variable reference
    char *p = output;               // last character in buffer
    const char *save = syntax;            // start of uncopied input
    INT len;                        // length of substrings
    BOOL no_var;                    // true if variable undefined or unset 
    BOOL literal;                   // doubled starting character 
    TEXT match_char;                // character that must be matched 
    BOOL match;                     // begin and end character match 
    TEXT *value=NULL;               // points to variable value
    const char *bad_terminator;     // points to wrong variable terminator


    sts.clear();

    if (!syntax)
        return NULL; 


    begin = strpbrk (syntax, delims);

    if (!begin)   // no variable reference
        {
        strcpy (output, syntax);
        return output;          
        } 


    for ( ; begin ; begin = strpbrk (save, delims))
        {  
        no_var = NO; 
        literal = NO;
        match_char = *begin; 
        match = NO;  
        bad_terminator = NULL;
        
        // copy input before variable reference to output

        len = (INT)(begin - save);
        strncpy (p, save, len);
        *(p + len) = '\0';
        p += len;
        
        // find end of variable

        for (end = begin+1; *end; end++)
            {
            if (*end == match_char)
                { 
                if (end > begin + 1) 
                    {
                    match = YES;
                    end ++;    // include ending character
                    break;  
                    }
                else 
                    {
                    begin ++;  // skip one of doubled starting characters
                    literal = YES;
                    no_var = YES;
                    }
                }     

            else if (!isalnum (*end) && *end != '_')
                {
                no_var = YES;  // unmatched characters 
                bad_terminator = strchr (delims, *end);
                break; 
                }

            }  // for end

        // collect variable name

        len = (INT)(end - begin -1);
    
        if (len == 0)  // string of beginning characters
            {  // back up to first character so all can be retained
            for ( ; begin > syntax; begin --)
                if (*(begin -1) != match_char)
                    break;
            no_var = YES; 
            literal = NO;
            } 


        if (!no_var)
            {
            len --; // skip starting character
            strncpy (var, begin+1, len);
            var[len] = '\0';
          
            // lookup variable value 
            value = lookup_value (var, match_char, client_data);
            if (value)
                strcpy (var, value); 
            else
                no_var = YES;   // undefined or unset, return as seen
            }

        if (no_var)
            { 
            if (literal && !match)
                begin --;  // retain starting character
            len = (INT)(end - begin);
            strncpy (var, begin, len);
            var[len] = '\0';
            }

        // add variable value or unchanged variable reference to output

        strcat (p, var);
        p += strlen (var);

        save = end; 

        if (!no_var && !value)
            sts.error (STS_ERROR, "variable '%s' is undefined or unset",
                                   var); 
        if (bad_terminator)
            sts.error (STS_ERROR, "wrong terminator for variable '%s'",
                                   var);

        if (! *end)
            break;

        } // for ; begin  

    // copy characters after final variable reference to output

    if (*end)
        strcat (p, end);

    return output;
    }

/*-h- TEXT *lookup_env_and_prop_values (string, match_char, data)
 *    TEXT *string               -- the variable name
 *    TEXT match_char            -- the delimiters of the variable
 *    XtPointer data             -- not used
 *
 *  The VariableLookupFunction for str_expand_from_env.  See comment
 *  for expand_matched_char_variables above.
 */

extern "C"
{
static TEXT *lookup_env_and_prop_values (TEXT *string, TEXT match_char,
                                          XtPointer)
    {
    static TEXT value[256];

    if (match_char == substitute_shell_marker)
        translate_shell_mapped_name (string, value);  
    else
        translate_X_mapped_name (string, value); 

    if (value[0] == '\0')
        return NULL;
    else
        return value;
    }
}

/*-h- VOID str_expand_from_env (original_string, resultant_string, STS &sts)
 *    TEXT *original_string  -- original unconverted syntax string
 *    TEXT *resultant_string  -- string with valid variable references expanded 
 *    STS &sts               -- error object
 *
 *  Expands environment variable references $var$ and property variable references %var%
 *  original string.  The result is copied to resultant string.  See comment on
 *  expand_match_char_variables above for a detailed description of the behavior of
 *  this function.
 */ 

VOID str_expand_from_env (const char* original_string, char* resultant_string, 
                          STS &sts)
    {
    expand_matched_char_variables (original_string, resultant_string, 
                                   str_expand_delimiters,
                                   lookup_env_and_prop_values,
                                   NULL, sts);
    }
 

#ifdef TESTING
//
// Here is a test program to verify things work right
//
int main(INT argc, const char* argv[])
{
    STS     sts;
    TEXT	before[256];
    TEXT	after[256];

    strcpy((char *)before, "Now is the time for %scott% to finish his work.");
    str_expand_from_env(before, after, sts);
    printf("Test 1 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, "scott%MSERVE%alski.");
    str_expand_from_env(before, after, sts);
    printf("Test 2 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, "%scott%%wendy");
    str_expand_from_env(before, after, sts);
    printf("Test 3 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, 
		"The environment variable APOLLO_NODE was $APOLLO_NODE$");
    str_expand_from_env(before, after, sts);
    printf("Test 4 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, "$HISTSIZE$PRINTER$PRINTER$");
    str_expand_from_env(before, after, sts);
    printf("Test 5 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, "This should be bad $PRINTER%");
    str_expand_from_env(before, after, sts);
    printf("Test 6 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();

    strcpy((char *)before, "This should be a \"%%\" and a \"$$\"");
    str_expand_from_env(before, after, sts);
    printf("Test 7 had the result %s\n", sts.msg ());
    printf(">%s\n>%s\n\n", before, after);
    sts.clear ();
    
    exit(0);
}
#endif






