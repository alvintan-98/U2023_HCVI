//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf_properties.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-09-12 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers 
#include "rf_properties.h" // First include to assure can compile standalone.
#include "rf_lb_main.h"
#include "rfAutoCal_Factors.h"

// c++
#include <fstream>
#include <iomanip>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GLOBALS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace RFS
{
  // common properties object
  PROPERTIES* PROPERTIES::_instance = NULL;
  PROPERTIES* PRS = PROPERTIES::Instance();
  
  //validation constraints for modulated power meter measurement
  //based off NRPZXX manual limits
  static const double AUTOCAL_POW_METER_MIN_APERTURE = 10e-6;
  static const double AUTOCAL_POW_METER_MAX_APERTURE = 2.0;
  static const double AUTOCAL_POW_METER_MIN_AVERAGES = 1;
  static const double AUTOCAL_POW_METER_MAX_AVERAGES = 10000;
  static const double AUTOCAL_POW_METER_MIN_DUTY_CYCLE = 0.01;
  static const double AUTOCAL_POW_METER_MAX_DUTY_CYCLE = 1;
  static const double AUTOCAL_POW_METER_USER_TIMEOUT = 2.5;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RFS;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_CLOSE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_CLOSE::Read(RFAutoCalStatusS& value)
{
  // close loadboard
  if ((value = LB_MAIN::Close()) != RF_AUTOCAL_OK)
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to close loadboard", NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AUTOCAL_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // if valid load board
  if (LB_MAIN::Valid()) 
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());

    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
    if ((st.ConnectMode == RF_AUTOCAL_THRU) || (st.ConnectMode == RF_AUTOCAL_THRU_10DB))
    {
      if (!theLbrd.hasSwitches())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No switching available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

      utl_IPinMLIter piter, piterPair;
      utl_IPinML pairedPin = UTL_GetInternalPinML(st.PairedPins);
      for (piter = pins.Begin(), piterPair = pairedPin.Begin(); (!piter.End()) && (!piterPair.End()); piter++, piterPair++)
      {
        int port = (*piter).GetBoardChannel();
        int pairedPort = (*piterPair).GetBoardChannel();
        if (!theLbrd.Switches().IsValid(port, pairedPort))
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unsupported port pair", NO_SITES, "Port 1", IntS(port), "Port 2", IntS(pairedPort), __FILE__, __LINE__);
          return false;
        }
      }
    }

    if ((st.ConnectMode == RF_AUTOCAL_POWER_SENSOR))
    {
      if (!theLbrd.hasMeter())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No PowerMeter available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

      utl_IPinMLIter piter, piterPair;
      bool meter[2] = { false, false };
      int port1;
      for (piter = pins.Begin(); !piter.End(); piter++)
      {
        int port = (*piter).GetBoardChannel();
        int meterid = theLbrd.MeterID(port);
        if (meter[meterid-1] == true)
        {
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Ports cannot be done in parallel", NO_SITES, "Port 1", IntS(port1), "Port 2", IntS(port), __FILE__, __LINE__);
          return false;
        }
        else
          meter[meterid-1] = true;
        port1 = port;
      }
    }
  }
  else
		return false;
	return true;
}

