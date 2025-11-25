#pragma once

//------------------------------------------------------------------------------
// Copyright (C) LTX-Credence Corporation 2003-2018 ALL RIGHTS RESERVED
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
// Description: This class is to represent VIS16 type instrument.
//
//------------------------------------------------------------------------------

//##ModelId=411BF2520032
#ifndef __VIS16TYPE_H__
#define __VIS16TYPE_H__

#include "VIS16CardImp.h"
#include "VISWaveformImpl.h"

#if __GNUC__ == 4 and __GNUC_MINOR__ < 6 and !defined(constexpr)
#define constexpr
#endif

class CSCVIS16TypeData;

/**
\brief VIS16 Type instrument class.

The VIS16 is a voltage/current source with 16 channels per board and with
modulation and different measurement capabilities.
The command set is somewhat similar to the DPS16, but since therea are
fundamental functional differnces, it can not be all the same.
Also there are sometimes additional parameters for simmilar methods required.
For example with setVForce() an additional parameter for selcting a
power supply is required, for setIClamp(), the clamp different values for
positive and negative clamp can be set.
******************************************************************************/
class CSCVIS16Type : public CSCInstrumentType
{
  friend class CSCVIS16TypeData;
private:
  //##ModelId=411BF28E02CE
  CSCVIS16Type();

public:
  class GeneratorSetting;

  //##ModelId=411BF28E02CF
  CSCVIS16Type(CSCRM_ResMapInterface *pRsMap);

  //##ModelId=411BF28E02EC
  void initInstruments();

  //##ModelId=411BF28E02ED
  void sot();
  //##ModelId=411BF28E02F7
  void eot();

  //##ModelId=411BF28E0301
  void loadInit();

  //##ModelId=411BF28E030A
  ~CSCVIS16Type();

  //##ModelId=411BF28E030B
  bool enrollDriver(csc::UINT32 slotNum, LTXC::Core::InstrumentInfo const * instInfo);

  //##ModelId=411BF28E0332
  bool loadResource(csc::UINT32 slot, CSCRM_SigSiteMap *pSigSiteMap);

