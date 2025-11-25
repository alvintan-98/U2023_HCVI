//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_write.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb ppmu
#include "hb_ppmu_properties.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER* VIPM;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WRITE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;

	if (st.Task == UTL_VI_SET_CONFIG_INDEPENDENT_TASK)
	{
	}

	else if (st.Task == UTL_VI_SET_CONFIG_NO_MODE_TASK)
	{
	}

	else if (st.Task == UTL_VI_SET_CONFIG_WITH_MODE_TASK)
	{
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

	if (st.Task == UTL_VI_DISCONNECT_TASK)
	{
		for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); ++i_pins) 
		{
			int instance = (*i_pins).GetInstance();
			HBPPMUConnectPath->SetCache(instance, VI_DISCONNECTED);
			HBPPMUHsConnectMode->SetCache(instance, VI_MODE_LOCAL);
		}
	}

	else if (st.Task == UTL_VI_CONNECT_TASK)
	{
		utl_IPinMLIter i_pins;
		utl_IREnumM1DIter i_path(st.Path, i_pins);
		utl_IREnumM1DIter i_mode(st.HSMode, i_pins);
		for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) 
		{
			int instance = (*i_pins).GetInstance();

			VI_CONNECT_PATH const path((VI_CONNECT_PATH) *i_path);
			VI_CONNECT_MODE const mode((VI_CONNECT_MODE) *i_mode);

			// check redundancy
			if (!HBPPMUConnectPath->IsRedundant(instance, path) || !HBPPMUHsConnectMode->IsRedundant(instance, mode))
			{
				// cache
				HBPPMUConnectPath->SetCache(instance, path);
				HBPPMUHsConnectMode->SetCache(instance, mode);
			}
		}
	}

	else if (st.Task == UTL_VI_CONNECT_DZ_TASK)
	{
	}

