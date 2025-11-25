#ifndef _ERRMGR_HXX_
#define _ERRMGR_HXX_

#include <stdio.h>
#include <stdarg.h>
#include <Xm/Xm.h>

#include "include/errout.hxx"

/*-----------------------------------------------------------------------------
 *
 * NAME
 *    ErrorManager (errmgr.hxx)
 *
 * BASE CLASSES
 *    None
 *
 * DESCRIPTION
 *        The ErrorManager class is used to manager one or more destinations for
 *    error output and a method for getting responses to actions to take when an
 *    error occurs (called "questioning an error"). The messages are made up from
 *    a "printf" style format and parameter convention.
 *        The ErrorManager uses the ErrorOutput class for outputing the messages
 *    that you specify. The ErrorOutput class is a base class for other classes.
 *    The other classes are used to interface to specific outputs. For example,
 *    the ErrorFileOutput will output the messages to a file while the
 *    ErrorWidgetOutput will output the messages to widgets. Currently, those are
 *    the only two existing outputs. They are "#include"'d here to simplify the
 *    users access to the error manager functionality. The ErrorOutput class
 *    could easily be expanded to handle the special functions required for a
 *    true log file.
 *        There are two classes of errors with four error types. The error types
 *    are "issued" errors and "questioned" errors. Issued errors are simply a
 *    statement by the application that something is wrong but a response is not
 *    required. Questioned errors are ones that require a response for a method
 *    of continuing. For example, an attempt to quit without saving would be 
 *    questioned as a warning.
 *        The four error types are ERR_INFO, ERR_WARNING, ERR_ERROR, and
 *    ERR_FATAL. ERR_FATAL does not actually exit the application. These constants
 *    are used simply to display diferent strings to represent severity level.
 *        In the question method, the actual pointers passed are used for
 *    comparison, not the actual strings. The return value is also one of the
 *    pointers that was passed in.
 *
 * REVISION HISTORY
 *    02-09-94    judd     Added #include <stdarg.h> for g++.
 *    08-23-93    alski    Renamed the overloaded issue and question members
 *                         that accept va_lists to be prefixed by a "v". This
 *                         is because some machines have diferent definitions
 *                         of a va_list.
 *    07-22-23    alski    Made issue and question functions take va_lists or
 *                         variable arguments.
 *    07-12-93    alski    Big Bang!
 *
 */
class ErrorManager
{
public:
    
    // Class Functions
    ErrorManager (const char *szMyAppName, 
                              ErrorOutput *eoDefaultDestination = NULL);
        /* Constructs the object using the given app name. It will also accept
        a default output destination which can also be changed through the
        setOutput member. The default output is used when no ErrorOutput or
        ErrorOutputList is specified to the issue or question members. If no
        default output is specified, the stderr file output will be used. */
    ~ErrorManager ();
        /* Destroys the object and also the default output object. */
    
    // Function to set the default output.
    VOID setOutput (ErrorOutput *eoMyDefaultOutput);
        /* Set the default output. The default is used when no output is
        specified to the issue or question members. */

    // Functions to Issue Errors
    VOID issue (WORD wErrorType, const char *szMsgFmt, ...);
        /* Issues the specified error to the default output. It uses a printf
        style argument list. */

    VOID vissue (ErrorOutputList &eoList, WORD wErrorType,
                const char *szMsgFmt, va_list ap);
        /* Issues the specified error to all members of the output list instead
        of the default output. It uses a printf style argument list. */
    
    // Functions to Question Errors
    const char *question (WORD wErrorType, const char *szOption1, const char *szOption2,
                    const char *szOption3, const char *szDefaultOption, const char *szMsgFmt,
                    ...);
        /* Question the error with the specified options. The question is asked
        on the default output object. It returns a pointer to one of the
        specified options. If an option is NULL, it will not be    displayed. The
        default option can also be specified. It uses a printf style argument
        list. */
    
private:
    
    // The Output Destination
    ErrorOutput    *eoDestination;
    
    // The Application Name
    const char *szAppName;
};
/*
 * CALLBACKS
 *    None
 *
 * ACTIONS
 *    None
 *
 * EXAMPLES
 *    main ()
 *        {
 *            ErrorFileOutput  out ("errlog", "w");
 *            ErrorManager     errMgr ("MyApp", &out);
 *            char            *szYes = "Yes";
 *            char            *szNo = "No";
 *                
 *            errMgr.issue (ERR_WARN, "The sky is falling!\n");
 *            if (errMgr.question (ERR_WARN, szYes, szNo, NULL, szYes,
 *                                  "Really quit %s?", szAppName) == szYes)
 *                {
 *                    exit (0);
 *                }
 *        }
 *
 * SEE ALSO
 *    ErrorOutput, ErrorOutputList (errout.hxx)
 *    ErrorFileOutput (errfout.hxx)
 *    ErrorWidgetOutput (errwout.hxx)
 *    LIST
 *        
 *    End of Class ErrorManager
 *
 *----------------------------------------------------------------------------
 */

#endif // _ERRMGR_HXX_
