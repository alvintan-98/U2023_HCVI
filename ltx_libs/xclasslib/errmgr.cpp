#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include "include/errmgr.hxx"
#include "include/errfout.hxx"

//------------------------------------------------------------------
//
//    ErrorManager Class Functions
//
//    Revision History:
//
//    99-12-15   zim    Restored call to "new" when creating eoDestination in
//                      constructor.  (For some reason this had been changed
//                      to create eoDestination as a local object, which ended
//                      up causing segmentation faults.)  Also uncommented
//                      delete of eoDestination in destructor.
//    99-07-27   yux    Fixed the obvious error in the destructor(it was ==,
//                      should be !=).
//------------------------------------------------------------------
//a global ErrorOutput to be used by all instances as default
static ErrorFileOutput efo(stderr);


 ErrorManager::ErrorManager (const char *szMyAppName,
                                        ErrorOutput *eoDefaultDestination)
{
    // Set the applications name.
    szAppName = szMyAppName;
    
    // Set the output destination. Set it to stderr if it not specified.
    //eoDestination = ((eoDefaultDestination == NULL) ? ErrorFileOutput (stderr) : eoDefaultDestination);
    if (eoDefaultDestination == NULL)
    {
        // This doesn't work!...
        // Because the user can use ErrorManager in any way, especially in the
        // function ::setOutput(ErrorOutput *), it can set to a dynamic pointer
        // or a pointer to a statically allocated ErrorOutput, which makes it
        // hard to tell if need to free memory or not. By making the default output to a
        // pointer to a global(of this class) efo, all the class instances of this
        // class can share this Output without allocating new memory
        // Yufeng Xiong(yux) - 02/03/2000
        eoDestination = &efo; //new ErrorFileOutput(stderr);
    } 
    else
    {
        eoDestination = eoDefaultDestination;
    }
}

 ErrorManager::~ErrorManager ()
{
    // Delete the destination if there is one.
    // Don't know if we should delete it or not, so just leave it alone, this
    // allows some MLK, but we have no choice(Yufeng Xiong)
    if (eoDestination != NULL)
        {
        //delete eoDestination;
        }
}

VOID ErrorManager::issue (WORD wErrorType, const char  *szMsgFmt, ...)
{
    TEXT    szMsg [MAX_MESSAGE_LEN];
    va_list    ap;
    
    // Start the variable arguments.
    va_start (ap, szMsgFmt);
    
    // Form the message.
    vsnprintf (szMsg, MAX_MESSAGE_LEN, szMsgFmt, ap);
    
    // End the variable arguments.
    va_end (ap);
    
    // Issue the error.
    eoDestination->issueError (szAppName, wErrorType, szMsg);
}

VOID ErrorManager::vissue (ErrorOutputList &eoList, WORD wErrorType,
                          const char *szMsgFmt, va_list ap)
{
    TEXT    szMsg [MAX_MESSAGE_LEN];
    INT        nElement;
    
    // Form the message.
    vsnprintf (szMsg, MAX_MESSAGE_LEN,  szMsgFmt, ap);
    
    // Issue the error to all of the destinations.
    for (nElement = 0; nElement < eoList.len (); nElement++)
        {
            eoList [nElement]->issueError (szAppName, wErrorType, szMsg);
        }
}
    
const char *ErrorManager::question (WORD wErrorType, const char *szOption1, const char *szOption2,
                              const char *szOption3, const char *szDefaultOption,
                              const char *szMsgFmt, ...)
{
    TEXT    szMsg [MAX_MESSAGE_LEN];
    va_list    ap;
    
    // Start the variable arguments.
    va_start (ap, szMsgFmt);
    
    // Form the message.
    vsnprintf (szMsg, MAX_MESSAGE_LEN, szMsgFmt, ap);
    
    // End the variable arguments.
    va_end (ap);
    
    // Question the error.
    return (eoDestination->questionError (szAppName, wErrorType, szMsg,
                                          szOption1, szOption2, szOption3,
                                          szDefaultOption));
}

VOID ErrorManager::setOutput (ErrorOutput *eoMyDefaultOutput)
{
//Note: we can't delete the previous one since we don't how it is allocated
//if (eoDestination != NULL)
//delete eoDestination;
    eoDestination = eoMyDefaultOutput;
}
