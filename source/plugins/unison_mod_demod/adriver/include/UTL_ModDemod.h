/////////////////////////////////////////////////////////////////// 
//Name:          UTL_ModDemod.h
//Purpose:       Unison VSA Class
//Author:        James Kondel
//Copyright:     (c) LTXC 2011
/////////////////////////////////////////////////////////////////// 
//Rev           Date           Comment
//1.0           Nov 21, 2011   Created
/////////////////////////////////////////////////////////////////// 
#pragma once

#ifndef _MOD_DEMOD_X_H_
#define _MOD_DEMOD_X_H_

#include "Unison.h"
#include "UTL_ModDemodDot11.h"
#include "UTL_ModDemodLte.h"
#include "UTL_ModDemodWcdma.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodNsd.h"
#include "UTL_ModDemodZigbee.h"
#include "UTL_ModDemodHardware.h"
#include "UTL_ModDemodEdge.h"
#include "UTL_ModDemodSpectrum.h"
#include "UTL_ModDemodPlotter.h"
#include "UTL_ModDemodBQpsk.h"
#include "UTL_ModDemodPowerSpectrum.h"
#include "UTL_ModDemodEnvelope.h"
#include "UTL_ModDemodWaveform.h"
#include "UTL_ModDemodBluetooth.h"
#include "UTL_ModDemodCdma2k.h"
#include "UTL_ModDemodTrigger.h"
#include "UTL_ModDemodGsm.h"
#include "UTL_ModDemodIQCal.h"
#include "UTL_ModDemodChannelizer.h"
#include "UTL_ModDemodLtem.h"
#include "UTL_ModDemod5GNR.h"
#include "UTL_ModDemodPre5G.h"
#include "UTL_InterpS1D.h"
#include "UTL_ModDemodLib.h"
#include "UTL_ModDemodNr5gCalc.h"
#include "UTL_ModDemodLteCalc.h"
#include "UTL_ModDemodSpectrumCalc.h"
#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodWlanCalc.h"
#include "UTL_ModDemodNr5gResults.h"
#include "UTL_ModDemodLteResults.h"
#include "UTL_ModDemodSpectrumResults.h"
#include "UTL_ModDemodBaseResults.h"
#include "UTL_ModDemodWlanResults.h"
#include "UTL_ModDemodWaveCorrector.h"
#include "UTL_ModDemodPowerVsTimeCalc.h"
#include "UTL_ModDemodPowerVsTimeResults.h"
#include "UTL_ModDemodAnalyzerLink.h"
#include "UTL_ModDemodDect.h"
#include "UTL_ModDemodDectCalc.h"
#include "UTL_ModDemodDectResults.h"

#include "UTL_ModDemodBluetoothCalc.h"
#include "UTL_ModDemodBluetoothResults.h"

#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodModulatedWaveformInfo.h"
#include "UTL_ModDemodRFSweep.h"
#include "UTL_ModDemodEnums.h"

#include "UTL_ModDemodLteRfMeasurement.h"
#include "UTL_ModDemodPowerRFMeasurement.h"
#include "UTL_ModDemodNr5gRfMeasurement.h"
#include "UTL_ModDemodRFSource.h"
#include "UTL_ModDemodMeasureGroup.h"

#include "UTL_ModDemodWlanTxCalc.h"
#include "UTL_ModDemodWlanTxResults.h"

namespace UTL {
    namespace APPS {
 
        class VSigAnalyzer
        { 
         public: 
        
            VSigAnalyzer();
           ~VSigAnalyzer();
        
            ModDemodDot11   DOT11;
            ModDemodEdge    EDGE;
            ModDemodLte     LTE;
            ModDemodLtem    LTEM;
            ModDemodWcdma   WCDMA;
            ModDemodZigbee  ZIGBEE;
            ModDemodBluetooth BT;
            ModDemodCdma2k  CDMA2K;
            ModDemodGsm     GSM;
            
            ModDemodPre5G PRE5G;
            ModDemod5GNR NR5G;
        
            ModDemodLib     Library;
            ModDemodMath    Math;
            
            RfWaveform      WAVE;
            
            ModDemodHw      HW;     
            
            ModDemodSpectrum Spectrum;
            
            /// @brief Returns the date on which the library was built
            StringS GetLibraryBuildDate();
            /// @brief Returns the time of day when the library was built
            StringS GetLibraryBuildTime();
        };
        extern VSigAnalyzer VSA;
    }; // namespace APPS
};     // namespace UTL

using namespace UTL::APPS;

#endif
