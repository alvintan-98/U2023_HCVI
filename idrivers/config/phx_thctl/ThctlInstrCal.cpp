/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is a generic skeleton Caldata class for THCTL.  It exists to
// provide the "isValid" method.  The actual instrument cal data are available
// through the ThctlBoardCalData class.

#include <mutex>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "ThctlInstrCal.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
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
  const char *boardName = "Thctl";

} // end (unnamed) namespace

// singleton instantiation method.
ThctlInstrCal &ThctlInstrCal::reference(
    const Core::InstrumentInfo& info, int calMode)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  ThctlInstrCal *mycal(dynamic_cast<ThctlInstrCal*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new ThctlInstrCal(info);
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

ThctlInstrCal::ThctlInstrCal(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
    , m_slot(info.getSlotId())
{
  finalizeConstruction();
}

ThctlInstrCal::~ThctlInstrCal()
{
}

namespace {

  // This function returns instrument serial number as a string, for the
  // specified slot.  'slot' must specify a single instrument instance.
  const std::string getSerialNumber(unsigned int slot)
  {
     Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

     std::ostringstream slotName;
     // Compose slot # as a string, to identify the resource (board) we want to
     // talk to.
     slotName << "Slot" << slot;
     const LTXC::Core::Resource       rsrc(slotName.str());
     LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
     LTXC::Core::Instrument *instr(&rsrc.getInstrument());
     if (! instr) {
        // Empty string means no instrument object found.
        return "";
     }
     const std::string serialNum(instr->getId().serialNum());

     return serialNum;
  }


  std::string FilePath(unsigned int slot)
  {
    ostringstream buff2;
    static std::string retval;

    std::string calDir;
    Cosmos::CapArea::rootArea("")->getS("TesterBus.CalDir", calDir);
    if (calDir.empty()) calDir = "./"; // Not set, put in local directory which supports parallel builds.
    else if (calDir[calDir.size()-1] != '/') calDir +="/";

    if (LTXC::Core::TesterBusIf().isSimMode() ||
       (getSerialNumber(slot) == "") ||
       (getSerialNumber(slot) == "0")) {
       buff2 << calDir << "Thctl_slot_" << slot << ".xml";
    }
    else {
       buff2 << calDir << "Thctl_SN_" <<  getSerialNumber(slot) << ".xml" ;
    }
#if defined(DEBUG_PRINT)
    cout << "Using cal file:  " << buff2.str() << endl;
#endif
    retval = buff2.str();  // Avoid valgrind errors.
    return retval;
  }
}

bool ThctlInstrCal::isValid() const
{
  // Return true if cal data are valid.  For THCTL, this means simply that
  // the cal file is present.
  std::string filename = FilePath(m_slot);
#if 0
  cout << "Thctl calfile name = " << filename << endl;
#endif

  struct stat buf;
  memset(&buf, 0, sizeof(buf));  // Avoid valgrind errors.
  int statval = stat(filename.c_str(), &buf);
  if ((statval == 0) && (S_ISREG(buf.st_mode))) {
#if 0
  cout << "Thctl calfile was found." << endl;
#endif
   return true;
  }
#if 0
  cout << "Thctl calfile was not found." << endl;
#endif
  return false;
}

double ThctlInstrCal::getCalDataRevision() const
{
  return _CalDataRevision;
}
