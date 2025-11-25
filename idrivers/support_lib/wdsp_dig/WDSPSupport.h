#pragma once
//-----------------------------------------------------------------------------------------------------
// WDSPSupport.h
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
 *   WDSP/D General Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include <stdarg.h>
#include <string>
#include <utility>
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/Resource.h"
#include "config/icpi_wdsp/WDSPGlobals.h"

namespace LTXC {
  namespace WDSP_DIG {
    // ---------------------------------------------------------------------------
    // Containers of information for Clock Subsystem usage (DDS, HMC, SAILBOAT-JESD-ADC)
    // - the values are dependent on the rate selected for the capture
    // ---------------------------------------------------------------------------

    typedef enum {
      CPLL = 0x0,
      QPLL0 = 0x3,
      QPLL1 = 0x2,
    } wdspPllSelect;

    typedef enum {
    // RDS_D#_QPLL_CT :
    // where # is the ADC Decimation value,
    // QPLL is Q0, Q1 or QB(both)
    // CT is R(real), C(cmplx) or RC(both)
      RDS_D1_QB_R   = 0,
      RDS_D2_QB_R   = 1,
      RDS_D2_QB_C   = 2,
      RDS_D3_QB_R   = 3,
      RDS_D3_QB_C   = 4,
      RDS_D4_Q0_R   = 5,
      RDS_D4_Q0_C   = 6,
      RDS_D4_Q1_RC  = 7,
      RDS_D6_QB_RC  = 8,
      RDS_D8_Q0_RC  = 9,
      RDS_D8_Q1_RC  = 10,
      RDS_D10_QB_RC = 11,
      RDS_D12_QB_RC = 12,
      RDS_D16_Q0_RC = 13,
      RDS_D16_Q1_RC = 14,
    } wdspReorderDataSelect;
    
    typedef enum {
    // TADC_D#_QPLL:
    // where # is the ADC Decimation value,
    // QPLL is Q0, Q1 or QB(both)
      TADC_D1_QB   = 0,
      TADC_D2_QB   = 1,
      TADC_D3_QB   = 2,
      TADC_D4_Q0   = 3,
      TADC_D4_Q1   = 4,
      TADC_D6_QB   = 5,
      TADC_D8_QB   = 6,
      TADC_D10_QB  = 7,
      TADC_D12_QB  = 8,
      TADC_D16_Q0  = 9,
      TADC_D16_Q1  = 10,
    } wdspTadcSelect;

    struct HMC_ClkInfo {
      uint16_t fpgaClkDiv;
      uint16_t sysrefClkDiv;

      HMC_ClkInfo() :
        fpgaClkDiv(0), sysrefClkDiv(0)
      { /* Intentionally left blank */ }
    };

    struct SAIL_ClkInfo {
      uint32_t F;  // Octets Per Frame
      uint32_t K;  // Frames Per Multiframe
      uint32_t L;  // Lanes Usage Mask
      wdspPllSelect PLL_Select; // QPLL1 (default) or QPLL0
      uint32_t M; // QPLL M Parameter
      uint32_t N; // QPLL N Parameter
      uint32_t D; // QPLL D Parameter
      uint32_t Block2_Decimation; // Number of stages of decimation in the Fpga (0-9)
      wdspReorderDataSelect reorderDataSelect; // index into adcReorderTable
      uint16_t Datapath_Delay; // Dig Datapath Delay for Adc and Sail

      SAIL_ClkInfo() :
        F(0), K(0), L(0), PLL_Select(CPLL), M(0), N(0), D(0), Block2_Decimation(0), reorderDataSelect(RDS_D1_QB_R), Datapath_Delay(0)
      { /* Intentionally left blank */ }
    };

