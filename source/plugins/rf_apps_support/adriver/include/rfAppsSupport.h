#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/** @file
 *  @brief  RFAppsSupport Application Library */

#include "Unison.h"

/// A name space to differentiate between vendors
namespace LTXC {
   /// RFAppsSupport API set
   typedef struct
   {
       double toneSpacing;
       double srcRate;
       double rfFreq;
       double srcFiltFreq;
       int toneBin;
       int arySz;
    } ttDataStructx;

   typedef struct 
   {
       FloatM ip3;
       FloatM fundamentalPower;
       FloatM im3Power;
   } IP3_RESULTS;

   typedef struct 
   {
       FloatM ip3Upper;
       FloatM ip3Lower;
       FloatM fundamentalPowerUpper;
       FloatM fundamentalPowerLower;
       FloatM im3PowerUpper;
       FloatM im3PowerLower;
       FloatS centerFrequency;
       FloatS fundamentalFrequencyUpper;
       FloatS fundamentalFrequencyLower;
       FloatS im3FrequencyUpper;
       FloatS im3FrequencyLower;
   } IP3_EXTENDED_RESULTS;

   #define TWO_TONE_SRC_MSR_REVISION_STRING "TwoToneSrcMsr V0.4 20180612"

   ////////////////////////////////////////////////////////////////////////////////
   //
   //  Two Tone Cal Support API
   //
   ////////////////////////////////////////////////////////////////////////////////

   class TwoToneCal
   {
   public:
       TwoToneCal() {};
       virtual ~TwoToneCal() {};

       static TMResultS Loopback_TwoTone_Sweep( PinM SRC, PinM MSR, FloatS rfFreq ,
           FloatS toneSpacing , BoolS DlogOn , BoolS alternateSite );
       static TMResultS  Loopback_TwoTone_RF32( IntS BrickCount, IntS StartPortNum,
           IntS StopPortNum , FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn ,
           BoolS alternateSite );                                
       static TMResultS  Loopback_TwoTone_ ( IntS BrickCount , IntS StartPortNum , IntS StopPortNum ,
           FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn);
       static TMResultM  Loopback_TwoTone_RF32X( IntS BrickCount, IntS srcPortNum , FloatS rfFreq ,
           FloatS toneSpacing , BoolS DlogOn , BoolS alternateSite );   
       static TMResultM  Loopback_TwoTone_X( IntS BrickCount , IntS StartPortNum , IntS StopPortNum ,
           FloatS rfFreq , FloatS toneSpacing , BoolS DlogOn );                      
       void PowerUpUserSupply();
       void PowerDownUserSupply();
       TMResultM CheckRFWorking( const PinM & SRC, const PinM & MSR, FloatS RF_Freq,
           FloatS RF_Level, const BoolS & useSplitMode );
       void DisconnectAutocal();
   };

   ////////////////////////////////////////////////////////////////////////////////
   //
   //  Two Tone Source and Measure API
   //
   ////////////////////////////////////////////////////////////////////////////////

   class TwoToneSourceMeasure
   {

       public:
           TwoToneSourceMeasure();
           ~TwoToneSourceMeasure();
           IP3_RESULTS MeasureIP3 ( PinM SRC , PinM MSR , FloatM toneLevel , FloatS toneSpacing , FloatS rfFreq , const FloatS measureWait = 0.02 );
           BoolS SetTwoToneSource ( PinM srcPin , FloatS rfFreq , FloatM toneLevel , FloatS toneSpacing , BoolS splitMode );
           void  InitalizeTwoToneWaveforms (  );
           IP3_RESULTS SourceAndMeasureTwoTone ( PinM srcPin , PinM msrPin , FloatS rfFreq , FloatS toneLevel , FloatS msrLevel , FloatS toneSpacing , BoolS splitMode );
           void CalculateInputIP3 ( IP3_RESULTS &ip3results , FloatM singleToneInputPower );
           void CalculateOutputIP3 ( IP3_RESULTS &ip3results , FloatM outputPathLoss );
           FloatM1D GetTwoToneIQSpectrum ( );
           FloatM1D GetTwoTonePowerSpectrum ( );
           FloatM1D GetTwoToneCplxTime ( );
           FloatS GetTwoToneMsrFourierFreq( );
           FloatS GetTwoToneMsrSampleRate( );
           IP3_EXTENDED_RESULTS GetIp3ExtendedResults ( );
       private:
           IP3_RESULTS CalculateIP3 ( const FloatM1D &inWave , IntS offsetBins );
           BoolS RemoveRFSetupIds (  );
           BoolS BuildRfSetupId ( PinM &srcPin , PinM &msrPin , StringS idStr , StringS &rfSetupString );
   };

   extern TwoToneSourceMeasure TTSM;  /// < Global TwoToneSourceMeasure instance

   extern TwoToneCal TTCAL;           /// < Global TwoToneCal instance
};