void AUTOCAL_CONNECT::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  if (LB_MAIN::Valid())
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());
    if (!theLbrd.hasSwitches())
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No switching available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
    switch(st.Task)
    {
      case UTL_RF_AUTOCAL_CONNECT_TASK:
      {
        utl_IPinMLIter piter, rpiter;
        utl_IPinML iR_Pin;
        if (st.PairedPins != UTL_VOID)
          iR_Pin = UTL_GetInternalPinML(st.PairedPins);
        utl_IREnumSIter connModeiter(st.ConnectMode, piter);
        bool doPairedPin = false;
        if (st.PairedPins != UTL_VOID)
        {
          doPairedPin = true;
          rpiter = iR_Pin.Begin();
        }
        theLbrd.Switches().StartConnections();
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
          SITE site = (*piter).GetSite();
          int instance = (*piter).GetInstance();
          int channel = (*piter).GetBoardChannel();
          int rchannel = 0;
          if (doPairedPin)
            rchannel = (*rpiter).GetBoardChannel();
          theLbrd.Switches().Connect(st.ConnectMode, channel, rchannel);
          PRS->AutocalConnectMode()->SetCache(instance, *connModeiter);
          _mode = st.ConnectMode;
          if (doPairedPin)
            ++rpiter;
        }
        theLbrd.Switches().EndConnections();
      }
      break;
  
      case UTL_RF_AUTOCAL_POWER_TASK:
      {
        theLbrd.Switches().StartConnections();
        utl_IPinMLIter piter;
        utl_IREnumSIter connModeiter(st.ConnectMode, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
          SITE site = (*piter).GetSite();
          int instance = (*piter).GetInstance();
          int channel = (*piter).GetBoardChannel();
          theLbrd.Switches().Connect(st.ConnectMode, channel);
          PRS->AutocalConnectMode()->SetCache(instance, *connModeiter);
        }
        theLbrd.Switches().EndConnections();
      }
      break;
    }
  }
}

void AUTOCAL_CONNECT::Connect(RF_AUTOCAL_CONNECT_MODE mode,
                              int instA, int instB)
{
  if (LB_MAIN::Valid())
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());
    if (!theLbrd.hasSwitches())
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No switching available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    theLbrd.Switches().StartConnections();
    // Instance and port numbers are the same for RF, starting from 1:
    theLbrd.Switches().Connect(mode, (unsigned)instA, (unsigned)instB);
    PRS->AutocalConnectMode()->SetCache(instA, mode);
    _mode = mode;
    theLbrd.Switches().EndConnections();
  }  
}

