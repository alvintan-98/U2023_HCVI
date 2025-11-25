#include "include/errout.hxx"

TEXT *ErrorOutput::errorText (WORD wErrorType) const
{
    switch (wErrorType)
        {
            case ERR_INFO:
                return ((TEXT *) "");
            
            case ERR_WARNING:
            default:
                return (TEXT *) ("Warning");
                
            case ERR_ERROR:
                return ((TEXT *) "Error");
                    
            case ERR_FATAL:
                return ((TEXT *) "Fatal Error");
        }
}