//  utl_IPinMLIter i_pins;
//  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
//  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
//  switch (val.Task) {
//  case UTL_VI_DISCONNECT_TASK: {
//    // no scalar or redundancy check since there are no parameter
//    // get signal per pingroup (for this instrument only)
//    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//    try {
//      // turn off the gate 
//      instrument->pmu()->turnOff(sigrefID);
//      // open both sense and force loop
//      instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_DISCONNECT);
//
//      // Need to update the cache AFTER a successful write to the hw
//      for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//        int instance = (*i_pins).GetInstance();
//        PrConnectPath->SetCache(instance, VI_DISCONNECTED);
//        PrHsConnectMode->SetCache(instance, VI_MODE_LOCAL);
//      }
//    }
//    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
//
//    break;
//  }
//  case UTL_VI_CONNECT_TASK: {
//
//    UTL_RESOURCE_MANAGER const *const rsrcMgr(UTL_RESOURCE_MANAGER::instance());
//    UTL_RESOURCE_DSP_DESCRIPTOR const * const resourceDescriptor = static_cast<UTL_RESOURCE_DSP_DESCRIPTOR *>(
//      rsrcMgr->GetDescriptorByResourceType(rsrcMgr->GetResourceType(resourceTypeName)));
//
//    utl_IREnumM1DIter pathItr(val.Path, i_pins);
//    utl_IREnumM1DIter hsModeItr(val.HSMode, i_pins);
//      for (i_pins = pins.Begin(site); !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        bool const isNSide(resourceDescriptor->isNegativeSide(instance));
//
//        VI_CONNECT_PATH const path((VI_CONNECT_PATH) *pathItr);
//        VI_CONNECT_MODE const hsMode((VI_CONNECT_MODE) *hsModeItr);
//
//        // detect if any value is modified for a site
//        if (PrConnectPath->IsRedundant(instance, path) &&
//            PrHsConnectMode->IsRedundant(instance, hsMode))
//          continue; // nothing has changed, nothing to do for this pin
//
//          // Need to update the cache AFTER a successful write to the hw
//          PrConnectPath->SetCache(instance, path);
//          PrHsConnectMode->SetCache(instance, hsMode);
//      }
//    }
//    break;
//  }
//  case UTL_VI_CONNECT_DZ_TASK: {
//
//    // NOTE: since we need to know if a pin is a P or an N based on the instance number,
//    // we always need to iterate through each pin
//
//    utl_IREnumM1DIter lsModeItr(val.LSMode, i_pins);
//    UTL_DMDSites sites(instrument);
//    // get signal per pin
//    // loop through active sites and set DMD HW sites
//    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//      // iterate pins for a site
//      for (i_pins = pins.Begin(site); !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        VI_CONNECT_MODE const lsMode((VI_CONNECT_MODE) *lsModeItr);
//
//        // detect if any value is modified for a site
//        if (PrLsConnectMode->IsRedundant(instance, lsMode))
//          continue; // nothing has changed, nothing to do for this pin
//
//        csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//        try {
//          // program the connection on MWPPMU
//          setConnectLs(
//            instrument,
//            sigrefID,
//            lsMode);
//
//          // Need to update the cache AFTER a successful write to the hw
//          PrLsConnectMode->SetCache(instance, lsMode);
//        }
//        UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//          propMgr->GetPropertyName(VI_PR_LS_CONNECT_MODE), VIConnectModeS(lsMode))
//      }
//    }
//    break;
//  }
//  default:
//    break; // should never reach here thanks to Validate
//  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEI_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
//  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
//  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
//  bool redundant(true);
//  utl_IPinMLIter i_pins;
//  VIMeasureTypeM1D measTypes;
//  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
//  
//  switch (st.Task) {          
//  case UTL_VI_FORCEI_TASK:
//  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
//    FloatM1D vClampMins;
//    bool const isSameVClampMin(PrVClampMin->GetScalar(pins, vClampMins));
//    FloatM1D vClampMaxs;
//    bool const isSameVClampMax(PrVClampMax->GetScalar(pins, vClampMaxs));
//
//    if (isSameMeasType &&
//        isSameVClampMin &&
//        isSameVClampMax &&
//        st.Iforce.GetDataConfig() == SV_SCALAR_S &&
//        st.Irange.GetDataConfig() == SV_SCALAR_S)
//    {
//      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
//      bool isAnyValueModified(false);
//      double const & iForce(st.Iforce.GetScalarValue());
//      double const & iRange(st.Irange.GetScalarValue());
//      double const & vClampMin(vClampMins.GetScalarValue());
//      double const & vClampMax(vClampMaxs.GetScalarValue());
//      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
//      double actualIRange;
//      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//        return;
//
//      for (i_pins = pins.Begin(); !isAnyValueModified && !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        isAnyValueModified = !PrForceType->IsRedundant(instance, VI_FORCE_I) ||
//                             !PrIForce->IsRedundant(instance, iForce) ||
//                             !PrIForceRange->IsRedundant(instance, actualIRange);
//      }
//      if (!isAnyValueModified)
//	return; // nothing has changed, nothing to do
//
//      // get signal per pingroup (for this instrument only)
//      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//      try {
//        // Program the current force, range, and type for MWPPMU
//        if (!setCurrent(
//          instrument,
//          sigrefID,
//          iForce,
//          actualIRange,
//          vClampMin,
//          vClampMax,
//          measType))
//          return;
//
//        // Need to update the cache AFTER a successful write to the hw
//        for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//          int instance = (*i_pins).GetInstance();
//          PrIForce->SetCache(instance, iForce);
//          PrIForceRange->SetCache(instance, actualIRange);
//          PrForceType->SetCache(instance, VI_FORCE_I);
//        }
//      }
//      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//        propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
//        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
//      redundant = false;
//    } else {
//      Region_Timer rt ("UTL_HB_PPMU_PR_FORCEI_SETUP::Write site loop", __FILE__, __LINE__, 0);
//      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
//      // Don't take the data iterator constructor out of this block on Diamond,
//      // otherwise it will affect the performance of the single-valued scenario
//      // above.
//      // use SignalID per pin per site as we do not broadcast
//
//      utl_IRFloatM1DIter iForceItr (st.Iforce, i_pins);
//      utl_IRFloatM1DIter iRangeItr (st.Irange, i_pins);
//      utl_IRFloatM1DIter vClampMinItr (vClampMins, i_pins);
//      utl_IRFloatM1DIter vClampMaxItr (vClampMaxs, i_pins);
//      utl_IREnumM1DIter  measTypeItr(measTypes, i_pins);
//
//      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//      // loop through active sites and set DMD HW sites
//      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//        // iterate pins for a site
//        for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++) {
//          int const instance((*i_pins).GetInstance());
//          double const & iForce(*iForceItr);
//          double const & iRange(*iRangeItr);
//          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
//          double actualIRange;
//          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//            return;
//
//          // detect if any value is modified for a site
//          if (PrForceType->IsRedundant(instance, VI_FORCE_I) &&
//              PrIForce->IsRedundant(instance, iForce) &&
//              PrIForceRange->IsRedundant(instance, actualIRange))
//            continue; // nothing has changed, nothing to do for this pin
//
//          double const & vClampMin(*vClampMinItr);
//          double const & vClampMax(*vClampMaxItr);
//
//          csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//          try {
//            // Program the current force, range, and type for MWPPMU
//            if (!setCurrent(
//              instrument,
//              sigrefID,
//              iForce,
//              actualIRange,
//              vClampMin,
//              vClampMax,
//              measType))
//              return;
//
//            PrIForce->SetCache (instance, iForce);
//            PrIForceRange->SetCache (instance, actualIRange);
//            PrForceType->SetCache(instance, VI_FORCE_I);
//          }
//          UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
//            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange))
//          redundant = false;
//        }
//      }
//    }
//    break;
//  }
//  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
//    if (isSameMeasType &&
//        st.Iforce.GetDataConfig()    == SV_SCALAR_S &&
//        st.Irange.GetDataConfig()    == SV_SCALAR_S &&
//        st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
//        st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
//    {
//      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
//      bool isAnyValueModified(false);
//      double const & iForce(st.Iforce.GetScalarValue());
//      double const & iRange(st.Irange.GetScalarValue());
//      double const & vClampMin(st.Vclampmin.GetScalarValue());
//      double const & vClampMax(st.Vclampmax.GetScalarValue());
//      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
//      double actualIRange;
//      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//        return;
//
//      for (i_pins = pins.Begin(); !isAnyValueModified && !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        isAnyValueModified = !PrForceType->IsRedundant(instance, VI_FORCE_I) ||
//                             !PrIForce->IsRedundant(instance, iForce) ||
//                             !PrIForceRange->IsRedundant(instance, actualIRange) ||
//                             !PrVClampMin->IsRedundant(instance, vClampMin) ||
//                             !PrVClampMax->IsRedundant(instance, vClampMax);
//      }
//      if (!isAnyValueModified)
//	return; // nothing has changed, nothing to do
//
//      // get signal per pingroup (for this instrument only)
//      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//      try {
//        // Program the current force, range, and type for MWPPMU
//        if (!setCurrent(
//          instrument,
//          sigrefID,
//          iForce,
//          actualIRange,
//          vClampMin,
//          vClampMax,
//          measType))
//          return;
//
//        // Need to update the cache AFTER a successful write to the hw
//        for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//          int instance = (*i_pins).GetInstance();
//          PrIForce->SetCache(instance, iForce);
//          PrIForceRange->SetCache(instance, actualIRange);
//          PrVClampMin->SetCache(instance, vClampMin);
//          PrVClampMax->SetCache(instance, vClampMax);
//          PrForceType->SetCache(instance, VI_FORCE_I);
//        }
//      }
//      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//        propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
//        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
//      redundant = false;
//    } else {
//      Region_Timer rt ("UTL_HB_PPMU_PR_FORCEI_SETUP::Write site loop2", __FILE__, __LINE__, 0);
//      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
//      // Don't take the data iterator constructor out of this block on Diamond,
//      // otherwise it will affect the performance of the single-valued scenario
//      // above.
//      // use SignalID per pin per site as we do not broadcast
//
//      utl_IRFloatM1DIter iForceItr (st.Iforce, i_pins);
//      utl_IRFloatM1DIter iRangeItr (st.Irange, i_pins);
//      utl_IRFloatM1DIter vClampMinItr (st.Vclampmin, i_pins);
//      utl_IRFloatM1DIter vClampMaxItr (st.Vclampmax, i_pins);
//      utl_IREnumM1DIter  measTypeItr(measTypes, i_pins);
//
//      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//      // loop through active sites and set DMD HW sites
//      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//        // iterate pins for a site
//        for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++) {
//          int const instance((*i_pins).GetInstance());
//          double const & iForce(*iForceItr);
//          double const & iRange(*iRangeItr);
//          double const & vClampMin(*vClampMinItr);
//          double const & vClampMax(*vClampMaxItr);
//          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
//
//          // detect if any value is modified for a site
//          if (PrForceType->IsRedundant(instance, VI_FORCE_I) &&
//              PrIForce->IsRedundant(instance, iForce) &&
//              PrIForceRange->IsRedundant(instance, iRange) &&
//              PrVClampMin->IsRedundant(instance, vClampMin) &&
//              PrVClampMax->IsRedundant(instance, vClampMax))
//            continue; // nothing has changed, nothing to do for this pin
//
//          double actualIRange;
//          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//            return;
//
//          csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//          try {
//            // Program the current force, range, and type for MWPPMU
//            if (!setCurrent(
//              instrument,
//              sigrefID,
//              iForce,
//              actualIRange,
//              vClampMin,
//              vClampMax,
//              measType))
//              return;
//
//            PrIForce->SetCache(instance, iForce);
//            PrIForceRange->SetCache(instance, actualIRange);
//            PrVClampMin->SetCache(instance, vClampMin);
//            PrVClampMax->SetCache(instance, vClampMax);
//            PrForceType->SetCache(instance, VI_FORCE_I);
//          }
//          UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
//            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange))
//          redundant = false;
//        }
//      }
//    }
//    break;
//  }
//  case UTL_VI_SET_VCLAMPS_TASK: {
//    FloatM1D iForces;
//    bool const isSameIForce(PrIForce->GetScalar(pins, iForces));
//    FloatM1D iRanges;
//    bool const isSameIRange(PrIForceRange->GetScalar(pins, iRanges));
//
//    if (isSameMeasType &&
//        isSameIForce &&
//        isSameIRange &&
//        st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
//        st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
//    {
//      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
//      bool isAnyValueModified(false);
//      double const & iForce(iForces.GetScalarValue());
//      double const & iRange(iRanges.GetScalarValue());
//      double const & vClampMin(st.Vclampmin.GetScalarValue());
//      double const & vClampMax(st.Vclampmax.GetScalarValue());
//      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
//
//      for (i_pins = pins.Begin(); !isAnyValueModified && !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        isAnyValueModified = !PrForceType->IsRedundant(instance, VI_FORCE_I) ||
//                             !PrVClampMin->IsRedundant(instance, vClampMin) ||
//                             !PrVClampMax->IsRedundant(instance, vClampMax);
//      }
//      if (!isAnyValueModified)
//	return; // nothing has changed, nothing to do
//
//      double actualIRange;
//      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//        return;
//
//      // get signal per pingroup (for this instrument only)
//      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//      try {
//        // Program the current force, range, and type for MWPPMU
//        if (!setCurrent(
//          instrument,
//          sigrefID,
//          iForce,
//          actualIRange,
//          vClampMin,
//          vClampMax,
//          measType))
//          return;
//
//        // Need to update the cache AFTER a successful write to the hw
//        for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//          int instance = (*i_pins).GetInstance();
//          PrVClampMin->SetCache(instance, vClampMin);
//          PrVClampMax->SetCache(instance, vClampMax);
//          PrForceType->SetCache(instance, VI_FORCE_I);
//        }
//      }
//      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
//        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax)
//      redundant = false;
//    } else {
//      Region_Timer rt ("UTL_HB_PPMU_PR_FORCEI_SETUP::Write site loop3", __FILE__, __LINE__, 0);
//      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
//      // Don't take the data iterator constructor out of this block on Diamond,
//      // otherwise it will affect the performance of the single-valued scenario
//      // above.
//      // use SignalID per pin per site as we do not broadcast
//
//      utl_IRFloatM1DIter iForceItr (iForces, i_pins);
//      utl_IRFloatM1DIter iRangeItr (iRanges, i_pins);
//      utl_IRFloatM1DIter vClampMinItr (st.Vclampmin, i_pins);
//      utl_IRFloatM1DIter vClampMaxItr (st.Vclampmax, i_pins);
//      utl_IREnumM1DIter  measTypeItr(measTypes, i_pins);
//
//      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//      // loop through active sites and set DMD HW sites
//      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//        // iterate pins for a site
//        for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++) {
//          int const instance((*i_pins).GetInstance());
//          double const & iForce(*iForceItr);
//          double const & iRange(*iRangeItr);
//          double const & vClampMin(*vClampMinItr);
//          double const & vClampMax(*vClampMaxItr);
//          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
//
//          // detect if any value is modified for a site
//          if (PrForceType->IsRedundant(instance, VI_FORCE_I) &&
//              PrVClampMin->IsRedundant(instance, vClampMin) &&
//              PrVClampMax->IsRedundant(instance, vClampMax))
//            continue; // nothing has changed, nothing to do for this pin
//
//          double actualIRange;
//          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
//            return;
//
//          csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//          try {
//            // Program the current force, range, and type for MWPPMU
//            if (!setCurrent(
//              instrument,
//              sigrefID,
//              iForce,
//              actualIRange,
//              vClampMin,
//              vClampMax,
//              measType))
//              return;
//
//            PrVClampMin->SetCache(instance, vClampMin);
//            PrVClampMax->SetCache(instance, vClampMax);
//            PrForceType->SetCache(instance, VI_FORCE_I);
//          }
//          UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//            propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(vClampMin),
//            propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(vClampMax))
//          redundant = false;
//        }
//      }
//    }
//    break;
//  }
//  default:
//    break; // should never reach here thanks to Validate
//
//  }//switch;
//        
//  // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.). 
//  // The Delay Manager can be obtained from the driver base class and stored globally.
//  //if (!redundant)
//  //  DelayManager->QueueSystemDelay(10e-5); // TBD: need to figure out the delay for MWPPMU
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_FORCEV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
//  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
//  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
//  bool redundant(true);
//  utl_IPinMLIter i_pins;
//  
//  switch (st.Task) {          
//  case UTL_VI_FORCEV_TASK:
//  case UTL_VI_FORCEV_WITH_RANGE_TASK:
//  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
//    VIMeasureTypeM1D measTypes;
//    bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
//
//    if (isSameMeasType &&
//        st.Vforce.GetDataConfig() == SV_SCALAR_S &&
//        st.Vrange.GetDataConfig() == SV_SCALAR_S)
//    {
//      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
//      bool isAnyValueModified(false);
//      double const & vForce(st.Vforce.GetScalarValue());
//      double const & vRange(st.Vrange.GetScalarValue());
//      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
//      double actualVRange;
//      if (!promoteForceRange(VI_FORCE_V, vRange, actualVRange))
//        return; 
//      
//      for (i_pins = pins.Begin(); !isAnyValueModified && !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        isAnyValueModified = !PrForceType->IsRedundant(instance, VI_FORCE_V) ||
//                             !PrVForce->IsRedundant(instance, vForce)        ||
//                             !PrVForceRange->IsRedundant(instance, actualVRange);
//      }
//      if (!isAnyValueModified)
//	return; // nothing has changed, nothing to do
//      
//      // get signal per pingroup (for this instrument only)
//      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//      try {
//        // Program the voltage force, range, and type for MWPPMU
//        setVoltage(
//          instrument,
//          sigrefID,
//          vForce,
//          actualVRange,
//          measType);
//
//        // Need to update the cache AFTER a successful write to the hw
//        for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//          int instance = (*i_pins).GetInstance();
//          PrVForce->SetCache(instance, vForce);
//          PrVForceRange->SetCache(instance, actualVRange);
//          PrForceType->SetCache(instance, VI_FORCE_V);
//        }
//      }
//      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//        propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
//        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
//      redundant = false;
//    } else {
//      Region_Timer rt ("UTL_HB_PPMU_PR_FORCEV_SETUP::Write site loop", __FILE__, __LINE__, 0);
//      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
//      // Don't take the data iterator constructor out of this block on Diamond,
//      // otherwise it will affect the performance of the single-valued scenario
//      // above.
//      // use SignalID per pin per site as we do not broadcast
//
//      utl_IRFloatM1DIter vForceItr (st.Vforce, i_pins);
//      utl_IRFloatM1DIter vRangeItr (st.Vrange, i_pins);
//      utl_IREnumM1DIter  measTypeItr(measTypes, i_pins);
//
//      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//      // loop through active sites and set DMD HW sites
//      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//        // iterate pins for a site
//        for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++) {
//          int const instance((*i_pins).GetInstance());
//          double const & vForce(*vForceItr);
//          double const & vRange(*vRangeItr);
//          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
//          double actualVRange;
//          if (!promoteForceRange(VI_FORCE_V, vRange, actualVRange))
//            return;
//
//          // detect if any value is modified for a site
//          if (PrForceType->IsRedundant(instance, VI_FORCE_V) &&
//              PrVForce->IsRedundant(instance, vForce)        && 
//              PrVForceRange->IsRedundant(instance, actualVRange))
//            continue; // nothing has changed, nothing to do for this pin
//
//          csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//          try {
//            // Program the voltage force, range, and type for MWPPMU
//            setVoltage(
//              instrument,
//              sigrefID,
//              vForce,
//              actualVRange,
//              measType);
//
//            PrVForce->SetCache (instance, vForce);
//            PrVForceRange->SetCache (instance, actualVRange);
//            PrForceType->SetCache(instance, VI_FORCE_V);
//          }
//          UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//            propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
//            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange))
//          redundant = false;
//        }
//      }
//    }
//    break;
//  }
//  case UTL_VI_SET_ICLAMPS_TASK: {
//    // no-op: not support but no fault
//    break;
//  }
//  default:
//    break; // should never reach here thanks to Validate
//
//  }//switch;
//        
//  // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.). 
//  // The Delay Manager can be obtained from the driver base class and stored globally.
//  //if (!redundant)
//  //  DelayManager->QueueSystemDelay(10e-5); // TBD: need to figure out the delay for MWPPMU
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value) 
{
//  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
//  int val(value);
//  utl_IPinMLIter i_pins;
//  UTL_DMDSites sites(instrument);
//  // get signal per pin
//  // loop through active sites and set DMD HW sites
//  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//    // iterate pins for a site
//    for (i_pins = pins.Begin(site); !i_pins.End(); ++i_pins) {
//      int instance = (*i_pins).GetInstance();
//      csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//      try {
//        setInit(instrument, sigrefID);
//
//        // Config/Connect
//        PrConnectPath->SetCache (instance, UTL::VI_DISCONNECTED);
//        PrHsConnectMode->SetCache(instance, VI_MODE_LOCAL);
//        PrLsConnectMode->SetCache(instance, VI_MODE_LOCAL);
//        PrSwitchMode->SetCache (instance, VI_SWITCH_HOT);
//
//        // Clamp/Force
//        PrIClampMin->SetCache (instance, -DEFAULT_ICLAMP);
//        PrIClampMax->SetCache (instance, DEFAULT_ICLAMP);
//        PrVClampMin->SetCache (instance, DEFAULT_VCLAMP_NEG);
//        PrVClampMax->SetCache (instance, DEFAULT_VCLAMP_POS);
//        PrVForce->SetCache (instance, DEFAULT_VOLTAGE);
//        PrVForceRange->SetCache (instance, DEFAULT_VRANGE);
//        PrIForce->SetCache (instance, DEFAULT_CURRENT);
//        PrIForceRange->SetCache (instance, DEFAULT_IRANGE);
//
//        // Measure
//        PrMeasureInvalid->SetCache(instance, DEFAULT_INVALID_MEASURE_VALUE);
//        PrMeasureType->SetCache(instance, VI_MEASURE_I);
//        PrMeasureIRange->SetCache(instance, DEFAULT_IRANGE);
//        PrMeasureVRange->SetCache(instance, DEFAULT_VRANGE);
//        PrMeasureMode->SetCache(instance, VI_MEASURE_AVERAGE);
//        PrMeasureSamples->SetCache(instance, DEFAULT_MEASURE_SAMPLES);
//        PrMeasureDelay->SetCache(instance, MEASURE_DELAY);
//        PrMeasureFilterType->SetCache(instance, VI_FILTER_BYPASS);
//      }
//      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//        propMgr->GetPropertyName(VI_PR_INITIALIZE), IntS(val))
//    }
//  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_CLEAR
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_CLEAR::Write(const utl_IPinML& pins, const int& value)
{
//  utl_IPinMLIter i_pins;
//  for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//    int const instance((*i_pins).GetInstance());
//    MeasuredSamples & measuredSamples(measuredSampleMap[instance]);
//    measuredSamples.clear();
//  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_INITIALIZE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value) 
{
//  /*
//  "	Number of samples - 1
//  "	Inter-sample delay - 0s
//  "	Measure filter type - FILTER_BYPASS
//  "	Measure range - maximum open
//  "	Invalid measure value - UTL_FAIL_VALUE
//  */
//  int val(value);
//  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
//  utl_IPinMLIter i_pins;
//
//  VIForceTypeM1D forceTypes;
//  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
//  VIMeasureTypeM1D measTypes;
//  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
//  FloatM1D vRanges;
//  bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
//  FloatM1D iRanges;
//  bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
//  FloatM1D vForceRanges;
//  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
//  FloatM1D iForceRanges;
//  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
//
//  if (isSameForceType        &&
//      isSameMeasType         &&
//      isSameVRange           &&
//      isSameIRange           &&
//      isSameVForceRange      &&
//      isSameIForceRange) 
//  {
//    VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
//    VI_MEASURE_TYPE     measType(measTypes.GetScalarValue()); 
//
//    double const &vForceRange(vForceRanges.GetScalarValue());
//    double const &iForceRange(iForceRanges.GetScalarValue());
//    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
//    double const &oldMeasRange((measType == VI_MEASURE_V) ? vRanges.GetScalarValue() : iRanges.GetScalarValue());
//    double actualMeasRange((measType == VI_MEASURE_V) ? DEFAULT_VRANGE : DEFAULT_IRANGE);
//
//    bool const isSameForceMeasType(
//      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
//      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
//    if (isSameForceMeasType) {
//      // promote the measure range to force range
//      actualMeasRange = actualForceRange;
//    }
//    bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);
// 
//    // get signal per pingroup (for this instrument only)
//    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
//    try {
//      setMeasInit(
//        instrument,
//        sigrefID,
//        measType,
//        actualMeasRange,
//        isMeasRangeChanged);
//
//      for (i_pins = pins.Begin(); !i_pins.End(); ++i_pins) {
//        int const instance((*i_pins).GetInstance());
//        if (measType == VI_MEASURE_V)
//          PrMeasureVRange->SetCache (instance, actualMeasRange);
//        else
//          PrMeasureIRange->SetCache (instance, actualMeasRange);
//        PrMeasureSamples->SetCache (instance, DEFAULT_MEASURE_SAMPLES);
//        PrMeasureDelay->SetCache (instance, 0);
//        PrMeasureInvalid->SetCache (instance, UTL_FAIL_VALUE);
//      }
//    }
//    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//      propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
//  } else {
//      Region_Timer rt ("UTL_HB_PPMU_PR_MEASURE_INITIALIZE::Write site loop", __FILE__, __LINE__, 0);
//    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
//    // Don't take the data iterator constructor out of this block on Diamond,
//    // otherwise it will affect the performance of the single-valued scenario
//    // above.
//    // use SignalID per pin per site as we do not broadcast
//
//    utl_IREnumM1DIter  forceTypeItr(forceTypes, i_pins);
//    utl_IREnumM1DIter  measTypeItr(measTypes, i_pins);
//    utl_IRFloatM1DIter measVRangeItr(vRanges, i_pins);
//    utl_IRFloatM1DIter measIRangeItr(iRanges, i_pins);
//    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, i_pins);
//    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, i_pins);
//
//    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//    // loop through active sites and set DMD HW sites
//    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
//      // iterate pins for a site
//      for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++) {
//        int const instance((*i_pins).GetInstance());
//        VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)  (*forceTypeItr));
//        VI_MEASURE_TYPE     measType((VI_MEASURE_TYPE) (*measTypeItr));
//        double const &vForceRange(*vForceRangeItr);
//        double const &iForceRange(*iForceRangeItr);
//        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
//        double const &oldMeasRange((measType == VI_MEASURE_V) ? *measVRangeItr : *measIRangeItr);
//        double actualMeasRange((measType == VI_MEASURE_I) ? DEFAULT_IRANGE : DEFAULT_VRANGE);
//
//        bool const isSameForceMeasType(
//          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
//          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
//        if (isSameForceMeasType) {
//          actualMeasRange = actualForceRange;
//        }
//        bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);
//
//        csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//        try {
//          setMeasInit(
//            instrument,
//            sigrefID,
//            measType,
//            actualMeasRange,
//            isMeasRangeChanged);
//
//          if (measType == VI_MEASURE_V)
//            PrMeasureVRange->SetCache (instance, actualMeasRange);
//          else
//            PrMeasureIRange->SetCache (instance, actualMeasRange);
//          PrMeasureSamples->SetCache (instance, DEFAULT_MEASURE_SAMPLES);
//          PrMeasureDelay->SetCache (instance, 0);
//          PrMeasureInvalid->SetCache (instance, UTL_FAIL_VALUE);
//        }
//        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//          propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
//      }
//    }
//  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
//  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
//  utl_IPinMLIter i_pins;
//
//  switch (st.Task) {
//  case UTL_VI_MEASURE_START_TASK:
//    startMeasure(pins, st);
//    break;
//  case UTL_VI_ATOMIC_MEASURE_START_TASK:
//    startAtomicMeasure(pins, st);
//    break;
//  case UTL_VI_MEASURE_VRANGE_TASK:
//  case UTL_VI_MEASURE_IRANGE_TASK:
//    setMeasureRange(pins, st);
//    break;
//  case UTL_VI_MEASURE_SAMPLES_TASK:
//    setMeasureSamples(pins, st);
//    break;
//  case UTL_VI_MEASURE_VAVERAGE_TASK:
//  case UTL_VI_MEASURE_VSAMPLES_TASK:
//  case UTL_VI_MEASURE_IAVERAGE_TASK:
//  case UTL_VI_MEASURE_ISAMPLES_TASK:
//    measureAvgSamples(pins, st);
//    break;
//  case UTL_VI_MEASURE_FILTER_TASK:
//    break; // no supported but no fault
//  }//switch
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_RAILSV_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
//  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
//  if (val.Task == UTL_AUTO_RAILS_TASK) {
//    UTL_ReportError(
//      UTL_ERR_PARAMETER_OUT_OF_RANGE,
//      "EnableAutoRails is not supported for MWPPMU.",
//      NO_SITES,
//      UTL_VOID,
//      __FILE__,
//      __LINE__);
//    return;
//  }
}