    struct ADC_ClkInfo {
      uint32_t F;          // Octets Per Frame
      uint32_t L;          // Num Lanes
      uint32_t M;          // Num Converters
      uint32_t S;          // Samples Per Converter Frame
      uint32_t SLR;        // Serial Lane Rate (the SLR range selection value)
      double SLR_Freq_Hz;  // the calculated SLR frequency
      uint32_t Block1_Decimation; // Adc chip decimation value
      uint32_t Chip_Mode; // Chip mode select to be programmed to bits [3:0] of Adc reg 0x200
      uint32_t Chip_Decimation_Ratio; // Chip decimation ratio to be programmed to Adc reg 0x201
      uint32_t DDC0_Decimation_Rate_Sel1; // DDC0 decimation rate to be programmed to [3:0] of Adc reg 0x310
      uint32_t DDC0_Decimation_Rate_Sel2; // DDC0 decimation rate to be programmed to Adc reg 0x311
      uint32_t DDC1_Decimation_Rate_Sel1; // DDC1 decimation rate to be programmed to [3:0] of Adc reg 0x330
      uint32_t DDC1_Decimation_Rate_Sel2; // DDC1 decimation rate to be programmed to Adc reg 0x331
      uint32_t DDC2_Decimation_Rate_Sel1; // DDC2 decimation rate to be programmed to [3:0] of Adc reg 0x350
      uint32_t DDC2_Decimation_Rate_Sel2; // DDC2 decimation rate to be programmed to Adc reg 0x351
      uint32_t DDC3_Decimation_Rate_Sel1; // DDC3 decimation rate to be programmed to [3:0] of Adc reg 0x370
      uint32_t DDC3_Decimation_Rate_Sel2; // DDC3 decimation rate to be programmed to Adc reg 0x371

      ADC_ClkInfo() :
        F(0), L(0), M(0), S(0), SLR(0), SLR_Freq_Hz(0), Block1_Decimation(0),
        Chip_Mode(0), Chip_Decimation_Ratio(0),
        DDC0_Decimation_Rate_Sel1(0), DDC0_Decimation_Rate_Sel2(0),
        DDC1_Decimation_Rate_Sel1(0), DDC1_Decimation_Rate_Sel2(0),
        DDC2_Decimation_Rate_Sel1(0), DDC2_Decimation_Rate_Sel2(0),
        DDC3_Decimation_Rate_Sel1(0), DDC3_Decimation_Rate_Sel2(0)
      { /* Intentionally left blank */ }
    };

    typedef enum {
      wdsp_real = 0x0,
      wdsp_complex = 0x1,
    } wdspCaptureType;

    struct Clk_Subsystem_Info {
      double sampleRate;            // the rate at which samples go into the capture memory
      double converterRate;         // the ADC sample clock
      uint16_t decimationFactor;    // aka total decimation ratio
      wdspCaptureType captureType;  // real or complex
      bool isSweptS;
      HMC_ClkInfo hmc;
      SAIL_ClkInfo sail;
      ADC_ClkInfo adc;
      std::string measureType;

      Clk_Subsystem_Info() :
        sampleRate(0), converterRate(0), decimationFactor(0), captureType(wdsp_real), isSweptS(false),
        hmc(), sail(), adc()
      { /* Intentionally left blank */ }
    };

    // ---------------------------------------------------------------------------
    // Methods that determine the Clk_Subsystem_Info based on caller provided information
    //
    // The caller provides the capture type, either [a] or [b], and reference to a Clk_Subsystem_Info 
    // [a] sample rate
    // [b] converter rate and decimation desired.
    // ---------------------------------------------------------------------------

    typedef enum {
      Success,            // all the Clk_Subsystem_Info could be provided back to the caller
      InvalidRate,        // the requested sampleRate or converterRate is not supported
      InvalidDecimation,  // the requested decimationFactor is not supported with the requested rate
      InvalidSLR,         // the calculated Serial Lane Rate is not supported
    } wdspGetClkSubsystemInfoStatus;

    wdspGetClkSubsystemInfoStatus GetSweptSClkSubsystemInfo(
      Clk_Subsystem_Info& csi );

    wdspGetClkSubsystemInfoStatus GetClkSubsystemInfo(
      wdspCaptureType captureType,  // real or complex
      double sampleRate,            // the rate at which samples go into the capture memory
      Clk_Subsystem_Info& csi );

    wdspGetClkSubsystemInfoStatus GetClkSubsystemInfo(
      wdspCaptureType captureType,  // real or complex
      double converterRate,         // the rate at which the ADC samples its input
      uint16_t decimationFactor,    // the desired decimation ratio
      Clk_Subsystem_Info& csi );

    // ---------------------------------------------------------------------------
    // class WDSPSupport - general WDSP helper services
    // ---------------------------------------------------------------------------
    class WDSPSupport {
      public:
        typedef enum {
          Success = 0, // Successful completion
          Timeout = 1, // Operation timed out on HW
          LinkStateBad = 2,
          ErrUnknownState = 3,
          ProgramDdsErr = 4,
          SuccessAndSyncJesd = 5,
        } wdspClockSubsystemErr;

