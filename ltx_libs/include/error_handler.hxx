#ifndef _ERROR_HANDLER_HXX_
#define _ERROR_HANDLER_HXX_

// Revision History
// ~~~~~~~~~~~~~~~~
// 96-10-02    sgorin   Created

#include <Xm/Xm.h>


enum XErrorOutputMode
{
    PRINT_STDERR    = 0,
    PRINT_TRANSPAD,
    PRINT_XMSG
};
    
void SetErrorHandler (Widget any_widget, const char *AppName);

#endif // _ERROR_HANDLER_HXX_
