//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_read.cpp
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
// READ METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& results)
{
//	CSCMultiWaveType *instrument(HB_PPMU_DRIVER::GetInstrumentPtr());
//	int const numPins(pins.GetNumPins());
//	VIMeasureModeM1D measModeM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
//	VIMeasureTypeM1D measTypeM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
//	UnsignedM1D sampleM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
//	FloatM1D invalidM1D(numPins);
//	VIPM->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);
//
//	utl_IPinMLIter i_pins;
//	utl_IRWFloatM1DIter   resultItr(results, i_pins);
//	utl_IREnumM1DIter     measModeItr(measModeM1D, i_pins);
//	utl_IREnumM1DIter     measTypeItr(measTypeM1D, i_pins);
//	utl_IRUnsignedM1DIter sampleItr(sampleM1D, i_pins);
//	utl_IRFloatM1DIter    invalidItr(invalidM1D, i_pins);
//
//	// get signal per pingroup (for this instrument only)
//	csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, HB_PPMU_DRIVER::GetHardwareType()));
//
//	unsigned long measuredCount;
//	try
//	{
//		instrument->pmu()->getMultiple(sigrefID, measuredCount);
//	}
//	// TBD: need to re-work on the errors
//	UTL_DMD_HANDLE_EXCEPTIONS(*VIPM->GetCurrentPins(), NO_SITES,
//														VIPM->GetPropertyName(VI_PR_MEASURE_SAMPLES), sampleM1D)
//
//	UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//																	// loop through active sites and set DMD HW sites
//	for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//	{
//		int const dmdSite = UTL_DMDSites::getDMDSite(site);
//		// iterate pins for a site
//		for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++)
//		{
//			VI_MEASURE_MODE const measMode((VI_MEASURE_MODE) * measModeItr);
//			VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) * measTypeItr);
//			unsigned int const sample(*sampleItr);
//			unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);
//			double const& invalid(*invalidItr); // TBD: need to figure out how to use invalid value?
//
//			csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//			try
//			{
//				double measuredValue;
//				if (measMode == VI_MEASURE_AVERAGE)
//				{
//					if (measSamples > measuredCount)
//					{
//						UTL_ReportError(
//							 UTL_ERR_PARAMETER_OUT_OF_RANGE,
//							 "Incorrect captured count (HB_PPMU/READ_MEASURE_AVERAGE)",
//							 site,
//							 UnsignedS(measuredCount),
//							 __FILE__,
//							 __LINE__);
//						return;
//					}
//					if (measType == VI_MEASURE_V)
//						instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
//					else
//						instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
//				}
//
//				if (!isSim())
//				{
//					if (measMode == VI_MEASURE_AVERAGE)
//					{
//						*resultItr = measuredValue;
//					}
//					else
//					{
//						int const inst((*i_pins).GetInstance());
//						MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
//						if (measSampleItr != measuredSampleMap.end())
//						{
//							MeasuredSamples const& measuredSamples(measSampleItr->second);
//							double sum(0.0);
//							MeasuredSamples::const_iterator itr(measuredSamples.begin());
//							MeasuredSamples::const_iterator end(measuredSamples.end());
//							for (; itr != end; ++itr)
//								sum += *itr;
//							*resultItr = sum / measuredSamples.size();
//						}
//					}
//				}
//				else
//				{
//					// since this function return measure average, the measure value is 0
//					// for both measure modes
//					*resultItr = 0.0;
//				}
//			}
//			// TBD: need to re-work on the errors
//			UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//																VIPM->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
//																VIPM->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
//		} //i_pins
//	} //site
} //read

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& results)
{
//	CSCMultiWaveType *instrument(HB_PPMU_DRIVER::GetInstrumentPtr());
//	int const numPins(pins.GetNumPins());
//	VIMeasureModeM1D measModeM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
//	VIMeasureTypeM1D measTypeM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
//	UnsignedM1D sampleM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
//	FloatM1D invalidM1D(numPins);
//	VIPM->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);
//
//	utl_IPinMLIter i_pins;
//	utl_IREnumM1DIter     measModeItr(measModeM1D, i_pins);
//	utl_IREnumM1DIter     measTypeItr(measTypeM1D, i_pins);
//	utl_IRUnsignedM1DIter sampleItr(sampleM1D, i_pins);
//	utl_IRFloatM1DIter    invalidItr(invalidM1D, i_pins);
//
//	// get signal per pingroup (for this instrument only)
//	csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, HB_PPMU_DRIVER::GetHardwareType()));
//	unsigned long measuredCount;
//	try
//	{
//		instrument->pmu()->getMultiple(sigrefID, measuredCount);
//	}
//	// TBD: need to re-work on the errors
//	UTL_DMD_HANDLE_EXCEPTIONS(*VIPM->GetCurrentPins(), NO_SITES,
//														VIPM->GetPropertyName(VI_PR_MEASURE_SAMPLES), sampleM1D)
//
//		 int const totalDataSize(results.GetSize(1));
//
//	UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//																	// loop through active sites and set DMD HW sites
//	for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//	{
//		int const dmdSite = UTL_DMDSites::getDMDSite(site);
//
//		// iterate pins for a site
//		for (i_pins = pins.Begin(site); !i_pins.End(); ++i_pins)
//		{
//			int const pinIdx((*i_pins).GetPinIndex());
//
//			VI_MEASURE_MODE const measMode((VI_MEASURE_MODE) * measModeItr);
//			VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) * measTypeItr);
//			unsigned int const sample(*sampleItr);
//			unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);
//			double const& invalid(*invalidItr);
//
//			if (measSamples > totalDataSize)
//			{
//				std::stringstream msg;
//				msg << "The array data size (" << totalDataSize
//					 << ") allocated for FloatM2D is smaller than the actual measure samples ("
//					 << measSamples << ").";
//
//				UTL_ReportError(
//					 UTL_ERR_PARAMETER_OUT_OF_RANGE,
//					 msg.str().c_str(),
//					 site,
//					 UTL_VOID,
//					 __FILE__,
//					 __LINE__);
//				return;
//			}
//
//			double *resultPtr, *resultEnd;
//			FloatS2DRef tmpRef = results[site];
//			tmpRef.GetPointers(resultPtr, resultEnd);
//			resultPtr += (pinIdx * measSamples);
//
//			csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//			try
//			{
//				double measuredValue;
//				if (measMode == VI_MEASURE_AVERAGE)
//				{
//					if (measSamples > measuredCount)
//					{
//						UTL_ReportError(
//							 UTL_ERR_PARAMETER_OUT_OF_RANGE,
//							 "Incorrect captured count (HB_PPMU/READ_MEASURE_SAMPLES)",
//							 site,
//							 UnsignedS(measuredCount),
//							 __FILE__,
//							 __LINE__);
//						return;
//					}
//					if (measType == VI_MEASURE_V)
//						instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
//					else
//						instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
//				}
//
//				int idx(0);
//				if (!isSim())
//				{
//					if (measMode == VI_MEASURE_AVERAGE)
//					{
//						// measSamples is always 1 for the measure mode = measure average
//						for (; idx < measSamples; ++idx)
//							resultPtr[idx] = measuredValue;
//					}
//					else
//					{
//						int const inst((*i_pins).GetInstance());
//						MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
//						if (measSampleItr != measuredSampleMap.end())
//						{
//							MeasuredSamples const& measuredSamples(measSampleItr->second);
//							MeasuredSamples::const_iterator valueItr(measuredSamples.begin());
//							MeasuredSamples::const_iterator valueEnd(measuredSamples.end());
//							for (; valueItr != valueEnd && idx < measSamples; ++idx, ++valueItr)
//								resultPtr[idx] = *valueItr;
//						}
//					}
//				}
//				else
//				{
//					for (; idx < measSamples; ++idx)
//						resultPtr[idx] = 0.0;
//				}
//				for (; idx < totalDataSize; ++idx) // padded with invalid measured value
//					resultPtr[idx] = invalid;
//			}
//			// TBD: need to re-work on the errors
//			UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//																VIPM->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
//																VIPM->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
//		} //i_pins
//	} //site
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_READ_MEASURE_COUNT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
//	CSCMultiWaveType *instrument(HB_PPMU_DRIVER::GetInstrumentPtr());
//	int const numPins(pins.GetNumPins());
//	VIMeasureModeM1D measModeM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
//	UnsignedM1D sampleM1D(numPins);
//	VIPM->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
//	FloatM1D invalidM1D(numPins);
//	VIPM->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);
//
//	utl_IPinMLIter i_pins;
//	utl_IRWUnsignedM1DIter resultItr(results, i_pins);
//	utl_IREnumM1DIter      measModeItr(measModeM1D, i_pins);
//	utl_IRUnsignedM1DIter  sampleItr(sampleM1D, i_pins);
//	utl_IRFloatM1DIter     invalidItr(invalidM1D, i_pins);
//
//	UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//																	// loop through active sites and set DMD HW sites
//	for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//	{
//		int const dmdSite = UTL_DMDSites::getDMDSite(site);
//		// iterate pins for a site
//		for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++)
//		{
//			VI_MEASURE_MODE const measMode((VI_MEASURE_MODE) * measModeItr);
//			unsigned int const sample(*sampleItr);
//
//			csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//			try
//			{
//				unsigned long measuredCount;
//				instrument->pmu()->getMultiple(sigrefID, measuredCount);
//				if (!isSim())
//				{
//					if (measMode == VI_MEASURE_AVERAGE)
//					{
//						if (sample != measuredCount)
//						{
//							UTL_ReportError(
//								 UTL_ERR_PARAMETER_OUT_OF_RANGE,
//								 "Incorrect captured count (HB_PPMU/READ_MEASURE_COUNT)",
//								 site,
//								 UnsignedS(measuredCount),
//								 __FILE__,
//								 __LINE__);
//							return;
//						}
//					}
//				}
//				*resultItr = (measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : sample;
//			}
//			// TBD: need to re-work on the errors
//			UTL_DMD_HANDLE_EXCEPTIONS(*i_pins,
//																VIPM->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
//																VIPM->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
//		} //i_pins
//	} //site
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_WAIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_WAIT::Read(const utl_IPinML& pins, BoolM1D& value)
{
//	utl_IPinMLIter i_pins;
//	CSCMultiWaveType *instrument(HB_PPMU_DRIVER::GetInstrumentPtr());
//	utl_IRWBoolM1DIter valueItr(value, i_pins);
//	double const timeout(PrTimeout->GetCache());
//
//	Timer timer;
//	timer.startTimer(); // reset to current time
//
//	UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
//																	// loop through active sites and set DMD HW sites
//	for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
//	{
//		// iterate pins for a site
//		for (i_pins = pins.Begin(site); !i_pins.End(); i_pins++)
//		{
//			int const inst((*i_pins).GetInstance());
//			unsigned int samples(MIN_MEASURE_SAMPLES);
//			VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
//
//			csc::SignalID sigrefID(UTL_DMDGetSignalID(*i_pins));
//			try
//			{
//				*valueItr = waitForMeasure(instrument, sigrefID, samples, timeout, timer);
//			}
//			//TBD: need to re-work on the errors
//			UTL_DMD_HANDLE_EXCEPTIONS(*VIPM->GetCurrentPins(), NO_SITES,
//																VIPM->GetPropertyName(VI_PR_WAIT), UTL_VOID)
//		}
//	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_WAIT_FOR_CHARGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_WAIT_FOR_CHARGE::Read(const utl_IPinML& pins, BoolM1D& value)
{
//	utl_IPinMLIter i_pins;
//	utl_IRWBoolM1DIter valueItr(value, i_pins);
//	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
//		(*valueItr) = false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ALARM_STATUS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
//	utl_IPinMLIter i_pins;
//	utl_IRWIntM1DIter alarmItr(st.Alarms, i_pins);
//	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
//		(*alarmItr) = VI_ALARM_NONE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
//	utl_IPinMLIter i_pins;
//	utl_IRWFloatM1DIter creditItr(value, i_pins);
//	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
//		(*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}
