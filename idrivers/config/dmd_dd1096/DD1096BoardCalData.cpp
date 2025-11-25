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
// DD1096BoardCalData.cpp
// 
// This class exists to provide the "isValid" method.  The actual DD1096 cal
// data are available through the legacy interface in the DMD services layer.
// 

//#define CHARACTERIZER_DEBUG

#include <mutex>
#include "DD1096BoardCalData.h"
#include "DD1096Instrument.h"

#include "services/CSCRM_ServicesResMapInterfaceImpl.h"
#include "services/DPIN96Type.h"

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
DD1096BoardCalData &DD1096BoardCalData::reference(const Core::InstrumentInfo &info, int calMode)
{
#if 0
  // Not future-prooof, so this check is disabled.
  using namespace std;
  if ((info.getName().find("LTXC_PHX_DD1096_32") == string::npos) && 
      (info.getName().find("LTXC_PHX_DD1096_64") == string::npos) && 
      (info.getName().find("LTXC_DMD_DD1096_32") == string::npos) && 
      (info.getName().find("LTXC_DMD_DD1096_64") == string::npos))
    COSMOS_THROW(Cosmos::RuntimeError, "DD1096BoardCalData::reference() error",
                 "Instrument is not a DD1096 instrument: " + info.getName());
#endif

  std::lock_guard<std::recursive_mutex> lock(mtx());
  DD1096BoardCalData *mycal(dynamic_cast<DD1096BoardCalData*>(findCalTable(info.getSlotId())));
  bool modeChanged(true);
  if (!mycal)
    mycal = new DD1096BoardCalData(info);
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

DD1096BoardCalData::DD1096BoardCalData(const Core::InstrumentInfo &info) :
      Core::InstrCal(info)
{
  finalizeConstruction();
}

DD1096BoardCalData::~DD1096BoardCalData()
{
}

static CSCDPIN96CardImp * newDpin96CardImp(unsigned int uiSlot)
{
    CSCDPIN96CardImp* dpin96(0);
    CSCInstrumentType *InstrumentType = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getInstrumentTypePtr( csc::keInstrumentType_DPin96 );
    CSCDPIN96Type* dpin96Type = (CSCDPIN96Type*) InstrumentType;

    dpin96 = dpin96Type->getDpin96CardImpBySlot(uiSlot);

    return dpin96;
}

bool DD1096BoardCalData::isValid() const
{
  int slot = getInstrInfo().getSlotId();
  CSCDPIN96CardImp* myDpin96 = newDpin96CardImp(slot);
  if (myDpin96 == 0) {
    std::ostringstream msg;
    msg << "slot " << slot << " does not have DPIN96 installed.  " 
      << __FILE__ << " line " << __LINE__ ;
    COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
  }

  //Get NVM object pointer from cardImp
  CSCSDPIN96Nvm *myNvm = myDpin96->getNvm();
  if (myNvm == 0) {
    std::ostringstream msg;
    msg << "slot " << slot << " does not have a Cal data struct.  " 
      << __FILE__ << " line " << __LINE__ ;
    COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
  }

  //Create cal container and fill it
  using namespace CSC::DMD::CalManager;
  Slot2SlotCalStruct cal;
  myNvm->getSlot2SlotCalData(cal);  //stuff data structure
  bool crcValid = cal.isCRCValid();

  // needsUpdate comes from Core::InstrCal.  crcValid comes from DPIN96 cal.
  return ((!needsUpdate()) && crcValid) ;
}

double DD1096BoardCalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

