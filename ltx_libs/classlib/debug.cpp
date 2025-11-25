#ifdef DOC

REVISION HISTORY

    02-04-12    yux         Renamed class DEBUG to be LTX_DEBUG because it is too general
                            and is usually defined as a macro
    97-02-17    tomb        Rewrote DEBUG::set_debug_flags() and added support
                            for "flags" debug option in DEBUG::operator().
                            (SPR 7418)
    95-11-02    jfs         - Fixed compiler warning for SPR 7725.
    94 Feb 10   judd        - Fixed SUN str* problems.
    94 Feb 07   judd        - TRACE__level added for g++ problem.
    94 Jan 17   judd        - Changed "index" to "strchr" -- watch out for change
                              of semantics.  Include changed to <string.h> from
                              <strings.h>.
    93 Mar 03   judd        - 5.0 conversion.
    90 Jun 13   judd        - Added documentation.

#endif /* DOC */

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "include/debug.hxx"

LTX_DEBUG ltx_debug;    // the single exported global instance of DEBUG
static WORD TRACE__level = 0;

/*-h-   VOID LTX_DEBUG::set_debug_flags (TEXT* command_line_flags)
 *
 *  TEXT*   command_line_flags    - comma-separated list of debug flags
 *
 *  Enables debug flags.  Each comma-separated field in <debug_flags>
 *  effectively defines a debug flag which is "on".
 */
VOID LTX_DEBUG::set_debug_flags (TEXT* command_line_flags)
{
    // debug_flags is initialized to ",," and its length may never validly
    // be less than 2
    assert (strlen (debug_flags) >= 2);
    // valid, expected formats for debug_flags is one of the following --
    // ",," or ",o[,o ...]," (where "o" represents a debug "option")
    if (command_line_flags)
            {
            // add only a non-zero-length option
            if (*command_line_flags)
                    {
                    // prevent overflow; maximum number of characters which
                    // may validly be appended includes string value to be
                    // added, the trailing comma, and the NUL terminator
                    assert ((strlen (debug_flags) +
                             strlen (command_line_flags) + 2) <=
                             sizeof (debug_flags));
                    if (strlen (debug_flags) == 2) // initialized state
                            // effectively remove the trailing comma
                            strcpy (debug_flags, ",");
                    // append the option and the trailing comma
                    strcat (strcat (debug_flags, command_line_flags), ",");
                    if (! trace_on)
                            // determine whether tracing has just been added
                            trace_on = this->operator()((TEXT *) "trace");
                    }
            }
};

/*-h-    LTX_DEBUG::LTX_DEBUG (VOID)
 *
 *  Instantiates a LTX_DEBUG object which initially has no debug flags enabled.
 */
 LTX_DEBUG::LTX_DEBUG (VOID)
{
    strcpy (debug_flags, ",,");      // no debug flags are initially enabled
};

/*-h-   BOOL LTX_DEBUG::operator() (TEXT* flag)
 *
 *  TEXT*   flag    - a debug flag
 *
 *  Returns a boolean value signifying whether the debug flag <flag> 
 *  is on.
 */
BOOL LTX_DEBUG::operator() (const char *flag)
{
    /* Simply search through debug_flags looking for the string <flag>. */

    TEXT* start = debug_flags;
    TEXT* next;

    while (start < debug_flags + strlen(debug_flags) - 1) {
        next = start + 1;  
        if (!strncmp (next, flag, strlen(flag)))
            return 1;
        start = strchr (next, ',');
    }
    return 0;
}

/*-h-   VOID LTX_DEBUG::operator() (TEXT *flag, const TEXT *format, ...)
 *
 *  TEXT*       flag        - a debug flag
 *  TEXT*       format      - a printf-style format
 *  <any_type>  ...         - arguments corresponding to <format>
 *
 *  Prints a message if the debug flag <flag> is enabled.  The message is 
 *  formulated from the <format> argument and the ... arguments via a 
 *  printf() call.
 */
VOID LTX_DEBUG::operator() (const char *flag, const char *format, ...)
    {
    if (this->operator()(flag))
        {
        fprintf  (stderr, "<%s> ", flag);
        if (! strcmp (flag, (TEXT *) "flags"))
            fprintf (stderr, "%s\n", debug_flags);
        else
            {
            va_list args;
            va_start (args, format);
            vfprintf (stderr, (TEXT *)format, args);
            va_end (args);
            }
        };
    };

static const WORD incr = 2;         // indent level increment

/*-h- VOID TRACE::construct (const TEXT *name)
 *
 *  TEXT    *name   - string to be printed on entry and exit (usually routine name)
 *
 *  Outputs the "Entering" message using the passed string and increases the 
 *  indent level when trace output is enabled.
 */
// change of parameter name against SPR LTXun04044
VOID TRACE::construct (const TEXT *name1)
{
    strcpy (this->name, name1 ? name1 :  "");
    indent();
    fprintf (stderr, "Entering \'%s\'\n", this->name);
    TRACE__level = (WORD) (TRACE__level +  incr);
};

/*-h- VOID TRACE::destruct (VOID)
 *
 *  Outputs the "Exiting" message and decrements the indent level when trace 
 *  output is enabled.
 */
VOID TRACE::destruct (VOID)
{
    TRACE__level = (WORD) (TRACE__level - incr);
    indent();
    fprintf (stderr, "Exiting \'%s\'\n", name);
};

/*-h- VOID TRACE::indent (VOID)
 *
 *  Indents the output line to the current indent level.
 */
VOID TRACE::indent (VOID)
{
    for (int i = TRACE__level; i > 0; --i) {
        fputc(' ', stderr);
    };
};

