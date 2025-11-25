#include "UT_VIS16DiagUtil.h"
#include <Util.h>
#include <cmath>

using namespace std;
using namespace csc;
using namespace vis16;

const csc::UINT32 invalidSigID = (keInstrumentType_VIS16 << 24) | 0x01; // undefined signal
const csc::UINT32 ALL_VIS16_CH = 0x000FFFFF;		// all channel and basics





class VIS16BasicCalFunctions : public VIS16Test
{
   public:
      VIS16BasicCalFunctions()
        : VIS16Test(2000, "Basic Cal Functions Test") {};

      virtual bool test();
};

static VIS16BasicCalFunctions basicCalFunctionsTest;

#undef REPEAT
#define REPEAT(x)  { \
      for(int _i_ = 0;_i_ < (x);++_i_) \
      {\
         csc::UINT32 oldValue;\
         inst()->readCalReg(module(), slot(), ch, reg, oldValue);\
         inst()->writeCalReg(module(), slot(), ch, reg, value++);\
         reg+=4;\
         backupValues.push_back(oldValue);\
      }\
   }

#define REVERT(x)  { \
      for(int _i_ = 0;_i_ < (x);++_i_) \
      {\
         value = backupValues[pos++]; \
         inst()->writeCalReg(module(), slot(), ch, reg, value);\
         reg+=4; \
      }\
   }

bool VIS16BasicCalFunctions::test() 
{

   // display cal values
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   cout << "Calibration values after reset and load:" << endl;
   printCalValues();

   // Now change all the values and store them to the eeprom
   vector<csc::UINT32> backupValues;
   for(int ch=0;ch < 16;++ch) {
      csc::UINT32 value = 1 + (ch*1000);
      csc::UINT32 reg = ForceOffset[0];
      REPEAT(4);
      reg = ForceGain[0];
      REPEAT(4);
      reg = ClampPOffset[0];
      REPEAT(6);
      reg = ClampPGain[0];
      REPEAT(6);
      reg = ClampNOffset[0];
      REPEAT(6);
      reg = ClampNGain[0];
      REPEAT(6);
      reg = UMeasOffset[0];
      REPEAT(4);
      reg = UMeasGain[0];
      REPEAT(4);
      reg = IMeasOffset[0];
      REPEAT(6);
      reg = IMeasGain[0];
      REPEAT(6);
      reg = CompV1Offset[0];
      REPEAT(4);
      reg = CompV1Gain[0];
      REPEAT(4);
      reg = CompV2Offset[0];
      REPEAT(4);
      reg = CompV2Gain[0];
      REPEAT(4);
      reg = CompI1Offset[0];
      REPEAT(6);
      reg = CompI1Gain[0];
      REPEAT(6);
      reg = CompI2Offset[0];
      REPEAT(6);
      reg = CompI2Gain[0];
      REPEAT(6);
      reg = VDiffOffset[0];
      REPEAT(4);
      reg = VDiffGain[0];
      REPEAT(4);
      reg = VoltageCMRR;
      REPEAT(1);
      reg = CurrentCMRR;
      REPEAT(1);
   }
   inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
   cout << endl << "Changed Calibration values:" << endl;
   printCalValues();
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   cout << endl << "Changed Calibration values after reload:" << endl;
   printCalValues();

   // restore values from backup
   for(int ch=0;ch < 16;++ch) {
      csc::UINT32 value;
      csc::UINT32 pos = 0;
      csc::UINT32 reg = ForceOffset[0];
      REVERT(4);
      reg = ForceGain[0];
      REVERT(4);
      reg = ClampPOffset[0];
      REVERT(6);
      reg = ClampPGain[0];
      REVERT(6);
      reg = ClampNOffset[0];
      REVERT(6);
      reg = ClampNGain[0];
      REVERT(6);
      reg = UMeasOffset[0];
      REVERT(4);
      reg = UMeasGain[0];
      REVERT(4);
      reg = IMeasOffset[0];
      REVERT(6);
      reg = IMeasGain[0];
      REVERT(6);
      reg = CompV1Offset[0];
      REVERT(4);
      reg = CompV1Gain[0];
      REVERT(4);
      reg = CompV2Offset[0];
      REVERT(4);
      reg = CompV2Gain[0];
      REVERT(4);
      reg = CompI1Offset[0];
      REVERT(6);
      reg = CompI1Gain[0];
      REVERT(6);
      reg = CompI2Offset[0];
      REVERT(6);
      reg = CompI2Gain[0];
      REVERT(6);
      reg = VDiffOffset[0];
      REVERT(4);
      reg = VDiffGain[0];
      REVERT(4);
      reg = VoltageCMRR;
      REVERT(1);
      reg = CurrentCMRR;
      REVERT(1);
   }
   inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   cout << endl << "Calibration values after backup was restored:" << endl;
   printCalValues();

   return true;
}




