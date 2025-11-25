/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "cosmlib/autolog/AutoLog.h"
#include "unit_test/UnitTestDebug.h"
#include "vi/fpvi/unit_test/viFpviUT.h" // shared by EUT and HUT
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include <sys/utsname.h>
#include <unordered_map>
#include <cmath>
#include <functional>   // std::function, std::negate

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;

#define FPVI_CHECK_REGISTER(pins,reg,mask,offset,expected) { \
  if (isAllPinsFPVI(pins)) CHECK_REGISTER(pins,reg,mask,offset,expected); \
}

namespace {
  /* verbose levels:
     0 - test names
     1 - fail + all of above
     2 - subtest names + all of above   <-  should be the default
     3 - subtest3 names + cout objects + all of above
     4 - all calls + P/F + all of above + trigger debug
     5 - expected vs actual + all of above
  */

  PinML const viah("viah");
  double constexpr PRECISION(0.25);
  double constexpr INVALID_MEASURE_VALUE(987.65);
  double constexpr PI(M_PI);

  FloatM const floatMvoid(UTL_VOID);
  FloatM1D const floatM1Dvoid(UTL_VOID);

  StringS const emptyString("");
  StringS const SyncRefTrigOutShared1ToallVi("SyncRefTrigOutShared1ToallVi");
  StringS const SyncRefTrigOutShared5ToallVi("SyncRefTrigOutShared5ToallVi");

  std::vector<MeasureMethodS> const measMethods { MEASURE_SERIAL, MEASURE_PARALLEL };

  struct RsrcDescByHwType {
    std::string const hwTypeName;
    UTL_RESOURCE_DESCRIPTOR const *rsrcDesc;

    RsrcDescByHwType(char const *const hwTypeName) :
      hwTypeName(hwTypeName), rsrcDesc(0) {}
  };

  UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());

  const UTL::VI_FORCE_TYPE FPVI_FORCE_TYPE_DEF = VI_FORCE_V;
  const UTL::MEASURE_METHOD FPVI_MEAS_METHOD_DEF = MEASURE_PARALLEL;

  int loopNo(0); // shall be modified only in TEST(InitializeAdapterBoard) which cannot be skipped

  //----------------------------------------------------------------------------
  // read segment register
  void readSegmentRegister(PinML const &pins, unsigned int func, const char* regName = "EVRDBG") {
    constexpr int ITRG_CSR_DEPTH(8); // fixed hydrant depth (derived from CPI); for FPVI rd ITRG_CSR_P_MAX=8
    if (!pins.ValidGroup())
      return;
    IMPORT_UT_CONTEXT();
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    utl_IPinML const iPins(UTL_GetInternalPinML(pins));
    for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
      RegisterBus &regbus(segIter.getRegisterBus());
      reg.setRegisterBus(regbus);
      std::cout << "  " << regName << ", " << regbus.getName() << ",0x" << std::hex << reg.read(func);
      if (verboseLevel() >= 5 && !strcmp(regName, "EVRDBG")) { // also dump evt line mod16 counter ITRG_CSR_CTR (EVRDBG_EV=last received evt line)
        std::cout << ",   ITRG_CSR_P,ITRG_CSR,CTR";
        reg.write(PHX_FPVI::SEG1::FPVI::ITRG_CSR_P, PHX_FPVI::SEG1::FPVI::ITRG_CSR_P_NUM_WE);
        for (int edx(0); edx < ITRG_CSR_DEPTH; ++edx) {
          std::cout << ", P"<<(reg.read(PHX_FPVI::SEG1::FPVI::ITRG_CSR_P) & PHX_FPVI::SEG1::FPVI::ITRG_CSR_P_NUM);
          unsigned regVal(reg.read(PHX_FPVI::SEG1::FPVI::ITRG_CSR)); // separate line because ITRG_CSR_P auto-incr
          std::cout <<",0x" << regVal <<"," << std::dec << ((regVal & PHX_FPVI::SEG1::FPVI::ITRG_CSR_CTR)>>PHX_FPVI::SEG1::FPVI::ITRG_CSR_CTR_OFFSET);
        }
      }
      std::cout << std::endl;
    }
  }

  //----------------------------------------------------------------------------
  // check evmap switch links: 1to1 mapping of 8 backplane event lines to segment event lines
  //----------------------------------------------------------------------------
  void checkEventSwitchLink1to1Mapping(PinML const &pins) {
    constexpr unsigned EVMAP_DEPTH(8);

    IMPORT_UT_CONTEXT();
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    utl_IPinML const iPins(UTL_GetInternalPinML(pins));
    for (Core::SegmentRsrcIter segIter(iPins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter) {
      RegisterBus &regbus(segIter.getRegisterBus());

      reg.setRegisterBus(regbus);
      using namespace LTXC::PHX_FPVI::SEG1::CPIN;
      unsigned cpinEvmaps[EVMAP_DEPTH];
      for (int edx(0); edx < EVMAP_DEPTH; ++edx) {
        reg.write(EVMAP, EVMAP_PTR_WE | (edx << EVMAP_PTR_OFFSET) | ((0 << EVMAP_OUT_OFFSET) & EVMAP_OUT)); // auto-incr
        cpinEvmaps[edx] = reg.read(EVMAP);
        if (!isSim()) // EVMAP sim is non functional
          VERBOSE_CHECK(checkEqual((cpinEvmaps[edx] & EVMAP_PTR) >> EVMAP_PTR_OFFSET, (cpinEvmaps[edx] & EVMAP_EV) >> EVMAP_EV_OFFSET));
      }
      if (verboseLevel() >= 5) {
        std::cout << "  EVMAP, " << regbus.getName() << std::hex;
        for (unsigned cpinEvmap : cpinEvmaps)
            std::cout << ", 0x" << cpinEvmap;
        std::cout << std::dec << std::endl;
      }
    }
  }

#ifdef ENABLE_TRACE
  void tracerMark(std::string const &str) {
    if (Core::TesterBus::TesterItf::isLoggingOn()) {
      Cosmos::AutoLog log;
      log << "TraceMark: " << str << std::endl;
    }
  }
#endif

  bool isAllPinsFPVI(PinML const &pins) {
    typedef std::unordered_map<int, bool> AllFPVIsByPgid;// [pgid]=bool true=AllPins are FPVI
    static AllFPVIsByPgid allFPVIsByPgids;
    static Resource allFpviRscs("FPVI");

    utl_IPinML ipins(UTL_GetInternalPinML(pins));
    int const pgid(ipins.GetPgid());
    AllFPVIsByPgid::iterator itr(allFPVIsByPgids.find(pgid));
    if (itr == allFPVIsByPgids.end()) { // not found: insert
      auto result(allFPVIsByPgids.emplace(pgid, allFpviRscs.fullyContains(ipins.GetFilteredTesterBusResource())));
      itr = result.first;
    }
    return (*itr).second;
  }

  #define FPVI_CHECK_REGISTER(pins,reg,mask,offset,expected) { \
    if (isAllPinsFPVI(pins)) CHECK_REGISTER(pins,reg,mask,offset,expected); \
  }

  UTL_WAVEFORM_MANAGER* viWfMgr(UTL_WAVEFORM_MANAGER::GetVIInstance());
  class Waveform {
    public:
      Waveform(const StringS name, const PinML& pins, const unsigned samples, const unsigned loopCount, const double range, const double sampleRate, const VIForceTypeS forceType) :
        name(name), pins(pins), samples(samples), loopCount(loopCount), range(range), sampleRate(sampleRate), forceType(forceType) {}
      void setup() {
        define();

        VERBOSE(VI.SetWaveformRange(name, range));
        VERBOSE(VI.SetWaveformSampleRate(name, sampleRate));
        VERBOSE(VI.SetWaveformLoopCount(name, loopCount));

        load();
      }
      void select() { VERBOSE(VI.SelectWaveform(name, pins)); }
      void start() { VERBOSE(VI.StartWaveform(pins)); }
      void stop() { VERBOSE(VI.StopWaveform(pins)); }
      void deleteWf() { VERBOSE(VI.DeleteWaveform(name)); }

      const char* getName() const { return name; }
      const PinML& getPins() const { return pins; }
      const unsigned getSamples() const { return samples; }
      const unsigned getLoopCnt() const { return loopCount; }
      const double getRange() const { return range; }
      const double getSampleRate() const { return sampleRate; }
      const VI_FORCE_TYPE getForceType() const { return forceType; }
      virtual double getAvgVal() = 0;
      
      virtual void checkCpuTriggerResult(const FloatM2D& resultM2D, const double lsb) {
        IMPORT_UT_CONTEXT();
        const int numPins(pins.GetNumPins());
        const unsigned samples(resultM2D.GetSize(1));
        const SITE activeSite(ActiveSites.Begin().GetValue());
        const double expVal(getAvgVal());
        FloatM1D resultM1D(numPins);
        for (int i(0); i < numPins; ++i) {
          double avgVal(0.0);
          for (int j(0); j < samples; ++j) {
            avgVal += resultM2D[i][j][activeSite];
          }
          resultM1D.SetValue(i, avgVal / samples);
        }        
        VERBOSE_CHECK_CLOSE(pins, expVal, resultM1D, getTolerence(expVal, lsb));

        // DUMP(pins, resultM2D);
      }

      virtual double getTolerence(double expVal, double lsb) {
        const double tolerence(expVal * PRECISION);
        return (std::fabs(tolerence) > lsb * 10) ? tolerence : PRECISION;
      }

      virtual std::string print() {
        std::ostringstream stm;
        stm << "loopCnt, " << loopCount << ", sampleRate, " << sampleRate << ", wfRng, " << range << ", " << forceType;
        return stm.str();
      }

      virtual FloatM1D generateData() {
        return dynamic_cast<UTL_DSP_WAVEFORM*>(viWfMgr->FindWaveform(name))->GenerateData();
      }
      // destructor
      
    protected:
      const StringS name;
      const PinML& pins;
      const unsigned samples;
      const unsigned loopCount;
      const double range;
      const double sampleRate;
      const VIForceTypeS forceType;

      virtual void define() = 0;
      virtual void load() {
        VERBOSE(VI.LoadWaveform(name));
      }
  };
  
  class RampWaveform : public Waveform {
    public:
      RampWaveform(const StringS name, const PinML& pins, const double startLevel, const double stopLevel, const unsigned samples, const unsigned loopCount, const double range, const double sampleRate, const VIForceTypeS forceType) :
        Waveform(name, pins, samples, loopCount, range, sampleRate, forceType), startLevel(startLevel), stopLevel(stopLevel) {}
  
      void define() override {
        VERBOSE(VI.DefineRampWaveform(name, pins, startLevel, stopLevel, samples, forceType));
      }

      double getAvgVal() override {
        return (startLevel + stopLevel) / 2;
      }

      std::string print() override {
        std::ostringstream stm;
        stm << VIWaveformTypeS(VI_WAVEFORM_RAMP) << ", wfName, " << name << ", startLevel, " << startLevel << ", stopLevel, " << stopLevel << ", samples, " << samples << ", " << Waveform::print();
        return stm.str();
      }
  
    protected:
      const double startLevel;
      const double stopLevel;
  };
  
  class TriangleWaveform : public Waveform {
    public:
      TriangleWaveform(const StringS name, const PinML& pins, const double startLevel, const double peakLevel, const unsigned samples, const unsigned loopCount, const double range, const double sampleRate, const VIForceTypeS forceType) :
        Waveform(name, pins, samples, loopCount, range, sampleRate, forceType), startLevel(startLevel), peakLevel(peakLevel) {}
  
      void define() override {  
        VERBOSE(VI.DefineTriangleWaveform(name, pins, startLevel, peakLevel, samples, forceType));
      }
      
      double getAvgVal() override {
        return (startLevel + peakLevel) / 2;
      }

      std::string print() override {
        std::ostringstream stm;
        stm << VIWaveformTypeS(VI_WAVEFORM_TRIANGLE) << ", wfName, " << name << ", startLevel, " << startLevel << ", peakLevel, " << peakLevel << ", samples, " << samples << ", " << Waveform::print();
        return stm.str();
      }
  
    protected:
      const double startLevel;
      const double peakLevel;
  };

  class SineWaveform : public Waveform {
    public:
      SineWaveform(const StringS name, const PinML& pins, const double amplitude, const double offset, const double frequency, const double phase, const unsigned samples, const unsigned loopCount, const double range, const VIForceTypeS forceType) :
        Waveform(name, pins, samples, loopCount, range, frequency * samples, forceType), amplitude(amplitude), offset(offset), frequency(frequency), phase(phase) {}

      void define() override {
        VERBOSE(VI.DefineSineWaveform(name, pins, amplitude, offset, frequency, phase, samples, forceType));
        VERBOSE(VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_BALANCED));
      }

      double getAvgVal() override {
        return offset;
      }

      void checkCpuTriggerResult(const FloatM2D& resultM2D, double lsb) override {
        IMPORT_UT_CONTEXT();
        // fft processing
        const int numPins(pins.GetNumPins());
        const IntS numHarms = 5;
        const unsigned measSamples(resultM2D.GetSize(1));
        FloatM2D dataM2D(numPins, measSamples - 1);
        for (int idx = 0; idx < numPins; ++idx) {
          // FloatM1D data(resultM2D[idx]);
          // CHECK_EQUAL(invalidMeasValue, data.Slice(points[SITE_1], length - 1));
          //data.Resize(points[SITE_1]); //TODO use Slice until Resize bug fixed
          FloatM1D data = resultM2D[idx].Slice(2, measSamples - 1); // eliminate the pre force value
          FloatM1D resultfft = MATH.DFTHarmonics(data, frequency, sampleRate, numHarms);
          FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
          dataM2D.SetValue(idx, resultM2D[idx].Slice(1, measSamples - 1)); // eliminate the pre force value

          if (verboseLevel() >= 4 && snr < 50.0) {
            std::cout << "fft results: pin " << pins.GetName()
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = 1; idx <= numHarms; ++idx)
              cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            cout << std::endl;
            // DUMP(pins[idx], data);
            // DUMP(pins[idx], generateData());
          }

          const double amplTolerance(amplitude * 0.2);
          VERBOSE_CHECK_CLOSE(pins[idx], amplitude, resultfft[0], amplTolerance == 0 ? 1e-2 : amplTolerance); // 20%
          // const double offsetTolerance(offset * 0.2);
          // VERBOSE_CHECK_CLOSE(pins[idx], offset, resultfft[2], offsetTolerance == 0 ? 1e-2 : offsetTolerance); // 20%
          // VERBOSE_CHECK(snr >= 50.0);
          // for (int idx = numHarms; idx >= 2; --idx)
          //   VERBOSE_CHECK(resultfft[idx * 3] <= resultfft[1]);
          // if (verboseLevel() >= 4)
          //   cout << std::endl;
        }
        Waveform::checkCpuTriggerResult(dataM2D, lsb);
      }

      double getTolerence(const double expVal, const double lsb) override {
        return amplitude * 0.1; // 10% of amplitude as fixed tolerance window to cover both peak and zero points of sine wf
#if 0
        const double tolerence((fabs(expVal) <= amplitude * 4 * 3.3 / samples) ? expVal : expVal * PRECISION); // wilder tolenerce for the points near to zero.
        return (std::fabs(tolerence) > lsb * 10) ? tolerence : PRECISION;
#endif
      }

      std::string print() override {
        std::ostringstream stm;
        stm << VIWaveformTypeS(VI_WAVEFORM_SINE) << ", wfName, " << name << ", amplitude, " << amplitude << ", offset, " << offset << ", frequency, " << frequency << ", phase, " << phase << ", samples, " << samples << ", " << Waveform::print();
        return stm.str();
      }
    
    protected:
      const double amplitude;
      const double offset;
      const double frequency;
      const double phase;
  };

  class ArbitraryWaveform : public Waveform {
    public:
      ArbitraryWaveform(const StringS name, const PinML& pins, const FloatS1D wfData, const unsigned loopCount, const double range, const double sampleRate, const VIForceTypeS forceType) :
        Waveform(name, pins, wfData.GetSize(), loopCount, range, sampleRate, forceType), wfData(wfData) {}

      void define() override {
        VERBOSE(VI.DefineWaveform(name, pins, forceType));
      }

      void load() override {
        VERBOSE(VI.LoadWaveform(name, wfData));
      }

      double getAvgVal() override {
        double avgVal(0.0);
        for (RFloatS1DIter valItr(wfData.Begin()); !valItr.End(); ++valItr) {
          avgVal += *valItr;
        }
        return avgVal / Waveform::samples;
      }

      virtual FloatM1D generateData() override {
        return wfData;
      }

      std::string print() override {
        std::ostringstream stm;
        stm << VIWaveformTypeS(VI_WAVEFORM_ARBITRARY) << ", wfName, " << name << ", wfData, " << wfData << ", samples, " << samples << ", " << Waveform::print();
        return stm.str();
      }

    protected:
      const FloatS1D wfData;
  };
  
  //--------------------------------------------------------------------------
  void DisplayEventConfig(int line)
  {
    if (verboseLevel() >=4) std::cout << "-- DisplayEventConfig line " << line << std::endl;
    LTXC::Core::TesterBusIf().displayEventConfig(std::cout);
  }

  //--------------------------------------------------------------------------
  void DisplayEvents(int line)
  {
    if (verboseLevel() >= 4) std::cout << "-- DisplayEvents line " << line << std::endl;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  //----------------------------------------------------------------------------
  // Source/Measure trigger helper for HUT
  // This class is meant for SYSTRIGOUT pins to generate triggers from THCTL
  class TriggerGenerator
  {
  public:
    TriggerGenerator(PinML const &trOutMsr, PinML const &trOutSrc, unsigned numTriggers, double trInterval, StringS const &syncRefMsr = UTL_VOID, StringS const &syncRefSrc = UTL_VOID) :
      startSeqName("StartSyncBurst"), stepSeqName("StepSyncBurst"),
      trOutMsr(trOutMsr), trOutSrc(trOutSrc),
      isSyncRefMsr(syncRefMsr.Length() > 0 && trOutMsr.ValidGroup()),
      isSyncRefSrc(syncRefSrc.Length() > 0 && trOutSrc.ValidGroup()),
      numTriggers(numTriggers), trInterval(trInterval) {
      if (isSyncRefMsr)
        VERBOSE(SYS.ConnectSyncRef(trOutMsr, syncRefMsr));
      if (isSyncRefSrc)
        VERBOSE(SYS.ConnectSyncRef(trOutSrc, syncRefSrc));
      bool const isTrIntervalAboveMin(trInterval >= 5e-7); // min seq wait delay
      if (verboseLevel() >= 5)
        std::cout <<"TriggerGenerator trOutMsr,"<<trOutMsr<<", trOutSrc,"<<trOutSrc<<", numTriggers,"<<numTriggers<<", trInterval,"<<trInterval<<", syncRefMsr,"<<syncRefMsr<<", syncRefSrc,"<<syncRefSrc<<", isSyncRefMsr,"<<isSyncRefMsr<<", isSyncRefSrc,"<<isSyncRefSrc<<std::endl;
      Resource evsLinks("IMA0_EVSLINKS"); // THCTL event switch links resources
      LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());

      { // Create data sequence for StartSyncBurst: trig trOutMsr, trig trOutSrc
        // do not VERBOSE within time sensitive seq recording
        VERBOSE(SEQ.BeginRecording(startSeqName));
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setResource(evsLinks); // This will allocate the HW data sequencer
        // SEQ.Wait(1.0e-3); // FIXME dlam is it needed? which value?
        if (trOutMsr.ValidGroup())
          SYS.GenerateTrigger(trOutMsr); // trigger measure
        if (trOutSrc.ValidGroup())
          SYS.GenerateTrigger(trOutSrc); // trigger source
        VERBOSE(SEQ.EndRecording());
      }

      { // Create data sequence to StepSyncBurst: loop numTriggers { trig trOutMsr, trig trOutSrc, wait trInterval }
        // do not VERBOSE within time sensitive seq recording
        VERBOSE(SEQ.BeginRecording(stepSeqName));
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setResource(evsLinks); // This will allocate the HW data sequencer
        // SEQ.Wait(1.0e-3); // FIXME dlam is it needed? which value?
        for (int idx(0); idx < numTriggers; ++idx) {
          if (trOutMsr.ValidGroup())
            SYS.GenerateTrigger(trOutMsr); // trigger measure
          if (trOutSrc.ValidGroup())
            SYS.GenerateTrigger(trOutSrc); // trigger source
          if (isTrIntervalAboveMin)
            SEQ.Wait(trInterval);
        }
        VERBOSE(SEQ.EndRecording());
      }
    }

    ~TriggerGenerator() {
      if (isSyncRefMsr)
        VERBOSE(SYS.DisconnectSyncRef(trOutMsr));
      if (isSyncRefSrc)
        VERBOSE(SYS.DisconnectSyncRef(trOutSrc));
      VERBOSE(SEQ.DeleteAll());
    }

    // useSeq=false for debug to use direct SYS calls instead of time controlled data sequencer
    // pins for debug to dump seg register EVRDBG readback
    bool run(VITriggerTypeS const &trigType, bool useSeq = true, PinML const &pins = UTL_VOID) {
      bool timedOut(false);
      if (useSeq) { // run data sequencer
        double timeOut(numTriggers * trInterval * 2); // Multiply by 2 for padding. 
        VERBOSE(SEQ.SetTimeout(timeOut <= 5e-7 ? 3.0 : timeOut));
        if (trigType == VI_TRIGGER_START)
          VERBOSE(SEQ.Start(startSeqName));
        else
          VERBOSE(SEQ.Start(stepSeqName));

        // For THCTL Sequencer to see the event folders need to dump EventConfig and DisplayEvents before SEQ.Wait, 
        // ohterwise the sequencer will clear them.
        if(verboseLevel() >= 5) {
          LTXC::Cosmos::MicroSecDelay::wait(10000); 
          readSegmentRegister(pins, EVRDBG);
          DisplayEventConfig(__LINE__);
          DisplayEvents(__LINE__);
          BREAKPOINT("AfterTrigger", "Before SEQ.Stop", 1);
        }

        VERBOSE(timedOut = SEQ.Wait());
        VERBOSE(SEQ.Stop());
      }
      else if (trigType == VI_TRIGGER_START) { // direct start trigger
        if (verboseLevel() >= 5) {
          if (trOutMsr.ValidGroup())
            VERBOSE(SYS.GenerateTrigger(trOutMsr));
          readSegmentRegister(pins, EVRDBG);
          if (trOutSrc.ValidGroup())
            VERBOSE(SYS.GenerateTrigger(trOutSrc));
        }
        else { // no VERBOSE to minimize time distortion
          if (trOutMsr.ValidGroup())
            SYS.GenerateTrigger(trOutMsr);
          if (trOutSrc.ValidGroup())
            SYS.GenerateTrigger(trOutSrc);
        }
      }
      else { // direct step trigger
        if (verboseLevel() >= 5)
          for (int idx(0); idx < numTriggers; ++idx) {
            if (trOutMsr.ValidGroup())
              VERBOSE(SYS.GenerateTrigger(trOutMsr)); // trigger measure
            readSegmentRegister(pins, EVRDBG);
            //VERBOSE(TIME.Wait(trInterval)); // FIXME dlam need to rework timing once trOutSrc is used for waveform sampling
            if (trOutSrc.ValidGroup())
              VERBOSE(SYS.GenerateTrigger(trOutSrc)); // trigger source
            readSegmentRegister(pins, EVRDBG);
            VERBOSE(TIME.Wait(trInterval));
          }
        else // no VERBOSE to minimize time distortion
          for (int idx(0); idx < numTriggers; ++idx) {
            if (trOutMsr.ValidGroup())
              SYS.GenerateTrigger(trOutMsr); // trigger measure
            //TIME.Wait(trInterval); // FIXME dlam need to rework timing once trOutSrc is used for waveform sampling
            if (trOutSrc.ValidGroup())
              SYS.GenerateTrigger(trOutSrc); // trigger source
            TIME.Wait(trInterval);
          }
      }
      return timedOut;
    }

  private:
    const StringS startSeqName, stepSeqName;
    PinML const trOutMsr, trOutSrc;
    bool const isSyncRefMsr, isSyncRefSrc;
    unsigned const numTriggers;
    double trInterval;
  }; 

  void checkDefaults(PinML const &pins, bool isInitialized = false)
  {
    IMPORT_UT_CONTEXT();
    StringS emptyString("");

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ganging Configuration", 3);
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetConfigV(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_CURRENT_MAX, VI.GetConfigI(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_CONFIG_PULSED, VI.GetConfigMode(pins));

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Connection", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_DISCONNECTED, VI.GetConnectPath(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_MODE_LOCAL, VI.GetConnectMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_SWITCH_AUTO, VI.GetSwitchMode(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_GATE_OFF_LOZ, VI.GetGateState(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_GATE_NO_AUTO_OFF, VI.GetGateMode(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_GATE_TIME_MIN, VI.GetGateTime(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Triggers", 3);
    // Trigger connection - disconnected
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, VI.GetMeasureTriggerConnectState(pins, VI_TRIGGER_STEP));
    VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START));
    VERBOSE_CHECK_EQUAL(pins, emptyString, VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP));

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Clamps", 3);
    VERBOSE_CHECK_CLOSE(pins, 5, VI.GetClampImax(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, -5, VI.GetClampImin(pins), 0.0);
    if (isInitialized) { //initial values
      VERBOSE_CHECK_CLOSE(pins, 25, VI.GetClampVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, -25, VI.GetClampVmin(pins), 0.0);
    } else { //values that are set by FPVI_PIN_TYPE_INTERPRETER::Write and FPVI_PR_CONFIG_SETUP::SetPinsIndependent
      VERBOSE_CHECK_CLOSE(pins, 60, VI.GetClampVmax(pins), 0.0);
      VERBOSE_CHECK_CLOSE(pins, -60, VI.GetClampVmin(pins), 0.0);
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Force", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_FORCE_V, VI.GetForceType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_FV_DEF, VI.GetForceV(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_VOLTAGE_MAX, VI.GetForceVRange(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Measure", 3);
    VERBOSE_CHECK_CLOSE(pins, UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_MEASURE_FILTER_FREQUENCY_DEF, VI.GetMeasureFilterFrequency(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_IRANGE_DEF, VI.GetMeasureIRange(pins), 0.0);
    VERBOSE_CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));
    VERBOSE_CHECK_EQUAL(pins, FPVI_MEASURE_SAMPLES_DEF, VI.GetMeasureSamples(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_MVRANGE_DEF, VI.GetMeasureVRange(pins), 0.0);
    if (isInitialized) {
      // user cannot set meas type to VI_MEASURE_UNDEFINED except by VI.Initialize
      VERBOSE_CHECK_EQUAL(pins, VI_MEASURE_UNDEFINED, VI.GetMeasureType(pins));
    }

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ripple (Modulation)", 3);
    VERBOSE_CHECK_EQUAL(pins, VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_RIPPLE_INVERTED, VI.GetRippleMode(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_RIPPLE_GAIN_DEF, VI.GetRippleGain(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Ammeter and Load Compensation", 3);
    VERBOSE_CHECK_EQUAL(pins, false, VI.GetAmmeterCompensationState(pins));
    VERBOSE_CHECK_EQUAL(pins, VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
    VERBOSE_CHECK_CLOSE(pins, FPVI_COMP_DEF, VI.GetCompensationVCload(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(pins), 0.0);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Waveform", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Transient Detect", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Definition", 3);

    ////////////////////////////////////////////////////////////////////////////
    //subTestHeader("Sequence Control", 3);

    ////////////////////////////////////////////////////////////////////////////
    subTestHeader("Miscellaneous Instructions", 3);
    VERBOSE_CHECK_CLOSE(1.0, VI.GetTimeout(), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
    VERBOSE_CHECK_CLOSE(pins, UTL_VOID_VALUE, VI.GetKelvinAlarmThreshold(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MAX, VI.GetRailVmax(pins), 0.0);
    VERBOSE_CHECK_CLOSE(pins, FPVI_RAILSV_BAL_MIN, VI.GetRailVmin(pins), 0.0);
    VERBOSE_CHECK_EQUAL(pins, VI_RAILS_BALANCED, VI.GetRailsMode(pins));
    VERBOSE_CHECK_EQUAL(pins, true, VI.GetAutoRailsState(pins));

    FPVI_CHECK_REGISTER(pins,CH_CSR2,CH_CSR2_MOD_IN_RLY,CH_CSR2_MOD_IN_RLY_OFFSET,CH_CSR2_MOD_IN_RLY_RESET);//Ripple disconnect

    FPVI_CHECK_REGISTER(pins,RAIL_MISC,RAIL_MISC_RAIL_SW_A,RAIL_MISC_RAIL_SW_A_OFFSET,0x0);//Balanced Rails

    FPVI_CHECK_REGISTER(pins,GATE_ON,GATE_ON_GATE_ON,GATE_ON_GATE_ON_OFFSET,0x0);//Gate off
    FPVI_CHECK_REGISTER(pins,CH_GATE_OFF,CH_GATE_OFF_G_OFF_MODE|CH_GATE_OFF_MEAS_TYPE_SEL,0,0x0000);//MeasureV + gate_off_loz

    FPVI_CHECK_REGISTER(pins,CH_CDAC,CH_CDAC_C_DATA,CH_CDAC_C_DATA_OFFSET,0xfff);//Clamps 5A
    FPVI_CHECK_REGISTER(pins,CH_FMODE,CH_FMODE_I_RANGE|CH_FMODE_BW_MUX|CH_FMODE_F_RANGE,0,0x605);//5A + 60V ranges + 5k bandwith
    FPVI_CHECK_REGISTER(pins,CH_FDAC,CH_FDAC_F_DATA,CH_FDAC_F_DATA_OFFSET,32768);//Force 0V

    FPVI_CHECK_REGISTER(pins,CH_MMODE,CH_MMODE_MEAS_GAIN|CH_MMODE_FILTER_DIR,0,0x00);//MVRange = 60V + VI_FILTER_LOW_PASS
    FPVI_CHECK_REGISTER(pins,CH_MDLY,CH_MDLY_INTERVAL,CH_MDLY_INTERVAL_OFFSET,0x0000);//meas delay = 3.33us
    FPVI_CHECK_REGISTER(pins,CH_MSMPL,CH_MSMPL_VAL,CH_MSMPL_VAL_OFFSET,0x0001);//meas samples shadow = 1
    FPVI_CHECK_REGISTER(pins,MSMPL_REQ,MSMPL_REQ_CH_SMPL_VAL,MSMPL_REQ_CH_SMPL_VAL_OFFSET,0x0001);
  }

  // a selector to pick argument in candidate list randomly
  template <typename T>
  class ArgSelector {
  public:
    ArgSelector(const std::vector<T> &list) : list(list) {}

    const T &pick(unsigned idx) const {
      const unsigned size = list.size();
      return list[idx % size];
    }

  private:
    std::vector<T> list;
  };
}

//------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
  PrintTestName();

  // TODO: Validate the Loadboard
  // CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) // Osprey

  UT_LoadBoardInfo(); // display load board info; no pass/fail needed
}

//------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(InitializeAdapterBoard)
{
  PrintTestName();
  loopNo += 1;
  std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
  if (1 == loopNo) {
    time_t tm(time(NULL));
    struct utsname uts;
    uname(&uts);
    char hostName[HOST_NAME_MAX] = "Unknown";
    char userName[LOGIN_NAME_MAX] = "Unknown";
    gethostname(hostName, HOST_NAME_MAX);
    getlogin_r(userName, LOGIN_NAME_MAX);

    const std::string strGuardBand = [] () -> std::string {
      const char *ptr = getenv("CHECK_CLOSE_GUARDBAND");
      return (ptr) ? std::string(ptr) : std::string("");
    } ();

    std::cout <<
      "Date          = " << asctime(localtime(&tm)) << "\n"
      "Build         = " << getenv("TARGET_NAME") << "\n"
      "System        = " << uts.sysname << " " << uts.release << "\n"
      "Host          = " << hostName << "\n"
      "User          = " << userName << "\n"
      "Simulator     = " << ((isSim()) ? "true" : "false") << "\n"
      "guardband     = " << strGuardBand << "\n";

    StringS adapterBoardS("my_lb");
    Adapterboard adapterBoard(adapterBoardS);
    if (!adapterBoard.Valid()) {
      std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
      CHECK(adapterBoard.Valid());
      return;
    }

    BaseSymbol *symb = TR_FindSymbol(static_cast<char const *>(adapterBoardS));
    if (symb == NULL) {
      std::cout << "ERROR: Did not set Adapterboard to " << adapterBoardS << std::endl;
      CHECK(symb != NULL);
      return;
    }

    EV_CURTP->SetActiveLoadboard(symb);
    std::cout << "Adapterboard set to " << adapterBoardS << std::endl;
    UT_DEBUG::displayPins(adapterBoard.GetPinList());    
  }
}

//------------------------------------------------------------------------------
// Check EVMAP, whether 1to1 mapping of 8 backplane event lines to segment event lines
//------------------------------------------------------------------------------
TEST(TestEVMAP)
{
  PrintTestName();

  checkEventSwitchLink1to1Mapping(viah);
  if (verboseLevel() >= 5) VERBOSE(readSegmentRegister(viah, PHX_FPVI::SEG1::FPVI::EVRDBG, "EVRDBG"));
}

TEST(NegativeLbPresent)
{
  PrintTestName();
    
  Core::Resource allSduRsrc("PHX_SDU");
  using namespace SDU::SEG1::SDU;
  LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
  LTXC::Core::Register &reg(hwc.getRegister());
  reg.setResource(allSduRsrc.getFirstResourceItem());
  reg.write(LB_CSR, LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE | LB_CSR_DIAG_MODE);

  // Test the error of LoadBoard not present.
  const PinML testPins("viah");
  NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
  NEGATIVE(VI.ForceV(testPins, 0.0, 0.0));
  NEGATIVE(VI.ForceI(testPins, 0.0, 0.0));
  NEGATIVE(VI.Gate(testPins, VI_GATE_ON));

  StringS wfName("testWf");
  VERBOSE(VI.DefineRampWaveform(wfName, testPins, 0.0, 2.5, 10));
  VERBOSE(VI.LoadWaveform(wfName));
  VERBOSE(VI.SelectWaveform(wfName, testPins));
  VERBOSE(VI.PrepareWaveform());
  NEGATIVE(VI.StartWaveform(testPins));
  VERBOSE(VI.DeleteAllWaveforms());
  VERBOSE_CHECK_EQUAL(testPins, VI_ALARM_GATE, (VI.ReadAlarms(testPins) & VI_ALARM_GATE));

  // restore SDU setting
  reg.setResource(allSduRsrc.getFirstResourceItem());
  reg.write(LB_CSR, LB_CSR_DIAG_MODE_WE);

  // Test the error of LoadBoard present error is not cleared.
  NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
  NEGATIVE(VI.ForceV(testPins, 0.0, 0.0));
  NEGATIVE(VI.ForceI(testPins, 0.0, 0.0));
  NEGATIVE(VI.Gate(testPins, VI_GATE_ON));
  
  VERBOSE(VI.DefineRampWaveform(wfName, testPins, 0.0, 2.5, 10));
  VERBOSE(VI.LoadWaveform(wfName));
  VERBOSE(VI.SelectWaveform(wfName, testPins));
  VERBOSE(VI.PrepareWaveform());
  NEGATIVE(VI.StartWaveform(testPins));
  VERBOSE(VI.DeleteAllWaveforms());
  
  VERBOSE(VI.ReadAlarms(testPins)); // Clear the LB_PRESENT_ERR
}

TEST(TestInitialize)
{//Simple test copied from EotState test in the EUT
  PrintTestName();
  const PinML testPins("viah");

  //Set non defaults
  //Configuration - unchanged; except HCOVI and QFVI which sets the configuration independent, so if it was ganged it becomes unganged.
  //Configuration mode - VI_CONFIG_PULSED for pulse power supplies, otherwise VI_CONFIG_CONTINUOUS
  // Rails range - minimum, balanced
  VERBOSE(VI.SetRailsV(testPins, 9, -9));
  VERBOSE_CHECK_CLOSE(testPins, -9.0, VI.GetRailVmin(testPins), 0.0);
  VERBOSE_CHECK_CLOSE(testPins, 9.0, VI.GetRailVmax(testPins), 0.0);
  // Connect path - VI_DISCONNECTED
  // Measure sense state - CONNECT_OFF
  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
  VERBOSE_CHECK_EQUAL(testPins, VI_TO_DUT, VI.GetConnectPath(testPins));
  // Gate state - VI_GATE_OFF_LOZ
  VERBOSE(VI.Gate(testPins, VI_GATE_ON));
  VERBOSE_CHECK_EQUAL(testPins, VI_GATE_ON, VI.GetGateState(testPins));
  // Gate mode - VI_GATE_NO_AUTO_OFF
  VERBOSE(VI.SetGateMode(testPins, VI_GATE_TRIGGERED));
  VERBOSE_CHECK_EQUAL(testPins, VI_GATE_TRIGGERED, VI.GetGateMode(testPins));
  // Gate time - 0sec
  VERBOSE(VI.SetGateTime (testPins, 10_msec));
  VERBOSE_CHECK_CLOSE(testPins, 10_msec, VI.GetGateTime(testPins), 0.0);
  // Measure trigger delay - 0sec
  VERBOSE(VI.SetGateTime (testPins, 10_msec));
  VERBOSE_CHECK_CLOSE(testPins, 10_msec, VI.GetGateTime(testPins), 0.0);
  // Voltage and current clamps - maximum open
  VERBOSE(VI.SetClampsI(testPins, 0.4, -0.4));
  VERBOSE_CHECK_CLOSE(testPins, 0.4, VI.GetClampImax(testPins), 0.0);
  VERBOSE_CHECK_CLOSE(testPins, -0.4, VI.GetClampImin(testPins), 0.0);
  VERBOSE(VI.SetClampsV(testPins, 15, -15));
  VERBOSE_CHECK_CLOSE(testPins, 15, VI.GetClampVmax(testPins), 0.0);
  VERBOSE_CHECK_CLOSE(testPins, -15, VI.GetClampVmin(testPins), 0.0);
  // Force value - 0V in the minimum range
  VERBOSE(VI.ForceV(testPins, 4));
  VERBOSE_CHECK_CLOSE(testPins, 4, VI.GetForceV(testPins), 0.0);
  // Measure range - maximum open
  VERBOSE(VI.SetMeasureIRange(testPins, 5e-3));
  VERBOSE_CHECK_CLOSE(testPins, 5e-3, VI.GetMeasureIRange(testPins), 0.0);
  // Force value - 0V in the minimum range
  VERBOSE(VI.ForceI(testPins, 0.4));
  VERBOSE_CHECK_CLOSE(testPins, 0.4, VI.GetForceI(testPins), 0.0);
  // Bandwidth - as specified in Package Tool; minimum overshoot otherwise
  VERBOSE(VI.SetBandwidth(testPins, 10_kHz));
  VERBOSE_CHECK_CLOSE(testPins, 10_kHz, VI.GetBandwidth(testPins), 0.0);
  // Load capacitance - as specified in Package Tool; 0F otherwise
  VERBOSE(VI.SetBandwidthV(testPins, VI_COMP_MIN_SETTLING_TIME, 0));
  VERBOSE_CHECK_EQUAL(testPins, VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(testPins));
  VERBOSE_CHECK_CLOSE(testPins, 0, VI.GetCompensationVCload(testPins), 0.0);
  // Ammeter compensation - disconnected
  VERBOSE(VI.SetAmmeterCompensation(testPins, true));
  VERBOSE_CHECK_EQUAL(testPins, true, VI.GetAmmeterCompensationState(testPins));
  // Ripple connect path (if applicable) - VI_RIPPLE_DISCONNECTED
  // Ripple gain (if applicable) - maximum
  // Ripple mode (if applicable) - VI_RIPPLE_NONINVERTED, for QFVI and FPVIx - VI_RIPPLE_INVERTED
  VERBOSE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
  VERBOSE_CHECK_EQUAL(testPins, VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(testPins));
  // Number of measure samples - 1
  VERBOSE(VI.SetMeasureSamples(testPins, 5));
  VERBOSE_CHECK_EQUAL(testPins, 5, VI.GetMeasureSamples(testPins));
  // Inter-sample measure delay - minimum constraint value
  VERBOSE(VI.SetMeasureDelay(testPins, 100e-6));
  VERBOSE_CHECK_CLOSE(testPins, 100e-6, VI.GetMeasureDelay(testPins), 0.0);
  // Measure filter mode - VI_FILTER_BYPASS, except DPS1x, QFVI and PMVIx, which defaults to VI_FILTER_LOW_PASS
  VERBOSE(VI.SetMeasureFilter(testPins, VI_FILTER_BYPASS, 20e3));
  VERBOSE_CHECK_CLOSE(testPins, 20e3, VI.GetMeasureFilterFrequency(testPins), 0.0);
  VERBOSE_CHECK_EQUAL(testPins, VI_FILTER_BYPASS, VI.GetMeasureFilterType(testPins));
  // Invalid measure value - UTL_FAIL_VALUE
  VERBOSE(VI.SetInvalidMeasureValue(testPins, 987.66e-6));
  VERBOSE_CHECK_CLOSE(testPins, 987.66e-6, VI.GetInvalidMeasureValue(testPins), 0.0);
  // Low sense connection - VI_MODE_REMOTE
  VERBOSE(VI.ConnectDZ(testPins, VI_MODE_LOCAL));
  VERBOSE_CHECK_EQUAL(testPins, VI_MODE_LOCAL, VI.GetConnectDZMode(testPins));

  //Initialize
  VERBOSE(VI.Initialize(testPins));
  VERBOSE(checkDefaults(testPins, true));
}

TEST(TestConnect)
{
  PrintTestName();
  std::ostringstream stm;

  struct ConnectTest {
    VIGateStateS   state;
    VIConnectModeS mode;
  };

  std::vector<ConnectTest> tests = {
    // state            mode
    {  VI_GATE_ON     , VI_MODE_LOCAL  },
    {  VI_GATE_ON     , VI_MODE_REMOTE },
    {  VI_GATE_ON     , VI_MODE_VM     },
    {  VI_GATE_OFF_LOZ, VI_MODE_LOCAL  },
    {  VI_GATE_OFF_LOZ, VI_MODE_REMOTE },
    {  VI_GATE_OFF_LOZ, VI_MODE_VM     },
    {  VI_GATE_OFF_HIZ, VI_MODE_LOCAL  },
    {  VI_GATE_OFF_HIZ, VI_MODE_REMOTE },
    {  VI_GATE_OFF_HIZ, VI_MODE_VM     },
  };

  subTestHeader("Connect/Disconnect"); // should be moved to EUT

  struct IRangeInfo {
    enum {
      RNG_5A,
      RNG_500MA,
      RNG_50MA,
      RNG_5MA,
      RNG_500UA,
      RNG_50UA,
      RNG_5UA,
    };

    IRangeInfo(double userVal): userVal(userVal), enumVal(RNG_5A) {
      if (userVal <= 5.0e-6) {
        enumVal = RNG_5UA;
      }
      else if (userVal <= 50.0e-6) {
        enumVal = RNG_50UA;
      }
      else if (userVal <= 500.0e-6) {
        enumVal = RNG_500UA;
      }
      else if (userVal <= 5.0e-3) {
        enumVal = RNG_5MA;
      }
      else if (userVal <= 50.0e-3) {
        enumVal = RNG_50MA;
      }
      else if (userVal <= 500.0e-3) {
        enumVal = RNG_500MA;
      }
      else if (userVal <= 5.0) {
        enumVal = RNG_5A;
      }
    }

    double getUserRange() const { return userVal; }

    double getHwRange() const {
      static constexpr double hwRanges[] = {
        5.0,
        500.0e-3,
        50.0e-3,
        5.0e-3,
        500.0e-6,
        50.0e-6,
        5.0e-6,
      };

      return hwRanges[enumVal];
    }

    double getLsb() const {
      static constexpr double lsbs[] = {
        1.73735168e-4,   // IRange = 5A
        17.37351685e-6,  // IRange = 500mA
        1.735803402e-6,  // IRange = 50mA
        173.7196765e-9,  // IRange = 5mA
        17.2013427e-9,   // IRange = 500uA
        1.71844052e-9,   // IRange = 50uA
        171.827267e-12,  // IRange = 5uA
      };

      return lsbs[enumVal];
    }

  private:
    double userVal;
    unsigned enumVal;
  };

  auto restorePins = [] (const PinML &pins) {
    // restore pins back to their defaults
    VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_MVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.SetMeasureSamples(pins, FPVI_MEASURE_SAMPLES_MIN));
    // VERBOSE(VI.SetMeasureDelay(pins, FPVI_SAMPLE_PERIOD_MIN));
    //VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(pins));
  };

  auto testByMeasResults = [&] (const PinML &testPins, VIConnectModeS const &mode, const FloatM1D &expMVResM1D, const FloatM1D &expMIResM1D) {
    IMPORT_UT_CONTEXT();
    const unsigned numTestPins(testPins.GetNumPins());
    FloatM1D actMVResM1D;
    FloatM1D actMIResM1D;
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, mode));

    VERBOSE(VI.MeasureVAverage(testPins, actMVResM1D, expMVResM1D));
    VERBOSE_CHECK_CLOSE(testPins, expMVResM1D, actMVResM1D, PRECISION);

    VERBOSE(VI.MeasureIAverage(testPins, actMIResM1D, expMIResM1D));
    VERBOSE_CHECK_CLOSE(testPins, expMIResM1D, actMIResM1D, PRECISION);
    VERBOSE(VI.ClearMeasurements(testPins));
  };

  subTestHeader("Single Channel");
  {
    // test idea:
    //   if path is not disconnected expected, measured current would be larger than expected.
    //   if path is not connected expected, measured current would be smaller then expected.
    // 
    // test steps:
    //    1. connect portC (60Ohm), measure, check results,
    //       => portC is connected
    //    2. connect portA (10Ohm), measure, check results,
    //       => portA is connected, measured results implies portC is disconnected
    //    3. connect portC (60Ohm), measure, check results,
    //       => portC is connected, imply portA is disconnected
    const PinML pin4ah("pin4ah");
    const PinML pin4ch("pin4ch");
    const PinML pins(pin4ah+pin4ch);
    const unsigned numPin4ah(pin4ah.GetNumPins());
    const unsigned numPin4ch(pin4ch.GetNumPins());
    const unsigned numPins(pins.GetNumPins());

    constexpr double forceV(2.5);
    constexpr double resPortA(10);
    constexpr double resPortC(60); // 20 + 20 + 20 = 60Ohm
    VIConnectModeS const mode(VI_MODE_LOCAL);

    stm.str(""); stm.clear();
    stm << "Connected FVMI, disconnected all pins, connected," << pin4ah.GetName() << ", connected," << pin4ch.GetName() << ", forceV," << forceV << ", " << mode;
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.EnableAutomaticRails(pins));
    VERBOSE(VI.ForceV(pins, forceV));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    VERBOSE(VI.Wait(pins));

    testByMeasResults(pin4ch, mode, FloatM1D(numPin4ch, forceV), FloatM1D(numPin4ch, forceV / resPortC));
    testByMeasResults(pin4ah, mode, FloatM1D(numPin4ah, forceV), FloatM1D(numPin4ah, forceV / resPortA));
    testByMeasResults(pin4ch, mode, FloatM1D(numPin4ch, forceV), FloatM1D(numPin4ch, forceV / resPortC));

    restorePins(pins);
  }

  subTestHeader("Multiple Channels");
  {
    // test idea:
    //   if path is not disconnected expected, measured current would be larger than expected.
    //   if path is not connected expected, measured current would be smaller then expected.
    // 
    // test steps:
    //    1. connect portC (60Ohm), measure, check results,
    //       => portC is connected
    //    2. connect portA (10Ohm), measure, check results,
    //       => portA is connected, measured results implies portC is disconnected
    //    3. connect portC (60Ohm), measure, check results,
    //       => portC is connected, imply portA is disconnected
    const PinML pin48ah("pin4ah");
    const PinML pin48ch("pin4ch");
    const PinML pins(pin48ah+pin48ch);
    const unsigned numPin48ah(pin48ah.GetNumPins());
    const unsigned numPin48ch(pin48ch.GetNumPins());
    const unsigned numPins(pins.GetNumPins());

    constexpr double forceV(2.5);
    constexpr double resPortA(10);
    constexpr double resPortC(60); // 20 + 20 + 20 = 60Ohm
    VIConnectModeS const mode(VI_MODE_LOCAL);

    stm.str(""); stm.clear();
    stm << "Connected FVMI" << ", " << pin48ah.GetName() << ", " << pin48ch.GetName() << ", forceV," << forceV << ", " << mode;
    subTestHeader(stm.str(), 3);

    VERBOSE(VI.EnableAutomaticRails(pins));
    VERBOSE(VI.ForceV(pins, forceV));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    VERBOSE(VI.Wait(pins));

    testByMeasResults(pin48ch, mode, FloatM1D(numPin48ch, forceV), FloatM1D(numPin48ch, forceV / resPortC));
    testByMeasResults(pin48ah, mode, FloatM1D(numPin48ah, forceV), FloatM1D(numPin48ah, forceV / resPortA));
    testByMeasResults(pin48ch, mode, FloatM1D(numPin48ch, forceV), FloatM1D(numPin48ch, forceV / resPortC));

    VERBOSE(VI.Disconnect(pins));

    Sites savedSites = ActiveSites;
    const unsigned numSites(savedSites.GetNumSites());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE const site(*sItr);
      RunTime.SetActiveSites(site);

      stm.str(""); stm.clear();
      stm << "SITE_" << site << " of " << numSites << ", " << pin48ah.GetName();
      subTestHeader(stm.str(), 3);


      FloatM1D expMVResM1D(numPin48ah, forceV);
      FloatM1D expMIResM1D(numPin48ah, 0.0);
      expMIResM1D[site] = forceV / resPortA;

      testByMeasResults(pin48ah, mode, expMVResM1D, expMIResM1D);
      VERBOSE(VI.Disconnect(pin48ah));
    }
    RunTime.SetActiveSites(savedSites);
    restorePins(pins);
  }
}

