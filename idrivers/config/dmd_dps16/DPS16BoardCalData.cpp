/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//
// DPS16BoardCalData.cpp
// 
// This class exists to provide the "isValid" method.  The actual DPS16 cal
// data are available through the legacy interface in the DMD services layer.
// 

//#define CHARACTERIZER_DEBUG

#include "services/CSCDps16CalContainer.h"

#include <mutex>
#include <memory>
#include "DPS16BoardCalData.h"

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
DPS16BoardCalData &DPS16BoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
#if 0
  // Not future-proof, so this check is disabled.
  using namespace std;
  if ((info.getName().find("LTXC_PHX_DPS16") == string::npos) && 
      (info.getName().find("LTXC_DMD_DPS16") == string::npos))
    COSMOS_THROW(Cosmos::RuntimeError, "DPS16BoardCalData::reference() error",
                 "Instrument is not a DPS16 instrument: " + info.getName());
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  DPS16BoardCalData *mycal(dynamic_cast<DPS16BoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new DPS16BoardCalData(info);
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

DPS16BoardCalData::DPS16BoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

DPS16BoardCalData::~DPS16BoardCalData()
{
}

static std::unique_ptr<CSCDps16CalContainer> getDps16CalContainer(unsigned int slot)
{
  std::unique_ptr<CSCDps16CalContainer> dps16(new CSCDps16CalContainer(slot));
  return dps16;
}

// The strategy for isValid() is to read a known resistor value from the cal
// EEPROM.  If the value is approximately correct, then we conclude all the
// cal data are present in EEPROM (i.e. EEPROM is not blank / empty).
bool DPS16BoardCalData::isValid() const
{
  int slot = getInstrInfo().getSlotId();
  std::unique_ptr<CSCDps16CalContainer> myDps16 = getDps16CalContainer(slot);
  myDps16->readCal();
  double rVal[4];
  //                     3ohm     30ohm    3K       30K
  myDps16->getNistRref( rVal[0], rVal[1], rVal[2], rVal[3] );

  // Set loose limits for the resistor value:  we just want to know if there
  // is a real value stored for the 30K ohm resistor.
  double const lowLimit = 28000.0;
  double const hiLimit  = 32000.0;
  if ((rVal[3] > lowLimit) && (rVal[3] < hiLimit))
    return true;

#ifdef CHARACTERIZER_DEBUG
  cout << "Expected R = 30K, actual was " << rVal[3] << endl;
#endif
  return false;
}

double DPS16BoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

