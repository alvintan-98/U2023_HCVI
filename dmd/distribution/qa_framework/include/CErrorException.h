// ***********************************************************************
// Class
//     CSCErrorException
// Description
//     This is an error base class. This is an error base class. Items in this class must be caught,
// the device must be shut down, and the test executive must be restarted.
// **********************************************************************

#ifndef CSCERROR_EXCEPTION_H
#define CSCERROR_EXCEPTION_H

#include "CException.h"



//##ModelId=3EBAEC830053
class CSCErrorException : public CSCException
{
 public:
    //##ModelId=3EBAEC8300CF
  CSCErrorException(const std::string &message_in);

   //##ModelId=3F1D7E6B006A
  CSCErrorException();

    //##ModelId=3EBAEC8300D1
  ~CSCErrorException() throw();  

   //##ModelId=3FC29271025F
  virtual std::string getMessage();
};


#endif
