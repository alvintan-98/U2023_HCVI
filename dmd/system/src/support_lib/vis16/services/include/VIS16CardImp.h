#pragma once

//------------------------------------------------------------------------------
// Copyright (C) LTX-Credence Corporation 2003-2018 ALL RIGHTS RESERVED
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
//
// Description: This is the implementation class for VIS16 instrument. 
//              Each Instance represents one VIS16 board.
//
//------------------------------------------------------------------------------

#ifndef __VIS16CARDIMP_H__
#define __VIS16CARDIMP_H__

#include "VIS16RegDef.h"
#include "VIS16Def.h"
#include "CardImpBase.h"
#include "CSCEvent.h"

class CSCVIS16ChannelData;
class CSCVIS16HWChannelData;

// This class implements all operastions of DPS16 instrument.
//##ModelId=411BF25003BE
class CSCVIS16CardImp: public CSCCardImpBase
{
   public:
   //##ModelId=411BF251008B
   enum Supply {S24, S32, S72};
   //##ModelId=411BF25100EF
   enum VRange {V2, V6, V20, V60, InvalidVRng};

   enum DiffVRange {DiffV20m, DiffV200m, DiffV2, DiffV5, InvalidVDiffRng};
   //##ModelId=411BF2510117
   enum IRange {I300n, I3u, I300u, I3m, I30m, I300m, I100m, InvalidIRng};
   //##ModelId=411BF2510149
   //enum Timing {VerySlow, Slow, Fast, VeryFast};
   //enum TriggerSource {TrigIn1, TrigIn2, TrigIn3, TrigIn4};
   //##ModelId=411BF2510167
   //enum TriggerEdge {Raising, Falling};
   //##ModelId=411BF251018F
   //enum MeasMode  {Voltage, Current, DiffVM, ST_MUX};
   //##ModelId=411BF25101B7
   //enum GateState {DNC, On, Off, External, Timer};
   

   //##ModelId=411BF25101DF
   //enum StSupply {StP12On, StPDigOn, StNDigOn, StPAnaOn, StNAnaOn };
   //##ModelId=411BF2510207
   //enum StPwrSupply {StV0, StV25, StV30, StV40, StV45, StV65, StV70, StV75, StVDNC,};
   //##ModelId=411BF2510239
   //enum StCalLoad {StLoadNone, St10R, St100R, St1K, St10K, St1M, St10M};
   //##ModelId=411BF2510261
   //enum StMux {StMuxNone, StP3V3, StP2V5, StP1V8, StP1V2, StPCI_GND,
   //                    StP72V, StP36V, StP24V, StN72V, StN36V, StN24V,
   //                    StP15V0, StN15V0, StP6V0, StREF2V5, StSPCAL, StDAC_CH0,
   //                    StN6V0_CH0_3, StN6V0_CH4_7, StN6V0_CH8_11,
   //                    StN6V0_CH12_15, StREF3V0};
   //##ModelId=411BF251027F
   //enum TriggerLine {Trg0, Trg1, Trg2, Trg3, Trg4, Trg5, Trg6, Trg7,
   //                  Trg8, Trg9, Trg10, Trg11, Trg12, Trg13, Trg14, Trg15,
   //                          CompI1Trg, CompI2Trg, CompV1Trg, CompV2Trg, CompHysITrg, CompHysVTrg};
   //enum ExtTriggerLine {Trig_In0, Trig_In1, Trig_In2, Trig_In3, Trig_In4, Trig_In5, Trig_In6, Trig_In7,
   //                     Trig_Out0, Trig_Out1, Trig_Out2, Trig_Out3, Trig_Out4, Trig_Out5, Trig_Out6, Trig_Out7};

   //typedef MeasMode ModulationMode;

   //enum Waveforms { Sine, Ramp, Arbitrary };
   
   //enum KelvinResult {Passed, FailedLow, FailedHigh, Failed};

   enum TMSMeasMode {FrequencyCounter, IntervalCounter};

   //##ModelId=411BF2890140
   CSCVIS16CardImp(
      LTXC::Core::InstrumentInfo const * instInfo,
      csc::UINT32 slot,
      std::string resName);

   //##ModelId=411BF289017C
   ~CSCVIS16CardImp();

   // reinit software state
   //##ModelId=411BF289017D
   bool softReset();

