/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is a generic skeleton Caldata class for FX digital instruments.
// It exists to provide the "isValid" method.  The actual instrument cal
// data are available through the legacy interface in the Xseries
// directories.  This class is not for use with all Xseries instruments, only
// FX digital (FX1, FX2, etc.)

#include <mutex>
#include <boost/lexical_cast.hpp>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "FXBoardCalData.h"
#include "cap/area/CapArea.h"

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
FXBoardCalData &FXBoardCalData::reference(
    const Core::InstrumentInfo& info, int calMode)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  FXBoardCalData *mycal(dynamic_cast<FXBoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new FXBoardCalData(info);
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

FXBoardCalData::FXBoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

FXBoardCalData::~FXBoardCalData()
{
}

bool FXBoardCalData::isValid() const
{
  // Return true if cal data are valid.  For Xseries, this means simply that
  // the cal file is present.
  std::string calDir;
  Cosmos::CapArea::rootArea("")->getS("TesterBus.CalDir", calDir);

  if (calDir.empty()) {
    std::ostringstream msg;
    msg << "Xseries drivers have not been properly intialized." 
      << __FILE__ << " line " << __LINE__ ;
    COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
  }
  else if (calDir[calDir.size()-1] != '/') calDir +="/";

  std::string calFileName;
  const int testhead = 1;
  calFileName = calDir + "sys_cal_th" ;
  calFileName = calFileName + boost::lexical_cast<std::string>(testhead);

  struct stat buf;
  memset(&buf, 0, sizeof(buf));
  int statval = stat(calFileName.c_str(), &buf);
  if ((statval == 0) && (S_ISREG(buf.st_mode))) {
   return true;
  }
  return false;
}

double FXBoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}
