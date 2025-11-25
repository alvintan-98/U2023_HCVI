/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	DSP APPS GENERIC DRIVER 
//
/////////////////////////////////////////////////////////////////////////////////////////////////

//  Notes: 
//
//   1) Next time someone is making property changes here, the dighsb doesn't
//   use the UTL_DSP_PR_DECIMATION_RATIO property and it might be able to be removed.
//

#include "UnisonDriver.h"
#include <UTLWaitTimeCollector.h>

namespace {
    UTL_DELAY_MANAGER *const delayMgr(UTL_DELAY_MANAGER::GetDelayManager());

    bool ComputeNumPointsToRead(const UTL_DSP_WAVEFORM* waveform, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count,
                                FloatM2D& Data, UnsignedM1D &numPointsToRead)
    {
        // is this complex waveform?
        const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
        bool isComplex((arbWaveform != NULL) && (arbWaveform->IsComplex()));

        bool isFail(false);

        // number of pins
        int const numPins(Pins.GetNumPins());

        // Get the buffer size
        unsigned maxBufferSize = Data.GetSize(1);

        // Get the maximum measure size from waveform by iterating through all sites and pins.
        unsigned maxMeasureSize = 0;
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) {
                SITE site = (*siter);

                // numPointsInWaveform is doubled if it's complex waveform
                unsigned numPointsInWaveform = (isComplex) ? (unsigned)(2*waveform->GetPoints()[site]) : (unsigned)(waveform->GetPoints()[site]);

                // Some instruments (including RF), supports LoopCount method for specifying multiple waveform acquisition
                // Some instruments (like Prism), does not support LoopCount method, instaed they support more flexible sequencer use-model on digitizer for achiving similar functionality.
                // if loopcount is more than 1, numPointsInWaveform needs to be multiply by the loopcount
                unsigned loopCount = (unsigned)(waveform->GetLoopCount()[site]);
                numPointsInWaveform = ( loopCount > 1 ) ? (numPointsInWaveform * loopCount) : numPointsInWaveform;

                // adjust for samples per point
                if (waveform->GetSamplesPerPoint() > 1 && waveform->GetMeasureMode() == DSP_MEASURE_SAMPLES)
                    numPointsInWaveform *= waveform->GetSamplesPerPoint();

                // adjustedCount is set to 'Count'; if 'Count' is not specified, it's set to all available point in the waveform
                unsigned adjustedCount = (Count[site][pinIndex]==0) ? numPointsInWaveform : Count[site][pinIndex];

                // number of points to read back
                numPointsToRead[site][pinIndex] = adjustedCount;

                // local copy of offset
                unsigned offset = Offset[site][pinIndex];

                // Ensure that the offset + number of points to read is not more than number of points defined for waveform
                if (offset + adjustedCount > numPointsInWaveform)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Offset + Count exceeds the number of points in waveform",
                                    Pins, site,
                                    "Offset + Count", UnsignedS(offset+adjustedCount),
                                    "Num Points", UnsignedS(numPointsInWaveform), __FILE__, __LINE__);
                    isFail = true;
                    break;
                }
                else
                {
                    // keep track of maximum numPointsToRead across site/pin
                    if (adjustedCount > maxMeasureSize)
                    {
                        maxMeasureSize = adjustedCount;
                    }
                }
            }
        }

        if ( 0 == maxBufferSize )
        {
            // Buffer is unsized; size it accordingly using maxMeasureSize
            Data.Resize(numPins, maxMeasureSize);
        }
        else if ( maxBufferSize < maxMeasureSize )
        {
            // Provided buffer is not large enough to hold the requested data
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Expected measure size is larger than the buffer",
                            UTL_VOID, NO_SITES,
                            "Measure Size", UnsignedS(maxMeasureSize),
                            "Buffer Size", UnsignedS(maxBufferSize),
                            __FILE__, __LINE__);

            isFail = true;
        }
        return (isFail);
    }

    bool ComputeNumPointsToRead(UTL_DSP_SEQUENCE *dspSequence, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count,
                                FloatM2D& Data, UnsignedM1D &numPointsToRead)
    {
        bool isFail(false);

        if (Count.GetDataConfig() != SV_SCALAR_S) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "DSP.ReadWaveform(SequenceName, ...) - Non scalar \"Count\" parameter detected. Only supports scalar type of \"Count\" parmeter.",
                            Pins, NO_SITES,
                            "Count", Count,
                            __FILE__, __LINE__);
            isFail = true;
        }
        unsigned count = Count.GetScalarValue();
        int numWavelets = dspSequence->GetWaveletCount();

        // number of pins
        int const numPins(Pins.GetNumPins());

        // Get the maximum measure size from sequence by iterating through all wavelets waveforms
        unsigned maxMeasureSize = 0;
        // validate all wavelets in sequences
        for (int wIdx(0); wIdx < numWavelets; ++wIdx) {
            UTL_DSP_WAVELET const *const dspWavelet(dynamic_cast<UTL_DSP_WAVELET const *>(dspSequence->GetWavelet(wIdx)));
            if (dspWavelet) {
                // Some instruments (including RF), supports LoopCount method for specifying multiple waveform acquisition
                // Some instruments (like Prism), does not support LoopCount method, instaed they support more flexible sequencer use-model on digitizer for achiving similar functionality.
                // The sequencer based multiple waveform acquisition use-model, does not support LoopCount as well as RepeatCount in the wavelet (as its only applicable for AWG and not for DIG).
                UTL_DSP_WAVEFORM const * waveform(dynamic_cast<UTL_DSP_WAVEFORM const *>(dspWavelet->GetWaveform()));
                if (waveform) {
                    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
                    bool isComplex((arbWaveform != NULL) && (arbWaveform->IsComplex()));
                    // Get the maximum measure size from waveform by iterating through all sites and pins.
                    unsigned maxWaveformMeasureSize = 0;
                    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
                    {
                        for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
                        {
                            SITE site = (*siter);

                            // numPointsInWaveform is doubled if it's complex waveform
                            unsigned numPointsInWaveform = ((isComplex) ? 2 : 1) * ((unsigned)(waveform->GetPoints()[site]));

                            // adjust for samples per point
                            if (waveform->GetSamplesPerPoint() > 1 && waveform->GetMeasureMode() == DSP_MEASURE_SAMPLES)
                                numPointsInWaveform *= waveform->GetSamplesPerPoint();

                            // number of points to read back
                            numPointsToRead[site][pinIndex] += numPointsInWaveform;

                            // keep track of maximum numPointsToRead across site/pin
                            if (numPointsInWaveform > maxWaveformMeasureSize)
                            {
                                maxWaveformMeasureSize = numPointsInWaveform;
                            }
                        }
                    }
                    maxMeasureSize += maxWaveformMeasureSize;   
                }
            }
        }

        // Ensure that the offset + number of points to read is not more than number of points defined for waveform
        if (Offset + count > numPointsToRead)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Offset + Count exceeds the number of points in sequence",
                            Pins, NO_SITES,
                            "Offset + Count", (Offset + count),
                            "Num Points", numPointsToRead, __FILE__, __LINE__);
            isFail = true;
        }

        // Get the buffer size
        unsigned maxBufferSize = Data.GetSize(1);

        if ( 0 == maxBufferSize )
        {
            // Buffer is unsized; size it accordingly using Count or maxMeasureSize
            Data.Resize(numPins, (count != 0) ? count : maxMeasureSize);
        }
        else if ((( count == 0 ) && ( maxBufferSize < maxMeasureSize )) || (( count != 0 ) && ( count > maxBufferSize )))
        {
            // Provided buffer is not large enough to hold the requested data
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Expected measure size is larger than the buffer",
                            UTL_VOID, NO_SITES,
                            "Measure Size", UnsignedS(( count != 0 ) ? count : maxMeasureSize),
                            "Buffer Size", UnsignedS(maxBufferSize),
                            __FILE__, __LINE__);

            isFail = true;
        }

        if (count) // user supplied Count
          numPointsToRead = Count;
        return (isFail);
    }
}

//#define DSP_TRACE 1 // Comment out if you don't want trace output 

namespace UTL {
  //-------------------------------------------------------------------------------------------------
  // DSP Class Singleton - It is through this singleton instance that user accesses all driver methods.
  //-------------------------------------------------------------------------------------------------
  UTL_DSP DSP; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER *dspPM;
extern UTL_WAVEFORM_MANAGER *dspWM;

BoolS UTL_DSP_WAVEFORM_LOAD_STRUCT::ApplyIQSkewDefault = true;
DSPDataTypeS UTL_DSP_WAVEFORM_READ_STRUCT::DataTypeDefault = DSP_DATA_TYPE_ALL;
//-----------------------------------------------------------------------------------------------//
//------------------------ Start of DSP Application Programming Interface -----------------------//
//-----------------------------------------------------------------------------------------------//

//-------------------------------------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------------------------------------
UTL_DSP::UTL_DSP(void) 
{
}

//-------------------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------------------
UTL_DSP::~UTL_DSP() 
{
}

//-------------------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Initialize(const PinML& Pins)
{
  IDRIVER_TRACE();

  dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, Pins, 1); 

  // Clear the status flag on Waveform
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM *>(dspWM->GetFirstSelectedWaveform(wItr)));
  // Iterate through each waveforms and each pins (all prepared if here)
  while (waveform) {
    // get intersect of wf selectedPins and Pins
    PinML const &pinsIntersect(Pins * waveform->GetSelectedPins());
    if (pinsIntersect.GetNumPins()) {
      utl_IPinML pins(UTL_GetInternalPinML(pinsIntersect));
      pins.DisableInvalidPins();

      for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
        if (waveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) == UTL_WAVEFORM_STATUS_PREPARED)
          waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_LOADED);
      }
    }
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(dspWM->GetNextSelectedWaveform(wItr));
  }
  // Clear the status flag on Sequence
  UTL_CONST_SEQUENCE_ITERATOR sItr;
  UTL_DSP_SEQUENCE *sequence(dynamic_cast<UTL_DSP_SEQUENCE *>(dspWM->GetFirstSelectedSequence(sItr)));
  while (sequence) {
    // get intersect of seq selectedPins and Pins
    PinML const &pinsIntersect(Pins * sequence->GetSelectedPins());
    if (pinsIntersect.GetNumPins()) {
      utl_IPinML pins(UTL_GetInternalPinML(pinsIntersect));
      pins.DisableInvalidPins();

      for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
        if (sequence->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) == UTL_WAVEFORM_STATUS_PREPARED)
          sequence->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_LOADED);
      }
    }
    sequence = dynamic_cast<UTL_DSP_SEQUENCE *>(dspWM->GetNextSelectedSequence(sItr));
  }
  dspWM->UnselectAll();
  dspWM->ClearPinsToPrepare();
  dspWM->SetPrepared(false);
}

//-------------------------------------------------------------------------------------------------
// Makes a connection for specified Pins using passed Path and Mode
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Connect(const PinML& Pins, const DSPConnectPathS& Path, const DSPConnectModeS& Mode)
{
    IDRIVER_TRACE();

    //dspPM->WriteProperty(UTL_DSP_PR_CONNECT, Pins, 
    //                     UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, Path, Mode, CONNECT_REPLACE));

    Connect( Pins, Path, Mode, ConnectMethodS(CONNECT_REPLACE) );
}

//-------------------------------------------------------------------------------------------------
// Makes a connection for specified Pins using passed Path, Mode and Method
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Connect(const PinML& Pins, const DSPConnectPathS& Path, const DSPConnectModeS& Mode,
                      const ConnectMethodS& Method)
{
    IDRIVER_TRACE();

    DSPConnectPathM1D PathM1D   ( Pins.GetNumPins(), DSPConnectPathM(Path)   );

    dspPM->WriteProperty(UTL_DSP_PR_CONNECT, Pins, 
			 UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK, PathM1D, Mode, Method));
}

//-------------------------------------------------------------------------------------------------
// Gets the connection Mode for passed Pin
//-------------------------------------------------------------------------------------------------
DSPConnectModeM UTL_DSP::GetConnectMode(const PinM& Pin, const DSPConnectPathS& Path)
{
    IDRIVER_TRACE();
    DSPConnectModeM1D 	returnValue(1);
    if (Path == DSP_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT, Pin, returnValue);
    else if (Path == DSP_TO_ABUS)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_ABUS, Pin, returnValue);
    else if (Path == DSP_TO_COAX1)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, Pin, returnValue);
    else if (Path == DSP_TO_COAX2)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, Pin, returnValue);
    else if (Path == DSP_TO_COAX3)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX3, Pin, returnValue);
		else if (Path == DSP_TO_COAX4)
			dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX4, Pin, returnValue);
    else if (Path == DSP_ABUS_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT_ABUS, Pin, returnValue);
    else
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_LOOPBACK, Pin, returnValue);
    return returnValue[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the connection modes for passed Pins
//-------------------------------------------------------------------------------------------------
DSPConnectModeM1D UTL_DSP::GetConnectMode(const PinML& Pins, const DSPConnectPathS& Path)
{
    IDRIVER_TRACE();
    DSPConnectModeM1D 	returnValue(Pins.GetNumPins());
    if (Path == DSP_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT, Pins, returnValue);
    else if (Path == DSP_TO_ABUS)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_ABUS, Pins, returnValue);
    else if (Path == DSP_TO_COAX1)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, Pins, returnValue);
    else if (Path == DSP_TO_COAX2)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX2, Pins, returnValue);
    else if (Path == DSP_TO_COAX3)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX3, Pins, returnValue);
		else if (Path == DSP_TO_COAX4)
			dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_COAX4, Pins, returnValue);
    else if (Path == DSP_ABUS_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT_ABUS, Pins, returnValue);
    else
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_MODE_LOOPBACK, Pins, returnValue);
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the connection state for passed Pin and Path
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_DSP::GetConnectState(const PinM& Pin, const DSPConnectPathS& Path)
{
    IDRIVER_TRACE();
    ConnectStateM1D 	returnValue(1);
    if (Path == DSP_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT, Pin, returnValue);
    else if (Path == DSP_TO_ABUS)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_ABUS, Pin, returnValue);
    else if (Path == DSP_TO_COAX1)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX1, Pin, returnValue);
    else if (Path == DSP_TO_COAX2)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX2, Pin, returnValue);
    else if (Path == DSP_TO_COAX3)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX3, Pin, returnValue);
		else if (Path == DSP_TO_COAX4)
			dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX4, Pin, returnValue);
    else if (Path == DSP_ABUS_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT_ABUS, Pin, returnValue);
    else
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_LOOPBACK, Pin, returnValue);
    return returnValue[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the connection state for passed Pin and Path
//-------------------------------------------------------------------------------------------------
ConnectStateM1D UTL_DSP::GetConnectState(const PinML& Pins, const DSPConnectPathS& Path)
{
    IDRIVER_TRACE();
    ConnectStateM1D 	returnValue(Pins.GetNumPins());
    if (Path == DSP_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT, Pins, returnValue);
    else if (Path == DSP_TO_ABUS)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_ABUS, Pins, returnValue);
    else if (Path == DSP_TO_COAX1)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX1, Pins, returnValue);
    else if (Path == DSP_TO_COAX2)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX2, Pins, returnValue);
    else if (Path == DSP_TO_COAX3)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX3, Pins, returnValue);
		else if (Path == DSP_TO_COAX4)
			dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_COAX4, Pins, returnValue);
    else if (Path == DSP_ABUS_TO_DUT)
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT_ABUS, Pins, returnValue);
    else
      dspPM->GetProperty(UTL_DSP_PR_CONNECT_STATE_LOOPBACK, Pins, returnValue);
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Makes a connection for for the DZ line
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ConnectDZ(const PinML& Pins, const DSPConnectDZModeS& Mode)
{
  IDRIVER_TRACE();
  DSPConnectDZModeM1D mode(Pins.GetNumPins(), static_cast<DSP_CONNECT_DZ_MODE>(Mode));
  dspPM->WriteProperty(UTL_DSP_PR_CONNECT_DZ, Pins, mode);
}


