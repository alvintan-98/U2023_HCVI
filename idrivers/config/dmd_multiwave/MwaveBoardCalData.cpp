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
// MwaveBoardCalData.cpp
// 
// This class exists to provide the "isValid" method.  The actual Mwave cal
// data are available through the legacy interface in the DMD services layer.
// 

//#define CHARACTERIZER_DEBUG

#include "services/CInstrumentManager.h"
#include "services/CSCRM_ServicesResMapInterfaceImpl.h"

#include "type/CSCMultiWaveSuperType.h"
#include "card/CSCMultiWaveEightCard.h"
#include "card/CSCMultiWaveEightEEPROM.h"

#include <mutex>
#include <memory>
#include "MwaveBoardCalData.h"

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
MwaveBoardCalData &MwaveBoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
#if 0
  // Not future-prooof, so this check is disabled.
  using namespace std;
  if ((info.getName().find("LTXC_PHX_MULTIWAVE") == string::npos) && 
      (info.getName().find("LTXC_DMD_MULTIWAVE") == string::npos))
    COSMOS_THROW(Cosmos::RuntimeError, "MwaveBoardCalData::reference() error",
                 "Instrument is not a Multiwave instrument: " + info.getName());
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  MwaveBoardCalData *mycal(dynamic_cast<MwaveBoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new MwaveBoardCalData(info);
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

MwaveBoardCalData::MwaveBoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

MwaveBoardCalData::~MwaveBoardCalData()
{
}

static CSCMultiWaveEightCard *getMwaveCardImp(unsigned int slot)
{
  CSCInstrumentManager *pIManager = 0;
  pIManager = CSCInstrumentManager::getIMInstance();
  CSCInstrumentType *pInstrumentType = 0;
  CSCMultiWaveEightSuperType *instType = 0;
  CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
  pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_MULTI_WAVE );
  instType = dynamic_cast<CSCMultiWaveEightSuperType *>(pInstrumentType);

  if (!instType) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCVIS16Type available!", "");
  }

  CSCMultiWaveEightCard *vis16brd = instType->getCardImpBySlot(slot);
  if (!vis16brd) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCMultiWaveEightCard available!", "");
  }

  return vis16brd;
}

bool MwaveBoardCalData::isValid() const
{
  int slot = getInstrInfo().getSlotId();
  CSCMultiWaveEightCard *myMwave = getMwaveCardImp(slot);
  // Set loose limits for the resistor value:  we just want to know if there
  // is a real value stored for the 1M ohm resistor.
  double const lowLimit = 4000.0;
  double const hiLimit = 6000.0;
  // Per comment in CSCMultiWaveEightEEPROM.cpp, the signal / channel num is
  // ignored.
  unsigned int const signal = 0;
  double const prec = 16384.0;  // this const applies only to cal resistors <= 50K
  unsigned int iValue = 0;
  // R5k is the 5K ohm resistor.
  //unsigned long resType = multiwave::cal::restype_t(R5k);
  unsigned int const pos = 2;  // R5k==2, see CSCMultiWaveEightCardCALV1::writeCalResistorDataToEeprom
  myMwave->eeprom()->getCalResistor(signal, pos, iValue);	
  double resValue5K = iValue / prec;
  if ((resValue5K > lowLimit) && (resValue5K < hiLimit))
    return true;

  return false;
}

double MwaveBoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

