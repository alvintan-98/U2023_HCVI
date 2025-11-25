/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//
// TcalFBCalData.cpp
// 
// The classes declared here provide access to the calibration data
// for MP1 timing cal fingerboard(s) through the Unison XML infrastructure
// 

//#define CHARACTERIZER_DEBUG

#include "MP1_TcalFB_CalData.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"

#include <iomanip>
#include <mutex>

using namespace LTXC;
using namespace PHX_MP1;

namespace /*unnamed*/ {
  // Singleton pattern for thread safety and destruction safety:
  std::recursive_mutex &mtx() {
    static std::recursive_mutex *instance(new std::recursive_mutex);
    return *instance;
  }

  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  const double _CalDataRevision (0.1);

  const Core::CalData::Attribute aFmtPerNode  (Core::InstrCal::getFormatAttrName(), "per node");

  double const FactoryCalLevelsDefault_carray[NUM_CAL_NODES] =      { 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5 };
  double const FactoryCalGroupOffsetDefault_carray[NUM_CAL_NODES] = { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 };

  Cosmos::ConstArrayOfDouble const FactoryCalLevelsDefault     (FactoryCalLevelsDefault_carray,      NUM_CAL_NODES, false);
  Cosmos::ConstArrayOfDouble const FactoryCalGroupOffsetDefault(FactoryCalGroupOffsetDefault_carray, NUM_CAL_NODES, false);
}; // end unnamed namespace

// Singleton instantiation method.
// Note that the first arg is InstrumentModule, not InstrumentInfo.  That's
// because the object being calibrated is a fingerboard, not an instrument.
MP1_TcalFB_CalData &MP1_TcalFB_CalData::reference(const LTXC::Core::InstrumentModule &module, int calMode)
{
	const Core::InstrumentInfo &info = module.getInstrInfo();
	if (!dynamic_cast<LTXC::CommonSys::FingerChickletModule *>(const_cast<LTXC::Core::InstrumentModule *>(&module))) 
		COSMOS_THROW(Cosmos::RuntimeError, "MP1_TcalFB_CalData::reference() error", 
					 ("Instrument is not a TCal Fingerboard: "+info.getName()));

	std::lock_guard<std::recursive_mutex> lock(mtx());
	MP1_TcalFB_CalData *mycal(dynamic_cast<MP1_TcalFB_CalData*>(findCalTable(info.getSlotId())));
	bool modeChanged(true);
	if (!mycal)
		mycal = new MP1_TcalFB_CalData(info);
	else {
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

double MP1_TcalFB_CalData::getCalDataRevision() const
{
  return _CalDataRevision;
}

MP1_TcalFB_CalData::MP1_TcalFB_CalData(const Core::InstrumentInfo &iInfo):
	  InstrCal(iInfo)
  , factoryCal(branchList())
{
	finalizeConstruction();
}

MP1_TcalFB_CalData::~MP1_TcalFB_CalData()
{
}



MP1_TcalFB_CalData::FactoryCal::FactoryCal(Core::InstrCal::Characterizer::List &parent)
	: Core::InstrCal::Branch(parent, "FactoryCal")
  , levels         (branchList(), "Levels", FactoryCalLevelsDefault, aFmtPerNode, NUM_CAL_NODES)
  , groupOffset    (branchList(), "GroupOffset",   FactoryCalGroupOffsetDefault, aFmtPerNode, NUM_CAL_NODES)
{
}

