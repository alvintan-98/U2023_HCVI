#ifndef INCLUDE_ITERESOURCELOCK_H_HEADER_INCLUDED
#define INCLUDE_ITERESOURCELOCK_H_HEADER_INCLUDED

#include "CException.h"
#include "fstream"

#if defined(_MSC_VER)
#pragma warning( disable : 4290 )
#endif

class CSCIteResourceLock
{
  public:
     CSCIteResourceLock();
     virtual ~CSCIteResourceLock();
};

#endif //INCLUDE_ITERESOURCELOCK_H_HEADER_INCLUDED
