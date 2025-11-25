#ifdef CLASS_DOC

NAME
    STS     - status reporting class (sts.hxx)

BASE CLASS
    none

SYNOPSIS
    STS     STS (STS_ACTION action = STS_MSG, STS_RTN *act_rtn = NULL)
            STS (const STS &sts);
            VOID        error(STS_CODE code, const char *fmt, <any_type> fmt_args...)
            BOOL        ok()
            STS_CODE    code()
            TEXT        *msg()
            VOID        clear()
    friend  VOID        crash (STS_CODE code, const char *fmt, <any_type> fmt_args...)

DATA TYPES
    STS_CODE        - Any valid LTX error code as defined in status.h.

    STS_ACTION      - Possible actions that can occur when error() is called.

    STS_RTN         - routine definition for the optional action routine (see
                      STS()). The routine returns VOID and accepts two parameters:
                      the error status and the error message.  When specified,
                      the routine is responsible for taking whatever action is
                      desired by the caller.

DESCRIPTION
    STS is an object in which error codes and messages are returned up the
    calling chain.  An object of the class is passed by reference to each routine
    that returns a status.  If an error occurs, the error function of the object
    is called to handle the error.  The routine then returns to its caller which
    can examine the returned status to determine whether there was an error and
    if there was, what kind of error it was.

    Several actions can occur when the error routine is called.  These are:
    STS_DIE, STS_MSG, and STS_WARN.  If the action is STS_DIE, the error
    message is printed to standard error and the program is terminated with the
    specified status.  If the action is STS_MSG, the error message and code are
    simply stored so that the caller can handle the error.  If the action is
    STS_WARN, the message is printed to standard error and the program continues.

    Other actions can be implemented by using the action routine.  The routine
    is called with the status code and the message and can take whatever action
    is appropriate.  If the routine returns, error() will act as if the action
    was STS_MSG.

    To aid in consistency, the status parameter should always be passed as the
    last parameter and be defaulted to the global sts_die.  This insures that
    if a caller does not bother to handle errors, the program will die with
    an appropriate message when an error occurs.

    The caller examines the result of a call with the ok() or code() routines.
    ok() returns FALSE if there was an error, TRUE otherwise.  code() returns
    the returned error code.  STS_OK is returned if there was no error.

    Each of the routines (except ok()) is declared virtual.  It is anticipated
    that special circumstances can be accounted for by overriding the default
    implementations of error().  Since STS objects are always passed by reference,
    derived classes can be passed without type casting.

METHODS
    STS(STS_ACTION action = STS_MSG, STS_RTN *act_rtn = NULL)

        Creates a sts object with the specified action and action routine.
        The action is ignored if the routine is specified.  The possible
        actions are described above.  The action routine allows user defined
        actions to take place.

    STS (const STS &sts)

        Creates a sts object with the same value as sts.

    VOID error(STS_CODE code, const char *fmt, <any_type> fmt_args...)

        Issues an error with the specified code and message.  The message
        is created from the printf style fmt string and the fmt_args.  If
        warn_rtn() or err_rtn() and the matching action was specified in the
        constructor they are called.  The routine calling error() should
        perform any necessary cleanup and return after making the call.  If
        the code is UNIX_STS, it is assummed that a UNIX error (identified by
        errno) is the cause of the error.  errno is ored into code and the
        message is enhanced to include the unix error message associated with
        errno.

    BOOL ok()

        Returns YES if the status is ok, NO otherwise.  Used after passing
        a sts argument to a routine.

    STS_CODE code()

        Returns the status code of STS.  Normally used to determine what error
        occurred in the called routine.

    TEXT *msg()

        Returns the error message of STS.

    VOID clear()

        Clears any error that is currently set.

    friend VOID crash (code, fmt, fmt_args...)

        Similar to error(), but always terminates the program with the specified
        error code and message.  Used when the error is known to be fatal or
        there is no STS argument.

EXAMPLES
    The following code fragment is a routine that provides a status parameter.
    It checks for two errors: errors in opening the dlog file, and errors
    found in dlog_init().

        FILE    *dlog_open (TEXT *fname, STS &sts)
        {
            FILE *fp = fopen (fname, "r");
            if (!fp)
                {
              //return a unix error
                sts.error (UNIX_STS, "Opening %s in dlog_open", fname);
                return (NULL);
                }

          //call dlog init passing the same status that was passed to us
            dlog_init (fp, sts);

          //if an error occurred, return it
            if (!sts.ok())
                return (NULL);

            :
            :


SEE ALSO
    man printf

KEYWORDS
    STS                 - error message status

REVISION HISTORY

    02/03/93    jfs     Ported to HPUX.
    19-Dec-91   sherryl Added comment that value of STS_ERROR must be identical to the
                            value of DL_INTERNAL_ERROR in the file dlog_access.h
    21-Aug-91   JHP     Added copy constructor for STS
    16-Jan-91   jfs     Altered declaration of STS_RTN.
    14-Jan-90   JHP     changed default action on STS to STS_MSG.  This allows
                        the default to be used more often.  Added clear() method
                        so that a STS variable can be used more than once.
    19-Nov-90   JHP     added include of status.h.  Changed definition of
                        STS_ERROR to use STS_BAD_STS from status.h
    17-Oct-90   JHP     Changed documentation per next review
    16-Oct-90   JHP     Changed Documentation Style per review
    01-Oct-90   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef STSHXX
#define STSHXX

#include <string.h>

#include "include/ltx_std.h"
#include "include/status.h"

enum STS_ACTION
    {
    STS_DIE = 1,         /* die on error */
    STS_MSG = 2,         /* return message on error */
    STS_WARN = 3         /* generate a warning and continue */
    };

// STS_OK is defined in sts.hxx as 0
// NOTE:  STS_ERROR is used in the dlc subsystem to indicate a bad status.
//        If for some reason you should change its value to be other than STS_BAD_STS
//        you must also change the value of DL_INTERNAL_ERROR in the file dlog_access.h .
const INT STS_ERROR = STS_BAD_STS;    /* error */


typedef LWORD STS_CODE; 

typedef VOID (*STS_RTN) (STS_CODE, TEXT *);

// Declare crash function
VOID crash(STS_CODE, const char *, ...);

class STS
{
  private:
    STS_ACTION  act;            /* what to do on error */
    STS_CODE    st_code;        /* current status code */
    TEXT        err_msg[256];   /* error message */
    STS_RTN     action_rtn;

  public:
    STS (STS_ACTION action = STS_MSG, STS_RTN act_rtn = NULL)
        {
        act = action;
        st_code = STS_OK;
        *err_msg = '\0';
        action_rtn = act_rtn;
        }

    STS (const STS &sts)
        {
        act = sts.act;
        st_code = sts.st_code;
        strcpy ((char *)&err_msg[0], (const char *)sts.err_msg);
        action_rtn = sts.action_rtn;
        }

    void error(STS_CODE, const char * ...);
    void error(const char * ...);
    
    BOOL        ok()   const  { return (st_code == STS_OK); }
    STS_CODE    code() const  { return (st_code); }
    TEXT *msg()               { return (err_msg); }

    VOID clear()
        {
        st_code = STS_OK;
        *err_msg = '\0';
        }

    friend VOID crash(STS_CODE, const char *, ...);
};

#endif
