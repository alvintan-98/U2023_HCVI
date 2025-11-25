/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This class is a generic skeleton Caldata class for HSIO.  It exists to
// provide the "isValid" method.  The actual instrument cal data are available
// through the HsioBoardCalData class.

#include <mutex>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <memory>
#include "HsioInstrCal.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "corelib/caldata/CalFile.h"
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
HsioInstrCal &HsioInstrCal::reference(
    const Core::InstrumentInfo& info, int calMode)
{
  std::lock_guard<std::recursive_mutex> lock(mtx());
  HsioInstrCal *mycal(dynamic_cast<HsioInstrCal*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new HsioInstrCal(info);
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

HsioInstrCal::HsioInstrCal(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
    , m_slot(info.getSlotId())
{
  finalizeConstruction();
}

HsioInstrCal::~HsioInstrCal()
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
    ostringstream buff;
    static std::string retval;

    std::string calDir;
    Cosmos::CapArea::rootArea("")->getS("TesterBus.CalDir", calDir);
    if (calDir.empty()) calDir = "./"; // Not set, put in local directory which supports parallel builds.
    else if (calDir[calDir.size()-1] != '/') calDir +="/";

    if (LTXC::Core::TesterBusIf().isSimMode() ||
       (getSerialNumber(slot) == "") ||
       (getSerialNumber(slot) == "0")) {
       buff << calDir << "HsioXslot_" << slot << ".xml";
    }
    else {
       buff << calDir << "HsioXsn_" <<  getSerialNumber(slot) << ".xml" ;
    }
#if defined(DEBUG_PRINT)
    cout << "Using cal file:  " << buff.str() << endl;
#endif
    retval = buff.str();  // Avoid valgrind errors.
    return retval;
  }
}

bool HsioInstrCal::isValid() const
{
  // Return true if cal data are valid.  For HSIO, this means simply that
  // the cal file is present.
  std::string filename = FilePath(m_slot);

  struct stat buf;
  int statval = stat(filename.c_str(), &buf);
  if ((statval == 0) && (S_ISREG(buf.st_mode))) {

    bool isCalValid(true);
    std::shared_ptr<Core::CalData> calData(new Core::CalData()); // Create a new CalData object to access.
    calData->setContainer(new Core::CalFile(filename));

    calData->load();

    isCalValid &= isValidXferCal(calData.get());
    isCalValid &= isValidLapisLvds(calData.get());
    isCalValid &= isValidPlutoDAC(calData.get());
    isCalValid &= isValidLevel(calData.get());
    isCalValid &= isValidPpmuMI(calData.get());
    isCalValid &= isValidPpmuFI(calData.get());
    isCalValid &= isValidPpmuIClamp(calData.get());
    isCalValid &= isValidPpmuMV(calData.get());
    isCalValid &= isValidPpmuFV(calData.get());
    isCalValid &= isValidPpmuVClamp(calData.get());

    return isCalValid;
  }

  return false;
}

double HsioInstrCal::getCalDataRevision() const
{
  return _CalDataRevision;
}

bool HsioInstrCal::isValidCheck(Core::CalData *calData, std::string& branch, int channel, std::string& fullName, int subChannel) const
{
    bool validStatus(false);
    bool updateStatus(false);
    bool finalStatus(false);
    bool doesExist(false);

    doesExist = calData->root().find(branch.c_str());
    if (doesExist)
        doesExist = calData->root().find(branch.c_str())->find(channel);
    if (doesExist)
        doesExist = calData->root().find(branch.c_str())->find(channel)->find(fullName.c_str());
    if (doesExist)
        doesExist = calData->root().find(branch.c_str())->find(channel)->find(fullName.c_str())->find(subChannel);

    if(!doesExist) {
#if 0
        std::cout << branch << "." << fullName << ".Ch" << channel << ".SubCh" << subChannel << " Does NOT exist " << std::endl;
#endif
        return false;
    }

    validStatus = calData->root()[branch.c_str()][channel][fullName.c_str()][subChannel].isValid(HSIO_CAL_EXP_DAYS_LIMIT); //cal not older than 180 days
    updateStatus = calData->root()[branch.c_str()][channel][fullName.c_str()][subChannel].needsUpdate(Core::CalData::Element::AnyValue); //cal is update marked except as inactive 
    finalStatus = !updateStatus && validStatus;

#if 0
    if(!finalStatus)
        std::cout << branch << "." << fullName << ".Ch" << channel << ".SubCh" << subChannel << " Valid State is " << finalStatus << std::endl;
#endif

    return finalStatus;
}

bool HsioInstrCal::isValidXferCal(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt032");
    std::string sectionName("xferCal");
    std::string subName("Resistor");
    std::string dot(".");
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};
    std::vector<std::string> rangesIResistors = {"r32ma", "r8ma", "r2ma", "r500ua"};

    for (std::vector<std::string>::iterator it = nameGainOffset.begin(); it != nameGainOffset.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        validStatus &= isValidCheck(calData, blockFmt, 0, fullName);
    }

    for (std::vector<std::string>::iterator it = rangesIResistors.begin(); it != rangesIResistors.end(); ++it) {

        std::string fullName =  sectionName + dot + subName + dot + *it;
        validStatus &= isValidCheck(calData, blockFmt, 0, fullName);
    }

    return validStatus;
}

