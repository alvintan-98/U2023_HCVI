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
// HDVIBoardCalData.cpp
// 
// This class exists to provide the "isValid" method.  The actual HDVI cal
// data are available through the legacy interface in the DMD services layer.
// 

//#define CHARACTERIZER_DEBUG

#include "services/CInstrumentManager.h"
#include "services/CSCRM_ServicesResMapInterfaceImpl.h"
#include "services/CSCHDVIType.h"
#include "XDB/DMD/derived/registers/HDVI.h"


#include <mutex>
#include <memory>
#include "HDVIBoardCalData.h"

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
HDVIBoardCalData &HDVIBoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
#if 0
  // Not future-prooof, so this check is disabled.
  using namespace std;
  if ((info.getName().find("LTXC_PHX_HDVI") == string::npos) && 
      (info.getName().find("LTXC_DMD_HDVI") == string::npos))
    COSMOS_THROW(Cosmos::RuntimeError, "HDVIBoardCalData::reference() error",
                 "Instrument is not a HDVI instrument: " + info.getName());
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  HDVIBoardCalData *mycal(dynamic_cast<HDVIBoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new HDVIBoardCalData(info);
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

HDVIBoardCalData::HDVIBoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

HDVIBoardCalData::~HDVIBoardCalData()
{
}

static CSCHDVICardImpl* getHdviCardImp(unsigned int slot)
{
  CSCInstrumentManager *pIManager = 0;
  pIManager = CSCInstrumentManager::getIMInstance();
  CSCInstrumentType *pInstrumentType = 0;
  CSCHDVIType *instType = 0;
  CSCRM_ServicesResMapInterfaceImpl* pResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
  pInstrumentType = pResMapIfImpl->getInstrumentTypePtr( csc::keInstrumentType_HDVI );
  instType = dynamic_cast<CSCHDVIType *>(pInstrumentType);

  if (!instType) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCHDVIType instance available!", "");
  }

  CSCHDVICardImpl* hdviBrd =  instType->getCardImpBySlot(slot);
  if (!hdviBrd) {
    COSMOS_THROW(Cosmos::RuntimeError, "No CSCHDVICardImpl available!", "");
  }

  return hdviBrd;
}


// Read the selected cal value from HDVI cal flash EEPROM.
// Cloned from CSCHDVITaskBase.cpp.
static unsigned long ReadFlashFactor(CSCHDVICardImpl *hdviBrd,
  int iBlock, int iChannel, unsigned long ulHexCalPos)
{
  using namespace LTXC::DMD_HDVI::DMD::HDVI;
  unsigned long ulBaseAddr,ulReadValue;
  int iTimeout;

  if((iBlock<0)||(iBlock>1))
  {
    COSMOS_THROW(Cosmos::RuntimeError, "ReadFlashFactor: HDVI Flash Write Error: Wrong memory block.", "");
  }
  Cosmos::MicroSecDelay::wait(100000);
  // select right block in flash
  hdviBrd->writeReg(CSCHDVI::REGDEF::CSCHDVI_IC_MemoryBankSelect, (unsigned int)iBlock);

  iTimeout = 5000;
  //CSCHDVI_IC_ICSTATUS2 = 0x800014;
  ulReadValue = hdviBrd->readReg(CSCHDVI_IC_ICSTATUS2);
  while(((ulReadValue & 0x1) != 0x0)&&(iTimeout>0))
  {
    Cosmos::MicroSecDelay::wait(5000);
    iTimeout--;
    ulReadValue = hdviBrd->readReg(CSCHDVI_IC_ICSTATUS2);
  }

  if((iChannel<0)||(iChannel>127)) // 127 is the physical end of the memory block, so not the max number of channel is used here.
  {
    COSMOS_THROW(Cosmos::RuntimeError, "ReadFlashFactor: HDVI Flash Read Error: Wrong channel number.", "");
  }

  // calculate right memory position
  ulBaseAddr = 0xA00000 |(iChannel<<10) | ulHexCalPos;  // create address of flash memory position

  ulReadValue = hdviBrd->readReg(ulBaseAddr);
  Cosmos::MicroSecDelay::wait(100000);

  return ulReadValue;  // done.
}

// Read saved cal status word from HDVI cal EEPROM.  Per explanation from Niek
// Colijn, 0 == valid cal, 2 == invalid.
// Cloned from CSCHDVITaskBase.cpp.
// Return value:
//    true  - cal data are valid
//    false - cal data missing, invalid, or cal failed
static bool readCalStatusFromFlash(CSCHDVICardImpl *hdviBrd)
{
  using namespace CSCHDVI;

	unsigned long ulTableFactor = 0x0;  // cal status word
  unsigned long lStatusValue = ReadFlashFactor(hdviBrd, 1, 0, ulTableFactor);

  return (lStatusValue == 0) ? true : false;
}

bool HDVIBoardCalData::isValid() const
{
  //using namespace multiwave::cal;

  int slot = getInstrInfo().getSlotId();
  CSCHDVICardImpl *hdviBrd = getHdviCardImp(slot);
  // pointer for direct access to the cal dataset

  bool calStatus = readCalStatusFromFlash(hdviBrd);
#if CHARACTERIZER_DEBUG
  cout << "calStatus = " << calStatus << endl;
#endif
  if (calStatus)
    return true;

  return false;
}

double HDVIBoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