//-------------------------------------------------------------------------------------------------
// Gets the DZ connection state     for the passed Pin.
//-------------------------------------------------------------------------------------------------
DSPConnectDZModeM UTL_DSP::GetConnectDZMode(const PinM& Pin)
{
	return GetConnectDZMode((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the DZ connection state for the passed Pins.
//-------------------------------------------------------------------------------------------------
DSPConnectDZModeM1D UTL_DSP::GetConnectDZMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPConnectDZModeM1D 		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_CONNECT_DZ, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the resolution for passed Pins.
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetResolution(const PinML& Pins, const DSPResolutionS& Resolution)
{
    IDRIVER_TRACE();
    DSPResolutionM1D	resolution(Pins.GetNumPins(), static_cast<DSP_RESOLUTION>(Resolution));
    
    dspPM->WriteProperty(UTL_DSP_PR_RESOLUTION, Pins, resolution);
}

//-------------------------------------------------------------------------------------------------
// Gets the resolution for passed Pin.
//-------------------------------------------------------------------------------------------------
DSPResolutionM UTL_DSP::GetResolution(const PinM& Pin)
{
	return GetResolution((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the resolution for passed Pins.
//-------------------------------------------------------------------------------------------------
DSPResolutionM1D UTL_DSP::GetResolution(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPResolutionM1D 		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_RESOLUTION, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Disconnects an existing connection for specified Pins
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Disconnect(const PinML& Pins, const DSPConnectPathS& Path)
{
	Disconnect(Pins, Path, false);
}

void UTL_DSP::Disconnect(const PinML& Pins, const DSPConnectPathS& Path, bool instrToMatrixOnly)
{
    IDRIVER_TRACE();
    DSPConnectPathM1D pathM1D(Pins.GetNumPins(), DSPConnectPathM(Path));

	dspPM->WriteProperty(UTL_DSP_PR_CONNECT, Pins,
						 UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, pathM1D, UTL_VOID, UTL_VOID, instrToMatrixOnly));
}

//-------------------------------------------------------------------------------------------------
// Sets the sample clock source for passed Pins.
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetClockSource(const PinML& Pins, const DSPClockSourceS& Source)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_CLOCK, Pins, 
		UTL_DSP_SAMPLE_CLOCK_STRUCT(UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK, 
                                    Source, UTL_VOID, UTL_VOID, UTL_VOID, 
                                    UTL_VOID, UTL_VOID));
}


//-------------------------------------------------------------------------------------------------
// Gets the sample clock source for passed Pin.
//-------------------------------------------------------------------------------------------------
DSPClockSourceM UTL_DSP::GetClockSource(const PinM& Pin)
{
	return GetClockSource((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the sample clock source for passed Pins.
//-------------------------------------------------------------------------------------------------
DSPClockSourceM1D UTL_DSP::GetClockSource(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPClockSourceM1D	returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the sample clock reference for passed Pins.
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetClockReference(const PinML& Pins, const DSPClockRefS& Reference)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_CLOCK, Pins, 
		UTL_DSP_SAMPLE_CLOCK_STRUCT(UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK, 
                                    UTL_VOID, Reference, UTL_VOID, UTL_VOID, 
                                    UTL_VOID, UTL_VOID));
}


//-------------------------------------------------------------------------------------------------
// Gets the sample clock reference for passed Pin.
//-------------------------------------------------------------------------------------------------
DSPClockRefM UTL_DSP::GetClockReference(const PinM& Pin)
{
	return GetClockReference((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the sample clock reference for passed Pins.
//-------------------------------------------------------------------------------------------------
DSPClockRefM1D UTL_DSP::GetClockReference(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPClockRefM1D	returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the syncref identifier for which line of sync bus to use for clock source on passed Pins.
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetClockSourceSyncRef(const PinML& Pins, const StringS& SyncRef)
{
    IDRIVER_TRACE();
	IntM1D	SyncLine(Pins.GetNumPins());
	if (UTL_GetSyncRefDestinationLine(SyncRef, Pins, SyncLine))
	{
		dspPM->WriteProperty(UTL_DSP_PR_SAMPLE_CLOCK, Pins, 
			UTL_DSP_SAMPLE_CLOCK_STRUCT(UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK, 
                                        UTL_VOID, UTL_VOID, 
                                        SyncRef, SyncLine, UTL_VOID, 
                                        UTL_VOID));
	}
	else
	{
		UTL_ErrorValueList errors;
		errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
		errors.push_back(UTL_ErrorValueInfo("Pins", Pins));
		std::stringstream msg;
		msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the DSP.SetClockSourceSyncRef() API." << std::endl
		    << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
	}
}


//-------------------------------------------------------------------------------------------------
// Gets the syncref identifier for which line of sync bus to use for clock source on passed Pin.
//-------------------------------------------------------------------------------------------------
StringS UTL_DSP::GetClockSourceSyncRef(const PinM& Pin)
{
	return GetClockSourceSyncRef((const PinML)Pin);
}

//-------------------------------------------------------------------------------------------------
// Gets the syncref identifier for which line of sync bus to use for clock source on passed Pins.
//-------------------------------------------------------------------------------------------------
StringS UTL_DSP::GetClockSourceSyncRef(const PinML& Pins)
{
    IDRIVER_TRACE();
	StringM1D 		syncRefM1D(Pins.GetNumPins());
	StringS			returnValue;
    dspPM->GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF, Pins, syncRefM1D);
	
	// Must return value for first active site.  Can't assume that a site is enabled.
	SiteIter iter = ActiveSites.Begin();
  if (!iter.End())
		returnValue = syncRefM1D[*iter][0];
	
	return returnValue;
}

	
//-------------------------------------------------------------------------------------------------
// Enables interpolation Mode 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableInterpolationMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D			enable(Pins.GetNumPins(), true);
    dspPM->WriteProperty(UTL_DSP_PR_INTERPOLATION_MODE, Pins, enable);
}

//-------------------------------------------------------------------------------------------------
// Disables interpolation Mode 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableInterpolationMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D			disable(Pins.GetNumPins(), false);
    dspPM->WriteProperty(UTL_DSP_PR_INTERPOLATION_MODE, Pins, disable);
}

//-------------------------------------------------------------------------------------------------
// Gets interpolation Mode
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetInterpolationMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	BoolM1D				returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_INTERPOLATION_MODE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetGain(const PinML& Pins, const FloatM& Gain)
{
    FloatM1D gainM1D(Pins.GetNumPins(), Gain);
    SetGain(Pins, gainM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetGain(const PinML& Pins, const FloatM1D& Gain)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_GAIN, Pins, 
                         UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_NO_TYPE_TASK, Gain));
}

//-------------------------------------------------------------------------------------------------
// Sets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetGain(const PinML& Pins, const FloatM& Gain, DSPGainTypeS Type)
{
    FloatM1D gainM1D(Pins.GetNumPins(), Gain);
    SetGain(Pins, gainM1D, Type);
}

//-------------------------------------------------------------------------------------------------
// Sets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetGain(const PinML& Pins, const FloatM1D& Gain, DSPGainTypeS Type)
{
    IDRIVER_TRACE();
    UTL_DSP_GAIN_TASK_ENUM task = (Type == DSP_ANALOG_GAIN ? UTL_DSP_GAIN_ANALOG_TASK  : 
				                   Type == DSP_AUTO_GAIN   ? UTL_DSP_GAIN_AUTO_TASK    :
				                                             UTL_DSP_GAIN_DIGITAL_TASK);
    dspPM->WriteProperty(UTL_DSP_PR_GAIN, Pins, UTL_DSP_GAIN_STRUCT(task, Gain));
}

//-------------------------------------------------------------------------------------------------
// Gets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetGain(const PinM& Pin, DSPGainTypeS Type)
{
    return GetGain((const PinML)Pin, Type)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets gain for output of named Waveform
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetGain(const PinML& Pins, DSPGainTypeS Type)
{
    IDRIVER_TRACE();
    FloatM1D returnValue(Pins.GetNumPins());
    dspPM->GetProperty(Type == DSP_ANALOG_GAIN ? UTL_DSP_PR_ANALOG_GAIN : 
                       Type == DSP_AUTO_GAIN   ? UTL_DSP_PR_AUTO_GAIN   : 
                                                 UTL_DSP_PR_DIGITAL_GAIN, 
                       Pins, returnValue);
    return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Sets common offset Mode
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetOffsetMode(const PinML& Pins, const DSPOffsetModeS& Mode)
{
    IDRIVER_TRACE();
    DSPOffsetModeM1D	mode(Pins.GetNumPins(), DSPOffsetModeM(Mode));
    dspPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, Pins, mode);
}


//-------------------------------------------------------------------------------------------------
// Gets common offset Mode
//-------------------------------------------------------------------------------------------------
DSPOffsetModeM UTL_DSP::GetOffsetMode(const PinM& Pin)
{
	return GetOffsetMode((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets common offset Mode
//-------------------------------------------------------------------------------------------------
DSPOffsetModeM1D UTL_DSP::GetOffsetMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPOffsetModeM1D	returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_OFFSET_MODE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets common mode offset
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetCommonModeOffset(const PinML& Pins, const FloatM& Offset)
{
    FloatM1D	offsetM1D(Pins.GetNumPins(), Offset);
    SetCommonModeOffset(Pins, offsetM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets common mode offset
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetCommonModeOffset(const PinML& Pins, const FloatM1D& Offset)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_OFFSET, Pins, Offset);
}

//-------------------------------------------------------------------------------------------------
// Gets common mode offset
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetCommonModeOffset(const PinM& Pin)
{
    return GetCommonModeOffset((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets common mode offset
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetCommonModeOffset(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_OFFSET, Pins, returnValue);
    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the instrument into low precsion Mode which allows for faster and smaller captures, but at
// a cost of resolution (reduced from default of 24 to 27 bits down to 14 bits per sample)
///-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableLowPrecisionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D		enable(Pins.GetNumPins(), true);
    dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, Pins, enable);
}

//-------------------------------------------------------------------------------------------------
// Removes the instrument from low precision mode
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableLowPrecisionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D		disable(Pins.GetNumPins(), false);
    dspPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, Pins, disable);
}

//-------------------------------------------------------------------------------------------------
// Gets the State of low precision Mode
//-------------------------------------------------------------------------------------------------
BoolM UTL_DSP::GetLowPrecisionMode(const PinM& Pin)
{
	return GetLowPrecisionMode((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the State of low precision Mode
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetLowPrecisionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	BoolM1D			returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_LOW_PRECISION_MODE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the sampling Mode to allow for very low sampling rates (but no anti-alias filtering available)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableLowSamplingMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D			enable(Pins.GetNumPins(), true);
    dspPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, Pins, enable);
}

//-------------------------------------------------------------------------------------------------
// Disables low sampling mode
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableLowSamplingMode(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D		disable(Pins.GetNumPins(), false);
    dspPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, Pins, disable);
}

//-------------------------------------------------------------------------------------------------
// Gets the State of low sampling Mode
//-------------------------------------------------------------------------------------------------
BoolM UTL_DSP::GetLowSamplingMode(const PinM& Pin)
{
	return GetLowSamplingMode((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the State of low sampling Mode
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetLowSamplingMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	BoolM1D			returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, Pins, returnValue);
	return returnValue;
}

	
//-------------------------------------------------------------------------------------------------
// Enables upconversion (Carrier Frequency must be given)
// (only for HSB instrument)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableUpconversionMode(const PinML& Pins, const FloatM& Carrier, const DSPQInversionM& QInversion)
{
  int const numPins(Pins.GetNumPins());
  FloatM1D carrierM1D(numPins, Carrier);
  DSPQInversionM1D qInversionM1D(numPins, QInversion);
  EnableUpconversionMode(Pins, carrierM1D, qInversionM1D);
}
	
//-------------------------------------------------------------------------------------------------
// Enables upconversion (Carrier Frequency must be given)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableUpconversionMode(const PinML& Pins, const FloatM1D& Carrier, const DSPQInversionM1D& QInversion)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_UPCONVERSION, Pins, 
		UTL_DSP_UPCONVERSION_STRUCT(UTL_DSP_UPCONVERSION_ENABLE_TASK, Carrier, QInversion));
}
    
//-------------------------------------------------------------------------------------------------
// Disables upconversion
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableUpconversionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_UPCONVERSION, Pins, 
        UTL_DSP_UPCONVERSION_STRUCT(UTL_DSP_UPCONVERSION_DISABLE_TASK, 
                                    UTL_VOID, UTL_VOID));
}
	
//-------------------------------------------------------------------------------------------------
// Gets the state of upconversion mode
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetUpconversionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	BoolM1D			returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_UPCONVERSION_STATUS, Pins, returnValue);
	return returnValue;
}
	
//-------------------------------------------------------------------------------------------------
// Gets the state of Q inversion mode
//-------------------------------------------------------------------------------------------------
DSPQInversionM1D UTL_DSP::GetQInversion(const PinML& Pins)
{
    IDRIVER_TRACE();
	DSPQInversionM1D	returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_Q_INVERSION, Pins, returnValue);
	return returnValue;
}
	
#if 0

//-------------------------------------------------------------------------------------------------
// Sets interpolation ratio
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetInterpolationRatio(const PinML& Pins, const UnsignedM& Ratio)
{
    UnsignedM1D ratioM1D(Pins.GetNumPins(), Ratio);
	SetInterpolationRatio(Pins, ratioM1D);
}
    
//-------------------------------------------------------------------------------------------------
// Sets interpolation ratio
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetInterpolationRatio(const PinML& Pins, const UnsignedM1D& Ratio)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_INTERPOLATION_RATIO, Pins, Ratio);
}
    
#else

//-------------------------------------------------------------------------------------------------
// Sets interpolation ratio
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetInterpolationRatio(const StringS& Waveform, const UnsignedM& Ratio)
{
    IDRIVER_TRACE();
    UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
    if (!waveform)
	return;
    waveform->SetInterpolationRatio(Ratio);
}
    
#endif

//-------------------------------------------------------------------------------------------------
// Gets interpolation ratio
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::GetInterpolationRatio(const PinM& Pin)
{
	return GetInterpolationRatio((const PinML)Pin)[0];
}
   
//-------------------------------------------------------------------------------------------------
// Gets interpolation ratio
//-------------------------------------------------------------------------------------------------
UnsignedM1D UTL_DSP::GetInterpolationRatio(const PinML& Pins)
{
    IDRIVER_TRACE();
	UnsignedM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_INTERPOLATION_RATIO, Pins, returnValue);
	return returnValue;
}
	
	
//-------------------------------------------------------------------------------------------------
// Enables downconversion
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableDownconversionMode(const PinML& Pins, const FloatM& Carrier, const FloatM& IF)
{
  int const numPins(Pins.GetNumPins());
  FloatM1D carrierM1D(numPins, Carrier);
  FloatM1D intermediateFreqM1D(numPins, IF);
  EnableDownconversionMode(Pins, carrierM1D, intermediateFreqM1D);
}
	
