//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001, 2002, 2003, 2004, 2005, 2006
//
//
//   file:   CSCAcCalInterface.h
//
//-----------------------------------------------------------------------------

#if !defined( _CSC_ACCAL_INTERFACE_H__)
#define _CSC_ACCAL_INTERFACE_H__

#include <time.h>

#include <string>
#include <vector>

#include "CSCAcCalPerSignalInterface.h"

class CSCAcCalInterface {

    public:
   virtual ~CSCAcCalInterface() {}

   virtual CSCAcCalPerSignalInterface* Signal(
      const std::string &name) = 0;

};

#endif // _CSC_ACCAL_INTERFACE_H__
