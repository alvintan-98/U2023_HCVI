#ifndef _ERRFOUT_HXX_
#define _ERRFOUT_HXX_

#include <stdio.h>
#include <stdlib.h>

#include "include/errout.hxx"


/*----------------------------------------------------------------------------
 *
 * NAME
 *    ErrorFileOutput (errout.hxx)
 *
 * BASE CLASSES
 *    ErrorOutput
 *
 * DESCRIPTION
 *        The ErrorFileOutput is an object that will output error messages to a
 *    file stream. The file can be specified by a file stream of a file name and
 *    mode. It can also dynamically change the file that is being written to by
 *    using the setFile method.
 *
 * REVISION HISTORY
 *    03-21-94    alski    Made the destructor virtual.
 *    07-12-93    alski    Big Bang!
 *
 */
class ErrorFileOutput : public ErrorOutput
{
public:
    
    // Class Functions
    ErrorFileOutput (FILE *fMyFile);
        /* Creates the object based on an existing file stream. */
    ErrorFileOutput (TEXT *szFileName, TEXT *szFileMode = (TEXT *)"w+");
        /* Creates the object by opening the file in the given mode. By default,
        the file is opened for writing in append mode. You should always allow
        write access to the opened file. */
    ErrorFileOutput (VOID);
        /* Creates the object with no file specified. You should set it with the
        setFile member before making any calls to the member functions. */
    virtual ~ErrorFileOutput ();
        /* Destroys the object and closes the file if the file was specified
        by name and file mode. */
        
    // Function to Change the Target Widget
    VOID setFile (FILE *fMyFile);
        /* Sets the file to write to by using the specified file stream. */

    // Virtual Output Functions
    VOID issueError(const char *szAppName, WORD wErrorType, TEXT *szMsg) const;
        /* Sends the message to the file. It outputs it in the following format:
            <app name> <error text>: <msg> */
    const char *questionError(const char *szAppName, WORD wErrorType, const char *szMsg,
                         const char *szOption1, const char *szOption2, const char *szOption3,
                         const char *szDefaultOption) const;
        /* Sends the request to the file "stdout" and reads the users response
        in from "stdin". If the users enters a bogus response, the routine asks
        again. Case is not considered in the comparisons. */
    
private:
    
    // The File
    FILE *f;
    
    // Boolean Indication Whether the Class Opened the File.
    BOOL bOpened;
};
/*
 * CALLBACKS
 *        None
 *
 * ACTIONS
 *        None
 *
 * EXAMPLES
 *        main ()
 *            {
 *                ErrorFileOutput out ("errlog", "w");
 *                ErrorManager    errMgr ("MyApp", &out);
 *                
 *                errMgr.issue (ERR_WARN, "The sky is falling!\n");
 *            }
 *
 * SEE ALSO
 *        ErrorManager (errmgr.hxx)
 *        fopen
 *
 *    End of Class ErrorFileOutput
 *
 *----------------------------------------------------------------------------
 */

#endif // _ERRFOUT_HXX_
