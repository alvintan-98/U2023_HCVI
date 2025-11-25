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
#include <string>

/// @file
/// @brief Focused Frequency Data Collection support
/// @defgroup FFFSupport Focused Frequency support
/// @ingroup ModelSupport
/// @par Description
/// The RF instruments provide standard settings for calibration but the end user is given the option to
/// add specific frequencies to the calibration. This service is provided so an application can obtain the
/// best accuracy at specific frequency. When the instrument is programmed to frequencies that are not exactly
/// calibrated, the calibration values are obtained by extrapolating the nearest calibrated frequencies.
///
/// The user is given a GUI option to collect the usage of their program. Once enabled for recording, the
/// software will collect all the usage at the Physical driver layer. The usage is then stored in a file
/// for the application and contributed to the RF instrument calibration.
///
/// This feature is encapsulated in the UTL_RF_CAL_OBJECT for normal usage.
/// @{

static const unsigned short invalid_port = 9999;
static const double invalid_power_level  = -999.0;
enum FFSortedMode {
    SORTED_BY_MODE = 0,
    SORTED_BY_PORT,
    SORTED_BY_FREQ
};

/// @brief Focused frequency data object
/// @par
/// The UTLFocusFrequencySupport object is the main object for collecting and storing focused
/// calibration frequencies.

class UTLFocusFrequencySupport
{
public:

    struct UTLFocusFrequencyStruct {
        std::string mode;
        unsigned short port;
        unsigned short optPort;
        double frequency;
		double optStopFrequency;
        double optFrequencyStep;
        double powerLevel;
        UTLFocusFrequencyStruct(const char *m, unsigned short p, unsigned short op, double f, double stopf, double po)
            : mode(m), port(p), optPort(op), frequency(f), optStopFrequency(stopf), optFrequencyStep(0.0), powerLevel(po) {}
        UTLFocusFrequencyStruct(const char *m, unsigned short p, unsigned short op, double f, double stopf, double stepf, double po)
            : mode(m), port(p), optPort(op), frequency(f), optStopFrequency(stopf), optFrequencyStep(stepf), powerLevel(po) {}
    };

    static UTLFocusFrequencyStruct *GetFocusFreqData(int index);

/// @par
/// Record one line of data at a time, when recordingFlag is true.
    static void AddFocusFreqData(const char *mode, unsigned short port, double freq, double power=invalid_power_level);

    static void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double power = invalid_power_level); 

	static void AddFocusFreqData(const char *mode, unsigned short port, double freq, double optionalStopFreq, double power);

	static void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double power);

	static void AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double optFreqStep, double power);

/// @par
/// Read focus frequency data from the indicated filename and store them along with the existing fff data list.
/// If filename is not specified then read focus frequency data from all FF files then sorted base on mode and     
/// store them in the array.
/// When cleanupFirst is set to true, the existing ff records are removed first ( this allows reading of the fileName by itself).
/// Set useHMMDefaultFFF = true if HMM is installed to use HMM default frequency list.
    static int ReadFocusFreqFiles(FFSortedMode mode, const char* default_file, bool ignoredPower=true, const char *fileName=NULL, const bool cleanupFirst=false);

/// @cond DoNotProcess
    // Debug dump
    static void DebugDump(FILE *fp, int indent=0);
/// @endcond

};
/// @}
