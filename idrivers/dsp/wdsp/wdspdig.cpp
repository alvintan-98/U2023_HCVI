/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "wdspdig.h"
#include "boost/tokenizer.hpp"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPADCSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/data_buffer/CpiDmaPortal.h"
#include "support_lib/data_buffer/namedBufferPerPin.h"
#include "support_lib/data_buffer/namedBufferSupport.h"
#include "target_name.h" // for BUILD_ID
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "cosmlib/autolog/GenericLogControl.h"
#include "cosmlib/numeric/EngValue.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "Profiler/Region_Timer.hxx"
#include "BaseObjSupport.h"
#include "dev/UTL_ModelSupport.h"  // for UTLRunTimeSupport
#include "BackgroundManager.h"
#include "stgcore/licensing/server/InstanceContext.h"


// core
#include <boost/multiprecision/cpp_int.hpp>
using namespace LTXC;
using namespace LTXC::WDSP_DIG;
using namespace LTXC::WDSP_DIG::SEG1::SAIL;
using namespace LTXC::WDSP_DIG::SPIBUS::KAYAK;
using namespace LTXC::WDSP_DIG::SEG1::CPIN;     // for EVMAP register

// default CHECK_SKIP_VALIDATE is defined so we will skip validation unless IsExtendedValidation() is set.
// The EUT and HUT have control of setting IsExtendedValidation().
// To make everything run with validate all the time then comment out #define CHECK_SKIP_VALIDATE
// The reason for this feature is so production test programs will run without validation unless IsExtendedValidation() is set.
#define CHECK_SKIP_VALIDATE

// #define WDSP_DEBUG_DRIVER_INIT // for WDSPDIG_DRIVER::Initialize()
// #define WDSP_DEBUG_TIME // for timing data transfers
// #define WDSP_DEBUG_CAPT // for data capture
// #define WDSP_DEBUG_EVENT // for ProcessEvent
// #define WDSP_DEBUG_FIR_FILTER_LOAD
// #define WDSP_DEBUG_TRIGGER_CONNECT
// #define WDSP_DEBUG_ENVELOPE_TRIGGER_FILTER
// #define WDSP_DEBUG_LICENSE
// #define WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
// #define WDSP_DEBUG_PREPARE_TIME // for timing WDSP_PR_PREPARE::Write()
// #define WDSP_DEBUG_START_TIME // for timing WDSP_PR_START::Write()

namespace {

  bool   isSimMode(false);

  bool   const forceReadFromMemdat(!!::getenv("WDSP_READ_CAPTURE_VIA_MEMDAT"));     // set this flag to force readback of captured data via MEMDAT rather than UTP_DATA_PORT
  bool   const doValgrind(!!::getenv("DO_VALGRIND"));                               // set this flag for valgrind differences.
  bool   const enableWdspSwitchDelay(!!::getenv("ENABLE_WDSP_READ_SWITCH_DELAY"));  // set this flag to force delay time to be read from the SAIL_SWITCH_DEL register.
  double const threadableReaderTimeoutSec(doValgrind ? 3000.0 : 6.0);               // Need long max timeout val for valgrind.

  //-------------------------------------------------------------------------------
  // External pointers
  UTL_PROPERTY_MANAGER *propMgr(NULL);
  UTL_DELAY_MANAGER    *delayMgr(NULL);
  UTL_WAVEFORM_MANAGER *waveformMgr(NULL);

  // Global References
  WDSPDebugManager &wdspDbgMgr(WDSPDebugManager::reference());

  //-------------------------------------------------------------------------------
  // Global: Resources to be handled for Cross Segment UTP Sync interlock
  // - resources that received a XSEG_UTP_SYNC request and need to wait for that operation to complete before starting the next capture associated with them
  Core::Resource Prepare_xsegUtpSyncRsrc;    // XSEG_UTP_SYNC issued in WDSP_PR_PREPARE::Write and wait for complete in WDSP_PR_START::Write
  Core::Resource TuningWord_xsegUtpSyncRsrc; // XSEG_UTP_SYNC issued in WDSP_PR_TUNING_WORD::Write and wait for complete in WDSP_PR_GENERATE_TRIGGERS::Write and in WDSP_PR_START::Write

  //-------------------------------------------------------------------------------
  // Structure retained between read and subsequent data collection
  UTL_DSP_WAVEFORM_READ_STRUCT const *waveformDataReadSettings = 0;

  //-------------------------------------------------------------------------------
  // Global constants
  const unsigned DIGHB_STAT(0x100);
  const unsigned DIGHB_DSP_DBG_LOOP_CNT(0x504);

  //-------------------------------------------------------------------------------
  // FW values and limits
  unsigned long  COMPLEX_SAMPLES_MODULUS = 1;
  unsigned long  REAL_SAMPLES_MODULUS = 2;
  unsigned       COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS = 0x0; // mod 1
  unsigned       REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS    = 0x1; // mod 2
  const unsigned long  MIN_SAMPLES = 128;
  const unsigned long  MAX_SAMPLES = 2*(SEG1::SAIL::DIG_MEMDAT_P_ADR + 1); // 2G (0x80000000) 16-bit Samples per digitizer channel
  const unsigned short MIN_UTP_AVERAGES = 1;
  const unsigned short MAX_UTP_AVERAGES = 65535;
  const unsigned long  MIN_LOOP_COUNTS = 1;
  const unsigned long  MAX_LOOP_COUNTS = 65535;

  const double maxVoltage(SEG1::SAIL::DIG_MEMDAT_VAL_LSB * 0x7FFF);
  const double convert2milliWatt(1e3);
  const double minThresholdDbm(10 * log10(1e-21));
  const double maxThresholdDbm(10 * log10(maxVoltage * maxVoltage * 4096 * convert2milliWatt));
  const double validMin((short)0x8000*SEG1::SAIL::DIG_MEMDAT_VAL_LSB); // -1.0190848
  const double validMax((short)0x7FFF*SEG1::SAIL::DIG_MEMDAT_VAL_LSB); //  1.0190537
  const double MIN_TRIGGER_DELAY(-10.0e-6);
  const double MAX_TRIGGER_DELAY(10.0e-3);

  const int FIR_FILTER_SAMPLES = 48;

  // Swept values from http://pdeng.ltx.com/projects/Red_Dragon/Phase_3_-_Design/SweptSConcept.pdf
  const unsigned sweptSNumSamples(WDSPSupport::sweptSNumSamples); // Complex Samples
  const unsigned sweptSAdcDecimation(WDSPSupport::sweptSAdcDecimation);
  const unsigned sweptSFpgaDecimationStage(WDSPSupport::sweptSFpgaDecimationStage); // the number of stages of 2^n for fpgaDecimation of 16
  const unsigned sweptSFpgaDownsample(WDSPSupport::sweptSFpgaDownsample);
  const unsigned sweptSFpgaDecimation(WDSPSupport::sweptSFpgaDecimation);
  const unsigned sweptSEffectiveDecimation(WDSPSupport::sweptSEffectiveDecimation); // 192
  const double   sweptSConverterRate(WDSPSupport::sweptSConverterRate);
  const double   sweptSEffectiveSampleRate(WDSPSupport::sweptSEffectiveSampleRate); // 12.8MHz

  //----------------------------------------------------------------------------
  // Default values
  const int           WDSP_TRIGGER_SYNCLINE_START_DEF(-1);

  const bool          WDSP_FIR_FILTER_DEF(false);
  const bool          WDSP_DOWNCONVERSION_STATUS_DEF(false);
  const bool          WDSP_ENABLE_UTP_SYNC_DEF(false);
  const bool          WDSP_SIM_OVERRANGE_DEF(false);
  const bool          WDSP_SYNCHRONIZE_DDC_DEF(false);
  const bool          WDSP_CROSS_SEGMENT_STATUS_DEF(true);

  const unsigned      WDSP_decimationRatioS_DEF(1);
  const unsigned      WDSP_POINTS_DEF(1);
  const unsigned      WDSP_UTP_AVERAGES_DEF(MIN_UTP_AVERAGES);
  const unsigned      WDSP_LOOP_COUNT_DEF(MIN_LOOP_COUNTS);

  const double        WDSP_CONVERTER_RATE_DEF(WDSPDDSSupport::digDdsDef);
  const double        WDSP_SAMPLE_RATE_DEF(WDSPDDSSupport::digDdsDef);
  const double        WDSP_CARRIER_DEF(0.0);
  const double        WDSP_IF_DEF(0.0);
  const double        WDSP_INVALID_MEASURE_VALUE_DEF(UTL_FAIL_VALUE);
  const double        WDSP_TIMEOUT_DEF(1.0);
  const double        WDSP_TRIGGER_DELAY_DEF(0.0);
  const double        WDSP_FILTER_FREQUENCY_DEF(0.0);

  const char*         WDSP_TRIGGER_SYNCREF_START_DEF("");

  const CONNECT_STATE      WDSP_TRIGGER_STATUS_START_DEF(CONNECT_OFF);
  const CONNECT_STATE      WDSP_CONNECT_STATE_COAX1_DEF(CONNECT_OFF);
  const CONNECT_STATE      WDSP_TRIGGER_STATUS_ENVELOPE_DEF(CONNECT_OFF);
  const DSP_TRIGGER_SOURCE WDSP_TRIGGER_SOURCE_START_DEF(DSP_TRIGGER_SYNCBUS);

  const DSP_TRIGGER_EVENT  WDSP_ENVELOPE_TRIGGER_EDGE_DEF(DSP_TRIGGER_RISING);
  const double             WDSP_ENVELOPE_TRIGGER_THRESHOLD_DEF(0.0);
  const double             WDSP_ENVELOPE_TRIGGER_FILTER_DEF(0.0);
  const unsigned           WDSP_ENVELOPE_POWER_HOLD_DEF(0);
  const unsigned           WDSP_ENVELOPE_POWER_RATIO_DEF(1);
  const unsigned           WDSP_ENVELOPE_POWER_WINDOW_DEF(8);
  const bool               WDSP_ENVELOPE_POWER_SET_DEF(false);

  //----------------------------------------------------------------------------
  // General purpose values
  const int usTimeoutMaxBusy(100000); // large timeout, never should occur unless FW is broken

  std::string const statusDigBusyCh1("DIG_CAPTURE_CH1_BUSY");
  std::string const statusDigBusyCh2("DIG_CAPTURE_CH2_BUSY");
  std::string const statusDigBusy("DIG_CAPTURE_BUSY");
  std::string const statusXsegUtpSyncBusy("XSEG_UTP_SYNC_BUSY");

#if 0
  // Values from Sailboat FPGA FS
  std::vector<double> xseg_utp_sync_delay = {
    // indexed by number of FpgaDecimation stages
    275e-9,          //     0
    0.65e-6,         //     1
    1.30e-6,         //     2
    2.69e-6,         //     3
    5.38e-6,         //     4
    8.75e-6,         //     5
    17.50e-6,        //     6
    35.00e-6,        //     7
    70.00e-6,        //     8
    140.00e-6,       //     9
  };
#endif
  //-------------------------------------------------------------------------------
  // Backgrounding task for WDSP-JESD programming and reSync. 
  class ProgClockSubsystemTask : public IDriver::BackGroundMgr::Task {
      const Core::SitelessHwResource _slotRsrcs; // SlotResources to program.
      const Core::Resource _utpSyncRsrcs; // Resources to UtpSync after programming the clock.
      const Clk_Subsystem_Info _clockInfo;    // New setup to program.
      const Clk_Subsystem_Info _prevClkInfo;  // Prev info
      const bool _hasPrev; // _precClkInfo is valid.
      const int  _slot;
      const Core::InstrumentModule *_kayakMod; // Instrument Kayak module being programmed.
      WDSPSupport::wdspClockSubsystemErr _status;
      unsigned _kayakStatus;
      std::string _testID;

      Core::Resource _buildWDspSlotRsrc(int slot) {
          Core::Resource rsrc("Slot"+std::to_string(slot)+".DIG_1_A");
          rsrc |= Core::Resource("Slot"+std::to_string(slot)+".DIG_2_A");
          rsrc |= Core::Resource("Slot"+std::to_string(slot)+".DIG_3_A");
          rsrc |= Core::Resource("Slot"+std::to_string(slot)+".DIG_4_A");
          return rsrc;
      }

      class WDspJesdBgRoot {
          Cosmos::Mutex _mu;
          Cosmos::Mutex::WakeupCondition _wakeUp;
          std::set<const Core::InstrumentModule*> _lockedModules; // active JesdModules.
          WDspJesdBgRoot() {}
          ~WDspJesdBgRoot() {}
      public:
          static WDspJesdBgRoot &get() {
              static WDspJesdBgRoot *self(new WDspJesdBgRoot); // Compiler assures thread safe initialization.
              return *self;
          }
          void lockJesdModule(const Core::InstrumentModule *mod, bool activate) {
              Cosmos::Mutex::Lock lock(_mu);
              if (activate) _lockedModules.insert(mod);
              else {
                  _lockedModules.erase(mod);
                  _wakeUp.broadcast();
              }
          }
          bool isBusy() {
              Cosmos::Mutex::Lock lock(_mu);
              return !_lockedModules.empty();
          }
          void waitForBusy() {
              Cosmos::MicroSecDelay timeOut(200000); // 200ms max timeout
              Cosmos::Mutex::Lock lock(_mu);
              while(true) {
                  if (_lockedModules.empty()) return;
                  if (timeOut.isDone()) break;
                  _wakeUp.wait(_mu, timeOut);  // Wait for activity.
              }
              unsigned msize(_lockedModules.size());
              lock.unlock();
              std::cout<<" WDSP:JESDbackground:waitForBusy() timed out, size="<<msize
                       <<std::endl;
          }
      };
  protected:
      ~ProgClockSubsystemTask() {}
  public:
      static bool isBusy()      { return WDspJesdBgRoot::get().isBusy(); }
      static void waitForBusy() { WDspJesdBgRoot::get().waitForBusy(); } // Waits for all WDPS's.
      static void waitForBusy(int slot) {  // Wait for a specific WDSP to complete all Kayak-Jesd background activity.
          Core::Resource rsrc("Slot"+std::to_string(slot));
          if (rsrc.any()) {
              Core::InstrumentModule *kayak(rsrc.getFirstResourceItem().getInstrument().findModule("Kayak"));
              if (kayak) IDriver::BackGroundMgr::get().waitForModBusy(kayak);
          }
      }

      ProgClockSubsystemTask(int slot, const Core::Resource &utpSync, const Clk_Subsystem_Info &info):
          _slotRsrcs(_buildWDspSlotRsrc(slot)), _utpSyncRsrcs(utpSync), _clockInfo(info), _slot(slot), _hasPrev(false),
          _kayakMod(_slotRsrcs.getFirstResourceItem().getInstrument().findModule("Kayak")), _status(WDSPSupport::Success), _kayakStatus(-1) { 
      }
      ProgClockSubsystemTask(int slot, const Core::Resource &utpSync, const Clk_Subsystem_Info &info, const Clk_Subsystem_Info &prev):
          _slotRsrcs(_buildWDspSlotRsrc(slot)), _utpSyncRsrcs(utpSync), _clockInfo(info), _prevClkInfo(prev), _slot(slot), _hasPrev(true), 
          _kayakMod(_slotRsrcs.getFirstResourceItem().getInstrument().findModule("Kayak")), _status(WDSPSupport::Success), _kayakStatus(-1) { 
      }
      void lockActiveModules(IDriver::BackGroundMgr &mgr, Cosmos::Mutex::Lock&, bool activate) {
          if (_kayakMod) { // Register this WDsp-Kayak module as active in the background.
              lockActiveModule(mgr, _kayakMod, activate);
              WDspJesdBgRoot::get().lockJesdModule(_kayakMod, activate);
          }
      }
      std::string getJobName() const { return "WDSP:ProgClkSubsystem:Slot"+std::to_string(_slot); }
      void taskCode();
      virtual bool hasException() const; // Can be called from any thread.  Cannot throw exception.
      virtual void checkForErrors(); // Called from UTLRF main runtimeThread since this throws UTL_ReportError
      void printJesdExtendedValidationError() const;
      void addRFDSPRecord(); //record DSP setup programmed by this task (RF DSP Recorder Tool)
  };

  //-------------------------------------------------------------------------------
  // WDSPSWG is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class WDSPDIGFactory : public UTL_DRIVER_MANAGER::PluginFactory<WDSPDIG_DRIVER> {
  public:
    WDSPDIGFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<WDSPDIG_DRIVER>(UTL_DRIVER_NAME_WDSP_DIG) {
      propMgr = getPropertyManager();
    }
    ~WDSPDIGFactory() {}
  };
  WDSPDIGFactory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.

  //-------------------------------------------------------------------------------
  // definitions of non property specific typedefs, constants and helpers
  //-------------------------------------------------------------------------------

  enum LicenseAttributes
  {
    NOT_WDSP_FAST_ATTEMPTED = 0,
    NO_WDSP_FAST_LICENSE,
    WDSP_FAST_LICENSE_OBTAINED
  };

  //-------------------------------------------------------------------------------
  // Never clear these maps
  typedef std::set<int> InstanceSet;
  typedef std::map<int, InstanceSet> SegIdChannelsMap; // <segId, set of instances>
  SegIdChannelsMap segIdChannelsMap;

  typedef std::map<int, Core::Resource> InstanceToResourceMap;  // <instance, Resource>
  InstanceToResourceMap instanceToResourceMap;

  typedef std::map<Core::Resource, int> ResourceToInstanceMap;  // <Resource, instance>
  ResourceToInstanceMap resourceToInstanceMap;

  //-------------------------------------------------------------------------------
  u_int64_t ComputeCaptureSize(bool isComplex, u_int64_t samples)
  {
    // DIG_CAPTURE_SZ must be mod 2(real) or mod 1 (complex) with a minimum of 128
    unsigned MOD_VAL(isComplex ? COMPLEX_SAMPLES_MODULUS : REAL_SAMPLES_MODULUS);
    u_int64_t val(MOD_VAL*(1+(samples-1)/MOD_VAL));
    return (val < MIN_SAMPLES) ? MIN_SAMPLES : val;
  }

  // -------------------------------------------------------------------------------
  // If running Diags then replace the UTL_ERR_CODE with UTL_ERR_GENERIC_WARNING (non-blocking generic)
  // for blocking error codes.
  // Do not want diags to stop waiting for a error response.  Let diags run without user intervention.
  // -------------------------------------------------------------------------------
  UTL_ERR_CODE ChangeErrorCodeForDiags(const UTL_ERR_CODE &currentErrCode)
  {
    UTL_ERR_CODE returnCode(currentErrCode);
    if  (UTL_DRIVER_MANAGER::IsUDSProgram()) {
      // look for blocking errors and return non-blocking
      // Cannot get here EUT. Verified by running DCV.
      if (currentErrCode == UTL_ERR_GENERIC_CRITICAL) {
        returnCode = UTL_ERR_GENERIC_WARNING;
      }
    }
    return returnCode;
  }

  // -------------------------------------------------------------------------------
  void CheckoutWdspFastLicenses(LicenseAttributes &licenseWDSPFAST)
  {
    // The License class will check if this coming from running diags or from a tester simulator
    // and return that all licenses are available if that is the case.

    using namespace WDSP_DIG::DFABUS::DFA; // For DFA register access

    // resources for all WDSP pins
    Core::Resource wdspdRsrcs("WDSPDIG");

    // Setup the DFA transfer rate for each WDSP segment
    // - Diags get the full transfer rate
    // - non-Diags and non-SoftwareUnitTest (SoftwareUnitTest are SUT and EUT) transfer rate is based on the availablility of the WDSPFAST license
    static const std::string fastKey("WDSPFAST");
    uint32_t dfa_csr_rex(DFA_CSR_REX_WE); // full transfer rate
    stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
    if ( !UTLRuntimeSupport::TestAndCheckoutLicense(fastKey, 1) ) {
      licenseWDSPFAST = NO_WDSP_FAST_LICENSE;
      dfa_csr_rex |= (31 << DFA_CSR_REX_OFFSET);  // this setting approximates the DIGHB transfer rate
    }
    else {
      licenseWDSPFAST = WDSP_FAST_LICENSE_OBTAINED;
    }
#ifdef WDSP_DEBUG_LICENSE
    std::cout << "CheckoutWdspFastLicenses: licenseWDSPFAST:" << licenseWDSPFAST << " dfa_csr_rex = 0x" << std::hex << dfa_csr_rex << std::dec << std::endl;
#endif

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Update the DFA_CSR_REX value for each WDSP segment
    for ( Core::SegmentRsrcIter i_seg(wdspdRsrcs); !i_seg.atEnd(); ++i_seg ) {
#ifdef WDSP_DEBUG_LICENSE
      int const slot(i_seg.getSlotId());
      int const seg((WDSPConfigSupport::getDspRelChannelId(i_seg->getFirstResourceItem()) < 3) ? 1 : 2);
      Core::Resource rsrc("Slot"+std::to_string(slot)+"_WDSP_DIGSeg"+std::to_string(seg));
      std::cout << "CheckoutWdspFastLicenses: update DFA_CSR_REX for Slot " << slot << " Seg " << seg
                << ", SegmentRsrcIter: " << *i_seg << ", Rsrc: " << rsrc << std::endl;
#endif
      reg.setResource(*i_seg);
      reg.write(DFA_CSR, dfa_csr_rex);
#ifdef WDSP_DEBUG_LICENSE
      std::cout << "DFA_CSR = 0x" << std::hex << reg.read(DFA_CSR) << std::dec << std::endl;
#endif
    }
  }

  //-------------------------------------------------------------------------------
  // The firmware loads the samples on mod 32/16 (real/complex) boundaries for UTPs and loops > 1
  // so the DMA reads need to be on a mod 32/16 boundary for each loop.
  // The captureSize is not necessarily mod 32/16 so we need to get a mod padded value.
  u_int64_t GetModPaddedValue(bool ddc, u_int64_t captureSize)
  {
    u_int64_t ret(captureSize);
    if(ddc) {
      if(captureSize & 0x0f)
        ret = (captureSize & ~0x0f) + 0x10; // complex mod 16
    }
    else {
      if(captureSize & 0x1f)
        ret = (captureSize & ~0x1f) + 0x20; // real mod 32
    }
    return ret;
  }

    //---------------------------------------------------------------------
    namespace SailBoatDMA {
      // union for exchanging doubles and pairs of uint32_t
      union U_duu {
        U_duu() : d(0.0) {}
        double d;
        uint32_t u[2]; // 2 = sizeof(double)/sizeof(uint32_t)
      };

      // For managing Sailboat FPGA FS "Performing a UTP-Averaged Read-Back"
      enum StepEnum
      {
        STEP_0 = 0,
        STEP_1 = 1 << 0,
        STEP_2 = 1 << 1,
        STEP_3 = 1 << 2,
        STEP_4 = 1 << 3
      };

      unsigned long Floor(unsigned long n, unsigned long m)
      {
        return ((n / m) * m);
      }

      unsigned long Ceiling(unsigned long n, unsigned long m) 
      {
        return (((n + m - 1) / m) * m);
      }

      // LoopLength pads out to a 512bit memory boundary
      unsigned long LoopLength(unsigned long SampMod, unsigned long captureSize, unsigned long utpAverages) 
      { 
        return Ceiling(captureSize, SampMod) * utpAverages;
      }

      // Get Start Address for STEP_1
      unsigned long GetSA1(unsigned long offset, unsigned long captureSize, unsigned long loopLength)
      {
        return (((offset / captureSize) * loopLength) + Floor(offset % captureSize, 32));
      }

      // Get Start Address for STEP_2
      unsigned long GetSA2(unsigned long offset, unsigned long captureSize, unsigned long loopLength)
      {
        return (GetSA1(offset, captureSize, loopLength) + 32);
      }

      // Get Start Address for STEP_3
      unsigned long GetSA3(unsigned long offset, unsigned long captureSize, unsigned long loopLength)
      {
        return (((offset / captureSize) * loopLength) + ((offset % captureSize) ? loopLength : 0));
      }

      // Get Start Address for STEP_4
      unsigned long GetSA4(unsigned long offset, unsigned long samples, unsigned long captureSize, unsigned long loopLength)
      {
        return (((offset + samples)/ captureSize) * loopLength +  ((offset + samples)% captureSize)) & 0xffffffe0;
      }

      // Abort Readback for firmware errors
      bool abortReadback(Core::HWContext& hwc, const Core::Resource &rsrc, std::ostringstream &debugStr) {
        Core::Register &reg(hwc.getRegister());
        using namespace WDSP_DIG::DFABUS::DFA; // For DFA register access
        unsigned int dfaDmaCsr(reg.read(DFA_DMA_CSR));

        // Create a debug string before aborting
        debugStr << std::hex
                 << " SAIL_STATUS 0x" << reg.read(SAIL_STATUS)
                 << " DIG_STATUS 0x" << reg.read(DIG_STATUS)
                 << " DIG_UTP_CSR 0x" << reg.read(DIG_UTP_CSR)
                 << " DIG_UTP_START_ADR 0x" << reg.read(DIG_UTP_START_ADR)
                 << " DIG_UTP_RDREQ_CNT 0x" << reg.read(DIG_UTP_RDREQ_CNT)
                 << " DIG_UTP_DBG 0x" << reg.read(DIG_UTP_DBG)
                 << " DIG_UTP_DBG2 0x" << reg.read(DIG_UTP_DBG2)
                 << " DFA_DMA_CSR 0x" << dfaDmaCsr
                 << std::dec;

        if ( dfaDmaCsr & DFA_DMA_CSR_BSY )
          reg.write(DFA_CSR, DFA_CSR_DRST);  // this will also kill DFA DMA activity

        // The UTP-averaging process can be aborted by writing a logic 1 to the DIG_UTP_CSR register UTP_READ_STOP bit.
        reg.write(SEG1::SAIL::DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_STOP);

        // When this is done, the DIG_UTP_CSR register UTP_READ_BUSY bit should be polled
        // until it deasserts low indicating that the UTP-averaging process has stopped
        // and the UTP-averaging engine has returned to the IDLE state.
        //
        Phoenix::CpiStatusPooler utpReadBusyStatusPooler(hwc, "UTP_READ_BUSY");
        utpReadBusyStatusPooler.append(reg, 100e3);
        Core::Resource const &utpReadBusyRsrc(utpReadBusyStatusPooler.waitAndCheckTimeout(rsrc));
        return utpReadBusyRsrc.any();  // The abort failed if any resource timed out
      }

      void waitForUTPtoIdle(Core::HWContext &hwc, const Core::Resource &rsrc, std::ostream &stepMsg, const std::string &stepId) {
        Phoenix::CpiStatusPooler utpReadBusyStatusPooler(hwc, "UTP_READ_BUSY");
        Core::Register &reg(hwc.getRegister());
        utpReadBusyStatusPooler.append(reg, 100e3);
        Core::Resource const &utpReadBusyRsrc(utpReadBusyStatusPooler.waitAndCheckTimeout(rsrc));
        if (utpReadBusyRsrc.any()) {
          #ifdef WDSP_DEBUG_CAPT
          stepMsg << std::endl;
          hwc.getCOut() << stepMsg.str() << std::endl;
          #endif

          std::ostringstream debugStr;
          bool abortFailed = abortReadback(hwc, rsrc, debugStr);
          std::ostringstream stm;
          stm << "UTP_READ_BUSY timed out waiting for IDLE for "<<stepId<<"."
              << std::endl
              << "Debug before abort: " << debugStr.str()
              << std::endl
              << "Read back was "
              << (abortFailed ? "Unsuccessfully" : "Successfully")
              << " aborted";
          COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DmaRead error:", stm.str());
        }
      }
    
      void doUTPdmaRead(Core::HWContext &hwc, Cosmos::ArrayOfInt &dmaBuff, const Core::Resource &rsrc, 
                        unsigned startAddr, unsigned numUtpSamples, unsigned utpCsr, 
                        std::ostream &stepMsg, const std::string &stepId) {

        enum { DmaRetryLimit = 3 };
        Core::Register &reg(hwc.getRegister());
        for(int tryCount(DmaRetryLimit); tryCount > 0; ) {
            reg.write(SEG1::SAIL::DIG_UTP_START_ADR, DIG_UTP_START_ADR_VAL_WE | startAddr);
            reg.write(SEG1::SAIL::DIG_UTP_SAMPLES, numUtpSamples);
            // Start the UTP-averaging read-back process for this step
            // Actual averaging occurs during reg.dmaRead()
            reg.write(SEG1::SAIL::DIG_UTP_CSR, utpCsr);

            try { 
                reg.dmaRead(SEG1::SAIL::DIG_UTP_DATA, dmaBuff);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    // Cannot get here with EUT. Can only get here if HW issue.
                    std::ostringstream debugStr;
                    bool abortFailed = SailBoatDMA::abortReadback(hwc, rsrc, debugStr);
                    std::ostringstream stm;
                    stm << "retried "<<std::to_string(DmaRetryLimit)<<" times. "
                        << " Debug before abort: " << debugStr.str()
                        << std::endl
                        << "Read back was "
                        << (abortFailed ? "Unsuccessfully" : "Successfully")
                        << " aborted";
                    COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DmaRead Interrupt exceeded retry count.", stm.str());
                }
            }
            catch (std::exception& ex) {
                #ifdef WDSP_DEBUG_CAPT
                stepMsg << std::endl;
                hwc.getCOut() << stepMsg.str() << std::endl;
                #endif

                std::ostringstream debugStr;
                bool abortFailed = abortReadback(hwc, rsrc, debugStr);
                std::ostringstream stm;
                stm << "dmaRead for " << numUtpSamples << " samples failed in "<<stepId<<": " << ex.what()
                    << std::endl
                    << "Debug before abort: " << debugStr.str()
                    << std::endl
                    << "Read back was "
                    << (abortFailed ? "Unsuccessfully" : "Successfully")
                    << " aborted";
                COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DmaRead error:", stm.str());
            }
            reg.write(SEG1::SAIL::DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_STOP); // Abort UTP-averaging process

            if (tryCount > 0) // If interupt retry needed, wait for the UTP engine to idle before we retry.
                waitForUTPtoIdle(hwc, rsrc, stepMsg, stepId); 
        }
      }
    }
  //-------------------------------------------------------------------------------
  class ThreadableReader
  {
  public:

    struct PinInfo
    {
      const utl_PinSRec *pin;
      double            *utlDRef;     // Reference to the Utl structured variable data.
      unsigned long      arrSize;     // Raw size of the array.
      unsigned long      readSize;    // samples to read
      unsigned long      offset;      // offset to first sample to read
      bool               ddc;         // false = real, true = complex
      unsigned           utpAverages; // number of UTPs to capture
      unsigned           loops;       // number of loops
      unsigned long      captureSize; // number of samples to capture (per UTP)
      double             factor;      // LSB/averages
      double             fillVal;     // Used to fill utlDRef if arrSize > readSize

      void Display(std::ostream &ostr = std::cout) const {
        ostr << "PinInfo::Display()"
                  << " pin " << pin->GetPinName()
                  << " arrSize " << arrSize
                  << " readSize " << readSize
                  << " offset " << offset
                  << " ddc " << ddc
                  << " utpAverages " << utpAverages
                  << " captureSize " << captureSize
                  << " loops " << loops
                  << " factor " << factor
                  << " fillVal " << fillVal
                  <<std::endl;
      }
    };

    ThreadableReader(const char* wName);
    ~ThreadableReader() {}

    void addPin(const PinInfo& pinInfo);
    void waitForDoneSimMode(double readBackTimeout); // Read DIG_MEMDAT
    void waitForDoneHwMode(double readBackTimeout);  // Read DIG_UTP_DATA,

  private:

    // Disallow copies of any kind.
    ThreadableReader(const ThreadableReader&);
    ThreadableReader&operator = (const ThreadableReader&);

    // SegmentReader for each segment, contains pin list for each segment.
    // This object will do pin capture and processing in a separate thread.
    // This is a managed object.
    class SegmentReader : public Cosmos::FutureData
    {
      const ThreadableReader& _parent;
      std::vector<PinInfo> _pins;
      const utl_PinSRec* _curPin;
      const utl_PinSRec* _timeoutPin;

      // Only deleteable by base-class destroy method.
      virtual ~SegmentReader() {}

    public:

      SegmentReader(const ThreadableReader& p) : _parent(p), _curPin(0), _timeoutPin(0) {}

      void addPin(const PinInfo& pinInfo);
      bool clearStartedHW();
      void logErrors(double readBackTimeout);
      // Pin loop from main thread. Must manually setDone state.
      void serialPinLoopSimMode(Cosmos::ArrayOfInt &rawData);
      void serialPinLoopHwMode (Cosmos::ArrayOfInt &rawData);

      // Disallow copies of any kind.
      SegmentReader(const SegmentReader&) = delete;
      SegmentReader& operator= (const SegmentReader&) = delete;

    private:

      // Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
      void doPinCaptureSimMode(const PinInfo& pinInfo, Cosmos::ArrayOfInt &rawData);
      void doPinCaptureHwMode (const PinInfo& pinInfo, Cosmos::ArrayOfInt &rawData);

      // Method called by FutureData when assigned an active thread.
      void UserCode(); // pure virtual in base class
    };

    typedef Cosmos::ManagedObjectMap<int, SegmentReader> ThreadTable;
    ThreadTable _threadsSimMode;
    ThreadTable _threadsHwMode;

    // Waveform references used to fill in exception messages where needed.
    const char* _waveName;
  };

  //-------------------------------------------------------------------------------
  ThreadableReader::ThreadableReader(const char* wName)
    : _waveName(wName)
  {}

  //-------------------------------------------------------------------------------
  void ThreadableReader::addPin(const PinInfo& pinInfo)
  {
    // thread per segment
    int const segId(pinInfo.pin->GetTesterBusResourceItem().getRegisterBus().getUid());

    SegmentReader *sRdrHwMode(_threadsHwMode[segId]);
    if (!sRdrHwMode)
      _threadsHwMode.insert(segId, sRdrHwMode = new SegmentReader(*this));
    sRdrHwMode->addPin(pinInfo);

    if(isSimMode) {
      SegmentReader *sRdrSimMode(_threadsSimMode[segId]);
      if (!sRdrSimMode)
        _threadsSimMode.insert(segId, sRdrSimMode = new SegmentReader(*this));
      sRdrSimMode->addPin(pinInfo);
    }
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::waitForDoneSimMode(double readBackTimeout)
  {
    #ifdef WDSP_DEBUG_TIME
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Cosmos::CpuTickTime startTime;
    #endif

    // If only 1 threadable entry, use serial mode.
    bool forceSerial = false;
    forceSerial |= (_threadsSimMode.size() < 2);

    if (forceSerial) {
      // TODO Add timeout for this clause?
      Cosmos::ArrayOfInt rawData; // Only create array once for all board/pins
      for (ThreadTable::const_iterator itr(_threadsSimMode.begin()), etr(_threadsSimMode.end()); itr != etr; ++itr)
        itr->second->serialPinLoopSimMode(rawData);
    }
    else {
      // For threading, assure we have a thread for each item.
      Cosmos::FutureData::ThreadPool::Reserve(_threadsSimMode.size());

      // For each threadable item trigger execution.
      for (ThreadTable::const_iterator itr(_threadsSimMode.begin()), etr(_threadsSimMode.end()); itr != etr; ++itr)
        itr->second->triggerExecution();

      Cosmos::MicroSecDelay timeOut(readBackTimeout*1e6);
      for (ThreadTable::const_iterator itr(_threadsSimMode.begin()), etr(_threadsSimMode.end()); itr != etr; ++itr)
        itr->second->waitForDone(timeOut);
    }

    // Check for errors
    bool hadErr(false);
    for (ThreadTable::const_iterator itr(_threadsSimMode.begin()), etr(_threadsSimMode.end()); itr != etr; ++itr)
      hadErr |= itr->second->clearStartedHW();

    // Log errors ** First error may issue exception.
    if (hadErr) {
      // Cannot get here with EUT. Verified by stepping in with debugger.
      for (ThreadTable::const_iterator itr(_threadsSimMode.begin()), etr(_threadsSimMode.end()); itr != etr; ++itr)
        itr->second->logErrors(readBackTimeout);
    }

    #ifdef WDSP_DEBUG_TIME
    double elapsedTime = Cosmos::CpuTickTime().time(startTime);
    hwc.getCOut() << "ThreadableReader::waitForDone()"
                  << " Num threads " << _threadsSimMode.size()
                  << " forceSerial " << forceSerial
                  << " ExecTime (sec) " << Cosmos::SecondsValue(elapsedTime) << std::endl;
    #endif
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::addPin(const PinInfo& pinInfo)
  {
    _pins.push_back(pinInfo);
  }

  //-------------------------------------------------------------------------------
  bool ThreadableReader::SegmentReader::clearStartedHW()
  {
    bool hadErr(false);
    if (!isDone()) {
      // Cannot get here with EUT. Verified by stepping in with debugger.
      _timeoutPin = _curPin; // For timeout, last pin info is fine.
      kill(); // Timeout, kill thread to trigger shutdown.
      hadErr = true;
    }
    return hadErr | hasException();
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::doPinCaptureSimMode(const PinInfo& pinInfo, Cosmos::ArrayOfInt &rawData)
  {
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    _curPin = pinInfo.pin;
    double* dataPtr = pinInfo.utlDRef;

    // register object
    Core::Register& reg(hwc.getRegister());
    reg.setResource( (*_curPin).GetTesterBusResourceItem());

    // Adjust the factors to perform manual averaging
    double convertFactor(pinInfo.factor*pinInfo.utpAverages);
    double avgFactor(1.0/pinInfo.utpAverages);

    // No need to specify channel
    // No need to specify read port
    // No need to start the UTP-averaging read-back process

    // Put variables that were doubled for complex in terms of user samples
    unsigned long ddcFactor(pinInfo.ddc ? 2 : 1);
    unsigned long readSize(pinInfo.readSize/ddcFactor);
    unsigned long offset  (pinInfo.offset  /ddcFactor);
    unsigned long arrSize (pinInfo.arrSize /ddcFactor);

    // MEMDAT_P Adjustments
    unsigned long memDatSizeAdjust(pinInfo.ddc ? 1 : 2);
    unsigned long memDatAvgInc(GetModPaddedValue(pinInfo.ddc, pinInfo.captureSize)/memDatSizeAdjust);

    // LoopLength pads out to a 512bit memory boundary
    unsigned long loopLength = SailBoatDMA::LoopLength((pinInfo.ddc ? 16 : 32), pinInfo.captureSize, pinInfo.utpAverages);

    // Keep track of the samples read by each step
    unsigned long sampleReadCount(0);

    // Conduct up to 4 steps to read the UTP-averaged data,
    unsigned long steps(SailBoatDMA::STEP_0);

    if ((offset % pinInfo.captureSize) == 0)
      steps |= SailBoatDMA::STEP_3; // No need to conduct a preliminary partial DMA
    else
      steps |= SailBoatDMA::STEP_1; // Do need to conduct a preliminary partial DMA

    if(steps & SailBoatDMA::STEP_1)
    {
      // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
      unsigned long sa1 = SailBoatDMA::GetSA1(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = 32;
      unsigned long samplesToRead = digUtpSamples - ((offset % pinInfo.captureSize) % 32);
      samplesToRead = (readSize < samplesToRead) ? readSize : samplesToRead;

      // No need to start the UTP-averaging read-back process in sim

      // Temporary container for the DMA reads per average
      unsigned long dmaReadSize(digUtpSamples/memDatSizeAdjust);
      rawData.resize(dmaReadSize);

      // Compute the indices to transfer the samples after the offset into the user's data structure
      // Get pairs of ints for each double averaged value
      unsigned long begIdx((offset%pinInfo.captureSize) % 32);
      unsigned long endIdx(begIdx + samplesToRead);
      begIdx *= ddcFactor;
      endIdx *= ddcFactor;

      // Average the data manually
      for(unsigned long avgNum(0); avgNum<pinInfo.utpAverages; ++avgNum) 
      {
        // Read raw data for this average
        unsigned long saAvg = sa1 + avgNum*memDatAvgInc;

        reg.write(SEG1::SAIL::DIG_MEMDAT_P, saAvg);
        reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rawData);

        // Accumulate the data into caller's utlDRef
        double* dataPtrTemp = dataPtr;

        if(avgNum == 0)
        {
          // First average use = to initialize the returned values
          for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
          {
            if((idx & 1) == 0) 
              *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
            else 
              *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
          }
        }
        else 
        {
          // Subsequent averages use += to sum the returned values
          for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
          {
            if((idx & 1) == 0) 
              *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
            else 
              *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
          }
        }
      }

      // Average the results and advance dataPtr
      for(unsigned long idx(begIdx); idx < endIdx; ++idx)
        *dataPtr++ *= avgFactor;

      // No need to poll the DIG_UTP_CSR register UTP_READ_BUSY bit in sim

      // Keep track of the samples read so far
      sampleReadCount = samplesToRead;
      if(sampleReadCount < readSize)
        steps |= SailBoatDMA::STEP_2; // Need to read more samples
    }

    if(steps & SailBoatDMA::STEP_2)
    {
      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = pinInfo.captureSize - (offset%pinInfo.captureSize) - sampleReadCount;
      unsigned long remainingSamples = readSize - sampleReadCount;
      digUtpSamples = (remainingSamples < digUtpSamples ? remainingSamples : digUtpSamples);

      // If REAL and digUtpSamples % 2 != 0 then only read a mod 2 number in step 2 and the remaining ones in step 4
      if((!pinInfo.ddc) && ((digUtpSamples % 2) != 0) && (remainingSamples <= digUtpSamples)) 
      {
        steps |= SailBoatDMA::STEP_4;
        digUtpSamples &= 0xffffffe0;
      }

      if(digUtpSamples > 0)
      {
        // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
        unsigned long sa2 = SailBoatDMA::GetSA2(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

        // No need to start the UTP-averaging read-back process in sim

        // Temporary container for the DMA reads per average
        unsigned long dmaReadSize(digUtpSamples/memDatSizeAdjust);
        rawData.resize(dmaReadSize);

        // Compute the indices to transfer the samples after the offset into the user's data structure
        // Get pairs of ints for each double averaged value
        unsigned long begIdx(0);
        unsigned long endIdx(digUtpSamples);
        begIdx *= ddcFactor;
        endIdx *= ddcFactor;
        
        // Average the data manually
        for(unsigned long avgNum(0); avgNum<pinInfo.utpAverages; ++avgNum) 
        {
          // Read raw data for this average
          reg.write(SEG1::SAIL::DIG_MEMDAT_P, sa2 + avgNum*memDatAvgInc);
          reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rawData);

          // Accumulate the data into caller's utlDRef
          double* dataPtrTemp = dataPtr;

          if(avgNum == 0)
          {
            // First average use = to initialize the returned values
            for(unsigned long idx(begIdx); idx < endIdx; ++idx)
            {
              if((idx & 1) == 0) 
                *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
              else 
                *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
            }
          }
          else 
          {
            // Subsequent averages use += to sum the returned values
            for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
            {
              if((idx & 1) == 0) 
                *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
              else 
                *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
            }
          }
        }
      
        // Average the results and advance dataPtr
        for(unsigned long idx(begIdx); idx < endIdx; ++idx)
          *dataPtr++ *= avgFactor;

        // No need to poll the DIG_UTP_CSR register UTP_READ_BUSY bit in sim

        // Keep track of the samples read so far
        sampleReadCount += digUtpSamples;

        if((sampleReadCount < readSize) && ((steps & SailBoatDMA::STEP_4) == false))
          steps |= SailBoatDMA::STEP_3; // Need to read more samples
      }
    }

    if(steps & SailBoatDMA::STEP_3)
    {
      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = readSize - sampleReadCount;

      // If REAL and digUtpSamples % 2 != 0 then subtract the last mod 32 aligned samples in the last loop which will be read in step 4
      if(!pinInfo.ddc && (digUtpSamples % 2) != 0) 
      {
        steps |= SailBoatDMA::STEP_4;
        digUtpSamples -= ((digUtpSamples % pinInfo.captureSize)  & 0x1f);
      }

      if(digUtpSamples > 0)
      {
        // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
        unsigned long sa3 = SailBoatDMA::GetSA3(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

        // No need to start the UTP-averaging read-back process in sim

        // Temporary container for the DMA reads per average
        unsigned long dmaReadSize(digUtpSamples/memDatSizeAdjust);
        rawData.resize(dmaReadSize);

        // Average the data manually across loops
        unsigned long loopInc(0);
        unsigned long remainingSamplesToRead(digUtpSamples);
        while(remainingSamplesToRead > 0) 
        {
          unsigned long samplesToRead(std::min(pinInfo.captureSize, remainingSamplesToRead));
      
          // Compute the indices to transfer the samples after the offset into the user's data structure
          // Get pairs of ints for each double averaged value
          unsigned long begIdx(0);
          unsigned long endIdx(samplesToRead);
          begIdx *= ddcFactor;
          endIdx *= ddcFactor;

          unsigned long saLoop = sa3 + loopInc;
          loopInc += (loopLength/memDatSizeAdjust); // adjust for next loop

          // Average the samples for this loop
          for(unsigned long avgNum(0); avgNum<pinInfo.utpAverages; ++avgNum) 
          {
            // Read raw data for this average
            unsigned long saAvg = saLoop + avgNum*memDatAvgInc;
            reg.write(SEG1::SAIL::DIG_MEMDAT_P, saAvg);
            reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rawData);

            // Accumulate the data into caller's utlDRef
            double* dataPtrTemp = dataPtr;

            if(avgNum == 0)
            {
              // First average use = to initialize the returned values
              for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
              {
                if((idx & 1) == 0) 
                  *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
                else 
                  *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
              }
            }
            else 
            {
              // Subsequent averages use += to sum the returned values
              for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
              {
                if((idx & 1) == 0) 
                  *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
                else 
                  *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
              }
            }
          }
          
          // Average the results and advance dataPtr
          for(unsigned long idx(begIdx); idx < endIdx; ++idx)
            *dataPtr++ *= avgFactor;

          // No need to poll the DIG_UTP_CSR register UTP_READ_BUSY bit in sim

          // Keep track of the samples read so far
          sampleReadCount += samplesToRead;
          remainingSamplesToRead = ((remainingSamplesToRead >= samplesToRead) ? (remainingSamplesToRead - samplesToRead) : 0);
        }
      }
    }

    if(steps & SailBoatDMA::STEP_4) 
    {
      // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
      unsigned long sa = SailBoatDMA::GetSA4(offset, readSize, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = 32;
      unsigned long remainingSamples = readSize - sampleReadCount;

      // No need to start the UTP-averaging read-back process in sim

      // Temporary container for the DMA reads per average
      unsigned long dmaReadSize(digUtpSamples/memDatSizeAdjust);
      rawData.resize(dmaReadSize);

      // Compute the indices to transfer the samples into the user's data structure
      // Get pairs of ints for each double averaged value
      unsigned long begIdx(0);
      unsigned long endIdx(remainingSamples);
      begIdx *= ddcFactor;
      endIdx *= ddcFactor;

      for(unsigned long avgNum(0); avgNum<pinInfo.utpAverages; ++avgNum) 
      {
        // Read raw data for this average
        reg.write(SEG1::SAIL::DIG_MEMDAT_P, sa + avgNum*memDatAvgInc);
        reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rawData);

        // Accumulate the data into caller's utlDRef
        double* dataPtrTemp = dataPtr;

        if(avgNum == 0)
        {
          // First average use = to initialize the returned values
          for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
          {
            if((idx & 1) == 0) 
              *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
            else 
              *dataPtrTemp++ = static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
          }
        }
        else 
        {
          // Subsequent averages use += to sum the returned values
          for(unsigned long idx(begIdx); idx < endIdx; ++idx) 
          {
            if((idx & 1) == 0) 
              *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0x0000FFFF) >>  0) * convertFactor);
            else 
              *dataPtrTemp++ += static_cast<double>(static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16) * convertFactor);
          }
        }
      }

      // Average the results and advance dataPtr
      // Keep track of the samples read so far
      for(unsigned long idx(begIdx); idx < endIdx; ++idx) {
        *dataPtr++ *= avgFactor;
        ++sampleReadCount;
      }

      // No need to poll the DIG_UTP_CSR register UTP_READ_BUSY bit in sim
    }

    // Fill any extra memory in return value with the invalid measure value
    for (unsigned long long idx(sampleReadCount); idx < arrSize; ++idx) 
    {
      *dataPtr++ = pinInfo.fillVal;
    }
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::logErrors(double readBackTimeout)
  {
    // Cannot get here with EUT. Verified by stepping in with debugger.
    if (hasException()) { // Exceptions take precidence for errors.
      if (!_curPin)
        _curPin = _pins[0].pin; // Default to first pin if not set.
      if (getBaseException() != 0)
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), getBaseException()->what(),
                        *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
      else if (!getStdExceptionString().empty())
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), getStdExceptionString().c_str(),
                        *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
      else
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "Requested read of waveform data encountered an unknown exception",
                        *_curPin, "Waveform Name", StringS(_parent._waveName), __FILE__, __LINE__);
    }
    else if (_timeoutPin) {
      std::ostringstream msg;
      msg << "Call to SegmentReader timed-out."
          << " pin " << _curPin->GetPinName()
          << " Waveform Name " << _parent._waveName
          << " readBackTimeout " << readBackTimeout;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
    }
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::serialPinLoopSimMode(Cosmos::ArrayOfInt &rawData)
  {
    for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) {
      doPinCaptureSimMode(_pins[pdx], rawData);
    }
    setDone();
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::UserCode()
  {
    if ( isSimMode || forceReadFromMemdat ) {
      Cosmos::ArrayOfInt rawData; // Only create array once per thread
      for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) {
        doPinCaptureSimMode(_pins[pdx], rawData);
      }
    }
    else {
      Cosmos::ArrayOfInt rawData; // Only create array once per thread
      for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) {
        doPinCaptureHwMode(_pins[pdx], rawData);
      }
    }
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::waitForDoneHwMode(double readBackTimeout)
  {
    #ifdef WDSP_DEBUG_TIME
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Cosmos::CpuTickTime startTime;
    #endif

    // If only 1 threadable entry, use serial mode.
    bool forceSerial = false;
    forceSerial |= (_threadsHwMode.size() < 2);

    if (forceSerial) {
      // TODO Add timeout for this clause?
      Cosmos::ArrayOfInt rawData; // Only create array once for all board/pins
      for (ThreadTable::const_iterator itr(_threadsHwMode.begin()), etr(_threadsHwMode.end()); itr != etr; ++itr)
        itr->second->serialPinLoopHwMode(rawData);
    }
    else {
      // For threading, assure we have a thread for each item.
      Cosmos::FutureData::ThreadPool::Reserve(_threadsHwMode.size());

      // For each threadable item trigger execution.
      for (ThreadTable::const_iterator itr(_threadsHwMode.begin()), etr(_threadsHwMode.end()); itr != etr; ++itr)
        itr->second->triggerExecution();

      Cosmos::MicroSecDelay timeOut(readBackTimeout*1e6);
      for (ThreadTable::const_iterator itr(_threadsHwMode.begin()), etr(_threadsHwMode.end()); itr != etr; ++itr)
        itr->second->waitForDone(timeOut);
    }

    // Check for errors
    bool hadErr(false);
    for (ThreadTable::const_iterator itr(_threadsHwMode.begin()), etr(_threadsHwMode.end()); itr != etr; ++itr)
      hadErr |= itr->second->clearStartedHW();

    // Log errors ** First error may issue exception.
    if (hadErr)
      // Cannot get here with EUT. Verified by stepping in with debugger.
      for (ThreadTable::const_iterator itr(_threadsHwMode.begin()), etr(_threadsHwMode.end()); itr != etr; ++itr)
        itr->second->logErrors(readBackTimeout);

    #ifdef WDSP_DEBUG_TIME
    double elapsedTime = Cosmos::CpuTickTime().time(startTime);
    hwc.getCOut() << "ThreadableReader::waitForDone()"
                  << " Num threads " << _threadsHwMode.size()
                  << " forceSerial " << forceSerial
                  << " ExecTime (sec) " << Cosmos::SecondsValue(elapsedTime) << std::endl;
    #endif
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::doPinCaptureHwMode(const PinInfo& pinInfo, Cosmos::ArrayOfInt &rawDataNotUsed)
  {
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    _curPin = pinInfo.pin;
    double* dataPtr = pinInfo.utlDRef;

    // register object
    Core::Register& reg(hwc.getRegister());
    Core::Resource curPinRsrc((*_curPin).GetTesterBusResourceItem());
    std::string dfaRsrcStr, dfaRegbusStr;
    WDSPConfigSupport::getDfaRsrcStrFromRelId(curPinRsrc.getFirstResourceItem().getInstrRelativeId(), curPinRsrc.getFirstResourceItem().getSlotId(), dfaRsrcStr, dfaRegbusStr);
    Core::Resource dfaRsrc(dfaRsrcStr);
    reg.setResource(dfaRsrc);

    // Specify the ADC voltage LSB divided by DIG_NUM_AVG_REQ.VAL
    // as a 64-bit floating point value in registers DIG_UTP_MULT_FAC0 and DIG_UTP_MULT_FAC1.
    //
    // This factor is applied to each UTP-averaged sample as it is read back from the UTP Averaging Engine
    // using the DIG_UTP_DATA hydrant or data fast access interface.
    //
    // IMPORTANT NOTE: The factor must be a positive value less than 1.
    // Firmware does not check that these constraints are applied to the value written to the register.
    //
    // DIG_UTP_MULT_FAC0
    //   This register contains bits 31:0 of the 53-bit floating point significand.
    //
    // DIG_UTP_MULT_FAC1
    //   This registers bits map to the floating point value as follows:
    //   Bit 31    ... sign bit (must be 0)
    //   Bit 30:20 ... 11-bit exponent
    //   Bits 19:0 ... bits 51:32 of the 53-bit significand (bit 52, the 53rd bit, is hidden and assumed to be a 1)
    //
    SailBoatDMA::U_duu u_duu; // union to exchange double with 2 uint32_t
    u_duu.d = pinInfo.factor;
    const unsigned long UTP_MULT_FAC0(u_duu.u[0]);
    const unsigned long UTP_MULT_FAC1(u_duu.u[1]);
    reg.write(SEG1::SAIL::DIG_UTP_MULT_FAC0, UTP_MULT_FAC0);
    reg.write(SEG1::SAIL::DIG_UTP_MULT_FAC1, UTP_MULT_FAC1);

    // Specify the Channel using the DIG_UTP_CSR register UTP_READ_CH bit.
    unsigned long channel = _curPin->GetBoardChannel(); // BoardChannel is 1 based
    unsigned long utpCsr(0);
    utpCsr |= (DIG_UTP_CSR_UTP_READ_CH_WE | ((channel-1) & DIG_UTP_CSR_UTP_READ_CH) << DIG_UTP_CSR_UTP_READ_CH_OFFSET);

    // Specify that the read-back is using the Data Fast Access port (PCIe gen 3 link)
    // using the DIG_UTP_CSR register UTP_READ_PORT bit.
    unsigned long UTP_READ_PORT(0); // 0: Data Fast Access port. 1: Obsolete Segbus port.
    utpCsr |= (DIG_UTP_CSR_UTP_READ_PORT_WE | (UTP_READ_PORT << DIG_UTP_CSR_UTP_READ_PORT_OFFSET));

    // Put variables that were doubled for complex in terms of user samples
    unsigned long ddcFactor(pinInfo.ddc ? 2 : 1);
    unsigned long readSize(pinInfo.readSize/ddcFactor);
    unsigned long offset  (pinInfo.offset  /ddcFactor);
    unsigned long arrSize (pinInfo.arrSize /ddcFactor);

    // MEMDAT_P Adjustments
    unsigned long memDatSizeAdjust(pinInfo.ddc ? 1 : 2);

    // LoopLength pads out to a 512bit memory boundary
    unsigned long loopLength = SailBoatDMA::LoopLength((pinInfo.ddc ? 16 : 32), pinInfo.captureSize, pinInfo.utpAverages);

    // To start the UTP-averaging read-back process write a logic 1 to the DIG_UTP_CSR register UTP_READ_START bit.
    utpCsr |= DIG_UTP_CSR_UTP_READ_START;

    // Keep track of the samples read by each step
    unsigned long sampleReadCount(0);

    // Conduct up to 4 steps to read the UTP-averaged data,
    unsigned long steps(SailBoatDMA::STEP_0);
    // WDSP data capture is compose of Loop sections and UTP sample sections.
    //  Loop sections are user-based.  UTP samples sections are transparent to the user.
    //  From a capture memory standpoint the WDSP FPGA engine handles the UTP sample sections.
    //   In raw memory format the data is stored as:
    //  Loop1 = mem[x]  Loop1 - samples * numUTPs
    //  Loop2 = mem[x+samples * numUTPs]
    //     ...  
    //  LoopN = mem[x+(LoopN-1)*samples*numUTPs]
    //-----------------------------------
    // When reading back whole memory, only 1 DMA transaction is needed == Step3 below.
    // However to support Offset and partial data readback, a 4-step sequence is needed.
    enum { DMA_SAMPLE_ALIGN_MOD32 = 32 }; // All Dma's / Captures start on a mod-32 boundary.
    // Step1 = Mod32 alignment = Read data for offset alignment to 32 sample boundary 
    //    Data is read into temporary buffer and then copied into used buffer.
    // Step2 = Loop alignment  = Direct Read data into user buffer: to offset alignment to next Loop boundary.
    // Step3 = Primary read    = Direct Read data into user buffer: final size - end boundary
    //    If primary readback size is odd, the end boundary needs to be adjusted to a prior Mod32 address.
    // Step4 = Mod32 alignment = Read ending samples starting with mod-32 boundary.
    //    Data is read into temporary buffer and then copied into used buffer.
    double sampleDblBuffer[DMA_SAMPLE_ALIGN_MOD32 * 2]; // In tempbuff account for ddc (x2) sizing
    std::stringstream stepMsg; // For debug dumping of step sequence.

    if ((offset % pinInfo.captureSize) == 0)
      steps |= SailBoatDMA::STEP_3; // No need to conduct a preliminary partial DMA
    else
      steps |= SailBoatDMA::STEP_1; // Do need to conduct a preliminary partial DMA

    if(steps & SailBoatDMA::STEP_1) {
      // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
      unsigned long sa1 = SailBoatDMA::GetSA1(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = DMA_SAMPLE_ALIGN_MOD32;
      unsigned long samplesToRead = digUtpSamples - ((offset % pinInfo.captureSize) % DMA_SAMPLE_ALIGN_MOD32);
      samplesToRead = (readSize < samplesToRead) ? readSize : samplesToRead;

      #ifdef WDSP_DEBUG_CAPT
      stepMsg << "STEP_1, Y, sa_1, " << sa1 << ", samplesToRead_1, " << samplesToRead << ", ";
      #endif

      // Read leading alignment samples to next mod-32 offset into local buffer.
      //  this allows following DMA's to read directly into the user buffer.
      int tmpIASize(2*ddcFactor*digUtpSamples); // 2x to convert samples to MEMDAT locations
      Cosmos::ArrayOfInt tmpIArr((int*)sampleDblBuffer,tmpIASize,false);
      SailBoatDMA::doUTPdmaRead(hwc, tmpIArr, dfaRsrc, sa1, digUtpSamples, utpCsr, stepMsg, "step1");

      unsigned begIdx(((offset%pinInfo.captureSize) % DMA_SAMPLE_ALIGN_MOD32) * ddcFactor);
      double *rdPtr(&sampleDblBuffer[begIdx]); // Transfer the samples after the offset into the user's data structure
      for(int i(samplesToRead*ddcFactor); --i >= 0; )
        *dataPtr++ = *rdPtr++;

      // Keep track of the samples read so far
      sampleReadCount = samplesToRead;
      if(sampleReadCount < readSize)
        steps |= SailBoatDMA::STEP_2; // Need to read more samples

      SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step1"); // Done with this step, wait for UTP to return to idle.
    }
    #ifdef WDSP_DEBUG_CAPT
    else 
      stepMsg << "STEP_1, N, sa_1, " << 0 << ", samplesToRead_1, " << 0 << ", ";
    #endif

    if(steps & SailBoatDMA::STEP_2) {
      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = pinInfo.captureSize - (offset%pinInfo.captureSize) - sampleReadCount;
      unsigned long remainingSamples = readSize - sampleReadCount;
      digUtpSamples = (remainingSamples < digUtpSamples ? remainingSamples : digUtpSamples);

      // If REAL and digUtpSamples % 2 != 0 then only read a mod 2 number in step 2 and the remaining ones in step 4
      if((!pinInfo.ddc) && ((digUtpSamples % 2) != 0) && (remainingSamples <= digUtpSamples)) {
        steps |= SailBoatDMA::STEP_4;
        digUtpSamples &= 0xffffffe0; // Read upto the last DMA_SAMPLE_ALIGN_MOD32 boundary
      }

      if(digUtpSamples > 0) {
        // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
        unsigned long sa2 = SailBoatDMA::GetSA2(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

        #ifdef WDSP_DEBUG_CAPT
        stepMsg << "STEP_2, Y, sa_2, " << sa2 << ", samplesToRead_2, " << digUtpSamples << ", ";
        #endif

        // Read samples directly into the user array
        Cosmos::ArrayOfInt dataArray((int*) dataPtr, 2*ddcFactor*digUtpSamples, false);
        SailBoatDMA::doUTPdmaRead(hwc, dataArray, dfaRsrc, sa2, digUtpSamples, utpCsr, stepMsg, "step2");
        dataPtr += digUtpSamples*ddcFactor; // Adjust to next position read.
        sampleReadCount += digUtpSamples; // Keep track of the samples read so far
        SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step2"); // Done with this step, wait for UTP to return to idle.
      }
      #ifdef WDSP_DEBUG_CAPT
      else
        stepMsg << "STEP_2, N, sa_2, " << 0 << ", samplesToRead_2, " << 0 << ", ";
      #endif
      
      if((sampleReadCount < readSize) && ((steps & SailBoatDMA::STEP_4) == false))
        steps |= SailBoatDMA::STEP_3; // Need to read more samples
    }
    #ifdef WDSP_DEBUG_CAPT
    else
      stepMsg << "STEP_2, N, sa_2, " << 0 << ", samplesToRead_2, " << 0 << ", ";
    #endif

    if(steps & SailBoatDMA::STEP_3) {
      // Specify the number of samples to average for each UTP for this step
      unsigned long digUtpSamples = readSize - sampleReadCount;

      // If REAL and digUtpSamples % 2 != 0 then subtract the last mod 32 aligned samples in the last loop which will be read in step 4
      if(!pinInfo.ddc && (digUtpSamples % 2) != 0) {
        steps |= SailBoatDMA::STEP_4;
        digUtpSamples -= ((digUtpSamples % pinInfo.captureSize)  & 0x1f);
      }

      if(digUtpSamples > 0) {
        // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
        unsigned long sa3 = SailBoatDMA::GetSA3(offset, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

        #ifdef WDSP_DEBUG_CAPT
        stepMsg << "STEP_3, Y, sa_3, " << sa3 << ", samplesToRead_3, " << digUtpSamples << ", ";
        #endif

        // Read samples directly into the user array
        Cosmos::ArrayOfInt dataArray((int*) dataPtr, 2*ddcFactor*digUtpSamples, false);
        SailBoatDMA::doUTPdmaRead(hwc, dataArray, dfaRsrc, sa3, digUtpSamples, utpCsr, stepMsg, "step3");
        dataPtr += digUtpSamples*ddcFactor; // Adjust to next position read.
        sampleReadCount += digUtpSamples;   // Keep track of the samples read so far
        SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step3"); // Done with this step, wait for UTP to return to idle.
      }
      #ifdef WDSP_DEBUG_CAPT
      else
        stepMsg << "STEP_3, N, sa_3, " << 0 << ", samplesToRead_3, " << 0 << ", ";
      #endif
    }
    #ifdef WDSP_DEBUG_CAPT
    else
      stepMsg << "STEP_3, N, sa_3, " << 0 << ", samplesToRead_3, " << 0 << ", ";
    #endif

    if(steps & SailBoatDMA::STEP_4) {
      // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
      unsigned long sa4 = SailBoatDMA::GetSA4(offset, readSize, pinInfo.captureSize, loopLength)/memDatSizeAdjust;

      unsigned digUtpSamples = DMA_SAMPLE_ALIGN_MOD32;
      unsigned remainingSamples = readSize - sampleReadCount;
      if (remainingSamples > digUtpSamples) 
          COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DmaRead: Step4 dataSize calculation error", 
                       ("remaining samples = "+std::to_string(remainingSamples)+" greater than limit: "+std::to_string(digUtpSamples)));

      #ifdef WDSP_DEBUG_CAPT
      stepMsg << "STEP_4, Y, sa_4, " << sa4 << ", samplesToRead_4, " << remainingSamples << ", ";
      #endif

      // Read trailing alignment samples to from the last mod-32 offset into local buffer.
      int tmpIASize(2*ddcFactor*digUtpSamples); // 2x to convert samples to MEMDAT locations
      Cosmos::ArrayOfInt tmpIArr((int*)sampleDblBuffer,tmpIASize,false);
      SailBoatDMA::doUTPdmaRead(hwc, tmpIArr, dfaRsrc, sa4, digUtpSamples, utpCsr, stepMsg, "step4");

      double *rdPtr(&sampleDblBuffer[0]); // Transfer last valid samples to the user's data structure
      for(int i(remainingSamples*ddcFactor); --i >= 0; )
        *dataPtr++ = *rdPtr++;
      sampleReadCount += remainingSamples;

      SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step4"); // Done with this step, wait for UTP to return to idle.
    }
    #ifdef WDSP_DEBUG_CAPT
    else
      stepMsg << "STEP_4, N, sa_4, " << 0 << ", samplesToRead_4, " << 0 << ", ";

    stepMsg << std::endl;
    hwc.getCOut() << stepMsg.str() << std::endl;
    #endif

    // Fill any extra memory in return value with the invalid measure value
    for (unsigned long long idx(sampleReadCount); idx < arrSize; ++idx)
      *dataPtr++ = pinInfo.fillVal;
  }

  //-------------------------------------------------------------------------------
  void ThreadableReader::SegmentReader::serialPinLoopHwMode(Cosmos::ArrayOfInt &rawData)
  {
    if ( forceReadFromMemdat ) {
      for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) {
        doPinCaptureSimMode(_pins[pdx], rawData);
      }
    } else {
      for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) {
        doPinCaptureHwMode(_pins[pdx], rawData);
      }
    }
    setDone();
  }

  //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    class ThreadableDataBuffRdr {
    public:

        struct PinInfo {
            const utl_PinSRec *pin;
            const double      *simDRef;  // Reference to simData (if in simMode).
            unsigned long      readSize; // samples to read
            unsigned long      offset;   // offset to first sample to read
            bool               ddc;         // false = real, true = complex
            unsigned           utpAverages; // number of UTPs to capture
            unsigned           loops;       // number of loops
            unsigned long      captureSize; // number of samples to capture (per UTP)
            double             factor;   // LSB/averages
            double             fillVal;  // Used to fill utlDRef if arrSize > readSize

            void Display(std::ostream &ostr = std::cout) const {
                ostr << "PinInfo::Display()"
                          << " pin " << pin->GetPinName()
                          << " readSize " << readSize
                          << " offset " << offset
                          << " ddc " << ddc
                          << " utpAverages " << utpAverages
                          << " captureSize " << captureSize
                          << " loops " << loops
                          << " factor " << factor
                          << " fillVal " << fillVal
                          <<std::endl;
            }
        };

        ThreadableDataBuffRdr(const char* waveName, const char* buffName);
        ~ThreadableDataBuffRdr() {}

        void addPin(const PinInfo& pInfo);
        void waitForDone(double readBackTimeout);  // Read DIG_UTP_DATA,

        ThreadableDataBuffRdr(const ThreadableDataBuffRdr&) = delete; // No copies
        ThreadableDataBuffRdr&operator = (const ThreadableDataBuffRdr&) = delete; // No assignment

    private:
        // SegmentReader for each segment, contains pin list for each segment.
        // This object will do pin capture and processing in a separate thread.
        // This is a managed object.
        class SegDataBuffRdr : public Cosmos::FutureData {
            const ThreadableDataBuffRdr& _parent;
            std::vector<PinInfo> _pins;
            const utl_PinSRec* _curPin;
            const utl_PinSRec* _timeoutPin;

            // Only deleteable by base-class destroy method.
            virtual ~SegDataBuffRdr() {}

        public:

            SegDataBuffRdr(const ThreadableDataBuffRdr& p) : _parent(p), _curPin(0), _timeoutPin(0) {}
          
            void addPin(const PinInfo& pInfo) { _pins.push_back(pInfo); }
            bool clearStartedHW();
            void logErrors(double readBackTimeout);
            // Pin loop from main thread. Must manually setDone state.
            void serialPinLoop();
            
            SegDataBuffRdr(const SegDataBuffRdr&) = delete; // No copies
            SegDataBuffRdr&operator = (const SegDataBuffRdr&) = delete; // No assignment.

        private:
            // Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
            void doPinCapture (const PinInfo& pInfo);

            // Method called by FutureData when assigned an active thread.
            void UserCode(); // pure virtual in base class
        };

        typedef Cosmos::ManagedObjectMap<int, SegDataBuffRdr> ThreadTable;
        ThreadTable _threads;

        NamedBuffer::RuntimeManager::TestGroup _testGroup; // TestGroup for this DataBuffer capture
        const char* _waveName; // Waveform reference used to fill in exception messages where needed.
        const char* _buffName;
    };

    //-------------------------------------------------------------------------------
    ThreadableDataBuffRdr::ThreadableDataBuffRdr(const char* wName, const char *bName)
        : _waveName(wName), _buffName(bName)
    {}
    
    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::addPin(const PinInfo& pInfo)
    {
        // thread per segment
        int const segId(pInfo.pin->GetTesterBusResourceItem().getRegisterBus().getUid());

        SegDataBuffRdr *sRdr(_threads[segId]);
        if (!sRdr) _threads.insert(segId, sRdr = new SegDataBuffRdr(*this));
        sRdr->addPin(pInfo);
    }

    //-------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    bool ThreadableDataBuffRdr::SegDataBuffRdr::clearStartedHW()
    {
        bool hadErr(false);
        if (!isDone()) {
            // Cannot get here with EUT. Verified by stepping in with debugger.
            _timeoutPin = _curPin; // For timeout, last pin info is fine.
            kill(); // Timeout, kill thread to trigger shutdown.
            hadErr = true;
        }
        return hadErr | hasException();
    }

    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::SegDataBuffRdr::logErrors(double readBackTimeout)
    {
        if (hasException()) { // Exceptions take precidence for errors.
            if (!_curPin)
                _curPin = _pins[0].pin; // Default to first pin if not set.
            if (getBaseException() != 0)
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), getBaseException()->what(),
                                *_curPin, "Waveform Name", StringS(_parent._waveName),
                                "DataBuff Name", StringS(_parent._buffName), __FILE__, __LINE__);
            else if (!getStdExceptionString().empty())
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), getStdExceptionString().c_str(),
                                *_curPin, "Waveform Name", StringS(_parent._waveName),
                                "DataBuff Name", StringS(_parent._buffName), __FILE__, __LINE__);
            else
                UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "Requested read of waveform data encountered an unknown exception",
                                *_curPin, "Waveform Name", StringS(_parent._waveName),
                                "DataBuff Name", StringS(_parent._buffName), __FILE__, __LINE__);
        }
        else if (_timeoutPin) {
            std::ostringstream msg;
            msg << "Call to SegDataBuffRdr timed-out."
                << " pin " << _curPin->GetPinName()
                << " Waveform Name " << _parent._waveName
                << " DataBuff Name " << _parent._buffName
                << " readBackTimeout " << readBackTimeout;
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
        }
    }

    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::SegDataBuffRdr::UserCode()
    {
        for(int pdx(0), len(_pins.size()); pdx < len; ++pdx) 
            doPinCapture(_pins[pdx]);
    }

    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::waitForDone(double readBackTimeout)
    {
    #ifdef WDSP_DEBUG_TIME
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        Cosmos::CpuTickTime startTime;
    #endif

        // If only 1 threadable entry, use serial mode.
        bool forceSerial = false;
        forceSerial |= (_threads.size() < 2);

        if (forceSerial) {
            for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
                itr->second->serialPinLoop();
        }
        else {
            // For threading, assure we have a thread for each item.
            Cosmos::FutureData::ThreadPool::Reserve(_threads.size());

            // For each threadable item trigger execution.
            for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
                itr->second->triggerExecution();

            Cosmos::MicroSecDelay timeOut(readBackTimeout*1e6);
            for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
                itr->second->waitForDone(timeOut);
        }

        // Check for errors
        bool hadErr(false);
        for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
            hadErr |= itr->second->clearStartedHW();

        // Log errors ** First error may issue exception.
        if (hadErr)
            for (ThreadTable::const_iterator itr(_threads.begin()), etr(_threads.end()); itr != etr; ++itr)
                itr->second->logErrors(readBackTimeout);

    #ifdef WDSP_DEBUG_TIME
        Cosmos::CpuTickTime endTime;
        hwc.getCOut() << "ThreadableDataBuffRdr::waitForDone()"
                      << " Num threads " << _threads.size()
                      << " forceSerial " << forceSerial
                      << " ExecTime (sec) " << Cosmos::SecondsValue(endTime.time(startTime)) << std::endl;
    #endif
    }

    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::SegDataBuffRdr::doPinCapture(const PinInfo& pInfo)
    {
        Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
        _curPin = pInfo.pin;

        SailBoatDMA::U_duu u_duu; // union to exchange double with 2 uint32_t

        // register object
        Core::Register& reg(hwc.getRegister());
        Core::Resource curPinRsrc((*_curPin).GetTesterBusResourceItem());
        std::string dfaRsrcStr, dfaRegbusStr;
        WDSPConfigSupport::getDfaRsrcStrFromRelId(curPinRsrc.getFirstResourceItem().getInstrRelativeId(), curPinRsrc.getFirstResourceItem().getSlotId(), dfaRsrcStr, dfaRegbusStr);
        Core::Resource dfaRsrc(dfaRsrcStr);
        reg.setResource(dfaRsrc);

        // Specify the ADC voltage LSB divided by DIG_NUM_AVG_REQ.VAL
        // as a 64-bit floating point value in registers DIG_UTP_MULT_FAC0 and DIG_UTP_MULT_FAC1.
        //
        // This factor is applied to each UTP-averaged sample as it is read back from the UTP Averaging Engine
        // using the DIG_UTP_DATA hydrant or data fast access interface.
        //
        // IMPORTANT NOTE: The factor must be a positive value less than 1.
        // Firmware does not check that these constraints are applied to the value written to the register.
        //
        // DIG_UTP_MULT_FAC0
        //   This register contains bits 31:0 of the 53-bit floating point significand.
        //
        // DIG_UTP_MULT_FAC1
        //   This registers bits map to the floating point value as follows:
        //   Bit 31    ... sign bit (must be 0)
        //   Bit 30:20 ... 11-bit exponent
        //   Bits 19:0 ... bits 51:32 of the 53-bit significand (bit 52, the 53rd bit, is hidden and assumed to be a 1)
        //
        u_duu.d = pInfo.factor;
        const unsigned UTP_MULT_FAC0(u_duu.u[0]);
        const unsigned UTP_MULT_FAC1(u_duu.u[1]);
        reg.write(SEG1::SAIL::DIG_UTP_MULT_FAC0, UTP_MULT_FAC0);
        reg.write(SEG1::SAIL::DIG_UTP_MULT_FAC1, UTP_MULT_FAC1);

        // Specify the Channel using the DIG_UTP_CSR register UTP_READ_CH bit.
        unsigned long channel = _curPin->GetBoardChannel(); // BoardChannel is 1 based
        unsigned long utpCsr(0);
        utpCsr |= (DIG_UTP_CSR_UTP_READ_CH_WE | ((channel-1) & DIG_UTP_CSR_UTP_READ_CH) << DIG_UTP_CSR_UTP_READ_CH_OFFSET);

        // Specify that the read-back is using the Data Fast Access port (PCIe gen 3 link)
        // using the DIG_UTP_CSR register UTP_READ_PORT bit.
        unsigned long UTP_READ_PORT(0); // 0: Data Fast Access port. 1: Obsolete Segbus port.
        utpCsr |= (DIG_UTP_CSR_UTP_READ_PORT_WE | (UTP_READ_PORT << DIG_UTP_CSR_UTP_READ_PORT_OFFSET));

        // Put variables that were doubled for complex in terms of user samples
        unsigned long ddcFactor(pInfo.ddc ? 2 : 1);
        unsigned long readSize(pInfo.readSize/ddcFactor);
        unsigned long offset  (pInfo.offset  /ddcFactor);

        // MEMDAT_P Adjustments
        unsigned long memDatSizeAdjust(pInfo.ddc ? 1 : 2);

        // LoopLength pads out to a 512bit memory boundary
        unsigned long loopLength = SailBoatDMA::LoopLength((pInfo.ddc ? 16 : 32), pInfo.captureSize, pInfo.utpAverages);

        // To start the UTP-averaging read-back process write a logic 1 to the DIG_UTP_CSR register UTP_READ_START bit.
        utpCsr |= DIG_UTP_CSR_UTP_READ_START;

        Phoenix::CpiRegBus *dmaBus(dynamic_cast<Phoenix::CpiRegBus*>(&dfaRsrc.getFirstResourceItem().getRegisterBus().wrappedBus()));
        if (!dmaBus) { // Should never happen but need to handle just incase.
            std::ostringstream debugStr;
            SailBoatDMA::abortReadback(hwc, dfaRsrc, debugStr);
            COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DATABUFFER Read: Invalid registerBus detected.",
                         "BusName="+dfaRsrc.getFirstResourceItem().getRegisterBus().getName());
        }

        const DataBuffer::PinId &dbPin(NamedBuffer::NamedBufferSupp::get().getPinId(*pInfo.pin));
        DataBuffer::BufferHandle buff(DataBuffer::get().getDataBuffer(_parent._buffName, dbPin, true, DataBuffer::DblData));
        buff.setArraySize(pInfo.readSize);
        double* dataPtr(buff.getDblArray()); // get user dataPtr.

        // Read for dma, create DmaContext obj.  This will close buffer when destructor is called.
        ulong64 const readSizeBytes(pInfo.readSize * buff.getDataTypeBytes());
        NamedBuffer::CpiDmaReadContext dmaContext(_parent._testGroup, buff, *dmaBus, readSizeBytes); 
        if (hwc.isSimMode()) {
            // warning: WDSP_PR_DATABUFF_READ does not support IsForceHwRead. failVal is returned for all values.
            if (pInfo.simDRef) {
//hwc.getCOut() << "PThrdId[" << std::hex << pthread_self() << std::dec << ","<<Cosmos::CpuTickTime::readCpuClockCount()<<"]: doPinCapture  simDRef: " << dbPin << std::endl;
                // copy in chunks of 16k bytes
                // getDblArray and getI8Array returns the same address
                char *dest(buff.getI8Array());
                char const *src(reinterpret_cast<char const *>(pInfo.simDRef));
                ulong64 const chunkBytesMax(1 << 14);
                ulong64 copiedBytes(0);
                while (copiedBytes < readSizeBytes) {
                    ulong64 bytesToCopy(readSizeBytes - copiedBytes);
                    if (bytesToCopy > chunkBytesMax) bytesToCopy = chunkBytesMax;
                    memcpy(dest, src, bytesToCopy);
                    copiedBytes += bytesToCopy;
                    dmaContext.setDmaCurrBytes(copiedBytes, true);
                    dest += bytesToCopy;
                    src  += bytesToCopy;
                    hwc.usDelay().wait(10); // Short delay to allow bufferExec time to wakeup and perform action.
                } 
            }
            else {
//hwc.getCOut() << "PThrdId[" << std::hex << pthread_self() << std::dec << ","<<Cosmos::CpuTickTime::readCpuClockCount()<<"]: doPinCapture !simDRef" << std::endl;
                double* dataPtr = buff.getDblArray();
                for (int i(pInfo.readSize);--i >= 0;*dataPtr++ = pInfo.fillVal);
            }
            return;
        }
        // Real HW mode ================================================
        // Keep track of the samples read by each step
        unsigned long sampleReadCount(0);

        // Conduct up to 4 steps to read the UTP-averaged data,
        unsigned long steps(SailBoatDMA::STEP_0);
        // WDSP data capture is compose of Loop sections and UTP sample sections.
        //  Loop sections are user-based.  UTP samples sections are transparent to the user.
        //  From a capture memory standpoint the WDSP FPGA engine handles the UTP sample sections.
        //   In raw memory format the data is stored as:
        //  Loop1 = mem[x]  Loop1 - samples * numUTPs
        //  Loop2 = mem[x+samples * numUTPs]
        //     ...  
        //  LoopN = mem[x+(LoopN-1)*samples*numUTPs]
        //-----------------------------------
        // When reading back whole memory, only 1 DMA transaction is needed == Step3 below.
        // However to support Offset and partial data readback, a 4-step sequence is needed.
        enum { DMA_SAMPLE_ALIGN_MOD32 = 32 }; // All Dma's / Captures start on a mod-32 boundary.
        // Step1 = Mod32 alignment = Read data for offset alignment to 32 sample boundary 
        //    Data is read into temporary buffer and then copied into used buffer.
        // Step2 = Loop alignment  = Direct Read data into user buffer: to offset alignment to next Loop boundary.
        // Step3 = Primary read    = Direct Read data into user buffer: final size - end boundary
        //    If primary readback size is odd, the end boundary needs to be adjusted to a prior Mod32 address.
        // Step4 = Mod32 alignment = Read ending samples starting with mod-32 boundary.
        //    Data is read into temporary buffer and then copied into used buffer.
        double sampleDblBuffer[DMA_SAMPLE_ALIGN_MOD32 * 2]; // In tempbuff account for ddc (x2) sizing
        std::stringstream stepMsg; // For debug dumping of step sequence.

        if ((offset % pInfo.captureSize) == 0)
            steps |= SailBoatDMA::STEP_3; // No need to conduct a preliminary partial DMA
        else
            steps |= SailBoatDMA::STEP_1; // Do need to conduct a preliminary partial DMA

        if(steps & SailBoatDMA::STEP_1) {
            // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
            unsigned long sa1 = SailBoatDMA::GetSA1(offset, pInfo.captureSize, loopLength)/memDatSizeAdjust;

            // Specify the number of samples to average for each UTP for this step
            unsigned long digUtpSamples = DMA_SAMPLE_ALIGN_MOD32;
            unsigned long samplesToRead = digUtpSamples - ((offset % pInfo.captureSize) % DMA_SAMPLE_ALIGN_MOD32);
            samplesToRead = (readSize < samplesToRead) ? readSize : samplesToRead;

            #ifdef WDSP_DEBUG_CAPT
            stepMsg << "STEP_1, Y, sa_1, " << sa1 << ", samplesToRead_1, " << samplesToRead << ", ";
            #endif

            // Read leading alignment samples to next mod-32 offset into local buffer.
            //  this allows following DMA's to read directly into the user buffer.
            int tmpIASize(2*ddcFactor*digUtpSamples); // 2x to convert samples to MEMDAT locations
            Cosmos::ArrayOfInt tmpIArr((int*)sampleDblBuffer,tmpIASize,false);
            // dmaContext not activated for background update when using local buffer.
            SailBoatDMA::doUTPdmaRead(hwc, tmpIArr, dfaRsrc, sa1, digUtpSamples, utpCsr, stepMsg, "step1");

            unsigned begIdx(((offset%pInfo.captureSize) % DMA_SAMPLE_ALIGN_MOD32) * ddcFactor);
            double *rdPtr(&sampleDblBuffer[begIdx]); // Transfer the samples after the offset into the user's data structure
            for(int i(samplesToRead*ddcFactor); --i >= 0; )
                *dataPtr++ = *rdPtr++;

            // Keep track of the samples read so far
            sampleReadCount = samplesToRead;
            if(sampleReadCount < readSize)
                steps |= SailBoatDMA::STEP_2; // Need to read more samples

            SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step1"); // Done with this step, wait for UTP to return to idle.
        }
        #ifdef WDSP_DEBUG_CAPT
        else 
            stepMsg << "STEP_1, N, sa_1, " << 0 << ", samplesToRead_1, " << 0 << ", ";
        #endif

        if(steps & SailBoatDMA::STEP_2) {
            // Specify the number of samples to average for each UTP for this step
            unsigned long digUtpSamples = pInfo.captureSize - (offset%pInfo.captureSize) - sampleReadCount;
            unsigned long remainingSamples = readSize - sampleReadCount;
            digUtpSamples = (remainingSamples < digUtpSamples ? remainingSamples : digUtpSamples);

            // If REAL and digUtpSamples % 2 != 0 then only read a mod 2 number in step 2 and the remaining ones in step 4
            if((!pInfo.ddc) && ((digUtpSamples % 2) != 0) && (remainingSamples <= digUtpSamples)) {
                steps |= SailBoatDMA::STEP_4;
                digUtpSamples &= 0xffffffe0; // Read upto the 
            }

            if(digUtpSamples > 0) {
                // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
                unsigned long sa2 = SailBoatDMA::GetSA2(offset, pInfo.captureSize, loopLength)/memDatSizeAdjust;

                #ifdef WDSP_DEBUG_CAPT
                stepMsg << "STEP_2, Y, sa_2, " << sa2 << ", samplesToRead_2, " << digUtpSamples << ", ";
                #endif

                // Read samples directly into the user array
                Cosmos::ArrayOfInt dataArray((int*) dataPtr, 2*ddcFactor*digUtpSamples, false);
                { // Enable dmaContext for background update.
                    NamedBuffer::CpiDmaReadContext::EnableUpdate tracer
                        (dmaContext, dataArray.size()*sizeof(int), 
                         sampleReadCount*ddcFactor*sizeof(double)); // Set offset to where DMA is reading to.
                    SailBoatDMA::doUTPdmaRead(hwc, dataArray, dfaRsrc, sa2, digUtpSamples, utpCsr, stepMsg, "step2");
                }
                dataPtr += digUtpSamples*ddcFactor; // Adjust to next position read.
                sampleReadCount += digUtpSamples; // Keep track of the samples read so far
                SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step2"); // Done with this step, wait for UTP to return to idle.
            }
            #ifdef WDSP_DEBUG_CAPT
            else
                stepMsg << "STEP_2, N, sa_2, " << 0 << ", samplesToRead_2, " << 0 << ", ";
            #endif
      
            if((sampleReadCount < readSize) && ((steps & SailBoatDMA::STEP_4) == false))
                steps |= SailBoatDMA::STEP_3; // Need to read more samples
        }
        #ifdef WDSP_DEBUG_CAPT
        else
            stepMsg << "STEP_2, N, sa_2, " << 0 << ", samplesToRead_2, " << 0 << ", ";
        #endif

        if(steps & SailBoatDMA::STEP_3) {
            // Specify the number of samples to average for each UTP for this step
            unsigned long digUtpSamples = readSize - sampleReadCount;

            // If REAL and digUtpSamples % 2 != 0 then subtract the last mod 32 aligned samples in the last loop which will be read in step 4
            if(!pInfo.ddc && (digUtpSamples % 2) != 0) {
                steps |= SailBoatDMA::STEP_4;
                digUtpSamples -= ((digUtpSamples % pInfo.captureSize)  & 0x1f);
            }

            if(digUtpSamples > 0) {
                // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
                unsigned long sa3 = SailBoatDMA::GetSA3(offset, pInfo.captureSize, loopLength)/memDatSizeAdjust;

                #ifdef WDSP_DEBUG_CAPT
                stepMsg << "STEP_3, Y, sa_3, " << sa3 << ", samplesToRead_3, " << digUtpSamples << ", ";
                #endif

                // Read samples directly into the user array
                Cosmos::ArrayOfInt dataArray((int*) dataPtr, 2*ddcFactor*digUtpSamples, false);
                { // Enable dmaContext for background update.
                    NamedBuffer::CpiDmaReadContext::EnableUpdate tracer 
                        (dmaContext, dataArray.size()*sizeof(int), 
                         sampleReadCount*ddcFactor*sizeof(double)); // Set offset to where DMA is reading to.
                    SailBoatDMA::doUTPdmaRead(hwc, dataArray, dfaRsrc, sa3, digUtpSamples, utpCsr, stepMsg, "step3");
                }
                dataPtr += digUtpSamples*ddcFactor; // Adjust to next position read.
                sampleReadCount += digUtpSamples;   // Keep track of the samples read so far
                SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step3"); // Done with this step, wait for UTP to return to idle.
            }
            #ifdef WDSP_DEBUG_CAPT
            else
                stepMsg << "STEP_3, N, sa_3, " << 0 << ", samplesToRead_3, " << 0 << ", ";
            #endif
        }
        #ifdef WDSP_DEBUG_CAPT
        else
            stepMsg << "STEP_3, N, sa_3, " << 0 << ", samplesToRead_3, " << 0 << ", ";
        #endif

        if(steps & SailBoatDMA::STEP_4) {
            // Specify the start address of the first UTP using the DIG_UTP_START_ADR register.
            unsigned long sa4 = SailBoatDMA::GetSA4(offset, readSize, pInfo.captureSize, loopLength)/memDatSizeAdjust;

            unsigned digUtpSamples = DMA_SAMPLE_ALIGN_MOD32;
            unsigned remainingSamples = readSize - sampleReadCount;
            if (remainingSamples > digUtpSamples)
                COSMOS_THROW(Cosmos::RuntimeError, "WDSP-DATABUFFER Read: Step4 dataSize calculation error", 
                             ("remaining samples = "+std::to_string(remainingSamples)+" greater than limit: "+std::to_string(digUtpSamples)));
            
            #ifdef WDSP_DEBUG_CAPT
            stepMsg << "STEP_4, Y, sa_4, " << sa4 << ", samplesToRead_4, " << remainingSamples << ", ";
            #endif

            // Read trailing alignment samples to from the last mod-32 offset into local buffer.
            int tmpIASize(2*ddcFactor*digUtpSamples); // 2x to convert samples to MEMDAT locations
            Cosmos::ArrayOfInt tmpIArr((int*)sampleDblBuffer,tmpIASize,false);
            // dmaContext not activated for background update when using local buffer.
            SailBoatDMA::doUTPdmaRead(hwc, tmpIArr, dfaRsrc, sa4, digUtpSamples, utpCsr, stepMsg, "step4");

            double *rdPtr(&sampleDblBuffer[0]); // Transfer last valid samples to the user's data structure
            for(int i(remainingSamples*ddcFactor); --i >= 0; )
                *dataPtr++ = *rdPtr++;
            sampleReadCount += remainingSamples;

            SailBoatDMA::waitForUTPtoIdle(hwc, dfaRsrc, stepMsg, "step4"); // Done with this step, wait for UTP to return to idle.
        }
        #ifdef WDSP_DEBUG_CAPT
        else
            stepMsg << "STEP_4, N, sa_4, " << 0 << ", samplesToRead_4, " << 0 << ", ";

        stepMsg << std::endl;
        hwc.getCOut() << stepMsg.str() << std::endl;
        #endif
    }

    //-------------------------------------------------------------------------------
    void ThreadableDataBuffRdr::SegDataBuffRdr::serialPinLoop()
    {
        for(int pdx(0), len(_pins.size()); pdx < len; ++pdx)
            doPinCapture(_pins[pdx]);
        setDone();
    }

    //-------------------------------------------------------------------------------
  //-------------------------------------------------------------------------------
  const double intToDouble(const int &hexval) {
    double myval = 0.0;
    if ( (hexval >> 15) & 0x1 ) {
      myval = double(double(hexval - (1 << 16))/double(1 << 15));
    } else {
      myval = double(double(hexval)/double(1 << 15));
    }
    //std::cout << "hexval = " << hexval << " myval = " << myval << std::endl;
    return myval;
  }

  //-------------------------------------------------------------------------------
  // Class that contains the currently loaded fir filter.
  // singleton that all properties use.
  // Must be created in WDSPDIG_DRIVER::Initialize
  //-------------------------------------------------------------------------------
  class FirFilterCoeffs
  {
  public:
    // MUST be called from  WDSPDIG_DRIVER::Initialize to allocate this memory
    static void CreateFirFilterCoeffs(int const maxResourcesPerBucket);

    // Call this to get the singleton.
    static FirFilterCoeffs &reference();

    ~FirFilterCoeffs();

    bool CompareAndUpdateCoefficientCache(int instance, const std::vector<double> &userCoeffs);
    bool CompareAndUpdateCoefficientCacheWithDefaults(int instance);
    void InvalidateCoefficientCache(int instance);

  private:
    FirFilterCoeffs(int const maxResourcesPerBucket);

    typedef std::vector<std::vector<double>> MuxInstanceToCoeffs;
    MuxInstanceToCoeffs muxInstanceToCoeffs;
    std::vector<double> defaultCoeffs;

    static FirFilterCoeffs *instance;
    unsigned maxCoeffs;
    int maxInstances;
    double invalidCoeff;

    // Disallow copies of any kind.
    FirFilterCoeffs()=delete;
    FirFilterCoeffs(FirFilterCoeffs const &)=delete;
    FirFilterCoeffs &operator=(FirFilterCoeffs const &)=delete;
  };

  FirFilterCoeffs *FirFilterCoeffs::instance(NULL);

  void FirFilterCoeffs::CreateFirFilterCoeffs(int const maxResourcesPerBucket)
  {
    if (instance == NULL) {
      instance = new FirFilterCoeffs(maxResourcesPerBucket);
    }
  }

  FirFilterCoeffs &FirFilterCoeffs::reference()
  {
    return *instance;
  }

  FirFilterCoeffs::FirFilterCoeffs(int const maxResourcesPerBucket) : maxCoeffs(FIR_FILTER_SAMPLES), invalidCoeff(1.1)
  {
    const int FirFilterX_0_Default(0x7FFF);
    maxInstances = maxResourcesPerBucket;
    unsigned maxIndex(maxResourcesPerBucket / WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
    std::vector<double> coeffs;
    for (unsigned ii(0); ii < maxCoeffs; ++ii) {
      coeffs.push_back(invalidCoeff);

      if (ii == 0)
        defaultCoeffs.push_back(intToDouble(FirFilterX_0_Default));
      else
        defaultCoeffs.push_back(intToDouble(0));
    }
    for (unsigned numInst(0); numInst < maxIndex; ++numInst) {
      muxInstanceToCoeffs.push_back(coeffs);
    }
  }

  FirFilterCoeffs::~FirFilterCoeffs()
  {
    if (instance) {
      delete instance;
      instance = NULL;
    }
  }

  bool FirFilterCoeffs::CompareAndUpdateCoefficientCache(int instance, const std::vector<double> &userCoeffs)
  {
    // result true means all user coeff values compared with cache are the same.
    bool result(false);
    if ((userCoeffs.size() == maxCoeffs) && (instance < maxInstances)) {
      result = true;
      int index(instance / WDSP_DIG::MAX_RESOURCES_PER_CHANNEL); // the cache is per channel
      std::vector<double> &cacheCoeffs(muxInstanceToCoeffs[index]);
      for (unsigned ii(0); ii <  maxCoeffs; ++ii) {
        if (cacheCoeffs[ii] != userCoeffs[ii]) {
          result = false;
          cacheCoeffs[ii] = userCoeffs[ii];
        }
      }
    }
    return result;
  }

  bool FirFilterCoeffs::CompareAndUpdateCoefficientCacheWithDefaults(int instance)
  {
    // result true means all default coeff values compared with cache are the same.
    bool result(false);
    if (instance < maxInstances) {
      result = true;
      int index(instance / WDSP_DIG::MAX_RESOURCES_PER_CHANNEL); // the cache is per channel
      std::vector<double> &cacheCoeffs(muxInstanceToCoeffs[index]);
      for (unsigned ii(0); ii <  maxCoeffs; ++ii) {
        if (cacheCoeffs[ii] != defaultCoeffs[ii]) {
          result = false;
          cacheCoeffs[ii] = defaultCoeffs[ii];
        }
      }
    }
    return result;
  }

  void FirFilterCoeffs::InvalidateCoefficientCache(int instance)
  {
    if (instance < maxInstances) {
      int index(instance / WDSP_DIG::MAX_RESOURCES_PER_CHANNEL); // the cache is per channel
      std::vector<double> &cacheCoeffs(muxInstanceToCoeffs[index]);
      for (unsigned ii(0); ii <  maxCoeffs; ++ii) {
        cacheCoeffs[ii] = invalidCoeff;
      }
    }
  }

  //-------------------------------------------------------------------------------
  bool SetNcoFreq(Core::HWContext& hwc, bool enable, bool isAdc6dBGain, double ncoFreq, double convRate, std::ostringstream &msg)
  {
    // Cannot reach WDSPADCSupport::ncoFreqUnsupp or ncoFtwUnsupp because other checks will occur first.

    const WDSPADCSupport &adcSuppRef(WDSPADCSupport::reference());
    WDSPADCSupport::wdspNCOErr ncoErr = adcSuppRef.SetNcoFreq(hwc, enable, isAdc6dBGain, ncoFreq, convRate);
    switch (ncoErr) {
    case WDSPADCSupport::ncoSuccess:
      return true;
      break;
    case WDSPADCSupport::ncoFreqUnsupp:
      msg << "The NCO frequency is not supported";
      break;
    case WDSPADCSupport::ncoFtwUnsupp:
      msg << "The NCO frequency tuning word is not supported";
      break;
    default:
      msg << "WDSPADCSupport::SetNcoFreq returned unexpected status (" << ncoErr << ")";;
      break;
    }
    return false;
  }

  //-------------------------------------------------------------------------------
  bool SetNcoFreq(Core::Register &reg, const Core::Resource &rsrc,  bool enable, bool isAdc6dBGain, double ncoFreq, double convRate, std::ostringstream &msg)
  {
    const WDSPADCSupport &adcSuppRef(WDSPADCSupport::reference());
    WDSPADCSupport::wdspNCOErr ncoErr = adcSuppRef.SetNcoFreq(reg, rsrc, enable, isAdc6dBGain, ncoFreq, convRate);
    switch (ncoErr) {
    case WDSPADCSupport::ncoSuccess:
      return true;
      break;
    case WDSPADCSupport::ncoFreqUnsupp:
      msg << "The NCO frequency is not supported";
      break;
    case WDSPADCSupport::ncoFtwUnsupp:
      msg << "The NCO frequency tuning word is not supported";
      break;
    default:
      msg << "WDSPADCSupport::SetNcoFreq returned unexpected status (" << ncoErr << ")";;
      break;
    }
    return false;
  }

  //-------------------------------------------------------------------------------
  bool GetClockParams(const bool real, const UnsignedS &decimationS, const FloatS &rateS,
                                         Clk_Subsystem_Info &clk_Subsystem_Info, std::ostringstream &msg)
  {
    // cannot reach wdspGetClkSubsystemInfoStatus::InvalidSLR or default unless software issue in
    // support_lib ClockInfoTable.  Verified by stepping in with debugger.

    wdspGetClkSubsystemInfoStatus clkStatus;
    wdspCaptureType captureType(real ? wdsp_real : wdsp_complex);

    if(rateS == UTL_VOID) {
      msg << "The requested rate = UTL_VOID is not supported";
      return false;
    }

    if(decimationS == UTL_VOID)
      clkStatus = GetClkSubsystemInfo(captureType, static_cast<double>(rateS), clk_Subsystem_Info);
    else
      clkStatus = GetClkSubsystemInfo(captureType, static_cast<double>(rateS), static_cast<uint16_t>(decimationS), clk_Subsystem_Info);

    switch(clkStatus) {
    case (wdspGetClkSubsystemInfoStatus::Success) :
      return true;
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidRate) :
      msg << "The requested sampleRate or converterRate and decimation ratio is not supported";
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidDecimation) :
      msg << "The requested decimation ratio is not supported with the requested rate";
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidSLR) :
      msg << "The calculated Serial Lane Rate (" << clk_Subsystem_Info.adc.SLR_Freq_Hz << " Hz) is not supported";
      break;
    default:
      msg << "GetClkSubsystemInfo returned unexpected status (" << clkStatus << ")";
      break;
    }
    return false;
  }

  //-------------------------------------------------------------------------------
  bool GetSweptSClockParams(Clk_Subsystem_Info &clk_Subsystem_Info, std::ostringstream &msg)
  {
    // cannot only reach wdspGetClkSubsystemInfoStatus::Success unless software issue in
    // support_lib ClockInfoTable. Verified by stepping in with debugger.

    wdspGetClkSubsystemInfoStatus clkStatus = GetSweptSClkSubsystemInfo(clk_Subsystem_Info);

    switch(clkStatus) {
    case (wdspGetClkSubsystemInfoStatus::Success) :
      return true;
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidRate) :
      msg << "The requested sampleRate or converterRate and adc decimation ratio is not supported";
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidDecimation) :
      msg << "The requested adc decimation ratio is not supported with the requested rate";
      break;
    case (wdspGetClkSubsystemInfoStatus::InvalidSLR) :
      msg << "The calculated Serial Lane Rate (" << clk_Subsystem_Info.adc.SLR_Freq_Hz << " Hz) is not supported";
      break;
    default:
      msg << "GetSweptSClkSubsystemInfo returned unexpected status (" << clkStatus << ")";
      break;
    }
    return false;
  }

  //-------------------------------------------------------------------------------
  bool SkipValidate()
  {
    // If IsExtendedValidation is true then execute the property validate method.
    // If isUDSProgram is true then execute the property validate method.
    // if result = true then skip validate.

    static bool IsUDSProgram(UTL_DRIVER_MANAGER::IsUDSProgram()); // SMC+
    bool result = (!IsUDSProgram && !UTL_DRIVER_MANAGER::IsExtendedValidation());
    return result;
  }

  //-------------------------------------------------------------------------------
  UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());

  //-------------------------------------------------------------------------------
  // Idriver property helpers
  //-------------------------------------------------------------------------------
  UTL_DSP_PR DSP_PR_LOCAL(static_cast<UTL_DSP_PR>(0));

  std::vector<UTL_PROPERTY*> LocalPropertyPointers;

  //-------------------------------------------------------------------------------
  // Idriver property definitions, each with its property specific constants and helpers
  //-------------------------------------------------------------------------------

  // properties
  // These are the properties to be used in the setup_structures.
  // If its an enumeration type then AddConstraint will be used instead of
  // getconstraints(UTL_PROPERTY_ENUM_PM1D).

  // If the property constraints are not a function of the setup (e.g. range)
  // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
  // description and the new type of GetConstraints method should be
  // implemented. In this scenario the base class Validate functions for
  // HW types and pins will pick up the constraints and don't need to be
  // implemented in this class.
  // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints

  //-------------------------------------------------------------------------------
  // Begin SUPPORTED PROPERTY Implementations
  //-------------------------------------------------------------------------------

  //-------------------------------------------------------------------------------
  // Forward declarations
  //-------------------------------------------------------------------------------
  class WDSP_PR_START;
  class WDSP_PR_FIR_FILTER;
  class WDSP_PR_FIR_FILTER_LOAD;
  class WDSP_PR_DOWNCONVERSION;
  class WDSP_PR_TRIGGER_CONNECT;
  class WDSP_PR_TRIGGER_SOURCE_START;
  class WDSP_PR_TRIGGER_DELAY;
  class WDSP_PR_CONNECT;
  class WDSP_PR_POINTS;
  class WDSP_PR_UTP_AVERAGES;
  class WDSP_PR_LOOP_COUNT;
  class WDSP_PR_ENVELOPE_TRIGGER_EDGE;
  class WDSP_PR_ENVELOPE_TRIGGER_FILTER;
  class WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD;
  class WDSP_PR_CROSS_SEGMENT_STATUS;
  class WDSP_PR_TUNING_WORD;
  class WDSP_PR_MEASURE_DESCRIPTION;
  class WDSP_PR_SYNC_MODE;
  class WDSP_PR_CLOCK_PARAMS;

  //-------------------------------------------------------------------------------
  // struct Selection
  // Filled   in WDSP_PR_SELECTED_PATTERN_NAME::Write
  // Accessed in WDSP_PR_PREPARE::Validate and WDSP_PR_PREPARE::Write
  // Cleared  in WDSP_PR_INITIALIZE::Write
  // refCount set to 0 WDSP_PR_PREPARE::Write
  struct Selection {
    const Core::ResourceItem *resourceItemPtr;
    StringS pinSRecName;
    SITE site;
    unsigned short slot;
    int boardChannel;
    int segId;
    unsigned short instance;
    int pgid;
    StringS selectedName;
    unsigned refCount; // 0=invalid/unselected

    Selection() :
      resourceItemPtr(0), pinSRecName(UTL_VOID), site(NO_SITES), slot(0), boardChannel(-1), segId(-1), instance(0),
      selectedName(UTL_VOID),
      refCount(0) {
    }

    void Display(std::ostream &ostr = std::cout) const
    {
      ostr << "Selection {"
                << " *resourceItemPtr " << *resourceItemPtr
                << " pinSRecName " << pinSRecName
                << " site " << site
                << " slot " << slot
                << " boardChannel " << boardChannel
                << " segId " << segId
                << " instance " << instance
                << " pgid " << pgid
                << " selectedName " << selectedName
                << " refCount " << refCount
                << " }" << std::endl;
    }
  };
  typedef std::map<int, Selection> SelectionMap; // <chan resID, Selection>
  SelectionMap lastSelections;
  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  typedef std::map<unsigned short, Clk_Subsystem_Info> ClockInfoMap; // <slot, Clk_Subsystem_Info>
  ClockInfoMap prevClockInfoMap;

    class KayakTrigInfo { // Caching mechanism for Kayak trigger registers.  Used to eliminate kayak reg reads and minimize writes.
        // Kayak is on a CpiSpiBus interface.  Reads are about 15us each.  writes are about 2us each.  Compared to a typical posted write of 50ns.
        //  RFTTR performance project optimized to minimal trigger setup overhe
        int _numBoards;
        Cosmos::BitMask _trigIntRcv; // Represents the KAYAK-TRG_INT_RCV register across all boards (8bits per board).
        Cosmos::BitMask _trigExtRcv; // Represents the KAYAK-TRG_EXT_RCV register across all boards (8bits per board).
        std::vector<int> _syncLineCount;

        // Dynamic tables used in a setup.
        std::vector<int> _trgStartImage;
        std::vector<const Core::InstrumentInfo*> _activeBoards;

    public:
        enum { SyncLinesPerBoard = 8 };
        static KayakTrigInfo &get() { // Return singleton self.
            static KayakTrigInfo *self(new KayakTrigInfo); // Compiler assures one-time thread safe instantiation.
            return *self;
        }
        int calcMaskOffset(const Core::InstrumentInfo &iInfo) {
            return iInfo.getInstanceIndex() * SyncLinesPerBoard;
        }
        int calcSyncIndex(int line, const Core::InstrumentInfo &iInfo) {
            if (line < 0) return line;
            return (line%SyncLinesPerBoard) + calcMaskOffset(iInfo);
        }
        Cosmos::BitMask &trigIntRcvMask() { return _trigIntRcv; }
        Cosmos::BitMask &trigExtRcvMask() { return _trigExtRcv; }
        std::vector<int> &syncLineCount() { return _syncLineCount; }

        std::vector<int> &trigStartImage() { return _trgStartImage; }
        std::vector<const Core::InstrumentInfo*> &activeBoards()   { return _activeBoards;  }
        void clearSetup() {
            for(int i(_trgStartImage.size()); --i >= 0; _trgStartImage[i]=0);
            for(int i(_activeBoards.size());  --i >= 0; _activeBoards[i]=0);
        }
        
        void reset(const Core::InstrumentInfo &iInfo) { // Clear out all saved knowledge.
            int syncIdx(calcMaskOffset(iInfo));
            for(int i(SyncLinesPerBoard); --i >= 0; syncIdx++) {
                _trigIntRcv -=syncIdx;
                _trigExtRcv -=syncIdx;
                _syncLineCount[syncIdx]=0;
            }
        }
        void reset() { // Clear out all saved knowledge.
            _trigIntRcv =0;
            _trigExtRcv =0;
            for(int i(_syncLineCount.size()); --i >= 0; _syncLineCount[i]=0);
        }

    private:
        KayakTrigInfo(): _numBoards(1) {
            Core::Resource wdspRsrc("WDSP");
            if (wdspRsrc.any())
                _numBoards = wdspRsrc.getFirstResourceItem().getInstrTypeInfo().getInstrumentList().size();
            for(int i(_numBoards*SyncLinesPerBoard); --i >= 0; )
                _syncLineCount.push_back(0);
            for(int i(_numBoards); --i >= 0; ) {
                _trgStartImage.push_back(0);
                _activeBoards.push_back(0);
            }
        }
        ~KayakTrigInfo() { // Never actually deleted.
        }
    };

  //-------------------------------------------------------------------------------
  class WDSP_PR_SIM_OVERRANGE : public UTL_PROPERTY_BOOL_MUX_PM1D
  {
  public:
    WDSP_PR_SIM_OVERRANGE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int maxResourcesPerBucket, bool defaultValue, int maxResourcesPerChannel) :
      UTL_PROPERTY_BOOL_MUX_PM1D(property, flags, maxResourcesPerBucket, defaultValue, maxResourcesPerChannel)
    {}

    void Initialize(const utl_IPinML& pins);
  };

  //-------------------------------------------------------------------------------
  // No need for MUX as property cache is not used
  class WDSP_PR_SELECTED_PATTERN_NAME : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    WDSP_PR_SELECTED_PATTERN_NAME(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResources = 0, StringS init = "") :
      UTL_PROPERTY_STRING_PM1D(propertyId, usageFlags, maxResources, init)
    {}

    void Write(utl_IPinML const &pins, StringM1D const &value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_PREPARE : public UTL_PROPERTY_INT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_PREPARE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_INT_PINML(property, flags)
    {}

    bool Validate(const utl_IPinML& pins, const int& value) const;
    void Write(const utl_IPinML& pins, const int& value);
    void Init(int instance, const Core::Resource &rsrc);

  private:

    struct PR_PREPARE_Properties
    {
      PR_PREPARE_Properties()
      {
        DownconversionStatus = NULL;
        ConverterRate        = NULL;
        SampleRate           = NULL;
        DecimationRatio      = NULL;
        LoopCount            = NULL;
        FilterFrequency      = NULL;
        Points               = NULL;
        UTPAverages          = NULL;
        Carrier              = NULL;
        IFProp               = NULL;
        EnableUTPSync        = NULL;
        TriggerDelay         = NULL;
        EnvelopePowerHold        = NULL;
        EnvelopePowerRatio       = NULL;
        EnvelopePowerWindow      = NULL;
        EnvelopePowerSet         = NULL;
        EnvelopeTriggerEdge      = NULL;
        EnvelopeTriggerFilter    = NULL;
        EnvelopeTriggerThreshold = NULL;
        TriggerStatusEnvelope    = NULL;
        TriggerStatusStart       = NULL;
        CrossSegmentStatus       = NULL;
        TuningWord               = NULL;
        MeasureType              = NULL;
        Start                    = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *ConverterRate;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *SampleRate;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *DecimationRatio;
      WDSP_PR_LOOP_COUNT         *LoopCount;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *FilterFrequency;
      WDSP_PR_POINTS             *Points;
      WDSP_PR_UTP_AVERAGES       *UTPAverages;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *Carrier;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *IFProp;
      UTL_PROPERTY_BOOL_MUX_PM1D     *EnableUTPSync;
      WDSP_PR_TRIGGER_DELAY      *TriggerDelay;

      UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerHold;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerRatio;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerWindow;
      UTL_PROPERTY_BOOL_MUX_PM1D     *EnvelopePowerSet;
      WDSP_PR_ENVELOPE_TRIGGER_EDGE              *EnvelopeTriggerEdge;
      WDSP_PR_ENVELOPE_TRIGGER_FILTER            *EnvelopeTriggerFilter;
      WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD         *EnvelopeTriggerThreshold;
      UTL_PROPERTY_ENUM_MUX_PM1D<UTL::CONNECT_STATE> *TriggerStatusEnvelope;
      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE>      *TriggerStatusStart;
      WDSP_PR_CROSS_SEGMENT_STATUS               *CrossSegmentStatus;
      WDSP_PR_TUNING_WORD                        *TuningWord;
      WDSP_PR_MEASURE_DESCRIPTION                *MeasureType;
      WDSP_PR_START                              *Start;
    };
    PR_PREPARE_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_CLOCK_PARAMS : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_CLOCK_PARAMS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  private:

    struct PR_CLOCK_PARAMS_Properties
    {
      PR_CLOCK_PARAMS_Properties()
      {
        DownconversionStatus = NULL;
        ConverterRate        = NULL;
        SampleRate           = NULL;
        DecimationRatio      = NULL;
        Start                = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *ConverterRate;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *SampleRate;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *DecimationRatio;
      WDSP_PR_START                  *Start;
    };
    PR_CLOCK_PARAMS_Properties pr;
  };

  class WDSP_PR_DECIMATION_STAGES : public UTL_PROPERTY_STRUCT_PINML
  {
    public:
    WDSP_PR_DECIMATION_STAGES(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value) override;
  };

  //-------------------------------------------------------------------------------
  // WDSP_PR_CALC_CAPTURE_TIME
  //-------------------------------------------------------------------------------
  class WDSP_PR_CALC_CAPTURE_TIME : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    WDSP_PR_CALC_CAPTURE_TIME(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  typedef std::set<int> IsSweptSSet; // <instance>
  class WDSP_PR_TUNING_WORD : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_TUNING_WORD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    //  bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Init(int instance, const Core::Resource &rsrc);
    bool IsSweptS(int instance);

  private:
    // only hold instances of SweptS being enabled.
    // Cleared at beginning of ENABLE_SWEPTS_TASK
    IsSweptSSet isSweptSSet;

    struct PR_TUNING_WORD_Properties
    {
      PR_TUNING_WORD_Properties()
      {
        FirFilter = NULL;
      }
      WDSP_PR_FIR_FILTER  *FirFilter;
    };
    PR_TUNING_WORD_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
  {
  public:
    WDSP_PR_WAVEFORM(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT(property_id, description)
    {}

    bool Validate(const UTL_GENERIC_STRUCT& value) const;
    void Write(const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_INITIALIZE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_INT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const int& value);

  private:

    struct PR_INITIALIZE_Properties
    {
      PR_INITIALIZE_Properties()
      {
        SimOverRange          = NULL;
        ConverterRate         = NULL;
        SampleRate            = NULL;
        InvalidMeasureValue   = NULL;
        DecimationRatio       = NULL;
        Points                = NULL;
        UTPAverages           = NULL;
        LoopCount             = NULL;
        FilterFrequency       = NULL;
        SynchronizeDdc        = NULL;
        EnableUTPSync         = NULL;
        Start                 = NULL;
        FirFilter             = NULL;
        FirFilterLoad         = NULL;
        Downconversion        = NULL;
        TriggerConnect        = NULL;
        TriggerDelay          = NULL;
        Connect               = NULL;
        EnvelopePowerHold     = NULL;
        EnvelopePowerRatio    = NULL;
        EnvelopePowerSet      = NULL;
        EnvelopePowerWindow   = NULL;
        CrossSegmentStatus    = NULL;
        TuningWord            = NULL;
        Prepare               = NULL;
        ClockParams           = NULL;
     }
      WDSP_PR_SIM_OVERRANGE                  *SimOverRange;
      UTL_PROPERTY_FLOAT_MUX_PM1D            *ConverterRate;
      UTL_PROPERTY_FLOAT_MUX_PM1D            *SampleRate;
      UTL_PROPERTY_FLOAT_MUX_PM1D            *InvalidMeasureValue;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D         *DecimationRatio;
      WDSP_PR_POINTS                         *Points;
      WDSP_PR_UTP_AVERAGES                   *UTPAverages;
      WDSP_PR_LOOP_COUNT                     *LoopCount;
      UTL_PROPERTY_FLOAT_MUX_PM1D            *FilterFrequency;
      UTL_PROPERTY_BOOL_MUX_PM1D             *SynchronizeDdc;
      UTL_PROPERTY_BOOL_MUX_PM1D             *EnableUTPSync;
      WDSP_PR_START                          *Start;
      WDSP_PR_FIR_FILTER                     *FirFilter;
      WDSP_PR_FIR_FILTER_LOAD                *FirFilterLoad;
      WDSP_PR_DOWNCONVERSION                 *Downconversion;
      WDSP_PR_TRIGGER_CONNECT                *TriggerConnect;
      WDSP_PR_TRIGGER_DELAY                  *TriggerDelay;
      WDSP_PR_CONNECT                        *Connect;

      UTL_PROPERTY_UNSIGNED_MUX_PM1D         *EnvelopePowerHold;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D         *EnvelopePowerRatio;
      UTL_PROPERTY_BOOL_MUX_PM1D             *EnvelopePowerSet;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D         *EnvelopePowerWindow;
      WDSP_PR_CROSS_SEGMENT_STATUS           *CrossSegmentStatus;
      WDSP_PR_TUNING_WORD                    *TuningWord;
      WDSP_PR_PREPARE                        *Prepare;
      WDSP_PR_CLOCK_PARAMS                   *ClockParams;
    };
    PR_INITIALIZE_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_WAVEFORM_READ(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:

    struct PR_WAVEFORM_READ_Properties
    {
      PR_WAVEFORM_READ_Properties()
      {
        DownconversionStatus = NULL;
        LoopCount            = NULL;
        Points               = NULL;
        UTPAverages          = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      WDSP_PR_LOOP_COUNT         *LoopCount;
      WDSP_PR_POINTS             *Points;
      WDSP_PR_UTP_AVERAGES       *UTPAverages;
    };
    PR_WAVEFORM_READ_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    WDSP_PR_TIMEOUT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_FLOAT_S(propertyId, usageFlags, WDSP_TIMEOUT_DEF)
    {}

    void GetConstraints(double &mini, double &maxi) const
    {
      mini = 0.0;
      maxi = 120.0;
    }
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_WAVEFORM_DATA(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_FLOAT_PM2D(property, flags)
    {}

    void Read(const utl_IPinML& pins, FloatM2D& data);

  private:

    struct PR_WAVEFORM_DATA_Properties
    {
      PR_WAVEFORM_DATA_Properties()
      {
        DownconversionStatus = NULL;
        InvalidMeasureValue  = NULL;
        LoopCount            = NULL;
        UTPAverages          = NULL;
        SimOverRange         = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *InvalidMeasureValue;
      WDSP_PR_LOOP_COUNT         *LoopCount;
      WDSP_PR_UTP_AVERAGES       *UTPAverages;
      WDSP_PR_SIM_OVERRANGE      *SimOverRange;
    };
    PR_WAVEFORM_DATA_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_WAIT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) :
      UTL_PROPERTY_BOOL_PM1D(property, flags, resources, false)
    {}

    void Read(const utl_IPinML& pins, BoolM1D& wait);

  private:

    struct PR_WAIT_Properties
    {
      PR_WAIT_Properties()
      {
        Timeout = NULL;
      }
      WDSP_PR_TIMEOUT *Timeout;
    };
    PR_WAIT_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_START : public UTL_PROPERTY_INT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_START(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_INT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const int& value);
    bool IsXSegEnable(const int &slotNum) const; 
    void InitCache(const int &slotNum);
    bool IsUserXSegEnable(const int instance) const;

  private:

    struct PR_START_Properties
    {
      PR_START_Properties()
      {
        SimOverRange          = NULL;
        TriggerStatusStart    = NULL;
        TriggerSynclineStart  = NULL;
        TriggerStatusEnvelope = NULL;
        CrossSegmentStatus    = NULL;
        SyncMode              = NULL;
      }
      WDSP_PR_SIM_OVERRANGE                     *SimOverRange;
      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *TriggerStatusStart;
      UTL_PROPERTY_INT_MUX_PM1D                 *TriggerSynclineStart;
      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *TriggerStatusEnvelope;
      WDSP_PR_CROSS_SEGMENT_STATUS              *CrossSegmentStatus;
      WDSP_PR_SYNC_MODE                         *SyncMode;
    };
    PR_START_Properties pr;

    // cache per slot if xseg is enabled (doSync = true).
    // if xseg enable then bit_slot=1 for that slot.
    Cosmos::BitMask xsegEnableMask;  
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_STOP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    WDSP_PR_STOP(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_FIR_FILTER_LOAD : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    WDSP_PR_FIR_FILTER_LOAD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_FLOAT_PM2D(property, flags)
    {}

    void Write(const utl_IPinML& pins, const FloatM2D& data);
    void Init(int instance, const Core::Resource &rsrc);
  };

  //-------------------------------------------------------------------------------
  // Make this WRITE_CACHE for simplicity of knowing fir state.
  class WDSP_PR_FIR_FILTER : public UTL_PROPERTY_BOOL_MUX_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_FIR_FILTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, bool init, unsigned mux_num_paths) :
      UTL_PROPERTY_BOOL_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}

    void Write(const utl_IPinML& pins, const BoolM1D& data);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_OVERRANGE : public UTL_PROPERTY_BOOL_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_OVERRANGE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) :
      UTL_PROPERTY_BOOL_PM1D(property, flags, resources, false)
    {}

    void Read(const utl_IPinML& pins, BoolM1D& overrange);

  private:

    struct PR_OVERRANGE_Properties
    {
      PR_OVERRANGE_Properties()
      {
        SimOverRange = NULL;
      }
      WDSP_PR_SIM_OVERRANGE *SimOverRange;
    };
    PR_OVERRANGE_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_DOWNCONVERSION : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_DOWNCONVERSION(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Init(int instance, const Core::Resource &rsrc);

  private:
    struct PR_DOWNCONVERSION_Properties
    {
      PR_DOWNCONVERSION_Properties()
      {
        Carrier              = NULL;
        IFProp               = NULL;
        DownconversionStatus = NULL;
        ConverterRate        = NULL;
        DecimationRatio      = NULL;
      }

      UTL_PROPERTY_FLOAT_MUX_PM1D    *Carrier;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *IFProp;
      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *ConverterRate;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *DecimationRatio;
    };
    PR_DOWNCONVERSION_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_TRIGGER_CONNECT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags), isDMDx(WDSPSupport::reference().IsDmdx())
    {
    }

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void Init(int instance, const Core::Resource &rsrc);

  private:
    struct PR_TRIGGER_CONNECT_Properties
    {
      PR_TRIGGER_CONNECT_Properties()
      {
        TriggerStatusStart       = NULL;
        TriggerSyncrefStart      = NULL;
        TriggerSynclineStart     = NULL;
        EnvelopeTriggerFilter    = NULL;
        EnvelopeTriggerEdge      = NULL;
        EnvelopeTriggerThreshold = NULL;
        TriggerStatusEnvelope    = NULL;
      }

      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE>  *TriggerStatusStart;
      UTL_PROPERTY_STRING_MUX_PM1D               *TriggerSyncrefStart;
      UTL_PROPERTY_INT_MUX_PM1D                  *TriggerSynclineStart;
      WDSP_PR_ENVELOPE_TRIGGER_FILTER            *EnvelopeTriggerFilter;
      WDSP_PR_ENVELOPE_TRIGGER_EDGE              *EnvelopeTriggerEdge;
      WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD         *EnvelopeTriggerThreshold;
      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE>  *TriggerStatusEnvelope;

    };
    PR_TRIGGER_CONNECT_Properties pr;
    bool isDMDx;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_CONNECT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    void InitCache(int instance);

  private:
    struct PR_CONNECT_Properties
    {
      PR_CONNECT_Properties()
      {
        ConnectStateCOAX1 = NULL;
      }
      UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *ConnectStateCOAX1;
    };
    PR_CONNECT_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_POINTS : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_POINTS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, unsigned init, unsigned mux_num_paths) :
      UTL_PROPERTY_UNSIGNED_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}

    void GetConstraints(const utl_IPinML& pins, UnsignedM1D &mini, UnsignedM1D &maxi) const;
    void Init(int instance, const Core::Resource &rsrc);

  private:

    struct PR_POINTS_Properties
    {
      PR_POINTS_Properties()
      {
        DownconversionStatus = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D  *DownconversionStatus;
    };
    PR_POINTS_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
  {
  public:
    WDSP_PR_LOOP_COUNT(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, unsigned init, unsigned mux_num_paths) :
      UTL_PROPERTY_UNSIGNED_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}

    void Init(int instance, const Core::Resource &rsrc);
    void GetConstraints(unsigned &mini, unsigned &maxi) const
    {
      mini = MIN_LOOP_COUNTS;
      maxi = MAX_LOOP_COUNTS;
    }
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_UTP_AVERAGES : public UTL_PROPERTY_UNSIGNED_MUX_PM1D
  {
  public:
    WDSP_PR_UTP_AVERAGES(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, unsigned init, unsigned mux_num_paths) :
      UTL_PROPERTY_UNSIGNED_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}

    void Init(int instance, const Core::Resource &rsrc);
    void GetConstraints(unsigned &mini, unsigned &maxi) const
    {
      mini = MIN_UTP_AVERAGES;
      maxi = MAX_UTP_AVERAGES;
    }
    
    void Write(const utl_IPinML& pins, const UnsignedM1D& value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_TRIGGER_SOURCE_START : public UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_SOURCE>
  {
  public:
    WDSP_PR_TRIGGER_SOURCE_START(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, DSP_TRIGGER_SOURCE init, unsigned mux_num_paths) :
      UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_SOURCE>(property, flags,resources, init, mux_num_paths)
    {
      AddConstraint(WDSP_TRIGGER_SOURCE_START_DEF);
    }
  };

  class WDSP_PR_MEASURE_DESCRIPTION : public UTL_PROPERTY_STRING_MUX_PM1D
  {
  public:
    WDSP_PR_MEASURE_DESCRIPTION(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, StringS init, unsigned mux_num_paths) :
      UTL_PROPERTY_STRING_MUX_PM1D(property, flags,resources, init, mux_num_paths)
    {
    }
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_REGISTER : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    WDSP_PR_REGISTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_CAPTURE_STATUS : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    WDSP_PR_CAPTURE_STATUS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) : UTL_PROPERTY_STRUCT_PINML(property, flags) {}
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_GENERATE_TRIGGERS : public UTL_PROPERTY_INT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_GENERATE_TRIGGERS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_INT_PINML(property, flags)
    {}

    void Write (const utl_IPinML& pins, const int& value);

  private:

    struct PR_GENERATE_TRIGGERS_Properties
    {
      PR_GENERATE_TRIGGERS_Properties()
      {
        Start = NULL;
      }
      WDSP_PR_START *Start;
    };
    PR_GENERATE_TRIGGERS_Properties pr;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_TRIGGER_DELAY : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_TRIGGER_DELAY(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, double init, unsigned mux_num_paths) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}

    void Write(const utl_IPinML& pins, const FloatM1D& delay);
    void Write(int instance, const Core::Resource &rsrc, const Clk_Subsystem_Info& clkSubsystemInfo);
    void Init(int instance, const Core::Resource &rsrc);

    void GetConstraints(double &mini, double &maxi) const
    {
      mini = MIN_TRIGGER_DELAY;
      maxi = MAX_TRIGGER_DELAY;
    }

  private:
    bool WriteInternal(const Core::Resource &rsrc, double delay, const Clk_Subsystem_Info& clkSubsystemInfo);

    struct PR_TRIGGER_DELAY_Properties
    {
      PR_TRIGGER_DELAY_Properties()
      {
        DownconversionStatus = NULL;
        ConverterRate        = NULL;
        DecimationRatio      = NULL;
        Start                = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *ConverterRate;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *DecimationRatio;
      WDSP_PR_START                  *Start;
    };
    PR_TRIGGER_DELAY_Properties pr;
  };


  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // WDSP_PR_ENVELOPE_TRIGGER_EDGE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class WDSP_PR_ENVELOPE_TRIGGER_EDGE : public UTL_PROPERTY_ENUM_MUX_PM1D<UTL::DSP_TRIGGER_EVENT>
  {
  public:
    WDSP_PR_ENVELOPE_TRIGGER_EDGE(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, DSP_TRIGGER_EVENT init, unsigned mux_num_paths) :
      UTL_PROPERTY_ENUM_MUX_PM1D<DSP_TRIGGER_EVENT>(property, flags, resources, init, mux_num_paths)
    {
      AddConstraint(DSP_TRIGGER_RISING);
      AddConstraint(DSP_TRIGGER_FALLING);
    }
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // WDSP_PR_ENVELOPE_TRIGGER_FILTER
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class WDSP_PR_ENVELOPE_TRIGGER_FILTER : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    WDSP_PR_ENVELOPE_TRIGGER_FILTER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, double init, unsigned mux_num_paths) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD : public UTL_PROPERTY_FLOAT_MUX_PM1D
  {
  public:
    WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources, double init, unsigned mux_num_paths) :
      UTL_PROPERTY_FLOAT_MUX_PM1D(property, flags,resources, init, mux_num_paths) {}
  };

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // WDSP_PR_ENVELOPE_POWER
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  class WDSP_PR_ENVELOPE_POWER : public UTL_PROPERTY_FLOAT_PM1D
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
    struct PR_ENVELOPE_POWER_Properties
    {
      PR_ENVELOPE_POWER_Properties()
      {
        DownconversionStatus = NULL;
        EnvelopePowerWindow  = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerWindow;
    };
    PR_ENVELOPE_POWER_Properties pr;

  public:
    WDSP_PR_ENVELOPE_POWER(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int resources) :
      UTL_PROPERTY_FLOAT_PM1D(property, flags, resources, 0.0) {}
    void Read(const utl_IPinML& pins, FloatM1D& data);
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_CROSS_SEGMENT_STATUS : public UTL_PROPERTY_BOOL_MUX_PM1D
  {
  public:
    WDSP_PR_CROSS_SEGMENT_STATUS(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags, int maxResourcesPerBucket, bool defaultValue, int maxResourcesPerChannel) :
      UTL_PROPERTY_BOOL_MUX_PM1D(property, flags, maxResourcesPerBucket, defaultValue, maxResourcesPerChannel)
    {
      for(int instance(0); instance < maxResourcesPerBucket; ++instance) {
        WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus.push_back(WDSP_CROSS_SEGMENT_STATUS_DEF);
      }
    }

    void SetCache(unsigned instance, bool val)
    {
      WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance] = val;
    }

    bool GetCache(unsigned instance)
    {
      return (WDSP_DIG::WDSPConfigSupport::IsCrossSegmentStatus[instance]);
    }
  };


  //-------------------------------------------------------------------------------
  class WDSP_PR_SYNC_MODE : public UTL_PROPERTY_ENUM_PM1D<DSP_SYNC_MODE>
  {
    public:
      WDSP_PR_SYNC_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int max_chans) : UTL_PROPERTY_ENUM_PM1D<DSP_SYNC_MODE> (property_id, description, max_chans, DSP_SYNC_CHANNEL_ON)
      {
        AddConstraint(DSP_SYNC_CHANNEL_OFF);
        AddConstraint(DSP_SYNC_CHANNEL_ON);
      }
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_READ_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    WDSP_PR_READ_SETUP(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    bool Validate(const utl_IPinML& iPinsNotUsed, const UTL_GENERIC_STRUCT& valueNotUsed) const;
  };

  //-------------------------------------------------------------------------------
  class WDSP_PR_DATABUFF_READ : public UTL_PROPERTY_STRUCT_PINML
  {
    friend class ::WDSPDIG_DRIVER; // to assign pr
  public:
    WDSP_PR_DATABUFF_READ(UTL_DSP_PR property, UTL_PROPERTY_DESCRIPTION flags) :
      UTL_PROPERTY_STRUCT_PINML(property, flags)
    {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    struct PR_DATABUFF_READ_Properties
    {
      PR_DATABUFF_READ_Properties()
      {
        DownconversionStatus = NULL;
        InvalidMeasureValue  = NULL;
        LoopCount            = NULL;
        Points               = NULL;
        UTPAverages          = NULL;
      }

      UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus;
      UTL_PROPERTY_FLOAT_MUX_PM1D    *InvalidMeasureValue;
      WDSP_PR_LOOP_COUNT         *LoopCount;
      WDSP_PR_POINTS             *Points;
      WDSP_PR_UTP_AVERAGES       *UTPAverages;
    };
    PR_DATABUFF_READ_Properties pr;
  };

  //-------------------------------------------------------------------------------
  const Core::ResourceItem& GetSegmentFirstRsrcItem(const Core::ResourceItem& rsrcItem)
  {
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
      int resRelId = rsrcItem.getInstrRelativeId();
      int resItmIdx = (resRelId & ~0x3) + 1;
      const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
      return (*(instRsrcItmList[resItmIdx]));
    }
    return rsrcItem;
  }

  //-------------------------------------------------------------------------------
  // Get the instance of the other channel on this segment
  // Return -1 if the other instance is not known
  int GetOtherChannelInstance(int segId, int instance)
  {
    int otherChannelInstance(-1);
    auto segItr = segIdChannelsMap.find(segId);
    if (segItr != segIdChannelsMap.end()) {
      InstanceSet instanceSet = segItr->second;
      for(auto itr(instanceSet.begin()), etr(instanceSet.end()); itr != etr; ++itr) {
        if(*itr != instance) {
          otherChannelInstance = *itr;
          break;
        }
      }
    }
    return otherChannelInstance;
  }

  //-------------------------------------------------------------------------------
  const Core::ResourceItem& GetSegmentOtherChannelRsrcItem(const Core::ResourceItem& rsrcItem)
  {
    static const unsigned otherResItemIndices[] = { 3, 1, 7, 5 }; // FIXME add comment
    int rsrcNum = rsrcItem.getRsrcNum();
    if (rsrcNum != -1) {
      int resRelId = rsrcItem.getInstrRelativeId();
      if(resRelId < 8) {
        const Core::ResourceItemList &instRsrcItmList = rsrcItem.getInstrument().getResourceItemList();
        int resItmIdx = resRelId >> 1;
        return (*(instRsrcItmList[otherResItemIndices[resItmIdx]]));
      }
    }
    return rsrcItem;
  }

  //-------------------------------------------------------------------------------
  struct CrossSegmentSync
  {
    CrossSegmentSync(const Core::ResourceItem &rit, int boardChannel, bool isCpuTrig, int syncLine, bool doSync)
      : ritem(&rit), boardChannel(boardChannel), isCpuTrig(isCpuTrig), syncLine(syncLine), doSync(doSync)
    {
      allRsrcs |= rit;
    }

    const Core::ResourceItem *ritem;
    Core::Resource allRsrcs;
    int boardChannel;
    bool isCpuTrig;
    int syncLine;
    bool doSync;
  };
  typedef std::map<unsigned, CrossSegmentSync> CrossSegmentSyncMap; // first=slot

  //-------------------------------------------------------------------------------
  void DisplayDebugLocationIfEnabled()
  {

    // If Debug is active and the file locations haven't been displayed then display them.
    // If Debug is not active then reset the dispalyed flag.

    static bool isLocationDisplayed(false);

    wdspDbgMgr.refresh();
    if (wdspDbgMgr.isDebugActive()) {
      if (!isLocationDisplayed) {
        std::cout << "WDSPDebugManager Log File Location: " << wdspDbgMgr.getLogFileLocation() << std::endl;
        std::cout << "WDSPDebugManager Debug File Location: " << wdspDbgMgr.getDebugFileLocation() << std::endl;
        isLocationDisplayed = true;
      }
    }
    else {
      isLocationDisplayed = false;
    }
  }

  //-------------------------------------------------------------------------------
  // End SUPPORTED PROPERTY Implementations
  //-------------------------------------------------------------------------------

} // namespace

//-------------------------------------------------------------------------------
// WDSPDIG_DRIVER
//-------------------------------------------------------------------------------

int WDSPDIG_DRIVER::hwType(0);

//-------------------------------------------------------------------------------
// constructor creates single object
WDSPDIG_DRIVER::WDSPDIG_DRIVER() :
  UTL_DRIVER(UTL_DRIVER_NAME_WDSP_DIG, "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL),
  _diag(false)
{
  wdspDbgMgr.WDSP_DEBUG("WDSPDIG_DRIVER::WDSPDIG_DRIVER()");

  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_HWTYPE_WDSP_DIG);
  new NAMEDBUFFER_PERPIN_DRIVER(UTL_DRIVER_NAME_WDSP_DIG, GetHWTypeFilter()); // auto add itself as plugin physical idriver
}

//-------------------------------------------------------------------------------
void WDSPDIG_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config) or unsupported tester type
  // BoardIDs is defined in the driver base class
  if(testerType.compare("Xseries") == 0) {
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_WDSP_DIG);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_WDSP);
  }
  else if(testerType.compare("PHX") == 0) {
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_BOARD_NAME_PHX_WDSP);
  }
}

//-------------------------------------------------------------------------------
void WDSPDIG_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  wdspDbgMgr.WDSP_DEBUG("WDSPDIG_DRIVER::Initialize() mode = %u", mode);

  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  _diag = UTL_DRIVER_MANAGER::IsUDSProgram();  // Determine test program type.

  isSimMode = Core::TesterBusIf().isSimMode();

  // Tell the support lib about wdsp environments
  WDSPSupport::reference().EnableSwitchDelay(enableWdspSwitchDelay);

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptors
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DSP_DESCRIPTOR(UTL_HWTYPE_WDSP_DIG, WDSP_DIG::MAX_CHANNELS_PER_BOARD, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL, 1 /*channel offset*/, EVc_AnalogPin));

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;

    if (testerType.compare("Xseries") == 0) {
      boardInfo.BoardName    = UTL_BOARD_NAME_WDSP_DIG;
      boardInfo.PartNumber   = UTL_INSTRUMENT_PARTNUM_WDSP_DIG;  // WDSP_DIG
      rsrc->AddHardwareType(hwType, boardInfo);
      boardInfo.BoardName    = UTL_BOARD_NAME_WDSP;
      boardInfo.PartNumber   = UTL_INSTRUMENT_PARTNUM_WDSP;  // WDSP
      rsrc->AddHardwareType(hwType, boardInfo);
    } else if (testerType.compare("PHX") == 0) {
      boardInfo.BoardName    = UTL_BOARD_NAME_PHX_WDSP;
      boardInfo.PartNumber   = UTL_INSTRUMENT_PARTNUM_PHX_WDSP;  // PHX_WDSP
      rsrc->AddHardwareType(hwType, boardInfo);
    }
   

    rsrc->SetPrefix("DIG");

    std::vector<std::string> suffixes;
    suffixes.push_back("A");
    suffixes.push_back("B");
    rsrc->SetSuffixes(suffixes);

    RegisterResource(rsrc);
  }

  waveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  Core::Resource wdspdRsrcs("WDSPDIG");
  int const numWDSPRsrc(wdspdRsrcs.getArraySize());
#if 0
  // This algorithm does not work when a mixture of WDSP instruments is in the configuration, e.g. WDSP-1801 + WDSP-1817
  // The getInstrTypeInfo() returns NullInstrTypeInfo, getInstrumentList() is empty and size() returns 0.
  int const numWDSP(wdspdRsrcs.getInstrTypeInfo().getInstrumentList().size());
  int const maxResourcesPerBucket(wdspdRsrcs.getInstrTypeInfo().getInstrumentList().size() * WDSP_DIG::MAX_RESOURCES_PER_BOARD);
#else
  // WDSP is supported in PAx (single bucket system)
  // FIXME The maxResourcesPerBucket determination will need to evolve when multiple bucket system support is required
  int const numWDSP(numWDSPRsrc / WDSP_DIG::MAX_RESOURCES_PER_BOARD);
  int const maxResourcesPerBucket(numWDSP * WDSP_DIG::MAX_RESOURCES_PER_BOARD);
#endif

  std::stringstream infoStream;
  infoStream << "BoardName:" << UTL_BOARD_NAME_WDSP_DIG << "; PartNumber:" << UTL_INSTRUMENT_PARTNUM_WDSP_DIG
             << "; resources: " << wdspdRsrcs;
#ifdef WDSP_DEBUG_DRIVER_INIT
  infoStream << endl << "WDSPDIG_DRIVER::Initialize(): numWDSPRsrc = " << numWDSPRsrc << ", numWDSP = " << numWDSP << ", maxResourcesPerBucket = " << maxResourcesPerBucket;
#endif
  wdspDbgMgr.WDSP_LOG(infoStream.str().c_str());

  // Create FIR_FILTER cache to be used by FIR_FILTER properties
  FirFilterCoeffs::CreateFirFilterCoeffs(maxResourcesPerBucket);

  // Register properties here.
  // Because WDSP is an Xseries based ICPI instrument, all properties must register with the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS.
  // This is because Xseries Bus Sequencer support does not currently work for ICPI instruments (the sequencer is in the SSBA but the ICPI instrument commands don't go thru the SSBA).
  // If the Xseries bus sequencer is fixed to work for ICPI instruments, then
  // properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
  // performing the read so that bus sequences will not be precluded from using the property with WDSP resources. Methods that depend
  // on Status Poller reads are allowed to be used in bus sequences.

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props
  // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexer until SPR 155663 is fixed.
  // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.

  //-------------------------------------------------------------------------------
  // Property modes
  UTL_PROPERTY_DESCRIPTION CACHE              = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ |                              UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION CACHE_VALID        = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ                                                              | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION READ               = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
//UTL_PROPERTY_DESCRIPTION READ_VALID         = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE |                             UTL_PROPERTY_WITHOUT_CACHE                                 | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
//UTL_PROPERTY_DESCRIPTION READ_WRITE         = UTL_PROPERTY_DESCRIPTION(                                                         UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION WRITE              = UTL_PROPERTY_DESCRIPTION(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION WRITE_VALID        = UTL_PROPERTY_DESCRIPTION(                             UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE                                 | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION WRITE_CACHE        = UTL_PROPERTY_DESCRIPTION(                             UTL_PROPERTY_WITHOUT_READ |                              UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION WRITE_VALID_CACHE  = UTL_PROPERTY_DESCRIPTION(                             UTL_PROPERTY_WITHOUT_READ                                                              | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION VALID              = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE                                 | UTL_PROPERTY_WITHOUT_GLOBAL_SS);
  UTL_PROPERTY_DESCRIPTION NO_SUPPORT         = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS);

  UTL_PROPERTY_DESCRIPTION CACHE_NON_CONST_CONSTRAINTS = UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS);

  //-------------------------------------------------------------------------------
  // Instantiate but do not Register local CACHE properties. Save in LocalPropertyPointers for initialization.
  WDSP_PR_SIM_OVERRANGE        *SimOverRange       = new WDSP_PR_SIM_OVERRANGE        (DSP_PR_LOCAL, CACHE, maxResourcesPerBucket, WDSP_SIM_OVERRANGE_DEF,         WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  LocalPropertyPointers.push_back(SimOverRange);

  WDSP_PR_CROSS_SEGMENT_STATUS *CrossSegmentStatus = new WDSP_PR_CROSS_SEGMENT_STATUS (DSP_PR_LOCAL, CACHE, maxResourcesPerBucket, WDSP_CROSS_SEGMENT_STATUS_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  LocalPropertyPointers.push_back(CrossSegmentStatus);

  //-------------------------------------------------------------------------------
  // Instantiate and Register ENUM CACHE properties
  UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *TriggerStatusStart    = new UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> (UTL_DSP_PR_TRIGGER_STATUS_START,    CACHE, maxResourcesPerBucket, WDSP_TRIGGER_STATUS_START_DEF,    WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *ConnectStateCOAX1     = new UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> (UTL_DSP_PR_CONNECT_STATE_COAX1,     CACHE, maxResourcesPerBucket, WDSP_CONNECT_STATE_COAX1_DEF,     WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> *TriggerStatusEnvelope = new UTL_PROPERTY_ENUM_MUX_PM1D<CONNECT_STATE> (UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE, CACHE, maxResourcesPerBucket, WDSP_TRIGGER_STATUS_ENVELOPE_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  //-------------------------------------------------------------------------------
  // Instantiate and Register CACHE properties
  UTL_PROPERTY_FLOAT_MUX_PM1D    *ConverterRate        = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_CONVERTER_RATE,         CACHE, maxResourcesPerBucket, WDSP_CONVERTER_RATE_DEF,         WDSP_DIG::MAX_RESOURCES_PER_BOARD);

  UTL_PROPERTY_INT_MUX_PM1D      *TriggerSynclineStart = new UTL_PROPERTY_INT_MUX_PM1D      (UTL_DSP_PR_TRIGGER_SYNCLINE_START, CACHE, maxResourcesPerBucket, WDSP_TRIGGER_SYNCLINE_START_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_BOOL_MUX_PM1D     *DownconversionStatus = new UTL_PROPERTY_BOOL_MUX_PM1D     (UTL_DSP_PR_DOWNCONVERSION_STATUS,  CACHE, maxResourcesPerBucket, WDSP_DOWNCONVERSION_STATUS_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_BOOL_MUX_PM1D     *EnableUTPSync        = new UTL_PROPERTY_BOOL_MUX_PM1D     (UTL_DSP_PR_ENABLE_UTP_SYNC,        CACHE, maxResourcesPerBucket, WDSP_ENABLE_UTP_SYNC_DEF,        WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_BOOL_MUX_PM1D     *SynchronizeDdc       = new UTL_PROPERTY_BOOL_MUX_PM1D     (UTL_DSP_PR_SYNCHRONIZE_DDC,        CACHE, maxResourcesPerBucket, WDSP_SYNCHRONIZE_DDC_DEF,        WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_FLOAT_MUX_PM1D    *SampleRate           = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_SAMPLE_RATE,            CACHE, maxResourcesPerBucket, WDSP_SAMPLE_RATE_DEF,            WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_FLOAT_MUX_PM1D    *InvalidMeasureValue  = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_INVALID_MEASURE_VALUE,  CACHE, maxResourcesPerBucket, WDSP_INVALID_MEASURE_VALUE_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_FLOAT_MUX_PM1D    *Carrier              = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_CARRIER,                CACHE, maxResourcesPerBucket, WDSP_CARRIER_DEF,                WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_FLOAT_MUX_PM1D    *IFProp               = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_IF,                     CACHE, maxResourcesPerBucket, WDSP_IF_DEF,                     WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_STRING_MUX_PM1D   *TriggerSyncrefStart  = new UTL_PROPERTY_STRING_MUX_PM1D   (UTL_DSP_PR_TRIGGER_SYNCREF_START,  CACHE, maxResourcesPerBucket, WDSP_TRIGGER_SYNCREF_START_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *DecimationRatio      = new UTL_PROPERTY_UNSIGNED_MUX_PM1D (UTL_DSP_PR_DECIMATION_RATIO,       CACHE, maxResourcesPerBucket, WDSP_decimationRatioS_DEF,       WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_FLOAT_MUX_PM1D    *FilterFrequency      = new UTL_PROPERTY_FLOAT_MUX_PM1D    (UTL_DSP_PR_FILTER_FREQUENCY,       CACHE, maxResourcesPerBucket, WDSP_FILTER_FREQUENCY_DEF,       WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerHold    = new UTL_PROPERTY_UNSIGNED_MUX_PM1D     (UTL_DSP_PR_ENVELOPE_POWER_HOLD,    CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_POWER_HOLD_DEF,   WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerRatio   = new UTL_PROPERTY_UNSIGNED_MUX_PM1D     (UTL_DSP_PR_ENVELOPE_POWER_RATIO,   CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_POWER_RATIO_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_BOOL_MUX_PM1D     *EnvelopePowerSet     = new UTL_PROPERTY_BOOL_MUX_PM1D         (UTL_DSP_PR_ENVELOPE_POWER_SET,     CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_POWER_SET_DEF,    WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *EnvelopePowerWindow  = new UTL_PROPERTY_UNSIGNED_MUX_PM1D     (UTL_DSP_PR_ENVELOPE_POWER_WINDOW,  CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_POWER_WINDOW_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_MEASURE_DESCRIPTION    *MeasureType          = new WDSP_PR_MEASURE_DESCRIPTION       (UTL_DSP_PR_MEASURE_DESCRIPTION,     CACHE, maxResourcesPerBucket, NULL,           WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  WDSP_PR_ENVELOPE_TRIGGER_FILTER *EnvelopeTriggerFilter       = new WDSP_PR_ENVELOPE_TRIGGER_FILTER    (UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER,    CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_TRIGGER_FILTER_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD *EnvelopeTriggerThreshold = new WDSP_PR_ENVELOPE_TRIGGER_THRESHOLD (UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD, CACHE, maxResourcesPerBucket, WDSP_ENVELOPE_TRIGGER_THRESHOLD_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  WDSP_PR_SYNC_MODE              *SyncMode             = new WDSP_PR_SYNC_MODE                  (UTL_DSP_PR_SYNC_MODE,              CACHE, maxResourcesPerBucket);

  //-------------------------------------------------------------------------------
  // Instantiate and Register CACHE_VALID properties
  WDSP_PR_TRIGGER_SOURCE_START   *TriggerSourceStart   = new WDSP_PR_TRIGGER_SOURCE_START (UTL_DSP_PR_TRIGGER_SOURCE_START,   CACHE_VALID, maxResourcesPerBucket, WDSP_TRIGGER_SOURCE_START_DEF,  WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_LOOP_COUNT             *LoopCount            = new WDSP_PR_LOOP_COUNT           (UTL_DSP_PR_LOOP_COUNT,             CACHE_VALID, maxResourcesPerBucket, WDSP_LOOP_COUNT_DEF,            WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_UTP_AVERAGES           *UTPAverages          = new WDSP_PR_UTP_AVERAGES         (UTL_DSP_PR_UTP_AVERAGES,           WRITE_VALID_CACHE, maxResourcesPerBucket, WDSP_UTP_AVERAGES_DEF,          WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_TIMEOUT                *Timeout              = new WDSP_PR_TIMEOUT              (UTL_DSP_PR_TIMEOUT,                CACHE_VALID);
  WDSP_PR_ENVELOPE_TRIGGER_EDGE  *EnvelopeTriggerEdge  = new WDSP_PR_ENVELOPE_TRIGGER_EDGE(UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,  CACHE_VALID, maxResourcesPerBucket, WDSP_ENVELOPE_TRIGGER_EDGE_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  //-------------------------------------------------------------------------------
  // Instantiate and Register CACHE_NON_CONST_CONSTRAINTS properties
  WDSP_PR_POINTS                 *Points               = new WDSP_PR_POINTS  (UTL_DSP_PR_POINTS, CACHE_NON_CONST_CONSTRAINTS, maxResourcesPerBucket, WDSP_POINTS_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);

  RegisterProperty(TriggerStatusStart);
  RegisterProperty(TriggerSourceStart);
  RegisterProperty(ConverterRate);
  RegisterProperty(TriggerSynclineStart);
  RegisterProperty(DownconversionStatus);
  RegisterProperty(EnableUTPSync);
  RegisterProperty(SynchronizeDdc);
  RegisterProperty(SampleRate);
  RegisterProperty(InvalidMeasureValue);
  RegisterProperty(Carrier);
  RegisterProperty(IFProp);
  RegisterProperty(TriggerSyncrefStart);
  RegisterProperty(DecimationRatio);
  RegisterProperty(LoopCount);
  RegisterProperty(MeasureType);
  RegisterProperty(Points);
  RegisterProperty(FilterFrequency);
  RegisterProperty(UTPAverages);
  RegisterProperty(Timeout);
  RegisterProperty(ConnectStateCOAX1);
  RegisterProperty(EnvelopePowerHold);
  RegisterProperty(EnvelopePowerRatio);
  RegisterProperty(EnvelopePowerSet);
  RegisterProperty(EnvelopePowerWindow);
  RegisterProperty(EnvelopeTriggerEdge);
  RegisterProperty(EnvelopeTriggerFilter);
  RegisterProperty(EnvelopeTriggerThreshold);
  RegisterProperty(TriggerStatusEnvelope);
  RegisterProperty(SyncMode);

  //-------------------------------------------------------------------------------
  // Instantiate and Register VALID properties
  UTL_PROPERTY_ENUM_PM1D<DSP_CONVERTER_SELECTION> *ConverterSelection = new UTL_PROPERTY_ENUM_PM1D<DSP_CONVERTER_SELECTION>(UTL_DSP_PR_CONVERTER_SELECTION, VALID, 0, DSP_CONVERTER_AUTO, indexerDef, {DSP_CONVERTER_AUTO});
  WDSP_PR_READ_SETUP                              *ReadSetup          = new WDSP_PR_READ_SETUP                             (UTL_DSP_PR_READ_SETUP,          VALID);
  UTL_PROPERTY_ENUM_PM1D<DSP_FILTER_TYPE>         *FilterType         = new UTL_PROPERTY_ENUM_PM1D<DSP_FILTER_TYPE>        (UTL_DSP_PR_FILTER,              VALID, 0, DSP_FILTER_BYPASS, indexerDef, {DSP_FILTER_BYPASS, DSP_FILTER_LOW_PASS}); // allow DSP_FILTER_LOW_PASS so redddragon can program it's LOW_PASS filter

  RegisterProperty(ConverterSelection);
  RegisterProperty(ReadSetup);
  RegisterProperty(FilterType);

  //-------------------------------------------------------------------------------
  // Instantiate and Register WRITE properties
  WDSP_PR_SELECTED_PATTERN_NAME *SelectedPatternName = new WDSP_PR_SELECTED_PATTERN_NAME (UTL_DSP_PR_SELECTED_PATTERN_NAME, WRITE);
  WDSP_PR_INITIALIZE            *Initialize          = new WDSP_PR_INITIALIZE            (UTL_DSP_PR_INITIALIZE,            WRITE);
  WDSP_PR_TUNING_WORD           *TuningWord          = new WDSP_PR_TUNING_WORD           (UTL_DSP_PR_TUNING_WORD,           WRITE_VALID);
  WDSP_PR_PREPARE               *Prepare             = new WDSP_PR_PREPARE               (UTL_DSP_PR_PREPARE,               WRITE_VALID);
  WDSP_PR_WAVEFORM              *Waveform            = new WDSP_PR_WAVEFORM              (UTL_DSP_PR_WAVEFORM,              WRITE_VALID);
  WDSP_PR_WAVEFORM_READ         *WaveformRead        = new WDSP_PR_WAVEFORM_READ         (UTL_DSP_PR_WAVEFORM_READ,         WRITE_VALID);
  WDSP_PR_START                 *Start               = new WDSP_PR_START                 (UTL_DSP_PR_START,                 WRITE);
  WDSP_PR_STOP                  *Stop                = new WDSP_PR_STOP                  (UTL_DSP_PR_STOP,                  WRITE);
  WDSP_PR_FIR_FILTER            *FirFilter           = new WDSP_PR_FIR_FILTER            (UTL_DSP_PR_FIR_FILTER,            WRITE_CACHE, maxResourcesPerBucket, WDSP_FIR_FILTER_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_FIR_FILTER_LOAD       *FirFilterLoad       = new WDSP_PR_FIR_FILTER_LOAD       (UTL_DSP_PR_FIR_FILTER_LOAD,       WRITE);
  WDSP_PR_DOWNCONVERSION        *Downconversion      = new WDSP_PR_DOWNCONVERSION        (UTL_DSP_PR_DOWNCONVERSION,        WRITE);
  WDSP_PR_TRIGGER_CONNECT       *TriggerConnect      = new WDSP_PR_TRIGGER_CONNECT       (UTL_DSP_PR_TRIGGER_CONNECT,       WRITE_VALID);
  WDSP_PR_TRIGGER_DELAY         *TriggerDelay        = new WDSP_PR_TRIGGER_DELAY         (UTL_DSP_PR_TRIGGER_DELAY,         WRITE_VALID_CACHE, maxResourcesPerBucket, WDSP_TRIGGER_DELAY_DEF, WDSP_DIG::MAX_RESOURCES_PER_CHANNEL);
  WDSP_PR_CONNECT               *Connect             = new WDSP_PR_CONNECT               (UTL_DSP_PR_CONNECT,               WRITE_VALID);
  WDSP_PR_REGISTER              *RegisterAccess      = new WDSP_PR_REGISTER              (UTL_DSP_PR_REGISTER,              WRITE_VALID);
  WDSP_PR_GENERATE_TRIGGERS     *GenerateTriggers    = new WDSP_PR_GENERATE_TRIGGERS     (UTL_DSP_PR_GENERATE_TRIGGERS,     WRITE);
  WDSP_PR_CAPTURE_STATUS        *CaptureStatus       = new WDSP_PR_CAPTURE_STATUS        (UTL_DSP_PR_CAPTURE_STATUS,        WRITE);
  WDSP_PR_CLOCK_PARAMS          *ClockParams         = new WDSP_PR_CLOCK_PARAMS          (UTL_DSP_PR_CLOCK_PARAMS,          WRITE);
  WDSP_PR_CALC_CAPTURE_TIME     *CalcCaptureTime     = new WDSP_PR_CALC_CAPTURE_TIME     (UTL_DSP_PR_CALC_CAPTURE_TIME,     WRITE);
  WDSP_PR_DATABUFF_READ         *DatabuffRead        = new WDSP_PR_DATABUFF_READ         (UTL_DSP_PR_DATABUFF_READ,         WRITE);

  RegisterProperty(SelectedPatternName);
  RegisterProperty(Initialize);
  RegisterProperty(TuningWord);
  RegisterProperty(Prepare);
  RegisterProperty(Waveform);
  RegisterProperty(WaveformRead);
  RegisterProperty(Start);
  RegisterProperty(Stop);
  RegisterProperty(FirFilter);
  RegisterProperty(FirFilterLoad);
  RegisterProperty(Downconversion);
  RegisterProperty(TriggerConnect);
  RegisterProperty(TriggerDelay);
  RegisterProperty(Connect);
  RegisterProperty(RegisterAccess);
  RegisterProperty(GenerateTriggers);
  RegisterProperty(CaptureStatus);
  RegisterProperty(ClockParams);
  RegisterProperty(CalcCaptureTime);
  RegisterProperty(DatabuffRead);

  //-------------------------------------------------------------------------------
  // Instantiate and Register READ properties
  WDSP_PR_WAVEFORM_DATA  *WaveformData  = new WDSP_PR_WAVEFORM_DATA (UTL_DSP_PR_WAVEFORM_DATA, READ);
  WDSP_PR_WAIT           *Wait          = new WDSP_PR_WAIT          (UTL_DSP_PR_WAIT,          READ,  maxResourcesPerBucket);
  WDSP_PR_OVERRANGE      *Overrange     = new WDSP_PR_OVERRANGE     (UTL_DSP_PR_OVERRANGE_FLAG,READ,  maxResourcesPerBucket);
  WDSP_PR_ENVELOPE_POWER *EnvelopePower = new WDSP_PR_ENVELOPE_POWER(UTL_DSP_PR_ENVELOPE_POWER,READ,  maxResourcesPerBucket);
  WDSP_PR_DECIMATION_STAGES *DecimationStages = new WDSP_PR_DECIMATION_STAGES(UTL_DSP_PR_DECIMATION_STAGES, READ);

  RegisterProperty(WaveformData);
  RegisterProperty(Wait);
  RegisterProperty(Overrange);
  RegisterProperty(EnvelopePower);
  RegisterProperty(DecimationStages);

  //-------------------------------------------------------------------------------
  // Instantiate and Register NO_SUPPORT properties
  RegisterProperty(new UTL_PROPERTY_STRUCT_PINML                  (UTL_DSP_PR_SAMPLE_CLOCK,           NO_SUPPORT));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_REF>      (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, NO_SUPPORT, 0, DSP_CLOCK_REF_AUTO));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>   (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,    NO_SUPPORT, 0, DSP_CLOCK_INTERNAL));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_FILTER_TYPE>    (UTL_DSP_PR_BAND_REJECT_FILTER,     NO_SUPPORT, 0, DSP_FILTER_BYPASS));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>         (UTL_DSP_PR_CONFIGURATION,          NO_SUPPORT, 0, DSP_CONFIG_DIRECT));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX1,     NO_SUPPORT, 0, DSP_MODE_SE));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX2,     NO_SUPPORT, 0, DSP_MODE_SE));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX3,     NO_SUPPORT, 0, DSP_MODE_SE));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>   (UTL_DSP_PR_CONNECT_MODE_COAX4,     NO_SUPPORT, 0, DSP_MODE_SE));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>      (UTL_DSP_PR_CONNECT_STATE_COAX2,    NO_SUPPORT, 0, CONNECT_OFF));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>      (UTL_DSP_PR_CONNECT_STATE_COAX3,    NO_SUPPORT, 0, CONNECT_OFF));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>      (UTL_DSP_PR_CONNECT_STATE_COAX4,    NO_SUPPORT, 0, CONNECT_OFF));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>       (UTL_DSP_PR_FUNCTION,               NO_SUPPORT, 0, DSP_FUNCTION_AC));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>     (UTL_DSP_PR_RESOLUTION,             NO_SUPPORT, 0, DSP_RESOLUTION_HS));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>  (UTL_DSP_PR_TRIGGER_EVENT_START,    NO_SUPPORT, 0, DSP_TRIGGER_RISING));
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_SAMPLES_PER_POINT,      NO_SUPPORT, 0, 1));
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_DECIMATION_RATIO_READ,  NO_SUPPORT, 0, 1));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_DUT_IMPEDANCE,          NO_SUPPORT, 0, 0.0));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_IF_READ,                NO_SUPPORT, 0, 0.0));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D                    (UTL_DSP_PR_CARRIER_READ,           NO_SUPPORT, 0, 0.0));
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_LOW_PRECISION_MODE,     NO_SUPPORT, 0, false));
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D                     (UTL_DSP_PR_LOW_SAMPLING_MODE,      NO_SUPPORT, 0, false));
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D                 (UTL_DSP_PR_FIR_FILTER_SAMPLES,     NO_SUPPORT, 0, FIR_FILTER_SAMPLES));

#if 0  // FIXME WDSPDIG does not currently have any customization of GDT panels
  // Register the GDT instrument for WDSPDIG
  RegisterGDTInstrument(new WDSPDIG_GDT_Instrument(hwType));
#endif

  //-------------------------------------------------------------------------------
  // Update private property pointers
  Prepare->pr.DownconversionStatus      = DownconversionStatus;
  Prepare->pr.ConverterRate             = ConverterRate;
  Prepare->pr.SampleRate                = SampleRate;
  Prepare->pr.DecimationRatio           = DecimationRatio;
  Prepare->pr.LoopCount                 = LoopCount;
  Prepare->pr.FilterFrequency           = FilterFrequency;
  Prepare->pr.Points                    = Points;
  Prepare->pr.UTPAverages               = UTPAverages;
  Prepare->pr.Carrier                   = Carrier;
  Prepare->pr.IFProp                    = IFProp;
  Prepare->pr.EnableUTPSync             = EnableUTPSync;
  Prepare->pr.TriggerDelay              = TriggerDelay;
  Prepare->pr.EnvelopePowerHold         = EnvelopePowerHold;
  Prepare->pr.EnvelopePowerRatio        = EnvelopePowerRatio;
  Prepare->pr.EnvelopePowerWindow       = EnvelopePowerWindow;
  Prepare->pr.EnvelopePowerSet          = EnvelopePowerSet;
  Prepare->pr.EnvelopeTriggerFilter     = EnvelopeTriggerFilter;
  Prepare->pr.EnvelopeTriggerEdge       = EnvelopeTriggerEdge;
  Prepare->pr.TriggerStatusEnvelope     = TriggerStatusEnvelope;
  Prepare->pr.TriggerStatusStart        = TriggerStatusStart;
  Prepare->pr.EnvelopeTriggerThreshold  = EnvelopeTriggerThreshold;
  Prepare->pr.CrossSegmentStatus        = CrossSegmentStatus;
  Prepare->pr.TuningWord                = TuningWord;
  Prepare->pr.MeasureType               = MeasureType;
  Prepare->pr.Start                     = Start;

  WaveformRead->pr.DownconversionStatus = DownconversionStatus;
  WaveformRead->pr.LoopCount            = LoopCount;
  WaveformRead->pr.Points               = Points;
  WaveformRead->pr.UTPAverages          = UTPAverages;

  WaveformData->pr.DownconversionStatus = DownconversionStatus;
  WaveformData->pr.InvalidMeasureValue  = InvalidMeasureValue;
  WaveformData->pr.LoopCount            = LoopCount;
  WaveformData->pr.UTPAverages          = UTPAverages;
  WaveformData->pr.SimOverRange         = SimOverRange;

  Wait->pr.Timeout                      = Timeout;

  Start->pr.SimOverRange                = SimOverRange;
  Start->pr.TriggerStatusStart          = TriggerStatusStart;
  Start->pr.TriggerSynclineStart        = TriggerSynclineStart;
  Start->pr.TriggerStatusEnvelope       = TriggerStatusEnvelope;
  Start->pr.CrossSegmentStatus          = CrossSegmentStatus;
  Start->pr.SyncMode                    = SyncMode;

  TuningWord->pr.FirFilter              = FirFilter;

  Initialize->pr.SimOverRange           = SimOverRange;
  Initialize->pr.ConverterRate          = ConverterRate;
  Initialize->pr.SampleRate             = SampleRate;
  Initialize->pr.InvalidMeasureValue    = InvalidMeasureValue;
  Initialize->pr.DecimationRatio        = DecimationRatio;
  Initialize->pr.Points                 = Points;
  Initialize->pr.FilterFrequency        = FilterFrequency;
  Initialize->pr.UTPAverages            = UTPAverages;
  Initialize->pr.LoopCount              = LoopCount;
  Initialize->pr.SynchronizeDdc         = SynchronizeDdc;
  Initialize->pr.EnableUTPSync          = EnableUTPSync;
  Initialize->pr.Start                  = Start;
  Initialize->pr.FirFilter              = FirFilter;
  Initialize->pr.FirFilterLoad          = FirFilterLoad;
  Initialize->pr.Downconversion         = Downconversion;
  Initialize->pr.TriggerConnect         = TriggerConnect;
  Initialize->pr.TriggerDelay           = TriggerDelay;
  Initialize->pr.Connect                = Connect;
  Initialize->pr.EnvelopePowerHold      = EnvelopePowerHold;
  Initialize->pr.EnvelopePowerRatio     = EnvelopePowerRatio;
  Initialize->pr.EnvelopePowerSet       = EnvelopePowerSet;
  Initialize->pr.EnvelopePowerWindow    = EnvelopePowerWindow;
  Initialize->pr.CrossSegmentStatus     = CrossSegmentStatus;
  Initialize->pr.TuningWord             = TuningWord;
  Initialize->pr.Prepare                = Prepare;
  Initialize->pr.ClockParams            = ClockParams;

  Overrange->pr.SimOverRange            = SimOverRange;

  Downconversion->pr.Carrier              = Carrier;
  Downconversion->pr.IFProp               = IFProp;
  Downconversion->pr.DownconversionStatus = DownconversionStatus;
  Downconversion->pr.ConverterRate        = ConverterRate;
  Downconversion->pr.DecimationRatio      = DecimationRatio;

  TriggerConnect->pr.TriggerStatusStart       = TriggerStatusStart;
  TriggerConnect->pr.TriggerSyncrefStart      = TriggerSyncrefStart;
  TriggerConnect->pr.TriggerSynclineStart     = TriggerSynclineStart;
  TriggerConnect->pr.EnvelopeTriggerFilter    = EnvelopeTriggerFilter;
  TriggerConnect->pr.EnvelopeTriggerEdge      = EnvelopeTriggerEdge;
  TriggerConnect->pr.EnvelopeTriggerThreshold = EnvelopeTriggerThreshold;
  TriggerConnect->pr.TriggerStatusEnvelope    = TriggerStatusEnvelope;

  GenerateTriggers->pr.Start            = Start;
  
  TriggerDelay->pr.DownconversionStatus = DownconversionStatus;
  TriggerDelay->pr.ConverterRate        = ConverterRate;
  TriggerDelay->pr.DecimationRatio      = DecimationRatio;
  TriggerDelay->pr.Start                = Start;

  Connect->pr.ConnectStateCOAX1         = ConnectStateCOAX1;

  Points->pr.DownconversionStatus       = DownconversionStatus;

  EnvelopePower->pr.DownconversionStatus = DownconversionStatus;
  EnvelopePower->pr.EnvelopePowerWindow  = EnvelopePowerWindow;

  DatabuffRead->pr.DownconversionStatus   = DownconversionStatus;
  DatabuffRead->pr.InvalidMeasureValue  = InvalidMeasureValue;
  DatabuffRead->pr.LoopCount            = LoopCount;
  DatabuffRead->pr.Points               = Points;
  DatabuffRead->pr.UTPAverages          = UTPAverages;

  ClockParams->pr.DownconversionStatus   = DownconversionStatus;
  ClockParams->pr.ConverterRate          = ConverterRate;
  ClockParams->pr.SampleRate             = SampleRate;
  ClockParams->pr.DecimationRatio        = DecimationRatio;
  ClockParams->pr.Start                  = Start;
}

void WDSPDIG_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  #ifdef WDSP_DEBUG_EVENT
  std::cout << "WDSPDIG_DRIVER::ProcessEvent(" << event << ")" << std::endl;
  #else
  wdspDbgMgr.WDSP_DEBUG("WDSPDIG_DRIVER::ProcessEvent(%u). %s:%u", event,  __FILE__, __LINE__);
  #endif

  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    break; // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:

    // Fill the segIdChannelsMap in order to get the instance
    // of the other channel in each segment.
    if(segIdChannelsMap.empty()) {
      std::set<bool> isMod2Set;
      Core::Resource wdspdRsrcs("WDSPDIG");
      for(Core::RsrcItemIter rItr(wdspdRsrcs); !rItr.atEnd(); ++rItr) {
        const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(rItr->getFirstResourceItem()));
        int segId(pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid());
        int instance(pinSRec.GetInstance());
        segIdChannelsMap[segId].insert(instance);
        instanceToResourceMap[instance] = *rItr;
        resourceToInstanceMap[*rItr] = instance;
        isMod2Set.insert(WDSPSupport::reference().isMod2(pinSRec.GetBoardSlot()));
      }
      if(isMod2Set.size() == 1) {
        if(*isMod2Set.begin() == true) {
          COMPLEX_SAMPLES_MODULUS = 1;
          REAL_SAMPLES_MODULUS    = 2;
          COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS = 0x0; // mod 1
          REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS    = 0x1; // mod 2
        }
        else {
          COMPLEX_SAMPLES_MODULUS = 16;
          REAL_SAMPLES_MODULUS    = 32;
          COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS = 0x7; // mod 8
          REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS    = 0x7; // mod 8
        }
      }
      else if(isMod2Set.size() > 1) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSPDIG_DRIVER::ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP)."
            << " When using multiple WDSP boards, they must have equivalent Modulus support. WDSP firmware needs to be updated."
            << std::endl;
        for(Core::SlotRsrcIter sItr(wdspdRsrcs); !sItr.atEnd(); ++sItr) {
          int slot = sItr->getSlotId();
          bool isMod2 = WDSPSupport::reference().isMod2(slot);
          stm << "Slot " << slot << " has Modulus " << (isMod2 ? 2 : 16) << " support." << std::endl;
        }
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str());
        return;
      }
    }
    if ( forceReadFromMemdat ) {
      std::cout << "WARNING: All Readback of Captured Data will be from DIG_MEMDAT hydrant not DIG_UTP_DATA stream!" << std::endl;
    }

    wdspDbgMgr.WDSP_DEBUG(WDSP_DEBUG_INFO, "WDSPDIG_DRIVER::ProcessEvent UTL_DRIVER_EVENT_PROGRAM_PINMAP UTL_DRIVER_MANAGER::IsExtendedValidation():%u. %s:%u",
                          UTL_DRIVER_MANAGER::IsExtendedValidation(), __FILE__, __LINE__);

    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    InitializeEntirePropertyCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    DisplayDebugLocationIfEnabled();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    CheckAndClearStatus();
    break;
  case UTL_DRIVER_EVENT_RESET_TEST:  // = reset from optool
    lastSelections.clear();
    prevClockInfoMap.clear();
    KayakTrigInfo::get().reset();
    InitializeEntirePropertyCache();
    break;
  case UTL_DRIVER_EVENT_POWER_CYCLED:
    InitializeEntirePropertyCache(); // Don't need to update cache when UTLRT is going away.
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    // FIXME future sprint: Use Config Driver to initialize the board before going away.
    break;

  default:
    break;
  }
}

//------------------------------------------------------------------------------
void WDSPDIG_DRIVER::InitializeEntirePropertyCache()
{
  wdspDbgMgr.WDSP_DEBUG("WDSPDIG_DRIVER::InitializeEntirePropertyCache");

  // initialize all property caches to match the hardware
  for ( short idx(GetPropertiesNum()); --idx >= 0; ) {
    UTL_PROPERTY* p( GetProperty(idx) );
    if ( p ) {
      p->InitializeCache();
    }
  }

  // initialize the local property caches
  for(auto p : LocalPropertyPointers) {
    if ( p ) {
      p->InitializeCache();
    }
  }
}

//------------------------------------------------------------------------------
void WDSPDIG_DRIVER::CheckAndClearStatus()
{
  if ( UTL_DRIVER_MANAGER::IsExtendedValidation() ) {
    // This method is called with no resources so operate on all WDSP resources for Active Sites.
    int numSites;
    const SITE *activeSites = utl_Sites::GetActiveSites(numSites);
    Core::Resource wdspRsrcs("WDSPDIG");
    Core::Resource activeRsrc;
    for(Core::RsrcItemIter rItr(wdspRsrcs); !rItr.atEnd(); ++rItr) {
      SITE site(static_cast<SITE>((*rItr).getSiteId()));
      for (int ii(0); ii < numSites; ++ii) {
        if (site == activeSites[ii]) {
          activeRsrc |= (*rItr);
          break;
        }
      }
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher push(hwc, activeRsrc);
      Core::TesterBus::ErrorStatus estat;
      for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::Instrument &instr(itr.getInstrument());
        Core::HWContext::ResourcePusher push(hwc, *itr);
        instr.fastReset(hwc);
        instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
      }

      // Build the error message for reporting ErrorStatus
      bool hasError(false);
      std::ostringstream ostr;
      for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
        for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
          hasError = true;
          if (sitr->first < 0) ostr <<" System: 0x";
          else ostr <<" Slot[" << sitr->first << "]: 0x";
          ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
        }
      }

      if (hasError) {
        UTL_ReportExtValidationWarning(ostr.str().c_str());
      }
    }
  }

#ifdef UNUSED_CODE
// ---------------------------------------------------------------------------
void DigCapDriver::DumpChannelSetup()
{
#if 0 // FIXME
    WDSPSupport *idriverSupport = WDSPSupport::getInstance();
    std::cout << idriverSupport->channelSettings << std::endl;
#else
    std::cout << "=> Dumper support is not yet available." << std::endl;
#endif
}
#endif // UNUSED_CODE

//-------------------------------------------------------------------------------
// WDSP_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------

void WDSP_PR_SELECTED_PATTERN_NAME::Write(utl_IPinML const &pins, StringM1D const &value)
{
  Region_Timer rt("WDSP_PR_SELECTED_PATTERN_NAME::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_SELECTED_PATTERN_NAME::Write");

  // store to validate in prepare on last setup per channel
  utl_IPinMLIter pinItr;
  utl_IRStringM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    utl_PinSRec const &pinSRec(*pinItr);
    int const channelResId(WDSPConfigSupport::getDigChannelFirstRsrcItem(pinSRec.GetTesterBusResourceItem()).getRsrcNum());
    if(channelResId < 0) {
      // Cannot get here with EUT. Verified by stepping in with debugger.
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_SELECTED_PATTERN_NAME::Write: Unexpected channelResId");
      return;
    }
    Selection &lastSelection(lastSelections[channelResId]);
    lastSelection.resourceItemPtr = &(pinSRec.GetTesterBusResourceItem());
    lastSelection.pinSRecName = pinSRec.GetPinName();
    lastSelection.site = pinSRec.GetSite();
    lastSelection.slot = pinSRec.GetBoardSlot();
    lastSelection.boardChannel = pinSRec.GetBoardChannel();
    lastSelection.segId = pinSRec.GetTesterBusResourceItem().getRegisterBus().getUid();
    lastSelection.pgid = pinSRec.GetPgid();
    lastSelection.instance = pinSRec.GetInstance();
    lastSelection.selectedName = *valItr;
    ++lastSelection.refCount;
#if 0
    std::cout << "channelResId "<<channelResId<<" ";
    lastSelection.Display();
#endif
  }

#if 0
  std::cout << "WDSP_PR_SELECTED_PATTERN_NAME::Write after"<<std::endl;
  for (auto const &lastSelection : lastSelections) {
    std::cout << "lastSelections["<<lastSelection.first<<"] ";
    lastSelection.second.Display();
  }
#endif
}

void WDSP_PR_UTP_AVERAGES::Write(const utl_IPinML& pins, const UnsignedM1D& value) 
{
  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter valItr(value, pinItr);
  pinItr = pins.Begin();
  const unsigned avg = *valItr;

  for (auto const &entry : lastSelections) {
    Selection const &lastSelection(entry.second);
    if (ActiveSites.IsSiteEnabled(lastSelection.site) == false)
      continue;

    Core::Resource rsrc(*(lastSelection.resourceItemPtr));
    reg.setResource(rsrc);
    Core::HWContext::ResourcePusher push(hwc, rsrc);

    const auto averages = (avg ? avg : 1);
    reg.write(DIG_NUM_AVG_REQ, DIG_NUM_AVG_REQ_VAL_WE | averages);
  }
  this->SetCache(pins, value);
}

//-------------------------------------------------------------------------------
// WDSP_PR_PREPARE
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
bool WDSP_PR_PREPARE::Validate(const utl_IPinML& pinsNotUsed, const int& value) const
{
  Region_Timer rt("WDSP_PR_PREPARE::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_PREPARE::Validate");

  // decimation ratio map to verify that all channels on a slot have the same decimation ratio
  typedef std::map<int, UnsignedS> DecimationRatioMap; // <slot, decimation ratio>
  DecimationRatioMap decimationRatioMap;

  // envelope power ratio map to verify that all channels on a slot have the same envelope power ratio
  typedef std::map<int, UnsignedS> EnvelopPowerRatioMap; // <slot, envelope power ratio>
  EnvelopPowerRatioMap envelopPowerRatioMap;

  // ddc map to verify that all channels on a slot have the same ddc
  typedef std::map<int, bool> DdcMap; // <slot, ddc>
  DdcMap ddcMap;
  bool isExtendedValidation(UTL_DRIVER_MANAGER::IsExtendedValidation());

  for (auto const &entry : lastSelections) {
    Selection const &lastSelection(entry.second);
    if (ActiveSites.IsSiteEnabled(lastSelection.site) == false)
      continue;

    UTL_DSP_ARBITRARY_WAVEFORM *waveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(waveformMgr->FindWaveform(lastSelection.selectedName)));
    if (waveform && lastSelection.refCount) {
      // extended validation for wf/seq setup per channel
      if (isExtendedValidation) {
        if (lastSelection.refCount > 1) {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Warning in WDSP_PR_PREPARE::Prepare().\n"
              << "There are " << lastSelection.refCount
              << " selected Waveforms for DIG channel group (DIG_#_A,DIG_#_B)."
              << " Only a single waveform/sequence can be prepared per DIG channel group. Last selected Waveform" << " " << lastSelection.selectedName
              << " for Pin " << lastSelection.pinSRecName << ", Site " << lastSelection.site << " is Prepared.";
          UTL_ReportExtValidationWarning(stm.str().c_str());
        }
      }

      bool isSweptS = pr.TuningWord->IsSweptS(lastSelection.instance);
      bool ddc = pr.DownconversionStatus->GetCache(lastSelection.instance);
      unsigned short ddc_factor = (ddc ? 2 : 1);

      // check waveform type
      if (ddc && waveform->IsReal()) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "DDC=true requires a complex waveform";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      if (!ddc && !waveform->IsReal()) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "DDC=false requires a real waveform";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // Samples
      unsigned samples = waveform->GetPoints()[lastSelection.site];
      if (samples < 1 || samples > (MAX_SAMPLES / ddc_factor)) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Waveform points out of range for one or more pins. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("MAX_SAMPLES", UnsignedS(MAX_SAMPLES)));
        errors.push_back(UTL_ErrorValueInfo("Min Waveform points", UnsignedS(1)));
        errors.push_back(UTL_ErrorValueInfo("Max Waveform points = (MAX_SAMPLES / ddc_factor)", UnsignedS((MAX_SAMPLES / ddc_factor))));
        errors.push_back(UTL_ErrorValueInfo("Waveform points", UnsignedS(samples)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // utp averages
      int utpAverages = waveform->GetUTPAverages()[lastSelection.site];
      if (utpAverages < MIN_UTP_AVERAGES || utpAverages > MAX_UTP_AVERAGES) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Waveform UTP Averages out of range for one or more pins. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("MAX_UTP_AVERAGES", UnsignedS(MAX_UTP_AVERAGES)));
        errors.push_back(UTL_ErrorValueInfo("Min UTP Averages", UnsignedS(MIN_UTP_AVERAGES)));
        errors.push_back(UTL_ErrorValueInfo("Waveform UTPAverages", UnsignedS(utpAverages)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // loops
      unsigned loops = waveform->GetLoopCount()[lastSelection.site];
      loops = (loops == 0 ? 1 : loops);
      unsigned int max_loops = MAX_SAMPLES / (samples * ddc_factor);
      max_loops = (max_loops > MAX_LOOP_COUNTS ? MAX_LOOP_COUNTS : max_loops);
      if (loops > max_loops) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Waveform Loop Count out of range for one or more pins. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("samples", UnsignedS(samples)));
        errors.push_back(UTL_ErrorValueInfo("MAX_SAMPLES", UnsignedS(MAX_SAMPLES)));
        errors.push_back(UTL_ErrorValueInfo("MAX_LOOP_COUNTS", UnsignedS(MAX_LOOP_COUNTS)));
        errors.push_back(UTL_ErrorValueInfo("Max Loop Count = max((MAX_SAMPLES/(samples*ddc_factor)),MAX_LOOP_COUNTS)", UnsignedS(max_loops)));
        errors.push_back(UTL_ErrorValueInfo("Waveform Loop Count", UnsignedS(loops)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // capture size
      u_int64_t captureSize = ComputeCaptureSize(ddc, samples); // min 128 and mod compliant
      if ( (1 < utpAverages) && (samples != captureSize) ) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Requested capture size violates min or modulus requirement for one or more pins of a UTP Average capture. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("Waveform points", UnsignedS(samples)));
        errors.push_back(UTL_ErrorValueInfo("Waveform UTPAverages", UnsignedS(utpAverages)));
        errors.push_back(UTL_ErrorValueInfo("Min Waveform points", UnsignedS(MIN_SAMPLES)));
        errors.push_back(UTL_ErrorValueInfo("Mod Waveform points", UnsignedS(ddc ? COMPLEX_SAMPLES_MODULUS : REAL_SAMPLES_MODULUS)));
        errors.push_back(UTL_ErrorValueInfo("Conforming Waveform points", UnsignedS(captureSize)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      u_int64_t paddedCaptureSize(captureSize);
      if(utpAverages*loops > 1) 
        paddedCaptureSize = GetModPaddedValue(ddc, captureSize); // mod 32/16; e.g. real capture would round 130 up to 160
      captureSize       *= (utpAverages)*(loops); // what the user wants
      paddedCaptureSize *= (utpAverages)*(loops); // the amount of capture memory required
      unsigned maxCapture(MAX_SAMPLES/ddc_factor);
      if(paddedCaptureSize > maxCapture) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Requested capture size out of range for one or more pins. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("Waveform points", UnsignedS(samples)));
        errors.push_back(UTL_ErrorValueInfo("Waveform UTPAverages", UnsignedS(utpAverages)));
        errors.push_back(UTL_ErrorValueInfo("Waveform Loop Count", UnsignedS(loops)));
        errors.push_back(UTL_ErrorValueInfo("Capture size = points*utpAverages*loops", UnsignedS(captureSize)));
        errors.push_back(UTL_ErrorValueInfo("Hardware Memory size required", UnsignedS(paddedCaptureSize)));
        errors.push_back(UTL_ErrorValueInfo("Max Hardware memory size = ", UnsignedS(maxCapture)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // Sample Rate or ConverterRate and Decimation Ratio
      // unsigned undersampling_factor = 1; // FIXME potential future sprint
      UnsignedS decimationRatioS;
      if (waveform->GetDecimationRatio() == UTL_VOID)
        decimationRatioS = UTL_VOID;
      else
        decimationRatioS = waveform->GetDecimationRatio()[lastSelection.site];

      // All decimation ratios on a slot must be the same
      if (decimationRatioMap.find(lastSelection.slot) == decimationRatioMap.end()) {
        decimationRatioMap[lastSelection.slot] = decimationRatioS;
      }
      else if (decimationRatioS != decimationRatioMap[lastSelection.slot]) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "Decimation ratios are not the same for all pins on a slot. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
        errors.push_back(UTL_ErrorValueInfo("Decimation Ratio (1)", decimationRatioMap[lastSelection.slot]));
        errors.push_back(UTL_ErrorValueInfo("Decimation Ratio (2)", decimationRatioS));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // All ddc modes (real or complex) on a slot must be the same
      if (ddcMap.find(lastSelection.slot) == ddcMap.end()) {
        ddcMap[lastSelection.slot] = ddc;
      }
      else if (ddc != ddcMap[lastSelection.slot]) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << "DDC Modes (real or complex) are not the same for all pins on a slot. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
        errors.push_back(UTL_ErrorValueInfo("DDC (1)", BoolS(ddcMap[lastSelection.slot])));
        errors.push_back(UTL_ErrorValueInfo("DDC (2)", BoolS(ddc)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      FloatS sampleRateS = waveform->GetSampleRate()[lastSelection.site];
      if((decimationRatioS != UTL_VOID) && (decimationRatioS > 0))
        sampleRateS = sampleRateS*decimationRatioS;

      // update X-seg status to correct path delay
      WDSPSupport::reference().SetXsegDelayPathReg(pr.Start->IsUserXSegEnable(lastSelection.instance));

      Clk_Subsystem_Info clkSubsystemInfo;
      std::ostringstream clkErrMsg;
      bool clockParamsStatus(false);
      if (isSweptS)
        clockParamsStatus = GetSweptSClockParams(clkSubsystemInfo, clkErrMsg);
      else
        clockParamsStatus = GetClockParams(!ddc, decimationRatioS, sampleRateS, clkSubsystemInfo, clkErrMsg);
      if(clockParamsStatus == false) {
        sampleRateS.SetPrecision(10); // for error message clarity
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << clkErrMsg.str() << " for one or more pins. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Is DDC", StringS((ddc ? "true" : "false"))));
          errors.push_back(UTL_ErrorValueInfo("Is SweptS", StringS((isSweptS ? "true" : "false"))));
          errors.push_back(UTL_ErrorValueInfo("Decimation Ratio", decimationRatioS));
          errors.push_back(UTL_ErrorValueInfo((decimationRatioS == UTL_VOID) ? "Sample Rate" : "Converter Rate", sampleRateS));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
      }

      // Verify valid Gain Control
      bool isAdc6dBGain(false);
      bool isFpga2xGain(false);
      bool validGain(WDSPADCSupport::reference().GetGainControl(clkSubsystemInfo.adc.Block1_Decimation,
                                                                clkSubsystemInfo.sail.Block2_Decimation,
                                                                (wdsp_complex == clkSubsystemInfo.captureType),
                                                                isSweptS, isAdc6dBGain, isFpga2xGain));

      if (!validGain) {
        // Cannot get in here with EUT. Verified by stepping in with debugger.
        // This error is here in case our clock subsystem table gets messed up.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
            << " Invalid decimation settings for one or more pins. First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", lastSelection.pinSRecName));
        errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
        errors.push_back(UTL_ErrorValueInfo("Is DDC", StringS((ddc ? "true" : "false"))));
        errors.push_back(UTL_ErrorValueInfo("Is Complex", StringS((wdsp_complex == clkSubsystemInfo.captureType ? "true" : "false"))));
        errors.push_back(UTL_ErrorValueInfo("ADC Decimation Ratio", UnsignedS(clkSubsystemInfo.adc.Block1_Decimation)));
        errors.push_back(UTL_ErrorValueInfo("FPGA Decimation Ratio", UnsignedS(clkSubsystemInfo.sail.Block2_Decimation)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // check envelope power parameters
      if (pr.EnvelopePowerSet->GetCache(lastSelection.instance))
      {
        unsigned int envelopePowerWindow = pr.EnvelopePowerWindow->GetCache(lastSelection.instance);
        if (envelopePowerWindow > samples)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power window value is out of range. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Window", IntS(envelopePowerWindow)));
          errors.push_back(UTL_ErrorValueInfo("Max", IntS(samples)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
        if ((envelopePowerWindow & (ddc ? COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS : REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS)) != 0)
        {
          int modVal(ddc ? COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS+1 : REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS+1);
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power window value must be a modulo " << modVal << " value. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Window", IntS(envelopePowerWindow)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }

        unsigned int envelopePowerHold = pr.EnvelopePowerHold->GetCache(lastSelection.instance);
        if (envelopePowerHold > (samples-1))
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power holdoff value is out of range. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Holdoff", IntS(envelopePowerHold)));
          errors.push_back(UTL_ErrorValueInfo("Max", IntS(samples-1)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
        if ((envelopePowerHold + envelopePowerWindow) > samples)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power holdoff plus window size must not exceed the total number of samples captured. "
              << "First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Holdoff", IntS(envelopePowerHold)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Window", IntS(envelopePowerWindow)));
          errors.push_back(UTL_ErrorValueInfo("Max", IntS(samples)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
        if ((envelopePowerHold & (ddc ? COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS : REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS)) != 0)
        {
          int modVal(ddc ? COMPLEX_WDSP_POWER_SAMPLE_MODULUS_LSBS+1 : REAL_WDSP_POWER_SAMPLE_MODULUS_LSBS+1);
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power holdoff value must be a modulo " << modVal << " value. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Holdoff", IntS(envelopePowerHold)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }

        UnsignedS envelopePowerRatio = pr.EnvelopePowerRatio->GetCache(lastSelection.instance);
        // All envelopePower ratios on a slot must be the same
        if (envelopPowerRatioMap.find(lastSelection.slot) == envelopPowerRatioMap.end()) {
          envelopPowerRatioMap[lastSelection.slot] = envelopePowerRatio;
        }
        else if (envelopePowerRatio != envelopPowerRatioMap[lastSelection.slot]) {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power ratios are not the same for all pins on a slot. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Ratio (1)", envelopPowerRatioMap[lastSelection.slot]));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Ratio (2)", envelopePowerRatio));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }

        if (envelopePowerRatio != 1 && envelopePowerRatio != 2 && envelopePowerRatio!= 4)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Invalid envelope power ratio (only 1, 2 or 4 allowed). "
              << "First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Ratio", envelopePowerRatio));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
        unsigned int decimationStage = clkSubsystemInfo.sail.Block2_Decimation;
        unsigned int envelopePowerStage = floor(log10((int)envelopePowerRatio) / log10(2.0));
        if (envelopePowerStage + decimationStage > 9)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope power ratio plus decimation ratio is out of range. First failing pin identified below.";
          UTL_ErrorValueList errors;
          unsigned int maxratio = 1 << (9 - decimationStage);
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Power Ratio", envelopePowerRatio));
          errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxratio)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
      }

      // check envelope trigger parameters
      if (pr.TriggerStatusEnvelope->GetCache(lastSelection.instance) == CONNECT_ON)
      {
        unsigned int envelopePowerRatio = pr.EnvelopePowerRatio->GetCache(lastSelection.instance);
        double envelopeTriggerFilter = pr.EnvelopeTriggerFilter->GetCache(lastSelection.instance);
        double min_window = 1.0 / (clkSubsystemInfo.sampleRate / envelopePowerRatio);
        double max_window = 4096.0 / (clkSubsystemInfo.sampleRate / envelopePowerRatio);

        if (envelopeTriggerFilter < min_window || envelopeTriggerFilter > max_window)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope trigger filter is out of range. "
              << "First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Trigger Filter", FloatS(envelopeTriggerFilter)));
          errors.push_back(UTL_ErrorValueInfo("Min", FloatS(min_window)));
          errors.push_back(UTL_ErrorValueInfo("Max", FloatS(max_window)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }

        double thresholdDbm = pr.EnvelopeTriggerThreshold->GetCache(lastSelection.instance);
        if (thresholdDbm < minThresholdDbm || thresholdDbm > maxThresholdDbm)
        {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Validate(). "
              << "Envelope trigger threshold is out of range. "
              << "First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
          errors.push_back(UTL_ErrorValueInfo("Envelope Trigger Threshold", FloatS(thresholdDbm)));
          errors.push_back(UTL_ErrorValueInfo("Min", FloatS(minThresholdDbm)));
          errors.push_back(UTL_ErrorValueInfo("Max", FloatS(maxThresholdDbm)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return false;
        }
      }
    }
  }
  return true;
}

//-------------------------------------------------------------------------------
void WDSP_PR_PREPARE::Write(const utl_IPinML& pinsNotUsed, const int& value) // value is ignored
{
#ifdef WDSP_DEBUG_PREPARE_TIME
  Cosmos::CpuTickTime startTimeTotal;
  double elapsedProlog(0.0);
  double elapsedLastSelectionsLoop(0.0);
  double elapsedProgramClockSubsystemLoop(0.0);
  double elapsedTotal(0.0);
#endif

#ifdef WDSP_DEBUG_PREPARE_TIME
  Cosmos::CpuTickTime startTimeProlog;
#endif
  Region_Timer rt("WDSP_PR_PREPARE::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_PREPARE::Write");

  const WDSPSupport &suppRef(WDSPSupport::reference());
  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());
  Core::Resource xsegUtpSyncRsrc;  // collection of resources to be synchronized

  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  // converter rate map for validation
  typedef std::map<unsigned short, double> ConverterRateMap; // <slot, converter rate>
  ConverterRateMap converterRates;

  // clock info map for programming HW
  ClockInfoMap clockInfos;
  bool redundant = false;

#ifdef WDSP_DEBUG_PREPARE_TIME
  elapsedProlog = Cosmos::CpuTickTime().time(startTimeProlog);
#endif

#ifdef WDSP_DEBUG_PREPARE_TIME
  Cosmos::CpuTickTime startTimeLastSelectionsLoop;
#endif

  for (auto &entry : lastSelections) {
    Selection &lastSelection(entry.second);
    if (ActiveSites.IsSiteEnabled(lastSelection.site) == false)
      continue;

    UTL_DSP_WAVEFORM *waveform(dynamic_cast<UTL_DSP_WAVEFORM*>(waveformMgr->FindWaveform(lastSelection.selectedName)));

    if (waveform && lastSelection.refCount) {

#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
      lastSelection.Display();
#else
      // lastSelection.Display();
#endif

      int otherChannelInstance(GetOtherChannelInstance(lastSelection.segId, lastSelection.instance));
      if(otherChannelInstance == -1) {
        // Should never happen
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "GetOtherChannelInstance returned -1");
        return;
      }

      Core::Resource rsrc(*(lastSelection.resourceItemPtr));
      reg.setResource(rsrc);
      Core::HWContext::ResourcePusher push(hwc, rsrc);

      // Stop capture for channels associated with this waveform (Checking that they are stopped is done in WDSP_PR_START)
      WDSPSupport::reference().StopCapture(hwc, false); // do not clear overrange.

      // utp averages
      unsigned long averages = waveform->GetUTPAverages()[lastSelection.site];
      averages = (averages ? averages : 1);
      reg.write(DIG_NUM_AVG_REQ, DIG_NUM_AVG_REQ_VAL_WE | averages);
      pr.UTPAverages->SetCache(lastSelection.instance, averages);

      if (waveform->GetRedundantButAverages()) {
        // clear mask
        waveform->SetRedundantButAverages(false);
        redundant = true;
      }
      else { // no redundancy

        bool isSweptS = pr.TuningWord->IsSweptS(lastSelection.instance);
        bool ddc = pr.DownconversionStatus->GetCache(lastSelection.instance);

        // samples
        unsigned int samples = waveform->GetPoints()[lastSelection.site];
        reg.write(DIG_CAPTURE_ADR, 0);
        unsigned const captureSize(ComputeCaptureSize(ddc, samples)); // min 128 and mod compliant
        reg.write(DIG_CAPTURE_SZ, captureSize); // Note DIG_CAPTURE_SZ does NOT consider loops or UTPAverages
        pr.Points->SetCache(lastSelection.instance, samples);

        // loop count
        unsigned int loops = waveform->GetLoopCount()[lastSelection.site];
        loops = (loops ? loops : 1);
        reg.write(DIG_NUM_LOOPS_REQ, DIG_NUM_LOOPS_REQ_VAL_WE | loops);
        pr.LoopCount->SetCache(lastSelection.instance, loops);

        // filter frequency (cache only)
        double filterFrequency = waveform->GetFilterFrequency()[lastSelection.site];
        pr.FilterFrequency->SetCache(lastSelection.instance, filterFrequency);

        // Sample Rate or ConverterRate and Decimation Ratio
        // unsigned undersampling_factor = 1; // FIXME potential future sprint
        UnsignedS decimationRatioS;
        if (waveform->GetDecimationRatio() == UTL_VOID)
          decimationRatioS = UTL_VOID;
        else
          decimationRatioS = waveform->GetDecimationRatio()[lastSelection.site];

        FloatS sampleRateS = waveform->GetSampleRate()[lastSelection.site];
//        std::cout << __FILE__ << __LINE__ << "decimationRatioS = " << decimationRatioS << " sampleRateS = " << sampleRateS << std::endl;
        if((decimationRatioS != UTL_VOID) && (decimationRatioS > 0))
          sampleRateS = sampleRateS*decimationRatioS;

        // update X-seg status to correct path delay
        WDSPSupport::reference().SetXsegDelayPathReg(pr.Start->IsUserXSegEnable(lastSelection.instance));

        Clk_Subsystem_Info clkSubsystemInfo;
        std::ostringstream clkErrMsgNotUsed;
        if (isSweptS)
          GetSweptSClockParams(clkSubsystemInfo, clkErrMsgNotUsed); // Already validated in Validate
        else
          GetClockParams(!ddc, decimationRatioS, sampleRateS, clkSubsystemInfo, clkErrMsgNotUsed); // Already validated in Validate

        double sample_rate              = clkSubsystemInfo.sampleRate;
        unsigned short decimation_ratio = clkSubsystemInfo.decimationFactor;
        double converter_rate           = clkSubsystemInfo.converterRate;

        // get measure type populated by the RF driver
        clkSubsystemInfo.measureType = pr.MeasureType->GetCache(lastSelection.instance);

//        std::cout << __FILE__ << __LINE__ << "decimation_ratio = " << decimation_ratio << " sample_rate = " << sample_rate << " converter_rate = " << converter_rate << std::endl;

        if (converterRates.find(lastSelection.slot) == converterRates.end()) {
          converterRates[lastSelection.slot] = converter_rate;
          clockInfos[lastSelection.slot] = clkSubsystemInfo;
        }
        else if (converter_rate != converterRates[lastSelection.slot]) {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
              << "DIG is required to run at same converter rate on all channels in a board. First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
          errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
          errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot    )));
          errors.push_back(UTL_ErrorValueInfo("Converter rate (1)", FloatS(converterRates[lastSelection.slot])));
          errors.push_back(UTL_ErrorValueInfo("Converter rate (2)", FloatS(converter_rate)));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          return;
        }
        else {
          // always update DPATH_DELAY because it could be forced to 0 in the previous call.
          // Only update specific fields to reduce time of copying whole structure.
          clockInfos[lastSelection.slot].sail.Datapath_Delay = clkSubsystemInfo.sail.Datapath_Delay;
        }

        const Core::ResourceItem& otherChannelRsrcItem(GetSegmentOtherChannelRsrcItem(*(lastSelection.resourceItemPtr)));
        unsigned int digControl = DIG_CONTROL_PWR_DEL_COMP_EN_WE | DIG_CONTROL_START_MODE_WE;

        // envelope power accumulation
        if ( pr.EnvelopePowerSet->GetCache(lastSelection.instance) ) {
          // Enable Power Delay Compensation when an envelope power triggered measurement is going to be performed
          if ( CONNECT_ON == pr.TriggerStatusEnvelope->GetCache(lastSelection.instance) ) {
            digControl |= DIG_CONTROL_PWR_DEL_COMP_EN;
          }
          pr.EnvelopePowerSet->SetCache(lastSelection.instance, false);
        }
        else {
          // Put Power Measurement attributes back to their defaults when a power measurement is NOT needed
          // EnvelopPowerMeter is set to samples to mimic DIGHB to have power measurement always available.
          pr.EnvelopePowerWindow->SetCache(lastSelection.instance, samples);
          pr.EnvelopePowerHold->SetCache(lastSelection.instance, 0);
          pr.EnvelopePowerRatio->SetCache(lastSelection.instance, 1);
        }

        unsigned int envelopePowerWindow = pr.EnvelopePowerWindow->GetCache(lastSelection.instance);
        unsigned int envelopePowerHold = pr.EnvelopePowerHold->GetCache(lastSelection.instance);
        reg.write(DIG_PWR_WINDOW, (envelopePowerWindow <<  DIG_PWR_WINDOW_VAL_OFFSET) & DIG_PWR_WINDOW_VAL);
        reg.write(DIG_PWR_HOLDOFF, (envelopePowerHold << DIG_PWR_HOLDOFF_VAL_OFFSET) & DIG_PWR_HOLDOFF_VAL);

        unsigned int envelopePowerRatio = pr.EnvelopePowerRatio->GetCache(lastSelection.instance);
        unsigned int decimationStageS = clkSubsystemInfo.sail.Block2_Decimation;
        unsigned int envelopePowerStage = decimationStageS + floor(log10(envelopePowerRatio) / log10(2.0));
        reg.write(DIG_DSP, DIG_DSP_FPGA_PWR_DECIM_WE | ((envelopePowerStage << DIG_DSP_FPGA_PWR_DECIM_OFFSET) & DIG_DSP_FPGA_PWR_DECIM));

        // envelope Trigger
        if (CONNECT_ON == pr.TriggerStatusEnvelope->GetCache(lastSelection.instance))
        {
          // When using Envelope Triggers the firmware ignores the DPATH_DELAY.
          // It is desired that the sofware reflects what the hardware is doing so the
          // DPATH_DELAY will be set to 0 when an Envelope Trigger is used.
          // Do this by setting the clock info dpath delay field to 0.
          // When PREPARE is called the dpath delay field will be set correctly
          // and this will overrwrite it if Envelope Trigger is used.

          clkSubsystemInfo.sail.Datapath_Delay = 0;
          clockInfos[lastSelection.slot].sail.Datapath_Delay = 0;

          digControl |= DIG_CONTROL_START_MODE;

          // The Envelope Threshold is stored as a dBm value in the property cache.
          // The value programmed to the fw needs to be converted to a value in terms of accumalated power (V^2) and divided by the adcLsb^2.
          // The fw also expects this value to be divided by 4096 (See Sailoat FS)
          uint32_t envelopeThreshold = static_cast<uint32_t>(((pow(10, (pr.EnvelopeTriggerThreshold->GetCache(lastSelection.instance) / 10.0)) * 0.001) / (SEG1::SAIL::DIG_MEMDAT_VAL_LSB * SEG1::SAIL::DIG_MEMDAT_VAL_LSB)) / 4096);
          reg.write(DIG_PWR_TRG_LVL1, ((envelopeThreshold << DIG_PWR_TRG_LVL1_VAL_OFFSET) & DIG_PWR_TRG_LVL1_VAL));
          reg.write(DIG_PWR_TRG_LVL2, ((envelopeThreshold << DIG_PWR_TRG_LVL2_VAL_OFFSET) & DIG_PWR_TRG_LVL2_VAL));

          unsigned int envelopeFilter = static_cast<unsigned int>(static_cast<int>((pr.EnvelopeTriggerFilter->GetCache(lastSelection.instance) * (sample_rate / envelopePowerRatio)) + 0.5));
#ifdef WDSP_DEBUG_ENVELOPE_TRIGGER_FILTER
          std::cout << "WDSP_PR_PREPARE::Write, Envelope Trigger Filter Samples Requested " << envelopeFilter;
#endif
          // Round the number of envelope trigger filter samples to the closest multiple of 8
          unsigned int envelopeTriggerFilterModulus(envelopeFilter % 8);
          if ( (0 < envelopeTriggerFilterModulus) && (envelopeTriggerFilterModulus <= 3) ) {
            envelopeFilter -= envelopeTriggerFilterModulus;
            if ( 0 == envelopeFilter )
              envelopeFilter = 8;
          } else if ( (4 <= envelopeTriggerFilterModulus) && (envelopeTriggerFilterModulus <= 7) ) {
            envelopeFilter += (8 - envelopeTriggerFilterModulus);
          }
#ifdef WDSP_DEBUG_ENVELOPE_TRIGGER_FILTER
          std::cout << " , Adjusted " << envelopeFilter << std::endl;
#endif
          if ( 4096 == envelopeFilter )
            envelopeFilter = 0;  // Firmware uses value of 0 to represent 4096 samples

          unsigned int pwrTriggerCtlWrite = (((pr.EnvelopeTriggerEdge->GetCache(lastSelection.instance) == DSP_TRIGGER_RISING ? 0x0001 : 0x0000) << DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET) & DIG_PWR_TRG_CTL_RISE_OR_FALL) | DIG_PWR_TRG_CTL_RISE_OR_FALL_WE;
          pwrTriggerCtlWrite |= (((envelopeFilter << DIG_PWR_TRG_CTL_WINDOW2_OFFSET) & DIG_PWR_TRG_CTL_WINDOW2) | DIG_PWR_TRG_CTL_WINDOW2_WE);
          pwrTriggerCtlWrite |= (((envelopeFilter << DIG_PWR_TRG_CTL_WINDOW1_OFFSET) & DIG_PWR_TRG_CTL_WINDOW1) | DIG_PWR_TRG_CTL_WINDOW1_WE);
          reg.write(DIG_PWR_TRG_CTL, pwrTriggerCtlWrite);
        } else {
          if ( (true == pr.CrossSegmentStatus->GetCache(lastSelection.instance)) ||
               (true == pr.EnableUTPSync->GetCache(lastSelection.instance)) ) {
            // Since this capture will not be Envelope Triggered, and Cross Segment aligned behavior is desired or 
            //   a UTP Sync capture is desired, queue the resource for synchronization after the Clock Subsystem is programmed
            xsegUtpSyncRsrc |= rsrc;
          }
        }

        // Disable use of cross segment aligned start trigger for the channel.
        // Set in WDSP_PR_START and overrides the START_MODE bit in this register
        digControl |= DIG_CONTROL_XSEG_START_EN_WE;

        // Handle SweptS
        digControl |= DIG_CONTROL_DDC_EN_WE;
        if(isSweptS)
          digControl |= DIG_CONTROL_DDC_EN;

        // START_MODE: Select between power envelope start triggering and CPU/Sync Event start triggering.
        // If START_MODE is a logic 0 then, if the CAPTURE_ARM bit is set to a logic 1,
        // either a Sync Bus Event trigger or a write of a logic 1 to the CAPTURE_START bit will initiate a digitzer capture.
        // 0 CPU/Sync Event triggering
        // 1 Power envelope triggering
        reg.write(DIG_CONTROL, digControl);

        // UTP Sync and UTP Period
        if ( true == pr.EnableUTPSync->GetCache(lastSelection.instance) ) {
          std::string errMsg;
          double utpPeriod(captureSize/sample_rate);
          bool result = suppRef.ProgramUtpPeriod(hwc, true, clkSubsystemInfo, utpPeriod, errMsg);
          if(result == false) {
            // Cannot get here with EUT. Verified by stepping in with debugger.
            std::ostringstream stm;
            stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
                << "ProgramUtpPeriod reports: " << errMsg << " for the requested channel. First failing pin identified below.";
            UTL_ErrorValueList errors;
            errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
            errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
            errors.push_back(UTL_ErrorValueInfo("UTP Enable", BoolS(true)));
            errors.push_back(UTL_ErrorValueInfo("UTP Period", FloatS(utpPeriod)));
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                            UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
            return;
          }
        }
        else {
          std::string errMsg;
          bool result = suppRef.ProgramUtpPeriod(hwc, false, clkSubsystemInfo, 0.0, errMsg);
          if(result == false) {
            // Cannot get here with EUT. Verified by stepping in with debugger.
            std::ostringstream stm;
            stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
                << "ProgramUtpPeriod reports: " << errMsg << " for the requested channel. First failing pin identified below.";
            UTL_ErrorValueList errors;
            errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
            errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
            errors.push_back(UTL_ErrorValueInfo("UTP Enable", BoolS(false)));
            errors.push_back(UTL_ErrorValueInfo("UTP Period", FloatS(0.0)));
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                            UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
            return;
          }
        }

        // Disable cross segment master. Is set in WDSP_PR_START
        // Handle SweptS
        unsigned digXsegCtl(DIG_XSEG_CTL_START_MASTER_WE | DIG_XSEG_CTL_DDC_EN_WE);
        if ( isSweptS ) {
#if 1
          digXsegCtl |= DIG_XSEG_CTL_DDC_EN;
#else
          // for debug of SweptS cross-segment alignment also issue SYSREF_RST_EN
          digXsegCtl |= DIG_XSEG_CTL_DDC_EN | DIG_XSEG_CTL_SYSREF_RST_EN_WE | DIG_XSEG_CTL_SYSREF_RST_EN;
#endif
        }
        reg.write(DIG_XSEG_CTL, digXsegCtl);

        if (ddc && !isSweptS) {
          // Program lastSelection.instance
          double ncoFreq(pr.Carrier->GetCache(lastSelection.instance) - pr.IFProp->GetCache(lastSelection.instance));
          std::ostringstream ncoErrMsg;
          // Set adc 6dB gain if decimation is <= 16 and not 3 and nco on.
          bool isAdc6dBGain(((decimation_ratio <= 16) && (decimation_ratio != 3)) ? true : false);
          {
            bool setNcoFreqStatus = SetNcoFreq(hwc, true, isAdc6dBGain, ncoFreq, converter_rate, ncoErrMsg);
            if(setNcoFreqStatus == false) {
              // Cannot get here with EUT. Verified by stepping in with debugger.
              std::ostringstream stm;
              stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
                  << "SetNcoFreq reports: " << ncoErrMsg.str() << " for the requested channel. First failing pin identified below.";
              UTL_ErrorValueList errors;
              errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
              errors.push_back(UTL_ErrorValueInfo("Waveform", lastSelection.selectedName));
              errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
              errors.push_back(UTL_ErrorValueInfo("Converter rate", FloatS(converter_rate)));
              errors.push_back(UTL_ErrorValueInfo("Carrier freq", FloatS(pr.Carrier->GetCache(lastSelection.instance))));
              errors.push_back(UTL_ErrorValueInfo("IF", FloatS(pr.IFProp->GetCache(lastSelection.instance))));
              errors.push_back(UTL_ErrorValueInfo("NCO Freq (Carrier - IF)", FloatS(ncoFreq)));
              UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                              UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
              return;
            }
          }

          // Program the other channel on this segment
          double ncoFreqOther(pr.Carrier->GetCache(otherChannelInstance) - pr.IFProp->GetCache(otherChannelInstance));
          Core::Resource rsrcOther(otherChannelRsrcItem);
          {
            Core::HWContext::ResourcePusher push(hwc, rsrcOther);
            bool setNcoFreqStatus = SetNcoFreq(hwc, true, isAdc6dBGain, ncoFreq, converter_rate, ncoErrMsg);
            if(setNcoFreqStatus == false) {
              // Cannot get here with EUT. Verified by stepping in with debugger.
              std::ostringstream stm;
              stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
                  << "SetNcoFreq reports: " << ncoErrMsg.str() << " for the other channel on this segment. First failing pin identified below.";
              UTL_ErrorValueList errors;
              errors.push_back(UTL_ErrorValueInfo("Pin", lastSelection.pinSRecName));
              // No way to print it's selectedName
              errors.push_back(UTL_ErrorValueInfo("Slot", UnsignedS(lastSelection.slot)));
              errors.push_back(UTL_ErrorValueInfo("Converter rate", FloatS(converter_rate)));
              errors.push_back(UTL_ErrorValueInfo("Carrier freq", FloatS(pr.Carrier->GetCache(otherChannelInstance))));
              errors.push_back(UTL_ErrorValueInfo("IF", FloatS(pr.IFProp->GetCache(otherChannelInstance))));
              errors.push_back(UTL_ErrorValueInfo("NCO Freq (Carrier - IF)", FloatS(ncoFreqOther)));
              UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                              UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
              return;
            }
          }
        }
        else {
          // Turn Nco off for both channels
          Core::Resource rsrcBoth(rsrc);
          rsrcBoth |= otherChannelRsrcItem;
          Core::HWContext::ResourcePusher push(hwc, rsrcBoth);
          std::ostringstream ncoErrMsg;
          bool isAdc6dBGain(false);
          bool setNcoFreqStatus = SetNcoFreq(hwc, false, isAdc6dBGain, 0, 0, ncoErrMsg); // freqs are ignored for disable
          if(setNcoFreqStatus == false) {
            // Cannot get here with EUT. Verified by stepping in with debugger.
            std::ostringstream pinName;
            pinName << lastSelection.pinSRecName;
            std::ostringstream stm;
            stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_PREPARE::Write(). "
                << "SetNcoFreq off for both channels reports: " << ncoErrMsg.str() << ". First failing pin identified below.";
            UTL_ErrorValueList errors;
            errors.push_back(UTL_ErrorValueInfo("Pins", StringS(pinName.str().c_str())));
            errors.push_back(UTL_ErrorValueInfo("ncoFreq", FloatS(0)));
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                            UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
            return;
          }
        }
        pr.SampleRate     ->SetCache(lastSelection.instance, sample_rate);
        pr.DecimationRatio->SetCache(lastSelection.instance, decimation_ratio);
        pr.ConverterRate  ->SetCache(lastSelection.instance, converter_rate);

        pr.SampleRate     ->SetCache(otherChannelInstance, sample_rate);
        pr.DecimationRatio->SetCache(otherChannelInstance, decimation_ratio);
        pr.ConverterRate  ->SetCache(otherChannelInstance, converter_rate);
        pr.TriggerDelay   ->Write(lastSelection.instance, rsrc, clkSubsystemInfo);
      }
      waveform->SetStatus(lastSelection.pgid, lastSelection.site, UTL_WAVEFORM_STATUS_PREPARED);
    }
    lastSelection.refCount = 0; // deselected
  }

#ifdef WDSP_DEBUG_PREPARE_TIME
  elapsedLastSelectionsLoop = Cosmos::CpuTickTime().time(startTimeLastSelectionsLoop);
#endif

#ifdef WDSP_DEBUG_PREPARE_TIME
  Cosmos::CpuTickTime startTimeProgramClockSubsystemLoop;
#endif
  bool isExtendedValidation(UTL_DRIVER_MANAGER::IsExtendedValidation());
  bool isRecordingRFDSP = suppRef.IsRecordingRFDSP(); //is RF DSP recorder tool currently recording?

  std::vector<ProgClockSubsystemTask*> taskTbl; // Used for extended validation and/or RF DSP Recording within Prepare statement call.
  
  // Program Clock Subsytem
  if (!redundant) {
    for (auto itr(clockInfos.begin()), etr(clockInfos.end()); itr != etr; ++itr) {
        auto prev(prevClockInfoMap.find(itr->first));  // Clock programming occurs in background.  It takes up to 20mSec.
        ProgClockSubsystemTask *task(prev == prevClockInfoMap.end()
                                     ? new ProgClockSubsystemTask(itr->first, xsegUtpSyncRsrc, itr->second)
                                     : new ProgClockSubsystemTask(itr->first, xsegUtpSyncRsrc, itr->second, prev->second));
        IDriver::BackGroundMgr::get().insertTask(task);
        if (isExtendedValidation || isRecordingRFDSP) taskTbl.push_back(task); // For JesdExtended error below / saving RF DSP Record

        prevClockInfoMap[itr->first] = itr->second; // Save for following prepares.
        for (Core::SlotRsrcIter i_slot(xsegUtpSyncRsrc); !i_slot.atEnd(); ++i_slot) {
            if (i_slot.getSlotId() == itr->first)
                Prepare_xsegUtpSyncRsrc |= i_slot->getFirstResourceItem();
        }
    }
  }

#ifdef WDSP_DEBUG_PREPARE_TIME
  elapsedProgramClockSubsystemLoop = Cosmos::CpuTickTime().time(startTimeProgramClockSubsystemLoop);
#endif

  if (isExtendedValidation || isRecordingRFDSP) {
      ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
      for(auto task : taskTbl)
      {
          if (isExtendedValidation)
            task->printJesdExtendedValidationError(); // Print extended warning if any.
            
          if (isRecordingRFDSP)
            task->addRFDSPRecord();
      }
  }
  
  else hwc.usDelay() |= IDriver::BackGroundMgr::get().getDelayItem(); // Stick delay item in hwc for pending delays.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc); // Process exceptions and dispose any tasks that have been completed

#ifdef WDSP_DEBUG_PREPARE_TIME
  elapsedTotal = Cosmos::CpuTickTime().time(startTimeTotal);
  hwc.getCOut() << "WDSP_PR_PREPARE::Write ExecTime, Prolog, LastSelectionsLoop, ProgramClockSubsystemLoop, Total" << std::endl;
  hwc.getCOut() << "WDSP_PR_PREPARE::Write ExecTime, "
                << Cosmos::SecondsValue(elapsedProlog) << ", "
                << Cosmos::SecondsValue(elapsedLastSelectionsLoop) << ", "
                << Cosmos::SecondsValue(elapsedProgramClockSubsystemLoop) << ", "
                << Cosmos::SecondsValue(elapsedTotal)
                << std::endl;
#endif
}

void ProgClockSubsystemTask::taskCode()
{
    if (!_kayakMod) return; // Crash protect
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    // Need all resources for programming clock because the clock
    // touches fir filters and fir filters are per resource.
    Core::HWContext::ResourcePusher push(hwc, _slotRsrcs);
    const WDSPSupport &suppRef(WDSPSupport::reference());

    // Program fpga 2x gain if required.
    // should be done here to match ADC 6db gain done in clk subsystem.
    bool isAdc6dBGain(false);
    bool isFpga2xGain(false);
    WDSPADCSupport::reference().GetGainControl(_clockInfo.adc.Block1_Decimation,
                                               _clockInfo.sail.Block2_Decimation,
                                               (wdsp_complex == _clockInfo.captureType),
                                               _clockInfo.isSweptS, isAdc6dBGain, isFpga2xGain);

    for (Core::SegmentRsrcIter segItr(_slotRsrcs); !segItr.atEnd(); ++segItr) {
        using namespace LTXC::WDSP_DIG::SEG1::SAIL;
        reg.setResource(Core::SitelessHwResource(*segItr));
        if (isFpga2xGain)
            reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE | DIG_DSP_GAIN_2X);
        else
            reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);
      }

    if (!_hasPrev)
        _status = suppRef.ProgramClockSubsystem(hwc, _clockInfo); // First time that this slot is programmed
    else
        _status = suppRef.ProgramClockSubsystem(hwc, _clockInfo, _prevClkInfo); // Previously programmed; just program changes

    if ((_status == WDSPSupport::Success) || (_status == WDSPSupport::SuccessAndSyncJesd)) {
        for (Core::SlotRsrcIter i_slot(_utpSyncRsrcs); !i_slot.atEnd(); ++i_slot) {
            if (i_slot.getSlotId() == _slot ) {
            // Only need to issue a UTP sync, when it is needed, to the master channel of the slot - after the slot's clock subsystem was programmed
                Core::Resource pxsegUtpSyncRsrc(i_slot->getFirstResourceItem());
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
                std::cout << "WDSP_PR_PREPARE::Write Issuing DIG_XSEG_CTL_UTP_SYNC to resource: " << pxsegUtpSyncRsrc << std::endl;
#endif
                using namespace LTXC::WDSP_DIG::SEG1::SAIL;
                reg.setResource(pxsegUtpSyncRsrc);
                reg.write(DIG_XSEG_CTL, DIG_XSEG_CTL_UTP_SYNC);
                break;
            }
        }
    }
    {
        using namespace LTXC::WDSP_DIG::SPIBUS::KAYAK;
        reg.setRegisterBus(_slotRsrcs.getFirstResourceItem().getInstrument().getRegisterBusByName("Kayak"));
        _kayakStatus = reg.read(KAYAK_STATUS_Kayak);
    }
}

bool ProgClockSubsystemTask::hasException() const
{
    if (IDriver::BackGroundMgr::Task::hasException()) return true;
    return !((_status == WDSPSupport::Success) || (_status == WDSPSupport::SuccessAndSyncJesd)) 
        || (_kayakStatus & KAYAK_STATUS_Kayak_CLK_JESD_BUSY);
}

void ProgClockSubsystemTask::printJesdExtendedValidationError() const
{
    if ((_status == WDSPSupport::SuccessAndSyncJesd) && !hasException()) {
        std::ostringstream stm;
        stm.precision(6);
        stm << UTL_BOARD_NAME_WDSP << ": Warning slot /*" << _slot << "*/"
            << " request for converter rate " << fixed << _clockInfo.converterRate
            << " and decimation " << _clockInfo.decimationFactor
            << " caused link re-training.";
        UTL_ReportExtValidationWarning(stm.str().c_str());
    }
}

void ProgClockSubsystemTask::addRFDSPRecord()
{
    if ((_status == WDSPSupport::SuccessAndSyncJesd || _status == WDSPSupport::Success) && !hasException()) 
    {
    
        WDSPSupport &suppRef(WDSPSupport::reference());
        const std::string testID    = suppRef.GetProgramContextString();
        const std::string altString = _hasPrev? suppRef.FindAlternateDsp(_clockInfo, _prevClkInfo) : "Nothing to report";
        const bool resyncNeeded     = (_status == WDSPSupport::SuccessAndSyncJesd);
    
        // Compute group number here
        unsigned groupNo = suppRef.GetResyncGroup(_clockInfo.adc.Block1_Decimation, _clockInfo.converterRate);

        suppRef.addRFDSPRecord(_clockInfo.sampleRate, 
                               _clockInfo.converterRate, 
                               _clockInfo.adc.Block1_Decimation, 
                               std::pow(2, _clockInfo.sail.Block2_Decimation), 
                               _clockInfo.measureType,
                               testID, 
                               resyncNeeded, 
                               altString,
                               groupNo,
                               _slot);
    }
}

void ProgClockSubsystemTask::checkForErrors()
{ // This runs in the UTL mainthread when the task is complete.
    if (IDriver::BackGroundMgr::Task::hasException() || !isDone()) {
        IDriver::BackGroundMgr::Task::checkForErrors();
        prevClockInfoMap.erase(_slot);
        Prepare_xsegUtpSyncRsrc -= _slotRsrcs;
        return;
    }
    if (!((_status == WDSPSupport::Success) || (_status == WDSPSupport::SuccessAndSyncJesd))) {
        std::ostringstream stm;
        prevClockInfoMap.erase(_slot);
        Prepare_xsegUtpSyncRsrc -= _slotRsrcs;
        // Cannot get here with EUT. Can only get here if support_lib ClockSubsystemTable issue.
        //Verified by stepping in with debugger.
        stm << UTL_BOARD_NAME_WDSP << ":WDSPDDSSupport::ProgramClockSubsystem() returned " << _status << " for slot " << _slot << ": ";
        switch (_status) {
        case WDSPSupport::ProgramDdsErr:
            stm << "Failed to Program DDS.";
            break;
        case WDSPSupport::LinkStateBad:
            stm << "JESD link failed to Sync.";
            break;
        case WDSPSupport::Timeout:
            stm << "Operation timed out.";
            break;
        default:
            stm << "Unknown error state";
            break;
        }
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
        return;
    }
    using namespace LTXC::WDSP_DIG::SPIBUS::KAYAK;
    if (_kayakStatus & KAYAK_STATUS_Kayak_CLK_JESD_BUSY ) {
        // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": KAYAK_STATUS:CLK_JESD_BUSY is set, slot=" << _slot;
        stm << ", KAYAK_STATUS=0x" << std::setw(4) << std::setfill('0') << std::hex << _kayakStatus << std::dec;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
        return;
    }
}

//-------------------------------------------------------------------------------
void WDSP_PR_PREPARE::Init(int instance, const Core::Resource &rsrc)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy();
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  if ( Prepare_xsegUtpSyncRsrc.hasIntersect(rsrc) ) {
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
    std::cout << "WDSP_PR_PREPARE::Init purging resource: " << rsrc << std::endl;
#endif
    Prepare_xsegUtpSyncRsrc -= rsrc;
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_TUNING_WORD
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
bool  WDSP_PR_TUNING_WORD::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_TUNING_WORD::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TUNING_WORD::Validate");

  const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&)value;
  switch (st.Task) {
  case UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK:
    {
      // Validate that points, utp's, loops, are within their individual constraints.
      // Enabling Swepts means using the ddc in the fpga so ddc is true (complex capture is used).
      bool const ddc(true);
      unsigned short const ddc_factor(ddc ? 2 : 1);

      // Samples
      unsigned samples(st.Points);
      if ((samples < 1) || (samples > (MAX_SAMPLES / ddc_factor))) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TUNING_WORD::Validate(). "
            << "Points out of range.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("ddc_factor", UnsignedS(ddc_factor)));
        errors.push_back(UTL_ErrorValueInfo("MAX_SAMPLES", UnsignedS(MAX_SAMPLES)));
        errors.push_back(UTL_ErrorValueInfo("Min points", UnsignedS(1)));
        errors.push_back(UTL_ErrorValueInfo("Max points = (MAX_SAMPLES / ddc_factor)", UnsignedS((MAX_SAMPLES / ddc_factor))));
        errors.push_back(UTL_ErrorValueInfo("Points", UnsignedS(samples)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // utp averages
      unsigned utpAverages(st.UtpAvgs);
      if ((utpAverages < MIN_UTP_AVERAGES) || (utpAverages > MAX_UTP_AVERAGES)) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TUNING_WORD::Validate(). "
            << "UTP Averages out of range.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("MAX_UTP_AVERAGES", UnsignedS(MAX_UTP_AVERAGES)));
        errors.push_back(UTL_ErrorValueInfo("Min UTP Averages", UnsignedS(MIN_UTP_AVERAGES)));
        errors.push_back(UTL_ErrorValueInfo("UTPAverages", UnsignedS(utpAverages)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // loops
      unsigned loops(st.Loops);
      if ((loops < MIN_LOOP_COUNTS) || (loops > MAX_LOOP_COUNTS)) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TUNING_WORD::Validate(). "
            << "Loop Count out of range.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("MIN_LOOP_COUNTS", UnsignedS(MIN_LOOP_COUNTS)));
        errors.push_back(UTL_ErrorValueInfo("MAX_LOOP_COUNTS", UnsignedS(MAX_LOOP_COUNTS)));
        errors.push_back(UTL_ErrorValueInfo("Loop Count", UnsignedS(loops)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }

      // FirFilter Coeffs
      // If number of fir filter coefficients = 0 then it's not an error.  
      // The driver just won't try to program the fir filters.
      unsigned firFilterSize(st.FirFilterCoeffs.size());
      if ((firFilterSize > 0) && (firFilterSize != FIR_FILTER_SAMPLES)) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TUNING_WORD::Validate(). "
            << "Incorrect number of Fir Filter Coefficients.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Expected Number of Fir Filter Coefficients", UnsignedS(FIR_FILTER_SAMPLES)));
        errors.push_back(UTL_ErrorValueInfo("Actual Number of Fir Filter Coefficients", UnsignedS(firFilterSize)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }
    }
    break;

    // nothing to validate for these tasks
  case UTL_DSP_TUNING_WORD_WRITE_TASK:
  case UTL_DSP_TUNING_WORD_READ_TASK:
  case UTL_DSP_TUNING_WORD_DUMP_TASK:
  case UTL_DSP_TUNING_WORD_CACHE_TASK:
  case UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK:
  case UTL_DSP_TUNING_WORD_GET_FTW_TASK:
    break;

  default:
    {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_TUNING_WORD::Validate: Invalid task " << st.Task;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
    break;
  }
  return true;
}

//-------------------------------------------------------------------------------
void WDSP_PR_TUNING_WORD::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_TUNING_WORD::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TUNING_WORD::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&)value;
  switch (st.Task) {
  case UTL_DSP_TUNING_WORD_WRITE_TASK:
    {
      uint32_t tune_h((st.TuningWord >> 32) & 0xFFFF);
      uint32_t tune_l(st.TuningWord & 0xFFFFFFFF);

      Core::Register &reg(hwc.getRegister());

      // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
      // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
      // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
      Core::Resource rsrc;

      for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
        utl_PinSRec const &pinSRec(*pinItr);
        rsrc |= pinSRec.GetTesterBusResourceItem();
      }

      Cosmos::MicroSecDelay tuneMicroSecDelay;
      for (Core::SegmentRsrcIter i_seg(rsrc); !i_seg.atEnd(); ++i_seg) {
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
        std::cout << "WDSP_PR_TUNING_WORD::Write Updating FPGA DDC Tuning Word for resource(s): " << *i_seg << std::endl;
#endif
        reg.setResource(*i_seg);
        reg.write(DIG_TUNE_H, tune_h);
        reg.write(DIG_TUNE_L, tune_l);
        tuneMicroSecDelay |= reg.getTag(0).get();
      }
      // Wait for all TUNE_L/H be written, before continuing
      tuneMicroSecDelay.wait();

      if ( rsrc.any() ) {
        // Force the boards with the updated FPGA DDC tuning words to resync the DDC's by setting the DIG_XSEG_CTL_UTP_SYNC bit.
        // Handling that the UTP sync has completed is in the WDSP_PR_GENERATE_TRIGGERS.
        for (Core::SlotRsrcIter i_slot(rsrc); !i_slot.atEnd(); ++i_slot) {
          // Only need to issue a UTP sync to the master channel of the slots that had an FPGA DDC tuning word updated
          Core::Resource xsegUtpSyncRsrc(i_slot->getFirstResourceItem());
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
          std::cout << "WDSP_PR_TUNING_WORD::Write Issuing DIG_XSEG_CTL_UTP_SYNC to resource: " << xsegUtpSyncRsrc << std::endl;
#endif
          reg.setResource(xsegUtpSyncRsrc);
          reg.write(DIG_XSEG_CTL, DIG_XSEG_CTL_UTP_SYNC);
          TuningWord_xsegUtpSyncRsrc |= xsegUtpSyncRsrc;
        }
      }
    }
    break;

  case UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK:
    {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinMLIter pinItr;

      // could be called from RF as SweptS for setup A then SweptS for setup B.
      // for items in A not in B, want to delete instances, clear the TW and disable the FIR_FILTER.
      Core::Resource disablePinRsrc;

      if (!isSweptSSet.empty()) {
        Core::Resource purgeRsrc;
        Cosmos::MicroSecDelay tuneMicroSecDelay;

        for ( IsSweptSSet::iterator it = isSweptSSet.begin(); it != isSweptSSet.end(); ++it ) {
          int instance(*it);
          bool found(false);
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {            
            if (instance == (*pinItr).GetInstance()) {
              found = true;
              break;
            }
          }
          if (!found) {
            Core::Resource tmprsrc(instanceToResourceMap[instance]);
            disablePinRsrc |= tmprsrc;
            reg.setResource(tmprsrc);
            reg.write(DIG_TUNE_H, 0);
            reg.write(DIG_TUNE_L, 0);
            tuneMicroSecDelay |= reg.getTag(0).get();
            pr.FirFilter->SetCache(instance, false);

            if ( TuningWord_xsegUtpSyncRsrc.hasIntersect(tmprsrc) ) {
              purgeRsrc |= tmprsrc;
            }
          }
        }
        isSweptSSet.clear();
        // Wait for all TUNE_L/H be written, before continuing
        tuneMicroSecDelay.wait();

        if ( purgeRsrc.any() ) {
          TuningWord_xsegUtpSyncRsrc -= purgeRsrc;
        }
      }

      // Check if UtpAvgs fit in capture memory or calculate MaxUtpAvgs that does fit.
      // Enabling Swepts means using the ddc in the fpga so ddc is true (complex capture is used).
      bool const ddc(true);
      unsigned short const ddc_factor(ddc ? 2 : 1);
      unsigned maxSamples(MAX_SAMPLES / ddc_factor);
      unsigned captureSize(ComputeCaptureSize(ddc, st.Points)); // min 128 and mod compliant
      if((st.Loops * st.UtpAvgs) > 1) 
        captureSize = GetModPaddedValue(ddc, captureSize);
      u_int64_t totalSize(st.Loops * st.UtpAvgs * captureSize);
      if (totalSize <= maxSamples) {
        st.MaxUtpAvgs = st.UtpAvgs;
      }
      else {
        st.MaxUtpAvgs = maxSamples / (st.Loops * captureSize);
      }

      // Determine which resources need fir filter enabled and coefficients loaded.
      Core::Resource enablePinRsrc;
      Core::Resource loadPinRsrc;
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const utl_PinSRec& pinSRec = *pinItr;
        int instance(pinSRec.GetInstance());
        isSweptSSet.insert(instance);
        pr.FirFilter->SetCache(instance, true);
        enablePinRsrc |= pinSRec.GetTesterBusResourceItem();
        bool cacheEqual = FirFilterCoeffs::reference().CompareAndUpdateCoefficientCache(instance, st.FirFilterCoeffs);
        if (false == cacheEqual) {
          loadPinRsrc |= pinSRec.GetTesterBusResourceItem();
        }
      }

      // Program the Fir Filters
      // Do this before enabling fir filters so we don't end up with enabled fir filter pins without valid coefficients.
      if ((!loadPinRsrc.empty()) && (st.FirFilterCoeffs.size() == FIR_FILTER_SAMPLES)) {
        Core::HWContext::ResourcePusher push(hwc, loadPinRsrc);
        std::string errorstr("");
        WDSPADCSupport::wdspFirCoefficientErr result = WDSPADCSupport::reference().SetFirFilterCoefficients(hwc, st.FirFilterCoeffs, errorstr);
        if (result != WDSPADCSupport::FirSuccess) {
          // invalidate all cache for resources since we don't know which ones failed to program.
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            FirFilterCoeffs::reference().InvalidateCoefficientCache((*pinItr).GetInstance());
          }
          if (result == WDSPADCSupport::InvalidFirCoeff) {
            std::ostringstream stm;
            stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TUNING_WORD::Write(). "
                << "Fir Filter Coefficients must be in the range [-1, 1). First failing pin identified below.";
            UTL_ErrorValueList errors;
            errors.push_back(UTL_ErrorValueInfo("Issue", StringS(errorstr.c_str())));
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                            UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
          }
          else {
            // Cannot get here with EUT. Verified by stepping in with debugger.
            UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_TUNING_WORD::Write: SetFirFilterCoefficients failed");
          }
          return;
        }
      }

      // enable the Fir Filters.
      if (!enablePinRsrc.empty()) {
        Core::HWContext::ResourcePusher push(hwc, enablePinRsrc);
        if(WDSPADCSupport::reference().SetFirFilterBypass(hwc, false) != WDSPADCSupport::FirSuccess) {
          // Cannot get here with EUT. Verified by stepping in with debugger.
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_TUNING_WORD::Write: SetFirFilterBypass(false) failed");
        }
      }

      // disable the Fir Filters that are no longer used
      if ( !disablePinRsrc.empty() ) {
        Core::HWContext::ResourcePusher push(hwc, disablePinRsrc);
        if(WDSPADCSupport::reference().SetFirFilterBypass(hwc, true) != WDSPADCSupport::FirSuccess) {
          // Cannot get here with EUT. Verified by stepping in with debugger.
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_TUNING_WORD::Write: SetFirFilterBypass(true) failed");
        }
      }
    }
    break;

  case UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK:
    {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      Core::Resource disableRsrc;
        
      // erase instances from the set
      if (!isSweptSSet.empty()) {
        Core::Resource purgeRsrc;
        Cosmos::MicroSecDelay tuneMicroSecDelay;

        // write the tuning words to 0 and set resources to disable FIR_FILTER.
        for ( IsSweptSSet::iterator it = isSweptSSet.begin(); it != isSweptSSet.end(); ++it ) {
          int instance(*it);
          Core::Resource tmprsrc(instanceToResourceMap[instance]);
          disableRsrc |= tmprsrc;
          reg.setResource(tmprsrc);
          reg.write(DIG_TUNE_H, 0);
          reg.write(DIG_TUNE_L, 0);
          tuneMicroSecDelay |= reg.getTag(0).get();
          pr.FirFilter->SetCache(instance, false);

          if ( TuningWord_xsegUtpSyncRsrc.hasIntersect(tmprsrc) ) {
            purgeRsrc |= tmprsrc;
          }
        }
        isSweptSSet.clear();
        // Wait for all TUNE_L/H be written, before continuing
        tuneMicroSecDelay.wait();

        if ( purgeRsrc.any() ) {
#if 1
          TuningWord_xsegUtpSyncRsrc -= purgeRsrc;
#else
          TuningWord_xsegUtpSyncRsrc.clear();  // Since SweptS mode is being disabled, TBD if this would be faster and correct behavior // FIXME
#endif
        }
      }

      // disable the Fir Filters
      if ( !disableRsrc.empty() ) {
        Core::HWContext::ResourcePusher push(hwc, disableRsrc);
        if(WDSPADCSupport::reference().SetFirFilterBypass(hwc, true) != WDSPADCSupport::FirSuccess) {
          // Cannot get here with EUT. Verified by stepping in with debugger.
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_TUNING_WORD::Write: SetFirFilterBypass(true) failed");
        }
      }
    }
    break;

  case UTL_DSP_TUNING_WORD_GET_FTW_TASK:
    {
      // This matches how DigHB calculates TuningWord.
      // Use the SweptS constants where applicable

      static const unsigned64 accumulatorSize(static_cast<unsigned64>(1) << 48); // 0x1000000000000
      static const double ifFreq(204.9e6);
      static const double loFreqOffset(5.0e6);
      static const double sampleRate(sweptSConverterRate / (sweptSFpgaDownsample * sweptSAdcDecimation)); // 204.8e6;

      // the passed in frequency is the DDS freq
      double signalFreq (ifFreq - st.Frequency);
      double Nyquist(sampleRate/2.0);
      int NyquistBand((int)(fabs(signalFreq)/Nyquist));

      double loFreq;
      if ( (NyquistBand & 1) == 0 )
        loFreq = fabs(signalFreq)-(((double)NyquistBand)*Nyquist);
      else
        loFreq = (((double)NyquistBand +1)*Nyquist)-fabs(signalFreq);

      loFreq += loFreqOffset;

      double R = fmod(fabs(loFreq),sampleRate);
      unsigned64 tuningWord = (unsigned64)((R/sampleRate) * accumulatorSize);
      if ( loFreq < 0.0 )
        tuningWord = accumulatorSize - tuningWord;

#if 0
      std::cout << "signalFreq:" << signalFreq
                << " Nyquist:" << Nyquist
                << " NyquistBand:" << NyquistBand
                << " loFreq:" << loFreq
                << " R:" << R
                << " tuningWord:" << tuningWord
                << std::endl;
#endif

      st.TuningWord = tuningWord;
    }
    break;

  case UTL_DSP_TUNING_WORD_READ_TASK:
  case UTL_DSP_TUNING_WORD_DUMP_TASK:
  case UTL_DSP_TUNING_WORD_CACHE_TASK:
  default:
    break;
  }
}

//-------------------------------------------------------------------------------
bool WDSP_PR_TUNING_WORD::IsSweptS(int instance)
{
  Region_Timer rt("WDSP_PR_TUNING_WORD::IsSweptS", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TUNING_WORD::IsSweptS");

  bool result(false);
  IsSweptSSet::iterator it = isSweptSSet.find(instance);
  if (it != isSweptSSet.end()) {
    result = true;
  }

  return result;
}

//-------------------------------------------------------------------------------
void WDSP_PR_TUNING_WORD::Init(int instance, const Core::Resource &rsrc)
{
  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  // write registers to default
  reg.setResource(rsrc);  // needed for SAIL registers
  reg.write(DIG_TUNE_H, 0);
  reg.write(DIG_TUNE_L, 0);

  if ( TuningWord_xsegUtpSyncRsrc.hasIntersect(rsrc) ) {
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
    std::cout << "WDSP_PR_TUNING_WORD::Init purging resource: " << rsrc << std::endl;
#endif
    TuningWord_xsegUtpSyncRsrc -= rsrc;
  }

  // erase the instance
  IsSweptSSet::iterator it = isSweptSSet.find(instance);
  if (it != isSweptSSet.end()) {
    isSweptSSet.erase(it);
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_CLOCK_PARAMS
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
void WDSP_PR_CLOCK_PARAMS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_CLOCK_PARAMS::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_CLOCK_PARAMS::Write");

  UTL_DSP_CLOCK_PARAMS_STRUCT& st = (UTL_DSP_CLOCK_PARAMS_STRUCT&)value;

  // update X-seg status to correct path delay
  int instance = (*pins.Begin()).GetInstance();
  WDSPSupport::reference().SetXsegDelayPathReg(pr.Start->IsUserXSegEnable(instance));

  Clk_Subsystem_Info clkSubsystemInfo;
  std::ostringstream clkErrMsg;
  if(!st.IsSweptS) {
    bool clockParamsStatus = GetClockParams(!st.IsDdc, st.DecimationRatio, st.SampleRate, clkSubsystemInfo, clkErrMsg);

    if (clockParamsStatus == false) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_CLOCK_PARAMS::Write(). "
          << clkErrMsg.str() << " for the given pins.";
      UTL_ErrorValueList errors;
      errors.push_back(UTL_ErrorValueInfo("Pins", *propMgr->GetCurrentPins()));
      errors.push_back(UTL_ErrorValueInfo("Is DDC", StringS((st.IsDdc ? "true" : "false"))));
      errors.push_back(UTL_ErrorValueInfo("Decimation Ratio", st.DecimationRatio));
      errors.push_back(UTL_ErrorValueInfo((st.DecimationRatio == UTL_VOID) ? "Sample Rate" : "Converter Rate", st.SampleRate));
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                      UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
      return;
    }
  }

  // Update output fields so that they will be available for Reddragon and Waveform update
  if(st.IsSweptS) {
    st.ComputedSampleRate      = sweptSEffectiveSampleRate;
    st.ComputedDecimationRatio = sweptSEffectiveDecimation;
    st.ComputedConverterRate   = sweptSConverterRate;
    st.ComputedModulo          = 1; // not used by wdsp
  }
  else {
    st.ComputedSampleRate      = clkSubsystemInfo.sampleRate;
    st.ComputedDecimationRatio = clkSubsystemInfo.decimationFactor;
    st.ComputedConverterRate   = clkSubsystemInfo.converterRate;
    st.ComputedModulo          = 1; // not used by wdsp
  }

#if 0 // FIXME
  // update cache
  for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
    int instance = (*i_pin).GetInstance();
    int segId((*i_pin).GetTesterBusResourceItem().getRegisterBus().getUid());

    pr.DownconversionStatus->SetCache(instance, st.IsDdc);
    pr.SampleRate->SetCache(instance, clkSubsystemInfo.sampleRate);
    pr.DecimationRatio->SetCache(instance, clkSubsystemInfo.decimationFactor);
    pr.ConverterRate->SetCache(instance, clkSubsystemInfo.converterRate);

    int otherChannelInstance(GetOtherChannelInstance(segId, instance));
    pr.DownconversionStatus->SetCache(otherChannelInstance, st.IsDdc);
    pr.SampleRate->SetCache(otherChannelInstance, clkSubsystemInfo.sampleRate);
    pr.DecimationRatio->SetCache(otherChannelInstance, clkSubsystemInfo.decimationFactor);
    pr.ConverterRate->SetCache(otherChannelInstance, clkSubsystemInfo.converterRate);
  }
#endif
}

void WDSP_PR_DECIMATION_STAGES::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_DECIMATION_STAGES::Read", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_DECIMATION_STAGES::Read");

  UTL_DSP_DECIMATION_STAGES_STRUCT& st = (UTL_DSP_DECIMATION_STAGES_STRUCT&)value;

  auto pin = *pins.Begin();

  auto iter = prevClockInfoMap.find(pin.GetBoardSlot());
  if(iter == prevClockInfoMap.end())
  {
    //std::cout << " NO CLOCK INFO" << std::endl;
    return;
  }

  Clk_Subsystem_Info clkInfo = iter->second;
  st.total = clkInfo.decimationFactor;
  st.firstStage = clkInfo.adc.Block1_Decimation;
  st.secondStage = clkInfo.sail.Block2_Decimation;
}

//-------------------------------------------------------------------------------
// WDSP_PR_CALC_CAPTURE_TIME::Write()
//-------------------------------------------------------------------------------
void WDSP_PR_CALC_CAPTURE_TIME::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_CALC_CAPTURE_TIME::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_CALC_CAPTURE_TIME::Write");

  // get reference to structure
  UTL_DSP_CALC_CAPTURE_TIME_STRUCT& st = (UTL_DSP_CALC_CAPTURE_TIME_STRUCT&)value;

  // Capture size must be mod 32(real) or mod 16 (complex) with a minimum of 128
  unsigned long modVal(st.IsDdc ? 16 : 32), minVal(128);

  unsigned long samples(st.Samples);
  samples = modVal*(1+(samples-1)/modVal);
  samples = std::max(samples, minVal);

  // If UTP is enabled need to account for 1 more utp sync in the capture time.
  // Worse case is we just missed the sync and need to wait until the next UTP period.
  const unsigned utpOverhead(st.IsUtpSync ? 1 : 0);

  // Compute the capture time
  double captureTime((samples / st.EffectiveSampleRate) * (st.Averages + utpOverhead));

  // Update our pins
  utl_IPinMLIter pinIter;
  utl_IRWFloatM1DIter i_time(st.DigitizerCaptureTimeSec, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    *i_time = captureTime;
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_INITIALIZE
//-------------------------------------------------------------------------------

//-------------------------------------------------------------------------------
void WDSP_PR_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  // Set the Properties to their default values.
  // The rule for Initialize is for boards that have pins that are passed in
  // Initialize all pins on that board.
  //
  // supported Property                        default value          comment
  // --------- ------------------------------- ---------------------- --------------------------------------
  //   yes     Sample Rate                     MIN                    Done in RsrcItemIter(perSegRsrc)
  //   yes     Invalid Measure Value           UTL_FAIL_VALUE         Done in RsrcItemIter(perSegRsrc)
  //   yes     Timeout                         1.0                    Done in TIMEOUT
  //   yes     Connect State                   CONNECT_OFF            Not Implemeted Yet
  //   yes     Decimation Ratio                1                      Done in RsrcItemIter(perSegRsrc)
  //   yes     Downconversion                  OFF                    Done in RsrcItemIter(perSegRsrc)
  //   yes     Trigger                         None                   Done in TriggerConnect
  //   yes     Trigger Sync Ref                ""                     Done in TriggerConnect
  //   yes     Trigger Delay                   0.0                    Done in TriggerDelay
  //   yes     Fir Filter                      Disabled (false)       Done in InitClkSubsystem
  //   yes     Fir Filter Load                 defaults               Done in InitClkSubsystem
  //   yes     UTP Averaging                   Disabled (1)           Done in RsrcItemIter(perSegRsrc)
  //   yes     Overrange Flag                  false                  Done with register write and in RsrcItemIter(perSegRsrc)
  //   yes     Waveforms                       Unselected             Done in generic
  //   yes     NCO Tuning Word                 0                      Done in RsrcItemIter(perSegRsrc)
  //   yes     Capture                         Disarmed, terminated   Done with register write
  //   yes     Resequencing of data            Disabled               Not Implemeted Yet
  //   yes     Captured Data Pointers          Reset to origin        Done with register write
  //   yes     Capture type                    Real                   Done in RsrcItemIter(perSegRsrc)
  //   yes     Capture Sample Count            0                      Done with register write
  //   yes     Num Averages                    1                      Done in RsrcItemIter(perSegRsrc)
  //   yes     Loop Count                      1                      Done in RsrcItemIter(perSegRsrc)
  //   yes     ADC Initialized                 initialized            Done in InitClockSubSystem
  //   yes     Converter Rate                  Min                    Done in RsrcItemIter(perSegRsrc)
  //   yes     Points                          1                      Done in RsrcItemIter(perSegRsrc)
  //   yes     FilterFrequency                 0.0                    Done in RsrcItemIter(perSegRsrc)
  //   yes     Downconversion Status           false                  Done in RsrcItemIter(perSegRsrc)
  //   yes     UTP Sync                        false                  Done in RsrcItemIter(perSegRsrc)
  //   yes     UTP Period                      ??                     Done in InitClkSubsystem
  //   yes     Carrier                         0.0                    Done in RsrcItemIter(perSegRsrc)
  //   yes     IF                              0.0                    Done in RsrcItemIter(perSegRsrc)
  //   yes     Synchronize DDC                 false                  Done in RsrcItemIter(perSegRsrc)
  //   yes     Envelope Power Measurement      disabled
  //   yes     Envelope Power Window           1                      Done in RsrcItemIter(perSegRsrc)
  //   yes     Envelope Power Hold Off         0                      Done in RsrcItemIter(perSegRsrc)
  //   yes     Envelope Power Decimation       1 (no decimation)      Done in RsrcItemIter(perSegRsrc)
  //   yes     Trigger Status Envelope         Disconnect             Done in TriggerConnect
  //   yes     Envelope Trigger Threshold      0.0                    Done in TriggerConnect
  //   yes     Envleope Trigger Filter         0.0                    Done in TriggerConnect
  //   yes     Envelope Trigger Edge           DSP_TRIGGER_RISING     Done in TriggerConnect
  //
  //   no      Decimation Ratio Read           1                      NO_SUPPORT Property
  //   no      Low Precision Mode              Disabled               NO_SUPPORT Property

  Region_Timer rt("WDSP_PR_INITIALIZE::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_INITIALIZE::Write");

  // Update global properties
  propMgr->WriteProperty(UTL_DSP_PR_TIMEOUT, FloatS(WDSP_TIMEOUT_DEF));

  //----------------------------------------------------------------------------
  // This section must be done with ActiveSites
  //----------------------------------------------------------------------------

  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource activeResources;
  utl_IPinMLIter pinItr;

  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    activeResources |= pinItr->GetTesterBusResourceItem();
  }

  // Get the set of slots for active sites for pins
  std::set<unsigned> activeSlots;
  for (Core::SlotRsrcIter i_slot(activeResources); !i_slot.atEnd(); ++i_slot) {
    activeSlots.insert(i_slot.getSlotId());
  }

  //----------------------------------------------------------------------------
  // This section must be done with LoadedSites for the active slots
  //----------------------------------------------------------------------------

  Sites SavedSites = ActiveSites;
  RunTime.SetActiveSites(LoadedSites);

  // Use CpiStatusPooler to determine if status bits are set.
  static const std::string statusAnyBusy ("DIG_PRBS23_BUSY,DIG_CAPTURE_BUSY,DIG_DDR_BIST_BUSY,DIG_CLK_FREQ_BUSY,UTP_READ_BUSY");

  // Use CpiStatusPooler to determine if status bits are not set.
  static const std::string statusDdrDone ("DIG_DDR_INIT_DONE");

  // get hardware context, register and resource objects
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);
  Core::Register &reg(hwc.getRegister());

  // loaded resources
#if 0
  Core::Resource loadedResources(pins.GetFilteredTesterBusResource());
#else
  Core::Resource loadedResources;

  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    loadedResources |= pinItr->GetTesterBusResourceItem();
  }
#endif

  // all Resources used in InitClockSubsystem
  // Stuffed in slot iterator below
  Core::SitelessHwResource allResources;

  Phoenix::CpiStatusPooler statusBusy(hwc, statusAnyBusy);

  // Per Slot Hardware Initialization
  // This is for all pins for each slot
  // regardless of the pins passed into the property.
  for (Core::SlotRsrcIter i_slot(loadedResources); !i_slot.atEnd(); ++i_slot) {
    int slot = i_slot.getSlotId();
    auto activeSlotItr(activeSlots.find(slot));
    if(activeSlotItr == activeSlots.end())
      continue;

    // Clear entry for previously programmed clock values
    prevClockInfoMap.erase(slot);

    // Need to write all channels of a given slot.
    // But need to do this in 2 writes (seg1 and seg2).

    Core::Resource seg1Rsrc("Slot"+std::to_string(slot)+".DIG_1_A");
    seg1Rsrc |= Core::Resource("Slot"+std::to_string(slot)+".DIG_2_A");
    Core::SitelessHwResource seg1RsrcSiteLess(seg1Rsrc);    

    Core::Resource seg2Rsrc("Slot"+std::to_string(slot)+".DIG_3_A");
    seg2Rsrc |= Core::Resource("Slot"+std::to_string(slot)+".DIG_4_A");
    Core::SitelessHwResource seg2RsrcSiteLess(seg2Rsrc);    

    std::vector<Core::SitelessHwResource> segRsrcs;
    segRsrcs.push_back(seg1RsrcSiteLess);
    allResources |= seg1RsrcSiteLess;

    // Need to check that resources for this segment exist.
    // Use one of the ID's to verify resource is valid.

    if (seg2RsrcSiteLess.getSlotId() > -1) {
      segRsrcs.push_back(seg2RsrcSiteLess);
      allResources |= seg2RsrcSiteLess;
    }

    // Write the registers needed per segment.
    for (auto perSegRsrc : segRsrcs) {
      // Initialize per segment registers
      reg.setResource(perSegRsrc); // perSegRsrc is SitelessHwResource
      Core::HWContext::ResourcePusher push(hwc, perSegRsrc);
      WDSPSupport::reference().StopCapture(hwc, true); // clear overrange.
      reg.write(SAIL_TEST_TEMP, 0);
      reg.write(SAIL_CONTROL, SAIL_CONTROL_CH2_START_TRG_WE);
      reg.write(DIG_CONTROL, (DIG_CONTROL_TEST_DDS_EN_WE | DIG_CONTROL_PWR_DEL_COMP_EN_WE | DIG_CONTROL_PATGEN_SYNC_WE |
                              DIG_CONTROL_PATGEN_RATE_WE | DIG_CONTROL_PATGEN_EN_WE | DIG_CONTROL_TEST_RAMP_EN_WE |
                              DIG_CONTROL_XSEG_START_EN_WE | DIG_CONTROL_DDC_EN_WE));
      reg.write(DIG_TEST_DDS_CTL, DIG_TEST_DDS_CTL_PHASE_INC_WE);
      reg.write(DIG_TEST_AUX, (DIG_TEST_AUX_PWR_MEASURE_TEST_WE | DIG_TEST_AUX_PATGEN_RATE_EXT_WE));
      reg.write(DIG_XSEG_CTL, (DIG_XSEG_CTL_START_MASTER_SRC_WE | DIG_XSEG_CTL_START_MASTER_WE | DIG_XSEG_CTL_DDC_EN_WE));
      reg.write(DIG_DSP, DIG_DSP_GAIN_2X_WE);

      // Initialize per resource item values
      for(Core::RsrcItemIter rItr(perSegRsrc); !rItr.atEnd(); ++rItr) {
        Core::SitelessHwResource rsrc(*rItr);
        int instance(resourceToInstanceMap[rsrc]);

        // Initialize all of the CACHE properties
        pr.InvalidMeasureValue->SetCache  (instance, WDSP_INVALID_MEASURE_VALUE_DEF);
        pr.SimOverRange->SetCache         (instance, WDSP_SIM_OVERRANGE_DEF);
        pr.ConverterRate->SetCache        (instance, WDSP_CONVERTER_RATE_DEF);
        pr.SampleRate->SetCache           (instance, WDSP_SAMPLE_RATE_DEF);
        pr.DecimationRatio->SetCache      (instance, WDSP_decimationRatioS_DEF);
        pr.FilterFrequency->SetCache      (instance, WDSP_FILTER_FREQUENCY_DEF);
        pr.SynchronizeDdc->SetCache       (instance, WDSP_SYNCHRONIZE_DDC_DEF);
        pr.EnableUTPSync->SetCache        (instance, WDSP_ENABLE_UTP_SYNC_DEF);
        pr.CrossSegmentStatus->SetCache   (instance, WDSP_CROSS_SEGMENT_STATUS_DEF);
        pr.FirFilter->SetCache            (instance, WDSP_FIR_FILTER_DEF);

        // Initialize all of the WRITE properties
        pr.Points->Init                   (instance, rsrc);
        pr.UTPAverages->Init              (instance, rsrc);
        pr.LoopCount->Init                (instance, rsrc);
        pr.FirFilterLoad->Init            (instance, rsrc);
        pr.Downconversion->Init           (instance, rsrc);
        pr.TriggerConnect->Init           (instance, rsrc);
        pr.TriggerDelay->Init             (instance, rsrc);
        pr.TuningWord->Init               (instance, rsrc);
        pr.Prepare->Init                  (instance, rsrc);

        // No need to init hw for Connect Property but only cache as the disconnect already happen
        // above from support_lib
        pr.Connect->InitCache             (instance);

        pr.EnvelopePowerHold->SetCache    (instance, WDSP_ENVELOPE_POWER_HOLD_DEF);
        pr.EnvelopePowerRatio->SetCache   (instance, WDSP_ENVELOPE_POWER_RATIO_DEF);
        pr.EnvelopePowerWindow->SetCache  (instance, WDSP_ENVELOPE_POWER_WINDOW_DEF);
        pr.EnvelopePowerSet->SetCache     (instance, WDSP_ENVELOPE_POWER_SET_DEF);

        // Append a timeout to busy
        reg.setResource(rsrc);
        statusBusy.append(reg, usTimeoutMaxBusy);
      }
    }
    pr.Start->InitCache(slot);
  }

  // Initialize SELECTED_PATTERN_NAME by clearing the refCnt of the LastSelections cache.
  // Per David L, Don't clear the map but set refCount to 0.

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const channelResId(WDSPConfigSupport::getDigChannelFirstRsrcItem(pinItr->GetTesterBusResourceItem()).getRsrcNum());
    SelectionMap::iterator itr(lastSelections.find(channelResId));
    if (itr != lastSelections.end())
      itr->second.refCount = 0; // deselected
  }

  // Per Slot STATUS Check
  for (Core::SlotRsrcIter i_slot(loadedResources); !i_slot.atEnd(); ++i_slot)
  {
    int slot = i_slot.getSlotId();
    auto activeSlotItr(activeSlots.find(slot));
    if(activeSlotItr == activeSlots.end())
      continue;

    // STATUS is per segment so only need 1 resource per segment.
    // Need to check per segment and not by the pins that were passed in.
    Core::Resource seg1Rsrc("Slot"+std::to_string(slot)+".DIG_1_A");
    Core::Resource seg2Rsrc("Slot"+std::to_string(slot)+".DIG_3_A");

    Core::SitelessHwResource seg1RsrcSiteLess(seg1Rsrc);    
    Core::SitelessHwResource seg2RsrcSiteLess(seg2Rsrc);    

    std::vector<Core::SitelessHwResource> segRsrcs;
    segRsrcs.push_back(seg1RsrcSiteLess);

    // Need to check that resources for this segment exist.
    // Use one of the ID's to verify resource is valid.

    if (seg2RsrcSiteLess.getSlotId() > -1)
      segRsrcs.push_back(seg2RsrcSiteLess);

    for (auto perSegRsrc : segRsrcs) {
      // check if the DIG_DDR_INIT_DONE Bit is not set (should be set)
      reg.setResource(perSegRsrc);
      Core::HwStatus::ItemPtr statusDDRDone(reg.getStatusItem(statusDdrDone).get());
      if (statusDDRDone->isClear() && !isSimMode) {
        // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
        std::ostringstream msg;
        msg << "WDSP_PR_INITIALIZE: DIG_DDR_INIT_DONE is not set for resource " << perSegRsrc;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
      }

      // check if the Status Busy Bits are set (should be cleared)
      Core::Resource const &segRsrcTimedOut(statusBusy.waitAndCheckTimeout(perSegRsrc));
      if (segRsrcTimedOut.any()) {
        // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
        std::ostringstream msg;
        msg << "WDSP_PR_INITIALIZE: Timeout waiting for Busy to clear for resources " << segRsrcTimedOut;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
      }
    }

    // Only one Kayak module per slot (board).
    reg.setRegisterBus(i_slot.getInstrument().getRegisterBusByName("Kayak"));
    unsigned kayak_status = reg.read(KAYAK_STATUS_Kayak);
    if ( kayak_status & KAYAK_STATUS_Kayak_CLK_JESD_BUSY ) {
      // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
      std::ostringstream msg;
      msg << UTL_BOARD_NAME_WDSP << ": KAYAK_STATUS:CLK_JESD_BUSY is set, slot=" << slot;
      msg << ", KAYAK_STATUS=0x" << std::setw(4) << std::setfill('0') << std::hex << kayak_status << std::dec;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
    }
  }

  // initialize clock subsystem
  // Do this after hardware is not busy.
  WDSPSupport &suppRef(WDSPSupport::reference());
  Core::HWContext::ResourcePusher push(hwc, allResources);
  WDSPSupport::wdspClockSubsystemErr err = suppRef.InitClockSubsystem(hwc);
  // Cannot get here with EUT. Can only get here if support_lib ClockSubsystemTable issue.
  //Verified by stepping in with debugger.
  if(err != WDSPSupport::Success) {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ": INITIALIZE failed; WDSPSupport::InitClockSubsystem() returned error " << err << ": ";
    switch (err) {
    case WDSPSupport::ProgramDdsErr:
      stm << "Failed to Program DDS.";
      break;
    case WDSPSupport::LinkStateBad:
      stm << "JESD link failed to Sync.";
      break;
    case WDSPSupport::Timeout:
      stm << "Operation timed out.";
      break;
    default:
      stm << "Unknown error state";
      break;
    }

    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
    return;
  }

  // Initialize UtpPeriod
  Clk_Subsystem_Info clkSubsystemInfo;
  std::string errMsg;
  bool result = suppRef.ProgramUtpPeriod(hwc, false, clkSubsystemInfo, 0.0, errMsg);
  if(result == false) {
    // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ": INITIALIZE failed to execute WDSPSupport::ProgramUtpPeriod(). "
        << "ProgramUtpPeriod reports: " << errMsg ;
    UTL_ErrorValueList errors;
    errors.push_back(UTL_ErrorValueInfo("UTP Enable", BoolS(false)));
    errors.push_back(UTL_ErrorValueInfo("UTP Period", FloatS(0.0)));
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                    UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
    return;
  }

  // Disconnect all resource
  suppRef.Disconnect(hwc, WDSPSupport::SMA); // disconnect from sma

  //----------------------------------------------------------------------------
  // Restore SavedSites
  //----------------------------------------------------------------------------

  RunTime.SetActiveSites(SavedSites);
}

//-------------------------------------------------------------------------------
// WDSP_PR_WAVEFORM
// Delete waveform data
//-------------------------------------------------------------------------------
bool WDSP_PR_WAVEFORM::Validate(const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_WAVEFORM::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_WAVEFORM::Validate");

  UTL_DSP_WAVEFORM_STRUCT const &st = static_cast<UTL_DSP_WAVEFORM_STRUCT const &>(value);
  if ((st.Task != UTL_DSP_WAVEFORM_DELETE_TASK) && (st.Task != UTL_DSP_WAVEFORM_DELETE_ALL_TASK)) {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM::Validate: Invalid task " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }
  return true;
}

void WDSP_PR_WAVEFORM::Write(const UTL_GENERIC_STRUCT& value)
{
  UTL_DSP_WAVEFORM_STRUCT const &st = static_cast<UTL_DSP_WAVEFORM_STRUCT const &>(value);
  // It's the same Waveform data for all the waveform pins, thus no need to iterate per pin

  switch (st.Task) {
  case UTL_DSP_WAVEFORM_DELETE_TASK: {
    // Iterate thru lastSelections and find names equal to the waveform and then
    // remove the lastSelection since the waveform has been deleted.
    // decided to erase selection to keep the map small so iteration thru the map
    // in prepare will not unnecessarily grow over time.

#if 0
    std::cout << "UTL_DSP_WAVEFORM_DELETE_TASK before deletion" << std::endl;
    for (auto const &lastSelection : lastSelections) {
      std::cout << "lastSelections["<<lastSelection.first<<"] ";
      lastSelection.second.Display();
    }
#endif

    for (auto itr=lastSelections.begin(); itr!=lastSelections.end();) {
      Selection &lastSelection(itr->second);
      UTL_DSP_WAVEFORM *selWaveform(dynamic_cast<UTL_DSP_WAVEFORM*>(waveformMgr->FindWaveform(lastSelection.selectedName)));
      if (selWaveform && lastSelection.refCount && (selWaveform->GetName() == st.Waveform->GetName())) {
        auto ptr(itr);
        ++itr;
        lastSelections.erase(ptr);
      }
      else
        ++itr;
    }

#if 0
    std::cout << "UTL_DSP_WAVEFORM_DELETE_TASK after deletion" << std::endl;
    for (auto const &lastSelection : lastSelections) {
      std::cout << "lastSelections["<<lastSelection.first<<"] ";
      lastSelection.second.Display();
    }
#endif

  }
    break;

  case UTL_DSP_WAVEFORM_DELETE_ALL_TASK: {
    // Clear the map since we are deleting all waveforms
     lastSelections.clear();
  }
  break;

  default: // shouldn't get here, Validate will error.
    break;
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_WAVEFORM_READ
//-------------------------------------------------------------------------------
bool WDSP_PR_WAVEFORM_READ::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_WAVEFORM_READ::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_WAVEFORM_READ::Validate");

  waveformDataReadSettings = 0;
  const UTL_DSP_WAVEFORM_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_READ_STRUCT&)value;

  if(st.Task != UTL_DSP_WAVEFORM_READ_TASK)
  {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_READ::Validate: Invalid task " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }

  if (!(waveformMgr->Contains(st.Waveform))) {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_READ::Validate: Undefined waveform \"" << st.Waveform->GetName() << "\"";
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }

  // for each pin/site
  utl_IPinMLIter i_pins;
  utl_IRUnsignedM1DIter i_offset(st.OffsetM1D, i_pins);
  utl_IRUnsignedM1DIter i_count(st.CountM1D, i_pins);
  for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    int instance = (*i_pins).GetInstance();
    unsigned int points = pr.Points->GetCache(instance) * (pr.DownconversionStatus->GetCache(instance) ? 2 : 1) * pr.LoopCount->GetCache(instance);
    if (*i_offset > points) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_READ::Validate: Invalid offset " << *i_offset << ". Max = " << points;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
    if (*i_count > points) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_READ::Validate: Invalid count " << *i_count << ". Max = " << points;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
    if ((*i_offset + *i_count) > points) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_READ::Validate: Invalid slice.";
      UTL_ErrorValueList errors;
      errors.push_back(UTL_ErrorValueInfo("Offset", IntS(*i_offset)));
      errors.push_back(UTL_ErrorValueInfo("Count", IntS(*i_count)));
      errors.push_back(UTL_ErrorValueInfo("Max Offset+Count", IntS(points)));
      errors.push_back(UTL_ErrorValueInfo("Offset + Count", IntS(*i_offset + *i_count)));
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                      UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}

void WDSP_PR_WAVEFORM_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_WAVEFORM_READ::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_WAVEFORM_READ::Write");
  waveformDataReadSettings = &static_cast<UTL_DSP_WAVEFORM_READ_STRUCT const &>(value);
}

//-------------------------------------------------------------------------------
// WDSP_PR_DATABUFF_READ
//-------------------------------------------------------------------------------
void WDSP_PR_DATABUFF_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Region_Timer rt("WDSP_PR_DATABUFF_READ::Write", __FILE__, __LINE__, 0);
    wdspDbgMgr.WDSP_DEBUG("WDSP_PR_DATABUFF_READ::Write");

    const UTL_DSP_DATABUFF_READ_STRUCT &st = static_cast< UTL_DSP_DATABUFF_READ_STRUCT const &>(value);

    if(st.Task != UTL_DSP_DATABUFF_READ_TASK) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_DATABUFF_READ::Write: Invalid task " << st.Task;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
        return;
    }
    if(waveformDataReadSettings == 0) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_DATABUFF_READ::Write() was invoked without prior invocation of WDSP_PR_WAVEFORM_READ::Write";
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
        return;
    }

//    std::string bufName("TempCaptureBuff");
//    const FloatM2D &simData(waveformDataReadSettings->DataM2D);
    
    // attempt to checkout WDSP licenses
    // if licenses are not found then don't check again during program execution for licenses.
    // We don't change while the same program is loaded.
    // But if we did get a license then we can check that we still have the license.

    static LicenseAttributes licenseWDSPFAST(NOT_WDSP_FAST_ATTEMPTED);

    // If we haven't tried getting a license or we are a SUT/EUT then check for license.
    // When it's decided how to check again that we still have the license put that condition here.
    // The issue is we don't want to check every time across the license server because that is really slow.

    bool checkLicense(false);
    if ((licenseWDSPFAST == NOT_WDSP_FAST_ATTEMPTED) || LtxSoftwareUnitTest) {
        checkLicense = true;
    }

    // If we have a license and are a SUT/EUT then testing for the license is done
    // and we don't need to check anymore while running the SUT/EUT

    if (LtxSoftwareUnitTest && (licenseWDSPFAST == WDSP_FAST_LICENSE_OBTAINED)) {
        checkLicense = false;
    }
    if (checkLicense) {
        CheckoutWdspFastLicenses(licenseWDSPFAST);
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    UTL_DSP_WAVEFORM* waveform(waveformDataReadSettings->Waveform);
    ThreadableDataBuffRdr dataBuffReader(waveform->GetName(), st.BuffName);

    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter countItr (waveformDataReadSettings->CountM1D, pinItr);
    utl_IRUnsignedM1DIter offsetItr(waveformDataReadSettings->OffsetM1D, pinItr);
    utl_IRFloatM1DIter multFacItr(st.MultFactor, pinItr);

    u_int64_t maxExpCaptureSize(0);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      ThreadableDataBuffRdr::PinInfo pinInfo;
      pinInfo.pin   = &(*pinItr);
      int  instance = pinInfo.pin->GetInstance();
      int  pinIndex = pinInfo.pin->GetPinIndex();
      SITE site     = pinInfo.pin->GetSite();
      unsigned int read_size = *countItr;
      int user_offset = *offsetItr;

      // waveformDataReadSettings->EnableFIR is not used by WDSP/D
      // because fir coefficients are handled in the ADC

      // warning: WDSP_PR_DATABUFF_READ does not support IsForceHwRead. failVal is returned for all values.
      // sim with waveformDataReadSettings->DataM2D is supported
      if (hwc.isSimMode() && (waveformDataReadSettings->DataM2D != UTL_VOID)) {
          unsigned int simSize = waveformDataReadSettings->DataM2D.GetSize(1);
          if (simSize < read_size) read_size = simSize;
          const double *data_ptr, *dummy;
          auto tmpRref(waveformDataReadSettings->DataM2D[site]);
          tmpRref.GetPointers(data_ptr, dummy);
          data_ptr += (pinIndex * simSize);
          pinInfo.simDRef = data_ptr;
      }
      else pinInfo.simDRef = 0;

      Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
      reg.setResource((*(pinInfo.pin)).GetTesterBusResourceItem());

      bool ddc = pr.DownconversionStatus->GetCache(instance);
      unsigned samples(waveform->GetPoints()[site]);
      unsigned utpAverages = pr.UTPAverages->GetCache(instance);

      double factor = SEG1::SAIL::DIG_MEMDAT_VAL_LSB/utpAverages;
      if (st.MultFactor != UTL_VOID)
          factor *= *multFacItr; // Multiply in user Factor (RF CalFactor).

      int loops = pr.LoopCount->GetCache(instance);
      loops = (loops ? loops : 1);
      u_int64_t captureSize = ComputeCaptureSize(ddc, samples); // min 128 and mod compliant
      u_int64_t expCaptureSize(captureSize*utpAverages*loops);
      unsigned actCaptureSize = reg.read(SEG1::SAIL::DIG_CAPTURE_CNT);
      if(!hwc.isSimMode() && (actCaptureSize != expCaptureSize)) {
        // Cannot get here with EUT but do reach here with HUT.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_DATA::Read:"
            << " captured count /*" << actCaptureSize << "*/ is not equal to expected count " << expCaptureSize;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
        return;
      }
      maxExpCaptureSize = std::max(maxExpCaptureSize, expCaptureSize);

      pinInfo.readSize = read_size;
      pinInfo.offset = user_offset;
      pinInfo.fillVal = pr.InvalidMeasureValue->GetCache(instance);
      pinInfo.ddc = ddc;
      pinInfo.captureSize = captureSize;
      pinInfo.utpAverages = utpAverages;
      pinInfo.loops = loops;
      pinInfo.factor = factor;

      dataBuffReader.addPin(pinInfo);
    }
    // do the read of the hw in a thread if possible
    double readBackTimeout(maxExpCaptureSize*6e-8);
    readBackTimeout = std::max(threadableReaderTimeoutSec, readBackTimeout); // at least 6s (or greater if using valgrind).
    dataBuffReader.waitForDone(readBackTimeout);
    waveformDataReadSettings = 0;
    return;
}

//-------------------------------------------------------------------------------
// WDSP_PR_WAVEFORM_DATA
//-------------------------------------------------------------------------------
void WDSP_PR_WAVEFORM_DATA::Read(utl_IPinML const &pins, FloatM2D &data)
{
  Region_Timer rt("WDSP_PR_WAVEFORM_DATA::Read", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_WAVEFORM_DATA::Read");

  if(waveformDataReadSettings == 0) {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_DATA::Read() was invoked without prior invocation of WDSP_PR_WAVEFORM_READ::Write";
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
    return;
  }

  if(isSimMode && !WDSP_DIG::WDSPConfigSupport::IsForceHwRead) {

    // Walk though simulated data checking for overrange.
    // If any value exceeds the current range, then set simulated overrange flag.
    // Values are used by WDSP_PR_OVERRANGE
    // Values are cleared by WDSP_PR_START and WDSP_PR_INITIALIZE

    for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++) {
      int          instance = (*iter).GetInstance();
      int          pinIndex = (*iter).GetPinIndex();
      SITE         site = (*iter).GetSite();
      unsigned int loops = pr.LoopCount->GetCache(instance);
      loops = (loops ? loops : 1);
      unsigned int dataSize = waveformDataReadSettings->Waveform->GetPoints()[site];
      bool ddc = pr.DownconversionStatus->GetCache(instance);
      // double the dataSize if complexWaveform
      if (ddc)
        dataSize *= 2;

      // if looped measure, adjust dataSize accordingly
      dataSize = dataSize * loops;

      // assume requested size if applicable
      if (dataSize != waveformDataReadSettings->CountM1D[site][pinIndex])
        dataSize = waveformDataReadSettings->CountM1D[site][pinIndex];

      if ((unsigned)data.GetSize(1) >= dataSize) {
        pr.SimOverRange->SetCache(instance, false);

        double *ptr_start, *ptr_stop;
        auto tmpRef(data[site][pinIndex]);
        tmpRef.GetPointers(ptr_start, ptr_stop);

        for (; ptr_start != ptr_stop; ++ptr_start) {
          double d(*ptr_start);
          if ((d < validMin) || (validMax < d)) {
            pr.SimOverRange->SetCache(instance, true);
            break;
          }
        }
      }
    }
    data = waveformDataReadSettings->DataM2D;
  }
  else {

    // attempt to checkout WDSP licenses
    // if licenses are not found then don't check again during program execution for licenses.
    // We don't change while the same program is loaded.
    // But if we did get a license then we can check that we still have the license.

    static LicenseAttributes licenseWDSPFAST(NOT_WDSP_FAST_ATTEMPTED);

    // If we haven't tried getting a license or we are a SUT/EUT then check for license.
    // When it's decided how to check again that we still have the license put that condition here.
    // The issue is we don't want to check every time across the license server because that is really slow.

    bool checkLicense(false);
    if ((licenseWDSPFAST == NOT_WDSP_FAST_ATTEMPTED) || LtxSoftwareUnitTest) {
      checkLicense = true;
    }

    // If we have a license and are a SUT/EUT then testing for the license is done
    // and we don't need to check anymore while running the SUT/EUT

    if (LtxSoftwareUnitTest && (licenseWDSPFAST == WDSP_FAST_LICENSE_OBTAINED)) {
      checkLicense = false;
    }
    if (checkLicense) {
      CheckoutWdspFastLicenses(licenseWDSPFAST);
    }


    UTL_DSP_WAVEFORM* waveform(waveformDataReadSettings->Waveform);
    ThreadableReader threadableReader(waveform->GetName());

    utl_IPinMLIter pinItr;
    utl_IRUnsignedM1DIter countItr (waveformDataReadSettings->CountM1D, pinItr);
    utl_IRUnsignedM1DIter offsetItr(waveformDataReadSettings->OffsetM1D, pinItr);
    utl_IRFloatM1DIter    multFacItr(waveformDataReadSettings->MultFactor, pinItr);

    u_int64_t maxExpCaptureSize(0);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      ThreadableReader::PinInfo pinInfo;
      pinInfo.pin   = &(*pinItr);
      int  instance = pinInfo.pin->GetInstance();
      int  pinIndex = pinInfo.pin->GetPinIndex();
      SITE site     = pinInfo.pin->GetSite();
      unsigned int read_size = *countItr;
      int user_offset = *offsetItr;

      // waveformDataReadSettings->EnableFIR is not used by WDSP/D
      // because fir coefficients are handled in the ADC
      unsigned int array_size = data.GetSize(1);

      if (array_size < read_size) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_DATA::Read: Data variable not large enough to hold waveform data";
        waveformDataReadSettings = 0;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
        return;
      }

      Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
      reg.setResource((*(pinInfo.pin)).GetTesterBusResourceItem());

      bool ddc = pr.DownconversionStatus->GetCache(instance);
      unsigned samples(waveform->GetPoints()[site]);
      unsigned utpAverages = pr.UTPAverages->GetCache(instance);
      double factor = SEG1::SAIL::DIG_MEMDAT_VAL_LSB/utpAverages;
      if (waveformDataReadSettings->MultFactor != UTL_VOID)
          factor *= *multFacItr; // multiplied in user factor

      int loops = pr.LoopCount->GetCache(instance);
      loops = (loops ? loops : 1);
      u_int64_t captureSize = ComputeCaptureSize(ddc, samples); // min 128 and mod compliant
      u_int64_t expCaptureCount = captureSize*utpAverages*loops;
      unsigned actCaptureCount = reg.read(DIG_CAPTURE_CNT);
      if(!isSimMode && (actCaptureCount != expCaptureCount)) {
        // Cannot get here with EUT but do reach here with HUT.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_WAVEFORM_DATA::Read:"
            << " captured count /*" << actCaptureCount << "*/ is not equal to expected count " << expCaptureCount;
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), stm.str().c_str());
        return;
      }
      maxExpCaptureSize = std::max(maxExpCaptureSize, expCaptureCount);

      // Set the values needed for the samples to be read
      double* data_ptr, *dummy;
      FloatS2DRef tmpRref = data[site];
      tmpRref.GetPointers(data_ptr, dummy);
      data_ptr += (pinIndex * read_size);
      pinInfo.utlDRef = data_ptr;
      pinInfo.arrSize = array_size;
      pinInfo.offset = user_offset;
      pinInfo.readSize = read_size;
      pinInfo.fillVal = pr.InvalidMeasureValue->GetCache(instance);
      pinInfo.ddc = ddc;
      pinInfo.captureSize = captureSize;
      pinInfo.utpAverages = utpAverages;
      pinInfo.loops = loops;
      pinInfo.factor = factor;

      #ifdef WDSP_DEBUG_CAPT
      std::cout << "WDSP_PR_WAVEFORM_DATA::Read"
                << " instance " << instance
                << " pinIndex " << pinIndex
                << " site " << site
                << std::endl;
      pinInfo.Display();
      #endif

      threadableReader.addPin(pinInfo);
    }

    // do the read of the hw in a thread if possible
    double readBackTimeout(maxExpCaptureSize*6e-8);
    readBackTimeout = std::max(threadableReaderTimeoutSec, readBackTimeout); // at least 6s (or greater if using valgrind).
    threadableReader.waitForDoneHwMode(readBackTimeout);
    if ( isSimMode )
      threadableReader.waitForDoneSimMode(readBackTimeout);
  }

  waveformDataReadSettings = 0;
  return;
}

//-------------------------------------------------------------------------------
// WDSP_PR_WAIT
//-------------------------------------------------------------------------------
void WDSP_PR_WAIT::Read(const utl_IPinML& pins, BoolM1D& wait)
{
  Region_Timer rt("WDSP_PR_WAIT::Read", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_WAIT::Read");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  double timeout(pr.Timeout->GetCache());
  unsigned const usTimeout(static_cast<unsigned>(timeout * 1.0e6 + 0.5));

  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  utl_IPinMLIter pinItr;

  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    reg.setResource(rsrcItem);
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    if(WDSPConfigSupport::getDspRelChannelId(rsrcItem) & 1) { // channel 1 or 3
      Core::HwStatus::ItemPtr busy(reg.getStatusItem(statusDigBusyCh1));
      if (!isSimMode)
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeout);
    }
    else {
      Core::HwStatus::ItemPtr busy(reg.getStatusItem(statusDigBusyCh2)); // channel 2 or 4
      if (!isSimMode)
        tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeout);
    }
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait();

  utl_IRWBoolM1DIter valItr(wait, pinItr);
  for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
    reg.setResource(rsrcItem);
    if (isSimMode) *valItr = false;
    else if(WDSPConfigSupport::getDspRelChannelId(rsrcItem) & 1) // channel 1 or 3
      *valItr = reg.getStatusItem(statusDigBusyCh1)->isSet();
    else
      *valItr = reg.getStatusItem(statusDigBusyCh2)->isSet();
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_START
//-------------------------------------------------------------------------------
void WDSP_PR_START::Write(const utl_IPinML& pins, const int& value)
{
#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeTotal;
  double elapsedProlog(0.0);
  double elapsedPinLoopFillStopCSA(0.0);
  double elapsedStopWait(0.0);
  double elapsedWaitUtpSync(0.0);
  double elapsedCSA(0.0);
  double elapsedArm(0.0);
  double elapsedArmWait(0.0);
  double elapsedStartImmediate(0.0);
  double elapsedStartLater(0.0);
  double elapsedSimOverRange(0.0);
  double elapsedImmedMicroSecDelayWait(0.0);
  double elapsedTotal(0.0);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeProlog;
#endif
  Region_Timer rt("WDSP_PR_START::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_START::Write");

  bool isExtendedValidation = UTL_DRIVER_MANAGER::IsExtendedValidation();
  bool hasImmediateStart(false), hasLaterStart(false);

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  ProgClockSubsystemTask::waitForBusy();
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);
  hwc.usDelay().wait();  // Assure any pending JesdSync delays are waited on.

#ifdef WDSP_DEBUG_START_TIME
  elapsedProlog = Cosmos::CpuTickTime().time(startTimeProlog);
#endif

  // Caller is responsible for calling delayMgr->WaitForSystem();

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimePinLoopFillStopCSA;
#endif
  // Stop capture (as needed) on the requested pins and get Cross Segment Sync information

  Core::Resource pinsRsrcImmediate, pinsRsrcLater; // Resources that will be started immediately and later
  Core::Resource xsegUtpSyncRsrc;
  CrossSegmentSyncMap crossSegmentSyncMap;

  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource pinsRsrc;

  // Save the ch1/ch2 ResourceItems and StatusItems for the isStopped/isArmed polling
  bool needToStop(false);
  Cosmos::ManagedObjectMap<const Core::ResourceItem*, Core::HwStatus::Item> rsrcItemMap;

  for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    const utl_PinSRec &pinSRec(*pinItr);
    int const instance(pinSRec.GetInstance());
    int const slot(pinSRec.GetBoardSlot());
    const Core::ResourceItem &rsrcItem(pinSRec.GetTesterBusResourceItem());

    pinsRsrc |= rsrcItem;
    const Core::Resource &rsrc(rsrcItem);
    reg.setResource(rsrc);
    bool isBusy(false);
    if ( WDSPConfigSupport::getDspRelChannelId(rsrcItem) & 1 ) {
      Core::HwStatus::ItemPtr chBusy_ptr(reg.getStatusItem(statusDigBusyCh1).get());
      rsrcItemMap.insert(&rsrcItem, chBusy_ptr);
      if ( chBusy_ptr->isSet() ) {
        needToStop = isBusy = true;
      }
    } 
    else {
      Core::HwStatus::ItemPtr chBusy_ptr(reg.getStatusItem(statusDigBusyCh2).get());
      rsrcItemMap.insert(&rsrcItem, chBusy_ptr);
      if ( chBusy_ptr->isSet() ) {
        needToStop = isBusy = true;
      }
    }
    if(isBusy) {
      unsigned int controlBits(DIG_CONTROL_CAPTURE_STOP); // Note |= DIG_CONTROL_ADC_OVERRANGE_CLR is done below when we arm
      if(isSimMode) // Clear Capture Arm in sim (Stop will automatically clear it on hw)
        controlBits |= DIG_CONTROL_CAPTURE_ARM_WE;
      reg.write(DIG_CONTROL, controlBits);
    }

    bool isCpuTrig(CONNECT_OFF == pr.TriggerStatusStart->GetCache(instance)); // cpu or sync ref are ok to enable cross segment sync
    bool isEnvTrig(CONNECT_ON  == pr.TriggerStatusEnvelope->GetCache(instance)); // Envelope Trigger will disable cross segment sync

    if ( isCpuTrig && !isEnvTrig ) {
      hasImmediateStart = true;
      pinsRsrcImmediate |= rsrc; // Save the resources that will be started now
    } else {
      hasLaterStart = true;
      pinsRsrcLater |= rsrc; // Save the resources that will be started later
    }

    if ( true == pr.CrossSegmentStatus->GetCache(instance) ) {
      int const boardChannel(pinSRec.GetBoardChannel());
      int  syncLine (isEnvTrig ? -3 : isCpuTrig ? -2 : pr.TriggerSynclineStart->GetCache(instance));
      auto syncMapItr = crossSegmentSyncMap.find(slot);

      // The first channel per slot reached in pin iteration is master and master src
      if ( syncMapItr == crossSegmentSyncMap.end() ) {
        bool isUserXseg = IsUserXSegEnable(instance);
        // doSync is ONLY true when env trig is disabled and user Xseg is enabled. All other cases are false
        bool doSync((isEnvTrig == false) && (isUserXseg == true));
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
        std::cout << "START1 doSync:" << doSync
                  << " isEnvTrig:" << isEnvTrig 
                  << " pr.TriggerStatusStart->GetCache(instance):" << pr.TriggerStatusStart->GetCache(instance)
                  << " isCpuTrig:" << isCpuTrig
                  << " syncLine:" << syncLine
                  << " syncMapItr->first:" << syncMapItr->first
                  << " chan:" << boardChannel
                  << " rsrcItem:" << rsrcItem
                  << " instance:" << instance
                  << std::endl;
#endif

        crossSegmentSyncMap.insert(std::pair<unsigned,CrossSegmentSync>(slot, CrossSegmentSync(rsrcItem, boardChannel, isCpuTrig, syncLine, doSync)));
        if (doSync) {
          xsegEnableMask += slot;
        } else {
          xsegEnableMask -= slot;
        }
      } else {
        CrossSegmentSync &crossSegmentSync(syncMapItr->second);
        crossSegmentSync.allRsrcs |= rsrcItem;
        if ( true == crossSegmentSync.doSync ) {
          // the lowest channel is the master for xseg per slot
          if ((slot == static_cast<int>(syncMapItr->first)) && (boardChannel < crossSegmentSync.boardChannel)) {
            crossSegmentSync.boardChannel = boardChannel;
            crossSegmentSync.ritem = &rsrcItem;
          }
          bool doSync(!isEnvTrig && (isCpuTrig == crossSegmentSync.isCpuTrig) && (syncLine == crossSegmentSync.syncLine));
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
          std::cout << "START doSync:" << doSync
                    << " isEnvTrig:" << isEnvTrig 
                    << " pr.TriggerStatusStart->GetCache(instance):" << pr.TriggerStatusStart->GetCache(instance)
                    << " isCpuTrig:" << isCpuTrig
                    << " crossSegmentSync.isCpuTrig:" << crossSegmentSync.isCpuTrig
                    << " syncLine:" << syncLine
                    << " crossSegmentSync.syncLine:" << crossSegmentSync.syncLine
                    << " syncMapItr->first:" << syncMapItr->first
                    << " chan:" << boardChannel
                    << " rsrcItem:" << rsrcItem
                    << " instance:" << instance
                    << std::endl;
#endif
          if ( !doSync ) {
            crossSegmentSync.doSync = doSync;
            xsegEnableMask -= slot;
          }
        }
      }
    }
  }

#ifdef WDSP_DEBUG_START_TIME
  elapsedPinLoopFillStopCSA = Cosmos::CpuTickTime().time(startTimePinLoopFillStopCSA);
#endif

#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
  std::cout << "WDSP_PR_START::Write for resource(s): " << pinsRsrc << ";\n\tImmediate: " << pinsRsrcImmediate << "; Later: " << pinsRsrcLater << std::endl;
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeStopWait;
#endif

  // Wait for the stop to complete
  if (needToStop && !reg.isSimMode()) {
    for(auto const &mitr : rsrcItemMap) {
      if (mitr.second->isSet()) {
        reg.setResource(*mitr.first);
        Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for busy to drop with timeout.
        tag->append(Core::HwStatus::Event(mitr.second, Core::HwStatus::IsClear), usTimeoutMaxBusy);
        if (mitr.second->isSet()) // Last chance before background wait is used.
            reg.waitForTag(tag);
      } 
      if (mitr.second->isSet()) {
        std::ostringstream msg;
        msg << "WDSP_PR_START: Timeout waiting for channel to stop for resource " << (mitr.first->getName());
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
        return;
      }
    }
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedStopWait = Cosmos::CpuTickTime().time(startTimeStopWait);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeWaitUtpSync;
#endif
  // After stop and before arm if UTP Sync was performed,
  // in WDSP_PR_PREPARE::Write or WDSP_PR_TUNING_WORD::Write, then wait for it to complete (via status poller)

  Core::Resource lxsegUtpSyncRsrc(Prepare_xsegUtpSyncRsrc); // local copy of the resources to be processed
  lxsegUtpSyncRsrc |= TuningWord_xsegUtpSyncRsrc;

  if ( lxsegUtpSyncRsrc.any() ) { // FIXME should this be the intersesction of start pins and these rsrcs?
    Phoenix::CpiStatusPooler statusDigXsegUtpSyncBusy(hwc, statusXsegUtpSyncBusy);
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
    std::cout << "WDSP_PR_START::Write Checking DIG_XSEG_CTL_UTP_SYNC complete for resource(s): " << lxsegUtpSyncRsrc << std::endl;
#endif
    Core::Resource const &segRsrcTimedOut(statusDigXsegUtpSyncBusy.appendWaitAndCheckTimeout(lxsegUtpSyncRsrc, usTimeoutMaxBusy));
    if ( segRsrcTimedOut.any() && !reg.isSimMode()) {
      // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
      std::ostringstream msg;
      msg << "WDSP_PR_START: Timeout waiting for UTP sync to complete for resource(s) " << segRsrcTimedOut;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
      return;
    }
    Prepare_xsegUtpSyncRsrc.clear();
    TuningWord_xsegUtpSyncRsrc.clear();
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedWaitUtpSync = Cosmos::CpuTickTime().time(startTimeWaitUtpSync);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeCSA;
#endif
  // Setup Cross Segment Sync Start
  for ( auto syncMapItr : crossSegmentSyncMap ) {
    const CrossSegmentSync &crossSegmentSync(syncMapItr.second);
    if ( crossSegmentSync.doSync ) {
      //------------------------------------------------------------------------
      // Use crossSegmentSync.allRsrcs for DIG_CONTROL_XSEG_START_EN
      for ( Core::SegmentRsrcIter i_seg(crossSegmentSync.allRsrcs); !i_seg.atEnd(); ++i_seg ) {
        reg.setResource(*i_seg);

        // Use the cross-segment start trigger
        // Note that this bit overrides the START_MODE bit in this register.
        reg.write(DIG_CONTROL, DIG_CONTROL_XSEG_START_EN_WE | DIG_CONTROL_XSEG_START_EN);
      }

      //------------------------------------------------------------------------
      // Use crossSegmentSync.ritem for DIG_XSEG_CTL_START_MASTER and DIG_XSEG_CTL_START_MASTER_SRC
      //std::cout << "*crossSegmentSync.ritem:" <<  *crossSegmentSync.ritem << std::endl;
      reg.setResource(*crossSegmentSync.ritem);

      // This field sets Sailboat FPGA is the Master and will generate a cross-segment start trigger synchronization signal
      unsigned digXsegCtlStartMaster(DIG_XSEG_CTL_START_MASTER_WE | (DIG_XSEG_CTL_START_MASTER << DIG_XSEG_CTL_START_MASTER_OFFSET));

      // This field sets the source used to generate the cross-segment start trigger synchronization signal
      unsigned digXsegCtl_StartMasterSrc(0);

      if ( (crossSegmentSync.isCpuTrig) || (crossSegmentSync.syncLine == -1) )
        digXsegCtl_StartMasterSrc = (crossSegmentSync.boardChannel & 1) ? 0x1 : 0x4; // CPU start trigger or internal trigger
      else
        digXsegCtl_StartMasterSrc = (crossSegmentSync.boardChannel & 1) ? 0x0 : 0x3; // sync bus start trigger

      digXsegCtl_StartMasterSrc = (digXsegCtl_StartMasterSrc << DIG_XSEG_CTL_START_MASTER_SRC_OFFSET) | DIG_XSEG_CTL_START_MASTER_SRC_WE;
      reg.write(DIG_XSEG_CTL, digXsegCtlStartMaster | digXsegCtl_StartMasterSrc);
    } 
    else {
      //------------------------------------------------------------------------
      // Disable crossSegmentSync.allRsrcs for DIG_CONTROL_XSEG_START_EN
      for ( Core::SegmentRsrcIter i_seg(crossSegmentSync.allRsrcs); !i_seg.atEnd(); ++i_seg ) {
        reg.setResource(*i_seg);

        // Do not use the cross-segment start trigger
        reg.write(DIG_CONTROL, DIG_CONTROL_XSEG_START_EN_WE);
      }
    }
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedCSA = Cosmos::CpuTickTime().time(startTimeCSA);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeArm;
#endif
  // Arm capture for all requested resources
  for ( Core::SegmentRsrcIter i_seg(pinsRsrc); !i_seg.atEnd(); ++i_seg ) {
    reg.setResource(*i_seg);
    reg.write(DIG_DSP, DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF); // clear fpga overrange
    reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_ARM_WE | DIG_CONTROL_CAPTURE_ARM | DIG_CONTROL_ADC_OVERRANGE_CLR);
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedArm = Cosmos::CpuTickTime().time(startTimeArm);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeArmWait;
#endif

  if(!isSimMode) {
    for(auto mitr : rsrcItemMap) {
      if (mitr.second->isClear()) {
        reg.setResource(*mitr.first);
        Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for arm (busy) with timeout.
        tag->append(Core::HwStatus::Event(mitr.second, Core::HwStatus::IsSet), usTimeoutMaxBusy);
        if (mitr.second->isClear()) // Last chance before background wait is used.
            reg.waitForTag(tag);
      } 
      if (mitr.second->isClear()) {
        std::ostringstream msg;
        msg << "WDSP_PR_START: Timeout waiting for channel to arm for resource " << (mitr.first->getName());
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
        return;
      }
    }
  }

#ifdef WDSP_DEBUG_START_TIME
  elapsedArmWait = Cosmos::CpuTickTime().time(startTimeArmWait);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeStartImmediate;
#endif
  // Start capture for all input channels on this segment simultaneously if not using SyncRef and not using Envelope Trigger
  Cosmos::MicroSecDelay immediateStartMicroSecDelay;
  if(hasImmediateStart) {
    for ( Core::SegmentRsrcIter i_seg(pinsRsrcImmediate); !i_seg.atEnd(); ++i_seg ) {
      reg.setResource(*i_seg);
      int slot = i_seg.getSlotId();

      Core::Resource xsegStartMasterRsrc;
      bool doXsegSync(false), isXsegStartMaster(false);
      auto syncMapItr = crossSegmentSyncMap.find(slot);
      if ( syncMapItr != crossSegmentSyncMap.end() ) {
        CrossSegmentSync &crossSegmentSync(syncMapItr->second);
        doXsegSync = crossSegmentSync.doSync;
        isXsegStartMaster = i_seg->contains(*crossSegmentSync.ritem);
        xsegStartMasterRsrc = *crossSegmentSync.ritem;
      }

      // No need to sync triggering of channels on a segment if Cross Segment Sync is enabled
      if ( !doXsegSync ) {
        uint32_t chMask(0), regData(SAIL_CONTROL_CH2_START_TRG_WE);
        for( Core::RsrcItemIter rItr(*i_seg); !rItr.atEnd(); ++rItr ) {
          if ( (WDSPConfigSupport::getDspRelChannelId(rItr->getFirstResourceItem()) & 1) ) {
            chMask |= 0x1; // channel 1 or 3
          } else {
            chMask |= 0x2; // channel 2 or 4
          }
        }
        if ( 0x3 == chMask ) { // Both channels in this segment
          regData |= SAIL_CONTROL_CH2_START_TRG;
        }
        reg.write(SAIL_CONTROL, regData);
        immediateStartMicroSecDelay |= reg.getTag(0).get();
      }

      if ( !doXsegSync ) {
        reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_START);
        immediateStartMicroSecDelay |= reg.getTag(0).get();
      }
      else if ( isXsegStartMaster ) {
        reg.setResource(xsegStartMasterRsrc);
        reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_START);
        immediateStartMicroSecDelay |= reg.getTag(0).get();
        reg.setResource(*i_seg);
      }

      if (isExtendedValidation ) {
        unsigned const JESD_LANES = 0x58B;
        Core::Instrument &instr(i_seg.getInstrument());
        std::string adcRsrcName, adcRegbusName;
        int instrRelId(i_seg.getFirstResourceItem().getInstrRelativeId());
        WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
        reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
        unsigned int lanes = (reg.read(JESD_LANES) & 0x1f) + 1;
        unsigned int expectDebugStatus(0);
        if ( !isSimMode ) {
          for ( unsigned int i(0); i < lanes; ++i ) {
            expectDebugStatus |= (0xe << (i*4));
          }
        }

        bool syncAchieved(false);
        bool sysrefCaptured(false);
        uint32_t linkErrorStatus(0);
        uint32_t debugStatus(0);
        Core::HWContext::ResourcePusher push(hwc, *i_seg);
        bool linkStatus(WDSPJESDSupport::reference().GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefCaptured, linkErrorStatus, debugStatus));
        if ( !linkStatus || !syncAchieved || !sysrefCaptured || (linkErrorStatus != 0) || (expectDebugStatus != debugStatus) ) {
          // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
          int seg = instrRelId / MAX_RESOURCES_PER_SEGMENT;
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Warning in WDSP_PR_START::Write().\n"
              << "WDSPJESDSupport::GetFpgaJesdLinkStatus returned " << linkErrorStatus << " for segment " << seg
              << " syncAchieved = " << (syncAchieved ? "TRUE" : "FALSE")
              << " sysrefCaptured = " << (sysrefCaptured ? "TRUE" : "FALSE")
              << " linkErrorStatus = 0x" << std::hex << linkErrorStatus
              << " debugStatus = 0x" << std::hex << debugStatus << std::dec;
          UTL_ReportExtValidationWarning(stm.str().c_str());
        }
      }
    }
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedStartImmediate = Cosmos::CpuTickTime().time(startTimeStartImmediate);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeStartLater;
#endif
  // The pins that were not started immediately are waiting for SyncRef triggers or Envelope Trigger
  // Sync channel 1 and 2 on the same segment to start at the same time
  if(hasLaterStart) {
    for ( Core::SegmentRsrcIter i_seg(pinsRsrcLater); !i_seg.atEnd(); ++i_seg ) {
      reg.setResource(*i_seg);

      bool doXsegSync(false);
      unsigned slot = i_seg.getSlotId();
      auto syncMapItr = crossSegmentSyncMap.find(slot);
      if ( syncMapItr != crossSegmentSyncMap.end() ) {
        CrossSegmentSync &crossSegmentSync(syncMapItr->second);
        doXsegSync = crossSegmentSync.doSync;
      }

      // No need to sync channels on a segment if Cross Segment Sync is enabled
      if ( false == doXsegSync ) {
        bool isEnvTrig(false);
        uint32_t chMask(0), regData(SAIL_CONTROL_CH2_START_TRG_WE);
        int ch1Instance(0), ch2Instance(0);

        for ( Core::RsrcItemIter rItr(*i_seg); !rItr.atEnd(); ++rItr ) {
          if ( WDSPConfigSupport::getDspRelChannelId(rItr->getFirstResourceItem()) & 1 ) {
            chMask |= 0x1; // channel 1 or 3
            ch1Instance = resourceToInstanceMap[*rItr];
            if ( CONNECT_ON == pr.TriggerStatusEnvelope->GetCache(ch1Instance) )
              isEnvTrig = true;
          } else {
            chMask |= 0x2; // channel 2 or 4
            ch2Instance = resourceToInstanceMap[*rItr];
            if ( CONNECT_ON == pr.TriggerStatusEnvelope->GetCache(ch2Instance) )
              isEnvTrig = true;
          }
        }

        // Determine if channels trigger start should by synced
        bool doSyncTrgStart(false);
        if ( isEnvTrig ) {
          doSyncTrgStart = false;  // Envelope Trigger is being used
        } else if ( 0x3 == chMask ) { // Both channels are in this segment
          int ch1SyncLine(pr.TriggerSynclineStart->GetCache(ch1Instance));
          int ch2SyncLine(pr.TriggerSynclineStart->GetCache(ch2Instance));
          if ( ch1SyncLine == ch2SyncLine ) // Both channels have the same sync line
            doSyncTrgStart = true;
        }

        // Set or Clear trigger start sync
        if ( doSyncTrgStart ) {
          regData |= SAIL_CONTROL_CH2_START_TRG;
        }
        reg.write(SAIL_CONTROL, regData);
      }
    }
  }
#ifdef WDSP_DEBUG_START_TIME
  elapsedStartLater = Cosmos::CpuTickTime().time(startTimeStartLater);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeSimOverRange;
#endif
  if ( isSimMode && !WDSP_DIG::WDSPConfigSupport::IsForceHwRead )
    pr.SimOverRange->Initialize(pins);
#ifdef WDSP_DEBUG_START_TIME
  elapsedSimOverRange = Cosmos::CpuTickTime().time(startTimeSimOverRange);
#endif

#ifdef WDSP_DEBUG_START_TIME
  Cosmos::CpuTickTime startTimeImmedMicroSecDelayWait;
#endif
  // Propagation delay from CPU to sailboat and back = avg 7.5us, min = 6.5us, max = 11us
  // Time for SAILBOAT to process start < 100 nS (0.1 us)
  if(hasImmediateStart)
    immediateStartMicroSecDelay.wait();
#ifdef WDSP_DEBUG_START_TIME
  elapsedImmedMicroSecDelayWait = Cosmos::CpuTickTime().time(startTimeImmedMicroSecDelayWait);
#endif

#ifdef WDSP_DEBUG_START_TIME
  elapsedTotal = Cosmos::CpuTickTime().time(startTimeTotal);
  hwc.getCOut() << "WDSP_PR_START::Write ExecTime"
                << ", elapsedProlog, " << elapsedProlog
                << ", elapsedPinLoopFillStopCSA, " << elapsedPinLoopFillStopCSA
                << ", elapsedStopWait, " << elapsedStopWait
                << ", elapsedWaitUtpSync, " << elapsedWaitUtpSync
                << ", elapsedCSA, " << elapsedCSA
                << ", elapsedArm, " << elapsedArm
                << ", elapsedArmWait, " << elapsedArmWait
                << ", elapsedStartImmediate, " << elapsedStartImmediate
                << ", elapsedStartLater, " << elapsedStartLater
                << ", elapsedSimOverRange, " << elapsedSimOverRange 
                << ", elapsedImmedMicroSecDelayWait, " << elapsedImmedMicroSecDelayWait
                << ", elapsedTotal, " << elapsedTotal
                << std::endl;
#endif
}

//-------------------------------------------------------------------------------
bool WDSP_PR_START::IsXSegEnable(const int &slotNum) const
{
  return xsegEnableMask[slotNum];
}

//-------------------------------------------------------------------------------
void WDSP_PR_START::InitCache(const int &slotNum)
{
  xsegEnableMask -= slotNum;
}

//-------------------------------------------------------------------------------
bool WDSP_PR_START::IsUserXSegEnable(const int instance) const
{
  return pr.SyncMode->GetCache(instance) == DSP_SYNC_CHANNEL_ON;
}

//-------------------------------------------------------------------------------
// WDSP_PR_STOP
//-------------------------------------------------------------------------------
void WDSP_PR_STOP::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_STOP::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_STOP::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // DSP pins used from RF are siteless so cannot use iPins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource pinsRsrc;

  for ( utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr ) {
    pinsRsrc |= pinItr->GetTesterBusResourceItem();
  }

  Core::HWContext::ResourcePusher push(hwc, pinsRsrc);
  WDSPSupport::reference().StopCapture(hwc, false); // do not clear overrange.
}

//-------------------------------------------------------------------------------
// WDSP_PR_FIR_FILTER
//-------------------------------------------------------------------------------
void WDSP_PR_FIR_FILTER::Write(const utl_IPinML& pins, const BoolM1D& data)
{
  Region_Timer rt("WDSP_PR_FIR_FILTER::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_FIR_FILTER::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  // where data is false need to write FIR_FILTER_LOAD to default values
  utl_IPinMLIter pinItr;
  utl_IRBoolM1DIter valItr(data, pinItr);
  Core::Resource enableRsrc, disableRsrc;
  // warning: this mux pr code assumes that:
  //  1. pins never contains muxed resources, i.e. at most 1 port of channel (A or B not both) is present in the list of pins.

  // Split into enable pins and disable pins and make two calls to the support lib.
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    utl_PinSRec const &pinSRec(*pinItr);
    int const instance(pinSRec.GetInstance());
    bool const isEnabled(*valItr);
    if (GetCache(instance) != isEnabled) {
      if (isEnabled) {
        enableRsrc |= pinSRec.GetTesterBusResourceItem();
      }
      else {
        disableRsrc |= pinSRec.GetTesterBusResourceItem();
      }
      SetCache(instance, isEnabled);
    }
  }
  if ( !disableRsrc.empty() ) {
    Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
    Core::HWContext::ResourcePusher push(hwc, disableRsrc);
    if(WDSPADCSupport::reference().SetFirFilterBypass(hwc, true) != WDSPADCSupport::FirSuccess) {
      // Cannot get here with EUT. Verified by stepping in with debugger.
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_FIR_FILTER::Write: SetFirFilterBypass(true) failed");
    }
  }
  if ( !enableRsrc.empty() ) {
    Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
    Core::HWContext::ResourcePusher push(hwc, enableRsrc);
    if(WDSPADCSupport::reference().SetFirFilterBypass(hwc, false) != WDSPADCSupport::FirSuccess) {
      // Cannot get here with EUT. Verified by stepping in with debugger.
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_FIR_FILTER::Write: SetFirFilterBypass(false) failed");
    }
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_FIR_FILTER_LOAD
//-------------------------------------------------------------------------------
void WDSP_PR_FIR_FILTER_LOAD::Write(const utl_IPinML& pins, const FloatM2D& value)
{
  Region_Timer rt("WDSP_PR_FIR_FILTER_LOAD::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_FIR_FILTER_LOAD::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  // For each instance move the coefficients from the M2D into a vector of double
  // and pass down to the support lib.  The support lib will apply the factors
  // and write the hardware.
  size_t const arrSize = value.GetSize(1);
  std::vector<double>coeffs;
  coeffs.resize(arrSize);

  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    const utl_PinSRec& pinSRec = *pinItr;
    SITE site(pinSRec.GetSite());
    int pinIndex(pinSRec.GetPinIndex());
    int instance(pinSRec.GetInstance());
    double *ptr_start, *ptr_stop;
    auto tmpRef(value[site][pinIndex]);
    tmpRef.GetPointers(ptr_start, ptr_stop);

    // data_ptr is the array of data per pin per site.
    #ifdef WDSP_DEBUG_FIR_FILTER_LOAD
    std::cout << "WDSP_PR_FIR_FILTER_LOAD resource:" << pinSRec.GetTesterBusResourceItem() << std::endl;
    std::cout << "WDSP_PR_FIR_FILTER_LOAD instance:" << instance << " site:" << site << " pinIndex:" << pinIndex << " arrSize:" << arrSize << std::endl;
    #endif

    for (size_t cnt(0); ptr_start != ptr_stop; ++ptr_start, ++cnt) {
      coeffs[cnt] = (*ptr_start);
    }

    #ifdef WDSP_DEBUG_FIR_FILTER_LOAD
    std::cout << "coeffs" << std::endl;
    for (size_t aa=0; aa < arrSize; ) {
      std::cout << " : " <<  coeffs[aa];
      ++aa;
      if ( 0 == (aa % 16) )
        std::cout << std::endl;
    }
    std::cout << std::endl;
    #endif

    // compare with values in cache
    bool cacheEqual = FirFilterCoeffs::reference().CompareAndUpdateCoefficientCache(instance, coeffs);

    if (!cacheEqual) {
      // write values to ADC registers
      Core::Resource rsrc(pinSRec.GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher push(hwc, rsrc);
      std::string errorstr("");
      WDSPADCSupport::wdspFirCoefficientErr result = WDSPADCSupport::reference().SetFirFilterCoefficients(hwc, coeffs, errorstr);
      if (result != WDSPADCSupport::FirSuccess) {
        FirFilterCoeffs::reference().InvalidateCoefficientCache(instance);
        if (result == WDSPADCSupport::InvalidFirCoeff) {
          std::ostringstream stm;
          stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_FIR_FILTER_LOAD::Write(). "
              << "Fir Filter Coefficients must be in the range [-1, 1). First failing pin identified below.";
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Pin", pinItr->GetPinName()));
          errors.push_back(UTL_ErrorValueInfo("Resource", pinItr->GetResourceName()));
          errors.push_back(UTL_ErrorValueInfo("Issue", StringS(errorstr.c_str())));
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                          UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        }
        else {
          UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), "WDSP_PR_FIR_FILTER_LOAD::Write: SetFirFilterCoefficients failed");
        }
      }
    }
  }
}

void WDSP_PR_FIR_FILTER_LOAD::Init(int instance, const Core::Resource &rsrc)
{
  Region_Timer rt("WDSP_PR_FIR_FILTER_LOAD::Init", __FILE__, __LINE__, 0);

  // The hw is set to default values by InitClkSubsystem
  // Write cache to invalid values so they will load the next time after INITIALIZE
  FirFilterCoeffs::reference().CompareAndUpdateCoefficientCacheWithDefaults(instance);
}

//-------------------------------------------------------------------------------
// WDSP_PR_SIM_OVERRANGE
//-------------------------------------------------------------------------------
void WDSP_PR_SIM_OVERRANGE::Initialize(const utl_IPinML& iPins)
{
  for (utl_IPinMLIter iter = iPins.Begin(); !iter.End(); iter++) {
    int instance = (*iter).GetInstance();
    SetCache(instance, false);
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_OVERRANGE
//-------------------------------------------------------------------------------
typedef std::map<int, bool> SegIdOverrangeMap; // <segId, isOverrange>
void WDSP_PR_OVERRANGE::Read(const utl_IPinML& pins, BoolM1D& overrange)
{
  Region_Timer rt("WDSP_PR_OVERRANGE::Read", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_OVERRANGE::Read");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  utl_IPinMLIter pinIter;
  utl_IRWBoolM1DIter overrangeItr(overrange, pinIter);

  if(isSimMode && !WDSP_DIG::WDSPConfigSupport::IsForceHwRead) {
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
      int instance = (*pinIter).GetInstance();
      *overrangeItr = pr.SimOverRange->GetCache(instance);
    }
  }
  else {
    // Cannot get here with EUT but can reach this in the HUT
    SegIdOverrangeMap segIdOverrangeMap;
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {

      // for time savings only read SAIL_STATUS once per segment unless found out overrange is set.
      // If overrange is set then need to read for both channels on the segment.

      bool readRegisters(false);
      bool readSailStatus(false);
      int segId((*pinIter).GetTesterBusResourceItem().getRegisterBus().getUid());
      auto segItr = segIdOverrangeMap.find(segId);
      if (segItr != segIdOverrangeMap.end()) {
        if (segItr->second == true) {
          readRegisters = true;
        }
      }
      else {
        readSailStatus = true;
        readRegisters = true;
      }

      if (readRegisters) {
        reg.setResource(pinIter->GetTesterBusResourceItem());

        bool isSailOverrange(true);
        if (readSailStatus) {
          isSailOverrange = ((reg.read(SAIL_STATUS) & SAIL_STATUS_OVERRANGE_DETECTED) ? true : false);
          segIdOverrangeMap[segId] = isSailOverrange;
        }
        // Check if this instance is overrange
        if (isSailOverrange) {
          bool isOverrange((reg.read(DIG_DSP) & (DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF)) ? true : false);
          if (!isOverrange) {
            isOverrange = ((reg.read(DIG_STATUS) & DIG_STATUS_ADC_OVERRANGE) ? true : false);
          }
          *overrangeItr = isOverrange;
        }
        else {
          *overrangeItr = false;
        }
      }
      else {
        *overrangeItr = false;
      }
    }
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_DOWNCONVERSION
//-------------------------------------------------------------------------------

void WDSP_PR_DOWNCONVERSION::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_DOWNCONVERSION::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_DOWNCONVERSION::Write");

  const UTL_DSP_DOWNCONVERSION_STRUCT& st = (const UTL_DSP_DOWNCONVERSION_STRUCT&)value;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  Core::Register &reg(hwc.getRegister());
  Phoenix::CpiStatusPooler status(hwc, statusDigBusy);

  utl_IPinMLIter i_pins;
  utl_IRFloatM1DIter i_carrier(st.Carrier, i_pins);
  utl_IRFloatM1DIter i_if(st.IF, i_pins);
  for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    const utl_PinSRec& pin = *i_pins;
    int instance = pin.GetInstance();
    reg.setResource(pin.GetTesterBusResourceItem());
    Core::Resource rsrc(pin.GetTesterBusResourceItem());
    

    if (st.Task == UTL_DSP_DOWNCONVERSION_ENABLE_TASK) {
        WDSPSupport::reference().StopCapture(reg, rsrc, false); // do not clear overrange.
        status.append(reg, usTimeoutMaxBusy);
    
      double ncoFreq(*i_carrier - *i_if);
      std::ostringstream ncoErrMsg;
      unsigned decimation_ratio(pr.DecimationRatio->GetCache(instance));
      bool isAdc6dBGain(((decimation_ratio <= 16) && (decimation_ratio != 3)) ? true : false);
      bool setNcoFreqStatus = SetNcoFreq(reg, rsrc, true, isAdc6dBGain, ncoFreq, pr.ConverterRate->GetCache(instance), ncoErrMsg);
      if(setNcoFreqStatus == false) {
        // Cannot get here with EUT. Verified by stepping in with debugger.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_DOWNCONVERSION::Write() ENABLE_TASK. "
            << "SetNcoFreq reports: " << ncoErrMsg.str() << ". First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pin", pin.GetPinName()));
        errors.push_back(UTL_ErrorValueInfo("Converter rate", FloatS(pr.ConverterRate->GetCache(instance))));
        errors.push_back(UTL_ErrorValueInfo("Carrier freq", FloatS(*i_carrier)));
        errors.push_back(UTL_ErrorValueInfo("IF", FloatS(*i_if)));
        errors.push_back(UTL_ErrorValueInfo("NCO Freq (Carrier - IF)", FloatS(ncoFreq)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return;
      }
      pr.Carrier->SetCache(instance, *i_carrier);
      pr.IFProp->SetCache(instance, *i_if);
      pr.DownconversionStatus->SetCache(instance, true);
    }
    else if (st.Task == UTL_DSP_DOWNCONVERSION_DISABLE_TASK) {
    WDSPSupport::reference().StopCapture(reg, rsrc, false); // do not clear overrange.
    status.append(reg, usTimeoutMaxBusy);
    
      std::ostringstream ncoErrMsg;
      bool isAdc6dBGain(false);
      bool setNcoFreqStatus = SetNcoFreq(reg, rsrc, false, isAdc6dBGain, 0, 0, ncoErrMsg);  // freqs are ignored for disable
      if(setNcoFreqStatus == false) {
        // Cannot get here with EUT. Verified by stepping in with debugger.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_DOWNCONVERSION::Write() DISABLE_TASK. "
            << "SetNcoFreq reports: " << ncoErrMsg.str() << ". First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pin", pin.GetPinName()));
        errors.push_back(UTL_ErrorValueInfo("ncoFreq", FloatS(0)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return;
      }
      pr.Carrier->SetCache(instance, WDSP_CARRIER_DEF);
      pr.IFProp->SetCache(instance, WDSP_IF_DEF);
      pr.DownconversionStatus->SetCache(instance, WDSP_DOWNCONVERSION_STATUS_DEF);
    }
    else if(st.Task == UTL_DSP_DOWNCONVERSION_TUNE_NCO_TASK){
      double ncoFreq(*i_carrier - *i_if);
      std::ostringstream ncoErrMsg;
      unsigned decimation_ratio(pr.DecimationRatio->GetCache(instance));
      bool isAdc6dBGain(((decimation_ratio <= 16) && (decimation_ratio != 3)) ? true : false);
      bool setNcoFreqStatus = SetNcoFreq(reg, rsrc, true, isAdc6dBGain, ncoFreq, pr.ConverterRate->GetCache(instance), ncoErrMsg);
      if(setNcoFreqStatus == false) {
        // Cannot get here with EUT. Verified by stepping in with debugger.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_DOWNCONVERSION::Write() TUNE_NCO_TASK. "
            << "SetNcoFreq reports: " << ncoErrMsg.str() << ". First failing pin identified below.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pin", pin.GetPinName()));
        errors.push_back(UTL_ErrorValueInfo("Converter rate", FloatS(pr.ConverterRate->GetCache(instance))));
        errors.push_back(UTL_ErrorValueInfo("Carrier freq", FloatS(*i_carrier)));
        errors.push_back(UTL_ErrorValueInfo("IF", FloatS(*i_if)));
        errors.push_back(UTL_ErrorValueInfo("NCO Freq (Carrier - IF)", FloatS(ncoFreq)));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                        UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
        return;
        }
      pr.Carrier->SetCache(instance, *i_carrier);
      pr.IFProp->SetCache(instance, *i_if);
      pr.DownconversionStatus->SetCache(instance, true);
    }
  }
}

void WDSP_PR_DOWNCONVERSION::Init(int instance, const Core::Resource &rsrc)
{
  Region_Timer rt("WDSP_PR_DOWNCONVERSION::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());
  Core::HWContext::ResourcePusher push(hwc, rsrc);

  // Stop capture
  Phoenix::CpiStatusPooler status(hwc, statusDigBusy);
  WDSPSupport::reference().StopCapture(reg, rsrc, false); // do not clear overrange.
  reg.setResource(rsrc);
  status.append(reg, usTimeoutMaxBusy);

  // Disable NCO
  std::ostringstream ncoErrMsg;
  bool isAdc6dBGain(false);
  bool setNcoFreqStatus = SetNcoFreq(reg, rsrc, false, isAdc6dBGain, 0, 0, ncoErrMsg);  // freqs are ignored for disable
  if(setNcoFreqStatus == false) {
    // Cannot get here with EUT. Verified by stepping in with debugger.
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_DOWNCONVERSION::Init(). "
        << "SetNcoFreq reports: " << ncoErrMsg.str() << ". First failing resource identified below.";
    UTL_ErrorValueList errors;
    errors.push_back(UTL_ErrorValueInfo("Resource", StringS(rsrc.getFirstResourceItem().getName().c_str())));
    errors.push_back(UTL_ErrorValueInfo("ncoFreq", FloatS(0)));
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                    UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
    return;
  }
  pr.Carrier->SetCache(instance, WDSP_CARRIER_DEF);
  pr.IFProp->SetCache(instance, WDSP_IF_DEF);
  pr.DownconversionStatus->SetCache(instance, WDSP_DOWNCONVERSION_STATUS_DEF);
}

//-------------------------------------------------------------------------------
// WDSP_PR_TRIGGER_CONNECT
// Valid tasks are UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK and UTL_DSP_TRIGGER_DISCONNECT_TASK.
//-------------------------------------------------------------------------------
bool WDSP_PR_TRIGGER_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_TRIGGER_CONNECT::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TRIGGER_CONNECT::Validate");

  // get reference to structure
  const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&)value;

  // syncbus tasks
  if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
    // check type
    if (st.Type != DSP_TRIGGER_START) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_TRIGGER_CONNECT::Validate Invalid syncbus trigger type: task " << st.Task << " Invalid type " << st.Type;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
  }

  // syncbus and internal tasks
  else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK) {
    // check type
    if ((st.Type != DSP_TRIGGER_START) && (st.Type != DSP_TRIGGER_ENVELOPE_DETECTOR)) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_TRIGGER_CONNECT::Validate Invalid internal trigger type: task " << st.Task << " Invalid type " << st.Type;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
  }

  // disconnect tasks
  else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK) {
    // check type
    if (st.Type != DSP_TRIGGER_START && st.Type != DSP_TRIGGER_ENVELOPE_DETECTOR) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_TRIGGER_CONNECT::Validate Invalid disconnect trigger type: task " << st.Task << " Invalid type " << st.Type;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
  }

  // envelope
  else if (st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK)
  {
  }

  else {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_TRIGGER_CONNECT::Validate: Invalid task " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }

  // if we got here return valid
  return true;
}

void WDSP_PR_TRIGGER_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_TRIGGER_CONNECT::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TRIGGER_CONNECT::Write");

  // get reference to structure
  const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&)value;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register  &reg(hwc.getRegister());

  utl_IPinMLIter i_pins;
  utl_IRIntM1DIter i_sync_line(st.SyncLine, i_pins);

  if (!isDMDx) { // Kayak only used on PAX setup.
    // First go thru all pins and determine Kayak register setup.
    KayakTrigInfo &kayakTrigInfo(KayakTrigInfo::get()); // Get our HW TrigInfo manager.
    kayakTrigInfo.clearSetup(); // Get ready for new setup, minimize Kayak register writes to 1 time per method call.

    // loop pins
    for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
      // get pin info
      const utl_PinSRec& pin = *i_pins;
      const Core::InstrumentInfo &iInfo(pin.GetTesterBusResourceItem().getInstrInfo());
      int instance(pin.GetInstance());
      unsigned short chan(pin.GetBoardChannel());

      #ifdef WDSP_DEBUG_TRIGGER_CONNECT
      std::cout << "WDSP_PR_TRIGGER_CONNECT::Write: " << "slot:" << pin.GetBoardSlot()
                << " chan:" << chan << " site:" << pin.GetSite() << " instance:" << instance
                << " syncLine:" << (st.SyncLine.Valid() ? (*i_sync_line) : UTL_VOID_VALUE) << std::endl;
      #endif

      // connect syncbus task (line is 0 based)
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
        // Check if this instance is already programmed and not changed.
        // only reprogram if not programmed or changed.
        // If this instance has not been programmed (previously CONNECT OFF)
        // or the syncline has changed from the previous value then
        // need to write the kayak hardware.
        // If the usage count of a syncline is 0 then need to remove that
        // syncline from the kayak trig values.
        unsigned short syncline(*i_sync_line);
        int syncLineIdx(kayakTrigInfo.calcSyncIndex(syncline, iInfo));
        if ((pr.TriggerStatusStart->GetCache(instance) == CONNECT_OFF) || 
            ((pr.TriggerStatusStart->GetCache(instance) == CONNECT_ON) && (pr.TriggerSynclineStart->GetCache(instance) != syncline))) {

          // if syncline changed then remove from syncline cache and adjust kayak register.
          if ((pr.TriggerStatusStart->GetCache(instance) == CONNECT_ON) && (pr.TriggerSynclineStart->GetCache(instance) != syncline)) {
            int cacheSyncIdx(kayakTrigInfo.calcSyncIndex(pr.TriggerSynclineStart->GetCache(instance), iInfo));
            if (cacheSyncIdx >= 0) {
              int &count(kayakTrigInfo.syncLineCount()[cacheSyncIdx]); // Reference table element directly.
              if (count > 0) { // SyncLine was programmed.
                count --;
                if (count == 0) {
                  kayakTrigInfo.trigIntRcvMask() -= cacheSyncIdx; // Remove from masks.
                  kayakTrigInfo.trigExtRcvMask() -= cacheSyncIdx;
                }
              }
            }
          }
          #ifdef WDSP_DEBUG_TRIGGER_CONNECT
          std::cout << "syncline val:" << std::hex << (1 << syncLineIdx)  
                    << " trgExtKayakVal 0x" << kayakTrigInfo.trigExtRcvMask().getRawData(0) <<" trgIntKayakVal 0x" << kayakTrigInfo.trigIntRcvMask().getRawData(0) << std::dec << std::endl;
          #endif
          kayakTrigInfo.trigIntRcvMask() += syncLineIdx;
          kayakTrigInfo.trigExtRcvMask() += syncLineIdx;

          // write kayak syncbus line selection for START, WDSPD only supports START
          // calculate START_SEL value for chan1.
          uint16_t val(TRG_START_SEL_Kayak_CH1_WE | (syncline & TRG_START_SEL_Kayak_CH1));
          
          // push val to correct bits for given chan (4 bits per channel)
          // ch2 offset is the number of bits to shift based on chan.
          // 1 register for all channels but each channel is write protected.
          uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));

          #ifdef WDSP_DEBUG_TRIGGER_CONNECT
          std::cout << "TRG_START_SEL_Kayak val:0x" << std::hex << val << " chanVal:0x" << chanVal << std::dec << std::endl;
          #endif
          kayakTrigInfo.trigStartImage()[iInfo.getInstanceIndex()] |= chanVal;
          kayakTrigInfo.activeBoards()[iInfo.getInstanceIndex()]   = &iInfo;
          ++kayakTrigInfo.syncLineCount()[syncLineIdx]; // increment syncline usage count.
        
          #ifdef WDSP_DEBUG_TRIGGER_CONNECT
          std::cout << "syncline " << syncline << " count " << kayakTrigInfo.syncLineCount()[syncLineIdx] << std::endl;
          #endif
        }
      }
      else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK) {

        // Check if this instance is already programmed
        // If this instance uses a syncline then remove the syncline from the map
        // and check if hardware needs to be updated.
        // Then set the syncline cache to -1 as dighb.
        // But since DISCONNECT looks at syncline cache for the syncline
        // we have to update hardware here since the cache will be set to -1.

        // start trigger
        if (st.Type == DSP_TRIGGER_START) {
          if (pr.TriggerSynclineStart->GetCache(instance) != -1) {
            int cacheSyncIdx(kayakTrigInfo.calcSyncIndex(pr.TriggerSynclineStart->GetCache(instance), iInfo));
            if (cacheSyncIdx >= 0) {
              int &count(kayakTrigInfo.syncLineCount()[cacheSyncIdx]); // Reference table element directly.
              if (count > 0) {
                count --;
                if (count == 0) {
                  kayakTrigInfo.trigIntRcvMask() -= cacheSyncIdx; // Remove from masks.
                  kayakTrigInfo.trigExtRcvMask() -= cacheSyncIdx;
                  #ifdef WDSP_DEBUG_TRIGGER_CONNECT
                  std::cout <<"syncline val:" << std::hex << (1 << cacheSyncIdx)  
                            <<" trgExtKayakVal 0x" << kayakTrigInfo.trigExtRcvMask().getRawData(0) 
                            <<" trgIntKayakVal 0x" << kayakTrigInfo.trigIntRcvMask().getRawData(0) 
                            << std::dec << std::endl;
                  #endif
                }
              }
            }
            // clear kayak syncbus line selection for START, WDSPD only supports START
            uint16_t val(1 << TRG_START_SEL_Kayak_CH1_WE_OFFSET);

            // push val to correct bits for given chan (4 bits per channel)
            // ch2 offset is the number of bits to shift based on chan.
            uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
            #ifdef WDSP_DEBUG_TRIGGER_CONNECT
            std::cout << "TRG_START_SEL_Kayak val:0x" << std::hex << val << " chanVal:0x" << chanVal << std::dec << std::endl;
            #endif
            kayakTrigInfo.trigStartImage()[iInfo.getInstanceIndex()] |= chanVal;
            kayakTrigInfo.activeBoards()[iInfo.getInstanceIndex()]   = &iInfo;
          }
        }
      }
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK) { // disconnect task

        // start trigger
        if (st.Type == DSP_TRIGGER_START) {
          // write hardware
          // Get the syncline from cache as it may be UTL_VOID coming in from the struct.
          // syncline is stored as int in cache.
          int cacheSyncIdx(kayakTrigInfo.calcSyncIndex(pr.TriggerSynclineStart->GetCache(instance), iInfo));
          if (pr.TriggerSyncrefStart->GetCache(instance) != "") {
            // Check syncline cache to see if we should clear kayak
            // This may have been cleared by Connect Internal.
            if (cacheSyncIdx >= 0) {
              int &count(kayakTrigInfo.syncLineCount()[cacheSyncIdx]); // Reference table element directly.
              if (count > 0) { // SyncLine was programmed.
                count --;
                if (count == 0) {
                  kayakTrigInfo.trigIntRcvMask() -= cacheSyncIdx; // Remove from masks.
                  kayakTrigInfo.trigExtRcvMask() -= cacheSyncIdx;
                }
              }
              // clear kayak syncbus line selection for START, WDSPD only supports START
              uint16_t val(1 << TRG_START_SEL_Kayak_CH1_WE_OFFSET);

              // push val to correct bits for given chan (4 bits per channel)
              // ch2 offset is the number of bits to shift based on chan.
              uint16_t chanVal(val << (TRG_START_SEL_Kayak_CH2_OFFSET * (chan - 1)));
              kayakTrigInfo.trigStartImage()[iInfo.getInstanceIndex()] |= chanVal;
              kayakTrigInfo.activeBoards()[iInfo.getInstanceIndex()]   = &iInfo;
            }
          }
          #ifdef WDSP_DEBUG_TRIGGER_CONNECT
          std::cout << "syncline " << syncline << " count " << kayakTrigInfo.syncLineCount()[cacheSyncIdx] << std::endl;
          #endif
        }
      }
    }

    // Write Kayak trigger registers one time only.
    for(int i(kayakTrigInfo.activeBoards().size()); --i >= 0; ) 
      if (kayakTrigInfo.activeBoards()[i] != 0) {
        const Core::InstrumentInfo &iInfo(*kayakTrigInfo.activeBoards()[i]);
        reg.setRegisterBus(iInfo.getInstr().getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument
        uint16_t extKayakVal(kayakTrigInfo.trigExtRcvMask().extract(kayakTrigInfo.calcMaskOffset(iInfo)) & TRG_EXT_RCV_Kayak_SEL);
        uint16_t intKayakVal(kayakTrigInfo.trigIntRcvMask().extract(kayakTrigInfo.calcMaskOffset(iInfo)) & TRG_INT_RCV_Kayak_SEL);
        reg.write(TRG_EXT_RCV_Kayak, extKayakVal);
        reg.write(TRG_INT_RCV_Kayak, intKayakVal);
        reg.write(TRG_START_SEL_Kayak, kayakTrigInfo.trigStartImage()[iInfo.getInstanceIndex()]);
      }
  } // Kayak is programmed, now rescan pins to update caches and write SailBoat registers.

  // Program the Sailboat.
  for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    // get pin info
    const utl_PinSRec& pin = *i_pins;
    Core::Resource resource(pin.GetTesterBusResourceItem());
    int chan(pin.GetBoardChannel());
    int instance(pin.GetInstance());
    SITE site = pin.GetSite();

    #ifdef WDSP_DEBUG_TRIGGER_CONNECT
    std::cout << "WDSP_PR_TRIGGER_CONNECT::Write: " << "slot:" << pin.GetBoardSlot()
              << " chan:" << chan << " site:" << pin.GetSite() << " instance:" << instance
              << " syncLine:" << (st.SyncLine.Valid() ? (*i_sync_line) : UTL_VOID_VALUE) << std::endl;
    #endif

    if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
      // Check if this instance is already programmed and not changed.
      // only reprogram if not programmed or changed.
      // If this instance has not been programmed (previously CONNECT OFF)
      // or the syncline has changed from the previous value then
      // need to write the kayak hardware.
      // If the usage count of a syncline is 0 then need to remove that
      // syncline from the kayak trig values.
      unsigned short syncline(*i_sync_line);
      if ((pr.TriggerStatusStart->GetCache(instance) == CONNECT_OFF) || 
          ((pr.TriggerStatusStart->GetCache(instance) == CONNECT_ON) && (pr.TriggerSynclineStart->GetCache(instance) != syncline))) {

        reg.setResource(resource); // needed for CPin and SAIL registers
        if (isDMDx) { // Program syncbus line using CPin EVMAP register.
          int evmapPtrVal = (chan & 1) ? 1 : 4; // ch1 is PTR 1, ch2 is PTR 4
          unsigned evmapVal ((EVMAP_PTR_WE | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT) |          // input event from segment
                              (((evmapPtrVal << EVMAP_PTR_OFFSET) & EVMAP_PTR))) |             // event number (start)
                             (EVMAP_EV_WE | ((syncline << EVMAP_EV_OFFSET) & EVMAP_EV)));     // syncline

          #ifdef WDSP_DEBUG_TRIGGER_CONNECT
          std::cout << "WDSP_PR_TRIGGER_CONNECT::Write evmapVal: 0x" << std::hex << evmapVal << std::dec << std::endl;
          #endif
          
          reg.write(EVMAP, evmapVal);  // evsw slot link event #
        }
        // write sailboat to enable syncbus START, WDSPD only supports START
        reg.write(DIG_SYNC_BUS, (DIG_SYNC_BUS_START_ENABLE_WE | DIG_SYNC_BUS_START_ENABLE));
        // cache values
        pr.TriggerStatusStart->SetCache(instance, CONNECT_ON);
        pr.TriggerSyncrefStart->SetCache(instance, st.SyncRef);
        pr.TriggerSynclineStart->SetCache(instance, syncline);
      }
    }
    else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK) {
      if (st.Type == DSP_TRIGGER_START) {
        if ((CONNECT_OFF == pr.TriggerStatusStart->GetCache(instance)) || (st.SyncRef != pr.TriggerSyncrefStart->GetCache(instance))) {
          // Update Cache
          pr.TriggerStatusStart->SetCache(instance, CONNECT_ON);
          pr.TriggerSyncrefStart->SetCache(instance, st.SyncRef);
          pr.TriggerSynclineStart->SetCache(instance, -1);
        }
      }
      else { // envelope trigger
        if (CONNECT_OFF ==  pr.TriggerStatusEnvelope->GetCache(instance)) {
          reg.setResource(resource);  // needed for SAIL registers
          reg.write(DIG_CONTROL, DIG_CONTROL_START_MODE_WE | DIG_CONTROL_START_MODE);

          // cache it
          pr.TriggerStatusEnvelope->SetCache(instance, CONNECT_ON);
        }
      }
    }
    else if (st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK) { // envelope threshold task
      // cache parameters
      pr.EnvelopeTriggerThreshold->SetCache(instance, st.Threshold[site] - st.RfCalFactor[site]);
      pr.EnvelopeTriggerEdge->SetCache(instance, st.Event);
      pr.EnvelopeTriggerFilter->SetCache(instance, st.FilterTypeFreq ? 1.0 / st.FilterParam[site] : st.FilterParam[site]);

      #ifdef WDSP_DEBUG_TRIGGER_CONNECT
      fprintf(stdout,  "  TRIGGER SETUP: TYPE=ENVELOPE THRESHOLD=%.3f [%.3f+%.3f] WINDOW=%.6fns\n", pr.EnvelopeTriggerThreshold->GetCache(instance), (double)st.Threshold[site],
              (double)st.RfCalFactor[site], pr.EnvelopeTriggerFilter->GetCache(instance) * 1e9);
      #endif
    }
    else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK) { // disconnect task
      if (st.Type == DSP_TRIGGER_START) {
        if (pr.TriggerSyncrefStart->GetCache(instance) != "") {
          // write sailboat to disable syncbus START, WDSPD only supports START
          reg.setResource(resource);  // needed for SAIL registers
          reg.write(DIG_SYNC_BUS, (DIG_SYNC_BUS_START_ENABLE_WE));
        }
        // cache it
        pr.TriggerStatusStart->SetCache(instance, WDSP_TRIGGER_STATUS_START_DEF);
        pr.TriggerSyncrefStart->SetCache(instance, WDSP_TRIGGER_SYNCREF_START_DEF);
        pr.TriggerSynclineStart->SetCache(instance, WDSP_TRIGGER_SYNCLINE_START_DEF);
      }

      // envelope trigger
      else {
        // check redundancy
        if (CONNECT_ON == pr.TriggerStatusEnvelope->GetCache(instance)) {
          // set hardware
          reg.setResource(resource);  // needed for SAIL registers
          reg.write(DIG_CONTROL, DIG_CONTROL_START_MODE_WE);

          // cache it
          pr.TriggerStatusEnvelope->SetCache(instance, CONNECT_OFF);
        }
      }
    }
  }
}

void WDSP_PR_TRIGGER_CONNECT::Init(int instance, const Core::Resource &rsrc)
{
  Region_Timer rt("WDSP_PR_TRIGGER_CONNECT::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  if (!isDMDx) { // PAx:  reset kayak syncbus selection
    Core::Instrument &instr(rsrc.getInstrument());
    reg.setRegisterBus(instr.getRegisterBusByName("Kayak")); // Set the Kayak register bus from the instrument

    KayakTrigInfo::get().reset(instr.getInstrInfo());
    // reset kayak syncbus selection
    reg.write(TRG_EXT_RCV_Kayak, 0);
    reg.write(TRG_INT_RCV_Kayak, 0);

    // clear kayak syncbus line selection for START, WDSPD only supports START
    reg.write(TRG_START_SEL_Kayak, TRG_START_SEL_Kayak_CH4_WE | TRG_START_SEL_Kayak_CH3_WE | TRG_START_SEL_Kayak_CH2_WE | TRG_START_SEL_Kayak_CH1_WE);
  }

  // write sailboat to enable syncbus START, WDSPD only supports START
  reg.setResource(rsrc);  // needed for SAIL registers
  reg.write(DIG_SYNC_BUS, (DIG_SYNC_BUS_START_ENABLE_WE));
  reg.write(DIG_CONTROL, DIG_CONTROL_START_MODE_WE);

  // cache default values
  pr.TriggerStatusStart->SetCache(instance, WDSP_TRIGGER_STATUS_START_DEF);
  pr.TriggerSyncrefStart->SetCache(instance, WDSP_TRIGGER_SYNCREF_START_DEF);
  pr.TriggerSynclineStart->SetCache(instance, WDSP_TRIGGER_SYNCLINE_START_DEF);
  pr.EnvelopeTriggerThreshold->SetCache(instance, WDSP_ENVELOPE_TRIGGER_THRESHOLD_DEF);
  pr.EnvelopeTriggerEdge->SetCache(instance, WDSP_ENVELOPE_TRIGGER_EDGE_DEF);
  pr.EnvelopeTriggerFilter->SetCache(instance, WDSP_ENVELOPE_TRIGGER_FILTER_DEF);
  pr.TriggerStatusEnvelope->SetCache(instance, WDSP_TRIGGER_STATUS_ENVELOPE_DEF);
}

//-------------------------------------------------------------------------------
// WDSP_PR_REGISTER
// Valid task is UTL_DSP_REGISTER_READ_TASK with register addr DIGHB_STAT and DIGHB_DSP_DBG_LOOP_CNT.
//-------------------------------------------------------------------------------
bool WDSP_PR_REGISTER::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_REGISTER::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_REGISTER::Validate");

  // get reference to struct
  UTL_DSP_REGISTER_STRUCT& st = (UTL_DSP_REGISTER_STRUCT&)value;

  // read task
  if (st.Task == UTL_DSP_REGISTER_READ_TASK) {
    // check address
    if ((st.Address != DIGHB_STAT) && (st.Address != DIGHB_DSP_DBG_LOOP_CNT)) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_REGISTER::Validate: task " << st.Task
          << " Invalid Address 0x" << std::hex << st.Address << std::dec;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
  }

  else
  {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_REGISTER::Validate: Invalid task " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }

  // if we got here return valid
  return true;
}

void WDSP_PR_REGISTER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_REGISTER::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_REGISTER::Write");

  // get reference to struct
  UTL_DSP_REGISTER_STRUCT& st = (UTL_DSP_REGISTER_STRUCT&)value;

  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

  // read task
  // DIGHB register address DIGHB_STAT will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  //  register address 0x100 (_STAT) will map to SAILBOAT register DIG_STATUS field CAPTURE_STATE
  // STAT bits 4,5 map to DIG_STATUS bits 2,3 for CH1
  // STAT bits 6,7 map to DIG_STATUS bits 2,3 for CH2
  // STAT bit 8 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH1
  // STAT bit 9 set to 1 if DIG_NUM_LOOPS_ACT > 0 for CH2

  // DIGHB register address DIGHB_DSP_DBG_LOOP_CNT will map to SAILBOAT register DIG_NUM_LOOPS_ACT
  //  register address 0x504 will map to SAILBOAT register DIG_NUM_LOOPS_ACT

  if (st.Task == UTL_DSP_REGISTER_READ_TASK) {

    // Need to stay compatible with DIGHB.
    // DIGHB is going thru a pin loop and last value wins.
    // Keeping the same logic here.

    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
      const Core::ResourceItem& currentItem((*i_pins).GetTesterBusResourceItem());
      if (st.Address == DIGHB_STAT) {
        const Core::ResourceItem& firstItem(GetSegmentFirstRsrcItem(currentItem));
        const Core::ResourceItem& otherItem(GetSegmentOtherChannelRsrcItem(firstItem));
        reg.setResource(firstItem); // Ch1 of the segment
        unsigned statVal(0);
        unsigned tmpVal(0);
        tmpVal = ((reg.read(DIG_STATUS) & 0xC) << 2); // push to bits 4,5
        statVal |= tmpVal;
        tmpVal = reg.read(DIG_NUM_LOOPS_ACT);
        if (tmpVal > 0) {
          statVal |= 0x100; // bit8
        }
        reg.setResource(otherItem); // Ch2 of the segment
        tmpVal = ((reg.read(DIG_STATUS) & 0xC) << 4); // push to bits 6,7
        statVal |= tmpVal;
        tmpVal = reg.read(DIG_NUM_LOOPS_ACT);
        if (tmpVal > 0) {
          statVal |= 0x200; // bit9
        }
        st.Value = statVal;
      }
      else if (st.Address == DIGHB_DSP_DBG_LOOP_CNT) {
        reg.setResource(currentItem);  // needed for SAIL registers
        st.Value = reg.read(DIG_NUM_LOOPS_ACT);
      }
    }
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_CAPTURE_STATUS
//-------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// WDSP_PR_CAPTURE_STATUS::Write
//------------------------------------------------------------------------------
void WDSP_PR_CAPTURE_STATUS::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_CAPTURE_STATUS::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_CAPTURE_STATUS::Write");

  // get reference to struct
  UTL_DSP_CAPTURE_STATUS_STRUCT& st = (UTL_DSP_CAPTURE_STATUS_STRUCT&)value;

  if(st.Task != UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK) {
    std::ostringstream msg;
    msg << "WDSP_PR_CAPTURE_STATUS::Write invalid task " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
    return;
  }

  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  bool timedOut(false);
  int minTries(50); // Protect against CPU time slicing (Arb. number, seen 5 being borner line on DMDx WDSP)
  Cosmos::MicroSecDelay::wait(isSimMode ? 1 : st.TimeOutSec*1e6); // Wait for the capture to complete
  Cosmos::CpuTickTime StartTime;
  while (!timedOut)
  {
    unsigned regVal(0), numTriggersAct(UINT_MAX);
    for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
    {
      reg.setResource((*i_pins).GetTesterBusResourceItem());
      regVal = reg.read(DIG_NUM_LOOPS_ACT);
      numTriggersAct = std::min(numTriggersAct, static_cast<unsigned>(regVal & DIG_NUM_LOOPS_ACT_VAL));
    }
    if(numTriggersAct == st.NumTriggersSent) // this is valid for any trigger, not just first or last
      break;

    if ((Cosmos::CpuTickTime().time(StartTime) > st.TimeOutSec) && (!isSimMode)) {
      if(--minTries <= 0) // try some more times in case the CPU time sliced
        timedOut = true;
    }
    else if(isSimMode)
      break; // Don't time out in sim mode
  }

  // Update our pins
  utl_IPinMLIter pinIter;
  utl_IRWBoolM1DIter i_status(st.Status, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    *i_status = !timedOut;
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_TRIGGER_DELAY
//-------------------------------------------------------------------------------
void WDSP_PR_TRIGGER_DELAY::Write(const utl_IPinML& pins, const FloatM1D& delay)
{
  Region_Timer rt("WDSP_PR_TRIGGER_DELAY::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_TRIGGER_DELAY::Write");

  // loop pins
  utl_IPinMLIter i_pins;
  utl_IRFloatM1DIter i_delay(delay, i_pins);
  for (i_pins = pins.Begin(); !i_pins.End(); i_pins++) {
    int instance((*i_pins).GetInstance());
    int slot((*i_pins).GetBoardSlot());
    Clk_Subsystem_Info clkSubsystemInfo;
    if (prevClockInfoMap.find(slot) != prevClockInfoMap.end()) {
      clkSubsystemInfo =  prevClockInfoMap[slot];
    } else {
      // Use default setup as this is the very first time SetTriggerDelay() is called
      bool ddc = WDSP_DOWNCONVERSION_STATUS_DEF;
      FloatS converterRateS(WDSP_CONVERTER_RATE_DEF);
      UnsignedS decimationRatioS(WDSP_decimationRatioS_DEF);
      std::ostringstream clkErrMsg;

      // update X-seg status to correct path delay
      WDSPSupport::reference().SetXsegDelayPathReg(pr.Start->IsUserXSegEnable(instance));

      if (!GetClockParams(!ddc, decimationRatioS, converterRateS, clkSubsystemInfo, clkErrMsg)) {
        // Will never fall to this, but just have it incase
        // Cannot get here with EUT. Verified by stepping in with debugger.
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ": Failed to execute WDSP_PR_TRIGGER_DELAY::Write(). "
            << clkErrMsg.str() << " for the given pins.";
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Pins", *propMgr->GetCurrentPins()));
        errors.push_back(UTL_ErrorValueInfo("Is DDC", StringS((ddc ? "true" : "false"))));
        errors.push_back(UTL_ErrorValueInfo("Decimation Ratio", decimationRatioS));
        errors.push_back(UTL_ErrorValueInfo("Converter Rate", converterRateS));
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_PARAMETER_OUT_OF_RANGE), stm.str().c_str(),
                      UTL_VOID, NO_SITES, errors, __FILE__, __LINE__);
     }
    }
    WriteInternal((*i_pins).GetTesterBusResourceItem(), (*i_delay), clkSubsystemInfo);
    SetCache(instance, (*i_delay));
  }
}

void WDSP_PR_TRIGGER_DELAY::Write(int instance, const Core::Resource &rsrc, const Clk_Subsystem_Info& clkSubsystemInfo)
{
  Region_Timer rt("WDSP_PR_TRIGGER_DELAY::Write(instance)", __FILE__, __LINE__, 0);

  // Since gettting the delay value from cache no need
  // to set the cache back to the same value.
  // If the default value is cached then no need to re-write the registers
  double delay(GetCache(instance));
  if (delay != WDSP_TRIGGER_DELAY_DEF) {
    WriteInternal(rsrc, delay, clkSubsystemInfo);
  }
}

void WDSP_PR_TRIGGER_DELAY::Init(int instance, const Core::Resource &rsrc)
{
  //Region_Timer rt("WDSP_PR_TRIGGER_DELAY::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  // write registers to default
  reg.setResource(rsrc);  // needed for SAIL registers
  reg.write(DIG_TRG_POS_DEL, DIG_TRG_POS_DEL_VAL_WE | 0);
  reg.write(DIG_TRG_NEG_DEL, DIG_TRG_NEG_DEL_VAL_WE | 0);

  // cache default value
  SetCache(instance, WDSP_TRIGGER_DELAY_DEF);
}

bool WDSP_PR_TRIGGER_DELAY::WriteInternal(const Core::Resource &rsrc, double delay, const Clk_Subsystem_Info& clkSubsystemInfo)
{
  Region_Timer rt("WDSP_PR_TRIGGER_DELAY::WriteInternal", __FILE__, __LINE__, 0);

  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  reg.setResource(rsrc);  // needed for SAIL registers

  double converterRate(clkSubsystemInfo.converterRate);
  uint16_t fpgaClkDiv(clkSubsystemInfo.hmc.fpgaClkDiv);
  if ((delay) >= 0.0) {
    unsigned digTrgPosDel(static_cast<unsigned>(delay * (converterRate / fpgaClkDiv)));
    reg.write(DIG_TRG_POS_DEL, DIG_TRG_POS_DEL_VAL_WE | (DIG_TRG_POS_DEL_VAL & digTrgPosDel));
    reg.write(DIG_TRG_NEG_DEL, DIG_TRG_NEG_DEL_VAL_WE | 0);
  }
  else {
    unsigned digTrgNegDel(static_cast<unsigned>(delay * -1.0 * (converterRate / fpgaClkDiv)));
    reg.write(DIG_TRG_POS_DEL, DIG_TRG_POS_DEL_VAL_WE | 0);
    reg.write(DIG_TRG_NEG_DEL, DIG_TRG_NEG_DEL_VAL_WE | (DIG_TRG_NEG_DEL_VAL & digTrgNegDel));
  }
  return true;
}

//-------------------------------------------------------------------------------
// WDSP_PR_GENERATE_TRIGGERS
//-------------------------------------------------------------------------------
void WDSP_PR_GENERATE_TRIGGERS::Write (const utl_IPinML& pins, const int& valueNotUsed)
{
  Region_Timer rt("WDSP_PR_GENERATE_TRIGGERS::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_GENERATE_TRIGGERS::Write");

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  ProgClockSubsystemTask::waitForBusy(); // Wait for any existing Jesd Programming.
  IDriver::BackGroundMgr::get().checkTaskProgress(hwc);

  Core::Register &reg(hwc.getRegister());

  // DSP pins used from RF are siteless so cannot use pins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource pinsRsrc;

  for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
    utl_PinSRec const &pinSRec(*pinItr);
    pinsRsrc |= pinSRec.GetTesterBusResourceItem();
    reg.setResource(pinSRec.GetTesterBusResourceItem());
    reg.write(DIG_DSP, DIG_DSP_ADC_MAX_CODE_DETECTED | DIG_DSP_GAIN_2X_OVF_UNF); // clear fpga overrange
    reg.write(DIG_CONTROL, DIG_CONTROL_ADC_OVERRANGE_CLR);
  }
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
  std::cout << "WDSP_PR_GENERATE_TRIGGERS::Write for resource(s): " << pinsRsrc << std::endl;
#endif

  // Check via status poller that cross segment utp sync has completed (for SweptS mode)
  // TuningWord_xsegUtpSyncRsrc is expected to have 0 or 1 resource per Slot containing WDSP
  if ( TuningWord_xsegUtpSyncRsrc.any() ) {
    Phoenix::CpiStatusPooler statusDigXsegUtpSyncBusy(hwc, statusXsegUtpSyncBusy);
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
    std::cout << "WDSP_PR_GENERATE_TRIGGERS::Write Checking DIG_XSEG_CTL_UTP_SYNC complete for resource(s): " << TuningWord_xsegUtpSyncRsrc << std::endl;
#endif
    Core::Resource const &segRsrcTimedOut(statusDigXsegUtpSyncBusy.appendWaitAndCheckTimeout(TuningWord_xsegUtpSyncRsrc, usTimeoutMaxBusy));
    if ( segRsrcTimedOut.any() && !reg.isSimMode()) {
      // Cannot get here with EUT. Can only get here if HW issue. Verified by stepping in with debugger.
      std::ostringstream msg;
      msg << "WDSP_PR_GENERATE_TRIGGERS: Timeout waiting for UTP sync to complete for resource(s) " << segRsrcTimedOut;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_GENERIC_CRITICAL), msg.str().c_str());
      return;
    }
    TuningWord_xsegUtpSyncRsrc.clear();
  }

  // Start capture
  for (Core::SlotRsrcIter i_slot(pinsRsrc); !i_slot.atEnd(); ++i_slot) {
    if (pr.Start->IsXSegEnable(i_slot->getSlotId()) == true) {
      Core::Resource rsrc(i_slot->getFirstResourceItem());     
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
      std::cout << "WDSP_PR_GENERATE_TRIGGERS::Write Start capture for master resource: " << rsrc << std::endl;
#endif
      reg.setResource(rsrc);
      reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_START);
    }
    else {
      for ( Core::SegmentRsrcIter i_seg(*i_slot); !i_seg.atEnd(); ++i_seg ) {
        Core::Resource rsrc(*i_seg);
#ifdef WDSP_DEBUG_DIG_XSEG_CTL_UTP_SYNC
        std::cout << "WDSP_PR_GENERATE_TRIGGERS::Write Start capture for segment resources: " << rsrc << std::endl;
#endif
        reg.setResource(rsrc);
        reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_START);
      }
    }
  }

  // Don't return before the firmware has gobbled up the start capture request
  Core::HwStatus::TagPtr waitTag(reg.getTag(0));
  reg.waitForTag(waitTag);
}

//-------------------------------------------------------------------------------
// WDSP_PR_POINTS
//-------------------------------------------------------------------------------
void WDSP_PR_POINTS::GetConstraints(const utl_IPinML& pins, UnsignedM1D &mini, UnsignedM1D &maxi) const
{
  Region_Timer rt("WDSP_PR_POINTS::GetConstraints", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_POINTS::GetConstraints(const utl_IPinML& pins)");

  // Get complex/real DownconversionStatus property.  ddc = true is complex

  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter minItr(mini, pinItr);
  utl_IRWUnsignedM1DIter maxItr(maxi, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int instance((*pinItr).GetInstance());
    bool ddc(pr.DownconversionStatus->GetCache(instance));
    unsigned short ddc_factor(ddc ? 2 : 1);
    *minItr = 1;
    *maxItr = MAX_SAMPLES / ddc_factor;
  }
}

//-------------------------------------------------------------------------------

void WDSP_PR_POINTS::Init(int instance, const Core::Resource &rsrc)
{
  //Region_Timer rt("WDSP_PR_POINTS::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  // write registers to default
  reg.setResource(rsrc);  // needed for SAIL registers

  reg.write(DIG_CAPTURE_SZ, 0);  // Set HW to 0 so we don't capture anything

  // cache default value
  SetCache(instance, WDSP_POINTS_DEF);
}

//-------------------------------------------------------------------------------
// WDSP_PR_LOOP_COUNT
//-------------------------------------------------------------------------------
void WDSP_PR_LOOP_COUNT::Init(int instance, const Core::Resource &rsrc)
{
  //Region_Timer rt("WDSP_PR_LOOP_COUNT::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  // write registers to default
  reg.setResource(rsrc);  // needed for SAIL registers

  reg.write(DIG_NUM_LOOPS_REQ, DIG_NUM_LOOPS_REQ_VAL_WE | WDSP_LOOP_COUNT_DEF);

  // cache default value
  SetCache(instance, WDSP_LOOP_COUNT_DEF);
}

//-------------------------------------------------------------------------------
// WDSP_PR_UTP_AVERAGES
//-------------------------------------------------------------------------------
void WDSP_PR_UTP_AVERAGES::Init(int instance, const Core::Resource &rsrc)
{
  //Region_Timer rt("WDSP_PR_UTP_AVERAGES::Init", __FILE__, __LINE__, 0);

  Core::HWContext& hwc = Core::HWContext::getCurrentThreadHWContext();
  Core::Register &reg(hwc.getRegister());

  // write registers to default
  reg.setResource(rsrc);  // needed for SAIL registers

  reg.write(DIG_NUM_AVG_REQ, DIG_NUM_AVG_REQ_VAL_WE | WDSP_UTP_AVERAGES_DEF);

  reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_WHILE_IDLE | DIG_UTP_CSR_UTP_READ_STOP | DIG_UTP_CSR_UTP_READ_PORT_WE | DIG_UTP_CSR_UTP_READ_CH_WE);
  reg.write(DIG_UTP_START_ADR, DIG_UTP_START_ADR_VAL_WE | DIG_UTP_START_ADR_VAL_RESET);
  reg.write(DIG_UTP_MULT_FAC0, DIG_UTP_MULT_FAC0_VAL_RESET);
  reg.write(DIG_UTP_MULT_FAC1, DIG_UTP_MULT_FAC1_VAL_RESET);

  // cache default value
  SetCache(instance, WDSP_UTP_AVERAGES_DEF);
}

//-------------------------------------------------------------------------------
// WDSP_PR_CONNECT
// Valid tasks are UTL_DSP_PR_CONNECT and UTL_DSP_PR_DISCONNECT.
//-------------------------------------------------------------------------------
bool WDSP_PR_CONNECT::Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const
{
  Region_Timer rt("WDSP_PR_CONNECT::Validate", __FILE__, __LINE__, 0);

#if defined(CHECK_SKIP_VALIDATE)
  if (SkipValidate()) {
    return true;
  }
#endif

  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_CONNECT::Validate");

  // get reference to structure
  const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&)value;

  // check task
  if ((st.Task != UTL_DSP_CONNECT_TASK) && (st.Task != UTL_DSP_DISCONNECT_TASK))
  {
    std::ostringstream stm;
    stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_CONNECT::Validate: task " << st.Task
        << " Invalid task = " << st.Task;
    UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
    return false;
  }

  // validate PATH parameter (an M1D) for both connect and disconnect
  utl_IPinMLIter i_pin = iPins.Begin();
  utl_IREnumM1DIter i_path(st.Path, i_pin);
  for ( ; !i_pin.End(); ++i_pin ) {
    if ( *i_path != DSP_TO_COAX1 ) {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_CONNECT::Validate: task " << st.Task
          << " Invalid connection path = " << st.Path;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
  }

  // validate connect task parameters
  if (st.Task == UTL_DSP_CONNECT_TASK)
  {
    // check mode
    if (st.Mode != DSP_MODE_SE)
    {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_CONNECT::Validate: task " << st.Task
          << " Invalid connection mode = " << st.Mode;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }
    // check method
    if (st.Method != CONNECT_REPLACE)
    {
      std::ostringstream stm;
      stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_CONNECT::Validate: task " << st.Task
          << " Invalid connection method = " << st.Method;
      UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
      return false;
    }

    Cosmos::BitMask rscBitMask;
    for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
      const utl_PinSRec &pRec = *pinItr;
      int rscNum = pRec.GetTesterBusResourceItem().getRsrcNum();
      if (rscBitMask[rscNum ^ 1]) {
        std::ostringstream stm;
        stm << UTL_BOARD_NAME_WDSP << ":WDSP_PR_CONNECT::Validate: task " << st.Task
            << " Invalid pin connection: " << pRec.GetPinName() << " already has its pin pair connected";
        UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), stm.str().c_str());
        return false;
      }
      rscBitMask += rscNum;
    }
  }
  return true;
}

void WDSP_PR_CONNECT::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
  Region_Timer rt("WDSP_PR_CONNECT::Write", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_CONNECT::Write");

  // get reference to structure
  const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&)value;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // DSP pins used from RF are siteless so cannot use iPins.GetFilteredTesterBusResource().
  // It returns all of the WDSP resources mapped to the RF pin regardless of which sites are enabled/disabled.
  // Need to build up the collection of resources for the active sites, here in the driver, from an iPinMLIter.
  Core::Resource rsrc;

  for ( utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr ) {
    rsrc |= pinItr->GetTesterBusResourceItem();
  }

  Core::HWContext::ResourcePusher push(hwc, rsrc);
  WDSPSupport &suppRef(WDSPSupport::reference());
  WDSPSupport::wdspConnect connectMode = WDSPSupport::SMA;

  switch (st.Task)
  {
    case UTL_DSP_CONNECT_TASK:
      suppRef.Connect(hwc, connectMode);
      for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
        int instance((*pinItr).GetInstance());
        pr.ConnectStateCOAX1->SetCache(instance, CONNECT_ON);
        pr.ConnectStateCOAX1->SetCache(instance ^ 1, CONNECT_OFF);
      }
      break;
    case UTL_DSP_DISCONNECT_TASK:
      suppRef.Disconnect(hwc, connectMode);
      for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); pinItr++) {
        int instance((*pinItr).GetInstance());
        pr.ConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
      }
      break;
    default:
      break;
  }
}

void WDSP_PR_CONNECT::InitCache(int instance)
{
  // cache default value
  pr.ConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP_PR_ENVELOPE_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSP_PR_ENVELOPE_POWER::Read(const utl_IPinML& pins, FloatM1D& power)
{
  Region_Timer rt("WDSP_PR_ENVELOPE_POWER:Read", __FILE__, __LINE__, 0);
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_ENVELOPE_POWER::Read");

  // get register object
  Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
  const double normalizationFactor = 1073709056.25; // square of the max sample value (65535/2)^2
  // Note: the RF layer expects the power to be a normalized value that will
  // be used to convert to dBm. To calculate the absolute power, use the
  // following normalizationFactor:
  // const double normalizationFactor = 1.0/(DIG_MEMDAT_VAL_LSB * DIG_MEMDAT_VAL_LSB)

  utl_IPinMLIter pinIter;
  utl_IRWFloatM1DIter i_power(power, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
    int instance = (*pinIter).GetInstance();
    reg.setResource(pinIter->GetTesterBusResourceItem());
    reg.write(DIG_PWR_DAT_P, 0);
    boost::multiprecision::cpp_int pwr1 = (reg.read(DIG_PWR_DAT) & DIG_PWR_DAT_VAL) >> DIG_PWR_DAT_VAL_OFFSET;
    boost::multiprecision::cpp_int pwr2 = (reg.read(DIG_PWR_DAT) & DIG_PWR_DAT_VAL) >> DIG_PWR_DAT_VAL_OFFSET;
    boost::multiprecision::cpp_int pwr3 = (reg.read(DIG_PWR_DAT) & DIG_PWR_DAT_VAL) >> DIG_PWR_DAT_VAL_OFFSET;
    boost::multiprecision::cpp_int pwr = (pwr3 << 64) | (pwr2 << 32) | pwr1;

    *i_power = (pwr.convert_to<double>() / normalizationFactor) / pr.EnvelopePowerWindow->GetCache(instance);
  }
}

//-------------------------------------------------------------------------------
// WDSP_PR_READ_SETUP: Not supported by WDSP
//-------------------------------------------------------------------------------
bool WDSP_PR_READ_SETUP::Validate(const utl_IPinML& iPinsNotUsed, const UTL_GENERIC_STRUCT& valueNotUsed) const
{
  Region_Timer rt("WDSP_PR_READ_SETUP::Validate", __FILE__, __LINE__, 0);

  // Validation must not be skipped by this property
  wdspDbgMgr.WDSP_DEBUG("WDSP_PR_READ_SETUP::Validate");

  UTL_ReportError(ChangeErrorCodeForDiags(UTL_ERR_INVALID_PARAMETER), "RF.SetReadbackParameters is not supported for WDSP operations");
  return false;
}