//-------------------------------------------------------------------------------------------------
// Enables downconversion
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableDownconversionMode(const PinML& Pins, const FloatM1D& Carrier, const FloatM1D& IF)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, Pins, 
		UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_ENABLE_TASK, Carrier, IF));
}
    
//-------------------------------------------------------------------------------------------------
// Disables downconversion
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableDownconversionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, Pins, 
        UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_DISABLE_TASK, 
                                      UTL_VOID, UTL_VOID));
}
	
//-------------------------------------------------------------------------------------------------
// Gets the state of downconversion mode
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetDownconversionMode(const PinML& Pins)
{
    IDRIVER_TRACE();
	BoolM1D			returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, Pins, returnValue);
	return returnValue;
}
	
//-------------------------------------------------------------------------------------------------
// Gets the carrier frequency used in downconversion
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetCarrier(const PinM& Pin)
{
	return GetCarrier((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the carrier frequency used in downconversion
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetCarrier(const PinML& Pins)
{
    IDRIVER_TRACE();
	FloatM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_CARRIER, Pins, returnValue);
	return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Gets the local oscillator frequency used in downconversion
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetLOFrequency(const PinM& Pin)
{
	return GetLOFrequency((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the local oscillator frequency used in downconversion 
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetLOFrequency(const PinML& Pins)
{
  IDRIVER_TRACE();
  int const numPins(Pins.GetNumPins());
  FloatM1D returnValue(numPins);
  FloatM1D intermediateFreq(numPins);
  FloatM1D carrierFreq(numPins);
  dspPM->GetProperty(UTL_DSP_PR_CARRIER, Pins, carrierFreq);
  dspPM->GetProperty(UTL_DSP_PR_IF, Pins, intermediateFreq);
  returnValue = carrierFreq - intermediateFreq;
  return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the intermediate frequency used in downconversion
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetIF(const PinM& Pin)
{
	return GetIF((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the intermediate frequency used in downconversion
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetIF(const PinML& Pins)
{
    IDRIVER_TRACE();
	FloatM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_IF, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets decimation ratio
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::GetDecimationRatio(const PinM& Pin)
{
	return GetDecimationRatio((const PinML)Pin)[0];
}
   
//-------------------------------------------------------------------------------------------------
// Gets decimation ratio
//-------------------------------------------------------------------------------------------------
UnsignedM1D UTL_DSP::GetDecimationRatio(const PinML& Pins)
{
    IDRIVER_TRACE();
	UnsignedM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_DECIMATION_RATIO, Pins, returnValue);
	return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Gets Point Clock Divider Value (applicable to DIGHSB)
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::GetPointClockDivider(const PinM& Pin)
{
    return GetPointClockDivider((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets Point Clock Divider Value (applicable to DIGHSB)
//-------------------------------------------------------------------------------------------------
UnsignedM1D UTL_DSP::GetPointClockDivider(const PinML& Pins)
{
    IDRIVER_TRACE();
    UnsignedM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_DIVIDER_VALUE, Pins, returnValue);
    return returnValue;
}
	
//-------------------------------------------------------------------------------------------------
// Connects a trigger internal
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ConnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const UnsignedS& Count, const FloatS& Period)
{
  IDRIVER_TRACE();
  dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
    UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, Type, UTL_VOID, UTL_VOID, UTL_VOID, Count, Period));
}

//-------------------------------------------------------------------------------------------------
// Connects a trigger of specified type to the SyncBus
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ConnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const StringS& SyncRef, const DSPTriggerEventS& Event)
{
  IDRIVER_TRACE();
  IntM1D SyncLine(Pins.GetNumPins(), -1);
  if (!UTL_GetSyncRefDestinationLine(SyncRef, Pins, SyncLine)) {
    if (!UTL_GetSyncRefSourceLine(SyncRef, Pins, SyncLine)) {
      UTL_ErrorValueList errors;
      errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
      errors.push_back(UTL_ErrorValueInfo("Pins", Pins));
      std::stringstream msg;
      msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the DSP.ConnectTrigger() API." << std::endl
          << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition, missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
      return;
    }
  }
  dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins,
                       UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, Type, Event, SyncRef, SyncLine, UTL_VOID, UTL_VOID));
}


//-------------------------------------------------------------------------------------------------
// Connects a trigger of specified type to the DUT
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ConnectDUTTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const DSPTriggerEventS& Event)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
		UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_DUT_TASK, Type, Event, 
                                       UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//---------- version for Nighthawk
void UTL_DSP::SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInVolts, const FloatS& EnvelopeFilterParam,
                                         const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency)
{
    // profiler
    IDRIVER_TRACE();
	    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
					  UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK, Event,
									 ThresholdLevelInVolts, EnvelopeFilterParam, UTL_VOID, FilterTypeFrequency, false));
}

//-------------------------------------------------------------------------------------------------
// Returns true if passed type of trigger is currently connected.
//-------------------------------------------------------------------------------------------------
ConnectStateM UTL_DSP::GetTriggerConnectState(const PinM& Pin, const DSPTriggerTypeS& Type)
{
	return GetTriggerConnectState((const PinML)Pin, Type)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the type of currently connected trigger
//-------------------------------------------------------------------------------------------------
ConnectStateM1D UTL_DSP::GetTriggerConnectState(const PinML& Pins, const DSPTriggerTypeS& Type)
{
    IDRIVER_TRACE();

	ConnectStateM1D		returnValue(Pins.GetNumPins());

    if (Type == DSP_TRIGGER_START)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_START, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STEP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_STEP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_STOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_LOOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_LOOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_NEXT)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_NEXT, Pins, returnValue);
    else if (Type == DSP_TRIGGER_GATE)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_GATE, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_1)
        dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_MARKER_1, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_2)
        dspPM->GetProperty(UTL_DSP_PR_TRIGGER_STATUS_MARKER_2, Pins, returnValue);

	return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Gets the event of the currently connected trigger
//-------------------------------------------------------------------------------------------------
DSPTriggerEventM UTL_DSP::GetTriggerEvent(const PinM& Pin, const DSPTriggerTypeS& Type)
{
	return GetTriggerEvent((const PinML)Pin, Type)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the event of the currently connected trigger
//-------------------------------------------------------------------------------------------------
DSPTriggerEventM1D UTL_DSP::GetTriggerEvent(const PinML& Pins, const DSPTriggerTypeS& Type)
{
    IDRIVER_TRACE();

	DSPTriggerEventM1D	returnValue(Pins.GetNumPins());

    if (Type == DSP_TRIGGER_START)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_START, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STEP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_STEP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_STOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_LOOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_LOOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_NEXT)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_NEXT, Pins, returnValue);
    else if (Type == DSP_TRIGGER_GATE)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_GATE, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_1)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_MARKER_1, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_2)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_EVENT_MARKER_2, Pins, returnValue);

	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the source of the currently connected trigger
//-------------------------------------------------------------------------------------------------
DSPTriggerSourceM UTL_DSP::GetTriggerSource(const PinM& Pin, const DSPTriggerTypeS& Type)
{
	return GetTriggerSource((const PinML)Pin, Type)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the source of the currently connected trigger
//-------------------------------------------------------------------------------------------------
DSPTriggerSourceM1D UTL_DSP::GetTriggerSource(const PinML& Pins, const DSPTriggerTypeS& Type)
{
    IDRIVER_TRACE();

	DSPTriggerSourceM1D	returnValue(Pins.GetNumPins());

    if (Type == DSP_TRIGGER_START)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_START, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STEP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_STEP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_STOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_LOOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_LOOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_NEXT)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_NEXT, Pins, returnValue);
    else if (Type == DSP_TRIGGER_GATE)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_GATE, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_1)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_MARKER_1, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_2)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SOURCE_MARKER_2, Pins, returnValue);

	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Gets the syncbus line used for the currently connected trigger
//-------------------------------------------------------------------------------------------------
StringM UTL_DSP::GetTriggerSyncRef(const PinM& Pin, const DSPTriggerTypeS& Type)
{
	return GetTriggerSyncRef((const PinML)Pin, Type)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the syncbus line used for the currently connected trigger
//-------------------------------------------------------------------------------------------------
StringM1D UTL_DSP::GetTriggerSyncRef(const PinML& Pins, const DSPTriggerTypeS& Type)
{
    IDRIVER_TRACE();

	StringM1D		returnValue(Pins.GetNumPins());

    if (Type == DSP_TRIGGER_START)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STEP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STEP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_STOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_LOOP)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_LOOP, Pins, returnValue);
    else if (Type == DSP_TRIGGER_NEXT)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_NEXT, Pins, returnValue);
    else if (Type == DSP_TRIGGER_GATE)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_GATE, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_1)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_1, Pins, returnValue);
    else if (Type == DSP_TRIGGER_MARKER_2)
      dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_2, Pins, returnValue);

	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Disconnects the currently connected trigger
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisconnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
		UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, Type, UTL_VOID, 
                                       UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DSP::ReadDigitizerTriggerSkew()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//---------- M1D version
void UTL_DSP::ReadDigitizerTriggerSkew(const PinML& Pins, UnsignedM1D& Data, const UnsignedM1D& SimData)
{
  // profiler
  IDRIVER_TRACE();

    // FIXME later change to use built feature for properties to handle SimData. It will have to change for both RF and DSP s
	if ((using_sim) && (SimData != UTL_VOID))
		  Data = SimData;

	// no sim
	else
	{
		// resize data if needed
		if (Data.GetSize() == 0)
			Data.Resize(Pins.GetNumPins());

		// calls dsp driver to read back the trigger skew register
		dspPM->GetProperty(UTL_DSP_PR_TRIGGER_SKEW, Pins, Data);
	}
}


//---------- M version
void UTL_DSP::ReadDigitizerTriggerSkew(const PinM& Pin, UnsignedM& Data, const UnsignedM& SimData)
{
  // read into temporary array
	UnsignedM1D data(1);
	ReadDigitizerTriggerSkew(Pin, data, UnsignedM1D(1, SimData));

	// copy temporary data to return variable
	Data = data[0];
}



//-------------------------------------------------------------------------------------------------
// Sets the input impedance
// NOTE: This is a wrapper that calls the M1D version
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetDUTImpedance(const PinML& Pins, const FloatM& Impedance)
{
    FloatM1D impedanceM1D(Pins.GetNumPins(), Impedance);
	SetDUTImpedance(Pins, impedanceM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets the input impedance
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetDUTImpedance(const PinML& Pins, const FloatM1D& Impedance)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_DUT_IMPEDANCE, Pins, Impedance);
}