        typedef enum {
          TEST_SQR_100MHZ,
          SMA,
          TEST_SINE_100MHZ,
          InvalidConnectMode,
        } wdspConnect;
        
        // <resource name, slot, regbus, addr, actual, expVal>
        // string resource name --string stating which register space (ADC, JESD, HMC)
        // unsigned slot -- slot number
        // string regbus name --string for regbus name to identify segment
        // unsigned addr -- the register address
        // unsigned actual -- the value read from the register
        // unsigned expVal -- the expected init value for the register
        //                               Resource     slot       Regbus      addr     actual   expected
        //                               --------    -------    --------    ------   -------  ----------
        typedef std::vector<std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> > IncorrectClockHwStates;
        // The following struct is used to hold the address/value pairs of the
        // expected initialization values
        struct initVals {
          unsigned  addr;
          unsigned  val;
        };
        typedef std::map<unsigned int/*slotId*/, LTXC::Cosmos::BitMask/*channelRscMask*/>SlotRscMaskMap;
        typedef std::map<std::pair<unsigned int/*segId*/, int/*rscNum*/>, LTXC::Core::Resource> SegmentRscInfoMap;
        static WDSPSupport& reference();
        wdspClockSubsystemErr InitClockSubsystem(Core::HWContext &hwc) const;

        // Validate correct init values are prgrammed to the appropriate HMC,
        // ADC, and FPGA JESD registers
        bool GetIncorrectInitialHwRegStates(Core::HWContext &hwc, IncorrectClockHwStates &hwState) const;

        std::string FindAlternateRates(const  Clk_Subsystem_Info &csiIn ) const;
        std::string FindAlternateDsp(const  Clk_Subsystem_Info &csiInCurrent , const  Clk_Subsystem_Info &csiInPrevious) const;

        // Change the DDS freq and perform all update actions required after
        // change in converter rate (ResetAdcJesd, SyncJesd, and SetDecimation)
        wdspClockSubsystemErr ProgramClockSubsystem(Core::HWContext &hwc, const Clk_Subsystem_Info& csi) const;

        // Compare csi and csiPrev and perform only necessary update actions.
        wdspClockSubsystemErr ProgramClockSubsystem(Core::HWContext &hwc, const Clk_Subsystem_Info& csi, const Clk_Subsystem_Info& csiPrev) const;

        // Program the UTP Period. the input utpPeriod is provided in seconds. 
        bool ProgramUtpPeriod(Core::HWContext &hwc, bool enable, Clk_Subsystem_Info& csi, double utpPeriod, std::string &errMsg) const;
        
        // Stop the capture and clear ADC_Overrange if flag is enabled
        // Clears the Capture_Arm bit in sim only
        void StopCapture(Core::HWContext &hwc, bool clearOverrangeFlag) const;
        void StopCapture(Core::Register &reg, const Core::Resource &rsrc, bool clearOverrangeFlag) const;

        // Indicate what connectMode (testclk100mhz (0), sma (1),  or testsine100mhz (2)) to connect the resources
        bool Connect(Core::HWContext &hwc, WDSPSupport::wdspConnect connectMode);
        bool Disconnect(Core::HWContext &hwc, WDSPSupport::wdspConnect disconnectMode);

        // Align the sysref
        void SysrefAlign(Core::HWContext &hwc) const;

        // Allow the switch delay to be read from the SAIL_SWITCH_DEL register.
        void EnableSwitchDelay(bool value);

        // Print out all attributes of the passed in Clock Subsystem Info
        // structure
        void DumpCsi(Clk_Subsystem_Info& csi) const;
        
        //Get context of where dig setup call came from- Subflow, Test Group, Test Block, Test Method
        //used with RF DSP Recorder tool
        std::string GetProgramContextString() const;
        
        //add record to RF DSP Recorder Tool if user turned on recording
        void addRFDSPRecord(double sampleRate,
                            double converterRate,
                            unsigned decADC,
                            unsigned decFPGA,
                            const std::string msrDesc,
                            const std::string testID,
                            bool resyncNeeded,
                            const std::string suggestionText,
                            unsigned groupNumber,
                            unsigned instrumentSlot);

        //is RF DSP Recorder Tool recording on?
        bool IsRecordingRFDSP() const;

