/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is the no-cal data class for instruments which don't require
// calibration.  Although the hardware does not require calibration, this
// class exists to make cal expired checking work correctly.  Every instrument
// needs a Core::InstrCal derived class with an isValid() member function.
// For instruments such as SDU, DIBU, etc. it always returns true.  See SPR
// 158540 for further details.

#include <mutex>
#include "No_calCalData.h"

//#define CHARACTERIZER_DEBUG

using namespace LTXC;
using namespace std;

namespace {

  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID
  // used for calibration.
  const double _CalDataRevision (0.1);

} // end (unnamed) namespace

// singleton instantiation method.
No_calCalData &No_calCalData::reference(
    const Core::InstrumentInfo& info, int calMode)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  No_calCalData *mycal(dynamic_cast<No_calCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new No_calCalData(info);
  else  {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    modeChanged = (mycal->getCalMode() != calMode);
  }

  if (modeChanged) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.

#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
  }

  return *mycal;
}

No_calCalData::No_calCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

No_calCalData::~No_calCalData()
{
}

double No_calCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}