// test for auto Rails has been done in TEST(TestForceV)
// this test focus on VI.SetRails with specific parameter
TEST(TestRails)
{
  // HW allows Balanced Rail to uses +-36V
  // it is suggested to use FV > 36 to make sure that Positive/Negative Rail is using.
  PrintTestName();

  constexpr double RAILS_COOLDOWN_WAIT(0.11); // sec, max cooling down delay between rail swithcing
  std::ostringstream stm;

  const PinML pins("vidh");
  const unsigned numPins(pins.GetNumPins());
  const VIRailsModeM1D modeRailBM1D(numPins, VI_RAILS_BALANCED);
  const VIRailsModeM1D modeRailPM1D(numPins, VI_RAILS_POSITIVE);
  const VIRailsModeM1D modeRailNM1D(numPins, VI_RAILS_NEGATIVE);
  const FloatM1D zeroM1D(numPins, 0.0);
  constexpr double forceV10(10);
  constexpr double forceV55(55);
  constexpr double forceVN55(-55);

  // safe way to switch rails and not touch max diode energy threshold
  auto setRailsVWithMode = [&] (const PinML &pins, const FloatM1D &maxV, const FloatM1D &minV, const VIRailsModeM1D &mode) {
    // gated off VI_GATE_OFF_LOZ when changing rail regions
    VERBOSE(VI.ForceV(pins, FPVI_FV_DEF));
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(pins));
    VERBOSE(VI.SetRailsV(pins, maxV, minV, mode));
    VERBOSE(TIME.Wait(RAILS_COOLDOWN_WAIT));
  };

  auto doFVMV = [&] (const PinML &pins, double forceV) {
    FloatM1D actMVResM1D;
    VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));

    VERBOSE(VI.SetMeasureVRange(pins, forceV));
    VERBOSE(VI.ForceV(pins, forceV));

    VERBOSE(VI.MeasureVAverage(pins, actMVResM1D, forceV));
    VERBOSE_CHECK_CLOSE(pins, forceV, actMVResM1D, forceV * PRECISION);
  };

  // SetRailsV(Pins, Vmax, Vmin, RailsMode)
  subTestHeader("Balanced");
  {
    setRailsVWithMode(pins, zeroM1D, zeroM1D, modeRailBM1D);
    doFVMV(pins, forceV10);
  }

  subTestHeader("Balanced to Positive");
  {
    setRailsVWithMode(pins, zeroM1D, zeroM1D, modeRailPM1D);
    doFVMV(pins, forceV55);
  }

  subTestHeader("Positive to Negative");
  {
    setRailsVWithMode(pins, zeroM1D, zeroM1D, modeRailNM1D);
    doFVMV(pins, forceVN55);
  }

  // restore
  VERBOSE(VI.ForceV(pins, FPVI_FV_DEF));
  VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(pins));
  VERBOSE(VI.ClearMeasurements(pins));
  VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
  VERBOSE(VI.EnableAutomaticRails(pins));
}

TEST(TestClampI)
{
  PrintTestName();
  std::ostringstream stm;
  VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
  VERBOSE(VI.Gate(viah, VI_GATE_ON));

  {subTestHeader("ClampI simple test");
    struct ClampITest
    {
      PinML    testPins;
      double   valFV;
      double   rngFV;
      double   rngMI;
      double   measIExp;
      double   tolerance;
    };
    
    const std::vector<ClampITest> clampITests = {
      // testPins  valFV  rngFV  rngMI  measIExp   Tolerance = 2*(Expected*ValueError+RangeError)
      {  "viah",       5,    5,   0.5,       0.5,  187.5e-3 }, // 10 Ohms
      {  "viah",       6,   10,   0.5,       0.4,  298.2e-3 }, // 10 Ohms
      {  "viah",      -6,   10,   0.5,      -0.4,  298.2e-3 }, // 10 Ohms
      {  "viah",       4,    5,   0.5,       0.2,  150.3e-3 }, // 10 Ohms
      {  "pin1ah",     4,    5,   0.5,       0.2,  150.3e-3 }, // 10 Ohms
      {  "pin2ah",     4,    5,   0.5,       0.2,  150.3e-3 }, // 10 Ohms
      {  "viah",     0.4,  2.5,  5e-2,      0.02,  54.98e-3 }, // 10 Ohms
      {  "viah",    0.04,  2.5,  5e-3,     0.002,  50.5e-3  }, // 10 Ohms
    };    

    unsigned const cntMax(clampITests.size());
    unsigned cnt(0);
    for (const ClampITest& testcase : clampITests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMI," << testcase.rngMI << ", measIExp," << testcase.measIExp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureIRange(testcase.testPins, testcase.rngMI));
      VERBOSE(VI.SetClampsI(testcase.testPins, (testcase.measIExp> 0)?testcase.measIExp:-testcase.measIExp));
      VERBOSE(VI.ForceV(testcase.testPins, testcase.valFV, testcase.rngFV));

      FloatM1D measureRes;
      VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, testcase.measIExp));
      VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.measIExp, measureRes, testcase.tolerance);
    }
  }
  {subTestHeader("ClampI different clamp values on different pins");
    struct ClampITest
    {
      PinML    forcePins;
      PinML    testPins;
      double   valFV;
      double   rngFV;
      double   rngMI;
      double   measIExp;
      double   clampIExp;
      double   tolerance;
    };
    const std::vector<ClampITest> clampITests = {
      //forcePins  testPins          valFV  rngFV  rngMI measIExp  clampIExp tolerance
      {  "viah",   "pin1ah",            5,    5,    0.5,    0.5,      0.4,   177.5e-3}, // 10 Ohms
      {  "viah",   "pin1ah",           -5,    5,    0.5,   -0.5,     -0.4,   177.5e-3}, // 10 Ohms
      {  "viah",   "pin2ah",            5,    5,    0.5,    0.5,      0.4,   177.5e-3}, // 10 Ohms
      {  "viah",   "pin2ah+pin4ah",    -5,    5,    0.5,   -0.5,     -0.4,   177.5e-3}, // 10 Ohms
    }; 

    unsigned const cntMax(clampITests.size());
    unsigned cnt(0);
    for (ClampITest const &testcase : clampITests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax
          << ", testPins," << testcase.forcePins.GetName() << ", clampedPins," << testcase.testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMI," << testcase.rngMI << ", measIExp," << testcase.measIExp
          << ", clampIExp," << testcase.clampIExp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureIRange(testcase.forcePins, testcase.rngMI));
      VERBOSE(VI.SetClampsI(testcase.forcePins, testcase.rngMI));
      VERBOSE(VI.SetClampsI(testcase.testPins, (testcase.clampIExp> 0)?testcase.clampIExp:-testcase.clampIExp));
      VERBOSE(VI.ForceV(testcase.forcePins, testcase.valFV, testcase.rngFV));

      FloatM1D measureRes;
      FloatM1D measureExpected(testcase.forcePins.GetNumPins(), testcase.measIExp);
      for (int i(0); i < testcase.testPins.GetNumPins(); ++i)
        measureExpected.SetValue(testcase.forcePins.Find(testcase.testPins[i]), testcase.clampIExp);

      VERBOSE(VI.MeasureIAverage(testcase.forcePins, measureRes, testcase.measIExp));
      VERBOSE_CHECK_CLOSE(testcase.forcePins, measureExpected, measureRes, testcase.tolerance);

    }
  }
  VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(viah));

  // restore pins back to their defaults
  VERBOSE(VI.SetClampsI(viah, FPVI_CURRENT_MAX));
  VERBOSE(VI.ForceV(viah, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
  VERBOSE(VI.SetMeasureIRange(viah, FPVI_IRANGE_DEF));
}

TEST(TestClampV)
{
  PrintTestName();
  std::ostringstream stm;
  const PinML testPins("via_dh");

  {subTestHeader("ClampV simple test");
    struct ClampVTestStruct
    {
      PinML    testPins;
      double   valFI;
      double   rngFI;
      double   rngMV;
      double   measVExp;
      double   tolerance;
    };
    
    const std::vector<ClampVTestStruct> ClampVTestStructs = {
      // testPins  valFI  rngFI  rngMV  measVExp   Tolerance = (Expected*ValueError+RangeError)
      {  "viah",    0.5,   0.5,     5,        5,    1.122    }, // 10 Ohms
      {  "viah",    0.5,   0.5,     5,        4,    1.08     }, // 10 Ohms
      {  "viah",   -0.5,   0.5,     5,       -4,    1.08     }, // 10 Ohms
      {  "viah",    0.4,   0.5,     5,        2,    996.5e-3 }, // 10 Ohms
      {  "pin1ah",  0.4,   0.5,     5,        2,    996.5e-3 }, // 10 Ohms
      {  "pin2ah",  0.4,   0.5,     5,        2,    996.5e-3 }, // 10 Ohms
      {  "vidh",   0.0004, 5e-4,   25,       20,    1.765    }, // 100 KOhms
      {  "vidh",  0.00004, 5e-5,    5,        2,    989e-3   }, // 100 KOhms
    };    

    unsigned const cntMax(ClampVTestStructs.size());
    unsigned cnt(0);
    for (const ClampVTestStruct& testcase : ClampVTestStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName()
          << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI
          << ", rngMV, " << testcase.rngMV << ", ClampValue/measVExp, " << testcase.measVExp;
      subTestHeader(stm.str(), 3);
      VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));

      VERBOSE(VI.SetMeasureVRange(testcase.testPins, testcase.rngMV));
      double clampValue((testcase.measVExp > 0)?testcase.measVExp:-testcase.measVExp);
      VERBOSE(VI.SetClampsV(testcase.testPins, clampValue, -clampValue));
      VERBOSE(VI.ForceI(testcase.testPins, testcase.valFI, testcase.rngFI));
      VERBOSE(TIME.Wait(50_msec)); // forceI settling

      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testcase.testPins, measureRes, testcase.measVExp));
      VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.measVExp, measureRes, testcase.tolerance);

      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testcase.testPins));
    }
  }

  {subTestHeader("ClampV different clamp values on different pins");
    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(viah, VI_GATE_ON));

    struct ClampITestStruct
    {
      PinML    forcePins;
      PinML    testPins;
      double   valFI;
      double   rngFI;
      double   rngMV;
      double   measVExp;
      double   clampVExp;
      double   tolerance;
    };
    
    const std::vector<ClampITestStruct> ClampITestStructs = {
      //forcePins  testPins          valFI  rngFI  rngMV measVExp  clampVExp tolerance
      {  "viah",   "pin1ah",            0.5,  0.5,    5,        5,      2,   1.122}, // 10 Ohms
      {  "viah",   "pin3ah",            0.5,  0.5,    5,        5,      2,   1.122}, // 10 Ohms
      {  "viah",   "pin4ah",           -0.5,  0.5,    5,       -5,     -2,   1.122}, // 10 Ohms
      {  "viah",   "pin2ah+pin4ah",    -0.5,  0.5,    5,       -5,     -2,   1.122}, // 10 Ohms
    }; 

    unsigned const cntMax(ClampITestStructs.size());
    unsigned cnt(0);
    for (const ClampITestStruct& testcase : ClampITestStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax 
          << ", Test Pins," << testcase.forcePins.GetName() << ", Clamped Pins," << testcase.testPins.GetName()
          << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI
          << ", rngMV, " << testcase.rngMV << ", measVExp, " << testcase.measVExp
          << ", clampVExp, " << testcase.clampVExp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testcase.forcePins, testcase.rngMV));
      VERBOSE(VI.SetClampsV(testcase.forcePins, testcase.rngMV, -testcase.rngMV));
      double clampValue((testcase.clampVExp > 0)?testcase.clampVExp:-testcase.clampVExp);
      VERBOSE(VI.SetClampsV(testcase.testPins, clampValue, -clampValue));
      VERBOSE(VI.ForceI(testcase.forcePins, testcase.valFI, testcase.rngFI));
      VERBOSE(TIME.Wait(50_msec)); // forceI settling

      FloatM1D measureRes;
      FloatM1D measureExpected(testcase.forcePins.GetNumPins(), testcase.measVExp);
      for (int i(0); i < testcase.testPins.GetNumPins(); ++i)
        measureExpected.SetValue(testcase.forcePins.Find(testcase.testPins[i]), testcase.clampVExp);

      VERBOSE(VI.MeasureVAverage(testcase.forcePins, measureRes, measureExpected));
      VERBOSE_CHECK_CLOSE(testcase.forcePins, measureExpected, measureRes, testcase.tolerance);

    }
    VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(viah));
  }

  {subTestHeader("ClampV change rails");
    VERBOSE_CHECK_EQUAL(viah, true, VI.GetAutoRailsState(viah));
    VERBOSE_CHECK_EQUAL(viah, VI_RAILS_BALANCED, VI.GetRailsMode(viah));//Returns Ballanced in automatic mode
    VERBOSE(VI.SetClampsV(viah, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN));
    VERBOSE_CHECK_EQUAL(viah, true, VI.GetAutoRailsState(viah));
    if (isAllPinsFPVI(viah))
      VERBOSE_CHECK_EQUAL(viah, VI_RAILS_POSITIVE, VI.GetRailsMode(viah));//Clamps does not update the rails chache FPVIx 

    VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE_CHECK_EQUAL(viah, false, VI.GetAutoRailsState(viah));
    VERBOSE(VI.SetClampsV(viah, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN));
    VERBOSE_CHECK_EQUAL(viah, VI_RAILS_BALANCED, VI.GetRailsMode(viah));//Clamps does not change rails when in manual mode
    VERBOSE(VI.EnableAutomaticRails(viah));
  }
  
  // restore pins back to their defaults
  VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
  VERBOSE(VI.ForceI(testPins, FPVI_FV_DEF, FPVI_IRANGE_DEF)); 
  VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
  VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
}

TEST(TestForceV)
{
  PrintTestName();
  std::ostringstream stm;
  const PinML testPins("vidh");
  const double vidhResistor(1e5);  // 100 KOhms
  struct FVMVTest {
    double   valFV; // force V value
    double   rngFV; // FV range
    double   rngMV; // MV range
    double   rngMI; // MI range
    double   valMVexp;
    double   valMIexp; //ClampI
  };

  std::vector<FVMVTest> FVMVTests = {
    // valFV  rngFV  rngMV  rngMI  valMVexp valMIexp
    {    1.3,   1.3,   2.5,  5e-5,   1.3   ,  1.1e-5},
    {   -1.3,  -1.3,   2.5,  5e-5,  -1.3   , -0.9e-5},
    {    4.9,   4.9,     5,  5e-5,   4.9   ,  4.2e-5},
    {   -4.9,  -4.9,     5,  5e-5,  -4.9   , -4.0e-5},
    {    9.9,   9.9,    10,  5e-4,   9.9   ,  9.5e-5},
    {   -9.9,  -9.9,    10,  5e-4,  -9.9   , -9.4e-5},
    {   24.9,  24.9,    25,  5e-4,   24.9  ,  2.4e-4},
    {  -24.9, -24.9,    25,  5e-4,  -24.9  , -2.3e-4},
    {   45.0,  45.0,    60,  5e-3,   45.0  ,  4.3e-4},
    {  -45.0, -45.0,    60,  5e-3,  -45.0  , -4.2e-4},
  };

  subTestHeader("ForceV(pins, Vforce)");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    int const cntMax(FVMVTests.size());
    unsigned cnt(0);
    for (FVMVTest const &testcase : FVMVTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngMV," << testcase.rngMV << ", valMVexp," << testcase.valMVexp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
      VERBOSE(VI.SetClampsI(testPins, testcase.rngMI, -testcase.rngMI));
      VERBOSE(VI.ForceV(testPins, testcase.valFV));

      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
      VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("ForceV(pins, Vforce) with site loop");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    int const numPins(testPins.GetNumPins());
    Sites savedSites = ActiveSites;
    unsigned cnt(0);
    int const cntMax(savedSites.GetNumSites() * FVMVTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE const site(*sItr);
      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE" << site
            << ", valFV," << testcase.valFV
            << ", rngMV," << testcase.rngMV
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
        VERBOSE(VI.SetClampsI(testPins, testcase.rngMI, -testcase.rngMI));
        VERBOSE(VI.ForceV(testPins, testcase.valFV));

        FloatM result(0.0);
        result[site] = testcase.valMVexp;
        FloatM1D expMvM1D(numPins, result);
        FloatM1D measureRes;
        VERBOSE(VI.MeasureVAverage(testPins, measureRes, expMvM1D));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_CLOSE(testPins, expMvM1D, measureRes, expMvM1D * PRECISION);
      }
    }

    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("ForceV(pins, Vforce, Vrange)");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    unsigned cnt(0);
    int const cntMax(FVMVTests.size());
    for (FVMVTest const &testcase : FVMVTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMV," << testcase.rngMV
          << ", valMVexp," << testcase.valMVexp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
      VERBOSE(VI.SetClampsI(testPins, testcase.rngMI, -testcase.rngMI));
      VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
      VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("ForceV(pins, Vforce, Vrange) with site loop");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    Sites savedSites = ActiveSites;
    int const numPins(testPins.GetNumPins());
    unsigned cnt(0);
    int const cntMax(savedSites.GetNumSites() * FVMVTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE const site(*sItr);
      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE_" << site
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
        VERBOSE(VI.SetClampsI(testPins, testcase.rngMI, -testcase.rngMI));
        VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

        FloatM result(0.0);
        result[site] = testcase.valMVexp;
        FloatM1D expMvM1D(numPins, result);
        FloatM1D measureRes;
        VERBOSE(VI.MeasureVAverage(testPins, measureRes, expMvM1D));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_CLOSE(testPins, expMvM1D, measureRes, expMvM1D * PRECISION);
      }
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampValue)");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    unsigned cnt(0);
    int const cntMax(FVMVTests.size());
    for (FVMVTest const &testcase : FVMVTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
          << ", valMVexp," << testcase.valMVexp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
      VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, testcase.rngMI));

      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
      VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampValue) with site loop");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    Sites savedSites = ActiveSites;
    int const numPins(testPins.GetNumPins());
    unsigned cnt(0);
    int const cntMax(savedSites.GetNumSites() * FVMVTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE const site(*sItr);
      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE_" << site
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, testcase.rngMI));

        FloatM result(0.0);
        result[site] = testcase.valMVexp;
        FloatM1D expMvM1D(numPins, result);
        FloatM1D measureRes;
        VERBOSE(VI.MeasureVAverage(testPins, measureRes, expMvM1D));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_CLOSE(testPins, expMvM1D, measureRes, expMvM1D * PRECISION);
      }
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue)");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    unsigned cnt(0);
    int const cntMax(FVMVTests.size());
    for (FVMVTest const &testcase : FVMVTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
          << ", valMVexp," << testcase.valMVexp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
      VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, testcase.rngMI, -testcase.rngMI));

      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
      VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue) with site loop");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    Sites savedSites = ActiveSites;
    int const numPins(testPins.GetNumPins());
    unsigned cnt(0);
    int const cntMax(savedSites.GetNumSites() * FVMVTests.size());
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE const site(*sItr);
      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE_" << site
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        RunTime.SetActiveSites(site);
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, testcase.rngMI, -testcase.rngMI));

        FloatM result(0.0);
        result[site] = testcase.valMVexp;
        FloatM1D expMvM1D(numPins, result);
        FloatM1D measureRes;
        VERBOSE(VI.MeasureVAverage(testPins, measureRes, expMvM1D));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_CLOSE(testPins, expMvM1D, measureRes, expMvM1D * PRECISION);
      }
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, MeasRange, ClampMaxValue, ClampMinValue, ForceControl)");
  {
    std::vector<VIForceControlS> const forceControls { VI_FORCE_APPLY, VI_FORCE_REMOVE, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_DISABLE };
    constexpr int invalidMeasValue(-1);
    VERBOSE(VI.SetInvalidMeasureValue(testPins, invalidMeasValue));

    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    unsigned cnt(0);
    int const cntMax(FVMVTests.size() * forceControls.size());
    for (auto const &testcase : FVMVTests) {
      for (auto const &forceControl : forceControls) {
        VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(testPins, VI_GATE_ON));

        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName()
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
            << ", forceControl," << forceControl
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, testcase.rngMI, testcase.rngMI, -testcase.rngMI, forceControl));

        FloatM1D measureRes;
        if ((forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_CONNECT || forceControl == VI_FORCE_ENABLE)) {
          VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
          VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
        }
        else {
          // current should be 0A 
          VERBOSE(VI.MeasureIAverage(testPins, measureRes, invalidMeasValue));
          VERBOSE_CHECK_CLOSE(testPins, invalidMeasValue, measureRes, PRECISION);
        }
      }
    }
    
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("ForceV with Clamp constraint");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    for (FVMVTest const &testcase : FVMVTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << testPins.GetName()
          << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
          << ", rngMV," << testcase.rngMV << ", rngMI," << testcase.rngMI
          << ", valMVexp," << testcase.valMVexp << ", valMIexp," << testcase.valMIexp;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngMI));
      const double clampI(fabs(testcase.valMIexp)); 
      VERBOSE(VI.Force(testPins, VI_FORCE_V, testcase.valFV, testcase.rngFV, clampI));
      if (std::fabs(testcase.valFV) > FPVI_RAILSV_BAL_MAX) VERBOSE(TIME.Wait(15_msec));  // wait for rails setting
      FloatM1D measureRes;
      double valMIAfterClampsexp(clampI <= fabs(testcase.valFV / vidhResistor) ? testcase.valMIexp : (testcase.valFV / vidhResistor));
      double valMVAfterClampsexp(valMIAfterClampsexp * vidhResistor);

      VERBOSE(VI.MeasureVAverage(testPins, measureRes, valMVAfterClampsexp));
      VERBOSE_CHECK_CLOSE(testPins, valMVAfterClampsexp, measureRes, valMVAfterClampsexp * PRECISION);

      VERBOSE(VI.MeasureIAverage(testPins, measureRes, valMIAfterClampsexp));
      VERBOSE_CHECK_CLOSE(testPins, valMIAfterClampsexp, measureRes, valMIAfterClampsexp * PRECISION);
    }

    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FV_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("ForceV with auto rails mode");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    VERBOSE(VI.EnableAutomaticRails(testPins));

    FloatM1D measureRes;
    VERBOSE(VI.ForceV(testPins, FPVI_RAILSV_NEG_MIN));
    VERBOSE(VI.MeasureVAverage(testPins, measureRes, FPVI_RAILSV_NEG_MIN));
    VERBOSE_CHECK_CLOSE(testPins, FPVI_RAILSV_NEG_MIN, measureRes, FPVI_RAILSV_NEG_MIN * PRECISION);

    VERBOSE(VI.ForceV(testPins, FPVI_RAILSV_BAL_MAX));
    VERBOSE(VI.MeasureVAverage(testPins, measureRes, FPVI_RAILSV_BAL_MAX));
    VERBOSE_CHECK_CLOSE(testPins, FPVI_RAILSV_BAL_MAX, measureRes, FPVI_RAILSV_BAL_MAX * PRECISION);

    VERBOSE(VI.ForceV(testPins, FPVI_RAILSV_POS_MAX));
    VERBOSE(VI.MeasureVAverage(testPins, measureRes, FPVI_RAILSV_POS_MAX));
    VERBOSE_CHECK_CLOSE(testPins, FPVI_RAILSV_POS_MAX, measureRes, FPVI_RAILSV_POS_MAX * PRECISION);

    //restore
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.SetRailsV(testPins, 0, 0, VI_RAILS_BALANCED));
    VERBOSE(VI.EnableAutomaticRails(testPins));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
  }
}