        // Return if TesterType matches DMDx
        bool IsDmdx() const;

// ----------------------------------------------------------------------------
// Used to determine if the instrument is using the Modulo 2 FW. Build the internal map. Called from config init process
// ----------------------------------------------------------------------------
        void BuildMod2Mask(Core::HWContext&, int);
// ----------------------------------------------------------------------------
// Used to determine if the instrument is using the Modulo 2 FW. Pass slot 0 to test if any instrument is mod2
// ----------------------------------------------------------------------------
        bool isMod2(int slotNum) const { return mod2Mask[slotNum]; }

        // modify data delay path base on Xseg result
        void SetXsegDelayPathReg(bool xSegStatus);
        
        bool IsXsegEnabled() const { return isXsegEnabled; };

        // Swept values from http://pdeng.ltx.com/projects/Red_Dragon/Phase_3_-_Design/SweptSConcept.pdf
        static constexpr unsigned sweptSNumSamples          = 128; // Complex Samples
        static constexpr unsigned sweptSAdcDecimation       = 3;
        static constexpr unsigned sweptSFpgaDecimationStage = 4; // the number of stages of 2^n for fpgaDecimation of 16
        static constexpr unsigned sweptSFpgaDownsample      = 4;
        static constexpr unsigned sweptSFpgaDecimation      = 16;
        static constexpr unsigned sweptSEffectiveDecimation = sweptSAdcDecimation*sweptSFpgaDownsample*sweptSFpgaDecimation; // 192
        static constexpr double   sweptSConverterRate       = 2.4576e9;
        static constexpr double   sweptSEffectiveSampleRate = sweptSConverterRate/sweptSAdcDecimation/sweptSFpgaDownsample/sweptSFpgaDecimation; // 12.8MHz

        // Group calculator for JESD resyncs (RF DSP Recorder)
        unsigned GetResyncGroup(unsigned block1Deci, double converterRate);

      private:
        // Disallow construction exvcept via singleton reference
        WDSPSupport();
        // Disallow copies of any kind.
        WDSPSupport(WDSPSupport const &)=delete;
        WDSPSupport &operator=(WDSPSupport const &)=delete;
        void SetReorderData(Core::HWContext &hwc, const wdspReorderDataSelect reorderDataSelect) const;
        void SetDatapathDelay(Core::HWContext &hwc, const uint16_t dpathDelay) const;
        std::vector<unsigned int> GetReorderData(Core::HWContext &hwc) const;
        SlotRscMaskMap smaRscMap;;
        SlotRscMaskMap testSqrRscMap;
        SlotRscMaskMap testSineRscMap;            
        SegmentRscInfoMap segRscMap;
        bool enableDelayFromRegister;
        bool isDMDx;
        bool isXsegEnabled;
        Cosmos::BitMask mod2Mask;
        std::vector<std::pair<double, unsigned>> m_globalGroups;   // Groups for resync. Clear at the start of recording run
    };

    // ----------------------------------------------------------------------------
    // WDSP Debug Support : inspired by RF instrument debug support
    // ----------------------------------------------------------------------------

    enum WDSP_DEBUG_TYPE
    {
      WDSP_DEBUG_OFF        = 0x0,
      WDSP_DEBUG_TRACE      = 0x1,
      WDSP_DEBUG_INFO       = 0x2,
      WDSP_DEBUG_FILE       = 0x4,
      WDSP_DEBUG_DUMP       = 0x8,
      WDSP_DEBUG_HARDWARE   = 0x10,
      WDSP_DEBUG_KAYAK      = 0x20,
      WDSP_DEBUG_CLK_MODULE = 0x40,
      WDSP_DEBUG_SAILBOAT   = 0x80,
      WDSP_DEBUG_REGISTERS  = 0x100,
      WDSP_DEBUG_CAL        = 0x200,
    };

    // To enable WDSPDebugManager to capture the debug information, certain files must exist in the /tmp directory.
    // Add empty files in /tmp to turn on which debug information you want to capture.
    // Below are the names of the files; touch <filename> to create the file in /tmp
    //
    // WDSP_DEBUG             Master switch. Must have to log anything.
    // WDSP_DEBUG_TRACE       Must have to print to Debug file or to stdout DEBUG Messages
    // WDSP_DEBUG_FILE        Must have to send DEBUG info to file.  Otherwise will send DEBUG info to stdout.
    // WDSP_DEBUG_INFO        Future use
    // WDSP_DEBUG_DUMP        Future use
    // WDSP_DEBUG_HARDWARE    Future use
    // WDSP_DEBUG_KAYAK       Future use
    // WDSP_DEBUG_CLK_MODULE  Future use
    // WDSP_DEBUG_SAILBOAT    Future use
    // WDSP_DEBUG_REGISTERS   Future use
    // WDSP_DEBUG_CAL         Future use
    //
    // To force the location of the debug information being logged to a file to a non-default location,
    // do the following before the instrument driver is loaded;
    // set the environment variable specified by the name shown below for _WDSP_DebugDir_EnvName to the
    // pathname of the directory to contain the filename specified by _WDSP_DebugLog.
    //