void AUTOCAL_CONNECT::PrepareToZeroMeters()
{
    if (LB_MAIN::Valid())
    {
        LB_MAIN &theLbrd(LB_MAIN::LB());
        if (theLbrd.hasSwitches())
        {
            theLbrd.Switches().StartConnections();
            theLbrd.Switches().PrepareToZeroMeters();
            theLbrd.Switches().EndConnections();
        }

        // preserve previous behavior when zero'ing (Connect() above used to be called with Port1 to Port3 THRU)
        // cache the same way as before
        PRS->AutocalConnectMode()->SetCache(1, RF_AUTOCAL_THRU);
        _mode = RF_AUTOCAL_THRU;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_CONNECT_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
AUTOCAL_CONNECT_MODE::AUTOCAL_CONNECT_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE>(property_id, description, RF_PORT::RF_PORT_NUM, RF_AUTOCAL_DISCONNECTED)
{
  AddConstraint(RF_AUTOCAL_DISCONNECTED);
  AddConstraint(RF_AUTOCAL_OPEN);
  AddConstraint(RF_AUTOCAL_SHORT);
  AddConstraint(RF_AUTOCAL_50OHM);
  AddConstraint(RF_AUTOCAL_75OHM);
  AddConstraint(RF_AUTOCAL_THRU);
  AddConstraint(RF_AUTOCAL_THRU_10DB);
  AddConstraint(RF_AUTOCAL_POWER_SENSOR);
  AddConstraint(RF_AUTOCAL_NOISE_SOURCE);
  AddConstraint(RF_AUTOCAL_EXTERNAL_SOURCE);
  AddConstraint(RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER::Write(const UTL_GENERIC_STRUCT& value)
{
  // if LB is open
  if (LB_MAIN::Valid())
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());
    if (!theLbrd.hasSource())
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No source is available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    // set frequency and level
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
    if (!theLbrd.Source().SetFrequency(st.Frequency[SITE_1][0]))
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to set external source frequency", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    else if (!theLbrd.Source().SetPowerLevel(st.Level[SITE_1][0]))
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to set external source level", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
}

//------------------------------------------------------------------------------
// AUTOCAL_EXTERNAL_SOURCE_ON_OFF
//------------------------------------------------------------------------------
AUTOCAL_EXTERNAL_SOURCE_ON_OFF::AUTOCAL_EXTERNAL_SOURCE_ON_OFF(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
UTL_PROPERTY_ENUM_S<RF_EXTERNAL_SOURCE>(property_id, description, RF_EXTERNAL_SOURCE_OFF)
{
  AddConstraint(RF_EXTERNAL_SOURCE_OFF);
  AddConstraint(RF_EXTERNAL_SOURCE_ON);
}

void AUTOCAL_EXTERNAL_SOURCE_ON_OFF::Write(const RFExternalSourceS& mode)
{
  // if LB is open
  if (LB_MAIN::Valid())
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());
    if (!theLbrd.hasSource())
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No source is available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    // set external source on/off
    if (theLbrd.Source().SetRFOn(mode == RF_EXTERNAL_SOURCE_ON))
      UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(20e-3);
    else
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to set external source", NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_FACTORS_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    void fill_sim_values(const utl_IPinML& pins, FloatM2D& value, RFAutoCalConnectModeS mode) {
        int valueSize = value.GetSize(1);
        if (valueSize < 2)
            return;
        utl_IPinMLIter piter;
        int numFactors = RFS::AutoCal_Factors::factorsPerMode(mode);
        assert(numFactors <= 0);
        for (piter = pins.Begin(); !piter.End(); ++piter) {
            SITE site = (*piter).GetSite();
            int index = (*piter).GetPinIndex();

            int factor = 0;
            // Because the first value written is 0 the case of a frequency range is
            // handled: 0 frequencies returned.
            value[site][index][factor++] = 0; // s11 real
            value[site][index][factor++] = 0; // s11 imag
            if (numFactors == 4 && valueSize >= 8) {
                value[site][index][factor++] = 1; // s21 real
                value[site][index][factor++] = 0; // s21 imag
                value[site][index][factor++] = 1; // s12 real
                value[site][index][factor++] = 0; // s12 imag
                value[site][index][factor++] = 0; // s22 real
                value[site][index][factor++] = 0; // s22 imag
            }
            if (mode == RF_AUTOCAL_NOISE_SOURCE && valueSize >= 17) {
                value[site][index][factor++] = 15; // ENR
                value[site][index][factor++] = 0; // s11 real hot
                value[site][index][factor++] = 0; // s11 imag hot
                value[site][index][factor++] = 0; // s11 real cold
                value[site][index][factor++] = 0; // s11 imag cold
                // TODO: Why are we copying/storing these?  Assume they are in the file for the sake of using the standard S2P format, but we don't need them here.  They are already special cased...
                value[site][index][factor++] = 0; // unused sxx real
                value[site][index][factor++] = 0; // unused sxx imag
                value[site][index][factor++] = 0; // unused sxx real
                value[site][index][factor++] = 0; // unused sxx imag
            }
        } // for (piter)
    }
}

void AUTOCAL_FACTORS_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
  if (LB_MAIN::Valid()) {
      LB_MAIN &theLbrd(LB_MAIN::LB());
      if (!theLbrd.hasFactors())
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No CalFactors available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      ReadInternal(pins, value);
  }
}

int AUTOCAL_FACTORS_READ::ComputeValueSize(int numFreqs, RFAutoCalConnectModeS mode)
{
    int needSize;
    int numCharFactors = RFS::AutoCal_Factors::factorsPerMode(mode);
    if (numCharFactors <= 0) return 0;
    if (1 == numFreqs) {
        needSize = numCharFactors*2; // complex
        if (mode == RF_AUTOCAL_NOISE_SOURCE)
            needSize += 1/*ENR*/+4/*s-params*/*2;
    }
    else {
        // Caller doesn't know how many cal freqs are coming.
        // Write #freqs first, then a frequency before each block of data.
        needSize = 1/*# freqs*/+numFreqs*(1/*freq*/+numCharFactors*2);
        // TODO: Not handling bands of noise source data yet
        assert(mode != RF_AUTOCAL_NOISE_SOURCE);
    }
    return needSize;
}

int AUTOCAL_FACTORS_READ::ReadInternal(const utl_IPinML& pins, FloatM2D& value)
{
  LB_MAIN &theLbrd(LB_MAIN::LB());
  static const int sp4[] = { 11, 21, 12, 22 };
  static const int sp1[] = { 1 };

  AUTOCAL_FACTORS_READ_DATA *st = PRS->AutocalFactorsReadData();
  RFAutoCalConnectModeS mode = st->_mode;
  int maxNeedSize = ComputeValueSize(1, mode);
  int valueSize = value.GetSize(1);
  bool reportSizeErr = maxNeedSize > valueSize || pins.GetNumPins() > value.GetSize(2);
  bool dontCollectData = value == UTL_VOID || reportSizeErr;

  bool getFreqRange = st->_frequencies2 != UTL_VOID;
  if (using_sim || !getFreqRange && value == UTL_VOID) {
    if (!dontCollectData)
        fill_sim_values(pins, value, mode);
    // If "value" is UTL_VOID then all we want to know is how much space we need.
    // If frequencies2 is UTL void then we are returning only one value.
    return maxNeedSize;
  }
  bool twoPins = false;
  utl_IPinML pairedPin; // must have longer lifetime than piterPair
  utl_IPinMLIter piterPair;
  if (mode == RF_AUTOCAL_THRU || mode == RF_AUTOCAL_THRU_10DB)    {
    assert(st->_pin != UTL_VOID);
    pairedPin = UTL_GetInternalPinML(st->_pin);
    assert(pairedPin != pins);
    assert(pairedPin.GetNumPins() == pins.GetNumPins());
    twoPins = true;
    piterPair = pairedPin.Begin();
  }
  FloatM1D &frequencies  = st->_frequencies;
  FloatM1D &frequencies2 = getFreqRange ? st->_frequencies2 : frequencies;
  utl_IPinMLIter piter(pins.Begin());
  utl_IRFloatM1DIter i_frequency (frequencies, piter);
  utl_IRFloatM1DIter i_frequency2(frequencies2, piter);

  for (; !piter.End(); ++piter) {
    int port1 = (*piter).GetBoardChannel();
    int port2 = -1;
    if (twoPins) { port2 = (*piterPair).GetBoardChannel(); ++piterPair; }
        
    if (dontCollectData) {
      int numFreqs = theLbrd.Factors().GetCharacterizationNumPoints(
          mode, nullptr, port1, port2, *i_frequency, *i_frequency2);
      int needSize = ComputeValueSize(numFreqs, mode);
      if (needSize > maxNeedSize)
          maxNeedSize = needSize;
      continue;
    }

    int numCharFactors;
    SPFrequencies cal = theLbrd.Factors().GetCharacterization(
      mode, &numCharFactors, port1, port2, *i_frequency, *i_frequency2);

    SITE site = (*piter).GetSite();
    int index = (*piter).GetPinIndex();
    int factor = 0;
    int numFreqs = cal.size();
    if (!numFreqs) {
      // no cal data --> read back all 0s
      for (int i = 0; i < valueSize; i++)
        value[site][index][factor++] = 0;
      continue;
    }
    else {
      assert(numCharFactors == 1 || numCharFactors == 4);
      const int *sp = numCharFactors > 1 ? sp4 : sp1;

      if (getFreqRange) {
        // Caller doesn't know how many cal freqs are coming.
        // Write #freqs first, then a frequency before each block of data.
        int needSize = ComputeValueSize(numFreqs, mode);
        // If array isn't big enough just emit error and bail out
        if (needSize > valueSize) { maxNeedSize = needSize; reportSizeErr = true; value[site][index][factor] = 0; break; }
        value[site][index][factor++] = (double)numFreqs;
      }

      for (auto spfit : cal) {
        double freq = spfit.GetFreq();
        if (getFreqRange)
          value[site][index][factor++] = freq;
//        const SPValue& spv = cal.Get(freq);
        for (int i = 0; i < numCharFactors; ++i) {
//          const CComplex& ccv = spv.Get(sp[i]);
          const CComplex& ccv = spfit.Get(sp[i]);
          value[site][index][factor++] = ccv.Re();
          value[site][index][factor++] = ccv.Im();
        }
      } // for (auto spfit...)
    }
    // get additional calfactors for noise
    if (mode == RF_AUTOCAL_NOISE_SOURCE) {
      if (!theLbrd.hasEnrs() || !theLbrd.hasENRSParams())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No Noise support available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

      if (17 > valueSize) { reportSizeErr = true; break; }
      double freq = *i_frequency;
      value[site][index][factor++] = theLbrd.Enrs().GetENR(freq);

      // Noise source gamma hot in s11, gamma cold in s21.
      // s12 and s22 are unused (0) so why are we carrying them around?
      int numNoiseZCharFactors = 4;
      SPFrequencies cal = theLbrd.ENRSParams().GetCharacterization(freq);

      if (!cal.size())
        for (unsigned short jx = 0; jx < numNoiseZCharFactors; ++jx) {
          value[site][index][factor++] = 0;
          value[site][index][factor++] = 0;
        }
      else {
        const SPValue& spv = cal.Get(freq);
        for (unsigned short jx = 0; jx < numNoiseZCharFactors; ++jx) {
          CComplex tmp(spv.Get(sp4[jx]));
          value[site][index][factor++] = tmp.Re();
          value[site][index][factor++] = tmp.Im();
        }
      }
    } // if (mode == RF_AUTOCAL_NOISE_SOURCE)
  } // for (piter...)

  // If value is UTL_VOID we are trying to get size info - don't error
  if (reportSizeErr && UTL_VOID != value)
      UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
"ReadAutoCalLoadBoardFactors(): Result array too small.  Empty lets driver resize. Need Dim2 >= # pins, Dim1 >=",
          NO_SITES, IntS(maxNeedSize), __FILE__, __LINE__);

  return maxNeedSize;
} // AUTOCAL_FACTORS_READ::Read()

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_FACTORS_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_FACTORS_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // save parameters
  const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
  _pin = st.PairedPins;
  _mode = st.ConnectMode;
  _frequencies = st.Frequency;
  _frequencies2 = st.Frequency2;
}

