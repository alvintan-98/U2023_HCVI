#ifndef INCLUDE_TESTERRESOURCELOCK_H_HEADER_INCLUDED
#define INCLUDE_TESTERRESOURCELOCK_H_HEADER_INCLUDED

#include "CException.h"
#include "fstream"

#if defined(_MSC_VER)
#pragma warning( disable : 4290 )
#endif

class CSCTesterResourceLock 
{
  public:
	CSCTesterResourceLock();
	virtual ~CSCTesterResourceLock(); 
};

#endif //INCLUDE_TESTERRESOURCELOCK_H_HEADER_INCLUDED