  bool updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap* pSigSiteMap);

  CSCVIS16CardImp *getCardImp(csc::UINT32 slot);

  //##ModelId=411BF28E035A
  bool getInstantiatedBrdList(std::vector<csc::UINT32> &brdLst);

  //##ModelId=411BF28E036E
  bool generateTables(csc::UINT32 sigGroupCount, csc::UINT32 siteCount, csc::UINT32 channelCount, CSCRM_SigSiteMap *pSigSiteMap);

  //##ModelId=411BF28E03A0
  bool setTableInfo(csc::SignalID sigGroupID, csc::Site site, csc::Channel channel, CSCRM_SigSiteMap *pSigSiteMap, bool bGroup, CSC::DMD::CSCSignalType sigType);

  //##ModelId=411BF28E03E6
  bool isFuncTestAvailable();

  //##ModelId=411BF28F0009
  bool isIddAvailable();

  //##ModelId=411BF28F000B
  bool getQualifySite(int &siteCount, csc::UINT32 *qualifiedSiteBits);
  //##ModelId=411BF28F0030
  bool setQualifySite(int  siteCount, csc::UINT32 *qualifiedSiteBits);
  bool updateQualifySite(int siteCount, int wordOffset, int  wordCount, csc::UINT32 *qualifiedSiteBits);

  // source control commands
  //##ModelId=411BF28F004E
  void setSupplyRanges(csc::SignalID sigGroupID, double vPosSupply, double vNegSupply);
  //##ModelId=411BF28F0076
  void setVForce(csc::SignalID sigGroupID, double vRange, double vForce);
  //##ModelId=411BF28F00A8
  void getVForce(csc::SignalID sigID, double &vForce);
  //##ModelId=411BF28F00C6
  void getVPosSupplyRange(csc::SignalID sigID, double &vSupply);
  //##ModelId=411BF28F00F8
  void getVNegSupplyRange(csc::SignalID sigID, double &vSupply);
  //##ModelId=411BF28F0121
  bool getVRange(csc::SignalID sigID, double &vRange);
  //##ModelId=411BF28F013F
  void setIClamp(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp);
  double setIClampNoWait(csc::SignalID sigGroupID, double iRange, double posClamp, double negClamp);
  //##ModelId=411BF28F0171
  void getIClampRange(csc::SignalID sigID, double &iRange);
  //##ModelId=411BF28F018F
  void getIPosClamp(csc::SignalID sigID, double &clamp);
  //##ModelId=411BF28F01B7
  void getINegClamp(csc::SignalID sigID, double &clamp);
  //##ModelId=411BF28F01D5
  void setSlewRate(csc::SignalID sigGroupID, vis16::CSCVIS16Timing rate);
  //##ModelId=411BF28F01F3
  void getSlewRate(csc::SignalID sigID, vis16::CSCVIS16Timing &rate);
  //##ModelId=411BF28F021B
  void setSettlingTime(csc::SignalID sigGroupID, vis16::CSCVIS16Timing time);
  //##ModelId=411BF28F0239
  void getSettlingTime(csc::SignalID sigID, vis16::CSCVIS16Timing &time);
  //##ModelId=411BF28F0261
  void trigger(csc::SignalID sigGroupID, unsigned int mask);
  //##ModelId=411BF28F0289
  void stopTimers(csc::SignalID sigGroupID);

  // Gates / Line Functions
  //##ModelId=411BF28F029D
  void setMGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState mode);
  //##ModelId=411BF28F02BB
  void getMGate(csc::SignalID sigID, vis16::CSCVIS16GateState &mode);
  //##ModelId=411BF28F02E3
  void setMGateTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
  //##ModelId=411BF28F030B
  void getMGateTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger);
  //##ModelId=411BF28F0333
  void setMGateTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF28F036F
  void getMGateTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);


  //##ModelId=411BF28F03AB
  void setVIGates(csc::SignalID sigGroupID, vis16::CSCVIS16GateState vGate, vis16::CSCVIS16GateState iGate);
  void setVGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState vGate);
  void setIGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState iGate);
  //##ModelId=411BF28F03DE
  void getVGate(csc::SignalID sigID, vis16::CSCVIS16GateState &vGate);
  //##ModelId=411BF2900014
  void getIGate(csc::SignalID sigID, vis16::CSCVIS16GateState &iGate);


  //##ModelId=411BF290008C
  void setVGateTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF29000C8
  void getVGateTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);
    

  //##ModelId=411BF290015E
  void setIGateTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF290019A
  void getIGateTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);
    

  //##ModelId=411BF29001D6
  void setOGateHigh(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
  //##ModelId=411BF29001FE
  void getOGateHigh(csc::SignalID sigID, vis16::CSCVIS16GateState &state);


  //##ModelId=411BF290026C
  void setOGateHighTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF29002A9
  void getOGateHighTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);
  

  //##ModelId=411BF29002E5
  void setOGateLow(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
  //##ModelId=411BF290030D
  void getOGateLow(csc::SignalID sigID, vis16::CSCVIS16GateState &state);


  //##ModelId=411BF290037B
  void setOGateLowTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF29003B7
  void getOGateLowTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);
   

  //##ModelId=411BF2910015
  void linkFS(csc::SignalID sigGroupID);
  //##ModelId=411BF2910029
  void unlinkFS(csc::SignalID sigGroupID);
  //##ModelId=411BF291003D
  void getLinkFS(csc::SignalID sigID, bool &link);
  //##ModelId=411BF2910065
  void setClampFS(csc::SignalID sigGroupID, bool sw);
  //##ModelId=411BF2910083
  void getClampFS(csc::SignalID sigID, bool &sw);

  // Measurement Functions
  //##ModelId=411BF29100A1
  void setMeasMode(csc::SignalID sigGroupID, vis16::CSCVIS16MeasMode mode);
  void setMeasMode(csc::SignalID sigGroupID, CSC::DMD::CSCMeasMode mode);
  //##ModelId=411BF29100BF
  void getMeasMode(csc::SignalID sigID, vis16::CSCVIS16MeasMode &mode);
  void getMeasMode(csc::SignalID sigID, CSC::DMD::CSCMeasMode &mode);
  //##ModelId=411BF29100DD
  void setDiffVMRange(csc::SignalID sigGroupID, double range);
  //##ModelId=411BF2910105
  void getDiffVMRange(csc::SignalID sigID, double &range);

  //##ModelId=411BF2910123
  void setMeasFilter(csc::SignalID sigGroupID, double filter);
  //##ModelId=411BF2910141
  void getMeasFilter(csc::SignalID sigID, double &filter);
  //##ModelId=411BF291016A
  void setDelay(csc::SignalID sigGroupID, double delay);
  //##ModelId=411BF2910188
  void getDelay(csc::SignalID sigID, double &delay);
  //##ModelId=411BF29101A6
  void setSampleFrequency(csc::SignalID sigGroupID, double frequency);
  //##ModelId=411BF29101C4
  void getSampleFrequency(csc::SignalID sigID, double &frequency);
  //##ModelId=411BF29101EC
  void setMultiple(csc::SignalID sigGroupID, csc::UINT32 sampleCount);
  void setMeasSampleCount(csc::SignalID sigGroupID, csc::UINT32 sampleCount, CSC::DMD::CSCSampleMode sampleMode);
  //##ModelId=411BF291020A
  void getMultiple(csc::SignalID sigID, csc::UINT32 &sampleCount);
  //##ModelId=411BF2910228
  void setPeriods(csc::SignalID sigGroupID, csc::UINT32 periodCount);
  //##ModelId=411BF2910250
  void getPeriods(csc::SignalID sigID, csc::UINT32 &periodCount);


  //##ModelId=411BF291028C
  void setExtMeasTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerSource source);
  //##ModelId=411BF29102AA
  void getExtMeasTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerSource &source);
  //##ModelId=411BF29102C9
  void getMeasuredValue(csc::SignalID sigID, csc::Site site, double timeoutSec, double &value, bool &measureCompleted);
  void getMeasData(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<double> &values, bool &measureCompleted);
  void getMeasCount(csc::SignalID sigID, csc::Site site, csc::UINT32 &count);
  //##ModelId=411BF29102FA
  void getSampledValues(csc::SignalID sigID, csc::Site site, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<double> &values, bool &measureCompleted);

  bool waitForMeasurementCompletion(csc::SignalID sigID, csc::Site site, double timeoutSec);
   
  void setMeasTriggerLine(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
  void getMeasTriggerLine(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger);
  void resetDigitizer(csc::SignalID sigGroupID);
  void setContinuousMeasMode(csc::SignalID sigGroupID, bool enable);
  void getContinuousMeasMode(csc::SignalID sigID, bool &enabled);


  void getSampleDataCount(csc::SignalID sigID, csc::Site site, csc::UINT32 &count);

  void gateOn(csc::SignalID sigGroupID);
  void gateOff(csc::SignalID sigGroupID);

  void setVoltageSlewRate(csc::SignalID sigGroupID, const CSC::DMD::CSCSlewRateSetting slewRate);
  void getVoltageSlewRate(csc::SignalID sigGroupID, CSC::DMD::CSCSlewRateSetting &slewRate);

  void setCompensation(csc::SignalID sigGroupID, CSC::DMD::CSCCompensationSetting compensation);
  void getCompensation(csc::SignalID sigGroupID, CSC::DMD::CSCCompensationSetting &compensation);

  void connect(csc::SignalID sigGroupID);
  void disconnect(csc::SignalID sigGroupID);
  CSC::DMD::CSCConnectStatus getConnectStatus(csc::SignalID sigGroupID, CSC::DMD::CSCVISConns connection);
  void open (csc::SignalID sigGroupID, const CSC::DMD::CSCVISConns connection);
  void close(csc::SignalID sigGroupID, const CSC::DMD::CSCVISConns connection);

  void setIForce(csc::SignalID sigGroupID, const double range, const double current);
  void getIForce(csc::SignalID sigGroupID, double &current);

  void resetAlarms(csc::SignalID sigGroupID);
  csc::UINT32 getAlarmStatus(csc::SignalID sigID);

  // Modulation support
  void setGenerator(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
  void getGenerator(csc::SignalID sigID, vis16::CSCVIS16GateState &state);
  void setGeneratorTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
  void getGeneratorTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger);
  void setGeneratorTimer(csc::SignalID sigGroupID, double delay, double duration, vis16::CSCVIS16TriggerSource source);
  void getGeneratorTimer(csc::SignalID sigID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);


  void setGeneratorWaveform(csc::SignalID sigGroupID, std::string const &wfName);
  void getGeneratorWaveform(csc::SignalID sigID, std::string &wfName);
  void setGeneratorStepTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
  void getGeneratorStepTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger);

  void visSetGenModulationMode(csc::SignalID sigGroupID, CSC::DMD::CSCModulationMode mode);
  void visGetGenModulationMode(csc::SignalID sigGroupID, 
                               csc::Site     site,
                               CSC::DMD::CSCModulationMode &mode);

  void visSetGeneratorMode(csc::SignalID sigGroupID, vis16::CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward);
  void visGetGeneratorStepMode( csc::SignalID sigGroupID, 
                                csc::Site     site,
                                bool& useStepMode);

  void visGetGenDirectionForward(csc::SignalID sigGroupID, 
                                 csc::Site     site,
                                 bool& useForward);

  void visSetGenFrequency(csc::SignalID sigGroupID, csc::UINT32 frequ);
  void visGetGenFrequency(csc::SignalID sigGroupID, 
                          csc::Site     site,
                          csc::UINT32 &frequ);

  void visSetGenIncrement(csc::SignalID sigGroupID, csc::UINT32 increment);
  void visGetGenIncrement(csc::SignalID sigGroupID, 
                          csc::Site     site,
                          csc::UINT32 &increment);

  void visSetGenStartValue(csc::SignalID sigGroupID, csc::UINT32 value);
  void visGetGenStartValue(csc::SignalID sigGroupID, 
                           csc::Site     site,
                           csc::UINT32 &value);

  void visSetGenStopValue(csc::SignalID sigGroupID, csc::UINT32 value);
  void visGetGenStopValue(csc::SignalID sigGroupID, 
                          csc::Site     site,
                          csc::UINT32 &value);

  void visSetGenInitialValue(csc::SignalID sigGroupID, csc::UINT32 phase);
  void visGetGenInitialValue(csc::SignalID sigGroupID, 
                             csc::Site     site,
                             csc::UINT32 &phase);

  void visSetGenAmplitude(csc::SignalID sigGroupID, csc::UINT32 amplitude);
  void visGetGenAmplitude(csc::SignalID sigGroupID, 
                          csc::Site     site,
                          csc::UINT32 &amplitude);

  void visSetGenLoopCount(csc::SignalID sigGroupID, csc::UINT32 count);
  void visGetGenLoopCount(csc::SignalID sigGroupID, 
                          csc::Site     site,
                          csc::UINT32 &count);

  void visLoadWaveform(csc::SignalID sigGroupID, 
                       csc::UINT32 offset, 
                       CSC::DMD::CSCModulationMode modulationMode,
                       std::vector<double>& waveDoubData);

  // comparator functions
  void setVLimitHi(csc::SignalID sigGroupID, double vh, double vrange);
  double getVLimitHi(csc::SignalID sigID);
  void setVLimitLo(csc::SignalID sigGroupID, double vl, double vRange);
  double getVLimitLo(csc::SignalID sigID);
  void setILimitHi(csc::SignalID sigGroupID, double ih, double iRange);
  double getILimitHi(csc::SignalID sigID);
  void setILimitLo(csc::SignalID sigGroupID, double iol, double iRange);
  double getILimitLo(csc::SignalID sigID);
  CSC::DMD::CSCCompareState getVComp(csc::SignalID sigID, csc::Site site);
  CSC::DMD::CSCCompareState getIComp(csc::SignalID sigID, csc::Site site);
   
  // internal, for diag only
  void getCompState(csc::SignalID sigID, csc::Site site, csc::UINT32 &state);

  // Calibration functions
  //##ModelId=41DDCAAB0012
  void resetCalValues(csc::UINT32 slot, csc::UINT32 mask);
  //##ModelId=41DDCAAB0062
  bool loadCalValues (csc::UINT32 slot, csc::UINT32 mask = 0x0001ffffU);
  bool verifyCalChecksum (csc::UINT32 slot, csc::UINT32 mask = 0x0001ffffU);
  //##ModelId=41DDCAAB00A8
  void storeCalValues(csc::UINT32 slot, csc::UINT32 mask = 0x0001ffffU);
  //##ModelId=41DDCAAB00EE
  void writeCalReg(csc::UINT32 slot, int channel, csc::UINT32 offset, csc::UINT32 data);
  void readCalReg (csc::UINT32 slot, int channel, csc::UINT32 offset, csc::UINT32 &data);

  void setResistorCalValue(csc::UINT32 slot, vis16::CSCVIS16EepromData location, double value);
  void getResistorCalValue(csc::UINT32 slot, vis16::CSCVIS16EepromData location, double &value);
  void setEepromVersion(csc::UINT32 slot, csc::UINT32 version);
  void getEepromVersion(csc::UINT32 slot, csc::UINT32 &version);
  void setCalDate(csc::UINT32 slot, time_t t);
  void getCalDate(csc::UINT32 slot, time_t &t);
  void setRefVoltageCal(csc::UINT32 slot, double value);
  void getRefVoltageCal(csc::UINT32 slot, double &value);

   
  // Memory Configuration
  void setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 waveMemory, csc::UINT32 measureMemory, csc::UINT32 sampleMemory, csc::UINT32 tmuMemory);
  void getMemoryConfiguration(csc::SignalID sigID, csc::UINT32 &waveMemory, csc::UINT32 &measureMemory, csc::UINT32 &sampleMemory, csc::UINT32 &tmuMemory);
   

  void setTriggerSource(csc::UINT32 slot, int internalLine, int extInLine, csc::UINT32 channel);


                             
  // Kelvin Test Functions
  void setKelvinLink(csc::SignalID sigGroupID, bool link);


  void latchKelvinStatus(csc::SignalID sigGroupID);
  void doKelvinTest(csc::SignalID sigGroupID);
  void getKelvin(csc::SignalID sigID, csc::Site site, CSC::DMD::CSCKelvinResult &res);

  // Register Access
  //##ModelId=411BF2910336
  void readReg(csc::UINT32 slotNum, csc::UINT32 address, csc::UINT32 &data, double time = -1.0);
  //##ModelId=411BF2910372
  void writeReg(csc::UINT32 slotNum, csc::UINT32 address, csc::UINT32 data, double time = -1.0);


  //##ModelId=411BF29103CC
  // void setPowerSupply(csc::UINT32 slotNum, vis16::CSCVIS16StPwrSupply pos, vis16::CSCVIS16StPwrSupply neg);
  //##ModelId=411BF2920017
  void setDMMToCalSBus(csc::UINT32 slotNum, vis16::CSCVIS16GateState hiFOn, vis16::CSCVIS16GateState hiSOn, vis16::CSCVIS16GateState hiGuardOn,
                       vis16::CSCVIS16GateState loFOn, vis16::CSCVIS16GateState loSOn, vis16::CSCVIS16GateState loGuardOn);


  void setDMMCalSToCalBus(csc::UINT32 slotNum, vis16::CSCVIS16GateState hiSTSOn, vis16::CSCVIS16GateState hiFTSOn, vis16::CSCVIS16GateState hiFTFOn,
                          vis16::CSCVIS16GateState loSTSn, vis16::CSCVIS16GateState loFTSOn, vis16::CSCVIS16GateState loFTFOn);


  //##ModelId=411BF2920071
  void setCalibrationLoads(csc::UINT32 slotNum, vis16::CSCVIS16StCalLoad load);


  //##ModelId=411BF29200CB
  void setChannelToCalBus(csc::UINT32 slotNum, csc::UINT32 channel, vis16::CSCVIS16GateState hiF, vis16::CSCVIS16GateState hiS,
                          vis16::CSCVIS16GateState hiG, vis16::CSCVIS16GateState loS, bool exclusive);


  //##ModelId=411BF2920125
  void setStMux(csc::UINT32 slotNum, vis16::CSCVIS16StMux sel);


  //##ModelId=411BF2920143
  double getStMuxFactor(csc::UINT32 slotNum);


  //##ModelId=411BF2920193
  void setAGNDToCalBus(csc::UINT32 slotNum, bool force, bool guard);


  //class WaveformAdaptor
  //{
  //public:
  //  WaveformAdaptor(CSCVIS16Type *vis);
  //      ~WaveformAdaptor();
  //protected:
  //  void logOn(VISWaveformImpl *wave);
  //private:
  //  CSCVIS16Type *m_vis;
  //      std::string m_name;
  //};

  class SineWave : public VISSineWaveImpl
  {
  public:
    SineWave();
    void setInst(CSCVIS16Type *inst) { m_inst = inst; }
    void applySettings(csc::SignalID sigGroupID);
    ~SineWave();
    SineWave &operator=(const VISSineWaveImpl &wave);
  private:
    CSCVIS16Type *m_inst;
  };
   
  class RampWave : public VISRampWaveImpl
  {
  public:
    RampWave();
    void setInst(CSCVIS16Type *inst) { m_inst = inst; }
    void applySettings(csc::SignalID sigGroupID);
    ~RampWave();
    RampWave &operator=(const VISRampWaveImpl &wave);
  private:
    CSCVIS16Type *m_inst;
  };

  class ArbitraryWave : public VISArbitraryWaveImpl
  {
  public:
    ArbitraryWave();
    void setInst(CSCVIS16Type *inst) { m_inst = inst; }
    void applySettings(csc::SignalID sigGroupID);
    ~ArbitraryWave();
    ArbitraryWave &operator=(const VISArbitraryWaveImpl &wave);
  private:
    CSCVIS16Type *m_inst;
  };

  CSC::DMD::VISWaveform *createSineWave(const std::string &name, CSC::DMD::CSCModulationMode mode);
  CSC::DMD::VISWaveform *getWaveform(const std::string &name);


  bool downloadWaveform(csc::SignalID sigGroupID, const std::string &wave);
  //virtual bool downloadNormalisedWaveform(csc::SignalID sigGroupID, const std::string &wave);

  void removeWaveform(const std::string &name);

  // The followings are for TMS support 
  void tmsSignalClear(csc::SignalID sigID);
  //virtual void tmsSetStartSignal(csc::SignalID sigID, csc::SignalID startSigID);
  //virtual csc::SignalID tmsGetStartSignal(csc::SignalID sigID);
  //virtual void tmsSetStopSignal(csc::SignalID sigID, csc::SignalID startSigID);
  //virtual csc::SignalID tmsGetStopSignal(csc::SignalID sigID);
  // these functions are VIS16 specific
  void tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
  vis16::CSCVIS16TriggerLine tmsGetStartLine(csc::SignalID sigID);
  void tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
  vis16::CSCVIS16TriggerLine tmsGetStopLine(csc::SignalID sigID);

  void tmsFcTrigger(csc::SignalID sigID);
  csc::UINT32 tmsFcGetStatus(csc::SignalID sigID);
  double tmsFcGetMeasData(csc::SignalID sigID);
  double tmsFcGetMeasPeriod(csc::SignalID sigID);
  void tmsFcSetMeasPeriod(csc::SignalID sigID, const double period);
  void tmsIcTrigger(csc::SignalID sigID);
  csc::UINT32 tmsIcGetStatus(csc::SignalID sigID);
  double tmsIcGetMeasData(csc::SignalID sigID);
  void tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);
  void tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);
  CSC::DMD::CSCPolarity tmsIcGetStartSlope(csc::SignalID sigID);
  CSC::DMD::CSCPolarity tmsIcGetStopSlope(csc::SignalID sigID);
  void tmsIcSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
  void tmsIcGetArm(csc::SignalID sigID, vis16::CSCVIS16GateState &state);
  void tmsIcSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
  void tmsIcGetArmTrigger(csc::SignalID sigID, vis16::CSCVIS16TriggerLine &trigger);
  void tmsIcSetArmTimer(csc::SignalID sigGroupID,  double delay, double duration, vis16::CSCVIS16TriggerSource source);
  void tmsIcGetArmTimer(csc::SignalID sigGroupID, double &delay, double &duration, vis16::CSCVIS16TriggerSource &source);

   
  double getVRangeValue(vis16::CSCVIS16VRange rng);
  double getVRangeLSB(vis16::CSCVIS16VRange rng);
  double getVDiffRangeValue(vis16::CSCVIS16VDiffRange rng);
  double getVDiffRangeLSB(vis16::CSCVIS16VDiffRange rng);
  double getIRangeValue(vis16::CSCVIS16IRange rng);
  double getIRangeLSB(vis16::CSCVIS16IRange rng);
  double getVMeasRangeLSB(vis16::CSCVIS16VRange rng);
  double getVMeasRangeValue(vis16::CSCVIS16VRange rng);

  //-------------------------------------------------------------------
  //
  // routeEvents routes event lines to event resources on a particular board.
  //
  // [in] slot - Instrument slot
  // [in] mapEvents - map events to their route IDs
  // [in] setEventLines - set of available event lines
  //
  // [out] mapConnections - map event lines to events after routing
  //
  // return void
  //-------------------------------------------------------------------
  void routeEvents(const csc::Slot slot, 
                   const std::map<const CSCEvent, csc::RouteID, CSCEvent> &mapEvents,
                   const std::set<csc::UINT32> &setEventLines,
                   std::multimap<csc::UINT32, const CSCEvent *> &mapConnections);

  void clearRoutes(const csc::Slot slot);
  
  virtual void connectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectSyncEvent(csc::SignalID sigId, csc::Site site, CSC::DMD::CSCEventType eventType, int syncLine);
  virtual void disconnectAllSyncEvents();

  int getBoardVersion(csc::UINT32 slotNum);