class VIS16ClearCalValues : public VIS16Test
{
   public:
      VIS16ClearCalValues()
        : VIS16Test(100, "Clear Calibration Values") {};

      virtual bool test();
};

static VIS16ClearCalValues clearCalValues;

#define CLEAR(x)  { \
      for(int _i_ = 0;_i_ < (x);++_i_) \
      {\
         inst()->writeCalReg(module(), slot(), ch, reg, 0);\
         reg+=4;\
      }\
   }

bool VIS16ClearCalValues::test()
{
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   for(int ch=0;ch < 16;++ch) {
      csc::UINT32 reg = ForceOffset[0];
      CLEAR(4);
      reg = ForceGain[0];
      CLEAR(4);
      reg = ClampPOffset[0];
      CLEAR(6);
      reg = ClampPGain[0];
      CLEAR(6);
      reg = ClampNOffset[0];
      CLEAR(6);
      reg = ClampNGain[0];
      CLEAR(6);
      reg = UMeasOffset[0];
      CLEAR(4);
      reg = UMeasGain[0];
      CLEAR(4);
      reg = IMeasOffset[0];
      CLEAR(6);
      reg = IMeasGain[0];
      CLEAR(6);
      reg = CompV1Offset[0];
      CLEAR(4);
      reg = CompV1Gain[0];
      CLEAR(4);
      reg = CompV2Offset[0];
      CLEAR(4);
      reg = CompV2Gain[0];
      CLEAR(4);
      reg = CompI1Offset[0];
      CLEAR(6);
      reg = CompI1Gain[0];
      CLEAR(6);
      reg = CompI2Offset[0];
      CLEAR(6);
      reg = CompI2Gain[0];
      CLEAR(6);
      reg = VDiffOffset[0];
      CLEAR(4);
      reg = VDiffGain[0];
      CLEAR(4);
      inst()->writeCalReg(module(), slot(), ch, VoltageCMRR, 0x40);
      inst()->writeCalReg(module(), slot(), ch, CurrentCMRR, 0xc0);
       }
   
      inst()->setResistorCalValue(module(), slot(),CalR1, 10.0);
      inst()->setResistorCalValue(module(), slot(),CalR2, 100.0);
      inst()->setResistorCalValue(module(), slot(),CalR3, 1000.0);
      inst()->setResistorCalValue(module(), slot(),CalR4, 10000.0);
      inst()->setResistorCalValue(module(), slot(),CalR6, 1e6);
      inst()->setResistorCalValue(module(), slot(),CalR7, 10e6);
  
   
   inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);

   return true;
}

//*****************************************************************************8

class VIS16ClearCalValuesPerChn : public VIS16Test
{
   public:
      VIS16ClearCalValuesPerChn()
        : VIS16Test(200, "Clear Cal Values Per Channel") {};

      virtual bool test();
};


static VIS16ClearCalValuesPerChn clearCalValuesPerChn;

bool VIS16ClearCalValuesPerChn::test()
{
   inst()->resetCalValues(module(), slot(), ALL_VIS16_CH);
   inst()->loadCalValues(module(), slot(), ALL_VIS16_CH);
   int ch = channel();
   //for(int ch=0;ch < 16;++ch) {
      csc::UINT32 reg = ForceOffset[0];
      CLEAR(4);
      reg = ForceGain[0];
      CLEAR(4);
      reg = ClampPOffset[0];
      CLEAR(6);
      reg = ClampPGain[0];
      CLEAR(6);
      reg = ClampNOffset[0];
      CLEAR(6);
      reg = ClampNGain[0];
      CLEAR(6);
      reg = UMeasOffset[0];
      CLEAR(4);
      reg = UMeasGain[0];
      CLEAR(4);
      reg = IMeasOffset[0];
      CLEAR(6);
      reg = IMeasGain[0];
      CLEAR(6);
      reg = CompV1Offset[0];
      CLEAR(4);
      reg = CompV1Gain[0];
      CLEAR(4);
      reg = CompV2Offset[0];
      CLEAR(4);
      reg = CompV2Gain[0];
      CLEAR(4);
      reg = CompI1Offset[0];
      CLEAR(6);
      reg = CompI1Gain[0];
      CLEAR(6);
      reg = CompI2Offset[0];
      CLEAR(6);
      reg = CompI2Gain[0];
      CLEAR(6);
      reg = VDiffOffset[0];
      CLEAR(4);
      reg = VDiffGain[0];
      CLEAR(4);
      inst()->writeCalReg(module(), slot(), ch, VoltageCMRR, 0x40);
      inst()->writeCalReg(module(), slot(), ch, CurrentCMRR, 0xc0);
   //}
   inst()->storeCalValues(module(), slot(), ALL_VIS16_CH);

   return true;
}