TEST(TestForceI)
{
  PrintTestName();
  std::ostringstream stm;
  struct FIMVITestStruct {
    PinML    testPins;
    double   valFI; // force I value
    double   rngFI; // FI range
    double   rngMV; // MV range
    double   posCV; // positive clamp V
    double   negCV; // negative clamp V
    double   resistor;
  };

  std::vector<FIMVITestStruct> FIMVITestStructs {
  //   pins   valFI   rngFI   rngMV   posCV   negCV   resistor
    {"vidh",   4e-6,   5e-6,      1,      1,     -1,     100e3},
    {"vidh",  40e-6,  50e-6,      5,      5,     -5,     100e3},
    {"vidh", 100e-6, 500e-6,     25,     25,    -25,     100e3},
    {"vidh", 400e-6, 500e-6,     50,     50,     -1,     100e3},
 
    {"viah",   4e-3,   5e-3,      1,      1,     -1,        10},
    {"viah",   4e-2,   5e-2,      1,      1,     -1,        10},
    {"viah",    0.4,    0.5,      5,      5,     -5,        10},
    {"viah",   0.75,      5,     10,     10,    -10,        10},
  };

  auto testForceIMeasureVI = [&](std::function<void(const PinML&, double, double, double, double, double)> target) {
    unsigned const cntMax(FIMVITestStructs.size());
    unsigned cnt(0);
    for (const auto& testcase : FIMVITestStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testcase.testPins.GetName()
          << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI << ", rngMV, " << testcase.rngMV
          << ", posCV, " << testcase.posCV << ", negCV, " << testcase.negCV << ", resistor, " << testcase.resistor;
      subTestHeader(stm.str(), 3);
      if (testcase.posCV > 25) VERBOSE(VI.SetRailsV(testcase.testPins, testcase.posCV, -1));
      VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.SetMeasureVRange(testcase.testPins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetClampsV(testcase.testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(testcase.testPins, FPVI_FI_DEF));
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));

      VERBOSE(VI.SetMeasureSamples(testcase.testPins, 10));
      VERBOSE(VI.SetMeasureVRange(testcase.testPins, testcase.rngMV));

      target(testcase.testPins, testcase.valFI, testcase.rngFI, testcase.rngMV, testcase.posCV, testcase.negCV);
      
      VERBOSE(TIME.Wait(5_msec)); // forceI settling

      double expV(testcase.valFI * testcase.resistor);
      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(testcase.testPins, measureRes, expV));
      VERBOSE_CHECK_CLOSE(testcase.testPins, expV, measureRes, expV * PRECISION);

      VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, testcase.valFI));
      VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.valFI, measureRes, testcase.valFI * PRECISION);
      
      // restore pins back to their defaults
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testcase.testPins));
      VERBOSE(VI.ForceI(testcase.testPins, FPVI_FI_DEF));
      VERBOSE(VI.ClearMeasurements(testcase.testPins));
      VERBOSE(VI.SetMeasureSamples(testcase.testPins, FPVI_MEASURE_SAMPLES_DEF));
    }
  };

  auto testForceIMeasureVIWithSiteLoop = [&](std::function<void(const PinML&, double, double, double, double, double)> target) {
    unsigned const cntMax(FIMVITestStructs.size() * ActiveSites.GetNumSites());
    unsigned cnt(0);
    Sites savedSites = ActiveSites;
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      for (const auto& testcase : FIMVITestStructs) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testcase.testPins.GetName() << ", SITE_" << *sItr
          << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI << ", rngMV, " << testcase.rngMV
          << ", posCV, " << testcase.posCV << ", negCV, " << testcase.negCV << ", resistor, " << testcase.resistor;
        subTestHeader(stm.str(), 3);
        if (testcase.posCV > 25) VERBOSE(VI.SetRailsV(testcase.testPins, testcase.posCV, -1));
        VERBOSE(VI.SetMeasureSamples(testcase.testPins, 10));
        VERBOSE(VI.ForceV(testcase.testPins, FPVI_FV_DEF));
        VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));

        RunTime.SetActiveSites(*sItr);
        
        target(testcase.testPins, testcase.valFI, testcase.rngFI, testcase.rngMV, testcase.posCV, testcase.negCV);

        VERBOSE(TIME.Wait(5_msec)); // forceI settling

        FloatM result(0.0);
        result[*sItr] = testcase.valFI * testcase.resistor;
        FloatM1D expMvM1D(testcase.testPins.GetNumPins(), result);
        FloatM1D measureResV, measureResI;
        VERBOSE(VI.MeasureVAverage(testcase.testPins, measureResV, expMvM1D));
        result[*sItr] = testcase.valFI;
        FloatM1D expMiM1D(testcase.testPins.GetNumPins(), result);
        VERBOSE(VI.MeasureIAverage(testcase.testPins, measureResI, expMiM1D));
        RunTime.SetActiveSites(savedSites);
        VERBOSE_CHECK_CLOSE(testcase.testPins, expMvM1D, measureResV, expMvM1D * PRECISION);
        VERBOSE_CHECK_CLOSE(testcase.testPins, expMiM1D, measureResI, expMiM1D * PRECISION);

        // restore pins back to their defaults
        VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(testcase.testPins));
        VERBOSE(VI.ForceV(testcase.testPins, FPVI_FV_DEF));
        VERBOSE(VI.ClearMeasurements(testcase.testPins));
        VERBOSE(VI.SetMeasureSamples(testcase.testPins, FPVI_MEASURE_SAMPLES_DEF));
      }
    }
  };

  subTestHeader("ForceI(pins, Iforce)");
  {
    testForceIMeasureVI([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.SetClampsV(testPins, posCV, negCV));
      VERBOSE(VI.ForceI(testPins, valFI));
    });
  }

  subTestHeader("ForceI(pins, Iforce) with site loop");
  {
    testForceIMeasureVIWithSiteLoop([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.SetClampsV(testPins, posCV, negCV));
      VERBOSE(VI.ForceI(testPins, valFI));
    });
  }

  subTestHeader("ForceI(pins, Iforce, Irange)");
  {
    testForceIMeasureVI([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.SetClampsV(testPins, posCV, negCV));
      VERBOSE(VI.ForceI(testPins, valFI, rngFI));
    });
  }

  subTestHeader("ForceI(pins, Iforce, Irange) with site loop");
  {
    testForceIMeasureVIWithSiteLoop([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.SetClampsV(testPins, posCV, negCV));
      VERBOSE(VI.ForceI(testPins, valFI, rngFI));
    });
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampValue)");
  {
    testForceIMeasureVI([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      if (posCV > FPVI_RAILSV_BAL_MAX) { // The negative clamps will be set to minus positive clamps which is not allowed when the value > 25V
        VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV, negCV));
      }
      else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV));
      }
    });
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampValue) with site loop");
  {
    testForceIMeasureVIWithSiteLoop([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      if (posCV > FPVI_RAILSV_BAL_MAX) { // The negative clamps will be set to minus positive clamps which is not allowed when the value > 25V
        VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV, negCV));
      }
      else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV));
      }
    });
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue)");
  {
    testForceIMeasureVI([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV, negCV));
    });
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue) with site loop");
  {
    testForceIMeasureVIWithSiteLoop([](const PinML& testPins, double valFI, double rngFI, double rngMV, double posCV, double negCV) {
      VERBOSE(VI.SetMeasureVRange(testPins, rngMV));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, valFI, rngFI, posCV, negCV));
    });
  }

  subTestHeader("Force(pins, ForceType, ForceValue, ForceRange, MeasRange, ClampMaxValue, ClampMinValue, ForceControl)");
  {
    std::vector<VI_FORCE_CONTROL> const forceControls { VI_FORCE_APPLY, VI_FORCE_REMOVE, VI_FORCE_CONNECT, VI_FORCE_ENABLE, VI_FORCE_DISABLE };
    constexpr int invalidMeasValue(-1);
    unsigned const cntMax(FIMVITestStructs.size() * forceControls.size());
    unsigned cnt(0);
    for (const auto& testcase : FIMVITestStructs) {
      for (const VI_FORCE_CONTROL forceControl : forceControls) {
        VERBOSE(VI.SetInvalidMeasureValue(testcase.testPins, invalidMeasValue));
        VERBOSE(VI.ForceV(testcase.testPins, FPVI_FV_DEF));
        VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));

        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins
            << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI
            << ", rngMV, " << testcase.rngMV
            << ", posCV, " << testcase.posCV
            << ", negCV, " << testcase.negCV
            << ", forceControl, " << VIForceControlS(forceControl)
            << ", resistor, " << testcase.resistor;
        subTestHeader(stm.str(), 3);
        if (testcase.posCV > 25) VERBOSE(VI.SetRailsV(testcase.testPins, testcase.posCV, -1));

        VERBOSE(VI.SetMeasureSamples(testcase.testPins, 10));
        VERBOSE(VI.SetMeasureVRange(testcase.testPins, testcase.rngMV));
        VERBOSE(VI.Force(testcase.testPins, VI_FORCE_I, testcase.valFI, testcase.rngFI, testcase.rngMV, testcase.posCV, testcase.negCV, forceControl));

        VERBOSE(TIME.Wait(5_msec)); // forceI settling
        FloatM1D measureRes;
        if (forceControl == VI_FORCE_APPLY || forceControl == VI_FORCE_CONNECT || forceControl == VI_FORCE_ENABLE) {
          double expV(testcase.valFI * testcase.resistor);
          VERBOSE(VI.MeasureVAverage(testcase.testPins, measureRes, expV));
          VERBOSE_CHECK_CLOSE(testcase.testPins, expV, measureRes, expV * PRECISION);
          VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, testcase.valFI));
          VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.valFI, measureRes, testcase.valFI * PRECISION);
        }
        else {
          // current should be 0A 
          VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, invalidMeasValue));
          VERBOSE_CHECK_CLOSE(testcase.testPins, invalidMeasValue, measureRes, PRECISION);
          VERBOSE(VI.MeasureVAverage(testcase.testPins, measureRes, invalidMeasValue));
          VERBOSE_CHECK_CLOSE(testcase.testPins, invalidMeasValue, measureRes, PRECISION);
        }

        // restore pins back to their defaults
        VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(testcase.testPins));
        VERBOSE(VI.ForceV(testcase.testPins, FPVI_FV_DEF));
        VERBOSE(VI.ClearMeasurements(testcase.testPins));
        VERBOSE(VI.SetMeasureSamples(testcase.testPins, FPVI_MEASURE_SAMPLES_DEF));
      }
    }
  }

  subTestHeader("ForceI with Clamp constraint");
  {
    std::vector<FIMVITestStruct> FIMVIWithClampTestStructs {
    //   pins   valFI   rngFI   rngMV   posCV   negCV   resistor
      {"vidh",  40e-6,  50e-6,      5,      5,     -5,     100e3},
      {"vidh", 100e-6, 500e-6,     25,     25,    -25,     100e3},
      {"vidh", 400e-6, 500e-6,     50,     50,     -1,     100e3},
      {"viah",    0.4,    0.5,      5,      5,     -5,        10},
      {"viah",   0.75,      5,     10,     10,    -10,        10},
    };

    unsigned const cntMax(FIMVIWithClampTestStructs.size());
    unsigned cnt(0);
    for (const auto& testcase : FIMVIWithClampTestStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins
          << ", valFI, " << testcase.valFI << ", rngFI, " << testcase.rngFI
          << ", rngMV, " << testcase.rngMV
          << ", posCV, " << testcase.posCV
          << ", negCV, " << testcase.negCV
          << ", resistor, " << testcase.resistor;
      subTestHeader(stm.str(), 3);
      VERBOSE(VI.ForceV(testcase.testPins, FPVI_FV_DEF));
      if (testcase.posCV > FPVI_RAILSV_BAL_MAX) {
        VERBOSE(VI.SetRailsV(testcase.testPins, testcase.posCV, testcase.negCV));
        VERBOSE(VI.EnableAutomaticRails(testcase.testPins));
        VERBOSE(VI.Wait(testcase.testPins));
      }
      VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));

      VERBOSE(VI.SetMeasureVRange(testcase.testPins, testcase.rngMV));
      const double posClampV(testcase.valFI * testcase.resistor * 0.85); // clamp voltage at 85%; when the Vclamps value getting smaller, the deviation would get bigger, so do not use the value smaller around than 3V. root cause: clampV only has one range
      if (posClampV > FPVI_RAILSV_BAL_MAX) { // The negative clamps will be set to minus (positive clamps) which is not allowed when the value > 25V
        VERBOSE(VI.Force(testcase.testPins, VI_FORCE_I, testcase.valFI, testcase.rngFI, posClampV, testcase.negCV));
      }
      else{
        VERBOSE(VI.Force(testcase.testPins, VI_FORCE_I, testcase.valFI, testcase.rngFI, posClampV));
      }
      VERBOSE(TIME.Wait(6_msec)); // forceI settling

      FloatM1D measureRes;
      double valMVAfterClampsexp(posClampV);
      double valMIAfterClampsexp(posClampV / testcase.resistor);

      VERBOSE(VI.MeasureVAverage(testcase.testPins, measureRes, valMVAfterClampsexp));
      VERBOSE_CHECK_CLOSE(testcase.testPins, valMVAfterClampsexp, measureRes, valMVAfterClampsexp * PRECISION);

      VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, valMIAfterClampsexp));
      VERBOSE_CHECK_CLOSE(testcase.testPins, valMIAfterClampsexp, measureRes, valMIAfterClampsexp * PRECISION);

      // restore pins back to their defaults
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testcase.testPins));
      VERBOSE(VI.Force(testcase.testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(testcase.testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_MVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(VI.ClearMeasurements(testcase.testPins));
      VERBOSE(VI.SetMeasureSamples(testcase.testPins, FPVI_MEASURE_SAMPLES_DEF));
    }
  }
}

TEST(TestDCTEST)
{
  PrintTestName();

  struct DCTest {
    VIForceTypeS const forceType;
    double const forceValue;
    double const forceRange;
    VIMeasureTypeS const measureType;
    double const expResult;
    double const measRange;
    double const clampMax;
    double const clampMin;
    double const hiLim;
    double const loLim;
    MeasureMethodS const measMethod;
    OptimizationMethodS const optMethod;
    VIConnectSequenceS const sequence;
    double const settleDly;
    double const measDly;
    unsigned const numAvgSamp;
  };

  subTestHeader("DCTEST with Setup (SV)");
  {
    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, measureType,  expResult,    measRange, clampMax, clampMin, hiLim,  loLim,   measMethod,       optMethod,             sequence,    settleDly, measDly, numAvgSamp
      {VI_FORCE_V,  1.0,       20.0,       VI_MEASURE_V, 1.0,           20.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMV
      {VI_FORCE_V,  2.0,       20.0,       VI_MEASURE_V, 2.0,           20.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_V,  3.0,       20.0,       VI_MEASURE_V, 3.0,           20.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_V,  4.0,       20.0,       VI_MEASURE_V, 4.0,           20.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_V,  1.0,       20.0,       VI_MEASURE_I, 1.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FVMI
      {VI_FORCE_V,  2.0,       20.0,       VI_MEASURE_I, 2.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_V,  3.0,       20.0,       VI_MEASURE_I, 3.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_V,  4.0,       20.0,       VI_MEASURE_I, 4.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  1e-6,     100e-6,      VI_MEASURE_V, 1e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMV
      {VI_FORCE_I,  2e-6,     100e-6,      VI_MEASURE_V, 2e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  3e-6,     100e-6,      VI_MEASURE_V, 3e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  4e-6,     100e-6,      VI_MEASURE_V, 4e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  1e-6,     100e-6,      VI_MEASURE_I, 1e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20}, // FIMI
      {VI_FORCE_I,  2e-6,     100e-6,      VI_MEASURE_I, 2e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  3e-6,     100e-6,      VI_MEASURE_I, 3e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
      {VI_FORCE_I,  4e-6,     100e-6,      VI_MEASURE_I, 4e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 10e-3,     100e-6,  20},
    };

    const PinML testPins("pin1dh");

    std::ostringstream stm;
    unsigned idx(0);
    unsigned const numCases(testsDCTest.size());
    for (auto const &test : testsDCTest) {
      stm.str(""); stm.clear();
      stm<<"Subtest "<<(++idx)<<"/"<<numCases<<", "<<testPins.GetName()<<", DCTEST Measure, forceType,"<<test.forceType<< ", forceValue,"<<test.forceValue<<", forceRange,"<<test.forceRange
      <<", measureType,"<<test.measureType<<", expResult,"<<test.expResult<<", measRange,"<<test.measRange<<", clampMax,"<<test.clampMax<<", clampMin,"<<test.clampMin;
      subTestHeader(stm.str(), 3);

      // config, connect, and gate on
      VERBOSE(VI.Wait(testPins));
      if (test.forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
      else {
        VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(testPins, FPVI_FI_DEF));
      }
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));

      // setup and start measure
      const FloatM1D simValueM1D(testPins.GetNumPins(), test.expResult);
      FloatM1D resultM1D;
      VERBOSE(DCTEST.Setup(testPins, test.forceType, test.forceValue, test.forceRange, test.measureType, test.measRange, test.clampMax, test.clampMin, test.hiLim, test.loLim));
      VERBOSE(DCTEST.Measure(testPins, test.measMethod, test.optMethod, test.sequence, test.settleDly, test.measDly, test.numAvgSamp, resultM1D, simValueM1D));

      // check meas results
      VERBOSE_CHECK_CLOSE(testPins, test.expResult, resultM1D, test.expResult * PRECISION);

      // reset to default
      if (test.forceType == VI_FORCE_I)
        VERBOSE(VI.ForceI(testPins, FPVI_FI_DEF));
      VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.InitializeMeasure(testPins));
    }
  }

  subTestHeader("DCTEST without Setup (c-type)");
  {
    std::vector<DCTest> const testsDCTest {
      //forceType, forceValue, forceRange, measureType,  expResult,    measRange, clampMax, clampMin, hiLim,  loLim,   measMethod,       optMethod,                              sequence,    settleDly, measDly, numAvgSamp
      {VI_FORCE_V,  1.0,        2.5,       VI_MEASURE_V, 1.0,           2.5,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_CONNECT_BEFORE        , 1e-3,     100e-6,  20}, // FVMV
      {VI_FORCE_V,  2.0,        2.5,       VI_MEASURE_V, 2.0,           2.5,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_CONNECT_BEFORE        , 1e-3,     100e-6,  20},
      {VI_FORCE_V,  3.0,        5.0,       VI_MEASURE_V, 3.0,           5.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_CONNECT_BEFORE        , 1e-3,     100e-6,  20},
      {VI_FORCE_V,  4.0,        5.0,       VI_MEASURE_V, 4.0,           5.0,     1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_CONNECT_BEFORE        , 1e-3,     100e-6,  20},
      {VI_FORCE_V,  1.0,        2.5,       VI_MEASURE_I, 1.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_NO_CONNECT            , 1e-3,     100e-6,  20}, // FVMI
      {VI_FORCE_V,  2.0,        2.5,       VI_MEASURE_I, 2.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_NO_CONNECT            , 1e-3,     100e-6,  20},
      {VI_FORCE_V,  3.0,        5.0,       VI_MEASURE_I, 3.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_NO_CONNECT            , 1e-3,     100e-6,  20},
      {VI_FORCE_V,  4.0,        5.0,       VI_MEASURE_I, 4.0 / 100e3,    1e-3,    1.0,     -1.0,      100e-3, -100e-3, MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_NO_CONNECT            , 1e-3,     100e-6,  20},
      {VI_FORCE_I,  1e-6,      5e-6,      VI_MEASURE_V, 1e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_DISCONNECT_AFTER      , 1e-3,     100e-6,  20}, // FIMV
      {VI_FORCE_I,  2e-6,      5e-6,      VI_MEASURE_V, 2e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_DISCONNECT_AFTER      , 1e-3,     100e-6,  20},
      {VI_FORCE_I,  3e-6,      5e-6,      VI_MEASURE_V, 3e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_DISCONNECT_AFTER      , 1e-3,     100e-6,  20},
      {VI_FORCE_I,  4e-6,      5e-6,      VI_MEASURE_V, 4e-6 * 100e3,  20.0,     5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_DISCONNECT_AFTER      , 1e-3,     100e-6,  20},
      {VI_FORCE_I,  1e-6,      5e-6,      VI_MEASURE_I, 1e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,    VI_CONNECT_AND_DISCONNECT, 1e-3,     100e-6,  20}, // FIMI
      {VI_FORCE_I,  2e-6,      5e-6,      VI_MEASURE_I, 2e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_SPEED,    VI_CONNECT_AND_DISCONNECT, 1e-3,     100e-6,  20},
      {VI_FORCE_I,  3e-6,      5e-6,      VI_MEASURE_I, 3e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_PARALLEL, OPTIMIZE_FOR_ACCURACY, VI_CONNECT_AND_DISCONNECT, 1e-3,     100e-6,  20},
      {VI_FORCE_I,  4e-6,      5e-6,      VI_MEASURE_I, 4e-6,         100e-6,    5.0,     -5.0,        5.0,    -5.0,  MEASURE_SERIAL,   OPTIMIZE_FOR_ACCURACY, VI_CONNECT_AND_DISCONNECT, 1e-3,     100e-6,  20},
    };

    const PinML testPins("pin1dh");

    std::ostringstream stm;
    unsigned idx(0);
    unsigned const numCases(testsDCTest.size());
    for (auto const &test : testsDCTest) {
      stm.str(""); stm.clear();
      stm<<"Subtest "<<(++idx)<<"/"<<numCases<<", "<<testPins.GetName()<<", DCTEST Measure, forceType,"<<test.forceType<< ", forceValue,"<<test.forceValue<<", forceRange,"<<test.forceRange
      <<", measureType,"<<test.measureType<<", expResult,"<<test.expResult<<", measRange,"<<test.measRange<<", clampMax,"<<test.clampMax<<", clampMin,"<<test.clampMin<<", settleDly,"<<test.settleDly<<", measDelay,"<<test.measDly;
      subTestHeader(stm.str(), 3);

      // config, connect, and gate on
      VERBOSE(VI.Wait(testPins));
      VERBOSE(VI.SetMeasureDelay(testPins, test.measDly));
      if (test.forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
      else {
        VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(testPins, FPVI_FI_DEF));
      }
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));

      // setup and start measure
      const FloatM simValueM(test.expResult);
      FloatM1D resultM1D;

      // DCTEST.Measure(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue, MeasureType, MeasureRange, Samples, SettlingDelay, Sequence, Result, SimulatedValue)
      VERBOSE(DCTEST.Measure(testPins, test.forceType, test.forceValue, test.forceRange, test.clampMax, test.clampMin, test.measureType, test.measRange, test.numAvgSamp, test.settleDly, test.sequence, resultM1D, simValueM));

      // check meas results
      VERBOSE_CHECK_CLOSE(testPins, test.expResult, resultM1D, test.expResult * PRECISION);

      // reset to default
      if (test.forceType == VI_FORCE_I)
        VERBOSE(VI.ForceI(testPins, FPVI_FI_DEF));
      VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.InitializeMeasure(testPins));
    }
  }

  subTestHeader("DCTEST without Setup (c-type, ganged)");
  {
    struct GangedDCTest {
      PinML const masterPins;
      PinML const gangedPins;
      VIForceTypeS const forceType;
      double const forceValue;
      double const forceRange;
      VIMeasureTypeS const measureType;
      double const expResult;
      double const measRange;
      double const clampMax;
      double const clampMin;
      double const hiLim;
      double const loLim;
      MeasureMethodS const measMethod;
      OptimizationMethodS const optMethod;
      VIConnectSequenceS const sequence;
      double const settleDly;
      double const measDly;
      unsigned const numAvgSamp;
      int gangMultiplier;
      int stackMultiplier;
    };

    std::vector<GangedDCTest> const testsDCTest {
      // masterPins, gangedPins,        forceType,         forceValue,                forceRange,  measureType,   expResult,  measRange,       clampMax,        clampMin,
      //      hiLim,      loLim,       measMethod,          optMethod,                  sequence,    settleDly,     measDly, numAvgSamp, gangMultiplier, stackMultiplier,
      {    "pin1Bh",     "viBh",       VI_FORCE_V,                1.0,                       2.5, VI_MEASURE_V,         1.0,        2.5,            1.0,            -1.0,
             500e-3,    -500e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,         VI_CONNECT_BEFORE,         1e-3,      100e-6,         20,              4,               1 }, // FVMV, resistor = 10Ohm
      {    "pin1Bh",     "viBh",       VI_FORCE_I,               1e-3,                      5e-3, VI_MEASURE_I,        1e-3,       5e-3,            1.0,            -1.0,
                2.5,       -2.5, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_CONNECT_AND_DISCONNECT,         1e-3,      100e-6,        20,               4,               1 }, // FIMI, resistor = 10Ohm
      {    "pin1Ah",     "viah",       VI_FORCE_V,               20.0,                        25, VI_MEASURE_V,        20.0,         25,            1.0,            -1.0,
             500e-3,    -500e-3, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,         VI_CONNECT_BEFORE,         1e-3,      100e-6,         20,              1,               4 }, // FVMV, resistor = 4KOhm
    };

    std::ostringstream stm;
    unsigned idx(0);
    unsigned const numCases(testsDCTest.size());
    for (auto const &test : testsDCTest) {
      const PinML &masterPins(test.masterPins);
      const PinML &gangedPins(test.gangedPins);

      stm.str(""); stm.clear();
      stm << "Subtest " << (++idx) << "/" << numCases << ", " << masterPins.GetName() << ", DCTEST Measure"
        ", forceType," << test.forceType <<
        ", forceValue," << test.forceValue << 
        ", forceRange," << test.forceRange << 
        ", measureType," << test.measureType << 
        ", expResult," << test.expResult << 
        ", measRange," << test.measRange << 
        ", clampMax," << test.clampMax << 
        ", clampMin," << test.clampMin << 
        ", settleDly," << test.settleDly << 
        ", measDelay," << test.measDly << 
        ", gangMultiplier," << test.gangMultiplier << 
        ", stackMultiplier," << test.stackMultiplier;
      subTestHeader(stm.str(), 3);

      // config, connect, and gate on
      const bool isGanged(test.gangMultiplier != 1 || test.stackMultiplier != 1);
      if (isGanged) {
        VERBOSE(VI.SetConfig(masterPins, FPVI_VOLTAGE_MAX * test.stackMultiplier, FPVI_CURRENT_MAX * test.gangMultiplier));
      }
      VERBOSE(VI.Wait(masterPins));
      VERBOSE(VI.SetMeasureDelay(masterPins, test.measDly));
      if (test.forceType == VI_FORCE_V)
        VERBOSE(VI.ForceV(masterPins, FPVI_FV_DEF));
      else {
        VERBOSE(VI.SetClampsV(masterPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(masterPins, FPVI_FI_DEF));
      }
      VERBOSE(VI.Connect(masterPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(masterPins, VI_GATE_ON));

      // setup and start measure
      const FloatM simValueM(test.expResult);
      FloatM1D resultM1D;

      // DCTEST.Measure(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue, MeasureType, MeasureRange, Samples, SettlingDelay, Sequence, Result, SimulatedValue)
      VERBOSE(DCTEST.Measure(masterPins, test.forceType, test.forceValue, test.forceRange, test.clampMax, test.clampMin, test.measureType, test.measRange, test.numAvgSamp, test.settleDly, test.sequence, resultM1D, simValueM));

      // check meas results
      VERBOSE_CHECK_CLOSE(masterPins, test.expResult, resultM1D, test.expResult * PRECISION);

      // reset to default
      if (isGanged) {
        VERBOSE(VI.SetConfigIndependent(masterPins));
      }
      VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(viah));
      VERBOSE(VI.SetClampsV(viah, test.forceRange, test.forceRange > 25 ? -1 : -test.forceRange));
      if (test.forceType == VI_FORCE_I) {
        VERBOSE(VI.ForceI(viah, FPVI_FI_DEF));
      }
      VERBOSE(VI.ForceV(viah, FPVI_FV_DEF));
      VERBOSE(VI.Gate(viah, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Disconnect(viah));
      VERBOSE(VI.InitializeMeasure(viah));
    }
  }
}

TEST(TestMeasureVSamples)
{
  PrintTestName();
  std::ostringstream stm;
  const PinML testPins("vidh");
  struct FVMVTest {
    double   valFV; // force V value
    double   rngFV; // FV range
    double   rngMV; // MV range
    double   rngCI; // Clamp I range
    unsigned msamples; // measure number of samples
    double   mdelay;
    double   valMVexp;
  };

  std::vector<FVMVTest> FVMVTests = {
    // valFV  rngFV  rngMV  rngCI  msamples   mdelay  valMVexp
    {    0.9,   0.9,     1,  5e-5,        1,  3.33e-6,     0.9 },
    {   -1.3,  -1.3,   2.5,  5e-5,      250, 150.0e-6,    -1.3 },
    {    4.9,   4.9,     5,  5e-4,      500,  50.0e-6,     4.9 },
    {   -9.9,  -9.9,    10,  5e-4,     1500,  50.0e-6,    -9.9 },
    {   24.9,  24.9,    25,  5e-3,     2500,  25.0e-6,    24.9 },
    {  -45.0, -45.0,    60,  5e-3,     8192,  3.33e-6,   -45.0 },
  };

  subTestHeader("ForceV MeasureVSamples");
  {
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    unsigned const cntMax(measMethods.size() * FVMVTests.size());
    unsigned cnt(0);
    for (MeasureMethodS const &testMeasMethod : measMethods) {
      VERBOSE(VI.SetMeasureMethod(testMeasMethod));

      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", " << testMeasMethod
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        //TODO is this needed now? why complicating test? VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
        VERBOSE(VI.SetMeasureSamples(testPins, testcase.msamples));
        VERBOSE(VI.SetMeasureDelay(testPins, testcase.mdelay));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngCI));
        VERBOSE(VI.SetClampsI(testPins, testcase.rngCI, -testcase.rngCI));
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

        FloatM2D measureRes;
        VERBOSE(VI.MeasureVSamples(testPins, measureRes, testcase.valMVexp));
        VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
      }
    }
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }

  subTestHeader("ForceV MeasureVSamples with site loop");
  {
    VERBOSE(VI.SetInvalidMeasureValue(testPins, INVALID_MEASURE_VALUE));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    int const numPins(testPins.GetNumPins());
    unsigned const cntMax(ActiveSites.GetNumSites() * measMethods.size() * FVMVTests.size());
    unsigned cnt(0);
    for (MeasureMethodS const &testMeasMethod : measMethods) {
      VERBOSE(VI.SetMeasureMethod(testMeasMethod));
      Sites savedSites = ActiveSites;
      for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        SITE const site(*sItr);
        for (FVMVTest const &testcase : FVMVTests) {
          stm.str(""); stm.clear();
          stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE_" << site << ", " << testMeasMethod
              << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
              << ", rngMV," << testcase.rngMV << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
              << ", valMVexp," << testcase.valMVexp;
          subTestHeader(stm.str(), 3);

          RunTime.SetActiveSites(site);
          //TODO is this needed now? why complicating test? VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
          VERBOSE(VI.SetMeasureSamples(testPins, testcase.msamples));
          VERBOSE(VI.SetMeasureDelay(testPins, testcase.mdelay));
          VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngCI));
          VERBOSE(VI.SetClampsI(testPins, testcase.rngCI, -testcase.rngCI));
          VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
          VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

          FloatM result(0.0);
          result[site] = testcase.valMVexp;
          FloatM2D expMvM2D(numPins, testcase.msamples, result);
          FloatM2D measureRes;
          VERBOSE(VI.MeasureVSamples(testPins, measureRes, expMvM2D));
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_CLOSE(testPins, expMvM2D, measureRes, expMvM2D * PRECISION);
        }
      }
    }
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }

  subTestHeader("Valid value on first port invalid on subsequence ports");
  {
    PinML pins("viah+vidh");
    VERBOSE(VI.SetInvalidMeasureValue(pins, 0.987));
    VERBOSE(VI.ForceV(viah, FPVI_FV_DEF));
    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(viah, VI_GATE_ON));
    FloatM2D resultM2D, expectM2D(pins.GetNumPins(), 1, 0.987);
    VERBOSE(VI.MeasureVSamples(pins, resultM2D, FPVI_FV_DEF));
    
    for (int i(0); i < viah.GetNumPins(); ++i) {
      expectM2D.SetValue(i, 0, FPVI_FV_DEF);
    }
    VERBOSE_CHECK_CLOSE(pins, expectM2D, resultM2D, PRECISION);

    VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(viah));
    VERBOSE(VI.SetInvalidMeasureValue(viah, INVALID_MEASURE_VALUE));
  }

  subTestHeader("Mixed trigger and non-trigger pin for ADC busy");
  {
    const PinML triggeredPins("pin1ah+pin2ah");
    const PinML nonTriggerPins("pin3ah+pin4ah");

    UnitTestSetupObjects setupObjects("SyncTableBasic");
    VERBOSE(SYS.ConnectSyncRef(PinML("trigpin1"), SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.ConnectMeasureTrigger(nonTriggerPins, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.Gate(nonTriggerPins, VI_GATE_ON));
    VERBOSE(VI.StartMeasure(nonTriggerPins, VI_MEASURE_V, VI_MEASURE_AVERAGE));
    VERBOSE_CHECK_EQUAL(nonTriggerPins, true, VI.Wait(nonTriggerPins));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.SetMeasureSamples(triggeredPins, FPVI_MEASURE_SAMPLES_MIN));
    TIME.StartTimer();
    FloatM2D resultM2D;
    VERBOSE(VI.MeasureVSamples(triggeredPins, resultM2D, FloatM(UTL_VOID)));
    double duration(TIME.StopTimer());
    VERBOSE_CHECK(duration < FPVI_TIMEOUT_DEF);
    VERBOSE(VI.ClearMeasurements(triggeredPins + nonTriggerPins));
    VERBOSE(VI.DisconnectMeasureTrigger(nonTriggerPins, VI_TRIGGER_START));
    VERBOSE(VI.Gate(nonTriggerPins, VI_GATE_OFF_LOZ));
  }   
}