private:
  //##ModelId=411BF29201ED
  vis16::GangMode getGangMode(csc::SignalID sigID);
  //##ModelId=411BF2920201
  double getGangModeMult(csc::SignalID sigID);
  //##ModelId=411BF292021F
  csc::UINT32 voltageToDac(double vForce, CSCVIS16CardImp::VRange range);
  //##ModelId=411BF292023D
  double dacToVoltage(csc::UINT32 voltage, CSCVIS16CardImp::VRange range);
  //##ModelId=411BF2920265
  csc::UINT32 posClampToDac(double clamp, CSCVIS16CardImp::IRange range);
  //##ModelId=411BF2920283
  double dacToPosClamp(csc::UINT32 clamp, CSCVIS16CardImp::IRange range);
  //##ModelId=411BF29202A1
  csc::UINT32 negClampToDac(double clamp, CSCVIS16CardImp::IRange range);
  //##ModelId=411BF29202BF
  double dacToNegClamp(csc::UINT32 clamp, CSCVIS16CardImp::IRange range);
  void rampSlewRateToDac(double value, double stepOffset, CSC::DMD::CSCModulationMode mode, csc::UINT32 &frequ, csc::UINT32 &increment);
  //double dacToRampSlewRate(csc::UINT32 value);
  csc::UINT32 voltageToCompDac(double vForce, CSCVIS16CardImp::VRange range);
  double compDacToVoltage(csc::UINT32 voltage, CSCVIS16CardImp::VRange range);
  csc::UINT32 currentToCompDac(double current, CSCVIS16CardImp::IRange range);
  double compDacToCurrent(csc::UINT32 current, CSCVIS16CardImp::IRange range);
  //##ModelId=411BF29202DE
  csc::UINT32 sampleFreqToDac(double freq);
  //##ModelId=411BF29202F2
  double dacToSampleFreq(csc::UINT32 freq);
  //##ModelId=411BF2920310
  double vRangeToValue(CSCVIS16CardImp::VRange range);
  //##ModelId=411BF2920324
  double iRangeToValue(CSCVIS16CardImp::IRange range);
  //##ModelId=411BF2920338
  double measDataToVoltage(int voltage, CSCVIS16CardImp::VRange range);
  //##ModelId=411BF2920356
  double measDataToCurrent(int current, CSCVIS16CardImp::IRange range);
  //##ModelId=411BF2920374
  double measDataToDiffVM(int voltage, CSCVIS16CardImp::DiffVRange range);
  //##ModelId=411BF2920392
  double measDataToStMux(int voltage, CSCVIS16CardImp::VRange range);

  bool sineFrequToValue(double frequency, csc::UINT32 &freqValue, csc::UINT32 &increment);


  bool sampleFrequToValue(double frequency, CSC::DMD::CSCModulationMode mode, csc::UINT32 &freqValue, csc::UINT32 &increment);


  csc::UINT32 sinePhaseToValue(double phase);


  csc::UINT32 amplitudeToVValue(double amplitude, CSCVIS16CardImp::VRange range);
  csc::UINT32 amplitudeToIValue(double amplitude, CSCVIS16CardImp::IRange range);
  //double valueToVAmplitude(csc::UINT32 value);
  double waveToVValueFactor(CSCVIS16CardImp::VRange range);
  double waveToIValueFactor(CSCVIS16CardImp::IRange range);
  csc::UINT32 minMaxToVValue(double value, CSCVIS16CardImp::VRange range);
  csc::UINT32 minMaxToIValue(double value, CSCVIS16CardImp::IRange range);
  double tmsFcRegDataToValue(csc::UINT32 value, double duration);
  double tmsIcRegDataToValue(csc::UINT32 value);
  csc::UINT32 tmsConvertStatus(csc::UINT32 value);

  //##ModelId=411BF29203E2
  void sigToBrdChan(csc::SignalID sigID, const std::string &caller, int &brd, csc::Channel &chan);
  //##ModelId=411BF2930040
  void sigSiteToBrdChan(csc::SignalID sigID, csc::Site site, const std::string &caller, int &brd, csc::Channel &chan);

  //##ModelId=411BF29301C7
  bool getChanBySigSite(csc::SignalID sigID, csc::Site site, int &brdIndex, csc::Channel &chanNum);

  //##ModelId=411BF29301F9
  csc::UINT32 delayToValue(double delay);
  //##ModelId=411BF2930217
  double valueToDelay(csc::UINT32 value);

  //##ModelId=411BF293022B
  double getLineFrequency();

  bool getVRangeStored(csc::SignalID sigID, double &vRange);
  void getIClampRangeStored(csc::SignalID sigID, double &iRange);
  void getMeasModeStored(csc::SignalID sigID, vis16::CSCVIS16MeasMode &mode);

  bool findVecMinMaxValue( const std::vector<double> &vecDoubData, 
                           double &vecMinVal, 
                           double &vecMaxVal );

  bool multVecValue ( std::vector<double> &vecDoubData, 
                      double multi                    ,
                      std::vector<csc::UINT32> &waveVecData  );

  double getVRangeMaxVal(CSCVIS16CardImp::VRange range);
  double getIRangeMaxVal(CSCVIS16CardImp::IRange range);

  // Constants
  //##ModelId=411BF28E013F
  static constexpr const csc::UINT32 MaxTotalSlot = csc::KMAX_MODULE * csc::KMAX_SLOT;
  //##ModelId=411BF28E0170
  static constexpr const csc::UINT32 MaxChannels = 24;
  //##ModelId=411BF28E01AB
  static constexpr const double MaxVForce = 60;
  //##ModelId=411BF28E01C9
  static constexpr const double MaxIClamp = 300e-3;
  static const double s_vRanges[];
  static const double s_iRngOvh;
  static const double s_iRanges[];
  static const double s_vDiffRanges[];
  static const double s_apiVRanges[];
  static const double s_apiIRanges[];
    
  // Member variables
  CSCVIS16TypeData *d;
  CSCVIS16CardImp *cards[MaxTotalSlot];
  std::vector<int> usedCardsIndex;
  csc::UINT32 m_siteCount;
  csc::UINT32 m_qualSites[8];
};
#endif
