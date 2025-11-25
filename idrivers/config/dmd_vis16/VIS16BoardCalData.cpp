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
// VIS16BoardCalData.cpp
// 
// This class exists to provide the "isValid" method.  The actual VIS16 cal
// data are available through the legacy interface in the DMD services layer.
// 

//#define CHARACTERIZER_DEBUG

#include "VIS16Type.h"
#include "CInstrumentManager.h"
#include "CSCRM_ServicesResMapInterfaceImpl.h"

#include <mutex>
#include <memory>
#include "VIS16BoardCalData.h"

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
VIS16BoardCalData &VIS16BoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
#if 0
  // Not future-prooof, so this check is disabled.
  using namespace std;
  if ((info.getName().find("LTXC_PHX_VIS16") == string::npos) && 
      (info.getName().find("LTXC_DMD_VIS16") == string::npos))
    COSMOS_THROW(Cosmos::RuntimeError, "VIS16BoardCalData::reference() error",
                 "Instrument is not a VIS16 instrument: " + info.getName());
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  VIS16BoardCalData *mycal(dynamic_cast<VIS16BoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new VIS16BoardCalData(info);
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

VIS16BoardCalData::VIS16BoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

VIS16BoardCalData::~VIS16BoardCalData()
{
}

static CSCVIS16CardImp *getVis16CardImp(unsigned int slot)
{
  CSCInstrumentManager *pIManager = 0;
  pIManager = CSCInstrumentManager::getIMInstance();
  CSCInstrumentType *pInstrumentType = 0;
  CSCVIS16Type *instType = 0;
  CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
  pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_VIS16 );
  instType = dynamic_cast<CSCVIS16Type *>(pInstrumentType);

  if (!instType) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCVIS16Type available!", "");
  }

  CSCVIS16CardImp *vis16brd = instType->getCardImp(slot);
  if (!vis16brd) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCVIS16CardImp available!", "");
  }

  return vis16brd;
}

bool VIS16BoardCalData::isValid() const
{
  unsigned const ALL_VIS16_CH = 0x000fffff;

  int slot = getInstrInfo().getSlotId();
  CSCVIS16CardImp *myVis16 = getVis16CardImp(slot);
  myVis16->loadCalValues(ALL_VIS16_CH);
  double resValue1M = 0;
  // Set loose limits for the resistor value:  we just want to know if there
  // is a real value stored for the 1M ohm resistor.
  double const lowLimit = 0.9e+6;
  double const hiLimit = 1.1e+6;
  // CalR6 is the 1M ohm resistor.
  myVis16->getResistorCalValue(vis16::CalR6, resValue1M);
  if ((resValue1M > lowLimit) && (resValue1M < hiLimit))
    return true;

  return false;
}

double VIS16BoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

