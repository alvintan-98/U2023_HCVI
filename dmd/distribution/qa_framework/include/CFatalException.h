
// ******************************************************************
// Class
//      CSCFatalException
// Description
//      The fatal exception is the exception that can not recover. It needs
// quit test executive enironment.  When catch it, it needs shutdown the device
// and exit(-1).
// 
// *******************************************************************

#ifndef CSCFATAL_EXCEPTION_H
#define CSCFATAL_EXCEPTION_H

#include "CException.h"


//##ModelId=3EBAEC83009F
class CSCFatalException : public CSCException
{
 public:
    //##ModelId=3EBAEC83011F
	 CSCFatalException(const std::string &message_in);


   //##ModelId=3F1C803A0310
     CSCFatalException();

    //##ModelId=3EBAEC830121
    ~CSCFatalException() throw();

   //##ModelId=3FC2927202C5
    virtual std::string getMessage();
};


#endif