TEST(TestMeasureVAverage)
{
  PrintTestName();
  std::ostringstream stm;
  const PinML testPins("vidh");
  struct FVMVTest {
    double   valFV; // force V value
    double   rngFV; // FV range
    double   rngMV; // MV range
    double   rngCI; // Clamp I range
    unsigned msamples; // measure number of samples
    double   mdelay;
    double   valMVexp;
  };

  std::vector<FVMVTest> FVMVTests = {
    // valFV  rngFV  rngMV  rngCI  msamples  mdelay  valMVexp
    {   -0.9,  -0.9,     1,  5e-5,        1,  3.33e-6,    -0.9 },
    {    1.3,   1.3,   2.5,  5e-5,        5, 657.0e-6,     1.3 },
    {   -4.9,  -4.9,     5,  5e-4,      700,  50.0e-6,    -4.9 },
    {    9.9,   9.9,    10,  5e-4,      900,  50.0e-6,     9.9 },
    {  -24.9, -24.9,    25,  5e-3,     4000,  25.0e-6,   -24.9 },
    {   45.0,  45.0,    60,  5e-3,     5000,  25.0e-6,    45.0 },
  };

  subTestHeader("ForceV MeasureVAverage");
  {
    VERBOSE(VI.ForceV(testPins, 0));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    unsigned const cntMax(measMethods.size() * FVMVTests.size());
    unsigned cnt(0);
    for (MeasureMethodS const &testMeasMethod : measMethods) {
      VERBOSE(VI.SetMeasureMethod(testMeasMethod));

      for (FVMVTest const &testcase : FVMVTests) {
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", " << testMeasMethod
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMV," << testcase.rngMV << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
            << ", valMVexp," << testcase.valMVexp;
        subTestHeader(stm.str(), 3);

        //TODO is this needed now? why complicating test? VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
        VERBOSE(VI.SetMeasureSamples(testPins, testcase.msamples));
        VERBOSE(VI.SetMeasureDelay(testPins, testcase.mdelay));
        VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngCI));
        VERBOSE(VI.SetClampsI(testPins, testcase.rngCI, -testcase.rngCI));
        VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
        VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

        FloatM1D measureRes;
        VERBOSE(VI.MeasureVAverage(testPins, measureRes, testcase.valMVexp));
        VERBOSE_CHECK_CLOSE(testPins, testcase.valMVexp, measureRes, testcase.valMVexp * PRECISION);
      }
    }
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }

  subTestHeader("ForceV MeasureVAverage with site loop");
  {
    VERBOSE(VI.SetInvalidMeasureValue(testPins, INVALID_MEASURE_VALUE));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    int const numPins(testPins.GetNumPins());
    unsigned const cntMax(ActiveSites.GetNumSites() * measMethods.size() * FVMVTests.size());
    unsigned cnt(0);
    for (MeasureMethodS const &testMeasMethod : measMethods) {
      VERBOSE(VI.SetMeasureMethod(testMeasMethod));
      Sites savedSites = ActiveSites;
      for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        SITE const site(*sItr);
        for (FVMVTest const &testcase : FVMVTests) {
          stm.str(""); stm.clear();
          stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testPins.GetName() << ", SITE_" << site << ", " << testMeasMethod
              << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
              << ", rngMV," << testcase.rngMV << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
              << ", valMVexp," << testcase.valMVexp;
          subTestHeader(stm.str(), 3);

          RunTime.SetActiveSites(site);
          //TODO is this needed now? why complicating test? VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
          VERBOSE(VI.SetMeasureSamples(testPins, testcase.msamples));
          VERBOSE(VI.SetMeasureDelay(testPins, testcase.mdelay));
          VERBOSE(VI.SetMeasureIRange(testPins, testcase.rngCI));
          VERBOSE(VI.SetClampsI(testPins, testcase.rngCI, -testcase.rngCI));
          VERBOSE(VI.SetMeasureVRange(testPins, testcase.rngMV));
          VERBOSE(VI.ForceV(testPins, testcase.valFV, testcase.rngFV));

          FloatM result(0.0);
          result[site] = testcase.valMVexp;
          FloatM1D expMvM1D(numPins, result);
          FloatM1D measureRes;
          VERBOSE(VI.MeasureVAverage(testPins, measureRes, expMvM1D));
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_CLOSE(testPins, expMvM1D, measureRes, expMvM1D * PRECISION);
        }
      }
    }
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
  }

  subTestHeader("Valid value on first port invalid on subsequence ports");
  {
    PinML pins("viah+vidh");
    VERBOSE(VI.SetInvalidMeasureValue(pins, 0.987));
    VERBOSE(VI.ForceV(viah, FPVI_FV_DEF));
    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(viah, VI_GATE_ON));
    FloatM1D resultM1D, expectM1D(pins.GetNumPins(), 0.987);
    VERBOSE(VI.MeasureVAverage(pins, resultM1D, FPVI_FV_DEF));
    
    for (int i(0); i < viah.GetNumPins(); ++i) {
      expectM1D.SetValue(i, FPVI_FV_DEF);
    }
    VERBOSE_CHECK_CLOSE(pins, expectM1D, resultM1D, PRECISION);

    VERBOSE(VI.Gate(viah, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(viah));
    VERBOSE(VI.SetInvalidMeasureValue(viah, INVALID_MEASURE_VALUE));
  }

  subTestHeader("Mixed trigger and non-trigger pin for ADC busy");
  {
    const PinML triggeredPins("pin1ah+pin2ah");
    const PinML nonTriggerPins("pin3ah+pin4ah");

    UnitTestSetupObjects setupObjects("SyncTableBasic");
    VERBOSE(SYS.ConnectSyncRef(PinML("trigpin1"), SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.ConnectMeasureTrigger(nonTriggerPins, VI_TRIGGER_START, SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.Gate(nonTriggerPins, VI_GATE_ON));
    VERBOSE(VI.StartMeasure(nonTriggerPins, VI_MEASURE_V, VI_MEASURE_AVERAGE));
    VERBOSE_CHECK_EQUAL(nonTriggerPins, true, VI.Wait(nonTriggerPins));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.SetMeasureSamples(triggeredPins, FPVI_MEASURE_SAMPLES_MIN));
    TIME.StartTimer();
    FloatM1D resultM1D;
    VERBOSE(VI.MeasureVAverage(triggeredPins, resultM1D, FloatM(UTL_VOID)));
    double duration(TIME.StopTimer());
    VERBOSE_CHECK(duration < FPVI_TIMEOUT_DEF);
    VERBOSE(VI.ClearMeasurements(triggeredPins + nonTriggerPins));
    VERBOSE(VI.DisconnectMeasureTrigger(nonTriggerPins, VI_TRIGGER_START));
    VERBOSE(VI.Gate(nonTriggerPins, VI_GATE_OFF_LOZ));
  }
}

TEST(TestMeasureISamples)
{
  PrintTestName();
  std::ostringstream stm;
  struct FVMITest
  {
    PinML    testPins;
    double   valFV;
    double   rngFV;
    double   rngMI;
    unsigned msamples;
    double   mdelay;
    double   valMIexp;
    double   resistor;
  };
  
  std::vector<FVMITest> FVMITests = {
    // testPins  valFV  rngFV  rngMI  msamples    mdelay valMIexp  resistor
    {  "viah",     7.5,   10,     5,        1,  3.33e-6,    0.75,     10  }, // 10 Ohms
    {  "viah",       4,    5,   0.5,        5, 657.0e-6,     0.4,     10  },
    {  "viah",     0.4,  2.5,  5e-2,       20,   5.0e-6,    0.04,     10  },
    {  "viah",    0.04,  2.5,  5e-3,       50,  25.0e-6,   0.004,     10  },
    {  "vidh",     0.2,  2.5,  5e-6,       10,  25.0e-6,    2e-6,  100e3  }, // 100 KOhms
    {  "vidh",       2,  2.5,  5e-5,       15,   5.0e-6,    2e-5,  100e3  },
    {  "vidh",      20,   25,  5e-4,        1,  3.33e-6,    2e-4,  100e3  },
    {  "vidh",      40,   60,  5e-4,        5, 657.0e-6,    4e-4,  100e3  },
  };

  const PinML allPins("viah+vidh");

  subTestHeader("ForceV MeasureISamples");
  {  
    unsigned const cntMax(measMethods.size() * FVMITests.size());
    unsigned cnt(0);
    for (FVMITest const &testcase : FVMITests) {
      VERBOSE(VI.ForceV(testcase.testPins, 0));
      VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));
      for (const MeasureMethodS& testMeasMethod : measMethods) {
        VERBOSE(VI.SetMeasureMethod(testMeasMethod));
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName() << ", " << testMeasMethod
            << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
            << ", rngMI," << testcase.rngMI << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
            << ", valMIexp," << testcase.valMIexp;
        subTestHeader(stm.str(), 3);

        // VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
        VERBOSE(VI.SetMeasureSamples(testcase.testPins, testcase.msamples));
        VERBOSE(VI.SetMeasureDelay(testcase.testPins, testcase.mdelay));
        VERBOSE(VI.SetMeasureIRange(testcase.testPins, testcase.rngMI));
        VERBOSE(VI.SetClampsI(testcase.testPins, testcase.rngMI, -testcase.rngMI));
        VERBOSE(VI.ForceV(testcase.testPins, testcase.valFV, testcase.rngFV));
        TIME.Wait(0.01); //forceV settling

        FloatM2D measureRes;
        VERBOSE(VI.MeasureISamples(testcase.testPins, measureRes, testcase.valMIexp));
        VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.valMIexp, measureRes, testcase.valMIexp * PRECISION);
      }
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testcase.testPins));
    }

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(allPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(allPins));
    VERBOSE(VI.SetMeasureSamples(allPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(allPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }

  subTestHeader("ForceV MeasureISamples with site loop");
  {
    VERBOSE(VI.SetInvalidMeasureValue(viah, INVALID_MEASURE_VALUE));
    unsigned const cntMax(ActiveSites.GetNumSites() * measMethods.size() * FVMITests.size());
    unsigned cnt(0);
    for (FVMITest const &testcase : FVMITests) {
      Sites savedSites = ActiveSites;
      for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        for (MeasureMethodS const &testMeasMethod : measMethods) {
          stm.str(""); stm.clear();
          stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName() << ", " << testMeasMethod
              << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
              << ", rngMI," << testcase.rngMI << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
              << ", valMIexp," << testcase.valMIexp;
          subTestHeader(stm.str(), 3);
          VERBOSE(VI.ForceV(testcase.testPins, 0));
          VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
          VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));
          VERBOSE(VI.SetMeasureMethod(testMeasMethod));

          RunTime.SetActiveSites(*sItr);
          // VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
          VERBOSE(VI.SetMeasureSamples(testcase.testPins, testcase.msamples));
          VERBOSE(VI.SetMeasureDelay(testcase.testPins, testcase.mdelay));
          VERBOSE(VI.SetMeasureIRange(testcase.testPins, testcase.rngMI));
          VERBOSE(VI.SetClampsI(testcase.testPins, testcase.rngMI, -testcase.rngMI));
          VERBOSE(VI.ForceV(testcase.testPins, testcase.valFV, testcase.rngFV));

          FloatM result(0.0);
          result[*sItr] = testcase.valMIexp;
          FloatM2D expM2D(testcase.testPins.GetNumPins(), testcase.msamples, result);
          FloatM2D measureRes;
          VERBOSE(VI.MeasureISamples(testcase.testPins, measureRes, expM2D));
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_CLOSE(testcase.testPins, expM2D, measureRes, expM2D * PRECISION);
          VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
          VERBOSE(VI.Disconnect(testcase.testPins));
        }
      }
    }

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(allPins, FPVI_FV_DEF)); 
    VERBOSE(VI.ClearMeasurements(allPins));
    VERBOSE(VI.SetMeasureSamples(allPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(allPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.SetInvalidMeasureValue(allPins, UTL_FAIL_VALUE));
  }
}

TEST(TestMeasureIAverage)
{
  PrintTestName();
  std::ostringstream stm;
  struct FVMITest
  {
    PinML    testPins;
    double   valFV;
    double   rngFV;
    double   rngMI;
    unsigned msamples;
    double   mdelay;
    double   measIExp;
    double   resistor;
  };
  
  std::vector<FVMITest> FVMITests = {
    // testPins  valFV  rngFV  rngMI  msamples    mdelay measIExp  resistor
    {  "viah",     7.5,   10,     5,        1,  3.33e-6,    0.75,     10  }, // 10 Ohms
    {  "viah",       4,    5,   0.5,        5, 657.0e-6,     0.4,     10  },
    {  "viah",     0.4,  2.5,  5e-2,        7,   5.0e-6,    0.04,     10  },
    {  "viah",    0.04,  2.5,  5e-3,       15,  25.0e-6,   0.004,     10  },
    {  "vidh",     0.2,  2.5,  5e-6,       20,  25.0e-6,    2e-6,  100e3  }, // 100 KOhms
    {  "vidh",       2,  2.5,  5e-5,       10,   5.0e-6,    2e-5,  100e3  },
    {  "vidh",      20,   25,  5e-4,        1,  3.33e-6,    2e-4,  100e3  },
    {  "vidh",      40,   60,  5e-4,        5, 657.0e-6,    4e-4,  100e3  }, 
  };

  const PinML allPins("viah+vidh");

  subTestHeader("ForceV MeasureIAverage");
  {
    unsigned const cntMax(measMethods.size() * FVMITests.size());
    unsigned cnt(0);
    for (FVMITest const &testcase : FVMITests) {
      VERBOSE(VI.ForceV(testcase.testPins, 0));
      VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));
      for (MeasureMethodS const &testMeasMethod : measMethods) {
        VERBOSE(VI.SetMeasureMethod(testMeasMethod));
        stm.str(""); stm.clear();
        stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName() << ", " << MeasureMethodS(testMeasMethod)
            << ", valFV, " << testcase.valFV << ", rngFV, " << testcase.rngFV
            << ", rngMI, " << testcase.rngMI << ", msamples, " << testcase.msamples << ", mdelay, " << testcase.mdelay
            << ", measIExp, " << testcase.measIExp;
        subTestHeader(stm.str(), 3);

        // VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
        VERBOSE(VI.SetMeasureSamples(testcase.testPins, testcase.msamples));
        VERBOSE(VI.SetMeasureDelay(testcase.testPins, testcase.mdelay));
        VERBOSE(VI.SetMeasureIRange(testcase.testPins, testcase.rngMI));
        VERBOSE(VI.SetClampsI(testcase.testPins, testcase.rngMI, -testcase.rngMI));
        VERBOSE(VI.ForceV(testcase.testPins, testcase.valFV, testcase.rngFV));

        FloatM1D measureRes;
        VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, testcase.measIExp));
        VERBOSE_CHECK_CLOSE(testcase.testPins, testcase.measIExp, measureRes, testcase.measIExp * PRECISION);
      }
      VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testcase.testPins));
    }

    // restore pins back to their defaults
    VERBOSE(VI.ForceV(allPins, FPVI_FV_DEF)); 
    VERBOSE(VI.ClearMeasurements(allPins));
    VERBOSE(VI.SetMeasureSamples(allPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(allPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }

  subTestHeader("ForceV MeasureIAverage with site loop");
  {
    VERBOSE(VI.SetInvalidMeasureValue(viah, INVALID_MEASURE_VALUE));
    unsigned const cntMax(ActiveSites.GetNumSites() * measMethods.size() * FVMITests.size());
    unsigned cnt(0);
    for (FVMITest const &testcase : FVMITests) {
      for (MeasureMethodS const &testMeasMethod : measMethods) {
        Sites savedSites = ActiveSites;
        for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
          stm.str(""); stm.clear();
          stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testcase.testPins.GetName() << ", " << testMeasMethod
              << ", valFV," << testcase.valFV << ", rngFV," << testcase.rngFV
              << ", rngMI," << testcase.rngMI << ", msamples," << testcase.msamples << ", mdelay," << testcase.mdelay
              << ", measIExp," << testcase.measIExp;
          subTestHeader(stm.str(), 3);
          VERBOSE(VI.ForceV(testcase.testPins, 0));
          VERBOSE(VI.Connect(testcase.testPins, VI_TO_DUT, VI_MODE_LOCAL));
          VERBOSE(VI.Gate(testcase.testPins, VI_GATE_ON));
          VERBOSE(VI.SetMeasureMethod(testMeasMethod));

          RunTime.SetActiveSites(*sItr);
          // VERBOSE(VI.SetTimeout(testcase.msamples * testcase.mdelay));
          VERBOSE(VI.SetMeasureSamples(testcase.testPins, testcase.msamples));
          VERBOSE(VI.SetMeasureDelay(testcase.testPins, testcase.mdelay));
          VERBOSE(VI.SetMeasureIRange(testcase.testPins, testcase.rngMI));
          VERBOSE(VI.SetClampsI(testcase.testPins, testcase.rngMI, -testcase.rngMI));
          VERBOSE(VI.ForceV(testcase.testPins, testcase.valFV, testcase.rngFV));

          FloatM result(0.0);
          result[*sItr] = testcase.measIExp;
          FloatM1D expM1D(testcase.testPins.GetNumPins(), result);
          FloatM1D measureRes;
          VERBOSE(VI.MeasureIAverage(testcase.testPins, measureRes, expM1D));
          RunTime.SetActiveSites(savedSites);
          VERBOSE_CHECK_CLOSE(testcase.testPins, expM1D, measureRes, expM1D * PRECISION);
          VERBOSE(VI.Gate(testcase.testPins, VI_GATE_OFF_LOZ));
          VERBOSE(VI.Disconnect(testcase.testPins));
        }
      }
    }

    // restore pins back to their defaults
    VERBOSE(VI.SetMeasureIRange(allPins, FPVI_IRANGE_DEF));
    VERBOSE(VI.SetClampsI(allPins, FPVI_CI_MAX_DEF, -FPVI_CI_MAX_DEF));
    VERBOSE(VI.ForceV(allPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF)); 
    VERBOSE(VI.ClearMeasurements(allPins));
    VERBOSE(VI.SetMeasureSamples(allPins, FPVI_MEASURE_SAMPLES_MIN));
    VERBOSE(VI.SetMeasureDelay(allPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.SetInvalidMeasureValue(allPins, UTL_FAIL_VALUE));
  }
}

TEST(TestClearMeasurements)
{
  PrintTestName();

  subTestHeader("TestClearMeasurements");
  // VI.ClearMeasurements resets user samples count
  const PinML testPins("vidh");
  constexpr double forceV(2.0);
  constexpr unsigned samples(10);

  VERBOSE(VI.ForceV(testPins, 0));
  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
  VERBOSE(VI.Gate(testPins, VI_GATE_ON));

  VERBOSE(VI.SetMeasureSamples(testPins, samples));
  VERBOSE(VI.ForceV(testPins, forceV, forceV));

  using namespace LTXC::PHX_FPVI::SEG1::FPVI;
  {
    FloatM1D actMVResM1D;
    VERBOSE(VI.MeasureVAverage(testPins, actMVResM1D, forceV));
    VERBOSE_CHECK_CLOSE(testPins, forceV, actMVResM1D, PRECISION);
    FPVI_CHECK_REGISTER(testPins, FIFO_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT_OFFSET, samples);
  }

  VERBOSE(VI.ClearMeasurements(testPins));
  FPVI_CHECK_REGISTER(testPins, FIFO_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT_OFFSET, 0);

  // TODO: create measure trigger error, call VI.ClearMeasurements, check MEAS_ACCU:MEAS_ERR == 0

  // restore
  VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
  VERBOSE(VI.ClearMeasurements(testPins));
  VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(testPins));
}

TEST(TestInitializeMeasure)
{
  PrintTestName();

  subTestHeader("TestInitializeMeasure");
  // VI.InitializeMeasure resets user samples count
  const PinML testPins("vidh");
  constexpr double forceV(2.0);
  constexpr unsigned samples(10);

  VERBOSE(VI.ForceV(testPins, 0));
  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
  VERBOSE(VI.Gate(testPins, VI_GATE_ON));

  VERBOSE(VI.SetMeasureSamples(testPins, samples));
  VERBOSE(VI.ForceV(testPins, forceV, forceV));

  using namespace LTXC::PHX_FPVI::SEG1::FPVI;
  {
    FloatM1D actMVResM1D;
    VERBOSE(VI.MeasureVAverage(testPins, actMVResM1D, forceV));
    VERBOSE_CHECK_CLOSE(testPins, forceV, actMVResM1D, PRECISION);
    FPVI_CHECK_REGISTER(testPins, FIFO_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT_OFFSET, samples);
  }

  VERBOSE(VI.InitializeMeasure(testPins));
  FPVI_CHECK_REGISTER(testPins, FIFO_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT, FIFO_SMPL_CNT_SMPL_CNT_OFFSET, 0);
  // TODO: create measure trigger error, call VI.InitializeMeasure, check MEAS_ACCU:MEAS_ERR == 0

  // simplified FUT FPVIxGangTests
  subTestHeader("Sync MVRange between cache and HW");
  {
    const PinML testPins("pin1Bh"); // resistor = 10Ohm
    constexpr double configV(FPVI_VOLTAGE_MAX);
    constexpr double configI(FPVI_CURRENT_MAX * 3);
    constexpr double fiValue(0.1);
    constexpr double fiRange(0.5);
    constexpr double mvValue(1.0);
    constexpr double mvRange(5.0);

    // if MVRange HW and Cache not sync, measure setup will not wait for CH_MMODE,
    // cause measurement not correct
    for (int i(0); i < 2; ++i) {
      //Set up Gang mode
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.SetConfig(testPins, configV, configI));

      //Power up Force Current mode
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, fiValue, fiRange, mvRange)); 
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));

      //measure voltage
      VERBOSE(VI.InitializeMeasure(testPins));//set default settings for range,samples,delay,trigger
      VERBOSE(VI.SetMeasureVRange(testPins, mvRange));
      TIME.Wait(20e-3); // need enough delay for FI settling

      FloatM1D actMVM1D;
      VERBOSE(VI.MeasureVAverage(testPins, actMVM1D, mvValue)); // A single measure of 1 sample
      VERBOSE_CHECK_CLOSE(testPins, mvValue, actMVM1D, PRECISION);

      //power down
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));

      VERBOSE(VI.SetConfigIndependent(testPins));
    }
  }

  // restore
  VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
  VERBOSE(VI.ClearMeasurements(testPins));
  VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(testPins));
}