void AUTOCAL_FACTORS_READ_DATA::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    if (LB_MAIN::Valid()) {
        LB_MAIN &theLbrd(LB_MAIN::LB());
        if (!theLbrd.hasFactors())
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No CalFactors available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

        // save parameters
        UTL_RF_AUTOCAL_STRUCT& st = (UTL_RF_AUTOCAL_STRUCT&)value;
        switch (st.Task) {
        case UTL_RF_AUTOCAL_FACTORS_TASK: {
            // Get size of value which will be returned by AUTOCAL_FACTORS_READ::Read()
            AUTOCAL_FACTORS_READ *afr = PRS->AutocalFactorsRead();
            st.ResultSize1 = afr->ReadInternal(pins, UTL_VOID);
            break;
        }
        default: { }
            // do nothing - not impl by this driver
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_NOISE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
AUTOCAL_NOISE::AUTOCAL_NOISE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
UTL_PROPERTY_ENUM_S<RF_NOISE_SOURCE> (property_id, description, RF_NOISE_OFF)
{
  AddConstraint(RF_NOISE_OFF);
  AddConstraint(RF_NOISE_ON);
}

void AUTOCAL_NOISE::Write(const RFNoiseSourceS& noise)
{
  if (LB_MAIN::Valid())
    LB_MAIN::LB().Switches().SetNoisePower(noise == RF_NOISE_ON);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_OPEN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_OPEN::Read(RFAutoCalStatusS& value)
{
  // create new loadboard object
  if ((value = LB_MAIN::Open()) != RF_AUTOCAL_OK)
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to open loadboard", NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_POWER_READ_DATA
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AUTOCAL_POWER_READ_DATA::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  if (LB_MAIN::Valid())
  {
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
    
    bool modulatedMeasure = (st.Aperture != UTL_VOID && st.Averages != UTL_VOID);
    if(modulatedMeasure){
        //taken from NRPZXX user manual
        //MT = 2 * AC * APER + (2 * AC - 1) * 100us
        //AC = average count
        //APER = aperture
        //100us is time to switch the chopper phase
        double measureTime = 2*st.Averages*st.Aperture + (2*st.Averages-1)*100e-6;
        
        if(st.Aperture < AUTOCAL_POW_METER_MIN_APERTURE || st.Aperture > AUTOCAL_POW_METER_MAX_APERTURE){
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power Sensor Requested Aperture is out of Range.", NO_SITES, "Max Value", FloatS(AUTOCAL_POW_METER_MAX_APERTURE), "Min Value", FloatS(AUTOCAL_POW_METER_MIN_APERTURE), __FILE__, __LINE__);
            return false;
         }
         
         if(st.Averages < AUTOCAL_POW_METER_MIN_AVERAGES || st.Averages > AUTOCAL_POW_METER_MAX_AVERAGES){
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power Sensor Requested Averages is out of Range.", NO_SITES, "Max Value", IntS(AUTOCAL_POW_METER_MAX_AVERAGES), "Min Value", IntS(AUTOCAL_POW_METER_MIN_AVERAGES), __FILE__, __LINE__);
            return false;
         }
         
         if(measureTime > AUTOCAL_POW_METER_USER_TIMEOUT){
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power Sensor Measure time will exceed timeout. Decrease Averages or Aperture.", NO_SITES, "Max Value", FloatS(AUTOCAL_POW_METER_USER_TIMEOUT), __FILE__, __LINE__);
            return false;
         }
     }
     
     if( st.DutyCycle != UTL_VOID){
        if(st.DutyCycle < AUTOCAL_POW_METER_MIN_DUTY_CYCLE || st.DutyCycle > AUTOCAL_POW_METER_MAX_DUTY_CYCLE){   
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power Sensor Duty Cycle Correction is out of Range.", NO_SITES, "Max Value", FloatS(AUTOCAL_POW_METER_MAX_DUTY_CYCLE), "Min Value", FloatS(AUTOCAL_POW_METER_MIN_DUTY_CYCLE), __FILE__, __LINE__);
            return false;
        }
     }
  }
  else
    return false;
  return true;  

//  bool PowerSensorUsed[2] = { false, false };
//  int port1;
//  for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); piter++)
//  {
//    int port = (*piter).GetBoardChannel();
//    int pwrSensor = CalFixtureClass::GetCalFixture()->GetPowerSensorForPort(port);
//    if (PowerSensorUsed[pwrSensor - 1])
//    {
//      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, " Autocal Power Sensor Validate1: Ports cannot be done in parallel", NO_SITES, "Port 1", IntS(port1), "Port 2", IntS(port), __FILE__, __LINE__);
//      return false;
//    }
//    else
//      PowerSensorUsed[pwrSensor - 1] = true;
//    port1 = port;
//  } // for piter

//  // otherwise return valid
//  return true;
}

void AUTOCAL_POWER_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  if (LB_MAIN::Valid())
  {
    LB_MAIN &theLbrd(LB_MAIN::LB());
    if (!theLbrd.hasMeter())
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: No PowerMeter available on loadboard.", NO_SITES, UTL_VOID, __FILE__, __LINE__);

    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&)value;
    bool modulatedMeasure = (st.Aperture != UTL_VOID && st.Averages != UTL_VOID);
    int averages = st.Averages;
    double aperture = st.Aperture;
    // loop pins
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
      // get pin info
      int port = (*i_pin).GetBoardChannel();
      utl_IRFloatM1DIter i_frequency(st.Frequency, i_pin);
      utl_IRFloatM1DIter i_level(st.Level, i_pin);
      if(modulatedMeasure)
        theLbrd.Meter().Measure(*i_level, *i_frequency, averages, aperture, theLbrd.MeterID(port));
      else
        theLbrd.Meter().Measure(*i_level, *i_frequency, theLbrd.MeterID(port));
//      if (using_sim)
//        PRS->AutocalPowerRead()->SetCache((*i_pin).GetInstance(), -65.0);
    }
  
    // loop pins
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
      // get pin info
      int port = (*i_pin).GetBoardChannel();
      utl_IRFloatM1DIter freqfiter(st.Frequency, i_pin);
      double rfMeterMeasuredValue = 0.0;
      theLbrd.Meter().Read(rfMeterMeasuredValue, theLbrd.MeterID(port));
      if( st.DutyCycle != UTL_VOID ){
            rfMeterMeasuredValue += 10*log10(1/st.DutyCycle);
      }
      double tempGain = 0;
      if ((PRS->AutocalConnect()->_mode == RF_AUTOCAL_POWER_SENSOR) || (PRS->AutocalConnect()->_mode == RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR))
      {
        int numCharFactors = 4;
        double tempFreq = *freqfiter;
        SPFrequencies cal = theLbrd.Factors().GetCharacterization(PRS->AutocalConnect()->_mode, &numCharFactors, port, -1, tempFreq, tempFreq);
        double re = 1;
        double im = 0;
        if (cal.size())
        {
          re = cal.Get(tempFreq).Get((unsigned short)21).Re();
          im = cal.Get(tempFreq).Get((unsigned short)21).Im();
        }
        tempGain = 10*log10((re*re)+(im*im));
      }
      double portPower = rfMeterMeasuredValue - tempGain;
      PRS->AutocalPowerRead()->SetCache((*i_pin).GetInstance(), portPower);
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_RELAY_COUNT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_RELAY_COUNT::Read(UnsignedS1D& value)
{
  if (LB_MAIN::Valid())
  {
    std::vector<int> transitions = LB_MAIN::LB().Switches().Transitions();
    for (int i = 0 ; i < transitions.size() ; i++)
      value[i] = transitions[i];
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_SERIAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_SERIAL::Read(StringS& serial)
{
  if (LB_MAIN::Valid())
      serial = LB_MAIN::SerialNumber().c_str();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_TYPE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
AUTOCAL_TYPE::AUTOCAL_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
UTL_PROPERTY_ENUM_S<RF_AUTOCAL_TYPE>(property_id, description, RF_AUTOCAL_NONE)
{
  AddConstraint(RF_AUTOCAL_32);
  AddConstraint(RF_AUTOCAL_NONE);
}

void AUTOCAL_TYPE::Read(RFAutoCalTypeS& value)
{
  value = LB_MAIN::Probe();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AUTOCAL_ZERO_POWER_METERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void AUTOCAL_ZERO_POWER_METERS::Write(const int& value)
{
  if (LB_MAIN::Valid())
    if (LB_MAIN::LB().Meter().Initiated())
    {     
      // PrepareToZero call below will connect the proper switches to prepare to Zero Power Meters
      // (J1 to J3 in RF32ALB, S9/S19 to pos 5 (terminate) in PORTEXP ALB)
      PRS->AutocalConnect()->PrepareToZeroMeters();

      if (!LB_MAIN::LB().Meter().Zero())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF LB: Unable to perform power meter zeroing", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// FREQUENCY_DOMAIN_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void FREQUENCY_DOMAIN_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st = (const UTL_RF_FREQUENCY_DOMAIN_STRUCT&)value;

	// save frequency domain mode and data mode
	_fft_type = st.Mode;
	_data_mode = st.DataMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// MODIFY_CAL_FILE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool MODIFY_CAL_FILE::Validate (const UTL_GENERIC_STRUCT& value) const
{
  // get reference to struct
  const UTL_RF_MODIFY_CAL_FILE_STRUCT& st = (const UTL_RF_MODIFY_CAL_FILE_STRUCT&) value;

	// validation
	if ( st.Port1 > RF_PORT_LAST )
	{
    // error opening file; 
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
	  return false;
	}
	if ( st.Port2 != UTL_VOID )
    if ( st.Port2 > RF_PORT_LAST )
	  {
      // error opening file; 
	   	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port 2 parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		  return false;
	  }

  // otherwise return valid
  return true;
}

void MODIFY_CAL_FILE::Write (const UTL_GENERIC_STRUCT& value)
{
  // get reference to struct
  const UTL_RF_MODIFY_CAL_FILE_STRUCT& st =(const UTL_RF_MODIFY_CAL_FILE_STRUCT&) value;

	const char * filename = (const char *)(st.FileName);
	std::ofstream csvFile( filename, std::ios::app | std::ios::out );
	if ( csvFile.is_open() )
	{
    // successfully open to append
    std::string focusCalFreqStr;
    std::string mode[4]    = {"RF_SETUP_SOURCE ", "RF_SETUP_MEASURE", "RF_SETUP_NOISE  ", "RF_SETUP_VECTOR "};
    std::string commaStr      = ",";

    // port 1 param to string
    std::stringstream ss1;
    ss1 << (int)(st.Port1);
    std::string port1Str = (RF_PORT_ALL == RFPortS((int)st.Port1) ? "ALL" : ss1.str());
	
    // port 2 (optional) param to string
    std::string port2Str = "";
    if (st.Port2 != UTL_VOID)
    {
      std::stringstream ss2;
      ss2 << (int)(st.Port2);
  		  port2Str = (RF_PORT_ALL == RFPortS((int)st.Port2) ? "ALL" : ss2.str());
  		}

    csvFile.precision(15);
    if (st.Level != UTL_VOID)
		  csvFile << std::setw(20) << mode[(int)(st.CalSetUpMode)] << std::setw( 2) << "," << std::setw( 5) << port1Str << std::setw( 2) << "," << std::setw( 5) << port2Str << std::setw( 2) << "," 
		          << std::setw(30) << std::scientific << (double)(st.Frequency) << std::setw( 2) << ","	<< std::setw(30) << std::scientific << (double)(st.Level) << std::endl;
	  else
      csvFile << std::setw(20) << mode[(int)(st.CalSetUpMode)] << std::setw( 2) << "," << std::setw( 5) << port1Str << std::setw( 2) << "," << std::setw( 5) << port2Str << std::setw( 2) << "," 
              << std::setw(30) << std::scientific << (double)(st.Frequency)	<< std::endl;
    csvFile.close();
	}
	else
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to open specified cal file", NO_SITES, UTL_VOID, __FILE__, __LINE__);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TIME_DOMAIN_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void TIME_DOMAIN_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// save offset and samples
	const UTL_RF_TIME_DOMAIN_STRUCT& st = (const UTL_RF_TIME_DOMAIN_STRUCT&)value;
	_offset = st.Offset;
	_samples = st.Samples;
	_data_mode = st.DataMode;
	_mult_factor = st.MultFactor;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// USER_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void USER_MEASURE_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// save frequencies and bandwidths
	const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&)value;
	_bandwidths = st.Bandwidths;
	_frequencies = st.Frequencies;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VECTOR_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void VECTOR_MEASURE_READ_DATA::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// save vector result type
	const UTL_RF_VECTOR_MEASURE_READ_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_READ_STRUCT&)value;
	_result_type = st.ResultType;
	_data_mode = st.DataMode;
}
