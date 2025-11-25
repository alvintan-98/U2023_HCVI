#pragma once
//-----------------------------------------------------------------------------------------------------
// WDSPADCSupport.h
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D ADC Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "testerbus/hwaccess/HWContext.h"
#include "WDSPSupport.h"

// Support routines for the WDSP/D ADC

namespace LTXC {
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // class WDSPADCSupport - ADC helper services
    // ---------------------------------------------------------------------------
    class WDSPADCSupport {
      public:
        typedef enum {
          Off = 0x0,
          Zeros = 0x1,
          PlusFullScale = 0x2,
          MinusFullScale = 0x3,
          Checkerboard = 0x4,
          PR_23bit = 0x5,
          PR_9bit = 0x6,
          OneZeroWordToggle = 0x7,
          UserRepeatPattern = 0x8,
          Ramp = 0xf,
          UserSinglePattern = 0x88
        } wdspAdcTestMode;

        typedef enum {
          JesdOff = 0x0,
          JesdCheckerboard = 0x1,
          JesdOneZeroWordToggle = 0x2,
          JesdPRNG_31bit = 0x3,
          JesdPRNG_23bit = 0x4,
          JesdPRNG_15bit = 0x5,
          JesdPRNG_9bit = 0x6,
          JesdPRNG_71bit = 0x7,
          JesdRamp = 0x8,
          JesdUserRepeatPattern = 0xe,
          JesdUserSinglePattern = 0xf 
        } wdspJesdBlockTestMode;

        typedef enum{
          ncoSuccess = 0,
          ncoFreqUnsupp = 1,
          ncoFtwUnsupp = 2,
        } wdspNCOErr;

        typedef enum{
          Success = 0, // Successful completion
          Timeout = 1, // Operation timed out on HW
          LinkStateBad = 2,
          ErrUnknownState = 3,
        } wdspDecimationErr;

        typedef enum{
          FirSuccess = 0,
          InvalidFirCoeff = 1,
          FailedFirTransfer = 2
        }wdspFirCoefficientErr;

        WDSPADCSupport() {};
        static const WDSPADCSupport &reference();
        bool Init(Core::HWContext& hwc) const;
        bool ResetAdcJesd(Core::HWContext& hwc) const;
        bool ClearAdcPllLol(Core::HWContext& hwc) const;
        #ifdef UNUSED_CODE
        bool UpdateSamplingClkFreq(Core::HWContext& hwc, uint32_t SLR) const;
        #endif // UNUSED_CODE
        bool SetAdcTestMode(Core::HWContext &hwc, wdspAdcTestMode testMode, const uint8_t* userTestData=NULL) const;
        bool SetDdcTestMode(Core::HWContext &hwc, bool enable, bool isAdc6dBGain, uint32_t &prevVal) const;

        // Sets the Adc decimation settings, must be coupled for both adcs
        wdspDecimationErr SetDecimation(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const; 
        // Sets the Adc decimation settings, must be coupled for both adcs
        // Only to be called if change decimation is called within the same group.
        wdspDecimationErr SetDecimationWithinGroup(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const; 

        // Enable or disable NCO. If enabling, NCO frequency and Converter rate need to be provided
        wdspNCOErr SetNcoFreq(Core::HWContext& hwc, bool enable, bool isAdc6dBGain, double ncoFreq=0, double convRate=0) const;  
        wdspNCOErr SetNcoFreq(Core::Register &reg, const Core::Resource &rsrc, bool enable, bool isAdc6dBGain, double ncoFreq, double convRate) const;
        // Program the same NCO ftw
        wdspNCOErr SetNcoFtw(Core::HWContext& hwc, bool isAdc6dBGain, uint64_t ftw) const;  
        wdspNCOErr SetNcoFtw(Core::Register &reg, const Core::Resource &rsrc, bool isAdc6dBGain, uint64_t ftw) const;
        // Get the programmed NCO ftw 
        void GetNcoFtw(Core::HWContext& hwc, uint64_t& ftw) const;  
        // Convert Nco Freq to ftw
        bool ConvNcoFreqToFtw(double ncoFreq, double convRate, uint64_t& ftw) const;
        // Convert ftw to Nco Freq
        bool ConvFtwToNcoFreq(uint64_t ftw, double convRate, double& ncoFreq) const;         

        // Must be coupled for both adcs
        wdspFirCoefficientErr SetFirFilterBypass(Core::HWContext& hwc, bool enable) const;
        wdspFirCoefficientErr SetFirFilterDefaults(Core::HWContext& hwc) const; 
        wdspFirCoefficientErr SetFirFilterCoefficients(Core::HWContext& hwc, const std::vector<double> &coeffs, std::string &error) const; 
        const std::vector<double> GetFirFilterCoefficients(Core::HWContext& hwc) const;
        #ifdef UNUSED_CODE
        wdspFirCoefficientErr ClearFirFilterCoefficients(Core::HWContext& hwc) const;
        #endif // UNUSED_CODE
        bool SetDdcTestEnable(Core::HWContext &hwc, bool enable, const int ddc) const; 

        // The following method would be invoked for a single segment indicated via the hwc content. 
        // The caller is responsible for looping over desired segments.
        // Returns True if status is "ok" or "good" and returns False if
        // status is "bad" or unknown
        bool GetSysrefSetupHoldStatus (Core::HWContext& hwc) const;

        // Validates Init() by verifying the correct initialization values are written to Hw
        bool GetAdcIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &adcHwState) const;

        // Will determine if ADC 6dB gain should be On and if FPGA 2x gain should be on.
        // Based off of SPR 179767 GainControl.xlsx
        // returns true if the state is valid and isAdc6dBGain and isFpga2xGain are set correctly, false otherwise.
        bool GetGainControl(const unsigned adcDecimation, const unsigned fpgaDecimationNumBits,
                            const bool isDDC, const bool isSweptS, bool &isAdc6dBGain, bool &isFpga2xGain) const;

      private:
        // Disallow copies of any kind.
        WDSPADCSupport(WDSPADCSupport const &)=delete;
        WDSPADCSupport &operator=(WDSPADCSupport const &)=delete;
    };
  }
}