bool HsioInstrCal::isValidLapisLvds(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt016");
    std::string sectionName("lapisLvds");
    std::string dot(".");
    std::vector<std::string> subNames = {"EyeIn", "EyeOut", "EyeIn64G", "EyeOut64G"};

    for (std::vector<std::string>::iterator it = subNames.begin(); it != subNames.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        for (int chIdx = 0; chIdx < 2; ++chIdx)
            validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
    }

    return validStatus;
}

bool HsioInstrCal::isValidPlutoDAC(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt008");
    std::string sectionName("plutoDAC");

    std::string fullName =  sectionName;
    for (int chIdx = 0; chIdx < 4; ++chIdx)
        validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);

    return validStatus;
}

bool HsioInstrCal::isValidLevel(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt004");
    std::string sectionName("level");
    std::string dot(".");
    std::vector<std::string> subNames = {"Voda", "VcTerm", "Vswing", "Vshiftn", "Vshiftp"};
    std::vector<std::string> subNamesVih = {"vih", "vih1V8"};

    for (std::vector<std::string>::iterator it = subNames.begin(); it != subNames.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        for (int chIdx = 0; chIdx < 8; ++chIdx)
            validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
    }

    //vih and vih1V8 are a special cases since there are sub section for each channel
    for (std::vector<std::string>::iterator it = subNamesVih.begin(); it != subNamesVih.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        for (int chIdx = 0; chIdx < 8; ++chIdx) {
            for (int subChIdx = 0; subChIdx < 17; ++subChIdx)
                validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName, subChIdx);
        }
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuMI(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.MI");
    std::string dot(".");
    std::vector<std::string> iRanges = {"rg32ma", "rg8ma", "rg8ua"};
    std::vector<std::string> subNames = {"Pos", "Neg", "Cmrr"};
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator iRng = iRanges.begin(); iRng != iRanges.end(); ++iRng) {
        for (std::vector<std::string>::iterator nPosNegCmrr = subNames.begin(); nPosNegCmrr != subNames.end(); ++nPosNegCmrr) {
            for (std::vector<std::string>::iterator nGainOff = nameGainOffset.begin(); nGainOff != nameGainOffset.end(); ++nGainOff) {

                std::string fullName =  sectionName + dot + *iRng + dot + *nPosNegCmrr + dot + *nGainOff;
                for (int chIdx = 0; chIdx < 32; ++chIdx)
                    validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
            }
        }
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuFI(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.FI");
    std::string dot(".");
    std::vector<std::string> iRanges = {"rg32ma", "rg8ma"};
    std::vector<std::string> subNames = {"Pos", "Neg"};
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator iRng = iRanges.begin(); iRng != iRanges.end(); ++iRng) {
        for (std::vector<std::string>::iterator nPosNegCmrr = subNames.begin(); nPosNegCmrr != subNames.end(); ++nPosNegCmrr) {
            for (std::vector<std::string>::iterator nGainOff = nameGainOffset.begin(); nGainOff != nameGainOffset.end(); ++nGainOff) {

                std::string fullName =  sectionName + dot + *iRng + dot + *nPosNegCmrr + dot + *nGainOff;
                for (int chIdx = 0; chIdx < 32; ++chIdx)
                    validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
            }
        }
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuIClamp(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.IClamp");
    std::string dot(".");
    std::vector<std::string> iRanges = {"rg32ma", "rg8ma"};
    std::vector<std::string> subNames = {"Hi", "Lo"};
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator iRng = iRanges.begin(); iRng != iRanges.end(); ++iRng) {
        for (std::vector<std::string>::iterator nHiLo = subNames.begin(); nHiLo != subNames.end(); ++nHiLo) {
            for (std::vector<std::string>::iterator nGainOff = nameGainOffset.begin(); nGainOff != nameGainOffset.end(); ++nGainOff) {

                std::string fullName =  sectionName + dot + *iRng + dot + *nHiLo + dot + *nGainOff;
                for (int chIdx = 0; chIdx < 32; ++chIdx)
                    validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
            }
        }
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuMV(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.MV");
    std::string dot(".");
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator it = nameGainOffset.begin(); it != nameGainOffset.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        for (int chIdx = 0; chIdx < 32; ++chIdx)
            validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuFV(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.FV");
    std::string dot(".");
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator it = nameGainOffset.begin(); it != nameGainOffset.end(); ++it) {

        std::string fullName =  sectionName + dot + *it;
        for (int chIdx = 0; chIdx < 32; ++chIdx)
            validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
    }

    return validStatus;
}

bool HsioInstrCal::isValidPpmuVClamp(Core::CalData *calData) const
{
    bool validStatus(true);
    std::string blockFmt("fmt001");
    std::string sectionName("Ppmu.VClamp");
    std::string dot(".");
    std::vector<std::string> subNames = {"Hi", "Lo"};
    std::vector<std::string> nameGainOffset = {"Gain", "Offset"};

    for (std::vector<std::string>::iterator nHiLo = subNames.begin(); nHiLo != subNames.end(); ++nHiLo) {
        for (std::vector<std::string>::iterator nGainOff = nameGainOffset.begin(); nGainOff != nameGainOffset.end(); ++nGainOff) {

            std::string fullName =  sectionName + dot + *nHiLo + dot + *nGainOff;
            for (int chIdx = 0; chIdx < 32; ++chIdx)
                validStatus &= isValidCheck(calData, blockFmt, chIdx, fullName);
        }
    }

    return validStatus;
}