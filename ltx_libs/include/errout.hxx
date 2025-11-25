#ifndef _ERROUT_HXX_
#define _ERROUT_HXX_

#include <stdio.h>
#include <stdlib.h>

#include "include/list.hxx"

#define MAX_MESSAGE_LEN    1024

// Types of Messages
const int ERR_INFO         = 0;
const int ERR_WARNING      = 1;
const int ERR_ERROR        = 2;
const int ERR_FATAL        = 3;

/*-----------------------------------------------------------------------------
 *
 * NAME
 *    ErrorOutput (errout.hxx)
 *
 * BASE CLASSES
 *    None
 *
 * DESCRIPTION
 *        The ErrorOutput class is an abstract class. It is used as a base class
 *    for diferent methods for outputing error messages and question from the
 *    ErrorManager class.
 *        For example, the error output generated in an application could go to
 *    a file. The class to handle the output to the file would be derived from
 *    the ErrorOutput class.
 *
 * REVISION HISTORY
 *    05-27-97    bobg     Insure++ error: Changed '= NULL' to '= 0' in 
 *                           declaration of pure virtual functions.
 *    07-12-93    alski    Big Bang!
 *
 */
class ErrorOutput
{
public:

    // Class Functions
    virtual VOID issueError(const char *szAppName, WORD wErrorType,
                             TEXT *szMsg) const = 0;
        /* The issueError is a purely virtual member function and must be
        supplied. It is meant to place the error message into what ever the
        derived class supports. For example, for a file output type, it
        would do the "fprintf" to send out the message. */
    
    virtual const char *questionError(const char *szAppName, WORD wErrorType,
                                 const char *szMsg, const char *szOption1, const char *szOption2,
                                 const char *szOption3, const char *szDefaultOption)
        const = 0;
        /* The questionError is a purely virtual member function and must be
        supplied. It is meant to ask the user a question in what ever from
        is appropriate to the derived class. It should then return one of
        the pointers passed as options. The default option should be
        indicated by some appropriate method. */

    // Function to Get the Error Text from Error Type
    TEXT *errorText (WORD wErrorType) const;
        /* The errorText member returns a pointer to a string that represents
        the error name. The wErrorType can be one of the following constants:
            ERR_INFO    :    <No text>
            ERR_WARNING :    Warning
            ERR_ERROR    :    Error
            ERR_FATAL    :    Fatal Error
        It should be used by derived classes to get the text from the error
        value. It should then display the text in some appropriate method. */
};
/*
 *    End of Class ErrorOutput
 *
 *----------------------------------------------------------------------------
 */

/*----------------------------------------------------------------------------
 *
 * NAME
 *    ErrorOutputList (errout.hxx)
 *
 * BASE CLASSES
 *    LIST
 *
 * DESCRIPTION
 *        The ErrorOutputList class is used to specify a list of output
 *    destinations. This is used primarily by the ErrorManager class for the
 *    "issue" member and not the "question" member.
 *
 * REVISION HISTORY
 *    07-12-93    alski    Big Bang!
 *
 */
DEFINE_LIST (ErrorOutput *, ErrorOutputList, NULL); 
/*
 *    End of Class ErrorOutputList
 *
 *----------------------------------------------------------------------------
 */

#endif // _ERROUT_HXX_
