/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//
// PADPs1CalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one PADPS1 board through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG

#include "PADps1CalData.h"
#ifdef RELEASE_U5X
#include "config/xseries_padps1/PADps1Instrument.h"
#endif
#include "XDB/Xseries/derived/registers/PADPS1.h"
#include <mutex>

using namespace LTXC;
using namespace LTXC::PADPS1;
using namespace LTXC::XSeries_PADPS1::BIG::PADPS1;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  double const calDataRevision(0.1);

  Core::CalData::Attribute const aFmtPerPin    (Core::InstrCal::getFormatAttrName(), "per pin");
  Core::CalData::Attribute const aFmtPerIrange (Core::InstrCal::getFormatAttrName(), "per irange");
  Core::CalData::Attribute const aFmtPerMVrange(Core::InstrCal::getFormatAttrName(), "per mvrange");
  Core::CalData::Attribute const aFmtPerFVrange(Core::InstrCal::getFormatAttrName(), "per fvrange");
  Cosmos::PooledString const irangeNames("r2p5uA,r5uA,r50uA,r500uA,r5mA,r50mA,r1A");
  Cosmos::PooledString const mvrangeNames("r2V,r4V,r8V,r16V");
  Cosmos::PooledString const fvrangeNames("r4V,r8V,r16V");

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_GO_MAX] = {0.0, 1.0};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_GO_MAX, false);
}

// singleton instantiation method.
PADps1CalData &PADps1CalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
#ifdef RELEASE_U5X
  if (!dynamic_cast<Xseries::PADps1Instrument*>(&info.getInstr()))
    COSMOS_THROW(Cosmos::RuntimeError, "PADps1CalData::reference() error",
                 "Instrument is not a PADPS1 instrument: " + info.getName());

#endif
  std::lock_guard<std::recursive_mutex> lock(mtx());
  PADps1CalData *mycal(dynamic_cast<PADps1CalData *>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new PADps1CalData(info);
  else {
    if (PREVIOUS_CALMODE == calMode)
      calMode = mycal->getCalMode();
    changed = (mycal->getCalMode() != calMode);
  }

  if (changed || isForceReload) { // <Re>load cal to enter selected calMode.
    mycal->load(calMode); // Read and fill calData structure.
#ifdef CHARACTERIZER_DEBUG
    std::cout<<std::endl;
    mycal->displayInfo(std::cout);
    std::cout<<std::endl;
#endif
  }
  return *mycal;
}

double PADps1CalData::getCalDataRevision() const
{
  return calDataRevision;
}

PADps1CalData::PADps1CalData(Core::InstrumentInfo const &iInfo): 
  InstrCal(iInfo),
  mv(branchList(), "MV", CalCoeffDefault, aFmtPerPin, MAX_RESOURCES_PER_BOARD_PADPS1, aFmtPerMVrange, RANGEMV_MAX, Core::InstrCal::nullProgrammer(), mvrangeNames),
  mi(branchList(), "MI", CalCoeffDefault, aFmtPerPin, MAX_RESOURCES_PER_BOARD_PADPS1, aFmtPerIrange,  RANGEI_MAX,  Core::InstrCal::nullProgrammer(), irangeNames),
  fv(branchList(), "FV", CalCoeffDefault, aFmtPerPin, MAX_RESOURCES_PER_BOARD_PADPS1, aFmtPerFVrange, RANGEFV_MAX, Core::InstrCal::nullProgrammer(), fvrangeNames),
  fi(branchList(), "FI", CalCoeffDefault, aFmtPerPin, MAX_RESOURCES_PER_BOARD_PADPS1, aFmtPerIrange,  RANGEI_MAX,  Core::InstrCal::nullProgrammer(), irangeNames)
{
  finalizeConstruction();
}

PADps1CalData::~PADps1CalData()
{
}
