#include "UTL_ModDemodDectCalc.h"
#include "BufferedData.h"
#include "ModDemodBaseCalcImpl.h"
#include "ModDemodDectCalcImpl.h"


namespace UTL {
namespace APPS {

// constructor
DectCalc::DectCalc(const StringS &CalcName, const PinM &MeasurePin)
    : BaseCalc(std::move(std::unique_ptr<DectCalcImpl>(
          new DectCalcImpl(CalcName, MeasurePin)))) {}

// destructor
DectCalc::~DectCalc() {}

//***********************************
//      Signal Description
//***********************************

//***************************************************************

//****************************************************
//        Demodulation Specific Configuration
//****************************************************

void DectCalc::SignalSetSampleRate(const FloatS &captureSampleRate) {
  calc()->setup()->SetCalcSampleRate(captureSampleRate);
}

void DectCalc::SignalSetFourierScaleFactor(
    const DectFourierScaleFactor &scaleFactor) {
  calc()->setup()->SetFourierScaleFactor(dect::convert(scaleFactor));
}

void DectCalc::SignalSetSubcarrierScaleFactor(
    const DectSubcarrierScaleFactor &scaleFactor) {
  calc()->setup()->SetSubcarrScaleFactor(dect::convert(scaleFactor));
}

void DectCalc::SignalSetMcs(const DectMcs &Mcs) { calc()->setup()->SetMcs(Mcs); }

// Sets the number of offset samples from the beginning of the capture to the
// start of the data used for calculation
void DectCalc::DemodSetOffsetSamples(const UnsignedM &OffsetSamples) {
  calc()->setup()->SetOffsetSamples(OffsetSamples);
}
// Returns the number of offset samples from the beginning of the capture to the
// start of the calc
UnsignedM DectCalc::DemodGetOffsetSamples() {
  return calc()->setup()->CalcOffsetSamples();
}

// Sets the number of measure samples used for calculation
void DectCalc::DemodSetCalcSamples(const UnsignedS &CalcSamples) {
  calc()->setup()->SetCalcSamples(CalcSamples);
}
// Returns the number of measure samples used for calculation
UnsignedS DectCalc::DemodGetCalcSamples() {
  return calc()->setup()->CalcSamples();
}

FloatS DectCalc::SignalGetSampleRate() const {
  return calc()->setup()->SampleRate();
}

DectFourierScaleFactor DectCalc::SignalGetFourierScaleFactor() const {
  return dect::convertToDftScale(calc()->setup()->GetFourierScaleFactor());
}

DectSubcarrierScaleFactor DectCalc::SignalGetSubcarrierScaleFactor() const {
  return dect::convertToScScale(calc()->setup()->GetSubcarrScaleFactor());
}

DectMcs DectCalc::SignalGetMcs() const { 
  
  switch (calc()->setup()->GetMcs())
  {
  case 0:
  return MCS_0;
  break;

  case 1:
  return MCS_1;
  break;

  case 2:
  return MCS_2;
  break;

  case 3:
  return MCS_3;
  break;

  case 4:
  return MCS_4;
  break;

  case 5:
  return MCS_5;
  break;

  case 6:
  return MCS_6;
  break;

  case 7:
  return MCS_7;
  break;

  case 8:
  return MCS_8;
  break;
  
  default:
    break;
  }
  
  return MCS_0; 
}

void DectCalc::DemodEnableFrequencyCorrection(const BoolS &enable) {
  calc()->setup()->EnableFrequencyCorrection(enable);
}

BoolS DectCalc::DemodIsFrequencyCorrectionEnabled() const {
  return calc()->setup()->GetEnableFrequencyCorrection();
}

void DectCalc::DemodEnablePhaseTracking(const BoolS &enable) {
  calc()->setup()->EnablePhaseTracking(enable);
}

BoolS DectCalc::DemodIsPhaseTrackingEnabled() const {
  return calc()->setup()->GetEnablePhaseTracking();
}

void DectCalc::DemodEnableMagTracking(const BoolS &enable) {
  calc()->setup()->EnableMagTracking(enable);
}

BoolS DectCalc::DemodIsMagTrackingEnabled() const {
  return calc()->setup()->GetEnableMagTracking();
}

void DectCalc::DemodSetTriggerMode(const DectTrigger &trigger) {
  if (trigger == DECT_TRIGGERED) {
    calc()->setup()->EnableTrigger(true);
  } else {
    calc()->setup()->EnableTrigger(false);
  }
}

DectTrigger DectCalc::DemodGetTriggerMode() const {
  if (calc()->setup()->GetEnableTrigger()) return DECT_TRIGGERED;

  return DECT_FREE_RUN;
}

void DectCalc::DemodSetEqualizer(const DectEqualizationType &equalizer) {
  calc()->setup()->SetEqualization(dect::convert(equalizer));
}

DectEqualizationType DectCalc::DemodGetEqualizer() const {
  return dect::convert(calc()->setup()->GetEqualization());
}

void DectCalc::SignalSetStfCoverSequence(const BoolS &enable) {
  calc()->setup()->SetStfCoverSequence(enable);
}

BoolS DectCalc::SignalGetStfCoverSequence() const {
  return calc()->setup()->GetStfCoverSequence();
}

auto DectCalc::calc() -> DectCalcImpl * {
  return static_cast<DectCalcImpl *>(BaseCalc::calc());
}

auto DectCalc::calc() const -> DectCalcImpl const * {
  return static_cast<DectCalcImpl const *>(BaseCalc::calc());
}

//**********************************************************
// Demodulation Results Settings
//**********************************************************
// The following methods are used to specify which results the demod should
// calculate
void DectCalc::DemodEnable(const BoolS value) {
  calc()->setup()->EnableCalc(value);
}

void DectCalc::DemodEnableConstellation(BoolS value) {
  calc()->setup()->SetEnableConstellation(value);
}


void DectCalc::DemodEnableDbg(const IntS value) {
  calc()->setup()->SetDebug(value);
}

IntS DectCalc::DemodGetDebugValue() { return calc()->setup()->GetDebug(); }


BoolS DectCalc::DemodIsConstellationEnabled() {
  return calc()->setup()->GetEnableConstellation();
}
// other methods:
void DectCalc::Print() { std::cout << *this; }

std::ostream &operator<<(std::ostream &os, const DectCalc &DectCalc) {
  os << "======== BEGIN: Signal and Demodulator settings: =============="
     << std::endl;
  os << "*********    Signal Settings: ********* " << std::endl;
  os << "Dect calc name     :  " << DectCalc.calc()->setup()->CalcName()
     << std::endl;
  os << "Pin                :  " << DectCalc.calc()->setup()->CapturePin()
     << std::endl;
  os << "Analysis Samples   :  " << DectCalc.calc()->setup()->CalcSamples()
     << std::endl;
  os << "Analysis Offset    :  "
     << DectCalc.calc()->setup()->CalcOffsetSamples() << std::endl;

  os << "======== END: Signal and Demodulator settings  ================="
     << std::endl;

  return os;
}

}  // namespace APPS
}  // namespace UTL
