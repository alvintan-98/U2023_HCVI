//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Description: Contains cal related types.
//
//------------------------------------------------------------------------

#ifndef __SERVICES_CAL_LOADER__
#define __SERVICES_CAL_LOADER__

// Warning: this header file is not self-contained
#include <string>
#include <vector>
#include "CSCBasicTypes.h"

class CSCInstrumentManager;
class CSCRM_ResMapInterface;
namespace CSC {
  namespace DMD {
    typedef std::vector<std::string> StringList;
    typedef std::vector<csc::SignalID> SignalIDList;
    typedef std::vector<double> DoubleList;

    namespace CalManager {

    }
  }
}
#endif