    class WDSPDebugManager {
    private:
      uint32_t    _WDSP_Debug;        // a mask of WDSP_DEBUG_TYPE
      bool        _WDSP_Debug_Active;
      uint32_t    _WDSP_Debug_VerboseLevel;
      std::string _WDSP_Debug_Filename;    // per session information from WDSP_DEBUG()
      std::string _WDSP_Debug_LogFilename; // cross session information from WDSP_LOG()
      const char* const _WDSP_DebugDir_EnvName = "WDSP_DEBUG_DIR";
      const char* const _WDSP_DebugLog = "/wdsp.log";

      // Disallow copies of any kind.
      WDSPDebugManager(WDSPDebugManager const &)=delete;
      WDSPDebugManager &operator=(WDSPDebugManager const &)=delete;

    public:
      WDSPDebugManager();
      static WDSPDebugManager& reference();

      void        refresh(void);  // update the verbosity and filter settings
      bool        isDebugActive(void);
      uint32_t    getVerboseLevel(void);
      std::string getDebugFileLocation(void);
      std::string getLogFileLocation(void);

      inline void WDSP_DEBUG(const char* format, ...)
      {
        // check flag
        if ( _WDSP_Debug & WDSP_DEBUG_TRACE ) {

          // format message
          va_list args;
          va_start(args, format);
          char str[1000];
          vsnprintf(str, sizeof(str), format, args);
          va_end(args);

          // log or show message
          if ( _WDSP_Debug & WDSP_DEBUG_FILE ) {
            FILE* log = fopen(_WDSP_Debug_Filename.c_str(), "a");
            if ( NULL != log ) {
              fprintf(log, "%s\n", str);
              fclose(log);
            } 
            else {
              std::cout << "WDSP_DEBUG: Can't open " << _WDSP_Debug_Filename << " for append, errno(" << errno << ")." << std::endl;
              std::cout << "  Trace info lost: " << str << std::endl;
            }
          } 
          else {
            std::cout << str << std::endl;
          }
        }
      }

      inline void WDSP_DEBUG(WDSP_DEBUG_TYPE flag, const char* format, ...)
      {
        // check flag
        if ( _WDSP_Debug & flag ) {

          // format message
          va_list args;
          va_start(args, format);
          char str[1000];
          vsnprintf(str, sizeof(str), format, args);
          va_end(args);
    
          // log or show message
          if ( _WDSP_Debug & WDSP_DEBUG_FILE ) {
            FILE* log = fopen(_WDSP_Debug_Filename.c_str(), "a");
            if ( NULL != log ) {
              fprintf(log, "%s\n", str);
              fclose(log);
            } 
            else {
              std::cout << "WDSP_DEBUG: Can't open " << _WDSP_Debug_Filename << " for append, errno(" << errno << ")." << std::endl;
              std::cout << "  Trace info lost: type 0x" << std::hex << flag << std::dec << "; " << str << std::endl;
            }
          } 
          else {
            std::cout << str << std::endl;
          }
        }
      }

      inline void WDSP_LOG(const char *format, ...)
      {
        // format message
        va_list args;
        va_start(args, format);
        char str[1000];
        vsnprintf(str, sizeof(str), format, args);
        va_end(args);
    
        // log the message
        FILE* log = fopen(_WDSP_Debug_LogFilename.c_str(), "a"); 
        if ( NULL != log ) {
          fprintf(log, "[]%s\n", str); 
          fclose(log);
        } 
        else {
          std::cout << "WDSP_LOG: Can't open " << _WDSP_Debug_LogFilename << " for append, errno(" << errno << ")." << std::endl;
          std::cout << "  Log info lost: " << str << std::endl;
        }
      }
    };
  }
}

// #define wdspDbgMgr LTXC::WDSP_DIG::WDSPDebugManager::reference()