//-------------------------------------------------------------------------------------------------
// Gets the input impedance
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetDUTImpedance(const PinM& Pin)
{
	return GetDUTImpedance((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the input impedance
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetDUTImpedance(const PinML& Pins)
{
    IDRIVER_TRACE();
	FloatM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_DUT_IMPEDANCE, Pins, returnValue);
	return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Sets sequencer jump 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetSequencerJump(const PinML& Pins, const StringM1D& JumpLabel)
{
  IDRIVER_TRACE();

    dspPM->WriteProperty(UTL_DSP_PR_SEQUENCER_JUMP, Pins, JumpLabel);  
}


//-------------------------------------------------------------------------------------------------
// Sets sequencer flag 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetSequencerFlag(const PinML& Pins, const DSPSequencerFlagS& Flag, const BoolM1D& Value)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_SEQUENCER, Pins, 
		UTL_DSP_SEQUENCER_STRUCT (UTL_DSP_SEQUENCER_SET_TASK, Flag, Value));
}


//-------------------------------------------------------------------------------------------------
// Gets sequencer flag  
//-------------------------------------------------------------------------------------------------
BoolM UTL_DSP::ReadSequencerFlag(const PinM& Pin, const DSPSequencerFlagM& Flag)
{
#if 0
    IDRIVER_TRACE();
	BoolM1D				returnValue(1);
    
    dspPM->GetProperty(UTL_DSP_PR_SEQUENCER_FLAG_VALUE, Pin, returnValue);
	
    return returnValue[0];
#endif
    DSPSequencerFlagM1D FlagM1D(1, DSPSequencerFlagM(Flag));
    return ReadSequencerFlag((const PinML)Pin, FlagM1D)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets sequencer flag
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::ReadSequencerFlag(const PinML& Pins, const DSPSequencerFlagM1D& Flag)
{
    IDRIVER_TRACE();
  
	BoolM1D	returnValue(Pins.GetNumPins());
        UTL_DSP_READ_SEQ_FLAG_STRUCT rseq(UTL_DSP_READ_FLAG_TASK, UTL_VOID, (DSPSequencerFlagM1D&)Flag, returnValue);
   
        dspPM->GetProperty(UTL_DSP_PR_SEQUENCER_FLAG_VALUE, Pins, rseq); 
	
    return returnValue;
}


//-------------------------------------------------------------------------------------------------
// Gets all sequencer flags
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::ReadAllSequencerFlags(const PinM& Pin)
{
    IDRIVER_TRACE();
	UnsignedM1D			returnValue(1);
    
    dspPM->GetProperty(UTL_DSP_PR_SEQUENCER_FLAGS_VALUE, Pin, returnValue);
	
    return returnValue[0];
}

//-------------------------------------------------------------------------------------------------
// Gets all sequencer flags
//-------------------------------------------------------------------------------------------------
UnsignedM1D UTL_DSP::ReadAllSequencerFlags(const PinML& Pins)
{
    IDRIVER_TRACE();
	UnsignedM1D			returnValue(Pins.GetNumPins());
    
    dspPM->GetProperty(UTL_DSP_PR_SEQUENCER_FLAGS_VALUE, Pins, returnValue);
	
    return returnValue;
}
    
//-------------------------------------------------------------------------------------------------
// Waits for a sequencer flag 
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::WaitForSequencerFlag(const PinML& Pins, const DSPSequencerFlagS& Flag, const BoolM1D& Value)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
	BoolM1D		     returnValue(Pins.GetNumPins());

	dspPM->WriteProperty(UTL_DSP_PR_SEQUENCER, Pins, 
        UTL_DSP_SEQUENCER_STRUCT (UTL_DSP_SEQUENCER_WAIT_TASK, Flag, Value));
        UTL_DSP_READ_SEQ_FLAG_STRUCT rseq(UTL_DSP_READ_TIMEOUT_TASK, (DSPSequencerFlagS&)Flag, UTL_VOID, returnValue);
   
        dspPM->GetProperty(UTL_DSP_PR_SEQUENCER_FLAG_VALUE, Pins, rseq); 

	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the Value to be used for invalid measure data
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetInvalidMeasureValue(const PinML& Pins, const FloatM& Value)
{
    FloatM1D ValueM1D(Pins.GetNumPins(), Value);
	SetInvalidMeasureValue(Pins, ValueM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets the Value to be used for invalid measure data
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetInvalidMeasureValue(const PinML& Pins, const FloatM1D& Value)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE, Pins, Value);
}

//-------------------------------------------------------------------------------------------------
// Gets the Value to be used for invalid measure data
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetInvalidMeasureValue(const PinM& Pin)
{
	return GetInvalidMeasureValue((const PinML)Pin)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the Value to be used for invalid measure data
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetInvalidMeasureValue(const PinML& Pins)
{
    IDRIVER_TRACE();
	FloatM1D		returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE, Pins, returnValue);
	return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Enables real-time frequency response calibration
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableTimeDomainCalibration(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D enable(Pins.GetNumPins(), true);
    dspPM->WriteProperty(UTL_DSP_PR_TIME_DOMAIN_CALIBRATION, Pins, enable);
}

//-------------------------------------------------------------------------------------------------
// Disables real-time frequency response calibration
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableTimeDomainCalibration(const PinML& Pins)
{
    IDRIVER_TRACE();
    BoolM1D disable(Pins.GetNumPins(), false);
    dspPM->WriteProperty(UTL_DSP_PR_TIME_DOMAIN_CALIBRATION, Pins, disable);
}

//-------------------------------------------------------------------------------------------------
// Prepares hardware for execution on a set of pins established by previous waveform selections.  
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Prepare()
{
	IDRIVER_TRACE();

#ifdef DSP_TRACE
	printf("TRACE[DSP]=> Entering Prepare()\n");
#endif

	if (dspWM->GetPrepared())
		return;

	const PinML&	pins = dspWM->GetPinsToPrepare();
	int const numPins(pins.GetNumPins());
	if (!numPins) {
		UTL_ReportError(UTL_ERR_INVALID_SETUP, "No Selected Waveform(s)", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return;
	}

#ifdef DSP_TRACE
	printf("TRACE[DSP]=> There are %u pins to prepare {", numPins);
	for (PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
	{
		printf("%s, ", (const char *)((*pinItr).GetName()));
	}
	printf("}\n");
#endif
  
    // The 1 in this property write is not used by any physical drivers so the awgnh driver
    // uses it to tell that the prepare came from the DSP driver (not the RF driver).
    // RF driver sends value of 2
    // AWGNH hanldes Prepare from RF driver differently than from DSP driver
  
	dspPM->WriteProperty(UTL_DSP_PR_PREPARE, pins, 1);
	dspWM->SetPrepared();

#ifdef DSP_TRACE
	printf("TRACE[DSP]=> Leaving Prepare()\n");
#endif

}

//-------------------------------------------------------------------------------------------------
// Starts execution on specified Pins 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Start(const PinML& Pins)
{
	IDRIVER_TRACE();

#ifdef DSP_TRACE
	std::cout << "TRACE[DSP]=> Entering Start()" << std::endl;
#endif

	if (dspWM->GetPrepared())
	{
		delayMgr->WaitForSystem(); // Wait for system delays
		dspPM->WriteProperty(UTL_DSP_PR_START, Pins, 1);
	}
	else
		UTL_ReportError(UTL_ERR_INVALID_SETUP, "Waveform(s) not Prepared", Pins, NO_SITES, UTL_VOID, __FILE__, __LINE__);

#ifdef DSP_TRACE
	std::cout << "TRACE[DSP]=> Leaving Start()" << std::endl;
#endif
}

//-------------------------------------------------------------------------------------------------
// Stops execution on specified Pins  
//-------------------------------------------------------------------------------------------------

void UTL_DSP::Stop(const PinML& Pins)
{
    Stop(Pins, BoolM1D(Pins.GetNumPins(), false));
}


void UTL_DSP::Stop(const PinML& Pins, BoolM HoldLastValue)
{
    Stop(Pins, BoolM1D(Pins.GetNumPins(), HoldLastValue));
}

void UTL_DSP::Stop(const PinML& Pins, BoolM1D HoldLastValue)
{
    IDRIVER_TRACE();
	
#ifdef DSP_TRACE
    printf("TRACE[DSP]=> Entering Stop()\n");
#endif

    dspPM->WriteProperty(UTL_DSP_PR_STOP, Pins, UTL_DSP_STOP_STRUCT(UTL_DSP_STOP_TASK, HoldLastValue));
    
#ifdef DSP_TRACE
    printf("TRACE[DSP]=> Leaving Stop()\n");
#endif
}

//-------------------------------------------------------------------------------------------------
// Sets Timeout for wait operations  
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetTimeout(const FloatS& Timeout)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_TIMEOUT, Timeout);
}

//-------------------------------------------------------------------------------------------------
// Gets Timeout for wait operations  
//-------------------------------------------------------------------------------------------------
FloatS UTL_DSP::GetTimeout()
{
    IDRIVER_TRACE();
	FloatS			returnValue;
    dspPM->GetProperty(UTL_DSP_PR_TIMEOUT, returnValue);
	return returnValue;
}
    
//-------------------------------------------------------------------------------------------------
// Reads overrange flag  
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::ReadOverrangeFlag(const PinML& Pins )
{
	return ReadOverrangeFlag( Pins, DSP_OVERRANGE_DEFAULT );
}
    
BoolM1D UTL_DSP::ReadOverrangeFlag(const PinML& Pins, const DSPOverrangeS &Overrange )
{
	IDRIVER_TRACE();
	const DSPOverrangeM1D mode(Pins.GetNumPins(), static_cast<DSP_OVERRANGE>(Overrange));
	dspPM->WriteProperty(UTL_DSP_PR_OVERRANGE_MODE, Pins, mode);
	BoolM1D returnValue(Pins.GetNumPins());
	BoolM1D returnSim(Pins.GetNumPins(), false);
	dspPM->ReadProperty(UTL_DSP_PR_OVERRANGE_FLAG, Pins, returnValue, returnSim);
	return returnValue;
}
    
//-------------------------------------------------------------------------------------------------
// Waits for completion of execution up to Timeout Value 
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::Wait(const PinML& Pins)
{
    IDRIVER_TRACE();
    UTL_MEASURE_WAIT_TIME();
	BoolM1D			returnValue(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_WAIT, Pins, returnValue);
	return returnValue;
}
	
//-------------------------------------------------------------------------------------------------
// Enables markers  
//-------------------------------------------------------------------------------------------------
void UTL_DSP::EnableMarker(const PinML& Pins, const DSPMarkerS& Marker)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
        UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_ENABLE_TASK, NULL, Marker, UTL_VOID, false));
}
	
//-------------------------------------------------------------------------------------------------
// Disables markers  
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DisableMarker(const PinML& Pins, const DSPMarkerS& Marker)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
		UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_DISABLE_TASK, NULL, Marker, UTL_VOID, false));
}


//-------------------------------------------------------------------------------------------------
// Gets the State of Marker (enabled or disabled)
//-------------------------------------------------------------------------------------------------
BoolM UTL_DSP::GetMarkerState(const PinM& Pin, const DSPMarkerS& Marker)
{
	return GetMarkerState((const PinML)Pin, Marker)[0];
}

//-------------------------------------------------------------------------------------------------
// Gets the State of Marker (enabled or disabled)
//-------------------------------------------------------------------------------------------------
BoolM1D UTL_DSP::GetMarkerState(const PinML& Pins, const DSPMarkerS& Marker)
{
    IDRIVER_TRACE();
	BoolM1D			returnValue(Pins.GetNumPins());

    dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
      UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_GET_STATE_TASK, NULL, Marker, UTL_VOID, false));
    dspPM->GetProperty(UTL_DSP_PR_MARKER_STATE, Pins, returnValue);

    return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Loads data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadMarkers(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& Data)
{
    LoadMarkers(Waveform, Pins, DSP_MARKER_ALL, Data, false);
}


//-------------------------------------------------------------------------------------------------
// Loads data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data)
{
  IDRIVER_TRACE();
  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // load markers
  dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
    UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_LOAD_TASK, waveform, Marker, Data, false));
}

//-------------------------------------------------------------------------------------------------
// Loads data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadMarkers(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& Data, const BoolS& singleShot)
{
    LoadMarkers(Waveform, Pins, DSP_MARKER_ALL, Data, singleShot);
}


//-------------------------------------------------------------------------------------------------
// Loads data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const BoolS& singleShot)
{
  IDRIVER_TRACE();

  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // load markers
  dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
    UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_LOAD_TASK, waveform, Marker, Data, singleShot));
}


//-------------------------------------------------------------------------------------------------
// Clear specified Marker for the given waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ClearMarker(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker)
{
  IDRIVER_TRACE();

  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // load markers
  dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
    UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_CLEAR_TASK, waveform, Marker, UTL_VOID, UTL_VOID));
}



//-------------------------------------------------------------------------------------------------
// Clear specified Marker for the given waveform
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ClearMarker(const StringS& Waveform, const PinML& Pins)
{
  IDRIVER_TRACE();

  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // load markers
  dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, 
    UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_CLEAR_TASK, waveform, DSP_MARKER_ALL, UTL_VOID, UTL_VOID));
}



//-------------------------------------------------------------------------------------------------
// Gets data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadMarkers(const StringS& Waveform, const PinM& Pin, UnsignedM1D& Data, const UnsignedM1D& SimData)
{
  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // find max number of points
  unsigned int max_points = Data.GetSize();
  if (max_points == 0)
  {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      unsigned int points = waveform->GetPoints()[*siter];
      if (points > max_points)
        max_points = points;
    }
    Data.Resize(max_points);
  }

  UnsignedM2D data(1, max_points);
  ReadMarkers(Waveform, (const PinML&)Pin, DSP_MARKER_ALL, data, SimData);
  Data = data[0];
}

//-------------------------------------------------------------------------------------------------
// Gets data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadMarkers(const StringS& Waveform, const PinM& Pin, const DSPMarkerS& Marker, UnsignedM1D& Data, const UnsignedM1D& SimData)
{
  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // find max number of points
  unsigned int max_points = Data.GetSize();
  if (max_points == 0)
  {
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      unsigned int points = waveform->GetPoints()[*siter];
      if (points > max_points)
        max_points = points;
    }
    Data.Resize(max_points);
  }

  UnsignedM2D data(1, max_points);
  ReadMarkers(Waveform, (const PinML&)Pin, Marker, data, SimData);
  Data = data[0];
}

//-------------------------------------------------------------------------------------------------
// Gets data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadMarkers(const StringS& Waveform, const PinML& Pins, UnsignedM2D& Data, const UnsignedM2D& SimData)
{
  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // find max number of points
  unsigned int max_points = Data.GetSize();

  if (max_points == 0)
  {

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
      unsigned int points = waveform->GetPoints()[*siter];
      if (points > max_points)
        max_points = points;
    }

    Data.Resize(Pins.GetNumPins(), max_points);
  }

  UnsignedM2D data(Pins.GetNumPins(), max_points);
  ReadMarkers(Waveform, Pins, DSP_MARKER_ALL, data, SimData);
  Data = data;
}

//-------------------------------------------------------------------------------------------------
// Gets data for specified Marker
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, UnsignedM2D& Data, const UnsignedM2D& SimData)
{
  IDRIVER_TRACE();
  // check if waveform already defined
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // find max number of points
  unsigned int max_points = Data.GetSize(1);
  if (max_points == 0)
  {
    int const numPins(Pins.GetNumPins());
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex)
      {
        unsigned int points = waveform->GetPoints()[*siter];
        if (points > max_points)
          max_points = points;
      }
    Data.Resize(numPins, max_points);
  }

  dspPM->WriteProperty(UTL_DSP_PR_MARKER, Pins, UTL_DSP_MARKER_STRUCT (UTL_DSP_MARKER_READ_TASK, waveform, Marker, SimData, false));
  dspPM->ReadProperty(UTL_DSP_PR_MARKER_DATA, Pins, Data, SimData);
}

//-------------------------------------------------------------------------------------------------
// Sets the output Value to the static DC voltage
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetStaticDCOutput(const PinML& Pins, const FloatM& Voltage)
{
  FloatM1D voltageM1D(Pins.GetNumPins(), Voltage);
  SetStaticDCOutput(Pins, voltageM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets the output Value to the static DC voltage
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetStaticDCOutput(const PinML& Pins, const FloatM1D& Voltage)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_STATIC_DC, Pins, Voltage);
}

//-------------------------------------------------------------------------------------------------
// Sets the output Value to the static DC voltage on Stop()
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetStaticDCOutputOnStop(const PinML& Pins, const FloatM& Voltage)
{
  FloatM1D voltageM1D(Pins.GetNumPins(), Voltage);
  SetStaticDCOutputOnStop(Pins, voltageM1D);
}

//-------------------------------------------------------------------------------------------------
// Sets the output Value to the static DC voltage
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetStaticDCOutputOnStop(const PinML& Pins, const FloatM1D& Voltage)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_STOP_LEVEL, Pins, Voltage);
}

/////////////////////////////////////////////////////////////////////////////////////////////
//  WAVEFORM BASED METHODS - The set interfaces must support "M" arguments that pertain to 
//  settings which are in common to all Pins defined in the Waveform. The get interfaces must 
//  support returning "M" settings which pertain to the Waveform as a whole once again.
/////////////////////////////////////////////////////////////////////////////////////////////
    