TEST(TestStartMeasure)
{
  PrintTestName();
  std::ostringstream stm;

  subTestHeader("TestStartMeasure");
  const PinML testPins("vidh");
  const int numPins(testPins.GetNumPins());
  constexpr double forceV(1.3); 
  constexpr unsigned samples(5);
  constexpr int invalidMeasValue(-1);

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  const PinML trigpin1("trigpin1");
  VERBOSE(SYS.ConnectSyncRef(trigpin1, SyncRefTrigOutShared1ToallVi));

  VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
  VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
  VERBOSE(VI.Gate(testPins, VI_GATE_ON));
  VERBOSE(VI.SetInvalidMeasureValue(testPins, invalidMeasValue));

  enum class TRIGGER {
    CPU,
    STEP,
    START
  };

  struct TestStartMeasureCase {
    double forceValue;
    double expValue;
    double measRange;
    double measDelay;
  };

  class TestStartMeasureStruct {
  public:
    TestStartMeasureStruct(const PinML &pins, const PinML &trigpin, TRIGGER trig, VI_FORCE_TYPE forceType, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, unsigned samples, const std::vector<TestStartMeasureCase> &tests) : 
      pins(pins), trigpin(trigpin), trig(trig), tests(tests), forceType(forceType), measType(measType), measMode(measMode), samples(samples), hasError(false) {
      const unsigned size = tests.size();
      if (size != LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI) {
        fprintf(stdout, "error, all FPVI channels must have test cases, tests.size,%d != %d\n", 
          size, LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI);
        hasError |= true;
      }
    }

    bool isInvalid() const { return hasError; }

    std::string info() const {
      std::ostringstream stm;
      stm.str(""); stm.clear();
      stm << pins.GetName() << ", Trigger Type," << ((trig == TRIGGER::CPU) ? "CPU" : ((trig == TRIGGER::STEP) ? "STEP" : "START")) << ", " << VIForceTypeS(forceType) << ", " << VIMeasureTypeS(measType) << ", " << VIMeasureModeS(measMode) << ", samples," << samples << "\n";

      for (unsigned i(0); i < LTXC::PHX_FPVI::NUM_CHANNELS_PER_BOARD_FPVI; ++i) {
        const TestStartMeasureCase &test(tests[i]);
        stm << "  CH" << i + 1 <<
          ", forceValue," << test.forceValue <<
          ", measRange," << test.measRange <<
          ", measDelay," << test.measDelay <<
          ", expValue," << test.expValue << "\n";
      }

      return stm.str();
    }

    void run() {
      IMPORT_UT_CONTEXT();

      // pre-condition
      VERBOSE(VI.SetMeasureVRange(pins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetMeasureIRange(pins, FPVI_IRANGE_DEF));

      const unsigned numPins(pins.GetNumPins());
      const utl_IPinML &iPins(UTL_GetInternalPinML(pins));
      utl_IPinMLIter pinItr(iPins.RBegin());

      const UnsignedM1D samplesM1D(numPins, samples);
      FloatM1D forceValueM1D(numPins, 0);
      FloatM1D forceRangeM1D(numPins, 0);
      FloatM1D clampM1D(numPins, FPVI_CI_MAX_DEF);
      FloatM1D measRangeM1D(numPins, 0);
      FloatM1D measDelayM1D(numPins, 0);
      FloatM1D expAverageM1D(numPins, 0);
      FloatM2D expValuesM2D(numPins, samples, 0);

      utl_IRWFloatM1DIter forceValueM1DIter(forceValueM1D, pinItr);
      utl_IRWFloatM1DIter forceRangeM1DIter(forceRangeM1D, pinItr);
      utl_IRWFloatM1DIter clampM1DIter(clampM1D, pinItr);
      utl_IRWFloatM1DIter measRangeM1DIter(measRangeM1D, pinItr);
      utl_IRWFloatM1DIter measDelayM1DIter(measDelayM1D, pinItr);
      utl_IRWFloatM1DIter expAverageM1DIter(expAverageM1D, pinItr);

      for (; !pinItr.End(); --pinItr) {
        const int pinIndex = pinItr->GetPinIndex();
        UTL::SITE site = pinItr->GetSite();
        const int chanBase0(pinItr->GetBoardChannel() - 1);
        const TestStartMeasureCase &test(tests[chanBase0]);

        *forceValueM1DIter = test.forceValue;
        *forceRangeM1DIter = test.forceValue;
        *clampM1DIter = [&] () -> double {
          // limit power to 2.5W
          double clamp(2.5 / test.forceValue);
          if (forceType == VI_FORCE_V && clamp > FPVI_CI_MAX_DEF) {
            clamp = FPVI_CI_MAX_DEF; //Clamp I value
          } else if (forceType == VI_FORCE_I && clamp > FPVI_CV_MAX_DEF) {
            clamp = FPVI_CV_MAX_DEF; //Clamp V value
          }
          return clamp;
        } ();

        *measRangeM1DIter = test.measRange;
        *measDelayM1DIter = test.measDelay;
        *expAverageM1DIter = test.expValue;

        FloatS2DRef expValuesS2D(expValuesM2D[site]);
        FloatS1DRef expValuesS1D(expValuesS2D[pinIndex]);
        for (unsigned i(0); i < samples; ++i) {
          expValuesS1D[i] = test.expValue;
        }
      }

      VERBOSE(VI.Force(pins, forceType, forceValueM1D, forceValueM1D, clampM1D));
      TIME.Wait(0.01);

      VERBOSE_CHECK_EQUAL(pins, forceType, VI.GetForceType(pins));
      if (forceType == VI_FORCE_V) {
        VERBOSE_CHECK_CLOSE(pins, forceValueM1D, VI.GetForceV(pins), 0);
        VERBOSE_CHECK_CLOSE(pins, clampM1D, VI.GetClampImax(pins), 0);
        VERBOSE_CHECK_CLOSE(pins, -clampM1D, VI.GetClampImin(pins), 0);
      } else {
        VERBOSE_CHECK_CLOSE(pins, forceValueM1D, VI.GetForceI(pins), 0);
        VERBOSE_CHECK_CLOSE(pins, clampM1D, VI.GetClampVmax(pins), 0);
        VERBOSE_CHECK_CLOSE(pins, -clampM1D, VI.GetClampVmin(pins), 0);
      }

      if (trig != TRIGGER::CPU) {
        VERBOSE(VI.ConnectMeasureTrigger(pins, (trig == TRIGGER::START) ? VI_TRIGGER_START : VI_TRIGGER_STEP, SyncRefTrigOutShared1ToallVi));
      }

      UnsignedM1D actCountM1D;
      VERBOSE(VI.SetMeasureDelay(pins, measDelayM1D));
      VERBOSE(VI.ClearMeasurements(pins));
      VERBOSE(VI.StartMeasure(pins, measType, VIMeasureModeM1D(numPins, measMode), measRangeM1D, UnsignedM1D(numPins, samples), measDelayM1D));
      if (trig != TRIGGER::CPU) {
        FloatM1D StartMeasPreTriggerResult;
        VERBOSE(VI.ReadMeasureAverage(pins, StartMeasPreTriggerResult, invalidMeasValue));
        VERBOSE_CHECK_CLOSE(pins, invalidMeasValue, StartMeasPreTriggerResult, 0); //No measurements yet, waiting for a trigger

        int numTriggers{0};
        do {
          VERBOSE(SYS.GenerateTrigger(trigpin));
          ++numTriggers;
          VERBOSE(TIME.Wait(1_msec));
          VERBOSE(VI.ReadMeasureCount(pins, actCountM1D, numTriggers));
          if (trig == TRIGGER::STEP) {
            VERBOSE_CHECK_EQUAL(pins, numTriggers, actCountM1D);
          }
        } while(trig == TRIGGER::STEP && numTriggers < samples);
      }
      VERBOSE(VI.Wait(pins));

      VERBOSE(VI.ReadMeasureCount(pins, actCountM1D, samples));
      VERBOSE_CHECK_EQUAL(pins, samples, actCountM1D);

      if (measMode == VI_MEASURE_SAMPLES) {
        FloatM2D StartMeasResult;
        VERBOSE(VI.ReadMeasureSamples(pins, StartMeasResult, expValuesM2D));
        VERBOSE_CHECK_CLOSE(pins, expValuesM2D, StartMeasResult, expValuesM2D * PRECISION);
      }
      else {
        FloatM1D StartMeasResult;
        VERBOSE(VI.ReadMeasureAverage(pins, StartMeasResult, expAverageM1D));
        VERBOSE_CHECK_CLOSE(pins, expAverageM1D, StartMeasResult, expAverageM1D * PRECISION);
      }

      VERBOSE_CHECK_CLOSE(pins, measDelayM1D, VI.GetMeasureDelay(pins), measDelayM1D * PRECISION);
      VERBOSE_CHECK_EQUAL(pins, measMode, VI.GetMeasureMode(pins));
      VERBOSE_CHECK_EQUAL(pins, samples, VI.GetMeasureSamples(pins));
      VERBOSE_CHECK_EQUAL(pins, measType, VI.GetMeasureType(pins));
      if (measType == VI_MEASURE_V) {
        VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureVRange(pins), 0);
      }
      else {
        VERBOSE_CHECK_CLOSE(pins, measRangeM1D, VI.GetMeasureIRange(pins), 0);
      }

      // restore
      if (trig != TRIGGER::CPU) {
        VERBOSE(VI.DisconnectMeasureTrigger(pins, (trig == TRIGGER::START) ? VI_TRIGGER_START : VI_TRIGGER_STEP));
      }

      VERBOSE(VI.SetMeasureVRange(pins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetMeasureIRange(pins, FPVI_IRANGE_DEF));
      VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    }

  protected:
    bool hasError;
    const PinML &pins;
    const PinML &trigpin;
    TRIGGER trig;
    VI_FORCE_TYPE forceType;
    VI_MEASURE_TYPE measType;
    VI_MEASURE_MODE measMode;
    unsigned samples;
    const std::vector<TestStartMeasureCase> tests;
  };

  subTestHeader("StartMeasure Samples(pin-base)");
  {
    std::vector<TestStartMeasureStruct> tests = {
      { testPins, trigpin1, TRIGGER::CPU, VI_FORCE_V, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10, {
        // force,   exp, measRange, delay,
        {      7,     7,        10, 10e-6}, // ch1
        {      7,     7,        10, 10e-6}, // ch2
        {      4,     4,         5, 10e-6}, // ch3
        {    1.7,   1.7,       2.5, 10e-6}, // ch4
        {    0.7,   0.7,         1, 10e-6}, // ch5
        {      4,     4,         5,  5e-6}, // ch6
        {      4,     4,         5, 10e-6}, // ch7
        {    1.7,   1.7,       2.5, 10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::CPU, VI_FORCE_I, VI_MEASURE_V, VI_MEASURE_SAMPLES, 10, {
        // force,   exp, measRange,  delay,
        {  70e-6,     7,        10,  10e-6}, // ch1
        {  70e-6,     7,        10, 100e-6}, // ch2
        {  40e-6,     4,         5,  10e-6}, // ch3
        {  17e-6,   1.7,       2.5,  10e-6}, // ch4
        {   7e-6,   0.7,         1,  10e-6}, // ch5
        {  40e-6,     4,         5,   5e-6}, // ch6
        {  40e-6,     4,         5,  10e-6}, // ch7
        {  17e-6,   1.7,       2.5,  10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::STEP, VI_FORCE_V, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20, {
        // force,   exp, measRange,  delay,
        {      7, 70e-6,    500e-6,  10e-6}, // ch1
        {      4, 40e-6,     50e-6,  10e-6}, // ch2
        {      4, 40e-6,     50e-6,  10e-6}, // ch3 (same ch2)
        {      4, 40e-6,     50e-6,  10e-6}, // ch4
        {      7, 70e-6,    500e-6,  10e-6}, // ch5 (same ch1)
        {      4, 40e-6,     50e-6,  10e-6}, // ch6 (same ch2)
        {      4, 40e-6,     50e-6,  10e-6}, // ch7 (same ch3)
        {      4, 40e-6,     50e-6,  10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::STEP, VI_FORCE_I, VI_MEASURE_I, VI_MEASURE_SAMPLES, 20, {
        // force,   exp, measRange,  delay,
        {  40e-6, 40e-6,     50e-6,  10e-6}, // ch1
        {  40e-6, 40e-6,     50e-6,  10e-6}, // ch2
        {  70e-6, 70e-6,    500e-6,  10e-6}, // ch3
        {  70e-6, 70e-6,    500e-6,  10e-6}, // ch4 (same ch3)
        {  40e-6, 40e-6,     50e-6,  10e-6}, // ch5 (same ch1)
        {  40e-6, 40e-6,     50e-6,  10e-6}, // ch6 (same ch2)
        {  70e-6, 70e-6,    500e-6,  10e-6}, // ch7 (same ch3)
        {  70e-6, 70e-6,    500e-6,  10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::START, VI_FORCE_V, VI_MEASURE_I, VI_MEASURE_SAMPLES, 50, {
        // force,   exp, measRange,  delay,
        {      7, 70e-6,    500e-6,  10e-6}, // ch1
        {    0.4,  4e-6,      5e-6,  10e-6}, // ch2
        {      7, 70e-6,    500e-6,  10e-6}, // ch3 (same ch1)
        {      4, 40e-6,     50e-6,  10e-6}, // ch4
        {    0.4,  4e-6,      5e-6,  10e-6}, // ch5
        {      4, 40e-6,     50e-6,  10e-6}, // ch6
        {      7, 70e-6,    500e-6,  10e-6}, // ch7 (same ch3)
        {      4, 40e-6,     50e-6,  10e-6}, // ch8 (same ch4)
        },
      },
    };

    unsigned const cntMax(tests.size());
    unsigned cnt(0);
    for (TestStartMeasureStruct &test : tests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << test.info();
      subTestHeader(stm.str(), 3);

      test.run();
    }
  }

  subTestHeader("StartMeasure Average");
  {
    std::vector<TestStartMeasureStruct> tests = {
      { testPins, trigpin1, TRIGGER::CPU, VI_FORCE_V, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5, {
        // force,   exp, measRange, delay,
        {    0.7,   0.7,         1, 10e-6}, // ch1
        {    1.7,   1.7,       2.5, 10e-6}, // ch2
        {      4,     4,         5, 10e-6}, // ch3
        {      7,     7,        10, 10e-6}, // ch4
        {    0.7,   0.7,         1, 10e-6}, // ch5 (same ch1)
        {    1.7,   1.7,       2.5, 10e-6}, // ch6 (same ch2)
        {      4,     4,         5, 10e-6}, // ch7 (same ch3)
        {      7,     7,        10, 10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::CPU, VI_FORCE_I, VI_MEASURE_V, VI_MEASURE_AVERAGE, 20, {
        // force,   exp, measRange, delay,
        {   7e-6,   0.7,         1, 10e-6}, // ch1
        {  17e-6,   1.7,       2.5, 10e-6}, // ch2
        {  40e-6,     4,         5, 10e-6}, // ch3
        {  70e-6,     7,        10, 10e-6}, // ch4
        {   7e-6,   0.7,         1, 10e-6}, // ch5 (same ch1)
        {  17e-6,   1.7,       2.5, 10e-6}, // ch6 (same ch2)
        {  40e-6,     4,         5, 10e-6}, // ch7 (same ch3)
        {  70e-6,     7,        10, 10e-6}, // ch8 (same ch4)
        },
      },
      { testPins, trigpin1, TRIGGER::STEP, VI_FORCE_V, VI_MEASURE_I, VI_MEASURE_AVERAGE, 15, {
        //  force,    exp, measRange, delay,
        {     0.4,   4e-6,      5e-6, 10e-6}, // ch1
        {       3,  30e-6,     50e-6, 10e-6}, // ch2
        {       7,  70e-6,    500e-6, 10e-6}, // ch3
        {      21, 210e-6,    500e-6, 10e-6}, // ch4
        {     0.4,   4e-6,      5e-6, 10e-6}, // ch5 (same ch1)
        {       3,  30e-6,     50e-6, 10e-6}, // ch6 (same ch2)
        {       7,  70e-6,    500e-6, 10e-6}, // ch7 (same ch3)
        {      21, 210e-6,    500e-6, 10e-6}, // ch8 (same ch4)
        },
      },

      { testPins, trigpin1, TRIGGER::START, VI_FORCE_I, VI_MEASURE_I, VI_MEASURE_AVERAGE, 30, {
        // force,     exp, measRange, delay,
        {   4e-6,    4e-6,      5e-6, 10e-6}, // ch1
        {  30e-6,   30e-6,     50e-6, 10e-6}, // ch2
        {  80e-6,   80e-6,    500e-6, 10e-6}, // ch3
        {  25e-6,   25e-6,     50e-6, 10e-6}, // ch4
        {   4e-6,    4e-6,      5e-6, 10e-6}, // ch5 (same ch1)
        {  30e-6,   30e-6,     50e-6, 10e-6}, // ch6 (same ch2)
        {  80e-6,   80e-6,    500e-6, 10e-6}, // ch7 (same ch3)
        {  25e-6,   25e-6,     50e-6, 10e-6}, // ch8 (same ch4)
        },
      },
    };

    unsigned const cntMax(tests.size());
    unsigned cnt(0);
    for (TestStartMeasureStruct &test : tests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << test.info();
      subTestHeader(stm.str(), 3);

      test.run();
    }
  }

  subTestHeader("StartMeasure with V and I");
  {
    VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.5, 0.5, 5));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 0.5, 10, 10e-6));
    VERBOSE(VI.Wait(testPins));
    VERBOSE(VI.ClearMeasurements(testPins));
    {
      VERBOSE_CHECK_EQUAL(testPins, VI_FORCE_V, VI.GetForceType(testPins));
      VERBOSE_CHECK_CLOSE(testPins, 0.5, VI.GetForceV(testPins), 0);
      VERBOSE_CHECK_CLOSE(testPins, 5, VI.GetClampImax(testPins), 0);
      VERBOSE_CHECK_CLOSE(testPins, -5, VI.GetClampImin(testPins), 0);
      VERBOSE_CHECK_CLOSE(testPins, FPVI_CV_MAX_DEF, VI.GetClampVmax(testPins), 0);
      VERBOSE_CHECK_CLOSE(testPins, FPVI_CV_MIN_DEF, VI.GetClampVmin(testPins), 0);
    }

    FloatM2D StartMeasResult1, StartMeasResult2;
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5e-6, 10, 10e-6));
    VERBOSE(VI.Wait(testPins));

    {
      FPVI_CHECK_REGISTER(testPins,CH_FMODE,CH_FMODE_I_RANGE|CH_FMODE_F_RANGE,0,(0x0 << CH_FMODE_I_RANGE_OFFSET)|(0x1 << CH_FMODE_F_RANGE_OFFSET));
      VERBOSE_CHECK_CLOSE(testPins, 10e-6, VI.GetMeasureDelay(testPins), 10e-6 * PRECISION);
      FPVI_CHECK_REGISTER(testPins,CH_MDLY,CH_MDLY_INTERVAL,CH_MDLY_INTERVAL_OFFSET,0xdf);
      FPVI_CHECK_REGISTER(testPins,CH_MMODE,CH_MMODE_FILTER_DIR|CH_MMODE_MEAS_GAIN|CH_MMODE_MEAS_MODE,0,(0x0 << CH_MMODE_FILTER_DIR_OFFSET)|(0x6 << CH_MMODE_MEAS_GAIN_OFFSET)|(0x0 << CH_MMODE_MEAS_MODE_OFFSET));
      VERBOSE_CHECK_EQUAL(testPins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(testPins));
      VERBOSE_CHECK_EQUAL(testPins, VI_MEASURE_I, VI.GetMeasureType(testPins));
      FPVI_CHECK_REGISTER(testPins,CH_GATE_OFF,CH_GATE_OFF_MEAS_TYPE_SEL,0,(0x1 << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET));
      VERBOSE_CHECK_EQUAL(testPins, 10, VI.GetMeasureSamples(testPins));
      FPVI_CHECK_REGISTER(testPins,CH_MSMPL,CH_MSMPL_VAL,CH_MSMPL_VAL_OFFSET,10);
      VERBOSE_CHECK_CLOSE(testPins, 5e-6, VI.GetMeasureIRange(testPins), 0);
    }
    
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 0.5, 11, 10e-6));
    VERBOSE(VI.Wait(testPins));

    {
      VERBOSE_CHECK_CLOSE(testPins, 10e-6, VI.GetMeasureDelay(testPins), 10e-6 * PRECISION);
      FPVI_CHECK_REGISTER(testPins,CH_MDLY,CH_MDLY_INTERVAL,CH_MDLY_INTERVAL_OFFSET,0xdf);
      FPVI_CHECK_REGISTER(testPins,CH_MMODE,CH_MMODE_FILTER_DIR|CH_MMODE_MEAS_GAIN|CH_MMODE_MEAS_MODE,0,(0x0 << CH_MMODE_FILTER_DIR_OFFSET)|(0x6 << CH_MMODE_MEAS_GAIN_OFFSET)|(0x0 << CH_MMODE_MEAS_MODE_OFFSET));
      VERBOSE_CHECK_EQUAL(testPins, VI_MEASURE_SAMPLES, VI.GetMeasureMode(testPins));
      VERBOSE_CHECK_EQUAL(testPins, VI_MEASURE_V, VI.GetMeasureType(testPins));
      FPVI_CHECK_REGISTER(testPins,CH_GATE_OFF,CH_GATE_OFF_MEAS_TYPE_SEL,0,(0x0 << CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET));
      VERBOSE_CHECK_EQUAL(testPins, 11, VI.GetMeasureSamples(testPins));
      FPVI_CHECK_REGISTER(testPins,CH_MSMPL,CH_MSMPL_VAL,CH_MSMPL_VAL_OFFSET,11);
      VERBOSE_CHECK_CLOSE(testPins, 0.5, VI.GetMeasureVRange(testPins), 0);
    }

    VERBOSE(VI.SetMeasureSamples(testPins, 10));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult1, 5e-6));
    VERBOSE_CHECK_CLOSE(testPins, 5e-6, StartMeasResult1, 5e-6 * PRECISION);

    VERBOSE(VI.SetMeasureSamples(testPins, 11));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult2, 0.5));
    VERBOSE_CHECK_CLOSE(testPins, 0.5, StartMeasResult2, 0.5 * PRECISION);

    VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
    VERBOSE(VI.SetMeasureIRange(testPins, FPVI_IRANGE_DEF));
  }

  {subTestHeader("Multiple StartMeasure calls before ReadMeasure");
    VERBOSE(VI.ClearMeasurements(testPins));

    VERBOSE(VI.SetClampsI(testPins, 1));
    VERBOSE(VI.ForceV(testPins, forceV, forceV));

    FloatM2D StartMeasResult, StartMeasResult2;
    VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5, samples, 657.0e-6));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE(VI.ForceV(testPins, 2, 2));
    VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5, samples+2, 657.0e-6));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult, forceV));
    VERBOSE(VI.SetMeasureSamples(testPins, samples+2));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult2, 2));
    VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult, forceV * PRECISION);
    VERBOSE_CHECK_CLOSE(testPins, 2, StartMeasResult2, 2 * PRECISION);
  }

  {subTestHeader("Multiple StartMeasure with a single ReadMeasure");
    VERBOSE(VI.ClearMeasurements(testPins));

    VERBOSE(VI.SetClampsI(testPins, 1));
    VERBOSE(VI.ForceV(testPins, forceV, forceV));

    FloatM2D StartMeasResult;
    VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5, samples, 657.0e-6));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5, samples, 657.0e-6));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples*2));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult, forceV));
    VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult, forceV * PRECISION);
  }

  {subTestHeader("single StartMeasure call with multiple ReadMeasure");
    VERBOSE(VI.ClearMeasurements(testPins));

    VERBOSE(VI.SetClampsI(testPins, 1));
    VERBOSE(VI.ForceV(testPins, forceV, forceV));

    FloatM2D StartMeasResult, StartMeasResult2;
    VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 2.5, samples*2, 657.0e-6));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult, forceV));
    VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult2, forceV));
    VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult, forceV * PRECISION);
    VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult2, forceV * PRECISION);
  }

  subTestHeader("Multiple StartMeasure calls and multiple ReadMeasure calls");
  {
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetClampsI(testPins, 1));
    const unsigned samples1 = 5; 
    const unsigned samples2 = 7; 
    const unsigned samples3 = 11; 
    const unsigned samples4 = 14; 
    const double forceV(7);
    const double expectI(7/100e3); //7e-5A
    const double miRange(50e-5);

    {
      VERBOSE(VI.ForceV(testPins, forceV, forceV));
      FloatM2D StartMeasResult, StartMeasResult2, StartMeasResult3, StartMeasResult4;

      //StartMeasure 3 times
      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples1, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples2, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples3, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      //ReadMeasure 2 times
      VERBOSE(VI.SetMeasureSamples(testPins, samples1));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult, expectI));
      VERBOSE_CHECK_CLOSE(testPins, expectI, StartMeasResult, expectI * PRECISION);

      VERBOSE(VI.SetMeasureSamples(testPins, samples2));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult2, forceV));
      VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult2, forceV * PRECISION);

      //StartMeasure 1 time
      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples4, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      //ReadMeasure 2 times
      VERBOSE(VI.SetMeasureSamples(testPins, samples3));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult3, forceV));
      VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult3, forceV * PRECISION);

      VERBOSE(VI.SetMeasureSamples(testPins, samples4));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult4, expectI));
      VERBOSE_CHECK_CLOSE(testPins, expectI, StartMeasResult4, expectI * PRECISION);
    }

    {
      // use presized array
      VERBOSE(VI.ClearMeasurements(testPins));
      FloatM2D StartMeasResult(numPins, samples1);
      FloatM2D StartMeasResult2(numPins, samples2);
      FloatM2D StartMeasResult3(numPins, samples3);

      //StartMeasure 2 times
      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples1, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples2, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      //ReadMeasure 1 times
      VERBOSE(VI.SetMeasureSamples(testPins, samples1));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult, expectI));
      VERBOSE_CHECK_CLOSE(testPins, expectI, StartMeasResult, expectI * PRECISION);

      //StartMeasure 1 time
      VERBOSE(VI.StartMeasure (testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples4, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      //ReadMeasure 2 times
      VERBOSE(VI.SetMeasureSamples(testPins, samples2));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult2, forceV));
      VERBOSE_CHECK_CLOSE(testPins, forceV, StartMeasResult2, forceV * PRECISION);

      VERBOSE(VI.SetMeasureSamples(testPins, samples3));
      VERBOSE(VI.ReadMeasureSamples (testPins, StartMeasResult3, expectI));
      VERBOSE_CHECK_CLOSE(testPins, expectI, StartMeasResult3, expectI * PRECISION);
    }
  }

  subTestHeader("Use different samples to StartMeasure and ReadMeasure");
  {
    const unsigned samples1 = 5; 
    const unsigned samples2 = 7; 
    const double forceV(7);
    const double expectI(7/100e3); //7e-5A
    const double miRange(50e-5);
    VERBOSE(VI.ForceV(testPins, forceV, forceV));

    { //case 1
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples1, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples2, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.SetMeasureSamples(testPins, samples1 + samples2));

      // expect: 5 MI samples + 7 MV samples
      FloatM2D StartMeasResult(numPins, samples1 + samples2);
      FloatM2D expectMeasResult(numPins, samples1 + samples2, expectI);
      for (int i(0); i < numPins; ++i) {
        for (int j(samples1); j < samples1 + samples2; ++j) {
          expectMeasResult.SetValue(i, j, forceV);
        }
      }

      VERBOSE(VI.ReadMeasureSamples(testPins, StartMeasResult, expectMeasResult));
      VERBOSE_CHECK_CLOSE(testPins, expectMeasResult, StartMeasResult, expectMeasResult * PRECISION);
    }
    { //case 2
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples1, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples2, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      // expect: 5 MI samples + 2 MV samples
      FloatM2D StartMeasResult(numPins, samples2);
      FloatM2D expectMeasResult(numPins, samples2, expectI);
      for (int i(0); i < numPins; ++i) {
        for (int j(samples1); j < samples2; ++j) {
          expectMeasResult.SetValue(i, j, forceV);
        }
      }

      VERBOSE(VI.ReadMeasureSamples(testPins, StartMeasResult, expectMeasResult));
      VERBOSE_CHECK_CLOSE(testPins, expectMeasResult, StartMeasResult, expectMeasResult * PRECISION);
    }
    { //case 3
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, miRange, samples1, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples2, 657.0e-6));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      unsigned firstSamples(3);
      VERBOSE(VI.SetMeasureSamples(testPins, firstSamples));

      // expect: 3 MI samples
      FloatM2D StartMeasResult(numPins, firstSamples);
      VERBOSE(VI.ReadMeasureSamples(testPins, StartMeasResult, expectI));
      VERBOSE_CHECK_CLOSE(testPins, expectI, StartMeasResult, expectI * PRECISION);

      unsigned secondSamples(samples1 + samples2 - firstSamples);
      VERBOSE(VI.SetMeasureSamples(testPins, secondSamples));

      // expect: 2 MI samples + 7 MV samples
      FloatM2D StartMeasResult2(numPins, secondSamples);
      FloatM2D expectMeasResult2(numPins, secondSamples, expectI);
      for (int i(0); i < numPins; ++i) {
        for (int j(0); j < (samples1 - firstSamples); ++j) {
          expectMeasResult2.SetValue(i, j, expectI);
        }
        for (int j(samples1 - firstSamples); j < (secondSamples); ++j) {
          expectMeasResult2.SetValue(i, j, forceV);
        }
      }

      VERBOSE(VI.ReadMeasureSamples(testPins, StartMeasResult2, expectMeasResult2));
      VERBOSE_CHECK_CLOSE(testPins, expectMeasResult2, StartMeasResult2, expectMeasResult2 * PRECISION);
    }
  }

  // restore
  VERBOSE(SYS.DisconnectSyncRef(trigpin1));
  VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(testPins));
  VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  VERBOSE(VI.ClearMeasurements(testPins));
  VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
  VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_MIN));
  VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
  VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
  VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
}

TEST(TestStartMeasureSequence)
{
  PrintTestName();
  constexpr unsigned samples(10);
  const StringS seqName("testSeq");

  std::function<void(const PinML&, VI_MEASURE_TYPE, VI_MEASURE_MODE , double, int, double)> startMeasureCalls[] {
    [](const PinML& pins, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, double measRange, int samples, double delay) {
      VERBOSE(VI.StartMeasure(pins, measType, measMode));
    },

    [](const PinML& pins, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, double measRange, int samples, double delay) {
      VERBOSE(VI.StartMeasure(pins, measType, measMode, measRange, samples, delay));
    }
  };

  subTestHeader("Force V measure V/I in Sequence");
  {
    const PinML pins("pin1dh+pin2dh"); // 100KOhm

    for (const auto& func : startMeasureCalls) {
      FloatM2D StartMeasResult1, StartMeasResult2;

      //presetup
      VERBOSE(VI.SetMeasureSamples(pins, samples));
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.ClearMeasurements(pins));

      constexpr double forceV(0.5);
      constexpr double expectI(forceV / 100e3); //5e-6
      constexpr double mDelay(10e-6);
      VERBOSE(VI.SetMeasureVRange(pins, forceV));
      VERBOSE(VI.SetMeasureIRange(pins, expectI));

      // sequence
      VERBOSE(SEQ.BeginRecording(seqName));
      VERBOSE(VI.Force(pins, VI_FORCE_V, forceV, forceV, 5));
      VERBOSE(SEQ.Wait(10e-3));
      func(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, expectI, samples, mDelay);
      VERBOSE(SEQ.Wait(1e-3)); //TODO: investigate why in FPVI it need more wait than mDelay*samples between two startMeassure calls
      func(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, forceV, samples, mDelay);
      VERBOSE(SEQ.Wait(1e-3));
      VERBOSE(SEQ.EndRecording());

      VERBOSE(SEQ.Start(seqName));
      if(SEQ.Wait()) {
        VERBOSE(SEQ.Stop()); //sequencer timed out
      }

      // mi
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult2, expectI));
      VERBOSE_CHECK_CLOSE(pins, expectI, StartMeasResult2, expectI * PRECISION);

      // mv
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult1, forceV));
      VERBOSE_CHECK_CLOSE(pins, forceV, StartMeasResult1, forceV * PRECISION);

      //restore
      VERBOSE(SEQ.DeleteAll());
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(pins));
      VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FV_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    }
  }

  subTestHeader("Force I measure V/I in Sequence");
  {
    const PinML pins("pin1dh+pin2dh"); // 100KOhm

    for (const auto& func : startMeasureCalls) {
      FloatM2D StartMeasResult1, StartMeasResult2;

      //presetup
      VERBOSE(VI.SetMeasureSamples(pins, samples));
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.ClearMeasurements(pins));

      constexpr double forceI(5e-6);
      constexpr double expectV(forceI * 100e3);
      constexpr double mDelay(10e-6);

      // sequence
      VERBOSE(SEQ.BeginRecording(seqName));
      VERBOSE(VI.Force(pins, VI_FORCE_I, forceI, forceI, 5));
      VERBOSE(SEQ.Wait(10e-3));
      func(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, forceI, samples, mDelay);
      VERBOSE(SEQ.Wait(mDelay * samples));
      func(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, expectV, samples, mDelay);
      VERBOSE(SEQ.Wait(mDelay * samples));
      VERBOSE(SEQ.EndRecording());

      VERBOSE(SEQ.Start(seqName));
      if(SEQ.Wait()) {
        VERBOSE(SEQ.Stop()); //sequencer timed out
      }

      // mi
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult2, forceI));
      VERBOSE_CHECK_CLOSE(pins, forceI, StartMeasResult2, forceI * PRECISION);

      // mv
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult1, expectV));
      VERBOSE_CHECK_CLOSE(pins, expectV, StartMeasResult1, expectV * PRECISION);

      //restore
      VERBOSE(SEQ.DeleteAll());
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(pins));
      VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FV_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    }
  }

  subTestHeader("Force I measure V/I in Sequence with ganged by 4 configuration");
  {//must use the pin which gangby4 in LB to ensure MV correctly
    const PinML pins("pin1Bh"); // resistor = 10Ohm
    const PinML affectedPins("pin1Bh+pin2Bh+pin3Bh+pin4Bh");

    for (const auto& func : startMeasureCalls) {
      FloatM2D StartMeasResult1, StartMeasResult2;

      //presetup
      VERBOSE(VI.SetMeasureSamples(pins, samples));
      VERBOSE(VI.SetConfig(pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * 4));
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.ClearMeasurements(pins));
  
      constexpr double forceI(5e-2);
      constexpr double expectV(forceI * 10);
      constexpr double mDelay(10e-6);
      // sequence
      VERBOSE(SEQ.BeginRecording(seqName));
      VERBOSE(VI.Force(pins, VI_FORCE_I, forceI, forceI, 5));
      VERBOSE(SEQ.Wait(10e-3));
      func(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, forceI, samples, mDelay);
      VERBOSE(SEQ.Wait(mDelay * samples));
      func(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, expectV, samples, mDelay);
      VERBOSE(SEQ.Wait(mDelay * samples));
      VERBOSE(SEQ.EndRecording());
  
      VERBOSE(SEQ.Start(seqName));
      if(SEQ.Wait()) {
        VERBOSE(SEQ.Stop()); //sequencer timed out
      }
  
      // mi
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult2, forceI));
      VERBOSE_CHECK_CLOSE(pins, forceI, StartMeasResult2, forceI * PRECISION);
  
      // mv
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult1, expectV));
      VERBOSE_CHECK_CLOSE(pins, expectV, StartMeasResult1, expectV * PRECISION);
  
      //restore
      VERBOSE(SEQ.DeleteAll());
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(pins));
      VERBOSE(VI.ClearMeasurements(pins));
      VERBOSE(VI.SetConfigIndependent(pins));
      VERBOSE(VI.Force(affectedPins, VI_FORCE_I, FPVI_FV_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(affectedPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(VI.EnableAutomaticRails(affectedPins));
    }
  }

  subTestHeader("measureAverage right before StartMeasure");
  { //test SPR 191580
    const PinML pins("pin1dh+pin2dh"); // 100KOhm

    for (const auto& func : startMeasureCalls) {
      FloatM2D StartMeasResult1;

      //presetup
      VERBOSE(VI.SetMeasureSamples(pins, samples));
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED));
      VERBOSE(VI.ClearMeasurements(pins));

      constexpr double forceI(5e-6);
      constexpr double expectV(forceI * 100e3);
      constexpr double mDelay(10e-6);

      VERBOSE(VI.Force(pins, VI_FORCE_I, forceI, forceI, 5));
      VERBOSE(TIME.Wait(10e-3));

      FloatM1D actMVM1D;
      VERBOSE(VI.MeasureIAverage(pins, actMVM1D, forceI));
      VERBOSE_CHECK_CLOSE(pins, forceI, actMVM1D, PRECISION);

      // sequence
      VERBOSE(SEQ.BeginRecording(seqName));
      func(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, forceI, samples, mDelay);
      VERBOSE(SEQ.Wait(mDelay * samples));
      VERBOSE(SEQ.EndRecording());

      VERBOSE(SEQ.Start(seqName));
      if(SEQ.Wait()) {
        VERBOSE(SEQ.Stop()); //sequencer timed out
      }

      // mi
      VERBOSE(VI.ReadMeasureSamples (pins, StartMeasResult1, forceI));
      VERBOSE_CHECK_CLOSE(pins, forceI, StartMeasResult1, forceI * PRECISION);

      //restore
      VERBOSE(SEQ.DeleteAll());
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(pins));
      VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FV_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    }
  }
}

TEST(TestGanging)
{
  PrintTestName();
  std::ostringstream stm;
  constexpr double RELAY_WAIT(10e-3); // 10ms
  const double resistor(10.0); // 10 ohms

  subTestHeader("Force V measure V/I with ganging configuration tests");
  {
    struct FVMVIGangTest {
      PinML pins;
      double valFV;
      double rngFV;
      double rngMI;
      int gangMultiplier;
      bool isMeasAvg;
    };
    
    std::vector<FVMVIGangTest> FVMVIGangTests {
      // pins     valFV   rngFV   rngMI   gangMultiplier   isMeasAvg
      { "pin1Bh",  3.0,    3.0,    0.3,               2,        true },
      { "pin3Bh",  6.0,    6.0,    0.6,               2,       false },
      { "pin1Bh",  9.0,    9.0,    0.9,               3,       false },
      { "pin1Bh", 12.0,   12.0,    1.2,               4,        true },
    };
                                                      
    for (auto const &testCase : FVMVIGangTests) {
      stm.str(""); stm.clear();
      stm << testCase.pins.GetName()
          << ", valFV, " << testCase.valFV
          << ", rngFV, " << testCase.rngFV
          << ", rngMI, " << testCase.rngMI
          << ", gang multiplier, " << testCase.gangMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(testCase.pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * testCase.gangMultiplier));
      VERBOSE(VI.Connect(testCase.pins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.SetMeasureSamples(testCase.pins, 10));
      VERBOSE(VI.SetMeasureVRange(testCase.pins, testCase.rngFV));
      VERBOSE(VI.SetMeasureIRange(testCase.pins, testCase.rngMI));
      VERBOSE(VI.SetClampsI(testCase.pins, testCase.rngMI, -testCase.rngMI));

      VERBOSE(VI.ForceV(testCase.pins, testCase.valFV, testCase.rngFV));
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_ON));

      if (testCase.isMeasAvg) {
        FloatM1D iResultM1D, vResultM1D;
        double expI(testCase.valFV / resistor);

        VERBOSE(VI.MeasureIAverage(testCase.pins, iResultM1D, expI));
        VERBOSE(VI.MeasureVAverage(testCase.pins, vResultM1D, testCase.valFV));
        VERBOSE_CHECK_CLOSE(testCase.pins, expI, iResultM1D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFV, vResultM1D, testCase.valFV * PRECISION);
      }
      else {
        FloatM2D iResultM2D, vResultM2D;
        double expI(testCase.valFV / resistor);

        VERBOSE(VI.MeasureISamples(testCase.pins, iResultM2D, expI));
        VERBOSE(VI.MeasureVSamples(testCase.pins, vResultM2D, testCase.valFV));
        VERBOSE_CHECK_CLOSE(testCase.pins, expI, iResultM2D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFV, vResultM2D, testCase.valFV * PRECISION);
      }

      //VERBOSE(VI.ForceV(testCase.pins, 0.0));
      VERBOSE(VI.ClearMeasurements(testCase.pins));
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testCase.pins));
      VERBOSE(VI.SetConfigIndependent(testCase.pins));
      VERBOSE(VI.Force(testCase.pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    }
  }

  subTestHeader("FVMVI with ganging configuration in continuous mode tests");
  {
    struct FVMVIGangContinuousTest {
      PinML pins;
      double valFV;
      double rngMI;
      double mdelay;
      int gangMultiplier;
      bool isMeasAvg;
    };

    // Note: If new cases are needed, limit the power to under 2.5W to avoid burning the resistor.
    std::vector<FVMVIGangContinuousTest> FVMVIGangContinuousTests {
      // pins            valFV   rngMI   mdelay   gangMultiplier  isMeasAvg
      { "pin1ah+pin3ah",  5.5,    5.0,  3.3e-6,                2,      true },
      { "pin1ah",         5.5,    5.0, 25.0e-6,                3,     false },
      { "pin1ah",         5.5,    5.0,  5.0e-6,                4,      true }
    };

    unsigned const cntMax(FVMVIGangContinuousTests.size());
    unsigned cnt(0);
    for (auto const &testCase : FVMVIGangContinuousTests) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testCase.pins.GetName()
          << ", valFV, " << testCase.valFV
          << ", rngMI, " << testCase.rngMI
          << ", gang multiplier, " << testCase.gangMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(testCase.pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_CONTINUOUS_MODE_MAX * testCase.gangMultiplier, VI_CONFIG_CONTINUOUS));
      VERBOSE(VI.SetMeasureVRange(testCase.pins, testCase.valFV));
      VERBOSE(VI.SetMeasureIRange(testCase.pins, testCase.rngMI));
      VERBOSE(VI.SetClampsI(testCase.pins, testCase.rngMI, -testCase.rngMI));

      VERBOSE(VI.Connect(testCase.pins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.ForceV(testCase.pins, testCase.valFV));  //  ForceI and SEQ not allowed in CONTINUOUS mode
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_ON));

      VERBOSE(VI.SetMeasureSamples(testCase.pins, 10));
      if (testCase.isMeasAvg) {
        double expI(testCase.valFV * testCase.gangMultiplier / resistor);
        FloatM1D iResultM1D;
        FloatM1D vResultM1D;
        VERBOSE(VI.MeasureIAverage(testCase.pins, iResultM1D, expI));
        VERBOSE(VI.MeasureVAverage(testCase.pins, vResultM1D, testCase.valFV));

        VERBOSE_CHECK_CLOSE(testCase.pins, expI, iResultM1D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFV, vResultM1D, testCase.valFV * PRECISION);
      }
      else {
        double expI(testCase.valFV * testCase.gangMultiplier / resistor);
        FloatM2D iResultM2D;
        FloatM2D vResultM2D;
        VERBOSE(VI.MeasureISamples(testCase.pins, iResultM2D, expI));
        VERBOSE(VI.MeasureVSamples(testCase.pins, vResultM2D, testCase.valFV));

        VERBOSE_CHECK_CLOSE(testCase.pins, expI, iResultM2D, expI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFV, vResultM2D, testCase.valFV * PRECISION);
      }

      VERBOSE(VI.ClearMeasurements(testCase.pins));
      VERBOSE(VI.SetMeasureSamples(testCase.pins, FPVI_MEASURE_SAMPLES_DEF));
      //VERBOSE(VI.ForceV(testCase.pins, 0.0));
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testCase.pins));
      VERBOSE(VI.SetConfigIndependent(testCase.pins));
      VERBOSE(VI.Force(testCase.pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(TIME.Wait(RELAY_WAIT));
    }
  }

  subTestHeader("Force I measure V/I with ganging configuration tests");
  {
    struct FIMVIGangTestStruct {
      PinML pins;
      double valFI;
      double rngFI;
      double rngMV;
      int gangMultiplier;
      bool isMeasAvg;
    };
    
    // Note: If new cases are needed, limit the power to under 2.5W to avoid burning the resistor.
    std::vector<FIMVIGangTestStruct> FIMVIGangTestStructs {
      // pins     valFI   rngFI   rngMV   gangMultiplier   isMeasAvg
      { "pin1Bh",  0.3,    0.3,    3.0,               2,        true },
      { "pin3Bh",  0.6,    0.6,    6.0,               2,       false },
      { "pin1Bh",  0.9,    0.9,    9.0,               3,       false },
      { "pin1Bh",  1.2,    1.2,   12.0,               4,        true },
    };

    unsigned const cntMax(FIMVIGangTestStructs.size());
    unsigned cnt(0);
    for (auto testCase : FIMVIGangTestStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testCase.pins.GetName()
          << ", valFI, " << testCase.valFI
          << ", rngFI, " << testCase.rngFI
          << ", rngMV, " << testCase.rngMV
          << ", gang multiplier, " << testCase.gangMultiplier;
      subTestHeader(stm.str(), 3);
      VERBOSE(VI.SetConfig(testCase.pins, FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX * testCase.gangMultiplier));
      VERBOSE(VI.Connect(testCase.pins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.SetMeasureSamples(testCase.pins, 10));
      VERBOSE(VI.SetMeasureVRange(testCase.pins, testCase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testCase.pins, testCase.rngFI));
      VERBOSE(VI.SetClampsV(testCase.pins, testCase.rngMV, testCase.rngMV > 25 ? -1 : -testCase.rngMV));
      
      VERBOSE(VI.ForceI(testCase.pins, testCase.valFI, testCase.rngFI));
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_ON));
      VERBOSE(TIME.Wait(6e-3)); // forceI settling

      double expV(testCase.valFI * resistor);
      if (testCase.isMeasAvg) {
        FloatM1D iResultM1D, vResultM1D;
        VERBOSE(VI.MeasureIAverage(testCase.pins, iResultM1D, FloatM(UTL_VOID)));
        VERBOSE(VI.MeasureVAverage(testCase.pins, vResultM1D, FloatM(UTL_VOID)));

        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFI, iResultM1D, testCase.valFI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, expV, vResultM1D, expV * PRECISION);
      }
      else {
        FloatM2D iResultM2D, vResultM2D;
        VERBOSE(VI.MeasureISamples(testCase.pins, iResultM2D, FloatM(UTL_VOID)));
        VERBOSE(VI.MeasureVSamples(testCase.pins, vResultM2D, FloatM(UTL_VOID)));

        VERBOSE_CHECK_CLOSE(testCase.pins, testCase.valFI, iResultM2D, testCase.valFI * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.pins, expV, vResultM2D, expV * PRECISION);
      }

      VERBOSE(VI.ClearMeasurements(testCase.pins));
      VERBOSE(VI.Gate(testCase.pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testCase.pins));
      VERBOSE(VI.SetConfigIndependent(testCase.pins));
      VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
      VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(TIME.Wait(1e-3)); // Wait for FV0 settled
      VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
      VERBOSE(VI.EnableAutomaticRails(viah));
      VERBOSE(VI.Wait(viah));
    }
  }

  // simplified FUT FPVIxGangTests
  subTestHeader("Force I measure V/I with ganging configuration tests using gangx4");
  {
    const PinML testPins("pin1Bh"); // resistor = 10Ohm
    constexpr double configV(FPVI_VOLTAGE_MAX);
    constexpr double configI(FPVI_CURRENT_MAX * 4);
    constexpr double fiValue(0.5);
    constexpr double fiRange(0.5);
    constexpr double mvValue(5.0);
    constexpr double mvRange(5.0);
    constexpr double clampsV(7.5);

    // if MVRange HW and Cache not sync, measure setup will not wait for CH_MMODE,
    // cause measurement not correct
    for (int i(0); i < 2; ++i) {
      //Set up Gang mode
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.SetConfig(testPins, configV, configI));

      //Power up Force Current mode
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, fiValue, fiRange, clampsV));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));

      //measure voltage
      VERBOSE(VI.InitializeMeasure(testPins));//set default settings for range,samples,delay,trigger
      VERBOSE(VI.SetMeasureVRange(testPins, mvRange));
      VERBOSE(TIME.Wait(20e-3)); // need enough delay for FI settling

      FloatM1D actMVM1D;
      VERBOSE(VI.MeasureVAverage(testPins, actMVM1D, mvValue)); // A single measure of 1 sample
      VERBOSE_CHECK_CLOSE(testPins, mvValue, actMVM1D, PRECISION);

      FloatM1D actMIM1D;
      VERBOSE(VI.MeasureIAverage(testPins, actMIM1D, mvValue)); // A single measure of 1 sample
      VERBOSE_CHECK_CLOSE(testPins, fiValue, actMIM1D, PRECISION);

      //power down
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));

      VERBOSE(VI.SetConfigIndependent(testPins));
    }

    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.SetConfigIndependent(testPins));
    VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }
}