   // reinit hardware state
   //##ModelId=411BF2890186
   bool hardReset();

   // init hardware to default values
   // split into separate stages so the waiting can be done in VIS16Type
   //##ModelId=411BF2890190
   void initStage1();
   //##ModelId=411BF289019A
   void initStage2();

   // called after every devise test, must bring hardware to a save state
   //##ModelId=411BF28901A4
   void eot();

   // called before every device test, must bring hardware to a defind/known
   // starting state
   //##ModelId=411BF28901A5
   void sot();


   //##ModelId=411BF28901AE
   void loadInit();

   //##ModelId=411BF28901B9
   csc::UINT32 getSlot();


   //##ModelId=411BF28901E0
   bool setQualifySite(  int siteCount,  csc::UINT32 *qualifiedSiteBits);
   bool updateQualifySite(  int siteCount, int wordOffset, int wordCount,  csc::UINT32 *qualifiedSiteBits);


   /////////////////////////
   // Resource Stuff
   /////////////////////////
   //##ModelId=411BF2890208
   bool loadSignalMap(char *& arrSigMap, csc::UINT32 width,  csc::UINT32 depth);

   bool updateHWPinGrp(char *&     arrSigMap, 
                       csc::UINT32 width, 
                       csc::UINT32 depth, 
                       csc::UINT32 grpID      );

   //##ModelId=411BF289023A
   bool loadSiteMap(char *arrSiteMap, csc::UINT32 width, csc::UINT32 depth);
   //##ModelId=411BF289026C
   bool setSigGrpMap(csc::UINT32 sigGroup, csc::UINT32 value);

  
   // voltage/current output commands
   //##ModelId=411BF2890294
   void setSupplyRanges(csc::SignalID sigGroupID, Supply vPosSupply, Supply vNegSupply);
   //##ModelId=411BF28902C6
   void setVForce(csc::SignalID sigGroupID, VRange range,  csc::UINT32 vForce) ;
   //##ModelId=411BF28902F9
   void getVForce (csc::UINT32 channel, csc::UINT32 &vForce);
   //##ModelId=411BF2890321
   void getVPosSupplyRange(csc::UINT32 channel, Supply &vSupply);
   //##ModelId=411BF289033F
   void getVNegSupplyRange(csc::UINT32 channel, Supply &vSupply);
   //##ModelId=411BF2890367
   void getVRange(csc::UINT32 channel, VRange &range);
   //##ModelId=411BF289038F
   double setIClamp(csc::SignalID sigGroupID, IRange range, csc::UINT32 posClamp, csc::UINT32 negClamp) ;
   //##ModelId=411BF28903CB
   void getIClampRange (csc::UINT32 channel, IRange &range);
   //##ModelId=411BF28A0001
   void getIPosClamp (csc::UINT32 channel, csc::UINT32 &clamp);
   //##ModelId=411BF28A0029
   void getINegClamp (csc::UINT32 channel, csc::UINT32 &clamp);
   //##ModelId=411BF28A005B
   void setSlewRate(csc::SignalID sigGroupID, vis16::CSCVIS16Timing rate);
   //##ModelId=411BF28A0083
   void getSlewRate(csc::UINT32 channel, vis16::CSCVIS16Timing &rate);
   //##ModelId=411BF28A00AB
   void setSettlingTime(csc::SignalID sigGroupID, vis16::CSCVIS16Timing time);
   //##ModelId=411BF28A00C9
   void getSettlingTime(csc::UINT32 channel, vis16::CSCVIS16Timing &time);

   //##ModelId=411BF28A00F1
   void trigger(csc::SignalID sigGroupID, unsigned int mask);
   //##ModelId=411BF28A0119
   void stopTimers(csc::SignalID sigGroupID);