//-------------------------------------------------------------------------------------------------
// Creates a named arbitrary waveform that will contain real data (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineWaveform(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();
	
	// Create new waveform and add to waveform manager.
	UTL_DSP_ARBITRARY_WAVEFORM*	waveform = new UTL_DSP_ARBITRARY_WAVEFORM(Waveform, Pins, UTL_REAL);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
		
	// Give physical driver the opportunity to add it's own concept of a waveform if it needs this.
	// GJW - Commented out, functionality moved to Prepare statement (no need for property at this time)
	//dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, waveform));
}
    
//-------------------------------------------------------------------------------------------------
// Creates a named arbitrary waveform that will contain complex data  (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineComplexWaveform(const StringS& Waveform, const PinML& Pins)
{
    IDRIVER_TRACE();

	// Create new waveform and add to waveform manager.
	UTL_DSP_ARBITRARY_WAVEFORM*	waveform = new UTL_DSP_ARBITRARY_WAVEFORM(Waveform, Pins, UTL_COMPLEX);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
		
	// Give physical driver the opportunity to add it's own concept of a waveform if it needs this.
	// GJW - Commented out, functionality moved to Prepare statement (no need for property at this time)
	//dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, waveform));
}
    
//-------------------------------------------------------------------------------------------------
// Creates a sine waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineSineWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& Amplitude, 
								 const FloatM& Offset, const FloatM& Frequency, const FloatM& Phase, 
								 const UnsignedM& Points)
{
    IDRIVER_TRACE();
	
	// Create new waveform and add to waveform manager.
	UTL_DSP_SINE_WAVEFORM*	waveform = new UTL_DSP_SINE_WAVEFORM(Waveform, Pins, Amplitude, Offset, Frequency, Phase, Points);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
		
	// Give physical driver the opportunity to add it's own concept of a waveform if it needs this.
	// GJW - Commented out, functionality moved to Prepare statement (no need for property at this time)
	//dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, waveform));
}
    
//-------------------------------------------------------------------------------------------------
// Creates a ramp waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineRampWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& StartLevel, 
								 const FloatM& StopLevel, const UnsignedM& Points)
{
    IDRIVER_TRACE();
	
	// Create new waveform and add to waveform manager.
	UTL_DSP_RAMP_WAVEFORM*	waveform = new UTL_DSP_RAMP_WAVEFORM(Waveform, Pins, StartLevel, StopLevel, Points);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
		
	// Give physical driver the opportunity to add it's own concept of a waveform if it needs this.
	// GJW - Commented out, functionality moved to Prepare statement (no need for property at this time)
	//dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, waveform));
}
    
//-------------------------------------------------------------------------------------------------
// Creates a triangle waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineTriangleWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& StartLevel, 
									 const FloatM& PeakLevel, const UnsignedM& Points)
{
    IDRIVER_TRACE();
	
	// Create new waveform and add to waveform manager.
	UTL_DSP_TRIANGLE_WAVEFORM*	waveform = new UTL_DSP_TRIANGLE_WAVEFORM(Waveform, Pins, StartLevel, PeakLevel, Points);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
		
	// Give physical driver the opportunity to add it's own concept of a waveform if it needs this.
	// GJW - Commented out, functionality moved to Prepare statement (no need for property at this time)
	//dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DEFINE_TASK, waveform));
}

//-------------------------------------------------------------------------------------------------
// Creates a triangle waveform (becomes property of WM) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineNullWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& Frequency, 
																 const FloatM& Amplitude, const FloatM& Phase, const FloatM& Offset)
{
    IDRIVER_TRACE();
	
	// Create new waveform and add to waveform manager.
	UTL_DSP_NULL_WAVEFORM* waveform = new UTL_DSP_NULL_WAVEFORM(Waveform, Pins, Frequency, Amplitude, Phase, Offset);
	if (dspWM->Contains(waveform))
		// Give physical driver the opportunity to clean up waveform about to be deleted in Add().
		dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_TASK, waveform));
	dspWM->Add(waveform);
}

//-------------------------------------------------------------------------------------------------
// Gets the Waveform type for named Waveform
//-------------------------------------------------------------------------------------------------
DSPWaveformTypeS UTL_DSP::GetWaveformType(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform); // report error if waveform is not found
  if (!waveform)
    return UTL_VOID;

  DSPWaveformTypeS  returnValue(UTL_VOID);
  switch (waveform->GetType()) {
  case UTL_WAVEFORM_TYPE_ARBITRARY: {
    const UTL_DSP_ARBITRARY_WAVEFORM *arbitraryWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
    bool isComplex(arbitraryWaveform != NULL && arbitraryWaveform->IsComplex());
    returnValue = isComplex ? DSPWaveformTypeS(DSP_WAVEFORM_COMPLEX) : DSPWaveformTypeS(DSP_WAVEFORM_REAL);
    break;
  }
  case UTL_WAVEFORM_TYPE_SINE:
    returnValue = DSPWaveformTypeS(DSP_WAVEFORM_SINEWAVE);
    break;
  case UTL_WAVEFORM_TYPE_NULL_SINE:
    returnValue = DSPWaveformTypeS(DSP_WAVEFORM_NULL_SINEWAVE);
    break;
  case UTL_WAVEFORM_TYPE_RAMP:
    returnValue = DSPWaveformTypeS(DSP_WAVEFORM_RAMP);
    break;
  case UTL_WAVEFORM_TYPE_TRIANGLE:
    returnValue = DSPWaveformTypeS(DSP_WAVEFORM_TRIANGLE);
    break;
  }
  return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Creates a Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DefineSequence(const StringS& Sequence, const PinML& Pins)
{
    IDRIVER_TRACE();
	
    UTL_DSP_SEQUENCE* sequence = new UTL_DSP_SEQUENCE(Sequence, Pins);
    if (sequence)
    {
		dspWM->Add(sequence);
		
	// Give physical driver the opportunity to clean up sequence about to be deleted.
	//dspPM->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DELETE_TASK, sequence));

		
		// Give physical driver the opportunity to add it's own concept of a sequence if it needs this.
		//dspPM->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DEFINE_TASK, sequence));
	}
}

//-------------------------------------------------------------------------------------------------
// Deletes a Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DeleteSequence(const StringS& Sequence)
{
    IDRIVER_TRACE();
	
	// Ensure sequence with this name exists
	UTL_DSP_SEQUENCE*	sequence = (UTL_DSP_SEQUENCE*)dspWM->FindSequence(Sequence);
	if (sequence == NULL)
	{ 
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
	}
	else
	{
		// Give physical driver the opportunity to clean up sequence about to be deleted.
		dspPM->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DELETE_TASK, sequence));

		// Delete the sequence
		dspWM->Delete(sequence);
	}
}
    
//-------------------------------------------------------------------------------------------------
// Deletes all Sequences
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DeleteAllSequences()
{
    IDRIVER_TRACE();

	// Give physical driver the opportunity to clean up all sequences.
	dspPM->WriteProperty(UTL_DSP_PR_SEQUENCE, UTL_DSP_SEQUENCE_STRUCT (UTL_DSP_SEQUENCE_DELETE_ALL_TASK, NULL));
	
	// Delete all sequences
	dspWM->DeleteAllSequences();
}
    
//-------------------------------------------------------------------------------------------------
// Adds wavelet (sub-Waveform) to a Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::AddWavelet(const StringS& Sequence, const DSPSequenceSetupStruct& Settings)
{
  IDRIVER_TRACE();
  // Ensure sequence with this name exists
  UTL_DSP_SEQUENCE *sequence = (UTL_DSP_SEQUENCE*)dspWM->FindSequence(Sequence);
  if (sequence == NULL) {
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
    return;
  }

  // Ensure waveform that will act as a wavelet exists
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Settings.WaveformName);
  if (!waveform)
    return;

  // Create a new wavelet and add it to sequence
  sequence->Add(new UTL_DSP_WAVELET(waveform, Settings));
}
    
//-------------------------------------------------------------------------------------------------
// Gets the sequence settings associated with a particular wavelet
//-------------------------------------------------------------------------------------------------
DSPSequenceSetupStruct UTL_DSP::GetWaveletSettings(const StringS& Sequence, const UnsignedS& Index)
{
    IDRIVER_TRACE();
	DSPSequenceSetupStruct	settings;
	
	// Set the waveform name to empty string by default
	settings.WaveformName = "";
	
	// Ensure sequence exists
	UTL_DSP_SEQUENCE*	sequence = (UTL_DSP_SEQUENCE*)dspWM->FindSequence(Sequence);
	if (sequence)
	{
		// Ensure wavelet exists and return settings if found
		UTL_DSP_WAVELET* wavelet = (UTL_DSP_WAVELET*)sequence->GetWavelet((int)Index);
		if (wavelet)
		{	
			settings = wavelet->GetSettings();
			return settings;
		}
		else
		{
			UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Wavelet not found within sequence", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
		}
	}
	else
	{ 
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
	}
	
    return settings;
}
    
//-------------------------------------------------------------------------------------------------
// Gets the number of wavelets that have been added to a sequence
//-------------------------------------------------------------------------------------------------
UnsignedS UTL_DSP::GetWaveletCount(const StringS& Sequence)
{
    IDRIVER_TRACE();
	UnsignedS		count(0);
	
	// Ensure sequence exists
	UTL_DSP_SEQUENCE*	sequence = (UTL_DSP_SEQUENCE*)dspWM->FindSequence(Sequence);
	if (sequence)
	{
		count = sequence->GetWaveletCount();
	}
	else
	{ 
		UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Sequence not found", UTL_VOID, NO_SITES, StringS(Sequence), __FILE__, __LINE__);
	}
	
	return count;
}
    
//-------------------------------------------------------------------------------------------------
// Gets all sequence names associated with a single pin
//-------------------------------------------------------------------------------------------------
StringS1D UTL_DSP::GetSequenceNames(const PinM& Pin)
{
    IDRIVER_TRACE();

	StringS1D					names;
	UTL_CONST_SEQUENCE_MAP_ITERATOR	iter;
    UTL_SEQUENCE*		sequence = dspWM->GetFirstSequence(iter);

	while (sequence)
	{

#ifdef BUG_WITH_StringS1D_OPERATOR_IS_FIXED
		names += sequence->GetName();
 		sequence = (UTL_DSP_SEQUENCE*)dspWM->GetNextSequence(iter);
#else
	const PinML& pins(sequence->GetPins());

        #ifdef DSP_TRACE
	printf("TRACE[DSP]=> Sequence '%s' has %d pins {", sequence->GetName(), pins.GetNumPins());
	for (PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
	{
	    printf("%s, ", (const char*)((*pinItr).GetName()));
	}
	printf("}\n");
        #endif
	
	if (pins >= Pin)  // check if Pin is included in the PinML of sequence
	{
	    #ifdef DSP_TRACE
	    printf("TRACE[DSP]=> Found pin in sequence '%s' in GetWaveformNames\n", sequence->GetName());
	    #endif

	    names.Resize(names.GetSize()+1);
	    names[names.GetSize()-1] = sequence->GetName();
	}
	sequence = dspWM->GetNextSequence(iter);
#endif

	}
	
	return names;
}


//-------------------------------------------------------------------------------------------------
// Gets a selected pattern name from pins
//-------------------------------------------------------------------------------------------------
StringM1D UTL_DSP::GetSelectedPatternNames(const PinML& Pin)
{
    IDRIVER_TRACE();

    StringM1D names(Pin.GetNumPins());
    StringM1D simData(Pin.GetNumPins());

    dspPM->GetProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Pin, names);

    //std::cout << "GetSelectedPatternNames()"; names.Print();

    return names;
}



//-------------------------------------------------------------------------------------------------
// Gets all Waveform names associated with a single Pin
//-------------------------------------------------------------------------------------------------
StringS1D UTL_DSP::GetWaveformNames(const PinM& Pin)
{
    IDRIVER_TRACE();
	StringS1D					names;
	UTL_CONST_WAVEFORM_MAP_ITERATOR	iter;
	UTL_WAVEFORM*				waveform = dspWM->GetFirstWaveform(iter);

	#ifdef DSP_TRACE
		printf("TRACE[DSP]=> Entering GetWaveformNames()\n");
	#endif
	while (waveform)
	{
		const PinML& pins(waveform->GetPins());
		#ifdef DSP_TRACE
			printf("TRACE[DSP]=> Waveform %s has %d pins {", waveform->GetName(), pins.GetNumPins());
			for (PinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
			{
				printf("%s, ", (const char*)((*pinItr).GetName()));
			}
			printf("}\n");
		#endif
		
		if (pins >= Pin) // check if Pin is included in the PinML of this waveform
    	{
			#ifdef DSP_TRACE
				printf("TRACE[DSP]=> Found pin in waveform %s in GetWaveformNames\n", waveform->GetName());
			#endif
      		names.Resize(names.GetSize() + 1);
      		names[names.GetSize()-1] = waveform->GetName();
      		//names += waveform->GetName();
    	}
 		waveform = dspWM->GetNextWaveform(iter);
	}

	#ifdef DSP_TRACE
		printf("TRACE[DSP]=> Leaving GetWaveformNames()\n");
	#endif
	return names;
}

//-------------------------------------------------------------------------------------------------
// Gets the amplitude of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetSineAmplitude(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_SINE_WAVEFORM *waveform = FindSineWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetAmplitude();
}

//-------------------------------------------------------------------------------------------------
// Gets the offset of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetSineOffset(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_SINE_WAVEFORM *waveform = FindSineWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetOffset();
}

//-------------------------------------------------------------------------------------------------
// Gets the frequency of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetSineFrequency(const StringS& Waveform)
{
  IDRIVER_TRACE();
  FloatM returnValue;
  UTL_DSP_SINE_WAVEFORM *waveform = FindSineWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetFrequency();
}

//-------------------------------------------------------------------------------------------------
// Gets the phase of a sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetSinePhase(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_SINE_WAVEFORM *waveform = FindSineWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetPhase();
}

//-------------------------------------------------------------------------------------------------
// Gets the start level of a ramp sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetRampStartLevel(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_RAMP_WAVEFORM *waveform = FindRampWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetStartLevel();
}

//-------------------------------------------------------------------------------------------------
// Gets the stop level of a ramp sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetRampStopLevel(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_RAMP_WAVEFORM *waveform = FindRampWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetStopLevel();
}

//-------------------------------------------------------------------------------------------------
// Gets the start level of a triangle sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetTriangleStartLevel(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_TRIANGLE_WAVEFORM *waveform = FindTriangleWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetStartLevel();
}

//-------------------------------------------------------------------------------------------------
// Gets the peak level of a triangle sine wave
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetTrianglePeakLevel(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_TRIANGLE_WAVEFORM *waveform = FindTriangleWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetPeakLevel();
}

//-------------------------------------------------------------------------------------------------
// Sets the number of points that waveform can contain (retained in physical driver)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetPoints(const StringS& Waveform, const UnsignedM& Samples)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  if (waveform->GetType() != UTL_WAVEFORM_TYPE_ARBITRARY)
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "SetPoints API does not support non-arbitrary waveform",
      UTL_VOID, NO_SITES, Waveform, __FILE__, __LINE__);
  waveform->SetPoints(Samples);
}

