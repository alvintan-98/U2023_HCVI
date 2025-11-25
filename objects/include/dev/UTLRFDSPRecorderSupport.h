/*************************************************************************\
* (c) Copyright 2022, COHU Corporation                                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of COHU.  Unless otherwise agreed to in         *
*   writing by COHU, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of COHU.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include <string>


/// @file
/// @brief RF DSP Recorder Support
/// @defgroup RFDSPRecSupport RF DSP Recorder Support
/// @ingroup ModelSupport
/// @par Description
/// Operates the RF DSP Recorder tool, which allows user to record every DSP setting programed in an application.

/// @{


/// @brief UTLRFDSPRecorderSupport object
/// @par
/// The UTLRFDSPRecorderSupport object is the main object for collecting and storing
/// RF DSP Records (DSP settings programmed during an user application)


class UTLRFDSPRecorderSupport
{
public:

    struct UTLRFDSPRecordStruct {
        double _sampleRate;
		double _converterRate;
        unsigned _decADC;
        unsigned _decFPGA;
        unsigned _groupNumber;
        unsigned _instrumentSlot;
        bool _resyncNeeded;
        std::string _testID;
        std::string _suggestionText;
        std::string _msrType;

        UTLRFDSPRecordStruct(double sampleR, 
                             double converterR, 
                             unsigned decAdc, 
                             unsigned decFpga,
                             std::string type,
                             std::string testID, 
                             bool resyncNeeded,
                             unsigned groupNumber,
                             std::string suggestionText,
                             unsigned instrumentSlot)
            : _sampleRate(sampleR)
            , _converterRate(converterR)
            , _decADC(decAdc)
            , _decFPGA(decFpga)
            , _msrType(type)
            , _testID(testID)
            , _resyncNeeded(resyncNeeded)
            , _groupNumber(groupNumber)
            , _suggestionText(suggestionText)
            , _instrumentSlot(instrumentSlot)
            {};
    };

    static UTLRFDSPRecordStruct *GetRFDSPRecord(int index);

    static std::string GetProgramContextString();

    static bool IsRecording();

/// @par
/// Record one line of data at a time, when recordingFlag is true.
    static void addRFDSPRecord(double sampleRate, 
                               double converterRate, 
                               unsigned decADC, 
                               unsigned decFPGA, 
                               const std::string msrType,
                               const std::string testID, 
                               bool resyncNeeded,
                               const std::string suggestionText,
                               unsigned groupNumber,
                               unsigned instrumentSlot);

/// @cond DoNotProcess
    // Debug dump
    static void DebugDump(FILE *fp, int indent=0);
/// @endcond

};
/// @}
