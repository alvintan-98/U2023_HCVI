#ifdef CLASS_DOC

NAME
    LTX_DEBUG   - debug facility
    TRACE       - trace facility

SYNOPSIS

    LTX_DEBUG
              LTX_DEBUG (); 
        VOID              set_debug_flags (TEXT* commandLineFlags);
        BOOL              operator() (TEXT* flag);
        VOID              operator() (TEXT* flag, const TEXT *format, ...); 

    TRACE
              TRACE (const TEXT *name);

    extern LTX_DEBUG ltx_debug;     // Instantiated in corresponding body.

DESCRIPTION

    The class 'LTX_DEBUG' and the single instance 'ltx_debug' provide a debugging facility.
    Programmers can place debugging code in their source akin to 
        
        ltx_debug ("watchHere", "We passed this spot.\n");

    which will print out the message "<watchHere> We passed this spot.\n" if the 
    debug flag "watchHere" is on at the time the statement is executed.  Note 
    that the name of the flag which causes the output to be generated is prefixed
    to the formatted message.

    Alternatively, programmers can use code akin to 
        
        if (ltx_debug("dumpRequired")) { ... }

    to conditionally execute code based on whether a particular debug flag is on.

    The call 

        ltx_debug.set_debug_flags(flags); // e.g. flags = "trace,Xcalls,sync"

    turns flags on.  The individual flags are written as a comma-separated list.

    It is expected that the set_debug_flags function will be called in response to 
    the presence of a -debug switch located on a command line.

    The single globally-defined instance 'ltx_debug' will suffice for most
    applications.  There is nothing preventing programmers from instantiating
    their own debug objects.

    NOTE:  Each call to ltx_debug("flag") performs a string search.  For time 
    critical portions of applications, you may want to set a local boolean 
    to the value of ltx_debug("flag") and then test this local boolean thereby
    incurring the cost of the string search only once.

    The class 'TRACE' builds upon 'LTX_DEBUG' and provides a tracing facility.  
    Instantiating a TRACE object results in an "Entering ..." message being written 
    to stderr.  The corresponding destructor outputs an "Exiting ..." message.  
    Nested calls in your source result in nested pairs of messages; each nesting 
    is indented by two characters.  These trace messages are only generated if the 
    expression 'ltx_debug("trace")' is TRUE.

    The TRACE constructor is intended to be used as the first declaration in 
    a routine.


METHODS

    VOID LTX_DEBUG::set_debug_flags (TEXT* command_line_flags);
        Sets the debug flags for the object to <command_line_flags>.

    BOOL LTX_DEBUG::operator() (TEXT* flag);
        Returns a boolean value signifying whether the debug flag <flag> is "on".

    VOID LTX_DEBUG::operator() (TEXT* flag, const TEXT *format, ...);
        Prints a message if the debug flag <flag> is "on".  The message is formulated
        from the <format> argument and the ... arguments via a printf() call.

    TRACE::TRACE (const TEXT *name);
        Prints an "Entering <name>" message on stderr.  The corresponding destructor 
        prints an "Exiting <name>" message.

EXAMPLES

    The code

        ltx.debug.set_debug_flags ("F1,Xcalls,sync");
            :
            :
        {
            Trace trace = "CLASS::method (args)";
            int d = 1;
            ltx_debug ("F1", "Value of 'd' = %d\n", d);
            if (ltx_debug ("sync")) XSync();
            ltx_debug ("info", "This is an informatory message.");
        }

    will output:
        
        Entering CLASS::method (args)
        <F1> Value of 'd' = 1
        Exiting  CLASS::method (args)

    The call to XSync() will be executed.

    The following style might be used in time critical portions of an 
    application:

        const TEXT infoReqd = ltx_debug ("info");
        while (...)
            {
            if (infoReqd()) { ... }
            ...
            }

SEE ALSO
    man printf

KEYWORDS
    LTX_DEBUG                   debug flag
    TRACE                       debug trace

REVISION HISTORY

    90 Oct 18   judd        - Melded in previous Trace class.
    90 Oct 17   judd        - Changed per style guide review.
    90 Jun 13   judd        - Added documentation.
    90 Jun 03   judd        - Created from previous Debug class.

#endif /* CLASS_DOC */

/*-p-*/

#ifndef DEBUG_HXX
#define DEBUG_HXX

#include "stdlib.h"
#include "ltx_std.h"

class LTX_DEBUG {
public:
    LTX_DEBUG (VOID);
    VOID        set_debug_flags (TEXT* command_line_flags);
    BOOL        operator() (const char *flag);
    VOID        operator() (const char *flag, const char *format, ...);
private:
    TEXT        debug_flags[1024];        // storage for the debug flags
    BOOL        trace_on;                 // tracing on?
    
    friend class TRACE;
};

extern LTX_DEBUG ltx_debug;     // This is the sole instance of Debug exported (defined
                        // in corresponding body).

class TRACE {
private:
    void    construct (const TEXT *name);
    void     destruct (VOID);

    TEXT    name[256];                  // string supplied to constructor
    VOID    indent (VOID);              // output indentation

    static WORD level;                  // indentation level

public:
    TRACE (const TEXT *name1) { if (ltx_debug.trace_on) construct(name1); };
     ~TRACE (VOID)            { if (ltx_debug.trace_on) destruct();      };

};

#endif /* DEBUG_HXX */