//-------------------------------------------------------------------------------------------------
// Gets the number of points that waveform can contain (comes from generic driver, not physical driver)
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::GetPoints(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UnsignedM returnValue;
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform); // report error if waveform is not found
  if (!waveform)
    return UTL_VOID;
  return waveform->GetPoints();
}

//-------------------------------------------------------------------------------------------------
// Sets the number of averages to be calculated on waveform (retained in generic driver)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetUTPAveraging(const StringS& Waveform, const UnsignedS& Averages)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetUTPAverages(UnsignedM(Averages));
}

//-------------------------------------------------------------------------------------------------
// Gets the number of averages to be calculated on waveform (comes from generic driver, not physical driver)
//-------------------------------------------------------------------------------------------------
UnsignedS UTL_DSP::GetUTPAveraging(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return (waveform->GetUTPAverages())[UTL_SiteInfo::GetFirstActiveSite()];
}

//-------------------------------------------------------------------------------------------------
// Sets Digitizer Decimation Ratio for waveform (retained in generic driver)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetDecimationRatio(const StringS& Waveform, const UnsignedM& Ratio)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetDecimationRatio(Ratio);
}

//-------------------------------------------------------------------------------------------------
// Sets loop count for waveform (retained in generic driver)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetLoopCount(const StringS& Waveform, const UnsignedM& Count)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetLoopCount(Count);
}

//-------------------------------------------------------------------------------------------------
// Gets loop count for waveform (comes from generic driver, not physical driver)
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_DSP::GetLoopCount(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetLoopCount();
}

//-------------------------------------------------------------------------------------------------
// Sets the number of samples per point
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetSamplesPerPoint(const StringS& Waveform, const UnsignedS& Samples, const DSPMeasureModeS& Mode)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetSamplesPerPoint(Samples);
  waveform->SetMeasureMode(Mode);
}

//-------------------------------------------------------------------------------------------------
// Gets number of samples per point
//-------------------------------------------------------------------------------------------------
UnsignedS UTL_DSP::GetSamplesPerPoint(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetSamplesPerPoint();
}

//-------------------------------------------------------------------------------------------------
// Gets measure mode
//-------------------------------------------------------------------------------------------------
DSPMeasureModeS UTL_DSP::GetMeasureMode(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;
  return waveform->GetMeasureMode();
}

//-----------------------------------------------------------------------------
// Gets measure invert flag
//-----------------------------------------------------------------------------
BoolM UTL_DSP::GetMeasureInvertFlag(PinM const &Pin)
{
  return GetMeasureInvertFlag((const PinML)Pin)[0];
}

//-----------------------------------------------------------------------------
// Gets measure invert flag
//-----------------------------------------------------------------------------
BoolM1D UTL_DSP::GetMeasureInvertFlag(PinML const &Pins)
{
  IDRIVER_TRACE();
  BoolM1D returnValue(Pins.GetNumPins());
  dspPM->GetProperty(UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE, Pins, returnValue);
  return returnValue;
}

//-------------------------------------------------------------------------------------------------
// Sets the sample rate for waveform (sent to physical driver on Prepare)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetSampleRate(const StringS& Name, const FloatM& Rate)
{
  IDRIVER_TRACE();

    UTL_WAVEFORM*     waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

    if (dspWaveform)
    {
        dspWaveform->SetSampleRate(Rate);
    }
    else 
    {

        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            dspSequence->SetSampleRate(Rate);
        }
    }
}

//-------------------------------------------------------------------------------------------------
// Gets the sample rate for waveform or sequence (comes from physical driver, but only if prepared)
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetSampleRate(const StringS& Name, const PinML& Pins)
{
  IDRIVER_TRACE();

  FloatM1D sampleRate(Pins.GetNumPins());
  DSPFilterTypeM1D bandRejectFilter;
  DSPFilterTypeM1D filterType;
  FloatM1D filterFrequency;
  FloatM1D range;
	
    UTL_WAVEFORM*       waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM*   dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);
    if (dspWaveform)
    {
        // Get values for specified pins in the waveform.  Could possibly be a subset of the pins defined in
        // the waveform.  For pin/site combinations that are prepared, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK, 
                                              dspWaveform, 
                                              sampleRate, 
                                              bandRejectFilter, 
                                              filterType, 
                                              filterFrequency, 
                                              range);

        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);
		
        // Iterate through each pin/site combination looking for prepared pins.  Write the return value 
        // using either value from physical driver or UTL_VOID.
        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            if (UTL_WAVEFORM_STATUS_PREPARED 
                != dspWaveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
            {
                return UTL_VOID;
            } 
        }

        return sampleRate;
    }
    else
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK, 
                                                  (UTL_DSP_WAVEFORM *)dspSequence, 
                                                  sampleRate, 
                                                  bandRejectFilter, 
                                                  filterType, 
                                                  filterFrequency, 
                                                  range);
            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);

            utl_IPinML pins = UTL_GetInternalPinML(Pins);
            pins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                if (UTL_WAVEFORM_STATUS_PREPARED 
                    != dspSequence->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
                {
                    return UTL_VOID;
                } 
            }

            return sampleRate;
        }
    }

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Sets the voltage range for waveform or sequence (set in physical driver on Prepare)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetRange(const StringS& Name, const FloatM& Range)
{
    IDRIVER_TRACE();

    UTL_WAVEFORM*     waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

    if (dspWaveform)
    {
        dspWaveform->SetRange(Range);
        dspWaveform->SetIsRangeSetByUser(true);
    }
    else 
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            dspSequence->SetRange(Range);
            dspSequence->SetIsRangeSetByUser(true);
        }
        else
        {
            UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform/Sequence not found", 
                            UTL_VOID, NO_SITES, Name, __FILE__, __LINE__);
        }
    }
}

//-------------------------------------------------------------------------------------------------
// Gets the voltage range for waveform or sequence (comes from physical driver, but only if prepared)
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetRange(const StringS& Name, const PinML& Pins)
{
  IDRIVER_TRACE();

  FloatM1D sampleRate;
  DSPFilterTypeM1D bandRejectFilter;
  DSPFilterTypeM1D filterType;
  FloatM1D filterFrequency;
  FloatM1D range(Pins.GetNumPins());

    UTL_WAVEFORM*     waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

    if (dspWaveform)
    {
        // Get values for specified pins in the waveform.  Could possibly be a subset of the pins defined in
        // the waveform.  For pin/site combinations that are prepared, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK, 
                                              dspWaveform, 
                                              sampleRate, 
                                              bandRejectFilter, 
                                              filterType, 
                                              filterFrequency, 
                                              range);

        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);
		
        // Iterate through each pin/site combination looking for prepared pins.  Write the return value 
        // using either value from physical driver or UTL_VOID.
        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            if (UTL_WAVEFORM_STATUS_PREPARED 
                != dspWaveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
            {
                return UTL_VOID;
            } 
        }
        return range;
    }
    else
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK, 
                                                  (UTL_DSP_WAVEFORM *)dspSequence,
                                                  sampleRate, 
                                                  bandRejectFilter, 
                                                  filterType, 
                                                  filterFrequency, 
                                                  range);
            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);

            utl_IPinML pins = UTL_GetInternalPinML(Pins);
            pins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
             {
                if (UTL_WAVEFORM_STATUS_PREPARED 
                    != dspSequence->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
                {
                    return UTL_VOID;
                } 
            }
            return range;
        }
    }

    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Enables the band reject filter (sent to physical driver on Prepare)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetBandRejectFilter(const StringS& Waveform, const DSPFilterTypeS& Type)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetBandRejectFilter(Type);
}

//-------------------------------------------------------------------------------------------------
// Gets the band reject filter (comes from physical driver, but only if prepared)
//-------------------------------------------------------------------------------------------------
DSPFilterTypeM1D UTL_DSP::GetBandRejectFilter(const StringS& Waveform, const PinML& Pins)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return UTL_VOID;

  FloatM1D sampleRate;
  DSPFilterTypeM1D bandRejectFilter(Pins.GetNumPins());
  DSPFilterTypeM1D filterType;
  FloatM1D filterFrequency;
  FloatM1D range;

  // For pin/site combinations that are prepared, return the value from the physical 
  // driver otherwise we just return UTL_VOID.
  UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK,
    waveform, sampleRate, bandRejectFilter, filterType, filterFrequency, range);
  dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);

  // Iterate through each pin/site combination looking for prepared pins.  Write the return value 
  // using either value from physical driver or UTL_VOID.
  utl_IPinML pins(UTL_GetInternalPinML(Pins));
  pins.DisableInvalidPins();
  for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr)
    if (waveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) != UTL_WAVEFORM_STATUS_PREPARED)
      return UTL_VOID;

  return bandRejectFilter;
}

//-------------------------------------------------------------------------------------------------
// Sets the type and frequency of the filter to be used (retained in generic driver)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetFilter(const StringS& Name, const DSPFilterTypeS& Type, const FloatM& Frequency)
{
  IDRIVER_TRACE();

    UTL_WAVEFORM*     waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

    if (dspWaveform)
    {
        dspWaveform->SetFilter(Type);
        dspWaveform->SetFilterFrequency(Frequency);
    }
    else 
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            dspSequence->SetFilter(Type);
            dspSequence->SetFilterFrequency(Frequency);
        }
    }
}

//-------------------------------------------------------------------------------------------------
// Gets the requested filter type (comes from generic driver, not physical driver)
//-------------------------------------------------------------------------------------------------
DSPFilterTypeM1D UTL_DSP::GetFilter(const StringS& Name, const PinML& Pins)
{
  IDRIVER_TRACE();

  FloatM1D sampleRate;
  DSPFilterTypeM1D bandRejectFilter;
  DSPFilterTypeM1D filterType(Pins.GetNumPins());
  FloatM1D filterFrequency;
  FloatM1D range;

    UTL_WAVEFORM*       waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM*   dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

    if (dspWaveform)
    {
        // Get values for specified pins in the waveform.  Could possibly be a subset of the pins defined in
        // the waveform.  For pin/site combinations that are prepared, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK, 
                                              dspWaveform, 
                                              sampleRate, 
                                              bandRejectFilter, 
                                              filterType, 
                                              filterFrequency, 
                                              range);

        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);
		
        // Iterate through each pin/site combination looking for prepared pins.  Write the return value 
        // using either value from physical driver or UTL_VOID.
        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            if (UTL_WAVEFORM_STATUS_PREPARED 
                != dspWaveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
            {
                return UTL_VOID;
            } 
        }
        return filterType;
    }
    else
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK, 
                                                  (UTL_DSP_WAVEFORM *)dspSequence, 
                                                  sampleRate, 
                                                  bandRejectFilter, 
                                                  filterType, 
                                                  filterFrequency, 
                                                  range);

            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);

            utl_IPinML pins = UTL_GetInternalPinML(Pins);
            pins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                if (UTL_WAVEFORM_STATUS_PREPARED 
                    != dspSequence->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
                {
                    return UTL_VOID;
                } 
            }
            return filterType;
        }
    }
    return UTL_VOID;
}

//-------------------------------------------------------------------------------------------------
// Gets the requested filter frequency (comes from physical driver, but only if prepared)
//-------------------------------------------------------------------------------------------------
FloatM1D UTL_DSP::GetFilterFrequency(const StringS& Name, const PinML& Pins)
{
  IDRIVER_TRACE();

  FloatM1D sampleRate;
  DSPFilterTypeM1D bandRejectFilter;
  DSPFilterTypeM1D filterType;
  FloatM1D filterFrequency(Pins.GetNumPins());
  FloatM1D range;

    UTL_WAVEFORM*       waveform    = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM*   dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);
    if (dspWaveform)
    {
        // Get values for specified pins in the waveform.  Could possibly be a subset of the pins defined in
        // the waveform.  For pin/site combinations that are prepared, return the value from the physical 
        // driver otherwise we just return UTL_VOID.
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK, 
                                              dspWaveform, 
                                              sampleRate, 
                                              bandRejectFilter, 
                                              filterType, 
                                              filterFrequency, 
                                              range);

        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);
		
        // Iterate through each pin/site combination looking for prepared pins.  Write the return value 
        // using either value from physical driver or UTL_VOID.
        utl_IPinML pins = UTL_GetInternalPinML(Pins);
        pins.DisableInvalidPins();
        for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        {
            if (UTL_WAVEFORM_STATUS_PREPARED 
                != dspWaveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
            {
                return UTL_VOID;
            } 
        }
        return filterFrequency;
    }
    else
    {
        UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
        UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

        if (dspSequence)
        {
            UTL_DSP_WAVEFORM_SETUP_READ_STRUCT st(UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK, 
                                                  (UTL_DSP_WAVEFORM *)dspSequence,
                                                  sampleRate, 
                                                  bandRejectFilter, 
                                                  filterType, 
                                                  filterFrequency, 
                                                  range);

            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_SETUP_READ, Pins, st);

            utl_IPinML pins = UTL_GetInternalPinML(Pins);
            pins.DisableInvalidPins();
            for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            {
                if (UTL_WAVEFORM_STATUS_PREPARED 
                    != dspSequence->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()))
               {
                   return UTL_VOID;
               } 
            }

            return filterFrequency;
        }
    }

    return UTL_VOID;

}

//-------------------------------------------------------------------------------------------------
// Static helper function that is used for all variants of LoadWaveform
//-------------------------------------------------------------------------------------------------
static void LoadWaveformHelper
(
	const UTL_DSP_WAVEFORM_LOAD_TASK_ENUM task,
	const StringS& Waveform,
	const FloatM1D& Data,
	const BoolM& Scaling,
	const BoolS& RequiresArbitraryData,
    const StringS& Filename


)
{
  // Get pointer to waveform object with this name
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  // Does waveform of this name exist?
  if (!waveform)
    return;

  // Ensure that the type of the waveform to be loaded matches the signature that LoadWaveform 
  // variant was expecting
  if (Filename != UTL_VOID)
  {
    // physical driver must call SetLoaded on the waveform
    // Other waveform params are filled in by the physical driver
    // after waveform is loaded
    dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveform->GetPins(),
      UTL_DSP_WAVEFORM_LOAD_STRUCT(task, waveform, Filename));
  }
  else if (RequiresArbitraryData && Data == UTL_VOID)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This LoadWaveform API does not accept non-arbitrary waveform data", 
      UTL_VOID, NO_SITES, Waveform, __FILE__, __LINE__);
  }
  else if (!RequiresArbitraryData && Data != UTL_VOID)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This LoadWaveform API does not accept arbitrary waveform data", 
      UTL_VOID, NO_SITES, Waveform, __FILE__, __LINE__);
  }
  else
  {
    const UTL_DSP_ARBITRARY_WAVEFORM* arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform));
    if (arbWaveform != NULL) {
      int length = Data.GetSize();
      if (arbWaveform->IsComplex())
        length >>= 1;
      waveform->SetPoints(UnsignedM(length));

      // if Range is not set and Data is valid, use Data to autorange
      if ((waveform->GetRange() == UTL_VOID) &&  (Data != UTL_VOID))
      {
	waveform->SetRange(MATH.Max( MATH.Abs(MATH.Max(Data)), MATH.Abs(MATH.Min(Data))));
      }

    }
    // physical driver must call SetLoaded on the waveform
    dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveform->GetPins(),
      UTL_DSP_WAVEFORM_LOAD_STRUCT(task, waveform, Data, Scaling, BoolS(false)));
  }
}