TEST(TestStacking)
{
  PrintTestName();
  std::ostringstream stm;
  constexpr double RELAY_WAIT(10e-3); // 10ms

  subTestHeader("Force V measure V/I with stacking configuration tests");
  {
    struct TestStacking {
      PinML testPins;
      double valFV;
      double rngFV;
      double rngMV;
      double rngMI;
      double resistor;
      int stackMultiplier;
      bool isMeasAvg;
    };

    std::vector<TestStacking> testStackings {
      // testPins,   valFV, rngFV, rngMV, rngMI, resistor, stackMultiplier isMeasAvg
      {  "pin1Ah",   100.0, 100.0, 100.0, 50e-3,      4e3,              4,      true },
      {  "pin1ch",    60.0,  60.0,  75.0, 50e-3,      3e3,              3,     false },
      {"pin3_5bh",    40.0,  40.0,  50.0, 50e-3,      2e3,              2,      true },
    };

    unsigned const cntMax(testStackings.size());
    unsigned cnt(0);
    const unsigned measSamples(10);
    for (auto const &testCase : testStackings) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testCase.testPins.GetName()
          << ", valFV, " << testCase.valFV
          << ", rngMV, " << testCase.rngMV
          << ", rngMI, " << testCase.rngMI
          << ", resistor, " << testCase.resistor
          << ", stack multiplier, " << testCase.stackMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(testCase.testPins, testCase.stackMultiplier * FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX));

      VERBOSE(VI.Connect(testCase.testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.SetMeasureSamples(testCase.testPins, measSamples));
      VERBOSE(VI.SetMeasureVRange(testCase.testPins, testCase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testCase.testPins, testCase.rngMI));
      VERBOSE(VI.SetClampsI(testCase.testPins, testCase.rngMI, -testCase.rngMI));

      VERBOSE(VI.Gate(testCase.testPins, VI_GATE_ON));
      VERBOSE(VI.ForceV(testCase.testPins, testCase.valFV));

      if (testCase.isMeasAvg) {
        double expMi(testCase.valFV / testCase.resistor);
        FloatM1D vResultM1D, iResultM1D;
        VERBOSE(VI.MeasureVAverage(testCase.testPins, vResultM1D, testCase.valFV));
        VERBOSE(VI.MeasureIAverage(testCase.testPins, iResultM1D, expMi));

        VERBOSE_CHECK_CLOSE(testCase.testPins, testCase.valFV, vResultM1D, testCase.valFV * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.testPins, expMi, iResultM1D, expMi * PRECISION);
      }
      else {
        double expMi(testCase.valFV / testCase.resistor);
        FloatM2D vResultM2D, iResultM2D;
        VERBOSE(VI.MeasureVSamples(testCase.testPins, vResultM2D, testCase.valFV));
        VERBOSE(VI.MeasureISamples(testCase.testPins, iResultM2D, expMi));
        
        VERBOSE_CHECK_CLOSE(testCase.testPins, testCase.valFV, vResultM2D, testCase.valFV * PRECISION);
        VERBOSE_CHECK_CLOSE(testCase.testPins, expMi, iResultM2D, expMi * PRECISION);
      }

      if (testCase.stackMultiplier == 3) {
        PinML alonePin("pin4ch");
        double aloneValFV(testCase.valFV / testCase.stackMultiplier);
        VERBOSE(VI.Connect(alonePin, VI_TO_DUT, VI_MODE_REMOTE));
        VERBOSE(VI.ForceV(alonePin, aloneValFV));
        VERBOSE(VI.Gate(alonePin, VI_GATE_ON));

        double aloneResistor(60.0);
        double expAloneMi(aloneValFV / aloneResistor);
        VERBOSE(VI.SetMeasureSamples(alonePin, measSamples));
        VERBOSE(VI.SetMeasureVRange(alonePin, testCase.rngMV / testCase.stackMultiplier));
        VERBOSE(VI.SetMeasureIRange(alonePin, expAloneMi));
        VERBOSE(VI.SetClampsI(alonePin, expAloneMi, -expAloneMi));

        if (testCase.isMeasAvg) {
          FloatM1D vResultM1DAlone, iResultM1DAlone;
          VERBOSE(VI.MeasureVAverage(alonePin, vResultM1DAlone, aloneValFV));
          VERBOSE(VI.MeasureIAverage(alonePin, iResultM1DAlone, expAloneMi));

          VERBOSE_CHECK_CLOSE(alonePin, aloneValFV, vResultM1DAlone, aloneValFV * PRECISION);
          VERBOSE_CHECK_CLOSE(alonePin, expAloneMi, iResultM1DAlone, expAloneMi * PRECISION);
        }
        else {
          FloatM2D vResultM2DAlone, iResultM2DAlone;
          VERBOSE(VI.MeasureVSamples(alonePin, vResultM2DAlone, aloneValFV));
          VERBOSE(VI.MeasureISamples(alonePin, iResultM2DAlone, expAloneMi));

          VERBOSE_CHECK_CLOSE(alonePin, aloneValFV, vResultM2DAlone, aloneValFV * PRECISION);
          VERBOSE_CHECK_CLOSE(alonePin, expAloneMi, iResultM2DAlone, expAloneMi * PRECISION);
        }

        VERBOSE(VI.ForceV(alonePin, 0.0));
        VERBOSE(VI.Gate(alonePin, VI_GATE_OFF_LOZ));
        VERBOSE(VI.Disconnect(alonePin));
      }

      VERBOSE(VI.Gate(testCase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testCase.testPins));
      VERBOSE(VI.SetConfigIndependent(testCase.testPins));
      VERBOSE(VI.Force(testCase.testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(TIME.Wait(RELAY_WAIT));
    }
    VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.EnableAutomaticRails(viah));
  }

  // cannot FIMV on stacking channels from what learned from HW for now
  subTestHeader("Force I measure I with stacking configuration tests");
  {
    struct TestStackingStruct {
      PinML testPins;
      double valFI;
      double rngFI;
      double rngMV;
      double rngMI;
      double resistor;
      int stackMultiplier;
      bool isMeasAvg;
    };

    std::vector<TestStackingStruct> testStackingStructs {
      // testPins,  valFI,  rngFI,  rngMV,   rngMI, resistor, stackMultiplier isMeasAvg
      {  "pin1Ah",   5e-4,   5e-4,    8.0,   5e-4,       4e3,              4,      true },
      {  "pin1ch",   5e-3,   5e-3,   45.0,   5e-3,       3e3,              3,     false },
      {"pin3_5bh", 2.5e-2, 2.5e-2,  100.0,  2.5e-2,      2e3,              2,      true },
    };

    unsigned const cntMax(testStackingStructs.size());
    unsigned cnt(0);
    const unsigned measSamples(10);
    for (auto testCase : testStackingStructs) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << testCase.testPins
          << ", valFI, " << testCase.valFI
          << ", rngMV, " << testCase.rngMV
          << ", rngMI, " << testCase.rngMI
          << ", resistor, " << testCase.resistor
          << ", stack multiplier, " << testCase.stackMultiplier;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetConfig(testCase.testPins, testCase.stackMultiplier * FPVI_VOLTAGE_MAX, FPVI_CURRENT_MAX));

      VERBOSE(VI.Connect(testCase.testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(TIME.Wait(RELAY_WAIT));

      VERBOSE(VI.SetMeasureSamples(testCase.testPins, measSamples));
      VERBOSE(VI.SetMeasureVRange(testCase.testPins, testCase.rngMV));
      VERBOSE(VI.SetMeasureIRange(testCase.testPins, testCase.rngMI));
      VERBOSE(VI.SetClampsV(testCase.testPins, testCase.rngMV, testCase.rngMV > FPVI_RAILSV_BAL_MAX? -1 : -testCase.rngMV));
      VERBOSE(VI.SetRailsV(testCase.testPins, FPVI_RAILSV_POS_MAX * testCase.stackMultiplier, FPVI_RAILSV_POS_MIN* testCase.stackMultiplier));

      VERBOSE(VI.Gate(testCase.testPins, VI_GATE_ON));
      VERBOSE(VI.ForceI(testCase.testPins, testCase.valFI));
      TIME.Wait(5_msec);

      double expMV(testCase.valFI * testCase.resistor);
      if (testCase.isMeasAvg) {
        FloatM1D iResultM1D;
        VERBOSE(VI.MeasureIAverage(testCase.testPins, iResultM1D, testCase.valFI));
        VERBOSE_CHECK_CLOSE(testCase.testPins, testCase.valFI, iResultM1D, testCase.valFI * PRECISION);
      }
      else {
        FloatM2D iResultM2D;
        VERBOSE(VI.MeasureISamples(testCase.testPins, iResultM2D, testCase.valFI));
        VERBOSE_CHECK_CLOSE(testCase.testPins, testCase.valFI, iResultM2D, testCase.valFI * PRECISION);
      }

      VERBOSE(VI.Gate(testCase.testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testCase.testPins));
      VERBOSE(VI.SetConfigIndependent(testCase.testPins));
      VERBOSE(VI.Force(testCase.testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      VERBOSE(TIME.Wait(RELAY_WAIT));
    }
  }
}

TEST(TestRipple)
{
  PrintTestName();
  std::ostringstream stm;

  subTestHeader("Ripple test");
  {
    struct TestRipple {
      PinML ripplePin;
      PinML testPins;
      double valFV;
      double rngFV;
      double valCI;
      double rngMV;
      double rngMI;
      double expMV;
      double dcOutVal;
    };

    std::vector<TestRipple> testRipples {
    //      ripplePin,        testPins, valFV, rngFV, valCI, rngMV, rngMI, expMV, dcOutVal
      {"dspRipple_bp", "pin1dh+pin2dh",     3,    10,   0.5,    10,   0.5,     3,    1.0 },
      {"dspRipple_bp", "pin1dh+pin2dh",     3,    10,   0.5,    10,   0.5,     3,   -1.0 },
      {"dspRipple_bp", "pin1dh+pin2dh",    -3,    10,   0.5,    10,   0.5,    -3,    1.0 },
      {"dspRipple_bp", "pin1dh+pin2dh",    -3,    10,   0.5,    10,   0.5,    -3,   -1.0 },
      {"dspRipple_ap", "pin3dh+pin4dh",   6.5,    10,   0.5,    10,   0.5,   6.5,    1.5 },
      {"dspRipple_ap", "pin3dh+pin4dh",   6.5,    10,   0.5,    10,   0.5,   6.5,   -1.5 },
      {"dspRipple_ap", "pin3dh+pin4dh",  -6.5,    10,   0.5,    10,   0.5,  -6.5,    1.5 },
      {"dspRipple_ap", "pin3dh+pin4dh",  -6.5,    10,   0.5,    10,   0.5,  -6.5,   -1.5 },
    };

    
    unsigned const cntMax(testRipples.size());
    unsigned cnt(0);
    for (auto const &testCase : testRipples) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax
          << ", testPins," << testCase.testPins << ", ripplePin," << testCase.ripplePin.GetName()
          << ", valFV, " << testCase.valFV << ", rngFV, " << testCase.rngFV << ", valCI, " << testCase.valCI
          << ", rngMV, " << testCase.rngMV << ", rngMI, " << testCase.rngMI << ", dcOutVal, " << testCase.dcOutVal
          << ", expMV, " << testCase.expMV;
      subTestHeader(stm.str(), 3);

      //  SWG_1_AP  --->  ModIn_A (ModIn_37_48)
      //  SWG_1_BP  --->  ModIn_C (ModIn_15_26)
      PinML ripplePin(testCase.ripplePin);  // SWG_1_BP
      PinML testPins(testCase.testPins);// VI_1_D_HF, VI_5_D_HF

      VERBOSE(DSP.Connect(ripplePin, DSP_TO_DUT, DSP_MODE_DIFF));
      VERBOSE(DSP.ConnectDZ(ripplePin, DSP_DZ_LOCAL));
      VERBOSE(DSP.SetResolution(ripplePin, DSP_RESOLUTION_HS));
      VERBOSE(DSP.SetOffsetMode(ripplePin, DSP_OFFSET_GROUND));
      VERBOSE(DSP.SetStaticDCOutput(ripplePin, 0 V));
      VERBOSE(TIME.Wait(5 msec));

      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.ForceV(testPins, 0 V));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.SetMeasureDelay (testPins, 5.04 usec));
      VERBOSE(VI.SetMeasureSamples (testPins, 1));
      VERBOSE(VI.SetMeasureMethod(MEASURE_SERIAL));

      VERBOSE(DSP.SetStaticDCOutput(ripplePin, testCase.dcOutVal));
      VERBOSE(TIME.Wait(5.0 msec));

      VERBOSE(VI.SetMeasureIRange(testPins, testCase.rngMI));
      VERBOSE(VI.SetMeasureVRange(testPins, testCase.rngMV));
      VERBOSE(VI.SetClampsI(testPins, testCase.valCI, -testCase.valCI));
      VERBOSE(VI.ForceV(testPins, testCase.valFV, testCase.rngFV));

      FloatM1D resultM1D;
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, testCase.expMV));
      VERBOSE_CHECK_CLOSE(testPins, testCase.expMV, resultM1D, testCase.expMV * PRECISION);
      
      VERBOSE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
      VERBOSE(TIME.Wait(20 msec));

      double expRippleResult(testCase.expMV - testCase.dcOutVal);
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, expRippleResult));
      VERBOSE_CHECK_CLOSE(testPins, expRippleResult, resultM1D, expRippleResult * PRECISION);

      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.DisconnectRipple(testPins));
      // SPR157492 added for the testing ConnectRipple() API 
      // if the channel happens to be gated off at the time the ripple connection is attempted
      VERBOSE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, expRippleResult));
      VERBOSE_CHECK_CLOSE(testPins, expRippleResult, resultM1D, expRippleResult * PRECISION);
      VERBOSE(VI.DisconnectRipple(testPins));

      // restore to default
      VERBOSE(VI.SetMeasureIRange(testPins, FPVI_IRANGE_DEF));
      VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, -FPVI_CI_MAX_DEF));
      VERBOSE(DSP.SetStaticDCOutput(ripplePin, 0 V));
      VERBOSE(DSP.Disconnect(ripplePin, DSP_TO_DUT));
      VERBOSE(DSP.Stop(ripplePin));
      VERBOSE(VI.ForceV(testPins, 0 V));
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.DisconnectRipple(testPins));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.SetMeasureMethod(FPVI_MEAS_METHOD_DEF));
      VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    }
  }
}

TEST(TestAmmeterAndLoadCompensation)
{
  PrintTestName();
  std::ostringstream stm;

  subTestHeader("SetAmmeterCompensation");
  {
    const PinML pins1_2_3_4("pin1ah+pin2ah+pin3ah+pin4ah");
    const PinML pins1_3("pin1ah+pin3ah");
    const PinML pins2_4("pin2ah+pin4ah");
    constexpr unsigned CH_FMODE_AC_DEF(0);
    constexpr unsigned CH_FMODE_AC_ON(1);

    // Test default state
    VERBOSE_CHECK_EQUAL(pins1_2_3_4, BoolM1D(pins1_2_3_4.GetNumPins(), false), VI.GetAmmeterCompensationState(pins1_2_3_4));

    // Set caches
    VERBOSE(VI.SetAmmeterCompensation(pins1_3, true));
    VERBOSE(VI.SetAmmeterCompensation(pins2_4, false));

    BoolM1D expStatus(pins1_2_3_4.GetNumPins(), false);
    for (unsigned idx(0); idx < pins1_2_3_4.GetNumPins(); ++idx)
      expStatus.SetValue(idx, (idx%2) ? false : true);

    // Check caches updated
    VERBOSE_CHECK_EQUAL(pins1_2_3_4, expStatus, VI.GetAmmeterCompensationState(pins1_2_3_4));

    // Test that the register doesn't change until ForceV/ForceI/ForceI with range/ForceI with clamps is called
    FPVI_CHECK_REGISTER(pins1_2_3_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_V, 0.01, 0.01, 0.01)); // set to non-default so next call cleans up and isn't skipped
    FPVI_CHECK_REGISTER(pins1_3, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    FPVI_CHECK_REGISTER(pins2_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    VERBOSE(VI.SetAmmeterCompensation(pins1_2_3_4, true));
    FPVI_CHECK_REGISTER(pins1_3, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    FPVI_CHECK_REGISTER(pins2_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_I, 0.001, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(pins1_2_3_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);

    VERBOSE(VI.SetAmmeterCompensation(pins1_2_3_4, false));
    FPVI_CHECK_REGISTER(pins1_2_3_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_I, 0.002, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(pins1_2_3_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    VERBOSE(VI.SetAmmeterCompensation(pins1_2_3_4, expStatus));
    FPVI_CHECK_REGISTER(pins1_2_3_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_I, 0.001, 0.01, 0.01)); // set to non-default so next call isn't skipped
    FPVI_CHECK_REGISTER(pins1_3, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_ON);
    FPVI_CHECK_REGISTER(pins2_4, CH_FMODE, CH_FMODE_AC, CH_FMODE_AC_OFFSET, CH_FMODE_AC_DEF);

    // Restore to default
    VERBOSE(VI.SetAmmeterCompensation(pins1_2_3_4, false));
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(pins1_2_3_4, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
  }

  subTestHeader("SetBandwidth");
  {
    struct TestALCStruct {
      const PinML testPins;
      const bool isForceV;
      const double bandwidth;
      const double expBandwidth;
      const unsigned expBandwidthReg;
    };

    std::vector<TestALCStruct> testALCStructs {
      //testPins        isForceV  bandwidth  expBandwidth  expBandwidthReg
      {"pin1ah+pin2ah", true,     5000.0,    5000.0,       0},
      {"pin1ah+pin2ah", true,     12500.0,   20000.0,      2},
      {"pin1ah+pin2ah", true,     32750.0,   40000.0,      3},
      {"pin1ah+pin2ah", true,     75000.0,   80000.0,      4},
      {"pin3ah+pin4ah", true,     147000.0,  160000.0,     5},
      {"pin3ah+pin4ah", false,    200000.0,  320000.0,     6},
      {"pin3ah+pin4ah", false,    320000.0,  320000.0,     6},
      {"pin3ah+pin4ah", false,    600000.0,  640000.0,     7}
    };

    unsigned const cntMax(testALCStructs.size());
    unsigned cnt(0);
    for (auto testCase : testALCStructs) {
      PinML testPins(testCase.testPins);

      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", testPins, " << testPins
          << ", bandwidth, " << testCase.bandwidth << ", expBandwidth, " << testCase.expBandwidth 
          << ", expBandwidthReg, 0x" << std::hex << testCase.expBandwidthReg << std::dec;
      subTestHeader(stm.str(), 3);

      // Need to set clamps in order to change force mode
      if (testCase.isForceV)
        VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
      else
        VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));

      // Check register and cache after setting bandwidth
      VERBOSE(VI.SetBandwidth(testPins, testCase.bandwidth));

      VERBOSE_CHECK_CLOSE(testPins, testCase.expBandwidth, VI.GetBandwidth(testPins), PRECISION);
      FPVI_CHECK_REGISTER(testPins, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, testCase.expBandwidthReg);
    }

    // Restore to default
    VERBOSE(VI.SetBandwidth(viah, FPVI_BANDWIDTH_DEF));
    VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("SetBandwidthFactors");
  {
    const PinML pins1_2_3("pin1ah+pin2ah+pin3ah"); // ch4 not supported with loop gain
    FloatM1D resultBulkCapTC;
    FloatM1D resultIntegratorTC;
    FloatM1D resultLoopGain;

    // Set caches
    VERBOSE(VI.SetBandwidthFactors("pin1ah", 0.0, 0.0, 1.1));
    VERBOSE(VI.SetBandwidthFactors("pin2ah", 0.0, 0.0, 2.2));
    VERBOSE(VI.SetBandwidthFactors("pin3ah", 0.0, 0.0, 3.3));

    FloatM1D expLoopGain(pins1_2_3.GetNumPins(), FPVI_BANDWIDTH_GAIN_DEF);
    for (unsigned idx(0); idx < pins1_2_3.GetNumPins(); ++idx)
      expLoopGain.SetValue(idx, 1.1*(idx+1));

    // Check cache before and after setting bandwidth factors
    VERBOSE(VI.GetBandwidthFactors(pins1_2_3, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2_3, expLoopGain, resultLoopGain, PRECISION);

    VERBOSE(VI.SetBandwidthFactors(pins1_2_3, 0.0, 0.0, 4.0));

    VERBOSE(VI.GetBandwidthFactors(pins1_2_3, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2_3, 4.0, resultLoopGain, PRECISION);

    // Restore to default
    VERBOSE(VI.SetBandwidthFactors(pins1_2_3, 0.0, 0.0, FPVI_BANDWIDTH_GAIN_DEF));
  }

  subTestHeader("SetBandwidthV");
  {
    const PinML pins1_2_3_4("pin1ah+pin2ah+pin3ah+pin4ah");

    // Set caches
    VERBOSE(VI.SetBandwidthV("pin1ah", VI_COMP_MIN_SETTLING_TIME, 100.0));
    VERBOSE(VI.SetBandwidthV("pin2ah", VI_COMP_MIN_SETTLING_TIME, 200.0));
    VERBOSE(VI.SetBandwidthV("pin3ah", VI_COMP_MIN_SETTLING_TIME, 300.0));
    VERBOSE(VI.SetBandwidthV("pin4ah", VI_COMP_MIN_SETTLING_TIME, 400.0));

    FloatM1D expCLoadM1D(pins1_2_3_4.GetNumPins(), FPVI_COMP_DEF);
    for (unsigned idx(0); idx < pins1_2_3_4.GetNumPins(); ++idx)
      expCLoadM1D.SetValue(idx, 100.0*(idx+1));

    // Check cache after setting bandwidthv (no register update)
    VERBOSE_CHECK_EQUAL(pins1_2_3_4, VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pins1_2_3_4));
    VERBOSE_CHECK_CLOSE(pins1_2_3_4, expCLoadM1D, VI.GetCompensationVCload(pins1_2_3_4), PRECISION);

    // Restore to default
    VERBOSE(VI.SetBandwidthV(pins1_2_3_4, VI_COMP_MIN_OVERSHOOT, FPVI_COMP_DEF));
  }

  subTestHeader("SetDefaultBandwidth");
  {
    const PinML pins1_2_3("pin1ah+pin2ah+pin3ah"); // ch4 not supported with loop gain
    FloatM1D resultBulkCapTC;
    FloatM1D resultIntegratorTC;
    FloatM1D resultLoopGain;

    // Test default state
    VERBOSE_CHECK_CLOSE(pins1_2_3, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(pins1_2_3), PRECISION);
    VERBOSE(VI.GetBandwidthFactors(pins1_2_3, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2_3, FPVI_BANDWIDTH_GAIN_DEF, resultLoopGain, PRECISION);
    FPVI_CHECK_REGISTER(pins1_2_3, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 0);

    // Set pins to non-default values
    VERBOSE(VI.SetBandwidth(pins1_2_3, 10.0e3));
    VERBOSE(VI.SetBandwidthFactors(pins1_2_3, 0.0, 0.0, 2.0));

    VERBOSE_CHECK_CLOSE(pins1_2_3, 10.0e3, VI.GetBandwidth(pins1_2_3), PRECISION);
    VERBOSE(VI.GetBandwidthFactors(pins1_2_3, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2_3, 2.0, resultLoopGain, PRECISION); // Only need to check supported loop gain
    FPVI_CHECK_REGISTER(pins1_2_3, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 1);

    // Return pins back to default frequency and gain
    VERBOSE(VI.SetDefaultBandwidth(pins1_2_3));

    // Check default state
    VERBOSE_CHECK_CLOSE(pins1_2_3, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(pins1_2_3), PRECISION);
    VERBOSE(VI.GetBandwidthFactors(pins1_2_3, resultBulkCapTC, resultIntegratorTC, resultLoopGain));
    VERBOSE_CHECK_CLOSE(pins1_2_3, FPVI_BANDWIDTH_GAIN_DEF, resultLoopGain, PRECISION);
    FPVI_CHECK_REGISTER(pins1_2_3, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 0);
  }

  subTestHeader("Bandwidth SetConfig Update Master + Slave resources");
  {
    // TODO dashboard item for all bandwidth APIs to update caches for slave resources
    // because currently only setbw/setdefaultbw touch hardware and use master/slave rsrcs

    // test stacked config and check master and slave pins have updated cache and hw
    PinML const masterPin("pin1ah");
    double const bandwidth(20000);

    // set stack by 4
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
    
    // set bandwidth with master pin
    VERBOSE(VI.SetBandwidth(masterPin, bandwidth));
    
    // check caches for all master and slave resources updated
    VERBOSE_CHECK_CLOSE(viah, bandwidth, VI.GetBandwidth(viah), PRECISION);

    // check hw for all master and slave resources updated
    FPVI_CHECK_REGISTER(viah, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, 2);

    // restore to default
    VERBOSE(VI.SetDefaultBandwidth(masterPin));
    VERBOSE(VI.SetConfigIndependent(masterPin));

    // check default caches
    VERBOSE_CHECK_CLOSE(viah, FPVI_BANDWIDTH_DEF, VI.GetBandwidth(viah), PRECISION);

    // check default hw
    FPVI_CHECK_REGISTER(viah, CH_FMODE, CH_FMODE_BW_MUX, CH_FMODE_BW_MUX_OFFSET, CH_FMODE_BW_MUX_WE_RESET);
  }
}

TEST(TestWaveform)
{
  PrintTestName();
  std::ostringstream stm;

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());
  bool isScoping(false);
  const PinML trigpinSrc("trigpin1");
  const PinML trigpinMeas(isScoping ? PinML() : PinML("trigpin2"));

  struct testWaveformStruct {
    std::shared_ptr<Waveform> testWf;
    double valForce;
    int rngIndex;
    unsigned measSamples;
    unsigned gangMultiplier;
    unsigned stackMultiplier;
  };

  auto genArbWfData = [](double start, double end, unsigned samples) -> FloatS1D {
    FloatS1D wfDataS1D(samples);
    const double step((end - start) / samples);
    double wfVal(start);
    unsigned index(0);
    for (RWFloatS1DIter dataItr(wfDataS1D.Begin()); !dataItr.End(); ++dataItr) {
      *dataItr = wfVal;
      wfVal += (++index % 6 == 0) ? -(step * 3) : step;
    }
    return wfDataS1D;
  };

  const PinML& vidh("vidh");
  const PinML& pin3_5bh("pin3_5bh");
  const PinML& pin1ch("pin1ch");
  const PinML& pin1Ah("pin1Ah");
  const PinML& pin1Bh("pin1Bh");
  std::vector<testWaveformStruct> testWaveforms {
    //     wfName, pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp1", vidh,    1.0,      -0.5,      12,         0,    2.5,       4000, VI_FORCE_V)),      1.2,        0,         240,              1,               1 },
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp2", vidh,    9.0,       6.0,     100,      2000,   10.0,       6000, VI_FORCE_V)),     10.0,        2,         600,              1,               1 },
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp3", vidh,   45.0,       2.0,    8192,         3,   50.0,       9000, VI_FORCE_V)),     44.0,        4,        8192,              1,               1 },
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp4", vidh,  40e-6,     30e-6,     100,      2000,  50e-6,      10000, VI_FORCE_I)),    50e-6,        6,         200,              1,               1 },
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp5", viah,   1e-3,     -1e-3,      10,    262144,   5e-3,      10000, VI_FORCE_I)),   0.9e-3,        8,         300,              1,               1 },
    { std::make_shared<RampWaveform>(RampWaveform(
          "ramp6", viah,  45e-3,      5e-3,     100,         0, 500e-3,       2500, VI_FORCE_I)),    44e-3,       10,         300,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle1", vidh,   -5.0,       5.0,      60,         2,    5.0,       9000, VI_FORCE_V)),     -4.0,        1,          60,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle2", vidh,   25.0,      23.0,       2,      5000,   25.0,       1000, VI_FORCE_V)),     25.0,        3,         500,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle3", vidh,  -5e-6,     -2e-6,      12,         0,   5e-6,      30000, VI_FORCE_I)),    -4e-6,        5,          12,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle4", vidh,  45e-6,     35e-6,     600,      5000, 500e-6,      60000, VI_FORCE_I)),    43e-6,        7,         600,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle5", viah,  20e-3,     40e-3,    8192,     13500,  50e-3,      40000, VI_FORCE_I)),    19e-3,        9,        8192,              1,               1 },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      "triangle6", viah,   0.06,      0.09,     300,         0,    5.0,      10000, VI_FORCE_I)),    0.061,       11,         600,              1,               1 },

    // wfName, pins, amplitude,  offset, frequency, phase, samples, loopCount,  range,  forceType,    valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine1", vidh,       1.5,       0,       900,     0,       4,         0,    2.5,  VI_FORCE_V)),      0.1,        0,         120,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine2", vidh,       3.5,       0,         7,    PI,     512,         0,    5.0,  VI_FORCE_V)),      0.1,        1,         512,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine3", vidh,       9.0,       0,         2,  PI/2,    1024,         3,   10.0,  VI_FORCE_V)),      6.0,        2,        1024,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine4", vidh,      15.0,       0,         6,  PI/2,     700,         3,   25.0,  VI_FORCE_V)),      9.0,        3,         700,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine5", viah,     10e-3,       0,         6,  PI/2,     300,         3,  50e-3,  VI_FORCE_I)),   1.0e-6,        9,         300,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine6", viah,     30e-3,       0,        16,     0,     128,         2, 500e-3,  VI_FORCE_I)),  39.9e-3,       10,         256,              1,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sine7", viah,       0.6,       0,        24,  PI/2,     128,         1,    5.0,  VI_FORCE_I)),     0.59,       11,         128,              1,               1 },

    //      wfName, pins,                           wfData, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary1", vidh, genArbWfData( -5.0,   5.0,   60),         2,    5.0,       9000, VI_FORCE_V)),     -4.0,        1,          60,              1,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary2", vidh, genArbWfData( 45.0,   2.0, 4096),         3,   50.0,      10000, VI_FORCE_V)),     44.0,        4,        4096,              1,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary3", vidh, genArbWfData(-5e-6, -2e-6,   12),         0,   5e-6,      30000, VI_FORCE_I)),    -4e-6,        5,          12,              1,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary4", vidh, genArbWfData(45e-6, 35e-6,  300),      5000, 500e-6,      60000, VI_FORCE_I)),    43e-6,        7,         300,              1,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary5", viah, genArbWfData(20e-3, 40e-3, 4096),     13500,  50e-3,      40000, VI_FORCE_I)),    19e-3,        9,        4096,              1,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary6", viah, genArbWfData( 0.08,  0.09,  300),         0,    5.0,      10000, VI_FORCE_I)),    0.081,       11,         600,              1,               1 },

    // stacking
    { std::make_shared<RampWaveform>(RampWaveform(
    //      wfName,     pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "stackRamp1", pin3_5bh,    1.0,      -0.5,      12,         0,      5,       4000, VI_FORCE_V)),      1.2,        0,          60,              1,               2 },
    { std::make_shared<SineWaveform>(SineWaveform(
    //      wfName,   pins, amplitude,  offset, frequency, phase, samples, loopCount,  range,  forceType,    valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "stackSine2", pin1ch,       3.5,       0,         7,    PI,     256,         0,   15.0,  VI_FORCE_V)),      1.0,        1,         256,              1,               3 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
    //           wfName,     pins,                           wfData, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "stackArbitrary3", pin3_5bh, genArbWfData(  1.0,  -0.5,   12),         0,      5,       4000, VI_FORCE_V)),      1.2,        0,          12,              1,               2 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
    //           wfName,     pins,                           wfData, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "stackArbitrary4",   pin1Ah, genArbWfData(  9.0,   6.0,  100),      2000,   40.0,       6000, VI_FORCE_V)),     10.0,        2,         300,              1,               4 },
    { std::make_shared<RampWaveform>(RampWaveform(
    //      wfName,     pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "stackRamp5",   pin1Ah,  135.0,       6.0,    8192,         3,  150.0,      10000, VI_FORCE_V)),    132.0,        4,        8192,              1,               3 },

    // ganging
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
    //         wfName,    pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "gangTriangle1",  pin1Bh,  40e-6,     30e-6,     100,      2000, 150e-6,      10000, VI_FORCE_I)),    45e-6,        6,        2000,              3,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
    //     wfName,   pins, amplitude,  offset, frequency, phase, samples, loopCount,  range,  forceType,    valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "gangSine2", pin1Bh,    2.5e-6,       0,       900,     0,       4,         0,  10e-6,  VI_FORCE_I)),   1.0e-6,        5,         120,              2,               1 },
    { std::make_shared<SineWaveform>(SineWaveform(
    //     wfName,   pins, amplitude,  offset, frequency, phase, samples, loopCount,  range,  forceType,    valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "gangSine3", pin1Bh,    300e-6,       0,        16,    PI,     256,         0,   2e-3,  VI_FORCE_I)),   1.0e-6,        7,         256,              4,               1 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
    //          wfName,   pins,                           wfData, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, gangMultiplier, stackMultiplier
      "gangArbitrary4", pin1Bh, genArbWfData(-5e-6, -2e-6,   12),         0,  10e-6,      30000, VI_FORCE_I)),    -4e-6,        5,          12,              2,               1 },
  };

  std::vector<VITriggerTypeS> testTriggers { static_cast<VI_TRIGGER_TYPE>(-1), VI_TRIGGER_START, VI_TRIGGER_STEP };
  const unsigned numTriggers(testTriggers.size());
  unsigned idxTrigger(0);

  unsigned const cntMax(testWaveforms.size());
  unsigned cnt(0);
  for (auto& testWf : testWaveforms) {
    /* for (const auto& trigger : testTriggers) */ {
      const VITriggerTypeS trigger(testTriggers[idxTrigger % numTriggers]);
      ++idxTrigger;

      const PinML& testPins(testWf.testWf->getPins());
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testPins.GetName() << ", ";
      if (trigger == -1) {
        stm << "VI_TRIGGER_TYPE::VI_TRIGGER_CPU";
      }
      else {
        stm << trigger;
      }
      stm << ", " << testWf.testWf->print();
      if (testWf.gangMultiplier != 1) stm << ", ganged by " << testWf.gangMultiplier;
      if (testWf.stackMultiplier != 1) stm << ", stacked by " << testWf.stackMultiplier;
      subTestHeader(stm.str(), 3);

      if ((trigger != VI_TRIGGER_START) && (trigger != VI_TRIGGER_STEP)) {
        // for CPU trigger test
        //   1. avoid high frequency waveform since measured value may not be stable yet.
        //   2. avoid small step value since cannot distinguish ripple and waveform value.
        if (testWf.testWf->getSamples() > 1000) { // consider test cases, skip waveforms with large samples.
          stm.str(""); stm.clear();
          stm << "skip";
          subTestHeader(stm.str(), 3);
          continue;
        }
      }

      VERBOSE(VI.InitializeMeasure(testPins));
      if (testWf.gangMultiplier != 1 || testWf.stackMultiplier != 1) {
        VERBOSE(VI.SetConfig(testPins, FPVI_VOLTAGE_MAX * testWf.stackMultiplier, FPVI_CURRENT_MAX * testWf.gangMultiplier));
      }
      VERBOSE(VI.SetInvalidMeasureValue(testPins, INVALID_MEASURE_VALUE));

      testWf.testWf->setup(); // waveform definition.
      testWf.testWf->select();

      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      if (testWf.testWf->getForceType() == VI_FORCE_V) {
        VERBOSE(VI.SetMeasureIRange(testPins, FPVI_IRANGE_DEF));
        VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, -FPVI_CI_MAX_DEF));
        VERBOSE(VI.ForceV(testPins, testWf.valForce, testWf.testWf->getRange()));
      }
      else {
        VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
        VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(testPins, testWf.valForce, testWf.testWf->getRange()));
        VERBOSE(TIME.Wait(3_msec)); // forceI settling
      }

      if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
        VERBOSE(VI.ConnectSourceTrigger(testPins, trigger, SyncRefTrigOutShared1ToallVi));
        VERBOSE(VI.ConnectMeasureTrigger(testPins, trigger, SyncRefTrigOutShared5ToallVi));
      }

      VERBOSE(VI.PrepareWaveform());

      const unsigned samples(testWf.measSamples);
      const double sampleRate(testWf.testWf->getSampleRate());
      const double measDelay((1.0 / sampleRate) > FPVI_SAMPLE_PERIOD_MAX ? FPVI_SAMPLE_PERIOD_MAX : (1.0 / sampleRate));      
      VERBOSE(VI.SetMeasureDelay(testPins, measDelay));
      VERBOSE(VI.SetTimeout(measDelay * samples + 1));
      VERBOSE(VI.SetBandwidth(testPins, 160_kHz));
      if (testWf.testWf->getForceType() == VI_FORCE_V) {
        VERBOSE(VI.SetMeasureVRange(testPins, testWf.testWf->getRange()));
      }
      else {
        VERBOSE(VI.SetMeasureIRange(testPins, testWf.testWf->getRange()));
      }

      if (isScoping) {
        if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigger));
        VI_MEASURE_TYPE scopeType(testWf.testWf->getForceType() == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I);
        unsigned scopeSamples(samples * 6);
        scopeSamples = (scopeSamples > FPVI_MEASURE_SAMPLES_MAX) ? FPVI_MEASURE_SAMPLES_MAX : scopeSamples;
        double scopeMeasDelay((measDelay / 3 < FPVI_SAMPLE_PERIOD_MIN) ? FPVI_SAMPLE_PERIOD_MIN : measDelay / 3);
        VERBOSE(VI.StartMeasure(testPins, scopeType, VI_MEASURE_SAMPLES, testWf.testWf->getRange(), scopeSamples, scopeMeasDelay));
      }

      // measure setup for CPU trigger.
      double expVal(testWf.testWf->getAvgVal());
      double tolerence(expVal * PRECISION);
      
      const double lsb(AWG_START_VAL_LSB_arr[testWf.rngIndex]);
      FloatM1D wfData(testWf.testWf->generateData());
      SITE activeSite(ActiveSites.Begin().GetValue());

      VI_MEASURE_TYPE measType(testWf.testWf->getForceType() == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I);
      if (trigger != VI_TRIGGER_START && trigger != VI_TRIGGER_STEP) { // CPU trigger
        if (!isScoping) {
          VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.testWf->getRange(), samples, measDelay));
        }
      }

      testWf.testWf->start();

      if (trigger == VI_TRIGGER_STEP) {
        FloatM2D firstResultM2D;
        double expVal(wfData[0][activeSite]);
        FloatM2D expTriStepResultM2D(testPins.GetNumPins(), samples - 1, 0);
        FloatM2D tolerenceM2D(testPins.GetNumPins(), samples - 1, PRECISION);
        if (!isScoping) {
          VERBOSE(VI.SetMeasureSamples(testPins, 1));
          if (measType == VI_MEASURE_V) {
            VERBOSE(VI.MeasureVSamples(testPins, firstResultM2D, expVal));
          }
          else {
            VERBOSE(VI.MeasureISamples(testPins, firstResultM2D, expVal));
          }
          VERBOSE_CHECK_CLOSE(testPins, expVal, firstResultM2D, testWf.testWf->getTolerence(expVal, lsb));

          for (int i(0); i < testPins.GetNumPins(); ++i) {
            for (int j(0); j < samples - 1; ++j) {
              expVal = wfData[j % testWf.testWf->getSamples()][activeSite];
              tolerence = testWf.testWf->getTolerence(expVal, lsb);
              expTriStepResultM2D.SetValue(i, j, wfData[j % testWf.testWf->getSamples()]);
              tolerenceM2D.SetValue(i, j, tolerence);
            }
          }
          VERBOSE(VI.ClearMeasurements(testPins));
          VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.testWf->getRange(), samples - 1, measDelay));
        }

        TriggerGenerator trigGen(trigpinMeas, trigpinSrc, samples - 1, measDelay, SyncRefTrigOutShared5ToallVi, SyncRefTrigOutShared1ToallVi);
        VERBOSE(trigGen.run(trigger));

        if (!isScoping) {
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, expTriStepResultM2D));
          VERBOSE_CHECK_CLOSE(testPins, expTriStepResultM2D, resultM2D, tolerenceM2D);
        }
      }
      else if (trigger == VI_TRIGGER_START) {
        FloatM2D expTriStartResultM2D(testPins.GetNumPins(), samples, 0);
        FloatM2D tolerenceM2D(testPins.GetNumPins(), samples, PRECISION);
        if (!isScoping) {
          for (int i(0); i < testPins.GetNumPins(); ++i) {
            expVal = wfData[0][activeSite];
            tolerence = testWf.testWf->getTolerence(expVal, lsb);
            expTriStartResultM2D.SetValue(i, 0, wfData[0]);
            tolerenceM2D.SetValue(i, 0, tolerence);
            for (int j(1); j < samples; ++j) {
              expVal = wfData[(j - 1) % testWf.testWf->getSamples()][activeSite];
              tolerence = testWf.testWf->getTolerence(expVal, lsb);
              expTriStartResultM2D.SetValue(i, j, wfData[(j - 1) % testWf.testWf->getSamples()]);
              tolerenceM2D.SetValue(i, j, tolerence);
            }
          }
          VERBOSE(VI.ClearMeasurements(testPins));
          VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.testWf->getRange(), samples, measDelay));
        }

        TriggerGenerator trigGen(trigpinMeas, trigpinSrc, 0, 0.0, SyncRefTrigOutShared5ToallVi, SyncRefTrigOutShared1ToallVi);
        VERBOSE(trigGen.run(trigger));

        if (!isScoping) {
          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, expTriStartResultM2D));
          VERBOSE_CHECK_CLOSE(testPins, expTriStartResultM2D, resultM2D, tolerenceM2D);
        }
      }
      else {
        if (!isScoping) {
          const FloatM2D simResultM2D = [&] () -> FloatM2D {
            if (isSim()) {
              FloatM2D resultM2D(testPins.GetNumPins(), samples);
              for (int i(0); i < testPins.GetNumPins(); ++i) {
                for (int j(0); j < samples; ++j) {
                  resultM2D.SetValue(i, j, wfData[j % testWf.testWf->getSamples()]);
                }
              }
              return resultM2D;
            }
            return FloatM2D(testPins.GetNumPins(), samples, expVal);
          } ();

          FloatM2D resultM2D;
          VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, simResultM2D));
          testWf.testWf->checkCpuTriggerResult(resultM2D, lsb);
        }
      }

      if (isScoping) VERBOSE(TIME.Wait(measDelay * samples * 1.6));

      testWf.testWf->stop();
      testWf.testWf->deleteWf();

      if (isScoping) {
        VERBOSE(VI.Wait(testPins));
        FloatM2D resultM2D;
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, 0));
        DUMP(testPins, resultM2D);
      }

      if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
        VERBOSE(VI.DisconnectSourceTrigger(testPins, trigger));
        VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigger));
      }
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
      VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetMeasureIRange(testPins, FPVI_IRANGE_DEF));
      VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_DEF));
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.SetBandwidth(testPins, FPVI_BANDWIDTH_DEF));
      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
      VERBOSE(VI.EnableAutomaticRails(testPins));
      if (testWf.gangMultiplier != 1 || testWf.stackMultiplier != 1) {
        VERBOSE(VI.SetConfigIndependent(testPins));
        VERBOSE(VI.Force(viah, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
        VERBOSE(VI.Force(viah, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
        CHECK_REGISTER(viah, CH_GATE_OFF, CH_GATE_OFF_IS, CH_GATE_OFF_IS_OFFSET, 0);
      }
      VERBOSE(VI.Wait(testPins));
    }
  }
}

TEST(TestTransientDetectAlarms)
{
  PrintTestName();
  std::ostringstream stm;

  PinML const testPins("vidh");
  unsigned const ALARM_MASK(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE +
                            VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT + VI_ALARM_NONE);

  subTestHeader("SetTransientLimits(PinML) and ReadAlarm");
  {
    struct TransientLimitsTest {
      bool const isForceV;
      VITransientStatusS const limMode;
      double const highLim;
      double const lowLim;
      double const forceInit; // safe intermediate value to force before testing highLim/lowLim alarms
      double const forceHighLim; // value to force to trigger HIGHLIMIT alarm
      double const forceLowLim; // value to force to trigger LOWLIMIT alarm
      double const forceRange;
      double const clampMax;
      double const clampMin;
      double const railMax;
      double const railMin;
    };

    std::vector<TransientLimitsTest> const testsTransientLimits {
      //isForceV  limMode                 highLim   lowLim    forceInit  forceHighLim  forceLowLim  forceRange  clampMax  clampMin   railMax              railMin
      {true,     VI_TRANSIENT_TRIP_HIGH,      1.0,      -1.0,       0.0,      1.1,           -1.1,        60.0, 100.0e-3, -100.0e-3, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN}, // Test VI_MEASURE_V TRIP_HIGH/LOW/BOTH/NONE functionality
      {true,     VI_TRANSIENT_TRIP_LOW,       1.0,      -1.0,       0.0,      1.1,           -1.1,        60.0, 100.0e-3, -100.0e-3, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {true,     VI_TRANSIENT_TRIP_NONE,      1.0,      -1.0,       0.0,      1.1,           -1.1,        60.0, 100.0e-3, -100.0e-3, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {true,     VI_TRANSIENT_TRIP_BOTH,      1.0,      -1.0,       0.0,      1.1,           -1.1,        60.0, 100.0e-3, -100.0e-3, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN}, // Test VI_MEASURE_V highLim > lowLim ranges
      {true,     VI_TRANSIENT_TRIP_BOTH,     10.0,     -10.0,       0.0,     11.0,          -11.0,        60.0,      5.0,      -5.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {true,     VI_TRANSIENT_TRIP_BOTH,     30.0,      15.0,      22.5,     33.0,           13.5,        60.0,      5.0, -100.0e-3, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN},
      {true,     VI_TRANSIENT_TRIP_BOTH,    -15.0,     -30.0,     -22.5,    -13.5,          -33.0,        60.0, 100.0e-3,      -5.0, FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN},
      {false,    VI_TRANSIENT_TRIP_HIGH,  50.0e-6,  -50.0e-6,       0.0,  55.0e-6,       -55.0e-6,    500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN}, // Test VI_MEASURE_I TRIP_HIGH/LOW/BOTH functionality
      {false,    VI_TRANSIENT_TRIP_LOW,   50.0e-6,  -50.0e-6,       0.0,  55.0e-6,       -55.0e-6,    500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {false,    VI_TRANSIENT_TRIP_NONE,  50.0e-6,  -50.0e-6,       0.0,  55.0e-6,       -55.0e-6,    500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {false,    VI_TRANSIENT_TRIP_BOTH,  50.0e-6,  -50.0e-6,       0.0,  55.0e-6,       -55.0e-6,    500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN}, // Test VI_MEASURE_I highLim > lowLim ranges
      {false,    VI_TRANSIENT_TRIP_BOTH, 100.0e-6, -100.0e-6,       0.0, 110.0e-6,      -110.0e-6,    500.0e-6,     25.0,     -25.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN},
      {false,    VI_TRANSIENT_TRIP_BOTH, 400.0e-6,    5.0e-6,  202.5e-6, 440.0e-6,        -5.0e-6,    500.0e-6,     60.0,       0.0, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN},
      {false,    VI_TRANSIENT_TRIP_BOTH,  -5.0e-6, -400.0e-6, -202.5e-6,      0.0,      -440.0e-6,    500.0e-6,      0.0,     -60.0, FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN}
    };

    // Set up connection
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    unsigned idx(0);
    for (auto const &test : testsTransientLimits) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++idx) << "/" << testsTransientLimits.size() << ", SetTransientLimits, pins," << testPins << ", limMode," << test.limMode 
          << ", highLim," << test.highLim << ", lowLim," << test.lowLim << ", forceHighLim," << test.forceHighLim << ", forceLowLim," 
          << test.forceLowLim << ", forceRange," << test.forceRange << ", clampMax," << test.clampMax << ", clampMin," << test.clampMin;
      subTestHeader(stm.str(), 3);

      bool const isForceVoltage(test.isForceV);
      // Ensure clean default state
      VERBOSE(VI.SetRailsV(testPins, test.railMax, test.railMin));
      VERBOSE(VI.Wait(testPins));
      VERBOSE(VI.Force(testPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceInit, test.forceRange, test.clampMax, test.clampMin));

      // Set up transient limits and ensure alarms are clear
      VERBOSE(VI.SetTransientLimits(testPins, ((isForceVoltage) ? VI_MEASURE_V : VI_MEASURE_I), test.limMode, test.highLim, test.lowLim));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(testPins));
      VERBOSE_CHECK_EQUAL(testPins, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(testPins, 0)));

      // Force above VI_ALARM_TRANSIENT_HIGHLIMIT and ensure high alarm set
      VERBOSE(VI.Force(testPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceHighLim, test.forceRange, test.clampMax, test.clampMin));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(testPins));
      VERBOSE_CHECK_EQUAL(testPins, ((test.limMode == VI_TRANSIENT_TRIP_LOW || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_HIGHLIMIT), (ALARM_MASK & VI.ReadAlarms(testPins, 0)));

      // Force below VI_ALARM_TRANSIENT_LOWLIMIT and ensure low alarm set
      VERBOSE(VI.Force(testPins, ((isForceVoltage) ? VI_FORCE_V : VI_FORCE_I), test.forceLowLim, test.forceRange, test.clampMax, test.clampMin));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.ReadAlarms(testPins));
      VERBOSE_CHECK_EQUAL(testPins, ((test.limMode == VI_TRANSIENT_TRIP_HIGH || test.limMode == VI_TRANSIENT_TRIP_NONE) ? VI_ALARM_NONE : VI_ALARM_TRANSIENT_LOWLIMIT), (ALARM_MASK & VI.ReadAlarms(testPins, 0)));

      // Restore default conditions
      VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
      VERBOSE(VI.DisableTransientDetect(testPins));
      if (isForceVoltage) VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
      else VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.SetRailsV(testPins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(testPins));
      VERBOSE(VI.Wait(testPins));
    }

    // Restore to default caches and hw state
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("ProcessEvent Transient Detect & SetTransientLimits Different Values Per-Channel");
  {
    const PinML testedPins("pin1dh+pin2dh+pin4dh");
    const PinML untestedPin("pin3dh");
    const unsigned numPins(testPins.GetNumPins());
    const unsigned expTransientDetectLatchHigh(0x1);
    FloatM1D transientDetectHighLimit(numPins, 1.0);
    FloatM1D transientDetectLowLimit(numPins, -1.0);
    for (int i(0); i < numPins; ++i) {
      if (testPins[i] == "pin3dh") {
        transientDetectHighLimit.SetValue(i, 2.0);
        transientDetectLowLimit.SetValue(i, -2.0);
      }
    }

    // Transient is detected during UTL_DRIVER_EVENT_TRANSIENT_DETECT if transient detect is enabled, either 
    // the LOWLIMIT or HIGHLIMIT have latched in HW, and the latches clear after the event. To test this behavior, 
    // check latches before and after calling the UTL_DRIVER_EVENT_TRANSIENT_DETECT ProcessEvent. Additionally,
    // test different transient values per channel and verify the untested pin does not latch.

    // Set up connection
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    // Ensure clean default state
    VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.0, 60.0, 100.0e-3, -100.0e-3));
    VERBOSE(TIME.Wait(10e-3));
    VERBOSE(VI.ReadAlarms(testPins));

    // Set up transient limits
    VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, transientDetectHighLimit, transientDetectLowLimit));

    // Force above VI_ALARM_TRANSIENT_HIGHLIMIT to set alarm then force a safe voltage
    VERBOSE(VI.Force(testPins, VI_FORCE_V, 1.1, 60.0, 100.0e-3, -100.0e-3));
    VERBOSE(TIME.Wait(10e-3));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));

    // Check registers before and after the ProcessEvent to ensure alarm was detected and cleared
    FPVI_CHECK_REGISTER(testedPins, CH_THR_CTRL, CH_THR_CTRL_LTCH_H, CH_THR_CTRL_LTCH_H_OFFSET, expTransientDetectLatchHigh);
    FPVI_CHECK_REGISTER(untestedPin, CH_THR_CTRL, CH_THR_CTRL_LTCH_H, CH_THR_CTRL_LTCH_H_OFFSET, 0);
    drvMgr->ProcessEvent(UTL_DRIVER_EVENT_TRANSIENT_DETECT);
    FPVI_CHECK_REGISTER(testPins, CH_THR_CTRL, CH_THR_CTRL_LTCH_H, CH_THR_CTRL_LTCH_H_OFFSET, 0);

    // Restore default conditions
    VERBOSE(VI.SetTransientLimits(testPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("Transient SetConfig Update Master and Unaffected Slave Resources");
  {
    // test stacked config and check master and slave pins have updated cache and hw
    PinML const masterPin("pin1dh");
    PinML const slavePins("pin2dh+pin3dh+pin4dh");
    double const transientDetectHighLimit(1.0);
    double const transientDetectLowLimit(-1.0);

    // set stack by 4 and limits
    VERBOSE(VI.SetConfig(masterPin, FPVI_VOLTAGE_MAX * 4, FPVI_CURRENT_MAX));
    VERBOSE(VI.SetTransientLimits(masterPin, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, transientDetectHighLimit, transientDetectLowLimit));
    
    // check caches for all master resources updated
    VERBOSE_CHECK_CLOSE(masterPin, transientDetectLowLimit, VI.GetTransientLowLimit(masterPin), transientDetectLowLimit * PRECISION);
    VERBOSE_CHECK_CLOSE(masterPin, transientDetectHighLimit, VI.GetTransientHighLimit(masterPin), transientDetectHighLimit * PRECISION);

    // TODO dashboard: after changing config, slave channels can get out of sync, uncomment when fixed
    //VERBOSE_CHECK_CLOSE(slavePins, FPVI_CURRENT_MIN, VI.GetTransientLowLimit(slavePins), FPVI_CURRENT_MAX * PRECISION);
    //VERBOSE_CHECK_CLOSE(slavePins, FPVI_CURRENT_MAX, VI.GetTransientHighLimit(slavePins), FPVI_CURRENT_MIN * PRECISION);

    // check hw for all master and slave resources updated
    FPVI_CHECK_REGISTER(testPins, CH_THR_CTRL, CH_THR_CTRL_MUX, CH_THR_CTRL_MUX_OFFSET, 4);

    // restore to default
    VERBOSE(VI.SetTransientLimits(masterPin, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN));
    VERBOSE(VI.DisableTransientDetect(masterPin));
    VERBOSE(VI.SetConfigIndependent(masterPin));

    // check default caches
    VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MIN, VI.GetTransientLowLimit(testPins), FPVI_VOLTAGE_MIN * PRECISION);
    VERBOSE_CHECK_CLOSE(testPins, FPVI_VOLTAGE_MAX, VI.GetTransientHighLimit(testPins), FPVI_VOLTAGE_MAX * PRECISION);

    // check default hw
    FPVI_CHECK_REGISTER(testPins, CH_THR_CTRL, CH_THR_CTRL_MUX, CH_THR_CTRL_MUX_OFFSET, 1);
  }
}

