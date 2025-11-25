#pragma once
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module:  MptPpmuTestSupport.h
//
// Purpose: support functions and variables common to MP1 ppmu cal/ck/ver
//
// History:
//          20130114 -nbg- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <vector>
#include "dev/PinGroupFilter.h"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

namespace DCV{
   const double relaySettlingDelay = 0.5e-3;  //need to find real value
   const double dutSettlingDelay   = 1.5e-3;  //need to find real value
   const double settlingDelay      = 1.0e-3;  //need to find real value
   const double iRngSettlingDelay[LTXC::MP1::RANGEI_MAX] =
      {40.0e-3,//rngE
       10.0e-3,
       5.0e-3,
       5.0e-3,
       5.0e-3};//rngA
   const double vref2RelaySettlingDelay  = 4.0e-3; //from DH



   //need to remove this and reference the driver defines
  const double VCAL_REF_VOLT(2.0);

  const double FULL_SCALE_VOLT(6.0);
  const double MID_VOLT(1.5);
  const double MIN_VOLT(MID_VOLT - FULL_SCALE_VOLT / 2);

  const double ICLAMP_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_IC_REF_VAL_LSB * 10000.0); // ICLAMP MAX LSB = 16e-9*10000=160e-6
  const double IFORCE_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_FI_REF_VAL_LSB * 10000.0); // IFORCE MAX LSB = 0.125e-9*10000=1.25e-6

  const double MAX_ICLAMP(40.96e-3-ICLAMP_LSB);    // +40.96 mA - 160e-6 = +40.8 mA
  const double MIN_ICLAMP(-40.96e-3+ICLAMP_LSB);   // -40.96 mA + 160e-6 = -40.8 mA

  const double IRANGE_4p096uA(4.096e-6);           // 4.096 uA
  const double IRANGE_40p96uA(40.96e-6);           // 40.96 uA
  const double IRANGE_409p6uA(409.6e-6);           // 409.6 uA
  const double IRANGE_4p096mA(4.096e-3);           // 4.096 mA
  const double IRANGE_40p96mA(MAX_ICLAMP);         // limit to the max iclamp (40.8 mA)

  const double MAX_VOLTAGE(3.5);                   // +3.5 V
  const double MIN_VOLTAGE(-1.0);                  // -1.0 V
  const double MAX_CURRENT(IRANGE_40p96mA);        // +40.8 mA
  const double MIN_CURRENT(-IRANGE_40p96mA);       // -40.8 mA

  const double MAX_VFORCE_RANGE(MAX_VOLTAGE);      // +3.5 V
  const double MIN_VFORCE_RANGE(MIN_VOLTAGE);      // -1.0 V
  const double MAX_VMEAS_RANGE(MAX_VOLTAGE);       // +3.5 V
  const double MIN_VMEAS_RANGE(MIN_VOLTAGE);       // -1.0 V
  const double MAX_IRANGE(MAX_CURRENT);            // +40.8 mA
  //const double MIN_IRANGE(MIN_CURRENT);            // -40.8 mA
  const double MAX_VCLAMP(3.55);               // +3.55 V
  const double MIN_VCLAMP(-1.5);               // -1.5 V 

static const unsigned int MAX_NUM_MP1 = 64;
static const unsigned int MPT_MAX_PINS_PER_PE = 12;
static const unsigned int MAX_SLOTS_PER_CAGE = 32;
static const unsigned int MAX_CAGES_PER_SYSTEM = 2;
static const unsigned int MPT_MAX_PINS_PER_SLOT = 84;//DCV::TornadoDcvUtil::getNumTornadoChannelsPerBoard(void);

enum{
   ISNK_CLAMP,
   ISRC_CLAMP,
   CLAMP_MAX_TYPE
};

static const int numPpmuAvgs[3] =  {10, 100, 100}; // ck, cal, vrf

//class to store pin results and data
class PinInfoStatusData{
 public:
   std::vector<double> meas1D;
   std::vector<double> expect1D;
   int slot, chNum;
   bool isPass;
   PinInfoStatusData();
	 PinInfoStatusData(const PinInfoStatusData &from);
	 PinInfoStatusData & operator=(const PinInfoStatusData&);

};

class PinInfoStatusDataMix{
 public:
   std::vector<double> meas1D;
   std::vector<unsigned int> expect1D;
   int slot, chNum;
   bool isPass;
   PinInfoStatusDataMix();
	 PinInfoStatusDataMix(const PinInfoStatusDataMix &from);
	 PinInfoStatusDataMix & operator=(const PinInfoStatusDataMix&);

};

class PpmuDriverControl{
 public:

   enum dcvPpmuFeedbackType{
      DCV_PPMU_FB_TIGHT = 0x0,
      DCV_PPMU_FB_LOCAL = 0x1,
      DCV_PPMU_FB_REMOTE = 0x2,
      DCV_PPMU_FB_MAX_TYPE
   };

   PpmuDriverControl();
   ~PpmuDriverControl();
   void Restore(utl_IPinML iPinML);
   void Disconnect(utl_IPinML iPinML);
   void SetFeedbackType(utl_IPinML iPinML, dcvPpmuFeedbackType type);

 private:
   std::vector<unsigned int> restore_PE_CH_PMU_CTL_Data;
   std::vector<unsigned int> restore_PE_CH_LVL_SEL_PMU_CTL_Data;//use map with resource?
   std::vector<unsigned int> restore_PE_CH_ANALOG_CTL_REV7_Data;

};

double convertDacValToFloat(unsigned int hwVal);

typedef std::vector<double> resVal1D;
typedef std::map<int, resVal1D> ResValMap;
void GetResistorValueMap(utl_IPinML pins, ResValMap &resValMap);

void PpmuDacReferenceDump(utl_IPinML pins, bool writeEnable = false);
void PpmuRegisterDump(utl_IPinML pins, bool writeEnable = false);
void PpmuPowerStatusDump(utl_IPinML pins, bool writeEnable = false);
void PpmuCalfactorDump(utl_IPinML pins, bool writeEnable = false);
void PpmuInitialize(utl_IPinML pins);
void PERegisterDump(utl_IPinML pins);
//void PpmuMeasureRefs(utl_IPinML pins);
void dumpRawAdcMeasMem(utl_IPinML pins, int numSamples);
void viDriverWorkaround(utl_IPinML pins);

}