//-------------------------------------------------------------------------------------------------
// Static helper function that is used for NEW  variants of LoadWaveform that support unique data for each p[in
//-------------------------------------------------------------------------------------------------
static void LoadWaveformPinsHelper
(
	const UTL_DSP_WAVEFORM_LOAD_TASK_ENUM task,
	const StringS& Waveform,
	const PinML& Pins,
	const FloatM2D& Data,
	const BoolM& Scaling,
	const BoolS& RequiresArbitraryData
)
{

  // Get pointer to waveform object with this name
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  // Does waveform of this name exist?
  if (!waveform)
    return;

  // Ensure that the type of the waveform to be loaded matches the signature that LoadWaveform 
  // variant was expecting
  if (RequiresArbitraryData && Data == UTL_VOID)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This LoadWaveform API does not accept non-arbitrary waveform data", 
      UTL_VOID, NO_SITES, Waveform, __FILE__, __LINE__);
  }
  else if (!RequiresArbitraryData && Data != UTL_VOID)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This LoadWaveform API does not accept arbitrary waveform data", 
      UTL_VOID, NO_SITES, Waveform, __FILE__, __LINE__);
  }
  else
  {
    const UTL_DSP_ARBITRARY_WAVEFORM* arbWaveform(dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform));
    if (arbWaveform != NULL) {
      int length = Data.GetSize(1);
      if (arbWaveform->IsComplex())
        length >>= 1;
      waveform->SetPoints(UnsignedM(length));

      // if Range is not set and Data is valid, use Data to autorange
      if ((waveform->GetRange() == UTL_VOID) &&  (Data != UTL_VOID))
      {
	waveform->SetRange(MATH.Max( MATH.Abs(MATH.Max(Data)), MATH.Abs(MATH.Min(Data))));
      }

    }

    // physical driver must call SetLoaded on the waveform
    dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, Pins,
      UTL_DSP_WAVEFORM_LOAD_STRUCT(task, waveform, Pins, Data, Scaling, false));

  }
}

//-------------------------------------------------------------------------------------------------
// Loads default Waveform data (non-arbitrary data: sine, ramp, and triangle) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform)
{
  IDRIVER_TRACE();
  BoolM scaling(false);
  BoolS requiresArbitraryData = false;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_TASK, Waveform, UTL_VOID, scaling, requiresArbitraryData, UTL_VOID);
}

//-------------------------------------------------------------------------------------------------
// Loads default Waveform data (non-arbitrary data: sine, ramp, and triangle)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(Scaling);
  BoolS requiresArbitraryData = false;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_TASK, Waveform, UTL_VOID, scaling, requiresArbitraryData, UTL_VOID);
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform, const FloatM1D& Data)
{
  IDRIVER_TRACE();
  BoolM scaling(false);
  BoolS requiresArbitraryData = true;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK, Waveform, Data, scaling, requiresArbitraryData, UTL_VOID);
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) NEW 08/09/2013 supports loading individual waveform patter on individual pins
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform, const PinM& Pin,  const FloatM1D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(false);
  BoolS requiresArbitraryData = true;
  FloatM2D    dataM2D  (1, Data.GetSize());
  dataM2D =Data;

  LoadWaveformPinsHelper(UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK, Waveform, Pin, dataM2D, Scaling, requiresArbitraryData);
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) NEW 08/09/2013 supports loading individual waveform patter on individual pins
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform, const PinML& Pin,  const FloatM2D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(Scaling);
  BoolS requiresArbitraryData = true;
  LoadWaveformPinsHelper(UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK, Waveform, Pin, Data, Scaling, requiresArbitraryData);

}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data)
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadWaveform(const StringS& Waveform, const FloatM1D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(Scaling);
  BoolS requiresArbitraryData = true;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK, Waveform, Data, scaling, requiresArbitraryData, UTL_VOID);
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadNormalizedWaveform(const StringS& Waveform, const FloatM1D& Data)
{
  IDRIVER_TRACE();
  BoolM scaling(false);
  BoolS requiresArbitraryData = true;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, Waveform, Data, scaling, requiresArbitraryData, UTL_VOID);
}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadNormalizedWaveform(const StringS& Waveform, const FloatM1D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(Scaling);
  BoolS requiresArbitraryData = true;
  LoadWaveformHelper(UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK, Waveform, Data, scaling, requiresArbitraryData, UTL_VOID);
}


//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) NEW 08/09/2013 supports loading individual waveform patter on individual pins
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadNormalizedWaveform(const StringS& Waveform, const PinM& Pin,  const FloatM1D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(false);
  BoolS requiresArbitraryData = true;
  FloatM2D    dataM2D  (1, Data.GetSize());
  dataM2D =Data;
  LoadWaveformPinsHelper(UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK, Waveform, Pin, dataM2D, Scaling, requiresArbitraryData);

}

//-------------------------------------------------------------------------------------------------
// Loads Waveform data (arbitrary data) NEW 08/09/2013 supports loading individual waveform patter on individual pins
//-------------------------------------------------------------------------------------------------
void UTL_DSP::LoadNormalizedWaveform(const StringS& Waveform, const PinML& Pin,  const FloatM2D& Data, const BoolS& Scaling)
{
  IDRIVER_TRACE();
  BoolM scaling(Scaling);
  BoolS requiresArbitraryData = true;
  LoadWaveformPinsHelper(UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK, Waveform, Pin, Data, Scaling, requiresArbitraryData);

}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, FloatM& ClockPhase, const FloatM& SimClockPhase)
{
    ReadWaveform(Name, Pin, Data, SimData, DSP_DATA_TYPE_ALL);
    FloatM1D clock_phase(1);
    FloatM1D sim_clock_phase(1, SimClockPhase);
    dspPM->ReadProperty(UTL_DSP_PR_CLOCK_PHASE, Pin, clock_phase, sim_clock_phase);
    ClockPhase = clock_phase[0];
}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, const DSPDataTypeS& DataType)
{
    UnsignedM1D offsetM1D(1, 0);
    UnsignedM1D countM1D (1, 0);
    FloatM2D    dataM2D  (1, Data.GetSize());

    ReadWaveform(Name, Pin, offsetM1D, countM1D, dataM2D, SimData, DataType);
    Data = dataM2D[0];
}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM& SimData, const DSPDataTypeS& DataType)
{
    UnsignedM1D offsetM1D(1, 0);
    UnsignedM1D countM1D (1, 0);
    FloatM2D    dataM2D  (1, Data.GetSize());

    ReadWaveform(Name, Pin, offsetM1D, countM1D, dataM2D, SimData, DataType);
    Data = dataM2D[0];
}

//-------------------------------------------------------------------------------------------------
// Reads FloatM1D data for a single pin from digitizer for Waveform or Sequence.
// - If named waveform or sequence doesn't exist, exception is raised 
// - The SimData is assumed to be properly sized by the user and if not, an exception will be raised.
// - The offset + count must be less than the number of points.
// - Any failure returns UTL_VOID
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinM& Pin, const UnsignedM& Offset, const UnsignedM& Count, 
                           FloatM1D& Data, const FloatM1D& SimData, const DSPDataTypeS& DataType)
{
    UnsignedM1D offsetM1D(1, Offset);
    UnsignedM1D countM1D (1, Count);
    FloatM2D    dataM2D  (1, Data.GetSize());
    
    ReadWaveform(Name, (const PinML&)Pin, offsetM1D, countM1D, dataM2D, SimData, DataType);
    Data = dataM2D[0];
}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM2D& SimData, FloatM1D& ClockPhase, const FloatM1D& SimClockPhase)
{
    ReadWaveform(Name, Pins, Data, SimData, DSP_DATA_TYPE_ALL);
    dspPM->ReadProperty(UTL_DSP_PR_CLOCK_PHASE, Pins, ClockPhase, SimClockPhase);
}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM2D& SimData, const DSPDataTypeS& DataType)
{
    int const numPins(Pins.GetNumPins());
    UnsignedM1D offset(numPins, 0);
    UnsignedM1D count (numPins, 0);    // Number of points to read is not specified; extract it from waveform or sequence

    ReadWaveform(Name, Pins, offset, count, Data, SimData, DataType);
}

//-------------------------------------------------------------------------------------------------
// Reads data from digitizer for Waveform or Sequence
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM& SimData, const DSPDataTypeS& DataType)
{
    int const numPins(Pins.GetNumPins());
    UnsignedM1D offset(numPins, 0);
    UnsignedM1D count (numPins, 0);    // Number of points to read is not specified; extract it from waveform or sequence

    ReadWaveform(Name, Pins, offset, count, Data, SimData, DataType);
}

//-------------------------------------------------------------------------------------------------
// Reads FloatM2D data for multiple pins from digitizer for Waveform or Sequence.
// - If named waveform or sequence doesn't exist, exception is raised 
// - The SimData is assumed to be properly sized by the user and if not, an exception will be raised.
// - The offset + count must be less than the number of points.
// - Any failure returns UTL_VOID
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ReadWaveform(const StringS& Name, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count, 
                           FloatM2D& Data, const FloatM2D& SimData, const DSPDataTypeS& DataType)
{
    IDRIVER_TRACE();

    // Was a waveform or sequence with passed name found so we can use it as the container for data to be read?
    UTL_WAVEFORM*     utl_waveform = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(utl_waveform);
    if (waveform) {
        // number of points to read
        UnsignedM1D numPointsToRead(Pins.GetNumPins(), 0);
        bool isFail = ComputeNumPointsToRead(waveform, Pins, Offset, Count, Data, numPointsToRead);
        if (isFail) return;

        // Write the request for data to the property manager
        UTL_DSP_WAVEFORM_READ_STRUCT readSetupStruct(UTL_DSP_WAVEFORM_READ_TASK, waveform, Offset, numPointsToRead, Data, DataType);
        dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, Pins, readSetupStruct);

        FloatM2D simData(SimData);
        if (SimData == UTL_VOID) simData = UTL_VOID;  // hack until FlotM2D(FloatM1D) constructor is fixed for UTL_VOID

        // Read the data from the property manager
        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, Pins, Data, simData);
    }
    else {
        UTL_DSP_SEQUENCE *dspSequence(dynamic_cast<UTL_DSP_SEQUENCE *>(dspWM->FindSequence(Name)));
        if (dspSequence) {
            // number of points to read
            UnsignedM1D numPointsToRead(Pins.GetNumPins(), 0);
            bool isFail = ComputeNumPointsToRead(dspSequence, Pins, Offset, Count, Data, numPointsToRead);
            if (isFail) return;

            // Write the request for data to the property manager
            UTL_DSP_WAVEFORM_READ_STRUCT readSetupStruct(UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK, dspSequence, Offset, numPointsToRead, Data, DataType);
            dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, Pins, readSetupStruct);

            FloatM2D simData(SimData);
            if (SimData == UTL_VOID) simData = UTL_VOID;  // hack until FlotM2D(FloatM1D) constructor is fixed for UTL_VOID

            // Read the data from the property manager
            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, Pins, Data, simData);
        }
        else {
            UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform/Sequence not found", UTL_VOID, NO_SITES, Name, __FILE__, __LINE__);
        }
    }
}

void UTL_DSP::ReadWaveform(const StringS& Name, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count, 
                           FloatM2D& Data, const FloatM& SimData, const DSPDataTypeS& DataType)
{
    IDRIVER_TRACE();

    // Was a waveform or sequence with passed name found so we can use it as the container for data to be read?
    UTL_WAVEFORM*     utl_waveform = dspWM->FindWaveform(Name);
    UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(utl_waveform);
    if (waveform) {
        // number of points to read
        UnsignedM1D numPointsToRead(Pins.GetNumPins(), 0);
        bool isFail = ComputeNumPointsToRead(waveform, Pins, Offset, Count, Data, numPointsToRead);
        if (isFail) return;

        // Write the request for data to the property manager
        UTL_DSP_WAVEFORM_READ_STRUCT readSetupStruct(UTL_DSP_WAVEFORM_READ_TASK, waveform, Offset, numPointsToRead, Data, DataType);
        dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, Pins, readSetupStruct);

        // SimData was FloatM; need to creatre appropriately sized buffer and fill it with SimData
        FloatM2D lclSimData ( Pins.GetNumPins(), Data.GetSize(), SimData );
        if (SimData == UTL_VOID) lclSimData = UTL_VOID;  // hack until FlotM2D(FloatM1D) constructor is fixed for UTL_VOID

        // Read the data from the property manager
        dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, Pins, Data, lclSimData);
    }
    else {
        UTL_DSP_SEQUENCE *dspSequence(dynamic_cast<UTL_DSP_SEQUENCE *>(dspWM->FindSequence(Name)));
        if (dspSequence) {
            // number of points to read
            UnsignedM1D numPointsToRead(Pins.GetNumPins(), 0);
            bool isFail = ComputeNumPointsToRead(dspSequence, Pins, Offset, Count, Data, numPointsToRead);
            if (isFail) return;

            // Write the request for data to the property manager
            UTL_DSP_WAVEFORM_READ_STRUCT readSetupStruct(UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK, dspSequence, Offset, numPointsToRead, Data, DataType);
            dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, Pins, readSetupStruct);

            // SimData was FloatM; need to creatre appropriately sized buffer and fill it with SimData
            FloatM2D lclSimData ( Pins.GetNumPins(), Data.GetSize(), SimData );
            if (SimData == UTL_VOID) lclSimData = UTL_VOID;  // hack until FlotM2D(FloatM1D) constructor is fixed for UTL_VOID

            // Read the data from the property manager
            dspPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, Pins, Data, lclSimData);
        }
        else {
            UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform/Sequence not found", UTL_VOID, NO_SITES, Name, __FILE__, __LINE__);
        }
    }
}

//-------------------------------------------------------------------------------------------------
// Deletes a named Waveform 
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DeleteWaveform(const StringS& Waveform)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

  // Give physical driver the opportunity to clean up waveform about to be deleted.
  dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT (UTL_DSP_WAVEFORM_DELETE_TASK, waveform));

  // Delete waveform from the waveform manager
  dspWM->Delete(waveform);
}