TEST(TestReadAlarms)
{
  PrintTestName();
  std::ostringstream stm;

  const PinML vidh("vidh");
  const unsigned vidhNumPins(vidh.GetNumPins());
  const unsigned viahNumPins(viah.GetNumPins());
  const PinML vidhTestPins("pin1dh+pin2dh+pin4dh");
  const PinML vidhUntestedPin("pin3dh");
  const PinML viahTestPins("pin1ah+pin3ah+pin4ah");
  const PinML viahUntestedPin("pin2ah");

  const unsigned CH_CSR1_CLAMP_ERR_MAX(0x1);
  const unsigned CH_CSR1_CLAMP_ERR_MIN(0x2);
  const unsigned CH_CSR1_WDOG_GATE_ERR(0x1);
  const unsigned CH_CSR1_WDOG_SM_GATE_ON(0x1);
  const unsigned CH_CSR1_WDOG_SM_GATE_ERR(0x3);
  const unsigned ALARM_MASK(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE +
                            VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT + VI_ALARM_NONE);

  IntM1D expMaxClampAlarmStatus(vidhNumPins, (VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP));
  IntM1D expMinClampAlarmStatus(vidhNumPins, (VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP));
  for (int i(0); i < vidhNumPins; ++i) {
    if (vidh[i] == "pin3dh") {
      expMaxClampAlarmStatus.SetValue(i, VI_ALARM_NONE);
      expMinClampAlarmStatus.SetValue(i, VI_ALARM_NONE);
    }
  }

  IntM1D expDutyCycleGateAlarmStatus(viahNumPins, (VI_ALARM_DUTY_CYCLE | VI_ALARM_GATE));
  for (int i(0); i < viahNumPins; ++i) {
    if (viah[i] == "pin2ah") {
      expDutyCycleGateAlarmStatus.SetValue(i, VI_ALARM_NONE);
    }
  }

  // ReadAlarms to test: 
  // VI_ALARM_CLAMP_MAX           (   1) - Max clamps activated
  // VI_ALARM_CLAMP_MIN           (   2) - Min clamps activated
  // VI_ALARM_CLAMP               (   4) - Either clamp min/max activated
  // VI_ALARM_DUTY_CYCLE          (   8) - Not used in FPVI
  // VI_ALARM_GATE                (  16) - Pulse power supply exceeded max time while gated on
  // VI_ALARM_TRANSIENT_HIGHLIMIT ( 512) - Transient upper limit detected
  // VI_ALARM_TRANSIENT_LOWLIMIT  (1024) - Transient lower limit detected
  // VI_ALARM_NONE                (   0) - No alarms latched

  subTestHeader("VI_ALARM_CLAMP_MAX/MIN");
  {
    // First force a small voltage with large clamps and let the signal settle, then update clamps and read alarm.
    // Remember to clear alarms after force value has settled and check again if they persist. The vidh pins (100 kOhms)
    // will be connected using a voltage of 2V, at 20uA (2V / 100kOhm), so set clamps to 100uA and verify that no alarms
    // are latched. Then set clamps to 10uA and verify max clamp alarm is latched. Then repeat for minimum clamps using -2V.
    // Leave out a single pin, pin3dh, to verify ReadAlarms works on a per-channel basis.

    // Set up connection
    VERBOSE(VI.SetMeasureIRange(vidh, 100.0e-6));
    VERBOSE(VI.SetClampsI(vidh, 100.0e-6, -100.0e-6));
    VERBOSE(VI.ForceV(vidh, FPVI_FV_DEF));
    VERBOSE(VI.Connect(vidh, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(vidh, VI_GATE_ON));

    // Force 2V at 20uA for vidhTestPins and test the 100uA clamps do not raise an alarm
    VERBOSE(VI.ForceV(vidhTestPins, 2.0, 60.0));
    VERBOSE(TIME.Wait(10.0e-3));
    VERBOSE(VI.ReadAlarms(vidh)); // clear alarms after voltage settles
    VERBOSE_CHECK_EQUAL(vidh, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(vidh, 0)));
    FPVI_CHECK_REGISTER(vidh, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

    // Change clamps to 10uA to latch the max clamp alarm for vidhTestPins, verify untestedPin is unlatched
    VERBOSE(VI.SetClampsI(vidhTestPins, 10.0e-6, -10.0e-6));
    VERBOSE(TIME.Wait(10.0e-3));
    VERBOSE(VI.ReadAlarms(vidh));
    VERBOSE_CHECK_EQUAL(vidh, expMaxClampAlarmStatus, (ALARM_MASK & VI.ReadAlarms(vidh, 0)));
    FPVI_CHECK_REGISTER(vidhTestPins, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, CH_CSR1_CLAMP_ERR_MAX);
    FPVI_CHECK_REGISTER(vidhUntestedPin, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

    // Repeat test for VI_ALARM_CLAMP_MIN
    VERBOSE(VI.SetClampsI(vidhTestPins, 100.0e-6, -100.0e-6));
    VERBOSE(VI.ForceV(vidhTestPins, -2.0, 60.0));
    VERBOSE(TIME.Wait(10.0e-3));
    VERBOSE(VI.ReadAlarms(vidh)); // clear alarms after voltage settles
    VERBOSE_CHECK_EQUAL(vidh, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(vidh, 0)));
    FPVI_CHECK_REGISTER(vidh, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

    // Change clamps to -10uA to latch the min clamp alarm for vidhTestPins, verify untestedPin is unlatched
    VERBOSE(VI.SetClampsI(vidhTestPins, 10.0e-6, -10.0e-6));
    VERBOSE(TIME.Wait(10.0e-3));
    VERBOSE(VI.ReadAlarms(vidh)); // clear alarms after voltage settles
    VERBOSE_CHECK_EQUAL(vidh, expMinClampAlarmStatus, (ALARM_MASK & VI.ReadAlarms(vidh, 0)));
    FPVI_CHECK_REGISTER(vidhTestPins, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, CH_CSR1_CLAMP_ERR_MIN);
    FPVI_CHECK_REGISTER(vidhUntestedPin, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

    // Restore default conditions
    VERBOSE(VI.Initialize(vidh));
  }

  subTestHeader("VI_ALARM_DUTY_CYCLE/GATE");
  {
    // The Gate on error flag is set when the Power Region Detector increments the thermal shutdown counter and it 
    // reaches a value over 200, which causes a thermal shutdown of the board. The duty cycle error bit is not used 
    // in FPVIx and FPVI, but if there is a gate on alarm, the ReadAlarms() API will return both gate on and duty 
    // cycle alarms as latched, so test the gate on bit is latched on the register and that the driver returns both.

    // The thermal shutdown counter uses a look-up table for counting up and down depending on the voltage/current.
    // The viah pins (10 Ohms) will be used and the current must be over 250mA, so choose Region_3[3] at 1.25A and 
    // 12.5V (1.25A * 10Ohm) which should take 80mS at pulsing current to reach the thermal shutdown state (see the
    // Functional Specification section "Gate Credit and Thermal Shutdown" and Table "Count-Up Rate Look-up Table").
    
    // Force 1.25A in 10mS increments and verify the gate/duty cycle alarms are not set. Then, wait another 10mS to
    // ensure enough time has passed for the CPLD to increment the counter over 200, gate off, and set the error flag. 
    // Leave out a single pin, pin2ah, to verify ReadAlarms works on a per-channel basis.

    // Set up connection
    VERBOSE(VI.SetClampsV(viah, 20.0, -20.0));
    VERBOSE(VI.ForceI(viah, FPVI_FV_DEF));
    VERBOSE(VI.Connect(viah, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(viah, VI_GATE_ON));
    VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN));
    VERBOSE(VI.Wait(viah));

    // Force 1.25mA to put the board in region_3[3]
    VERBOSE(VI.SetMeasureVRange(viahTestPins, 20.0));
    VERBOSE(VI.ForceI(viahTestPins, 1.25, 5.0));
    
    // Wait in 10mS increments up to 70mS and verify no alarms have been latched for all pins
    for (int i(0); i < 7; ++i) {
      VERBOSE(TIME.Wait(10.0e-3));
      VERBOSE(VI.ReadAlarms(viah));
      VERBOSE_CHECK_EQUAL(viah, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(viah, 0)));
      FPVI_CHECK_REGISTER(viah, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ON);
      FPVI_CHECK_REGISTER(viah, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, 0);
    }

    // Wait an extra 10mS and verify both duty cycle and gate error alarms are returned from the driver for testPins and
    // that untestedPin is unchanged. Then check that only the gate error register bit is high (duty cycle bit not used).
    VERBOSE(TIME.Wait(10.0e-3));
    VERBOSE_CHECK_EQUAL(viah, expDutyCycleGateAlarmStatus, (ALARM_MASK & VI.ReadAlarms(viah, 0)));
    FPVI_CHECK_REGISTER(viahTestPins, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ERR);
    FPVI_CHECK_REGISTER(viahTestPins, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, CH_CSR1_WDOG_GATE_ERR);
    FPVI_CHECK_REGISTER(viahUntestedPin, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ON);
    FPVI_CHECK_REGISTER(viahUntestedPin, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, 0);

    // Restore default conditions
    VERBOSE(VI.Initialize(viah)); // needed to reset thermal shutdown; also resets rails, clamps, force, gate, disconnects
    VERBOSE(VI.SetRailsV(viah, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN)); // TODO: if VI.Initialize raise any error bits?
    VERBOSE(VI.EnableAutomaticRails(viah));
  }

  //subTestHeader("VI_ALARM_TRANSIENT_HIGHLIMIT/LOWLIMIT");
  // This test is performed in the TestTransientDetectAlarms test above to verify Transient Detect behavior. No need to retest here.
}

TEST(TestSysConnect)
{
  PrintTestName();
  subTestHeader("SysConnect Test");

  subTestHeader("VI connect to DVM using SYS.Connect API", 3);
  {
    // Configure DMM
    PinM dvmPin("dvmPin");
    VERBOSE(DMM.Initialize(dvmPin));
    VERBOSE(DMM.SetMeasureMode(dvmPin, DMM_MODE_MEASURE_V));
    VERBOSE(DMM.SetMeasureSamples(dvmPin, 10));

    const PinM testPin("pin1ah");
    const double forceV(3.0);
    const double range(5.0);
    const FloatM expMeasureResult(forceV);

    VERBOSE(VI.ForceV(testPin, forceV, range));
    VERBOSE(VI.Connect(testPin, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPin, VI_GATE_ON));
    VERBOSE(TIME.Wait(500_msec)); // force settling

    Sites saved_sites = ActiveSites;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
      RunTime.SetActiveSites (*siter);

      // connect fpvi and dvm via cal bus
      VERBOSE(SYS.Connect(testPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                           dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));

      VERBOSE_CHECK_EQUAL(testPin, VI_TO_ABUS, VI.GetConnectPath(testPin));
      VERBOSE_CHECK_EQUAL(testPin, VI_MODE_LOCAL, VI.GetConnectMode(testPin));
      VERBOSE_CHECK_EQUAL(testPin, VI_MODE_REMOTE, VI.GetConnectDZMode(testPin));

      // Measure with range 5.0V
      FloatM measureResult;
      VERBOSE(DMM.Measure(dvmPin, range, FloatS(0.0001), measureResult, expMeasureResult));
      VERBOSE_CHECK_CLOSE(dvmPin, expMeasureResult, measureResult, expMeasureResult * PRECISION);

      VERBOSE(SYS.Disconnect(testPin, dvmPin));
      VERBOSE_CHECK_EQUAL(testPin, VI_DISCONNECTED, VI.GetConnectPath(testPin));
      VERBOSE_CHECK_EQUAL(testPin, VI_MODE_REMOTE, VI.GetConnectDZMode(testPin));
    }
    RunTime.SetActiveSites (saved_sites);
    VERBOSE(VI.Disconnect(testPin));
    VERBOSE(VI.Force(testPin, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(testPin, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VI.Gate(testPin, VI_GATE_OFF_LOZ);
  }

  subTestHeader("Calibration bus connection test", 3);
  {
    PinM forceIPin("pin3ah");
    PinM forceVPin("pin4ah");
    PinML testPins(forceIPin + forceVPin);
  
    VERBOSE(VI.SetMeasureVRange(forceIPin, 5.0));
    VERBOSE(VI.SetClampsV(forceIPin, 5.0, -2.0));
    VERBOSE(VI.ForceI(forceIPin, 1.0));
  
    const double forceV(3.0);
    const FloatM expMeasureResult(forceV);
    VERBOSE(VI.SetClampsI(forceVPin, 5.0));
    VERBOSE(VI.ForceV(forceVPin, forceV));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
  
    Sites saved_sites = ActiveSites;
    for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter) {
      RunTime.SetActiveSites (*siter);
  
      // Cal bus: pin to pin local
      VERBOSE(SYS.Connect(forceIPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
                          forceVPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL));
      VERBOSE_CHECK_EQUAL(testPins, VI_TO_ABUS, VI.GetConnectPath(testPins));
      VERBOSE_CHECK_EQUAL(testPins, VI_MODE_LOCAL, VI.GetConnectMode(testPins));
  
      FloatM measureResult = 0.0;
      VERBOSE(VI.SetMeasureSamples(forceIPin, 1));
      VERBOSE(VI.SetMeasureDelay(forceIPin, floatMvoid));
      VERBOSE(VI.MeasureVAverage(forceIPin, measureResult, expMeasureResult));
      VERBOSE_CHECK_CLOSE(forceIPin, expMeasureResult, measureResult, PRECISION);
    
      // Measure disconnected:
      VERBOSE(SYS.Disconnect(forceIPin, forceVPin));
      VERBOSE_CHECK_EQUAL(forceIPin, VI_DISCONNECTED, VI.GetConnectPath(forceIPin));
      VERBOSE_CHECK_EQUAL(forceIPin, VI_MODE_REMOTE, VI.GetConnectDZMode(forceIPin));
      VERBOSE(VI.ClearMeasurements(forceIPin));
    }
    RunTime.SetActiveSites(saved_sites);
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
  }
}

TEST(TestTriggerGate)
{
  PrintTestName();
  std::ostringstream stm;
  using namespace LTXC::PHX_FPVI::SEG1::FPVI;

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  VERBOSE_CHECK(setupObjects.Valid());

  const std::vector<VI_GATE_MODE> testGateModes{VI_GATE_TRIGGERED, VI_GATE_NO_AUTO_OFF};
  const PinML testPins("vidh");
  const PinML trigpin1("trigpin1");
  const PinML trigpin2("trigpin2");
  VERBOSE(SYS.ConnectSyncRef(trigpin1, SyncRefTrigOutShared1ToallVi));
  VERBOSE(SYS.ConnectSyncRef(trigpin2, SyncRefTrigOutShared5ToallVi));

  const double resistor(3e3);
  const double valFV(13.0);
  const unsigned samples(10);
  const double valStart(3.0);
  TriangleWaveform testWf("testWf", testPins, valStart, 5.0, samples, 0, 5.0, 9000, VI_FORCE_V);

  subTestHeader("Trigger gate tests");
  {
    VERBOSE(VI.ForceV(testPins, 0.0));
    VERBOSE(VI.SetGateTime(testPins, 9e-3));
    int const cntMax(testGateModes.size());
    int cnt(0);
    for (auto testGateMode : testGateModes) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testPins.GetName() << ", " << VIGateModeS(testGateMode);
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetGateMode(testPins, testGateMode));
      VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));
      
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.ForceV(testPins, valFV));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));

      VERBOSE(VI.SetMeasureSamples(testPins, samples));
      VERBOSE(VI.SetMeasureVRange(testPins, valFV));
      VERBOSE(VI.SetMeasureIRange(testPins, FPVI_IRANGE_DEF));
      VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, -FPVI_CI_MAX_DEF));

      // The gate is waiting for trigger, the value should be 0.
      FloatM1D resultM1D;
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, 0.0));
      VERBOSE_CHECK_CLOSE(testPins, 0.0, resultM1D, PRECISION);

      VERBOSE(SYS.GenerateTrigger(trigpin1));
      CHECK_REGISTER(testPins, GATE_ON, GATE_ON_GATE_ST, GATE_ON_GATE_ST_OFFSET, isSim() ? 0 : 1);
      VERBOSE(TIME.Wait(6e-3)); // Wait until the force value settled.
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, valFV));
      VERBOSE_CHECK_CLOSE(testPins, valFV, resultM1D, valFV * PRECISION);

      // The gate will be off after the gate time duration.
      VERBOSE(TIME.Wait(9e-3)); // Wait until the gate is off and force value settled.
      CHECK_REGISTER(testPins, GATE_ON, GATE_ON_GATE_ST, GATE_ON_GATE_ST_OFFSET, 0);
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, 0.0));
      VERBOSE_CHECK_CLOSE(testPins, 0.0, resultM1D, PRECISION);
      
      VERBOSE(VI.ForceV(testPins, 0.0));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(TIME.Wait(3e-3)); // Wait until the force value is settled.
      VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_GATE));
    }
    VERBOSE(VI.SetGateTime(testPins, FPVI_GATE_TIME_MIN));
  }

  subTestHeader("Trigger gate with trigger start/step test");
  {
    double gateTime(9.0e-3);
    VERBOSE(VI.SetGateTime(testPins, gateTime));
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_GATE, SyncRefTrigOutShared1ToallVi));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.ForceV(testPins, 0, testWf.getRange()));
    testWf.setup();

    std::vector<VITriggerTypeS> testTriggers { VI_TRIGGER_START, VI_TRIGGER_STEP };
    unsigned const cntMax(testTriggers.size());
    unsigned cnt(0);
    for (const auto& triType : testTriggers) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testPins.GetName() << ", " << triType << ", " << testWf.print();
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.ConnectSourceTrigger(testPins, triType, SyncRefTrigOutShared5ToallVi));    
      testWf.select();
      VERBOSE(VI.PrepareWaveform());
      testWf.start();

      // Check the gate is waiting for a trigger and the FV is not ramping up to start level.
      FloatM1D resultM1D;
      VERBOSE(VI.SetMeasureSamples(testPins, samples));
      VERBOSE(VI.SetMeasureVRange(testPins, testWf.getRange()));
      VERBOSE(VI.SetMeasureDelay(testPins, 1 / testWf.getSampleRate()));
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, 0));
      VERBOSE_CHECK_CLOSE(testPins, 0.0, resultM1D, PRECISION);

      // Send the trigger for gate and the measure value shall be ARM level. 
      VERBOSE(SYS.GenerateTrigger(trigpin1));
      VERBOSE(TIME.Wait(1.0e-3)); // wait for force value settled
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, valStart));
      VERBOSE_CHECK_CLOSE(testPins, valStart, resultM1D, valStart * PRECISION);
    
      // The gate will be off after the gate time duration.
      VERBOSE(TIME.Wait(gateTime));
      CHECK_REGISTER(testPins, GATE_ON, GATE_ON_GATE_ST, GATE_ON_GATE_ST_OFFSET, 0);
      VERBOSE(VI.MeasureVAverage(testPins, resultM1D, 0));
      VERBOSE_CHECK_CLOSE(testPins, 0.0, resultM1D, PRECISION);

      if (triType == VI_TRIGGER_START) {
        // Send trigger to gate on and wait for settled
        VERBOSE(SYS.GenerateTrigger(trigpin1));
        VERBOSE(TIME.Wait(3.0e-3));

        VERBOSE(SYS.GenerateTrigger(trigpin2));
        double expVal(testWf.getAvgVal());
        VERBOSE(VI.MeasureVAverage(testPins, resultM1D, expVal));
        VERBOSE_CHECK_CLOSE(testPins, expVal, resultM1D, expVal * PRECISION);
      }
      else { // Step trigger
        // using data sequencer for the step trigger to prevent timimg issue.
        Resource evsLinks("IMA0_EVSLINKS"); // THCTL event switch links resources
        LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
        VERBOSE(VI.SetMeasureSamples(testPins, 1));
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(SEQ.BeginRecording("StepSyncBurst"));
        LTXC::Core::Register &reg(hwc.getRegister());
        reg.setResource(evsLinks); // This will allocate the HW data sequencer
        // SEQ.Wait(1.0e-3); // FIXME dlam is it needed? which value?
        for (int idx(0); idx < samples; ++idx) {
          VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES); // trigger measure
          SYS.GenerateTrigger(trigpin2); // trigger source
          SEQ.Wait(300e-6);
        }
        VERBOSE(SEQ.EndRecording());

        // Send trigger to gate on and wait for settled
        VERBOSE(SYS.GenerateTrigger(trigpin1));
        VERBOSE(TIME.Wait(3.0e-3));

        SITE activeSite(ActiveSites.Begin().GetValue());
        FloatM1D wfData(testWf.generateData());
        VERBOSE(SEQ.Start("StepSyncBurst"));
        VERBOSE_CHECK(!SEQ.Wait());
        VERBOSE(SEQ.Stop());
        VERBOSE(SEQ.DeleteAll());

        FloatM2D expTriStartResultM2D(testPins.GetNumPins(), samples, 0);
        FloatM2D tolerenceM2D(testPins.GetNumPins(), samples, PRECISION);
        for (int i(0); i < testPins.GetNumPins(); ++i) {
          for (int j(0); j < samples; ++j) {
            double expVal = wfData[j][activeSite];
            double tolerence = expVal * PRECISION;
            expTriStartResultM2D.SetValue(i, j, expVal);
            tolerenceM2D.SetValue(i, j, tolerence);
          }
        }
        FloatM2D resultM2D;
        VERBOSE(VI.SetMeasureSamples(testPins, samples));
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, expTriStartResultM2D));
        VERBOSE_CHECK_CLOSE(testPins, expTriStartResultM2D, resultM2D, tolerenceM2D); 
      }
      testWf.stop();
      VERBOSE(TIME.Wait(gateTime));
    }

    testWf.deleteWf();

    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_DEF));
    VERBOSE(VI.SetMeasureVRange(testPins, FPVI_MVRANGE_DEF));
    VERBOSE(VI.SetMeasureDelay(testPins, FPVI_SAMPLE_PERIOD_MIN));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_GATE));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));
  }
}

