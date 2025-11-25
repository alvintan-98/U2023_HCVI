/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is a generic skeleton Caldata class for RF and related
// instruments that use UTL_RF_CAL_DATA_OBJECT and its clones.  It exists to
// provide the "isValid" method.  The actual instrument cal data are available
// in UTL_RF_CAL_OBJECT, etc.

#include <mutex>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "RFGenericCalData.h"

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
RFGenericCalData &RFGenericCalData::reference(
    const Core::InstrumentInfo& info, std::string calFileName, int calMode)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  RFGenericCalData *mycal(dynamic_cast<RFGenericCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new RFGenericCalData(info, calFileName);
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

RFGenericCalData::RFGenericCalData(const Core::InstrumentInfo &info, const std::string &calFileName, bool doFinalize) :
      Core::InstrCal(info)
    , m_slot(info.getSlotId())
    , m_calFileName(calFileName)
{
    if (doFinalize) 
        finalizeConstruction(); // If subclassed, top-level must fo finalize.
}

RFGenericCalData::~RFGenericCalData()
{
}

bool RFGenericCalData::isValid() const
{
  // Return true if cal data are valid.  For RF, this means simply that
  // the cal file is present.
  char *testerName=0;
  if ((testerName=getenv("LTX_TESTER")) == 0) {
    std::ostringstream msg;
    msg << "Environment variable $LTX_TESTER is not defined.  " 
      << __FILE__ << " line " << __LINE__ ;
    COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
  }
  char inventoryDir[2048];
  sprintf(inventoryDir, "/opt/ltx/testers/%s/calfiles/", testerName);
  if (strlen(inventoryDir) < 1) {
    std::ostringstream msg;
    msg << "Xseries drivers have not been properly intialized." 
      << __FILE__ << " line " << __LINE__ ;
    COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
  }

  std::string calFileName = std::string(inventoryDir) + "/" + m_calFileName ;

  struct stat buf;
  int statval = stat(calFileName.c_str(), &buf);
  if ((statval == 0) && (S_ISREG(buf.st_mode))) {
   return true;
  }
  return false;
}

double RFGenericCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}
