/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include "dev/UTLCommonDigitalSupport.h"
#include <vector>

class BaseSymbol;
class EVW_WFDataLog;
class EVW_WFC_Waveform;
class EVW_WFC_AnalogWaveform;

/// @file UTLWFCaptureSupport.h

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// This enum specifies the enables for the capture row
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
enum UTLWFCaptureRowType
{
    UTLWFCaptureRowDisabled,         ///< Row is disabled or is pattern only
    UTLWFCaptureRowTrilevel,         ///< Execute trilevel for this row. 
    UTLWFCaptureRowScope,            ///< Execute scope for this row. The high and low parameters are the
                                     ///< range of voltage levels to sample.
    UTLWFCaptureRowNum
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// This enum specifies how to interpret the high / low members of the UTLWFCaptureRowParams struct
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
enum UTLWFCaptureVoltageType
{
    UTLWFCaptureFixedVoltage,     ///< Compare level is specified value (Trilevel mode)
    UTLWFCaptureRatioVoltage,     ///< Compare level is ((VIH - VIL) * value + VIL) (Trilevel mode)
    UTLWFCaptureMinMaxVoltage,    ///< value specifies the min or max of a voltage range (Scope mode)
    UTLWFCaptureNoVoltage         ///< Compare level should not be programmed, use existing compare level (Trilevel mode)
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// per-row parameters for the waveform capture. 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct UTLWFCaptureRowParams
{
    UTL::PinML pins;              ///< pins for this row

    UTLWFCaptureRowType rowType;  ///< type of execution required for this row

    double     high;              ///< High level for row
    double     low;               ///< Low level for row

    UTLWFCaptureVoltageType highVoltageType; ///< specifies how to program VoH comparator based on high level
    UTLWFCaptureVoltageType lowVoltageType;  ///< specifiew how to program VoL comparator based on low level

    UTLWFCaptureRowParams();
};


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// This enum specifies the trigger type for the waveform capture
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
enum UTLWFCaptureTriggerType
{
    UTLWFCaptureTriggerCount,   ///< start/stop on count
    UTLWFCaptureTriggerLabel,   ///< start/stop on pattern label
    UTLWFCaptureTriggerTypeNum
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// global parameters for the waveform capture
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct UTLWFCaptureGlobalParams
{
    UTL::SITE site;
    int numberVoltageSteps;///< number of voltage levels for scope mode
    double resolution;     ///< timing step
    double duration;       ///< total duration of the waveform to be captured
    UTL::FunctionCall onContinuousFunctionCall; ///< function call that will be called when pattern enters a continuous loop
    UTLWFCaptureGlobalParams();
};


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///  per-slice parameters for the waveform capture. 
/// Start and stop counts, start/stop pattern ID and start/stop vector offset 
/// are all in terms of the domain and data ratio of the requested digital slice.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct UTLWFCaptureSliceParams 
{
    UTLWFCaptureTriggerType startTriggerType; ///< trigger type for capture start
    UTLWFCaptureTriggerType stopTriggerType;  ///< trigger type for capture stop
    UTLDigitalSlice slice; ///< capture params are normalized to this slice
    int startCycle;        ///< for trigger on count, start cycle from start of pattern. for trigger on label, the cycle offset from the trigger address
    double startTime;      ///< for trigger on count, start time from start of pattern. for trigger on label, the cycle offset from the trigger address
    int cycleCount;        ///< trigger on count, number of cycles to capture
    int startPlid;         ///< trigger on pattern label, start pattern label id
    int stopPlid;          ///< trigger on pattern label, stop pattern label id
    double refTime;        ///< time offset from the start of the capture. if the refTime param of GetSliceParams was used, then this is the actual refTime.
    double maxPeriod;      ///< length of the longest period in the burst
    UTLWFCaptureSliceParams();
};

enum UTLWFCaptureType
{
    UTLWFCaptureNoType = -1,
    UTLWFCaptureWaveformCapture = 0,
    UTLWFCapturePatternDebug,
    UTLWFCaptureNum
};


/// @brief %UTLWFCaptureSupport class - Waveform Capture Model Support
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// The UTLWFCaptureSupport is used by the waveform capture drivers to get parameters
/// for the waveform capture to be performed, it is also used to report the
/// capture results.
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class UTLWFCaptureSupport: public UTLBaseWrapper {
public:
    UTLWFCaptureSupport(); 
    UTLWFCaptureSupport(const unsigned int code); 
    UTLWFCaptureSupport(const UTLWFCaptureSupport& ot); 
    UTLWFCaptureSupport &operator = (const UTLWFCaptureSupport &); 
    ~UTLWFCaptureSupport(); 

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// This method is used to get the global parameters for the waveform capture. 
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    UTLWFCaptureGlobalParams GetGlobalParams () const;

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// This method is used to get the per-slice parameters for the waveform capture. 
    /// Start and stop counts, start/stop pattern ID and start/stop vector offset 
    /// are all in terms of the domain and data ratio of the requested digital slice.
    /// @return UTLWFCaptureSliceParams - slice parameters
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    UTLWFCaptureSliceParams GetSliceParams (
                                            const UTLDigitalSlice &slice, ///< the slice to get parameters for 
                                            double refTime = 0.0 ///< the returned slice params will represent a stage of the capture that
                                                                ///<  is offset from the start of the capture by refTime
                                            ) const;

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the number of rows in the waveform capture. Each row has parameters for
    /// a specific pin group.
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    int GetNumRows() const;

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the waveform capture parameters for one row.
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    UTLWFCaptureRowParams GetRowParams(
                                       int rowIndex ///< The row to get parameters for
                                       ) const;

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Get the HaltFlag. This flag will go true when the user clicks the cancel button
    /// on waveform capture tool. It should be periodically polled when performing
    /// lengthy operations (e.g. before each sample of the capture and during the wait for
    /// the pattern to complete).
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    static bool GetHaltFlag();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Set the maximum number of increments for the capture progress bar. This is usually
    /// set to the total number of pattern executions to perform the capture. This API is used
    /// only by the global waveform capture driver.
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void SetProgressMax(
                        int total ///< Total number of increments for the progress bar
                        );

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// Advance the progress bar one step
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void Advance();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// TrilevelReportWaveform is used to pass the sampling data from a single pattern execution to the waveform capture object.
    /// This API is used for the response log waveform (the white line) only. Waveform capture can be broken up into multiple
    /// passes for phase, stage and level. This function should be called after each pass.
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void TrilevelReportWaveform (
        int phase,         ///< for a multi-phase capture, the index of the phase whose results are being reported (use 0 for non-phased captures)
        int pinPgid,       ///< the pgid of the pin whose results are being reported
        int pf_mask,       ///<  the mask of comparators which were used for capture 2 = compare high, 1 = compare low, 3= compare high and low. By using both comparators, trilevel can be done in one pass.
        double resolution, ///< the duration (in seconds) of each tick in the waveform
        const std::vector<std::pair<double,char> >& transitionTimeStatePairs ///<  this is a vector of time/state pairs, the first param is a double representing the 
                          ///< time offset of the sample from the start of the capture. the second parameter is the state of the sample (0=float, 1=high, 2=low). If only 1 comparator was used (1=high, 0=low)
        );

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// finalize the generated trilevel waveform once all of the data has been submitted by TrilevelReportWaveform()
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    void TrilevelFinalizeWaveform(
                                  int pinPgid,         ///< the pgid of the pin whose results are being reported
                                  double duration,     ///< the total duration (in seconds) of the captured waveform
                                  double hw_resolution ///< the harware sample resolution (used only for multi phase waveform capture)
);
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// set the sampled results of the voltage level for scope mode.
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    void ScopeReportWaveform (
        int phase,          ///< for a multi-phase capture, the index of the phase whose results are being reported (use 0 for non-phased captures)
        int pinPgid,        ///< the pgid of the pin whose results are being reported
        int pf_mask,        ///< the mask of comparators which were used for capture 2 = compare high, 1 = compare low, 3= compare high and low 
        double resolution,  ///< the duration (in seconds) of each tick in the waveform
        double low_level,   ///< the value (in volts) of the low comparator (parameter not used if pfmask = 2)
        double high_level,  ///< the value (in volts) of the high comparator (parameter not used if pfmask = 1) 
        const std::vector<std::pair<double,char> > &transTimeStatePairs ///<  this is a vector of time/state pairs, the first param is a double representing the time offset 
                           ///< of the sample from the start of the capture. The second parameter is the state of the sample (0=float, 1=high, 2=low). If only 1 comparator was used (1=high, 0=low)
    );

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// finalize the generated scope waveform once all of the data has been submitted by ScopeReportWaveform()
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    void ScopeFinalizeWaveform (
                                int pinPgid,         ///< the pgid of the pin whose results are being reported
                                double duration,     ///< the total duration (in seconds) of the captured waveform
                                double hw_resolution ///< the harware sample resolution (used only for multi phase waveform capture)
);

private:
    BaseSymbol* CachedSymbol;
    int CachedID;
    BaseSymbol* GetPtr();
    const BaseSymbol* GetPtr() const;
    EVW_WFDataLog * GetResultDatalog();
    EVW_WFC_Waveform * GetResultWaveform(int pinPgid);
    EVW_WFC_Waveform * GetResultAnalogWaveform(int pinPgid);
};
