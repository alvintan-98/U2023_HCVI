//
// PD1CalData.cpp
// 
// The classes declared here provide access to the calibration data
// for one PD1 board through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG

#include "PD1CalData.h"
#include "PD1Instrument.h"

#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace LTXC::PD;

namespace {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  double const calDataRevision(0.1);

  Core::CalData::Attribute const aFmtPerPin   (Core::InstrCal::getFormatAttrName(), "per pin");
  Core::CalData::Attribute const aFmtPerVrange(Core::InstrCal::getFormatAttrName(), "per vrange");
  Core::CalData::Attribute const aFmtPerLoad  (Core::InstrCal::getFormatAttrName(), "per load");
  Cosmos::PooledString const vrangeNames("r2p5V,r5V,r10V,r20V");
  Cosmos::PooledString const loadNames("continuity,leakage");
//  double const vrangeValues[RANGEV_MAX] = {2.5, 5.0, 10.0, 20.0};

  double const CalCoeffDefaultl[Core::InstrCal::COEFF_MAX] = {0.0, 1.0, 0.0, 0.0};
  Cosmos::ConstArrayOfDouble const CalCoeffDefault(CalCoeffDefaultl, Core::InstrCal::COEFF_MAX, false);

  double const LoadResistorDefault[LOAD_MAX] = {1e3, 499e3}; // resistor default per load
}

// singleton instantiation method.
PDCalData &PDCalData::reference(Core::InstrumentInfo const &info, int calMode, bool isForceReload)
{
  if (!dynamic_cast<Phoenix::PD1Instrument*>(&info.getInstr()) &&
      !dynamic_cast<Phoenix::PD2Instrument*>(&info.getInstr()))
    COSMOS_THROW(Cosmos::RuntimeError, "PDCalData::reference() error",
                 "Instrument is not a PD1 instrument: " + info.getName());

  std::lock_guard<std::recursive_mutex> lock(mtx());
  PDCalData *mycal(dynamic_cast<PDCalData *>(findCalTable(info.getSlotId())));
  bool changed(true);
  if (!mycal)
    mycal = new PDCalData(info);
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

double PDCalData::getCalDataRevision() const
{
  return calDataRevision;
}

PDCalData::PDCalData(Core::InstrumentInfo const &iInfo): 
  InstrCal(iInfo),
  ppmu(branchList())
{
  finalizeConstruction();
}

PDCalData::~PDCalData()
{
}

PDCalData::Ppmu::Ppmu(Core::InstrCal::Characterizer::List &parent) :
  Core::InstrCal::Branch(parent, "Ppmu"),
  fv      (branchList(), "FV",       CalCoeffDefault,
           aFmtPerLoad, LOAD_MAX,
           Core::InstrCal::nullProgrammer(), loadNames),
  fvHv    (branchList(), "FVHV",     CalCoeffDefault),
  mv      (branchList(), "MV",       CalCoeffDefault,
           aFmtPerPin,  MAX_VI_CHANNELS_PER_BOARD_PD1, aFmtPerVrange, RANGEV_MAX,
           Core::InstrCal::nullProgrammer(), vrangeNames),
  resistor(branchList(), "Resistor", LoadResistorDefault,
           aFmtPerPin,  MAX_VI_CHANNELS_PER_BOARD_PD1, aFmtPerLoad,   LOAD_MAX,
           Core::InstrCal::nullProgrammer(), loadNames)
{
}