   // Gates / Line Functions
   //##ModelId=411BF28A0137
   void setMGate(csc::SignalID sigGroupID, vis16::CSCVIS16GateState mode);
   //##ModelId=411BF28A015F
   void getMGate (csc::UINT32 channel, vis16::CSCVIS16GateState &mode);
   //##ModelId=411BF28A0187
   void setMGateTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   void setMGateTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);
   //##ModelId=411BF28A01BA
   void getMGateTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger);
   //##ModelId=411BF28A01EC
   void setMGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28A0232
   void getMGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);

   //##ModelId=411BF28A02A0
   void setVIGates(csc::SignalID sigGroupID, vis16::CSCVIS16GateState vGate, vis16::CSCVIS16GateState iGate);
   //##ModelId=411BF28A02D2
   void getVGate (csc::UINT32 channel, vis16::CSCVIS16GateState &vGate);
   //##ModelId=411BF28A02FA
   void getIGate (csc::UINT32 channel, vis16::CSCVIS16GateState &iGate);


   void setVGateTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);


   //##ModelId=411BF28A037C
   void setVGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28A03CC
   void getVGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);


   void setIGateTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);


   //##ModelId=411BF28B008F
   void setIGateTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28B00D5
   void getIGateTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);


   //##ModelId=411BF28B0125
   void setOGateHigh(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
   //##ModelId=411BF28B014D
   void getOGateHigh(csc::UINT32 channel, vis16::CSCVIS16GateState &state);


   void setOGateHighTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);


   //##ModelId=411BF28B01D9
   void setOGateHighTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28B0229
   void getOGateHighTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);

   //##ModelId=411BF28B0279
   void setOGateLow(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state);
   //##ModelId=411BF28B0297
   void getOGateLow(csc::UINT32 channel, vis16::CSCVIS16GateState &state);


   void setOGateLowTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);


   //##ModelId=411BF28B0324
   void setOGateLowTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28B036A
   void getOGateLowTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);

   //##ModelId=411BF28B03BA
   void linkFS(csc::SignalID sigGroupID);
   //##ModelId=411BF28B03CE
   void unlinkFS(csc::SignalID sigGroupID);
   //##ModelId=411BF28C0004
   void getLinkFS(csc::UINT32 channel, bool &link);
   //##ModelId=411BF28C002C
   void setClampFS (csc::SignalID sigGroupID, bool sw);
   //##ModelId=411BF28C0054
   void getClampFS (csc::UINT32 channel, bool &sw);


   // Measurement Functions
   //##ModelId=411BF28C0072
   void setMeasMode(csc::SignalID sigGroupID, vis16::CSCVIS16MeasMode source);
   //##ModelId=411BF28C009A
   void getMeasMode(csc::UINT32 channel, vis16::CSCVIS16MeasMode &source);
   //##ModelId=411BF28C00C2
   void setDiffVMRange(csc::SignalID sigGroupID, DiffVRange range);
   //##ModelId=411BF28C00EA
   void getDiffVMRange(csc::UINT32 channel, DiffVRange &range);
   //##ModelId=411BF28C0108
   void setMeasFilter(csc::SignalID sigGroupID, csc::UINT32 filter);
   //##ModelId=411BF28C0130
   void getMeasFilter(csc::UINT32 channel, csc::UINT32 &filter);
   //##ModelId=411BF28C0158
   void setDelay(csc::SignalID sigGroupID, csc::UINT32 delay);
   //##ModelId=411BF28C0176
   void getDelay(csc::UINT32 channel, csc::UINT32 &delay);
   //##ModelId=411BF28C019E
   void setSampleFrequency(csc::SignalID sigGroupID, csc::UINT32 frequency);
   //##ModelId=411BF28C01C6
   void getSampleFrequency (csc::UINT32 channel, csc::UINT32 &frequency);
   //##ModelId=411BF28C01E4
   void setMultiple(csc::SignalID sigGroupID, csc::UINT32 sampleCount);
   //##ModelId=411BF28C020D
   void getMultiple(csc::UINT32 channel, csc::UINT32 &sampleCount);


   //##ModelId=411BF28C025D
   void setExtMeasTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerSource source);
   //##ModelId=411BF28C027B
   void getExtMeasTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerSource &source);
   //##ModelId=411BF28C02A3
   void getMeasuredValue(csc::UINT32 channel, bool ganged, double timeoutSec, csc::UINT32 &value, csc::UINT32 &count, bool &measureCompleted);
   void getMeasData(csc::UINT32 channel, bool ganged, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, 
                          csc::UINT32& sampleCount, std::vector<csc::UINT32> &values, bool &measureCompleted);
   void getMeasCount(csc::UINT32 channel, csc::UINT32& count);
   //##ModelId=411BF28C02DF
   void getSampledValues(csc::UINT32 channel, bool ganged, csc::UINT32 offset, csc::UINT32 count, double timeoutSec, std::vector<int> &values, bool &measureCompleted);
   void getLastSampledValues(csc::UINT32 channel, bool ganged, double timeoutSec, std::vector<int> &values, bool &measureCompleted);

   //##ModelId=411BF28D024A
   bool waitForMeasurementCompletion(csc::UINT32 channel, double timeoutSec);

   void setMeasTriggerLine(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   void setMeasTriggerLineChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine line);
   void getMeasTriggerLine(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger);
   void resetDigitizer(csc::SignalID sigGroupID);
   void setContinuousMeasMode(csc::SignalID sigGroupID, bool enable);
   void getContinuousMeasMode(csc::UINT32 channel, bool& enabled);
   void getSampleDataCount(csc::UINT32 channel,csc::UINT32& count);

      // Modulation support
   void setGenerator(csc::SignalID sigGroupID, vis16::CSCVIS16GateState mode);
   void getGenerator(csc::UINT32 channel, vis16::CSCVIS16GateState &mode);
   void setGeneratorTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   void setGeneratorTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);
   void getGeneratorTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger);
   void setGeneratorTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   void getGeneratorTimer(csc::UINT32 channel,  csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);
   
   void setGeneratorStepTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger);
   void setGeneratorStepTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);
   void getGeneratorStepTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerLine& trigger);
   
   void setModulationMode(csc::SignalID sigGroupID, CSC::DMD::CSCModulationMode mode);
   void getModulationMode(csc::UINT32 channel, CSC::DMD::CSCModulationMode &mode);
   
   void setGeneratorMode(csc::SignalID sigGroupID, vis16::CSCVIS16Waveforms waveform, bool extStep, bool extDir, bool forward);


   void getWaveformName(csc::UINT32 channel, std::string& name);
   void getGeneratorStepMode( csc::UINT32, bool&);
   void getDirectionForward(csc::UINT32, bool&);
   void setFrequency(csc::SignalID sigGroupID, csc::UINT32 frequ);
   void getFrequency(csc::UINT32 channel, csc::UINT32 &frequ);
   void setIncrement(csc::SignalID sigGroupID, csc::UINT32 increment);
   void getIncrement(csc::UINT32 channel, csc::UINT32 &increment);
   void setInitialValue(csc::SignalID sigGroupID, csc::UINT32 phase);
   void getInitialValue(csc::UINT32 channel, csc::UINT32 &phase);
   void setAmplitude(csc::SignalID sigGroupID, csc::UINT32 amplitude);
   void getAmplitude(csc::UINT32 channel, csc::UINT32 &amplitude);
   void setStartValue(csc::SignalID sigGroupID, csc::UINT32 value);
   void getStartValue(csc::UINT32 channel, csc::UINT32 &value);
   void setStopValue(csc::SignalID sigGroupID, csc::UINT32 value);
   void getStopValue(csc::UINT32 channel, csc::UINT32 &value);
   void setLoopCount(csc::SignalID sigGroupID, csc::UINT32 count);
   void getLoopCount(csc::UINT32 channel, csc::UINT32 &count);
   //void setSlewRate(csc::SignalID sigGroupID, csc::UINT32 rate);
   //void getSlewRate(csc::UINT32 channel, csc::UINT32 &rate);
   void loadWaveform(csc::SignalID sigGroupID, csc::UINT32 offset, const std::vector<csc::UINT32>& waveData);

   void setVOH(csc::SignalID sigGroupID, csc::UINT32 voh);
   void getVOH (csc::UINT32 channel, csc::UINT32 &voh);
   void setVOL(csc::SignalID sigGroupID, csc::UINT32 vol);
   void getVOL (csc::UINT32 channel, csc::UINT32 &vol);
   void setIOH(csc::SignalID sigGroupID, csc::UINT32 ioh);
   void getIOH (csc::UINT32 channel, csc::UINT32 &ioh);
   void setIOL(csc::SignalID sigGroupID, csc::UINT32 iol);
   void getIOL (csc::UINT32 channel, csc::UINT32 &iol);
   void getCompState(csc::UINT32 channel, csc::UINT32& compStateMask);

   // Temperature Sensors
   

   // Memory Configuration
   void setMemoryConfiguration(csc::SignalID sigGroupID, csc::UINT32 config);
   void getMemoryConfiguration(csc::UINT32 channel, csc::UINT32& config, bool& isValid);
   
   // Trigger System
   void setTriggerOutDrivers(csc::UINT32 mask);


   void setTriggerOut(int extOutLine, int internalLine);


   void setTriggerSource(int internalLine, int source, csc::UINT32 channel);

   
   // Kelvin Test Functions
   void setKelvinLink(csc::SignalID sigGroupID, bool link);


   void latchKelvinStatus(csc::SignalID sigGroupID);
   //void doKelvinTest(csc::SignalID sigGroupID);
   void getKelvin(csc::UINT32 channel, CSC::DMD::CSCKelvinResult& res);

   void readCalData(csc::UINT16 *data);
   void readCalDataDebug();
   void writeCalData(csc::UINT16 *data);

   //##ModelId=41DDCAAA004C
   void resetCalValues();
   //##ModelId=41DDCAAA004D
   bool loadCalValues(csc::UINT32 mask);
   bool verifyCalChecksum(csc::UINT32 mask);
   //##ModelId=41DDCAAA007E
   void storeCalValues(csc::UINT32 mask);
   //##ModelId=41DDCAAA0092
   void writeCalReg(int channel, csc::UINT32 offset, csc::UINT32 data);
   //##ModelId=41DDCAAA00D9
   void readCalReg(int channel, csc::UINT32 offset, csc::UINT32 &data);
   void setResistorCalValue(vis16::CSCVIS16EepromData location, double value);
   void getResistorCalValue(vis16::CSCVIS16EepromData location, double &value);


   void tmsSetMeasMode(csc::SignalID sigID, TMSMeasMode mode);
   void tmsSetStartLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
   void tmsSetStartLineChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine line);
   vis16::CSCVIS16TriggerLine tmsGetStartLine(csc::UINT32 channel);
   void tmsSetStopLine(csc::SignalID sigID, vis16::CSCVIS16TriggerLine line);
   void tmsSetStopLineChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine line);
   vis16::CSCVIS16TriggerLine tmsGetStopLine(csc::UINT32 channel);
   unsigned int tmsFcGetStatus(csc::UINT32 channel);
   csc::UINT32 tmsFcGetMeasData(csc::UINT32 channel);
   unsigned int tmsIcGetStatus(csc::UINT32 channel);
   csc::UINT32 tmsIcGetMeasData(csc::UINT32 channel);
   void tmsIcSetStartSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);
   void tmsIcSetStopSlope(csc::SignalID sigID, CSC::DMD::CSCPolarity polarity);
   CSC::DMD::CSCPolarity tmsIcGetStartSlope(csc::UINT32 channel);
   CSC::DMD::CSCPolarity tmsIcGetStopSlope(csc::UINT32 channel);
   
   void tmsSetArm(csc::SignalID sigGroupID, vis16::CSCVIS16GateState state) ;
   void tmsGetArm(csc::UINT32 channel, vis16::CSCVIS16GateState &state) ;
   void tmsSetArmTrigger(csc::SignalID sigGroupID, vis16::CSCVIS16TriggerLine trigger) ;
   void tmsSetArmTriggerChannel(csc::UINT32 channel, vis16::CSCVIS16TriggerLine trigger);
   void tmsGetArmTrigger(csc::UINT32 channel, vis16::CSCVIS16TriggerLine &trigger) ;
   void tmsSetArmTimer(csc::SignalID sigGroupID,  csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   void tmsGetArmTimer(csc::UINT32 channel,  csc::UINT32& delay, csc::UINT32& duration, vis16::CSCVIS16TriggerSource& source);
   void tmsTriggerArmTimer(csc::SignalID sigGroupID);
   void tmsStopArmTimer(csc::SignalID sigGroupID);

  enum ChannelTypes { AllChannels, EvenChannels, OddChannels };

   //##ModelId=411BF28C032F
   // must be implemented in the card imp implementation
   /**
   \brief Generate channel mask from sigGroupID.
   \param[in] sigGroupID Signal that must be converted to channel mask.
   \param[in] commandType This parameter can be used to check if the given signal is valid for the choosen command type. This can be used if not all commands are valid for all channels.
   \returns false if sigGroupID is not completely valid for the command type.

   This command must set the channel map for the given sigGroupID using setChannelMap().
   Also it must write the mask to the hardware if the sigGroupID has changed since last call.
   **************************************************************************/
   bool setActiveGroup(csc::SignalID sigGroupID, int cmdType = AllChannels);
   //##ModelId=411BF28C034D
   void readReg(csc::UINT32 address, csc::UINT32 &data, double time = -1.0);
   //##ModelId=411BF28C037F
   void writeReg( csc::UINT32 address,  csc::UINT32 data, double time = -1.0);
   //##ModelId=411BF28C03B1
   void setChannelReg(csc::UINT32 address,  csc::UINT32 data,  double time = -1.0, csc::UINT32 mask = 0);
   //##ModelId=411BF28D0005
   csc::UINT32 firstRawChannel(csc::UINT32 channel) {return vis16::FirstRawChannel[channel];};
   csc::UINT32 evenChannel(csc::UINT32 channel) {return vis16::EvenChannel[channel];};
   //##ModelId=411BF28D0023
   csc::UINT32 gangCount(csc::UINT32 channel) {return vis16::GangCount[channel];};


   //##ModelId=411BF28D0055
   //void setPowerSupply(StPwrSupply pos, StPwrSupply neg);
   //##ModelId=411BF28D0073
   void setDMMToCalSBus(vis16::CSCVIS16GateState hiFOn, vis16::CSCVIS16GateState hiSOn, vis16::CSCVIS16GateState hiGuardOn,
                       vis16::CSCVIS16GateState loFOn, vis16::CSCVIS16GateState loSOn, vis16::CSCVIS16GateState loGuardOn);


   void setDMMCalSToCalBus(vis16::CSCVIS16GateState hiSTSOn, vis16::CSCVIS16GateState hiFTSOn, vis16::CSCVIS16GateState hiFTFOn,
                        vis16::CSCVIS16GateState loSTSn, vis16::CSCVIS16GateState loFTSOn, vis16::CSCVIS16GateState loFTFOn);


   //##ModelId=411BF28D00CE
   void setCalibrationLoads(vis16::CSCVIS16StCalLoad load);


   //##ModelId=411BF28D010A
   void setChannelToCalBus(csc::UINT32 channel, vis16::CSCVIS16GateState hiF, vis16::CSCVIS16GateState hiS,
                           vis16::CSCVIS16GateState hiG, vis16::CSCVIS16GateState loS, bool exclusive);


   //##ModelId=411BF28D016E
   void setStMux(vis16::CSCVIS16StMux sel);


   //##ModelId=411BF28D0182
   double getStMuxFactor();


   //##ModelId=411BF28D01B4
   void setAGNDToCalBus(bool force, bool guard);


   //##ModelId=411BF28D01C8
   static csc::UINT32 mergeReg(csc::UINT32 oldVal, csc::UINT32 newVal, csc::UINT32 mask);
   //##ModelId=411BF28D0204
   static csc::UINT32 setBit(csc::UINT32 regValue, csc::UINT32 bitNum, bool set = true);


   //##ModelId=411BF28D02AE
   static double valueToDelay(csc::UINT32 value);
   //##ModelId=41EC44260104


   static double dacToSampleTime(csc::UINT32 value);

   void resetAlarms(csc::SignalID sigGroupID);
   unsigned int getAlarmStatus(csc::UINT32 channel);

   csc::UINT32 getMinSampleMemSize(csc::SignalID sigGroupID);
   
    //-------------------------------------------------------------------
   //
   // routeEvents routes event lines to event resources on a particular board.
   //
   // [in]  const set<const CSCEvent, csc::RouteID, CSCEvent>&  mapEvents - map events to their route IDs
   // [in]  const set<UINT32>&  setEventLines - set of available event lines
   //
   // [out] map<UINT32, const CSCEvent*>&   mapConnections - map event lines to events
   //        after routing
   //
   // return void  
   //-------------------------------------------------------------------
   //
  void routeEvents(const std::map<const CSCEvent, csc::RouteID, CSCEvent>& mapEvents,
      const std::set<csc::UINT32>& setEventLines, 
      std::multimap<csc::UINT32, const CSCEvent*>& mapConnections);
  void clearRoutes();
  
  bool connectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
  bool disconnectSyncEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType, int syncLine);
  void disconnectAllSyncEvents();
    
  void printRoutingState();
  int getBoardVersion();

  void getVRangeStored(csc::UINT32 channel, VRange &range);
  void getIClampRangeStored(csc::UINT32 channel, IRange &range);
  void getMeasModeStored(csc::UINT32 channel, vis16::CSCVIS16MeasMode &source);
  void getMultipleStored(csc::UINT32 channel, csc::UINT32 &multiple);

   private:
   //##ModelId=411BF25102B1
   class RegData
   {
      public:
      //##ModelId=411BF2880211
         RegData(csc::UINT32 address, csc::UINT32 data, double time = -1.0, csc::UINT32 mask=0) :
                   m_address(address), m_data(data), m_mask(mask), m_time(time) {};
      //##ModelId=411BF2880239
         csc::UINT32 address() const {return m_address;};
      //##ModelId=411BF2880243
         csc::UINT32 data() const   {return m_data;};
      //##ModelId=411BF288024D
         csc::UINT32 mask() const   {return m_mask;};
      //##ModelId=411BF288024F
         double time() const           {return m_time;};

      private:
      //##ModelId=411BF2880172
         csc::UINT32 m_address;
      //##ModelId=411BF28801A3
         csc::UINT32 m_data;
      //##ModelId=411BF28801CC
         csc::UINT32 m_mask;
      //##ModelId=411BF28801F3
         double m_time;
   };

   //##ModelId=411BF2880262
   csc::UINT32* m_groupTable;
   //##ModelId=411BF288028A
   csc::UINT32* m_siteTable;
   //##ModelId=411BF28802BC
   csc::UINT32 m_groups;        // number of entries in group table
   //##ModelId=411BF28802E4
   csc::UINT32 m_sites;         // number of entries in site table
   //##ModelId=411BF2880316
   csc::UINT32 m_qualSites[8];  // qualify sites mask (only needed for readback)
   //##ModelId=411BF2880351
   int m_siteCount;             // number of sites, set with setQualifieSites()
   //##ModelId=411BF2880370
   csc::UINT32 m_siteMask;      // active logical channels, depending on qualified sites
   //##ModelId=411BF28803A1
   csc::UINT32 m_channelMask;   // active logical channels, depending on qualified sites and
   //##ModelId=411BF28803CA
   csc::UINT32 m_channelMap;    // active physical channels (generated from m_channelMask)
                              // selected group
   //##ModelId=411BF2890014
   csc::SignalID m_signalID;
   //##ModelId=411BF289003C
   int m_mux;

   // It is not allowed to have a channel in 60V and 300mA range at the same time
   // It can be either 60V, 100mA or 20V, 300mA.
   // The following masks are used to be able to quickly determine if certain
   // range changes are possible or not.
   //##ModelId=41EC44260028
   csc::UINT32 m_60VRangeMask;   // Bits are set for channels that are in 60V range
   //##ModelId=41EC44260050
   csc::UINT32 m_300mARangeMask; // Bits are set for channels that are in 300mA range

  typedef std::vector<CSCVIS16ChannelData *> ChannelDataList;
  //##ModelId=411BF289005A
  ChannelDataList m_channels;
  typedef std::vector<CSCVIS16HWChannelData *> HWChannelDataList;
  //##ModelId=411BF2890078
  HWChannelDataList m_hardwareChannels;
  //##ModelId=411BF2890097
   csc::UINT32 m_shadowReg[vis16::LastShadowReg];
   //##ModelId=411BF28900D3
   csc::teOnlineMode m_testerMode;

   csc::UINT32 m_boardVersion;
   
   csc::UINT16 m_eepromData[vis16::EepromDataEnd];

   //##ModelId=411BF28D024A
   bool waitForMeasurementCompletion(csc::UINT32 channel, csc::UINT32 &count, double timeoutSec);

   void getTriggerLine(csc::UINT32 channel, csc::UINT32 baseAddress, vis16::CSCVIS16TriggerLine &trigger);
   void setTriggerLine(csc::SignalID sigGroupID, csc::UINT32 baseAddress, vis16::CSCVIS16TriggerLine trigger);
   void setTriggerLineChannel(csc::UINT32 channel, csc::UINT32 baseAddress, vis16::CSCVIS16TriggerLine trigger);

   void setGate(csc::SignalID sigGroupID, csc::UINT32 baseAddress, vis16::CSCVIS16GateState mode);
   void getGate (csc::UINT32 channel, csc::UINT32 baseAddress, vis16::CSCVIS16GateState &mode);


   void setGateTimer(csc::SignalID sigGroupID,  csc::UINT32 baseAddress, csc::UINT32 delay, csc::UINT32 duration, vis16::CSCVIS16TriggerSource source);
   void getGateTimer(csc::UINT32 channel,  csc::UINT32 baseAddress, csc::UINT32 &delay, csc::UINT32 &duration, vis16::CSCVIS16TriggerSource &source);


   //##ModelId=41DDCAAA01C9
   void eepromWrite(csc::UINT32 address, csc::UINT16* data, csc::UINT32 count);
   //##ModelId=41DDCAAA020F
   void eepromRead(csc::UINT32 address, csc::UINT16* data, csc::UINT32 count);
   
   csc::UINT16 doubleToUINT16(double value, double reference, double range);
   double UINT16ToDouble(csc::UINT16 value, double reference, double range);
   double getSampleTime(csc::UINT32 channel);
   void memConfRegToVal(csc::UINT32 config, unsigned int& measureMemBase, unsigned int& measureMemSize,
                        unsigned int& waveMemBase, unsigned int& waveMemSize, unsigned int& tmuMemBase,
                        unsigned int& tmuMemSize, unsigned int& sampleMemBase,  unsigned int& sampleMemSize);
   csc::UINT32 triggerLineToRegVal(vis16::CSCVIS16TriggerLine trigger);
   vis16::CSCVIS16TriggerLine regValueToTriggerLine(csc::UINT32 regValue);
   
   // This is for management of internal trigger lines
   vis16::CSCVIS16TriggerLine allocateTriggerLine();
   bool freeTriggerLine(vis16::CSCVIS16TriggerLine line);
   
   std::set<vis16::CSCVIS16TriggerLine> m_freeTriggerLines;
   std::set<vis16::CSCVIS16TriggerLine> m_allocatedTriggerLines;
      
   std::set<vis16::CSCVIS16ExtTriggerLine> m_freeExtTriggerLines;
   std::set<vis16::CSCVIS16ExtTriggerLine> m_allocatedExtTriggerLines;
   csc::UINT32 m_triggerOutMask;
   bool m_hasNewBPM;
   
   vis16::CSCVIS16ExtTriggerLine allocateExtTriggerLine(const std::set<vis16::CSCVIS16ExtTriggerLine>& eventLines);
   bool freeExtTriggerLine(vis16::CSCVIS16ExtTriggerLine line);
   bool compareVRange(VRange val);
   double compareIRange(IRange val);

   class Route
   {
     public:
     Route() {};
     void setTriggerLine(vis16::CSCVIS16TriggerLine line) {m_triggerLine = line;};
     vis16::CSCVIS16TriggerLine getTriggerLine() {return m_triggerLine;};
     void setExtLine(vis16::CSCVIS16ExtTriggerLine line) {m_triggerOutLine = line;};
     vis16::CSCVIS16ExtTriggerLine getExtLine() {return m_triggerOutLine;};
     void addEvent(const CSCEvent& e) {m_destinations.push_back(e);};
     const std::vector<CSCEvent>& getEvents() {return m_destinations;};
     
     private:
         std::vector<CSCEvent> m_destinations;
         vis16::CSCVIS16TriggerLine m_triggerLine;
         vis16::CSCVIS16ExtTriggerLine m_triggerOutLine;
   };

   std::map<csc::RouteID, Route> m_routes;
   std::vector<Route> m_vecRoutes;
   
   vis16::CSCVIS16ExtTriggerLine routeEvent(CSCEvent const &e, csc::RouteID r, std::set<vis16::CSCVIS16ExtTriggerLine> &eventLines);
   void connectEvent(CSCEvent const &e, vis16::CSCVIS16TriggerLine line);
   csc::UINT32 eventLineToInt(vis16::CSCVIS16ExtTriggerLine line);
   void convertEventLines(std::set<csc::UINT32> const &setEventLines, bool isSrc, std::set<vis16::CSCVIS16ExtTriggerLine> &tmpEventLines);


   std::string m_measTimeoutMsg;
};
#endif