//-------------------------------------------------------------------------------------------------
// Deletes all Waveforms
//-------------------------------------------------------------------------------------------------
void UTL_DSP::DeleteAllWaveforms()
{
    IDRIVER_TRACE();
	
	// Delete sequences from the waveform manager
	DeleteAllSequences();
	
	// Give physical driver the opportunity to clean up waveforms about to be deleted.
	dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM, UTL_DSP_WAVEFORM_STRUCT(UTL_DSP_WAVEFORM_DELETE_ALL_TASK, NULL));

	// Delete all waveforms from the waveform manager
	dspWM->DeleteAllWaveforms();
}
//-------------------------------------------------------------------------------------------------
// Selects a Waveform or Sequence into instrument. The physical drivers will take all of the selected 
// waveforms or sequence and prepare each one as required, marking the waveforms or sequence as "prepared".
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Select(const StringS& Name, const PinML& Pins)
{
  IDRIVER_TRACE();
	
	#ifdef DSP_TRACE
		printf("TRACE[DSP]=> Entering Select()\n");
	#endif
	
	UTL_WAVEFORM*     waveform    = dspWM->FindWaveform(Name);
	UTL_DSP_WAVEFORM* dspWaveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform);

	if ( dspWaveform )
	{
		#ifdef DSP_TRACE
			printf("TRACE[DSP]=> Selecting waveform %s for %u pins {", dspWaveform->GetName(), Pins.GetNumPins());
			for (PinMLIter pinItr = Pins.Begin(); !pinItr.End(); ++pinItr)
			{
				printf("%s, ", (const char*)((*pinItr).GetName()));
			}
			printf("}\n");
		#endif
		
		dspWM->Select(dspWaveform, Pins);
		dspWaveform->SetSelection(0, 0);
	}
  	else
  	{
                UTL_SEQUENCE*     sequence    = dspWM->FindSequence(Name);
                UTL_DSP_SEQUENCE* dspSequence = dynamic_cast<UTL_DSP_SEQUENCE*>(sequence);

		if ( dspSequence )
                {
                        #ifdef DSP_TRACE
                                printf("TRACE[DSP]=> Selecting sequence %s for %u pins {", dspSequence->GetName(), Pins.GetNumPins());
                                for (PinMLIter pinItr = Pins.Begin(); !pinItr.End(); ++pinItr)
                                {
                                        printf("%s, ", (const char*)((*pinItr).GetName()));
                                }
                                printf("}\n");
                        #endif

                        dspWM->Select(dspSequence, Pins);
                }
                else
                {
      	                UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform/Sequence not found", UTL_VOID, NO_SITES, Name, __FILE__, __LINE__);
                }
	}

	//
	// Write to UTL_DSP_PR_SELECTED_PATTERN_NAME properties
	// as well; this allows for the physical drivers
	// to have names of selected waveforms in their cache
	//
        StringM nameM(Name);
	StringM1D nameM1D(Pins.GetNumPins(), nameM);
        dspPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, Pins, nameM1D );
	
	#ifdef DSP_TRACE
		printf("TRACE[DSP]=> Leaving Select()\n");
	#endif
}

//-------------------------------------------------------------------------------------------------
// Selects a Waveform into instrument. The physical drivers will take all of the selected 
// waveforms and prepare each one as required, marking the waveforms as "prepared".  This variant
// accepts a start offset and number of points to allow selection of a subset of waveform for AWG use.
//-------------------------------------------------------------------------------------------------
void UTL_DSP::Select(const StringS& Waveform, const PinML& Pins, const UnsignedM& Offset, const UnsignedM& Points)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;

#ifdef DSP_TRACE
  std::cout << "TRACE[DSP]=> Selecting waveform " << waveform->GetName() << " for " << Pins.GetNumPins() << " pins {";
  for (PinMLIter pinItr(Pins.Begin()); !pinItr.End(); ++pinItr)
    std::cout << (*pinItr).GetName() << ", ";
  std::cout << "}" << std::endl;
#endif

  waveform->SetSelection(Offset, Points);
  dspWM->Select(waveform, Pins);
}

//-------------------------------------------------------------------------------------------------
// Converts contraint enumeration to property enumeration (not part of class since not user accessible)
//-------------------------------------------------------------------------------------------------
UTL_DSP_PR ConvertConstraintToProperty(DSP_CONSTR constraint)
{
	UTL_DSP_PR	property = UTL_DSP_PR_INVALID;

    switch (constraint)
    {
    case DSP_CONSTR_ANALOG_GAIN:
        property = UTL_DSP_PR_ANALOG_GAIN;
        break;
    case DSP_CONSTR_DIGITAL_GAIN:
        property = UTL_DSP_PR_DIGITAL_GAIN;
        break;
    case DSP_CONSTR_AUTO_GAIN:
        property = UTL_DSP_PR_AUTO_GAIN;
        break;
    case DSP_CONSTR_DUT_IMPEDANCE:
        property = UTL_DSP_PR_DUT_IMPEDANCE;
        break;
    case DSP_CONSTR_INTERPOLATION_RATIO:
        property = UTL_DSP_PR_INTERPOLATION_RATIO;
        break;
    case DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY:
        property = UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY;
        break;
    case DSP_CONSTR_CARRIER:
        property = UTL_DSP_PR_CARRIER;
        break;
    case DSP_CONSTR_IF:
        property = UTL_DSP_PR_IF;
        break;
    case DSP_CONSTR_STATIC_DC_OUTPUT:
        property = UTL_DSP_PR_STATIC_DC;
        break;
    case DSP_CONSTR_POINTS:
        property = UTL_DSP_PR_POINTS;
        break;
    case DSP_CONSTR_SAMPLE_RATE:
        property = UTL_DSP_PR_SAMPLE_RATE;
        break;
    case DSP_CONSTR_RANGE:
        property = UTL_DSP_PR_RANGE;
        break;
    case DSP_CONSTR_FILTER_FREQUENCY:
        property = UTL_DSP_PR_FILTER_FREQUENCY;
        break;
    case DSP_CONSTR_UTP_AVERAGES:
        property = UTL_DSP_PR_UTP_AVERAGES;
        break;
    case DSP_CONSTR_OFFSET:
        property = UTL_DSP_PR_OFFSET;
        break;
    case DSP_CONSTR_LOOP_COUNT:
        property = UTL_DSP_PR_LOOP_COUNT;
        break;
    }
    
    return property;
}

//-------------------------------------------------------------------------------------------------
// Gets a constraint
//-------------------------------------------------------------------------------------------------
void UTL_DSP::GetConstraints(const PinML& Pins, DSP_CONSTR Constraint, IntS1D& MaxConstraint, IntS1D& MinConstraint)
{
    IDRIVER_TRACE();
    UTL_DSP_PR property = ConvertConstraintToProperty(Constraint);
    if (property != UTL_DSP_PR_INVALID)
    {
        dspPM->GetPropertyConstraints(property, Pins, MinConstraint, MaxConstraint);
    }
}

//-------------------------------------------------------------------------------------------------
// Gets a constraint
//-------------------------------------------------------------------------------------------------
void UTL_DSP::GetConstraints(const PinML& Pins, DSP_CONSTR Constraint, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint)
{
    IDRIVER_TRACE();
    UTL_DSP_PR property = ConvertConstraintToProperty(Constraint);
    if (property != UTL_DSP_PR_INVALID)
    {
        dspPM->GetPropertyConstraints(property, Pins, MinConstraint, MaxConstraint);
    }
}

//-------------------------------------------------------------------------------------------------
// Gets a constraint
//-------------------------------------------------------------------------------------------------
void UTL_DSP::GetConstraints(const PinML& Pins, DSP_CONSTR Constraint, FloatS1D& MaxConstraint, FloatS1D& MinConstraint)
{
  IDRIVER_TRACE();
  UTL_DSP_PR property = ConvertConstraintToProperty(Constraint);
  if (property != UTL_DSP_PR_INVALID) {
    if (property == UTL_DSP_PR_TIMEOUT) {
      FloatS min(MinConstraint[0]);
      FloatS max(MaxConstraint[0]);
      dspPM->GetPropertyConstraints(property, min, max);
    }
    else {
      dspPM->GetPropertyConstraints(property, Pins, MinConstraint, MaxConstraint);
    }
  }
}

//-------------------------------------------------------------------------------------------------
// Sets the current function: AC or DC
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetFunction(const PinML& Pins, const DSPFunctionS& Function)
{
    IDRIVER_TRACE();
    DSPFunctionM1D function( Pins.GetNumPins(), static_cast<DSP_FUNCTION>(Function) );
    dspPM->WriteProperty(UTL_DSP_PR_FUNCTION,Pins, function); 
}

//-------------------------------------------------------------------------------------------------
// Gets the current function: AC or DC
//-------------------------------------------------------------------------------------------------
DSPFunctionM1D UTL_DSP::GetFunction(const PinML& Pins)
{
    IDRIVER_TRACE();
    DSPFunctionM1D function( Pins.GetNumPins() );
    dspPM->GetProperty(UTL_DSP_PR_FUNCTION, Pins, function); 
    return function;
}

//-------------------------------------------------------------------------------------------------
// Sets the number of samples per points
//-------------------------------------------------------------------------------------------------
/*void UTL_DSP::SetSamplesPerPoint(const PinML& Pins, const StringS& Waveform, const UnsignedM& Samples)
{
  IDRIVER_TRACE();
  UTL_DSP_WAVEFORM *waveform = FindDSPWaveform(dspWM, Waveform);
  if (!waveform)
    return;
  waveform->SetSamplesPerPoint(Samples);
}*/

//-------------------------------------------------------------------------------------------------
// Sets the configuration
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetConfiguration(const PinML& Pins, const DSPConfigS& Config)
{
    IDRIVER_TRACE();
    DSPConfigM1D	config(Pins.GetNumPins(), static_cast<DSP_CONFIG>(Config));
    dspPM->WriteProperty(UTL_DSP_PR_CONFIGURATION, Pins, config);
}

//-------------------------------------------------------------------------------------------------
// Gets the configuration
//-------------------------------------------------------------------------------------------------
DSPConfigM1D UTL_DSP::GetConfiguration(const PinML& Pins)
{
    IDRIVER_TRACE();
    DSPConfigM1D config(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_CONFIGURATION, Pins, config);
    return config;
}

//-------------------------------------------------------------------------------------------------
// Sets the trigger delay
//-------------------------------------------------------------------------------------------------
void UTL_DSP::SetTriggerDelay(const PinML& Pins, const FloatS& Delay)
{
    IDRIVER_TRACE();
    FloatM1D delay(Pins.GetNumPins(), FloatM(Delay));
    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, Pins, delay);
}


void UTL_DSP::SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM& Delay)
{
    IDRIVER_TRACE();
    FloatM1D delay(Pins.GetNumPins(), Delay);
	dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, Pins, 
		UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK, TriggerType, delay));
}

void UTL_DSP::SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM1D& Delay)
{
    IDRIVER_TRACE();
	dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, Pins, 
		UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK, TriggerType, Delay));
}

//-------------------------------------------------------------------------------------------------
// Gets the configuration
//-------------------------------------------------------------------------------------------------
FloatM UTL_DSP::GetTriggerDelay(const PinM& Pin)
{
    return GetTriggerDelay((const PinML) Pin)[0];
}

FloatM1D UTL_DSP::GetTriggerDelay(const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D delay(Pins.GetNumPins());
    dspPM->GetProperty(UTL_DSP_PR_TRIGGER_DELAY, Pins, delay);
    return delay;
}


FloatM UTL_DSP::GetTriggerDelay(const PinM& Pin, const DSPTriggerTypeS& TriggerType)
{
    return GetTriggerDelay((const PinML) Pin, TriggerType)[0];
}

FloatM1D UTL_DSP::GetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType)
{
    IDRIVER_TRACE();
    FloatM1D delay(Pins.GetNumPins());
	dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_TIME_OFFSET, Pins, 
		UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_GET_TRIGGER_TIME_OFFSET_TASK, TriggerType, delay));
    return delay;
}

//-------------------------------------------------------------------------------------------------
// Generates internal triggers
//-------------------------------------------------------------------------------------------------
void UTL_DSP::GenerateInternalTriggers(const PinML& Pins)
{
    IDRIVER_TRACE();
    dspPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, Pins, 1);
}


//-------------------------------------------------------------------------------------------------
// restore Source Gain and Offset Calibration
//-------------------------------------------------------------------------------------------------
void UTL_DSP::ExecuteDCSrcCal(const PinML& Pins, BoolM1D& Result)
{
    IDRIVER_TRACE();

    // execute cal/verify and read back results
		if (Result.GetSize() == 0)
			Result.Resize(Pins.GetNumPins());
    dspPM->ReadProperty(UTL_DSP_PR_EXECUTE_DC_SRC_CAL, Pins, Result, BoolM1D(Pins.GetNumPins(), true));
}


//---------------------------------------------------------------
// Temp to control Nighthawk driver from apps program while debugging
//----------------------------------------------------------------------
void UTL_DSP::DriverCommand(const StringS& command){

  dspPM->WriteProperty(UTL_DSP_PR_DRIVER, UTL_DSP_DRIVER_STRUCT(UTL_DSP_DRIVER_EX_COMMAND, command));

}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------

namespace UTL {

/// Default constructor
DSPSequenceSetupStruct::DSPSequenceSetupStruct() :
    WaveformName(), NotInPhase(), WaveletName(), RepeatCount(), ExtraSamples(), LoopCount(), LoopToWavelet(),
    Flag(), FlagValue(), AllFlagsValue(), EnableMarkers(), SingleShotMarkers(), EnableJump(), JumpMode(), EndTriggerType()
{
    // Intentionally left blank
}

/// Constructor for creation of a simple DSP SequenceSetup object given WaveletName and WaveformName
/// Sets the following default value for the structure:
///     WaveletName(user supplied), WaveformName(user supplied),
///     NotInPhase(True), RepeatCount(0), ExtraSamples(0), LoopCount(0),
///     LoopToWavelet(""), Flag(None), FlagValue(False),AllFlagsValue(0),
///     EnableMarkers(False), SingleShotMarkers(False), EnableJump(False),
///     JumpMode(Immediate), EndTriggerType(None)
DSPSequenceSetupStruct::DSPSequenceSetupStruct(const StringS& waveletName, const StringS& waveformName) :
    WaveformName(waveformName), NotInPhase(true), WaveletName(waveletName), RepeatCount(0), ExtraSamples(0), LoopCount(0), LoopToWavelet(""),
    Flag(DSP_SEQUENCER_FLAG_NONE), FlagValue(false), AllFlagsValue(false), EnableMarkers(false), SingleShotMarkers(false), EnableJump(false), JumpMode(DSP_JUMP_IMMEDIATE), EndTriggerType(DSP_TRIGGER_NONE)
{
    // Intentionally left blank
}

} // namespace UTL

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