TEST(TestWait)
{
  PrintTestName();
  const PinML pins("vidh");

  subTestHeader("Wait for Rails tests");
  {
    VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
    CHECK_REGISTER(pins, STATUS, STATUS_RAIL_DAC_BUSY, STATUS_RAIL_DAC_BUSY_OFFSET, 1);
    VERBOSE_CHECK_EQUAL(pins, false, VI.Wait(pins));
    CHECK_REGISTER(pins, STATUS, STATUS_RAIL_DAC_BUSY, STATUS_RAIL_DAC_BUSY_OFFSET, 0);
    
    // Restore to defaults
    VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE(VI.EnableAutomaticRails(pins));
  }

  subTestHeader("Wait for StartMeasure tests");
  {
    const unsigned samples(512);
    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.Gate(pins, VI_GATE_ON)); // avoid validate error: Instrument FPVI should be gated on before starting the measurement.
    VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_MVRANGE_DEF, samples, UTL_VOID));
    TIME.StartTimer();
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0xFF);
    VERBOSE_CHECK_EQUAL(pins, false, VI.Wait(pins));
    VERBOSE_CHECK(TIME.StopTimer() > (samples * FPVI_SAMPLE_PERIOD_MIN));
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0);

    // Measure second time without read measure samples.
    VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_MVRANGE_DEF, samples, UTL_VOID));
    TIME.StartTimer();
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0xFF);
    VERBOSE_CHECK_EQUAL(pins, false, VI.Wait(pins));
    VERBOSE_CHECK(TIME.StopTimer() > (samples * FPVI_SAMPLE_PERIOD_MIN));
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0);
    VERBOSE(VI.ClearMeasurements(pins));
    //restore
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("Wait for Waveform tests");
  {
    const StringS wfName("testWf");
    const unsigned samples(512);
    const double sampleRate(30e3);
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
    VERBOSE(VI.DefineRampWaveform(wfName, pins, 0.0, 2.5, samples));
    VERBOSE(VI.SetWaveformRange(wfName, FPVI_FVRANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(wfName, sampleRate));
    VERBOSE(VI.SetWaveformLoopCount(wfName, 1));
    VERBOSE(VI.LoadWaveform(wfName));
    VERBOSE(VI.SelectWaveform(wfName, pins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(pins));
    TIME.StartTimer();
    CHECK_REGISTER(pins, STATUS, STATUS_AWG_CTL_BUSY, STATUS_AWG_CTL_BUSY_OFFSET, 1);
    VERBOSE_CHECK_EQUAL(pins, false, VI.Wait(pins));
    VERBOSE_CHECK(TIME.StopTimer() > (samples / sampleRate));
    CHECK_REGISTER(pins, STATUS, STATUS_AWG_CTL_BUSY, STATUS_AWG_CTL_BUSY_OFFSET, 0);
    VERBOSE(VI.StopWaveform(pins));
    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("Wait for StartMeasure tests with shorter timeout");
  {
    const unsigned samples(8192);
    const double timeout((samples / 2) * FPVI_SAMPLE_PERIOD_MIN);
    VERBOSE(VI.SetTimeout(timeout));
    VERBOSE(VI.ClearMeasurements(pins));
    VERBOSE(VI.Gate(pins, VI_GATE_ON)); // avoid validate error: Instrument FPVI should be gated on before starting the measurement.
    VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_MVRANGE_DEF, samples, UTL_VOID));
    TIME.StartTimer();
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0xFF);
    VERBOSE_CHECK_EQUAL(pins, true, VI.Wait(pins));
    const double timeDuration(TIME.StopTimer());
    VERBOSE_CHECK((timeDuration > timeout) && (timeDuration < samples * FPVI_SAMPLE_PERIOD_MIN));
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0xFF);
    VERBOSE_CHECK_EQUAL(pins, false, VI.Wait(pins));
    CHECK_REGISTER(pins, STATUS, STATUS_ADC_BUSY, STATUS_ADC_BUSY_OFFSET, 0);
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    //restore
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("Non-scalar tests for Wait");
  {
    const PinML nonBusyPins("pin3dh");
    BoolM1D expResult(pins.GetNumPins(), true);
    expResult.SetValue(2, false);

    VERBOSE(VI.SetTimeout(10e-6));

    #if NDEBUG //Do not run in debug
    subTestHeader("Non-scalar test for Rail DAC busy", 3);
    {
      VERBOSE(VI.SetRailsV(pins - nonBusyPins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
      VERBOSE_CHECK_EQUAL(pins, expResult, VI.Wait(pins)); //TODO: This check is expected to fail if the HUT is run with a debug build
      
      // Restore to defaults
      VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(pins));
    }
    #endif

    VERBOSE(VI.SetTimeout(50e-6)); //Timeout after measurement has begun and before it finishes
    subTestHeader("Non-scalar test for ADC busy", 3);
    {
      const unsigned samples(512);
      VERBOSE(VI.ClearMeasurements(pins));
      VERBOSE(VI.Gate(pins, VI_GATE_ON)); // avoid validate error: Instrument FPVI should be gated on before starting the measurement.
      VERBOSE(VI.StartMeasure(pins - nonBusyPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, FPVI_MVRANGE_DEF, samples, UTL_VOID));
      VERBOSE_CHECK_EQUAL(pins, expResult, VI.Wait(pins));
    
      //restore
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
    }

    subTestHeader("Non-scalar test for AWG busy", 3);
    {
      const StringS wfName("testWf");
      const unsigned samples(512);
      const double sampleRate(30e3);
      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
      VERBOSE(VI.DefineRampWaveform(wfName, pins, 0.0, 2.5, samples));
      VERBOSE(VI.SetWaveformRange(wfName, FPVI_FVRANGE_DEF));
      VERBOSE(VI.SetWaveformSampleRate(wfName, sampleRate));
      VERBOSE(VI.SetWaveformLoopCount(wfName, 1));
      VERBOSE(VI.LoadWaveform(wfName));
      VERBOSE(VI.SelectWaveform(wfName, pins));
      VERBOSE(VI.PrepareWaveform());
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.StartWaveform(pins - nonBusyPins));
      VERBOSE_CHECK_EQUAL(pins, expResult, VI.Wait(pins));
      VERBOSE(VI.StopWaveform(pins));
      VERBOSE(VI.DeleteAllWaveforms());
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
    }

    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
  }
}

TEST(TestWaitForCharge)
{
  PrintTestName();

  const PinML pins(viah);
  const StringS seqName("WaitForChargeSeq");

  VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
  VERBOSE(VI.Gate(pins, VI_GATE_ON));
  VERBOSE_CHECK_CLOSE(pins, 1.0, VI.ReadDutyCycleCredit(pins), 0.0);
  VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE)); //Need to set manual rail mode to be able to use sequencer

  VERBOSE(SEQ.BeginRecording(seqName)); //Using sequencer here to increase stability when using a debug build
  VERBOSE(VI.ForceV(pins, 5.0)); //the resistor is 10 and the gate on counter is counting when current > 250mA
  VERBOSE(TIME.Wait(100e-3));
  VERBOSE(SEQ.EndRecording());

  VERBOSE(SEQ.Start(seqName));
  if(SEQ.Wait()) {
    VERBOSE(SEQ.Stop()); //sequencer timed out
  }
  VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ)); //gate off pins to stop the force from affecting the DutyCycleCredit
  VERBOSE_CHECK_EQUAL(pins, true, VI.ReadDutyCycleCredit(pins).Less(1.0));
  BoolM1D isTimeout(VI.WaitForCharge(pins));
  VERBOSE_CHECK_CLOSE(pins, 1.0, VI.ReadDutyCycleCredit(pins), 0.0);
  VERBOSE_CHECK_EQUAL(pins, false, isTimeout);

  // Restore to defaults
  VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.EnableAutomaticRails(pins));
  VERBOSE(VI.ForceV(pins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
  VERBOSE(VI.Disconnect(pins));
}

//------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(TestVIGDT)
{
  PrintTestName();

  UnitTestSetupObjects setupObjects("SyncTableBasic");
  const PinML testPins("vidh");
  std::ostringstream stm;

  subTestHeader("Connect");
  {
    struct TestConnect {
      VIGateStateS   gate;
      VIConnectModeS mode;
    };

    const PinML pins("viah");
    std::vector<TestConnect> testCases = {
      //            gate,           mode
      {  VI_GATE_ON     , VI_MODE_LOCAL  },
      {  VI_GATE_ON     , VI_MODE_REMOTE },
      {  VI_GATE_OFF_LOZ, VI_MODE_LOCAL  },
      {  VI_GATE_OFF_LOZ, VI_MODE_REMOTE },
      {  VI_GATE_OFF_LOZ, VI_MODE_VM     },
      {  VI_GATE_OFF_HIZ, VI_MODE_LOCAL  },
      {  VI_GATE_OFF_HIZ, VI_MODE_REMOTE },
      {  VI_GATE_OFF_HIZ, VI_MODE_VM     },
    };

    int const cntMax(testCases.size());
    unsigned cnt(0);
    for (const TestConnect &testCase : testCases) {
      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << pins << testCase.gate << testCase.mode ;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.Connect(pins, VI_TO_DUT, testCase.mode));
      VERBOSE(VI.Gate(pins, testCase.gate));

      stm.str(""); stm.clear();
      stm << "Check " << pins << testCase.gate << testCase.mode ;
      StringS msg(stm.str().c_str());
      BREAKPOINT("TestVIGDT After VI.Connect", msg, 1);
    }

    // restore
    VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(pins));
  }

  subTestHeader("FV");
  {
    const PinML vidh("vidh");

    struct FVTest {
      const PinML &pins;
      double valFV; // force V value
      double rngFV; // FV range
      double rngMV; // MV range
      double rngMI; // MI range
      double valMVexp;
      double valMIexp; // ClampI
    };

    std::vector<FVTest> TestCases = {
      // pins, valFV, rngFV, rngMV, rngMI, valMVexp, valMIexp
      {  vidh,   1.3,   1.3,   2.5,  5e-5,   1.3   ,   1.1e-5 },
      {  vidh,  -4.9,  -4.9,     5,  5e-5,  -4.9   ,  -4.0e-5 },
      {  vidh,   9.9,   9.9,    10,  5e-4,   9.9   ,   9.5e-5 },
      {  vidh, -24.9, -24.9,    25,  5e-4,  -24.9  ,  -2.3e-4 },
      {  vidh,  45.0,  45.0,    60,  5e-3,   45.0  ,   4.3e-4 },
    };

    int const cntMax(TestCases.size());
    unsigned cnt(0);
    for (FVTest const &testcase : TestCases) {
      const PinML &pins(testcase.pins);

      VERBOSE(VI.ForceV(pins, FPVI_FV_DEF));
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      stm.str(""); stm.clear();
      stm << "Check " << pins << ", FV,0, VI_TO_DUT, VI_MODE_LOCAL, VI_GATE_ON" ;
      StringS msg(stm.str().c_str());
      BREAKPOINT("TestVIGDT Before FV Setup", msg, 1);

      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", " << pins.GetName() <<
        ", valFV," << testcase.valFV <<
        ", rngFV," << testcase.rngFV <<
        ", rngMV," << testcase.rngMV <<
        ", rngMI," << testcase.rngMI <<
        ", valMVexp," << testcase.valMVexp <<
        ", valMIexp," << testcase.valMIexp ;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetMeasureVRange(pins, testcase.rngMV));
      VERBOSE(VI.SetMeasureIRange(pins, testcase.rngMI));
      VERBOSE(VI.SetMeasureSamples(pins, 10));
      VERBOSE(VI.SetClampsI(pins, testcase.rngMI, -testcase.rngMI));
      VERBOSE(VI.ForceV(pins, testcase.valFV));

      stm.str(""); stm.clear();
      stm << "Check " << pins << 
        ", VI_FORCE_V"
        ", FV," << testcase.valFV <<
        ", FVRange," << testcase.rngFV <<
        ", MVRange," << testcase.rngMV <<
        ", MIRange," << testcase.rngMI <<
        ", ClampsI," << testcase.valMIexp ;
      msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT After FV Setup", msg, 1);
    }

    const PinML &testPins(vidh);
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    // restore pins back to their defaults
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));

    stm.str(""); stm.clear();
    stm << "Check " << testPins << ", FV,0, VI_DISONNECTED, VI_GATE_OFF_LOZ" ;
    const StringS msg(stm.str().c_str());
    BREAKPOINT("TestVIGDT End FV", msg, 1);
  }

  subTestHeader("FI");
  {
    const PinML viah("viah");
    const PinML vidh("vidh");

    struct FITest {
      const PinML &pins;
      double valFI; // force I value
      double rngFI; // FI range
      double rngMV; // MV range
      double posCV; // positive clamp V
      double negCV; // negative clamp V
      double resistor;
    };

    std::vector<FITest> TestCases = {
    // pins,  valFI,  rngFI, rngMV, posCV, negCV, resistor
      {vidh,   4e-6,   5e-6,     1,     1,    -1,  100.0e3 },
      {vidh,  40e-6,  50e-6,     5,     5,    -5,  100.0e3 },
      {vidh, 100e-6, 500e-6,    25,    25,   -25,  100.0e3 },
      {vidh, 400e-6, 500e-6,    50,    50,    -1,  100.0e3 },

      {viah,   4e-3,   5e-3,     1,     1,    -1,       10 },
      {viah,   4e-2,   5e-2,     1,     1,    -1,       10 },
      {viah,    0.4,    0.5,     5,     5,    -5,       10 },
      {viah,   0.75,      5,    10,    10,   -10,       10 },
    };

    unsigned const cntMax(TestCases.size());
    unsigned cnt(0);
    for (const FITest& testcase : TestCases) {
      const PinML &pins(testcase.pins);

      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax <<
        ", pins," << pins.GetName() <<
        ", valFI," << testcase.valFI <<
        ", rngFI," << testcase.rngFI <<
        ", rngMV," << testcase.rngMV <<
        ", posCV," << testcase.posCV <<
        ", negCV," << testcase.negCV <<
        ", resistor," << testcase.resistor ;
      subTestHeader(stm.str(), 3);

      if (testcase.posCV > 25) {
        VERBOSE(VI.SetRailsV(pins, testcase.posCV, -1));
      }

      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.SetMeasureVRange(pins, FPVI_MVRANGE_DEF));
      VERBOSE(VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(pins, FPVI_FI_DEF));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(VI.SetMeasureSamples(pins, 10));
      VERBOSE(VI.SetMeasureVRange(pins, testcase.rngMV));

      VERBOSE(VI.SetMeasureVRange(pins, testcase.rngMV));
      VERBOSE(VI.SetClampsV(pins, testcase.posCV, testcase.negCV));
      VERBOSE(VI.ForceI(pins, testcase.valFI));

      stm.str(""); stm.clear();
      stm << "Check " << pins <<
        ", valFI," << testcase.valFI <<
        ", rngFI," << testcase.rngFI <<
        ", rngMV," << testcase.rngMV <<
        ", posCV," << testcase.posCV <<
        ", negCV," << testcase.negCV <<
        ", resistor," << testcase.resistor ;
      StringS msg(stm.str().c_str());
      BREAKPOINT("TestVIGDT After FI Setup", msg, 1);
      
      VERBOSE(TIME.Wait(5_msec)); // force settling

      double expV(testcase.valFI * testcase.resistor);
      FloatM1D measureRes;
      VERBOSE(VI.MeasureVAverage(pins, measureRes, expV));
      VERBOSE_CHECK_CLOSE(pins, expV, measureRes, expV * PRECISION);

      VERBOSE(VI.MeasureIAverage(pins, measureRes, testcase.valFI));
      VERBOSE_CHECK_CLOSE(pins, testcase.valFI, measureRes, testcase.valFI * PRECISION);

      stm.str(""); stm.clear();
      stm << "Check " << pins <<
        ", expMV," << testcase.valFI * testcase.resistor <<
        ", expMI," << testcase.valFI ;
      msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT After Measure", msg, 1);

      // restore pins back to their defaults
      VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(pins));
      VERBOSE(VI.ForceI(pins, FPVI_FI_DEF));
      VERBOSE(VI.ClearMeasurements(pins));
      VERBOSE(VI.SetMeasureSamples(pins, FPVI_MEASURE_SAMPLES_DEF));
    }
  }

  subTestHeader("Trigger");
  {
    const PinML trigpinSrc("trigpin1");
    const PinML trigpinMeas("trigpin2");

    std::vector<VITriggerTypeS> testTriggers { VI_TRIGGER_START, VI_TRIGGER_STEP };
    unsigned const cntMax(testTriggers.size());
    unsigned cnt(0);
    const PinML testPins("viah");

    for (const auto& trigger : testTriggers) {
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testPins.GetName() << ", " << trigger;

      VERBOSE(VI.ConnectSourceTrigger(testPins, trigger, SyncRefTrigOutShared1ToallVi));
      VERBOSE(VI.ConnectMeasureTrigger(testPins, trigger, SyncRefTrigOutShared5ToallVi));

      stm.str(""); stm.clear();
      stm << "Check " << testPins <<
        ", srcTrig," << SyncRefTrigOutShared1ToallVi <<
        ", measTrig," << SyncRefTrigOutShared5ToallVi ;
      StringS msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT After Connect Trigger", msg, 1);

      VERBOSE(VI.DisconnectSourceTrigger(testPins, trigger));
      VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigger));

      stm.str(""); stm.clear();
      stm << "Check " << testPins << ", srcTrig,{empty string}, measTrig,{empty string}";
      msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT After Disconnect Trigger", msg, 1);
    }
  }

  subTestHeader("Ripple");
  {
    // Ripple mode checkbox is editable but FPVI only support VI_RIPPLE_INVERTED
    // RegisterProperty in UTL_VI_GDT_Instrument
    const PinML testPins("vidh");

    VERBOSE(VI.ConnectRipple(testPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    stm.str(""); stm.clear();
    stm << "Check " << testPins << ", VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED";
    StringS msg = stm.str().c_str();
    BREAKPOINT("TestVIGDT After VI.ConnectRipple", msg, 1);

    VERBOSE(VI.DisconnectRipple(testPins));
    stm.str(""); stm.clear();
    stm << "Check " << testPins << ", VI_RIPPLE_DISCONNECTED, VI_RIPPLE_NONINVERTED";
    msg = stm.str().c_str();
    BREAKPOINT("TestVIGDT After VI.DisconnectRipple", msg, 1);
  }

  subTestHeader("Bandwidth");
  {
    const PinML pins1_3("pin1ah+pin3ah");

    VERBOSE(VI.SetAmmeterCompensation(pins1_3, true));
    stm.str(""); stm.clear();
    stm << "Check " << pins1_3 << ", SetAmmeterCompensation enabled";
    StringS msg = stm.str().c_str();
    BREAKPOINT("TestVIGDT After VI.SetAmmeterCompensation", msg, 1);

    // Restore to default
    VERBOSE(VI.SetAmmeterCompensation(pins1_3, false));
    VERBOSE(VI.Force(pins1_3, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(pins1_3, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache
    stm.str(""); stm.clear();
    stm << "Check " << pins1_3 << ", SetAmmeterCompensation disabled";
    msg = stm.str().c_str();
    BREAKPOINT("TestVIGDT After VI.SetAmmeterCompensation", msg, 1);

    const PinML testPins("viah");
    const double setFreq(12500.0);
    const double expFreq(20000.0);
    VERBOSE(VI.SetBandwidth(testPins, setFreq));
    stm.str(""); stm.clear();
    stm << "Check " << testPins << ", bandwidth expected frequency," << expFreq;
    msg = stm.str().c_str();
    BREAKPOINT("TestVIGDT After VI.SetBandwidth", msg, 1);

    // Restore to default
    VERBOSE(VI.SetBandwidth(testPins, FPVI_BANDWIDTH_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  }

  subTestHeader("Transient Detect");
  {
    struct TestTransientLimits {
      const PinML &pins;
      bool isForceV;
      VITransientStatusS limMode;
      double highLim;
      double lowLim;
      double forceHighLim; // value to force to trigger HIGHLIMIT alarm
      double forceLowLim; // value to force to trigger LOWLIMIT alarm
      double forceRange;
      double clampMax;
      double clampMin;
      double railMax;
      double railMin;
    };

    const PinML vidh("vidh");
    std::vector<TestTransientLimits> const testCases = {
      // pins, isForceV,                limMode,  highLim,   lowLim, forceHighLim, forceLowLim, forceRange, clampMax,  clampMin,             railMax,             railMin
      {  vidh,     true, VI_TRANSIENT_TRIP_BOTH,      1.0,     -1.0,          1.1,        -1.1,       60.0, 100.0e-3, -100.0e-3, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN }, // Test VI_MEASURE_V highLim > lowLim ranges
      {  vidh,    false, VI_TRANSIENT_TRIP_HIGH,  50.0e-6, -50.0e-6,      55.0e-6,    -55.0e-6,   500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN }, // Test VI_MEASURE_I TRIP_HIGH/LOW/BOTH functionality
      {  vidh,    false, VI_TRANSIENT_TRIP_BOTH,  50.0e-6, -50.0e-6,      55.0e-6,    -55.0e-6,   500.0e-6,     10.0,     -10.0, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN }, // Test VI_MEASURE_I highLim > lowLim ranges
    };

    unsigned idx(0);
    const unsigned numCases(testCases.size());
    for (const TestTransientLimits& testCase : testCases) {
      const PinML &pins(testCase.pins);

      stm.str(""); stm.clear();
      stm << "Subtest " << (++idx) << "/" << numCases << ", SetTransientLimits"
        ", pins," << pins <<
        ", limMode," << testCase.limMode <<
        ", highLim," << testCase.highLim <<
        ", lowLim," << testCase.lowLim <<
        ", forceHighLim," << testCase.forceHighLim <<
        ", forceLowLim," << testCase.forceLowLim <<
        ", forceRange," << testCase.forceRange <<
        ", clampMax," << testCase.clampMax <<
        ", clampMin," << testCase.clampMin ;
      subTestHeader(stm.str(), 3);

      const bool isForceV(testCase.isForceV);
      const VIForceTypeS forceType(isForceV ? VI_FORCE_V : VI_FORCE_I);
      const VIMeasureTypeS measType(isForceV ? VI_MEASURE_V : VI_MEASURE_I);

      VERBOSE(VI.SetRailsV(pins, testCase.railMax, testCase.railMin));
      VERBOSE(VI.Wait(pins));
      VERBOSE(VI.ReadAlarms(pins));
      VERBOSE(VI.Force(pins, forceType, 0.0, testCase.forceRange, testCase.clampMax, testCase.clampMin));
      VERBOSE(TIME.Wait(10e-3));
      VERBOSE(VI.SetTransientLimits(pins, measType, testCase.limMode, testCase.highLim, testCase.lowLim));

      stm.str(""); stm.clear();
      stm << "Check " << pins <<
        ", transient type," << measType <<
        ", transient mode," << VITransientStatusS(testCase.limMode) <<
        ", highLim," << testCase.highLim <<
        ", lowLim," << testCase.lowLim ;
      StringS msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT After VI.SetTransientLimits", msg, 1);

      // Restore default conditions
      VERBOSE(VI.DisableTransientDetect(pins));
      VERBOSE(VI.Force(pins, forceType, (isForceV ? FPVI_FV_DEF : FPVI_FI_DEF), (isForceV ? FPVI_FVRANGE_DEF : FPVI_IRANGE_DEF), (isForceV ? FPVI_CI_MAX_DEF : FPVI_CV_MAX_DEF), (isForceV ? FPVI_CI_MIN_DEF : FPVI_CV_MIN_DEF)));
      VERBOSE(VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.Wait(pins));

      stm.str(""); stm.clear();
      stm << "Check " << pins << "transient detect disabled";
      msg = stm.str().c_str();
      BREAKPOINT("TestVIGDT End VI.SetTransientLimits", msg, 1);
    }
  }

  // restore
  VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(testPins));
  VERBOSE(VI.SetRailsV(testPins, 0, 0, VI_RAILS_BALANCED));
  VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
  VERBOSE(VI.EnableAutomaticRails(testPins));
  VERBOSE(VI.SetConfigIndependent(testPins));
  VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
  VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_MVRANGE_DEF, FPVI_CI_MAX_DEF));
  VERBOSE(VI.ClearMeasurements(testPins));
  VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_DEF));
  VERBOSE(VI.SetBandwidth(testPins, FPVI_BANDWIDTH_DEF));
}

TEST(TestWaveformGDT)
{
  PrintTestName();

  const PinML viah("viah");
  const PinML &testPins(viah);
  std::ostringstream stm;
  UnitTestSetupObjects setupObjects("SyncTableBasic");

  struct TestWaveform {
    std::shared_ptr<Waveform> wf;
    double valForce;
    int rngIndex;
    unsigned measSamples;
    bool isArbitrary;
  };

  auto genArbWfData = [](double start, double end, unsigned samples) -> FloatS1D {
    FloatS1D wfDataS1D(samples);
    const double step((end - start) / samples);
    double wfVal(start);
    unsigned index(0);
    for (RWFloatS1DIter dataItr(wfDataS1D.Begin()); !dataItr.End(); ++dataItr) {
      *dataItr = wfVal;
      wfVal += (++index % 6 == 0) ? -(step * 3) : step;
    }
    return wfDataS1D;
  };

  std::vector<TestWaveform> testWaveforms {
    { std::make_shared<RampWaveform>(RampWaveform(
      /*   name, pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, isArbitrary */
      "rampWf1", viah,  45e-3,      5e-3,     100,         0, 500e-3,       2500, VI_FORCE_I)),    44e-3,       10,         300,       false },
    { std::make_shared<TriangleWaveform>(TriangleWaveform(
      /*       name, pins,  start, stop/peak, samples, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, isArbitrary */
      "triangleWf1", viah,    1.0,      -0.5,      12,         0,    2.5,       4000, VI_FORCE_V)),      1.2,        0,          12,       false },
    { std::make_shared<SineWaveform>(SineWaveform(
      /*   name, pins, amplitude,  offset, frequency, phase, samples, loopCount,  range,  forceType,    valForce, rngIndex, measSamples, isArbitrary */
      "sineWf1", viah,       1.5,       0,       900,     0,       4,         0,    2.5,  VI_FORCE_V)),      0.1,        0,          12,       false },
    { std::make_shared<SineWaveform>(SineWaveform(
      "sineWf2", viah,     10e-3,       0,     7.345,  PI/2,     233,         1,  50e-3,  VI_FORCE_I)),   1.0e-6,        9,         233,        true },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      /*        name, pins,                           wfData, loopCount,  range, sampleRate, forceType   , valForce, rngIndex, measSamples, isArbitrary */
      "arbitraryWf1", viah, genArbWfData(  1.0,  -0.5,   12),         0,    2.5,       4000, VI_FORCE_V)),      1.2,        0,          12,        true },
  };

  const ArgSelector<unsigned> DataOffsets({0, 3, 5}); // arbitrary data start offset
  const ArgSelector<double> DataRanges({1, 0.5, 0.3}); // arbitrary data num of samples (in ratio)

  std::vector<VITriggerTypeS> testTriggers { static_cast<VI_TRIGGER_TYPE>(-1), VI_TRIGGER_START, VI_TRIGGER_STEP };
  unsigned const cntMax(testWaveforms.size() * testTriggers.size());
  unsigned cnt(0);
  for (const auto& trigger : testTriggers) {
    unsigned ram(0);
    for (auto& testWf : testWaveforms) {
      Waveform *wf = testWf.wf.get();
      const PinML& pins(wf->getPins());
      const bool isArbitrary = testWf.isArbitrary;
      const unsigned arbiStart = isArbitrary ? DataOffsets.pick(cnt) : 0 ;
      const unsigned numSamples = isArbitrary ? round(DataRanges.pick(cnt) * testWf.measSamples) : testWf.measSamples ;

      stm.str(""); stm.clear();
      stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << pins.GetName() << ", ";
      if (trigger == -1) {
        stm << "VI_TRIGGER_TYPE::VI_TRIGGER_CPU";
      }
      else {
        stm << trigger;
      }
      stm << ", " << wf->print();
      subTestHeader(stm.str(), 3);

      const double wfRange(wf->getRange());
      VERBOSE(VI.InitializeMeasure(pins));
      VERBOSE(VI.SetInvalidMeasureValue(pins, INVALID_MEASURE_VALUE));

      wf->setup(); // waveform definition.
      if (isArbitrary) {
        ram += numSamples;
        stm.str(""); stm.clear();
        stm << "arbitrary wf data, arbiStart," << arbiStart << ", numSamples," << numSamples << ", ram," << ram << "\n";
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.SelectWaveform(wf->getName(), wf->getPins(), arbiStart, numSamples));
      }
      else {
        wf->select();
      }

      if (wf->getForceType() == VI_FORCE_V) {
        VERBOSE(VI.SetMeasureIRange(pins, FPVI_IRANGE_DEF));
        VERBOSE(VI.SetClampsI(pins, FPVI_CI_MAX_DEF, -FPVI_CI_MAX_DEF));
        VERBOSE(VI.ForceV(pins, testWf.valForce, wfRange));
      }
      else {
        VERBOSE(VI.SetMeasureVRange(pins, FPVI_MVRANGE_DEF));
        VERBOSE(VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
        VERBOSE(VI.ForceI(pins, testWf.valForce, wfRange));
      }
      VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE));
      VERBOSE(VI.Gate(pins, VI_GATE_ON));
      VERBOSE(TIME.Wait(3_msec));

      if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
        VERBOSE(VI.ConnectSourceTrigger(pins, trigger, SyncRefTrigOutShared1ToallVi));
        VERBOSE(VI.ConnectMeasureTrigger(pins, trigger, SyncRefTrigOutShared5ToallVi));
      }

      VERBOSE(VI.PrepareWaveform());
      StringS msg = "Check Loaded Waveform, " + StringS(wf->print().c_str());
      BREAKPOINT("GDT Test After Waveform Load", msg, 1);

      const unsigned samples(testWf.measSamples);
      const double sampleRate(wf->getSampleRate());
      const double measDelay(1.0 / sampleRate);
      VERBOSE(VI.SetBandwidth(pins, 160_kHz));
      if (wf->getForceType() == VI_FORCE_V) {
        VERBOSE(VI.SetMeasureVRange(pins, wfRange));
      }
      else {
        VERBOSE(VI.SetMeasureIRange(pins, wfRange));
      }

      // measure setup for CPU trigger.
      VI_MEASURE_TYPE measType(wf->getForceType() == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I);
      if (trigger != VI_TRIGGER_START && trigger != VI_TRIGGER_STEP) { // CPU trigger
        VERBOSE(VI.StartMeasure(pins, measType, VI_MEASURE_SAMPLES, wfRange, samples, measDelay));
      }

      wf->start();
      wf->stop();
      // test multiple waveforms, not delete
      // wf->deleteWf();

      if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
        VERBOSE(VI.DisconnectSourceTrigger(pins, trigger));
        VERBOSE(VI.DisconnectMeasureTrigger(pins, trigger));
      }

      VERBOSE(VI.Wait(pins));
    }

    BREAKPOINT("GDT Test After Waveform Load", "Check All Loaded Waveforms", 1);
    for (auto& testWf : testWaveforms) {
      testWf.wf->deleteWf();
    }
  }

  //restore
  VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(testPins));
  VERBOSE(VI.SetRailsV(testPins, 0, 0, VI_RAILS_BALANCED));
  VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
  VERBOSE(VI.EnableAutomaticRails(testPins));
  VERBOSE(VI.SetConfigIndependent(testPins));
  VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
  VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_MVRANGE_DEF, FPVI_CI_MAX_DEF));
  VERBOSE(VI.ClearMeasurements(testPins));
  VERBOSE(VI.SetMeasureSamples(testPins, FPVI_MEASURE_SAMPLES_DEF));
}
